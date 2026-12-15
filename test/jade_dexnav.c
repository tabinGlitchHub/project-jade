#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "battle_setup.h"
#include "dexnav.h"
#include "event_data.h"
#include "fieldmap.h"
#include "item.h"
#include "pokemon.h"
#include "pokedex.h"
#include "test/overworld_script.h"
#include "wild_encounter.h"
#include "wild_encounter_ow.h"
#include "constants/abilities.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/jade_rogue.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/region_map_sections.h"

// Project Jade, goal 14: DexNav with the overworld encounters (jade/docs/flows/70-dexnav.md). The search
// itself (despawning, the target's spawn, fleeing) needs the field and is checked in game; these tests cover
// the search levels, DexNav's availability and the battle Pokémon the target becomes.

static void ExpectSpeciesHasSlot(const struct WildPokemonInfo *info, u32 slots)
{
    if (info == NULL)
        return;
    for (u32 i = 0; i < slots; i++)
    {
        u32 species = info->wildPokemon[i].species;
        if (species == SPECIES_NONE)
            continue;
        EXPECT_NE(DexNav_GetSearchSlot(species), 0);
        EXPECT_LE(DexNav_GetSearchSlot(species), JADE_DEXNAV_SLOTS);
    }
}

TEST("DexNav: every land, water and hidden species has a search-level slot of its own")
{
    static u8 sUsed[JADE_DEXNAV_SLOTS + 1];

    // jade/tools/dexnav_registry.py runs with `jade.py placements apply`; this fails if the tables changed
    // without it.
    for (u32 i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        for (enum TimeOfDay time = TIME_MORNING; time < TIMES_OF_DAY_COUNT; time++)
        {
            ExpectSpeciesHasSlot(gWildMonHeaders[i].encounterTypes[time].landMonsInfo, NUM_LAND_MONS_ENCOUNTER_SLOTS);
            ExpectSpeciesHasSlot(gWildMonHeaders[i].encounterTypes[time].waterMonsInfo, NUM_WATER_MONS_ENCOUNTER_SLOTS);
            ExpectSpeciesHasSlot(gWildMonHeaders[i].encounterTypes[time].hiddenMonsInfo, NUM_HIDDEN_MONS_ENCOUNTER_SLOTS);
        }
    }

    memset(sUsed, 0, sizeof(sUsed));
    for (u32 species = 0; species < NUM_SPECIES; species++)
    {
        u32 slot = DexNav_GetSearchSlot(species);
        if (slot == 0)
            continue;
        EXPECT_LE(slot, JADE_DEXNAV_SLOTS);
        EXPECT_EQ(sUsed[slot], 0);
        sUsed[slot] = 1;
    }
}

TEST("DexNav: a search level is 4 bits per species, capped at 15 battles, next to its neighbour's")
{
    // The registry's first two slots share a byte, and slots never move.
    EXPECT_EQ(DexNav_GetSearchSlot(SPECIES_ABRA), 1);
    EXPECT_EQ(DexNav_GetSearchSlot(SPECIES_ABSOL), 2);
    memset(gSaveBlock3Ptr->jadeDexNavLevels, 0, sizeof(gSaveBlock3Ptr->jadeDexNavLevels));

    DexNav_SetSearchCount(SPECIES_ABRA, 3);
    DexNav_SetSearchCount(SPECIES_ABSOL, 15);
    EXPECT_EQ(DexNav_GetSearchCount(SPECIES_ABRA), 3);
    EXPECT_EQ(DexNav_GetSearchCount(SPECIES_ABSOL), 15);
    EXPECT_EQ(gSaveBlock3Ptr->jadeDexNavLevels[0], 0xF3);

    DexNav_SetSearchCount(SPECIES_ABRA, 99);
    EXPECT_EQ(DexNav_GetSearchCount(SPECIES_ABRA), JADE_DEXNAV_COUNT_MAX);
    EXPECT_EQ(DexNav_GetSearchCount(SPECIES_ABSOL), 15);

    // The search level the bonus tables use: 0 with no battles, 5 after 4, 10 after 6, 25 after 10, 100 at 15.
    DexNav_SetSearchCount(SPECIES_ABRA, 0);
    EXPECT_EQ(DexNav_GetSearchLevel(SPECIES_ABRA), 0);
    DexNav_SetSearchCount(SPECIES_ABRA, 4);
    EXPECT_EQ(DexNav_GetSearchLevel(SPECIES_ABRA), 5);
    DexNav_SetSearchCount(SPECIES_ABRA, 6);
    EXPECT_EQ(DexNav_GetSearchLevel(SPECIES_ABRA), 10);
    DexNav_SetSearchCount(SPECIES_ABRA, 10);
    EXPECT_EQ(DexNav_GetSearchLevel(SPECIES_ABRA), 25);
    DexNav_SetSearchCount(SPECIES_ABRA, 15);
    EXPECT_EQ(DexNav_GetSearchLevel(SPECIES_ABRA), 100);

    // A species without a slot keeps level 0 and changes nothing.
    DexNav_SetSearchCount(SPECIES_NONE, 7);
    EXPECT_EQ(DexNav_GetSearchCount(SPECIES_NONE), 0);
    memset(gSaveBlock3Ptr->jadeDexNavLevels, 0, sizeof(gSaveBlock3Ptr->jadeDexNavLevels));
}

