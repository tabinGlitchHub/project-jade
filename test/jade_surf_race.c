#include "global.h"
#include "test/test.h"
#include "jade_surf_race.h"
#include "jade_quests.h"
#include "event_data.h"
#include "fieldmap.h"
#include "constants/event_object_movement.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/jade_quests.h"

// Project Jade G30: the surf race off Slateport's beach (src/jade_surf_race.c, flows/100-surf-race.md).

#define FIRST_SLOT 2     // the first race's start: the middle

static u32 BestLineTiles(void)
{
    return JadeSurfRace_GetBestLine(FIRST_SLOT)->steps;
}

static u32 PlayerFrames(u32 framesPerTile)
{
    return (BestLineTiles() - 1) * framesPerTile;     // a clean run on the best line (the finish counts as the last step starts)
}

static u32 RivalFrames(u32 i, u32 level)
{
    s32 x, y;
    u32 cps;

    return JadeSurfRace_SimulateRival(i, FIRST_SLOT, JadeSurfRace_GetRivalFramesPerTile(i, level), &x, &y, &cps);
}

TEST("Surf race: every rival passes every buoy and crosses the line, from any slot at any speed (G30)")
{
    u32 i = 0;
    s32 x, y;
    u32 cps, frames;

    for (u32 j = 0; j < JadeSurfRace_GetRivalCount(); j++)
        PARAMETRIZE_LABEL("%S", JadeSurfRace_GetRival(j)->name) { i = j; }
    for (u32 slot = 0; slot < JadeSurfRace_GetSlotCount(); slot++)
    {
        const struct JadeSurfRaceLine *line = JadeSurfRace_GetLine(slot, i);

        // a tile between racers: never the player's slot, never another rival's
        EXPECT_NE(line->startX, JadeSurfRace_GetBestLine(slot)->startX);
        for (u32 k = 0; k < i; k++)
        {
            s32 gap = line->startX - JadeSurfRace_GetLine(slot, k)->startX;

            EXPECT_GE(gap < 0 ? -gap : gap, 2);
        }
        for (u32 fpt = 4; fpt <= 10; fpt++)
        {
            frames = JadeSurfRace_SimulateRival(i, slot, fpt, &x, &y, &cps);
            EXPECT_EQ(cps, JadeSurfRace_GetCheckpointCount());
            EXPECT_LE(y, 25);
            // the race moves it exactly as the course tool timed it
            EXPECT_EQ(frames, (line->steps - 1) * fpt + line->stallFrames);
        }
    }
}

TEST("Surf race: the last race's place picks the start slot, the far left the shortest (G30)")
{
    EXPECT_EQ(JadeSurfRace_SlotForLastPlace(0), FIRST_SLOT);     // the first race: the middle
    EXPECT_EQ(JadeSurfRace_SlotForLastPlace(1), 0);              // won: the far left
    EXPECT_EQ(JadeSurfRace_SlotForLastPlace(3), 2);
    EXPECT_EQ(JadeSurfRace_SlotForLastPlace(6), 5);              // last: the far right
    EXPECT_EQ(JadeSurfRace_SlotForLastPlace(7), 5);              // out
    for (u32 slot = 1; slot < JadeSurfRace_GetSlotCount(); slot++)
        EXPECT_LT(JadeSurfRace_GetBestLine(slot - 1)->steps, JadeSurfRace_GetBestLine(slot)->steps);
}

TEST("Surf race: the records keep the last race and the five best times, fastest first (G30)")
{
    struct JadeSurfRaceRecords *rec = &gSaveBlock3Ptr->jadeSurfRace;

    memset(rec, 0, sizeof(*rec));
    JadeSurfRace_RecordResult(3, 1500);
    JadeSurfRace_RecordResult(1, 1200);
    JadeSurfRace_RecordResult(0, 400);       // out: the last race, not a best time
    JadeSurfRace_RecordResult(2, 1300);
    EXPECT_EQ(rec->best[0], 1200 | (1 << 13));
    EXPECT_EQ(rec->best[1], 1300 | (2 << 13));
    EXPECT_EQ(rec->best[2], 1500 | (3 << 13));
    EXPECT_EQ(rec->best[3], 0);
    EXPECT_EQ(rec->last, 1300 | (2 << 13));
    for (u32 n = 0; n < 6; n++)
        JadeSurfRace_RecordResult(4, 1000 + n);
    EXPECT_EQ(rec->best[0], 1000 | (4 << 13));
    EXPECT_EQ(rec->best[4], 1004 | (4 << 13));    // the five fastest only
    memset(rec, 0, sizeof(*rec));
}

