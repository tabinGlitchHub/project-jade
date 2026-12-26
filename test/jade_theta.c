#include "global.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "event_data.h"
#include "fieldmap.h"
#include "item.h"
#include "item_icon.h"
#include "difficulty.h"
#include "jade_rogue.h"
#include "jade_theta.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "constants/difficulty.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/jade_theta.h"
#include "constants/map_types.h"
#include "constants/moves.h"
#include "constants/region_map_sections.h"
#include "constants/vars.h"

// Project Jade (G10-k): the post-game Theta chapter (jade/docs/design/THETA_CHAPTER.md, flow 97): the story var's
// step-counted calls, the key items, the scenes' setup scripts, quest 4's legends.

static void ResetThetaState(void)
{
    VarSet(VAR_JADE_THETA, JADE_THETA_NONE);
    VarSet(VAR_JADE_THETA_STEPS, 0);
    FlagClear(FLAG_SYS_GAME_CLEAR);
}

TEST("Theta chapter: Prof. Cozmo calls 300 steps after the Hall of Fame, wherever the player is (G10-k)")
{
    u32 savedType = gMapHeader.mapType;
    u32 i;

    ResetThetaState();
    gMapHeader.mapType = MAP_TYPE_ROUTE;
    for (i = 0; i < 1000; i++)
        EXPECT(JadeTheta_GetStepScript() == NULL); // not champion yet: no call, no steps counted
    EXPECT_EQ(VarGet(VAR_JADE_THETA_STEPS), 0);

    FlagSet(FLAG_SYS_GAME_CLEAR);
    for (i = 0; i < JADE_THETA_COZMO_CALL_STEPS - 1; i++)
        EXPECT(JadeTheta_GetStepScript() == NULL);
    // Quest calls ring anywhere, a cave included (user, 2026-12-24); only the League's challenger call waits.
    gMapHeader.mapType = MAP_TYPE_UNDERGROUND;
    EXPECT(JadeTheta_GetStepScript() == JadeTheta_EventScript_CozmoCall);
    EXPECT_EQ(VarGet(VAR_JADE_THETA_STEPS), 0);

    gMapHeader.mapType = savedType;
    ResetThetaState();
}

TEST("Theta chapter: the Space Center calls 500 steps after taking the sample, and no other stage calls (G10-k)")
{
    u32 savedType = gMapHeader.mapType;
    u32 i, stage;

    ResetThetaState();
    FlagSet(FLAG_SYS_GAME_CLEAR);
    gMapHeader.mapType = MAP_TYPE_ROUTE;
    for (stage = JADE_THETA_CALLED; stage <= JADE_THETA_RAYQUAZA_DONE; stage++)
    {
        if (stage == JADE_THETA_ANALYSING)
            continue;
        VarSet(VAR_JADE_THETA, stage);
        VarSet(VAR_JADE_THETA_STEPS, 0);
        for (i = 0; i < JADE_THETA_SPACE_CENTER_CALL_STEPS + 10; i++)
            EXPECT(JadeTheta_GetStepScript() == NULL);
    }

    VarSet(VAR_JADE_THETA, JADE_THETA_ANALYSING);
    VarSet(VAR_JADE_THETA_STEPS, 0);
    gMapHeader.mapType = MAP_TYPE_INDOOR;
    for (i = 0; i < JADE_THETA_SPACE_CENTER_CALL_STEPS - 1; i++)
        EXPECT(JadeTheta_GetStepScript() == NULL);
    EXPECT(JadeTheta_GetStepScript() == JadeTheta_EventScript_SpaceCenterCall);

    gMapHeader.mapType = savedType;
    ResetThetaState();
}

TEST("Theta chapter: the Meteor Sample and the Space Suit are key items with their own icons (G10-k)")
{
    EXPECT_EQ(GetItemPocket(ITEM_METEOR_SAMPLE), POCKET_KEY_ITEMS);
    EXPECT_EQ(GetItemPocket(ITEM_SPACE_SUIT), POCKET_KEY_ITEMS);
    EXPECT_EQ(GetItemImportance(ITEM_METEOR_SAMPLE), 1);
    EXPECT_EQ(GetItemImportance(ITEM_SPACE_SUIT), 1);
    EXPECT(GetItemIconPic(ITEM_METEOR_SAMPLE) != GetItemIconPic(ITEM_COSMIC_RUNE));
    EXPECT(GetItemIconPic(ITEM_SPACE_SUIT) != GetItemIconPic(ITEM_METEOR_SAMPLE));
    EXPECT_LE(ITEMS_COUNT, 1023);
}

