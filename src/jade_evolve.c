// Project Jade (G21-d): evolution is the player's choice.
//
// A level-up no longer starts an evolution: TryEvolvePokemon (battle_main.c) queues a notice instead, Rare Candy
// only says so (party_menu.c), and the party menu's EVOLVE runs the evolution scene. After a battle, back in the
// overworld, each queued Pokémon gets the battle's level-up banner (graphics/battle_interface/level_up_banner.png,
// with the Pokémon's icon) sliding in from the left: its name on the top row, "can evolve!" under it. It stays a
// moment, slides back out, and the next one comes. The banner is three sprites, so it never touches the field's
// BG windows (scripts can talk under it); its palettes are immune to the day/night tint.

#include "global.h"
#include "decompress.h"
#include "event_data.h"
#include "jade_evolve.h"
#include "main.h"
#include "malloc.h"
#include "overworld.h"
#include "party_menu.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/items.h"
#include "constants/songs.h"

#define TAG_BANNER_LEFT   (0x7A30 | BLEND_IMMUNE_FLAG)
#define TAG_BANNER_RIGHT  (0x7A31 | BLEND_IMMUNE_FLAG)
#define TAG_BANNER_ICON   (0x7A32 | BLEND_IMMUNE_FLAG)

#define BANNER_WIDTH      96
#define BANNER_TILES_W    12
#define BANNER_TILES_H    3
#define BANNER_Y          0   // top of the screen, as in battle
#define SLIDE_IN_SPEED    8   // pixels a frame, as in battle
#define SLIDE_OUT_SPEED   16
#define HOLD_FRAMES       120

static EWRAM_DATA u32 sNoticePersonality[PARTY_SIZE] = {0};
static EWRAM_DATA u8 sNoticeCount = 0;

static const u16 sBanner_Pal[] = INCGFX_U16("graphics/battle_interface/level_up_banner.png", ".gbapal");
static const u32 sBanner_Gfx[] = INCGFX_U32("graphics/battle_interface/level_up_banner.png", ".4bpp.smol");
static const u8 sText_CanEvolve[] = _("can evolve!");

static const struct OamData sOam_Banner64 =
{
    .shape = SPRITE_SHAPE(64x32),
    .size = SPRITE_SIZE(64x32),
    .priority = 0,
};

static const struct OamData sOam_Banner32 =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 0,
};

