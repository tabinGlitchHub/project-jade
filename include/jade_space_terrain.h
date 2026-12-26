#ifndef GUARD_JADE_SPACE_TERRAIN_H
#define GUARD_JADE_SPACE_TERRAIN_H

#include "fpmath.h"

// Project Jade (G10-k): Space Terrain, the user's field for battles in space. It is on for the whole of any battle
// whose environment is BATTLE_ENVIRONMENT_SPACE (the Theta-Deoxys battle) and nothing replaces it: it starts with
// permanent sun (STATUS_FIELD_JADE_SPACE, TryFieldEffects), and in it
//  - terrain moves, weather moves, Weather Ball, sound moves, wind moves (the wind flag plus Air Slash and the
//    "wind" moves) and Ground moves (but Thousand Arrows and Thousand Waves) fail (JadeSpace_IsMoveBanned);
//  - no Ability or move changes the weather or sets a terrain;
//  - Normal and Fighting contact moves are 1 accuracy stage down; Flying types and Levitate 1 evasion stage up;
//  - Vacuum Wave has 1.5x power, Ice and Rock moves 1.1x; Water moves are Ice moves;
//  - Psychic types are 5% faster.
bool32 JadeSpace_ShouldStart(void);
bool32 JadeSpace_IsActive(void);
bool32 JadeSpace_TryRestoreSun(void); // in battle_util.c: after Delta Stream's winds, the sun again
bool32 JadeSpace_IsMoveBanned(enum Move move);
s32 JadeSpace_AccuracyStageCut(enum Move move);
s32 JadeSpace_EvasionStageBonus(enum BattlerId battlerDef, enum Ability abilityDef);
uq4_12_t JadeSpace_PowerModifier(enum Move move, enum Type moveType);
u32 JadeSpace_ModifySpeed(enum BattlerId battler, u32 speed);
enum Type JadeSpace_ModifyMoveType(enum Type type);

#endif // GUARD_JADE_SPACE_TERRAIN_H
