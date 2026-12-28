// Project Jade goal 13: soaring (ORAS style). See include/jade_soar.h and jade/docs/flows/60-soaring.md.
//
// The soaring map is Hoenn shrunk to 1/4 (one metatile = 4 pixels), made by jade/tools/soarmap.py --export:
// for each season graphics/jade_soar/tiles_*.bin (unique 4bpp tiles), map_*.bin (one u32 per 8x8 cell: tile, flips,
// palette) and palettes_*.bin (15 BG palettes), and bounds.bin (one bit per metatile: may the rider fly there?). The map is
// far bigger than VRAM, so BG1 is a 32x32 ring: every cell of the ring owns one VRAM tile slot, and a cell's
// tile is copied in when it scrolls into view.

#include "global.h"
#include "bg.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "follower_npc.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "jade_season.h"
#include "jade_soar.h"
#include "main.h"
#include "malloc.h"
#include "map_name_popup.h"
#include "menu.h"
#include "overworld.h"
#include "region_map.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "roamer.h"
#include "scanline_effect.h"
#include "script_pokemon_util.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/jade_soar.h"
#include "constants/field_effects.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

struct JadeSoarSpot
{
    s16 x, y;               // soaring-map pixels
    u8 kind;                // JADE_SOAR_SPOT_*
    u16 flag;               // visited
    u16 needs;              // a hidden place nobody has told of yet: not there at all until this flag is set (0: none)
    u16 landMap;            // MAP_* constant
    s16 landX, landY;
    const u8 *name;
};

struct JadeSoarMapPos
{
    u16 map;
    s16 x, y;               // metatiles
};

struct JadeSoarStretch
{
    u16 map;
    bool8 isRow;            // rows, else columns
    s16 at, n;              // n > 0: put in before `at`; n < 0: taken out from `at` on
};

struct JadeSoarRouteFlag
{
    u16 map;
    u16 flag;
};

#include "data/jade_soar_spots.h"

static const u32 sSoarTiles_Spring[] = INCBIN_U32("graphics/jade_soar/tiles_spring.bin");
static const u32 sSoarMap_Spring[] = INCBIN_U32("graphics/jade_soar/map_spring.bin");
static const u16 sSoarPalettes_Spring[] = INCBIN_U16("graphics/jade_soar/palettes_spring.bin");
static const u32 sSoarTiles_Summer[] = INCBIN_U32("graphics/jade_soar/tiles_summer.bin");
static const u32 sSoarMap_Summer[] = INCBIN_U32("graphics/jade_soar/map_summer.bin");
static const u16 sSoarPalettes_Summer[] = INCBIN_U16("graphics/jade_soar/palettes_summer.bin");
static const u32 sSoarTiles_Autumn[] = INCBIN_U32("graphics/jade_soar/tiles_autumn.bin");
static const u32 sSoarMap_Autumn[] = INCBIN_U32("graphics/jade_soar/map_autumn.bin");
static const u16 sSoarPalettes_Autumn[] = INCBIN_U16("graphics/jade_soar/palettes_autumn.bin");
static const u32 sSoarTiles_Winter[] = INCBIN_U32("graphics/jade_soar/tiles_winter.bin");
static const u32 sSoarMap_Winter[] = INCBIN_U32("graphics/jade_soar/map_winter.bin");
static const u16 sSoarPalettes_Winter[] = INCBIN_U16("graphics/jade_soar/palettes_winter.bin");
// The floating island over the hidden coast (G25-k), once its shadow was found: four 64x64 sprites and a palette per season
static const u32 sSkyIsleGfx[] = INCBIN_U32("graphics/jade_soar/sky_isle.bin");
static const u16 sSkyIslePalettes[] = INCBIN_U16("graphics/jade_soar/sky_isle_palettes.bin");
static const u8 sSoarBounds[] = INCBIN_U8("graphics/jade_soar/bounds.bin");

struct SoarPicture
{
    const u32 *tiles;
    const u32 *map;
    const u16 *palettes;
    u32 numTiles;
};

#define SOAR_PICTURE(name) {sSoarTiles_##name, sSoarMap_##name, sSoarPalettes_##name, sizeof(sSoarTiles_##name) / TILE_SIZE_4BPP}

static const struct SoarPicture sSoarPictures[JADE_SEASON_COUNT] = // goal 27
{
    [JADE_SPRING] = SOAR_PICTURE(Spring),
    [JADE_SUMMER] = SOAR_PICTURE(Summer),
    [JADE_AUTUMN] = SOAR_PICTURE(Autumn),
    [JADE_WINTER] = SOAR_PICTURE(Winter),
};

extern const u32 gObjectEventPic_Latios[];
extern const u32 gObjectEventPic_Latias[];
extern const u32 gObjectEventPic_BrendanSurfing[];
extern const u32 gObjectEventPic_MaySurfing[];
extern const u16 gObjectEventPal_Brendan[];
extern const u16 gObjectEventPal_May[];

