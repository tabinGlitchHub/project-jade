// Project Jade, Theta chapter T5b: the meteor run. See include/jade_meteor_run.h and THETA_CHAPTER.md §8b.
//
// The view is from behind: Rayquaza near the bottom of the screen with the player on its back, flying north while
// meteors fall toward it. In normal flight it shows down to the end of its first band (the red-ringed segment under
// the rider, sprite rows 0-63; user, 2026-12-25); Dragon Rush (A, when the meter is full) switches to the rush
// frame and raises it fully into view with a shake, a green glow and its sounds, smashing every rock in the way.
// Hits cost HP by size (10, 20, 30; 200 HP on Normal, 150 on Hard, 130 on Radical); at 0 HP the run starts over and
// the Nuggets picked up are lost. Some meteors hold a Nugget (30% of medium) or a Big Nugget (10% of big), and 5% are
// gold (10 Big Nuggets). Nothing gives the plain ones away, it's a surprise; all pay out only when Dragon Rush breaks
// them (user, 2026-12-25).
//
// Screen: BG3 the cutscene backdrop (static), BG2 and BG1 two star layers scrolling at different speeds, BG0 the HUD
// (progress bar to the great meteor, the boost meter, HP, the Nugget counts) and the text box that explains the run
// at the start. The ride is 96 tall (user's pick), made
// of 64x64 + 64x32 + three 16x32 OAM pieces moved together. The graphics and the fixed wave table come from
// jade/tools/meteor_run_gfx.py.

#include "global.h"
#include "bg.h"
#include "difficulty.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "item_icon.h"
#include "jade_meteor_run.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "pokemon.h"
#include "random.h"
#include "sprite.h"
#include "task.h"
#include "string_util.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

#include "data/jade_meteor_run.h"

static const u32 sBackdropTiles[] = INCBIN_U32("graphics/jade_meteor_run/backdrop_tiles.bin");
static const u16 sBackdropMap[] = INCBIN_U16("graphics/jade_meteor_run/backdrop_map.bin");
static const u16 sBackdropPal[] = INCBIN_U16("graphics/jade_meteor_run/backdrop.gbapal.bin");
static const u32 sRideGfx[] = INCBIN_U32("graphics/jade_meteor_run/ride.bin");
static const u16 sRidePal[] = INCBIN_U16("graphics/jade_meteor_run/ride.gbapal.bin");
static const u32 sRocks64Gfx[] = INCBIN_U32("graphics/jade_meteor_run/meteors_64.bin");
static const u32 sRocks32Gfx[] = INCBIN_U32("graphics/jade_meteor_run/meteors_32.bin");
static const u32 sRocks16Gfx[] = INCBIN_U32("graphics/jade_meteor_run/meteors_16.bin");
static const u16 sRocksPal[] = INCBIN_U16("graphics/jade_meteor_run/meteors.gbapal.bin");
static const u32 sGreatGfx[] = INCBIN_U32("graphics/jade_meteor_run/great.bin");
static const u16 sGreatPal[] = INCBIN_U16("graphics/jade_meteor_run/great.gbapal.bin");
static const u16 sGoldPal[] = INCBIN_U16("graphics/jade_meteor_run/gold.gbapal.bin");

// The run's music: a one-line switch.
#define METEOR_RUN_MUSIC MUS_VS_RAYQUAZA

// ------------------------------------------------------------------ layout and timing
#define RIDE_W            80        // the ride's canvas (the plain frame is 48 wide, centred)
#define RIDE_H            96
#define RIDE_Y_NORMAL     (DISPLAY_HEIGHT - 64)   // rows 0-63 on screen: down to the end of the first band
#define RIDE_Y_RUSH       (DISPLAY_HEIGHT - RIDE_H)
#define RIDE_TILES        120       // a frame: 64 + 32 + 3 * 8
#define RIDE_X_MIN        40
#define RIDE_X_MAX        (DISPLAY_WIDTH - 40)
#define RIDE_SPEED        32        // 1/16 px a frame: 2 px
#define HIT_HALF_W        13        // the body's half-width
#define HIT_TOP           8         // sprite rows the hit box covers: the head to the end of the first band
#define HIT_BOTTOM        64

#define RUSH_RISE         10        // frames: up into full view (ease-out)
#define RUSH_HOLD         40        // the rush itself
#define RUSH_FALL         24        // back down (ease in-out); the plain frame from a third of the way
#define RUSH_ACTIVE       (RUSH_RISE + RUSH_HOLD)
#define RUSH_TOTAL        (RUSH_RISE + RUSH_HOLD + RUSH_FALL)
#define METER_FULL        120       // frames to refill the boost after a rush (2 s; was 5, then 3, user 2026-12-25)
#define JOLT_FRAMES       6         // the screen's jolt when the boost starts
#define HIT_SHAKE_FRAMES  16
#define DOWN_FRAMES       48        // HP at 0: the pause before the fade back to the start

#define SCROLL_NEAR       32        // 1/16 px a frame; doubled in the rush
#define SCROLL_FAR        12
#define SCROLL_ROCKS      16        // added to each rock's own speed; doubled in the rush

#define MAX_ROCKS         12
#define MAX_FRAGMENTS     16
#define FRAGMENT_LIFE     24

#define GLOW_COLOR        RGB(12, 31, 12)   // meeting 7's green
#define GLOW_PEAK         6                 // of 16
#define GLOW_BASE         2
#define GLOW_PERIOD       16

#define TAG_RIDE   0x7A20
#define TAG_ROCK64 0x7A21
#define TAG_ROCK32 0x7A22
#define TAG_ROCK16 0x7A23
#define TAG_GREAT  0x7A24
#define TAG_GOLD_PAL 0x7A25
#define TAG_ICON_NUGGET 0x7A27
#define TAG_ICON_BIG    0x7A28
#define TAG_ROCKS_PAL TAG_ROCK64

// BG layout: the backdrop's tiles fill char blocks 0-1; stars, HUD and the text windows share char block 2.
#define MAP_HUD      28
#define MAP_NEAR     29
#define MAP_FAR      30
#define MAP_BACKDROP 31
#define PAL_MSG      13
#define PAL_STARS    14
#define PAL_HUD      15

// tiles in char block 2
enum {
    T_EMPTY,
    T_STAR_DIM, T_STAR_SMALL, T_STAR_WHITE, T_STAR_CROSS, T_STAR_PAIR,
    T_CAP_L = 16, T_CAP_R,
    T_FILL_PROGRESS = 18,      // 9 tiles each: 0-8 columns filled
    T_FILL_BOOST = 27,
    T_FILL_FULL = 36,
    T_FILL_HP_GREEN = 45,
    T_FILL_HP_YELLOW = 54,
    T_FILL_HP_RED = 63,
    T_A_DIM = 72, T_A_LIT, T_GOAL, T_HP_H, T_HP_P,
    T_COUNT,
};
#define NUM_FILL_KINDS 6
#define FRAME_BASE_TILE  0x60      // the message box frame (14 tiles)
#define TEXT_BASE_BLOCK  0x80      // 27 x 4
#define COUNT_BASE_BLOCK 0xF0      // 3 x 6