TEST("DexNav: beating or catching a DexNav Pokémon raises its species' count, outside the Battle Frontier")
{
    u32 savedMapsec = gMapHeader.regionMapSectionId;

    memset(gSaveBlock3Ptr->jadeDexNavLevels, 0, sizeof(gSaveBlock3Ptr->jadeDexNavLevels));
    gDexNavSpecies = SPECIES_ABSOL;
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_120;
    TryIncrementSpeciesSearchLevel();
    TryIncrementSpeciesSearchLevel();
    EXPECT_EQ(DexNav_GetSearchCount(SPECIES_ABSOL), 2);
    EXPECT_EQ(DexNav_GetSearchCount(SPECIES_ABRA), 0);

    gMapHeader.regionMapSectionId = MAPSEC_BATTLE_FRONTIER;
    TryIncrementSpeciesSearchLevel();
    EXPECT_EQ(DexNav_GetSearchCount(SPECIES_ABSOL), 2);

    gMapHeader.regionMapSectionId = savedMapsec;
    gDexNavSpecies = SPECIES_NONE;
    memset(gSaveBlock3Ptr->jadeDexNavLevels, 0, sizeof(gSaveBlock3Ptr->jadeDexNavLevels));
}

TEST("DexNav: it comes with the Pokédex, unless the run switched it off")
{
    FlagClear(FLAG_SYS_POKEDEX_GET);
    FlagClear(FLAG_JADE_DEXNAV_OFF);
    EXPECT(!DexNav_IsAvailable());

    FlagSet(FLAG_SYS_POKEDEX_GET);
    EXPECT(DexNav_IsAvailable());

    FlagSet(FLAG_JADE_DEXNAV_OFF);
    EXPECT(!DexNav_IsAvailable());

    FlagClear(FLAG_JADE_DEXNAV_OFF);
    FlagClear(FLAG_SYS_POKEDEX_GET);
}

TEST("DexNav: the target's battle Pokémon keeps the overworld look and gets the DexNav rolls")
{
    const struct DexNavBattleMon dexNavMon = {
        .species = SPECIES_ABRA,
        .heldItem = ITEM_TWISTED_SPOON,
        .moves = {MOVE_TELEPORT, MOVE_PSYCHIC, MOVE_NONE, MOVE_NONE},
        .level = 23,
        .potential = 3,
        .abilityNum = 2,
        .localId = 0,
    };
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 perfect = 0;

    DexNav_CreateBattleMon(&dexNavMon, SPECIES_ABRA, MON_FEMALE, TRUE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_ABRA);
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 23);
    EXPECT_EQ(GetMonGender(mon), MON_FEMALE);
    EXPECT(GetMonData(mon, MON_DATA_IS_SHINY));
    EXPECT_EQ(GetMonAbility(mon), GetSpeciesAbility(SPECIES_ABRA, 2));
    EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM), ITEM_TWISTED_SPOON);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), MOVE_TELEPORT);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE2), MOVE_PSYCHIC);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE3), MOVE_NONE);
    for (u32 stat = 0; stat < NUM_STATS; stat++)
        perfect += (GetMonData(mon, MON_DATA_HP_IV + stat) == MAX_PER_STAT_IVS);
    EXPECT_GE(perfect, 3);
    ZeroEnemyPartyMons();
}

