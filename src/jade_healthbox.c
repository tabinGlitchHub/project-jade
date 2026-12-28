#include "global.h"
#include "battle.h"
#include "battle_gimmick.h"
#include "battle_interface.h"
#include "battle_util.h"
#include "event_data.h"
#include "jade_game_options.h"
#include "jade_healthbox.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "type_icons.h"
#include "constants/characters.h"
#include "constants/rgb.h"

// Project Jade, goal 26 (G26-a to G26-d): see jade_healthbox.h. The cards and signs come from jade/tools/hpbox_art.py.
#include "data/jade_healthbox_gfx.h"

enum // sBoxPalette
{
    BOX_INK = 1,
    BOX_PAPER,
    BOX_SHADE,
    BOX_RULE,
    BOX_UP,
    BOX_DROP,
    BOX_EDGE,
    BOX_WHITE,
    BOX_GRAY,
    BOX_RED,
    BOX_BLUE,
    BOX_STATUS, // + battler
};

enum // sBarPalette
{
    BAR_FRAME = 1,
    BAR_EMPTY_LIGHT,
    BAR_EMPTY_DARK,
    BAR_GREEN,
    BAR_YELLOW = BAR_GREEN + 3,
    BAR_RED = BAR_YELLOW + 3,
    BAR_LOST = BAR_RED + 3,
};

enum // the types' palette, filled in as Pokémon come and go
{
    TYPES_EDGE = 1,
    TYPES_WHITE,
    TYPES_DIVIDER,
    TYPES_TINT, // + battler * 2 + slot
};

// Project Jade (goal 28, G28-f): a triple battle's cards are shorter and narrower; these are the sizes that differ.
struct BoxLayout
{
    u8 width;
    u8 typesSpriteX;   // where the 32x16 sprite with the types starts on the card
    u8 typeWidth;
    u8 signY;          // the type signs' top row
    u8 headerBottom;
    u8 barRight;
    u8 rowY;           // status (and caught ball) beside the bar
    u8 numberY;
    u8 rowHeight;      // cleared from numberY
};

static const struct BoxLayout sLayout = {JADE_BOX_WIDTH, JADE_BOX_WIDTH - 32, 12, 3, 12, JADE_BOX_BAR_RIGHT, 15, 13, 10};
static const struct BoxLayout sTripleLayout = {JADE_TRIPLE_BOX_WIDTH, JADE_TRIPLE_BOX_WIDTH - 32, 10, 2, 10, JADE_TRIPLE_BOX_WIDTH - 6, 11, 11, 7};

static const struct BoxLayout *Layout(void)
{
    return IsTripleBattle() ? &sTripleLayout : &sLayout;
}

#define BOX_W (Layout()->width)
#define TYPES_SPRITE_X (Layout()->typesSpriteX)
#define TYPE_WIDTH (Layout()->typeWidth)
#define HEADER_BOTTOM (Layout()->headerBottom)
#define BAR_SPRITE_Y 14
#define TRIPLE_BAR_SPRITE_Y 10
#define BAR_TILES 16
#define ROW_Y 23          // single battles: the row below the bar
#define ROW_Y_DOUBLES (Layout()->rowY)       // double battles: status and number share the bar's row
#define NUMBER_Y_DOUBLES (Layout()->numberY)
#define ROW_HEIGHT 10     // single battles: cleared from a line above ROW_Y
#define CHIP_WIDTH 19
#define STATUS_WIDTH 15
#define BALL_WIDTH 7
#define PLAYER_NUMBER_WIDTH 36
#define FOE_NUMBER_WIDTH 24
#define EXP_Y 33
#define PARTY_Y 39        // the Trainer's other Pokémon, below the foe's card

#define LOST_HP_HOLD_FRAMES 24
#define LOST_HP_DRAIN 48  // units per frame
#define WATCH_FRAMES 8

struct JadeBox
{
    u8 boxSpriteId;
    u8 barSpriteId;
    u8 typesSpriteId;
    u8 typeCount;     // 0: no types on the card
    u8 types[2];
    u8 status;        // 0 or 1 + index in sStatusWords
    u8 barLeft;
    u16 fill;         // in units
    u16 lost;         // the end of the pale part
    u8 hold;
    u8 barColor;
    u8 timer;
    u8 party;         // bits of the Trainer's Pokémon that can still battle; 0xFF: not drawn yet
    s16 hp;
    s16 maxHp;
    u8 stages[NUM_BATTLE_STATS];
};