// HUD palette (BG 15): the start menu's teal-jade (G21-c), the boost's greens, the Cosmic Rune's purple and pink,
// and the battle HP bar's green, yellow and red.
enum { H_CLEAR, H_DARK, H_LIGHT, H_PROGRESS, H_EMPTY, H_BOOST, H_FULL, H_PURPLE, H_PINK, H_HP_GREEN, H_HP_YELLOW, H_HP_RED, H_LABEL };
static const u16 sHudPal[16] =
{
    RGB(0, 0, 0), RGB(2, 6, 7), RGB(29, 31, 30), RGB(9, 25, 19), RGB(3, 5, 8), RGB(15, 29, 13), RGB(29, 31, 16),
    RGB(14, 13, 24), RGB(31, 11, 17), RGB(7, 29, 10), RGB(31, 25, 3), RGB(31, 8, 6), RGB(31, 23, 8),
};
static const u16 sStarsPal[16] = {RGB(0, 0, 0), RGB(31, 31, 31), RGB(21, 22, 27), RGB(13, 14, 22)};

#define PROGRESS_COL 1     // left cap; the fill runs PROGRESS_COL+1 .. +PROGRESS_TILES, then the right cap
#define PROGRESS_TILES 18
#define BOOST_COL 23       // the A icon, then the left cap, BOOST_TILES fills and the right cap
#define BOOST_TILES 3
#define HP_COL 1           // "HP", then the left cap, HP_TILES fills and the right cap
#define HP_TILES 10
#define HUD_ROW 1
#define HP_ROW 2

// the Nugget counts, top right under the boost meter: an item icon and "xN"
#define ICON_X 207
#define ICON_Y_NUGGET 38
#define ICON_Y_BIG 62
#define COUNT_TOP 3

enum { WIN_TEXT, WIN_COUNT };
static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_TEXT] = {.bg = 0, .tilemapLeft = 2, .tilemapTop = 15, .width = 27, .height = 4, .paletteNum = PAL_MSG, .baseBlock = TEXT_BASE_BLOCK},
    [WIN_COUNT] = {.bg = 0, .tilemapLeft = 27, .tilemapTop = COUNT_TOP, .width = 3, .height = 6, .paletteNum = PAL_HUD, .baseBlock = COUNT_BASE_BLOCK},
    DUMMY_WIN_TEMPLATE
};
static const u8 sCountColors[] = {TEXT_COLOR_TRANSPARENT, H_LIGHT, H_DARK};

// The text box when the run loads (user, 2026-12-25), a page at a time; and the one when HP runs out.
static const u8 *const sIntroPages[] =
{
    COMPOUND_STRING("Ride Rayquaza to the great meteor!\nThe top bar shows how far it is."),
    COMPOUND_STRING("Steer with {DPAD_LEFTRIGHT} to dodge the meteors.\nIf HP runs out, the run starts over."),
    COMPOUND_STRING("When the meter fills, press {A_BUTTON} for a\nDragon Rush that smashes meteors!"),
    COMPOUND_STRING("Some smashed meteors hold Nuggets!\nIf the run starts over, they're lost."),
};
static const u8 sText_Down[] = _("Rayquaza took too many hits!\nBack to the start of the run.");
static const u8 sText_DownLost[] = _("Rayquaza took too many hits! Back to\nthe start, and the Nuggets are lost.");

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 2, .mapBaseIndex = MAP_HUD,      .screenSize = 0, .paletteMode = 0, .priority = 0},
    {.bg = 1, .charBaseIndex = 2, .mapBaseIndex = MAP_NEAR,     .screenSize = 0, .paletteMode = 0, .priority = 2},
    {.bg = 2, .charBaseIndex = 2, .mapBaseIndex = MAP_FAR,      .screenSize = 0, .paletteMode = 0, .priority = 3},
    {.bg = 3, .charBaseIndex = 0, .mapBaseIndex = MAP_BACKDROP, .screenSize = 0, .paletteMode = 0, .priority = 3},
};

// ------------------------------------------------------------------ sprites
#define OAM_DATA(dim) {.shape = SPRITE_SHAPE(dim), .size = SPRITE_SIZE(dim), .priority = 1}
static const struct OamData sOam64x64 = OAM_DATA(64x64);
static const struct OamData sOam64x32 = OAM_DATA(64x32);
static const struct OamData sOam16x32 = OAM_DATA(16x32);
static const struct OamData sOam32x32 = OAM_DATA(32x32);
static const struct OamData sOam16x16 = OAM_DATA(16x16);
static const struct OamData sOamGreat =
{
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 1,
};

#define TEMPLATE(tile, pal, oamData) {.tileTag = tile, .paletteTag = pal, .oam = oamData, .anims = gDummySpriteAnimTable, \
    .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy}
static const struct SpriteTemplate sRideTemplates[] =
{
    TEMPLATE(TAG_RIDE, TAG_RIDE, &sOam64x64),
    TEMPLATE(TAG_RIDE, TAG_RIDE, &sOam64x32),
    TEMPLATE(TAG_RIDE, TAG_RIDE, &sOam16x32),
    TEMPLATE(TAG_RIDE, TAG_RIDE, &sOam16x32),
    TEMPLATE(TAG_RIDE, TAG_RIDE, &sOam16x32),
};
// the pieces: top-left in the 80x96 canvas, size, first tile in the frame
static const struct { u8 x, y, w, h, tile; } sRidePieces[] =
{
    {0, 0, 64, 64, 0}, {0, 64, 64, 32, 64}, {64, 0, 16, 32, 96}, {64, 32, 16, 32, 104}, {64, 64, 16, 32, 112},
};
#define NUM_PIECES ARRAY_COUNT(sRidePieces)

static const struct SpriteTemplate sRock64Template = TEMPLATE(TAG_ROCK64, TAG_ROCKS_PAL, &sOam64x64);
static const struct SpriteTemplate sRock32Template = TEMPLATE(TAG_ROCK32, TAG_ROCKS_PAL, &sOam32x32);
static const struct SpriteTemplate sRock16Template = TEMPLATE(TAG_ROCK16, TAG_ROCKS_PAL, &sOam16x16);
static const struct SpriteTemplate sGreatTemplate = TEMPLATE(TAG_GREAT, TAG_GREAT, &sOamGreat);
static const struct SpriteTemplate sGold32Template = TEMPLATE(TAG_ROCK32, TAG_GOLD_PAL, &sOam32x32);
static const struct SpriteTemplate sGold16Template = TEMPLATE(TAG_ROCK16, TAG_GOLD_PAL, &sOam16x16);

// the ride's jitter in the rush, one step a frame
static const s8 sShake[][2] = {{-2, 0}, {2, -1}, {-1, 1}, {1, 0}, {-2, 1}, {2, 0}, {0, -1}, {1, 1}};
// fragments fly out along these (1/16 px a frame)
static const s8 sFragmentDirs[][2] = {{-28, -20}, {28, -20}, {-36, 4}, {36, 4}, {-20, 28}, {20, 28}, {0, -32}, {0, 34}};

