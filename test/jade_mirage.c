#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "jade_mirage.h"
#include "jade_season.h"
#include "jade_soar.h"
#include "overworld.h"
#include "rtc.h"
#include "pokemon.h"
#include "wild_encounter.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/rtc.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"

// Project Jade (G13-f): the Mirage spots (flows/60-soaring.md). The island on the soaring screen and the maps are checked in
// game (jade/tools/shot/mirage.txt); these check which spot is out, where it leads and what lives there.

TEST("Mirage spots: 8 of each type, and in 32 days every one of the 32 is out once (G13-f)")
{
    u32 perType[JADE_MIRAGE_TYPES] = {0};
    bool8 seen[32] = {0};

    EXPECT_EQ(JadeSoar_CountMirages(), 32);
    for (u32 i = 0; i < JadeSoar_CountMirages(); i++)
        perType[JadeMirage_GetType(i)]++;
    for (u32 t = 0; t < JADE_MIRAGE_TYPES; t++)
        EXPECT_EQ(perType[t], 8);
    for (u32 day = 100; day < 132; day++)
    {
        u32 spot = JadeMirage_GetSpotOnDay(day);
        EXPECT_LT(spot, 32);
        EXPECT(!seen[spot]);
        seen[spot] = TRUE;
        EXPECT_NE(JadeMirage_GetSpotOnDay(day + 1), spot); // a new one the next day
    }
}

TEST("Mirage spots: today's island is a place to land on, and leads to its type's map (G13-f)")
{
    for (u32 i = 0; i < JadeSoar_CountMirages(); i++)
    {
        s32 px, py, x, y;
        u16 map;
        u32 type = JadeMirage_GetType(i);

        JadeMirage_DebugSetSpot(i);
        JadeSoar_GetMiragePos(i, &px, &py);
        EXPECT_EQ(JadeSoar_SpotAt(px, py), JadeSoar_GetMirageSpot());
        EXPECT_EQ(JadeSoar_SpotAt(px + 20, py - 18), JadeSoar_GetMirageSpot());
        EXPECT(JadeSoar_IsSpotLandable(JadeSoar_GetMirageSpot()));
        EXPECT(!JadeSoar_IsSpotSecret(JadeSoar_GetMirageSpot()));
        JadeSoar_GetSpotLand(JadeSoar_GetMirageSpot(), &map, &x, &y);
        EXPECT_EQ(map, JadeMirage_GetMap(type));
        // the other spots' islands are not there
        JadeMirage_DebugSetSpot((i + 1) % JadeSoar_CountMirages());
        EXPECT_NE(JadeSoar_SpotAt(px, py), JadeSoar_GetMirageSpot());
    }
    JadeMirage_DebugSetSpot(-1);
}

TEST("Mirage spots: each type's map is its own Nuzlocke area (G13-f)")
{
    static const u16 sMapsecs[JADE_MIRAGE_TYPES] = {MAPSEC_MIRAGE_CAVE, MAPSEC_MIRAGE_FOREST, MAPSEC_MIRAGE_ISLAND, MAPSEC_MIRAGE_MOUNTAIN};

    for (u32 t = 0; t < JADE_MIRAGE_TYPES; t++)
    {
        u16 map = JadeMirage_GetMap(t);
        EXPECT_EQ(Overworld_GetMapHeaderByGroupAndId(map >> 8, map & 0xFF)->regionMapSectionId, sMapsecs[t]);
    }
}

TEST("Mirage spots: each pool's odds add up to 100, and a level brings the stage it has reached (G13-f)")
{
    for (u32 t = 0; t < JADE_MIRAGE_TYPES; t++)
    {
        u32 total = 0;
        for (u32 i = 0; i < JadeMirage_CountMons(t); i++)
            total += JadeMirage_GetWeight(t, i);
        EXPECT_EQ(total, 100);
        for (u32 roll = 0; roll < 100; roll++)
            EXPECT_NE(JadeMirage_GetSpecies(t, roll, 30), SPECIES_NONE);
    }
    // the cave's Axew: rolls 56-69
    EXPECT_EQ(JadeMirage_GetSpecies(JADE_MIRAGE_CAVE, 60, 32), SPECIES_AXEW);
    EXPECT_EQ(JadeMirage_GetSpecies(JADE_MIRAGE_CAVE, 60, 40), SPECIES_FRAXURE);
    EXPECT_EQ(JadeMirage_GetSpecies(JADE_MIRAGE_CAVE, 60, 58), SPECIES_HAXORUS);
    EXPECT_EQ(JadeMirage_GetSpecies(JADE_MIRAGE_CAVE, 0, 58), SPECIES_BOLDORE);  // Gigalith comes by trade
    EXPECT_EQ(JadeMirage_GetSpecies(JADE_MIRAGE_FOREST, 99, 58), SPECIES_PUMPKABOO);
    EXPECT_EQ(JadeMirage_GetSpecies(JADE_MIRAGE_ISLAND, 0, 28), SPECIES_BINACLE);
    EXPECT_EQ(JadeMirage_GetSpecies(JADE_MIRAGE_MOUNTAIN, 99, 58), SPECIES_LARVESTA);
    EXPECT_EQ(JadeMirage_GetSpecies(JADE_MIRAGE_MOUNTAIN, 99, 60), SPECIES_VOLCARONA);
}

