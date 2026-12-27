#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "difficulty.h"
#include "event_data.h"
#include "item.h"
#include "item_use.h"
#include "jade_nuzlocke.h"
#include "jade_run_settings.h"
#include "load_save.h"
#include "main.h"
#include "money.h"
#include "new_game.h"
#include "party_menu.h"
#include "pokedex.h"
#include "pokemon.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "text.h"
#include "constants/map_groups.h"
#include "constants/region_map_sections.h"

// Project Jade, goal 5b: the Nuzlocke rules outside the battle scripts (jade/docs/design/NUZLOCKE.md §2).
// The battle hooks are called directly here, the way battle_main.c calls them at the start and end of a
// battle. The in-battle messages are tested in test/battle/jade_nuzlocke.c.

static struct Pokemon *PartyMon(u32 slot)
{
    return &gParties[B_TRAINER_PLAYER][slot];
}

// The party lives in RAM, not in a save block, so it isn't cleared between tests: each test that uses it
// starts with an empty one.
static void ClearParty(void)
{
    ZeroPlayerPartyMons();
    CalculatePlayerPartyCount();
}

static void GivePartyMon(u32 slot, u32 species, u32 personality, u32 item)
{
    CreateMon(PartyMon(slot), species, 20, personality, OTID_STRUCT_RANDOM_NO_SHINY);
    CalculateMonStats(PartyMon(slot)); // CreateMon leaves HP at 0
    SetMonData(PartyMon(slot), MON_DATA_HELD_ITEM, &item);
    CalculatePlayerPartyCount();
}

static void SetPartyHp(u32 slot, u32 hp)
{
    SetMonData(PartyMon(slot), MON_DATA_HP, &hp);
}

static void SetWildMon(u32 species, bool32 shiny)
{
    CreateMon(&gParties[B_TRAINER_OPPONENT_A][0], species, 5, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    SetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_IS_SHINY, &shiny);
}

static void SetCaught(u32 species)
{
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT);
}

TEST("Nuzlocke: a faint kills only in wild and trainer battles, never where losing doesn't white out")
{
    EXPECT(!JadeNuzlocke_BattleCanKill()); // Nuzlocke off
    FlagSet(FLAG_JADE_NUZLOCKE);
    gBattleTypeFlags = 0;
    EXPECT(JadeNuzlocke_BattleCanKill());
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    EXPECT(JadeNuzlocke_BattleCanKill());
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE | BATTLE_TYPE_INGAME_PARTNER | BATTLE_TYPE_MULTI;
    EXPECT(JadeNuzlocke_BattleCanKill()); // Steven's multi battle whites out on a loss

    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_BATTLE_TOWER;
    EXPECT(!JadeNuzlocke_BattleCanKill());
    gBattleTypeFlags = BATTLE_TYPE_PYRAMID;
    EXPECT(!JadeNuzlocke_BattleCanKill());
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_TRAINER_HILL;
    EXPECT(!JadeNuzlocke_BattleCanKill());
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_SECRET_BASE;
    EXPECT(!JadeNuzlocke_BattleCanKill());
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK;
    EXPECT(!JadeNuzlocke_BattleCanKill());
    gBattleTypeFlags = BATTLE_TYPE_FIRST_BATTLE;
    EXPECT(!JadeNuzlocke_BattleCanKill());
    gBattleTypeFlags = BATTLE_TYPE_CATCH_TUTORIAL;
    EXPECT(!JadeNuzlocke_BattleCanKill());
    gBattleTypeFlags = BATTLE_TYPE_SAFARI; // the Safari Zone and the Littleroot park: no Pokémon of the player's fights
    EXPECT(!JadeNuzlocke_BattleCanKill());
    gBattleTypeFlags = 0;
}

TEST("Nuzlocke: the dead are released after a won battle; the held item goes to the bag, or is lost on Radical")
{
    bool32 radical = FALSE;

    ClearParty();
    PARAMETRIZE { radical = FALSE; }
    PARAMETRIZE { radical = TRUE; }

    FlagSet(FLAG_JADE_NUZLOCKE);
    SetCurrentDifficultyLevel(radical ? DIFFICULTY_RADICAL : DIFFICULTY_NORMAL);
    ClearBag(); // save data is cleared once per test, not per PARAMETRIZE run
    GivePartyMon(0, SPECIES_WOBBUFFET, 1, ITEM_NONE);
    GivePartyMon(1, SPECIES_ZIGZAGOON, 2, ITEM_LEFTOVERS);
    GivePartyMon(2, SPECIES_WURMPLE, 3, ITEM_NONE);
    SetPartyHp(2, 0); // fainted before the battle (say, in the Frontier): not dead
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;

    JadeNuzlocke_OnBattleStart();
    SetPartyHp(1, 0); // faints in this battle
    gBattleOutcome = B_OUTCOME_WON;
    JadeNuzlocke_OnBattleEnd();

    EXPECT_EQ(GetMonData(PartyMon(0), MON_DATA_SPECIES), SPECIES_WOBBUFFET);
    EXPECT_EQ(GetMonData(PartyMon(1), MON_DATA_SPECIES), SPECIES_WURMPLE); // the party closed the gap
    EXPECT_EQ(GetMonData(PartyMon(2), MON_DATA_SPECIES), SPECIES_NONE);
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], 2);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_LEFTOVERS), radical ? 0 : 1);
    EXPECT_EQ(gBattleOutcome, B_OUTCOME_WON);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    gBattleTypeFlags = 0;
}

