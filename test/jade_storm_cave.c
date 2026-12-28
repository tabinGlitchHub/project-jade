#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "jade_storm_cave.h"
#include "jade_theta.h"
#include "pokedex.h"
#include "pokemon.h"
#include "script.h"
#include "constants/jade_theta.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "constants/weather.h"

// Project Jade (G19-k §7b): the Forgotten Regis' cave on Route 134: its storms, its mouth and its two Regis.

extern const u8 SlateportPacifidlogCave_EventScript_SetUpRegidrago[];
extern const u8 SlateportPacifidlogCave_EventScript_SetUpRegieleki[];
extern const u8 SlateportPacifidlogCave_OnTransition[];

static void SetCaught(u32 species, bool32 caught)
{
    u32 n = SpeciesToNationalPokedexNum(species) - 1;

    if (caught)
        GetSetPokedexFlag(n + 1, FLAG_SET_CAUGHT);
    else
        gSaveBlock1Ptr->dexCaught[n / 8] &= ~(1 << (n % 8));
}

static void Reset(void)
{
    SetCaught(SPECIES_REGIELEKI, FALSE);
    SetCaught(SPECIES_REGIDRAGO, FALSE);
    FlagClear(FLAG_JADE_HEARD_FORGOTTEN_REGIS);
    FlagClear(FLAG_JADE_STORM_CAVE_FOUND);
    FlagClear(FLAG_JADE_DEFEATED_REGIELEKI);
    FlagClear(FLAG_JADE_DEFEATED_REGIDRAGO);
    FlagClear(FLAG_JADE_NUZLOCKE);
    FlagClear(FLAG_TEMP_11);
    FlagClear(FLAG_TEMP_12);
    VarSet(VAR_JADE_LEGEND_RETURN, 0);
}

TEST("Storm cave: once the braille is read, Route 134's autumn weather is always a thunderstorm, until both Regis are caught")
{
    Reset();
    EXPECT_EQ(JadeStormCave_GetWeather(MAP_ROUTE134, WEATHER_RAIN, JADE_AUTUMN), WEATHER_RAIN); // not heard of yet
    FlagSet(FLAG_JADE_HEARD_FORGOTTEN_REGIS);
    EXPECT_EQ(JadeStormCave_GetWeather(MAP_ROUTE134, WEATHER_RAIN, JADE_AUTUMN), WEATHER_RAIN_THUNDERSTORM);
    EXPECT_EQ(JadeStormCave_GetWeather(MAP_ROUTE134, WEATHER_FOG_HORIZONTAL, JADE_AUTUMN), WEATHER_RAIN_THUNDERSTORM);
    EXPECT_EQ(JadeStormCave_GetWeather(MAP_ROUTE134, WEATHER_SUNNY, JADE_AUTUMN), WEATHER_SUNNY); // the two times in three
    EXPECT_EQ(JadeStormCave_GetWeather(MAP_ROUTE134, WEATHER_RAIN, JADE_SPRING), WEATHER_RAIN); // no storm outside autumn
    EXPECT_EQ(JadeStormCave_GetWeather(MAP_ROUTE134, WEATHER_SNOW, JADE_WINTER), WEATHER_SNOW);
    EXPECT_EQ(JadeStormCave_GetWeather(MAP_ROUTE133, WEATHER_RAIN, JADE_AUTUMN), WEATHER_RAIN); // only Route 134
    SetCaught(SPECIES_REGIELEKI, TRUE);
    EXPECT_EQ(JadeStormCave_GetWeather(MAP_ROUTE134, WEATHER_RAIN, JADE_AUTUMN), WEATHER_RAIN_THUNDERSTORM);
    SetCaught(SPECIES_REGIDRAGO, TRUE);
    EXPECT_EQ(JadeStormCave_GetWeather(MAP_ROUTE134, WEATHER_RAIN, JADE_AUTUMN), WEATHER_RAIN);
    Reset();
}

TEST("Storm cave: in a Nuzlocke run a defeat ends the hunt too")
{
    Reset();
    FlagSet(FLAG_JADE_HEARD_FORGOTTEN_REGIS);
    FlagSet(FLAG_JADE_NUZLOCKE);
    FlagSet(FLAG_JADE_DEFEATED_REGIELEKI);
    FlagSet(FLAG_JADE_DEFEATED_REGIDRAGO);
    EXPECT(!JadeStormCave_IsHuntOn());
    FlagClear(FLAG_JADE_NUZLOCKE); // outside one, only a catch counts
    EXPECT(JadeStormCave_IsHuntOn());
    Reset();
}