// ------------------------------------------------------------------ state
struct Rock
{
    bool8 active;
    u8 size, frame, spriteId;
    u8 loot;                // METEOR_LOOT_*
    s32 x, y;           // centre, 1/16 px
    s16 vx, vy;
};

struct Fragment
{
    u8 life, spriteId;
    s32 x, y;
    s16 vx, vy;
};

enum
{
    MR_FADE_IN,
    MR_TEXT,           // a text box (the intro's pages, or the one after HP runs out); the rocks wait
    MR_RUN,
    MR_DOWN,           // HP at 0: a moment, then a fade to black
    MR_RESET_FADE,     // black: everything back to the start, then a fade in and the text box
    MR_END_FADE,
};

struct MeteorRun
{
    struct JadeMeteorRunProgress progress;
    u8 state;
    u16 timer;
    s32 rideX;              // centre, 1/16 px
    u16 rushTimer;          // 0: no rush; else frames since it started, plus one
    u16 meter;
    u8 invuln, jolt, shake;
    u8 hp, hpShown, maxHp;  // the bar drains toward hp a point a frame; maxHp by difficulty
    u16 nuggets, bigNuggets;
    u16 resets;
    u8 nuggetIconId, bigIconId;     // MAX_SPRITES until the first of each
    u8 page;                // in MR_TEXT: the intro's page, or ARRAY_COUNT(sIntroPages) for the HP-out box
    u8 downTimer;
    bool8 prevABSpeedUp;
    u16 nextWave;
    s32 waveBase;           // travel offset of the table (it repeats if the run outlasts it)
    s32 starNear, starFar;  // 1/16 px
    u8 lastGlow;
    bool8 streaks;
    u8 rideSpriteIds[NUM_PIECES];
    u8 greatSpriteId;
    u32 seed;
    struct Rock rocks[MAX_ROCKS];
    struct Fragment fragments[MAX_FRAGMENTS];
};

static EWRAM_DATA struct MeteorRun *sRun = NULL;

static void CB2_JadeMeteorRun(void);

// ------------------------------------------------------------------ the rules (tested)
u32 JadeMeteorRun_Goal(void)
{
    return METEOR_RUN_LENGTH;
}

bool32 JadeMeteorRun_InApproach(const struct JadeMeteorRunProgress *p)
{
    return p->dist >= METEOR_RUN_LENGTH - METEOR_RUN_APPROACH;
}

// One frame: forward by one, two in the rush. TRUE once the bar is full.
bool32 JadeMeteorRun_Advance(struct JadeMeteorRunProgress *p, bool32 rushing)
{
    u32 step = rushing ? 2 : 1;

    p->travel += step;
    p->dist = min(p->dist + step, METEOR_RUN_LENGTH);
    return p->dist >= METEOR_RUN_LENGTH;
}

// HP a hit costs: small 10, medium 20, big 30 (user, 2026-12-25).
u32 JadeMeteorRun_Damage(u32 size)
{
    return size == 64 ? 30 : size == 32 ? 20 : 10;
}

// The run's HP: 200 on Normal (and Easy), 150 on Hard, 130 on Radical (user, 2026-12-25).
u32 JadeMeteorRun_MaxHp(u32 difficulty)
{
    switch (difficulty)
    {
    case DIFFICULTY_HARD:
        return 150;
    case DIFFICULTY_RADICAL:
        return 130;
    default:
        return 200;
    }
}

// What a new meteor carries, from a roll of 0-99: 5% of all are gold (and become medium-sized); 30% of medium hold a
// Nugget and 10% of big a Big Nugget.
u32 JadeMeteorRun_RollLoot(u32 size, u32 roll)
{
    if (roll < 5)
        return METEOR_LOOT_GOLD;
    if (roll < 5 + 30 && size == 32)
        return METEOR_LOOT_NUGGET;
    if (roll < 5 + 10 && size == 64)
        return METEOR_LOOT_BIG_NUGGET;
    return METEOR_LOOT_NONE;
}

// The lead's HP for the Theta-Deoxys battle: on Radical it loses the run's damage, as a share of its max HP, but
// never faints from it. Normal, Hard and Easy: unchanged.
u32 JadeMeteorRun_CarryOverHp(u32 hp, u32 maxHp, u32 damagePercent, u32 difficulty)
{
    u32 left;

    if (difficulty != DIFFICULTY_RADICAL || damagePercent == 0 || hp == 0)
        return hp;
    left = maxHp - maxHp * min(damagePercent, 100) / 100;
    return min(hp, max(left, 1));
}

void JadeMeteorRun_ApplyDamage(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    u32 hp = GetMonData(mon, MON_DATA_HP);
    u32 maxHp = GetMonData(mon, MON_DATA_MAX_HP);

    hp = JadeMeteorRun_CarryOverHp(hp, maxHp, VarGet(VAR_JADE_METEOR_DAMAGE), GetCurrentDifficultyLevel());
    SetMonData(mon, MON_DATA_HP, &hp);
    VarSet(VAR_JADE_METEOR_DAMAGE, 0);
}

u32 JadeMeteorRun_NumWaves(void)
{
    return ARRAY_COUNT(sMeteorRunWaves);
}

const struct MeteorRunWave *JadeMeteorRun_GetWave(u32 i)
{
    return &sMeteorRunWaves[i];
}

u32 JadeMeteorRun_RockRadius(u32 size, u32 frame)
{
    if (size == 64)
        return sRockRadius64[frame % METEOR_RUN_NUM_64];
    if (size == 32)
        return sRockRadius32[frame % METEOR_RUN_NUM_32];
    return sRockRadius16[frame % METEOR_RUN_NUM_16];
}

// ------------------------------------------------------------------ starting from the field
#define tState data[0]

// The colour the run fades in from: black, or the colour the screen already faded to (T5's take-off ends in white).
static EWRAM_DATA u16 sFadeColor = 0;
// Where the run goes when it ends: back to the script, or (T6) straight into the space cutscene.
static EWRAM_DATA MainCallback sNext = NULL;

void JadeMeteorRun_SetNext(MainCallback cb)
{
    sNext = cb;
}

static void Task_JadeMeteorRunFadeOut(u8 taskId)
{
    switch (gTasks[taskId].tState)
    {
    case 0:
        if (gPaletteFade.y == 16 && !gPaletteFade.active)
        {
            sFadeColor = gPaletteFade.blendColor;   // already faded out by the script
        }
        else
        {
            sFadeColor = RGB_BLACK;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        }
        gTasks[taskId].tState++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
            CleanupOverworldWindowsAndTilemaps();
            SetMainCallback2(CB2_JadeMeteorRun);
            DestroyTask(taskId);
        }
        break;
    }
}

#undef tState

void JadeMeteorRun_Start(void)
{
    CreateTask(Task_JadeMeteorRunFadeOut, 10);
}