TEST("Nuzlocke: nobody is released without Nuzlocke, after a loss, or in a battle that can't kill")
{
    u32 mode = 0;

    ClearParty();
    PARAMETRIZE { mode = 0; } // Nuzlocke off
    PARAMETRIZE { mode = 1; } // lost: the whiteout ends the run
    PARAMETRIZE { mode = 2; } // Battle Tower

    if (mode != 0)
        FlagSet(FLAG_JADE_NUZLOCKE);
    GivePartyMon(0, SPECIES_WOBBUFFET, 1, ITEM_NONE);
    GivePartyMon(1, SPECIES_ZIGZAGOON, 2, ITEM_NONE);
    gBattleTypeFlags = (mode == 2) ? (BATTLE_TYPE_TRAINER | BATTLE_TYPE_BATTLE_TOWER) : BATTLE_TYPE_TRAINER;

    JadeNuzlocke_OnBattleStart();
    SetPartyHp(0, 0);
    gBattleOutcome = (mode == 1) ? B_OUTCOME_LOST : B_OUTCOME_WON;
    JadeNuzlocke_OnBattleEnd();

    EXPECT_EQ(GetMonData(PartyMon(0), MON_DATA_SPECIES), SPECIES_WOBBUFFET);
    EXPECT_EQ(GetMonData(PartyMon(1), MON_DATA_SPECIES), SPECIES_ZIGZAGOON);
    gBattleTypeFlags = 0;
}

TEST("Nuzlocke: a win that leaves nobody alive counts as a loss")
{
    ClearParty();
    FlagSet(FLAG_JADE_NUZLOCKE);
    GivePartyMon(0, SPECIES_WOBBUFFET, 1, ITEM_NONE);
    gBattleTypeFlags = 0;

    JadeNuzlocke_OnBattleStart();
    SetPartyHp(0, 0); // e.g. fainted from recoil after the last foe
    gBattleOutcome = B_OUTCOME_WON;
    JadeNuzlocke_OnBattleEnd();

    EXPECT_EQ(GetMonData(PartyMon(0), MON_DATA_SPECIES), SPECIES_NONE);
    EXPECT_EQ(gBattleOutcome, B_OUTCOME_LOST);
}

TEST("Nuzlocke: a partner battle's restored party doesn't bring the dead back, nor their item twice")
{
    ClearParty();
    FlagSet(FLAG_JADE_NUZLOCKE);
    GivePartyMon(0, SPECIES_WOBBUFFET, 1, ITEM_LEFTOVERS);
    GivePartyMon(1, SPECIES_ZIGZAGOON, 2, ITEM_NONE);
    SavePlayerParty(); // the script saves the party before the multi battle
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE | BATTLE_TYPE_INGAME_PARTNER | BATTLE_TYPE_MULTI;

    JadeNuzlocke_OnBattleStart();
    SetPartyHp(0, 0);
    gBattleOutcome = B_OUTCOME_WON;
    JadeNuzlocke_OnBattleEnd();
    LoadPlayerParty(); // ...and restores it after

    EXPECT_EQ(GetMonData(PartyMon(0), MON_DATA_SPECIES), SPECIES_ZIGZAGOON);
    EXPECT_EQ(GetMonData(PartyMon(1), MON_DATA_SPECIES), SPECIES_NONE);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_LEFTOVERS), 1);
    gBattleTypeFlags = 0;
}

TEST("Nuzlocke: a Pokémon that died in this battle can't be revived; one fainted before it can")
{
    ClearParty();
    FlagSet(FLAG_JADE_NUZLOCKE);
    GivePartyMon(0, SPECIES_WOBBUFFET, 1, ITEM_NONE);
    GivePartyMon(1, SPECIES_ZIGZAGOON, 2, ITEM_NONE);
    GivePartyMon(2, SPECIES_WURMPLE, 3, ITEM_NONE);
    SetPartyHp(2, 0);
    gBattleTypeFlags = 0;
    JadeNuzlocke_OnBattleStart();
    SetPartyHp(1, 0);
    gMain.inBattle = TRUE;
    gPartyMenu.slotId = 2; // a party slot off the field, so no battler checks

    EXPECT(JadeNuzlocke_IsDeadInBattle(PartyMon(1)));
    EXPECT(!JadeNuzlocke_IsDeadInBattle(PartyMon(2)));
    EXPECT(!JadeNuzlocke_IsDeadInBattle(PartyMon(0)));
    EXPECT(CannotUseItemsInBattle(ITEM_REVIVE, PartyMon(1)));
    EXPECT(!CannotUseItemsInBattle(ITEM_REVIVE, PartyMon(2)));
    gMain.inBattle = FALSE;
}