static EWRAM_DATA struct JadeBox sBoxes[MAX_BATTLERS_COUNT] = {0};

static const u16 sStatusColors[ARRAY_COUNT(sStatusWords)] =
{
    RGB(24, 12, 24), // PSN
    RGB(22, 21, 3),  // PAR
    RGB(17, 17, 14), // SLP
    RGB(13, 19, 27), // FRZ
    RGB(28, 14, 10), // BRN
    RGB(13, 19, 27), // FRB
};

static const u8 sBallRim[7] = {0x3E, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x3E};
static const u8 sBallTop[7] = {0x00, 0x3E, 0x3E, 0x00, 0x00, 0x00, 0x00};
static const u8 sBallBottom[7] = {0x00, 0x00, 0x00, 0x08, 0x3E, 0x3E, 0x00};

static const union TextColor sTextColor = {.background = 0, .foreground = BOX_INK, .shadow = BOX_SHADE, .accent = 0};

static const struct Subsprite sBarSubsprites[] =
{
    {.x = -32, .y = JADE_BOX_TOP + BAR_SPRITE_Y - 16, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 0,  .priority = 1},
    {.x =   0, .y = JADE_BOX_TOP + BAR_SPRITE_Y - 16, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 4,  .priority = 1},
    {.x =  32, .y = JADE_BOX_TOP + BAR_SPRITE_Y - 16, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 8,  .priority = 1},
    {.x =  64, .y = JADE_BOX_TOP + BAR_SPRITE_Y - 16, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 12, .priority = 1},
};

static const struct SubspriteTable sBarSubspriteTable[] =
{
    {ARRAY_COUNT(sBarSubsprites), sBarSubsprites},
};

static const struct Subsprite sTripleBarSubsprites[] =
{
    {.x = -32, .y = JADE_BOX_TOP + TRIPLE_BAR_SPRITE_Y - 16, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 0, .priority = 1},
    {.x =   0, .y = JADE_BOX_TOP + TRIPLE_BAR_SPRITE_Y - 16, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 4, .priority = 1},
    {.x =  32, .y = JADE_BOX_TOP + TRIPLE_BAR_SPRITE_Y - 16, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 8, .priority = 1},
};

static const struct SubspriteTable sTripleBarSubspriteTable[] =
{
    {ARRAY_COUNT(sTripleBarSubsprites), sTripleBarSubsprites},
};

static const struct OamData sTypesOam =
{
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
    .priority = 1,
};

static void SpriteCB_Types(struct Sprite *sprite);

static bool32 IsSingles(enum BattlerId battler)
{
    return GetBattlerCoordsIndex(battler) == BATTLE_COORDS_SINGLES;
}

static bool32 ShowsNumber(enum BattlerId battler)
{
    if (!IsSingles(battler))
        return gBattleSpritesDataPtr->battlerData[battler].hpNumbersNoBars;
    return IsOnPlayerSide(battler) || JadeBattle_ShowsFoePercent();
}

static bool32 ShowsBar(enum BattlerId battler)
{
    return IsSingles(battler) || !gBattleSpritesDataPtr->battlerData[battler].hpNumbersNoBars;
}

// Drawing

static void Fill(const struct JadeBox *box, u32 x, u32 y, u32 width, u32 height, u32 color)
{
    const struct Sprite *left = &gSprites[box->boxSpriteId];
    u32 tiles[2] = {left->oam.tileNum, gSprites[left->oam.affineParam].oam.tileNum};
    u32 rowTiles[2] = {8, IsTripleBattle() ? 2 : 8}; // a triple battle's card ends in a 16x32 sprite
    u32 end = x + width;

    for (u32 row = y + JADE_BOX_TOP; row < y + JADE_BOX_TOP + height; row++)
    {
        for (u32 column = x; column < end;)
        {
            u32 first = column % 8;
            u32 count = min(8 - first, end - column);
            u32 mask = (count == 8 ? 0xFFFFFFFF : (1u << (count * 4)) - 1) << (first * 4);
            u32 *dst = (u32 *)(OBJ_VRAM0 + (tiles[column / 64] + row / 8 * rowTiles[column / 64] + column % 64 / 8) * TILE_SIZE_4BPP) + row % 8;

            *dst = (*dst & ~mask) | ((0x11111111 * color) & mask);
            column += count;
        }
    }
}

