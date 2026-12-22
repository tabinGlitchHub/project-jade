#include "global.h"
#include "battle.h"
#include "battle_util.h"
#include "event_data.h"
#include "item_use.h"
#include "jade_nuzlocke.h"
#include "jade_rogue.h"
#include "pokemon.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/region_map_sections.h"

// Project Jade, goal 10 (G10-a): the rogue Zorua story, part 1. The scenes show messages and move objects,
// which the immediate script context can't run, so these tests cover the stage rules: the hidden TM pocket,
// which cutscene Pokémon each Petalburg Woods stage shows, and the chase battle's catch and Nuzlocke rules.
// The battle itself (HP floor, flee) is tested in test/battle/jade_rogue.c.

TEST("Rogue Zorua: the TM pocket is hidden from the theft on Route 102 until the TM case is back (G10-a)")
{
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NONE);
    EXPECT(!JadeRogue_IsTmCaseStolen());
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STOLEN);
    EXPECT(JadeRogue_IsTmCaseStolen());
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_PETALBURG);
    EXPECT(JadeRogue_IsTmCaseStolen());
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_WOODS);
    EXPECT(JadeRogue_IsTmCaseStolen());
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_RETURNED);
    EXPECT(!JadeRogue_IsTmCaseStolen());
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NONE);
}

TEST("Rogue Zorua: Petalburg Woods shows the running Mew after Petalburg, the waiting Mew while it has the case (G10-a)")
{
    u32 stage = 0;

    PARAMETRIZE { stage = JADE_ROGUE_NONE; }
    PARAMETRIZE { stage = JADE_ROGUE_STOLEN; }
    PARAMETRIZE { stage = JADE_ROGUE_PETALBURG; }
    PARAMETRIZE { stage = JADE_ROGUE_WOODS; }
    PARAMETRIZE { stage = JADE_ROGUE_RETURNED; }

    VarSet(VAR_JADE_ROGUE_ZORUA, stage);
    FlagClear(FLAG_TEMP_1D);
    FlagClear(FLAG_TEMP_1E);
    FlagClear(FLAG_TEMP_1F);
    RUN_OVERWORLD_SCRIPT(call JadeRogue_EventScript_WoodsSetup;);

    // A set flag hides the object: 1D the Mew at 20,34, 1E the Mew at 38,35, 1F the Zorua (only ever added).
    EXPECT_EQ(FlagGet(FLAG_TEMP_1D), stage != JADE_ROGUE_PETALBURG);
    EXPECT_EQ(FlagGet(FLAG_TEMP_1E), stage == JADE_ROGUE_NONE || stage == JADE_ROGUE_RETURNED);
    EXPECT(FlagGet(FLAG_TEMP_1F));
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NONE);
}

TEST("Rogue Zorua: the cutscene Mew on Route 102 and in Petalburg is hidden until the scene adds it (G10-a)")
{
    FlagClear(FLAG_TEMP_1D);
    RUN_OVERWORLD_SCRIPT(call JadeRogue_EventScript_Route102Setup;);
    EXPECT(FlagGet(FLAG_TEMP_1D));
    FlagClear(FLAG_TEMP_1D);
    RUN_OVERWORLD_SCRIPT(call JadeRogue_EventScript_PetalburgSetup;);
    EXPECT(FlagGet(FLAG_TEMP_1D));
}