TEST("Nuzlocke: only the first wild encounter of an area can be caught, from the Pokédex on; shinies always")
{
    u32 savedMapsec = gMapHeader.regionMapSectionId;

    ClearParty();
    FlagSet(FLAG_JADE_NUZLOCKE);
    GivePartyMon(0, SPECIES_WOBBUFFET, 1, ITEM_NONE);
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_102;
    SetWildMon(SPECIES_ZIGZAGOON, FALSE);
    gBattleTypeFlags = 0;

    JadeNuzlocke_OnBattleStart(); // no Pokédex yet (N-2): the area stays open
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_ALLOWED);
    EXPECT(!JadeNuzlocke_IsAreaUsed(MAPSEC_ROUTE_102));

    FlagSet(FLAG_SYS_POKEDEX_GET);
    JadeNuzlocke_OnBattleStart(); // the first encounter
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_ALLOWED);
    EXPECT(JadeNuzlocke_IsAreaUsed(MAPSEC_ROUTE_102));

    JadeNuzlocke_OnBattleStart(); // the next one
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_BLOCKED_AREA);
    EXPECT(!CanThrowBall());

    SetWildMon(SPECIES_ZIGZAGOON, TRUE);
    JadeNuzlocke_OnBattleStart(); // a shiny
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_ALLOWED);

    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    JadeNuzlocke_OnBattleStart(); // not a wild battle
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_ALLOWED);

    FlagClear(FLAG_JADE_NUZLOCKE);
    gBattleTypeFlags = 0;
    SetWildMon(SPECIES_ZIGZAGOON, FALSE);
    JadeNuzlocke_OnBattleStart();
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_ALLOWED);
    gMapHeader.regionMapSectionId = savedMapsec;
}

TEST("Nuzlocke dupes clause: a caught family member blocks the catch and keeps the area open")
{
    u32 savedMapsec = gMapHeader.regionMapSectionId;

    ClearParty();
    FlagSet(FLAG_JADE_NUZLOCKE);
    FlagSet(FLAG_SYS_POKEDEX_GET);
    GivePartyMon(0, SPECIES_WOBBUFFET, 1, ITEM_NONE);
    SetCaught(SPECIES_MARILL);
    SetCaught(SPECIES_VAPOREON);
    EXPECT(JadeNuzlocke_IsFamilyCaught(SPECIES_AZURILL));  // baby of a caught Pokémon
    EXPECT(JadeNuzlocke_IsFamilyCaught(SPECIES_AZUMARILL));
    EXPECT(JadeNuzlocke_IsFamilyCaught(SPECIES_FLAREON));  // another branch of Eevee
    EXPECT(!JadeNuzlocke_IsFamilyCaught(SPECIES_ZIGZAGOON));

    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_104;
    gBattleTypeFlags = 0;
    SetWildMon(SPECIES_AZURILL, FALSE);
    JadeNuzlocke_OnBattleStart();
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_BLOCKED_DUPE);
    EXPECT(!JadeNuzlocke_IsAreaUsed(MAPSEC_ROUTE_104));

    SetWildMon(SPECIES_ZIGZAGOON, FALSE); // the next encounter, a new family
    JadeNuzlocke_OnBattleStart();
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_ALLOWED);
    EXPECT(JadeNuzlocke_IsAreaUsed(MAPSEC_ROUTE_104));
    gMapHeader.regionMapSectionId = savedMapsec;
}

