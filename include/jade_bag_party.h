#ifndef GUARD_JADE_BAG_PARTY_H
#define GUARD_JADE_BAG_PARTY_H

// Project Jade (G21-a, G21-b): in the TM and Berries pockets the bag picture on the left gives way to the party's
// icons, in colour if the highlighted TM can be taught to that Pokémon / the berry would help it, grey otherwise.

bool32 JadeBagParty_IsPanelPocket(u32 pocket);
void JadeBagParty_Create(u32 pocket, enum Item item);
void JadeBagParty_OnPocketSwitch(u32 newPocket);
void JadeBagParty_Update(u32 pocket, enum Item item);
void JadeBagParty_Destroy(void);

// For tests: is this party slot's Pokémon shown in colour for this item?
bool32 JadeBagParty_IsMonRelevant(struct Pokemon *mon, u32 pocket, enum Item item);

#endif // GUARD_JADE_BAG_PARTY_H
