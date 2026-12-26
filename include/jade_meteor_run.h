#ifndef GUARD_JADE_METEOR_RUN_H
#define GUARD_JADE_METEOR_RUN_H

// Project Jade, Theta chapter T5b: the meteor run (src/jade_meteor_run.c, jade/docs/design/THETA_CHAPTER.md §8b).
// Rayquaza flies north through space with the player on its back; the D-pad dodges meteors, A boosts (Dragon Rush)
// and smashes every meteor in the way. Hits cost HP by the rock's size (the HP by difficulty); at 0 HP the run starts over and the Nuggets
// picked up are lost (every difficulty). The run ends when the progress bar reaches the great meteor. On Radical the
// HP lost carries over to the Theta-Deoxys battle as damage to the lead, Rayquaza (user, 2026-12-25).

struct MeteorRunWave
{
    u16 at;          // travel units (one a frame, two in Dragon Rush) when the rock appears
    s16 x;           // screen x of its centre
    u8 size;         // 16, 32 or 64
    u8 frame;        // which rock of that size
    s8 vx;           // 1/16 px a frame
    u8 vy;           // 1/16 px a frame, on top of the scroll
};

struct JadeMeteorRunProgress
{
    s32 dist;        // toward the great meteor, METEOR_RUN_GOAL at the end
    u32 travel;      // flown in all: rocks appear by it
};

#define METEOR_RUN_INVULN   90     // frames after a hit when nothing hits

// What a meteor carries (rolled when it appears; only the gold one shows it). Collected only when Dragon Rush breaks it.
enum
{
    METEOR_LOOT_NONE,
    METEOR_LOOT_NUGGET,        // 30% of medium meteors
    METEOR_LOOT_BIG_NUGGET,    // 10% of big meteors
    METEOR_LOOT_GOLD,          // 5% of all meteors: a gold medium one, worth METEOR_GOLD_BIG_NUGGETS Big Nuggets
};
#define METEOR_GOLD_BIG_NUGGETS 10

// special JadeMeteorRun_Start (waitstate): fades the field out (or, if the script already faded the screen, fades in
// from that colour: T5's take-off ends in white), runs the screen, then continues the script on the
// field. VAR_RESULT is the HP lost on the run that reached the meteor, in % (also kept in VAR_JADE_METEOR_DAMAGE);
// VAR_0x8004 the Nuggets and VAR_0x8005 the Big Nuggets picked up, for the script to give; VAR_0x8006 the times
// the run started over.
void JadeMeteorRun_Start(void);
// The callback the run hands over to when it ends, its white fade still on screen (once; NULL: back to the script).
void JadeMeteorRun_SetNext(void (*cb)(void));

// special JadeMeteorRun_ApplyDamage, for the Theta-Deoxys battle (T7): on Radical, the party's lead loses the
// meteor run's VAR_JADE_METEOR_DAMAGE % of its max HP (never below 1). Other difficulties: nothing. Clears the var.
void JadeMeteorRun_ApplyDamage(void);

// The rules, apart from the screen (test/jade_meteor_run.c).
bool32 JadeMeteorRun_Advance(struct JadeMeteorRunProgress *p, bool32 rushing);
u32 JadeMeteorRun_Damage(u32 size);
u32 JadeMeteorRun_MaxHp(u32 difficulty);
u32 JadeMeteorRun_RollLoot(u32 size, u32 roll);     // roll: 0-99
u32 JadeMeteorRun_CarryOverHp(u32 hp, u32 maxHp, u32 damagePercent, u32 difficulty);
bool32 JadeMeteorRun_InApproach(const struct JadeMeteorRunProgress *p);
u32 JadeMeteorRun_Goal(void);
u32 JadeMeteorRun_NumWaves(void);
const struct MeteorRunWave *JadeMeteorRun_GetWave(u32 i);
u32 JadeMeteorRun_RockRadius(u32 size, u32 frame);

#endif // GUARD_JADE_METEOR_RUN_H