TEST("Nuzlocke: catches are logged with their stats, gifts use up their area, every catch gets a nickname")
{
    u32 savedMapsec = gMapHeader.regionMapSectionId;
    struct Pokemon *wildMon = &gParties[B_TRAINER_OPPONENT_A][0];
    const struct JadeParkMon *record;

    ClearParty();
    GivePartyMon(0, SPECIES_WOBBUFFET, 1, ITEM_NONE);
    EXPECT(!JadeNuzlocke_ForcesNickname());
    SetWildMon(SPECIES_TREECKO, FALSE);
    JadeNuzlocke_LogCatch(wildMon); // Nuzlocke off: nothing logged
    EXPECT_EQ(JadeNuzlocke_GetCatchLogCount(), 0);
    EXPECT_EQ(GetMonData(wildMon, MON_DATA_JADE_CATCH_ID), 0);

    FlagSet(FLAG_JADE_NUZLOCKE);
    EXPECT(JadeNuzlocke_ForcesNickname());
    SetWildMon(SPECIES_TREECKO, TRUE);
    JadeNuzlocke_LogCatch(wildMon); // as Cmd_givecaughtmon does
    EXPECT_EQ(JadeNuzlocke_GetCatchLogCount(), 1);
    EXPECT_EQ(JadeNuzlocke_GetCatchLogSpecies(0), SPECIES_TREECKO);
    EXPECT_EQ(GetMonData(wildMon, MON_DATA_JADE_CATCH_ID), 1);
    record = JadeNuzlocke_GetCatchLogMon(0);
    EXPECT(record->hasStats);
    EXPECT(record->isShiny);
    EXPECT_EQ((u32)record->nature, GetMonData(wildMon, MON_DATA_HIDDEN_NATURE));
    for (u32 stat = 0; stat < NUM_STATS; stat++)
        EXPECT_EQ(JadeNuzlocke_GetRecordIV(record, stat), GetMonData(wildMon, MON_DATA_HP_IV + stat));
    EXPECT(JadeNuzlocke_GetCatchLogMon(1) == NULL);

    gMapHeader.regionMapSectionId = MAPSEC_RUSTBORO_CITY;
    EXPECT(!JadeNuzlocke_IsAreaUsed(MAPSEC_RUSTBORO_CITY));
    JadeNuzlocke_OnGiftMon(); // e.g. a revived fossil
    EXPECT(JadeNuzlocke_IsAreaUsed(MAPSEC_RUSTBORO_CITY));
    EXPECT_EQ(JadeNuzlocke_GetCatchLogCount(), 1); // gifts are never logged (Q-b)
    gMapHeader.regionMapSectionId = savedMapsec;
}

// ---------------------------------------------------------------------------------------------------------
// Losing a run and starting the next (build step 4). Saving is switched off (no flash) so TrySavingData
// returns at once; the main callbacks are put back so the test runner keeps running.

static void SetCatchLog(const u16 *species, u32 count)
{
    for (u32 i = 0; i < count; i++)
        gSaveBlock3Ptr->jadeCatchLog[i] = (struct JadeParkMon){.species = species[i]};
    gSaveBlock3Ptr->jadeCatchLogCount = count;
}

// A catch as Cmd_givecaughtmon logs it, with all IVs 0 and the nature Hardy, left in the enemy party's first slot.
static struct Pokemon *CatchMon(u32 species)
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 zero = 0;

    CreateMon(mon, species, 5, 0, OTID_STRUCT_PLAYER_ID); // personality 0: Hardy, and not shiny with this OT
    for (u32 stat = 0; stat < NUM_STATS; stat++)
        SetMonData(mon, MON_DATA_HP_IV + stat, &zero);
    SetMonData(mon, MON_DATA_IS_SHINY, &zero);
    CalculateMonStats(mon);
    JadeNuzlocke_LogCatch(mon);
    return mon;
}

static void ExpectRecordIVs(const struct JadeParkMon *record, const u8 *ivs)
{
    for (u32 stat = 0; stat < NUM_STATS; stat++)
        EXPECT_EQ(JadeNuzlocke_GetRecordIV(record, stat), ivs[stat]);
}

#define IS_MAP(warp, map) ((warp)->mapGroup == MAP_GROUP(map) && (warp)->mapNum == MAP_NUM(map))

TEST("Nuzlocke lost run: a whiteout makes the catch log the park, marks the run lost and opens the next run's screen")
{
    static const u16 olderRun[] = {SPECIES_POOCHYENA, SPECIES_POOCHYENA, SPECIES_POOCHYENA};
    static const u16 thisRun[] = {SPECIES_ZIGZAGOON, SPECIES_WINGULL};
    MainCallback savedCallback1 = gMain.callback1, savedCallback2 = gMain.callback2;
    u8 savedState = gMain.state;
    bool32 savedFlash = gFlashMemoryPresent;
    bool32 lostWithoutNuzlocke, lost;

    SetCatchLog(olderRun, ARRAY_COUNT(olderRun));
    JadeNuzlocke_EndRun(); // the park from an older lost run
    gSaveBlock3Ptr->jadeRunLost = FALSE;
    SetCatchLog(thisRun, ARRAY_COUNT(thisRun));

    gFlashMemoryPresent = FALSE;
    lostWithoutNuzlocke = JadeNuzlocke_TryLoseRun();
    FlagSet(FLAG_JADE_NUZLOCKE);
    lost = JadeNuzlocke_TryLoseRun();
    EXPECT(gMain.callback2 == CB2_JadeRunLost);
    gMain.callback1 = savedCallback1;
    gMain.callback2 = savedCallback2;
    gMain.state = savedState;
    gFlashMemoryPresent = savedFlash;

    EXPECT(!lostWithoutNuzlocke); // the normal whiteout
    EXPECT(lost);
    EXPECT(JadeNuzlocke_IsRunLost());
    EXPECT_EQ(JadeNuzlocke_GetParkCount(), 2); // only the run just lost (Q-d)
    EXPECT_EQ(JadeNuzlocke_GetParkSpecies(0), SPECIES_ZIGZAGOON);
    EXPECT_EQ(JadeNuzlocke_GetParkSpecies(1), SPECIES_WINGULL);
    EXPECT_EQ((u32)gSaveBlock3Ptr->jadePark[2].species, SPECIES_NONE);
    EXPECT_EQ(JadeNuzlocke_GetCatchLogCount(), 0);
    EXPECT_EQ((u32)gSaveBlock3Ptr->jadeCatchLog[0].species, SPECIES_NONE);
}