#define MAP_PX_W (JADE_SOAR_MAP_WIDTH * 8)
#define MAP_PX_H (JADE_SOAR_MAP_HEIGHT * 8)
#define RING 32                                  // BG1 is a 32x32 tile ring
#define SPOT_RADIUS 14                           // pixels: "over" a marked place
#define HIDDEN_RADIUS 48                         // the same for a hidden place (G25-g): it has no marker to aim at
#define NUM_MARKERS 24
#define SPEED_NORMAL 32                          // 1/16 pixel per frame: 2 px
#define SPEED_FAST 64                            // R held (ORAS: shoulder buttons speed up / slow down)
#define SPEED_SLOW 16                            // L held

// The soaring theme (user, 2026-12-14: soaring has its own music). Landing gives the map its own music back
// (FieldCallback_FlyIntoMap). User's pick: the Route 119 / sea routes theme.
#define SOAR_MUSIC MUS_ROUTE119

// The Lati partner and the roaming one (user, 2026-12-14: Lv30, as in ORAS). data/scripts/jade_soar.inc gives 30 too.
#define JADE_LATI_LEVEL 30

#define TAG_MOUNT  0x7A10
#define TAG_RIDER  0x7A11
#define TAG_MARKER 0x7A12
#define TAG_SKY_ISLE 0x7A13
#define SKY_ISLE_SIZE (128 * 128 / 2) // bytes of one season's picture

enum {
    WIN_NAME,
    WIN_LAND,
};

enum {
    SOAR_FADE_IN,
    SOAR_FLY,
    SOAR_LAND_FADE,
};

struct SoarState
{
    const struct SoarPicture *picture; // the season the map below was drawn in
    s32 x, y;                    // rider, 1/16 pixel
    s32 camX, camY;              // camera, pixels
    u32 slotCell[RING * RING];   // which cell each ring slot holds (y * width + x + 1, 0 = none)
    u8 dir;                      // 0 down, 1 up, 2 left, 3 right
    u8 state;
    u16 timer;
    s16 spotUnder;
    bool8 nameShown, landShown;
    s16 landSpot;
    u8 mountSpriteId, riderSpriteId;
    u8 skyIsleSpriteIds[4];
    u8 markerSpriteIds[NUM_MARKERS];
    u32 mountGfx[6 * 32 * 32 / 8];  // 6 frames of 32x32 4bpp
    u32 markerGfx[4 * 8];
};

static EWRAM_DATA struct SoarState *sSoar = NULL;

static const struct BgTemplate sSoarBgTemplates[] =
{
    {
        .bg = 0,                 // text windows
        .charBaseIndex = 2,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
    },
    {
        .bg = 1,                 // the map ring
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
    },
};

// The plates look like the map name pop-up of the place under the rider (MapNamePopUp_DrawThemedPlate): the
// name where the field's pop-up sits, "A Land" in the bottom-right corner; the frame round each takes one tile
// all round, from the 30 frame tiles at FRAME_TILE.
#define FRAME_TILE 0x40

static const struct WindowTemplate sSoarWindowTemplates[] =
{
    [WIN_NAME] = {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 1,
        .width = 10,
        .height = 3,
        .paletteNum = 15,
        .baseBlock = 0x01,
    },
    [WIN_LAND] = {
        .bg = 0,
        .tilemapLeft = 23,
        .tilemapTop = 16,
        .width = 6,
        .height = 3,
        .paletteNum = 15,
        .baseBlock = 0x01 + 10 * 3,
    },
    DUMMY_WIN_TEMPLATE
};

// as the field pop-up prints: the font's own colours on the theme palette, no background
static const u8 sTextColors[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};
static const u8 sText_Land[] = _("{A_BUTTON} Land");
static const u8 sText_Secret[] = _("???");

static const struct OamData sOam32x32 =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 1,
};

static const struct OamData sOam64x64 =
{
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 1,
};

static const struct OamData sOam8x8 =
{
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 1,
};

