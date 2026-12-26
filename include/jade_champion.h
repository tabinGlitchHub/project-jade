#ifndef GUARD_JADE_CHAMPION_H
#define GUARD_JADE_CHAMPION_H

#include "constants/jade_champion.h"

// Project Jade (goal 11): the champion system (jade/docs/KNOWLEDGE.md, flows/00-project-map.md G11).
//
// State: FLAG_JADE_CHAMPION (the player holds the title), FLAG_JADE_CHAMPION_ONCE, FLAG_JADE_CHAMPION_FIXED (a
// champion other than the player is seated: VAR_JADE_CHAMPION), FLAG_JADE_LEAGUE_PENDING (a challenger waits:
// VAR_JADE_CHAMPION), FLAG_JADE_DEFENDING (a title defence battle is under way), VAR_JADE_E4_LINEUP (gym
// leaders standing in for promoted Elite Four members), VAR_JADE_LEAGUE_STEPS, VAR_JADE_TITLE_DEFENCES.

bool32 JadeChampion_IsChampion(void);
u32 JadeChampion_GetTrainerId(u32 candidate);
// The player has met this candidate, in the story or in the champion room (G22: who sends mail).
bool32 JadeChampion_HasMet(u32 candidate);
u32 JadeChampion_GetStandIn(u32 room);
u32 JadeChampion_GetStandInTrainerId(u32 leader);
// battle_setup.c CreateNPCTrainerParty: levels to add to a gym leader standing in an Elite Four room, so their
// ace matches the replaced member's (0 for every other trainer).
s32 JadeChampion_GetStandInLevelShift(u32 trainerId);

// Perks while champion: one more halving of Poké Mart prices, the Amulet Coin's double prize money, x1.15 exp
// and x1.1 catch odds.
u32 JadeChampion_ShopPriceShift(void);
bool32 JadeChampion_DoublesPrizeMoney(void);
s32 JadeChampion_ApplyExpBoost(s32 exp);
u32 JadeChampion_ApplyCatchBoost(u32 odds);

// The {PLAYER_TITLE} text placeholder: "CHAMPION {PLAYER}" while champion, else "{PLAYER}".
const u8 *JadeChampion_GetPlayerTitleText(void);
// The {CHAMP_HAIL} placeholder, put in front of a line: "Oh! CHAMPION {PLAYER}!" and a new box while champion,
// else nothing.
const u8 *JadeChampion_GetChampionHailText(void);
// The {TRAINER_TITLE} placeholder: "CHAMPION" while champion, else "TRAINER" (the League's guards).
const u8 *JadeChampion_GetTrainerTitleText(void);
// battle_message.c: "CHALLENGER" in place of the opponent's trainer class during a title defence, else NULL.
const u8 *JadeChampion_GetOpponentClassName(void);

// overworld.c CB2_WhiteOut, before DoWhiteOut (the location is still the battle's map): a lost defence loses the
// title to the challenger; losing to an Elite Four member after the first title promotes them to champion (and a
// player who holds the title loses it).
void JadeChampion_OnWhiteOut(void);

// field_control_avatar.c TryStartStepCountScript: the League's call (a challenger is waiting) or the call
// that takes the title away for absence. NULL when there is none this step.
const u8 *JadeChampion_GetStepScript(void);

// Specials (data/specials.inc), used by data/scripts/jade_champion.inc and the League maps.
void JadeChampion_PickChampion(void);
void JadeChampion_SetupChampionRoom(void);
void JadeChampion_SetupE4Room(void);
void JadeChampion_GetStandInState(void);
void JadeChampion_SetRoomDefeated(void);
void JadeChampion_OnChampionDefeated(void);
void JadeChampion_BufferName(void);
void JadeChampion_GetLeagueState(void);
void JadeChampion_StartDefence(void);
void JadeChampion_LoseTitleForAbsence(void);

// Dev tools for the debug menu's champion scripts (callnative).
struct ScriptContext;
void JadeChampion_DevQueueChallenger(struct ScriptContext *ctx);
void JadeChampion_DevAbsenceSoon(struct ScriptContext *ctx);
void JadeChampion_DevPromoteEliteFour(struct ScriptContext *ctx);
void JadeChampion_DevNeverChampion(struct ScriptContext *ctx);

extern const u8 JadeChampion_EventScript_LeagueCall[];
extern const u8 JadeChampion_EventScript_AbsenceCall[];

#endif // GUARD_JADE_CHAMPION_H