TEST("Nuzlocke lost run: the park keeps what was put into each catch, in the party, the PC or the Day Care")
{
    static const u8 partyIVs[NUM_STATS] = {31, 0, 0, 20, 0, 0}; // HP hyper-trained, Speed raised
    static const u8 boxIVs[NUM_STATS] = {0, 0, 0, 0, 0, 31};
    static const u8 daycareIVs[NUM_STATS] = {0, 31, 0, 0, 0, 0};
    static const u8 noIVs[NUM_STATS] = {0};
    struct BoxPokemon *boxMon = &gPokemonStoragePtr->boxes[0][0];
    struct BoxPokemon *tradedMon = &gPokemonStoragePtr->boxes[0][1];
    struct BoxPokemon *daycareMon = &gSaveBlock1Ptr->daycare.mons[0].mon;
    struct Pokemon *mon, traded;
    u32 value;

    ClearParty();
    FlagSet(FLAG_JADE_NUZLOCKE);

    // In the party: an IV raised, a stat hyper-trained, a mint, made shiny, evolved.
    mon = CatchMon(SPECIES_TREECKO);
    *PartyMon(0) = *mon;
    CalculatePlayerPartyCount();
    value = 3;
    SetMonData(PartyMon(0), MON_DATA_HP_IV, &value);
    value = TRUE;
    SetMonData(PartyMon(0), MON_DATA_HYPER_TRAINED_HP, &value);
    SetMonData(PartyMon(0), MON_DATA_IS_SHINY, &value);
    value = 20;
    SetMonData(PartyMon(0), MON_DATA_SPEED_IV, &value);
    value = NATURE_ADAMANT;
    SetMonData(PartyMon(0), MON_DATA_HIDDEN_NATURE, &value);
    value = SPECIES_GROVYLE;
    SetMonData(PartyMon(0), MON_DATA_SPECIES, &value);

    // In the PC, and a copy traded in from another game, which doesn't count.
    mon = CatchMon(SPECIES_WURMPLE);
    *boxMon = mon->box;
    value = 31;
    SetBoxMonData(boxMon, MON_DATA_SPDEF_IV, &value);
    CreateMon(&traded, SPECIES_TREECKO, 5, 0, OTID_STRUCT_PRESET(READ_OTID_FROM_SAVE ^ 0x10001));
    value = 1; // the party Treecko's catch ID
    SetMonData(&traded, MON_DATA_JADE_CATCH_ID, &value);
    value = NATURE_TIMID;
    SetMonData(&traded, MON_DATA_HIDDEN_NATURE, &value);
    *tradedMon = traded.box;

    // At the Day Care.
    mon = CatchMon(SPECIES_ZIGZAGOON);
    *daycareMon = mon->box;
    value = 31;
    SetBoxMonData(daycareMon, MON_DATA_ATK_IV, &value);

    // Released: no update.
    CatchMon(SPECIES_WINGULL);

    JadeNuzlocke_EndRun();
    ZeroBoxMonData(boxMon);
    ZeroBoxMonData(tradedMon);
    ZeroBoxMonData(daycareMon);

    EXPECT_EQ(JadeNuzlocke_GetParkCount(), 4);
    EXPECT_EQ(JadeNuzlocke_GetParkSpecies(0), SPECIES_TREECKO); // as caught
    ExpectRecordIVs(JadeNuzlocke_GetParkMon(0), partyIVs);
    EXPECT_EQ((u32)JadeNuzlocke_GetParkMon(0)->nature, NATURE_ADAMANT);
    EXPECT(JadeNuzlocke_GetParkMon(0)->isShiny);
    EXPECT_EQ(JadeNuzlocke_GetParkSpecies(1), SPECIES_WURMPLE);
    ExpectRecordIVs(JadeNuzlocke_GetParkMon(1), boxIVs);
    EXPECT_EQ(JadeNuzlocke_GetParkSpecies(2), SPECIES_ZIGZAGOON);
    ExpectRecordIVs(JadeNuzlocke_GetParkMon(2), daycareIVs);
    EXPECT_EQ(JadeNuzlocke_GetParkSpecies(3), SPECIES_WINGULL);
    ExpectRecordIVs(JadeNuzlocke_GetParkMon(3), noIVs); // as it was caught
    for (u32 i = 1; i < 4; i++)
    {
        EXPECT_EQ((u32)JadeNuzlocke_GetParkMon(i)->nature, NATURE_HARDY);
        EXPECT(!JadeNuzlocke_GetParkMon(i)->isShiny);
        EXPECT(JadeNuzlocke_GetParkMon(i)->hasStats);
    }
}

