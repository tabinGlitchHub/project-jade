#ifndef GUARD_JADE_DIFFICULTY_H
#define GUARD_JADE_DIFFICULTY_H

// Project Jade, goal 5: what each difficulty tier changes (jade/docs/ROADMAP.md goal 5, decisions G5-*).
//   Easy     trainers without an Easy team: levels -10%, IVs 0
//   Normal   vanilla
//   Hard     trainers without a Hard team: levels +10%, IVs 31. Smart AI, forced Set style, no bag in
//            trainer battles, hard level cap = the next gym leader's (Hard) ace level
//   Radical  trainers without a Radical team: levels +20%, IVs 31, 252 EVs in their two best stats.
//            Smart AI with prediction, Set style, no bag, hard level cap at the vanilla aces' levels
// Partner trainers (Steven at Mossdeep) are never changed.

struct Pokemon;

// TrainerGenerator.jadeBoostTier: JADE_TIER_BOOST_NONE, or the tier whose boost applies + 1.
#define JADE_TIER_BOOST_NONE 0
// Set on top of the tier for a weak trainer (G5-n): on Hard their Pokémon get IVs 10 instead of 31 (user, 2026-12-20).
#define JADE_TIER_BOOST_WEAK 0x80
#define JADE_WEAK_HARD_IVS 10
#define JADE_TIER_BOOST_TIER(boost) ((boost) & ~JADE_TIER_BOOST_WEAK)

u32 JadeTier_GetTrainerBoost(u16 trainerId);
u32 JadeTier_AdjustLevel(u32 level, u32 boost);
void JadeTier_AdjustMon(struct Pokemon *mon, u32 boost);
u32 JadeTier_GetTrainerAceLevel(u16 trainerId);
u64 JadeTier_GetExtraAiFlags(u16 trainerId);
bool32 JadeTier_ForcesSetStyle(void);
bool32 JadeTier_BlocksBagVsTrainers(void);
bool32 JadeTier_HasLevelCap(void);
u32 JadeTier_GetLevelCap(void);
// The cap for the next badge even when caps are off (Hard: the leader's ace; else the vanilla cap); the last one after them all.
u32 JadeTier_GetNextBadgeCap(void);

#endif // GUARD_JADE_DIFFICULTY_H