TEST("Rogue Zorua: a chase battle can't be caught in and doesn't use up the area's Nuzlocke encounter (G10-a)")
{
    u32 savedMapsec = gMapHeader.regionMapSectionId;

    EXPECT_EQ(WE_FLAG_NO_CATCHING, FLAG_JADE_NO_CATCHING); // the chase script sets both (G12)
    FlagSet(FLAG_JADE_NUZLOCKE);
    FlagSet(FLAG_SYS_POKEDEX_GET);
    gMapHeader.regionMapSectionId = MAPSEC_PETALBURG_WOODS;
    CreateMon(&gParties[B_TRAINER_OPPONENT_A][0], SPECIES_ZORUA, 8, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    gBattleTypeFlags = 0;

    FlagSet(FLAG_JADE_CHASE_BATTLE);
    FlagSet(FLAG_JADE_NO_CATCHING);
    EXPECT(JadeRogue_IsChaseBattle());
    JadeNuzlocke_OnBattleStart();
    EXPECT(!JadeNuzlocke_IsAreaUsed(MAPSEC_PETALBURG_WOODS));
    EXPECT(!CanThrowBall());

    FlagClear(FLAG_JADE_CHASE_BATTLE);
    FlagClear(FLAG_JADE_NO_CATCHING);
    EXPECT(!JadeRogue_IsChaseBattle());
    JadeNuzlocke_OnBattleStart(); // the next wild battle there is the area's first encounter
    EXPECT(JadeNuzlocke_IsAreaUsed(MAPSEC_PETALBURG_WOODS));

    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    FlagSet(FLAG_JADE_CHASE_BATTLE);
    EXPECT(!JadeRogue_IsChaseBattle()); // never a trainer battle
    FlagClear(FLAG_JADE_CHASE_BATTLE);
    gBattleTypeFlags = 0;
    gMapHeader.regionMapSectionId = savedMapsec;
}

TEST("Rogue Zorua: the Zorua family is enabled (G10-a)")
{
    EXPECT(IsSpeciesEnabled(SPECIES_ZORUA));
    EXPECT(IsSpeciesEnabled(SPECIES_ZOROARK));
}

TEST("Rogue Zorua meeting 2: Granite Cave hides the spoon ball until Zorua drops it, and the cutscene Pokemon always (G10-d)")
{
    u32 stage = 0;

    PARAMETRIZE { stage = JADE_ROGUE_WOODS; }
    PARAMETRIZE { stage = JADE_ROGUE_RETURNED; }
    PARAMETRIZE { stage = JADE_ROGUE_SPOON; }
    PARAMETRIZE { stage = JADE_ROGUE_KADABRA; }

    VarSet(VAR_JADE_ROGUE_ZORUA, stage);
    FlagClear(FLAG_TEMP_11);
    FlagClear(FLAG_TEMP_12);
    FlagClear(FLAG_JADE_GRANITE_SPOON);
    RUN_OVERWORLD_SCRIPT(call JadeRogue_EventScript_GraniteSetup;);

    // 11: the Zorua on 1F and the Kadabra on B1F; 12: the Zorua on B1F. Both only ever added by the scenes.
    EXPECT(FlagGet(FLAG_TEMP_11));
    EXPECT(FlagGet(FLAG_TEMP_12));
    // Before the drop the ball is hidden; after it, the flag only says whether it was taken, so it's left alone.
    EXPECT_EQ(FlagGet(FLAG_JADE_GRANITE_SPOON), stage < JADE_ROGUE_SPOON);
    FlagClear(FLAG_JADE_GRANITE_SPOON);
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NONE);
}

TEST("Rogue Zorua meeting 2: a spoon that was picked up stays picked up (G10-d)")
{
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_SPOON);
    FlagSet(FLAG_JADE_GRANITE_SPOON);
    RUN_OVERWORLD_SCRIPT(call JadeRogue_EventScript_GraniteSetup;);
    EXPECT(FlagGet(FLAG_JADE_GRANITE_SPOON));
    FlagClear(FLAG_JADE_GRANITE_SPOON);
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NONE);
}

TEST("Rogue Zorua meeting 3: Slateport arms the pier scene at stage KADABRA once the Devon Parts are delivered (G10-e)")
{
    u32 stage = 0, delivered = 0;
    PARAMETRIZE { stage = JADE_ROGUE_SPOON;   delivered = TRUE; }
    PARAMETRIZE { stage = JADE_ROGUE_KADABRA; delivered = FALSE; }
    PARAMETRIZE { stage = JADE_ROGUE_KADABRA; delivered = TRUE; }
    PARAMETRIZE { stage = JADE_ROGUE_NET;     delivered = TRUE; }
    VarSet(VAR_JADE_ROGUE_ZORUA, stage);
    if (delivered)
        FlagSet(FLAG_DELIVERED_DEVON_GOODS);
    else
        FlagClear(FLAG_DELIVERED_DEVON_GOODS);
    VarSet(VAR_TEMP_8, 0);
    FlagClear(FLAG_TEMP_19);
    gSaveBlock1Ptr->pos.x = 30; // below the museum door, not the pier
    gSaveBlock1Ptr->pos.y = 27;
    RUN_OVERWORLD_SCRIPT(call JadeRogue_EventScript_SlateportSetup;);

    EXPECT_EQ(VarGet(VAR_TEMP_8), stage == JADE_ROGUE_KADABRA && delivered);
    // Off the pier the grunt, Tentacool, Zorua and Wingull all stay hidden.
    EXPECT(FlagGet(FLAG_TEMP_1A));
    EXPECT(FlagGet(FLAG_TEMP_1B));
    EXPECT(FlagGet(FLAG_TEMP_1C));
    EXPECT(!FlagGet(FLAG_TEMP_19)); // the pier's own sailor stays
    FlagClear(FLAG_DELIVERED_DEVON_GOODS);
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NONE);
}

