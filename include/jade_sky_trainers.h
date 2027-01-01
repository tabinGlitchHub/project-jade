#ifndef GUARD_JADE_SKY_TRAINERS_H
#define GUARD_JADE_SKY_TRAINERS_H

// Project Jade (G13-o): Sky Trainers met while soaring. See jade/docs/flows/60-soaring.md.
//   - Two of the five are out each day, each by a route's marker, waiting to be flown into; they never come to the
//     rider themselves (the day and the Trainer ID pick who and where).
//   - Their battles are Sky Battles: only the player's Flying-type and Levitate Pokémon take part, and no one
//     battles without one. Moves that need the ground fail (the expansion's skyBattleBanned).
//   - Their teams follow the Badges (JadeSky_GetTier): more Pokémon and higher levels, each at the stage its level
//     has reached, with its last level-up moves that work in the sky.
//   - Each gives Feathers and a Gem once a day (the beaten flags are daily flags).

struct Pokemon;

#define JADE_SKY_TRAINER_COUNT    5
#define JADE_SKY_PER_DAY          2
#define JADE_SKY_TEAM_SLOTS       5
#define JADE_SKY_TIER_COUNT       5   // up to 5 Badges, 6, 7, 8, after the Hall of Fame

struct JadeSkyDay
{
    u8 trainer[JADE_SKY_PER_DAY];   // index into the Sky Trainers
    u8 post[JADE_SKY_PER_DAY];      // n-th route spot of the soaring map
};

void JadeSky_GetDay(u32 day, u32 numPosts, struct JadeSkyDay *out);
void JadeSky_GetToday(u32 numPosts, struct JadeSkyDay *out);
u32 JadeSky_GetTier(void);
u32 JadeSky_GetPartySize(u32 tier);
u32 JadeSky_GetAceLevel(u32 tier);

u16 JadeSky_GetTrainerId(u32 index);
bool32 JadeSky_IsSkyTrainer(u16 trainerId);
bool32 JadeSky_IsFemale(u32 index);
const u8 *JadeSky_GetIntroText(u32 index);
const u8 *JadeSky_GetDefeatText(u32 index);
const u8 *JadeSky_GetRefuseText(u32 index);
u16 JadeSky_GetTeamSpecies(u32 index, u32 slot, u32 level);   // SPECIES_NONE for an empty slot

bool32 JadeSky_IsBeaten(u32 slot);
void JadeSky_SetBeaten(u32 slot);

void JadeSky_BuildParty(struct Pokemon *party, u16 trainerId, u32 tier);
bool32 JadeSky_CanMonBattle(struct Pokemon *mon);
bool32 JadeSky_PlayerCanBattle(void);
void JadeSky_PreparePlayerParty(void);
void JadeSky_RestorePlayerParty(void);
bool32 JadeSky_IsPartyPrepared(void);
void JadeSky_DebugGroundParty(void);

// Gives today's rewards for the trainer and writes "NAME gave you ..." into dest.
void JadeSky_GiveRewards(u32 index, u32 tier, u8 *dest);
bool32 JadeSky_GiveRewardItems(u32 index, u32 tier);
void JadeSky_GetRewards(u32 index, u32 tier, u16 *feather, u32 *featherCount, u16 *gem, u32 *gemCount);

#endif // GUARD_JADE_SKY_TRAINERS_H
