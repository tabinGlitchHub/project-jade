#ifndef GUARD_JADE_DEV_H
#define GUARD_JADE_DEV_H

// Project Jade developer test tools (src/jade_dev.c). Never active in release builds.

// gJadeDevBootMode, set by jade.py in a copy of the built ROM.
#define JADE_DEV_BOOT_NONE   0
#define JADE_DEV_BOOT_BATTLE 1 // `jade.py play --battle`: Route 101, the Jade battle test
#define JADE_DEV_BOOT_ROGUE  2 // `jade.py play --rogue`: Oldale's west exit, the rogue Zorua scenes (G10-a)
#define JADE_DEV_BOOT_DEXNAV 3 // `jade.py play --dexnav`: Route 102's tall grass, every species seen, DexNav ready (G14)
#define JADE_DEV_BOOT_RIKI   4 // `jade.py play --riki`: Route 106 at Riki's door, just after the first sail to Dewford (G12)

extern const volatile u8 gJadeDevBootMode;

bool32 JadeDev_IsBootRom(void);
void JadeDev_StartBoot(void);
void JadeDev_OnNewGame(void);

#endif // GUARD_JADE_DEV_H
