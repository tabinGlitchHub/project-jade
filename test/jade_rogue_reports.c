#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "jade_absol_storm.h"
#include "jade_quests.h"
#include "jade_rogue_reports.h"
#include "overworld.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/difficulty.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/map_event_ids.h"
#include "constants/heal_locations.h"
#include "constants/jade_quests.h"
#include "constants/vars.h"

// Project Jade (G19-l, flow 85): rogue reports that repeat (src/jade_rogue_reports.c).

extern const u8 JadeRogueReport_EventScript_Rogue[];

static void ClearReports(void)
{
    JadeRogueReports_ClearSlot(0);
    JadeRogueReports_ClearSlot(1);
    VarSet(VAR_JADE_ROGUE_STEPS, 0);
}

TEST("Rogue reports: every spot has 1 tier I rogue and 3 each of tiers II, III and IV, and no Pokemon twice")
{
    u32 spot, i, j, tiers[JADE_ROGUE_TIER_IV + 1];
    u16 seen[JADE_ROGUE_SPOT_COUNT * JADE_ROGUE_PER_SPOT];
    u32 count = 0;

    for (spot = 0; spot < JADE_ROGUE_SPOT_COUNT; spot++)
    {
        const struct JadeRogueSpot *info = JadeRogueReports_GetSpot(spot);

        memset(tiers, 0, sizeof(tiers));
        for (i = 0; i < JADE_ROGUE_PER_SPOT; i++)
        {
            EXPECT(IsSpeciesEnabled(info->rogues[i].species));
            tiers[info->rogues[i].tier]++;
            for (j = 0; j < count; j++)
                EXPECT_NE(seen[j], info->rogues[i].species);
            seen[count++] = info->rogues[i].species;
        }
        EXPECT_EQ(tiers[JADE_ROGUE_TIER_I], 1);
        EXPECT_EQ(tiers[JADE_ROGUE_TIER_II], 3);
        EXPECT_EQ(tiers[JADE_ROGUE_TIER_III], 3);
        EXPECT_EQ(tiers[JADE_ROGUE_TIER_IV], 3);
    }
}

TEST("Rogue reports: every spawn tile's map holds the rogue's object")
{
    u32 spot, i, k;

    for (spot = 0; spot < JADE_ROGUE_SPOT_COUNT; spot++)
    {
        const struct JadeRogueSpot *info = JadeRogueReports_GetSpot(spot);

        EXPECT_GT(info->numSpawns, 0);
        for (i = 0; i < info->numSpawns; i++)
        {
            const struct MapHeader *header = Overworld_GetMapHeaderByGroupAndId(info->spawns[i].map >> 8, info->spawns[i].map & 0xFF);
            bool32 found = FALSE;

            for (k = 0; k < header->events->objectEventCount; k++)
            {
                if (header->events->objectEvents[k].script == JadeRogueReport_EventScript_Rogue)
                    found = TRUE;
            }
            EXPECT(found);
        }
    }
}

TEST("Rogue reports: levels, candies and money by tier and difficulty")
{
    EXPECT_EQ(JadeRogueReports_GetLevel(JADE_ROGUE_TIER_IV, DIFFICULTY_NORMAL), 55);
    EXPECT_EQ(JadeRogueReports_GetLevel(JADE_ROGUE_TIER_III, DIFFICULTY_NORMAL), 60);
    EXPECT_EQ(JadeRogueReports_GetLevel(JADE_ROGUE_TIER_II, DIFFICULTY_NORMAL), 65);
    EXPECT_EQ(JadeRogueReports_GetLevel(JADE_ROGUE_TIER_I, DIFFICULTY_NORMAL), 70);
    EXPECT_EQ(JadeRogueReports_GetLevel(JADE_ROGUE_TIER_I, DIFFICULTY_EASY), 65);
    EXPECT_EQ(JadeRogueReports_GetLevel(JADE_ROGUE_TIER_I, DIFFICULTY_HARD), 75);
    EXPECT_EQ(JadeRogueReports_GetLevel(JADE_ROGUE_TIER_I, DIFFICULTY_RADICAL), 80);

    EXPECT_EQ(JadeRogueReports_GetCandyItem(JADE_ROGUE_TIER_IV), ITEM_EXP_CANDY_S);
    EXPECT_EQ(JadeRogueReports_GetCandyItem(JADE_ROGUE_TIER_I), ITEM_EXP_CANDY_XL);
    EXPECT_EQ(JadeRogueReports_GetCandyCount(JADE_ROGUE_TIER_IV, DIFFICULTY_NORMAL), 3);
    EXPECT_EQ(JadeRogueReports_GetCandyCount(JADE_ROGUE_TIER_IV, DIFFICULTY_EASY), 2);   // 1.5, rounded up
    EXPECT_EQ(JadeRogueReports_GetCandyCount(JADE_ROGUE_TIER_IV, DIFFICULTY_HARD), 5);   // 4.5, rounded up
    EXPECT_EQ(JadeRogueReports_GetCandyCount(JADE_ROGUE_TIER_I, DIFFICULTY_RADICAL), 4);

    EXPECT_EQ(JadeRogueReports_GetMoney(JADE_ROGUE_TIER_IV, DIFFICULTY_NORMAL), 3000);
    EXPECT_EQ(JadeRogueReports_GetMoney(JADE_ROGUE_TIER_I, DIFFICULTY_NORMAL), 20000);
    EXPECT_EQ(JadeRogueReports_GetMoney(JADE_ROGUE_TIER_II, DIFFICULTY_HARD), 15000);
    EXPECT_EQ(JadeRogueReports_GetMoney(JADE_ROGUE_TIER_III, DIFFICULTY_EASY), 3000);
}