static void DrawSign(const struct JadeBox *box, u32 x, u32 y, const u8 *rows, u32 height, u32 color)
{
    for (u32 row = 0; row < height; row++)
    {
        for (u32 bits = rows[row], i = 0; bits != 0; bits >>= 1, i++)
        {
            if (bits & 1)
                Fill(box, x + i, y + row, 1, 1, color);
        }
    }
}

static void DrawPlate(const struct JadeBox *box, u32 x, u32 y, u32 width, u32 color)
{
    Fill(box, x + 1, y, width - 2, 1, color);
    Fill(box, x, y + 1, width, 5, color);
    Fill(box, x + 1, y + 6, width - 2, 1, color);
}

static void DrawWord(const struct JadeBox *box, u32 x, u32 y, const u8 (*letters)[5])
{
    for (u32 i = 0; i < 3; i++)
        DrawSign(box, x + i * 4, y, letters[i], 5, BOX_WHITE);
}

// The font's signs start three lines below the top of their cell.
static void Print(const struct JadeBox *box, u32 font, u32 x, u32 y, const u8 *text)
{
    struct Sprite *left = &gSprites[box->boxSpriteId];
    struct Sprite *right = &gSprites[left->oam.affineParam];
    s16 leftData = left->data[1], rightData = right->data[1];

    left->data[1] = left->oam.affineParam; // the sprite the printer goes on to
    right->data[1] = SPRITE_NONE;
    if (x < 64)
        AddSpriteTextPrinterParameterized6(box->boxSpriteId, font, x, y + JADE_BOX_TOP - 3, 0, 0, sTextColor, 0, text);
    else
        AddSpriteTextPrinterParameterized6(left->oam.affineParam, font, x - 64, y + JADE_BOX_TOP - 3, 0, 0, sTextColor, 0, text);
    left->data[1] = leftData;
    right->data[1] = rightData;
}

// Types: a sprite of their own over the card's top right corner, as the box's palette has no colours to spare

static u32 GetTypes(enum BattlerId battler, u8 *types)
{
    if (gSaveBlock2Ptr->optionsTypeIcons == JADE_TYPE_ICONS_OFF || !JadeBattle_HasTypeAnalysis())
        return 0;
    types[0] = GetBattlerPublicType(battler, 0);
    types[1] = GetBattlerPublicType(battler, 1);
    if (types[0] >= NUMBER_OF_MON_TYPES || types[1] >= NUMBER_OF_MON_TYPES)
        return 0;
    return types[0] == types[1] ? 1 : 2;
}

static u32 GetTypesLeft(u32 count)
{
    return BOX_W - 2 - count * TYPE_WIDTH;
}

static void PutTypePixel(u32 *tiles, u32 x, u32 y, u32 color)
{
    u32 shift = x % 8 * 4;
    u32 *row = &tiles[(y / 8 * 4 + x / 8) * 8 + y % 8];

    *row = (*row & ~(0xF << shift)) | (color << shift);
}

static void DrawTypes(enum BattlerId battler)
{
    struct JadeBox *box = &sBoxes[battler];
    u32 tiles[8 * 8] = {0};
    u32 left = GetTypesLeft(box->typeCount);
    u32 palette = IndexOfSpritePaletteTag(TAG_JADE_BOX_TYPES_PAL);

    if (box->typesSpriteId >= MAX_SPRITES)
        return;
    if (box->typeCount != 0 && palette < 16)
    {
        for (u32 y = 1; y < HEADER_BOTTOM; y++)
        {
            u32 lean = (HEADER_BOTTOM - 1 - y) / 3; // the slope of a folder's tab

            for (u32 x = left - lean; x < BOX_W - 1; x++)
            {
                u32 at = x + lean - left;
                u32 slot = min(at / TYPE_WIDTH, box->typeCount - 1);
                u32 color = TYPES_TINT + battler * 2 + slot;

                if (y == 1 && x == BOX_W - 2) // the card's round corner
                    continue;
                if (at == 0)
                    color = TYPES_EDGE;
                else if (at == TYPE_WIDTH && box->typeCount == 2)
                    color = TYPES_DIVIDER;
                PutTypePixel(tiles, x - TYPES_SPRITE_X, y + JADE_BOX_TOP, color);
            }
        }
        for (u32 x = left; x < BOX_W - 1; x++)
            PutTypePixel(tiles, x - TYPES_SPRITE_X, HEADER_BOTTOM + JADE_BOX_TOP, TYPES_EDGE);
        for (u32 slot = 0; slot < box->typeCount; slot++)
        {
            for (u32 i = 0; i < 7 * 7; i++)
            {
                if (sTypeSigns[box->types[slot]][i / 7] & (1 << (i % 7)))
                    PutTypePixel(tiles, left + slot * TYPE_WIDTH + Layout()->signY + i % 7 - TYPES_SPRITE_X, Layout()->signY + i / 7 + JADE_BOX_TOP, TYPES_WHITE);
            }
            LoadPalette(&sTypeTints[box->types[slot]], OBJ_PLTT_ID(palette) + TYPES_TINT + battler * 2 + slot, PLTT_SIZEOF(1));
        }
    }
    CpuCopy32(tiles, (void *)(OBJ_VRAM0 + gSprites[box->typesSpriteId].oam.tileNum * TILE_SIZE_4BPP), sizeof(tiles));
}

