#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "event_data.h"
#include "field_weather.h"
#include "item.h"
#include "jade_nuzlocke.h"
#include "jade_season.h"
#include "jade_soar.h"
#include "jade_theta.h"
#include "pokemon.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"
#include "constants/vars.h"
#include "constants/weather.h"

// Project Jade (G19-r, B1): the Kanto birds on the soaring map (flows/60-soaring.md). The screen itself is checked
// in game (jade/tools/shot/soar_birds.txt); these check when each one flies, where, and what its battles leave.

// G13-m: Ho-Oh is the fourth, with no season and no cry flag (its rainbow shows on every flight it is out).
static const u16 sBirds[JADE_SOAR_BIRD_COUNT] = {SPECIES_ARTICUNO, SPECIES_ZAPDOS, SPECIES_MOLTRES, SPECIES_HO_OH};
static const u8 sSeasons[JADE_SOAR_BIRD_COUNT] = {JADE_WINTER, JADE_AUTUMN, JADE_SUMMER, JADE_SEASON_COUNT};
static const u16 sDefeatFlags[JADE_SOAR_BIRD_COUNT] = {FLAG_JADE_DEFEATED_ARTICUNO, FLAG_JADE_DEFEATED_ZAPDOS, FLAG_JADE_DEFEATED_MOLTRES, FLAG_JADE_DEFEATED_HO_OH};
static const u16 sHeardFlags[JADE_SOAR_BIRD_COUNT] = {FLAG_JADE_HEARD_ARTICUNO, FLAG_JADE_HEARD_ZAPDOS, FLAG_JADE_HEARD_MOLTRES, 0};

// With all eight Badges the season is the save's base alone; the soaring screen goes by the one the map was drawn in.
static void SetSeason(u32 season)
{
    for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE08_GET; flag++)
        FlagSet(flag);
    gSaveBlock2Ptr->jadeSeasonBase = season + 1;
    JadeSeason_OnMapLoad();
}

static void ResetBirds(void)
{
    for (u32 i = 0; i < JADE_SOAR_BIRD_COUNT; i++)
    {
        FlagClear(sDefeatFlags[i]);
        if (sHeardFlags[i] != 0)
            FlagClear(sHeardFlags[i]);
    }
    FlagClear(FLAG_JADE_SOAR_AFTER_RAIN);
    if (CheckBagHasItem(ITEM_RAINBOW_WING, 1))
        RemoveBagItem(ITEM_RAINBOW_WING, 1);
    VarSet(VAR_JADE_BIRD_RETURN, 0);
    FlagClear(FLAG_JADE_NUZLOCKE);
    FlagSet(FLAG_SYS_GAME_CLEAR);
    JadeSoar_SetBirdBattle(-1);
}

TEST("Soaring birds: each flies only in its season, from the first Hall of Fame on (G19-r)")
{
    u32 season;

    ResetBirds();
    for (season = 0; season < JADE_SEASON_COUNT; season++)
    {
        SetSeason(season);
        if (season == JADE_SPRING)
        {
            EXPECT_EQ(JadeSoar_GetBirdOut(), -1);
            continue;
        }
        EXPECT_NE(JadeSoar_GetBirdOut(), -1);
        EXPECT_EQ(sSeasons[JadeSoar_GetBirdOut()], season);
        EXPECT_EQ(JadeSoar_GetBirdSpecies(JadeSoar_GetBirdOut()), sBirds[JadeSoar_GetBirdOut()]);
    }
    SetSeason(JADE_WINTER);
    FlagClear(FLAG_SYS_GAME_CLEAR);
    EXPECT_EQ(JadeSoar_GetBirdOut(), -1);
    ResetBirds();
}

TEST("Soaring birds: the whole loop can be reached by the rider (G19-r)")
{
    s32 x, y;

    for (u32 bird = 0; bird < JADE_SOAR_BIRD_COUNT; bird++)
    {
        for (u32 timer = 0; timer < 512; timer += 8)
        {
            JadeSoar_GetBirdPos(bird, timer, &x, &y);
            EXPECT(JadeSoar_IsInsideBounds(x, y + 3)); // where the rider's middle meets it
        }
    }
}

