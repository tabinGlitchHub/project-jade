#include "global.h"
#include "data.h"
#include "difficulty.h"
#include "event_data.h"
#include "jade_difficulty.h"
#include "pokemon.h"
#include "constants/battle_ai.h"
#include "constants/flags.h"
#include "constants/opponents.h"

// Project Jade, goal 5: difficulty tier rules. Summary in include/jade_difficulty.h.

#include "data/jade_weak_trainers.h"

static bool32 IsWeakTrainer(u16 trainerId)
{
    for (u32 i = 0; i < ARRAY_COUNT(sJadeWeakTrainers); i++)
    {
        if (sJadeWeakTrainers[i] == trainerId)
            return TRUE;
    }
    return FALSE;
}

static bool32 IsBoostTier(enum DifficultyLevel tier)
{
    return tier == DIFFICULTY_EASY || tier == DIFFICULTY_HARD || tier == DIFFICULTY_RADICAL;
}

static bool32 IsHardOrRadical(void)
{
    enum DifficultyLevel tier = GetCurrentDifficultyLevel();
    return tier == DIFFICULTY_HARD || tier == DIFFICULTY_RADICAL;
}

// A trainer the user wrote a team for (a "Difficulty: Hard" block, say) plays that team as written.
// Every other opponent plays its Normal team with the tier's boost.
u32 JadeTier_GetTrainerBoost(u16 trainerId)
{
    enum DifficultyLevel tier = GetCurrentDifficultyLevel();

    if (!IsBoostTier(tier) || IsPartnerTrainerId(trainerId))
        return JADE_TIER_BOOST_NONE;
    if (GetTrainerDifficultyLevel(SanitizeTrainerId(trainerId)) == tier)
        return JADE_TIER_BOOST_NONE;
    return (tier + 1) | (IsWeakTrainer(SanitizeTrainerId(trainerId)) ? JADE_TIER_BOOST_WEAK : 0);
}

// Level change in percent, rounded to the nearest level (Lv15: Easy 13, Hard 17, Radical 18).
u32 JadeTier_AdjustLevel(u32 level, u32 boost)
{
    u32 change;

    switch (JADE_TIER_BOOST_TIER(boost))
    {
    case DIFFICULTY_EASY + 1:
        change = (level * 10 + 50) / 100;
        return (level > change) ? level - change : 1;
    case DIFFICULTY_HARD + 1:
        change = (level * 10 + 50) / 100;
        break;
    case DIFFICULTY_RADICAL + 1:
        change = (level * 20 + 50) / 100;
        break;
    default:
        return level;
    }
    return min(level + change, MAX_LEVEL);
}

// IVs and EVs for a boosted trainer Pokémon. Call before CalculateMonStats.
void JadeTier_AdjustMon(struct Pokemon *mon, u32 boost)
{
    u32 i, value;
    bool32 weak = (boost & JADE_TIER_BOOST_WEAK) != 0;

    boost = JADE_TIER_BOOST_TIER(boost);
    if (boost == JADE_TIER_BOOST_NONE)
        return;

    // Easy 0, Hard and Radical 31; a weak trainer (G5-n) gets 10 on Hard (and no EVs, which Hard never gives)
    if (boost == DIFFICULTY_EASY + 1)
        value = 0;
    else if (weak && boost == DIFFICULTY_HARD + 1)
        value = JADE_WEAK_HARD_IVS;
    else
        value = MAX_PER_STAT_IVS;
    for (i = 0; i < NUM_STATS; i++)
        SetMonData(mon, MON_DATA_HP_IV + i, &value);

    if (boost == DIFFICULTY_RADICAL + 1)
    {
        // 252 EVs in the two highest base stats and the last 6 in the third (stat order breaks ties).
        const struct SpeciesInfo *info = &gSpeciesInfo[GetMonData(mon, MON_DATA_SPECIES)];
        u32 base[NUM_STATS] = {info->baseHP, info->baseAttack, info->baseDefense,
                               info->baseSpeed, info->baseSpAttack, info->baseSpDefense};
        u32 evs[NUM_STATS] = {0};
        static const u8 sSpread[] = {MAX_PER_STAT_EVS, MAX_PER_STAT_EVS, MAX_TOTAL_EVS - 2 * MAX_PER_STAT_EVS};
        u32 rank, best;

        for (rank = 0; rank < ARRAY_COUNT(sSpread); rank++)
        {
            best = NUM_STATS;
            for (i = 0; i < NUM_STATS; i++)
            {
                if (evs[i] == 0 && (best == NUM_STATS || base[i] > base[best]))
                    best = i;
            }
            evs[best] = sSpread[rank];
        }
        for (i = 0; i < NUM_STATS; i++)
            SetMonData(mon, MON_DATA_HP_EV + i, &evs[i]);
    }
}