static void CreateTypesSprite(enum BattlerId battler)
{
    static const u32 sBlank[8 * 8] = {0};
    static const u16 sTypesPalette[16] = {[TYPES_EDGE] = RGB(0, 7, 6), [TYPES_WHITE] = RGB_WHITE, [TYPES_DIVIDER] = RGB(13, 14, 13)};
    struct SpriteSheet sheet = {sBlank, sizeof(sBlank), TAG_JADE_BOX_TYPES_TILE + battler};
    struct SpritePalette palette = {sTypesPalette, TAG_JADE_BOX_TYPES_PAL};
    struct SpriteTemplate template =
    {
        .tileTag = TAG_JADE_BOX_TYPES_TILE + battler,
        .paletteTag = TAG_JADE_BOX_TYPES_PAL,
        .oam = &sTypesOam,
        .callback = SpriteCB_Types,
    };
    u32 spriteId;

    if (GetSpriteTileStartByTag(sheet.tag) == 0xFFFF)
        LoadSpriteSheet(&sheet);
    if (IndexOfSpritePaletteTag(TAG_JADE_BOX_TYPES_PAL) == 0xFF)
        LoadSpritePalette(&palette);
    spriteId = CreateSpriteAtEnd(&template, DISPLAY_WIDTH, DISPLAY_HEIGHT, 0);
    sBoxes[battler].typesSpriteId = spriteId;
    if (spriteId < MAX_SPRITES)
    {
        gSprites[spriteId].data[0] = battler;
        gSprites[spriteId].invisible = TRUE;
    }
}

static void SpriteCB_Types(struct Sprite *sprite)
{
    const struct Sprite *box = &gSprites[sBoxes[sprite->data[0]].boxSpriteId];

    sprite->x = box->x - 32 + TYPES_SPRITE_X + 16;
    sprite->y = box->y - 16 + 8;
    sprite->x2 = box->x2;
    sprite->y2 = box->y2;
    sprite->invisible = box->invisible;
    sprite->oam.priority = box->oam.priority;
}

// Name and level