static const struct SpriteTemplate sMountTemplate =
{
    .tileTag = TAG_MOUNT,
    .paletteTag = TAG_MOUNT,
    .oam = &sOam32x32,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sRiderTemplate =
{
    .tileTag = TAG_RIDER,
    .paletteTag = TAG_RIDER,
    .oam = &sOam32x32,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sMarkerTemplate =
{
    .tileTag = TAG_MARKER,
    .paletteTag = TAG_MARKER,
    .oam = &sOam8x8,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSkyIsleTemplate =
{
    .tileTag = TAG_SKY_ISLE,
    .paletteTag = TAG_SKY_ISLE,
    .oam = &sOam64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

// marker colours: 1 outline, 2 town, 3 route, 4 special, 5 not visited
static const u16 sMarkerPalette[16] =
{
    RGB(0, 0, 0), RGB(2, 2, 3), RGB(31, 10, 10), RGB(31, 31, 31), RGB(9, 21, 31), RGB(14, 14, 14),
};

static void CB2_JadeSoar(void);
static void VBlankCB_JadeSoar(void);

// ------------------------------------------------------------------ data lookups
bool32 JadeSoar_IsInsideBounds(s32 px, s32 py)
{
    s32 mx = px / JADE_SOAR_PX_PER_METATILE, my = py / JADE_SOAR_PX_PER_METATILE;
    u32 i;

    if (px < 0 || py < 0 || mx >= JADE_SOAR_WORLD_WIDTH || my >= JADE_SOAR_WORLD_HEIGHT)
        return FALSE;
    i = my * JADE_SOAR_WORLD_WIDTH + mx;
    return (sSoarBounds[i >> 3] >> (i & 7)) & 1;
}

bool32 JadeSoar_IsPictureComplete(enum JadeSeason season)
{
    const struct SoarPicture *picture = &sSoarPictures[season];

    for (u32 i = 0; i < JADE_SOAR_MAP_WIDTH * JADE_SOAR_MAP_HEIGHT; i++)
    {
        if ((picture->map[i] & 0xFFFF) >= picture->numTiles || picture->map[i] >> 20 >= JADE_SOAR_NUM_PALS)
            return FALSE;
    }
    return TRUE;
}

u32 JadeSoar_NumSpots(void)
{
    return ARRAY_COUNT(sJadeSoarSpots);
}

static bool32 IsSpotKnown(s32 spot)
{
    return sJadeSoarSpots[spot].needs == 0 || FlagGet(sJadeSoarSpots[spot].needs) || FlagGet(sJadeSoarSpots[spot].flag);
}

// The floating island's landing, or -1 while nobody has found its shadow: then there is no island in the sky either.
s32 JadeSoar_GetSkyIsleSpot(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sJadeSoarSpots); i++)
    {
        if (sJadeSoarSpots[i].landMap == MAP_LITTLEROOT_SLATEPORT_SKY_ISLAND)
            return IsSpotKnown(i) ? (s32)i : -1;
    }
    return -1;
}

s32 JadeSoar_SpotAt(s32 px, s32 py)
{
    s32 best = -1, bestDist = HIDDEN_RADIUS * HIDDEN_RADIUS + 1;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sJadeSoarSpots); i++)
    {
        s32 dx = sJadeSoarSpots[i].x - px, dy = sJadeSoarSpots[i].y - py;
        s32 d = dx * dx + dy * dy;
        if (d < bestDist && IsSpotKnown(i) && (d <= SPOT_RADIUS * SPOT_RADIUS || sJadeSoarSpots[i].kind == JADE_SOAR_SPOT_HIDDEN))
        {
            best = i;
            bestDist = d;
        }
    }
    return best;
}

bool32 JadeSoar_IsSpotLandable(s32 spot)
{
    if (spot < 0 || spot >= (s32)ARRAY_COUNT(sJadeSoarSpots) || !IsSpotKnown(spot))
        return FALSE;
    return FlagGet(sJadeSoarSpots[spot].flag) || sJadeSoarSpots[spot].kind == JADE_SOAR_SPOT_HIDDEN;
}

// A hidden place (G25-g) has no marker and only "???" on its sign until the player has been there.
bool32 JadeSoar_IsSpotSecret(s32 spot)
{
    return sJadeSoarSpots[spot].kind == JADE_SOAR_SPOT_HIDDEN && !FlagGet(sJadeSoarSpots[spot].flag);
}

void JadeSoar_GetSpotPos(s32 spot, s32 *px, s32 *py)
{
    *px = sJadeSoarSpots[spot].x;
    *py = sJadeSoarSpots[spot].y;
}

void JadeSoar_GetSpotLand(s32 spot, u16 *map, s32 *x, s32 *y)
{
    *map = sJadeSoarSpots[spot].landMap;
    *x = sJadeSoarSpots[spot].landX;
    *y = sJadeSoarSpots[spot].landY;
}

// The map editor's added rows and columns aren't on the soaring map (G25-b): from map coordinates to the tile it
// draws. On an added one that is the last tile before it. soarmap.py's drawn() is the same sum.
void JadeSoar_GetDrawnPos(u16 map, s32 *x, s32 *y)
{
    u32 i;

    for (i = 0; sJadeSoarStretches[i].map != MAP_UNDEFINED; i++)
    {
        s32 at = sJadeSoarStretches[i].at, n = sJadeSoarStretches[i].n;
        s32 *v = sJadeSoarStretches[i].isRow ? y : x;

        if (sJadeSoarStretches[i].map != map || *v < at)
            continue;
        if (n < 0 || *v >= at + n)
            *v -= n;
        else
            *v = max(at - 1, 0);
    }
}

