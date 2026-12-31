#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "overworld.h"
#include "jade_season.h"
#include "rtc.h"
#include "constants/map_groups.h"
#include "constants/rgb.h"
#include "constants/weather.h"
#include "battle.h"
#include "battle_setup.h"
#include "field_weather.h"
#include "constants/trainers.h"
#include "wild_encounter.h"
#include "berry.h"
#include "constants/berry.h"
#include "constants/items.h"
#include "item.h"

// Project Jade, goal 27: when seasons change.

static void SetBadges(u32 count)
{
    for (u32 i = 0; i < NUM_BADGES; i++)
    {
        if (i < count)
            FlagSet(FLAG_BADGE01_GET + i);
        else
            FlagClear(FLAG_BADGE01_GET + i);
    }
}

TEST("Seasons: the month gives the season")
{
    EXPECT_EQ(JadeSeason_FromMonth(MONTH_FEB), JADE_WINTER);
    EXPECT_EQ(JadeSeason_FromMonth(MONTH_MAR), JADE_SPRING);
    EXPECT_EQ(JadeSeason_FromMonth(MONTH_MAY), JADE_SPRING);
    EXPECT_EQ(JadeSeason_FromMonth(MONTH_JUN), JADE_SUMMER);
    EXPECT_EQ(JadeSeason_FromMonth(MONTH_SEP), JADE_AUTUMN);
    EXPECT_EQ(JadeSeason_FromMonth(MONTH_DEC), JADE_WINTER);
}

TEST("Seasons: every second Badge moves the season on, all four before the League")
{
    u32 badges, changes;
    PARAMETRIZE { badges = 0; changes = 0; }
    PARAMETRIZE { badges = 1; changes = 0; }
    PARAMETRIZE { badges = 2; changes = 1; }
    PARAMETRIZE { badges = 3; changes = 1; }
    PARAMETRIZE { badges = 4; changes = 2; }
    PARAMETRIZE { badges = 6; changes = 3; }
    PARAMETRIZE { badges = 8; changes = 4; }

    gSaveBlock2Ptr->jadeSeasonBase = JADE_WINTER + 1;
    SetBadges(badges);
    EXPECT_EQ(JadeSeason_GetCurrent(), (JADE_WINTER + changes) % JADE_SEASON_COUNT);
    SetBadges(0);
}

TEST("Seasons: an older save starts in the date's season whatever its Badges")
{
    u32 withoutBadges;

    SetBadges(0);
    gSaveBlock2Ptr->jadeSeasonBase = 0;
    withoutBadges = JadeSeason_GetCurrent();
    SetBadges(8);
    gSaveBlock2Ptr->jadeSeasonBase = 0;
    EXPECT_EQ(JadeSeason_GetCurrent(), withoutBadges);
    SetBadges(6);
    gSaveBlock2Ptr->jadeSeasonBase = 0;
    EXPECT_EQ(JadeSeason_GetCurrent(), withoutBadges);
    SetBadges(0);
}

TEST("Seasons: steps count only for the champion, 15,000 a season")
{
    gSaveBlock2Ptr->jadeSeasonBase = JADE_WINTER + 1;
    gSaveBlock2Ptr->jadeSeasonSteps = 0;
    SetBadges(0);
    FlagClear(FLAG_SYS_GAME_CLEAR);
    JadeSeason_OnStep();
    EXPECT_EQ(gSaveBlock2Ptr->jadeSeasonSteps, 0);

    FlagSet(FLAG_SYS_GAME_CLEAR);
    for (u32 i = 0; i < JADE_SEASON_STEPS - 1; i++)
        JadeSeason_OnStep();
    EXPECT_EQ(JadeSeason_GetCurrent(), JADE_WINTER);
    JadeSeason_OnStep();
    EXPECT_EQ(JadeSeason_GetCurrent(), JADE_SPRING);
    EXPECT_EQ(gSaveBlock2Ptr->jadeSeasonSteps, 0);
    FlagClear(FLAG_SYS_GAME_CLEAR);
}