TEST("DexNav: an overworld encounter that isn't the met DexNav target gets no DexNav rolls")
{
    gDexNavSpecies = SPECIES_NONE;
    EXPECT(!DexNav_TryCreateBattleMon(LOCALID_OW_ENCOUNTER_END, SPECIES_ABRA, MON_MALE, FALSE));
    EXPECT_EQ(gDexNavSpecies, SPECIES_NONE);
}

TEST("DexNav: a search that ends on its map holds the usual encounters back for 5 seconds, a new map doesn't")
{
    OWE_PauseSpawnsAfterDexNav(FALSE);
    EndDexNavSearch(); // no search running: nothing to hold back
    EXPECT_EQ(OWE_GetDexNavSpawnPause(), 0);
    OWE_PauseSpawnsAfterDexNav(TRUE);
    EXPECT_EQ(OWE_GetDexNavSpawnPause(), 5 * 60);
    ResetDexNavSearch(); // a warp or a map connection
    EXPECT_EQ(OWE_GetDexNavSpawnPause(), 0);
}

// `jade.py play --dexnav` (src/jade_dev.c) runs this in Route 102's grass.
TEST("DexNav test boot: Route 102's species are seen with a spread of search levels, its trainers beaten")
{
    ZeroPlayerPartyMons();
    gSaveBlock2Ptr->playerGender = MALE;
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE102);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE102);
    memset(gSaveBlock3Ptr->jadeDexNavLevels, 0, sizeof(gSaveBlock3Ptr->jadeDexNavLevels));
    FlagSet(FLAG_JADE_DEXNAV_OFF);

    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeDexNavTest_Setup;
    );

    EXPECT(DexNav_IsAvailable());
    // Land, water and night-only species
    EXPECT(GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_POOCHYENA), FLAG_GET_SEEN));
    EXPECT(GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_MARILL), FLAG_GET_SEEN));
    EXPECT(GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_MURKROW), FLAG_GET_SEEN));
    // The morning land list in order: counts 0, 2, 3, 5, 15
    EXPECT_EQ(DexNav_GetSearchLevel(SPECIES_POOCHYENA), 0);
    EXPECT_EQ(DexNav_GetSearchLevel(SPECIES_WURMPLE), 2);
    EXPECT_EQ(DexNav_GetSearchLevel(SPECIES_RATTATA), 3);
    EXPECT_EQ(DexNav_GetSearchLevel(SPECIES_SENTRET), 7);
    EXPECT_EQ(DexNav_GetSearchLevel(SPECIES_LOTAD), 100);
    EXPECT(HasTrainerBeenFought(TRAINER_CALVIN_1));
    EXPECT(HasTrainerBeenFought(TRAINER_RICK));
    EXPECT(HasTrainerBeenFought(TRAINER_TIANA));
    EXPECT(HasTrainerBeenFought(TRAINER_ALLEN));
    EXPECT_EQ(VarGet(VAR_JADE_ROGUE_ZORUA), JADE_ROGUE_RETURNED);
    EXPECT_EQ(CalculatePlayerPartyCount(), 3);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_SPECIES), SPECIES_SMEARGLE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_MOVE1), MOVE_FALSE_SWIPE);
    EXPECT(FlagGet(FLAG_SYS_B_DASH));
    EXPECT(CheckBagHasItem(ITEM_POKE_BALL, 30));
    EXPECT(CheckBagHasItem(ITEM_MACH_BIKE, 1));
}
