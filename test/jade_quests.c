#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "jade_quests.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/jade_quests.h"
#include "constants/maps.h"
#include "constants/vars.h"

// Project Jade (G19-a, flow 85): the quest engine (src/jade_quests.c): quests taken when unlocked or from their
// giver's talk, stages finished by flags, quests done on the spot never logged, the silent catch-up of old saves.

static void ResetQuests(bool32 caughtUp)
{
    JadeQuests_OnNewGame();
    if (caughtUp)
        gSaveBlock1Ptr->jadeQuests.version = JADE_QUEST_SAVE_VERSION;
    FlagClear(FLAG_ADVENTURE_STARTED);
    FlagClear(FLAG_RESCUED_BIRCH);
    FlagClear(FLAG_SYS_POKEMON_GET);
    FlagClear(FLAG_DEFEATED_RIVAL_ROUTE103);
    FlagClear(FLAG_SYS_POKEDEX_GET);
    FlagClear(FLAG_RECEIVED_TM_GIGA_DRAIN);
    FlagClear(FLAG_BADGE05_GET);
    FlagClear(FLAG_SYS_POKENAV_GET);
    VarSet(VAR_LITTLEROOT_TOWN_STATE, 0);
}

static void SetLocation(u16 map)
{
    gSaveBlock1Ptr->location.mapGroup = map >> 8;
    gSaveBlock1Ptr->location.mapNum = map & 0xFF;
}

// A talk with an object ends.
static void Talk(u16 map, u8 localId)
{
    SetLocation(map);
    JadeQuests_OnTalk(localId);
    JadeQuests_OnScriptEnd();
    JadeQuests_Update(FALSE);
}

TEST("Quests: every quest has a title and stages, and NPC givers have a map (G19-a)")
{
    u32 quest;

    for (quest = 0; quest < JADE_QUEST_COUNT; quest++)
    {
        const struct JadeQuestInfo *info = JadeQuests_GetInfo(quest);

        EXPECT(info->title != NULL && info->title[0] != EOS);
        EXPECT_GT(info->numStages, 0);
        EXPECT_LE(info->numStages, 31);
        if (info->giver == JADE_GIVER_NPC)
        {
            EXPECT_NE(info->giverMap, 0);
            EXPECT_NE(info->giverLocalId, 0);
        }
    }
    EXPECT_LE(JADE_QUEST_COUNT, JADE_QUEST_CAPACITY);
}

TEST("Quests: the first main quest is taken at the start and its stages follow the story flags (G19-g)")
{
    ResetQuests(TRUE);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MAIN_01_NEW_HOME), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_MAIN_01_NEW_HOME), 0);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MAIN_02_RIVAL), JQS_NONE);
    EXPECT_EQ(JadeQuests_GetTracked(), QUEST_MAIN_01_NEW_HOME);

    FlagSet(FLAG_ADVENTURE_STARTED);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_MAIN_01_NEW_HOME), 1);

    // Two stages done at once: both are passed, the quest completes and the next main quest starts.
    FlagSet(FLAG_RESCUED_BIRCH);
    FlagSet(FLAG_SYS_POKEMON_GET);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MAIN_01_NEW_HOME), JQS_DONE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MAIN_02_RIVAL), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetTracked(), QUEST_MAIN_02_RIVAL);
    EXPECT(JadeQuests_IsInLog(QUEST_MAIN_01_NEW_HOME));
}

TEST("Quests: a save from before the log catches up silently from its flags (G19-a)")
{
    ResetQuests(FALSE);
    FlagSet(FLAG_ADVENTURE_STARTED);
    FlagSet(FLAG_RESCUED_BIRCH);
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_DEFEATED_RIVAL_ROUTE103);
    FlagSet(FLAG_SYS_POKEDEX_GET);
    VarSet(VAR_LITTLEROOT_TOWN_STATE, 4);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(gSaveBlock1Ptr->jadeQuests.version, JADE_QUEST_SAVE_VERSION);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MAIN_01_NEW_HOME), JQS_DONE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MAIN_02_RIVAL), JQS_DONE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MAIN_03_DAD), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_SIDE_HOENN_DEX), JQS_ACTIVE);
}