TEST("Seasons: summer keeps Emerald's colours, and unknown colours never change")
{
    u32 ground = RGB2GBA(0x73, 0xC5, 0xA4);

    EXPECT_EQ(JadeSeason_GetColor(JADE_SUMMER, ground), ground);
    EXPECT_EQ(JadeSeason_GetColor(JADE_WINTER, ground), RGB2GBA(0xDE, 0xE6, 0xF6));
    EXPECT_EQ(JadeSeason_GetColor(JADE_AUTUMN, ground), RGB2GBA(0xC5, 0xBD, 0x73));
    EXPECT_EQ(JadeSeason_GetColor(JADE_SPRING, ground), RGB2GBA(0x94, 0xD5, 0x8B));
    EXPECT_EQ(JadeSeason_GetColor(JADE_WINTER, RGB_RED), RGB_RED);
}

#define HEX(c) RGB2GBA((((c) >> 16) & 0xFF), (((c) >> 8) & 0xFF), ((c) & 0xFF))

// Project Jade: the lookup is a binary search over the table sorted by summer colour (walking over a map's edge
// recolours every palette of the next map). Every summer colour finds its own entry (the first of equal ones), and a
// colour next to one finds nothing.
TEST("Seasons: every summer colour of the table finds its autumn colour")
{
    static const u16 pairs[][2] =
    {
        {HEX(0xB4FF83), HEX(0xFFDE62)},
        {HEX(0x83C562), HEX(0xF69C39)},
        {HEX(0x398B31), HEX(0xC55229)},
        {HEX(0x395200), HEX(0x6A2918)},
        {HEX(0x4A5A08), HEX(0x7B3920)},
        {HEX(0x314100), HEX(0x5A2010)},
        {HEX(0xA4D5C5), HEX(0xE6D58B)},
        {HEX(0x73C5A4), HEX(0xC5BD73)},
        {HEX(0x41B483), HEX(0xA49C4A)},
        {HEX(0x18A46A), HEX(0x8B7B39)},
        {HEX(0xC5FF9C), HEX(0xFFDE62)},
        {HEX(0x9CBD62), HEX(0xE69C41)},
        {HEX(0x738331), HEX(0xB45A29)},
        {HEX(0x4A5220), HEX(0x6A3120)},
        {HEX(0xA4FF62), HEX(0xFFDE62)},
        {HEX(0x4AD54A), HEX(0xF69C39)},
        {HEX(0x419C31), HEX(0xC55229)},
        {HEX(0xB4CD31), HEX(0xEEB439)},
        {HEX(0x5AA431), HEX(0xD57331)},
        {HEX(0x416210), HEX(0x7B3920)},
        {HEX(0x62AC94), HEX(0xB4A462)},
        {HEX(0x31A473), HEX(0x948341)},
        {HEX(0x9CFFBD), HEX(0xFFEE9C)},
        {HEX(0x7BDE9C), HEX(0xE6CD73)},
        {HEX(0x41A473), HEX(0x9C8B41)},
        {HEX(0x18946A), HEX(0x83733A)},
        {HEX(0x399C5A), HEX(0xA48B41)},
        {HEX(0x94D5C5), HEX(0xDECD83)},
    };

    for (u32 i = 0; i < ARRAY_COUNT(pairs); i++)
    {
        bool32 neighbourInTable = FALSE;

        EXPECT_EQ(JadeSeason_GetColor(JADE_AUTUMN, pairs[i][0]), pairs[i][1]);
        for (u32 j = 0; j < ARRAY_COUNT(pairs); j++)
        {
            if (pairs[j][0] == pairs[i][0] + 1)
                neighbourInTable = TRUE;
        }
        if (!neighbourInTable)
            EXPECT_EQ(JadeSeason_GetColor(JADE_AUTUMN, pairs[i][0] + 1), pairs[i][0] + 1);
    }
}

static void LoadMapInSeason(u32 map, enum JadeSeason season, s32 x, s32 y)
{
    SetBadges(0);
    gSaveBlock2Ptr->jadeSeasonBase = season + 1;
    gSaveBlock1Ptr->location.mapGroup = map >> 8;
    gSaveBlock1Ptr->location.mapNum = map & 0xFF;
    gSaveBlock1Ptr->pos.x = x;
    gSaveBlock1Ptr->pos.y = y;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(map >> 8, map & 0xFF);
    JadeSeason_OnMapLoad();
}

