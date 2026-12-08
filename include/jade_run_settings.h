#ifndef GUARD_JADE_RUN_SETTINGS_H
#define GUARD_JADE_RUN_SETTINGS_H

#include "constants/difficulty.h"

// Project Jade, goals 5 and 5b: the new-game settings screen (difficulty and Nuzlocke), shown after
// Birch's speech. The choices are held until NewGameInitData has wiped the save, then applied.

enum JadeRunSettingsRow
{
    JADE_RUN_ROW_DIFFICULTY,
    JADE_RUN_ROW_NUZLOCKE,
    JADE_RUN_ROW_START,
    JADE_RUN_ROW_COUNT,
};

struct JadeRunSettingsHelp
{
    const u8 *line1;
    const u8 *line2;
};

void CB2_JadeRunSettings(void);
void JadeRunSettings_SetPending(enum DifficultyLevel difficulty, bool32 nuzlocke);
void JadeRunSettings_ApplyPending(void);

// Goal 5b: after a lost Nuzlocke run. CB2_JadeRunLost shows the "journey ends" text, then the screen picks
// the next run's settings; SetPendingNextRun marks them so NewGameInitData keeps the trainer ID and park.
void CB2_JadeRunLost(void);
void JadeRunSettings_SetPendingNextRun(enum DifficultyLevel difficulty, bool32 nuzlocke);
bool32 JadeRunSettings_IsNextRun(void);
const u8 *JadeRunSettings_GetLostRunText(void);
bool32 JadeRun_IsNuzlocke(void);
// value: the tier (DIFFICULTY), on/off (NUZLOCKE), or whether it is the lost-run screen (START).
const struct JadeRunSettingsHelp *JadeRunSettings_GetHelp(enum JadeRunSettingsRow row, u32 value);

// Shown read-only in the Options menu (goal 5 feedback, 2026-12-08). A on a row opens a dialogue box
// with JadeRun_BuildSettingMessage's text (row: JADE_RUN_ROW_DIFFICULTY or JADE_RUN_ROW_NUZLOCKE).
const u8 *JadeRun_GetDifficultyName(enum DifficultyLevel difficulty);
void JadeRun_BuildSettingMessage(u8 *dst, enum JadeRunSettingsRow row);

#endif // GUARD_JADE_RUN_SETTINGS_H
