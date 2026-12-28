#include "global.h"
#include "test/test.h"
#include "test/overworld_script.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "jade_quests.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/jade_quest_npcs.h"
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

void JadeQuest_UpdateSilently(void);

// G19-j: the Mega Stone survey quests come with the Mega Ring and follow the stones wherever they end up.
TEST("Quests: a Mega Stone survey is taken with the Mega Ring; a stone held by a Pokemon counts as found (G19-j)")
{
    ResetQuests(TRUE);
    ClearBag();
    ZeroPlayerPartyMons();
    JadeQuests_Update(TRUE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MEGA_STORM_CHASER), JQS_NONE);

    AddBagItem(ITEM_MEGA_RING, 1);
    JadeQuest_UpdateSilently();
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MEGA_STORM_CHASER), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_MEGA_STORM_CHASER), 0);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MEGA_NEW_MAUVILLE), JQS_ACTIVE);

    // The second stone first, handed straight to a Pokemon: the first stage still waits.
    RUN_OVERWORLD_SCRIPT(givemon SPECIES_ABSOL, 50, item=ITEM_ABSOLITE_Z;);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_MEGA_STORM_CHASER), 0);
    // Then the first: both stages are done at once.
    AddBagItem(ITEM_ABSOLITE, 1);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_MEGA_STORM_CHASER), 2);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MEGA_STORM_CHASER), JQS_ACTIVE);
}

// The field checks the quests at every step and every 16 frames. With the Mega Stone quests open it once read the whole PC
// for every stone each time, which took many frames (user, 2026-12-28: severe lag on the megastones boot).
#define FRAMES_FOR_ALL_QUESTS (JADE_QUEST_COUNT / 4 + 3) // 4 quests a frame, and a few frames to spare

static u32 WorstQuestFrame(void) // cycles
{
    u32 i, cycles, worst = 0;

    for (i = 0; i < FRAMES_FOR_ALL_QUESTS; i++)
    {
        CycleCountStart();
        JadeQuests_FieldUpdate();
        cycles = CycleCountEnd();
        worst = max(worst, cycles);
    }
    return worst;
}

TEST("Quests: with a full PC and every Mega Stone quest open, a step's check takes a small part of a frame (G19-j)")
{
    u32 box, pos, first, step, item = ITEM_ORAN_BERRY;

    ResetQuests(TRUE);
    ClearBag();
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM, &item);
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
            gPokemonStoragePtr->boxes[box][pos] = gParties[B_TRAINER_PLAYER][0].box;
    }
    AddBagItem(ITEM_MEGA_RING, 1);
    JadeQuest_UpdateSilently();
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MEGA_STORM_CHASER), JQS_ACTIVE);

    JadeQuests_ForgetBoxes();
    JadeQuests_OnStep();
    first = WorstQuestFrame(); // reads the PC, once
    JadeQuests_OnStep();
    step = WorstQuestFrame();
    DebugPrintf("quest check: worst frame %d cycles with the PC read, %d after", first, step);
    EXPECT_LT(first, 280896); // this happens after every talk and menu
    EXPECT_LT(step, 280896 / 8);

    // A stone put on a Pokemon in the PC is found as soon as a script ends or another screen has been open.
    item = ITEM_ABSOLITE;
    SetBoxMonDataAt(13, 29, MON_DATA_HELD_ITEM, &item);
    JadeQuests_ForgetBoxes();
    JadeQuests_OnStep();
    WorstQuestFrame();
    EXPECT_EQ(JadeQuests_GetStage(QUEST_MEGA_STORM_CHASER), 1);
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
}

