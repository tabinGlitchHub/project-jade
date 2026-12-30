#include "global.h"
#include "test/test.h"
#include "test/overworld_script.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "jade_quests.h"
#include "jade_rainbow_wing.h"
#include "jade_soar.h"
#include "constants/battle.h"
#include "jade_givers.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/jade_quest_npcs.h"
#include "constants/jade_quests.h"
#include "constants/jade_rogue.h"
#include "constants/jade_theta.h"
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

TEST("Quests: Zorua's meetings 2-8 are logged from its story var; the optional meeting 4 only when played (G19-g)")
{
    ResetQuests(TRUE);
    FlagClear(FLAG_JADE_METEOR_STAR_PIECE);
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_SPOON);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_ZORUA_2), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_ZORUA_3), JQS_NONE);
    // Meeting 4 skipped: the net, then straight to the Weather Institute.
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NET);
    JadeQuests_Update(FALSE);
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_SHELLY);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_ZORUA_2), JQS_DONE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_ZORUA_3), JQS_DONE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_ZORUA_4), JQS_NONE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_ZORUA_5), JQS_DONE);
    // Meeting 4 played: logged as soon as it ends.
    ResetQuests(TRUE);
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STAR);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_ZORUA_4), JQS_DONE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_ZORUA_5), JQS_NONE);
    // Meeting 8 with a full PC: Zorua waits by the Pokémon Center.
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_WAITING);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_ZORUA_8), JQS_ACTIVE);
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_JOINED);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_ZORUA_8), JQS_DONE);
    VarSet(VAR_JADE_ROGUE_ZORUA, 0);
}

TEST("Quests: the Theta chapter's four quests follow VAR_JADE_THETA (G19-g, G10-k)")
{
    ResetQuests(TRUE);
    VarSet(VAR_JADE_THETA, JADE_THETA_NONE);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JADE_THETA_1), JQS_NONE);
    VarSet(VAR_JADE_THETA, JADE_THETA_CALLED);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JADE_THETA_1), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_JADE_THETA_1), 0);
    VarSet(VAR_JADE_THETA, JADE_THETA_DEN_CLEAR);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_JADE_THETA_1), 1);
    VarSet(VAR_JADE_THETA, JADE_THETA_URGENT);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JADE_THETA_1), JQS_DONE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JADE_THETA_2), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_JADE_THETA_2), 2);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JADE_THETA_3), JQS_NONE);
    VarSet(VAR_JADE_THETA, JADE_THETA_DONE);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JADE_THETA_3), JQS_DONE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JADE_THETA_4), JQS_NONE);
    VarSet(VAR_JADE_THETA, JADE_THETA_ROAR);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JADE_THETA_4), JQS_ACTIVE);
    VarSet(VAR_JADE_THETA, JADE_THETA_RAYQUAZA_DONE);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JADE_THETA_4), JQS_DONE);
    VarSet(VAR_JADE_THETA, 0);
}

TEST("Quests: the quest givers' five quests wait for their givers' scripts; stages move only by script (G25-d, G25-e)")
{
    static const u16 quests[] = {QUEST_STILL_HIDING, QUEST_POND_SKETCHBOOK, QUEST_OPEN_BALL, QUEST_BOTTLE_LETTERS, QUEST_WRONG_WAVE};
    u32 i;

    ResetQuests(TRUE);
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_BADGE01_GET);
    FlagSet(FLAG_JADE_BOTTLE_1);
    FlagSet(FLAG_JADE_BOTTLE_2);
    FlagSet(FLAG_JADE_BOTTLE_3);
    JadeQuests_Update(FALSE);
    for (i = 0; i < ARRAY_COUNT(quests); i++)
        EXPECT_EQ(JadeQuests_GetStatus(quests[i]), JQS_NONE);

    JadeQuests_Start(QUEST_BOTTLE_LETTERS);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_BOTTLE_LETTERS), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_BOTTLE_LETTERS), 0); // the bottles' flags alone don't move it: the third bottle's script does
    JadeQuests_SetStage(QUEST_BOTTLE_LETTERS, 3);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_BOTTLE_LETTERS), 3);
    JadeQuests_Complete(QUEST_BOTTLE_LETTERS);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_BOTTLE_LETTERS), JQS_DONE);
    FlagClear(FLAG_JADE_BOTTLE_1);
    FlagClear(FLAG_JADE_BOTTLE_2);
    FlagClear(FLAG_JADE_BOTTLE_3);
    FlagClear(FLAG_BADGE01_GET);
}

