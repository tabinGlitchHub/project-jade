#include "global.h"
#include "test/battle.h"

// Project Jade, goal 5b: the Littleroot park throws the Park Ball, which always catches. The park's own battle
// is a Safari battle with none of the player's Pokémon in it, which this runner can't set up: its rules are
// tested in test/jade_park.c.

WILD_BATTLE_TEST("Jade park: the Park Ball always catches, even a full-HP legendary or an Ultra Beast")
{
    u32 species = SPECIES_NONE, ball = ITEM_NONE;
    u32 catchingChance; // left uninitialised, as in test/battle/capture.c: THEN reads what the throw recorded

    PARAMETRIZE { species = SPECIES_MEWTWO;   ball = ITEM_PARK_BALL; }
    PARAMETRIZE { species = SPECIES_NIHILEGO; ball = ITEM_PARK_BALL; }
    PARAMETRIZE { species = SPECIES_MEWTWO;   ball = ITEM_POKE_BALL; } // for comparison
    GIVEN {
        ASSUME(gSpeciesInfo[SPECIES_MEWTWO].catchRate == 3);
        ASSUME(gSpeciesInfo[SPECIES_NIHILEGO].isUltraBeast);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species);
    } WHEN {
        TURN { USE_ITEM(player, ball); }
    } SCENE {
        CATCHING_CHANCE(&catchingChance);
    } THEN {
        if (ball == ITEM_PARK_BALL)
        {
            EXPECT_GT(catchingChance, 255); // guaranteed
            EXPECT_EQ(gBattleOutcome, B_OUTCOME_CAUGHT);
        }
        else
        {
            EXPECT_LT(catchingChance, 255);
        }
    }
}