TEST("Rogue reports: boosts grow with the tier")
{
    // Tyranitar: Atk 134 > Sp. Atk 95, Def 110 > Sp. Def 100
    EXPECT_EQ(JadeRogueReports_GetBoostStats(SPECIES_TYRANITAR, JADE_ROGUE_TIER_IV), 1 << STAT_ATK);
    EXPECT_EQ(JadeRogueReports_GetBoostStats(SPECIES_TYRANITAR, JADE_ROGUE_TIER_III), (1 << STAT_ATK) | (1 << STAT_SPEED));
    EXPECT_EQ(JadeRogueReports_GetBoostStats(SPECIES_TYRANITAR, JADE_ROGUE_TIER_II), (1 << STAT_ATK) | (1 << STAT_SPEED) | (1 << STAT_DEF));
    EXPECT_EQ(JadeRogueReports_GetBoostStats(SPECIES_GENGAR, JADE_ROGUE_TIER_IV), 1 << STAT_SPATK);
    EXPECT_EQ(JadeRogueReports_GetBoostStats(SPECIES_GENGAR, JADE_ROGUE_TIER_I),
              (1 << STAT_ATK) | (1 << STAT_DEF) | (1 << STAT_SPEED) | (1 << STAT_SPATK) | (1 << STAT_SPDEF));
}

TEST("Rogue reports: two at most, never two at one spot, and the log names the rogue")
{
    u32 rand, spot0, spot1, rogue, spawn;
    const u8 *objective;
    u8 expected[48];

    ClearReports();
    for (rand = 0; rand < 200; rand += 7)
    {
        ClearReports();
        EXPECT_EQ(JadeRogueReports_Open(rand * 2654435761u), 0);
        EXPECT_EQ(JadeRogueReports_Open(rand), 1);
        EXPECT_EQ(JadeRogueReports_Open(rand + 1), JADE_ROGUE_SLOTS);
        EXPECT(JadeRogueReports_GetSlot(0, &spot0, NULL, NULL));
        EXPECT(JadeRogueReports_GetSlot(1, &spot1, NULL, NULL));
        EXPECT_NE(spot0, spot1);
    }

    ClearReports();
    JadeRogueReports_OpenSlot(1, JADE_ROGUE_SPOT_DESERT, 0, 2);
    EXPECT(JadeRogueReports_GetSlot(1, &spot0, &rogue, &spawn));
    EXPECT_EQ(spot0, JADE_ROGUE_SPOT_DESERT);
    EXPECT_EQ(rogue, 0);
    EXPECT_EQ(spawn, 2);
    EXPECT(!JadeRogueReports_GetSlot(0, NULL, NULL, NULL));
    objective = JadeQuests_GetStageObjective(QUEST_ROGUE_DESERT, 0);
    StringCopy(StringCopy(StringCopy(expected, COMPOUND_STRING("Stop the Rogue ")), GetSpeciesName(SPECIES_TYRANITAR)),
               COMPOUND_STRING(" (tier I)"));
    EXPECT_EQ(StringCompare(objective, expected), 0);
    // Another spot's quest keeps its plain objective.
    EXPECT_NE(StringCompare(JadeQuests_GetStageObjective(QUEST_ROGUE_SEA, 0), expected), 0);
    ClearReports();
}

