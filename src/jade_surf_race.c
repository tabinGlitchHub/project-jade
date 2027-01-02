#include "global.h"
#include "jade_journey.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "item.h"
#include "jade_difficulty.h"
#include "jade_hm.h"
#include "jade_quests.h"
#include "jade_surf.h"
#include "jade_surf_race.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/field_move.h"
#include "constants/items.h"
#include "constants/jade_quests.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Project Jade G30: the surf race off Slateport's beach. See jade_surf_race.h and flows/100-surf-race.md.
//
// The organiser's script (data/scripts/jade_surf_race.inc) takes the fee, lets the player pick the Pokémon to ride and calls
// JadeSurfRace_Prepare, which starts this file's task and warps the player onto the start line. While the race is on, map objects
// are not spawned, wild Pokémon don't appear, the player can't land, and START asks whether to give up. The five rivals are
// sprites of their own (a Surf mount and a rider) that swim the lines in src/data/jade_surf_race.h a tile at a time, as the
// player moves. When the player crosses the finish line, the finish script gives the prize for the place and warps back.

#include "data/jade_surf_race.h"

#define R108_DX (-60)
#define R108_DY 40
// The course's west wall: Route 108's left edge (beyond it is Route 107, which would put the racer out). The user,
// 2026-12-30: "at the roundabout, add a temporary wall of some kind, it seems as soon as i go a bit beyond i get
// disqualified". A rope of floats is drawn on the first blocked column, on the rows where Route 108's edge is water.
#define WALL_X          (R108_DX - 1)
static const u8 sWallRows108[] = {0, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 19};
#define WALL_FLOATS     ARRAY_COUNT(sWallRows108)

#define TAG_RIVAL_MOUNT_PAL 0xD7B0   // + rival
#define TAG_RIDER_M_PAL     0xD7B8
#define TAG_RIDER_F_PAL     0xD7B9
#define TAG_BUOY_PAL        0xD7BA

#define COUNTDOWN_STEP 40            // frames between 3, 2, 1 and GO
#define FINISH_WAIT    24            // frames after the finish before the script, so the last step ends
#define HUD_EVERY      6
#define FINISH_ASHORE  30            // frames a rival stays in sight past the line

enum
{
    RACE_NONE,
    RACE_WARPING,       // the organiser's warp onto the start line
    RACE_COUNTDOWN,
    RACE_RUNNING,
    RACE_FINISHING,     // the player is over the line, or gave up, or left the course: the script comes next
    RACE_DONE,          // the finish script runs
};

struct Racer
{
    const struct JadeSurfRaceLine *line;
    s16 x, y;           // course tile it is on, or stepping from
    u16 run;            // index into its line
    u8 left;            // tiles (or frames of a stall) left in that run
    u8 dir;             // facing
    u8 moveDir;         // direction of the step in progress, 0 = none
    u8 stepFrame;
    s8 offX, offY;      // pixels into the step
    u8 cp;              // checkpoints passed
    u8 framesPerTile;   // from its Pokémon's Speed at the race's level
    bool8 finished;
    bool8 stalling;
    u16 finishFrame;
    u8 mountSprite;
    u8 riderSprite;
};

struct SurfRace
{
    u8 state;
    u8 taskId;
    u8 hudWindow;
    u8 place;           // 1-6 when finished; 0 = gave up or left the course
    u8 playerCp;
    bool8 playerFinished;
    u8 finishWait;
    u8 hudTimer;
    u16 countdown;
    u16 frame;          // race clock, frames since GO (stops while a script holds the controls)
    u16 playerFinishFrame;
    u16 animTimer;
    u16 oldSurfMon;     // VAR_JADE_SURF_MON before the race, put back after it
    u8 playerSlot;      // on the start line (from the last race's place)
    u8 buoySprites[SURF_RACE_CHECKPOINTS];
    u8 wallSprites[WALL_FLOATS];
    struct Racer rivals[SURF_RACE_RIVALS];
    struct SpriteFrameImage mountImages[SURF_RACE_RIVALS][8];
    struct SpriteTemplate mountTemplates[SURF_RACE_RIVALS];
    struct SpriteFrameImage riderImages[SURF_RACE_RIVALS][3];
    struct SpriteTemplate riderTemplates[SURF_RACE_RIVALS];
};

// In EWRAM of its own, not the heap: a map load starts the heap afresh.
static EWRAM_DATA struct SurfRace sRaceData = {0};
static EWRAM_DATA struct SurfRace *sRace = NULL;

extern const u8 JadeSurfRace_EventScript_Finish[];
extern const u8 JadeSurfRace_EventScript_GiveUp[];
extern const u8 JadeSurfRace_EventScript_Prize[];

static void Task_SurfRace(u8 taskId);

// ---------------------------------------------------------------------------------------------------------------------------
// Course coordinates

bool32 JadeSurfRace_CourseToMap(s32 cx, s32 cy, u32 mapGroup, u32 mapNum, s32 *mx, s32 *my)
{
    if (mapGroup == MAP_GROUP(MAP_ROUTE109) && mapNum == MAP_NUM(MAP_ROUTE109))
    {
        *mx = cx;
        *my = cy;
        return TRUE;
    }
    if (mapGroup == MAP_GROUP(MAP_ROUTE108) && mapNum == MAP_NUM(MAP_ROUTE108))
    {
        *mx = cx - R108_DX;
        *my = cy - R108_DY;
        return TRUE;
    }
    return FALSE;
}

bool32 JadeSurfRace_MapToCourse(s32 mx, s32 my, u32 mapGroup, u32 mapNum, s32 *cx, s32 *cy)
{
    if (mapGroup == MAP_GROUP(MAP_ROUTE109) && mapNum == MAP_NUM(MAP_ROUTE109))
    {
        *cx = mx;
        *cy = my;
        return TRUE;
    }
    if (mapGroup == MAP_GROUP(MAP_ROUTE108) && mapNum == MAP_NUM(MAP_ROUTE108))
    {
        *cx = mx + R108_DX;
        *cy = my + R108_DY;
        return TRUE;
    }
    return FALSE;
}

bool32 JadeSurfRace_IsWall(s32 cx, s32 cy)
{
    return cx <= WALL_X;
}

// Collision hook (field_player_avatar.c): x, y are map coordinates (with MAP_OFFSET) on the map the player is on.
bool32 JadeSurfRace_BlocksPlayerAt(s16 x, s16 y)
{
    s32 cx, cy;

    if (!JadeSurfRace_IsActive())
        return FALSE;
    if (!JadeSurfRace_MapToCourse(x - MAP_OFFSET, y - MAP_OFFSET, gSaveBlock1Ptr->location.mapGroup,
                                  gSaveBlock1Ptr->location.mapNum, &cx, &cy))
        return FALSE;
    return JadeSurfRace_IsWall(cx, cy);
}

// Tiles still to go to the buoy's line, along the way the leg runs (0: passed). The user, 2026-12-29: no need to touch the buoy.
static s32 TilesToLine(const struct JadeSurfRaceCheckpoint *cp, s32 x, s32 y)
{
    s32 d;

    switch (cp->passDir)
    {
    case DIR_WEST:  d = x - cp->buoyX; break;
    case DIR_EAST:  d = cp->buoyX - x; break;
    case DIR_NORTH: d = y - cp->buoyY; break;
    default:        d = cp->buoyY - y; break;
    }
    return d > 0 ? d : 0;
}

