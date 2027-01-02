#include "global.h"
#include "jade_riki.h"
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

// Project Jade (G12-b, user 2027-01-01): in Riki's trial the copy gets +1 Speed with the totem aura, after the
// Transform (which copies the foe's stat stages), so it moves before the Pokémon it copied.
SINGLE_BATTLE_TEST("Riki's trial: Imposter Ditto gets +1 Speed with the totem aura after it transforms")
{
    GIVEN {
        JadeRiki_SetTrialActiveForTest(TRUE);
        PLAYER(SPECIES_MUDKIP) { Speed(50); }
        OPPONENT(SPECIES_DITTO) { Ability(ABILITY_IMPOSTER); Speed(10); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_IMPOSTER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRANSFORM, opponent, player);
        MESSAGE("The opposing Ditto transformed into Mudkip!");
        MESSAGE("The opposing Ditto's aura flared to life!");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponent);
        MESSAGE("The opposing Ditto's Speed rose!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
        JadeRiki_SetTrialActiveForTest(FALSE);
    }
}

SINGLE_BATTLE_TEST("Outside Riki's trial an Imposter Ditto gets no aura")
{
    GIVEN {
        JadeRiki_SetTrialActiveForTest(FALSE);
        PLAYER(SPECIES_MUDKIP);
        OPPONENT(SPECIES_DITTO) { Ability(ABILITY_IMPOSTER); }
    } WHEN {
        TURN {}
    } SCENE {
        MESSAGE("The opposing Ditto transformed into Mudkip!");
        NOT MESSAGE("The opposing Ditto's aura flared to life!");
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}
