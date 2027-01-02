#ifndef GUARD_JADE_THETA_H
#define GUARD_JADE_THETA_H

// Project Jade (G10-k): the post-game Theta chapter: Prof. Cozmo, the Space Center, Zinnia, Rayquaza and
// Theta-Deoxys. Plan: jade/docs/design/THETA_CHAPTER.md; flow 97. The scenes are in data/scripts/jade_theta.inc.

// Every step in the field (TryStartStepCountScript): counts toward the chapter's two PokéNav calls, Prof. Cozmo's
// (300 steps after the Hall of Fame) and the Space Center's (500 steps after the sample is handed over). Returns
// the call's script once the steps are up, wherever the player is (quest calls ring anywhere); NULL otherwise.
const u8 *JadeTheta_GetStepScript(void);

// Quest 1's Shelgon: its level on this difficulty (Lv55 Normal and Easy, +10% Hard, +20% Radical), and the special
// that puts it in VAR_0x8004 for the den's createmon.
u32 JadeTheta_ShelgonLevel(void);
void JadeTheta_GetShelgonLevel(void);

// Quest 4 (T9): Kyogre or Groudon (or Rayquaza) caught, or defeated in a Nuzlocke run; the special for a won battle
// with one (VAR_0x8004 = species: outside a Nuzlocke it comes back JADE_LEGEND_RETURN_STEPS later); the step count.
bool32 JadeTheta_IsLegendDone(u32 species);
void JadeTheta_OnLegendDefeated(void);
void JadeTheta_StepLegendReturns(void);

// T5: Rayquaza joins for the trip to space. JadeTheta_RayquazaJoins (special; the party must have room) puts it in
// front as the lent lead: Lv70, IVs 31, Dragon Ascent, Dragon Dance, Dragon Rush, Tailwind, the player's ID so it
// obeys; marked as lent (JadeRogue_SetLentPartnerMon: its faint is no Nuzlocke death, it can't evolve, battles' ends
// leave it). JadeTheta_RayquazaLeaves takes it out again. JadeTheta_SendChosenMonToPC (special): the party's
// VAR_0x8004 slot goes to the PC for good (user, O10); VAR_RESULT FALSE if the boxes are full.
struct Pokemon;
void JadeTheta_RayquazaJoins(void);
void JadeTheta_RayquazaLeaves(void);
void JadeTheta_SendChosenMonToPC(void);
bool32 JadeTheta_IsLentRayquaza(struct Pokemon *mon);

// T7: the Theta-Deoxys battle (FLAG_JADE_THETA_BATTLE). JadeTheta_StartSpaceAndBattle (special, waitstate): the
// meteor run, the space scene and the battle, back to the script after the catch; a loss replays the scene and the
// battle (in a Nuzlocke run it whites out). JadeTheta_StartSpaceBattle: the same without the run. In the battle the
// wild Deoxys's HP stops at JadeTheta_DeoxysHpFloor (1%, JadeRogue_ClampDamage) and any ball catches it there;
// JadeTheta_TopUpBalls gives a Cherish Ball when the bag has no balls (TRUE if it did).
bool32 JadeTheta_IsDeoxysBattle(void);
// TRUE in that battle when losing only replays it (not a Nuzlocke run): no money lost, no whiteout text
bool32 JadeTheta_IsReplayLoss(void);
u32 JadeTheta_DeoxysLevel(void);
u32 JadeTheta_DeoxysHpFloor(u32 maxHp);
bool32 JadeTheta_ShouldPromptCatch(void); // end of turn: Deoxys at its floor, throw a ball
bool32 JadeTheta_IsCatchGuaranteed(u32 battler);
bool32 JadeTheta_TopUpBalls(void);
void JadeTheta_GiveCherishBallIfNoBalls(void);
void JadeTheta_CreateDeoxys(void);
void JadeTheta_SetRayquazaForm(u32 species);
void JadeTheta_StartSpaceAndBattle(void);
void JadeTheta_StartSpaceBattle(void);

extern const u8 JadeTheta_EventScript_CozmoCall[];
extern const u8 JadeTheta_EventScript_DistantRoar[];
extern const u8 JadeTheta_EventScript_SpaceCenterCall[];

void JadeTheta_QueueDeoxysAura(void); // +1 to its five stats, the totem aura (G10-l)

#endif // GUARD_JADE_THETA_H
