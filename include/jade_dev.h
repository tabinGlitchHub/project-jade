#ifndef GUARD_JADE_DEV_H
#define GUARD_JADE_DEV_H

// Project Jade developer test tools (src/jade_dev.c). Never active in release builds.

extern const volatile u8 gJadeDevBootBattle;

bool32 JadeDev_IsBootBattleRom(void);
void JadeDev_StartBootBattle(void);
void JadeDev_OnNewGame(void);

#endif // GUARD_JADE_DEV_H