void JadeSoar_GetStartPos(s32 *px, s32 *py)
{
    u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sJadeSoarMapPos); i++)
    {
        if (sJadeSoarMapPos[i].map == here)
        {
            JadeSoar_GetDrawnPos(here, &x, &y);
            *px = (sJadeSoarMapPos[i].x + x) * JADE_SOAR_PX_PER_METATILE + 2;
            *py = (sJadeSoarMapPos[i].y + y) * JADE_SOAR_PX_PER_METATILE + 2;
            return;
        }
    }
    // A map made in the map editor: over the spot it is entered from.
    for (i = 0; sJadeSoarHiddenPos[i].map != MAP_UNDEFINED; i++)
    {
        if (sJadeSoarHiddenPos[i].map == here)
        {
            *px = sJadeSoarHiddenPos[i].x * JADE_SOAR_PX_PER_METATILE + 2;
            *py = sJadeSoarHiddenPos[i].y * JADE_SOAR_PX_PER_METATILE + 2;
            return;
        }
    }
    // A place that isn't drawn on the map (Sootopolis inside its crater, for one): its marked spot.
    for (i = 0; i < ARRAY_COUNT(sJadeSoarSpots); i++)
    {
        if (sJadeSoarSpots[i].landMap == here)
        {
            *px = sJadeSoarSpots[i].x;
            *py = sJadeSoarSpots[i].y;
            return;
        }
    }
    *px = sJadeSoarSpots[0].x;  // Littleroot Town
    *py = sJadeSoarSpots[0].y;
}

void JadeSoar_OnMapLoaded(void)
{
    u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sJadeSoarRouteFlags); i++)
    {
        if (sJadeSoarRouteFlags[i].map == here)
        {
            FlagSet(sJadeSoarRouteFlags[i].flag);
            return;
        }
    }
}

bool32 JadeSoar_LatiChoicePending(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SOUTHERN_ISLAND_INTERIOR)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SOUTHERN_ISLAND_INTERIOR)
        && FlagGet(FLAG_JADE_LATI_SCENE) && !FlagGet(FLAG_JADE_LATI_CHOSEN);
}

bool32 JadeSoar_CanUseHere(void)
{
    return Overworld_MapTypeAllowsTeleportAndFly(gMapHeader.mapType);
}

// ------------------------------------------------------------------ the partner
// The partner is the Lati the player chose on Southern Island (FLAG_JADE_PARTNER_LATIAS), never one picked by the
// player's gender (user, 2026-12-14). It is looked for in the party (the take-off shows it from its slot), then
// the PC, for its shininess. A save without a recorded choice uses the first Lati in the party, else Latios.
static u16 GetPartner(u32 *slot, bool32 *shiny)
{
    u32 i, box;
    bool32 chosen = FlagGet(FLAG_JADE_LATI_CHOSEN);
    u16 partner = FlagGet(FLAG_JADE_PARTNER_LATIAS) ? SPECIES_LATIAS : SPECIES_LATIOS;

    for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        u16 species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG);
        if (species == partner || (!chosen && (species == SPECIES_LATIOS || species == SPECIES_LATIAS)))
        {
            *slot = i;
            *shiny = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_SHINY);
            return species;
        }
    }
    *slot = PARTY_SIZE;
    *shiny = FALSE;
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (i = 0; i < IN_BOX_COUNT; i++)
        {
            if (GetBoxMonDataAt(box, i, MON_DATA_SPECIES) == partner)
            {
                *shiny = GetBoxMonDataAt(box, i, MON_DATA_IS_SHINY);
                return partner;
            }
        }
    }
    return partner;
}

u16 JadeSoar_GetPartnerSpecies(void)
{
    u32 slot;
    bool32 shiny;
    return GetPartner(&slot, &shiny);
}

// `jade.py play --soar` (debug.inc, Debug_EventScript_JadeSoarTest): a Lv50 Latios in the last party slot.
void JadeSoar_DebugPartnerInParty(void)
{
    ZeroMonData(&gParties[B_TRAINER_PLAYER][PARTY_SIZE - 1]);
    CalculatePlayerPartyCount();
    ScriptGiveMon(SPECIES_LATIOS, 50, ITEM_NONE);
}

// ------------------------------------------------------------------ take off (field)
#define tState data[0]