// ------------------------------------------------------------------ BG graphics made in code
static u32 Rand(void)
{
    sRun->seed = sRun->seed * 1103515245 + 12345;
    return (sRun->seed >> 16) & 0x7FFF;
}

static void PutPixel(u32 *tile, u32 x, u32 y, u32 c)
{
    tile[y] = (tile[y] & ~(0xF << (4 * x))) | (c << (4 * x));
}

static void LoadTile(u32 n, const u32 *tile)
{
    CpuCopy32(tile, (void *)(BG_CHAR_ADDR(2) + n * TILE_SIZE_4BPP), TILE_SIZE_4BPP);
}

// 8 strings of 8: '.' clear, digits a colour
static void LoadPicTile(u32 n, const char *const *rows, u32 recolorFrom, u32 recolorTo)
{
    u32 tile[8] = {0};
    u32 x, y;

    for (y = 0; y < 8; y++)
    {
        for (x = 0; x < 8; x++)
        {
            u32 c = rows[y][x] == '.' ? 0 : rows[y][x] - '0';
            if (c == recolorFrom)
                c = recolorTo;
            PutPixel(tile, x, y, c);
        }
    }
    LoadTile(n, tile);
}

// The near layer's stars become streaks in the rush.
static void LoadStarTiles(bool32 streaks)
{
    u32 tile[8];
    u32 i;

    memset(tile, 0, sizeof(tile));
    LoadTile(T_EMPTY, tile);
    PutPixel(tile, 3, 4, 3);
    LoadTile(T_STAR_DIM, tile);
    memset(tile, 0, sizeof(tile));
    PutPixel(tile, 5, 2, 3);
    PutPixel(tile, 1, 6, 3);
    LoadTile(T_STAR_PAIR, tile);

    memset(tile, 0, sizeof(tile));
    for (i = 0; i < (streaks ? 5 : 1); i++)
        PutPixel(tile, 6, 1 + i, 2);
    LoadTile(T_STAR_SMALL, tile);
    memset(tile, 0, sizeof(tile));
    for (i = 0; i < (streaks ? 6 : 1); i++)
        PutPixel(tile, 2, 1 + i, i == 0 ? 2 : 1);
    LoadTile(T_STAR_WHITE, tile);
    memset(tile, 0, sizeof(tile));
    if (streaks)
    {
        for (i = 0; i < 8; i++)
            PutPixel(tile, 4, i, i < 2 || i > 5 ? 2 : 1);
    }
    else
    {
        PutPixel(tile, 4, 4, 1);
        PutPixel(tile, 3, 4, 2);
        PutPixel(tile, 5, 4, 2);
        PutPixel(tile, 4, 3, 2);
        PutPixel(tile, 4, 5, 2);
    }
    LoadTile(T_STAR_CROSS, tile);
}

static void LoadHudTiles(void)
{
    static const char *const sCapL[8] = {"......11", "......12", ".....122", ".....122", ".....122", ".....122", "......12", "......11"};
    static const char *const sCapR[8] = {"11......", "21......", "221.....", "221.....", "221.....", "221.....", "21......", "11......"};
    static const char *const sA[8] = {"..5555..", ".555555.", "55511555", "55155155", "55111155", "55155155", ".515515.", "..5555.."};
    static const char *const sGoal[8] = {"........", "..7777..", ".788777.", ".787777.", ".777777.", ".777777.", "..7777..", "........"};
    static const char *const sH[8] = {"........", ".<...<..", ".<...<..", ".<<<<<..", ".<...<..", ".<...<..", "........", "........"};
    static const char *const sP[8] = {"........", ".<<<<...", ".<...<..", ".<<<<...", ".<......", ".<......", "........", "........"};
    static const u8 sFillColor[NUM_FILL_KINDS] = {H_PROGRESS, H_BOOST, H_FULL, H_HP_GREEN, H_HP_YELLOW, H_HP_RED};
    u32 kind, n, x, y;

    LoadPicTile(T_CAP_L, sCapL, 0xFF, 0);
    LoadPicTile(T_CAP_R, sCapR, 0xFF, 0);
    LoadPicTile(T_HP_H, sH, 0xFF, 0);
    LoadPicTile(T_HP_P, sP, 0xFF, 0);
    for (kind = 0; kind < NUM_FILL_KINDS; kind++)
    {
        for (n = 0; n <= 8; n++)
        {
            u32 tile[8] = {0};
            for (x = 0; x < 8; x++)
            {
                PutPixel(tile, x, 0, H_DARK);
                PutPixel(tile, x, 1, H_LIGHT);
                PutPixel(tile, x, 6, H_LIGHT);
                PutPixel(tile, x, 7, H_DARK);
                for (y = 2; y < 6; y++)
                    PutPixel(tile, x, y, x < n ? sFillColor[kind] : H_EMPTY);
            }
            LoadTile(T_FILL_PROGRESS + kind * 9 + n, tile);
        }
    }
    LoadPicTile(T_A_DIM, sA, H_BOOST, H_EMPTY);
    LoadPicTile(T_A_LIT, sA, H_BOOST, H_FULL);
    LoadPicTile(T_GOAL, sGoal, 0xFF, 0);
}

static void MakeStarMap(u32 mapBase, u32 density, const u8 *tiles, u32 numTiles)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(mapBase);
    u32 i;

    for (i = 0; i < 32 * 32; i++)
        map[i] = (Rand() % density == 0) ? (tiles[Rand() % numTiles] | (PAL_STARS << 12)) : 0;
}

// ------------------------------------------------------------------ HUD
static void SetHud(u32 row, u32 col, u32 tile)
{
    u16 *buf = GetBgTilemapBuffer(0);
    buf[row * 32 + col] = tile | (PAL_HUD << 12);
}

static void DrawBar(u32 row, u32 col, u32 tiles, u32 px, u32 fillBase)
{
    u32 i;

    SetHud(row, col, T_CAP_L);
    for (i = 0; i < tiles; i++)
    {
        s32 n = (s32)px - (s32)(i * 8);
        SetHud(row, col + 1 + i, fillBase + (n < 0 ? 0 : n > 8 ? 8 : n));
    }
    SetHud(row, col + 1 + tiles, T_CAP_R);
}