TEST("Pokemon: the fast reader of a boxed Pokemon's species and item agrees with GetBoxMonData (G19-j)")
{
    u32 personality, species, item, egg = TRUE, held = ITEM_ABSOLITE;
    struct Pokemon mon;

    for (personality = 0x12345678; personality < 0x12345678 + 24; personality++) // every order of the encrypted parts
    {
        CreateMon(&mon, SPECIES_ABSOL, 50, personality, OTID_STRUCT_PLAYER_ID);
        SetMonData(&mon, MON_DATA_HELD_ITEM, &held);
        if (personality % 5 == 0)
            SetMonData(&mon, MON_DATA_IS_EGG, &egg);
        GetBoxMonSpeciesAndItem(&mon.box, &species, &item);
        EXPECT_EQ(species, GetBoxMonData(&mon.box, MON_DATA_SPECIES_OR_EGG));
        EXPECT_EQ(item, GetBoxMonData(&mon.box, MON_DATA_HELD_ITEM));
        EXPECT_EQ(item, ITEM_ABSOLITE);
    }
}

// G19-j: a Mega Stone giver explains once, then hands over a stone for each Pokemon of his in the party; his quest
// follows his met flag and then the stones.
u16 JadeMega_GiverState(void);
u16 JadeMega_NextGift(void);

TEST("Quests: a Mega Stone giver explains first, then gives every stone for the party's Pokemon (G19-j)")
{
    ResetQuests(TRUE);
    ClearBag();
    ZeroPlayerPartyMons();
    FlagClear(FLAG_JADE_MEGA_MET_MR_STONE);
    gSpecialVar_0x8009 = JADE_MEGA_GIVER_MR_STONE;
    EXPECT_EQ(JadeMega_GiverState(), JADE_MEGA_NO_RING);

    AddBagItem(ITEM_MEGA_RING, 1);
    JadeQuest_UpdateSilently();
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_MEGA_MR_STONE), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_MEGA_MR_STONE), 0);
    EXPECT_EQ(JadeMega_GiverState(), JADE_MEGA_FIRST);

    // Explained, with nothing to show him: he waits, and the quest asks for the Pokemon.
    FlagSet(FLAG_JADE_MEGA_MET_MR_STONE);
    EXPECT_EQ(JadeMega_GiverState(), JADE_MEGA_WAITING);
    EXPECT_EQ(JadeMega_NextGift(), ITEM_NONE);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_MEGA_MR_STONE), 1);

    // A Latias gets both Lati stones, one after the other.
    RUN_OVERWORLD_SCRIPT(givemon SPECIES_LATIAS, 50;);
    EXPECT_EQ(JadeMega_GiverState(), JADE_MEGA_GIFT);
    EXPECT_EQ(JadeMega_NextGift(), ITEM_LATIASITE);
    EXPECT_EQ(gSpecialVar_0x800B, ITEM_LATIASITE);
    AddBagItem(ITEM_LATIASITE, 1);
    EXPECT_EQ(JadeMega_NextGift(), ITEM_LATIOSITE);
    AddBagItem(ITEM_LATIOSITE, 1);
    EXPECT_EQ(JadeMega_NextGift(), ITEM_NONE);
    EXPECT_EQ(JadeMega_GiverState(), JADE_MEGA_WAITING);

    // Mewtwo's two stones; one is already held by a Pokemon, so only the other is given.
    RUN_OVERWORLD_SCRIPT(givemon SPECIES_MEWTWO, 70, item=ITEM_MEWTWONITE_X;);
    EXPECT_EQ(JadeMega_NextGift(), ITEM_MEWTWONITE_Y);
    AddBagItem(ITEM_MEWTWONITE_Y, 1);
    EXPECT_EQ(JadeMega_GiverState(), JADE_MEGA_ALL_GIVEN);
    JadeQuests_Update(FALSE);
    EXPECT_NE(JadeQuests_GetStatus(QUEST_MEGA_MR_STONE), JQS_ACTIVE);

    // The other givers keep their own stones.
    gSpecialVar_0x8009 = JADE_MEGA_GIVER_COZMO;
    EXPECT_EQ(JadeMega_GiverState(), JADE_MEGA_FIRST);
}
