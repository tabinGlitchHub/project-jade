// Project Jade: overworld wild Pokémon (OWEs) spawn only on tiles the player can get to from where they stand, by the
// way they are moving now (user, 2026-12-23: no spawns on a patch of grass cut off by water while walking, or a
// shiny out of reach). Walking: land only (no water, ledges jumped one way). Surfing: water only. Diving: anywhere
// open. Existing spawns stay when the player gets on or off the water; only new ones follow the new way.
//
// A flood fill from the player's tile over a window around them (the spawn area, 15x9, plus 8 tiles each way for
// short detours), with the player's own collision rules: the collision bit, one-way tiles, ledges, elevation
// changes (stairs, bridges), the map's edge, and objects that block (people, trees to Cut, boulders, item balls; not
// wild Pokémon or the follower). A path that only joins further away than the window counts as out of reach.
//
// The fill runs a slice per frame (JadeReach_Update, from UpdateOverworldWildEncounter): done at once it took 3-5
// frames of CPU on Route 118 and stuttered (each map lookup is slow). It is kept while the player walks within
// REACH_REUSE tiles of where it started, on the same map and the same way (walking, surfing, diving), and on a
// tile it reached; past that a new one starts. Until it is done no tile counts as reachable, so nothing spawns for
// those ~30 frames.

#include "global.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "jade_spawn_reach.h"
#include "metatile_behavior.h"
#include "constants/event_objects.h"
#include "constants/trainer_types.h"

#define REACH_RADIUS_X 15
#define REACH_RADIUS_Y 12
#define REACH_WIDTH    (2 * REACH_RADIUS_X + 1)
#define REACH_HEIGHT   (2 * REACH_RADIUS_Y + 1)
#define REACH_TILES    (REACH_WIDTH * REACH_HEIGHT)
#define REACH_QUEUE    (REACH_TILES * 2) // a tile can be reached at more than one elevation (stairs, bridges)

// Work per frame: tiles read from the map, then queue entries expanded (each about a fifth of a frame at most, measured).
#define REACH_READ_PER_FRAME 40
#define REACH_FILL_PER_FRAME 16
// The fill is kept while the player is this close to where it started: their spawn area (15x9) stays in the window.
#define REACH_REUSE 8

STATIC_ASSERT(REACH_WIDTH <= 32 && REACH_HEIGHT <= 32, JadeReachWindowFitsQueueEntry);

enum { REACH_LAND, REACH_WATER, REACH_UNDERWATER };
enum { REACH_IDLE, REACH_READING, REACH_START_FILL, REACH_FILLING, REACH_DONE };

#define TILE_ELEVATION_MASK 0x0F
#define TILE_IMPASSABLE     0x10 // the collision bit, or off the map with no connection
#define TILE_OBJECT         0x20 // an object stands there that blocks the player

extern bool8 (*const gOppositeDirectionBlockedMetatileFuncs[])(u8);
extern bool8 (*const gDirectionBlockedMetatileFuncs[])(u8);

static bool8 (*const sLedgeFuncs[])(u8) = {
    [DIR_SOUTH - 1] = MetatileBehavior_IsJumpSouth,
    [DIR_NORTH - 1] = MetatileBehavior_IsJumpNorth,
    [DIR_WEST - 1]  = MetatileBehavior_IsJumpWest,
    [DIR_EAST - 1]  = MetatileBehavior_IsJumpEast,
};

static const s8 sStepX[] = { [DIR_SOUTH - 1] = 0, [DIR_NORTH - 1] = 0, [DIR_WEST - 1] = -1, [DIR_EAST - 1] = 1 };
static const s8 sStepY[] = { [DIR_SOUTH - 1] = 1, [DIR_NORTH - 1] = -1, [DIR_WEST - 1] = 0, [DIR_EAST - 1] = 0 };

struct ReachOrigin
{
    s16 x, y;
    u8 elevation;
    u8 mode;
    u8 mapGroup;
    u8 mapNum;
};

static EWRAM_DATA u8 sTileBehavior[REACH_TILES] = {0};
static EWRAM_DATA u8 sTileInfo[REACH_TILES] = {0};
static EWRAM_DATA u16 sReachedElevations[REACH_TILES] = {0}; // bit e: the player can stand there at elevation e
static EWRAM_DATA u16 sQueue[REACH_QUEUE] = {0};
static EWRAM_DATA struct ReachOrigin sOrigin = {0};
static EWRAM_DATA u8 sPhase = REACH_IDLE;
static EWRAM_DATA u16 sCursor = 0; // reading: next tile; filling: queue head
static EWRAM_DATA u16 sQueueTail = 0;

void JadeReach_Invalidate(void)
{
    sPhase = REACH_IDLE;
}