// The racer has entered (x, y): count a checkpoint, or the finish once they are all passed.
static bool32 AdvanceCheckpoint(u8 *cp, s32 x, s32 y)
{
    if (*cp < SURF_RACE_CHECKPOINTS)
    {
        if (TilesToLine(&sSurfRaceCheckpoints[*cp], x, y) == 0)
            (*cp)++;
        return FALSE;
    }
    return y <= SURF_RACE_FINISH_Y;
}

// ---------------------------------------------------------------------------------------------------------------------------
// Rivals' movement (also run by the tests, without sprites)

static void Racer_Init(struct Racer *r, const struct JadeSurfRaceLine *line, u32 framesPerTile)
{
    memset(r, 0, sizeof(*r));
    r->line = line;
    r->framesPerTile = framesPerTile;
    r->x = line->startX;
    r->y = SURF_RACE_START_Y;
    r->dir = DIR_SOUTH;
    r->left = line->runs[0].count;
    r->mountSprite = MAX_SPRITES;
    r->riderSprite = MAX_SPRITES;
}

static const s8 sDirDX[] = {[DIR_SOUTH] = 0, [DIR_NORTH] = 0, [DIR_WEST] = -1, [DIR_EAST] = 1};
static const s8 sDirDY[] = {[DIR_SOUTH] = 1, [DIR_NORTH] = -1, [DIR_WEST] = 0, [DIR_EAST] = 0};
static const u8 sSpinOrder[] = {DIR_SOUTH, DIR_WEST, DIR_NORTH, DIR_EAST};

// One frame of a rival's race. `frame` is the race clock, kept as its finish time.
static void Racer_Update(struct Racer *r, u16 frame)
{
    const struct JadeSurfRaceLine *line = r->line;
    const struct JadeSurfRaceRun *run;

    if (r->finished)
        return;
    if (r->moveDir == 0)
    {
        if (r->run >= line->length)
        {
            r->finished = TRUE;
            return;
        }
        run = &line->runs[r->run];
        if (run->dir == 0)
        {
            // a mistake: it stops and spins round, then carries on
            r->stalling = TRUE;
            r->dir = sSpinOrder[(r->left / 6) % ARRAY_COUNT(sSpinOrder)];
            if (--r->left == 0)
            {
                r->stalling = FALSE;
                if (++r->run < line->length)
                    r->left = line->runs[r->run].count;
            }
            return;
        }
        // a new step: the tile counts as reached now, as the player's does (its coordinates change as the step starts)
        r->moveDir = run->dir;
        r->dir = run->dir;
        r->stepFrame = 0;
        if (r->cp <= SURF_RACE_CHECKPOINTS && AdvanceCheckpoint(&r->cp, r->x + sDirDX[run->dir], r->y + sDirDY[run->dir]))
        {
            // over the line; the step still plays out on screen
            r->finishFrame = frame;
            r->cp = SURF_RACE_CHECKPOINTS + 1;
        }
        if (--r->left == 0)
        {
            if (++r->run < line->length)
                r->left = line->runs[r->run].count;
        }
    }
    // move a frame of the step
    {
        u32 px = JadeSurf_StepPixels(r->framesPerTile, r->stepFrame);

        r->offX += sDirDX[r->moveDir] * px;
        r->offY += sDirDY[r->moveDir] * px;
        if (++r->stepFrame >= r->framesPerTile)
        {
            r->x += sDirDX[r->moveDir];
            r->y += sDirDY[r->moveDir];
            r->offX = 0;
            r->offY = 0;
            r->moveDir = 0;
            if (r->cp > SURF_RACE_CHECKPOINTS)
                r->finished = TRUE;
        }
    }
}

static bool32 Racer_IsOverLine(const struct Racer *r)
{
    return r->cp > SURF_RACE_CHECKPOINTS;
}

u32 JadeSurfRace_SimulateRival(u32 i, u32 playerSlot, u32 framesPerTile, s32 *endX, s32 *endY, u32 *checkpointsPassed)
{
    struct Racer r;
    u32 frame;

    Racer_Init(&r, &sSurfRaceLines[playerSlot][i], framesPerTile);
    for (frame = 0; frame < 20000 && !r.finished; frame++)
        Racer_Update(&r, frame);
    *endX = r.x;
    *endY = r.y;
    *checkpointsPassed = r.cp > SURF_RACE_CHECKPOINTS ? SURF_RACE_CHECKPOINTS : r.cp;
    return Racer_IsOverLine(&r) ? r.finishFrame : 0xFFFF;
}

u32 JadeSurfRace_GetRivalSpeed(u32 i, u32 level)
{
    const struct JadeSurfRaceRival *rival = &sSurfRaceRivals[i];
    u32 speed = (2 * gSpeciesInfo[rival->mount].baseSpeed + rival->speedIv + rival->speedEv / 4) * level / 100 + 5;

    return rival->speedNature ? speed * 110 / 100 : speed;
}

u32 JadeSurfRace_GetRivalFramesPerTile(u32 i, u32 level)
{
    return JadeSurf_FramesPerTile(JadeSurfRace_GetRivalSpeed(i, level));
}

u32 JadeSurfRace_GetRivalLevel(void)
{
    return JadeTier_GetNextBadgeCap();
}

u32 JadeSurfRace_GetRivalCount(void)
{
    return SURF_RACE_RIVALS;
}

const struct JadeSurfRaceRival *JadeSurfRace_GetRival(u32 i)
{
    return &sSurfRaceRivals[i];
}

const struct JadeSurfRaceLine *JadeSurfRace_GetLine(u32 playerSlot, u32 i)
{
    return &sSurfRaceLines[playerSlot][i];
}

const struct JadeSurfRaceLine *JadeSurfRace_GetBestLine(u32 playerSlot)
{
    return &sSurfRaceBestLines[playerSlot];
}

u32 JadeSurfRace_GetSlotCount(void)
{
    return SURF_RACE_SLOTS;
}

u32 JadeSurfRace_SlotForLastPlace(u32 lastPlace)
{
    if (lastPlace == 0)
        return SURF_RACE_FIRST_SLOT;
    if (lastPlace > SURF_RACE_SLOTS)
        return SURF_RACE_SLOTS - 1;     // out
    return lastPlace - 1;
}

#define REC_FRAMES(e)   ((e) & 0x1FFF)
#define REC_PLACE(e)    ((e) >> 13)
#define REC_OUT         7

void JadeSurfRace_RecordResult(u32 place, u32 frames)
{
    if (place == 1)
        JadeJourney_OnSurfRaceWin(); // Project Jade (goal 33)
    struct JadeSurfRaceRecords *rec = &gSaveBlock3Ptr->jadeSurfRace;
    u32 i, entry;

    if (frames > 0x1FFF)
        frames = 0x1FFF;
    entry = frames | ((place == 0 ? REC_OUT : place) << 13);
    rec->last = entry;
    if (place == 0)
        return;
    // into the best times, fastest first
    for (i = 0; i < ARRAY_COUNT(rec->best); i++)
    {
        if (rec->best[i] == 0 || REC_FRAMES(entry) < REC_FRAMES(rec->best[i]))
        {
            memmove(&rec->best[i + 1], &rec->best[i], sizeof(rec->best[0]) * (ARRAY_COUNT(rec->best) - 1 - i));
            rec->best[i] = entry;
            break;
        }
    }
}