TEST("Rogue Zorua meeting 3: loading in on the pier tile shows the scene, not the Wingull, and hides the pier sailor (G10-e)")
{
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_KADABRA);
    FlagSet(FLAG_DELIVERED_DEVON_GOODS);
    FlagClear(FLAG_TEMP_19);
    gSaveBlock1Ptr->pos.x = 32;
    gSaveBlock1Ptr->pos.y = 40;
    RUN_OVERWORLD_SCRIPT(call JadeRogue_EventScript_SlateportSetup;);

    EXPECT_EQ(VarGet(VAR_TEMP_8), 1);
    EXPECT(FlagGet(FLAG_TEMP_1A));
    EXPECT(!FlagGet(FLAG_TEMP_1B));
    EXPECT(!FlagGet(FLAG_TEMP_1C));
    EXPECT(FlagGet(FLAG_TEMP_19)); // the pier's own sailor steps aside for the scene's
    FlagClear(FLAG_DELIVERED_DEVON_GOODS);
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NONE);
}

void Overworld_ResetBattleFlagsAndVars(void); // src/overworld.c, no header

TEST("Rogue Zorua meeting 3: VAR_JADE_NO_BAG_USE closes the Bag in a wild battle, and a whiteout clears it (G10-e)")
{
    gBattleTypeFlags = 0; // a wild battle
    VarSet(VAR_JADE_NO_BAG_USE, NO_BAG_IN_BATTLE);
    EXPECT(!IsAllowedToUseBag());
    FlagSet(FLAG_JADE_NO_CATCHING);
    FlagSet(FLAG_JADE_NO_RUNNING);
    Overworld_ResetBattleFlagsAndVars(); // the whiteout after a lost pier battle
    EXPECT_EQ(VarGet(VAR_JADE_NO_BAG_USE), 0);
    EXPECT(!FlagGet(FLAG_JADE_NO_CATCHING));
    EXPECT(!FlagGet(FLAG_JADE_NO_RUNNING));
    EXPECT(IsAllowedToUseBag());
}

TEST("Rogue Zorua meeting 4: Meteor Falls shows the second Cozmo at stage NET after the Magma scene, Zorua after the vision (G10-f)")
{
    u32 stage = 0, sceneDone = 0;
    PARAMETRIZE { stage = JADE_ROGUE_KADABRA; sceneDone = TRUE; }
    PARAMETRIZE { stage = JADE_ROGUE_NET;     sceneDone = FALSE; }
    PARAMETRIZE { stage = JADE_ROGUE_NET;     sceneDone = TRUE; }
    PARAMETRIZE { stage = JADE_ROGUE_VISION;  sceneDone = TRUE; }
    PARAMETRIZE { stage = JADE_ROGUE_STAR;    sceneDone = TRUE; }
    VarSet(VAR_JADE_ROGUE_ZORUA, stage);
    VarSet(VAR_METEOR_FALLS_STATE, sceneDone);
    FlagClear(FLAG_TEMP_11);
    FlagClear(FLAG_TEMP_12);
    FlagClear(FLAG_JADE_METEOR_STAR_PIECE);
    RUN_OVERWORLD_SCRIPT(call JadeRogue_EventScript_MeteorSetup;);

    EXPECT_EQ(FlagGet(FLAG_TEMP_11), !(stage == JADE_ROGUE_NET && sceneDone)); // the fake Cozmo
    EXPECT_EQ(FlagGet(FLAG_TEMP_12), stage != JADE_ROGUE_VISION); // Zorua: back from the vision, the illusion is gone
    // Before Zorua leaves it the ball is hidden; after, the flag only says whether it was picked up.
    EXPECT_EQ(FlagGet(FLAG_JADE_METEOR_STAR_PIECE), stage < JADE_ROGUE_STAR);
    VarSet(VAR_METEOR_FALLS_STATE, 0);
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NONE);
}

