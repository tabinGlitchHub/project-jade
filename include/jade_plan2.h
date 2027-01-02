#ifndef GUARD_JADE_PLAN2_H
#define GUARD_JADE_PLAN2_H

// Project Jade (G19-w, flow 85): Quest plan 2's 19 side quests and 12 requests (jade/docs/design/QUEST_PLAN_2.md).
// Scripts: data/scripts/jade_plan2.inc. Each quest keeps its progress in its stage and the FLAG_JADE_P2_* flags; the
// requests pick the day's (or week's) task from the clock, so no var is needed.

#include "constants/jade_plan2.h"

const u8 *JadePlan2_GetStepScript(void);
s32 JadePlan2_GetLevelShift(u16 trainerId);
bool32 JadePlan2_FieldNotesDone(u32 list); // 0, 1, 2: the three lists of Field notes
u32 JadePlan2_CountSeen(u32 list);
u32 JadePlan2_GetTask(u32 request);
bool32 JadePlan2_CheckTask(u32 request);
bool32 JadePlan2_IsWeeklyDone(u32 request);
void JadePlan2_StampWeek(u32 request);
u32 JadePlan2_GetCourierMap(void);
u32 JadePlan2_GetHerSpinda(void);

#endif // GUARD_JADE_PLAN2_H