// The Sleepless Woods (G19-f, QUEST_DRAFTS.md §3): Birch's one report before the title, his thank-you call after it,
// and the woods' scenes by the player's position.
extern const u8 JadeRogueStory_EventScript_VigorothCall[];
extern const u8 JadeRogueStory_EventScript_VigorothThanksCall[];
extern const u8 JadeRogueStory_EventScript_Uproar[];
extern const u8 JadeRogueStory_EventScript_Rampage[];

static void StandAt(u32 mapGroup, u32 mapNum, s32 x, s32 y)
{
    gSaveBlock1Ptr->location.mapGroup = mapGroup;
    gSaveBlock1Ptr->location.mapNum = mapNum;
    gSaveBlock1Ptr->pos.x = x;
    gSaveBlock1Ptr->pos.y = y;
}

TEST("Rogue reports: Birch's Sleepless Woods call 500 steps after the 4th badge, his thanks 50 steps after it")
{
    u32 i;

    JadeQuests_OnNewGame();
    ClearReports();
    FlagClear(FLAG_JADE_CHAMPION);
    FlagClear(FLAG_BADGE04_GET);
    FlagClear(FLAG_BADGE05_GET);
    StandAt(MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), 20, 43);
    for (i = 0; i < 600; i++)
        EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);

    FlagSet(FLAG_BADGE04_GET);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL); // the count is drawn
    for (i = 1; i < JADE_ROGUE_VIGOROTH_CALL_STEPS; i++)
        EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), JadeRogueStory_EventScript_VigorothCall);
    EXPECT_EQ(gSpecialVar_0x8006, TRUE); // on Route 104: the keeper comes out at once

    // Taken: no second call. Won the 5th badge first: no call at all.
    JadeQuests_Start(QUEST_ROGUE_VIGOROTH);
    for (i = 0; i < 600; i++)
        EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);

    JadeRogueReports_QueueThanksCall();
    for (i = 1; i < JADE_ROGUE_THANKS_STEPS; i++)
        EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), JadeRogueStory_EventScript_VigorothThanksCall);
    EXPECT_EQ(VarGet(VAR_JADE_ROGUE_STEPS), 0);

    JadeQuests_OnNewGame();
    ClearReports();
    FlagSet(FLAG_BADGE05_GET);
    for (i = 0; i < 600; i++)
        EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    FlagClear(FLAG_BADGE04_GET);
    FlagClear(FLAG_BADGE05_GET);
}

TEST("Rogue reports: the Sleepless Woods' uproar and rampage come from where the player stands")
{
    JadeQuests_OnNewGame();
    ClearReports();
    FlagClear(FLAG_JADE_CHAMPION);
    JadeQuests_Start(QUEST_ROGUE_VIGOROTH);
    JadeQuests_SetStage(QUEST_ROGUE_VIGOROTH, 1);
    StandAt(MAP_GROUP(MAP_PETALBURG_WOODS), MAP_NUM(MAP_PETALBURG_WOODS), 30, 10);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    StandAt(MAP_GROUP(MAP_PETALBURG_WOODS), MAP_NUM(MAP_PETALBURG_WOODS), 37, 10);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), JadeRogueStory_EventScript_Uproar);
    // The north-east strip's lower half: the rampage (which plays the uproar first if it hasn't played).
    StandAt(MAP_GROUP(MAP_PETALBURG_WOODS), MAP_NUM(MAP_PETALBURG_WOODS), 42, 14);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), JadeRogueStory_EventScript_Rampage);
    JadeQuests_SetStage(QUEST_ROGUE_VIGOROTH, 2);
    StandAt(MAP_GROUP(MAP_PETALBURG_WOODS), MAP_NUM(MAP_PETALBURG_WOODS), 37, 10);
    EXPECT_NE(JadeRogueReports_GetStepScript(), JadeRogueStory_EventScript_Uproar);
    StandAt(MAP_GROUP(MAP_PETALBURG_WOODS), MAP_NUM(MAP_PETALBURG_WOODS), 41, 19);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), JadeRogueStory_EventScript_Rampage);
    // Stopped: nothing more in the woods.
    JadeQuests_SetStage(QUEST_ROGUE_VIGOROTH, JADE_ROGUE_VIGOROTH_STAGE_TELL);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    JadeQuests_OnNewGame();
}

// The Thousand-Year Tree (G19-b, QUEST_DRAFTS.md §2): the champion's first report, its scenes on Route 120 and inside
// the great tree, and the Chansey at Fortree's counter.
extern const u8 JadeRogueStory_EventScript_ShiftryCall[];
extern const u8 JadeRogueStory_EventScript_Sentries[];
extern const u8 JadeRogueStory_EventScript_NuzleafAmbush[];
extern const u8 JadeRogueStory_EventScript_ShiftryApproach[];