static void Task_JadeSoarTakeOff(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->tState)
    {
    case 0:
        if (PlayerHasFollowerNPC())
        {
            FollowerNPCWalkIntoPlayerForLeaveMap();
            task->tState = 1;
        }
        else
        {
            task->tState = 2;
        }
        break;
    case 1:
        if (ObjectEventClearHeldMovementIfFinished(&gObjectEvents[GetFollowerNPCObjectId()]))
        {
            FollowerNPCHideForLeaveMap(&gObjectEvents[GetFollowerNPCObjectId()]);
            task->tState = 2;
        }
        break;
    case 2:
    {
        u32 slot;
        bool32 shiny;
        GetPartner(&slot, &shiny);
        // Fly's take-off: the partner comes out of its Ball if it's in the party.
        gSkipShowMonAnim = (slot >= PARTY_SIZE);
        gFieldEffectArguments[0] = slot < PARTY_SIZE ? slot : 0;
        FieldEffectStart(FLDEFF_USE_FLY);
        task->tState = 3;
        break;
    }
    case 3:
        // The take-off ends on a black screen (WarpFadeOutScreen).
        if (!FieldEffectActiveListContains(FLDEFF_USE_FLY))
        {
            gSkipShowMonAnim = FALSE;
            CleanupOverworldWindowsAndTilemaps();
            SetMainCallback2(CB2_JadeSoar);
            DestroyTask(taskId);
        }
        break;
    }
}

#undef tState

void JadeSoar_StartFromField(void)
{
    LockPlayerFieldControls();
    FreezeObjectEvents();
    CreateTask(Task_JadeSoarTakeOff, 0);
}

// ------------------------------------------------------------------ the map ring
static void LoadCell(s32 tx, s32 ty)
{
    u32 slot = (ty & (RING - 1)) * RING + (tx & (RING - 1));
    u32 key = ty * JADE_SOAR_MAP_WIDTH + tx + 1;
    u32 cell;
    u16 entry;

    if (sSoar->slotCell[slot] == key)
        return;
    sSoar->slotCell[slot] = key;
    if (tx < 0 || ty < 0 || tx >= JADE_SOAR_MAP_WIDTH || ty >= JADE_SOAR_MAP_HEIGHT)
        cell = 0;
    else
        cell = sSoar->picture->map[ty * JADE_SOAR_MAP_WIDTH + tx];
    CpuFastCopy(&sSoar->picture->tiles[(cell & 0xFFFF) * 8], (void *)(BG_CHAR_ADDR(0) + slot * 32), 32);
    entry = slot | ((cell >> 16) & 1) << 10 | ((cell >> 17) & 1) << 11 | ((cell >> 20) & 0xF) << 12;
    ((u16 *)BG_SCREEN_ADDR(31))[slot] = entry;
}

static void LoadVisibleCells(void)
{
    s32 tx0 = sSoar->camX >> 3, ty0 = sSoar->camY >> 3;
    s32 tx, ty;

    for (ty = ty0; ty <= ty0 + 20; ty++)
        for (tx = tx0; tx <= tx0 + 30; tx++)
            LoadCell(tx, ty);
}

static void UpdateCamera(void)
{
    s32 px = sSoar->x >> 4, py = sSoar->y >> 4;

    sSoar->camX = min(max(px - DISPLAY_WIDTH / 2, 0), MAP_PX_W - DISPLAY_WIDTH);
    sSoar->camY = min(max(py - DISPLAY_HEIGHT / 2, 0), MAP_PX_H - DISPLAY_HEIGHT);
    SetGpuReg(REG_OFFSET_BG1HOFS, sSoar->camX & 0x1FF);
    SetGpuReg(REG_OFFSET_BG1VOFS, sSoar->camY & 0x1FF);
}

// ------------------------------------------------------------------ sprites
static void MakeMarkerGfx(void)
{
    // four 8x8 tiles: a 7x7 square with a dark outline, filled with colour 2, 3, 4 or 5
    u32 t, x, y;

    for (t = 0; t < 4; t++)
    {
        for (y = 0; y < 8; y++)
        {
            u32 row = 0;
            for (x = 0; x < 7 && y < 7; x++)
            {
                u32 c = (x == 0 || x == 6 || y == 0 || y == 6) ? 1 : 2 + t;
                row |= c << (4 * x);
            }
            sSoar->markerGfx[t * 8 + y] = row;
        }
    }
}

// Pokémon overworld pics are INCGFX_COMP: with OW_GFX_COMPRESS == OGC_FAST that is the per-frame ".rlfast"
// format (sprite.c decodes it the same way), with OGC_SMALL a headered ".smol", with OGC_NONE plain 4bpp.
static void LoadMountGfx(const u32 *pic)
{
    u32 i, frames, frameSize;

    if (IsCompressedData(pic))
    {
        DecompressDataWithHeaderWram(pic, sSoar->mountGfx);
    }
    else if (OW_GFX_COMPRESS == OGC_FAST)
    {
        frameSize = GetRlFastUncompSize((const u8 *)pic);
        frames = GetRlFastUncompFrames((const u8 *)pic);
        if (frameSize * frames > sizeof(sSoar->mountGfx))
            frames = sizeof(sSoar->mountGfx) / frameSize;
        for (i = 0; i < frames; i++)
            RlFastUncomp((const u8 *)pic, (u8 *)sSoar->mountGfx + i * frameSize, i, frameSize);
    }
    else
    {
        CpuCopy16(pic, sSoar->mountGfx, sizeof(sSoar->mountGfx));
    }
}