bool32 JadeSurfRace_IsBuoyPassed(u32 cp, s32 x, s32 y)
{
    return TilesToLine(&sSurfRaceCheckpoints[cp], x, y) == 0;
}

u32 JadeSurfRace_GetCheckpointCount(void)
{
    return SURF_RACE_CHECKPOINTS;
}

const struct JadeSurfRaceCheckpoint *JadeSurfRace_GetCheckpoint(u32 i)
{
    return &sSurfRaceCheckpoints[i];
}

// ---------------------------------------------------------------------------------------------------------------------------
// Prizes (user, 2026-12-29): 1st a PP Up, a Rare Candy or an Exp. Candy XL; 2nd a Big Pearl; 3rd a Pearl.

u32 JadeSurfRace_GetPlaceReward(u32 place, u32 roll)
{
    static const u16 sFirst[] = {ITEM_PP_UP, ITEM_RARE_CANDY, ITEM_EXP_CANDY_XL};

    switch (place)
    {
    case 1:
        return sFirst[roll % ARRAY_COUNT(sFirst)];
    case 2:
        return ITEM_BIG_PEARL;
    case 3:
        return ITEM_PEARL;
    default:
        return ITEM_NONE;
    }
}

// ---------------------------------------------------------------------------------------------------------------------------
// Sprites

// The riders (the user, 2026-12-29): the swimmers standing up, each in its own colour. All the men share one palette and the
// women another (16 sprite palettes are few with ten racers); jade/tools/surf_race.py draws their sheets, a row per rider
// (its riderRow), each row's cap or swimsuit in its own colour slots.
static const u16 sRidersMPal[] = INCGFX_U16("graphics/jade/surf_race/riders_m.png", ".gbapal");
static const u16 sRidersFPal[] = INCGFX_U16("graphics/jade/surf_race/riders_f.png", ".gbapal");
static const u32 sRidersMGfx[] = INCGFX_U32("graphics/jade/surf_race/riders_m.png", ".4bpp", "-mwidth 2 -mheight 4");
static const u32 sRidersFGfx[] = INCGFX_U32("graphics/jade/surf_race/riders_f.png", ".4bpp", "-mwidth 2 -mheight 4");
#define RIDER_FRAME_SIZE   (2 * 4 * TILE_SIZE_4BPP)  // 16x32
#define RIDER_SHEET_FRAMES 10                          // a row: the swimmer's 10 frames; 0 south, 1 north, 2 west

static const union AnimCmd sRiderAnim_South[] = {ANIMCMD_FRAME(0, 16), ANIMCMD_END};
static const union AnimCmd sRiderAnim_North[] = {ANIMCMD_FRAME(1, 16), ANIMCMD_END};
static const union AnimCmd sRiderAnim_West[] = {ANIMCMD_FRAME(2, 16), ANIMCMD_END};
static const union AnimCmd sRiderAnim_East[] = {ANIMCMD_FRAME(2, 16, .hFlip = TRUE), ANIMCMD_END};
static const union AnimCmd *const sRiderAnims[] = {sRiderAnim_South, sRiderAnim_North, sRiderAnim_West, sRiderAnim_East};
static const struct OamData sRiderOam = {.shape = SPRITE_SHAPE(16x32), .size = SPRITE_SIZE(16x32), .priority = 2};

static u32 RiderAnimNum(u32 dir)
{
    return dir == DIR_NORTH ? 1 : dir == DIR_WEST ? 2 : dir == DIR_EAST ? 3 : 0;
}

static const u16 sBuoyPal[] = INCGFX_U16("graphics/jade/surf_race/buoy.png", ".gbapal");
static const u32 sBuoyGfx[] = INCGFX_U32("graphics/jade/surf_race/buoy.png", ".4bpp");
static const struct SpriteFrameImage sBuoyImages[] = {
    {(const u8 *)sBuoyGfx, 4 * TILE_SIZE_4BPP},
    {(const u8 *)sBuoyGfx + 4 * TILE_SIZE_4BPP, 4 * TILE_SIZE_4BPP},
};
static const u32 sWallGfx[] = INCGFX_U32("graphics/jade/surf_race/barrier.png", ".4bpp");
static const struct SpriteFrameImage sWallImages[] = {
    {(const u8 *)sWallGfx, 4 * TILE_SIZE_4BPP},
    {(const u8 *)sWallGfx + 4 * TILE_SIZE_4BPP, 4 * TILE_SIZE_4BPP},
};
static const union AnimCmd sBuoyAnim[] = {ANIMCMD_FRAME(0, 24), ANIMCMD_FRAME(1, 24), ANIMCMD_JUMP(0)};
static const union AnimCmd *const sBuoyAnims[] = {sBuoyAnim};
static const struct OamData sBuoyOam = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 2};
static const struct SpriteTemplate sBuoyTemplate = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_BUOY_PAL,
    .oam = &sBuoyOam,
    .anims = sBuoyAnims,
    .images = sBuoyImages,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};
static const struct SpriteTemplate sWallTemplate = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_BUOY_PAL,
    .oam = &sBuoyOam,
    .anims = sBuoyAnims,
    .images = sWallImages,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static void LoadRiderPalette(bool32 female)
{
    u32 num;

    if (IndexOfSpritePaletteTag(female ? TAG_RIDER_F_PAL : TAG_RIDER_M_PAL) != 0xFF)
        return;
    num = LoadSpritePalette(&(struct SpritePalette){ .data = female ? sRidersFPal : sRidersMPal,
                                                      .tag = female ? TAG_RIDER_F_PAL : TAG_RIDER_M_PAL });
    if (num < 16)
        UpdateSpritePaletteWithWeather(num, FALSE);
}

static void CreateRacerSprites(u32 i)
{
    struct Racer *r = &sRace->rivals[i];
    const struct JadeSurfRaceRival *rival = &sSurfRaceRivals[i];
    u32 k;

    r->mountSprite = JadeSurf_CreateOtherMount(rival->mount, sRace->mountImages[i], &sRace->mountTemplates[i],
                                               TAG_RIVAL_MOUNT_PAL + i, 0, 0, 150);
    LoadRiderPalette(rival->female);
    for (k = 0; k < ARRAY_COUNT(sRace->riderImages[i]); k++)
    {
        sRace->riderImages[i][k].data = (const u8 *)(rival->female ? sRidersFGfx : sRidersMGfx)
                                        + (rival->riderRow * RIDER_SHEET_FRAMES + k) * RIDER_FRAME_SIZE;
        sRace->riderImages[i][k].size = RIDER_FRAME_SIZE;
    }
    sRace->riderTemplates[i] = (struct SpriteTemplate){
        .tileTag = TAG_NONE,
        .paletteTag = rival->female ? TAG_RIDER_F_PAL : TAG_RIDER_M_PAL,
        .oam = &sRiderOam,
        .anims = sRiderAnims,
        .images = sRace->riderImages[i],
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    };
    r->riderSprite = CreateSprite(&sRace->riderTemplates[i], 0, 0, 150);
    if (r->riderSprite != MAX_SPRITES)
    {
        gSprites[r->riderSprite].coordOffsetEnabled = TRUE;
        gSprites[r->riderSprite].invisible = TRUE;
    }
    if (r->mountSprite != MAX_SPRITES)
    {
        gSprites[r->mountSprite].coordOffsetEnabled = TRUE;
        gSprites[r->mountSprite].invisible = TRUE;
    }
}

