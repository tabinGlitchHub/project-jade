#include "global.h"
#include "test/battle.h"

// Project Jade (G12): Riki's Imposter Ditto. Before upstream's fix (rh-hideout #11194, backported here), the
// Transform animation played on gBattlerAttacker, which at the start of a battle is the player's Pokémon:
// the player's sprite changed and Ditto's did not.
SINGLE_BATTLE_TEST("Imposter plays the Transform animation on the Imposter Pokémon, targeting its foe")
{
    GIVEN {
        PLAYER(SPECIES_MUDKIP);
        OPPONENT(SPECIES_DITTO) { Ability(ABILITY_IMPOSTER); }
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_IMPOSTER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRANSFORM, opponent, player);
        MESSAGE("The opposing Ditto transformed into Mudkip!");
    } THEN {
        EXPECT_EQ(opponent->species, SPECIES_MUDKIP);
    }
}

SINGLE_BATTLE_TEST("Imposter on the player's side plays the Transform animation on the player's Pokémon")
{
    GIVEN {
        PLAYER(SPECIES_DITTO) { Ability(ABILITY_IMPOSTER); }
        OPPONENT(SPECIES_MUDKIP);
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_IMPOSTER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRANSFORM, player, opponent);
        MESSAGE("Ditto transformed into the opposing Mudkip!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_MUDKIP);
    }
}