TEST("Theta chapter: Cozmo and his wife wait in Meteor Falls from the call until the sample leaves (G10-k)")
{
    u32 stage = 0;

    for (stage = JADE_THETA_NONE; stage <= JADE_THETA_RAYQUAZA_DONE; stage++)
    {
        VarSet(VAR_JADE_THETA, stage);
        FlagClear(FLAG_TEMP_13);
        FlagClear(FLAG_TEMP_14);
        RUN_OVERWORLD_SCRIPT(call JadeTheta_EventScript_MeteorSetup;);
        // A set flag hides the object: 13 Cozmo, 14 his wife.
        EXPECT_EQ(FlagGet(FLAG_TEMP_13), stage < JADE_THETA_CALLED || stage > JADE_THETA_DELIVER);
        EXPECT_EQ(FlagGet(FLAG_TEMP_14), stage < JADE_THETA_CALLED || stage > JADE_THETA_DELIVER);
    }
    VarSet(VAR_JADE_THETA, JADE_THETA_NONE);
}

TEST("Theta chapter: the den shows the Shelgon while it is asked for, then the sample until it is picked up (G10-k)")
{
    u32 stage = 0;

    for (stage = JADE_THETA_NONE; stage <= JADE_THETA_RAYQUAZA_DONE; stage++)
    {
        VarSet(VAR_JADE_THETA, stage);
        FlagClear(FLAG_TEMP_11);
        FlagClear(FLAG_TEMP_12);
        RUN_OVERWORLD_SCRIPT(call JadeTheta_EventScript_DenSetup;);
        // 11 the Shelgon, 12 the sample's ball.
        EXPECT_EQ(FlagGet(FLAG_TEMP_11), stage != JADE_THETA_FETCH);
        EXPECT_EQ(FlagGet(FLAG_TEMP_12), stage != JADE_THETA_DEN_CLEAR);
    }

    VarSet(VAR_JADE_THETA, JADE_THETA_DEN_CLEAR);
    AddBagItem(ITEM_METEOR_SAMPLE, 1);
    FlagClear(FLAG_TEMP_12);
    RUN_OVERWORLD_SCRIPT(call JadeTheta_EventScript_DenSetup;);
    EXPECT(FlagGet(FLAG_TEMP_12)); // already picked up
    RemoveBagItem(ITEM_METEOR_SAMPLE, 1);
    VarSet(VAR_JADE_THETA, JADE_THETA_NONE);
}

TEST("Theta chapter: the Space Center's Director waits from the errand on, the briefing staff only at the urgent call (G10-k)")
{
    u32 stage = 0, flag = 0;

    for (stage = JADE_THETA_NONE; stage <= JADE_THETA_RAYQUAZA_DONE; stage++)
    {
        VarSet(VAR_JADE_THETA, stage);
        for (flag = FLAG_TEMP_11; flag <= FLAG_TEMP_17; flag++)
            FlagClear(flag);
        RUN_OVERWORLD_SCRIPT(call JadeTheta_EventScript_SpaceCenterSetup;);
        // 11 the Director; 12, 13 the staff; 14 Cozmo; 15 the disguised scientist; 16, 17 Zinnia and Whismur.
        EXPECT_EQ(FlagGet(FLAG_TEMP_11), stage < JADE_THETA_DELIVER);
        for (flag = FLAG_TEMP_12; flag <= FLAG_TEMP_15; flag++)
            EXPECT_EQ(FlagGet(flag), stage != JADE_THETA_URGENT);
        EXPECT(FlagGet(FLAG_TEMP_16)); // only the briefing adds them
        EXPECT(FlagGet(FLAG_TEMP_17));
    }
    VarSet(VAR_JADE_THETA, JADE_THETA_NONE);
}

TEST("Theta chapter: Zinnia and Whismur wait on Sky Pillar's summit from the briefing until the ride, by Rayquaza (G10-k)")
{
    u32 stage = 0;

    for (stage = JADE_THETA_NONE; stage < JADE_THETA_DONE; stage++) // from DONE on: quest 4 (below)
    {
        bool32 there = (stage == JADE_THETA_TO_PILLAR || stage == JADE_THETA_PROVEN);

        VarSet(VAR_JADE_THETA, stage);
        FlagClear(FLAG_TEMP_15);
        FlagClear(FLAG_TEMP_16);
        FlagClear(FLAG_TEMP_17);
        FlagClear(FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL);
        FlagSet(FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA);
        RUN_OVERWORLD_SCRIPT(call JadeTheta_EventScript_SummitFlags;);
        // 15 Zinnia, 16 Whismur; the sleeping Rayquaza (not vanilla's battle one) is shown while they are there.
        EXPECT_EQ(FlagGet(FLAG_TEMP_15), !there);
        EXPECT_EQ(FlagGet(FLAG_TEMP_16), !there);
        EXPECT(FlagGet(FLAG_TEMP_17));      // T5's ride: only the take-off shows it
        EXPECT_EQ(FlagGet(FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL), there);
        EXPECT_EQ(FlagGet(FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA), !there);
    }
    VarSet(VAR_JADE_THETA, JADE_THETA_NONE);
}