static u32 GetReachMode(void)
{
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_UNDERWATER))
        return REACH_UNDERWATER;
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        return REACH_WATER;
    return REACH_LAND;
}

static void GetCurrentOrigin(struct ReachOrigin *origin)
{
    s16 x, y;
    u32 elevation;

    PlayerGetDestCoords(&x, &y);
    elevation = MapGridGetElevationAt(x, y);
    if (elevation == ELEVATION_TRANSITION || elevation == ELEVATION_MULTI_LEVEL)
        elevation = gObjectEvents[gPlayerAvatar.objectEventId].currentElevation;
    origin->x = x;
    origin->y = y;
    origin->elevation = elevation;
    origin->mode = GetReachMode();
    origin->mapGroup = gSaveBlock1Ptr->location.mapGroup;
    origin->mapNum = gSaveBlock1Ptr->location.mapNum;
}

static bool32 IsSameMapAndMode(const struct ReachOrigin *a, const struct ReachOrigin *b)
{
    return a->mode == b->mode && a->mapGroup == b->mapGroup && a->mapNum == b->mapNum;
}

static inline s32 WindowIndex(s32 wx, s32 wy)
{
    return wy * REACH_WIDTH + wx;
}

static inline bool32 IsInWindow(s32 wx, s32 wy)
{
    return wx >= 0 && wx < REACH_WIDTH && wy >= 0 && wy < REACH_HEIGHT;
}

static bool32 CanStandInMode(u32 behavior, u32 mode)
{
    switch (mode)
    {
    case REACH_LAND:
        return !MetatileBehavior_IsSurfableWaterOrUnderwater(behavior);
    case REACH_WATER:
        return MetatileBehavior_IsSurfableWaterOrUnderwater(behavior);
    default:
        return TRUE;
    }
}

// IsElevationMismatchAt, on the read tile.
static bool32 IsElevationMismatch(u32 elevation, u32 tileElevation)
{
    if (elevation == ELEVATION_TRANSITION || tileElevation == ELEVATION_TRANSITION || tileElevation == ELEVATION_MULTI_LEVEL)
        return FALSE;
    return tileElevation != elevation;
}

static void ReadTiles(void)
{
    u32 end = sCursor + REACH_READ_PER_FRAME;

    if (end > REACH_TILES)
        end = REACH_TILES;
    for (; sCursor < end; sCursor++)
    {
        s32 x = sOrigin.x + (sCursor % REACH_WIDTH) - REACH_RADIUS_X;
        s32 y = sOrigin.y + (sCursor / REACH_WIDTH) - REACH_RADIUS_Y;
        u32 info = MapGridGetElevationAt(x, y) & TILE_ELEVATION_MASK;

        if (MapGridGetCollisionAt(x, y) || GetMapBorderIdAt(x, y) == CONNECTION_INVALID)
            info |= TILE_IMPASSABLE;
        sTileInfo[sCursor] = info;
        sTileBehavior[sCursor] = MapGridGetMetatileBehaviorAt(x, y);
    }
}

static void MarkBlockingObjects(void)
{
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *obj = &gObjectEvents[i];
        s32 wx, wy;

        if (!obj->active || obj->isPlayer || obj->invisible
         || obj->localId == OBJ_EVENT_ID_FOLLOWER || obj->localId == OBJ_EVENT_ID_NPC_FOLLOWER
         || obj->trainerType == TRAINER_TYPE_OW_WILD_ENCOUNTER)
            continue;
        wx = obj->currentCoords.x - sOrigin.x + REACH_RADIUS_X;
        wy = obj->currentCoords.y - sOrigin.y + REACH_RADIUS_Y;
        if (IsInWindow(wx, wy))
            sTileInfo[WindowIndex(wx, wy)] |= TILE_OBJECT;
    }
}

static void StartFill(void)
{
    memset(sReachedElevations, 0, sizeof(sReachedElevations));
    MarkBlockingObjects();
    sReachedElevations[WindowIndex(REACH_RADIUS_X, REACH_RADIUS_Y)] = 1 << sOrigin.elevation;
    sQueue[0] = (REACH_RADIUS_Y << 5 | REACH_RADIUS_X) | (sOrigin.elevation << 10);
    sCursor = 0;
    sQueueTail = 1;
}