TEST("Seasons: small ponds freeze in winter only, Sootopolis's lake and the Safari Zone's never")
{
    struct MapHeader header = gMapHeader;
    u32 map, frozen;
    enum JadeSeason season;
    PARAMETRIZE { map = MAP_ROUTE102; season = JADE_WINTER; frozen = TRUE; }
    PARAMETRIZE { map = MAP_ROUTE102; season = JADE_SPRING; frozen = FALSE; }
    PARAMETRIZE { map = MAP_ROUTE102; season = JADE_SUMMER; frozen = FALSE; }
    PARAMETRIZE { map = MAP_ROUTE102; season = JADE_AUTUMN; frozen = FALSE; }
    PARAMETRIZE { map = MAP_SOOTOPOLIS_CITY; season = JADE_WINTER; frozen = FALSE; }
    PARAMETRIZE { map = MAP_SAFARI_ZONE_NORTHWEST; season = JADE_WINTER; frozen = FALSE; }
    PARAMETRIZE { map = MAP_GRANITE_CAVE_1F; season = JADE_WINTER; frozen = FALSE; }

    LoadMapInSeason(map, season, 0, 0);
    EXPECT_EQ(JadeSeason_ArePondsFrozen(), frozen);
    LoadMapInSeason(MAP_ROUTE102, JADE_SUMMER, 0, 0);
    gMapHeader = header;
}

TEST("Seasons: ice never melts under the player, and a pond never freezes around a surfing one")
{
    struct MapHeader header = gMapHeader;
    struct ObjectEvent player = gObjectEvents[0];
    u32 elevation, x, shown;
    enum JadeSeason season;
    // Route 102: the pond at x 36 to 40, y 6 to 9
    PARAMETRIZE { x = 38; elevation = ELEVATION_DEFAULT; season = JADE_SPRING; shown = JADE_WINTER; }
    PARAMETRIZE { x = 38; elevation = ELEVATION_SURF; season = JADE_WINTER; shown = JADE_AUTUMN; }
    PARAMETRIZE { x = 38; elevation = ELEVATION_SURF; season = JADE_SPRING; shown = JADE_SPRING; }
    PARAMETRIZE { x = 44; elevation = ELEVATION_DEFAULT; season = JADE_SPRING; shown = JADE_SPRING; }

    gObjectEvents[0].active = TRUE;
    gObjectEvents[0].isPlayer = TRUE;
    gObjectEvents[0].currentElevation = elevation;
    LoadMapInSeason(MAP_ROUTE102, season, x, 7);
    EXPECT_EQ(JadeSeason_GetShown(), shown);
    gObjectEvents[0] = player;
    LoadMapInSeason(MAP_ROUTE102, JADE_SUMMER, 0, 0);
    gMapHeader = header;
}

TEST("Seasons: each season has its own weather, about one time in three")
{
    u32 clear = 0;
    enum JadeSeason season;
    PARAMETRIZE { season = JADE_SPRING; }
    PARAMETRIZE { season = JADE_SUMMER; }
    PARAMETRIZE { season = JADE_AUTUMN; }
    PARAMETRIZE { season = JADE_WINTER; }

    for (u32 roll = 0; roll < 180; roll++)
    {
        u32 weather = JadeSeason_PickWeather(season, roll, FALSE);

        if (weather == WEATHER_SUNNY)
            clear++;
        else if (season == JADE_SPRING)
            EXPECT_EQ(weather, WEATHER_RAIN); // fog in the morning only
        else if (season == JADE_SUMMER)
            EXPECT_EQ(weather, WEATHER_DROUGHT);
        else if (season == JADE_AUTUMN)
            EXPECT(weather == WEATHER_RAIN || weather == WEATHER_RAIN_THUNDERSTORM || weather == WEATHER_FOG_HORIZONTAL);
        else
            EXPECT(weather == WEATHER_SNOW || weather == WEATHER_SHADE);
    }
    EXPECT_EQ(clear, 120);
}

