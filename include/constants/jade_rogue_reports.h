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

// The story rogues (QUEST_DRAFTS.md §2, §3). Before the title VAR_JADE_ROGUE_STEPS counts the steps to Birch's
// Sleepless Woods call, then (with JADE_ROGUE_STEPS_THANKS set) to his thank-you call after it.
#define JADE_ROGUE_VIGOROTH_CALL_STEPS 500
#define JADE_ROGUE_THANKS_STEPS        50
#define JADE_ROGUE_STEPS_THANKS        0x8000
#define JADE_ROGUE_WOODS_CRASH_STEPS   64 // a crash in Petalburg Woods while the Vigoroth runs wild (Claude: the draft's 200 is longer than the walk through)
#define JADE_ROGUE_VIGOROTH_STAGE_TELL 3  // QUEST_ROGUE_VIGOROTH's last stage: tell the Slakoth keeper
// The Thousand-Year Tree, the champion's first report: Birch calls 300 steps after the title; no other report comes
// before it, and while it runs at most one other is open (both count towards JADE_ROGUE_SLOTS).
#define JADE_ROGUE_SHIFTRY_CALL_STEPS  300
// QUEST_ROGUE_SHIFTRY's stages after the sentries (stage 1): follow the Nuzleaf into the great tree's bush, beat the
// Nuzleaf gang inside, stop the Shiftry, then Joy is back at the counter (the last stage).
#define JADE_ROGUE_SHIFTRY_STAGE_FOLLOW  2
#define JADE_ROGUE_SHIFTRY_STAGE_NUZLEAF 3
#define JADE_ROGUE_SHIFTRY_STAGE_SHIFTRY 4
#define JADE_ROGUE_SHIFTRY_STAGE_BACK    5
// The bush at the great tree's foot on Route 120 (8,76), a door into MAP_ROUTE120_GREAT_TREE: a Fortree metatile
// written by jade/art/drafts/great_tree/export_tree.py (alloc.json). Closed (collision on) until the Nuzleaf goes in.
#define METATILE_JADE_GREAT_TREE_BUSH    0x32B

// What a story rogue's aura raises, for special JadeRogueReports_SetupStoryRogue (1 << STAT_*)
#define JADE_ROGUE_BOOST_ATK   (1 << 1)
#define JADE_ROGUE_BOOST_DEF   (1 << 2)
#define JADE_ROGUE_BOOST_SPEED (1 << 3)
#define JADE_ROGUE_BOOST_SPATK (1 << 4)
#define JADE_ROGUE_BOOST_SPDEF (1 << 5)

// Hides the rogue's map object; JadeRogueReports_OnMapLoad sets or clears it on every map load. A temp flag, so it
// costs no save space; none of the spots' maps use it otherwise.
#define FLAG_JADE_ROGUE_HIDE FLAG_TEMP_1D

#endif // GUARD_CONSTANTS_JADE_ROGUE_REPORTS_H