TEST("Quests: the pond sketchbook's page takes any Pokemon of its family, never an Egg (G25-d)")
{
    ResetQuests(TRUE);
    ZeroPlayerPartyMons();
    JadeQuests_Start(QUEST_POND_SKETCHBOOK);

    // Page 1, a LOTAD: a LUDICOLO will do.
    JadeGivers_SketchCheck();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    EXPECT_EQ(gStringVar2[0], CHAR_1);
    RUN_OVERWORLD_SCRIPT(givemon SPECIES_LUDICOLO, 40;);
    JadeGivers_SketchCheck();
    EXPECT_EQ(gSpecialVar_Result, TRUE);

    // Page 2, a MARILL: its baby AZURILL counts too.
    JadeQuests_SetStage(QUEST_POND_SKETCHBOOK, 1);
    JadeGivers_SketchCheck();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    RUN_OVERWORLD_SCRIPT(givemon SPECIES_AZURILL, 5;);
    JadeGivers_SketchCheck();
    EXPECT_EQ(gSpecialVar_Result, TRUE);

    // Page 3, a SURSKIT: an Egg can't sit for a drawing.
    JadeQuests_SetStage(QUEST_POND_SKETCHBOOK, 2);
    RUN_OVERWORLD_SCRIPT(giveegg SPECIES_SURSKIT;);
    JadeGivers_SketchCheck();
    EXPECT_EQ(gSpecialVar_Result, FALSE);

    // Page 12 is the last; the number has two digits.
    JadeQuests_SetStage(QUEST_POND_SKETCHBOOK, 11);
    JadeGivers_SketchCheck();
    EXPECT_EQ(gStringVar2[0], CHAR_1);
    EXPECT_EQ(gStringVar2[1], CHAR_2);
}

static void SetDexCaught(u32 species, bool32 caught)
{
    u32 n = SpeciesToNationalPokedexNum(species) - 1;

    if (caught)
        gSaveBlock1Ptr->dexCaught[n / 8] |= 1 << (n % 8);
    else
        gSaveBlock1Ptr->dexCaught[n / 8] &= ~(1 << (n % 8));
}

TEST("Quests: Atlas' Lair starts with the third Regi caught and follows the lair's flags (G19-k)")
{
    ResetQuests(TRUE);
    FlagClear(FLAG_JADE_ATLAS_CAVE_OPEN);
    FlagClear(FLAG_JADE_ATLAS_WALL_OPEN);
    FlagClear(FLAG_JADE_DEFEATED_REGIGIGAS);
    SetDexCaught(SPECIES_REGIROCK, TRUE);
    SetDexCaught(SPECIES_REGICE, TRUE);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_REGIGIGAS), JQS_NONE);

    SetDexCaught(SPECIES_REGISTEEL, TRUE);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_REGIGIGAS), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_REGIGIGAS), 0);

    FlagSet(FLAG_JADE_ATLAS_CAVE_OPEN); // the rock gave way
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_REGIGIGAS), 1);

    FlagSet(FLAG_JADE_ATLAS_WALL_OPEN); // the wall opened at the first reading: the reading stage passes with it
    JadeQuests_SetStage(QUEST_REGIGIGAS, 2);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_REGIGIGAS), 3);

    FlagSet(FLAG_JADE_DEFEATED_REGIGIGAS);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_REGIGIGAS), JQS_DONE);

    SetDexCaught(SPECIES_REGIROCK, FALSE);
    SetDexCaught(SPECIES_REGICE, FALSE);
    SetDexCaught(SPECIES_REGISTEEL, FALSE);
    FlagClear(FLAG_JADE_ATLAS_CAVE_OPEN);
    FlagClear(FLAG_JADE_ATLAS_WALL_OPEN);
    FlagClear(FLAG_JADE_DEFEATED_REGIGIGAS);
}

