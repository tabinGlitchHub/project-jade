#ifndef GUARD_JADE_RIKI_H
#define GUARD_JADE_RIKI_H

// Project Jade, goal 12 (G12): Black Belt Riki in the coast house on Route 106 (flows/50-riki-training.md).
//
// The trial is a 1v1: the player picks one party Pokémon, the rest of the party is set aside for the battle
// (JadeRiki_StartTrial), and Riki's Imposter Ditto is raised to that Pokémon's level (JadeRiki_GetLevelShift).
// Afterwards the fighter, healed, goes back to its slot and the party is whole again (JadeRiki_EndTrial).
// The services: set one IV (or all six) to 31 or 0, and reset EVs to 0, with the stats recalculated at once.

// The 7 choices of Riki's stat menu, in its order.
enum JadeRikiStat
{
    JADE_RIKI_STAT_ALL,
    JADE_RIKI_STAT_HP,
    JADE_RIKI_STAT_ATK,
    JADE_RIKI_STAT_DEF,
    JADE_RIKI_STAT_SPATK,
    JADE_RIKI_STAT_SPDEF,
    JADE_RIKI_STAT_SPEED,
    JADE_RIKI_STAT_COUNT,
};

s32 JadeRiki_GetLevelShift(u32 trainerId);
bool32 JadeRiki_IsTrialActive(void);
bool32 JadeRiki_ShouldBoostImposter(u32 battler); // the trial's Ditto, after Imposter: +1 Speed (G12-b)
#if TESTING
void JadeRiki_SetTrialActiveForTest(bool32 active);
#endif
void JadeRiki_SetIv(struct Pokemon *mon, enum JadeRikiStat stat, bool32 max);
void JadeRiki_ResetEvs(struct Pokemon *mon);

// Specials (data/scripts/jade_riki.inc). Party slot in VAR_0x8004.
void JadeRiki_StartTrial(void);
void JadeRiki_EndTrial(void);
void JadeRiki_SetIvSpecial(void); // VAR_0x8005 stat (enum JadeRikiStat), VAR_0x8006 TRUE for 31, FALSE for 0
void JadeRiki_ResetEvsSpecial(void);

#endif // GUARD_JADE_RIKI_H
