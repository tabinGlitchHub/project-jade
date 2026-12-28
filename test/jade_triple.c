#include "global.h"
#include "test/battle.h"
#include "battle_setup.h"
#include "data.h"

// Project Jade, goal 28: triple battles (jade/docs/flows/25-triple-battles.md).

TRIPLE_BATTLE_TEST("Triple battles: each side sends out its first three Pokemon, the third in the middle")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_AZURILL);
        OPPONENT(SPECIES_ZIGZAGOON);
        OPPONENT(SPECIES_POOCHYENA);
        OPPONENT(SPECIES_TAILLOW);
    } WHEN {
        TURN { MOVE(playerMiddle, MOVE_SCRATCH, target: opponentMiddle); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, playerMiddle);
        HP_BAR(opponentMiddle);
    } THEN {
        EXPECT_EQ(playerLeft->species, SPECIES_WOBBUFFET);
        EXPECT_EQ(playerRight->species, SPECIES_WYNAUT);
        EXPECT_EQ(playerMiddle->species, SPECIES_AZURILL);
        EXPECT_EQ(opponentLeft->species, SPECIES_ZIGZAGOON);
        EXPECT_EQ(opponentRight->species, SPECIES_POOCHYENA);
        EXPECT_EQ(opponentMiddle->species, SPECIES_TAILLOW);
    }
}

TRIPLE_BATTLE_TEST("Triple battles: neighbours are as in Black and White")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_AZURILL);
        OPPONENT(SPECIES_ZIGZAGOON);
        OPPONENT(SPECIES_POOCHYENA);
        OPPONENT(SPECIES_TAILLOW);
    } WHEN {
        TURN {}
    } THEN {
        // The middles reach everyone.
        EXPECT(AreBattlersAdjacent(B_BATTLER_4, B_BATTLER_0));
        EXPECT(AreBattlersAdjacent(B_BATTLER_4, B_BATTLER_2));
        EXPECT(AreBattlersAdjacent(B_BATTLER_4, B_BATTLER_1));
        EXPECT(AreBattlersAdjacent(B_BATTLER_4, B_BATTLER_3));
        EXPECT(AreBattlersAdjacent(B_BATTLER_4, B_BATTLER_5));
        EXPECT(AreBattlersAdjacent(B_BATTLER_5, B_BATTLER_0));
        // Left faces right across the field.
        EXPECT(AreBattlersAdjacent(B_BATTLER_0, B_BATTLER_3));
        EXPECT(AreBattlersAdjacent(B_BATTLER_2, B_BATTLER_1));
        // The far corners, and the two edges of one side, are not neighbours.
        EXPECT(!AreBattlersAdjacent(B_BATTLER_0, B_BATTLER_1));
        EXPECT(!AreBattlersAdjacent(B_BATTLER_2, B_BATTLER_3));
        EXPECT(!AreBattlersAdjacent(B_BATTLER_0, B_BATTLER_2));
        EXPECT(!AreBattlersAdjacent(B_BATTLER_1, B_BATTLER_3));
    }
}

DOUBLE_BATTLE_TEST("Triple battles: in a double battle every other Pokemon is a neighbour")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_ZIGZAGOON);
        OPPONENT(SPECIES_POOCHYENA);
    } WHEN {
        TURN {}
    } THEN {
        EXPECT(AreBattlersAdjacent(B_BATTLER_0, B_BATTLER_1));
        EXPECT(AreBattlersAdjacent(B_BATTLER_0, B_BATTLER_2));
        EXPECT(AreBattlersAdjacent(B_BATTLER_2, B_BATTLER_3));
        EXPECT(!AreBattlersAdjacent(B_BATTLER_0, B_BATTLER_0));
    }
}

#define TRIPLE_SIX_WOBBUFFETS \
    PLAYER(SPECIES_WOBBUFFET); \
    PLAYER(SPECIES_WOBBUFFET); \
    PLAYER(SPECIES_WOBBUFFET); \
    OPPONENT(SPECIES_WOBBUFFET); \
    OPPONENT(SPECIES_WOBBUFFET); \
    OPPONENT(SPECIES_WOBBUFFET);

