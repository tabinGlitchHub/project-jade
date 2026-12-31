#include "global.h"
#include "pokemon_storage_system.h"
#include "test/test.h"

// If you would like to ensure save compatibility, update the values below with those for your hack. You can find these through the debug menu.
// Please note that this simple check is not 100% foolproof, but should be able to catch most unintended shifts.
// Project Jade: 15564 = Gen 1-3 species pool (smaller dexSeen/dexCaught arrays); 15328 since goal 15 (the TM pocket is a bit per TM, 19 B instead of 256). Vanilla expansion: 15568.
// Then 15624 = goal 33's journey record (44 bytes after jadeQuests), loaded as zero and set up by JadeJourney_UpgradeSave.
#define T_SAVEBLOCK1_SIZE 15624
#define T_SAVEBLOCK2_SIZE 3884
// Project Jade: 1240 = goal 5b Nuzlocke fields appended at the end (layout marker, catch log and park of 100
// six-byte records each, area bits, run lost). Vanilla expansion: 4. Saves from before them load the new fields
// as zero; saves from the first layout (520, species-only lists) are converted when loaded
// (JadeNuzlocke_UpgradeSave). Then 224 = goal 14 DexNav search levels (448 slots, 4 bits each), loaded as zero
// from older saves. Then 1468 = G20-a's trainer flags for ids 864-895 (4 bytes), loaded as zero (not beaten)
// from older saves. Then 1532 = G3-l's extra flags (64 bytes, ahead of the mail gifts), loaded as zero (unset).
// Then 1564 = G22's delivered mail gifts (32 bytes), loaded as zero.
// Then 1584 = G22-e's holiday gifts (20 bytes, the year each was last taken), loaded as zero.
// Then 1600 = G30-k's surf race records (14 bytes, padded to 16: 5 best, the last race, the race count), loaded as zero.
// The cap is 1624 (save.c).
#define T_SAVEBLOCK3_SIZE 1600
#define T_POKEMONSTORAGE_SIZE 34472

TEST("SaveBlock1 is backwards compatible")
{
    EXPECT_EQ(sizeof(struct SaveBlock1), T_SAVEBLOCK1_SIZE);
}

TEST("SaveBlock2 is backwards compatible")
{
    EXPECT_EQ(sizeof(struct SaveBlock2), T_SAVEBLOCK2_SIZE);
}

TEST("SaveBlock3 is backwards compatible")
{
    EXPECT_EQ(sizeof(struct SaveBlock3), T_SAVEBLOCK3_SIZE);
}

TEST("PokemonStorage is backwards compatible")
{
    EXPECT_EQ(sizeof(struct PokemonStorage), T_POKEMONSTORAGE_SIZE);
}

#undef T_SAVEBLOCK1_SIZE
#undef T_SAVEBLOCK2_SIZE
#undef T_SAVEBLOCK3_SIZE
#undef T_POKEMONSTORAGE_SIZE
