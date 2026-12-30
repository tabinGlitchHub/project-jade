#ifndef GUARD_JADE_GAME_OPTIONS_H
#define GUARD_JADE_GAME_OPTIONS_H

#include "constants/rtc.h"

// Project Jade, goal 24 (flow 95 §9): what the Options menu's GAME, BATTLE, CONTROLS, DISPLAY and SOUND pages do outside the menu.

// As saved: 0 is how the game was before the setting.
enum JadeEffectiveness
{
    JADE_EFFECTIVENESS_SEEN,
    JADE_EFFECTIVENESS_ALWAYS,
    JADE_EFFECTIVENESS_OFF,
    JADE_EFFECTIVENESS_COUNT,
};

enum JadeTypeIcons
{
    JADE_TYPE_ICONS_OFF,
    JADE_TYPE_ICONS_CAUGHT,
    JADE_TYPE_ICONS_SEEN,
    JADE_TYPE_ICONS_ALWAYS,
};

// G24-h: PROF. BIRCH calls after the first BADGE; until then the POKéDEX can't analyse types in battle, and
// EFFECTIVENESS and TYPE ICONS are off and locked. The call comes a few steps after the player is outdoors.
bool32 JadeBattle_HasTypeAnalysis(void);
const u8 *JadeTypeAnalysis_GetStepScript(void);
struct ScriptContext;
void JadeTypeAnalysis_DefaultTypeIcons(struct ScriptContext *ctx);

// DISPLAY page (G24-j)
enum JadeDayTint
{
    JADE_DAY_TINT_FULL,
    JADE_DAY_TINT_SOFT,
    JADE_DAY_TINT_OFF,
    JADE_DAY_TINT_COUNT,
};

struct TimeBlendSettings;
// SOFT halves the tint; OFF draws every hour as the day, without lit windows or lamps. Only the picture changes:
// encounters, evolutions and music still follow the clock.
void JadeDayTint_Apply(struct TimeBlendSettings *blend);
enum TimeOfDay JadeDayTint_GetDrawnTime(void);

// SOUND page (G24-k). MUSIC is the player of the background music; SOUND EFFECTS every other one: effects, cries and
// the short tunes that play over the music.
#define JADE_VOLUME_MAX 10

enum JadeLowHpAlarm
{
    JADE_LOW_HP_ALARM_ON,
    JADE_LOW_HP_ALARM_ONCE,
    JADE_LOW_HP_ALARM_OFF,
    JADE_LOW_HP_ALARM_COUNT,
};

struct MusicPlayerInfo;
u32 JadeSound_ScaleVolume(const struct MusicPlayerInfo *player, u32 volume); // called by m4a.c for every track
void JadeSound_SetMusicVolume(u32 volume);   // 0-JADE_VOLUME_MAX; heard at once
void JadeSound_SetEffectsVolume(u32 volume);
void JadeSound_StartLowHpAlarm(void);
void JadeSound_Update(void); // every frame: ends the alarm with ONCE

// AUTO TEXT: a finished page goes on after JADE_AUTO_TEXT_FRAMES; A and B still work.
#define JADE_AUTO_TEXT_FRAMES 150
bool32 JadeAutoText_IsOn(void);
// The last page, for code that waits for a button once the text is done: reset, then ask every frame.
void JadeAutoText_ResetWait(void);
bool32 JadeAutoText_IsWaitOver(void);

// "Seen" is the POKéDEX's: a species met for the first time counts from the next battle on.
bool32 JadeBattle_ShowsEffectiveness(enum Species species);
bool32 JadeBattle_ShowsTypes(enum Species species);
// BATTLE TEXT FAST halves the waits around messages; not in link battles, where both games run the script.
u32 JadeBattle_GetMessageWait(u32 frames);
// FOE HP PERCENT: in single battles beside the bar (a taller box), in double battles in its place with START.
bool32 JadeBattle_ShowsFoePercent(void);

// CONTROLS page (G24-i)
bool32 JadeBattle_BMovesToRun(void);
bool32 JadeBattle_RThrowsBall(void);
// BIKE: the bike in the BAG becomes the other one, as RYDEL does it. Not while riding.
enum Item JadeBike_GetOwned(void); // ITEM_NONE without one in the BAG
bool32 JadeBike_CanChange(void);
void JadeBike_Change(enum Item bike);

// NICKNAMES SKIP: no question after a catch. Nuzlocke runs still name every catch.
bool32 JadeGame_SkipsCatchNickname(void);

// AUTOSAVE: healing and badges ask for a save (scripts, JadeAutosave_Request); ProcessPlayerFieldInput starts it as
// soon as the player stands still with the controls free, so where START > SAVE would be possible.
void JadeAutosave_Request(void);
void JadeAutosave_Cancel(void);
bool32 JadeAutosave_IsPending(void);
bool32 JadeAutosave_TryStart(void);

// Script natives
void JadeGame_CheckAutoRepel(void); // VAR_RESULT = use the next Repel or Lure without asking
void JadeAutosave_Save(void);       // VAR_RESULT = saved

#endif // GUARD_JADE_GAME_OPTIONS_H
