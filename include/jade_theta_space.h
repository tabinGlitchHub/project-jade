#ifndef GUARD_JADE_THETA_SPACE_H
#define GUARD_JADE_THETA_SPACE_H

// Project Jade, Theta chapter T6 (draft B, user 2026-12-25): the space cutscene after the meteor run. Side view:
// Rayquaza roars with the player on its back and Mega Evolves; Dragon Ascent on the move's own battle background
// (BG_COSMIC with its green blend) through the great meteor; the meteor shatters; Mega Rayquaza from behind faces
// Theta-Deoxys, rising out of the pieces. Then the battle (T7). src/jade_theta_space.c, graphics from
// jade/tools/theta_space_gfx.py.

// special JadeThetaSpace_Start: the cutscene on its own (follow with waitstate); it fades in from the colour the
// screen is already faded to, and hands back to the script on black.
void JadeThetaSpace_Start(void);
// special JadeThetaSpace_StartAfterRun: the meteor run, then straight into the cutscene from its white fade (follow
// with waitstate). The run's results are in the same vars as after JadeMeteorRun_Start.
void JadeThetaSpace_StartAfterRun(void);

// T7: where the scene goes when it ends, once (NULL, the default: back to the script); and an entry from a black
// screen anywhere (after a lost battle).
void JadeThetaSpace_SetNext(void (*cb)(void));
void CB2_JadeThetaSpace_FromBlack(void);

// The scene's length in frames, for tests and captures.
u32 JadeThetaSpace_Length(void);

#endif // GUARD_JADE_THETA_SPACE_H