static void CreateSprites(void)
{
    u32 slot, i;
    bool32 shiny;
    u16 partner = GetPartner(&slot, &shiny);
    struct SpriteSheet sheet;
    struct SpritePalette pal;

    LoadMountGfx(partner == SPECIES_LATIAS ? gObjectEventPic_Latias : gObjectEventPic_Latios);
    sheet = (struct SpriteSheet){sSoar->mountGfx, sizeof(sSoar->mountGfx), TAG_MOUNT};
    LoadSpriteSheet(&sheet);
    pal = (struct SpritePalette){shiny ? gSpeciesInfo[partner].overworldShinyPalette : gSpeciesInfo[partner].overworldPalette, TAG_MOUNT};
    LoadSpritePalette(&pal);

    if (gSaveBlock2Ptr->playerGender == MALE)
    {
        sheet = (struct SpriteSheet){gObjectEventPic_BrendanSurfing, 6 * 32 * 32 / 2, TAG_RIDER};
        pal = (struct SpritePalette){gObjectEventPal_Brendan, TAG_RIDER};
    }
    else
    {
        sheet = (struct SpriteSheet){gObjectEventPic_MaySurfing, 6 * 32 * 32 / 2, TAG_RIDER};
        pal = (struct SpritePalette){gObjectEventPal_May, TAG_RIDER};
    }
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&pal);

    MakeMarkerGfx();
    sheet = (struct SpriteSheet){sSoar->markerGfx, sizeof(sSoar->markerGfx), TAG_MARKER};
    LoadSpriteSheet(&sheet);
    pal = (struct SpritePalette){sMarkerPalette, TAG_MARKER};
    LoadSpritePalette(&pal);

    sSoar->mountSpriteId = CreateSprite(&sMountTemplate, 0, 0, 2);
    sSoar->riderSpriteId = CreateSprite(&sRiderTemplate, 0, 0, 1);
    for (i = 0; i < NUM_MARKERS; i++)
    {
        sSoar->markerSpriteIds[i] = CreateSprite(&sMarkerTemplate, 0, 0, 3);
        gSprites[sSoar->markerSpriteIds[i]].invisible = TRUE;
    }

    sSoar->skyIsleSpriteIds[0] = MAX_SPRITES;
    if (JadeSoar_GetSkyIsleSpot() >= 0)
    {
        enum JadeSeason season = JadeSeason_GetShown();

        sheet = (struct SpriteSheet){&sSkyIsleGfx[season * SKY_ISLE_SIZE / sizeof(u32)], SKY_ISLE_SIZE, TAG_SKY_ISLE};
        LoadSpriteSheet(&sheet);
        pal = (struct SpritePalette){&sSkyIslePalettes[season * 16], TAG_SKY_ISLE};
        LoadSpritePalette(&pal);
        for (i = 0; i < ARRAY_COUNT(sSoar->skyIsleSpriteIds); i++)
        {
            sSoar->skyIsleSpriteIds[i] = CreateSprite(&sSkyIsleTemplate, 0, 0, 4);
            gSprites[sSoar->skyIsleSpriteIds[i]].oam.tileNum += i * 64;
        }
    }
}

// It floats: a pixel up and down, slower than the wings beat.
static void UpdateSkyIsle(void)
{
    static const s8 sBob[] = {0, 1, 1, 1, 0, -1, -1, -1};
    const struct JadeSoarSpot *spot;

    if (sSoar->skyIsleSpriteIds[0] == MAX_SPRITES)
        return;
    spot = &sJadeSoarSpots[JadeSoar_GetSkyIsleSpot()];
    for (u32 i = 0; i < ARRAY_COUNT(sSoar->skyIsleSpriteIds); i++)
    {
        struct Sprite *part = &gSprites[sSoar->skyIsleSpriteIds[i]];

        part->x = spot->x - sSoar->camX + ((i & 1) ? 32 : -32);
        part->y = spot->y - sSoar->camY + ((i & 2) ? 32 : -32) + sBob[(sSoar->timer >> 4) & 7];
        part->invisible = part->x < -32 || part->y < -32 || part->x > DISPLAY_WIDTH + 32 || part->y > DISPLAY_HEIGHT + 32;
    }
}

