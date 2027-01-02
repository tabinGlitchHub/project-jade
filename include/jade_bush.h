#ifndef GUARD_JADE_BUSH_H
#define GUARD_JADE_BUSH_H

// Project Jade (G3-p): the Secret Power bushes and the Kecleon's bet (src/jade_bush.c).

#define JADE_KECLEON_COUNT 7

struct JadeKecleon
{
    u16 item;
    u16 moves[MAX_MON_MOVES];
};

void JadeBush_OpenOnLoad(void);
bool32 JadeBush_OpenInFront(s32 x, s32 y);
const struct JadeKecleon *JadeKecleon_Get(u32 index);
void JadeKecleon_SetupBattle(void);
void JadeKecleon_TakeCaughtItem(void);

#endif // GUARD_JADE_BUSH_H
