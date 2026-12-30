#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "event_data.h"
#include "jade_nuzlocke.h"
#include "jade_soar.h"
#include "overworld.h"
#include "pokemon.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"

// Project Jade (G13-j): the rustling clouds on the soaring screen (flows/60-soaring.md). The screen itself is checked
// in game (jade/tools/shot/soar_clouds.txt); these check what a cloud holds, at what level, and where it counts.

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

TEST("Soaring clouds: the table's odds add up to 100 and every family is in the game (G13-j)")
{
    u32 total = 0;

    for (u32 i = 0; i < JadeSoar_CountCloudMons(); i++)
        total += JadeSoar_GetCloudWeight(i);
    EXPECT_EQ(total, 100);
    for (u32 roll = 0; roll < 100; roll++)
    {
        u16 species = JadeSoar_GetCloudSpecies(roll, 30);
        EXPECT_NE(species, SPECIES_NONE);
        EXPECT_NE(gSpeciesInfo[species].baseHP, 0);
    }
}

TEST("Soaring clouds: levels follow the Badges, from 5 to the Hall of Fame (G13-j)")
{
    u32 min, max;

    SetBadges(5, FALSE);
    JadeSoar_GetCloudLevels(&min, &max);
    EXPECT_EQ(min, 28);
    EXPECT_EQ(max, 32);
    SetBadges(6, FALSE);
    JadeSoar_GetCloudLevels(&min, &max);
    EXPECT_EQ(min, 32);
    SetBadges(7, FALSE);
    JadeSoar_GetCloudLevels(&min, &max);
    EXPECT_EQ(min, 36);
    SetBadges(8, FALSE);
    JadeSoar_GetCloudLevels(&min, &max);
    EXPECT_EQ(min, 40);
    EXPECT_EQ(max, 45);
    SetBadges(8, TRUE);
    JadeSoar_GetCloudLevels(&min, &max);
    EXPECT_EQ(min, 55);
    EXPECT_EQ(max, 60);
    SetBadges(0, FALSE);
}

TEST("Soaring clouds: the Pokemon comes in the stage its level has reached (G13-j)")
{
    EXPECT_EQ(JadeSoar_GetCloudSpecies(0, 28), SPECIES_STARAVIA);
    EXPECT_EQ(JadeSoar_GetCloudSpecies(0, 55), SPECIES_STARAPTOR);
    EXPECT_EQ(JadeSoar_GetCloudSpecies(18, 30), SPECIES_TRANQUILL);  // Pidove's family from 18
    EXPECT_EQ(JadeSoar_GetCloudSpecies(18, 32), SPECIES_UNFEZANT);
    EXPECT_EQ(JadeSoar_GetCloudSpecies(50, 28), SPECIES_DRIFBLIM);   // Drifloon's from 50
    EXPECT_EQ(JadeSoar_GetCloudSpecies(64, 45), SPECIES_NOIBAT);     // Noibat's from 64
    EXPECT_EQ(JadeSoar_GetCloudSpecies(64, 55), SPECIES_NOIVERN);
    EXPECT_EQ(JadeSoar_GetCloudSpecies(74, 40), SPECIES_RUFFLET);
    EXPECT_EQ(JadeSoar_GetCloudSpecies(74, 58), SPECIES_BRAVIARY);
    EXPECT_EQ(JadeSoar_GetCloudSpecies(83, 56), SPECIES_MANDIBUZZ);
    EXPECT_EQ(JadeSoar_GetCloudSpecies(99, 60), SPECIES_HAWLUCHA);
}

TEST("Soaring clouds: the place under a cloud is the map the soaring map draws there (G13-j)")
{
    static const u16 sMaps[] = {MAP_FORTREE_CITY, MAP_LILYCOVE_CITY, MAP_ROUTE119, MAP_ROUTE120, MAP_ROUTE110, MAP_ROUTE126};
    u32 checked = 0;

    for (u32 spot = 0; spot < JadeSoar_NumSpots(); spot++)
    {
        u16 map;
        s32 x, y, px, py;

        JadeSoar_GetSpotLand(spot, &map, &x, &y);
        for (u32 i = 0; i < ARRAY_COUNT(sMaps); i++)
        {
            if (map != sMaps[i])
                continue;
            JadeSoar_GetSpotPos(spot, &px, &py);
            EXPECT_EQ(JadeSoar_MapsecAt(px, py), Overworld_GetMapHeaderByGroupAndId(map >> 8, map & 0xFF)->regionMapSectionId);
            checked++;
        }
    }
    EXPECT_GE(checked, 5);
}

TEST("Soaring clouds: a cloud battle in a Nuzlocke run uses up the place under the cloud (G13-j)")
{
    u32 savedMapsec = gMapHeader.regionMapSectionId;

    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][0]);
    CalculatePlayerPartyCount();
    CreateMon(&gParties[B_TRAINER_OPPONENT_A][0], SPECIES_STARAVIA, 30, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    FlagSet(FLAG_JADE_NUZLOCKE);
    FlagSet(FLAG_SYS_POKEDEX_GET);
    gMapHeader.regionMapSectionId = MAPSEC_EVER_GRANDE_CITY; // where the rider took off
    gBattleTypeFlags = 0;
    JadeSoar_SetCloudBattle(MAPSEC_ROUTE_119);
    EXPECT(JadeSoar_IsBirdBattle());   // the sky background
    EXPECT(JadeSoar_IsCloudBattle());
    EXPECT_EQ(JadeSoar_GetBattleBirdMapsec(), MAPSEC_ROUTE_119);

    JadeNuzlocke_OnBattleStart();
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_ALLOWED);
    EXPECT(JadeNuzlocke_IsAreaUsed(MAPSEC_ROUTE_119));
    EXPECT(!JadeNuzlocke_IsAreaUsed(MAPSEC_EVER_GRANDE_CITY));

    JadeSoar_SetCloudBattle(MAPSEC_NONE);
    EXPECT(!JadeSoar_IsBirdBattle());
    FlagClear(FLAG_JADE_NUZLOCKE);
    gMapHeader.regionMapSectionId = savedMapsec;
}

TEST("Soaring clouds: the cloud's Pokemon knows its level-up moves, not none (G13-j)")
{
    struct Pokemon mon;
    u32 i, roll, level;

    for (level = 5; level <= 70; level += 13)
    {
        for (roll = 0; roll < 100; roll += 7)
        {
            u32 species = JadeSoar_GetCloudSpecies(roll, level);

            JadeSoar_CreateCloudMon(&mon, species, level);
            EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), species);
            EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), level);
            EXPECT_NE(GetMonData(&mon, MON_DATA_MOVE1), MOVE_NONE);
            for (i = 0; i < MAX_MON_MOVES; i++)
                EXPECT_LT(GetMonData(&mon, MON_DATA_MOVE1 + i), MOVES_COUNT);
        }
    }
    JadeSoar_CreateCloudMon(&mon, SPECIES_STARAPTOR, 40);
    EXPECT_NE(GetMonData(&mon, MON_DATA_MOVE4), MOVE_NONE);
}