// Highest level in the trainer's party for the current tier, boost included. 0 if it has no party.
u32 JadeTier_GetTrainerAceLevel(u16 trainerId)
{
    const struct Trainer *trainer = GetTrainerStructFromId(trainerId);
    u32 boost = JadeTier_GetTrainerBoost(trainerId);
    u32 count = trainer->poolSize ? trainer->poolSize : trainer->partySize;
    u32 i, ace = 0;

    if (trainer->party == NULL)
        return 0;
    for (i = 0; i < count; i++)
        ace = max(ace, JadeTier_AdjustLevel(trainer->party[i].lvl, boost));
    return ace;
}

u64 JadeTier_GetExtraAiFlags(u16 trainerId)
{
    if (IsPartnerTrainerId(trainerId))
        return 0;

    switch (GetCurrentDifficultyLevel())
    {
    case DIFFICULTY_HARD:
        return AI_FLAG_SMART_TRAINER;
    case DIFFICULTY_RADICAL:
        return AI_FLAG_SMART_TRAINER | AI_FLAG_PREDICTION;
    default:
        return 0;
    }
}

bool32 JadeTier_ForcesSetStyle(void)
{
    return IsHardOrRadical();
}

// Hard and Radical, or BATTLE ITEMS off (G24-c).
bool32 JadeTier_BlocksBagVsTrainers(void)
{
    return IsHardOrRadical() || FlagGet(FLAG_JADE_NO_BATTLE_ITEMS);
}

// The cap is the level of the next gym leader's ace: the vanilla level on Radical (15, 19 … 58),
// the leader's Hard team on Hard. Easy and Normal have one only with LEVEL CAP on (G24-c): the level of the ace
// the player will meet there.
static const struct {
    u16 flag;
    u16 trainerId;
    u8 vanillaCap;
} sLevelCaps[] =
{
    {FLAG_BADGE01_GET, TRAINER_ROXANNE_1,       15},
    {FLAG_BADGE02_GET, TRAINER_BRAWLY_1,        19},
    {FLAG_BADGE03_GET, TRAINER_WATTSON_1,       24},
    {FLAG_BADGE04_GET, TRAINER_FLANNERY_1,      29},
    {FLAG_BADGE05_GET, TRAINER_NORMAN_1,        31},
    {FLAG_BADGE06_GET, TRAINER_WINONA_1,        33},
    {FLAG_BADGE07_GET, TRAINER_TATE_AND_LIZA_1, 42},
    {FLAG_BADGE08_GET, TRAINER_JUAN_1,          46},
    {FLAG_IS_CHAMPION, TRAINER_WALLACE,         58},
};

u32 JadeTier_GetNextBadgeCap(void)
{
    u32 i, ace;

    for (i = 0; i < ARRAY_COUNT(sLevelCaps); i++)
    {
        if (FlagGet(sLevelCaps[i].flag))
            continue;
        if (GetCurrentDifficultyLevel() != DIFFICULTY_HARD)
            return sLevelCaps[i].vanillaCap;
        ace = JadeTier_GetTrainerAceLevel(sLevelCaps[i].trainerId);
        return ace ? ace : sLevelCaps[i].vanillaCap;
    }
    return sLevelCaps[ARRAY_COUNT(sLevelCaps) - 1].vanillaCap;
}

bool32 JadeTier_HasLevelCap(void)
{
    return IsHardOrRadical() || FlagGet(FLAG_JADE_LEVEL_CAP);
}

u32 JadeTier_GetLevelCap(void)
{
    enum DifficultyLevel tier = GetCurrentDifficultyLevel();
    u32 i, ace;

    if (!JadeTier_HasLevelCap())
        return MAX_LEVEL;

    for (i = 0; i < ARRAY_COUNT(sLevelCaps); i++)
    {
        if (FlagGet(sLevelCaps[i].flag))
            continue;
        if (tier == DIFFICULTY_RADICAL)
            return sLevelCaps[i].vanillaCap;
        ace = JadeTier_GetTrainerAceLevel(sLevelCaps[i].trainerId);
        return ace ? ace : sLevelCaps[i].vanillaCap;
    }
    return MAX_LEVEL;
}
