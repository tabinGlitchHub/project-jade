#ifndef GUARD_JADE_SPAWN_REACH_H
#define GUARD_JADE_SPAWN_REACH_H

// Project Jade: overworld wild Pokémon spawn only where the player can get to from where they stand (src/jade_spawn_reach.c).

// x, y are map grid coordinates (with MAP_OFFSET), as TrySelectTileForOWE uses them.
bool32 JadeReach_IsTileReachable(s32 x, s32 y);
// Each overworld frame (UpdateOverworldWildEncounter): a slice of the flood fill.
void JadeReach_Update(void);
void JadeReach_Invalidate(void);

#endif // GUARD_JADE_SPAWN_REACH_H