static const struct SpriteTemplate sSpriteTemplate_BannerLeft =
{
    .tileTag = TAG_BANNER_LEFT,
    .paletteTag = TAG_BANNER_LEFT,
    .oam = &sOam_Banner64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_BannerRight =
{
    .tileTag = TAG_BANNER_RIGHT,
    .paletteTag = TAG_BANNER_LEFT,
    .oam = &sOam_Banner32,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_BannerIcon =
{
    .tileTag = TAG_BANNER_ICON,
    .paletteTag = TAG_BANNER_ICON,
    .oam = &sOam_Banner32,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

bool32 JadeEvolve_CanEvolve(struct Pokemon *mon)
{
    bool32 canStopEvo = TRUE;

    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
        return FALSE;
    return GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStopEvo, CHECK_EVO) != SPECIES_NONE;
}

void JadeEvolve_QueueNotice(struct Pokemon *mon)
{
    u32 i, personality = GetMonData(mon, MON_DATA_PERSONALITY);

    if (gSaveBlock2Ptr->optionsEvolveNoticeOff || !JadeEvolve_CanEvolve(mon))
        return;
    for (i = 0; i < sNoticeCount; i++)
    {
        if (sNoticePersonality[i] == personality)
            return;
    }
    if (sNoticeCount < PARTY_SIZE)
        sNoticePersonality[sNoticeCount++] = personality;
}

u32 JadeEvolve_PendingNoticeCount(void)
{
    return sNoticeCount;
}

void JadeEvolve_ClearNotices(void)
{
    sNoticeCount = 0;
}

// The next queued Pokémon still in the party and still able to evolve (a Nuzlocke death may have released it).
static struct Pokemon *PopNextNoticeMon(void)
{
    while (sNoticeCount > 0)
    {
        u32 i, personality = sNoticePersonality[0];

        sNoticeCount--;
        for (i = 0; i < sNoticeCount; i++)
            sNoticePersonality[i] = sNoticePersonality[i + 1];
        for (i = 0; i < PARTY_SIZE; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
            if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE
             && GetMonData(mon, MON_DATA_PERSONALITY) == personality
             && JadeEvolve_CanEvolve(mon))
                return mon;
        }
    }
    return NULL;
}

// --- The banner ---

enum
{
    BANNER_SLIDE_IN,
    BANNER_HOLD,
    BANNER_SLIDE_OUT,
};

#define tState      data[0]
#define tTimer      data[1]
#define tX          data[2]
#define tSpriteLeft data[3]
#define tSpriteRight data[4]
#define tSpriteIcon data[5]

static void PrintBannerLine(u32 windowId, const u8 *str, u32 y)
{
    struct TextPrinterTemplate printer = {0};

    printer.currentChar = str;
    printer.type = WINDOW_TEXT_PRINTER;
    printer.windowId = windowId;
    printer.fontId = FONT_SMALL;
    printer.x = printer.currentX = 32;
    printer.y = printer.currentY = y;
    printer.color.background = TEXT_COLOR_TRANSPARENT;
    printer.color.foreground = TEXT_COLOR_WHITE;
    printer.color.shadow = TEXT_COLOR_DARK_GRAY;
    printer.color.accent = TEXT_COLOR_TRANSPARENT;
    AddTextPrinter(&printer, TEXT_SKIP_DRAW, NULL);
}

// Draws the banner and its text into a window's RAM buffer (never shown on a BG), then loads it as two sprite sheets:
// the left 64 pixels and the right 32, each 32 pixels tall with the last tile row left empty.
static bool32 LoadBannerGfx(struct Pokemon *mon)
{
    static const struct WindowTemplate sTemplate = {
        .bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = BANNER_TILES_W, .height = BANNER_TILES_H,
        .paletteNum = 15, .baseBlock = 1,
    };
    u8 nickname[POKEMON_NAME_BUFFER_SIZE];
    u8 *tiles, *left, *right;
    u32 windowId, row, i;
    struct SpriteSheet sheet;
    struct SpritePalette pal = {sBanner_Pal, TAG_BANNER_LEFT};
    struct SpriteSheet iconSheet;
    struct SpritePalette iconPal;
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 personality = GetMonData(mon, MON_DATA_PERSONALITY);

    if (LoadSpritePalette(&pal) == 0xFF)
        return FALSE;
    iconPal.data = GetValidMonIconPalettePtr(species);
    iconPal.tag = TAG_BANNER_ICON;
    if (LoadSpritePalette(&iconPal) == 0xFF)
        return FALSE;

    windowId = AddWindow(&sTemplate);
    if (windowId == WINDOW_NONE)
        return FALSE;
    CopyToWindowPixelBuffer(windowId, sBanner_Gfx, 0, 0);
    GetMonNickname(mon, nickname);
    PrintBannerLine(windowId, nickname, 0);
    PrintBannerLine(windowId, sText_CanEvolve, 10);

    tiles = (u8 *)GetWindowAttribute(windowId, WINDOW_TILE_DATA);
    left = AllocZeroed(8 * 4 * TILE_SIZE_4BPP);
    right = AllocZeroed(4 * 4 * TILE_SIZE_4BPP);
    if (left != NULL && right != NULL)
    {
        for (row = 0; row < BANNER_TILES_H; row++)
        {
            for (i = 0; i < 8; i++)
                memcpy(left + (row * 8 + i) * TILE_SIZE_4BPP, tiles + (row * BANNER_TILES_W + i) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
            for (i = 0; i < 4; i++)
                memcpy(right + (row * 4 + i) * TILE_SIZE_4BPP, tiles + (row * BANNER_TILES_W + 8 + i) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
        }
        sheet.data = left;
        sheet.size = 8 * 4 * TILE_SIZE_4BPP;
        sheet.tag = TAG_BANNER_LEFT;
        LoadSpriteSheet(&sheet);
        sheet.data = right;
        sheet.size = 4 * 4 * TILE_SIZE_4BPP;
        sheet.tag = TAG_BANNER_RIGHT;
        LoadSpriteSheet(&sheet);
    }
    TRY_FREE_AND_SET_NULL(left);
    TRY_FREE_AND_SET_NULL(right);
    RemoveWindow(windowId);

    iconSheet.data = GetMonIconPtr(species, personality);
    iconSheet.size = 0x200;
    iconSheet.tag = TAG_BANNER_ICON;
    LoadSpriteSheetCompressedFast(&iconSheet);
    return TRUE;
}

static void FreeBannerGfx(void)
{
    FreeSpriteTilesByTag(TAG_BANNER_LEFT);
    FreeSpriteTilesByTag(TAG_BANNER_RIGHT);
    FreeSpriteTilesByTag(TAG_BANNER_ICON);
    FreeSpritePaletteByTag(TAG_BANNER_LEFT);
    FreeSpritePaletteByTag(TAG_BANNER_ICON);
}

static void PlaceBanner(s16 *data)
{
    gSprites[tSpriteLeft].x = tX + 32;
    gSprites[tSpriteRight].x = tX + 64 + 16;
    gSprites[tSpriteIcon].x = tX + 16;
}

static void Task_EvolveBanner(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    // Another screen took over (a battle, the bag...): its reset has already cleared these sprites.
    if (gMain.callback2 != CB2_Overworld)
    {
        JadeEvolve_ClearNotices();
        DestroyTask(taskId);
        return;
    }

    switch (tState)
    {
    case BANNER_SLIDE_IN:
        tX += SLIDE_IN_SPEED;
        if (tX >= 0)
        {
            tX = 0;
            tState = BANNER_HOLD;
        }
        break;
    case BANNER_HOLD:
        if (++tTimer >= HOLD_FRAMES)
            tState = BANNER_SLIDE_OUT;
        break;
    case BANNER_SLIDE_OUT:
        tX -= SLIDE_OUT_SPEED;
        if (tX <= -BANNER_WIDTH)
        {
            DestroySprite(&gSprites[tSpriteLeft]);
            DestroySprite(&gSprites[tSpriteRight]);
            DestroySprite(&gSprites[tSpriteIcon]);
            FreeBannerGfx();
            DestroyTask(taskId);
            return;
        }
        break;
    }
    PlaceBanner(data);
}

static void StartBanner(struct Pokemon *mon)
{
    u8 taskId;
    s16 *data;

    if (!LoadBannerGfx(mon))
    {
        FreeBannerGfx();
        return;
    }
    taskId = CreateTask(Task_EvolveBanner, 80);
    data = gTasks[taskId].data;
    tX = -BANNER_WIDTH;
    tSpriteLeft = CreateSprite(&sSpriteTemplate_BannerLeft, 0, BANNER_Y + 16, 1);
    tSpriteRight = CreateSprite(&sSpriteTemplate_BannerRight, 0, BANNER_Y + 16, 1);
    tSpriteIcon = CreateSprite(&sSpriteTemplate_BannerIcon, 0, BANNER_Y + 10, 0);
    PlaceBanner(data);
}

void JadeEvolve_FieldUpdate(void)
{
    struct Pokemon *mon;

    if (sNoticeCount == 0 || gPaletteFade.active || FuncIsActiveTask(Task_EvolveBanner))
        return;
    mon = PopNextNoticeMon();
    if (mon != NULL)
        StartBanner(mon);
}

#undef tState
#undef tTimer
#undef tX
#undef tSpriteLeft
#undef tSpriteRight
#undef tSpriteIcon
