// Project Jade (G21-a, G21-b): the party panel of the bag's TM and Berries pockets.
//
// Where the bag picture was, the party's icons sit in a 3x2 grid. As the cursor moves, each icon is in colour
// (and wiggles) if that Pokémon can use the highlighted item, grey and still otherwise. The item picture box
// under the bag is cleared while the panel shows, as six icons need the whole left side.
//
// Grey icons don't use a grey copy of each icon palette (a full party could need 6 more palette slots). Each
// icon's two frames are decompressed into RAM once, every pixel remapped to one shared 15-step grey ramp by
// the brightness of its colour. Colour and grey states swap the sprite's frame source and palette.

#include "global.h"
#include "battle_util.h"
#include "bg.h"
#include "fpmath.h"
#include "menu.h"
#include "decompress.h"
#include "item.h"
#include "jade_bag_party.h"
#include "malloc.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "constants/abilities.h"
#include "constants/hold_effects.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/pokemon_icon.h"

#define TAG_JADE_BAG_GREY_PAL 0x7A21

#define ICON_FRAME_SIZE  (32 * 32 / 2)
#define ICON_FRAMES      2

#define GRID_X0          22
#define GRID_Y0          46
#define GRID_STEP        32
#define GRID_COLUMNS     3

// The item picture box of graphics/bag/menu.bin: columns 0-4, rows 8-11, and row 12 where its bottom meets
// the description box's top edge.
#define BOX_BG           2
#define BOX_LEFT         0
#define BOX_TOP          8
#define BOX_WIDTH        5
#define BOX_HEIGHT       5
#define TILE_STRIPES     0x0002
#define TILE_DESC_TOP    0x001C

enum
{
    ICON_STATE_NONE,
    ICON_STATE_COLOUR,
    ICON_STATE_GREY,
};

struct JadeBagParty
{
    u8 count;
    u8 spriteIds[PARTY_SIZE];
    u8 state[PARTY_SIZE];
    u8 colourPalNum[PARTY_SIZE];
    u8 greyPalNum;
    bool8 shown;
    bool8 boxCleared;
    const void *colourImages[PARTY_SIZE];
    u16 greyPal[16];
    u16 savedBox[BOX_WIDTH * BOX_HEIGHT];
    u8 greyTiles[PARTY_SIZE][ICON_FRAME_SIZE * ICON_FRAMES] __attribute__((aligned(4)));
};

static EWRAM_DATA struct JadeBagParty *sBagParty = NULL;

bool32 JadeBagParty_IsPanelPocket(u32 pocket)
{
    return pocket == POCKET_TM_HM || pocket == POCKET_BERRIES;
}

// --- Berries (G21-b): colour = the berry would help this Pokémon. User's rules, 2026-12-24. ---

static bool32 HasAbility(u32 ability, const u16 *list)
{
    for (; *list != ABILITY_NONE; list++)
    {
        if (*list == ability)
            return TRUE;
    }
    return FALSE;
}

static bool32 IsType(enum Species species, enum Type type)
{
    return GetSpeciesType(species, 0) == type || GetSpeciesType(species, 1) == type;
}

// Damage multiplier of an attacking type against the species' types (UQ 4.12), abilities that absorb or ignore
// that type counting as an immunity.
static uq4_12_t TypeMultiplierOnMon(struct Pokemon *mon, enum Type atkType)
{
    static const u16 sAbsorbsFire[] = {ABILITY_FLASH_FIRE, ABILITY_WELL_BAKED_BODY, ABILITY_NONE};
    static const u16 sAbsorbsWater[] = {ABILITY_WATER_ABSORB, ABILITY_STORM_DRAIN, ABILITY_DRY_SKIN, ABILITY_NONE};
    static const u16 sAbsorbsElectric[] = {ABILITY_VOLT_ABSORB, ABILITY_LIGHTNING_ROD, ABILITY_MOTOR_DRIVE, ABILITY_NONE};
    static const u16 sAbsorbsGrass[] = {ABILITY_SAP_SIPPER, ABILITY_NONE};
    static const u16 sAbsorbsGround[] = {ABILITY_LEVITATE, ABILITY_EARTH_EATER, ABILITY_NONE};
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    enum Type type1 = GetSpeciesType(species, 0), type2 = GetSpeciesType(species, 1);
    u32 ability = GetMonAbility(mon);
    uq4_12_t mod;

    if ((atkType == TYPE_FIRE && HasAbility(ability, sAbsorbsFire))
     || (atkType == TYPE_WATER && HasAbility(ability, sAbsorbsWater))
     || (atkType == TYPE_ELECTRIC && HasAbility(ability, sAbsorbsElectric))
     || (atkType == TYPE_GRASS && HasAbility(ability, sAbsorbsGrass))
     || (atkType == TYPE_GROUND && HasAbility(ability, sAbsorbsGround)))
        return UQ_4_12(0.0);

    mod = GetTypeModifier(atkType, type1);
    if (type2 != type1)
        mod = uq4_12_multiply(mod, GetTypeModifier(atkType, type2));
    return mod;
}