// The park entrance west of Littleroot and the park are part of the town (user's report, 2026-12-30: the weather
// changed over the entrance's edge).
TEST("Seasons: the park entrance and the park share Littleroot's weather")
{
    struct MapHeader header = gMapHeader;
    u32 town[40], shared = 0, changed = 0;

    LoadMapInSeason(MAP_LITTLEROOT_TOWN, JADE_AUTUMN, 0, 0);
    for (u32 i = 0; i < 40; i++)
    {
        gSaveBlock2Ptr->playTimeHours = i;
        town[i] = JadeSeason_GetMapWeather(gMapHeader.weather, TRUE);
        changed += town[i] != gMapHeader.weather;
    }
    LoadMapInSeason(MAP_LITTLEROOT_PARK_ENTRANCE, JADE_AUTUMN, 0, 0);
    for (u32 i = 0; i < 40; i++)
    {
        gSaveBlock2Ptr->playTimeHours = i;
        shared += JadeSeason_GetMapWeather(gMapHeader.weather, TRUE) == town[i];
    }
    LoadMapInSeason(MAP_LITTLEROOT_PARK, JADE_AUTUMN, 0, 0);
    for (u32 i = 0; i < 40; i++)
    {
        gSaveBlock2Ptr->playTimeHours = i;
        shared += JadeSeason_GetMapWeather(gMapHeader.weather, TRUE) == town[i];
    }
    EXPECT_NE(changed, 0);
    EXPECT_EQ(shared, 80);
    gSaveBlock2Ptr->playTimeHours = 0;
    LoadMapInSeason(MAP_ROUTE102, JADE_SUMMER, 0, 0);
    gMapHeader = header;
}

TEST("Seasons: places with a weather of their own keep it")
{
    struct MapHeader header = gMapHeader;
    u32 map, season = 0;
    PARAMETRIZE { map = MAP_ROUTE111; }
    PARAMETRIZE { map = MAP_ROUTE113; }
    PARAMETRIZE { map = MAP_ROUTE119; }
    PARAMETRIZE { map = MAP_ROUTE120; }
    PARAMETRIZE { map = MAP_ROUTE123; }
    PARAMETRIZE { map = MAP_SOOTOPOLIS_CITY; }
    PARAMETRIZE { map = MAP_GRANITE_CAVE_1F; }
    PARAMETRIZE { map = MAP_ROUTE102; season = 1; }

    LoadMapInSeason(map, JADE_WINTER, 0, 0);
    u32 changed = 0;
    for (u32 i = 0; i < 40; i++)
    {
        gSaveBlock2Ptr->playTimeHours = i;
        changed += JadeSeason_GetMapWeather(gMapHeader.weather, TRUE) != gMapHeader.weather;
    }
    EXPECT_EQ(changed != 0, season);
    gSaveBlock2Ptr->playTimeHours = 0;
    LoadMapInSeason(MAP_ROUTE102, JADE_SUMMER, 0, 0);
    gMapHeader = header;
}

TEST("Seasons: wild battles and everyday trainers start in the season's weather, Leaders and rivals under a clear sky")
{
    struct MapHeader header = gMapHeader;
    u32 battleTypeFlags = gBattleTypeFlags, currWeather = gWeatherPtr->currWeather;
    u32 trainerClass, important;
    PARAMETRIZE { trainerClass = TRAINER_CLASS_YOUNGSTER; important = FALSE; }
    PARAMETRIZE { trainerClass = TRAINER_CLASS_TEAM_AQUA; important = FALSE; }
    PARAMETRIZE { trainerClass = TRAINER_CLASS_LEADER; important = TRUE; }
    PARAMETRIZE { trainerClass = TRAINER_CLASS_RIVAL; important = TRUE; }
    PARAMETRIZE { trainerClass = TRAINER_CLASS_MAGMA_ADMIN; important = TRUE; }
    PARAMETRIZE { trainerClass = TRAINER_CLASS_CHAMPION; important = TRUE; }

    EXPECT_EQ(JadeSeason_IsImportantTrainerClass(trainerClass), important);

    // a wild battle in winter snow starts in it; a place with its own weather gives it to every battle, as before
    gBattleTypeFlags = 0;
    gWeatherPtr->currWeather = WEATHER_SNOW;
    LoadMapInSeason(MAP_ROUTE102, JADE_WINTER, 0, 0);
    u32 wild = JadeSeason_GetBattleWeather();
    LoadMapInSeason(MAP_ROUTE119, JADE_WINTER, 0, 0);
    u32 ownWeather = JadeSeason_GetBattleWeather();
    LoadMapInSeason(MAP_ROUTE102, JADE_SUMMER, 0, 0);
    gMapHeader = header;
    gBattleTypeFlags = battleTypeFlags;
    gWeatherPtr->currWeather = currWeather;
    EXPECT_EQ(wild, WEATHER_SNOW);
    EXPECT_EQ(ownWeather, WEATHER_SNOW);
}

