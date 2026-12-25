#include "global.h"
#include "test/battle.h"
#include "jade_move_info.h"

// Jade: the move info panel's damage estimate (G21-h). It is the AI's dry run of the damage formula, from the
// player's side: a foe's ability or item counts only once the battle has shown it (PartyState.abilityShown/itemShown).

ASSUMPTIONS
{
    ASSUME(GetMovePower(MOVE_TACKLE) > 0);
    ASSUME(GetMoveType(MOVE_EMBER) == TYPE_FIRE);
}

SINGLE_BATTLE_TEST("Move info: the estimate brackets the damage the move really does")
{
    s16 damage;

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        HP_BAR(opponent, captureDamage: &damage);
    } THEN {
        enum BattlerId atk = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT), def = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        s32 low, high;
        JadeMoveInfo_EstimateDamage(atk, def, MOVE_TACKLE, &low, &high);
        EXPECT_LE(low, damage);
        EXPECT_GE(high, damage);
        EXPECT_LT(low, high);
    }
}

SINGLE_BATTLE_TEST("Move info: a foe's ability counts in the estimate only once it has been shown")
{
    s16 damage;

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_SNORLAX) { Ability(ABILITY_THICK_FAT); }
    } WHEN {
        TURN { MOVE(player, MOVE_EMBER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBER, player);
        HP_BAR(opponent, captureDamage: &damage);
    } THEN {
        enum BattlerId atk = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT), def = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        s32 hiddenLow, hiddenHigh, shownLow, shownHigh;

        // Thick Fat halving a hit counts as shown (the battle records it, as for the AI); hide it again to compare
        EXPECT(GetBattlerPartyState(def)->abilityShown);
        GetBattlerPartyState(def)->abilityShown = FALSE;
        JadeMoveInfo_EstimateDamage(atk, def, MOVE_EMBER, &hiddenLow, &hiddenHigh);
        GetBattlerPartyState(def)->abilityShown = TRUE;
        JadeMoveInfo_EstimateDamage(atk, def, MOVE_EMBER, &shownLow, &shownHigh);

        EXPECT_GT(hiddenHigh, shownHigh);
        EXPECT_LE(shownLow, damage);
        EXPECT_GE(shownHigh, damage);
        EXPECT_GT(hiddenLow, damage); // without Thick Fat, every roll is above the halved hit
    }
}

SINGLE_BATTLE_TEST("Move info: a foe's held item counts in the estimate only once it has been shown")
{
    s32 hiddenHigh, shownHigh, low;

    GIVEN {
        ASSUME(GetItemHoldEffect(ITEM_ASSAULT_VEST) == HOLD_EFFECT_ASSAULT_VEST);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_ASSAULT_VEST); Moves(MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); MOVE(opponent, MOVE_TACKLE); }
    } THEN {
        enum BattlerId atk = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT), def = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        EXPECT(!GetBattlerPartyState(def)->itemShown);
        JadeMoveInfo_EstimateDamage(atk, def, MOVE_EMBER, &low, &hiddenHigh);
        GetBattlerPartyState(def)->itemShown = TRUE;
        JadeMoveInfo_EstimateDamage(atk, def, MOVE_EMBER, &low, &shownHigh);
        EXPECT_GT(hiddenHigh, shownHigh);
    }
}