TEST("Theta chapter: the den's Shelgon is Lv55, 61 on Hard and 66 on Radical (G10-k)")
{
    SetCurrentDifficultyLevel(DIFFICULTY_EASY);
    EXPECT_EQ(JadeTheta_ShelgonLevel(), 55);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    EXPECT_EQ(JadeTheta_ShelgonLevel(), 55);
    SetCurrentDifficultyLevel(DIFFICULTY_HARD);
    EXPECT_EQ(JadeTheta_ShelgonLevel(), 61);
    SetCurrentDifficultyLevel(DIFFICULTY_RADICAL);
    EXPECT_EQ(JadeTheta_ShelgonLevel(), 66);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

static void SetCaught(u32 species, bool32 caught)
{
    u32 n = SpeciesToNationalPokedexNum(species) - 1;

    if (caught)
        GetSetPokedexFlag(n + 1, FLAG_SET_CAUGHT);
    else
        gSaveBlock1Ptr->dexCaught[n / 8] &= ~(1 << (n % 8));
}

static void ResetLegends(void)
{
    SetCaught(SPECIES_KYOGRE, FALSE);
    SetCaught(SPECIES_GROUDON, FALSE);
    FlagClear(FLAG_DEFEATED_KYOGRE);
    FlagClear(FLAG_DEFEATED_GROUDON);
    FlagClear(FLAG_DEFEATED_RAYQUAZA);
    FlagClear(FLAG_JADE_NUZLOCKE);
    VarSet(VAR_JADE_LEGEND_RETURN, 0);
    ResetThetaState();
}

TEST("Theta chapter: outside a Nuzlocke run a defeated Kyogre, Groudon or Rayquaza returns 500 steps later (G10-k)")
{
    u32 i;

    ResetLegends();
    FlagSet(FLAG_DEFEATED_KYOGRE);
    gSpecialVar_0x8004 = SPECIES_KYOGRE;
    JadeTheta_OnLegendDefeated();
    for (i = 0; i < 300; i++)
        JadeTheta_StepLegendReturns();
    FlagSet(FLAG_DEFEATED_RAYQUAZA); // a second defeat starts the count again for both
    gSpecialVar_0x8004 = SPECIES_RAYQUAZA;
    JadeTheta_OnLegendDefeated();
    for (i = 0; i < JADE_LEGEND_RETURN_STEPS - 1; i++)
        JadeTheta_StepLegendReturns();
    EXPECT(FlagGet(FLAG_DEFEATED_KYOGRE));
    EXPECT(FlagGet(FLAG_DEFEATED_RAYQUAZA));
    JadeTheta_StepLegendReturns();
    EXPECT(!FlagGet(FLAG_DEFEATED_KYOGRE));
    EXPECT(!FlagGet(FLAG_DEFEATED_RAYQUAZA));
    EXPECT_EQ(VarGet(VAR_JADE_LEGEND_RETURN), 0);
    ResetLegends();
}

TEST("Theta chapter: in a Nuzlocke run a defeated legend stays gone and counts as done (G10-k)")
{
    u32 i;

    ResetLegends();
    FlagSet(FLAG_JADE_NUZLOCKE);
    FlagSet(FLAG_DEFEATED_GROUDON);
    gSpecialVar_0x8004 = SPECIES_GROUDON;
    JadeTheta_OnLegendDefeated();
    for (i = 0; i < JADE_LEGEND_RETURN_STEPS + 10; i++)
        JadeTheta_StepLegendReturns();
    EXPECT(FlagGet(FLAG_DEFEATED_GROUDON));
    EXPECT(JadeTheta_IsLegendDone(SPECIES_GROUDON));
    FlagClear(FLAG_JADE_NUZLOCKE);
    EXPECT(!JadeTheta_IsLegendDone(SPECIES_GROUDON)); // outside a Nuzlocke only a catch counts
    ResetLegends();
}

TEST("Theta chapter: the distant roar comes on the first step after the chapter once Kyogre and Groudon are caught (G10-k)")
{
    ResetLegends();
    FlagSet(FLAG_SYS_GAME_CLEAR);
    VarSet(VAR_JADE_THETA, JADE_THETA_DONE);
    SetCaught(SPECIES_KYOGRE, TRUE);
    EXPECT(JadeTheta_GetStepScript() == NULL);
    SetCaught(SPECIES_GROUDON, TRUE);
    EXPECT(JadeTheta_GetStepScript() == JadeTheta_EventScript_DistantRoar);
    VarSet(VAR_JADE_THETA, JADE_THETA_PROVEN); // not before the chapter is over
    EXPECT(JadeTheta_GetStepScript() == NULL);
    ResetLegends();
}

TEST("Theta chapter: after the chapter the summit is empty, but for quest 4's Rayquaza until it is defeated (G10-k)")
{
    u32 stage = 0;

    ResetLegends();
    for (stage = JADE_THETA_DONE; stage <= JADE_THETA_RAYQUAZA_DONE; stage++)
    {
        VarSet(VAR_JADE_THETA, stage);
        FlagClear(FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA);
        FlagClear(FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL);
        RUN_OVERWORLD_SCRIPT(call JadeTheta_EventScript_SummitFlags;);
        EXPECT(FlagGet(FLAG_TEMP_15));
        EXPECT(FlagGet(FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA));
        EXPECT_EQ(FlagGet(FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL), stage != JADE_THETA_ROAR);
    }
    VarSet(VAR_JADE_THETA, JADE_THETA_ROAR);
    FlagSet(FLAG_DEFEATED_RAYQUAZA);
    RUN_OVERWORLD_SCRIPT(call JadeTheta_EventScript_SummitFlags;);
    EXPECT(FlagGet(FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL));
    ResetLegends();
}

TEST("Theta chapter: Birth Island's Deoxys puzzle shows only once quest 4's Rayquaza is caught (G10-k)")
{
    u32 stage = 0;

    FlagClear(FLAG_DEFEATED_DEOXYS);
    for (stage = JADE_THETA_NONE; stage <= JADE_THETA_RAYQUAZA_DONE; stage++)
    {
        VarSet(VAR_JADE_THETA, stage);
        FlagSet(FLAG_HIDE_BIRTH_ISLAND_DEOXYS_TRIANGLE);
        FlagClear(FLAG_HIDE_DEOXYS);
        RUN_OVERWORLD_SCRIPT(call BirthIsland_Exterior_EventScript_TryShowDeoxysPuzzle;);
        EXPECT_EQ(FlagGet(FLAG_HIDE_BIRTH_ISLAND_DEOXYS_TRIANGLE), stage != JADE_THETA_RAYQUAZA_DONE);
    }
    VarSet(VAR_JADE_THETA, JADE_THETA_NONE);
}

TEST("Theta chapter: Rayquaza joins as the lent lead, Lv70 with its four moves, and leaves the party as it was (G10-k, T5)")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    FlagClear(FLAG_JADE_NUZLOCKE);
    ZeroPlayerPartyMons();
    CreateMon(&party[0], SPECIES_METAGROSS, 75, 1, OTID_STRUCT_PLAYER_ID);
    CreateMon(&party[1], SPECIES_SALAMENCE, 75, 2, OTID_STRUCT_PLAYER_ID);
    CreateMon(&party[2], SPECIES_SWAMPERT, 75, 3, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();

    JadeTheta_RayquazaJoins();
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], 4);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_RAYQUAZA);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_LEVEL), JADE_THETA_RAYQUAZA_LEVEL);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_MOVE1), MOVE_DRAGON_ASCENT);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_MOVE2), MOVE_DRAGON_DANCE);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_MOVE3), MOVE_DRAGON_RUSH);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_MOVE4), MOVE_EXTREME_SPEED);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_ATK_IV), MAX_PER_STAT_IVS);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPEED_IV), MAX_PER_STAT_IVS);
    EXPECT(JadeTheta_IsLentRayquaza(&party[0]));
    EXPECT(JadeRogue_IsPartnerMon(&party[0]));      // its faint is no Nuzlocke death; it doesn't evolve
    EXPECT_EQ(GetMonData(&party[1], MON_DATA_SPECIES), SPECIES_METAGROSS);
    EXPECT_EQ(GetMonData(&party[3], MON_DATA_SPECIES), SPECIES_SWAMPERT);

    // It stays through battles (Deoxys's, and a loss's replay), unlike meeting 6's Zorua.
    JadeRogue_EndPartnerBattle();
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_RAYQUAZA);
    EXPECT(JadeTheta_IsLentRayquaza(&party[0]));

    JadeTheta_RayquazaLeaves();
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], 3);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_METAGROSS);
    EXPECT_EQ(GetMonData(&party[2], MON_DATA_SPECIES), SPECIES_SWAMPERT);
    EXPECT_EQ(GetMonData(&party[3], MON_DATA_SPECIES), SPECIES_NONE);
    for (u32 i = 0; i < PARTY_SIZE; i++)
        EXPECT(!JadeRogue_IsPartnerMon(&party[i]));
}

