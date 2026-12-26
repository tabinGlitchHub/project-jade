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

// Meeting 2 (G10-d): a Pokémon caught in the next wild battle gets this held item, if it holds nothing (the
// Granite Cave Kadabra gets its Twisted Spoon back). Set by a script before the battle (special
// JadeRogue_SetCatchHeldItem, item in VAR_0x8004), used once at the catch, cleared by
// JadeRogue_ClearCatchHeldItem after the battle.
void JadeRogue_SetCatchHeldItem(void);
void JadeRogue_ClearCatchHeldItem(void);
struct Pokemon;
void JadeRogue_ApplyCatchHeldItem(struct Pokemon *mon);
// special: VAR_RESULT = TRUE if the player's following Pokémon is out and shown (G10-f, for an emote over it).
void JadeRogue_IsFollowerShown(void);
// special: a followers' emote (VAR_0x8005, JADE_EMOTE_*) over the object VAR_0x8004 (G10-g).
void JadeRogue_ObjectEmote(void);
// special (waitstate): the object VAR_0x8004's palette pulses green twice (G10-i, Zorua's power-up at Sky Pillar).
void JadeRogue_PulseObjectGreen(void);
void JadeRogue_BlockSleepingRayquaza(void);
void JadeRogue_UnblockSleepingRayquaza(void);
// Meeting 6 (G10-h): Zorua in the player's party for Tabitha's fair double battle (specials, in script order).
void JadeRogue_SetupFairFight(void);
void JadeRogue_AddPartnerZorua(void);
void JadeRogue_SetPartnerMon(struct Pokemon *mon);
void JadeRogue_SetLentPartnerMon(struct Pokemon *mon);
bool32 JadeRogue_IsPartnerMon(struct Pokemon *mon);
void JadeRogue_EndPartnerBattle(void);
// Meeting 8 (G10-j): special, Zorua joins the player (Lv40, the Condensed Will, a Moon Ball); not a Nuzlocke catch.
void JadeRogue_GiveZorua(void);

#endif // GUARD_JADE_ROGUE_H
