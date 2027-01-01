// Project Jade goal 13: soaring (ORAS style). See include/jade_soar.h and jade/docs/flows/60-soaring.md.
//
// The soaring map is Hoenn shrunk to 1/4 (one metatile = 4 pixels), made by jade/tools/soarmap.py --export:
// for each season graphics/jade_soar/tiles_*.bin (unique 4bpp tiles), map_*.bin (one u32 per 8x8 cell: tile, flips,
// palette) and palettes_*.bin (15 BG palettes), and bounds.bin (one bit per metatile: may the rider fly there?). The map is
// far bigger than VRAM, so BG1 is a 32x32 ring: every cell of the ring owns one VRAM tile slot, and a cell's
// tile is copied in when it scrolls into view.

#include "global.h"
#include "jade_journey.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "bg.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "follower_npc.h"
#include "gpu_regs.h"
#include "field_weather.h"
#include "item.h"
#include "international_string_util.h"
#include "jade_lugia.h"
#include "jade_mirage.h"
#include "jade_season.h"
#include "jade_sky_trainers.h"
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
#include "random.h"
#include "roamer.h"
#include "scanline_effect.h"
#include "script_pokemon_util.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "trig.h"
#include "window.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/jade_soar.h"
#include "constants/field_effects.h"
#include "constants/event_objects.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/vars.h"
#include "constants/weather.h"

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

struct JadeSoarMirage      // G13-f
{
    s16 x, y;               // soaring-map pixels: the island's middle
    u8 type;                // JADE_MIRAGE_*
};

#include "data/jade_soar_spots.h"

// G19-r (B1, QUEST_DRAFTS 7c): the Kanto birds circle their landmarks, each in its season, from the first Hall of
// Fame on. The loop's centre is in soaring-map pixels: Shoal Cave's island, New Mauville's dome and the crater above
// Lavaridge. Levels and moves: the user's (Lv60, each with its own move), the rest as `placements apply` picks them.
extern const u32 gObjectEventPic_Articuno[];
extern const u32 gObjectEventPic_Zapdos[];
extern const u32 gObjectEventPic_Moltres[];
extern const u32 gObjectEventPic_HoOh[];

struct JadeSoarBird
{
    const u32 *pic;         // its overworld pic: six 32x32 frames
    u16 species;
    u8 season;
    u8 mapsec;              // its Nuzlocke area (N-11): the sky over the landmark
    s16 x, y;               // the loop's centre, where its shadow circles
    u8 rx, ry;              // the loop's half width and height
    u16 defeatFlag;         // caught, or defeated and not back yet
    u16 heardFlag;          // its cry was heard this season (0: Ho-Oh, whose rainbow shows on every flight it is out)
    u16 moves[MAX_MON_MOVES];
    u8 level;
    bool8 big;              // a 64x64 pic (Ho-Oh) instead of 32x32
};

static const struct JadeSoarBird sJadeSoarBirds[JADE_SOAR_BIRD_COUNT] =
{
    {gObjectEventPic_Articuno, SPECIES_ARTICUNO, JADE_WINTER, MAPSEC_SHOAL_CAVE_SKY, 2862, 470, 48, 30,
     FLAG_JADE_DEFEATED_ARTICUNO, FLAG_JADE_HEARD_ARTICUNO, {MOVE_ICE_BEAM, MOVE_BRAVE_BIRD, MOVE_HAIL, MOVE_CALM_MIND}, JADE_SOAR_BIRD_LEVEL},
    {gObjectEventPic_Zapdos, SPECIES_ZAPDOS, JADE_AUTUMN, MAPSEC_NEW_MAUVILLE_SKY, 1132, 926, 44, 28,
     FLAG_JADE_DEFEATED_ZAPDOS, FLAG_JADE_HEARD_ZAPDOS, {MOVE_AGILITY, MOVE_DISCHARGE, MOVE_RAIN_DANCE, MOVE_HURRICANE}, JADE_SOAR_BIRD_LEVEL},
    {gObjectEventPic_Moltres, SPECIES_MOLTRES, JADE_SUMMER, MAPSEC_MT_CHIMNEY_SKY, 775, 387, 48, 30,
     FLAG_JADE_DEFEATED_MOLTRES, FLAG_JADE_HEARD_MOLTRES, {MOVE_SAFEGUARD, MOVE_AIR_SLASH, MOVE_SUNNY_DAY, MOVE_ERUPTION}, JADE_SOAR_BIRD_LEVEL},
    // G13-m: Ho-Oh, under a rainbow over Mt. Pyre, on the first flight after the player walked in rain while holding the
    // Rainbow Wing (any season). Lv70 like Lugia; moves Claude's, open to change.
    [JADE_SOAR_BIRD_HO_OH] =
    {gObjectEventPic_HoOh, SPECIES_HO_OH, JADE_SEASON_COUNT, MAPSEC_MT_PYRE_SKY, 1962, 706, 60, 34,
     FLAG_JADE_DEFEATED_HO_OH, 0, {MOVE_SACRED_FIRE, MOVE_BRAVE_BIRD, MOVE_RECOVER, MOVE_CALM_MIND}, JADE_SOAR_HO_OH_LEVEL, TRUE},
};

#define BIRD_HEIGHT 22          // pixels the bird flies above its shadow
#define BIG_BIRD_HEIGHT 30      // Ho-Oh, higher
#define BIG_BIRD_TOUCH_X 24
#define BIG_BIRD_TOUCH_Y 18
#define BIRD_PERIOD 512         // frames per loop
#define BIRD_TOUCH_X 14         // pixels: flying into it
#define BIRD_TOUCH_Y 12
#define BIRD_CLEAR 36           // after its battle: no new one until the rider is this far away
#define BIRD_RETURN_BITS ((1 << JADE_SOAR_BIRD_COUNT) - 1) // VAR_JADE_BIRD_RETURN: the birds waiting; the rest, the steps
#define BIRD_STEP_SHIFT JADE_SOAR_BIRD_COUNT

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
// Today's Mirage spot (G13-f): a 128x128 island in four 64x64 sprites, a picture and 16 colours per type and season
// (jade/tools/soar_mirage_gfx.py; type after type, spring to winter in each).
static const u32 sMirageGfx[] = INCBIN_U32("graphics/jade_soar/mirage.bin");
static const u16 sMiragePalettes[] = INCBIN_U16("graphics/jade_soar/mirage_palettes.bin");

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
// The boost (R held while flying): a whoosh and wind streaks streaming past (user, 2026-12-30: "add a boost sound
// effect and light visual effect when boosting on lati when holding R").
#define NUM_STREAKS      8
#define STREAK_LIFE      10
#define STREAK_SPEED     7          // pixels a frame, against the way the rider flies
#define BOOST_SE_GAP     40         // frames before a new boost can whoosh again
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
#define TAG_BIRD     0x7A14
#define TAG_BIRD_SHADOW 0x7A15
#define TAG_RAINBOW  0x7A19 // G13-m
#define TAG_CLOUD    0x7A16
#define TAG_MIRAGE   0x7A17
#define TAG_STREAK   0x7A18
#define TAG_SKY_M    0x7A1A // G13-o: the Sky Trainers
#define TAG_SKY_F    0x7A1B
#define TAG_SKY_PAL  0x7A1C
#define TAG_SKY_PAL_F 0x7A1E
#define TAG_SKY_MOUNT 0x7A1F // + slot of the day: the trainer's ace under them (user, 2027-01-01)
#define TAG_SKY_MOUNT_PAL 0x7A21 // + slot
// G13-o: Sky Trainers. The day's two hover near a route's marker and wait to be flown into (user, 2027-01-01: "both
// never approach themselves"). Distances in soaring-map pixels, from the trainer's middle to the rider's.
#define SKY_HEIGHT         20   // above its shadow
#define SKY_TOUCH_X        12
#define SKY_TOUCH_Y        14
#define SKY_CLEAR          40   // after a refusal: not again until the rider is this far away
#define SKY_POST_DIST      36   // from the route's marker, so landing there doesn't fly into them
#define SKY_FRAME_SIZE     (16 * 32 / 2)
#define SKY_GFX_M          OBJ_EVENT_GFX_MAN_3    // Emerald's Cooltrainers, until the Sky Trainers' own sprites
#define SKY_GFX_F          OBJ_EVENT_GFX_WOMAN_5
#define MIRAGE_RADIUS 28 // pixels from the island's middle: over it (7 metatiles, soarmap.py MIRAGE_RADIUS)
#define SKY_ISLE_SIZE (128 * 128 / 2) // bytes of one season's picture

enum {
    WIN_NAME,
    WIN_LAND,
    WIN_MSG,
};

enum {
    SOAR_FADE_IN,
    SOAR_FLY,
    SOAR_LAND_FADE,
    SOAR_CRY,          // G19-r: "A cry rang out across the sky..."
    SOAR_BIRD_TOUCH,   // flew into the bird: its cry, then the fade to its battle
    SOAR_BIRD_FADE,
    SOAR_CLOUD_TOUCH,  // G13-j: flew into a rustling cloud: a gust, then the fade to its battle
    SOAR_CLOUD_FADE,
    SOAR_SKY_TALK,     // G13-o: flown into a Sky Trainer: its line, then the battle or its refusal
    SOAR_SKY_FADE,
    SOAR_SKY_REWARD,   // back from the battle: its Feathers and Gem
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
    u16 landTimer;               // G19-r: frames into the cry or the bird's encounter
    const u8 *msgText;           // the cry's line, or Lugia's (G19-s)
    s16 spotUnder;
    bool8 nameShown, landShown;
    s16 landSpot;
    u8 mountSpriteId, riderSpriteId;
    u8 skyIsleSpriteIds[4];
    u8 mirageSpriteIds[4];
    s8 mirage;              // today's Mirage spot, or -1
    u8 birdSpriteId, birdShadowSpriteId; // MAX_SPRITES when no bird flies here this season
    u8 cloudSpriteId, cloudShadowSpriteId; // G13-j
    bool8 cloudOut;
    s16 cloudX, cloudY;          // the rustling cloud, soaring-map pixels
    u16 cloudLife;               // frames it has been out
    u16 cloudWait;               // frames until the next one
    s8 bird;                     // sJadeSoarBirds index of the one out, or -1
    bool8 birdClear;             // back from its battle: no new one until the rider has flown off
    u8 markerSpriteIds[NUM_MARKERS];
    u8 streakSpriteIds[NUM_STREAKS];
    u8 streakLife[NUM_STREAKS];
    s8 streakVx[NUM_STREAKS], streakVy[NUM_STREAKS];
    s8 boostDx, boostDy;         // the way the rider boosts, 0 0 when not boosting
    s8 streakDx, streakDy;       // the way the streaks out now stream (they go when the boost turns)
    u8 boostSeWait;
    u32 streakGfx[2 * 4 * 8];   // two 16x16 frames: a streak across, a streak up and down
    u32 mountGfx[6 * 32 * 32 / 8];  // 6 frames of 32x32 4bpp
    u32 markerGfx[4 * 8];
    u32 birdGfx[6 * 64 * 64 / 8];  // 6 frames: 32x32, or 64x64 for Ho-Oh
    u32 rainbowGfx[64 * 32 / 8];   // G13-m: the rainbow over Mt. Pyre, 64x32 4bpp
    u8 rainbowSpriteId;
    // G13-o: today's Sky Trainers, by slot of the day
    struct JadeSkyDay skyDay;
    s16 skyX[JADE_SKY_PER_DAY], skyY[JADE_SKY_PER_DAY];         // where each hovers (its middle)
    u8 skyDir[JADE_SKY_PER_DAY];
    u8 skySpriteIds[JADE_SKY_PER_DAY], skyShadowIds[JADE_SKY_PER_DAY]; // MAX_SPRITES: beaten today
    u8 skyMountIds[JADE_SKY_PER_DAY];    // their ace under them (MAX_SPRITES: no ride sprite for it)
    const struct JadeSkyMount *skyMount[JADE_SKY_PER_DAY];
    bool8 skyClear[JADE_SKY_PER_DAY];    // refused the rider: not again until they have flown off
    s8 skySlot;                          // the one meeting the rider, or -1
};