static void UpdateHud(void)
{
    bool32 full = sRun->meter >= METER_FULL;
    bool32 flash = full && ((sRun->timer >> 3) & 1);
    u32 hpFill;

    if (sRun->hpShown > sRun->hp)
        sRun->hpShown--;
    else
        sRun->hpShown = sRun->hp;
    hpFill = sRun->hpShown * 2 > sRun->maxHp ? T_FILL_HP_GREEN
           : sRun->hpShown * 5 > sRun->maxHp ? T_FILL_HP_YELLOW : T_FILL_HP_RED;

    DrawBar(HUD_ROW, PROGRESS_COL, PROGRESS_TILES, sRun->progress.dist * PROGRESS_TILES * 8 / METEOR_RUN_LENGTH, T_FILL_PROGRESS);
    SetHud(HUD_ROW, PROGRESS_COL + PROGRESS_TILES + 2, T_GOAL);
    SetHud(HUD_ROW, BOOST_COL, full ? T_A_LIT : T_A_DIM);
    DrawBar(HUD_ROW, BOOST_COL + 1, BOOST_TILES, sRun->meter * BOOST_TILES * 8 / METER_FULL, flash ? T_FILL_FULL : T_FILL_BOOST);
    SetHud(HP_ROW, HP_COL, T_HP_H);
    SetHud(HP_ROW, HP_COL + 1, T_HP_P);
    DrawBar(HP_ROW, HP_COL + 2, HP_TILES, (sRun->hpShown * HP_TILES * 8 + sRun->maxHp - 1) / sRun->maxHp, hpFill);
    ScheduleBgCopyTilemapToVram(0);
}

// The Nugget counts: each appears with the first of its kind.
static void ShowCountIcon(u8 *spriteId, u16 tag, u16 item, s16 y)
{
    if (*spriteId == MAX_SPRITES)
    {
        *spriteId = AddItemIconSprite(tag, tag, item);
        if (*spriteId == MAX_SPRITES)
            return;
        gSprites[*spriteId].x = ICON_X;
        gSprites[*spriteId].y = y;
        gSprites[*spriteId].oam.priority = 0;
    }
    gSprites[*spriteId].invisible = FALSE;
}

static void PrintCount(u32 count, u32 y)
{
    u8 *end;

    gStringVar4[0] = CHAR_x;
    end = ConvertIntToDecimalStringN(gStringVar4 + 1, count, STR_CONV_MODE_LEFT_ALIGN, 3);
    *end = EOS;
    AddTextPrinterParameterized3(WIN_COUNT, FONT_SMALL, 1, y, sCountColors, TEXT_SKIP_DRAW, gStringVar4);
}

static void DrawCounts(void)
{
    FillWindowPixelBuffer(WIN_COUNT, PIXEL_FILL(0));
    if (sRun->nuggets)
    {
        ShowCountIcon(&sRun->nuggetIconId, TAG_ICON_NUGGET, ITEM_NUGGET, ICON_Y_NUGGET);
        PrintCount(sRun->nuggets, ICON_Y_NUGGET - COUNT_TOP * 8 - 6);
    }
    else if (sRun->nuggetIconId != MAX_SPRITES)
    {
        gSprites[sRun->nuggetIconId].invisible = TRUE;
    }
    if (sRun->bigNuggets)
    {
        ShowCountIcon(&sRun->bigIconId, TAG_ICON_BIG, ITEM_BIG_NUGGET, ICON_Y_BIG);
        PrintCount(sRun->bigNuggets, ICON_Y_BIG - COUNT_TOP * 8 - 6);
    }
    else if (sRun->bigIconId != MAX_SPRITES)
    {
        gSprites[sRun->bigIconId].invisible = TRUE;
    }
    PutWindowTilemap(WIN_COUNT);
    CopyWindowToVram(WIN_COUNT, COPYWIN_FULL);
}

// ------------------------------------------------------------------ rocks and fragments
static const struct SpriteTemplate *RockTemplate(u32 size)
{
    return size == 64 ? &sRock64Template : size == 32 ? &sRock32Template : &sRock16Template;
}

static u32 RockTileStart(u32 size, u32 frame)
{
    if (size == 64)
        return GetSpriteTileStartByTag(TAG_ROCK64) + (frame % METEOR_RUN_NUM_64) * 64;
    if (size == 32)
        return GetSpriteTileStartByTag(TAG_ROCK32) + (frame % METEOR_RUN_NUM_32) * 16;
    return GetSpriteTileStartByTag(TAG_ROCK16) + (frame % METEOR_RUN_NUM_16) * 4;
}

static void SpawnRock(const struct MeteorRunWave *w)
{
    u32 i, size = w->size, loot = JadeMeteorRun_RollLoot(w->size, Random() % 100);

    if (loot == METEOR_LOOT_GOLD)
        size = 32;
    for (i = 0; i < MAX_ROCKS; i++)
    {
        struct Rock *r = &sRun->rocks[i];
        u8 spriteId;
        if (r->active)
            continue;
        spriteId = CreateSprite(loot == METEOR_LOOT_GOLD ? &sGold32Template : RockTemplate(size), w->x, -size / 2, 4);
        if (spriteId == MAX_SPRITES)
            return;
        r->active = TRUE;
        r->size = size;
        r->frame = w->frame;
        r->spriteId = spriteId;
        r->loot = loot;
        r->x = w->x << 4;
        r->y = (-size / 2) << 4;
        r->vx = w->vx;
        r->vy = w->vy;
        gSprites[spriteId].oam.tileNum = RockTileStart(r->size, r->frame);
        return;
    }
}

static void RemoveRock(struct Rock *r)
{
    DestroySprite(&gSprites[r->spriteId]);
    r->active = FALSE;
}

static void SpawnFragments(s32 x, s32 y, u32 count, bool32 gold)
{
    u32 i, j, start = Rand() % ARRAY_COUNT(sFragmentDirs);

    for (j = 0; j < count; j++)
    {
        for (i = 0; i < MAX_FRAGMENTS; i++)
        {
            struct Fragment *f = &sRun->fragments[i];
            const s8 *dir = sFragmentDirs[(start + j * 3) % ARRAY_COUNT(sFragmentDirs)];
            u8 spriteId;
            if (f->life)
                continue;
            spriteId = CreateSprite(gold ? &sGold16Template : &sRock16Template, x >> 4, y >> 4, 3);
            if (spriteId == MAX_SPRITES)
                return;
            f->life = FRAGMENT_LIFE;
            f->spriteId = spriteId;
            f->x = x;
            f->y = y;
            f->vx = dir[0];
            f->vy = dir[1];
            gSprites[spriteId].oam.tileNum = RockTileStart(16, Rand());
            break;
        }
    }
}

// Breaks a rock; Dragon Rush (collect) takes what it held.
static void Shatter(struct Rock *r, bool32 collect)
{
    u32 se = r->size == 16 ? SE_M_ROCK_THROW : SE_M_BRICK_BREAK;

    if (collect && r->loot != METEOR_LOOT_NONE)
    {
        if (r->loot == METEOR_LOOT_NUGGET)
            sRun->nuggets++;
        else if (r->loot == METEOR_LOOT_BIG_NUGGET)
            sRun->bigNuggets++;
        else
            sRun->bigNuggets += METEOR_GOLD_BIG_NUGGETS;
        se = r->loot == METEOR_LOOT_GOLD ? SE_SHINY : SE_M_PAY_DAY;
        DrawCounts();
    }
    PlaySE(se);
    SpawnFragments(r->x, r->y, r->size == 64 ? 6 : r->size == 32 ? 4 : 0, r->loot == METEOR_LOOT_GOLD);
    RemoveRock(r);
}

static bool32 Rushing(void)
{
    return sRun->rushTimer != 0 && sRun->rushTimer <= RUSH_ACTIVE;
}

