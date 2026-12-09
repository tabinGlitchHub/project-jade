#ifndef GUARD_JADE_ROGUE_H
#define GUARD_JADE_ROGUE_H

#include "constants/jade_rogue.h"

// Project Jade, goal 10 (G10-a): the rogue Zorua side story (jade/docs/ROADMAP.md goal 10,
// data/scripts/jade_rogue.inc).

// Bag: the TM pocket is gone while the TM case is stolen.
bool32 JadeRogue_IsTmCaseStolen(void);

// A chase battle: a wild battle with FLAG_JADE_CHASE_BATTLE set (it is also WE_FLAG_NO_CATCHING). The wild
// Pokémon's HP can't drop below a tenth of its max, and it flees once it is there. It doesn't use up the
// area's Nuzlocke encounter; the player's faints still count.
bool32 JadeRogue_IsChaseBattle(void);
u32 JadeRogue_GetHpFloor(u32 battler);
s32 JadeRogue_ClampDamage(u32 battler, s32 damage);
bool32 JadeRogue_TryChaseFlee(void);

#endif // GUARD_JADE_ROGUE_H
