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

extern const u8 JadeTheta_EventScript_CozmoCall[];
extern const u8 JadeTheta_EventScript_DistantRoar[];
extern const u8 JadeTheta_EventScript_SpaceCenterCall[];

#endif // GUARD_JADE_THETA_H