TEST("Soaring birds: each sky is its own Nuzlocke area (G19-r, N-11)")
{
    EXPECT_EQ(JadeSoar_GetBirdMapsec(0), MAPSEC_SHOAL_CAVE_SKY);
    EXPECT_EQ(JadeSoar_GetBirdMapsec(1), MAPSEC_NEW_MAUVILLE_SKY);
    EXPECT_EQ(JadeSoar_GetBirdMapsec(2), MAPSEC_MT_CHIMNEY_SKY);
    EXPECT(MAPSEC_MT_CHIMNEY_SKY < JADE_AREA_BYTES * 8); // the area bits hold it
    JadeSoar_SetBirdBattle(-1);
    EXPECT(!JadeSoar_IsBirdBattle());
    EXPECT_EQ(JadeSoar_GetBattleBirdMapsec(), MAPSEC_NONE);
    JadeSoar_SetBirdBattle(1);
    EXPECT(JadeSoar_IsBirdBattle());
    EXPECT_EQ(JadeSoar_GetBattleBirdMapsec(), MAPSEC_NEW_MAUVILLE_SKY);
    JadeSoar_SetBirdBattle(-1);
}

TEST("Soaring birds: a bird battle in a Nuzlocke run uses up its sky, not the ground below (G19-r)")
{
    u32 savedMapsec = gMapHeader.regionMapSectionId;

    ResetBirds();
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][0]);
    CalculatePlayerPartyCount();
    CreateMon(&gParties[B_TRAINER_OPPONENT_A][0], SPECIES_ARTICUNO, JADE_SOAR_BIRD_LEVEL, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    FlagSet(FLAG_JADE_NUZLOCKE);
    FlagSet(FLAG_SYS_POKEDEX_GET);
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_125;
    gBattleTypeFlags = BATTLE_TYPE_LEGENDARY;
    JadeSoar_SetBirdBattle(0);

    JadeNuzlocke_OnBattleStart();
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_ALLOWED);
    EXPECT(JadeNuzlocke_IsAreaUsed(MAPSEC_SHOAL_CAVE_SKY));
    EXPECT(!JadeNuzlocke_IsAreaUsed(MAPSEC_ROUTE_125));

    JadeNuzlocke_OnBattleStart(); // after running from it, the next meeting is no first encounter
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_BLOCKED_AREA);

    JadeSoar_SetBirdBattle(-1);
    gMapHeader.regionMapSectionId = savedMapsec;
    gBattleTypeFlags = 0;
    ResetBirds();
}

TEST("Soaring birds: caught, the bird is gone; run from, it flies on (G19-r)")
{
    ResetBirds();
    SetSeason(JADE_SUMMER);
    JadeSoar_OnBirdBattleEnd(2, B_OUTCOME_RAN);
    EXPECT_EQ(JadeSoar_GetBirdOut(), 2);
    JadeSoar_OnBirdBattleEnd(2, B_OUTCOME_CAUGHT);
    EXPECT_EQ(JadeSoar_GetBirdOut(), -1);
    EXPECT_EQ(VarGet(VAR_JADE_BIRD_RETURN), 0);
    for (u32 i = 0; i < 600; i++)
        JadeSoar_StepBirdReturns();
    EXPECT_EQ(JadeSoar_GetBirdOut(), -1);
    ResetBirds();
}

TEST("Soaring birds: defeated, it is back 500 steps later, still only in its season (G19-r)")
{
    ResetBirds();
    SetSeason(JADE_AUTUMN);
    JadeSoar_OnBirdBattleEnd(1, B_OUTCOME_WON);
    EXPECT_EQ(JadeSoar_GetBirdOut(), -1);
    for (u32 i = 0; i < JADE_SOAR_BIRD_RETURN_STEPS - 1; i++)
        JadeTheta_StepLegendReturns(); // the field's step hook
    EXPECT(FlagGet(FLAG_JADE_DEFEATED_ZAPDOS));
    SetSeason(JADE_WINTER);
    JadeTheta_StepLegendReturns();
    EXPECT(!FlagGet(FLAG_JADE_DEFEATED_ZAPDOS));
    EXPECT_EQ(JadeSoar_GetBirdOut(), 0); // winter: Articuno's sky
    SetSeason(JADE_AUTUMN);
    EXPECT_EQ(JadeSoar_GetBirdOut(), 1);
    ResetBirds();
}

