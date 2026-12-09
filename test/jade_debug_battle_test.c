#include "global.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/jade_rogue.h"

// Project Jade: the "Jade battle test" debug script (data/scripts/debug.inc) sets up a quick
// in-game battle test. Its setup part must give the party, all 8 badges (so the Lv50 party obeys:
// battle_util.c GetAttackerObedienceForAction; tests can't show it, recorded battles always obey),
// balls and fast options, and only once.

TEST("Jade battle test setup gives the test party, badges, balls and fast options once")
{
    ZeroPlayerPartyMons();

    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeBattleTest_Setup;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 3);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_ALAKAZAM);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 50);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE1), MOVE_PSYCHIC);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_MOVE2), MOVE_EARTHQUAKE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_MOVE4), MOVE_TOXIC);
    EXPECT(CheckBagHasItem(ITEM_ULTRA_BALL, 20));
    EXPECT(FlagGet(FLAG_SYS_POKEMON_GET));
    for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE08_GET; flag++)
        EXPECT(FlagGet(flag));
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsTextSpeed, (u32)OPTIONS_TEXT_SPEED_INSTANT);
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsAnimSpeed, (u32)OPTIONS_ANIM_SPEED_X8);
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsBattleSceneOff, (u32)FALSE);

    // A second run with a party already present changes nothing, so the player's own option
    // choices survive repeated tests.
    gSaveBlock2Ptr->optionsAnimSpeed = OPTIONS_ANIM_SPEED_X2;
    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeBattleTest_Setup;
    );
    EXPECT_EQ(CalculatePlayerPartyCount(), 3);
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsAnimSpeed, (u32)OPTIONS_ANIM_SPEED_X2);
}

// Project Jade (G10-a): the rogue Zorua test ROM (`jade.py play --rogue`) starts at Oldale's west exit with
// this setup: the vanilla story state just after the Pokédex and Running Shoes, Petalburg untouched.
TEST("Jade rogue test setup leaves the vanilla state after the Pokédex, with Petalburg and the Zorua untouched")
{
    ZeroPlayerPartyMons();
    gSaveBlock2Ptr->playerGender = MALE;

    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeRogueTest_Setup;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_MUDKIP);
    EXPECT(FlagGet(FLAG_SYS_POKEDEX_GET));
    EXPECT(FlagGet(FLAG_ADVENTURE_STARTED));
    EXPECT(FlagGet(FLAG_SYS_B_DASH));
    // The trucks in front of the houses are gone, as after the intro.
    EXPECT(FlagGet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK));
    EXPECT(FlagGet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK));
    EXPECT_EQ(VarGet(VAR_BIRCH_LAB_STATE), 5);
    EXPECT_EQ(VarGet(VAR_LITTLEROOT_TOWN_STATE), 4);
    EXPECT(CheckBagHasItem(ITEM_POKE_BALL, 5));
    EXPECT(CheckBagHasItem(ITEM_TM09, 1));
    // Petalburg as in a new game: Norman and Wally first, then Scott; the rogue Zorua not met.
    EXPECT_EQ(VarGet(VAR_PETALBURG_CITY_STATE), 0);
    EXPECT_EQ(VarGet(VAR_PETALBURG_GYM_STATE), 0);
    EXPECT_EQ(VarGet(VAR_SCOTT_PETALBURG_ENCOUNTER), 0);
    EXPECT_EQ(VarGet(VAR_JADE_ROGUE_ZORUA), JADE_ROGUE_NONE);
}