// Where the rider was when a bird's battle began, to put them back in the air afterwards (G19-r).
static EWRAM_DATA struct {
    s32 x, y;
    u16 timer;
    u8 dir;
    bool8 resume;
    s8 bird;               // the flyer out on that flight (Ho-Oh's rainbow was used up at take-off)
    s8 skyReward;          // G13-o: the Sky Trainer just beaten, slot of the day + 1 (its rewards at the fade-in)
} sSoarResume = {0};
static EWRAM_DATA u8 sBirdBattle = 0; // the battle's bird + 1, SOAR_BATTLE_CLOUD for a cloud's (G13-j), 0 = none
static EWRAM_DATA u16 sCloudMapsec = 0; // a cloud battle's Nuzlocke area: the place under the cloud
static EWRAM_DATA bool8 sCloudSoon = FALSE; // play --clouds: the first cloud comes at once, just ahead
#define SOAR_BATTLE_CLOUD 0xFF
#define SOAR_BATTLE_TRAINER 0xFE // G13-o: a Sky Trainer's
static EWRAM_DATA u8 sSkyBattleSlot = 0;   // its slot of the day
static EWRAM_DATA u8 sSkyBattleIndex = 0;  // which Sky Trainer
static EWRAM_DATA bool8 sSkySoon = FALSE;  // play --sky: today's two just ahead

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
    [WIN_MSG] = {           // G19-r: the cry's line; palette 15 holds the plain menu colours while it shows
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 14,
        .width = 26,
        .height = 5,
        .paletteNum = 15,
        .baseBlock = 0x60,
    },
    DUMMY_WIN_TEMPLATE
};

// as the field pop-up prints: the font's own colours on the theme palette, no background
static const u8 sTextColors[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};
static const u8 sText_Land[] = _("{A_BUTTON} Land");
static const u8 sText_Secret[] = _("???");
static const u8 sText_BirdCry[] = _("A cry rang out across the sky...");
static const u8 sText_LugiaStirs[] = _("Far below the waves, something\nanswered the birds' cries..."); // G19-s
static const u8 sText_Rainbow[] = _("After the rain, a rainbow arcs\nover MT. PYRE..."); // G13-m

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

static const struct OamData sOam64x32Blend = // G13-m: the rainbow, see-through like the shadows
{
    .objMode = ST_OAM_OBJ_BLEND,
    .shape = SPRITE_SHAPE(64x32),
    .size = SPRITE_SIZE(64x32),
    .priority = 1,
};

static const struct OamData sOam16x8Blend =
{
    .objMode = ST_OAM_OBJ_BLEND,
    .shape = SPRITE_SHAPE(16x8),
    .size = SPRITE_SIZE(16x8),
    .priority = 1,
};

static const struct OamData sOam32x16 =
{
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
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

static const struct OamData sOam16x32 = // G13-o: a Sky Trainer
{
    .shape = SPRITE_SHAPE(16x32),
    .size = SPRITE_SIZE(16x32),
    .priority = 1,
};

static const struct OamData sOam16x16 =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 1,
};

static const u16 sStreakPalette[16] = {RGB(0, 0, 0), RGB(31, 31, 31), RGB(22, 27, 31)};