// One step from window tile (wx, wy) at `elevation` in `direction`, as the player would take it: TRUE with the window
// tile and elevation it ends on.
static bool32 TryReachStep(s32 wx, s32 wy, u32 elevation, enum Direction direction, s32 *outWx, s32 *outWy, u32 *outElevation)
{
    s32 nwx = wx + sStepX[direction - 1], nwy = wy + sStepY[direction - 1];
    bool32 jumped = FALSE;
    u32 i, info, behavior, tileElevation;

    if (gOppositeDirectionBlockedMetatileFuncs[direction - 1](sTileBehavior[WindowIndex(wx, wy)]))
        return FALSE;
    if (!IsInWindow(nwx, nwy))
        return FALSE;
    if (sOrigin.mode == REACH_LAND && sLedgeFuncs[direction - 1](sTileBehavior[WindowIndex(nwx, nwy)]))
    {
        nwx += sStepX[direction - 1]; // over the ledge, landing beyond it
        nwy += sStepY[direction - 1];
        jumped = TRUE;
        if (!IsInWindow(nwx, nwy))
            return FALSE;
    }
    i = WindowIndex(nwx, nwy);
    info = sTileInfo[i];
    behavior = sTileBehavior[i];
    if (info & (TILE_IMPASSABLE | TILE_OBJECT))
        return FALSE;
    if (!jumped && gDirectionBlockedMetatileFuncs[direction - 1](behavior))
        return FALSE;
    tileElevation = info & TILE_ELEVATION_MASK;
    if (!CanStandInMode(behavior, sOrigin.mode) || IsElevationMismatch(elevation, tileElevation))
        return FALSE;

    *outWx = nwx;
    *outWy = nwy;
    // As ObjectEventUpdateElevation: a transition tile (stairs, ramps) sets the player's elevation to 0, so the next
    // step may go to any elevation; a multi-level tile (bridges) keeps the one they had.
    *outElevation = (tileElevation == ELEVATION_MULTI_LEVEL) ? elevation : tileElevation;
    return TRUE;
}

static bool32 FillSome(void)
{
    u32 end = sCursor + REACH_FILL_PER_FRAME;

    while (sCursor < sQueueTail && sCursor < end)
    {
        u16 entry = sQueue[sCursor++];
        s32 wx = entry & 0x1F, wy = (entry >> 5) & 0x1F;
        u32 elevation = entry >> 10;

        for (enum Direction direction = DIR_SOUTH; direction <= DIR_EAST; direction++)
        {
            s32 nwx, nwy;
            u32 newElevation, i;

            if (!TryReachStep(wx, wy, elevation, direction, &nwx, &nwy, &newElevation))
                continue;
            i = WindowIndex(nwx, nwy);
            if (sReachedElevations[i] & (1 << newElevation))
                continue;
            sReachedElevations[i] |= 1 << newElevation;
            if (sQueueTail < REACH_QUEUE)
                sQueue[sQueueTail++] = (nwy << 5 | nwx) | (newElevation << 10);
        }
    }
    return sCursor >= sQueueTail;
}

// Whether the fill (done or under way) still serves the player where they are now.
static bool32 IsFillStillValid(const struct ReachOrigin *origin)
{
    s32 dx = origin->x - sOrigin.x, dy = origin->y - sOrigin.y;

    if (sPhase == REACH_IDLE || !IsSameMapAndMode(origin, &sOrigin))
        return FALSE;
    if (dx < -REACH_REUSE || dx > REACH_REUSE || dy < -REACH_REUSE || dy > REACH_REUSE)
        return FALSE;
    if (sPhase == REACH_DONE && sReachedElevations[WindowIndex(dx + REACH_RADIUS_X, dy + REACH_RADIUS_Y)] == 0)
        return FALSE; // somewhere the fill didn't reach (an object moved away, a scripted move): start again from here
    return TRUE;
}

void JadeReach_Update(void)
{
    struct ReachOrigin origin;

    GetCurrentOrigin(&origin);
    if (!IsFillStillValid(&origin))
    {
        sOrigin = origin;
        sCursor = 0;
        sPhase = REACH_READING;
    }

    switch (sPhase)
    {
    case REACH_READING:
        ReadTiles();
        if (sCursor >= REACH_TILES)
            sPhase = REACH_START_FILL;
        break;
    case REACH_START_FILL:
        StartFill();
        sPhase = REACH_FILLING;
        break;
    case REACH_FILLING:
        if (FillSome())
            sPhase = REACH_DONE;
        break;
    }
}

bool32 JadeReach_IsTileReachable(s32 x, s32 y)
{
    struct ReachOrigin origin;
    s32 wx, wy;

    GetCurrentOrigin(&origin);
    if (sPhase != REACH_DONE || !IsFillStillValid(&origin))
        return FALSE;
    wx = x - sOrigin.x + REACH_RADIUS_X;
    wy = y - sOrigin.y + REACH_RADIUS_Y;
    if (!IsInWindow(wx, wy))
        return FALSE;
    return sReachedElevations[WindowIndex(wx, wy)] != 0;
}