static void CreateBuoys(void)
{
    u32 i, num = LoadSpritePalette(&(struct SpritePalette){ .data = sBuoyPal, .tag = TAG_BUOY_PAL });

    if (num < 16)
        UpdateSpritePaletteWithWeather(num, FALSE);
    for (i = 0; i < SURF_RACE_CHECKPOINTS; i++)
    {
        sRace->buoySprites[i] = CreateSprite(&sBuoyTemplate, 0, 0, 160);
        if (sRace->buoySprites[i] != MAX_SPRITES)
        {
            gSprites[sRace->buoySprites[i]].coordOffsetEnabled = TRUE;
            gSprites[sRace->buoySprites[i]].invisible = TRUE;
        }
    }
    for (i = 0; i < WALL_FLOATS; i++)
    {
        sRace->wallSprites[i] = CreateSprite(&sWallTemplate, 0, 0, 160);
        if (sRace->wallSprites[i] != MAX_SPRITES)
        {
            gSprites[sRace->wallSprites[i]].coordOffsetEnabled = TRUE;
            gSprites[sRace->wallSprites[i]].invisible = TRUE;
            // the floats bob out of step, not as one
            gSprites[sRace->wallSprites[i]].animDelayCounter = (i * 7) % 24;
        }
    }
}

// Screen position (sprite space) of a course tile's centre, or FALSE when the tile is not on the map the player is on.
static bool32 CourseTileToSprite(s32 cx, s32 cy, s16 *sx, s16 *sy)
{
    s32 mx, my;

    if (!JadeSurfRace_CourseToMap(cx, cy, gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, &mx, &my))
        return FALSE;
    if (mx < -40 || my < -40 || mx > 200 || my > 200)
        return FALSE;
    SetSpritePosToMapCoords(mx + MAP_OFFSET, my + MAP_OFFSET, sx, sy);
    *sx += 8;
    *sy += 8;
    return TRUE;
}

static bool32 IsOnScreen(s16 x, s16 y)
{
    s32 sx = x + gSpriteCoordOffsetX, sy = y + gSpriteCoordOffsetY;

    return sx > -48 && sx < DISPLAY_WIDTH + 48 && sy > -48 && sy < DISPLAY_HEIGHT + 48;
}

static void PlaceBuoys(void)
{
    u32 i;
    s16 x, y;

    for (i = 0; i < SURF_RACE_CHECKPOINTS; i++)
    {
        struct Sprite *sprite;

        if (sRace->buoySprites[i] == MAX_SPRITES)
            continue;
        sprite = &gSprites[sRace->buoySprites[i]];
        if (!CourseTileToSprite(sSurfRaceCheckpoints[i].buoyX, sSurfRaceCheckpoints[i].buoyY, &x, &y) || !IsOnScreen(x, y))
        {
            sprite->invisible = TRUE;
            continue;
        }
        sprite->x = x;
        sprite->y = y;
        sprite->invisible = FALSE;
        // the next buoy to reach is the only one that flashes
        if (i == sRace->playerCp && (sRace->animTimer & 16))
            sprite->invisible = TRUE;
    }
    for (i = 0; i < WALL_FLOATS; i++)
    {
        struct Sprite *sprite;

        if (sRace->wallSprites[i] == MAX_SPRITES)
            continue;
        sprite = &gSprites[sRace->wallSprites[i]];
        if (!CourseTileToSprite(WALL_X, sWallRows108[i] + R108_DY, &x, &y) || !IsOnScreen(x, y))
        {
            sprite->invisible = TRUE;
            continue;
        }
        sprite->x = x;
        sprite->y = y;
        sprite->invisible = FALSE;
    }
}

static const s8 sBob[] = {0, 1, 2, 3, 4, 3, 2, 1};

static void PlaceRacer(u32 i)
{
    struct Racer *r = &sRace->rivals[i];
    const struct JadeSurfMount *mount = JadeSurf_Find(sSurfRaceRivals[i].mount);
    struct Sprite *player = &gSprites[gPlayerAvatar.spriteId];
    u32 dirIdx = r->dir == DIR_NORTH ? 1 : r->dir == DIR_WEST ? 2 : r->dir == DIR_EAST ? 3 : 0;
    s16 x, y;
    s32 bob = sBob[((sRace->animTimer >> 2) + i * 3) % ARRAY_COUNT(sBob)] - 2;
    bool32 shown = CourseTileToSprite(r->x, r->y, &x, &y);
    u32 elevation = gObjectEvents[gPlayerAvatar.objectEventId].currentElevation;

    x += r->offX;
    y += r->offY;
    if (shown)
        shown = IsOnScreen(x, y);
    // over the line, a rival goes ashore a moment later: the lines end on the same few tiles, the player's among them
    if (Racer_IsOverLine(r) && sRace->frame > r->finishFrame + FINISH_ASHORE)
        shown = FALSE;
    if (r->stalling && (sRace->animTimer & 2))
        x += 1;      // a shudder while it's lost
    if (r->riderSprite != MAX_SPRITES)
    {
        struct Sprite *rider = &gSprites[r->riderSprite];

        rider->invisible = !shown;
        // a 32x32 object stands with its feet on the tile's bottom edge: its centre is the tile's top edge
        rider->x = x;
        rider->y = y - 8;
        rider->y2 = bob + (mount != NULL ? mount->riderDy[dirIdx] : 0);
        StartSpriteAnimIfDifferent(rider, RiderAnimNum(r->dir));
        rider->oam.priority = player->oam.priority;
        SetObjectSubpriorityByElevation(elevation, rider, 1);
    }
    if (r->mountSprite != MAX_SPRITES)
    {
        struct Sprite *ms = &gSprites[r->mountSprite];

        ms->invisible = !shown;
        ms->x = x;
        ms->y = y - 8 + 8 + (mount != NULL ? JadeSurf_GetMountYAdjust(mount) : 0);
        ms->x2 = mount != NULL ? -mount->riderDx[dirIdx] : 0;
        ms->y2 = bob;
        StartSpriteAnimIfDifferent(ms, dirIdx);
        ms->oam.priority = player->oam.priority;
        if (r->riderSprite != MAX_SPRITES)
        {
            u32 sub = gSprites[r->riderSprite].subpriority;

            // facing down the Pokémon's head is in front of the rider, otherwise the rider sits in front
            ms->subpriority = dirIdx == 0 ? (sub > 0 ? sub - 1 : 0) : (sub < 255 ? sub + 1 : 255);
        }
    }
}