static bool32 KnowsDamagingMoveOfCategory(struct Pokemon *mon, enum DamageCategory category)
{
    u32 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = GetMonData(mon, MON_DATA_MOVE1 + i);
        if (move != MOVE_NONE && GetMoveCategory(move) == category && GetMovePower(move) > 0)
            return TRUE;
    }
    return FALSE;
}

// The EV a berry lowers (Pomeg and friends), or 0
static u32 GetBerryReducedEv(enum Item item)
{
    switch (item)
    {
    case ITEM_POMEG_BERRY:  return MON_DATA_HP_EV;
    case ITEM_KELPSY_BERRY: return MON_DATA_ATK_EV;
    case ITEM_QUALOT_BERRY: return MON_DATA_DEF_EV;
    case ITEM_HONDEW_BERRY: return MON_DATA_SPATK_EV;
    case ITEM_GREPA_BERRY:  return MON_DATA_SPDEF_EV;
    case ITEM_TAMATO_BERRY: return MON_DATA_SPEED_EV;
    default:                return 0;
    }
}

static bool32 IsBerryRelevant(struct Pokemon *mon, enum Item item)
{
    static const u16 sNoParalysis[] = {ABILITY_LIMBER, ABILITY_COMATOSE, ABILITY_PURIFYING_SALT, ABILITY_NONE};
    static const u16 sNoSleep[] = {ABILITY_INSOMNIA, ABILITY_VITAL_SPIRIT, ABILITY_SWEET_VEIL, ABILITY_COMATOSE, ABILITY_PURIFYING_SALT, ABILITY_NONE};
    static const u16 sNoPoison[] = {ABILITY_IMMUNITY, ABILITY_PASTEL_VEIL, ABILITY_POISON_HEAL, ABILITY_COMATOSE, ABILITY_PURIFYING_SALT, ABILITY_NONE};
    static const u16 sNoBurn[] = {ABILITY_WATER_VEIL, ABILITY_WATER_BUBBLE, ABILITY_THERMAL_EXCHANGE, ABILITY_COMATOSE, ABILITY_PURIFYING_SALT, ABILITY_NONE};
    static const u16 sNoFreeze[] = {ABILITY_MAGMA_ARMOR, ABILITY_COMATOSE, ABILITY_PURIFYING_SALT, ABILITY_NONE};
    static const u16 sNoConfusion[] = {ABILITY_OWN_TEMPO, ABILITY_NONE};
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 ability = GetMonAbility(mon);
    u32 ev = GetBerryReducedEv(item);

    if (GetItemPocket(item) != POCKET_BERRIES)
        return FALSE;
    if (ev != 0)
        return GetMonData(mon, ev) > 0; // only if it has EVs there to lower

    switch (GetItemHoldEffect(item))
    {
    case HOLD_EFFECT_NONE: // Razz, Bluk and the other Pokéblock berries: no effect in battle
        return FALSE;
    case HOLD_EFFECT_CURE_PAR:
        return !IsType(species, TYPE_ELECTRIC) && !HasAbility(ability, sNoParalysis);
    case HOLD_EFFECT_CURE_SLP:
        return !HasAbility(ability, sNoSleep);
    case HOLD_EFFECT_CURE_PSN:
        return !IsType(species, TYPE_POISON) && !IsType(species, TYPE_STEEL) && !HasAbility(ability, sNoPoison);
    case HOLD_EFFECT_CURE_BRN:
        return !IsType(species, TYPE_FIRE) && !HasAbility(ability, sNoBurn);
    case HOLD_EFFECT_CURE_FRZ:
        return !IsType(species, TYPE_ICE) && !HasAbility(ability, sNoFreeze);
    case HOLD_EFFECT_CURE_CONFUSION:
        return !HasAbility(ability, sNoConfusion);
    case HOLD_EFFECT_CONFUSE_FLAVOR: // Figy and friends confuse a Pokémon whose nature dislikes the flavour
        return GetFlavorRelationByPersonality(GetMonData(mon, MON_DATA_PERSONALITY), GetItemSecondaryId(item)) >= 0;
    case HOLD_EFFECT_ATTACK_UP:      // Liechi
        return KnowsDamagingMoveOfCategory(mon, DAMAGE_CATEGORY_PHYSICAL);
    case HOLD_EFFECT_SP_ATTACK_UP:   // Petaya
        return KnowsDamagingMoveOfCategory(mon, DAMAGE_CATEGORY_SPECIAL);
    case HOLD_EFFECT_RESIST_BERRY:
    {
        enum Type type = GetItemHoldEffectParam(item);
        if (type == TYPE_NORMAL) // Chilan halves any Normal hit: everyone but those it can't touch
            return TypeMultiplierOnMon(mon, type) > UQ_4_12(0.0);
        return TypeMultiplierOnMon(mon, type) > UQ_4_12(1.0);
    }
    default: // Oran, Sitrus, Leppa, Lum, Enigma, Jaboca, Rowap, Kee, Maranga, Ganlon, Apicot, Salac, Lansat, Starf, Micle, Custap
        return TRUE;
    }
}