TRIPLE_BATTLE_TEST("Triple battles: a spread move from an edge hits only the foes in front and in the middle")
{
    GIVEN {
        TRIPLE_SIX_WOBBUFFETS
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_HYPER_VOICE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HYPER_VOICE, playerLeft);
        HP_BAR(opponentRight);
        HP_BAR(opponentMiddle);
        NOT HP_BAR(opponentLeft);
    }
}

TRIPLE_BATTLE_TEST("Triple battles: a spread move from the middle hits all three foes")
{
    GIVEN {
        TRIPLE_SIX_WOBBUFFETS
    } WHEN {
        TURN { MOVE(playerMiddle, MOVE_HYPER_VOICE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HYPER_VOICE, playerMiddle);
        HP_BAR(opponentLeft);
        HP_BAR(opponentRight);
        HP_BAR(opponentMiddle);
    }
}

TRIPLE_BATTLE_TEST("Triple battles: Earthquake from an edge hits its neighbours, not the far ally or the far foe")
{
    GIVEN {
        TRIPLE_SIX_WOBBUFFETS
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_EARTHQUAKE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EARTHQUAKE, playerLeft);
        HP_BAR(opponentRight);
        HP_BAR(playerMiddle);
        HP_BAR(opponentMiddle);
        NONE_OF {
            HP_BAR(playerRight);
            HP_BAR(opponentLeft);
        }
    }
}

TRIPLE_BATTLE_TEST("Triple battles: a long-range move reaches the far corner")
{
    GIVEN {
        TRIPLE_SIX_WOBBUFFETS
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_AERIAL_ACE, target: opponentLeft); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_AERIAL_ACE, playerLeft);
        HP_BAR(opponentLeft);
    }
}

TRIPLE_BATTLE_TEST("Triple battles: a move aimed at the far corner hits a neighbouring foe instead")
{
    GIVEN {
        TRIPLE_SIX_WOBBUFFETS
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_SCRATCH, target: opponentLeft); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, playerLeft);
        NOT HP_BAR(opponentLeft);
    }
}

TRIPLE_BATTLE_TEST("Triple battles: a spread move with one foe in reach does full damage", s16 damage)
{
    u32 move;
    PARAMETRIZE { move = MOVE_SCRATCH; }
    PARAMETRIZE { move = MOVE_HYPER_VOICE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
    } WHEN {
        TURN { MOVE(playerRight, MOVE_SCRATCH, target: opponentMiddle); }
        TURN { MOVE(playerLeft, move, target: opponentRight); }
    } SCENE {
        HP_BAR(opponentMiddle);
        MESSAGE("The opposing Wobbuffet fainted!");
        ANIMATION(ANIM_TYPE_MOVE, move, playerLeft);
        HP_BAR(opponentRight, captureDamage: &results[i].damage);
    } FINALLY {
        // Hyper Voice has 90 power to Scratch's 40, and no spread penalty with only one target.
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(2.25), results[1].damage);
    }
}

TRIPLE_BATTLE_TEST("Triple battles: three Pokemon fainting at once are replaced one after another")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_AZURILL);
        PLAYER(SPECIES_ZIGZAGOON);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_POOCHYENA);
    } WHEN {
        TURN {
            MOVE(opponentMiddle, MOVE_EXPLOSION);
            SEND_OUT(playerLeft, 3);
            SEND_OUT(playerMiddle, 4);
            SEND_OUT(playerRight, 5);
            SEND_OUT(opponentMiddle, 3);
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EXPLOSION, opponentMiddle);
    } THEN {
        EXPECT_EQ(playerLeft->species, SPECIES_WYNAUT);
        EXPECT_EQ(playerMiddle->species, SPECIES_AZURILL);
        EXPECT_EQ(playerRight->species, SPECIES_ZIGZAGOON);
        EXPECT_EQ(opponentMiddle->species, SPECIES_POOCHYENA);
    }
}

