#include "global.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "test/overworld_script.h"
#include "test/test.h"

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