bool32 JadeBagParty_IsMonRelevant(struct Pokemon *mon, u32 pocket, enum Item item)
{
    if (item == ITEM_NONE || GetMonData(mon, MON_DATA_IS_EGG))
        return FALSE;

    switch (pocket)
    {
    case POCKET_TM_HM:
    {
        enum Move move;
        if (GetItemPocket(item) != POCKET_TM_HM)
            return FALSE;
        move = ItemIdToBattleMoveId(item);
        // A Pokémon that already knows the move is grey too (user, G21-a): there is nothing to teach it.
        return CanLearnTeachableMove(GetMonData(mon, MON_DATA_SPECIES), move) && !MonKnowsMove(mon, move);
    }
    case POCKET_BERRIES:
        return IsBerryRelevant(mon, item);
    default:
        return FALSE;
    }
}

static u32 ColourToGreyIndex(u16 colour)
{
    u32 r = colour & 0x1F, g = (colour >> 5) & 0x1F, b = (colour >> 10) & 0x1F;
    u32 lum = (r * 77 + g * 150 + b * 29) >> 8; // 0..31
    return 1 + lum * 14 / 31;                  // 1..15
}

static void BuildGreyPalette(u16 *pal)
{
    u32 k;
    pal[0] = 0;
    // A dim, low-contrast ramp: the icon reads as greyed out, not as a black-and-white photo.
    for (k = 1; k < 16; k++)
    {
        u32 v = 10 + (k - 1) * 15 / 14; // 10..25 of 31
        pal[k] = RGB(v, v, v);
    }
}

static void BuildGreyTiles(u8 *dst, const u8 *compressed, const u16 *iconPal)
{
    u8 map[16];
    u32 i;

    map[0] = 0;
    for (i = 1; i < 16; i++)
        map[i] = ColourToGreyIndex(iconPal[i]);

    for (i = 0; i < ICON_FRAMES; i++)
        RlFastUncomp(compressed, dst + i * ICON_FRAME_SIZE, i, ICON_FRAME_SIZE);

    for (i = 0; i < ICON_FRAME_SIZE * ICON_FRAMES; i++)
        dst[i] = map[dst[i] & 0xF] | (map[dst[i] >> 4] << 4);
}

static void SetIconState(u32 slot, u32 state)
{
    struct Sprite *sprite = &gSprites[sBagParty->spriteIds[slot]];

    if (sBagParty->state[slot] == state)
        return;
    sBagParty->state[slot] = state;

    if (state == ICON_STATE_COLOUR)
    {
        sprite->images = sBagParty->colourImages[slot];
        sprite->compressedFast = TRUE;
        sprite->oam.paletteNum = sBagParty->colourPalNum[slot];
        sprite->callback = SpriteCB_MonIcon;
    }
    else
    {
        sprite->images = (const void *)sBagParty->greyTiles[slot];
        sprite->compressedFast = FALSE;
        sprite->oam.paletteNum = sBagParty->greyPalNum;
        sprite->callback = SpriteCallbackDummy;
    }
    sprite->animCmdIndex = 0;
    sprite->animDelayCounter = 0;
    UpdateMonIconFrame(sprite); // shows frame 0 now; grey icons stay on it
}

static void SetShown(bool32 shown)
{
    u32 i;
    for (i = 0; i < sBagParty->count; i++)
        gSprites[sBagParty->spriteIds[i]].invisible = !shown;
    sBagParty->shown = shown;
}

