#ifndef GUARD_JADE_SURF_RACE_H
#define GUARD_JADE_SURF_RACE_H

// Project Jade G30: the surf race off Slateport's beach (flow 100). The organiser on Route 109's beach takes a fee, the player picks
// a Pokémon that can Surf and races five rivals down Route 109, west along Route 108 to the turn buoy and back to the beach.
// The course and the rivals' lines (with their mistakes) come from jade/tools/surf_race.py (src/data/jade_surf_race.h).

struct JadeSurfRaceCheckpoint
{
    const u8 *name;
    s8 buoyX, buoyY;        // in course tiles (Route 109's; Route 108 is x - 60, y + 40)
    u8 passDir;             // the way the leg runs (DIR_*): the buoy is passed on reaching its column (west, east) or row
                            // (north, south), anywhere across the water
};

struct JadeSurfRaceRun
{
    u8 dir;                 // DIR_SOUTH..DIR_EAST: that many tiles; 0: a stall of that many frames (a mistake)
    u8 count;
};

// A racer's line from its start slot: runs, and its timing for the tests.
struct JadeSurfRaceLine
{
    const struct JadeSurfRaceRun *runs;
    u16 length;
    u16 steps;              // tiles on it
    u16 stallFrames;        // frames its stalls take
    s8 startX;              // on the start row SURF_RACE_START_Y
};

struct JadeSurfRaceRival
{
    const u8 *name;
    bool8 female;
    u16 mount;              // the species it rides, at the next badge's level cap (G30-h)
    u8 speedIv, speedEv;    // its Speed IV and EVs
    bool8 speedNature;      // a nature raising Speed
    u16 top[3];             // the rider's colour (light, mid, dark): cap and trunks, or swimsuit
    u8 riderRow;            // its row in graphics/jade/surf_race/riders_m.png or riders_f.png
};

// Map objects are not spawned and wild Pokémon don't appear while the race is set up or running.
bool32 JadeSurfRace_IsActive(void);
// field_control_avatar.c: the race takes the player's buttons other than the direction pad (START: give up). TRUE if handled.
bool32 JadeSurfRace_HandleInput(bool8 pressedStart);
// Sprites, HUD and task gone, the old surf mount back (before the warp to the beach).
void JadeSurfRace_End(void);

// For the captures: steers the player along the best line (call it every frame).
void JadeSurfRace_DebugAutopilot(void);
void JadeSurfRace_DebugLog(void);

// For the tests.
u32 JadeSurfRace_GetRivalCount(void);
const struct JadeSurfRaceRival *JadeSurfRace_GetRival(u32 i);
bool32 JadeSurfRace_IsBuoyPassed(u32 cp, s32 x, s32 y);
bool32 JadeSurfRace_IsWall(s32 cx, s32 cy);
bool32 JadeSurfRace_BlocksPlayerAt(s16 x, s16 y);
u32 JadeSurfRace_GetCheckpointCount(void);
const struct JadeSurfRaceCheckpoint *JadeSurfRace_GetCheckpoint(u32 i);
// The frames a rival's line takes (the player in playerSlot) at framesPerTile, counted the way the race moves it (to the
// start of its last step).
u32 JadeSurfRace_SimulateRival(u32 i, u32 playerSlot, u32 framesPerTile, s32 *endX, s32 *endY, u32 *checkpointsPassed);
const struct JadeSurfRaceLine *JadeSurfRace_GetLine(u32 playerSlot, u32 i);
const struct JadeSurfRaceLine *JadeSurfRace_GetBestLine(u32 playerSlot);
u32 JadeSurfRace_GetSlotCount(void);
// The player's start slot from the last race's place (0 = never raced, 7 = out): 1st far left, the first race the middle.
u32 JadeSurfRace_SlotForLastPlace(u32 lastPlace);
// The records in SaveBlock3 (G30-k): a finished or lost race (place 0 = out).
void JadeSurfRace_RecordResult(u32 place, u32 frames);
// A rival's Speed stat at a level, and its frames a tile (as the player's surfer: jade_surf.c).
u32 JadeSurfRace_GetRivalSpeed(u32 i, u32 level);
u32 JadeSurfRace_GetRivalFramesPerTile(u32 i, u32 level);
// The level the rivals' Pokémon are at: the next badge's cap (Hard: the leader's ace), whether caps are on or not.
u32 JadeSurfRace_GetRivalLevel(void);
u32 JadeSurfRace_GetPlaceReward(u32 place, u32 roll);
// The milestone prizes (A7): what the organiser hands over now. The numbers are used as they are in data/scripts/jade_surf_race.inc.
enum
{
    SURF_RACE_MILESTONE_NONE,
    SURF_RACE_MILESTONE_SCARF,        // 3 wins and 6 Badges: the Choice Scarf
    SURF_RACE_MILESTONE_EGGS,         // 10 wins and 8 Badges: 3 Lucky Eggs
    SURF_RACE_MILESTONE_SCARF_WAITS,  // 3 wins, fewer than 6 Badges
    SURF_RACE_MILESTONE_EGGS_WAITS,   // 10 wins, fewer than 8 Badges
};
u32 JadeSurfRace_GetMilestone(void);
bool32 JadeSurfRace_CourseToMap(s32 cx, s32 cy, u32 mapGroup, u32 mapNum, s32 *mx, s32 *my);
bool32 JadeSurfRace_MapToCourse(s32 mx, s32 my, u32 mapGroup, u32 mapNum, s32 *cx, s32 *cy);

#endif // GUARD_JADE_SURF_RACE_H