TEST("Seasons: Route 101's Wurmple are Swinub in winter, and summer keeps Emerald's Pokemon")
{
    struct MapHeader header = gMapHeader;
    u32 area, from, expected;
    enum JadeSeason season;
    PARAMETRIZE { season = JADE_WINTER; area = WILD_AREA_LAND;    from = SPECIES_WURMPLE; expected = SPECIES_SWINUB; }
    PARAMETRIZE { season = JADE_SPRING; area = WILD_AREA_LAND;    from = SPECIES_WURMPLE; expected = SPECIES_WURMPLE; }
    PARAMETRIZE { season = JADE_SUMMER; area = WILD_AREA_LAND;    from = SPECIES_WURMPLE; expected = SPECIES_WURMPLE; }
    PARAMETRIZE { season = JADE_WINTER; area = WILD_AREA_FISHING; from = SPECIES_WURMPLE; expected = SPECIES_WURMPLE; } // fishing never changes
    PARAMETRIZE { season = JADE_WINTER; area = WILD_AREA_WATER;   from = SPECIES_WURMPLE; expected = SPECIES_WURMPLE; }

    LoadMapInSeason(MAP_ROUTE101, season, 0, 0);
    u32 here = JadeSeason_GetWildSpeciesHere(from, area);
    u32 at = JadeSeason_GetWildSpeciesAt(from, MAP_GROUP(MAP_ROUTE101), MAP_NUM(MAP_ROUTE101), area, season);
    LoadMapInSeason(MAP_ROUTE102, JADE_SUMMER, 0, 0);
    gMapHeader = header;
    EXPECT_EQ(here, expected);
    EXPECT_EQ(at, expected);
}

// Stage 6 (G27-h): Berries' favourite seasons.
static void SetSeason(enum JadeSeason season)
{
    SetBadges(0);
    FlagClear(FLAG_SYS_GAME_CLEAR);
    gSaveBlock2Ptr->jadeSeasonBase = season + 1;
}

TEST("Seasons: each Berry's colour gives its favourite season")
{
    EXPECT_EQ(JadeSeason_GetBerrySeason(GetBerryInfo(ItemIdToBerryType(ITEM_PECHA_BERRY))->color), JADE_SPRING);
    EXPECT_EQ(JadeSeason_GetBerrySeason(GetBerryInfo(ItemIdToBerryType(ITEM_RAWST_BERRY))->color), JADE_SUMMER);
    EXPECT_EQ(JadeSeason_GetBerrySeason(GetBerryInfo(ItemIdToBerryType(ITEM_CHERI_BERRY))->color), JADE_AUTUMN);
    EXPECT_EQ(JadeSeason_GetBerrySeason(GetBerryInfo(ItemIdToBerryType(ITEM_SITRUS_BERRY))->color), JADE_AUTUMN);
    EXPECT_EQ(JadeSeason_GetBerrySeason(GetBerryInfo(ItemIdToBerryType(ITEM_ORAN_BERRY))->color), JADE_WINTER);
}

TEST("Seasons: a Berry grows a quarter faster and gives half as many again in its season only")
{
    struct BerryTree *tree = GetBerryTreeInfo(1);
    u32 berry = ItemIdToBerryType(ITEM_CHERI_BERRY); // red: autumn
    u32 minutes, yield;

    SetSeason(JADE_SUMMER);
    PlantBerryTree(1, berry, BERRY_STAGE_PLANTED, TRUE);
    minutes = tree->minutesUntilNextStage;
    tree->stage = BERRY_STAGE_BUDDING;
    tree->berryYield = 1;
    BerryTreeGrow(tree);
    yield = tree->berryYield;
    EXPECT_EQ((u32)tree->stage, BERRY_STAGE_BERRIES);
    EXPECT_GT(yield, 0);

    SetSeason(JADE_AUTUMN);
    PlantBerryTree(1, berry, BERRY_STAGE_PLANTED, TRUE);
    EXPECT_EQ((u32)tree->minutesUntilNextStage, minutes - minutes / 4);
    tree->stage = BERRY_STAGE_BUDDING;
    tree->berryYield = 1;
    BerryTreeGrow(tree);
    EXPECT_EQ((u32)tree->berryYield, yield + (yield + 1) / 2);

    SetSeason(JADE_WINTER);
    PlantBerryTree(1, berry, BERRY_STAGE_PLANTED, TRUE);
    EXPECT_EQ((u32)tree->minutesUntilNextStage, minutes);
}