TEST("Surf race: rivals ride at the next badge's level cap (G30)")
{
    EXPECT_EQ(JadeSurfRace_GetRivalLevel(), 15);     // no badges: Roxanne's
    for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE05_GET; flag++)
        FlagSet(flag);
    EXPECT_EQ(JadeSurfRace_GetRivalLevel(), 33);     // the race opens with the 5th badge: Winona's next
    for (u32 flag = FLAG_BADGE06_GET; flag <= FLAG_BADGE08_GET; flag++)
        FlagSet(flag);
    FlagSet(FLAG_IS_CHAMPION);
    EXPECT_EQ(JadeSurfRace_GetRivalLevel(), 58);     // after them all: the last cap
    // RAY's Sharpedo, trained (31 IVs, 252 EVs, a Speed nature): ((190 + 31 + 63) * 33 / 100 + 5) * 1.1
    EXPECT_EQ(JadeSurfRace_GetRivalSpeed(0, 33), 107);
}

TEST("Surf race: at every cap the leader is fastest, then the second, then the other three (G30)")
{
    static const u8 sCaps[] = {31, 33, 42, 46, 58};

    for (u32 c = 0; c < ARRAY_COUNT(sCaps); c++)
    {
        u32 leader = RivalFrames(0, sCaps[c]), second = RivalFrames(1, sCaps[c]);

        EXPECT_LE(JadeSurfRace_GetRivalFramesPerTile(0, sCaps[c]), JadeSurfRace_GetRivalFramesPerTile(1, sCaps[c]));
        EXPECT_LT(leader, second);
        for (u32 i = 2; i < 5; i++)
            EXPECT_LT(second, RivalFrames(i, sCaps[c]));
    }
    // by the last cap the two fast ones are at the old fixed 1.6x and 1.33x
    EXPECT_EQ(JadeSurfRace_GetRivalFramesPerTile(0, 58), 5);
    EXPECT_EQ(JadeSurfRace_GetRivalFramesPerTile(1, 58), 6);
}

TEST("Surf race: when it opens, a fair surfer at the cap can win (G30)")
{
    // at the 6th badge's cap (33) RAY rides at 7 frames a tile; a surfer with Speed about 70 to 100 there rides at 8
    EXPECT_EQ(JadeSurfRace_GetRivalFramesPerTile(0, 33), 7);
    EXPECT_LT(PlayerFrames(8), RivalFrames(0, 33));         // a clean run catches RAY through his two mistakes
    EXPECT_GT(PlayerFrames(8) + 60, RivalFrames(0, 33));    // but only just
    // a slower surfer (9 frames a tile, Speed under 70) still makes the podium: it beats the three at the back
    for (u32 i = 2; i < 5; i++)
        EXPECT_LT(PlayerFrames(9), RivalFrames(i, 33));
    // as fast as RAY, a clean run wins by more than a second at any cap
    EXPECT_LT(PlayerFrames(JadeSurfRace_GetRivalFramesPerTile(0, 33)) + 60, RivalFrames(0, 33));
    EXPECT_LT(PlayerFrames(JadeSurfRace_GetRivalFramesPerTile(0, 58)) + 60, RivalFrames(0, 58));
}

TEST("Surf race: prizes for 1st, 2nd and 3rd only (G30)")
{
    for (u32 roll = 0; roll < 3; roll++)
    {
        u32 item = JadeSurfRace_GetPlaceReward(1, roll);
        EXPECT(item == ITEM_PP_UP || item == ITEM_RARE_CANDY || item == ITEM_EXP_CANDY_XL);
    }
    EXPECT_NE(JadeSurfRace_GetPlaceReward(1, 0), JadeSurfRace_GetPlaceReward(1, 1));
    EXPECT_NE(JadeSurfRace_GetPlaceReward(1, 1), JadeSurfRace_GetPlaceReward(1, 2));
    EXPECT_EQ(JadeSurfRace_GetPlaceReward(2, 0), ITEM_BIG_PEARL);
    EXPECT_EQ(JadeSurfRace_GetPlaceReward(3, 0), ITEM_PEARL);
    for (u32 place = 4; place <= 6; place++)
        EXPECT_EQ(JadeSurfRace_GetPlaceReward(place, 0), ITEM_NONE);
    EXPECT_EQ(JadeSurfRace_GetPlaceReward(0, 0), ITEM_NONE);   // gave up
}

TEST("Surf race: course tiles are Route 109's, and Route 108's shifted by its connection (G30)")
{
    s32 mx, my, cx, cy;

    EXPECT(JadeSurfRace_CourseToMap(20, 26, MAP_GROUP(MAP_ROUTE109), MAP_NUM(MAP_ROUTE109), &mx, &my));
    EXPECT_EQ(mx, 20);
    EXPECT_EQ(my, 26);
    // Route 108 joins Route 109's left edge at 109's y 40: its tile (59, 6) is course (-1, 46)
    EXPECT(JadeSurfRace_CourseToMap(-1, 46, MAP_GROUP(MAP_ROUTE108), MAP_NUM(MAP_ROUTE108), &mx, &my));
    EXPECT_EQ(mx, 59);
    EXPECT_EQ(my, 6);
    EXPECT(JadeSurfRace_MapToCourse(59, 6, MAP_GROUP(MAP_ROUTE108), MAP_NUM(MAP_ROUTE108), &cx, &cy));
    EXPECT_EQ(cx, -1);
    EXPECT_EQ(cy, 46);
    // any other map is off the course
    EXPECT(!JadeSurfRace_MapToCourse(5, 5, MAP_GROUP(MAP_ROUTE107), MAP_NUM(MAP_ROUTE107), &cx, &cy));
}