static void DestroyRaceSprites(void)
{
    u32 i;

    for (i = 0; i < SURF_RACE_RIVALS; i++)
    {
        struct Racer *r = &sRace->rivals[i];

        if (r->riderSprite != MAX_SPRITES)
            DestroySprite(&gSprites[r->riderSprite]);
        if (r->mountSprite != MAX_SPRITES)
            DestroySprite(&gSprites[r->mountSprite]);
        r->riderSprite = r->mountSprite = MAX_SPRITES;
        FreeSpritePaletteByTag(TAG_RIVAL_MOUNT_PAL + i);
    }
    for (i = 0; i < SURF_RACE_CHECKPOINTS; i++)
    {
        if (sRace->buoySprites[i] != MAX_SPRITES)
            DestroySprite(&gSprites[sRace->buoySprites[i]]);
        sRace->buoySprites[i] = MAX_SPRITES;
    }
    for (i = 0; i < WALL_FLOATS; i++)
    {
        if (sRace->wallSprites[i] != MAX_SPRITES)
            DestroySprite(&gSprites[sRace->wallSprites[i]]);
        sRace->wallSprites[i] = MAX_SPRITES;
    }
    FreeSpritePaletteByTag(TAG_RIDER_M_PAL);
    FreeSpritePaletteByTag(TAG_RIDER_F_PAL);
    FreeSpritePaletteByTag(TAG_BUOY_PAL);
}

// ---------------------------------------------------------------------------------------------------------------------------
// The HUD: place and time, and which way the next buoy is

static const struct WindowTemplate sHudTemplate = {
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 11,
    .height = 4,
    .paletteNum = 15,
    .baseBlock = 0x8,
};

static void OpenHud(void)
{
    if (sRace->hudWindow != WINDOW_NONE)
        return;
    sRace->hudWindow = AddWindow(&sHudTemplate);
    if (sRace->hudWindow == WINDOW_NONE)
        return;
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);    // a pop-up's slide may have left bg0 scrolled
    DrawStdWindowFrame(sRace->hudWindow, FALSE);
    PutWindowTilemap(sRace->hudWindow);
}

static void CloseHud(void)
{
    if (sRace->hudWindow == WINDOW_NONE)
        return;
    ClearStdWindowAndFrameToTransparent(sRace->hudWindow, TRUE);
    RemoveWindow(sRace->hudWindow);
    sRace->hudWindow = WINDOW_NONE;
}

static void PrintHudLines(const u8 *line1, const u8 *line2)
{
    if (sRace->hudWindow == WINDOW_NONE)
        return;
    FillWindowPixelBuffer(sRace->hudWindow, PIXEL_FILL(1));
    AddTextPrinterParameterized(sRace->hudWindow, FONT_NORMAL, line1, 2, 1, TEXT_SKIP_DRAW, NULL);
    if (line2 != NULL)
        AddTextPrinterParameterized(sRace->hudWindow, FONT_NORMAL, line2, 2, 17, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(sRace->hudWindow, COPYWIN_FULL);
}

static const u8 *const sPlaceNames[] = {
    COMPOUND_STRING("1st"), COMPOUND_STRING("2nd"), COMPOUND_STRING("3rd"),
    COMPOUND_STRING("4th"), COMPOUND_STRING("5th"), COMPOUND_STRING("6th"),
};

static bool32 GetPlayerCourseTile(s32 *cx, s32 *cy)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];

    return JadeSurfRace_MapToCourse(player->currentCoords.x - MAP_OFFSET, player->currentCoords.y - MAP_OFFSET,
                                    gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, cx, cy);
}

// How far a racer still has to go to its next target (rough: tiles to the next checkpoint's rectangle, or to the line).
static s32 DistanceToTarget(u32 cp, s32 x, s32 y)
{
    if (cp >= SURF_RACE_CHECKPOINTS)
        return y > SURF_RACE_FINISH_Y ? y - SURF_RACE_FINISH_Y : 0;
    return TilesToLine(&sSurfRaceCheckpoints[cp], x, y);
}

// The player's place right now: rivals over the line, further on in checkpoints, or nearer the same target are ahead.
static u32 GetLivePlace(void)
{
    u32 i, place = 1;
    s32 px, py, pd;

    if (!GetPlayerCourseTile(&px, &py))
        return SURF_RACE_RIVALS + 1;
    pd = DistanceToTarget(sRace->playerCp, px, py);
    for (i = 0; i < SURF_RACE_RIVALS; i++)
    {
        struct Racer *r = &sRace->rivals[i];
        u32 rcp = Racer_IsOverLine(r) ? SURF_RACE_CHECKPOINTS + 1 : r->cp;

        if (rcp > sRace->playerCp || (rcp == sRace->playerCp && DistanceToTarget(r->cp, r->x, r->y) < pd))
            place++;
    }
    return place;
}

static void UpdateHud(void)
{
    u8 line1[32], line2[32], *p;
    u32 tenths = sRace->frame / 6;

    p = StringCopy(line1, sPlaceNames[GetLivePlace() - 1]);
    *p++ = CHAR_SPACE;
    *p++ = CHAR_SPACE;
    p = ConvertIntToDecimalStringN(p, tenths / 10, STR_CONV_MODE_LEFT_ALIGN, 3);
    *p++ = CHAR_PERIOD;
    p = ConvertIntToDecimalStringN(p, tenths % 10, STR_CONV_MODE_LEFT_ALIGN, 1);
    *p++ = CHAR_s;
    *p = EOS;

    // the arrow: the way to the next buoy's line (the finish is north)
    p = line2;
    switch (sRace->playerCp < SURF_RACE_CHECKPOINTS ? sSurfRaceCheckpoints[sRace->playerCp].passDir : DIR_NORTH)
    {
    case DIR_WEST:  p = StringCopy(p, COMPOUND_STRING("{LEFT_ARROW}")); break;
    case DIR_EAST:  p = StringCopy(p, COMPOUND_STRING("{RIGHT_ARROW}")); break;
    case DIR_NORTH: p = StringCopy(p, COMPOUND_STRING("{UP_ARROW}")); break;
    default:        p = StringCopy(p, COMPOUND_STRING("{DOWN_ARROW}")); break;
    }
    *p++ = CHAR_SPACE;
    StringCopy(p, sRace->playerCp < SURF_RACE_CHECKPOINTS ? sSurfRaceCheckpoints[sRace->playerCp].name : COMPOUND_STRING("FINISH"));
    PrintHudLines(line1, line2);
}

// ---------------------------------------------------------------------------------------------------------------------------
// The race

bool32 JadeSurfRace_IsActive(void)
{
    return sRace != NULL && sRace->state != RACE_NONE;
}

static void StartFinishing(u32 place)
{
    sRace->place = place;
    sRace->state = RACE_FINISHING;
    sRace->finishWait = 0;
    LockPlayerFieldControls();
}

bool32 JadeSurfRace_HandleInput(bool8 pressedStart)
{
    if (sRace == NULL || sRace->state != RACE_RUNNING)
        return TRUE;     // nothing else happens on the start line or after the finish
    if (pressedStart)
    {
        ScriptContext_SetupScript(JadeSurfRace_EventScript_GiveUp);
        return TRUE;
    }
    return FALSE;        // the direction pad moves the player as usual
}