TEST("Nuzlocke: a Pokémon that dies leaves its catch-log entry what it had when it died")
{
    static const u8 deadIVs[NUM_STATS] = {0, 31, 0, 0, 0, 0};
    u32 value;

    ClearParty();
    FlagSet(FLAG_JADE_NUZLOCKE);
    GivePartyMon(0, SPECIES_WOBBUFFET, 1, ITEM_NONE);
    *PartyMon(1) = *CatchMon(SPECIES_ZIGZAGOON);
    CalculatePlayerPartyCount();
    value = TRUE;
    SetMonData(PartyMon(1), MON_DATA_HYPER_TRAINED_ATK, &value);
    value = NATURE_JOLLY;
    SetMonData(PartyMon(1), MON_DATA_HIDDEN_NATURE, &value);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;

    JadeNuzlocke_OnBattleStart();
    SetPartyHp(1, 0); // dies in this battle
    gBattleOutcome = B_OUTCOME_WON;
    JadeNuzlocke_OnBattleEnd();

    EXPECT_EQ(GetMonData(PartyMon(1), MON_DATA_SPECIES), SPECIES_NONE); // released
    EXPECT_EQ(JadeNuzlocke_GetCatchLogSpecies(0), SPECIES_ZIGZAGOON);
    ExpectRecordIVs(JadeNuzlocke_GetCatchLogMon(0), deadIVs);
    EXPECT_EQ((u32)JadeNuzlocke_GetCatchLogMon(0)->nature, NATURE_JOLLY);
    gBattleTypeFlags = 0;
}

TEST("Nuzlocke: a Pokémon's catch ID uses only bits that were free")
{
    static const u32 ids[] = {0, 1, 63, 64, JADE_CATCH_LOG_SIZE, 255};
    struct Pokemon mon;
    u32 item = ITEM_LEFTOVERS, ball = BALL_GREAT, experience;

    CreateMon(&mon, SPECIES_ZIGZAGOON, 20, 0x12345678, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_HELD_ITEM, &item);
    SetMonData(&mon, MON_DATA_POKEBALL, &ball);
    experience = GetMonData(&mon, MON_DATA_EXP);
    for (u32 i = 0; i < ARRAY_COUNT(ids); i++)
    {
        SetMonData(&mon, MON_DATA_JADE_CATCH_ID, &ids[i]);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_JADE_CATCH_ID), ids[i]);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_ZIGZAGOON);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_POKEBALL), BALL_GREAT);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_EXP), experience);
        EXPECT(!GetMonData(&mon, MON_DATA_SANITY_IS_BAD_EGG)); // the checksum still matches
    }
}

TEST("Nuzlocke: a save from before the catch records keeps its catch log, park, areas and lost run")
{
    // The first SaveBlock3 layout, which started where jadeSaveMagic is now.
    struct {
        u16 catchLog[120];
        u16 park[120];
        u8 catchLogCount;
        u8 parkCount;
        u8 areaUsed[JADE_AREA_BYTES];
        bool8 runLost;
    } old = {0};

    old.catchLog[0] = SPECIES_TREECKO;
    old.catchLog[1] = SPECIES_WURMPLE;
    old.catchLogCount = 2;
    old.park[0] = SPECIES_ZIGZAGOON;
    old.park[1] = NUM_SPECIES + 1; // never a real species: dropped
    old.park[2] = SPECIES_WINGULL;
    old.parkCount = 3;
    old.areaUsed[0] = 0x05;
    old.runLost = TRUE;
    memcpy(&gSaveBlock3Ptr->jadeSaveMagic, &old, sizeof(old));

    for (u32 load = 0; load < 2; load++) // a second load changes nothing
    {
        JadeNuzlocke_UpgradeSave();
        EXPECT_EQ(gSaveBlock3Ptr->jadeSaveMagic, JADE_SAVE_MAGIC);
        EXPECT_EQ(JadeNuzlocke_GetCatchLogCount(), 2);
        EXPECT_EQ(JadeNuzlocke_GetCatchLogSpecies(0), SPECIES_TREECKO);
        EXPECT_EQ(JadeNuzlocke_GetCatchLogSpecies(1), SPECIES_WURMPLE);
        EXPECT_EQ(JadeNuzlocke_GetParkCount(), 2);
        EXPECT_EQ(JadeNuzlocke_GetParkSpecies(0), SPECIES_ZIGZAGOON);
        EXPECT_EQ(JadeNuzlocke_GetParkSpecies(1), SPECIES_WINGULL);
        EXPECT(!JadeNuzlocke_GetParkMon(0)->hasStats); // the park gives it random ones
        EXPECT(!JadeNuzlocke_GetCatchLogMon(0)->hasStats);
        EXPECT_EQ(gSaveBlock3Ptr->jadeAreaUsed[0], 0x05);
        EXPECT(JadeNuzlocke_IsRunLost());
    }
}