static const struct SpriteTemplate sStreakTemplate =
{
    .tileTag = TAG_STREAK,
    .paletteTag = TAG_STREAK,
    .oam = &sOam16x16,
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

static const struct SpriteTemplate sMirageTemplate =
{
    .tileTag = TAG_MIRAGE,
    .paletteTag = TAG_MIRAGE,
    .oam = &sOam64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sBirdTemplate =
{
    .tileTag = TAG_BIRD,
    .paletteTag = TAG_BIRD,
    .oam = &sOam32x32,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sBigBirdTemplate = // G13-m: Ho-Oh
{
    .tileTag = TAG_BIRD,
    .paletteTag = TAG_BIRD,
    .oam = &sOam64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sRainbowTemplate =
{
    .tileTag = TAG_RAINBOW,
    .paletteTag = TAG_RAINBOW,
    .oam = &sOam64x32Blend,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sBirdShadowTemplate =
{
    .tileTag = TAG_BIRD_SHADOW,
    .paletteTag = TAG_BIRD_SHADOW,
    .oam = &sOam16x8Blend,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sCloudTemplate =
{
    .tileTag = TAG_CLOUD,
    .paletteTag = TAG_CLOUD,
    .oam = &sOam32x16,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

// G13-j: three 32x16 frames, drawn by jade/tools/soar_cloud_gfx.py.
static const u32 sCloudGfx[] = INCBIN_U32("graphics/jade_soar/cloud.4bpp");
static const u16 sCloudPalette[16] =
{
    RGB(0, 0, 0), RGB(31, 31, 31), RGB(28, 29, 31), RGB(24, 26, 29), RGB(20, 22, 26), RGB(14, 16, 21),
};

// G13-o: the Sky Trainers, for now Emerald's Cooltrainers' overworld pictures (MAN_3, WOMAN_5) (frames: down, up, left;
// right is left flipped).

static const struct SpriteTemplate sSkyTrainerTemplateM =
{
    .tileTag = TAG_SKY_M,
    .paletteTag = TAG_SKY_PAL,
    .oam = &sOam16x32,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSkyTrainerTemplateF =
{
    .tileTag = TAG_SKY_F,
    .paletteTag = TAG_SKY_PAL_F,
    .oam = &sOam16x32,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

// Their aces, one per slot of the day.
static const struct SpriteTemplate sSkyMountTemplates[JADE_SKY_PER_DAY] =
{
    {.tileTag = TAG_SKY_MOUNT, .paletteTag = TAG_SKY_MOUNT_PAL, .oam = &sOam32x32, .anims = gDummySpriteAnimTable,
     .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy},
    {.tileTag = TAG_SKY_MOUNT + 1, .paletteTag = TAG_SKY_MOUNT_PAL + 1, .oam = &sOam32x32, .anims = gDummySpriteAnimTable,
     .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy},
};

// The rides (jade/tools/sky_mounts.py, tuned in `jade.py surfedit`'s /sky page): each ace's eight frames, where its
// trainer stands per direction, and the trainers' palettes recoloured to their battle sprites.
struct JadeSkyMount
{
    u16 species;
    const u32 *gfx;         // down, up, left, right; wings up, wings down (32x32 each)
    const u16 *pal;
    s8 riderDx[4], riderDy[4]; // the trainer's 16x32 frame's top left in the ace's 32x32 frame (down, up, left, right)
};

#include "data/jade_sky_mounts.h"

static const struct JadeSkyMount *GetSkyMount(u16 species)
{
    for (u32 i = 0; i < ARRAY_COUNT(sJadeSkyMounts); i++)
    {
        if (sJadeSkyMounts[i].species == species)
            return &sJadeSkyMounts[i];
    }
    return NULL;
}

bool32 JadeSoar_HasSkyMount(u16 species)
{
    return GetSkyMount(species) != NULL;
}

// The bird's shadow: a 14x6 oval in colour 1, two 8x8 tiles, blended with the map (BLDALPHA).
static const u32 sBirdShadowGfx[2 * 8] =
{
    0x00000000, 0x11000000, 0x11111100, 0x11111110, 0x11111110, 0x11111100, 0x11000000, 0x00000000,
    0x00000000, 0x00000011, 0x00111111, 0x01111111, 0x01111111, 0x00111111, 0x00000011, 0x00000000,
};
static const u16 sBirdShadowPalette[16] = {RGB(0, 0, 0), RGB(1, 2, 5)};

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

// ------------------------------------------------------------------ the Mirage spots (G13-f)
// Today's island is one more spot after the table's, JADE_SOAR_MIRAGE_SPOT: a place to land on like the others, named after its
// type's map, with no marker (the island itself shows it) and no visited flag.
#define MIRAGE_SPOT ((s32)ARRAY_COUNT(sJadeSoarSpots))

static EWRAM_DATA struct JadeSoarSpot sMirageSpot = {0};

u32 JadeSoar_CountMirages(void)
{
    return ARRAY_COUNT(sJadeSoarMirages);
}

void JadeSoar_GetMiragePos(u32 i, s32 *px, s32 *py)
{
    *px = sJadeSoarMirages[i].x;
    *py = sJadeSoarMirages[i].y;
}

u32 JadeSoar_GetMirageType(u32 i)
{
    return sJadeSoarMirages[i].type;
}

s32 JadeSoar_GetMirageSpot(void)
{
    return MIRAGE_SPOT;
}

static const struct JadeSoarSpot *GetSpot(s32 spot)
{
    static const u8 *const sNames[JADE_MIRAGE_TYPES] =
    {
        [JADE_MIRAGE_CAVE] = COMPOUND_STRING("MIRAGE CAVE"),
        [JADE_MIRAGE_FOREST] = COMPOUND_STRING("MIRAGE FOREST"),
        [JADE_MIRAGE_ISLAND] = COMPOUND_STRING("MIRAGE ISLAND"),
        [JADE_MIRAGE_MOUNTAIN] = COMPOUND_STRING("MIRAGE MOUNTAIN"),
    };
    s32 today;
    u32 type;

    if (spot != MIRAGE_SPOT)
        return &sJadeSoarSpots[spot];
    today = JadeMirage_GetTodaysSpot();
    type = sJadeSoarMirages[today].type;
    sMirageSpot.x = sJadeSoarMirages[today].x;
    sMirageSpot.y = sJadeSoarMirages[today].y;
    sMirageSpot.kind = JADE_SOAR_SPOT_SPECIAL;
    sMirageSpot.landMap = JadeMirage_GetMap(type);
    JadeMirage_GetLanding(type, &sMirageSpot.landX, &sMirageSpot.landY);
    sMirageSpot.name = sNames[type];
    return &sMirageSpot;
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
    if (best < 0) // G13-f: over today's island (spots keep clear of the maps, so none is nearer)
    {
        const struct JadeSoarMirage *m = &sJadeSoarMirages[JadeMirage_GetTodaysSpot()];
        s32 dx = m->x - px, dy = m->y - py;

        if (dx * dx + dy * dy <= MIRAGE_RADIUS * MIRAGE_RADIUS)
            best = MIRAGE_SPOT;
    }
    return best;
}

bool32 JadeSoar_IsSpotLandable(s32 spot)
{
    if (spot == MIRAGE_SPOT)
        return TRUE;
    if (spot < 0 || spot >= (s32)ARRAY_COUNT(sJadeSoarSpots) || !IsSpotKnown(spot))
        return FALSE;
    return FlagGet(sJadeSoarSpots[spot].flag) || sJadeSoarSpots[spot].kind == JADE_SOAR_SPOT_HIDDEN;
}

// A hidden place (G25-g) has no marker and only "???" on its sign until the player has been there.
bool32 JadeSoar_IsSpotSecret(s32 spot)
{
    if (spot == MIRAGE_SPOT)
        return FALSE;
    return sJadeSoarSpots[spot].kind == JADE_SOAR_SPOT_HIDDEN && !FlagGet(sJadeSoarSpots[spot].flag);
}

void JadeSoar_GetSpotPos(s32 spot, s32 *px, s32 *py)
{
    *px = GetSpot(spot)->x;
    *py = GetSpot(spot)->y;
}

void JadeSoar_GetSpotLand(s32 spot, u16 *map, s32 *x, s32 *y)
{
    const struct JadeSoarSpot *s = GetSpot(spot);

    *map = s->landMap;
    *x = s->landX;
    *y = s->landY;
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
    // A Mirage map (G13-f): over today's island if it is of this map's type, else over the type's first spot.
    if (JadeMirage_IsMirageMap())
    {
        u32 type = JadeMirage_GetMapType(), spot = JadeMirage_GetTodaysSpot();

        for (i = 0; sJadeSoarMirages[spot].type != type && i < ARRAY_COUNT(sJadeSoarMirages); i++)
            spot = i;
        *px = sJadeSoarMirages[spot].x;
        *py = sJadeSoarMirages[spot].y;
        return;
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
    // A Mirage map (G13-f) is left the way it was come to, its cave too: it has no other way out.
    return Overworld_MapTypeAllowsTeleportAndFly(gMapHeader.mapType) || JadeMirage_IsMirageMap();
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
    JadeJourney_OnSoar(); // Project Jade (goal 33)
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

static void SetStreakPixel(u32 frame, u32 x, u32 y, u32 c)
{
    u32 *row = &sSoar->streakGfx[frame * 32 + ((y / 8) * 2 + x / 8) * 8 + (y % 8)];

    *row = (*row & ~(0xF << (4 * (x % 8)))) | (c << (4 * (x % 8)));
}

// Frame 0 a thin streak across (white, a pale tail), frame 1 the same up and down.
static void MakeStreakGfx(void)
{
    u32 i;

    memset(sSoar->streakGfx, 0, sizeof(sSoar->streakGfx));
    for (i = 1; i < 15; i++)
    {
        u32 c = (i < 5) ? 2 : 1;

        SetStreakPixel(0, i, 7, c);
        SetStreakPixel(1, 7, i, c);
    }
    for (i = 6; i < 12; i++)
    {
        SetStreakPixel(0, i, 9, 2);
        SetStreakPixel(1, 9, i, 2);
    }
}

// Pokémon overworld pics are INCGFX_COMP: with OW_GFX_COMPRESS == OGC_FAST that is the per-frame ".rlfast"
// format (sprite.c decodes it the same way), with OGC_SMALL a headered ".smol", with OGC_NONE plain 4bpp.
// dest holds six frames of frameDim x frameDim: 32 for the mount and the birds, 64 for Ho-Oh (G13-m).
static void LoadOverworldPicSized(const u32 *pic, u32 *dest, u32 frameDim)
{
    u32 i, frames, frameSize, size = 6 * frameDim * frameDim / 2;

    if (IsCompressedData(pic))
    {
        DecompressDataWithHeaderWram(pic, dest);
    }
    else if (OW_GFX_COMPRESS == OGC_FAST)
    {
        frameSize = GetRlFastUncompSize((const u8 *)pic);
        frames = GetRlFastUncompFrames((const u8 *)pic);
        if (frameSize * frames > size)
            frames = size / frameSize;
        for (i = 0; i < frames; i++)
            RlFastUncomp((const u8 *)pic, (u8 *)dest + i * frameSize, i, frameSize);
    }
    else
    {
        CpuCopy16(pic, dest, size);
    }
}

static void LoadOverworldPic(const u32 *pic, u32 *dest)
{
    LoadOverworldPicSized(pic, dest, 32);
}

// ------------------------------------------------------------------ the legendary birds (G19-r)
// Out: after the first Hall of Fame, in its season (the one the ground below is drawn in), neither caught nor
// defeated and waiting to come back. Not by the Pokédex: a Galarian form caught in Artisan Cave counts as the same
// species there.
// Ho-Oh (G13-m) has no season: it is out after rain (FLAG_JADE_SOAR_AFTER_RAIN, set by a step in rain, used up at
// take-off) while the player holds the Rainbow Wing. It comes first: on its flight the season's bird stays away.
static bool32 IsBirdOut(u32 bird)
{
    if (FlagGet(sJadeSoarBirds[bird].defeatFlag))
        return FALSE;
    if (bird == JADE_SOAR_BIRD_HO_OH)
        return FlagGet(FLAG_JADE_SOAR_AFTER_RAIN) && CheckBagHasItem(ITEM_RAINBOW_WING, 1);
    return FlagGet(FLAG_SYS_GAME_CLEAR) && JadeSeason_GetShown() == sJadeSoarBirds[bird].season;
}

s32 JadeSoar_GetBirdOut(void)
{
    if (IsBirdOut(JADE_SOAR_BIRD_HO_OH))
        return JADE_SOAR_BIRD_HO_OH;
    for (u32 i = 0; i < JADE_SOAR_BIRD_COUNT; i++)
    {
        if (i != JADE_SOAR_BIRD_HO_OH && IsBirdOut(i))
            return i;
    }
    return -1;
}

// Every step (JadeSoar_StepBirdReturns): rain on the player, of any kind, readies Ho-Oh's rainbow for the next flight.
void JadeSoar_StepRain(void)
{
    switch (GetCurrentWeather())
    {
    case WEATHER_RAIN:
    case WEATHER_RAIN_THUNDERSTORM:
    case WEATHER_DOWNPOUR:
        FlagSet(FLAG_JADE_SOAR_AFTER_RAIN);
        break;
    }
}

u16 JadeSoar_GetBirdSpecies(u32 bird)
{
    return sJadeSoarBirds[bird].species;
}

u32 JadeSoar_GetBirdMapsec(u32 bird)
{
    return sJadeSoarBirds[bird].mapsec;
}

// Where it flies at this frame count, in the air (the shadow is BIRD_HEIGHT below), and which way it faces.
void JadeSoar_GetBirdPos(u32 bird, u16 timer, s32 *x, s32 *y)
{
    const struct JadeSoarBird *b = &sJadeSoarBirds[bird];
    u32 angle = (timer * 256 / BIRD_PERIOD) & 0xFF;

    *x = b->x + Cos(angle, b->rx);
    *y = b->y + Sin(angle, b->ry) - (b->big ? BIG_BIRD_HEIGHT : BIRD_HEIGHT);
}

static u32 GetBirdDir(u32 bird, u16 timer) // 0 down, 1 up, 2 left, 3 right
{
    const struct JadeSoarBird *b = &sJadeSoarBirds[bird];
    u32 angle = (timer * 256 / BIRD_PERIOD) & 0xFF;
    s32 vx = -Sin(angle, b->rx), vy = Cos(angle, b->ry); // the way round the loop

    if (abs(vx) >= abs(vy))
        return vx < 0 ? 2 : 3;
    return vy < 0 ? 1 : 0;
}

bool32 JadeSoar_IsBirdBattle(void)
{
    return sBirdBattle != 0 && sBirdBattle != SOAR_BATTLE_TRAINER;
}

// G13-o: every battle begun while soaring is a Sky Battle (the moves that need the ground fail); only a Sky Trainer's
// also sets the player's grounded Pokémon aside.
bool32 JadeSoar_IsSkyBattle(void)
{
    return sBirdBattle != 0;
}

u32 JadeSoar_GetBattleBirdMapsec(void)
{
    if (sBirdBattle == SOAR_BATTLE_CLOUD)
        return sCloudMapsec; // G13-j: the place under the cloud
    if (sBirdBattle == SOAR_BATTLE_TRAINER)
        return MAPSEC_NONE;
    return sBirdBattle != 0 ? sJadeSoarBirds[sBirdBattle - 1].mapsec : MAPSEC_NONE;
}

void JadeSoar_SetBirdBattle(s32 bird)
{
    sBirdBattle = bird + 1;
}

// The battle's end (before the screen comes back): caught, it is gone for good; defeated, it is back 500 steps later
// outside a Nuzlocke run, as the other legends (G19-k), and gone for good in one; run from, it flies on.
void JadeSoar_OnBirdBattleEnd(u32 bird, u32 outcome)
{
    u32 value;

    if (outcome != B_OUTCOME_CAUGHT && outcome != B_OUTCOME_WON)
        return;
    FlagSet(sJadeSoarBirds[bird].defeatFlag);
    if (outcome == B_OUTCOME_CAUGHT || FlagGet(FLAG_JADE_NUZLOCKE))
        return;
    value = VarGet(VAR_JADE_BIRD_RETURN) & BIRD_RETURN_BITS; // each new defeat starts the count again
    VarSet(VAR_JADE_BIRD_RETURN, value | (1 << bird));
}

// Done for good (the quest log, G19-r): caught, or, in a Nuzlocke run, defeated. Outside one a defeated bird's flag is
// set too while it waits to return (its bit in VAR_JADE_BIRD_RETURN); a flag without that bit is a catch.
bool32 JadeSoar_IsBirdDone(u16 species)
{
    for (u32 i = 0; i < JADE_SOAR_BIRD_COUNT; i++)
    {
        if (sJadeSoarBirds[i].species != species)
            continue;
        if (!FlagGet(sJadeSoarBirds[i].defeatFlag))
            return FALSE;
        return FlagGet(FLAG_JADE_NUZLOCKE) || !(VarGet(VAR_JADE_BIRD_RETURN) & (1 << i));
    }
    return FALSE;
}

// Every step in the field (JadeTheta_StepLegendReturns).
void JadeSoar_StepBirdReturns(void)
{
    u32 value;

    JadeSoar_StepRain();
    value = VarGet(VAR_JADE_BIRD_RETURN);
    u32 pending = value & BIRD_RETURN_BITS;
    u32 steps = value >> BIRD_STEP_SHIFT;

    if (pending == 0)
        return;
    if (++steps < JADE_SOAR_BIRD_RETURN_STEPS)
    {
        VarSet(VAR_JADE_BIRD_RETURN, pending | (steps << BIRD_STEP_SHIFT));
        return;
    }
    for (u32 i = 0; i < JADE_SOAR_BIRD_COUNT; i++)
    {
        if (pending & (1 << i))
            FlagClear(sJadeSoarBirds[i].defeatFlag);
    }
    VarSet(VAR_JADE_BIRD_RETURN, 0);
}

// A new season (JadeSeason_OnStep): each bird's cry can be heard again in its next season.
void JadeSoar_OnSeasonChange(void)
{
    for (u32 i = 0; i < JADE_SOAR_BIRD_COUNT; i++)
    {
        if (sJadeSoarBirds[i].heardFlag != 0)
            FlagClear(sJadeSoarBirds[i].heardFlag);
    }
}

// ------------------------------------------------------------------ rustling clouds (G13-j)
// About once a minute of flight a cloud shakes somewhere near the rider, like rustling grass; flying into it starts a
// wild battle with one of the sky's rare Pokemon (user, 2026-12-29: one table for the whole sky, levels with the
// Badges, the place under it as its Nuzlocke area). Left alone it drifts off after 20 seconds. The eight families are
// found nowhere else (include/config/species_enabled.h).
struct JadeSoarCloudMon
{
    u8 weight;              // out of 100
    u16 species[3];         // the family, first stage first
    u8 evoLevel[2];         // from this level the next stage
};

static const struct JadeSoarCloudMon sJadeSoarCloudMons[] =
{
    {18, {SPECIES_STARLY, SPECIES_STARAVIA, SPECIES_STARAPTOR}, {14, 34}},
    {16, {SPECIES_PIDOVE, SPECIES_TRANQUILL, SPECIES_UNFEZANT}, {21, 32}},
    {16, {SPECIES_FLETCHLING, SPECIES_FLETCHINDER, SPECIES_TALONFLAME}, {17, 35}},
    {14, {SPECIES_DRIFLOON, SPECIES_DRIFBLIM}, {28}},
    {10, {SPECIES_NOIBAT, SPECIES_NOIVERN}, {48}},
    { 9, {SPECIES_RUFFLET, SPECIES_BRAVIARY}, {54}},
    { 9, {SPECIES_VULLABY, SPECIES_MANDIBUZZ}, {54}},
    { 8, {SPECIES_HAWLUCHA}},
};

#define CLOUD_WAIT_MIN 2400     // frames between clouds: 40 to 80 seconds of flight
#define CLOUD_WAIT_RAND 2400
#define CLOUD_LIFE 1200         // 20 seconds, the last two blinking
#define CLOUD_HEIGHT 22         // above its shadow, as the birds
#define CLOUD_TOUCH_X 16
#define CLOUD_TOUCH_Y 10
#define CLOUD_NEAR_MIN 64       // pixels from the rider where one shows up
#define CLOUD_NEAR_RAND 40
#define CLOUD_FAR 200           // flown this far away from it, it's gone

u32 JadeSoar_CountCloudMons(void)
{
    return ARRAY_COUNT(sJadeSoarCloudMons);
}

u32 JadeSoar_GetCloudWeight(u32 i)
{
    return sJadeSoarCloudMons[i].weight;
}

// Levels with the Badges: soaring opens at 5; after the first Hall of Fame they're the post-game's.
void JadeSoar_GetCloudLevels(u32 *min, u32 *max)
{
    u32 badges = 0;

    for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE08_GET; flag++)
        badges += FlagGet(flag);
    if (FlagGet(FLAG_SYS_GAME_CLEAR))
        *min = 55, *max = 60;
    else if (badges >= 8)
        *min = 40, *max = 45;
    else if (badges == 7)
        *min = 36, *max = 40;
    else if (badges == 6)
        *min = 32, *max = 36;
    else
        *min = 28, *max = 32;
}

// G25-m (user, 2026-12-30: "follow badges but unevolved pokemon stay unevolved"): the hidden places' wild Pokemon,
// whatever the table says, come at the clouds' levels; the species is the table's.
static const u16 sJadeHiddenPlaceMaps[] = {
    MAP_VERDANTURF_PETALBURG_GLADE, MAP_RUSTBORO_PETALBURG_LAKE, MAP_OLDALE_VERDANTURF_SPRING,
    MAP_VERDANTURF_RUSTBORO_HOLLOW, MAP_VERDANTURF_RUSTBORO_HOLLOW_CAVE, MAP_VERDANTURF_MAUVILLE_MEADOW,
    MAP_PETALBURG_RUSTBORO_CLEARING, MAP_LAVARIDGE_VERDANTURF_TRAIL, MAP_LAVARIDGE_VERDANTURF_TRAIL_NORTH,
    MAP_MAUVILLE_FORTREE_GORGE, MAP_FORTREE_LILYCOVE_JUNGLE, MAP_FORTREE_LILYCOVE_JUNGLE_NORTH,
    MAP_LITTLEROOT_SLATEPORT_COAST, MAP_LITTLEROOT_SLATEPORT_COAST_NORTH, MAP_LITTLEROOT_SLATEPORT_SKY_ISLAND,
    MAP_LITTLEROOT_SLATEPORT_SKY_ISLAND_CAVE, MAP_MAUVILLE_SLATEPORT_DUNES, MAP_MAUVILLE_SLATEPORT_LAGOON,
    MAP_PACIFIDLOG_LILYCOVE_ROCK, MAP_PACIFIDLOG_LILYCOVE_SANDBANKS,
};

bool32 JadeSoar_IsHiddenPlaceMap(u32 mapGroup, u32 mapNum)
{
    for (u32 i = 0; i < ARRAY_COUNT(sJadeHiddenPlaceMaps); i++)
    {
        if (sJadeHiddenPlaceMaps[i] == ((mapGroup << 8) | mapNum))
            return TRUE;
    }
    return FALSE;
}

u32 JadeSoar_GetHiddenPlaceLevel(u32 tableLevel)
{
    u32 min, max;

    if (!JadeSoar_IsHiddenPlaceMap(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum))
        return tableLevel;
    JadeSoar_GetCloudLevels(&min, &max);
    return min + Random() % (max - min + 1);
}

// roll: 0-99. The family by its weight, then the stage the level has reached.
u16 JadeSoar_GetCloudSpecies(u32 roll, u32 level)
{
    const struct JadeSoarCloudMon *mon = &sJadeSoarCloudMons[0];
    u32 i, stage = 0;

    for (i = 0; i < ARRAY_COUNT(sJadeSoarCloudMons); i++)
    {
        mon = &sJadeSoarCloudMons[i];
        if (roll < mon->weight)
            break;
        roll -= mon->weight;
    }
    while (stage < 2 && mon->species[stage + 1] != SPECIES_NONE && level >= mon->evoLevel[stage])
        stage++;
    return mon->species[stage];
}

// The region map section under a soaring-map pixel: the stitched map it falls in, or over open sea the nearest one.
u32 JadeSoar_MapsecAt(s32 px, s32 py)
{
    s32 mx = px / JADE_SOAR_PX_PER_METATILE, my = py / JADE_SOAR_PX_PER_METATILE;
    s32 bestDist = 0x7FFFFFFF;
    u32 best = MAPSEC_NONE;

    for (u32 i = 0; i < ARRAY_COUNT(sJadeSoarMapPos); i++)
    {
        const struct MapHeader *header = Overworld_GetMapHeaderByGroupAndId(sJadeSoarMapPos[i].map >> 8, sJadeSoarMapPos[i].map & 0xFF);
        s32 x = sJadeSoarMapPos[i].x, y = sJadeSoarMapPos[i].y;
        s32 w = header->mapLayout->width, h = header->mapLayout->height;
        s32 dx = mx < x ? x - mx : (mx >= x + w ? mx - (x + w - 1) : 0);
        s32 dy = my < y ? y - my : (my >= y + h ? my - (y + h - 1) : 0);
        s32 d = dx * dx + dy * dy;

        if (d < bestDist)
        {
            bestDist = d;
            best = header->regionMapSectionId;
        }
    }
    return best;
}

bool32 JadeSoar_IsCloudBattle(void)
{
    return sBirdBattle == SOAR_BATTLE_CLOUD;
}

void JadeSoar_SetCloudBattle(u32 mapsec)
{
    sBirdBattle = mapsec == MAPSEC_NONE ? 0 : SOAR_BATTLE_CLOUD;
    sCloudMapsec = mapsec;
}

void JadeSoar_DebugCloudSoon(void)
{
    sCloudSoon = TRUE;
}

static u32 NextCloudWait(void)
{
    return CLOUD_WAIT_MIN + Random() % CLOUD_WAIT_RAND;
}

static void TrySpawnCloud(void)
{
    s32 rx = sSoar->x >> 4, ry = (sSoar->y >> 4) - 3;

    if (sCloudSoon) // play --clouds: just ahead on the right
    {
        sCloudSoon = FALSE;
        sSoar->cloudX = rx + 64;
        sSoar->cloudY = ry;
        sSoar->cloudOut = TRUE;
        sSoar->cloudLife = 0;
        return;
    }
    for (u32 tries = 0; tries < 8; tries++)
    {
        u32 angle = Random() & 0xFF, dist = CLOUD_NEAR_MIN + Random() % CLOUD_NEAR_RAND;
        s32 x = rx + Cos(angle, dist);
        s32 y = ry + Sin(angle, dist) * 2 / 3; // the screen is wider than tall

        if (!JadeSoar_IsInsideBounds(x, y) || !JadeSoar_IsInsideBounds(x, y + CLOUD_HEIGHT))
            continue;
        if (sSoar->bird >= 0)
        {
            s32 bx, by;
            JadeSoar_GetBirdPos(sSoar->bird, sSoar->timer, &bx, &by);
            if (abs(bx - x) < 48 && abs(by - y) < 48)
                continue;
        }
        sSoar->cloudX = x;
        sSoar->cloudY = y;
        sSoar->cloudOut = TRUE;
        sSoar->cloudLife = 0;
        return;
    }
}

// While flying: the wait for the next one, its drift on the wind, and its going.
static void StepCloud(void)
{
    if (!sSoar->cloudOut)
    {
        if (sSoar->cloudWait > 0)
            sSoar->cloudWait--;
        else
            TrySpawnCloud();
        return;
    }
    if ((++sSoar->cloudLife % 6) == 0)
        sSoar->cloudX++;
    if (sSoar->cloudLife >= CLOUD_LIFE
     || abs(sSoar->cloudX - (sSoar->x >> 4)) > CLOUD_FAR || abs(sSoar->cloudY - (sSoar->y >> 4)) > CLOUD_FAR)
    {
        sSoar->cloudOut = FALSE;
        sSoar->cloudWait = NextCloudWait();
    }
}

static bool32 IsTouchingCloud(void)
{
    if (!sSoar->cloudOut)
        return FALSE;
    return abs((sSoar->x >> 4) - sSoar->cloudX) < CLOUD_TOUCH_X && abs((sSoar->y >> 4) - 3 - sSoar->cloudY) < CLOUD_TOUCH_Y;
}

// It shakes: the three frames 0, 1, 0, 2 and a pixel left and right, like rustling grass.
static void UpdateCloud(void)
{
    static const u8 sFrames[] = {0, 1, 0, 2};
    struct Sprite *cloud, *shadow;
    u32 step = (sSoar->timer / 6) & 3;

    if (sSoar->cloudSpriteId == MAX_SPRITES)
        return;
    cloud = &gSprites[sSoar->cloudSpriteId];
    shadow = &gSprites[sSoar->cloudShadowSpriteId];
    cloud->oam.tileNum = GetSpriteTileStartByTag(TAG_CLOUD) + sFrames[step] * 8;
    cloud->x = sSoar->cloudX - sSoar->camX + (step == 1 ? -1 : step == 3 ? 1 : 0);
    cloud->y = sSoar->cloudY - sSoar->camY;
    shadow->x = sSoar->cloudX - sSoar->camX;
    shadow->y = sSoar->cloudY + CLOUD_HEIGHT - sSoar->camY;
    cloud->invisible = !sSoar->cloudOut || cloud->x < -32 || cloud->y < -32 || cloud->x > DISPLAY_WIDTH + 32 || cloud->y > DISPLAY_HEIGHT + 32
                    || (sSoar->cloudLife > CLOUD_LIFE - 120 && (sSoar->cloudLife & 4));
    shadow->invisible = cloud->invisible;
}

static void CB2_EndBirdBattle(void);
static void FreeSoar(void);
static void CreateMirage(void);
static void CreateRainbow(void);

// ------------------------------------------------------------------ Sky Trainers (G13-o)
void JadeSoar_DebugSkySoon(void)
{
    sSkySoon = TRUE;
}

// Their posts are by the routes' markers (the hidden places' and towns' stay clear).
static u32 CountSkyPosts(void)
{
    u32 n = 0;

    for (u32 i = 0; i < ARRAY_COUNT(sJadeSoarSpots); i++)
        n += (sJadeSoarSpots[i].kind == JADE_SOAR_SPOT_ROUTE);
    return n;
}

static s32 GetSkyPostSpot(u32 post)
{
    for (u32 i = 0; i < ARRAY_COUNT(sJadeSoarSpots); i++)
    {
        if (sJadeSoarSpots[i].kind != JADE_SOAR_SPOT_ROUTE)
            continue;
        if (post-- == 0)
            return i;
    }
    return -1;
}

static bool32 CanRiderReach(s32 x, s32 y)
{
    return JadeSoar_IsInsideBounds(x, y + 3); // the rider's middle is 3 px above where they are
}

static void PlaceSkyTrainers(void)
{
    static const s8 sOffsets[][2] = {{1, -1}, {-1, -1}, {1, 1}, {-1, 1}, {0, -1}, {0, 1}};
    s32 rx = sSoar->x >> 4, ry = (sSoar->y >> 4) - 3;

    JadeSky_GetToday(CountSkyPosts(), &sSoar->skyDay);
    sSoar->skySlot = -1;
    for (u32 slot = 0; slot < JADE_SKY_PER_DAY; slot++)
    {
        s32 spot = GetSkyPostSpot(sSoar->skyDay.post[slot]);
        s32 x = rx, y = ry;

        if (sSkySoon) // play --sky: one just ahead on the right, one on the left
        {
            x = rx + (slot == 0 ? 60 : -40);
        }
        else if (spot >= 0)
        {
            x = sJadeSoarSpots[spot].x;
            y = sJadeSoarSpots[spot].y;
            for (u32 i = 0; i < ARRAY_COUNT(sOffsets); i++)
            {
                u32 k = (i + slot) % ARRAY_COUNT(sOffsets);
                s32 px = x + sOffsets[k][0] * SKY_POST_DIST, py = y + sOffsets[k][1] * SKY_POST_DIST * 2 / 3;

                if (CanRiderReach(px, py))
                {
                    x = px;
                    y = py;
                    break;
                }
            }
        }
        sSoar->skyX[slot] = x;
        sSoar->skyY[slot] = y;
        sSoar->skyDir[slot] = slot & 3;
        sSoar->skyClear[slot] = FALSE;
    }
    sSkySoon = FALSE;
}

static void CreateSkyTrainers(void)
{
    struct SpriteSheet sheet;
    struct SpritePalette pal;

    // their first three frames, one after another in ROM (overworld_ascending_frames)
    sheet = (struct SpriteSheet){GetObjectEventGraphicsInfo(SKY_GFX_M)->images[0].data, 3 * SKY_FRAME_SIZE, TAG_SKY_M};
    LoadSpriteSheet(&sheet);
    sheet = (struct SpriteSheet){GetObjectEventGraphicsInfo(SKY_GFX_F)->images[0].data, 3 * SKY_FRAME_SIZE, TAG_SKY_F};
    LoadSpriteSheet(&sheet);
    pal = (struct SpritePalette){sSkyTrainerPalM, TAG_SKY_PAL};
    LoadSpritePalette(&pal);
    pal = (struct SpritePalette){sSkyTrainerPalF, TAG_SKY_PAL_F};
    LoadSpritePalette(&pal);

    for (u32 slot = 0; slot < JADE_SKY_PER_DAY; slot++)
    {
        u32 index = sSoar->skyDay.trainer[slot];

        sSoar->skySpriteIds[slot] = sSoar->skyShadowIds[slot] = sSoar->skyMountIds[slot] = MAX_SPRITES;
        if (JadeSky_IsBeaten(slot))
            continue;
        // the ace as it battles now (the stage the Badges' level reaches), its ride sprite
        sSoar->skyMount[slot] = GetSkyMount(JadeSky_GetTeamSpecies(index, JADE_SKY_TEAM_SLOTS - 1, JadeSky_GetAceLevel(JadeSky_GetTier())));
        if (sSoar->skyMount[slot] != NULL)
        {
            sheet = (struct SpriteSheet){sSoar->skyMount[slot]->gfx, 8 * 32 * 32 / 2, TAG_SKY_MOUNT + slot};
            LoadSpriteSheet(&sheet);
            pal = (struct SpritePalette){sSoar->skyMount[slot]->pal, TAG_SKY_MOUNT_PAL + slot};
            LoadSpritePalette(&pal);
            sSoar->skyMountIds[slot] = CreateSprite(&sSkyMountTemplates[slot], 0, 0, 1);
        }
        sSoar->skySpriteIds[slot] = CreateSprite(JadeSky_IsFemale(index) ? &sSkyTrainerTemplateF : &sSkyTrainerTemplateM, 0, 0, 1);
        sSoar->skyShadowIds[slot] = CreateSprite(&sBirdShadowTemplate, 0, 0, 5);
    }
}

static void UpdateSkyTrainers(void)
{
    static const u8 sFrameOfDir[] = {0, 1, 2, 2};
    u32 bob = (sSoar->timer >> 4) & 1;

    for (u32 slot = 0; slot < JADE_SKY_PER_DAY; slot++)
    {
        struct Sprite *trainer, *shadow;

        if (sSoar->skySpriteIds[slot] == MAX_SPRITES)
            continue;
        trainer = &gSprites[sSoar->skySpriteIds[slot]];
        shadow = &gSprites[sSoar->skyShadowIds[slot]];
        trainer->oam.tileNum = GetSpriteTileStartByTag(trainer->template->tileTag) + sFrameOfDir[sSoar->skyDir[slot]] * 8;
        trainer->oam.matrixNum = (sSoar->skyDir[slot] == 3) ? ST_OAM_HFLIP : 0;
        trainer->x = sSoar->skyX[slot] - sSoar->camX;
        trainer->y = sSoar->skyY[slot] - sSoar->camY - bob;
        shadow->x = trainer->x;
        shadow->y = sSoar->skyY[slot] + SKY_HEIGHT - sSoar->camY;
        trainer->invisible = trainer->x < -32 || trainer->y < -48 || trainer->x > DISPLAY_WIDTH + 32 || trainer->y > DISPLAY_HEIGHT + 48;
        shadow->invisible = trainer->invisible;
        if (sSoar->skyMountIds[slot] != MAX_SPRITES) // riding their ace: it flaps, they stand where the ride table says
        {
            struct Sprite *mount = &gSprites[sSoar->skyMountIds[slot]];
            const struct JadeSkyMount *ride = sSoar->skyMount[slot];
            u32 d = sSoar->skyDir[slot];

            mount->oam.tileNum = GetSpriteTileStartByTag(TAG_SKY_MOUNT + slot) + (d * 2 + ((sSoar->timer >> 3) & 1)) * 16;
            mount->x = trainer->x;
            mount->y = trainer->y;
            mount->invisible = trainer->invisible;
            // the 16x32 trainer's middle from its top left in the 32x32 ace frame (both sprites are placed by their middles)
            trainer->x = mount->x - 16 + ride->riderDx[d] + 8;
            trainer->y = mount->y - 16 + ride->riderDy[d] + 16;
            // as the Surf mounts: facing down the ace is in front, otherwise the trainer
            mount->subpriority = (d == 0) ? 0 : 2;
        }
    }
}

static u32 DirTowards(s32 dx, s32 dy)
{
    if (abs(dx) > abs(dy))
        return dx < 0 ? 2 : 3;
    return dy < 0 ? 1 : 0;
}

// While the rider flies: they look round now and then.
static void StepSkyTrainers(void)
{
    for (u32 slot = 0; slot < JADE_SKY_PER_DAY; slot++)
    {
        if (sSoar->skySpriteIds[slot] != MAX_SPRITES && ((sSoar->timer + slot * 53) & 127) == 0)
            sSoar->skyDir[slot] = (sSoar->skyDir[slot] + 1 + (sSoar->timer >> 7) % 3) & 3;
    }
}

// The slot the rider has flown into, or -1.
static s32 FindSkyMeeting(void)
{
    s32 rx = sSoar->x >> 4, ry = (sSoar->y >> 4) - 3;

    for (u32 slot = 0; slot < JADE_SKY_PER_DAY; slot++)
    {
        s32 dx, dy;

        if (sSoar->skySpriteIds[slot] == MAX_SPRITES)
            continue;
        dx = abs(rx - sSoar->skyX[slot]);
        dy = abs(ry - sSoar->skyY[slot]);
        if (sSoar->skyClear[slot]) // turned down: not again until the rider has flown away from it
        {
            if (dx > SKY_CLEAR || dy > SKY_CLEAR)
                sSoar->skyClear[slot] = FALSE;
            continue;
        }
        if (dx < SKY_TOUCH_X && dy < SKY_TOUCH_Y)
            return slot;
    }
    return -1;
}

// The rider turns to face the trainer.
static void FaceSkyTrainer(u32 slot)
{
    s32 dx = sSoar->skyX[slot] - (sSoar->x >> 4), dy = sSoar->skyY[slot] - ((sSoar->y >> 4) - 3);

    sSoar->dir = DirTowards(dx, dy);
    sSoar->skyDir[slot] = DirTowards(-dx, -dy);
}

static void StartSkyTrainerBattle(void)
{
    u32 slot = sSoar->skySlot, index = sSoar->skyDay.trainer[slot];
    u16 trainerId = JadeSky_GetTrainerId(index);

    sSoarResume.x = sSoar->x;
    sSoarResume.y = sSoar->y;
    sSoarResume.dir = sSoar->dir;
    sSoarResume.timer = sSoar->timer;
    sSoarResume.resume = TRUE;
    sSoarResume.bird = sSoar->bird;
    sSoarResume.skyReward = 0;
    sBirdBattle = SOAR_BATTLE_TRAINER;
    sSkyBattleSlot = slot;
    sSkyBattleIndex = index;
    FreeSoar();
    JadeSky_BuildParty(&gParties[B_TRAINER_OPPONENT_A][0], trainerId, JadeSky_GetTier());
    JadeSky_PreparePlayerParty();
    gMain.savedCallback = CB2_EndBirdBattle;
    IncrementGameStat(GAME_STAT_TOTAL_BATTLES);
    IncrementGameStat(GAME_STAT_TRAINER_BATTLES);
    SetMainCallback2(CB2_InitBattle);
}

// Set when the trainer's line ends: the battle's parameters (the battle music reads them).
static void SetSkyTrainerBattleParams(u32 slot)
{
    u32 index = sSoar->skyDay.trainer[slot];

    InitTrainerBattleParameter();
    TRAINER_BATTLE_PARAM.opponentA = JadeSky_GetTrainerId(index);
    TRAINER_BATTLE_PARAM.defeatTextA = (u8 *)JadeSky_GetDefeatText(index);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
}

// A rustling cloud's wild Pokémon. The moves must say MOVE_DEFAULT: since 1.18 CreateMonFromTemplate leaves an empty
// slot empty, and the first build's Pokémon had no moves at all (a Staraptor that could only Struggle; user, 2026-12-30).
void JadeSoar_CreateCloudMon(struct Pokemon *mon, u32 species, u32 level)
{
    struct PokemonTemplate wild = {
        .species = species,
        .level = level,
        .gender = MON_GENDER_RANDOM,
        .nature = NATURE_RANDOM,
        .origin = WILDMON_ORIGIN,
        .ivs = {USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS},
        .moves = {MOVE_DEFAULT, MOVE_DEFAULT, MOVE_DEFAULT, MOVE_DEFAULT},
    };

    CreateMonFromTemplate(mon, &wild);
}

static void StartCloudBattle(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 min, max, level, species, metLocation;

    JadeSoar_GetCloudLevels(&min, &max);
    level = min + Random() % (max - min + 1);
    species = JadeSoar_GetCloudSpecies(Random() % 100, level);
    metLocation = JadeSoar_MapsecAt(sSoar->cloudX, sSoar->cloudY + CLOUD_HEIGHT);
    sSoarResume.x = sSoar->x;
    sSoarResume.y = sSoar->y;
    sSoarResume.dir = sSoar->dir;
    sSoarResume.timer = sSoar->timer;
    sSoarResume.resume = TRUE;
    sSoarResume.bird = sSoar->bird; // the flyer out on this flight stays out after the cloud's battle
    JadeSoar_SetCloudBattle(metLocation);
    FreeSoar();
    ZeroEnemyPartyMons();
    JadeSoar_CreateCloudMon(mon, species, level);
    SetMonData(mon, MON_DATA_MET_LOCATION, &metLocation);
    gMain.savedCallback = CB2_EndBirdBattle;
    gBattleTypeFlags = 0;
    IncrementGameStat(GAME_STAT_TOTAL_BATTLES);
    IncrementGameStat(GAME_STAT_WILD_BATTLES);
    SetMainCallback2(CB2_InitBattle);
}

static void CreateSprites(void)
{
    u32 slot, i;
    bool32 shiny;
    u16 partner = GetPartner(&slot, &shiny);
    struct SpriteSheet sheet;
    struct SpritePalette pal;

    LoadOverworldPic(partner == SPECIES_LATIAS ? gObjectEventPic_Latias : gObjectEventPic_Latios, sSoar->mountGfx);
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

    MakeStreakGfx();
    sheet = (struct SpriteSheet){sSoar->streakGfx, sizeof(sSoar->streakGfx), TAG_STREAK};
    LoadSpriteSheet(&sheet);
    pal = (struct SpritePalette){sStreakPalette, TAG_STREAK};
    LoadSpritePalette(&pal);
    for (i = 0; i < NUM_STREAKS; i++)
    {
        sSoar->streakSpriteIds[i] = CreateSprite(&sStreakTemplate, 0, 0, 3);
        gSprites[sSoar->streakSpriteIds[i]].invisible = TRUE;
    }

    sSoar->mountSpriteId = CreateSprite(&sMountTemplate, 0, 0, 2);
    sSoar->riderSpriteId = CreateSprite(&sRiderTemplate, 0, 0, 1);
    for (i = 0; i < NUM_MARKERS; i++)
    {
        sSoar->markerSpriteIds[i] = CreateSprite(&sMarkerTemplate, 0, 0, 3);
        gSprites[sSoar->markerSpriteIds[i]].invisible = TRUE;
    }

    sheet = (struct SpriteSheet){sBirdShadowGfx, sizeof(sBirdShadowGfx), TAG_BIRD_SHADOW}; // the birds' and the clouds'
    LoadSpriteSheet(&sheet);
    pal = (struct SpritePalette){sBirdShadowPalette, TAG_BIRD_SHADOW};
    LoadSpritePalette(&pal);
    sheet = (struct SpriteSheet){sCloudGfx, sizeof(sCloudGfx), TAG_CLOUD};
    LoadSpriteSheet(&sheet);
    pal = (struct SpritePalette){sCloudPalette, TAG_CLOUD};
    LoadSpritePalette(&pal);
    sSoar->cloudSpriteId = CreateSprite(&sCloudTemplate, 0, 0, 0);
    sSoar->cloudShadowSpriteId = CreateSprite(&sBirdShadowTemplate, 0, 0, 5);
    gSprites[sSoar->cloudSpriteId].invisible = gSprites[sSoar->cloudShadowSpriteId].invisible = TRUE;

    sSoar->birdSpriteId = sSoar->birdShadowSpriteId = sSoar->rainbowSpriteId = MAX_SPRITES;
    if (sSoar->bird >= 0)
    {
        const struct JadeSoarBird *b = &sJadeSoarBirds[sSoar->bird];
        u32 frameDim = b->big ? 64 : 32;

        LoadOverworldPicSized(b->pic, sSoar->birdGfx, frameDim);
        sheet = (struct SpriteSheet){sSoar->birdGfx, 6 * frameDim * frameDim / 2, TAG_BIRD};
        LoadSpriteSheet(&sheet);
        pal = (struct SpritePalette){gSpeciesInfo[b->species].overworldPalette, TAG_BIRD};
        LoadSpritePalette(&pal);
        sSoar->birdSpriteId = CreateSprite(b->big ? &sBigBirdTemplate : &sBirdTemplate, 0, 0, 0);
        sSoar->birdShadowSpriteId = CreateSprite(&sBirdShadowTemplate, 0, 0, 5);
        if (sSoar->bird == JADE_SOAR_BIRD_HO_OH)
            CreateRainbow();
    }

    CreateSkyTrainers(); // G13-o

    sSoar->mirage = JadeMirage_GetTodaysSpot();
    CreateMirage();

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

// Today's Mirage spot (G13-f): its island, in the shown season's colours.
static void CreateMirage(void)
{
    u32 type = sJadeSoarMirages[sSoar->mirage].type, pic = type * JADE_SEASON_COUNT + JadeSeason_GetShown();
    struct SpriteSheet sheet = {&sMirageGfx[pic * SKY_ISLE_SIZE / sizeof(u32)], SKY_ISLE_SIZE, TAG_MIRAGE};
    struct SpritePalette pal = {&sMiragePalettes[pic * 16], TAG_MIRAGE};

    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&pal);
    for (u32 i = 0; i < ARRAY_COUNT(sSoar->mirageSpriteIds); i++)
    {
        sSoar->mirageSpriteIds[i] = CreateSprite(&sMirageTemplate, 0, 0, 6);
        gSprites[sSoar->mirageSpriteIds[i]].oam.tileNum += i * 64;
    }
}

static void UpdateMirage(void)
{
    const struct JadeSoarMirage *m = &sJadeSoarMirages[sSoar->mirage];

    for (u32 i = 0; i < ARRAY_COUNT(sSoar->mirageSpriteIds); i++)
    {
        struct Sprite *part = &gSprites[sSoar->mirageSpriteIds[i]];

        part->x = m->x - sSoar->camX + ((i & 1) ? 32 : -32);
        part->y = m->y - sSoar->camY + ((i & 2) ? 32 : -32);
        part->invisible = part->x < -32 || part->y < -32 || part->x > DISPLAY_WIDTH + 32 || part->y > DISPLAY_HEIGHT + 32;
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

// G13-m: a 64x32 rainbow, drawn here: six bands of an arc whose middle is at the bottom centre, blended with the map.
static void CreateRainbow(void)
{
    static const u16 sRainbowPalette[16] =
    {
        RGB(0, 0, 0), RGB(31, 8, 8), RGB(31, 19, 6), RGB(31, 29, 8), RGB(10, 26, 10), RGB(8, 16, 31), RGB(19, 10, 28),
    };
    struct SpriteSheet sheet = {sSoar->rainbowGfx, sizeof(sSoar->rainbowGfx), TAG_RAINBOW};
    struct SpritePalette pal = {sRainbowPalette, TAG_RAINBOW};
    u8 *px = (u8 *)sSoar->rainbowGfx;

    CpuFill32(0, sSoar->rainbowGfx, sizeof(sSoar->rainbowGfx));
    for (s32 y = 0; y < 32; y++)
    {
        for (s32 x = 0; x < 64; x++)
        {
            s32 dx = x * 2 - 63, dy = (y - 32) * 2;   // half pixels from the arc's middle
            s32 r2 = dx * dx + dy * dy, band = -1;

            for (s32 i = 0; i < 6; i++) // outer red at radius 30 down to inner violet at 20, two pixels each
            {
                s32 outer = (60 - i * 4), inner = (60 - i * 4 - 4);
                if (r2 < outer * outer && r2 >= inner * inner)
                    band = i;
            }
            if (band < 0)
                continue;
            {
                u32 tile = (y / 8) * 8 + x / 8, off = tile * 32 + (y % 8) * 4 + (x % 8) / 2;
                if (x & 1)
                    px[off] |= (band + 1) << 4;
                else
                    px[off] |= band + 1;
            }
        }
    }
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&pal);
    sSoar->rainbowSpriteId = CreateSprite(&sRainbowTemplate, 0, 0, 6);
}

static void UpdateBird(void)
{
    static const u8 sFrameOfDir[] = {0, 2, 4, 4};
    struct Sprite *bird, *shadow;
    u32 dir, flap = (sSoar->timer >> 3) & 1;
    bool32 big;
    s32 x, y;

    if (sSoar->birdSpriteId == MAX_SPRITES)
        return;
    bird = &gSprites[sSoar->birdSpriteId];
    shadow = &gSprites[sSoar->birdShadowSpriteId];
    JadeSoar_GetBirdPos(sSoar->bird, sSoar->timer, &x, &y);
    dir = GetBirdDir(sSoar->bird, sSoar->timer);
    big = sJadeSoarBirds[sSoar->bird].big;
    bird->oam.tileNum = GetSpriteTileStartByTag(TAG_BIRD) + (sFrameOfDir[dir] + flap) * (big ? 64 : 16);
    bird->oam.matrixNum = (dir == 3) ? ST_OAM_HFLIP : 0;
    bird->x = x - sSoar->camX;
    bird->y = y - sSoar->camY - ((sSoar->timer >> 4) & 1);
    shadow->x = x - sSoar->camX;
    shadow->y = y + (big ? BIG_BIRD_HEIGHT : BIRD_HEIGHT) - sSoar->camY + 8;
    bird->invisible = bird->x < -64 || bird->y < -64 || bird->x > DISPLAY_WIDTH + 64 || bird->y > DISPLAY_HEIGHT + 64;
    shadow->invisible = bird->invisible;
    if (sSoar->rainbowSpriteId != MAX_SPRITES)
    {
        struct Sprite *rainbow = &gSprites[sSoar->rainbowSpriteId];
        const struct JadeSoarBird *b = &sJadeSoarBirds[sSoar->bird];

        rainbow->x = b->x - sSoar->camX;
        rainbow->y = b->y - 24 - sSoar->camY; // its arc's feet on the mountain, the top above Ho-Oh's loop
        rainbow->invisible = rainbow->x < -48 || rainbow->y < -32 || rainbow->x > DISPLAY_WIDTH + 48 || rainbow->y > DISPLAY_HEIGHT + 32;
    }
}

// Flying into it. After its battle the rider has to fly off first, or the next one would start at once.
static bool32 IsTouchingBird(void)
{
    s32 x, y, dx, dy;

    if (sSoar->bird < 0)
        return FALSE;
    JadeSoar_GetBirdPos(sSoar->bird, sSoar->timer, &x, &y);
    dx = abs((sSoar->x >> 4) - x);
    dy = abs((sSoar->y >> 4) - 3 - y); // the rider's middle
    if (sSoar->birdClear)
    {
        if (dx > BIRD_CLEAR || dy > BIRD_CLEAR)
            sSoar->birdClear = FALSE;
        return FALSE;
    }
    if (sJadeSoarBirds[sSoar->bird].big)
        return dx < BIG_BIRD_TOUCH_X && dy < BIG_BIRD_TOUCH_Y;
    return dx < BIRD_TOUCH_X && dy < BIRD_TOUCH_Y;
}

// While boosting a new streak every few frames, a little ahead of the rider, and each one streams back past them.
static void UpdateStreaks(s32 sx, s32 sy)
{
    u32 i;

    // a turn clears the old way's streaks at once (user, 2026-12-30: right, up, right, up drew a + where they crossed)
    if ((sSoar->boostDx || sSoar->boostDy)
     && (sSoar->boostDx != sSoar->streakDx || sSoar->boostDy != sSoar->streakDy))
    {
        for (i = 0; i < NUM_STREAKS; i++)
            sSoar->streakLife[i] = 0;
        sSoar->streakDx = sSoar->boostDx;
        sSoar->streakDy = sSoar->boostDy;
    }

    if ((sSoar->boostDx || sSoar->boostDy) && sSoar->state == SOAR_FLY && !(sSoar->timer & 1))
    {
        for (i = 0; i < NUM_STREAKS; i++)
        {
            struct Sprite *streak;
            s32 across = (s32)(Random() % 48) - 24, ahead = 8 + Random() % 24;

            if (sSoar->streakLife[i] || sSoar->streakSpriteIds[i] == MAX_SPRITES)
                continue;
            streak = &gSprites[sSoar->streakSpriteIds[i]];
            sSoar->streakLife[i] = STREAK_LIFE;
            sSoar->streakVx[i] = -sSoar->boostDx * STREAK_SPEED;
            sSoar->streakVy[i] = -sSoar->boostDy * STREAK_SPEED;
            if (sSoar->boostDx)
            {
                streak->x = sx + sSoar->boostDx * ahead;
                streak->y = sy - 4 + (sSoar->boostDy ? sSoar->boostDy * ahead : 0) + across / 2;
            }
            else
            {
                streak->x = sx + across;
                streak->y = sy - 4 + sSoar->boostDy * ahead;
            }
            streak->oam.tileNum = GetSpriteTileStartByTag(TAG_STREAK) + (sSoar->boostDx ? 0 : 4);
            break;
        }
    }
    for (i = 0; i < NUM_STREAKS; i++)
    {
        struct Sprite *streak;

        if (sSoar->streakSpriteIds[i] == MAX_SPRITES)
            continue;
        streak = &gSprites[sSoar->streakSpriteIds[i]];
        if (!sSoar->streakLife[i])
        {
            streak->invisible = TRUE;
            continue;
        }
        sSoar->streakLife[i]--;
        streak->x += sSoar->streakVx[i];
        streak->y += sSoar->streakVy[i];
        streak->invisible = FALSE;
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
    UpdateMirage();
    UpdateBird();
    UpdateCloud();
    UpdateSkyTrainers();
    mount->oam.tileNum = GetSpriteTileStartByTag(TAG_MOUNT) + (frame + flap) * 16;
    rider->oam.tileNum = GetSpriteTileStartByTag(TAG_RIDER) + frame * 16;
    mount->oam.matrixNum = rider->oam.matrixNum = (sSoar->dir == 3) ? ST_OAM_HFLIP : 0;
    mount->x = rider->x = sx;
    mount->y = sy + 2 - bob;
    rider->y = sy - 8 - bob;
    UpdateStreaks(sx, sy);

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
    u16 map = GetSpot(spot)->landMap;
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
        ShowPlate(WIN_NAME, spot, JadeSoar_IsSpotSecret(spot) ? sText_Secret : GetSpot(spot)->name);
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
    // the boost's whoosh, as it starts (not again until a short while after the last)
    if (sSoar->boostSeWait)
        sSoar->boostSeWait--;
    if (speed == SPEED_FAST && (dx || dy))
    {
        if (!sSoar->boostDx && !sSoar->boostDy && !sSoar->boostSeWait)
            PlaySE(SE_M_FLY);
        sSoar->boostSeWait = BOOST_SE_GAP;
        sSoar->boostDx = dx;
        sSoar->boostDy = dy;
    }
    else
    {
        sSoar->boostDx = sSoar->boostDy = 0;
    }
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
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    FreeAllWindowBuffers();
    ResetSpriteData();
    FreeAllSpritePalettes();
    TRY_FREE_AND_SET_NULL(sSoar);
}

static void Land(void)
{
    const struct JadeSoarSpot *spot = GetSpot(sSoar->landSpot);
    u16 map = spot->landMap;

    FreeSoar();
    Overworld_ResetStateAfterFly();
    SetWarpDestination(map >> 8, map & 0xFF, WARP_ID_NONE, spot->landX, spot->landY);
    WarpIntoMap();
    SetMainCallback2(CB2_LoadMap);
    SetFieldCallbackFlyIntoMap();  // Fly's landing animation once the map has faded in
}

// ------------------------------------------------------------------ the birds' cry and battles (G19-r)
// A plain box in palette 15 (the plates' palette, so they go while it shows; UpdateWindows brings them back).
static void ShowBirdCryText(const u8 *text, u32 y)
{
    u32 w = sSoarWindowTemplates[WIN_MSG].width * 8, h = sSoarWindowTemplates[WIN_MSG].height * 8;

    MapNamePopUp_ClearThemedPlate(WIN_NAME);
    MapNamePopUp_ClearThemedPlate(WIN_LAND);
    LoadPalette(gStandardMenuPalette, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    FillWindowPixelBuffer(WIN_MSG, PIXEL_FILL(2));
    FillWindowPixelRect(WIN_MSG, PIXEL_FILL(3), 1, 1, w - 2, h - 2);
    FillWindowPixelRect(WIN_MSG, PIXEL_FILL(1), 2, 2, w - 4, h - 4);
    PutWindowTilemap(WIN_MSG);
    AddTextPrinterParameterized(WIN_MSG, FONT_NORMAL, text, 8, y, GetPlayerTextSpeedDelay(), NULL);
    CopyWindowToVram(WIN_MSG, COPYWIN_FULL);
}

static void HideBirdCryText(void)
{
    ClearWindowTilemap(WIN_MSG);
    CopyWindowToVram(WIN_MSG, COPYWIN_MAP);
    sSoar->spotUnder = -2; // the plates are drawn again
    sSoar->landShown = FALSE;
}

static void CB2_EndBirdBattle(void);

static void StartBirdBattle(void)
{
    const struct JadeSoarBird *bird = &sJadeSoarBirds[sSoar->bird];
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    struct PokemonTemplate wild = {
        .species = bird->species,
        .level = bird->level,
        .gender = MON_GENDER_RANDOM,
        .nature = NATURE_RANDOM,
        .origin = STATIC_WILDMON_ORIGIN,
        .ivs = {USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS},
    };
    u32 metLocation = bird->mapsec;

    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        wild.moves[i] = bird->moves[i];
    sSoarResume.x = sSoar->x;
    sSoarResume.y = sSoar->y;
    sSoarResume.dir = sSoar->dir;
    sSoarResume.timer = sSoar->timer;
    sSoarResume.resume = TRUE;
    sSoarResume.bird = sSoar->bird;
    sBirdBattle = sSoar->bird + 1;
    FreeSoar();
    ZeroEnemyPartyMons();
    CreateMonFromTemplate(mon, &wild);
    SetMonData(mon, MON_DATA_MET_LOCATION, &metLocation);
    gMain.savedCallback = CB2_EndBirdBattle;
    gBattleTypeFlags = BATTLE_TYPE_LEGENDARY;
    IncrementGameStat(GAME_STAT_TOTAL_BATTLES);
    IncrementGameStat(GAME_STAT_WILD_BATTLES);
    SetMainCallback2(CB2_InitBattle);
}

static void CB2_EndBirdBattle(void)
{
    u32 bird = sBirdBattle - 1;
    bool32 cloud = (sBirdBattle == SOAR_BATTLE_CLOUD);
    bool32 trainer = (sBirdBattle == SOAR_BATTLE_TRAINER);

    sBirdBattle = 0;
    if (trainer) // G13-o: the Pokémon that couldn't fly come back, whatever the outcome
        JadeSky_RestorePlayerParty();
    CpuFill16(0, (void *)(BG_PLTT), BG_PLTT_SIZE);
    ResetOamRange(0, 128);
    if (gBattleOutcome == B_OUTCOME_LOST || gBattleOutcome == B_OUTCOME_DREW || gBattleOutcome == B_OUTCOME_FORFEITED)
    {
        sSoarResume.resume = FALSE;
        Overworld_ResetStateAfterFly();
        SetMainCallback2(CB2_WhiteOut);
        return;
    }
    if (trainer)
    {
        JadeSky_SetBeaten(sSkyBattleSlot);
        sSoarResume.skyReward = sSkyBattleSlot + 1;
    }
    else if (!cloud)
    {
        JadeSoar_OnBirdBattleEnd(bird, gBattleOutcome);
    }
    if (B_TOXIC_REVERSAL >= GEN_5) // as after any wild battle
    {
        u32 poison = STATUS1_POISON;

        for (u32 i = 0; i < PARTY_SIZE; i++)
        {
            if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_STATUS) == STATUS1_TOXIC_POISON)
                SetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_STATUS, &poison);
        }
    }
    SetMainCallback2(CB2_JadeSoar);
}

static void Task_JadeSoar(u8 taskId)
{
    sSoar->timer++;
    switch (sSoar->state)
    {
    case SOAR_FADE_IN:
        if (gPaletteFade.active)
            break;
        sSoar->state = SOAR_FLY;
        // G13-o: back from beating a Sky Trainer: its Feathers and Gem.
        if (sSoarResume.skyReward > 0)
        {
            u32 slot = sSoarResume.skyReward - 1;

            sSoarResume.skyReward = 0;
            JadeSky_GiveRewards(sSoar->skyDay.trainer[slot], JadeSky_GetTier(), gStringVar4);
            PlayFanfare(MUS_OBTAIN_ITEM);
            ShowBirdCryText(gStringVar4, 4);
            sSoar->state = SOAR_SKY_REWARD;
        }
        // G19-s: the last of the three birds is done; Lugia answers from the deep (once).
        else if (JadeLugia_HasAwoken() && !FlagGet(FLAG_JADE_LUGIA_STIRRED))
        {
            FlagSet(FLAG_JADE_LUGIA_STIRRED);
            PlayCry_ByMode(SPECIES_LUGIA, 0, CRY_MODE_WEAK);
            sSoar->msgText = sText_LugiaStirs;
            sSoar->landTimer = 0;
            sSoar->state = SOAR_CRY;
        }
        // G13-m: Ho-Oh's flight, from the ground (not back from its battle): its cry and the rainbow's line.
        else if (sSoar->bird == JADE_SOAR_BIRD_HO_OH && !sSoar->birdClear)
        {
            PlayCry_ByMode(SPECIES_HO_OH, 0, CRY_MODE_ENCOUNTER);
            sSoar->msgText = sText_Rainbow;
            sSoar->landTimer = 0;
            sSoar->state = SOAR_CRY;
        }
        // The first flight in a bird's season: its cry, from somewhere out of sight.
        else if (sSoar->bird >= 0 && sJadeSoarBirds[sSoar->bird].heardFlag != 0 && !FlagGet(sJadeSoarBirds[sSoar->bird].heardFlag))
        {
            FlagSet(sJadeSoarBirds[sSoar->bird].heardFlag);
            PlayCry_ByMode(sJadeSoarBirds[sSoar->bird].species, 0, CRY_MODE_ENCOUNTER);
            sSoar->msgText = sText_BirdCry;
            sSoar->landTimer = 0;
            sSoar->state = SOAR_CRY;
        }
        break;
    case SOAR_CRY:
        if (++sSoar->landTimer == 40)
            ShowBirdCryText(sSoar->msgText, sSoar->msgText == sText_BirdCry ? 12 : 4);
        if (sSoar->landTimer > 40 && !IsTextPrinterActiveOnWindow(WIN_MSG) && JOY_NEW(A_BUTTON | B_BUTTON))
        {
            HideBirdCryText();
            sSoar->state = SOAR_FLY;
        }
        break;
    case SOAR_BIRD_TOUCH:
        if (++sSoar->landTimer == 40)
        {
            PlayMapChosenOrBattleBGM(MUS_RG_VS_LEGEND);
            BeginNormalPaletteFade(PALETTES_ALL, 1, 0, 16, RGB_BLACK);
            sSoar->state = SOAR_BIRD_FADE;
        }
        break;
    case SOAR_BIRD_FADE:
        if (!gPaletteFade.active)
        {
            DestroyTask(taskId);
            StartBirdBattle();
            return;
        }
        break;
    case SOAR_CLOUD_TOUCH: // the cloud bursts with a gust
        if (++sSoar->landTimer == 30)
        {
            PlayMapChosenOrBattleBGM(MUS_VS_WILD);
            BeginNormalPaletteFade(PALETTES_ALL, 1, 0, 16, RGB_BLACK);
            sSoar->state = SOAR_CLOUD_FADE;
        }
        break;
    case SOAR_CLOUD_FADE:
        if (!gPaletteFade.active)
        {
            DestroyTask(taskId);
            StartCloudBattle();
            return;
        }
        break;
    case SOAR_SKY_REWARD:
        if (!IsTextPrinterActiveOnWindow(WIN_MSG) && IsFanfareTaskInactive() && JOY_NEW(A_BUTTON | B_BUTTON))
        {
            HideBirdCryText();
            sSoar->state = SOAR_FLY;
        }
        break;
    case SOAR_SKY_TALK:
    {
        u32 slot = sSoar->skySlot, index = sSoar->skyDay.trainer[slot];
        bool32 canBattle = JadeSky_PlayerCanBattle();

        if (++sSoar->landTimer == 8)
            ShowBirdCryText(canBattle ? JadeSky_GetIntroText(index) : JadeSky_GetRefuseText(index), 4);
        if (sSoar->landTimer > 8 && !IsTextPrinterActiveOnWindow(WIN_MSG) && JOY_NEW(A_BUTTON | B_BUTTON))
        {
            HideBirdCryText();
            if (canBattle)
            {
                SetSkyTrainerBattleParams(slot);
                PlayMapChosenOrBattleBGM(0);
                BeginNormalPaletteFade(PALETTES_ALL, 1, 0, 16, RGB_BLACK);
                sSoar->state = SOAR_SKY_FADE;
            }
            else // no one to battle with: it won't stop the rider again until they fly off
            {
                sSoar->skyClear[slot] = TRUE;
                sSoar->skySlot = -1;
                PlayNewMapMusic(SOAR_MUSIC);
                sSoar->state = SOAR_FLY;
            }
        }
        break;
    }
    case SOAR_SKY_FADE:
        if (!gPaletteFade.active)
        {
            DestroyTask(taskId);
            StartSkyTrainerBattle();
            return;
        }
        break;
    case SOAR_FLY:
    {
        s32 skySlot;

        Fly();
        UpdateWindows();
        StepCloud();
        StepSkyTrainers();
        skySlot = FindSkyMeeting();
        if (skySlot >= 0) // G13-o: flown into a Sky Trainer
        {
            sSoar->skySlot = skySlot;
            sSoar->landTimer = 0;
            PlayNewMapMusic(MUS_ENCOUNTER_COOL);
            FaceSkyTrainer(skySlot);
            sSoar->state = SOAR_SKY_TALK;
        }
        else if (IsTouchingCloud())
        {
            PlaySE(SE_M_GUST);
            sSoar->cloudLife = CLOUD_LIFE - 120; // it blinks away
            sSoar->landTimer = 0;
            sSoar->state = SOAR_CLOUD_TOUCH;
        }
        else if (IsTouchingBird())
        {
            PlayCry_ByMode(sJadeSoarBirds[sSoar->bird].species, 0, CRY_MODE_ENCOUNTER);
            sSoar->landTimer = 0;
            sSoar->state = SOAR_BIRD_TOUCH;
        }
        else if (JOY_NEW(A_BUTTON) && sSoar->landShown)
        {
            PlaySE(SE_SELECT);
            sSoar->landSpot = sSoar->spotUnder;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            sSoar->state = SOAR_LAND_FADE;
        }
        break;
    }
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
    RunTextPrinters();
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
        if (sSoarResume.resume) // back from a bird's battle (G19-r)
        {
            sSoar->x = sSoarResume.x;
            sSoar->y = sSoarResume.y;
            sSoar->dir = sSoarResume.dir;
            sSoar->timer = sSoarResume.timer;
            sSoar->birdClear = TRUE;
            sSoarResume.resume = FALSE;
        }
        else
        {
            s32 px, py;
            JadeSoar_GetStartPos(&px, &py);
            sSoar->x = px << 4;
            sSoar->y = py << 4;
        }
        sSoar->bird = JadeSoar_GetBirdOut();
        if (sSoar->birdClear && sSoarResume.bird >= 0 && !FlagGet(sJadeSoarBirds[sSoarResume.bird].defeatFlag))
            sSoar->bird = sSoarResume.bird; // ran from it: the same one flies on (Ho-Oh's rain was already used up)
        if (!sSoar->birdClear && sSoar->bird == JADE_SOAR_BIRD_HO_OH)
            FlagClear(FLAG_JADE_SOAR_AFTER_RAIN); // G13-m: this flight uses the rain up
        sSoar->cloudWait = sCloudSoon ? 90 : NextCloudWait();
        sSoar->spotUnder = -1;
        PlaceSkyTrainers(); // G13-o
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
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG1);          // the bird's shadow is see-through
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(7, 9));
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