TEST("Rogue Zorua meeting 4: a Star Piece that was picked up stays picked up (G10-f)")
{
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STAR);
    FlagSet(FLAG_JADE_METEOR_STAR_PIECE);
    RUN_OVERWORLD_SCRIPT(call JadeRogue_EventScript_MeteorSetup;);
    EXPECT(FlagGet(FLAG_JADE_METEOR_STAR_PIECE));
    FlagClear(FLAG_JADE_METEOR_STAR_PIECE);
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NONE);
}

TEST("Rogue Zorua meeting 4: Sky Pillar's summit hides the vision's streak, and the follower only during the vision (G10-f)")
{
    u32 stage = 0;
    PARAMETRIZE { stage = JADE_ROGUE_NET; }
    PARAMETRIZE { stage = JADE_ROGUE_VISION; }
    PARAMETRIZE { stage = JADE_ROGUE_STAR; }
    VarSet(VAR_JADE_ROGUE_ZORUA, stage);
    FlagClear(FLAG_TEMP_11);
    FlagClear(FLAG_TEMP_HIDE_FOLLOWER);
    RUN_OVERWORLD_SCRIPT(call JadeRogue_EventScript_SkyPillarSetup;);
    EXPECT(FlagGet(FLAG_TEMP_11));
    EXPECT_EQ(FlagGet(FLAG_TEMP_HIDE_FOLLOWER), stage == JADE_ROGUE_VISION);
    FlagClear(FLAG_TEMP_HIDE_FOLLOWER);
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NONE);
}

TEST("Rogue Zorua meeting 5: the Weather Institute's 2F arms the fake Shelly at stage NET or STAR while Aqua is in (G10-g)")
{
    u32 stage = 0, aquaGone = 0;
    PARAMETRIZE { stage = JADE_ROGUE_KADABRA; aquaGone = FALSE; }
    PARAMETRIZE { stage = JADE_ROGUE_NET;     aquaGone = FALSE; }
    PARAMETRIZE { stage = JADE_ROGUE_STAR;    aquaGone = FALSE; }
    PARAMETRIZE { stage = JADE_ROGUE_SHELLY;  aquaGone = FALSE; }
    PARAMETRIZE { stage = JADE_ROGUE_STAR;    aquaGone = TRUE; }
    PARAMETRIZE { stage = JADE_ROGUE_SHELLY;  aquaGone = TRUE; }
    VarSet(VAR_JADE_ROGUE_ZORUA, stage);
    if (aquaGone)
    {
        FlagSet(FLAG_HIDE_ROUTE_119_TEAM_AQUA);
        VarSet(VAR_WEATHER_INSTITUTE_STATE, 1);
    }
    VarSet(VAR_TEMP_8, 0);
    FlagClear(FLAG_TEMP_11);
    FlagClear(FLAG_TEMP_12);
    FlagClear(FLAG_TEMP_13);
    RUN_OVERWORLD_SCRIPT(call JadeRogue_EventScript_WeatherSetup;);

    EXPECT(FlagGet(FLAG_TEMP_11)); // the fake Shelly and Zorua show only when the scene adds them
    EXPECT(FlagGet(FLAG_TEMP_12));
    // The two grunts by the stairs: gone with the rest of Aqua, or for good once the fake sent them off.
    EXPECT_EQ(FlagGet(FLAG_TEMP_13), aquaGone || stage == JADE_ROGUE_SHELLY);
    EXPECT_EQ(VarGet(VAR_TEMP_8), !aquaGone && (stage == JADE_ROGUE_NET || stage == JADE_ROGUE_STAR));
    FlagClear(FLAG_HIDE_ROUTE_119_TEAM_AQUA);
    VarSet(VAR_WEATHER_INSTITUTE_STATE, 0);
    VarSet(VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NONE);
}
