#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "jade_soar.h"
#include "overworld.h"
#include "wild_encounter.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/species.h"

// Project Jade (G25-m): the hidden places' wild Pokemon (flows/60-soaring.md). Their tables come from
// jade/input/placements.json; in game their levels are the rustling clouds', by the Badges, and the species stay the
// table's.

static void SetBadges(u32 n, bool32 champion)
{
    for (u32 i = 0; i < 8; i++)
    {
        if (i < n)
            FlagSet(FLAG_BADGE01_GET + i);
        else
            FlagClear(FLAG_BADGE01_GET + i);
    }
    if (champion)
        FlagSet(FLAG_SYS_GAME_CLEAR);
    else
        FlagClear(FLAG_SYS_GAME_CLEAR);
}

static void StandOn(u32 map)
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
}

static const struct WildPokemonHeader *FindHeader(u32 map)
{
    for (u32 i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        if (gWildMonHeaders[i].mapGroup == MAP_GROUP(map) && gWildMonHeaders[i].mapNum == MAP_NUM(map))
            return &gWildMonHeaders[i];
    }
    return NULL;
}

TEST("Hidden places: wild levels follow the Badges like the clouds, elsewhere the table's (G25-m)")
{
    u32 min, max, level;

    StandOn(MAP_VERDANTURF_PETALBURG_GLADE);
    SetBadges(5, FALSE);
    for (u32 i = 0; i < 50; i++)
    {
        level = JadeSoar_GetHiddenPlaceLevel(5);
        EXPECT(level >= 28 && level <= 32);
    }
    SetBadges(8, TRUE);
    JadeSoar_GetCloudLevels(&min, &max);
    for (u32 i = 0; i < 50; i++)
    {
        level = JadeSoar_GetHiddenPlaceLevel(5);
        EXPECT(level >= min && level <= max);
    }
    StandOn(MAP_LITTLEROOT_SLATEPORT_SKY_ISLAND_CAVE);
    EXPECT(JadeSoar_GetHiddenPlaceLevel(5) >= min);
    StandOn(MAP_ROUTE101);
    EXPECT_EQ(JadeSoar_GetHiddenPlaceLevel(5), 5);
    StandOn(MAP_TREECKO_VILLAGE); // a village, not a wild place
    EXPECT_EQ(JadeSoar_GetHiddenPlaceLevel(5), 5);
    SetBadges(0, FALSE);
}

TEST("Hidden places: every one has grass, sand or cave Pokemon, Treecko Village none (G25-m)")
{
    static const u16 maps[] = {
        MAP_VERDANTURF_PETALBURG_GLADE, MAP_RUSTBORO_PETALBURG_LAKE, MAP_OLDALE_VERDANTURF_SPRING,
        MAP_VERDANTURF_RUSTBORO_HOLLOW, MAP_VERDANTURF_RUSTBORO_HOLLOW_CAVE, MAP_VERDANTURF_MAUVILLE_MEADOW,
        MAP_PETALBURG_RUSTBORO_CLEARING, MAP_LAVARIDGE_VERDANTURF_TRAIL, MAP_LAVARIDGE_VERDANTURF_TRAIL_NORTH,
        MAP_MAUVILLE_FORTREE_GORGE, MAP_FORTREE_LILYCOVE_JUNGLE, MAP_FORTREE_LILYCOVE_JUNGLE_NORTH,
        MAP_LITTLEROOT_SLATEPORT_COAST, MAP_LITTLEROOT_SLATEPORT_COAST_NORTH, MAP_LITTLEROOT_SLATEPORT_SKY_ISLAND,
        MAP_LITTLEROOT_SLATEPORT_SKY_ISLAND_CAVE, MAP_MAUVILLE_SLATEPORT_DUNES, MAP_MAUVILLE_SLATEPORT_LAGOON,
        MAP_PACIFIDLOG_LILYCOVE_ROCK, MAP_PACIFIDLOG_LILYCOVE_SANDBANKS,
    };

    for (u32 i = 0; i < ARRAY_COUNT(maps); i++)
    {
        const struct WildPokemonHeader *header = FindHeader(maps[i]);
        EXPECT(header != NULL);
        EXPECT(JadeSoar_IsHiddenPlaceMap(MAP_GROUP(maps[i]), MAP_NUM(maps[i])));
        if (header != NULL)
            EXPECT(header->encounterTypes[0].landMonsInfo != NULL);
    }
    EXPECT(FindHeader(MAP_TREECKO_VILLAGE) == NULL);
    EXPECT(!JadeSoar_IsHiddenPlaceMap(MAP_GROUP(MAP_TREECKO_VILLAGE), MAP_NUM(MAP_TREECKO_VILLAGE)));
}