TEST("Soaring birds: done for good means caught, or defeated in a Nuzlocke run (G19-r)")
{
    ResetBirds();
    EXPECT(!JadeSoar_IsBirdDone(SPECIES_ZAPDOS));
    JadeSoar_OnBirdBattleEnd(1, B_OUTCOME_WON); // waits to return
    EXPECT(!JadeSoar_IsBirdDone(SPECIES_ZAPDOS));
    for (u32 i = 0; i < JADE_SOAR_BIRD_RETURN_STEPS; i++)
        JadeSoar_StepBirdReturns();
    JadeSoar_OnBirdBattleEnd(1, B_OUTCOME_CAUGHT);
    EXPECT(JadeSoar_IsBirdDone(SPECIES_ZAPDOS));
    EXPECT(!JadeSoar_IsBirdDone(SPECIES_MOLTRES));
    FlagSet(FLAG_JADE_NUZLOCKE);
    JadeSoar_OnBirdBattleEnd(2, B_OUTCOME_WON);
    EXPECT(JadeSoar_IsBirdDone(SPECIES_MOLTRES));
    EXPECT(!JadeSoar_IsBirdDone(SPECIES_ARTICUNO_GALAR));
    ResetBirds();
}

TEST("Soaring birds: defeated in a Nuzlocke run, it never comes back (G19-r)")
{
    ResetBirds();
    SetSeason(JADE_WINTER);
    FlagSet(FLAG_JADE_NUZLOCKE);
    JadeSoar_OnBirdBattleEnd(0, B_OUTCOME_WON);
    for (u32 i = 0; i < 600; i++)
        JadeSoar_StepBirdReturns();
    EXPECT_EQ(JadeSoar_GetBirdOut(), -1);
    ResetBirds();
}

TEST("Soaring birds: the cry can be heard again when a new season comes (G19-r)")
{
    ResetBirds();
    SetSeason(JADE_WINTER);
    FlagSet(FLAG_JADE_HEARD_ARTICUNO);
    FlagSet(FLAG_JADE_HEARD_MOLTRES);
    gSaveBlock2Ptr->jadeSeasonSteps = JADE_SEASON_STEPS - 1;
    JadeSeason_OnStep();
    EXPECT(!FlagGet(FLAG_JADE_HEARD_ARTICUNO));
    EXPECT(!FlagGet(FLAG_JADE_HEARD_MOLTRES));
    EXPECT_EQ(JadeSeason_GetCurrent(), JADE_SPRING);
    ResetBirds();
}

// ------------------------------------------------------------------ Ho-Oh after rain (G13-m)

static void ReadyHoOh(void)
{
    AddBagItem(ITEM_RAINBOW_WING, 1);
    FlagSet(FLAG_JADE_SOAR_AFTER_RAIN);
}

TEST("Soaring Ho-Oh: out after rain with the Rainbow Wing, in any season, ahead of the season's bird (G13-m)")
{
    ResetBirds();
    for (u32 season = 0; season < JADE_SEASON_COUNT; season++)
    {
        SetSeason(season);
        EXPECT_NE(JadeSoar_GetBirdOut(), JADE_SOAR_BIRD_HO_OH);
        FlagSet(FLAG_JADE_SOAR_AFTER_RAIN);
        EXPECT_NE(JadeSoar_GetBirdOut(), JADE_SOAR_BIRD_HO_OH); // no wing
        AddBagItem(ITEM_RAINBOW_WING, 1);
        EXPECT_EQ(JadeSoar_GetBirdOut(), JADE_SOAR_BIRD_HO_OH);
        EXPECT_EQ(JadeSoar_GetBirdSpecies(JADE_SOAR_BIRD_HO_OH), SPECIES_HO_OH);
        FlagClear(FLAG_JADE_SOAR_AFTER_RAIN); // the rain used up: the season's bird again
        EXPECT_NE(JadeSoar_GetBirdOut(), JADE_SOAR_BIRD_HO_OH);
        ResetBirds();
    }
}