static s32 RideY(void)
{
    s32 t = sRun->rushTimer, k;

    if (t == 0 || t > RUSH_TOTAL)
        return RIDE_Y_NORMAL + ((sRun->timer >> 4) & 1);   // a slow bob in normal flight
    if (t <= RUSH_RISE)
        return RIDE_Y_NORMAL - (RIDE_Y_NORMAL - RIDE_Y_RUSH) * (RUSH_RISE * RUSH_RISE - (RUSH_RISE - t) * (RUSH_RISE - t)) / (RUSH_RISE * RUSH_RISE);
    if (t <= RUSH_ACTIVE)
        return RIDE_Y_RUSH;
    k = t - RUSH_ACTIVE;
    return RIDE_Y_RUSH + (RIDE_Y_NORMAL - RIDE_Y_RUSH) * k * k * (3 * RUSH_FALL - 2 * k) / (RUSH_FALL * RUSH_FALL * RUSH_FALL);
}

// Moves the rocks; returns the HP lost to one that hit Rayquaza this frame.
static u32 UpdateRocks(void)
{
    s32 scroll = SCROLL_ROCKS * (Rushing() ? 2 : 1);
    s32 cx = sRun->rideX >> 4, top = RideY() + HIT_TOP, bottom = RideY() + HIT_BOTTOM;
    u32 damage = 0;
    u32 i;

    for (i = 0; i < MAX_ROCKS; i++)
    {
        struct Rock *r = &sRun->rocks[i];
        s32 x, y, rad;
        if (!r->active)
            continue;
        r->x += r->vx;
        r->y += r->vy + scroll;
        x = r->x >> 4;
        y = r->y >> 4;
        if (y - r->size / 2 > DISPLAY_HEIGHT || x < -r->size || x > DISPLAY_WIDTH + r->size)
        {
            RemoveRock(r);
            continue;
        }
        gSprites[r->spriteId].x = x;
        gSprites[r->spriteId].y = y;
        gSprites[r->spriteId].oam.tileNum = RockTileStart(r->size, r->frame);
        rad = JadeMeteorRun_RockRadius(r->size, r->frame);
        if (abs(x - cx) >= rad + HIT_HALF_W || y + rad <= top || y - rad >= bottom)
            continue;
        if (Rushing())
        {
            Shatter(r, TRUE);                    // Dragon Rush smashes every rock, and takes its Nuggets
        }
        else if (sRun->invuln == 0 && damage == 0)
        {
            damage = JadeMeteorRun_Damage(r->size);
            Shatter(r, FALSE);
        }
    }
    return damage;
}

static void UpdateFragments(void)
{
    s32 scroll = SCROLL_ROCKS * (Rushing() ? 2 : 1);
    u32 i;

    for (i = 0; i < MAX_FRAGMENTS; i++)
    {
        struct Fragment *f = &sRun->fragments[i];
        struct Sprite *s;
        if (!f->life)
            continue;
        s = &gSprites[f->spriteId];
        if (--f->life == 0)
        {
            DestroySprite(s);
            continue;
        }
        f->x += f->vx;
        f->y += f->vy + scroll;
        s->x = f->x >> 4;
        s->y = f->y >> 4;
        s->invisible = f->life < 8 && (f->life & 1);
    }
}

static void SpawnWaves(void)
{
    u32 n = ARRAY_COUNT(sMeteorRunWaves);

    if (JadeMeteorRun_InApproach(&sRun->progress))
        return;
    while ((s32)sRun->progress.travel >= sRun->waveBase + sMeteorRunWaves[sRun->nextWave].at)
    {
        SpawnRock(&sMeteorRunWaves[sRun->nextWave]);
        if (++sRun->nextWave >= n)
        {
            // Past the table's end (it ends before the approach): go round its second half again.
            sRun->nextWave = n / 2;
            sRun->waveBase = sRun->progress.travel + 60 - sMeteorRunWaves[n / 2].at;
        }
    }
}

// ------------------------------------------------------------------ the ride
static void UpdateRide(void)
{
    s32 t = sRun->rushTimer;
    bool32 rushFrame = t != 0 && t <= RUSH_ACTIVE + RUSH_FALL / 3;
    s32 dx = 0, dy = 0, x0, y0;
    u32 i, tileBase = GetSpriteTileStartByTag(TAG_RIDE) + (rushFrame ? RIDE_TILES : 0);
    bool32 hidden = sRun->invuln && (sRun->invuln & 4);

    if (Rushing())
    {
        dx = sShake[sRun->timer % ARRAY_COUNT(sShake)][0];
        dy = sShake[sRun->timer % ARRAY_COUNT(sShake)][1];
    }
    x0 = (sRun->rideX >> 4) - RIDE_W / 2 + dx;
    y0 = RideY() + dy;
    for (i = 0; i < NUM_PIECES; i++)
    {
        struct Sprite *s = &gSprites[sRun->rideSpriteIds[i]];
        s->x = x0 + sRidePieces[i].x + sRidePieces[i].w / 2;
        s->y = y0 + sRidePieces[i].y + sRidePieces[i].h / 2;
        s->oam.tileNum = tileBase + sRidePieces[i].tile;
        s->invisible = hidden;
    }
}

static void UpdateGlow(void)
{
    s32 t = sRun->rushTimer;
    u32 glow = 0;

    if (t != 0 && t <= RUSH_TOTAL)
    {
        u32 phase = t % GLOW_PERIOD;
        u32 tri = phase < GLOW_PERIOD / 2 ? phase : GLOW_PERIOD - phase;
        glow = GLOW_BASE + tri * (GLOW_PEAK - GLOW_BASE) * 2 / GLOW_PERIOD;
        if (t > RUSH_ACTIVE)
            glow = glow * (RUSH_TOTAL - t) / RUSH_FALL;
    }
    if (glow != sRun->lastGlow && !gPaletteFade.active)
    {
        BlendPalettes(1u << (16 + IndexOfSpritePaletteTag(TAG_RIDE)), glow, GLOW_COLOR);
        sRun->lastGlow = glow;
    }
}

static void StartRush(void)
{
    sRun->rushTimer = 1;
    sRun->meter = 0;
    sRun->jolt = JOLT_FRAMES;
    PlaySE(SE_M_DRAGON_RAGE);
    LoadStarTiles(TRUE);
    sRun->streaks = TRUE;
}

static void UpdateRush(void)
{
    if (sRun->rushTimer)
    {
        sRun->rushTimer++;
        if (sRun->rushTimer == RUSH_RISE + 1)
            PlaySE(SE_M_FLY);
        if (sRun->rushTimer == RUSH_ACTIVE + 1 && sRun->streaks)
        {
            LoadStarTiles(FALSE);
            sRun->streaks = FALSE;
        }
        if (sRun->rushTimer > RUSH_TOTAL)
            sRun->rushTimer = 0;
    }
    else if (sRun->meter < METER_FULL)
    {
        if (++sRun->meter == METER_FULL)
            PlaySE(SE_M_THUNDER_WAVE);
    }
}

