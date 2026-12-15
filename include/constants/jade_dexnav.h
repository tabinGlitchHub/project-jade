#ifndef GUARD_CONSTANTS_JADE_DEXNAV_H
#define GUARD_CONSTANTS_JADE_DEXNAV_H

// Project Jade (G14): DexNav search levels. Each species that can appear in a land, water or hidden table
// gets a slot (src/data/jade_dexnav_slots.h, append-only, written by jade/tools/dexnav_registry.py when
// placements are applied), and each slot keeps 4 bits in SaveBlock3 (jadeDexNavLevels): the number of
// DexNav Pokémon of that species beaten or caught, 0-15. A slot never moves, so saved levels stay with
// their species when the placements change. Changing JADE_DEXNAV_SLOTS changes SaveBlock3's size.
#define JADE_DEXNAV_SLOTS        448
#define JADE_DEXNAV_LEVEL_BYTES  (JADE_DEXNAV_SLOTS / 2)
#define JADE_DEXNAV_COUNT_MAX    15

#endif // GUARD_CONSTANTS_JADE_DEXNAV_H