TEST("Rogue reports: the champion's first report is the Thousand-Year Tree; while it runs one other at most")
{
    u32 i;
    const u8 *script = NULL;

    JadeQuests_OnNewGame();
    ClearReports();
    FlagSet(FLAG_JADE_CHAMPION);
    // Not inside Fortree's Pokémon Center, where Joy would vanish in front of the player.
    StandAt(MAP_GROUP(MAP_FORTREE_CITY_POKEMON_CENTER_1F), MAP_NUM(MAP_FORTREE_CITY_POKEMON_CENTER_1F), 7, 4);
    for (i = 0; i < 400; i++)
        EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    StandAt(MAP_GROUP(MAP_ROUTE119), MAP_NUM(MAP_ROUTE119), 33, 10);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL); // the count is drawn
    for (i = 1; i < JADE_ROGUE_SHIFTRY_CALL_STEPS; i++)
        EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), JadeRogueStory_EventScript_ShiftryCall);
    EXPECT(!JadeRogueReports_GetSlot(0, NULL, NULL, NULL));

    // Taken: one repeat report comes, then no more while the tree runs.
    JadeQuests_Start(QUEST_ROGUE_SHIFTRY);
    for (i = 0; i < 2 * JADE_ROGUE_STEPS_MAX + 2 && script == NULL; i++)
        script = JadeRogueReports_GetStepScript();
    EXPECT_NE(script, NULL);
    EXPECT(JadeRogueReports_GetSlot(0, NULL, NULL, NULL));
    for (i = 0; i < 2 * JADE_ROGUE_STEPS_MAX + 2; i++)
        EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    EXPECT(!JadeRogueReports_GetSlot(1, NULL, NULL, NULL));

    // Done: the second place is free again.
    JadeQuests_Complete(QUEST_ROGUE_SHIFTRY);
    script = NULL;
    for (i = 0; i < 2 * JADE_ROGUE_STEPS_MAX + 2 && script == NULL; i++)
        script = JadeRogueReports_GetStepScript();
    EXPECT_NE(script, NULL);
    EXPECT(JadeRogueReports_GetSlot(1, NULL, NULL, NULL));
    ClearReports();
    FlagClear(FLAG_JADE_CHAMPION);
    JadeQuests_OnNewGame();
}

TEST("Rogue reports: the Thousand-Year Tree's sentries, the Nuzleaf gang and the Shiftry inside it, and Fortree's Chansey")
{
    JadeQuests_OnNewGame();
    ClearReports();
    FlagSet(FLAG_JADE_CHAMPION);
    JadeQuests_Start(QUEST_ROGUE_SHIFTRY);
    StandAt(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120), 12, 74);
    EXPECT_NE(JadeRogueReports_GetStepScript(), JadeRogueStory_EventScript_Sentries);
    // The forest's edge, also at stage 0 (the Gentleman can be skipped).
    StandAt(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120), 12, 75);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), JadeRogueStory_EventScript_Sentries);
    JadeQuests_SetStage(QUEST_ROGUE_SHIFTRY, 1);
    StandAt(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120), 10, 79);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), JadeRogueStory_EventScript_Sentries);
    // Stage 2 on: the sentries are gone, and the bush at the tree's foot leads inside.
    JadeQuests_SetStage(QUEST_ROGUE_SHIFTRY, JADE_ROGUE_SHIFTRY_STAGE_FOLLOW);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    StandAt(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120), 8, 77);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    // Inside the great tree: nothing at stage 2 (the arrival is a frame script); at stage 3 two tiles from the gang
    // (y 3) the Nuzleaf attack; at stage 4 a step from the Shiftry's row the Shiftry.
    StandAt(MAP_GROUP(MAP_ROUTE120_GREAT_TREE), MAP_NUM(MAP_ROUTE120_GREAT_TREE), 5, 5);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    JadeQuests_SetStage(QUEST_ROGUE_SHIFTRY, JADE_ROGUE_SHIFTRY_STAGE_NUZLEAF);
    StandAt(MAP_GROUP(MAP_ROUTE120_GREAT_TREE), MAP_NUM(MAP_ROUTE120_GREAT_TREE), 2, 6);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    StandAt(MAP_GROUP(MAP_ROUTE120_GREAT_TREE), MAP_NUM(MAP_ROUTE120_GREAT_TREE), 2, 5);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), JadeRogueStory_EventScript_NuzleafAmbush);
    JadeQuests_SetStage(QUEST_ROGUE_SHIFTRY, JADE_ROGUE_SHIFTRY_STAGE_SHIFTRY);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    StandAt(MAP_GROUP(MAP_ROUTE120_GREAT_TREE), MAP_NUM(MAP_ROUTE120_GREAT_TREE), 7, 4);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), JadeRogueStory_EventScript_ShiftryApproach);
    // The same spots on Route 120 start nothing.
    StandAt(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120), 7, 4);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);

    // The Chansey heals at Fortree's counter, also after a white-out, until Joy is back.
    StandAt(MAP_GROUP(MAP_FORTREE_CITY_POKEMON_CENTER_1F), MAP_NUM(MAP_FORTREE_CITY_POKEMON_CENTER_1F), 7, 4);
    EXPECT(JadeRogueReports_IsChanseyNurse());
    EXPECT_EQ(JadeRogueReports_WhiteoutHealer(HEAL_LOCATION_FORTREE_CITY, LOCALID_FORTREE_NURSE), LOCALID_FORTREE_CHANSEY);
    EXPECT_EQ(JadeRogueReports_WhiteoutHealer(HEAL_LOCATION_LILYCOVE_CITY, 1), 1);
    JadeQuests_SetStage(QUEST_ROGUE_SHIFTRY, JADE_ROGUE_SHIFTRY_STAGE_BACK);
    EXPECT(!JadeRogueReports_IsChanseyNurse());
    EXPECT_EQ(JadeRogueReports_WhiteoutHealer(HEAL_LOCATION_FORTREE_CITY, LOCALID_FORTREE_NURSE), LOCALID_FORTREE_NURSE);
    StandAt(MAP_GROUP(MAP_ROUTE120_GREAT_TREE), MAP_NUM(MAP_ROUTE120_GREAT_TREE), 5, 4);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    ClearReports();
    FlagClear(FLAG_JADE_CHAMPION);
    JadeQuests_OnNewGame();
}