static void UpdatePlayerProgress(void)
{
    s32 x, y;

    if (!GetPlayerCourseTile(&x, &y))
    {
        // over a map edge that isn't the course's (Route 107, Slateport's harbour)
        StartFinishing(0);
        return;
    }
    if (sRace->playerCp < SURF_RACE_CHECKPOINTS)
    {
        u32 before = sRace->playerCp;

        AdvanceCheckpoint(&sRace->playerCp, x, y);
        if (sRace->playerCp != before)
        {
            PlaySE(SE_SUCCESS);
            sRace->hudTimer = 0;
        }
        return;
    }
    if (y <= SURF_RACE_FINISH_Y)
    {
        u32 i, place = 1;

        sRace->playerFinished = TRUE;
        sRace->playerFinishFrame = sRace->frame;
        for (i = 0; i < SURF_RACE_RIVALS; i++)
        {
            if (Racer_IsOverLine(&sRace->rivals[i]) && sRace->rivals[i].finishFrame < sRace->frame)
                place++;
        }
        PlaySE(SE_SUCCESS);
        StartFinishing(place);
    }
}

static void UpdateRivals(void)
{
    u32 i;

    for (i = 0; i < SURF_RACE_RIVALS; i++)
        Racer_Update(&sRace->rivals[i], sRace->frame);
}

static void PlaceAll(void)
{
    u32 i;

    for (i = 0; i < SURF_RACE_RIVALS; i++)
        PlaceRacer(i);
    PlaceBuoys();
}

static void SetUpOnStartLine(void)
{
    u32 i;
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];

    u32 level = JadeSurfRace_GetRivalLevel();

    for (i = 0; i < SURF_RACE_RIVALS; i++)
    {
        Racer_Init(&sRace->rivals[i], &sSurfRaceLines[sRace->playerSlot][i], JadeSurfRace_GetRivalFramesPerTile(i, level));
        CreateRacerSprites(i);
    }
    CreateBuoys();
    ObjectEventTurn(player, DIR_SOUTH);
    PlaceAll();
}

static void Task_SurfRace(u8 taskId)
{
    if (sRace == NULL)
    {
        DestroyTask(taskId);
        return;
    }
    sRace->animTimer++;
    switch (sRace->state)
    {
    case RACE_WARPING:
        return;
    case RACE_COUNTDOWN:
        LockPlayerFieldControls();
        PlaceAll();
        if (gPaletteFade.active)
            return;
        sRace->countdown++;
        if (sRace->countdown == COUNTDOWN_STEP / 2)
        {
            OpenHud();
            PrintHudLines(COMPOUND_STRING("   3"), NULL);
            PlaySE(SE_BALL_BOUNCE_1);
        }
        else if (sRace->countdown == COUNTDOWN_STEP / 2 + COUNTDOWN_STEP)
        {
            PrintHudLines(COMPOUND_STRING("   2"), NULL);
            PlaySE(SE_BALL_BOUNCE_1);
        }
        else if (sRace->countdown == COUNTDOWN_STEP / 2 + COUNTDOWN_STEP * 2)
        {
            PrintHudLines(COMPOUND_STRING("   1"), NULL);
            PlaySE(SE_BALL_BOUNCE_1);
        }
        else if (sRace->countdown == COUNTDOWN_STEP / 2 + COUNTDOWN_STEP * 3)
        {
            PrintHudLines(COMPOUND_STRING("   GO!"), NULL);
            PlaySE(SE_PIN);
            sRace->state = RACE_RUNNING;
            sRace->frame = 0;
            sRace->hudTimer = HUD_EVERY * 4;     // GO! stays up a moment
            UnlockPlayerFieldControls();
        }
        return;
    case RACE_RUNNING:
        if (!ArePlayerFieldControlsLocked())
        {
            sRace->frame++;
            UpdateRivals();
            UpdatePlayerProgress();
            if (sRace->hudTimer > 0)
                sRace->hudTimer--;
            if (sRace->hudTimer == 0 && sRace->state == RACE_RUNNING)
            {
                UpdateHud();
                sRace->hudTimer = HUD_EVERY;
            }
        }
        PlaceAll();
        return;
    case RACE_FINISHING:
        LockPlayerFieldControls();
        sRace->frame++;
        UpdateRivals();
        PlaceAll();
        if (++sRace->finishWait >= FINISH_WAIT)
        {
            CloseHud();
            gSpecialVar_Result = sRace->place;
            ScriptContext_SetupScript(JadeSurfRace_EventScript_Finish);
            sRace->state = RACE_DONE;
        }
        return;
    case RACE_DONE:
        sRace->frame++;
        UpdateRivals();
        PlaceAll();
        return;
    }
}

// For the captures (jade/tools/shot/surf_race.txt, a `c` line every frame): holds the direction pad along the best line.
void JadeSurfRace_DebugAutopilot(void)
{
    static const u16 sKeys[] = {[DIR_SOUTH] = DPAD_DOWN, [DIR_NORTH] = DPAD_UP, [DIR_WEST] = DPAD_LEFT, [DIR_EAST] = DPAD_RIGHT};
    // How far along the line the player has come: the line crosses itself
    // on the way back, so a tile is looked for only from there on.
    static EWRAM_DATA u16 sAutoStep = 0;
    const struct JadeSurfRaceLine *best;
    s32 x, y, lx, ly = SURF_RACE_START_Y;
    u32 i, j, dir = 0, step = 0;

    if (sRace == NULL || sRace->state != RACE_RUNNING)
    {
        sAutoStep = 0;
        return;
    }
    if (ArePlayerFieldControlsLocked() || !GetPlayerCourseTile(&x, &y))
        return;
    best = &sSurfRaceBestLines[sRace->playerSlot];
    lx = best->startX;
    // the step after the tile the player is on (or stepping into)
    for (i = 0; i < best->length && dir == 0; i++)
    {
        for (j = 0; j < best->runs[i].count; j++, step++)
        {
            if (step >= sAutoStep && lx == x && ly == y)
            {
                dir = best->runs[i].dir;
                sAutoStep = step;
                break;
            }
            lx += sDirDX[best->runs[i].dir];
            ly += sDirDY[best->runs[i].dir];
        }
    }
    if (dir == 0)
        return;
    gMain.heldKeys |= sKeys[dir];
    gMain.newAndRepeatedKeys |= sKeys[dir];
}

// For the captures: the race's state in the log.
void JadeSurfRace_DebugLog(void)
{
    s32 x = 0, y = 0;
    u32 i;

    if (sRace == NULL)
    {
        DebugPrintf("JSR none");
        return;
    }
    GetPlayerCourseTile(&x, &y);
    DebugPrintf("JSR state %d frame %d player %d,%d cp %d place %d", sRace->state, sRace->frame, x, y, sRace->playerCp,
                sRace->state == RACE_RUNNING ? GetLivePlace() : sRace->place);
    for (i = 0; i < SURF_RACE_RIVALS; i++)
        DebugPrintf("JSR  rival %d at %d,%d cp %d fin %d", i, sRace->rivals[i].x, sRace->rivals[i].y, sRace->rivals[i].cp,
                    sRace->rivals[i].finishFrame);
}

