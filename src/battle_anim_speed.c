// Project Jade, goal 1: play battle animations faster without speeding up the music.
//
// While a battle animation is playing, the main loop (main.c: AgbMainLoop) runs the frame's
// callbacks more than once: battle logic, anim scripts, sprite callbacks, tasks and palette fades all
// advance together, and the screen shows the last result. Music and sound effects are mixed in the
// VBlank interrupt (m4aSoundMain), which this never touches, so the music keeps its normal speed.
//
// What runs at the animation speed:
//  - the encounter transition on the field (battle_transition.c: IsFieldBattleTransitionRunning),
//  - the battle intro: background slide, sprites, send-outs (battle_main.c: IsBattleIntroRunning),
//  - move, status and special animations, the hit flash, ball throws,
//  - a Pokémon fainting, from its cry to the "fainted!" message.
// Battle Scene OFF skips move animations; the rest then runs at the top speed (x8).
//
// Extra frames never run:
//  - outside those, so text, message pauses and menus keep normal speed (and the extra passes skip
//    the text printers: BattleMainCB2),
//  - outside the battle screen (bag, party menu and summary keep normal speed),
//  - in link battles, which must stay in lockstep frame by frame with the other console.
//    (Recorded battles are fine: they replay recorded actions, and VBlankIntr doesn't advance the
//    RNG in them, so the number of frames doesn't matter. The battle tests run as recorded battles.)
// main.c also stops early when the frame's time runs out, so a heavy animation slows down
// instead of tearing.
//
// Sound: at x2/x4/x8, sound effects started while a battle animation runs sped up are muted
// (sound.c: PlaySE*), because played at normal speed they pile on top of each other. They are back
// as soon as the animation ends. Music and Pokémon cries are never muted, nor is the low-HP alarm.

#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_anim_speed.h"
#include "battle_main.h"
#include "battle_transition.h"
#include "main.h"
#include "sound.h"
#include "constants/battle_util.h"
#include "constants/songs.h"

// Counters since they were last cleared. Only tests and debugging read them.
EWRAM_DATA u32 gBattleAnimSpeedExtraPasses = 0;
EWRAM_DATA u32 gBattleAnimSpeedMutedSfx = 0;
EWRAM_DATA bool8 gBattleAnimSpeedInExtraPass = FALSE;

static u32 GetAnimSpeed(void)
{
    if (gSaveBlock2Ptr->optionsBattleSceneOff)
        return OPTIONS_ANIM_SPEED_X8;
    return gSaveBlock2Ptr->optionsAnimSpeed;
}

// From the faint cry, through the pause after it and the faint animation, until the "fainted!"
// message prints (battle_script_commands.c: DoFaintedEffectsBlock).
static bool32 IsFaintAnimating(void)
{
    u32 state;

    if (gBattleStruct == NULL)
        return FALSE;
    state = gBattleStruct->eventState.faintedEffects;
    return state == FAINTED_EFFECTS_BLOCK_FAINT_ANIMATION || state == FAINTED_EFFECTS_BLOCK_FAINT_MESSAGE;
}

bool32 BattleAnimSpeed_IsAnimating(void)
{
    if (gAnimScriptActive || gDoingBattleAnim)
        return TRUE;
    if (gBattleSpritesDataPtr != NULL && gBattleSpritesDataPtr->animationData != NULL
     && gBattleSpritesDataPtr->animationData->introAnimActive)
        return TRUE;
    if (IsBattleIntroRunning() || IsFaintAnimating())
        return TRUE;
    return FALSE;
}

u32 BattleAnimSpeed_GetExtraFrames(void)
{
    u32 speed = GetAnimSpeed();

    if (speed == OPTIONS_ANIM_SPEED_X1)
        return 0;
    if (gMain.inBattle)
    {
        if (gMain.callback2 != BattleMainCB2)
            return 0;
        if (HasAnyBattleFlags(BATTLE_TYPE_LINK))
            return 0;
        if (!BattleAnimSpeed_IsAnimating())
            return 0;
    }
    else if (!IsFieldBattleTransitionRunning())
    {
        return 0;
    }
    return (1u << speed) - 1;
}

// A send-out waits for the Pokémon's cry before the battle goes on. The cry plays at normal speed, so after a
// sped-up send-out the battle sat still for most of a second (user's playtest, 2026-12-11). At x2/x4/x8 the
// battle goes on while the cry finishes. Link battles keep the wait (lockstep), and so does x1.
bool32 BattleAnimSpeed_IsCryHolding(void)
{
    if (!IsCryPlayingOrClearCrySongs())
        return FALSE;
    if (GetAnimSpeed() == OPTIONS_ANIM_SPEED_X1 || HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED))
        return TRUE;
    return FALSE;
}

bool32 BattleAnimSpeed_MuteSfx(u32 songNum)
{
    if (!gMain.inBattle || songNum == SE_LOW_HEALTH)
        return FALSE;
    if (BattleAnimSpeed_GetExtraFrames() == 0)
        return FALSE;
    gBattleAnimSpeedMutedSfx++;
    return TRUE;
}
