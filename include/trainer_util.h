#ifndef GUARD_TRAINER_UTIL_H
#define GUARD_TRAINER_UTIL_H

struct TrainerGenerator
{
    u8 gender:6;
    u8 smartTera:1;
    u8 isFrontier:1;
    u8 trainerClass;
    u8 jadeBoostTier; // Project Jade, goal 5: JADE_TIER_BOOST_NONE or a tier boost (include/jade_difficulty.h)
    s8 jadeLevelShift; // Project Jade, goal 11: levels added after the boost (a gym leader in an Elite Four room)
    u8 name[TRAINER_NAME_LENGTH + 1];
    struct OriginalTrainerId otID;
    rng_value_t localRngState;
};

rng_value_t GeneratePartySeed(const struct Trainer *trainer);
void GenerateMonFromTrainerMon(struct Pokemon *mon, const struct TrainerMon *trainerMon, struct TrainerGenerator *trainer);
u32 GeneratePersonalityForGender(u32 gender, u32 species, u32 genderRng);
void ModifyPersonalityForNature(u32 *personality, s32 newNature);
bool32 SetCorrectAbilityNum(struct Pokemon *mon, enum Species species, enum Ability ability);
void MakeTrainerGenerator(struct TrainerGenerator *trainerGen, const struct Trainer *trainer);
void MakePartnerGenerator(struct TrainerGenerator *trainerGen, const struct Trainer *partner);

#endif // GUARD_TRAINER_UTIL_H