TEST("Quests: The Forgotten Regis starts at the small braille and ends with the storm cave's hunt (G19-k)")
{
    ResetQuests(TRUE);
    FlagClear(FLAG_JADE_HEARD_FORGOTTEN_REGIS);
    FlagClear(FLAG_JADE_STORM_CAVE_FOUND);
    FlagClear(FLAG_JADE_NUZLOCKE);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_REGI_FORGOTTEN), JQS_NONE);

    FlagSet(FLAG_JADE_HEARD_FORGOTTEN_REGIS);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_REGI_FORGOTTEN), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_REGI_FORGOTTEN), 0);

    FlagSet(FLAG_JADE_STORM_CAVE_FOUND); // the lightning showed the way
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_REGI_FORGOTTEN), 1);

    // One caught is not enough; a defeated one comes back, so outside a Nuzlocke run only a catch counts.
    SetDexCaught(SPECIES_REGIELEKI, TRUE);
    FlagSet(FLAG_JADE_DEFEATED_REGIDRAGO);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_REGI_FORGOTTEN), JQS_ACTIVE);

    SetDexCaught(SPECIES_REGIDRAGO, TRUE);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_REGI_FORGOTTEN), JQS_DONE);

    SetDexCaught(SPECIES_REGIELEKI, FALSE);
    SetDexCaught(SPECIES_REGIDRAGO, FALSE);
    FlagClear(FLAG_JADE_DEFEATED_REGIDRAGO);
    FlagClear(FLAG_JADE_HEARD_FORGOTTEN_REGIS);
    FlagClear(FLAG_JADE_STORM_CAVE_FOUND);
}

TEST("Quests: Wings of the Seasons shows from the first Hall of Fame and ends with the three soaring birds, never a Galarian one (G19-k)")
{
    ResetQuests(TRUE);
    FlagClear(FLAG_SYS_GAME_CLEAR);
    FlagClear(FLAG_JADE_NUZLOCKE);
    FlagClear(FLAG_JADE_DEFEATED_ARTICUNO);
    FlagClear(FLAG_JADE_DEFEATED_ZAPDOS);
    FlagClear(FLAG_JADE_DEFEATED_MOLTRES);
    VarSet(VAR_JADE_BIRD_RETURN, 0);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_LEGEND_BIRDS), JQS_NONE);

    FlagSet(FLAG_SYS_GAME_CLEAR);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_LEGEND_BIRDS), JQS_ACTIVE);

    // A Galarian Articuno marks Articuno caught in the Pokedex: that's not the bird of the skies.
    SetDexCaught(SPECIES_ARTICUNO, TRUE);
    FlagSet(FLAG_JADE_DEFEATED_ZAPDOS);
    FlagSet(FLAG_JADE_DEFEATED_MOLTRES);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_LEGEND_BIRDS), JQS_ACTIVE);

    FlagSet(FLAG_JADE_DEFEATED_ARTICUNO);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_LEGEND_BIRDS), JQS_DONE);

    SetDexCaught(SPECIES_ARTICUNO, FALSE);
    FlagClear(FLAG_SYS_GAME_CLEAR);
    FlagClear(FLAG_JADE_DEFEATED_ARTICUNO);
    FlagClear(FLAG_JADE_DEFEATED_ZAPDOS);
    FlagClear(FLAG_JADE_DEFEATED_MOLTRES);
}

TEST("Quests: The Guardian of the Seas starts with the note in the sky and follows Lugia's flags (G19-k)")
{
    ResetQuests(TRUE);
    FlagClear(FLAG_JADE_LUGIA_STIRRED);
    FlagClear(FLAG_JADE_LUGIA_SHADOW_SEEN);
    FlagClear(FLAG_JADE_DEFEATED_LUGIA);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_LUGIA), JQS_NONE);

    FlagSet(FLAG_JADE_LUGIA_STIRRED);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_LUGIA), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_LUGIA), 0);

    FlagSet(FLAG_JADE_LUGIA_SHADOW_SEEN);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_LUGIA), 1);

    FlagSet(FLAG_JADE_DEFEATED_LUGIA);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_LUGIA), JQS_DONE);

    // Defeated outside a Nuzlocke run, Lugia is back in the trench 500 steps later: the quest stays done.
    FlagClear(FLAG_JADE_DEFEATED_LUGIA);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_LUGIA), JQS_DONE);

    FlagClear(FLAG_JADE_LUGIA_STIRRED);
    FlagClear(FLAG_JADE_LUGIA_SHADOW_SEEN);
    FlagClear(FLAG_JADE_DEFEATED_LUGIA);
}