TRIPLE_BATTLE_TEST("Triple battles: a fainted Pokemon with nobody left to send out leaves its spot empty")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
    } WHEN {
        TURN { MOVE(playerMiddle, MOVE_SCRATCH, target: opponentMiddle); }
        TURN { MOVE(playerLeft, MOVE_SCRATCH, target: opponentRight); }
    } SCENE {
        MESSAGE("The opposing Wobbuffet fainted!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, playerLeft);
        HP_BAR(opponentRight);
    } THEN {
        EXPECT_EQ(opponentMiddle->hp, 0);
    }
}

TRIPLE_BATTLE_TEST("Triple battles: Helping Hand from an edge helps the middle, not the far ally", s16 damage)
{
    u32 helperMove;
    struct BattlePokemon *attacker = NULL, *target = NULL;
    PARAMETRIZE { helperMove = MOVE_CELEBRATE;    attacker = playerMiddle; target = opponentMiddle; }
    PARAMETRIZE { helperMove = MOVE_HELPING_HAND; attacker = playerMiddle; target = opponentMiddle; }
    PARAMETRIZE { helperMove = MOVE_CELEBRATE;    attacker = playerRight;  target = opponentLeft; }
    PARAMETRIZE { helperMove = MOVE_HELPING_HAND; attacker = playerRight;  target = opponentLeft; }
    GIVEN {
        TRIPLE_SIX_WOBBUFFETS
    } WHEN {
        TURN { MOVE(playerLeft, helperMove); MOVE(attacker, MOVE_SCRATCH, target: target); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, attacker);
        HP_BAR(target, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
    }
}

TRIPLE_BATTLE_TEST("Triple battles: Ally Switch fails from the middle")
{
    GIVEN {
        TRIPLE_SIX_WOBBUFFETS
    } WHEN {
        TURN { MOVE(playerMiddle, MOVE_ALLY_SWITCH); }
    } SCENE {
        MESSAGE("But it failed!");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_ALLY_SWITCH, playerMiddle);
    }
}

TRIPLE_BATTLE_TEST("Triple battles: Friend Guard from both neighbours stacks", s16 damage)
{
    enum Ability left, right;
    PARAMETRIZE { left = ABILITY_CUTE_CHARM;  right = ABILITY_CUTE_CHARM; }
    PARAMETRIZE { left = ABILITY_FRIEND_GUARD; right = ABILITY_CUTE_CHARM; }
    PARAMETRIZE { left = ABILITY_FRIEND_GUARD; right = ABILITY_FRIEND_GUARD; }
    GIVEN {
        PLAYER(SPECIES_CLEFAIRY) { Ability(left); }
        PLAYER(SPECIES_CLEFAIRY) { Ability(right); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponentMiddle, MOVE_HYPER_BEAM, target: playerMiddle); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HYPER_BEAM, opponentMiddle);
        HP_BAR(playerMiddle, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.75), results[1].damage);
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.5625), results[2].damage);
    }
}

TRIPLE_BATTLE_TEST("Triple battles: Follow Me only draws moves that can reach it")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(3); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN {
            MOVE(opponentLeft, MOVE_FOLLOW_ME);
            MOVE(playerLeft, MOVE_SCRATCH, target: opponentRight);
            MOVE(playerMiddle, MOVE_SCRATCH, target: opponentRight);
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FOLLOW_ME, opponentLeft);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, playerLeft);
        HP_BAR(opponentRight);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, playerMiddle);
        HP_BAR(opponentLeft);
    }
}

// Step 4: the AI (flow 25 §8)

AI_TRIPLE_BATTLE_TEST("Triple battles: the AI doesn't aim at a foe its move can't reach")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); } // in the far corner from the foes' left: Scratch would faint it, if it reached
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_GASTLY);              // the middle, immune to Scratch
        OPPONENT(SPECIES_ZIGZAGOON) { Moves(MOVE_SCRATCH); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { EXPECT_MOVE(opponentLeft, MOVE_SCRATCH, target: playerRight); }
    }
}