extern const u8 JadeOmen_EventScript_CrossingPaths[];
extern const u8 JadeOmen_EventScript_Warning[];

TEST("Rogue reports: The Bad Omen's couple, the storm only at stages 1-2, and its two scenes")
{
    JadeQuests_OnNewGame();
    ClearReports();
    FlagSet(FLAG_BADGE05_GET); // no Sleepless Woods call
    // Before the quest: the couple outside, unless the Thousand-Year Tree runs (Fortree's Joy is gone then).
    EXPECT(JadeAbsolStorm_CoupleOutside());
    JadeQuests_Start(QUEST_ROGUE_SHIFTRY);
    EXPECT(!JadeAbsolStorm_CoupleOutside());
    JadeQuests_OnNewGame();
    StandAt(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120), 5, 19);
    EXPECT(!JadeAbsolStorm_IsStormHere());
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);

    JadeQuests_Start(QUEST_ABSOL_OMEN);
    EXPECT(!JadeAbsolStorm_CoupleOutside());
    EXPECT(JadeAbsolStorm_CoupleAway());
    EXPECT(!JadeAbsolStorm_IsStormHere()); // stage 0: not followed yet
    JadeQuests_SetStage(QUEST_ABSOL_OMEN, 1);
    EXPECT(JadeAbsolStorm_IsStormHere());
    EXPECT_EQ(JadeRogueReports_GetStepScript(), JadeOmen_EventScript_CrossingPaths);
    StandAt(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120), 5, 18);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    StandAt(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120), 2, 25);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL); // the meadow waits for stage 2
    JadeQuests_SetStage(QUEST_ABSOL_OMEN, 2);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), JadeOmen_EventScript_Warning);
    StandAt(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120), 5, 19);
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    // Elsewhere no storm; at stage 3 the couple are home and the storm is over.
    StandAt(MAP_GROUP(MAP_FORTREE_CITY), MAP_NUM(MAP_FORTREE_CITY), 5, 19);
    EXPECT(!JadeAbsolStorm_IsStormHere());
    JadeQuests_SetStage(QUEST_ABSOL_OMEN, 3);
    EXPECT(!JadeAbsolStorm_CoupleAway());
    StandAt(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120), 2, 25);
    EXPECT(!JadeAbsolStorm_IsStormHere());
    EXPECT_EQ(JadeRogueReports_GetStepScript(), NULL);
    FlagClear(FLAG_BADGE05_GET);
    ClearReports();
    JadeQuests_OnNewGame();
}