void JadeBox_DrawHeader(enum BattlerId battler, struct Pokemon *mon)
{
    struct JadeBox *box = &sBoxes[battler];
    struct Pokemon *shown = GetIllusionMonPtr(battler);
    u8 level[8], nickname[POKEMON_NAME_LENGTH + 1], *end = level;
    u32 lvl = GetMonData(mon, MON_DATA_LEVEL);
    u32 right, levelLeft, gender;
    bool32 hasIndicator = GetIndicatorPalTag(battler) != TAG_NONE;

    if (shown == NULL)
        shown = mon;
    box->typeCount = GetTypes(battler, box->types);
    DrawTypes(battler);

    Fill(box, 2, 1, BOX_W - 4, 1, BOX_PAPER);
    Fill(box, 1, 2, BOX_W - 2, HEADER_BOTTOM - 2, BOX_PAPER);

    GetMonData(shown, MON_DATA_NICKNAME, nickname);
    StringGet_Nickname(nickname);
    end = StringCopy(gDisplayedStringBattle, nickname);

    gender = GetMonGender(shown);
    if (IsOnPlayerSide(battler) || !IsGhostBattleWithoutScope())
    {
        enum Species species = GetMonData(shown, MON_DATA_SPECIES);

        // NIDORAN's name already has the sign
        if ((species != SPECIES_NIDORAN_F && species != SPECIES_NIDORAN_M) || StringCompare(nickname, GetSpeciesName(species)) != 0)
        {
            if (gender == MON_MALE)
                StringCopy(end, gText_HealthboxGender_Male);
            else if (gender == MON_FEMALE)
                StringCopy(end, gText_HealthboxGender_Female);
        }
    }

    right = (box->typeCount != 0 ? GetTypesLeft(box->typeCount) : BOX_W) - 4;
    end = level;
    if (!hasIndicator)
    {
        *end++ = CHAR_EXTRA_SYMBOL;
        *end++ = CHAR_LV_2;
    }
    ConvertIntToDecimalStringN(end, lvl, STR_CONV_MODE_LEFT_ALIGN, 3);
    levelLeft = right - GetStringWidth(FONT_SMALL, level, 0);
    // Project Jade (goal 28, G28-f): on a triple battle's short card a long name keeps its room and "Lv" goes
    // (width 0 asks for the narrowest font)
    if (IsTripleBattle() && !hasIndicator
     && GetStringWidth(GetFontIdToFit(gDisplayedStringBattle, FONT_SMALL, 0, 0), gDisplayedStringBattle, 0) > levelLeft - 7)
    {
        ConvertIntToDecimalStringN(level, lvl, STR_CONV_MODE_LEFT_ALIGN, 3);
        levelLeft = right - GetStringWidth(FONT_SMALL, level, 0);
        if (GetStringWidth(GetFontIdToFit(gDisplayedStringBattle, FONT_SMALL, 0, 0), gDisplayedStringBattle, 0) > levelLeft - 7)
            StringCopy(gDisplayedStringBattle, nickname); // and then the gender sign
    }
    Print(box, FONT_SMALL, levelLeft, 2, level);
    if (hasIndicator) // the Mega sign and its like stand where "Lv" was
    {
        levelLeft -= 10;
        SetIndicatorPosition(box->boxSpriteId, levelLeft + 5 - 32);
    }
    UpdateIndicatorVisibilityAndType(box->boxSpriteId, !hasIndicator || gSprites[box->boxSpriteId].invisible);

    Print(box, GetFontIdToFit(gDisplayedStringBattle, FONT_SMALL, 0, levelLeft - 7), 5, 2, gDisplayedStringBattle);
}

// The bar

u32 JadeBox_GetBarPixels(u32 units, u32 width)
{
    if (units == 0)
        return 0;
    return max(units * width / JADE_BOX_BAR_UNITS, 1);
}

static void DrawBar(enum BattlerId battler)
{
    static const u8 sShades[4] = {0, 1, 1, 2};
    static const u8 sEmptyShades[4] = {BAR_EMPTY_LIGHT, BAR_EMPTY_LIGHT, BAR_EMPTY_DARK, BAR_EMPTY_DARK};
    struct JadeBox *box = &sBoxes[battler];
    u32 tiles[BAR_TILES * 8] = {0};
    u32 barRight = Layout()->barRight;
    u32 left = box->barLeft, width = barRight - left;
    u32 fill = left + JadeBox_GetBarPixels(box->fill, width);
    u32 lost = left + JadeBox_GetBarPixels(box->lost, width);

    if (ShowsBar(battler))
    {
        for (u32 x = left - 1; x <= barRight; x++)
        {
            u32 *column = &tiles[x / 8 * 8];
            u32 shift = x % 8 * 4;
            bool32 isEnd = (x == left - 1 || x == barRight);
            bool32 isMark = (x == left + width / 4 || x == left + width / 2);

            if (!isEnd)
            {
                column[1] |= BAR_FRAME << shift;
                column[6] |= BAR_FRAME << shift;
            }
            for (u32 row = 0; row < 4; row++)
            {
                u32 color;

                if (isEnd || (isMark && row == 3))
                    color = BAR_FRAME;
                else if (x < fill)
                    color = box->barColor + sShades[row];
                else if (x < lost)
                    color = BAR_LOST + sShades[row];
                else
                    color = sEmptyShades[row];
                column[2 + row] |= color << shift;
            }
        }
    }
    // a triple battle's bar has 12 tiles in sprite memory (JADE_TRIPLE_BAR_TILES)
    CpuCopy32(tiles, (void *)(OBJ_VRAM0 + gSprites[box->barSpriteId].oam.tileNum * TILE_SIZE_4BPP),
              IsTripleBattle() ? JADE_TRIPLE_BAR_TILES * TILE_SIZE_4BPP : sizeof(tiles));
}