static void UpdateSprites(void)
{
    static const u8 sFrameOfDir[] = {0, 2, 4, 4};    // down, up, left, right (left flipped)
    s32 sx = (sSoar->x >> 4) - sSoar->camX, sy = (sSoar->y >> 4) - sSoar->camY;
    u32 frame = sFrameOfDir[sSoar->dir];
    u32 flap = (sSoar->timer >> 3) & 1;
    u32 bob = (sSoar->timer >> 4) & 1;
    struct Sprite *mount = &gSprites[sSoar->mountSpriteId];
    struct Sprite *rider = &gSprites[sSoar->riderSpriteId];
    u32 i, used = 0;

    UpdateSkyIsle();
    mount->oam.tileNum = GetSpriteTileStartByTag(TAG_MOUNT) + (frame + flap) * 16;
    rider->oam.tileNum = GetSpriteTileStartByTag(TAG_RIDER) + frame * 16;
    mount->oam.matrixNum = rider->oam.matrixNum = (sSoar->dir == 3) ? ST_OAM_HFLIP : 0;
    mount->x = rider->x = sx;
    mount->y = sy + 2 - bob;
    rider->y = sy - 8 - bob;

    for (i = 0; i < ARRAY_COUNT(sJadeSoarSpots) && used < NUM_MARKERS; i++)
    {
        s32 mx = sJadeSoarSpots[i].x - sSoar->camX, my = sJadeSoarSpots[i].y - sSoar->camY;
        struct Sprite *marker;
        u32 look;
        if (mx < -8 || my < -8 || mx > DISPLAY_WIDTH + 8 || my > DISPLAY_HEIGHT + 8 || JadeSoar_IsSpotSecret(i))
            continue;
        marker = &gSprites[sSoar->markerSpriteIds[used++]];
        look = sJadeSoarSpots[i].kind == JADE_SOAR_SPOT_HIDDEN ? JADE_SOAR_SPOT_SPECIAL : sJadeSoarSpots[i].kind;
        if (!FlagGet(sJadeSoarSpots[i].flag))
            look = 3;                                                          // grey until visited
        marker->oam.tileNum = GetSpriteTileStartByTag(TAG_MARKER) + look;
        marker->x = mx + 4;
        marker->y = my + 4;
        marker->invisible = FALSE;
    }
    for (; used < NUM_MARKERS; used++)
        gSprites[sSoar->markerSpriteIds[used]].invisible = TRUE;
}

// ------------------------------------------------------------------ windows
static void ShowPlate(u32 win, s32 spot, const u8 *text)
{
    u32 width = sSoarWindowTemplates[win].width * 8;
    u32 font = GetFontIdToFit(text, FONT_NORMAL, 0, width);
    u16 map = sJadeSoarSpots[spot].landMap;
    u8 first[MAP_NAME_BUFFER_LENGTH], second[MAP_NAME_BUFFER_LENGTH];

    MapNamePopUp_DrawThemedPlate(win, Overworld_GetMapHeaderByGroupAndId(map >> 8, map & 0xFF)->regionMapSectionId, FRAME_TILE);
    if (MapNamePopUp_SplitName(text, first, second))
        MapNamePopUp_PrintSplitName(win, first, second, width, sTextColors);
    else
        AddTextPrinterParameterized3(win, font, GetStringCenterAlignXOffset(font, text, width), 3, sTextColors, TEXT_SKIP_DRAW, text);
    CopyWindowToVram(win, COPYWIN_FULL);
}

// Both plates share the frame tiles and palette 15, so both are redrawn whenever the place under the rider
// changes. Whether a place can be landed on doesn't change while soaring.
static void UpdateWindows(void)
{
    s32 spot = JadeSoar_SpotAt(sSoar->x >> 4, sSoar->y >> 4);

    if (spot == sSoar->spotUnder)
        return;
    sSoar->spotUnder = spot;
    sSoar->landShown = JadeSoar_IsSpotLandable(spot);
    if (spot >= 0)
        ShowPlate(WIN_NAME, spot, JadeSoar_IsSpotSecret(spot) ? sText_Secret : sJadeSoarSpots[spot].name);
    else
        MapNamePopUp_ClearThemedPlate(WIN_NAME);
    if (sSoar->landShown)
        ShowPlate(WIN_LAND, spot, sText_Land);
    else
        MapNamePopUp_ClearThemedPlate(WIN_LAND);
}

// ------------------------------------------------------------------ flying
static void Fly(void)
{
    s32 dx = 0, dy = 0, speed = SPEED_NORMAL, nx, ny;
    u16 held = gMain.heldKeys;

    if (held & DPAD_LEFT)
        dx = -1;
    else if (held & DPAD_RIGHT)
        dx = 1;
    if (held & DPAD_UP)
        dy = -1;
    else if (held & DPAD_DOWN)
        dy = 1;
    if (held & R_BUTTON)
        speed = SPEED_FAST;
    else if (held & L_BUTTON)
        speed = SPEED_SLOW;
    if (dx && dy)
        speed = speed * 181 / 256;              // 1/sqrt(2)
    if (dx)
        sSoar->dir = dx < 0 ? 2 : 3;
    else if (dy)
        sSoar->dir = dy < 0 ? 1 : 0;

    nx = sSoar->x + dx * speed;
    ny = sSoar->y + dy * speed;
    // stay inside the flight bounds; slide along their edge
    if (JadeSoar_IsInsideBounds(nx >> 4, ny >> 4))
    {
        sSoar->x = nx;
        sSoar->y = ny;
    }
    else if (dx && JadeSoar_IsInsideBounds(nx >> 4, sSoar->y >> 4))
    {
        sSoar->x = nx;
    }
    else if (dy && JadeSoar_IsInsideBounds(sSoar->x >> 4, ny >> 4))
    {
        sSoar->y = ny;
    }
}