TEST("Quests: an NPC's quest is taken when the talk ends with the task open, never if done in that talk (G19-g)")
{
    const struct JadeQuestInfo *info = JadeQuests_GetInfo(QUEST_SIDE_GIGA_DRAIN);

    ResetQuests(TRUE);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_SIDE_GIGA_DRAIN), JQS_NONE); // nobody asked yet

    Talk(info->giverMap, info->giverLocalId + 1); // someone else on her map
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_SIDE_GIGA_DRAIN), JQS_NONE);

    Talk(info->giverMap, info->giverLocalId); // she asks, and the party has no Grass type
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_SIDE_GIGA_DRAIN), JQS_ACTIVE);
    EXPECT(JadeQuests_IsUnseen(QUEST_SIDE_GIGA_DRAIN));

    FlagSet(FLAG_RECEIVED_TM_GIGA_DRAIN);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_SIDE_GIGA_DRAIN), JQS_DONE);

    // Done in the same talk that would have given it: never in the log.
    ResetQuests(TRUE);
    FlagSet(FLAG_RECEIVED_TM_GIGA_DRAIN);
    Talk(info->giverMap, info->giverLocalId);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_SIDE_GIGA_DRAIN), JQS_DONE_UNLOGGED);
    EXPECT(!JadeQuests_IsInLog(QUEST_SIDE_GIGA_DRAIN));
}

TEST("Quests: a giver's talk gives nothing before the quest unlocks (G19-g)")
{
    const struct JadeQuestInfo *info = JadeQuests_GetInfo(QUEST_SIDE_NEW_MAUVILLE);

    ResetQuests(TRUE);
    Talk(info->giverMap, info->giverLocalId);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_SIDE_NEW_MAUVILLE), JQS_NONE);
    FlagSet(FLAG_BADGE05_GET);
    Talk(info->giverMap, info->giverLocalId);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_SIDE_NEW_MAUVILLE), JQS_ACTIVE);
}

TEST("Quests: script commands start, advance and complete a quest; one finished unstarted is never logged (G19-a)")
{
    ResetQuests(TRUE);
    EXPECT(JadeQuests_Start(QUEST_A_HOT_DELIVERY));
    EXPECT(!JadeQuests_Start(QUEST_A_HOT_DELIVERY)); // already taken
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_A_HOT_DELIVERY), JQS_ACTIVE);
    JadeQuests_Advance(QUEST_A_HOT_DELIVERY);
    if (JadeQuests_GetInfo(QUEST_A_HOT_DELIVERY)->numStages > 1)
    {
        EXPECT_EQ(JadeQuests_GetStage(QUEST_A_HOT_DELIVERY), 1);
        JadeQuests_Complete(QUEST_A_HOT_DELIVERY);
    }
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_A_HOT_DELIVERY), JQS_DONE);
    EXPECT(JadeQuests_IsInLog(QUEST_A_HOT_DELIVERY));

    JadeQuests_Complete(QUEST_THERE_S_ALWAYS_BIGGER_MAGIKARP);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_THERE_S_ALWAYS_BIGGER_MAGIKARP), JQS_DONE_UNLOGGED);
    EXPECT(!JadeQuests_IsInLog(QUEST_THERE_S_ALWAYS_BIGGER_MAGIKARP));
}

TEST("Quests: the tracked quest is the current objective until it is done (G19-a)")
{
    ResetQuests(TRUE);
    JadeQuests_Update(FALSE);
    JadeQuests_Start(QUEST_A_HOT_DELIVERY);
    EXPECT_EQ(JadeQuests_GetTracked(), QUEST_MAIN_01_NEW_HOME);
    JadeQuests_SetTracked(QUEST_A_HOT_DELIVERY);
    EXPECT_EQ(JadeQuests_GetTracked(), QUEST_A_HOT_DELIVERY);
    EXPECT(JadeQuests_GetObjective(QUEST_A_HOT_DELIVERY) != NULL);
    JadeQuests_Complete(QUEST_A_HOT_DELIVERY);
    EXPECT_EQ(JadeQuests_GetTracked(), QUEST_MAIN_01_NEW_HOME);
}
