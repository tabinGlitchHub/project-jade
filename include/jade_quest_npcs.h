#ifndef GUARD_JADE_QUEST_NPCS_H
#define GUARD_JADE_QUEST_NPCS_H

#include "constants/jade_quest_npcs.h"

// Project Jade (G19-i): the user's own quests' people (src/jade_quest_npcs.c). Specials are listed in
// data/specials.inc; field_control_avatar.c calls the step hook.
void JadeQuestNpcs_OnStep(void);
bool32 JadeDaycare_HasIncubator(void);
u32 JadeDaycare_CountIncubated(bool32 hatchedOnly);
u32 JadeDaycare_UnhatchedFee(u32 slot, u32 *percent);

#endif // GUARD_JADE_QUEST_NPCS_H