static void FreeSoar(void)
{
    FreeAllWindowBuffers();
    ResetSpriteData();
    FreeAllSpritePalettes();
    TRY_FREE_AND_SET_NULL(sSoar);
}

static void Land(void)
{
    const struct JadeSoarSpot *spot = &sJadeSoarSpots[sSoar->landSpot];
    u16 map = spot->landMap;

    FreeSoar();
    Overworld_ResetStateAfterFly();
    SetWarpDestination(map >> 8, map & 0xFF, WARP_ID_NONE, spot->landX, spot->landY);
    WarpIntoMap();
    SetMainCallback2(CB2_LoadMap);
    SetFieldCallbackFlyIntoMap();  // Fly's landing animation once the map has faded in
}

static void Task_JadeSoar(u8 taskId)
{
    sSoar->timer++;
    switch (sSoar->state)
    {
    case SOAR_FADE_IN:
        if (!gPaletteFade.active)
            sSoar->state = SOAR_FLY;
        break;
    case SOAR_FLY:
        Fly();
        UpdateWindows();
        if (JOY_NEW(A_BUTTON) && sSoar->landShown)
        {
            PlaySE(SE_SELECT);
            sSoar->landSpot = sSoar->spotUnder;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            sSoar->state = SOAR_LAND_FADE;
        }
        break;
    case SOAR_LAND_FADE:
        if (!gPaletteFade.active)
        {
            DestroyTask(taskId);
            Land();
            return;
        }
        break;
    }
    UpdateCamera();
    LoadVisibleCells();
    UpdateSprites();
}

// ------------------------------------------------------------------ screen set-up
static void CB2_JadeSoar_Run(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_JadeSoar(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_JadeSoar(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetGpuReg(REG_OFFSET_BG0HOFS, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS, 0);
        SetGpuReg(REG_OFFSET_BG1HOFS, 0);
        SetGpuReg(REG_OFFSET_BG1VOFS, 0);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        sSoar = AllocZeroed(sizeof(*sSoar));
        if (sSoar == NULL)
        {
            SetMainCallback2(CB2_ReturnToField);
            return;
        }
        sSoar->picture = &sSoarPictures[JadeSeason_GetShown()]; // as the ground the player took off from
        ResetPaletteFade();
        ResetSpriteData();
        FreeSpriteTileRanges();
        FreeAllSpritePalettes();
        ResetTasks();
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 1:
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sSoarBgTemplates, ARRAY_COUNT(sSoarBgTemplates));
        InitWindows(sSoarWindowTemplates);
        DeactivateAllTextPrinters();
        CpuFill16(0, (void *)BG_SCREEN_ADDR(30), BG_SCREEN_SIZE);
        gMain.state++;
        break;
    case 2:
        LoadPalette(sSoar->picture->palettes, BG_PLTT_ID(0), JADE_SOAR_NUM_PALS * PLTT_SIZE_4BPP);
        LoadPalette(gStandardMenuPalette, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        {
            s32 px, py;
            JadeSoar_GetStartPos(&px, &py);
            sSoar->x = px << 4;
            sSoar->y = py << 4;
        }
        sSoar->spotUnder = -1;
        UpdateCamera();
        LoadVisibleCells();
        gMain.state++;
        break;
    case 3:
        CreateSprites();
        UpdateSprites();
        gMain.state++;
        break;
    case 4:
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_JadeSoar);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        ShowBg(0);
        ShowBg(1);
        CreateTask(Task_JadeSoar, 0);
        PlayNewMapMusic(SOAR_MUSIC);
        SetMainCallback2(CB2_JadeSoar_Run);
        break;
    }
}

// special JadeSoar_StartRoamer (data/scripts/jade_soar.inc): the Lati the player didn't choose on Southern Island
// flies off and roams Hoenn (VAR_0x8004 = its species), at the partner's level. Emerald's own roamer after the
// Hall of Fame is skipped once a Lati is chosen (ORAS style, user 2026-12-14). With ROAMER_COUNT 1, an older
// save whose roamer is already out keeps that one.
void JadeSoar_StartRoamer(void)
{
    TryAddRoamer(gSpecialVar_0x8004, JADE_LATI_LEVEL);
}