TEST("Mirage spots: Deerling wears the season's coat, Pumpkaboo comes in every size (G13-f)")
{
    static const u16 sDeerling[] = {SPECIES_DEERLING_SPRING, SPECIES_DEERLING_SUMMER, SPECIES_DEERLING_AUTUMN, SPECIES_DEERLING_WINTER};
    static const u16 sSawsbuck[] = {SPECIES_SAWSBUCK_SPRING, SPECIES_SAWSBUCK_SUMMER, SPECIES_SAWSBUCK_AUTUMN, SPECIES_SAWSBUCK_WINTER};

    for (u32 s = 0; s < JADE_SEASON_COUNT; s++)
    {
        gSaveBlock2Ptr->jadeSeasonBase = s + 1;
        gSaveBlock2Ptr->jadeSeasonSteps = 0;
        EXPECT_EQ(JadeSeason_GetCurrent(), s);
        EXPECT_EQ(JadeMirage_GetForm(SPECIES_DEERLING, 0), sDeerling[s]);
        EXPECT_EQ(JadeMirage_GetForm(SPECIES_SAWSBUCK, 0), sSawsbuck[s]);
    }
    gSaveBlock2Ptr->jadeSeasonBase = 0;
    EXPECT_EQ(JadeMirage_GetForm(SPECIES_PUMPKABOO, 10), SPECIES_PUMPKABOO_AVERAGE);
    EXPECT_EQ(JadeMirage_GetForm(SPECIES_PUMPKABOO, 50), SPECIES_PUMPKABOO_SMALL);
    EXPECT_EQ(JadeMirage_GetForm(SPECIES_PUMPKABOO, 80), SPECIES_PUMPKABOO_LARGE);
    EXPECT_EQ(JadeMirage_GetForm(SPECIES_PUMPKABOO, 95), SPECIES_PUMPKABOO_SUPER);
    EXPECT_EQ(JadeMirage_GetForm(SPECIES_GIBLE, 95), SPECIES_GIBLE);
}

TEST("Mirage spots: on a Mirage map the wild Pokemon come from its pool, at the clouds' levels (G13-f)")
{
    u16 species;
    u8 level;

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE101);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE101);
    EXPECT(!JadeMirage_PickWildMon(&species, &level, FALSE));
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_MIRAGE_MOUNTAIN);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_MIRAGE_MOUNTAIN);
    EXPECT_EQ(JadeMirage_GetMapType(), JADE_MIRAGE_MOUNTAIN);
    FlagSet(FLAG_SYS_GAME_CLEAR);
    for (u32 i = 0; i < 50; i++)
    {
        bool32 found = FALSE;
        EXPECT(JadeMirage_PickWildMon(&species, &level, FALSE));
        EXPECT_GE(level, 55);
        EXPECT_LE(level, 60);
        for (u32 roll = 0; roll < 100; roll++)
            found |= JadeMirage_GetForm(JadeMirage_GetSpecies(JADE_MIRAGE_MOUNTAIN, roll, level), 0) == species
                  || (species == SPECIES_LYCANROC_MIDNIGHT && JadeMirage_GetSpecies(JADE_MIRAGE_MOUNTAIN, roll, level) == SPECIES_LYCANROC_MIDDAY);
        EXPECT(found);
    }
    FlagClear(FLAG_SYS_GAME_CLEAR);
}

