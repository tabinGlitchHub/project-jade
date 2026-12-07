#include "global.h"
#include "battle_anim_speed.h"
#include "test/battle.h"

// Project Jade, goal 1: Options > Battle Scene x2/x4/x8 runs extra logic passes while a battle
// animation plays (main.c: RunExtraBattleAnimFrames), and during the battle intro and a faint.
// Animations must still finish, free what they load, and hand the battle back intact. Sound effects
// started during a sped-up animation are muted.

SINGLE_BATTLE_TEST("Anim speed x8: move animations run extra passes, mute sound effects, finish and don't leak")
{
    enum Move move;

    PARAMETRIZE { move = MOVE_PSYCHIC; }      // scanline wave effect
    PARAMETRIZE { move = MOVE_SURF; }         // large background animation
    PARAMETRIZE { move = MOVE_EARTHQUAKE; }   // screen shake
    PARAMETRIZE { move = MOVE_THUNDERBOLT; }
    PARAMETRIZE { move = MOVE_FLAMETHROWER; }
    PARAMETRIZE { move = MOVE_HYPER_BEAM; }

    GIVEN {
        FORCE_MOVE_ANIM(TRUE);
        gSaveBlock2Ptr->optionsAnimSpeed = OPTIONS_ANIM_SPEED_X8;
        gBattleAnimSpeedExtraPasses = 0;
        gBattleAnimSpeedMutedSfx = 0;
        PLAYER(SPECIES_WOBBUFFET) { Moves(move); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(9998); MaxHP(9999); Defense(9999); SpDefense(9999); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
    } THEN {
        FORCE_MOVE_ANIM(FALSE);
        gSaveBlock2Ptr->optionsAnimSpeed = OPTIONS_ANIM_SPEED_X1;
        EXPECT_GT(gBattleAnimSpeedExtraPasses, 0);
        EXPECT_GT(gBattleAnimSpeedMutedSfx, 0);
        EXPECT_EQ(gLoadFail, FALSE);
        EXPECT_EQ(gSpriteAllocs, 0);
    }
}

SINGLE_BATTLE_TEST("Anim speed x1: no extra passes, sound effects play")
{
    GIVEN {
        FORCE_MOVE_ANIM(TRUE);
        gSaveBlock2Ptr->optionsAnimSpeed = OPTIONS_ANIM_SPEED_X1;
        gBattleAnimSpeedExtraPasses = 0;
        gBattleAnimSpeedMutedSfx = 0;
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_PSYCHIC); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(9998); MaxHP(9999); SpDefense(9999); }
    } WHEN {
        TURN { MOVE(player, MOVE_PSYCHIC); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PSYCHIC, player);
        HP_BAR(opponent);
    } THEN {
        FORCE_MOVE_ANIM(FALSE);
        EXPECT_EQ(gBattleAnimSpeedExtraPasses, 0);
        EXPECT_EQ(gBattleAnimSpeedMutedSfx, 0);
    }
}

SINGLE_BATTLE_TEST("Anim speed x8: a fainting Pokemon runs sped up and the battle goes on")
{
    GIVEN {
        gSaveBlock2Ptr->optionsAnimSpeed = OPTIONS_ANIM_SPEED_X8;
        gBattleAnimSpeedExtraPasses = 0;
        gBattleAnimSpeedMutedSfx = 0;
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); SEND_OUT(opponent, 1); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, hp: 0);
        MESSAGE("The opposing Wobbuffet fainted!");
        MESSAGE("2 sent out Wynaut!");
        MESSAGE("Wobbuffet used Celebrate!");
    } THEN {
        gSaveBlock2Ptr->optionsAnimSpeed = OPTIONS_ANIM_SPEED_X1;
        EXPECT_GT(gBattleAnimSpeedExtraPasses, 0);
        EXPECT_GT(gBattleAnimSpeedMutedSfx, 0);
        EXPECT_EQ(gLoadFail, FALSE);
        EXPECT_EQ(gSpriteAllocs, 0);
    }
}

SINGLE_BATTLE_TEST("Anim speed: with Battle Scene OFF, what still plays runs at x8")
{
    GIVEN {
        gSaveBlock2Ptr->optionsBattleSceneOff = TRUE;
        gSaveBlock2Ptr->optionsAnimSpeed = OPTIONS_ANIM_SPEED_X1;
        gBattleAnimSpeedExtraPasses = 0;
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("Wobbuffet used Celebrate!");
    } THEN {
        gSaveBlock2Ptr->optionsBattleSceneOff = FALSE;
        EXPECT_GT(gBattleAnimSpeedExtraPasses, 0);
    }
}
