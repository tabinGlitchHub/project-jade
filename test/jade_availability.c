#include "global.h"
#include "pokemon.h"
#include "constants/moves.h"
#include "test/test.h"

// Project Jade, goal 3 (more Pokémon available): fixes that make a species obtainable.

TEST("Girafarig learns Twin Beam at Lv32, so it can evolve into Farigiraf (G3-d)")
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(SPECIES_GIRAFARIG);
    u32 level = 0;

    for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].move == MOVE_TWIN_BEAM)
            level = learnset[i].level;
    }
    EXPECT_EQ(level, 32);
}
