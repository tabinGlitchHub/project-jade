#ifndef GUARD_JADE_JOURNEY_H
#define GUARD_JADE_JOURNEY_H

// Project Jade (goal 33): the Hall of Fame JOURNEY RECORD. Counters (game stats 53-63 and SaveBlock1 jadeJourney) are
// kept from the hooks below; the screen shows them after the Hall of Fame and saves the game (flow 95 §14).

#include "constants/battle.h"

#define JADE_JOURNEY_MAGIC 0x4A4A

void JadeJourney_NewGame(void);
void JadeJourney_UpgradeSave(void);
void JadeJourney_AddMoneyEarned(u32 amount);
void JadeJourney_OnBattleEnd(void);
void JadeJourney_OnFaint(enum BattlerId battler);
void JadeJourney_NoteOneHit(enum BattlerId battlerDef, enum BattlerId battlerAtk);
void JadeJourney_OnCatch(void);
void JadeJourney_OnEggBred(void);
void JadeJourney_OnRareCandy(void);
void JadeJourney_OnMegaEvolution(enum BattlerId battler);
void JadeJourney_OnRepel(void);
void JadeJourney_OnSoar(void);
void JadeJourney_OnSurfRaceWin(void);
void JadeJourney_OnMailDelivered(void);
void JadeJourney_OnMapEntered(void);
void JadeJourney_OnSeasonShown(u32 season);
void JadeJourney_ItemFound(void); // special, from the item ball and hidden item scripts

// The screen: from the Hall of Fame (src/hall_of_fame.c). saveAfter: write the Hall of Fame save when it closes (the
// Hall of Fame no longer saves before the team is shown); then the credits.
void JadeJourney_ShowRecord(bool32 saveAfter);

#endif // GUARD_JADE_JOURNEY_H
