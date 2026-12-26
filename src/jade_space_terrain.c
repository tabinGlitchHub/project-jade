// Project Jade (G10-k): Space Terrain. The rules are listed in include/jade_space_terrain.h; the battle engine asks
// these functions at each point (battle_util.c, battle_main.c, battle_move_resolution.c, battle_ai_main.c).
#include "global.h"
#include "battle.h"
#include "battle_util.h"
#include "move.h"
#include "jade_space_terrain.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_move_effects.h"
#include "constants/moves.h"

bool32 JadeSpace_ShouldStart(void)
{
    return gBattleEnvironment == BATTLE_ENVIRONMENT_SPACE
        && !(gFieldStatuses & STATUS_FIELD_JADE_SPACE)
        && !HasAnyBattleFlags(BATTLE_TYPE_SAFARI);
}

bool32 JadeSpace_IsActive(void)
{
    return gMain.inBattle && (gFieldStatuses & STATUS_FIELD_JADE_SPACE);
}

// The wind flag misses some moves the user counts as wind (Air Slash was named)
static bool32 IsSpaceWindMove(enum Move move)
{
    switch (move)
    {
    case MOVE_AIR_SLASH:
    case MOVE_OMINOUS_WIND:
    case MOVE_SILVER_WIND:
    case MOVE_RAZOR_WIND:
        return TRUE;
    default:
        return IsWindMove(move);
    }
}

bool32 JadeSpace_IsMoveBanned(enum Move move)
{
    if (!JadeSpace_IsActive())
        return FALSE;

    switch (GetMoveEffect(move))
    {
    case EFFECT_WEATHER:
    case EFFECT_WEATHER_AND_SWITCH:
    case EFFECT_WEATHER_BALL:
    case EFFECT_TERRAIN:
    case EFFECT_TERRAIN_PULSE:
    case EFFECT_STEEL_ROLLER:
        return TRUE;
    default:
        break;
    }

    if (IsSoundMove(move) || IsSpaceWindMove(move))
        return TRUE;

    return GetBattleMoveType(move) == TYPE_GROUND && move != MOVE_THOUSAND_ARROWS && move != MOVE_THOUSAND_WAVES;
}

s32 JadeSpace_AccuracyStageCut(enum Move move)
{
    enum Type type;

    if (!JadeSpace_IsActive() || !MoveMakesContact(move))
        return 0;
    type = GetBattleMoveType(move);
    return (type == TYPE_NORMAL || type == TYPE_FIGHTING) ? 1 : 0;
}

s32 JadeSpace_EvasionStageBonus(enum BattlerId battlerDef, enum Ability abilityDef)
{
    if (!JadeSpace_IsActive())
        return 0;
    return (IS_BATTLER_OF_TYPE(battlerDef, TYPE_FLYING) || abilityDef == ABILITY_LEVITATE) ? 1 : 0;
}

uq4_12_t JadeSpace_PowerModifier(enum Move move, enum Type moveType)
{
    if (!JadeSpace_IsActive())
        return UQ_4_12(1.0);
    if (move == MOVE_VACUUM_WAVE)
        return UQ_4_12(1.5);
    if (moveType == TYPE_ICE || moveType == TYPE_ROCK)
        return UQ_4_12(1.1);
    return UQ_4_12(1.0);
}

u32 JadeSpace_ModifySpeed(enum BattlerId battler, u32 speed)
{
    if (JadeSpace_IsActive() && IS_BATTLER_OF_TYPE(battler, TYPE_PSYCHIC))
        speed = (speed * 105) / 100;
    return speed;
}

enum Type JadeSpace_ModifyMoveType(enum Type type)
{
    if (JadeSpace_IsActive() && type == TYPE_WATER)
        return TYPE_ICE;
    return type;
}