void JadeBox_SetBar(enum BattlerId battler, u32 units, u32 level, bool32 isDamage)
{
    struct JadeBox *box = &sBoxes[battler];

    switch (level)
    {
    case HP_BAR_FULL:
    case HP_BAR_GREEN:
        box->barColor = BAR_GREEN;
        break;
    case HP_BAR_YELLOW:
        box->barColor = BAR_YELLOW;
        break;
    default:
        box->barColor = BAR_RED;
        break;
    }
    box->fill = units;
    if (!isDamage || box->lost < units)
        box->lost = units;
    box->hold = LOST_HP_HOLD_FRAMES;
    DrawBar(battler);
}

void JadeBox_SetExp(enum BattlerId battler, u32 units)
{
    u32 width = JADE_BOX_BAR_RIGHT - JADE_BOX_BAR_LEFT;
    u32 fill = units * width / JADE_BOX_BAR_UNITS;

    Fill(&sBoxes[battler], JADE_BOX_BAR_LEFT, EXP_Y, fill, 2, BOX_BLUE);
    Fill(&sBoxes[battler], JADE_BOX_BAR_LEFT + fill, EXP_Y, width - fill, 2, BOX_GRAY);
}

// Status, stat changes, caught ball, number

static u32 GetStatusWord(enum BattlerId battler)
{
    static const u32 sStatuses[] = {STATUS1_PSN_ANY, STATUS1_PARALYSIS, STATUS1_SLEEP, STATUS1_FREEZE, STATUS1_BURN, STATUS1_FROSTBITE};
    u32 status = GetMonData(GetBattlerMon(battler), MON_DATA_STATUS);

    for (u32 i = 0; i < ARRAY_COUNT(sStatuses); i++)
    {
        if (status & sStatuses[i])
            return i + 1;
    }
    return 0;
}

static bool32 ShowsCaughtBall(enum BattlerId battler)
{
    if (IsOnPlayerSide(battler) || IsTrainerBattle() || HasAnyBattleFlags(BATTLE_TYPE_CATCH_TUTORIAL) || IsGhostBattleWithoutScope())
        return FALSE;
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(GetMonData(GetBattlerMon(battler), MON_DATA_SPECIES)), FLAG_GET_CAUGHT);
}

static u32 GetNumberWidth(enum BattlerId battler)
{
    return IsOnPlayerSide(battler) ? PLAYER_NUMBER_WIDTH : FOE_NUMBER_WIDTH;
}

static void DrawNumber(enum BattlerId battler)
{
    struct JadeBox *box = &sBoxes[battler];
    u32 y = IsSingles(battler) ? ROW_Y : NUMBER_Y_DOUBLES;
    u32 width = GetNumberWidth(battler);
    u8 text[16], *end;

    if (!ShowsNumber(battler))
        return;
    if (!IsOnPlayerSide(battler) && JadeBattle_ShowsFoePercent())
    {
        u32 percent = box->hp <= 0 || box->maxHp <= 0 ? 0 : max(box->hp * 100 / box->maxHp, 1);

        end = ConvertIntToDecimalStringN(text, percent, STR_CONV_MODE_LEFT_ALIGN, 3);
        *end++ = CHAR_PERCENT;
        *end = EOS;
    }
    else
    {
        end = ConvertIntToDecimalStringN(text, max(box->hp, 0), STR_CONV_MODE_LEFT_ALIGN, 4);
        *end++ = CHAR_SLASH;
        ConvertIntToDecimalStringN(end, max(box->maxHp, 0), STR_CONV_MODE_LEFT_ALIGN, 4);
    }
    Fill(box, BOX_W - 4 - width, IsSingles(battler) ? y - 1 : y, width + 1, IsSingles(battler) ? ROW_HEIGHT : Layout()->rowHeight, BOX_PAPER);
    Print(box, FONT_SMALL, BOX_W - 4 - GetStringWidth(FONT_SMALL, text, 0), y, text);
}

u32 JadeBox_GetChipCount(u32 changes, u32 room)
{
    return min(changes, (room + 1) / (CHIP_WIDTH + 1));
}