// ---------------------------------------------------------------------------------------------------------------------------
// Specials for the organiser's and the finish scripts

// VAR_RESULT: 0 can race, 1 no Surf yet (the 5th badge), 2 no Pokémon in the party can Surf.
void JadeSurfRace_CanEnter(void)
{
    u32 i;

    gSpecialVar_Result = 2;
    if (!FlagGet(FLAG_BADGE05_GET))
    {
        gSpecialVar_Result = 1;
        return;
    }
    for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        if (JadeHm_MonCanUseFieldMove(&gParties[B_TRAINER_PLAYER][i], FIELD_MOVE_SURF))
        {
            gSpecialVar_Result = 0;
            return;
        }
    }
}

// After ChoosePartyMon: VAR_RESULT TRUE if the Pokémon in slot VAR_0x8004 can Surf; its name in STR_VAR_1.
void JadeSurfRace_CheckChosenMon(void)
{
    gSpecialVar_Result = FALSE;
    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return;
    GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    gSpecialVar_Result = JadeHm_MonCanUseFieldMove(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], FIELD_MOVE_SURF);
}

// The warp onto the start line has loaded Route 109 (with no objects: JadeSurfRace_IsActive): the racers line up, the countdown
// waits for the fade-in. A warp clears every task, so the race's task starts here.
static void FieldCB_SurfRaceStart(void)
{
    Overworld_PlaySpecialMapMusic();
    WarpFadeInScreen();
    LockPlayerFieldControls();
    SetUpOnStartLine();
    sRace->state = RACE_COUNTDOWN;
    sRace->countdown = 0;
    sRace->taskId = CreateTask(Task_SurfRace, 0x50);
}

// The organiser's last word: the chosen Pokémon (VAR_0x8004) carries the player, and the warp to the start line begins (the
// script waits with waitstate; the map load ends it).
void JadeSurfRace_Prepare(void)
{
    u32 i;

    sRace = &sRaceData;
    memset(sRace, 0, sizeof(*sRace));
    sRace->hudWindow = WINDOW_NONE;
    for (i = 0; i < SURF_RACE_RIVALS; i++)
        sRace->rivals[i].mountSprite = sRace->rivals[i].riderSprite = MAX_SPRITES;
    for (i = 0; i < SURF_RACE_CHECKPOINTS; i++)
        sRace->buoySprites[i] = MAX_SPRITES;
    for (i = 0; i < WALL_FLOATS; i++)
        sRace->wallSprites[i] = MAX_SPRITES;
    sRace->oldSurfMon = VarGet(VAR_JADE_SURF_MON);
    JadeSurf_RememberMount(gSpecialVar_0x8004);
    sRace->state = RACE_WARPING;
    sRace->playerSlot = JadeSurfRace_SlotForLastPlace(REC_PLACE(gSaveBlock3Ptr->jadeSurfRace.last));
    if (gSaveBlock3Ptr->jadeSurfRace.attempts < 0xFFFF)
        gSaveBlock3Ptr->jadeSurfRace.attempts++;
    SetWarpDestination(MAP_GROUP(MAP_ROUTE109), MAP_NUM(MAP_ROUTE109), WARP_ID_NONE, sSurfRaceSlotX[sRace->playerSlot],
                       SURF_RACE_START_Y);
    DoWarp();
    ResetInitialPlayerAvatarState();
    gFieldCallback = FieldCB_SurfRaceStart;
}

// The give-up script said yes.
void JadeSurfRace_GiveUp(void)
{
    if (sRace != NULL && sRace->state == RACE_RUNNING)
        StartFinishing(0);
}

// "18.4s"
static u8 *FormatRaceTime(u8 *dst, u32 frames)
{
    u32 tenths = frames / 6;

    dst = ConvertIntToDecimalStringN(dst, tenths / 10, STR_CONV_MODE_LEFT_ALIGN, 3);
    *dst++ = CHAR_PERIOD;
    dst = ConvertIntToDecimalStringN(dst, tenths % 10, STR_CONV_MODE_LEFT_ALIGN, 1);
    *dst++ = CHAR_s;
    *dst = EOS;
    return dst;
}

// The result, kept from the finish on the water to the prize on the beach (not saved: nothing can save in between).
static EWRAM_DATA struct {
    u8 place;           // 0 = out
    u16 item;
    u16 wins;
    u16 frames;
} sResult = {0};

static void BufferResult(void)
{
    gSpecialVar_Result = sResult.place;
    gSpecialVar_0x8004 = sResult.item;
    gSpecialVar_0x8005 = sResult.wins;
    if (sResult.place >= 1 && sResult.place <= SURF_RACE_RIVALS + 1)
        StringCopy(gStringVar1, sPlaceNames[sResult.place - 1]);
    FormatRaceTime(gStringVar2, sResult.frames);
}

// Over the line or out (VAR_RESULT = place, 0 = out), on the water: the prize is drawn, a win counted, the records kept.
// Out: VAR_RESULT place, VAR_0x8004 the prize (ITEM_NONE for none), VAR_0x8005 the wins, STR_VAR_1 the place, STR_VAR_2 the time.
void JadeSurfRace_RecordFinish(void)
{
    u32 wins = VarGet(VAR_JADE_SURF_RACE_WINS);

    sResult.place = gSpecialVar_Result;
    sResult.item = JadeSurfRace_GetPlaceReward(gSpecialVar_Result, Random());
    // A7 (user, 2027-01-01): the 1st-place item (PP Up, Rare Candy or Exp. Candy XL) once a day; later wins that day: money
    if (gSpecialVar_Result == 1)
    {
        if (FlagGet(FLAG_DAILY_JADE_SURF_RACE_PRIZE))
            sResult.item = ITEM_NONE;
        else
            FlagSet(FLAG_DAILY_JADE_SURF_RACE_PRIZE);
    }
    sResult.frames = sRace != NULL ? sRace->playerFinishFrame : 0;
    if (gSpecialVar_Result == 1 && wins < 9999)
    {
        wins++;
        VarSet(VAR_JADE_SURF_RACE_WINS, wins);
    }
    sResult.wins = wins;
    FlagSet(FLAG_JADE_SURF_RACE_TRIED);
    JadeSurfRace_RecordResult(sResult.place, sResult.frames);
    BufferResult();
}

// The milestone prizes (user, 2027-01-01, A7): the Choice Scarf is won at 3 wins and the 3 Lucky Eggs at 10, but the organiser
// hands them over only from 6 and 8 Badges. A quest already done (an older save that got the prize) gives nothing again.
u32 JadeSurfRace_GetMilestone(void)
{
    u32 wins = VarGet(VAR_JADE_SURF_RACE_WINS), badges = 0, i;

    for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE08_GET; i++)
        badges += FlagGet(i) ? 1 : 0;
    if (wins >= 3 && JadeQuests_GetStatus(QUEST_SURF_RACE_3) != JQS_DONE && JadeQuests_GetStatus(QUEST_SURF_RACE_3) != JQS_DONE_UNLOGGED)
        return badges >= 6 ? SURF_RACE_MILESTONE_SCARF : SURF_RACE_MILESTONE_SCARF_WAITS;
    if (wins >= 10 && JadeQuests_GetStatus(QUEST_SURF_RACE_10) != JQS_DONE && JadeQuests_GetStatus(QUEST_SURF_RACE_10) != JQS_DONE_UNLOGGED)
        return badges >= 8 ? SURF_RACE_MILESTONE_EGGS : SURF_RACE_MILESTONE_EGGS_WAITS;
    return SURF_RACE_MILESTONE_NONE;
}