TEST("Mirage spots: the starter island's grass has Kanto's starters in the morning, Johto's at evening, Hoenn's at night, all at midday")
{
    static const u16 sMorning[] = {SPECIES_BULBASAUR, SPECIES_CHARMANDER, SPECIES_SQUIRTLE};
    static const u16 sEvening[] = {SPECIES_CHIKORITA, SPECIES_CYNDAQUIL, SPECIES_TOTODILE};
    static const u16 sNight[] = {SPECIES_TREECKO, SPECIES_TORCHIC, SPECIES_MUDKIP};
    u32 seenDay = 0;
    u16 species;
    u8 level;

    EXPECT_EQ(JadeMirage_GetType(JADE_MIRAGE_STARTER_SPOT), JADE_MIRAGE_ISLAND);
    for (u32 i = 0; i < 3; i++)
    {
        bool32 m = FALSE, e = FALSE, n = FALSE;
        for (u32 roll = 0; roll < 100; roll++)
        {
            m |= JadeMirage_GetStarter(TIME_MORNING, roll, 5) == sMorning[i];
            e |= JadeMirage_GetStarter(TIME_EVENING, roll, 5) == sEvening[i];
            n |= JadeMirage_GetStarter(TIME_NIGHT, roll, 5) == sNight[i];
        }
        EXPECT(m && e && n);
    }
    for (u32 roll = 0; roll < 100; roll++)
    {
        u16 s = JadeMirage_GetStarter(TIME_DAY, roll, 5);
        for (u32 i = 0; i < 3; i++)
            seenDay |= (s == sMorning[i]) << i | (s == sEvening[i]) << (i + 3) | (s == sNight[i]) << (i + 6);
    }
    EXPECT_EQ(seenDay, 0x1FF);
    EXPECT_EQ(JadeMirage_GetStarter(TIME_NIGHT, 0, 60), SPECIES_TREECKO); // always the first stage, whatever the level

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_MIRAGE_ISLAND);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_MIRAGE_ISLAND);
    JadeMirage_DebugSetSpot(JADE_MIRAGE_STARTER_SPOT);
    EXPECT(JadeMirage_IsStarterIsland());
    for (u32 i = 0; i < 30; i++)
    {
        bool32 sea = FALSE;
        EXPECT(JadeMirage_PickWildMon(&species, &level, TRUE)); // the water keeps the sea's Pokemon
        for (u32 roll = 0; roll < 100; roll++)
            sea |= JadeMirage_GetSpecies(JADE_MIRAGE_ISLAND, roll, level) == species;
        EXPECT(sea);
    }
    JadeMirage_DebugSetSpot((JADE_MIRAGE_STARTER_SPOT + 1) % JadeSoar_CountMirages());
    EXPECT(!JadeMirage_IsStarterIsland());
    JadeMirage_DebugSetSpot(-1);
}

TEST("Mirage spots: on the starter island's day the DexNav lists its starters in the grass, in the table's levels (G13-l)")
{
    struct WildPokemon slots[NUM_LAND_MONS_ENCOUNTER_SLOTS];
    struct WildPokemonInfo info = {20, slots};
    const struct WildPokemonInfo *shown;

    for (u32 i = 0; i < NUM_LAND_MONS_ENCOUNTER_SLOTS; i++)
        slots[i] = (struct WildPokemon){30 + i, 35 + i, SPECIES_BINACLE};
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_MIRAGE_ISLAND);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_MIRAGE_ISLAND);
    JadeMirage_DebugSetSpot((JADE_MIRAGE_STARTER_SPOT + 1) % JadeSoar_CountMirages());
    EXPECT(JadeMirage_GetLandInfo(&info) == &info);
    JadeMirage_DebugSetSpot(JADE_MIRAGE_STARTER_SPOT);
    shown = JadeMirage_GetLandInfo(&info);
    EXPECT_EQ(shown->encounterRate, 20);
    for (u32 i = 0; i < NUM_LAND_MONS_ENCOUNTER_SLOTS; i++)
    {
        u16 species = shown->wildPokemon[i].species;
        bool32 starter = FALSE;
        for (u32 roll = 0; roll < 100; roll++)
            starter |= JadeMirage_GetStarter(GetTimeOfDay(), roll, 5) == species;
        EXPECT(starter);
        EXPECT_EQ(shown->wildPokemon[i].minLevel, 30 + i);
        EXPECT_EQ(shown->wildPokemon[i].maxLevel, 35 + i);
    }
    EXPECT(JadeMirage_GetLandInfo(NULL) == NULL);
    JadeMirage_DebugSetSpot(-1);
}
