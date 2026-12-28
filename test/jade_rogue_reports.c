#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "jade_quests.h"
#include "jade_rogue_reports.h"
#include "overworld.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/difficulty.h"
#include "constants/items.h"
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