TEST("Theta chapter: with a full party, the Pokémon the player picks goes to the PC for good (G10-k, T5)")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    u32 i, personality;

    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    for (i = 0; i < PARTY_SIZE; i++)
        CreateMon(&party[i], SPECIES_ZIGZAGOON + i, 50, i + 1, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    personality = GetMonData(&party[2], MON_DATA_PERSONALITY);

    JadeTheta_RayquazaJoins();                      // no room: nothing happens
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_ZIGZAGOON);

    gSpecialVar_0x8004 = 2;
    JadeTheta_SendChosenMonToPC();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], PARTY_SIZE - 1);
    EXPECT_EQ(GetMonData(&party[2], MON_DATA_SPECIES), SPECIES_ZIGZAGOON + 3);
    EXPECT_EQ(GetBoxMonDataAt(gSpecialVar_MonBoxId, gSpecialVar_MonBoxPos, MON_DATA_PERSONALITY), personality);

    JadeTheta_RayquazaJoins();
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_RAYQUAZA);
    JadeTheta_RayquazaLeaves();
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], PARTY_SIZE - 1);  // the one in the PC stays there

    gSpecialVar_0x8004 = PARTY_SIZE;               // cancelled: nothing moves
    JadeTheta_SendChosenMonToPC();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], PARTY_SIZE - 1);
}

