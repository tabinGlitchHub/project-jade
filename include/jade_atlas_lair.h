#ifndef GUARD_JADE_ATLAS_LAIR_H
#define GUARD_JADE_ATLAS_LAIR_H

// Project Jade (G25-l): the cave on the Pacifidlog-Lilycove Rock.

struct Pokemon;

bool8 JadeAtlasLair_HasCaughtRegis(void); // special: the Pokedex has Regirock, Regice and Registeel as caught
bool32 JadeAtlasLair_IsPartyWhatTheWallAsks(struct Pokemon *party, bool32 nuzlocke);
bool8 JadeAtlasLair_IsPartyRight(void); // special: the same for the player's party and this run

#endif // GUARD_JADE_ATLAS_LAIR_H