// For the organiser's script: VAR_RESULT = JadeSurfRace_GetMilestone().
void JadeSurfRace_CheckMilestone(void)
{
    gSpecialVar_Result = JadeSurfRace_GetMilestone();
}

// On the beach, for the prize script: the same as JadeSurfRace_RecordFinish gave.
void JadeSurfRace_LoadPrize(void)
{
    BufferResult();
}

static void Task_SurfRacePrize(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    ScriptContext_SetupScript(JadeSurfRace_EventScript_Prize);
    DestroyTask(taskId);
}

static void FieldCB_SurfRaceReturn(void)
{
    Overworld_PlaySpecialMapMusic();
    WarpFadeInScreen();
    LockPlayerFieldControls();
    CreateTask(Task_SurfRacePrize, 0x50);
}

// After the result on the water: the race ends and the player goes back to the beach, in front of the organiser, who
// hands out the prize there (the user, 2026-12-29). The script waits with waitstate; the map load ends it.
void JadeSurfRace_ReturnToBeach(void)
{
    JadeSurfRace_End();
    SetWarpDestination(MAP_GROUP(MAP_ROUTE109), MAP_NUM(MAP_ROUTE109), WARP_ID_NONE, 18, 22);
    DoWarp();
    ResetInitialPlayerAvatarState();
    gFieldCallback = FieldCB_SurfRaceReturn;
}

// The organiser, before the fee: STR_VAR_2 says where the player starts (VAR_RESULT: 0 far left, 1 middle, 2 far right side).
void JadeSurfRace_BufferStartSlot(void)
{
    u32 slot = JadeSurfRace_SlotForLastPlace(REC_PLACE(gSaveBlock3Ptr->jadeSurfRace.last));

    if (slot == SURF_RACE_FIRST_SLOT && REC_PLACE(gSaveBlock3Ptr->jadeSurfRace.last) == 0)
        gSpecialVar_Result = 1;
    else if (slot < SURF_RACE_SLOTS / 2)
        gSpecialVar_Result = 0;
    else
        gSpecialVar_Result = 2;
    ConvertIntToDecimalStringN(gStringVar2, slot + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
}

// ---------------------------------------------------------------------------------------------------------------------------
// ATTEMPTS: the player's records (the organiser's menu)

#define REC_WIN_W 28
#define REC_WIN_H 12

static const struct WindowTemplate sRecordsTemplate = {
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = REC_WIN_W,
    .height = REC_WIN_H,
    .paletteNum = 15,
    .baseBlock = 0x8,
};

static void Task_Records(u8 taskId)
{
    if (!JOY_NEW(A_BUTTON | B_BUTTON))
        return;
    PlaySE(SE_SELECT);
    ClearStdWindowAndFrameToTransparent(gTasks[taskId].data[0], TRUE);
    RemoveWindow(gTasks[taskId].data[0]);
    DestroyTask(taskId);
    ScriptContext_Enable();
}

static void PrintRecordRow(u32 windowId, u32 x, u32 y, u16 entry)
{
    u8 text[24], *p;
    u32 place = REC_PLACE(entry);

    if (entry == 0)
    {
        AddTextPrinterParameterized(windowId, FONT_NORMAL, COMPOUND_STRING("-"), x, y, TEXT_SKIP_DRAW, NULL);
        return;
    }
    p = FormatRaceTime(text, REC_FRAMES(entry));
    *p++ = CHAR_SPACE;
    *p++ = CHAR_SPACE;
    StringCopy(p, place == REC_OUT ? COMPOUND_STRING("out") : sPlaceNames[place - 1]);
    AddTextPrinterParameterized(windowId, FONT_NORMAL, place == REC_OUT ? COMPOUND_STRING("out") : text, x, y, TEXT_SKIP_DRAW, NULL);
}

// The script waits with waitstate; A or B closes it.
void JadeSurfRace_ShowRecords(void)
{
    const struct JadeSurfRaceRecords *rec = &gSaveBlock3Ptr->jadeSurfRace;
    u32 windowId = AddWindow(&sRecordsTemplate), i;
    u8 text[32], *p;

    if (windowId == WINDOW_NONE)
    {
        ScriptContext_Enable();
        return;
    }
    DrawStdWindowFrame(windowId, FALSE);
    FillWindowPixelBuffer(windowId, PIXEL_FILL(1));
    AddTextPrinterParameterized(windowId, FONT_NORMAL, COMPOUND_STRING("SURF RACE RECORDS"), 4, 1, TEXT_SKIP_DRAW, NULL);
    // left: the counts and the last race
    p = StringCopy(text, COMPOUND_STRING("Races  "));
    ConvertIntToDecimalStringN(p, rec->attempts, STR_CONV_MODE_LEFT_ALIGN, 5);
    AddTextPrinterParameterized(windowId, FONT_NORMAL, text, 4, 17, TEXT_SKIP_DRAW, NULL);
    p = StringCopy(text, COMPOUND_STRING("Wins  "));
    ConvertIntToDecimalStringN(p, VarGet(VAR_JADE_SURF_RACE_WINS), STR_CONV_MODE_LEFT_ALIGN, 4);
    AddTextPrinterParameterized(windowId, FONT_NORMAL, text, 4, 33, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(windowId, FONT_NORMAL, COMPOUND_STRING("Last race"), 4, 57, TEXT_SKIP_DRAW, NULL);
    PrintRecordRow(windowId, 4, 73, rec->last);
    // right: the five best times
    AddTextPrinterParameterized(windowId, FONT_NORMAL, COMPOUND_STRING("BEST TIMES"), 116, 1, TEXT_SKIP_DRAW, NULL);
    for (i = 0; i < ARRAY_COUNT(rec->best); i++)
    {
        ConvertIntToDecimalStringN(text, i + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
        AddTextPrinterParameterized(windowId, FONT_NORMAL, text, 116, 17 + i * 16, TEXT_SKIP_DRAW, NULL);
        PrintRecordRow(windowId, 132, 17 + i * 16, rec->best[i]);
    }
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
    gTasks[CreateTask(Task_Records, 0x50)].data[0] = windowId;
}

// The end, just before the warp back to the beach.
void JadeSurfRace_End(void)
{
    if (sRace == NULL)
        return;
    CloseHud();
    DestroyRaceSprites();
    if (FuncIsActiveTask(Task_SurfRace))
        DestroyTask(FindTaskIdByFunc(Task_SurfRace));
    VarSet(VAR_JADE_SURF_MON, sRace->oldSurfMon);   // the race's Pokémon was only for the race
    sRace->state = RACE_NONE;
    sRace = NULL;
}