static void UpdateGreatMeteor(void)
{
    struct Sprite *s;
    s32 u, scale, inv;

    if (!JadeMeteorRun_InApproach(&sRun->progress))
    {
        if (sRun->greatSpriteId != MAX_SPRITES)
            gSprites[sRun->greatSpriteId].invisible = TRUE;
        return;
    }
    if (sRun->greatSpriteId == MAX_SPRITES)
    {
        sRun->greatSpriteId = CreateSprite(&sGreatTemplate, DISPLAY_WIDTH / 2, 0, 20);
        if (sRun->greatSpriteId == MAX_SPRITES)
            return;
        gSprites[sRun->greatSpriteId].affineAnimPaused = TRUE;
    }
    s = &gSprites[sRun->greatSpriteId];
    // 0 -> 256 through the approach: it grows from a quarter size to double, coming down from the top edge
    u = (sRun->progress.dist - (METEOR_RUN_LENGTH - METEOR_RUN_APPROACH)) * 256 / METEOR_RUN_APPROACH;
    scale = 64 + 448 * u / 256;
    inv = 0x10000 / scale;
    SetOamMatrix(s->oam.matrixNum, inv, 0, 0, inv);
    s->invisible = FALSE;
    s->x = DISPLAY_WIDTH / 2;
    s->y = -8 + 56 * u / 256;
    s->oam.tileNum = GetSpriteTileStartByTag(TAG_GREAT);
}

// ------------------------------------------------------------------ scrolling and shaking
static void UpdateScroll(void)
{
    s32 mul = Rushing() ? 2 : 1, sx = 0, sy = 0;

    sRun->starNear += SCROLL_NEAR * mul;
    sRun->starFar += SCROLL_FAR * mul;
    if (sRun->shake)
    {
        s32 amp = 1 + sRun->shake / 6;
        sx = (sRun->shake & 1) ? amp : -amp;
        sy = (sRun->shake & 2) ? amp : -amp;
        sRun->shake--;
    }
    else if (sRun->jolt)
    {
        sx = (sRun->jolt & 1) ? 2 : -2;
        sy = (sRun->jolt & 2) ? 1 : -1;
        sRun->jolt--;
    }
    SetGpuReg(REG_OFFSET_BG1HOFS, sx & 0x1FF);
    SetGpuReg(REG_OFFSET_BG1VOFS, (sy - (sRun->starNear >> 4)) & 0x1FF);
    SetGpuReg(REG_OFFSET_BG2HOFS, sx & 0x1FF);
    SetGpuReg(REG_OFFSET_BG2VOFS, (sy - (sRun->starFar >> 4)) & 0x1FF);
    SetGpuReg(REG_OFFSET_BG3HOFS, sx & 0x1FF);
    SetGpuReg(REG_OFFSET_BG3VOFS, sy & 0x1FF);
}

// ------------------------------------------------------------------ the text box
static void PrintPage(void)
{
    const u8 *text;

    if (sRun->page < ARRAY_COUNT(sIntroPages))
        text = sIntroPages[sRun->page];
    else
        text = sRun->nuggets || sRun->bigNuggets ? sText_DownLost : sText_Down;
    FillWindowPixelBuffer(WIN_TEXT, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_TEXT, FONT_NORMAL, text, 0, 1, GetPlayerTextSpeedDelay(), NULL);
}

static void OpenTextBox(u32 page)
{
    sRun->page = page;
    sRun->state = MR_TEXT;
    DrawDialogFrameWithCustomTileAndPalette(WIN_TEXT, TRUE, FRAME_BASE_TILE, PAL_MSG);
    PrintPage();
}

// TRUE once the last page is read (A or B after it has printed).
static bool32 UpdateTextBox(void)
{
    if (IsTextPrinterActiveOnWindow(WIN_TEXT) || !JOY_NEW(A_BUTTON | B_BUTTON))
        return FALSE;
    PlaySE(SE_SELECT);
    if (sRun->page + 1 < ARRAY_COUNT(sIntroPages))
    {
        sRun->page++;
        PrintPage();
        return FALSE;
    }
    ClearDialogWindowAndFrameToTransparent(WIN_TEXT, TRUE);
    return TRUE;
}

// ------------------------------------------------------------------ starting over
static void ResetFlight(void)
{
    u32 i;

    for (i = 0; i < MAX_ROCKS; i++)
    {
        if (sRun->rocks[i].active)
            RemoveRock(&sRun->rocks[i]);
    }
    for (i = 0; i < MAX_FRAGMENTS; i++)
    {
        if (sRun->fragments[i].life)
            DestroySprite(&gSprites[sRun->fragments[i].spriteId]);
        sRun->fragments[i].life = 0;
    }
    if (sRun->streaks)
        LoadStarTiles(FALSE);
    sRun->streaks = FALSE;
    sRun->progress.dist = 0;
    sRun->progress.travel = 0;
    sRun->nextWave = 0;
    sRun->waveBase = 0;
    sRun->rushTimer = 0;
    sRun->meter = METER_FULL;
    sRun->invuln = sRun->jolt = sRun->shake = 0;
    sRun->maxHp = JadeMeteorRun_MaxHp(GetCurrentDifficultyLevel());
    sRun->hp = sRun->hpShown = sRun->maxHp;
    sRun->rideX = (DISPLAY_WIDTH / 2) << 4;
    sRun->lastGlow = 0;
}

// ------------------------------------------------------------------ the main task
static void Fly(void)
{
    u16 held = gMain.heldKeys;
    u32 damage;

    if (held & DPAD_LEFT)
        sRun->rideX = max(sRun->rideX - RIDE_SPEED, RIDE_X_MIN << 4);
    else if (held & DPAD_RIGHT)
        sRun->rideX = min(sRun->rideX + RIDE_SPEED, RIDE_X_MAX << 4);
    if (JOY_NEW(A_BUTTON) && sRun->meter >= METER_FULL && sRun->rushTimer == 0)
        StartRush();

    SpawnWaves();
    damage = UpdateRocks();
    if (damage)
    {
        sRun->hp = damage >= sRun->hp ? 0 : sRun->hp - damage;
        sRun->invuln = METEOR_RUN_INVULN;
        sRun->shake = HIT_SHAKE_FRAMES;
        if (sRun->hp == 0)
        {
            // Out of HP: the run starts over, and what was picked up is lost (every difficulty).
            PlaySE(SE_FAINT);
            sRun->downTimer = DOWN_FRAMES;
            sRun->state = MR_DOWN;
            return;
        }
        PlaySE(SE_M_STRENGTH);
    }
    else if (sRun->invuln)
    {
        sRun->invuln--;
    }
    if (JadeMeteorRun_Advance(&sRun->progress, Rushing()))
    {
        // The bar is full and the great meteor fills the top of the screen: a white fade into T6.
        BlendPalettes(1u << (16 + IndexOfSpritePaletteTag(TAG_RIDE)), 0, GLOW_COLOR);
        BeginNormalPaletteFade(PALETTES_ALL, 2, 0, 16, RGB_WHITE);
        FadeOutBGM(4);
        sRun->state = MR_END_FADE;
    }
    UpdateRush();
}

