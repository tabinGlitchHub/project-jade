#ifndef GUARD_JADE_RUN_SETTINGS_H
#define GUARD_JADE_RUN_SETTINGS_H

#include "constants/difficulty.h"

// Project Jade, goals 5, 5b and 24 (G24-c): a run's settings, picked in steps after Birch's speech or after a lost
// Nuzlocke run, then fixed. The choices are held until NewGameInitData has wiped the save, then applied.

struct JadeOption;

enum JadeRunSettingsRow
{
    JADE_RUN_ROW_DIFFICULTY,
    JADE_RUN_ROW_NUZLOCKE,
    JADE_RUN_ROW_DEXNAV,        // (G14) only a Nuzlocke run may turn it off
    JADE_RUN_ROW_LEVEL_CAP,     // Hard and Radical always have one
    JADE_RUN_ROW_PARTY_EXP,
    JADE_RUN_ROW_BATTLE_ITEMS,  // Hard and Radical never allow them in trainer battles
    JADE_RUN_ROW_SLEEP_CLAUSE,
    JADE_RUN_ROW_INVERSE_TYPES,
    JADE_RUN_ROW_TEXT_SPEED,    // (G24-m) the SPEED step: Options that can change later, so not on the RUN page
    JADE_RUN_ROW_ANIMATIONS,
    JADE_RUN_ROW_COUNT,
};

#define JADE_RUN_RULE_ROWS JADE_RUN_ROW_TEXT_SPEED // the rows that are the run's rules (the Options menu's RUN page)

enum JadeRunStep
{
    JADE_RUN_STEP_DIFFICULTY,
    JADE_RUN_STEP_NUZLOCKE,
    JADE_RUN_STEP_LEVELING,
    JADE_RUN_STEP_BATTLE_RULES,
    JADE_RUN_STEP_SPEED,
    JADE_RUN_STEP_READY,
    JADE_RUN_STEP_COUNT,
};

// The player's own choices: what Hard and Radical force is not stored. All FALSE is the game as it was before the
// setting existed.
struct JadeRunSettings
{
    u8 difficulty;
    bool8 nuzlocke;
    bool8 dexNavOff;
    bool8 levelCap;
    bool8 partyExp;
    bool8 noBattleItems;
    bool8 sleepClause;
    bool8 inverseTypes;
    u8 textSpeed;   // OPTIONS_TEXT_SPEED_* + 1; 0: left as the new game sets it (MID)
    u8 animations;  // OPTIONS_ANIM_SPEED_* + 1, or BATTLE_SCENE_CHOICE_OFF + 1; 0: left as it is (x1)
};

void CB2_JadeRunSettings(void);
void JadeRunSettings_SetPending(const struct JadeRunSettings *settings);
void JadeRunSettings_ApplyPending(void);
void JadeRunSettings_GetCurrent(struct JadeRunSettings *dst); // this save's

// Goal 5b: after a lost Nuzlocke run. CB2_JadeRunLost shows the "journey ends" text, then the steps pick
// the next run's settings; SetPendingNextRun marks them so NewGameInitData keeps the trainer ID and park.
void CB2_JadeRunLost(void);
void JadeRunSettings_SetPendingNextRun(const struct JadeRunSettings *settings);
bool32 JadeRunSettings_IsNextRun(void);
const u8 *JadeRunSettings_GetLostRunText(void);

bool32 JadeRun_IsNuzlocke(void);
bool32 JadeRun_IsInverse(void);

// The steps' logic (also for the tests). An option's get and set work on the choices being made, not on the save.
struct JadeRunSettings *JadeRunSettings_GetChoices(void);
const struct JadeOption *JadeRunSettings_GetOption(enum JadeRunSettingsRow row);
u32 JadeRunSettings_GetStepRows(enum JadeRunStep step, u8 *rows); // rows: JADE_RUN_ROW_COUNT entries
const u8 *JadeRunSettings_GetStepName(enum JadeRunStep step);
const u8 *JadeRunSettings_GetStepHints(enum JadeRunStep step);
const u8 *const *JadeRunSettings_GetReadyHelp(bool32 nextRun); // two lines

// Help lines per value, also used by the Options menu's RUN page.
extern const u8 *const gJadeRunHelp_LevelCap[2][2];
extern const u8 *const gJadeRunHelp_PartyExp[2][2];
extern const u8 *const gJadeRunHelp_BattleItems[2][2];
extern const u8 *const gJadeRunHelp_SleepClause[2][2];
extern const u8 *const gJadeRunHelp_InverseTypes[2][2];

// The Options menu's dialogue box for a row of the RUN page (JADE_RUN_ROW_DIFFICULTY, _NUZLOCKE or _DEXNAV).
const u8 *JadeRun_GetDifficultyName(enum DifficultyLevel difficulty);
void JadeRun_BuildSettingMessage(u8 *dst, enum JadeRunSettingsRow row);

#endif // GUARD_JADE_RUN_SETTINGS_H