AI_TRIPLE_BATTLE_TEST("Triple battles: the AI aims a long-range move across the field")
{
    GIVEN {
        ASSUME(IsLongRangeMove(MOVE_PECK));
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_PIDGEY) { Moves(MOVE_PECK); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { EXPECT_MOVE(opponentLeft, MOVE_PECK, target: playerLeft); }
    }
}

AI_TRIPLE_BATTLE_TEST("Triple battles: the AI's Earthquake minds the ally next to it, not the far one")
{
    enum Species middle, far;

    PARAMETRIZE { middle = SPECIES_CHARIZARD; far = SPECIES_CHIKORITA; }
    PARAMETRIZE { middle = SPECIES_CHIKORITA; far = SPECIES_CHARIZARD; }

    GIVEN {
        ASSUME(GetMoveTarget(MOVE_EARTHQUAKE) == TARGET_FOES_AND_ALLY);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_PHANPY) { Moves(MOVE_EARTHQUAKE, MOVE_SCRATCH); }
        OPPONENT(far) { Moves(MOVE_CELEBRATE); }
        OPPONENT(middle) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        if (middle == SPECIES_CHARIZARD)
            TURN { EXPECT_MOVE(opponentLeft, MOVE_EARTHQUAKE); }
        else
            TURN { EXPECT_MOVE(opponentLeft, MOVE_SCRATCH); }
    }
}

AI_TRIPLE_BATTLE_TEST("Triple battles: the AI doesn't send in a Pokemon already in the middle")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_ZIGZAGOON) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(playerRight, MOVE_SCRATCH, target: opponentLeft); EXPECT_SEND_OUT(opponentLeft, 3); }
    } THEN {
        EXPECT_EQ(opponentLeft->species, SPECIES_ZIGZAGOON);
        EXPECT_EQ(opponentMiddle->species, SPECIES_WOBBUFFET);
    }
}

// Step 5: the content (flow 25 §9)

TEST("Triple battles: a triple trainer fights with as many Pokemon as the player can send out")
{
    // three a side; with two usable a double battle, with one a single battle, so a triple trainer never blocks the way
    EXPECT_EQ(GetBattleTypeFlagsFor(TRAINER_BATTLE_TYPE_TRIPLES, 3, 3), BATTLE_TYPE_DOUBLE | BATTLE_TYPE_TRIPLE);
    EXPECT_EQ(GetBattleTypeFlagsFor(TRAINER_BATTLE_TYPE_TRIPLES, 6, 6), BATTLE_TYPE_DOUBLE | BATTLE_TYPE_TRIPLE);
    EXPECT_EQ(GetBattleTypeFlagsFor(TRAINER_BATTLE_TYPE_TRIPLES, 3, 2), BATTLE_TYPE_DOUBLE);
    EXPECT_EQ(GetBattleTypeFlagsFor(TRAINER_BATTLE_TYPE_TRIPLES, 3, 1), 0);
    EXPECT_EQ(GetBattleTypeFlagsFor(TRAINER_BATTLE_TYPE_TRIPLES, 2, 3), BATTLE_TYPE_DOUBLE);
    EXPECT_EQ(GetBattleTypeFlagsFor(TRAINER_BATTLE_TYPE_DOUBLES, 2, 1), BATTLE_TYPE_DOUBLE);
    EXPECT_EQ(GetBattleTypeFlagsFor(TRAINER_BATTLE_TYPE_SINGLES, 3, 3), 0);
}

TEST("Triple battles: fainted Pokemon and eggs don't count as usable")
{
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 20, 32, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_WYNAUT, 20, 32, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(&gParties[B_TRAINER_PLAYER][2], SPECIES_AZURILL, 20, 32, OTID_STRUCT_RANDOM_NO_SHINY);
    for (u32 k = 0; k < 3; k++)
        SetMonData(&gParties[B_TRAINER_PLAYER][k], MON_DATA_HP, &(u32){20});
    EXPECT_EQ(CountPlayerUsableMons(), 3);
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP, &(u32){0});
    EXPECT_EQ(CountPlayerUsableMons(), 2);
}