TEST("Nuzlocke next run: name, gender, trainer ID, options and the park are kept; the rest is reset")
{
    static const u8 name[] = _("JADE");
    static const u8 trainerId[TRAINER_ID_LENGTH] = {1, 2, 3, 4};
    static const u16 caught[] = {SPECIES_WINGULL};
    bool32 savedFlash = gFlashMemoryPresent;
    u32 gender = MALE;

    ClearParty();
    PARAMETRIZE { gender = MALE; }
    PARAMETRIZE { gender = FEMALE; }
    StringCopy(gSaveBlock2Ptr->playerName, name);
    gSaveBlock2Ptr->playerGender = gender;
    memcpy(gSaveBlock2Ptr->playerTrainerId, trainerId, TRAINER_ID_LENGTH);
    gSaveBlock2Ptr->optionsTextSpeed = OPTIONS_TEXT_SPEED_FAST;
    FlagSet(FLAG_JADE_NUZLOCKE);
    FlagSet(FLAG_SYS_POKEDEX_GET);
    FlagSet(FLAG_BADGE01_GET);
    SetCaught(SPECIES_ZIGZAGOON);
    JadeNuzlocke_UseArea(MAPSEC_ROUTE_101);
    GivePartyMon(0, SPECIES_WOBBUFFET, 1, ITEM_NONE);
    AddBagItem(ITEM_POTION, 5);
    SetMoney(&gSaveBlock1Ptr->money, 12345);
    SetCatchLog(caught, ARRAY_COUNT(caught));
    JadeNuzlocke_EndRun();

    JadeRunSettings_SetPendingNextRun(&(struct JadeRunSettings){.difficulty = DIFFICULTY_HARD});
    NewGameInitData();

    // Kept.
    EXPECT_EQ(StringCompare(gSaveBlock2Ptr->playerName, name), 0);
    EXPECT_EQ(gSaveBlock2Ptr->playerGender, gender);
    EXPECT_EQ(memcmp(gSaveBlock2Ptr->playerTrainerId, trainerId, TRAINER_ID_LENGTH), 0);
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsTextSpeed, OPTIONS_TEXT_SPEED_FAST); // a bit-field
    EXPECT_EQ(JadeNuzlocke_GetParkCount(), 1);
    EXPECT_EQ(JadeNuzlocke_GetParkSpecies(0), SPECIES_WINGULL);
    // The new settings.
    EXPECT_EQ(GetCurrentDifficultyLevel(), DIFFICULTY_HARD);
    EXPECT(!FlagGet(FLAG_JADE_NUZLOCKE));
    // Reset.
    EXPECT(!JadeNuzlocke_IsRunLost());
    EXPECT_EQ(JadeNuzlocke_GetCatchLogCount(), 0);
    EXPECT(!JadeNuzlocke_IsAreaUsed(MAPSEC_ROUTE_101));
    EXPECT(!FlagGet(FLAG_SYS_POKEDEX_GET));
    EXPECT(!FlagGet(FLAG_BADGE01_GET));
    EXPECT(!GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_ZIGZAGOON), FLAG_GET_CAUGHT));
    EXPECT_EQ(CalculatePlayerPartyCount(), 0);
    EXPECT(!CheckBagHasItem(ITEM_POTION, 1));
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 3000);

    // The intro is done (N-6): clock set, rival met, Birch still to rescue. The run starts mid-Littleroot.
    EXPECT(IS_MAP(&gSaveBlock1Ptr->location, MAP_LITTLEROOT_TOWN));
    EXPECT_EQ(gSaveBlock1Ptr->location.x, 10);
    EXPECT_EQ(gSaveBlock1Ptr->location.y, 10);
    EXPECT_EQ(VarGet(VAR_LITTLEROOT_INTRO_STATE), 7);
    EXPECT_EQ(VarGet(VAR_LITTLEROOT_RIVAL_STATE), 3);
    EXPECT_EQ(VarGet(VAR_LITTLEROOT_TOWN_STATE), 1);
    EXPECT_EQ(VarGet(VAR_ROUTE101_STATE), 0);
    EXPECT(FlagGet(FLAG_SET_WALL_CLOCK));
    EXPECT(FlagGet(FLAG_MET_RIVAL_MOM));
    EXPECT(!FlagGet(FLAG_RESCUED_BIRCH));
    EXPECT(FlagGet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK));
    EXPECT(FlagGet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK));
    if (gender == MALE)
    {
        EXPECT_EQ(VarGet(VAR_LITTLEROOT_HOUSES_STATE_BRENDAN), 2);
        EXPECT(!FlagGet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM));
        EXPECT(IS_MAP(&gSaveBlock1Ptr->lastHealLocation, MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F));
    }
    else
    {
        EXPECT_EQ(VarGet(VAR_LITTLEROOT_HOUSES_STATE_MAY), 2);
        EXPECT(!FlagGet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM));
        EXPECT(IS_MAP(&gSaveBlock1Ptr->lastHealLocation, MAP_LITTLEROOT_TOWN_MAYS_HOUSE_2F));
    }

    // Saved at once (N-4): Continue on that save warps to the same spot. Only the saved copy has the warp on.
    gFlashMemoryPresent = FALSE;
    EXPECT(JadeNuzlocke_SaveNextRun());
    gFlashMemoryPresent = savedFlash;
    EXPECT(IS_MAP(&gSaveBlock1Ptr->continueGameWarp, MAP_LITTLEROOT_TOWN));
    EXPECT_EQ(gSaveBlock1Ptr->continueGameWarp.x, 10);
    EXPECT(!UseContinueGameWarp());
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Nuzlocke: a New Game from the title screen keeps nothing from a lost run and isn't saved at once")
{
    static const u8 trainerId[TRAINER_ID_LENGTH] = {1, 2, 3, 4};
    static const u16 caught[] = {SPECIES_WINGULL};
    bool32 savedFlash = gFlashMemoryPresent;

    ClearParty();
    memcpy(gSaveBlock2Ptr->playerTrainerId, trainerId, TRAINER_ID_LENGTH);
    SetCatchLog(caught, ARRAY_COUNT(caught));
    JadeNuzlocke_EndRun();

    JadeRunSettings_SetPending(&(struct JadeRunSettings){.difficulty = DIFFICULTY_NORMAL, .nuzlocke = TRUE});
    gSaveBlock3Ptr->jadeSaveMagic = 0;
    NewGameInitData();
    EXPECT_EQ(gSaveBlock3Ptr->jadeSaveMagic, JADE_SAVE_MAGIC); // its saves are never converted
    EXPECT_NE(memcmp(gSaveBlock2Ptr->playerTrainerId, trainerId, TRAINER_ID_LENGTH), 0);
    EXPECT_EQ(JadeNuzlocke_GetParkCount(), 0);
    EXPECT(!JadeNuzlocke_IsRunLost());
    EXPECT(FlagGet(FLAG_JADE_NUZLOCKE));
    EXPECT(IS_MAP(&gSaveBlock1Ptr->location, MAP_INSIDE_OF_TRUCK)); // the full intro
    EXPECT_EQ(VarGet(VAR_LITTLEROOT_INTRO_STATE), 0);

    gFlashMemoryPresent = FALSE;
    EXPECT(!JadeNuzlocke_SaveNextRun()); // not saved at once
    gFlashMemoryPresent = savedFlash;
    EXPECT(!IS_MAP(&gSaveBlock1Ptr->continueGameWarp, MAP_LITTLEROOT_TOWN));
}