TEST("Soaring Ho-Oh: a step in rain readies it, a step in sunshine doesn't (G13-m)")
{
    u32 saved = gWeatherPtr->currWeather;

    ResetBirds();
    gWeatherPtr->currWeather = WEATHER_SUNNY;
    JadeSoar_StepRain();
    EXPECT(!FlagGet(FLAG_JADE_SOAR_AFTER_RAIN));
    gWeatherPtr->currWeather = WEATHER_RAIN;
    JadeTheta_StepLegendReturns(); // the field's step hook
    EXPECT(FlagGet(FLAG_JADE_SOAR_AFTER_RAIN));
    FlagClear(FLAG_JADE_SOAR_AFTER_RAIN);
    gWeatherPtr->currWeather = WEATHER_RAIN_THUNDERSTORM;
    JadeSoar_StepRain();
    EXPECT(FlagGet(FLAG_JADE_SOAR_AFTER_RAIN));
    FlagClear(FLAG_JADE_SOAR_AFTER_RAIN);
    gWeatherPtr->currWeather = WEATHER_DOWNPOUR;
    JadeSoar_StepRain();
    EXPECT(FlagGet(FLAG_JADE_SOAR_AFTER_RAIN));
    gWeatherPtr->currWeather = saved;
    ResetBirds();
}

TEST("Soaring Ho-Oh: the sky over Mt. Pyre is its own Nuzlocke area (G13-m)")
{
    EXPECT_EQ(JadeSoar_GetBirdMapsec(JADE_SOAR_BIRD_HO_OH), MAPSEC_MT_PYRE_SKY);
    EXPECT(MAPSEC_MT_PYRE_SKY < JADE_AREA_BYTES * 8);
    JadeSoar_SetBirdBattle(JADE_SOAR_BIRD_HO_OH);
    EXPECT_EQ(JadeSoar_GetBattleBirdMapsec(), MAPSEC_MT_PYRE_SKY);
    JadeSoar_SetBirdBattle(-1);
}

TEST("Soaring Ho-Oh: defeated, it waits 500 steps and still needs rain; caught, it is done for good (G13-m)")
{
    ResetBirds();
    ReadyHoOh();
    JadeSoar_OnBirdBattleEnd(JADE_SOAR_BIRD_HO_OH, B_OUTCOME_WON);
    EXPECT_NE(JadeSoar_GetBirdOut(), JADE_SOAR_BIRD_HO_OH);
    EXPECT(!JadeSoar_IsBirdDone(SPECIES_HO_OH));
    for (u32 i = 0; i < JADE_SOAR_BIRD_RETURN_STEPS; i++)
        JadeSoar_StepBirdReturns();
    EXPECT(!FlagGet(FLAG_JADE_DEFEATED_HO_OH));
    EXPECT_EQ(JadeSoar_GetBirdOut(), JADE_SOAR_BIRD_HO_OH); // the rain flag still stands here: no flight took it
    FlagClear(FLAG_JADE_SOAR_AFTER_RAIN);
    EXPECT_NE(JadeSoar_GetBirdOut(), JADE_SOAR_BIRD_HO_OH);
    JadeSoar_OnBirdBattleEnd(JADE_SOAR_BIRD_HO_OH, B_OUTCOME_CAUGHT);
    EXPECT(JadeSoar_IsBirdDone(SPECIES_HO_OH));
    FlagSet(FLAG_JADE_SOAR_AFTER_RAIN);
    EXPECT_NE(JadeSoar_GetBirdOut(), JADE_SOAR_BIRD_HO_OH);
    ResetBirds();
}

TEST("Soaring Ho-Oh: a defeat waits apart from a bird's (G13-m)")
{
    ResetBirds();
    JadeSoar_OnBirdBattleEnd(1, B_OUTCOME_WON);
    JadeSoar_OnBirdBattleEnd(JADE_SOAR_BIRD_HO_OH, B_OUTCOME_WON);
    EXPECT(FlagGet(FLAG_JADE_DEFEATED_ZAPDOS));
    EXPECT(FlagGet(FLAG_JADE_DEFEATED_HO_OH));
    for (u32 i = 0; i < JADE_SOAR_BIRD_RETURN_STEPS; i++)
        JadeSoar_StepBirdReturns();
    EXPECT(!FlagGet(FLAG_JADE_DEFEATED_ZAPDOS));
    EXPECT(!FlagGet(FLAG_JADE_DEFEATED_HO_OH));
    ResetBirds();
}
