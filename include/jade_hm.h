#ifndef GUARD_JADE_HM_H
#define GUARD_JADE_HM_H

#include "constants/field_move.h"

// Project Jade, goal 15 (G17-a, G17-b): inherent HMs (flows/80-inherent-hms.md).
//
// There are no HM items. A Pokémon in the party that can learn Cut, Rock Smash, Strength, Surf, Fly, Dive,
// Waterfall or Flash (it is in the move's TM compatibility; Flash has no TM, see data/scripts/jade_hm.inc)
// uses the move by itself once the matching badge is earned, the way a Pokémon that knew it would:
//   * the scripts and the Surf check ask JadeHm_FindFieldMoveUser (the first such Pokémon in party order),
//   * the party menu lists the move for an eligible Pokémon (JadeHm_AppendPartyMenuMoves),
//   * a dark cave lights up on the first step in, with the Flash animation (JadeHm_TryAutoFlash, fldeff_flash.c).
// The player still chooses: Surf, Cut and the rest keep vanilla's prompts.

struct Pokemon;
struct BoxPokemon;

bool32 JadeHm_IsHmFieldMove(enum FieldMove fieldMove);
// Knows the move, or (for the eight HM moves) can learn it. Eggs never can.
bool32 JadeHm_MonCanUseFieldMove(struct Pokemon *mon, enum FieldMove fieldMove);
// The same for a Pokémon in a PC box.
bool32 JadeHm_BoxMonCanUseFieldMove(struct BoxPokemon *boxMon, enum FieldMove fieldMove);
// First Pokémon in party order that JadeHm_MonCanUseFieldMove, or PARTY_SIZE.
u32 JadeHm_FindFieldMoveUser(enum FieldMove fieldMove);
// Party menu: should the selected Pokémon list this HM move as an action? (eligible, unlocked, not already known)
bool32 JadeHm_ShouldListInPartyMenu(struct Pokemon *mon, enum FieldMove fieldMove);
// On a step in a dark cave without Flash lit: uses Flash with the first eligible Pokémon. TRUE if it started.
bool32 JadeHm_TryAutoFlash(void);

// A TM the player already has becomes a Rare Candy (user, 2026-12-15): called by the item scripts (obtain_item.inc) before
// the item is added. The first reads VAR_0x8000/0x8001 (giveitem, finditem), the second VAR_0x8005/0x8009 (hidden items).
void JadeBag_ConvertOwnedTm(void);
void JadeBag_ConvertOwnedTmHidden(void);

#endif // GUARD_JADE_HM_H