TEST("Nuzlocke: the starter doesn't use up ROUTE 101, so its first wild encounter can still be caught")
{
    u32 savedMapsec = gMapHeader.regionMapSectionId;

    ClearParty();
    FlagSet(FLAG_JADE_NUZLOCKE);
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_101;
    ScriptGiveMon(SPECIES_TREECKO, 5, ITEM_NONE); // how CB2_GiveStarter gives it
    EXPECT_EQ(CalculatePlayerPartyCount(), 1);
    EXPECT(!JadeNuzlocke_IsAreaUsed(MAPSEC_ROUTE_101));

    FlagSet(FLAG_SYS_POKEDEX_GET); // later, a wild battle on Route 101
    gBattleTypeFlags = 0;
    SetWildMon(SPECIES_ZIGZAGOON, FALSE);
    JadeNuzlocke_OnBattleStart();
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_ALLOWED);
    EXPECT(JadeNuzlocke_IsAreaUsed(MAPSEC_ROUTE_101));
    gMapHeader.regionMapSectionId = savedMapsec;
}

TEST("Nuzlocke lost run: the journey-ends text fits its window, even with the widest name")
{
    static const u8 wideName[] = _("WWWWWWW");
    u8 text[400], line[64];
    const u8 *c;
    u32 length = 0, linesOnPage = 1, parkCount = 0;

    PARAMETRIZE { parkCount = 0; } // the lost run caught nothing
    PARAMETRIZE { parkCount = 1; } // with the park page
    gSaveBlock3Ptr->jadeParkCount = parkCount;
    gSaveBlock3Ptr->jadePark[0].species = SPECIES_ZIGZAGOON;
    StringCopy(gSaveBlock2Ptr->playerName, wideName);
    StringExpandPlaceholders(text, JadeRunSettings_GetLostRunText());
    EXPECT_EQ(StringLength(text) > 150, parkCount != 0);
    for (c = text;; c++)
    {
        if (*c == CHAR_NEWLINE || *c == CHAR_PROMPT_CLEAR || *c == EOS)
        {
            line[length] = EOS;
            EXPECT_LE(GetStringWidth(FONT_NORMAL, line, 0), 26 * 8 - 8); // room for the down arrow
            length = 0;
            if (*c == EOS)
                break;
            linesOnPage = (*c == CHAR_NEWLINE) ? linesOnPage + 1 : 1;
            EXPECT_LE(linesOnPage, 2);
        }
        else if (length < ARRAY_COUNT(line) - 1)
        {
            line[length++] = *c;
        }
    }
}