TEST("Storm cave: the lightning shows the cave in the first storm after the braille; then every storm opens it")
{
    struct WarpData pos = gSaveBlock1Ptr->location;
    s16 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;
    u8 weather = gSaveBlock1Ptr->weather;

    Reset();
    gSaveBlock1Ptr->pos.x = 30;
    gSaveBlock1Ptr->pos.y = 30;
    gSaveBlock1Ptr->weather = WEATHER_RAIN_THUNDERSTORM;
    EXPECT(!JadeStormCave_IsLightningDue());
    EXPECT(!JadeStormCave_IsMouthOpen());
    FlagSet(FLAG_JADE_HEARD_FORGOTTEN_REGIS);
    EXPECT(JadeStormCave_IsLightningDue());
    EXPECT(!JadeStormCave_IsMouthOpen()); // the scene opens it
    FlagSet(FLAG_JADE_STORM_CAVE_FOUND);
    EXPECT(!JadeStormCave_IsLightningDue());
    EXPECT(JadeStormCave_IsMouthOpen());
    gSaveBlock1Ptr->weather = WEATHER_RAIN;
    EXPECT(!JadeStormCave_IsMouthOpen());
    gSaveBlock1Ptr->pos.x = JADE_STORM_CAVE_MOUTH_X; // just came out after the storm ended
    gSaveBlock1Ptr->pos.y = JADE_STORM_CAVE_MOUTH_Y;
    EXPECT(JadeStormCave_IsMouthOpen());
    gSaveBlock1Ptr->location = pos;
    gSaveBlock1Ptr->pos.x = x;
    gSaveBlock1Ptr->pos.y = y;
    gSaveBlock1Ptr->weather = weather;
    Reset();
}

TEST("Storm cave: Regidrago and Regieleki are at level 70 with their signature moves")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 species, moves[MAX_MON_MOVES];

    PARAMETRIZE { species = SPECIES_REGIDRAGO; moves[0] = MOVE_DRAGON_DANCE; moves[1] = MOVE_THRASH; moves[2] = MOVE_FOCUS_ENERGY; moves[3] = MOVE_DRAGON_ENERGY; }
    PARAMETRIZE { species = SPECIES_REGIELEKI; moves[0] = MOVE_THUNDER_CAGE; moves[1] = MOVE_THRASH; moves[2] = MOVE_LOCK_ON; moves[3] = MOVE_ZAP_CANNON; }

    ZeroEnemyPartyMons();
    RunScriptImmediately(species == SPECIES_REGIDRAGO ? SlateportPacifidlogCave_EventScript_SetUpRegidrago : SlateportPacifidlogCave_EventScript_SetUpRegieleki);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), species);
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 70);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1 + i), moves[i]);
    EXPECT_GT(GetMonData(mon, MON_DATA_HP), 0);
    ZeroEnemyPartyMons();
}

TEST("Storm cave: a defeated Regi is hidden, and back 500 steps later outside a Nuzlocke run")
{
    u32 species, flag, temp;

    PARAMETRIZE { species = SPECIES_REGIDRAGO; flag = FLAG_JADE_DEFEATED_REGIDRAGO; temp = FLAG_TEMP_11; }
    PARAMETRIZE { species = SPECIES_REGIELEKI; flag = FLAG_JADE_DEFEATED_REGIELEKI; temp = FLAG_TEMP_12; }

    Reset();
    FlagSet(flag);
    gSpecialVar_0x8004 = species;
    JadeTheta_OnLegendDefeated();
    RunScriptImmediately(SlateportPacifidlogCave_OnTransition);
    EXPECT(FlagGet(temp));
    for (u32 i = 0; i < JADE_LEGEND_RETURN_STEPS; i++)
        JadeTheta_StepLegendReturns();
    EXPECT(!FlagGet(flag));
    FlagClear(temp);
    RunScriptImmediately(SlateportPacifidlogCave_OnTransition);
    EXPECT(!FlagGet(temp));
    Reset();
}