static void SetBoxCleared(bool32 cleared)
{
    u16 *tilemap = GetBgTilemapBuffer(BOX_BG);
    u32 x, y;

    if (sBagParty->boxCleared == cleared)
        return;
    sBagParty->boxCleared = cleared;
    for (y = 0; y < BOX_HEIGHT; y++)
    {
        for (x = 0; x < BOX_WIDTH; x++)
        {
            u16 *entry = &tilemap[(BOX_TOP + y) * 32 + BOX_LEFT + x];
            if (!cleared)
                *entry = sBagParty->savedBox[y * BOX_WIDTH + x];
            else if (y == BOX_HEIGHT - 1)
                *entry = TILE_DESC_TOP;
            else
                *entry = TILE_STRIPES;
        }
    }
    ScheduleBgCopyTilemapToVram(BOX_BG);
}

void JadeBagParty_Create(u32 pocket, enum Item item)
{
    u16 *tilemap = GetBgTilemapBuffer(BOX_BG);
    u32 i, x, y;

    // A path that left the bag without JadeBagParty_Destroy has had its sprites reset with the screen.
    TRY_FREE_AND_SET_NULL(sBagParty);
    sBagParty = AllocZeroed(sizeof(*sBagParty));
    if (sBagParty == NULL)
        return;

    for (y = 0; y < BOX_HEIGHT; y++)
        for (x = 0; x < BOX_WIDTH; x++)
            sBagParty->savedBox[y * BOX_WIDTH + x] = tilemap[(BOX_TOP + y) * 32 + BOX_LEFT + x];

    LoadMonIconPalettes();
    BuildGreyPalette(sBagParty->greyPal);
    {
        struct SpritePalette greyPalette = {sBagParty->greyPal, TAG_JADE_BAG_GREY_PAL};
        sBagParty->greyPalNum = LoadSpritePalette(&greyPalette);
    }

    sBagParty->count = gPartiesCount[B_TRAINER_PLAYER];
    for (i = 0; i < sBagParty->count; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        u32 personality = GetMonData(mon, MON_DATA_PERSONALITY);
        bool32 isEgg = GetMonData(mon, MON_DATA_IS_EGG);
        u8 spriteId = CreateMonIconIsEgg(species, SpriteCB_MonIcon,
                                         GRID_X0 + (i % GRID_COLUMNS) * GRID_STEP,
                                         GRID_Y0 + (i / GRID_COLUMNS) * GRID_STEP,
                                         0, personality, isEgg);
        struct Sprite *sprite = &gSprites[spriteId];
        u32 palIndex = GetSpritePaletteTagByPaletteNum(sprite->oam.paletteNum) - POKE_ICON_BASE_PAL_TAG;

        sprite->animNum = 1; // the party menu's steady wiggle
        sprite->oam.priority = 1;
        sprite->invisible = TRUE;
        sBagParty->spriteIds[i] = spriteId;
        sBagParty->colourImages[i] = sprite->images;
        sBagParty->colourPalNum[i] = sprite->oam.paletteNum;
        sBagParty->state[i] = ICON_STATE_COLOUR;
        BuildGreyTiles(sBagParty->greyTiles[i], (const u8 *)sprite->images, gMonIconPaletteTable[palIndex].data);
    }

    JadeBagParty_OnPocketSwitch(pocket);
    JadeBagParty_Update(pocket, item);
}

void JadeBagParty_OnPocketSwitch(u32 newPocket)
{
    if (sBagParty == NULL)
        return;
    // The icons come back when the new pocket's list sets its cursor (JadeBagParty_Update).
    SetShown(FALSE);
    SetBoxCleared(JadeBagParty_IsPanelPocket(newPocket));
}

void JadeBagParty_Update(u32 pocket, enum Item item)
{
    u32 i;

    if (sBagParty == NULL)
        return;
    if (!JadeBagParty_IsPanelPocket(pocket))
    {
        SetShown(FALSE);
        return;
    }
    for (i = 0; i < sBagParty->count; i++)
    {
        bool32 relevant = JadeBagParty_IsMonRelevant(&gParties[B_TRAINER_PLAYER][i], pocket, item);
        SetIconState(i, relevant ? ICON_STATE_COLOUR : ICON_STATE_GREY);
    }
    SetShown(TRUE);
}

void JadeBagParty_Destroy(void)
{
    // The bag resets every sprite and sprite palette before it frees its memory (Task_CloseBagMenu), so only
    // the RAM is left to free here.
    TRY_FREE_AND_SET_NULL(sBagParty);
}