static void DrawStatChanges(struct JadeBox *box, u32 x, u32 right)
{
    u32 changes = 0, shown;

    for (u32 i = 0; i < ARRAY_COUNT(sStatWords); i++)
        changes += (box->stages[STAT_ATK + i] != DEFAULT_STAT_STAGE);
    shown = JadeBox_GetChipCount(changes, right - x);

    for (u32 i = 0, drawn = 0; i < ARRAY_COUNT(sStatWords) && drawn < shown; i++)
    {
        u32 stage = box->stages[STAT_ATK + i];
        bool32 isUp = stage > DEFAULT_STAT_STAGE;

        if (stage == DEFAULT_STAT_STAGE)
            continue;
        DrawPlate(box, x, ROW_Y, CHIP_WIDTH, isUp ? BOX_UP : BOX_RED);
        for (u32 row = 0; row < 3; row++)
        {
            u32 half = isUp ? row : 2 - row;
            Fill(box, x + 3 - half, ROW_Y + 2 + row, half * 2 + 1, 1, BOX_WHITE);
        }
        DrawWord(box, x + 7, ROW_Y + 1, sStatWords[i]);
        x += CHIP_WIDTH + 1;
        drawn++;
    }
    if (shown < changes && x + 5 <= right) // more than fit; the battle info menu lists them all
    {
        for (u32 i = 0; i < 3; i++)
            Fill(box, x + i * 2, ROW_Y + 5, 1, 1, BOX_INK);
    }
}

void JadeBox_DrawLowerRow(enum BattlerId battler)
{
    struct JadeBox *box = &sBoxes[battler];
    bool32 isSingles = IsSingles(battler);
    u32 y = isSingles ? ROW_Y : ROW_Y_DOUBLES;
    u32 x = 5;

    box->status = GetStatusWord(battler);
    Fill(box, 2, isSingles ? y - 1 : NUMBER_Y_DOUBLES, BOX_W - 4, isSingles ? ROW_HEIGHT : Layout()->rowHeight, BOX_PAPER);

    if (ShowsCaughtBall(battler))
    {
        DrawSign(box, x, y, sBallRim, 7, BOX_EDGE);
        DrawSign(box, x, y, sBallTop, 7, BOX_RED);
        DrawSign(box, x, y, sBallBottom, 7, BOX_WHITE);
        x += BALL_WIDTH + 1;
    }
    if (box->status != 0)
    {
        // The palette has one status colour per battler, for four. Project Jade (goal 28): in a triple battle the four
        // hold one status each (freezing and frostbite share one) and a burn uses the red.
        static const u8 sTripleStatusColor[ARRAY_COUNT(sStatusWords)] = {BOX_STATUS, BOX_STATUS + 1, BOX_STATUS + 2, BOX_STATUS + 3, BOX_RED, BOX_STATUS + 3};
        u32 index = IsTripleBattle() ? sTripleStatusColor[box->status - 1] : BOX_STATUS + battler;

        if (index != BOX_RED)
            LoadPalette(&sStatusColors[box->status - 1], OBJ_PLTT_ID(IndexOfSpritePaletteTag(TAG_HEALTHBOX_PAL)) + index, PLTT_SIZEOF(1));
        DrawPlate(box, x, y, STATUS_WIDTH, index);
        DrawWord(box, x + 2, y + 1, sStatusWords[box->status - 1]);
        x += STATUS_WIDTH + 1;
    }
    if (isSingles)
    {
        u32 right = JADE_BOX_WIDTH - 5;

        if (ShowsNumber(battler))
            right -= GetNumberWidth(battler);
        DrawStatChanges(box, x, right);
        box->barLeft = JADE_BOX_BAR_LEFT;
    }
    else
    {
        box->barLeft = x + 1;
        DrawBar(battler); // it gives way to the status
    }
    DrawNumber(battler);
}

void JadeBox_SetHp(enum BattlerId battler, s32 hp, s32 maxHp)
{
    sBoxes[battler].hp = hp;
    sBoxes[battler].maxHp = maxHp;
    DrawNumber(battler);
}

// The Trainer's Pokémon that can still battle

static u32 GetFoeParty(enum BattlerId battler, u32 *count)
{
    u32 able = 0;

    *count = 0;
    if (IsOnPlayerSide(battler) || !IsTrainerBattle() || IsDoubleBattle())
        return 0;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_NONE || species == SPECIES_EGG)
            continue;
        if (GetMonData(mon, MON_DATA_HP) != 0)
            able++;
        (*count)++;
    }
    return able;
}

