#ifndef GUARD_JADE_EVOLVE_H
#define GUARD_JADE_EVOLVE_H

// Project Jade (G21-d): evolving is the player's choice. Level-ups no longer start an evolution (after battle or
// from a Rare Candy); the party menu's EVOLVE does it, and after a battle a banner slides in from the left in the
// overworld for each Pokémon that levelled up and can now evolve: "BULBASAUR / can evolve!".

// Can this party Pokémon evolve now by level (its level, friendship, time, held item, known moves...)?
bool32 JadeEvolve_CanEvolve(struct Pokemon *mon);

// From the battle's end (TryEvolvePokemon): remember a Pokémon that levelled up and can now evolve.
void JadeEvolve_QueueNotice(struct Pokemon *mon);
u32 JadeEvolve_PendingNoticeCount(void);
void JadeEvolve_ClearNotices(void);

// Every overworld frame (CB2_Overworld): shows the queued banners one by one.
void JadeEvolve_FieldUpdate(void);

#endif // GUARD_JADE_EVOLVE_H
