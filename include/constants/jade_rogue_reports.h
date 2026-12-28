#ifndef GUARD_CONSTANTS_JADE_ROGUE_REPORTS_H
#define GUARD_CONSTANTS_JADE_ROGUE_REPORTS_H

// Project Jade (G19-l, flow 85): rogue reports that repeat. While the player holds the champion title, Prof. Birch
// calls about a rogue Pokémon at one of 9 spots; each spot has 10 possible rogues (1 tier I, 3 each of II, III, IV).
// Tables: src/data/jade_rogue_spots.h. Engine: src/jade_rogue_reports.c. Scripts: data/scripts/jade_rogue_reports.inc.

#define JADE_ROGUE_SPOT_DESERT    0
#define JADE_ROGUE_SPOT_FIERY     1
#define JADE_ROGUE_SPOT_JUNGLE    2
#define JADE_ROGUE_SPOT_PYRE      3
#define JADE_ROGUE_SPOT_SHOAL     4
#define JADE_ROGUE_SPOT_VICTORY   5
#define JADE_ROGUE_SPOT_SEA       6
#define JADE_ROGUE_SPOT_GRANITE   7
#define JADE_ROGUE_SPOT_MAUVILLE  8
#define JADE_ROGUE_SPOT_COUNT     9

#define JADE_ROGUE_PER_SPOT       10
#define JADE_ROGUE_MAX_SPAWNS     3
#define JADE_ROGUE_SLOTS          2   // at most 2 reports open at once (G19-c)

// The rogue's own difficulty, the same in every game mode (I is the strongest; user, 2026-12-28)
#define JADE_ROGUE_TIER_I    1
#define JADE_ROGUE_TIER_II   2
#define JADE_ROGUE_TIER_III  3
#define JADE_ROGUE_TIER_IV   4

// Steps between reports, counted only while the champion has a free slot
#define JADE_ROGUE_STEPS_MIN 500
#define JADE_ROGUE_STEPS_MAX 1000

// Hides the rogue's map object; JadeRogueReports_OnMapLoad sets or clears it on every map load. A temp flag, so it
// costs no save space; none of the spots' maps use it otherwise.
#define FLAG_JADE_ROGUE_HIDE FLAG_TEMP_1D

#endif // GUARD_CONSTANTS_JADE_ROGUE_REPORTS_H