TEST("Quests: The Rainbow Wing waits for the three beasts and the Pokefan's talk, then follows its scenes (G19-t)")
{
    ResetQuests(TRUE);
    SetDexCaught(SPECIES_ENTEI, TRUE);
    SetDexCaught(SPECIES_RAIKOU, TRUE);
    EXPECT(!JadeRainbowWing_HasCaughtBeasts());
    SetDexCaught(SPECIES_SUICUNE, TRUE);
    EXPECT(JadeRainbowWing_HasCaughtBeasts());

    // His talk takes it (a script-only giver): the beasts alone don't.
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_HO_OH), JQS_NONE);
    JadeQuests_Start(QUEST_HO_OH);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_HO_OH), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_HO_OH), 0);

    // Each stage waits for its scene.
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_HO_OH), 0);
    JadeQuests_SetStage(QUEST_HO_OH, 1);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_HO_OH), 1);
    JadeQuests_SetStage(QUEST_HO_OH, 2);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStage(QUEST_HO_OH), 2);
    JadeQuests_Complete(QUEST_HO_OH);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_HO_OH), JQS_DONE);

    SetDexCaught(SPECIES_ENTEI, FALSE);
    SetDexCaught(SPECIES_RAIKOU, FALSE);
    SetDexCaught(SPECIES_SUICUNE, FALSE);
}

TEST("Quests: Voice of the Forest and The Wishing Star end when their static is caught or beaten (G19-t)")
{
    // After the Hall of Fame the statics not caught are shown (HIDE clear); catching or beating one sets HIDE again.
    ResetQuests(TRUE);
    FlagSet(FLAG_SYS_GAME_CLEAR);
    FlagClear(FLAG_JADE_STATIC_19_HIDE); // Celebi (the quest's condition names it: jade/tools/quest_apply.py STATIC_DONE)
    FlagClear(FLAG_JADE_STATIC_5_HIDE);  // Jirachi

    // Script-only givers: the Hall of Fame alone doesn't start them.
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_CELEBI), JQS_NONE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JIRACHI), JQS_NONE);
    JadeQuests_Start(QUEST_CELEBI);
    JadeQuests_Start(QUEST_JIRACHI);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_CELEBI), JQS_ACTIVE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JIRACHI), JQS_ACTIVE);

    FlagSet(FLAG_JADE_STATIC_19_HIDE); // Celebi beaten
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_CELEBI), JQS_DONE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JIRACHI), JQS_ACTIVE);
    FlagSet(FLAG_JADE_STATIC_5_HIDE);  // Jirachi caught
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_JIRACHI), JQS_DONE);
    FlagClear(FLAG_SYS_GAME_CLEAR);
}

TEST("Quests: After the Rain starts with the Rainbow Wing and ends when the soaring Ho-Oh is done for good (G13-m)")
{
    ResetQuests(TRUE);
    FlagClear(FLAG_JADE_NUZLOCKE);
    FlagClear(FLAG_JADE_DEFEATED_HO_OH);
    VarSet(VAR_JADE_BIRD_RETURN, 0);
    if (CheckBagHasItem(ITEM_RAINBOW_WING, 1))
        RemoveBagItem(ITEM_RAINBOW_WING, 1);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_HO_OH_SKY), JQS_NONE);

    AddBagItem(ITEM_RAINBOW_WING, 1);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_HO_OH_SKY), JQS_ACTIVE);

    // defeated outside a Nuzlocke run: it waits to come back, so the quest goes on
    JadeSoar_OnBirdBattleEnd(JADE_SOAR_BIRD_HO_OH, B_OUTCOME_WON);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_HO_OH_SKY), JQS_ACTIVE);

    VarSet(VAR_JADE_BIRD_RETURN, 0);
    JadeSoar_OnBirdBattleEnd(JADE_SOAR_BIRD_HO_OH, B_OUTCOME_CAUGHT);
    JadeQuests_Update(FALSE);
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_HO_OH_SKY), JQS_DONE);

    RemoveBagItem(ITEM_RAINBOW_WING, 1);
    FlagClear(FLAG_JADE_DEFEATED_HO_OH);
}
