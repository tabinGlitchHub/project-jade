#ifndef GUARD_JADE_SIM_CHAMBER_H
#define GUARD_JADE_SIM_CHAMBER_H

// Project Jade (G34): the Space Center's simulation chamber (src/jade_sim_chamber.c, flow 97 §C).

#define JADE_SIM_LEVEL       50 // both sides, as the Battle Frontier's Lv. 50 rooms (user, 2026-12-31)
#define JADE_SIM_CANDIDATES  5
#define JADE_SIM_ROUNDS      3  // three of the five, one after another, no healing between
#define JADE_SIM_PARTY_SIZE  3

bool32 JadeSim_IsActive(void); // the player is in the chamber (only its gauntlet battles there)
u16 JadeSim_GetCandidate(u32 index);
void JadeSim_CapLevel(struct Pokemon *mon, u32 cap);

// specials
u16 JadeSim_CanEnter(void);
void JadeSim_Prepare(void);
void JadeSim_Restore(void);
void JadeSim_PickCandidates(void);
u16 JadeSim_GetRoundCandidate(void);
u16 JadeSim_PickReward(void);

#endif // GUARD_JADE_SIM_CHAMBER_H
