#include "global.h"
#include "battle.h"
#include "battle_util.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "follower_helper.h"
#include "jade_rogue.h"
#include "pokemon.h"
#include "constants/battle.h"
#include "constants/field_effects.h"
#include "constants/items.h"

// Project Jade, goal 10 (G10-a): the rogue Zorua side story. The scenes are in data/scripts/jade_rogue.inc;
// this is the engine side: the hidden TM pocket and the chase battle rules.

bool32 JadeRogue_IsTmCaseStolen(void)
{
    u32 stage = VarGet(VAR_JADE_ROGUE_ZORUA);

    return stage >= JADE_ROGUE_STOLEN && stage <= JADE_ROGUE_WOODS;
}

bool32 JadeRogue_IsChaseBattle(void)
{
    return FlagGet(FLAG_JADE_CHASE_BATTLE)
        && !HasAnyBattleFlags(BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER
                            | BATTLE_TYPE_SAFARI);
}

static bool32 IsChaseTarget(u32 battler)
{
    return JadeRogue_IsChaseBattle() && !IsOnPlayerSide(battler);
}

// A tenth of the max HP, rounded up, and at least 1.
u32 JadeRogue_GetHpFloor(u32 battler)
{
    u32 floor = (gBattleMons[battler].maxHP + 9) / 10;

    return floor != 0 ? floor : 1;
}

// Damage to the chased Pokémon stops at its HP floor. Called wherever HP is taken (move damage, and every
// passive HP update), before the health bar shows it.
s32 JadeRogue_ClampDamage(u32 battler, s32 damage)
{
    s32 hp, floor;

    if (damage <= 0 || !IsChaseTarget(battler))
        return damage;
    hp = gBattleMons[battler].hp;
    floor = JadeRogue_GetHpFloor(battler);
    if (hp <= floor)
        return 0;
    if (hp - damage < floor)
        return hp - floor;
    return damage;
}

// After an action and at the end of the turn: a chased Pokémon down to its floor flees, as a wild Pokémon
// that runs (B_OUTCOME_MON_FLED, "The wild X fled!").
EWRAM_DATA static u16 sCatchHeldItem = ITEM_NONE;

void JadeRogue_SetCatchHeldItem(void)
{
    sCatchHeldItem = gSpecialVar_0x8004;
}

void JadeRogue_ClearCatchHeldItem(void)
{
    sCatchHeldItem = ITEM_NONE;
}

// From the catch, before the Pokémon goes to the party or the PC.
void JadeRogue_ApplyCatchHeldItem(struct Pokemon *mon)
{
    u16 item = sCatchHeldItem;

    sCatchHeldItem = ITEM_NONE;
    if (item != ITEM_NONE && GetMonData(mon, MON_DATA_HELD_ITEM) == ITEM_NONE)
        SetMonData(mon, MON_DATA_HELD_ITEM, &item);
}

bool32 JadeRogue_TryChaseFlee(void)
{
    if (gBattleOutcome != 0 || !JadeRogue_IsChaseBattle())
        return FALSE;
    for (u32 battler = 0; battler < gBattlersCount; battler++)
    {
        if (IsOnPlayerSide(battler) || !IsBattlerAlive(battler))
            continue;
        if (gBattleMons[battler].hp <= JadeRogue_GetHpFloor(battler))
        {
            gBattlerAttacker = battler;
            gBattleOutcome = B_OUTCOME_MON_FLED;
            return TRUE;
        }
    }
    return FALSE;
}

// Project Jade (G10-f): a scene only emotes over the follower when there is one to see; applymovement on a
// missing follower would wait forever.
void JadeRogue_IsFollowerShown(void)
{
    struct ObjectEvent *follower = GetFollowerObject();
    gSpecialVar_Result = follower != NULL && !follower->invisible;
}

// The followers' music-note emote over the current map's object VAR_0x8004 (a local id); a script waits for it with
// `waitfieldeffect FLDEFF_EMOTE`. Movement scripts only have "!", "?", "!!", "X" and the heart.
void JadeRogue_EmoteMusicNote(void)
{
    u32 objectEventId = GetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);

    if (objectEventId >= OBJECT_EVENTS_COUNT)
        return;
    ObjectEventGetLocalIdAndMap(&gObjectEvents[objectEventId], &gFieldEffectArguments[0], &gFieldEffectArguments[1], &gFieldEffectArguments[2]);
    gFieldEffectArguments[7] = FOLLOWER_EMOTION_MUSIC;
    FieldEffectStart(FLDEFF_EMOTE);
}