TEST("Theta chapter: Theta-Deoxys is Lv70, 77 on Hard and 84 on Radical, holds the rune, has its four moves and 4+ perfect IVs (G10-k, T7)")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 difficulty = DIFFICULTY_NORMAL, level = 0, perfect = 0;

    PARAMETRIZE { difficulty = DIFFICULTY_EASY;    level = 70; }
    PARAMETRIZE { difficulty = DIFFICULTY_NORMAL;  level = 70; }
    PARAMETRIZE { difficulty = DIFFICULTY_HARD;    level = 77; }
    PARAMETRIZE { difficulty = DIFFICULTY_RADICAL; level = 84; }

    SetCurrentDifficultyLevel(difficulty);
    JadeTheta_CreateDeoxys();
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_DEOXYS_THETA);
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), level);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM), ITEM_COSMIC_RUNE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), MOVE_PSYCHO_BOOST);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE2), MOVE_COSMIC_POWER);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE3), MOVE_RECOVER);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE4), MOVE_GIGA_IMPACT);
    for (u32 i = 0; i < NUM_STATS; i++)
        perfect += GetMonData(mon, MON_DATA_HP_IV + i) == MAX_PER_STAT_IVS;
    EXPECT_GE(perfect, 4);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP));
}

TEST("Theta chapter: the lent Rayquaza turns Mega for the battle and back, the rest of the party untouched (G10-k, T7)")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    FlagClear(FLAG_JADE_NUZLOCKE);
    ZeroPlayerPartyMons();
    CreateMon(&party[0], SPECIES_RAYQUAZA, 75, 1, OTID_STRUCT_PLAYER_ID);  // a Rayquaza of the player's own
    CalculatePlayerPartyCount();
    JadeTheta_RayquazaJoins();

    JadeTheta_SetRayquazaForm(SPECIES_RAYQUAZA_MEGA);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_RAYQUAZA_MEGA);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_HP), GetMonData(&party[0], MON_DATA_MAX_HP));
    EXPECT_EQ(GetMonData(&party[1], MON_DATA_SPECIES), SPECIES_RAYQUAZA);
    JadeTheta_SetRayquazaForm(SPECIES_RAYQUAZA);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_RAYQUAZA);
    EXPECT(JadeTheta_IsLentRayquaza(&party[0]));
    JadeTheta_RayquazaLeaves();
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_RAYQUAZA);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_LEVEL), 75);
}

TEST("Theta chapter: a Cherish Ball only when the bag holds no balls (G10-k, T7)")
{
    ClearBag();
    EXPECT(JadeTheta_TopUpBalls());
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_CHERISH_BALL), 1);
    EXPECT(!JadeTheta_TopUpBalls());
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_CHERISH_BALL), 1);
    ClearBag();
    AddBagItem(ITEM_POKE_BALL, 1);
    EXPECT(!JadeTheta_TopUpBalls());
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_CHERISH_BALL), 0);
    ClearBag();
}