static void FreeRun(void)
{
    gTextFlags.canABSpeedUpPrint = sRun->prevABSpeedUp;
    FreeAllWindowBuffers();
    ResetSpriteData();
    FreeAllSpritePalettes();
    TRY_FREE_AND_SET_NULL(sRun);
}

static void Task_JadeMeteorRun(u8 taskId)
{
    sRun->timer++;
    switch (sRun->state)
    {
    case MR_FADE_IN:
        if (!gPaletteFade.active)
        {
            PlayCry_Normal(SPECIES_RAYQUAZA, 0);
            OpenTextBox(0);
        }
        break;
    case MR_TEXT:
        if (UpdateTextBox())
            sRun->state = MR_RUN;
        break;
    case MR_RUN:
        Fly();
        break;
    case MR_DOWN:
        sRun->invuln = (sRun->downTimer & 4) | 1;    // the ride flickers
        if (--sRun->downTimer == 0)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 1, 0, 16, RGB_BLACK);
            sRun->state = MR_RESET_FADE;
        }
        break;
    case MR_RESET_FADE:
        if (!gPaletteFade.active)
        {
            ResetFlight();
            sRun->resets++;
            UpdateRide();
            UpdateGreatMeteor();
            BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
            OpenTextBox(ARRAY_COUNT(sIntroPages));   // the box says whether Nuggets were lost, then clears them
            sRun->nuggets = sRun->bigNuggets = 0;
            DrawCounts();
        }
        break;
    case MR_END_FADE:
        if (!gPaletteFade.active)
        {
            u32 damage = (sRun->maxHp - sRun->hp) * 100 / sRun->maxHp;
            gSpecialVar_Result = damage;
            VarSet(VAR_JADE_METEOR_DAMAGE, damage);
            gSpecialVar_0x8004 = sRun->nuggets;
            gSpecialVar_0x8005 = sRun->bigNuggets;
            gSpecialVar_0x8006 = sRun->resets;
            DestroyTask(taskId);
            FreeRun();
            if (sNext != NULL)
            {
                // the screen stays white: the next screen fades in from it
                MainCallback next = sNext;
                sNext = NULL;
                SetMainCallback2(next);
            }
            else
            {
                SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
            }
            return;
        }
        break;
    }
    UpdateFragments();
    UpdateRide();
    UpdateGlow();
    UpdateGreatMeteor();
    UpdateScroll();
    UpdateHud();
}

// ------------------------------------------------------------------ screen set-up
static void CB2_JadeMeteorRun_Run(void)
{
    RunTasks();
    RunTextPrinters();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_JadeMeteorRun(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void LoadSprites(void)
{
    static const struct SpriteSheet sSheets[] =
    {
        {sRideGfx, sizeof(sRideGfx), TAG_RIDE},
        {sRocks64Gfx, sizeof(sRocks64Gfx), TAG_ROCK64},
        {sRocks32Gfx, sizeof(sRocks32Gfx), TAG_ROCK32},
        {sRocks16Gfx, sizeof(sRocks16Gfx), TAG_ROCK16},
        {sGreatGfx, sizeof(sGreatGfx), TAG_GREAT},
    };
    static const struct SpritePalette sPals[] =
    {
        {sRidePal, TAG_RIDE},
        {sRocksPal, TAG_ROCKS_PAL},
        {sGreatPal, TAG_GREAT},
        {sGoldPal, TAG_GOLD_PAL},
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sSheets); i++)
        LoadSpriteSheet(&sSheets[i]);
    for (i = 0; i < ARRAY_COUNT(sPals); i++)
        LoadSpritePalette(&sPals[i]);
    for (i = 0; i < NUM_PIECES; i++)
        sRun->rideSpriteIds[i] = CreateSprite(&sRideTemplates[i], 0, 0, 1);
    sRun->greatSpriteId = MAX_SPRITES;
    sRun->nuggetIconId = MAX_SPRITES;
    sRun->bigIconId = MAX_SPRITES;
}

static void CB2_JadeMeteorRun(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        sRun = AllocZeroed(sizeof(*sRun));
        if (sRun == NULL)
        {
            SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
            return;
        }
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
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        CpuFill16(0, (void *)BG_SCREEN_ADDR(MAP_BACKDROP), BG_SCREEN_SIZE);
        CpuFill16(0, (void *)BG_SCREEN_ADDR(MAP_HUD), BG_SCREEN_SIZE);
        gMain.state++;
        break;
    case 2:
        CpuCopy32(sBackdropTiles, (void *)BG_CHAR_ADDR(0), sizeof(sBackdropTiles));
        CpuCopy16(sBackdropMap, (void *)BG_SCREEN_ADDR(MAP_BACKDROP), sizeof(sBackdropMap));
        LoadPalette(sBackdropPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
        LoadPalette(sStarsPal, BG_PLTT_ID(PAL_STARS), PLTT_SIZE_4BPP);
        LoadPalette(sHudPal, BG_PLTT_ID(PAL_HUD), PLTT_SIZE_4BPP);
        LoadMessageBoxGfx(WIN_TEXT, FRAME_BASE_TILE, BG_PLTT_ID(PAL_MSG));
        sRun->seed = 0x5EED;
        LoadStarTiles(FALSE);
        LoadHudTiles();
        {
            static const u8 sFarTiles[] = {T_STAR_DIM, T_STAR_DIM, T_STAR_PAIR, T_STAR_SMALL};
            static const u8 sNearTiles[] = {T_STAR_SMALL, T_STAR_WHITE, T_STAR_WHITE, T_STAR_CROSS};
            MakeStarMap(MAP_FAR, 9, sFarTiles, ARRAY_COUNT(sFarTiles));
            MakeStarMap(MAP_NEAR, 16, sNearTiles, ARRAY_COUNT(sNearTiles));
        }
        gMain.state++;
        break;
    case 3:
        LoadSprites();
        ResetFlight();                     // full HP; the first boost is ready at once
        sRun->prevABSpeedUp = gTextFlags.canABSpeedUpPrint;
        gTextFlags.canABSpeedUpPrint = TRUE;
        DrawCounts();
        UpdateRide();
        UpdateHud();
        UpdateScroll();
        gMain.state++;
        break;
    case 4:
        BlendPalettes(PALETTES_ALL, 16, sFadeColor);
        BeginNormalPaletteFade(PALETTES_ALL, sFadeColor == RGB_BLACK ? 0 : 2, 16, 0, sFadeColor);
        SetVBlankCallback(VBlankCB_JadeMeteorRun);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        ShowBg(0);
        ShowBg(1);
        ShowBg(2);
        ShowBg(3);
        CreateTask(Task_JadeMeteorRun, 0);
        PlayNewMapMusic(METEOR_RUN_MUSIC);
        SetMainCallback2(CB2_JadeMeteorRun_Run);
        break;
    }
}