TEST("Surf race: the race is off unless the organiser started it (G30)")
{
    EXPECT(!JadeSurfRace_IsActive());
}

TEST("Surf race: a buoy counts on reaching its line, near it or far off (G30)")
{
    const struct JadeSurfRaceCheckpoint *turn = JadeSurfRace_GetCheckpoint(2);    // west, at Route 108's west end
    const struct JadeSurfRaceCheckpoint *home = JadeSurfRace_GetCheckpoint(6);    // north, on the way to the beach

    EXPECT_EQ(turn->passDir, DIR_WEST);
    EXPECT(JadeSurfRace_IsBuoyPassed(2, turn->buoyX, turn->buoyY));
    EXPECT(JadeSurfRace_IsBuoyPassed(2, turn->buoyX, turn->buoyY + 4));
    EXPECT(JadeSurfRace_IsBuoyPassed(2, turn->buoyX - 1, turn->buoyY - 2));
    EXPECT(!JadeSurfRace_IsBuoyPassed(2, turn->buoyX + 1, turn->buoyY));
    EXPECT_EQ(home->passDir, DIR_NORTH);
    EXPECT(JadeSurfRace_IsBuoyPassed(6, home->buoyX - 3, home->buoyY));
    EXPECT(!JadeSurfRace_IsBuoyPassed(6, home->buoyX, home->buoyY + 1));
}

TEST("Surf race: a wall at Route 108's west edge keeps racers on the course past the turn buoy (G30)")
{
    const struct JadeSurfRaceCheckpoint *turn = JadeSurfRace_GetCheckpoint(2);
    s32 cx, cy;

    // Route 108's column 0 is open, the column beyond it (Route 107) is the wall
    JadeSurfRace_MapToCourse(0, 8, MAP_GROUP(MAP_ROUTE108), MAP_NUM(MAP_ROUTE108), &cx, &cy);
    EXPECT(!JadeSurfRace_IsWall(cx, cy));
    JadeSurfRace_MapToCourse(-1, 8, MAP_GROUP(MAP_ROUTE108), MAP_NUM(MAP_ROUTE108), &cx, &cy);
    EXPECT(JadeSurfRace_IsWall(cx, cy));
    // the turn buoy's line is inside the wall, so it can still be passed
    EXPECT(!JadeSurfRace_IsWall(turn->buoyX, turn->buoyY));
    EXPECT(!JadeSurfRace_IsWall(turn->buoyX - 1, turn->buoyY));
    // not during an ordinary swim
    EXPECT(!JadeSurfRace_BlocksPlayerAt(MAP_OFFSET - 1, MAP_OFFSET + 8));
}

static void SetBadges(u32 n)
{
    for (u32 i = 0; i < 8; i++)
    {
        if (i < n)
            FlagSet(FLAG_BADGE01_GET + i);
        else
            FlagClear(FLAG_BADGE01_GET + i);
    }
}

TEST("Surf race: the Choice Scarf and the Lucky Eggs wait for 6 and 8 Badges (A7)")
{
    JadeQuests_OnNewGame();
    VarSet(VAR_JADE_SURF_RACE_WINS, 2);
    SetBadges(8);
    EXPECT_EQ(JadeSurfRace_GetMilestone(), SURF_RACE_MILESTONE_NONE);
    VarSet(VAR_JADE_SURF_RACE_WINS, 3);
    SetBadges(5);
    EXPECT_EQ(JadeSurfRace_GetMilestone(), SURF_RACE_MILESTONE_SCARF_WAITS);
    SetBadges(6);
    EXPECT_EQ(JadeSurfRace_GetMilestone(), SURF_RACE_MILESTONE_SCARF);
    JadeQuests_Complete(QUEST_SURF_RACE_3);                  // the organiser gave it (or an older save had it already)
    EXPECT_EQ(JadeSurfRace_GetMilestone(), SURF_RACE_MILESTONE_NONE);
    VarSet(VAR_JADE_SURF_RACE_WINS, 10);
    SetBadges(7);
    EXPECT_EQ(JadeSurfRace_GetMilestone(), SURF_RACE_MILESTONE_EGGS_WAITS);
    SetBadges(8);
    EXPECT_EQ(JadeSurfRace_GetMilestone(), SURF_RACE_MILESTONE_EGGS);
    JadeQuests_Complete(QUEST_SURF_RACE_10);
    EXPECT_EQ(JadeSurfRace_GetMilestone(), SURF_RACE_MILESTONE_NONE);
    VarSet(VAR_JADE_SURF_RACE_WINS, 0);
    SetBadges(0);
    JadeQuests_OnNewGame();
}
