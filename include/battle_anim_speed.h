#ifndef GUARD_BATTLE_ANIM_SPEED_H
#define GUARD_BATTLE_ANIM_SPEED_H

// Project Jade, goal 1: battle animation speed option (x1/x2/x4/x8).

// Extra passes the main loop has run (main.c: RunExtraBattleAnimFrames), and sound effects muted.
// For tests and debugging.
extern u32 gBattleAnimSpeedExtraPasses;
extern u32 gBattleAnimSpeedMutedSfx;

// TRUE while main.c runs an extra pass. BattleMainCB2 skips text printers then.
extern bool8 gBattleAnimSpeedInExtraPass;

// TRUE if this sound effect must not play: a battle animation is running sped up. Counts it.
// Called by sound.c: PlaySE*. Never mutes outside battle or the low-HP alarm.
bool32 BattleAnimSpeed_MuteSfx(u32 songNum);

// How many extra logic frames the main loop should run this frame. 0 = normal speed.
u32 BattleAnimSpeed_GetExtraFrames(void);

// TRUE while something in battle plays that runs at the animation speed: move/general/special anims,
// hit flash, ball throws, send-outs, the battle intro and a Pokémon fainting.
bool32 BattleAnimSpeed_IsAnimating(void);

// For the send-out waits in the battle controllers, in place of IsCryPlayingOrClearCrySongs: TRUE while a cry
// plays, except at x2/x4/x8 outside link and recorded battles, where the battle doesn't wait for the cry.
bool32 BattleAnimSpeed_IsCryHolding(void);

#endif // GUARD_BATTLE_ANIM_SPEED_H