static void DrawFoeParty(enum BattlerId battler)
{
    u32 count, able = GetFoeParty(battler, &count);

    if (sBoxes[battler].party == able)
        return;
    sBoxes[battler].party = able;
    for (u32 i = 0; i < count; i++)
    {
        u32 x = 4 + i * 6;

        Fill(&sBoxes[battler], x + 1, PARTY_Y, 3, 5, BOX_INK);
        Fill(&sBoxes[battler], x, PARTY_Y + 1, 5, 3, BOX_INK);
        Fill(&sBoxes[battler], x + 1, PARTY_Y + 1, 3, 1, i < able ? BOX_RED : BOX_GRAY);
        Fill(&sBoxes[battler], x + 1, PARTY_Y + 3, 3, 1, i < able ? BOX_WHITE : BOX_GRAY);
    }
}

// Sprites

void JadeBox_LoadBoxPalette(void)
{
    static const struct SpritePalette sPalette = {sBoxPalette, TAG_HEALTHBOX_PAL};

    LoadSpritePalette(&sPalette);
}

void JadeBox_LoadPalettes(void)
{
    static const struct SpritePalette sPalette = {sBarPalette, TAG_HEALTHBAR_PAL};

    JadeBox_LoadBoxPalette();
    LoadSpritePalette(&sPalette);
}

void JadeBox_Create(enum BattlerId battler, u32 boxSpriteId, u32 barSpriteId)
{
    struct JadeBox *box = &sBoxes[battler];

    memset(box, 0, sizeof(*box));
    box->boxSpriteId = boxSpriteId;
    box->barSpriteId = barSpriteId;
    box->barLeft = JADE_BOX_BAR_LEFT;
    box->barColor = BAR_GREEN;
    box->timer = battler * 2; // not all in the same frame
    box->party = 0xFF;
    memset(box->stages, DEFAULT_STAT_STAGE, sizeof(box->stages));
    // As many entries of the hardware's sprite table as there are sprites (ResetSpriteData puts it back to 64 for the
    // screens that write to the upper half themselves).
    if (gOamLimit < MAX_SPRITES)
        gOamLimit = MAX_SPRITES;
    SetSubspriteTables(&gSprites[barSpriteId], IsTripleBattle() ? sTripleBarSubspriteTable : sBarSubspriteTable);
    gSprites[barSpriteId].subspriteMode = SUBSPRITES_IGNORE_PRIORITY; // animations move the whole box to the front
    CreateTypesSprite(battler);
}

// Types and stat stages change in many places of the battle engine, so the box looks at them itself.
static void Watch(enum BattlerId battler)
{
    struct JadeBox *box = &sBoxes[battler];
    u8 types[2] = {0};
    u32 count;

    if (gSprites[box->boxSpriteId].invisible || gBattleMons[battler].species == SPECIES_NONE || !IsBattlerAlive(battler))
        return;
    count = GetTypes(battler, types);
    if (count != box->typeCount || (count != 0 && (types[0] != box->types[0] || types[1] != box->types[1])))
        JadeBox_DrawHeader(battler, GetBattlerMon(battler));
    if (IsSingles(battler))
    {
        if (!HasAnyBattleFlags(BATTLE_TYPE_LINK) && memcmp(box->stages, gBattleMons[battler].statStages, sizeof(box->stages)) != 0)
        {
            memcpy(box->stages, gBattleMons[battler].statStages, sizeof(box->stages));
            JadeBox_DrawLowerRow(battler);
        }
        DrawFoeParty(battler);
    }
}

void JadeBox_BarCallback(struct Sprite *sprite)
{
    const struct Sprite *boxSprite = &gSprites[sprite->data[5]];
    enum BattlerId battler = boxSprite->data[6];
    struct JadeBox *box = &sBoxes[battler];

    sprite->x = boxSprite->x;
    sprite->y = boxSprite->y;
    sprite->x2 = boxSprite->x2;
    sprite->y2 = boxSprite->y2;

    if (box->hold != 0)
    {
        box->hold--;
    }
    else if (box->lost > box->fill)
    {
        box->lost = max(box->lost - LOST_HP_DRAIN, box->fill);
        DrawBar(battler);
    }
    if (++box->timer >= WATCH_FRAMES)
    {
        box->timer = 0;
        Watch(battler);
    }
}
