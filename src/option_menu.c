#include "global.h"
#include "option_menu.h"
#include "bg.h"
#include "difficulty.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "jade_difficulty.h"
#include "jade_game_options.h"
#include "jade_run_settings.h"
#include "jade_settings_ui.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "gba/m4a_internal.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Project Jade, goal 24 (G24-b, flow 95 §8): the Options menu, rewritten as pages of settings.
//
// Icon tabs along the top (L/R changes page; Up from the first row reaches the tabs, which is the way to change page
// when L=A is on), up to six rows of settings with their current value, and a help box about that value. Settings
// are the tables below: to add one, add an entry; to add a page, add it to enum JadeOptionsPage and sPages.
// Changes are written to the save block at once; B leaves.
//  - BG0: four windows drawn pixel by pixel. Colour 0 lets BG1 show.
//  - BG1: the slowly sliding stripes (G24-d). They and the rows' look are shared: src/jade_settings_ui.c.
//  - The tab icons are 16x16 sprites, each with its own palette (graphics from jade/tools/options_mock.py export).

enum
{
    WIN_TABS,
    WIN_ROWS,
    WIN_HELP,
    WIN_MESSAGE, // dialogue box for the read-only rows
};

#define TILE_TABS      0x001 // 30x3
#define TILE_ROWS      0x05B // 30x13
#define TILE_HELP      0x1E1 // 30x4
#define TILE_FRAME     0x259 // 9, the FRAME setting's sample
#define TILE_MSG_FRAME 0x264 // 14
#define TILE_MSG       0x272 // 27x4

#define PAL_CHROME  1 // the start menu's palette
#define PAL_ROWS    2
#define PAL_FRAME   7
#define PAL_MESSAGE 15

#define ROWS_VISIBLE  6
#define PANEL_LEFT    4
#define PANEL_RIGHT   235
#define PANEL_HEIGHT  (ROWS_VISIBLE * 16 + 2)

#define TABS_LEFT     21
#define TABS_WIDTH    196
#define TAB_WIDTH     21 // a closed tab; the open one takes the rest

#define SAMPLE_LEFT   22 // the FRAME sample, in tiles
#define SAMPLE_TOP    16
#define SAMPLE_WIDTH  7
#define SAMPLE_HEIGHT 4

#define TAG_ICON 0x7A50 // + page


static EWRAM_DATA u8 sPage = 0;
static EWRAM_DATA u8 sRow = 0;
static EWRAM_DATA u8 sScroll = 0;
static EWRAM_DATA bool8 sOnTabs = FALSE;
static EWRAM_DATA bool8 sSampleShown = FALSE;
static EWRAM_DATA u8 sIconSprites[JADE_OPTIONS_PAGE_COUNT] = {0};

// --- the settings ------------------------------------------------------------------------------------------

static const u8 sText_On[]  = _("ON");
static const u8 sText_Off[] = _("OFF");
static const u8 sText_None[] = _("");
static const u8 *const sChoices_OffOn[] = {sText_Off, sText_On};
static const u8 *const sChoices_OnOff[] = {sText_On, sText_Off};

#define HELP(line1, line2) {COMPOUND_STRING(line1), COMPOUND_STRING(line2)}

// GAME (what they do: src/jade_game_options.c)

static const u8 *const sChoices_Nicknames[] = {COMPOUND_STRING("ASK"), COMPOUND_STRING("SKIP")};
static const u8 *const sChoices_Repel[] = {COMPOUND_STRING("ASK"), COMPOUND_STRING("AUTO")};

static const u8 *const sHelp_Follower[][2] =
{
    HELP("Your first POKéMON walks", "behind you."),
    HELP("No POKéMON walks behind you.", ""),
};

static u32 GetFollower(void)
{
    return gSaveBlock2Ptr->optionsFollowerOff;
}

static void SetFollower(u32 value)
{
    gSaveBlock2Ptr->optionsFollowerOff = value;
}

static const u8 *const sHelp_Nicknames[][2] =
{
    HELP("You're asked for a nickname", "after each catch."),
    HELP("No question after a catch.", "NUZLOCKE runs still ask."),
};

static u32 GetNicknames(void)
{
    return gSaveBlock2Ptr->optionsNicknamesSkip;
}

static void SetNicknames(u32 value)
{
    gSaveBlock2Ptr->optionsNicknamesSkip = value;
}

static const u8 *const sHelp_Repel[][2] =
{
    HELP("When a REPEL runs out, you choose", "whether to use another."),
    HELP("When a REPEL runs out, the next one", "is used without asking."),
};

static u32 GetRepel(void)
{
    return gSaveBlock2Ptr->optionsRepelAuto;
}

static void SetRepel(u32 value)
{
    gSaveBlock2Ptr->optionsRepelAuto = value;
}

static const u8 *const sHelp_EvolveNotice[][2] =
{
    HELP("After a battle, you're told who", "can evolve."),
    HELP("No notice after a battle. EVOLVE is", "still in the POKéMON menu."),
};

static u32 GetEvolveNotice(void)
{
    return gSaveBlock2Ptr->optionsEvolveNoticeOff;
}

static void SetEvolveNotice(u32 value)
{
    gSaveBlock2Ptr->optionsEvolveNoticeOff = value;
}

static const u8 *const sHelp_Autosave[][2] =
{
    HELP("The game is saved only from", "the START menu."),
    HELP("Also saves after healing or a BADGE.", "Save a new game yourself once first."),
};

static u32 GetAutosave(void)
{
    return gSaveBlock2Ptr->optionsAutosave;
}

static void SetAutosave(u32 value)
{
    gSaveBlock2Ptr->optionsAutosave = value;
}

static const struct JadeOption sOptions_Game[] =
{
    {
        .label = COMPOUND_STRING("FOLLOWER"),
        .choices = sChoices_OnOff,
        .help = sHelp_Follower,
        .get = GetFollower,
        .set = SetFollower,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("NICKNAMES"),
        .choices = sChoices_Nicknames,
        .help = sHelp_Nicknames,
        .get = GetNicknames,
        .set = SetNicknames,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("REPEL"),
        .choices = sChoices_Repel,
        .help = sHelp_Repel,
        .get = GetRepel,
        .set = SetRepel,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("EVOLVE NOTICE"),
        .choices = sChoices_OnOff,
        .help = sHelp_EvolveNotice,
        .get = GetEvolveNotice,
        .set = SetEvolveNotice,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("AUTOSAVE"),
        .choices = sChoices_OffOn,
        .help = sHelp_Autosave,
        .get = GetAutosave,
        .set = SetAutosave,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
};

// BATTLE

const u8 *const gJadeChoices_Animations[BATTLE_SCENE_CHOICE_OFF + 1] =
{
    [OPTIONS_ANIM_SPEED_X1]   = COMPOUND_STRING("x1"),
    [OPTIONS_ANIM_SPEED_X2]   = COMPOUND_STRING("x2"),
    [OPTIONS_ANIM_SPEED_X4]   = COMPOUND_STRING("x4"),
    [OPTIONS_ANIM_SPEED_X8]   = COMPOUND_STRING("x8"),
    [BATTLE_SCENE_CHOICE_OFF] = sText_Off,
};

const u8 *const gJadeHelp_Animations[BATTLE_SCENE_CHOICE_OFF + 1][2] =
{
    [OPTIONS_ANIM_SPEED_X1]   = HELP("Battle animations play at their", "normal speed."),
    [OPTIONS_ANIM_SPEED_X2]   = HELP("Battle animations play twice", "as fast, without sound effects."),
    [OPTIONS_ANIM_SPEED_X4]   = HELP("Battle animations play four times", "as fast, without sound effects."),
    [OPTIONS_ANIM_SPEED_X8]   = HELP("Battle animations play eight times", "as fast, without sound effects."),
    [BATTLE_SCENE_CHOICE_OFF] = HELP("Moves have no animations.", ""),
};

static u32 GetAnimations(void)
{
    return gSaveBlock2Ptr->optionsBattleSceneOff ? BATTLE_SCENE_CHOICE_OFF : gSaveBlock2Ptr->optionsAnimSpeed;
}

static void SetAnimations(u32 value)
{
    gSaveBlock2Ptr->optionsBattleSceneOff = (value == BATTLE_SCENE_CHOICE_OFF);
    if (value != BATTLE_SCENE_CHOICE_OFF) // the last speed is kept for when it's turned back on
        gSaveBlock2Ptr->optionsAnimSpeed = value;
}

static const u8 *const sChoices_BattleStyle[] =
{
    [OPTIONS_BATTLE_STYLE_SHIFT] = COMPOUND_STRING("SHIFT"),
    [OPTIONS_BATTLE_STYLE_SET]   = COMPOUND_STRING("SET"),
};

static const u8 *const sHelp_BattleStyle[][2] =
{
    [OPTIONS_BATTLE_STYLE_SHIFT] = HELP("You may switch POKéMON when a", "TRAINER's POKéMON faints."),
    [OPTIONS_BATTLE_STYLE_SET]   = HELP("No free switch when a foe faints.", "Always on in HARD and RADICAL."),
};

// Hard and Radical lock the battle style to Set (goal 5).
static u32 GetBattleStyle(void)
{
    return JadeTier_ForcesSetStyle() ? OPTIONS_BATTLE_STYLE_SET : gSaveBlock2Ptr->optionsBattleStyle;
}

static void SetBattleStyle(u32 value)
{
    gSaveBlock2Ptr->optionsBattleStyle = value;
}

// What these do: src/jade_game_options.c
static const u8 *const sChoices_BattleText[] = {COMPOUND_STRING("NORMAL"), COMPOUND_STRING("FAST")};
static const u8 *const sHelp_BattleText[][2] =
{
    HELP("The usual waits after battle", "messages."),
    HELP("Battle messages wait half as long.", ""),
};

static u32 GetBattleText(void)
{
    return gSaveBlock2Ptr->optionsFastBattleText;
}

static void SetBattleText(u32 value)
{
    gSaveBlock2Ptr->optionsFastBattleText = value;
}

// In the order of the menu; the save's 0 is SEEN.
static const u8 sEffectivenessValues[] = {JADE_EFFECTIVENESS_OFF, JADE_EFFECTIVENESS_SEEN, JADE_EFFECTIVENESS_ALWAYS};
static const u8 *const sChoices_Effectiveness[] = {sText_Off, COMPOUND_STRING("SEEN"), COMPOUND_STRING("ALWAYS")};
static const u8 *const sHelp_Effectiveness[][2] =
{
    HELP("The move menu doesn't show how well", "a move works."),
    HELP("The move menu shows how well a move", "works on POKéMON you've met before."),
    HELP("The move menu shows how well a move", "works on every POKéMON."),
};

// G24-h: both show OFF until PROF. BIRCH's update after the first BADGE; the saved choice is kept.
static const u8 *const sLockedHelp_TypeAnalysis[2] = HELP("Your POKéDEX can't analyse types", "in battle yet.");

static bool32 IsTypeAnalysisLocked(void)
{
    return !JadeBattle_HasTypeAnalysis();
}

static u32 GetEffectiveness(void)
{
    u32 i;

    if (IsTypeAnalysisLocked())
        return 0; // OFF
    for (i = 0; i < ARRAY_COUNT(sEffectivenessValues); i++)
    {
        if (sEffectivenessValues[i] == gSaveBlock2Ptr->optionsEffectiveness)
            return i;
    }
    return 1; // SEEN
}

static void SetEffectiveness(u32 value)
{
    gSaveBlock2Ptr->optionsEffectiveness = sEffectivenessValues[value];
}

static const u8 *const sChoices_TypeIcons[] =
{
    [JADE_TYPE_ICONS_OFF]    = sText_Off,
    [JADE_TYPE_ICONS_CAUGHT] = COMPOUND_STRING("CAUGHT"),
    [JADE_TYPE_ICONS_SEEN]   = COMPOUND_STRING("SEEN"),
    [JADE_TYPE_ICONS_ALWAYS] = COMPOUND_STRING("ALWAYS"),
};

static const u8 *const sHelp_TypeIcons[][2] =
{
    [JADE_TYPE_ICONS_OFF]    = HELP("Never shows types on the HP boxes.", ""),
    [JADE_TYPE_ICONS_CAUGHT] = HELP("Shows a foe's types on its HP box", "if you've caught its species."),
    [JADE_TYPE_ICONS_SEEN]   = HELP("Shows a foe's types on its HP box", "if you've met its species before."),
    [JADE_TYPE_ICONS_ALWAYS] = HELP("Always shows a foe's types on its", "HP box."),
};

static u32 GetTypeIcons(void)
{
    return IsTypeAnalysisLocked() ? JADE_TYPE_ICONS_OFF : gSaveBlock2Ptr->optionsTypeIcons;
}

static void SetTypeIcons(u32 value)
{
    gSaveBlock2Ptr->optionsTypeIcons = value;
}

static const u8 *const sChoices_FoeHp[] = {COMPOUND_STRING("BAR"), COMPOUND_STRING("PERCENT")};
static const u8 *const sHelp_FoeHp[][2] =
{
    HELP("Shows a foe's HP as a bar only.", ""),
    HELP("Adds the percentage. In a double", "battle, press START to see it."),
};

static u32 GetFoeHp(void)
{
    return gSaveBlock2Ptr->optionsFoeHpPercent;
}

static void SetFoeHp(u32 value)
{
    gSaveBlock2Ptr->optionsFoeHpPercent = value;
}

static const struct JadeOption sOptions_Battle[] =
{
    {
        .label = COMPOUND_STRING("ANIMATIONS"),
        .choices = gJadeChoices_Animations,
        .help = gJadeHelp_Animations,
        .get = GetAnimations,
        .set = SetAnimations,
        .count = ARRAY_COUNT(gJadeChoices_Animations),
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("BATTLE STYLE"),
        .choices = sChoices_BattleStyle,
        .help = sHelp_BattleStyle,
        .get = GetBattleStyle,
        .set = SetBattleStyle,
        .isLocked = JadeTier_ForcesSetStyle,
        .count = ARRAY_COUNT(sChoices_BattleStyle),
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("BATTLE TEXT"),
        .choices = sChoices_BattleText,
        .help = sHelp_BattleText,
        .get = GetBattleText,
        .set = SetBattleText,
        .count = ARRAY_COUNT(sChoices_BattleText),
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("EFFECTIVENESS"),
        .choices = sChoices_Effectiveness,
        .help = sHelp_Effectiveness,
        .get = GetEffectiveness,
        .set = SetEffectiveness,
        .isLocked = IsTypeAnalysisLocked,
        .lockedHelp = sLockedHelp_TypeAnalysis,
        .count = ARRAY_COUNT(sChoices_Effectiveness),
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("TYPE ICONS"),
        .choices = sChoices_TypeIcons,
        .help = sHelp_TypeIcons,
        .get = GetTypeIcons,
        .set = SetTypeIcons,
        .isLocked = IsTypeAnalysisLocked,
        .lockedHelp = sLockedHelp_TypeAnalysis,
        .count = ARRAY_COUNT(sChoices_TypeIcons),
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("FOE HP"),
        .choices = sChoices_FoeHp,
        .help = sHelp_FoeHp,
        .get = GetFoeHp,
        .set = SetFoeHp,
        .count = ARRAY_COUNT(sChoices_FoeHp),
        .message = JADE_OPTION_NO_MESSAGE,
    },
};

// CONTROLS

static const u8 *const sChoices_ButtonMode[] =
{
    [OPTIONS_BUTTON_MODE_NORMAL]     = COMPOUND_STRING("NORMAL"),
    [OPTIONS_BUTTON_MODE_LR]         = COMPOUND_STRING("LR"),
    [OPTIONS_BUTTON_MODE_L_EQUALS_A] = COMPOUND_STRING("L=A"),
};

static const u8 *const sHelp_ButtonMode[][2] =
{
    [OPTIONS_BUTTON_MODE_NORMAL]     = HELP("The usual buttons.", ""),
    [OPTIONS_BUTTON_MODE_LR]         = HELP("L and R also turn the pages", "of some lists and menus."),
    [OPTIONS_BUTTON_MODE_L_EQUALS_A] = HELP("L works as A. To change pages", "here, press R, or Up to the tabs."),
};

static u32 GetButtonMode(void)
{
    return gSaveBlock2Ptr->optionsButtonMode;
}

static void SetButtonMode(u32 value)
{
    gSaveBlock2Ptr->optionsButtonMode = value;
}

// G21-i
static const u8 *const sHelp_AutoRun[][2] =
{
    HELP("Hold B to run.", ""),
    HELP("Run without holding B.", "Hold B to walk."),
};

static u32 GetAutoRun(void)
{
    return gSaveBlock2Ptr->optionsAutoRun;
}

static void SetAutoRun(u32 value)
{
    gSaveBlock2Ptr->optionsAutoRun = value;
}

// G24-i. The setting is the bike in the BAG itself, so RYDEL's shop and this always agree.
static const u8 *const sChoices_Bike[] = {COMPOUND_STRING("MACH"), COMPOUND_STRING("ACRO"), COMPOUND_STRING("NONE")};
static const u8 *const sHelp_Bike[][2] =
{
    HELP("Ride the MACH BIKE: top speed", "for steep sandy slopes."),
    HELP("Ride the ACRO BIKE: hops and", "wheelies on narrow rails."),
};
static const u8 *const sLockedHelp_Bike[2] = HELP("You need a BIKE in your BAG, and", "you can't change it while riding.");

static u32 GetBike(void)
{
    switch (JadeBike_GetOwned())
    {
    case ITEM_MACH_BIKE:
        return 0;
    case ITEM_ACRO_BIKE:
        return 1;
    default:
        return 2; // NONE; the row is locked
    }
}

static void SetBike(u32 value)
{
    JadeBike_Change(value == 0 ? ITEM_MACH_BIKE : ITEM_ACRO_BIKE);
}

static bool32 IsBikeLocked(void)
{
    return !JadeBike_CanChange();
}

static const u8 *const sChoices_BInBattle[] = {COMPOUND_STRING("NOTHING"), COMPOUND_STRING("RUN")};
static const u8 *const sHelp_BInBattle[][2] =
{
    HELP("B does nothing in the battle menu", "of a wild battle."),
    HELP("B moves the cursor to RUN", "in wild battles."),
};

static u32 GetBInBattle(void)
{
    return gSaveBlock2Ptr->optionsBMovesToRun;
}

static void SetBInBattle(u32 value)
{
    gSaveBlock2Ptr->optionsBMovesToRun = value;
}

static const u8 *const sChoices_RInBattle[] = {COMPOUND_STRING("BALL"), sText_Off};
static const u8 *const sHelp_RInBattle[][2] =
{
    HELP("R throws the last used BALL.", ""),
    HELP("R does nothing in the battle menu.", ""),
};

static u32 GetRInBattle(void)
{
    return gSaveBlock2Ptr->optionsLastBallOff;
}

static void SetRInBattle(u32 value)
{
    gSaveBlock2Ptr->optionsLastBallOff = value;
}

static const struct JadeOption sOptions_Controls[] =
{
    {
        .label = COMPOUND_STRING("BUTTON MODE"),
        .choices = sChoices_ButtonMode,
        .help = sHelp_ButtonMode,
        .get = GetButtonMode,
        .set = SetButtonMode,
        .count = ARRAY_COUNT(sChoices_ButtonMode),
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("AUTO RUN"),
        .choices = sChoices_OffOn,
        .help = sHelp_AutoRun,
        .get = GetAutoRun,
        .set = SetAutoRun,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("BIKE"),
        .choices = sChoices_Bike,
        .help = sHelp_Bike,
        .get = GetBike,
        .set = SetBike,
        .isLocked = IsBikeLocked,
        .lockedHelp = sLockedHelp_Bike,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("B IN BATTLE"),
        .choices = sChoices_BInBattle,
        .help = sHelp_BInBattle,
        .get = GetBInBattle,
        .set = SetBInBattle,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("R IN BATTLE"),
        .choices = sChoices_RInBattle,
        .help = sHelp_RInBattle,
        .get = GetRInBattle,
        .set = SetRInBattle,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
};

// DISPLAY

const u8 *const gJadeChoices_TextSpeed[OPTIONS_TEXT_SPEED_INSTANT + 1] =
{
    [OPTIONS_TEXT_SPEED_SLOW]    = COMPOUND_STRING("SLOW"),
    [OPTIONS_TEXT_SPEED_MID]     = COMPOUND_STRING("MID"),
    [OPTIONS_TEXT_SPEED_FAST]    = COMPOUND_STRING("FAST"),
    [OPTIONS_TEXT_SPEED_INSTANT] = COMPOUND_STRING("INSTANT"),
};

const u8 *const gJadeHelp_TextSpeed[OPTIONS_TEXT_SPEED_INSTANT + 1][2] =
{
    [OPTIONS_TEXT_SPEED_SLOW]    = HELP("Messages print slowly.", ""),
    [OPTIONS_TEXT_SPEED_MID]     = HELP("Messages print at a medium speed.", ""),
    [OPTIONS_TEXT_SPEED_FAST]    = HELP("Messages print quickly.", ""),
    [OPTIONS_TEXT_SPEED_INSTANT] = HELP("Messages appear at once.", ""),
};

static u32 GetTextSpeed(void)
{
    return gSaveBlock2Ptr->optionsTextSpeed;
}

static void SetTextSpeed(u32 value)
{
    gSaveBlock2Ptr->optionsTextSpeed = value;
}

static const u8 *const sHelp_Frame[][2] =
{
    HELP("The border of windows", "and messages."), // short: the sample is beside it
};

static u32 GetFrame(void)
{
    return gSaveBlock2Ptr->optionsWindowFrameType;
}

static void SetFrame(u32 value)
{
    gSaveBlock2Ptr->optionsWindowFrameType = value;
}

// Goal 23
static const u8 *const sHelp_Sizes[][2] =
{
    HELP("Each POKéMON is drawn at its", "own size: S, M, L or XL."),
    HELP("Every POKéMON is drawn at", "the same size."),
};

static u32 GetSizes(void)
{
    return gSaveBlock2Ptr->optionsSizesOff;
}

static void SetSizes(u32 value)
{
    gSaveBlock2Ptr->optionsSizesOff = value;
}

// G24-j
static const u8 *const sHelp_AutoText[][2] =
{
    HELP("Messages wait for a button.", ""),
    HELP("Messages go on after a moment.", "A and B still work."),
};

static u32 GetAutoText(void)
{
    return gSaveBlock2Ptr->optionsAutoText;
}

static void SetAutoText(u32 value)
{
    gSaveBlock2Ptr->optionsAutoText = value;
}

static const u8 *const sChoices_DayTint[] =
{
    [JADE_DAY_TINT_FULL] = COMPOUND_STRING("FULL"),
    [JADE_DAY_TINT_SOFT] = COMPOUND_STRING("SOFT"),
    [JADE_DAY_TINT_OFF]  = sText_Off,
};

static const u8 *const sHelp_DayTint[][2] =
{
    [JADE_DAY_TINT_FULL] = HELP("The colours outside follow the time", "of day."),
    [JADE_DAY_TINT_SOFT] = HELP("Evenings and nights are tinted", "half as strongly."),
    [JADE_DAY_TINT_OFF]  = HELP("It always looks like daytime outside.", "The clock still runs."),
};

static u32 GetDayTint(void)
{
    return gSaveBlock2Ptr->optionsDayTint;
}

static void SetDayTint(u32 value)
{
    gSaveBlock2Ptr->optionsDayTint = value;
}

static const struct JadeOption sOptions_Display[] =
{
    {
        .label = COMPOUND_STRING("TEXT SPEED"),
        .choices = gJadeChoices_TextSpeed,
        .help = gJadeHelp_TextSpeed,
        .get = GetTextSpeed,
        .set = SetTextSpeed,
        .count = ARRAY_COUNT(gJadeChoices_TextSpeed),
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("AUTO TEXT"),
        .choices = sChoices_OffOn,
        .help = sHelp_AutoText,
        .get = GetAutoText,
        .set = SetAutoText,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("FRAME"),
        .help = sHelp_Frame,
        .get = GetFrame,
        .set = SetFrame,
        .count = WINDOW_FRAMES_COUNT,
        .oneHelp = TRUE,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("POKéMON SIZES"),
        .choices = sChoices_OnOff,
        .help = sHelp_Sizes,
        .get = GetSizes,
        .set = SetSizes,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("DAY TINT"),
        .choices = sChoices_DayTint,
        .help = sHelp_DayTint,
        .get = GetDayTint,
        .set = SetDayTint,
        .count = ARRAY_COUNT(sChoices_DayTint),
        .message = JADE_OPTION_NO_MESSAGE,
    },
};

// SOUND

static const u8 *const sChoices_Output[] =
{
    [OPTIONS_SOUND_MONO]   = COMPOUND_STRING("MONO"),
    [OPTIONS_SOUND_STEREO] = COMPOUND_STRING("STEREO"),
};

static const u8 *const sHelp_Output[][2] =
{
    [OPTIONS_SOUND_MONO]   = HELP("For a single speaker.", ""),
    [OPTIONS_SOUND_STEREO] = HELP("For headphones or two speakers.", ""),
};

static u32 GetOutput(void)
{
    return gSaveBlock2Ptr->optionsSound;
}

static void SetOutput(u32 value)
{
    gSaveBlock2Ptr->optionsSound = value;
    SetPokemonCryStereo(value);
}

// G24-k
static const u8 *const sHelp_Music[][2] = {HELP("The volume of the music.", "")};
static const u8 *const sHelp_Effects[][2] = {HELP("The volume of sound effects, cries", "and short tunes.")};

static u32 GetMusic(void)
{
    return JADE_VOLUME_MAX - gSaveBlock2Ptr->optionsMusicDown;
}

static u32 GetEffects(void)
{
    return JADE_VOLUME_MAX - gSaveBlock2Ptr->optionsEffectsDown;
}

static const u8 *const sChoices_LowHpAlarm[] =
{
    [JADE_LOW_HP_ALARM_ON]   = sText_On,
    [JADE_LOW_HP_ALARM_ONCE] = COMPOUND_STRING("ONCE"),
    [JADE_LOW_HP_ALARM_OFF]  = sText_Off,
};

static const u8 *const sHelp_LowHpAlarm[][2] =
{
    [JADE_LOW_HP_ALARM_ON]   = HELP("Beeps as long as your POKéMON's HP", "is low."),
    [JADE_LOW_HP_ALARM_ONCE] = HELP("Beeps a few times when HP is low,", "then stays quiet."),
    [JADE_LOW_HP_ALARM_OFF]  = HELP("Doesn't beep when HP is low.", ""),
};

static u32 GetLowHpAlarm(void)
{
    return gSaveBlock2Ptr->optionsLowHpAlarm;
}

static void SetLowHpAlarm(u32 value)
{
    gSaveBlock2Ptr->optionsLowHpAlarm = value;
}

static const struct JadeOption sOptions_Sound[] =
{
    {
        .label = COMPOUND_STRING("OUTPUT"),
        .choices = sChoices_Output,
        .help = sHelp_Output,
        .get = GetOutput,
        .set = SetOutput,
        .count = ARRAY_COUNT(sChoices_Output),
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("MUSIC"),
        .help = sHelp_Music,
        .get = GetMusic,
        .set = JadeSound_SetMusicVolume,
        .count = JADE_VOLUME_MAX + 1,
        .oneHelp = TRUE,
        .isVolume = TRUE,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("SOUND EFFECTS"),
        .help = sHelp_Effects,
        .get = GetEffects,
        .set = JadeSound_SetEffectsVolume,
        .count = JADE_VOLUME_MAX + 1,
        .oneHelp = TRUE,
        .isVolume = TRUE,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("LOW HP ALARM"),
        .choices = sChoices_LowHpAlarm,
        .help = sHelp_LowHpAlarm,
        .get = GetLowHpAlarm,
        .set = SetLowHpAlarm,
        .count = ARRAY_COUNT(sChoices_LowHpAlarm),
        .message = JADE_OPTION_NO_MESSAGE,
    },
};

// RUN: chosen on the new-game settings screen, read-only here (G5-g). A opens the full text (G5-h).

static const u8 *const sChoices_Difficulty[] =
{
    [DIFFICULTY_EASY]    = COMPOUND_STRING("EASY"),
    [DIFFICULTY_NORMAL]  = COMPOUND_STRING("NORMAL"),
    [DIFFICULTY_HARD]    = COMPOUND_STRING("HARD"),
    [DIFFICULTY_RADICAL] = COMPOUND_STRING("RADICAL"),
};

static const u8 *const sHelp_Difficulty[][2] = {HELP("Set for this run. Press A to read", "what it changes.")};
static const u8 *const sHelp_Nuzlocke[][2]   = {HELP("Set for this run. Press A to read", "the rules.")};
static const u8 *const sHelp_DexNav[][2]     = {HELP("Set for this run. Press A to read", "how to use it.")};

static u32 GetDifficulty(void)
{
    u32 difficulty = GetCurrentDifficultyLevel();

    return difficulty < ARRAY_COUNT(sChoices_Difficulty) ? difficulty : DIFFICULTY_NORMAL;
}

static u32 GetNuzlocke(void)
{
    return JadeRun_IsNuzlocke() != FALSE;
}

static u32 GetDexNav(void)
{
    return !FlagGet(FLAG_JADE_DEXNAV_OFF);
}

static u32 GetPartyExp(void)
{
    return FlagGet(FLAG_JADE_PARTY_EXP);
}

static u32 GetSleepClause(void)
{
    return FlagGet(FLAG_JADE_SLEEP_CLAUSE);
}

static u32 GetInverseTypes(void)
{
    return JadeRun_IsInverse();
}

static const struct JadeOption sOptions_Run[] =
{
    {
        .label = COMPOUND_STRING("DIFFICULTY"),
        .choices = sChoices_Difficulty,
        .help = sHelp_Difficulty,
        .get = GetDifficulty,
        .count = ARRAY_COUNT(sChoices_Difficulty),
        .oneHelp = TRUE,
        .message = JADE_RUN_ROW_DIFFICULTY,
    },
    {
        .label = COMPOUND_STRING("NUZLOCKE"),
        .choices = sChoices_OffOn,
        .help = sHelp_Nuzlocke,
        .get = GetNuzlocke,
        .count = 2,
        .oneHelp = TRUE,
        .message = JADE_RUN_ROW_NUZLOCKE,
    },
    {
        .label = COMPOUND_STRING("DEXNAV"),
        .choices = sChoices_OffOn,
        .help = sHelp_DexNav,
        .get = GetDexNav,
        .count = 2,
        .oneHelp = TRUE,
        .message = JADE_RUN_ROW_DEXNAV,
    },
    // G24-c. Their help lines say it all, so A has nothing to add.
    {
        .label = COMPOUND_STRING("LEVEL CAP"),
        .choices = sChoices_OffOn,
        .help = gJadeRunHelp_LevelCap,
        .get = JadeTier_HasLevelCap,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("PARTY EXP."),
        .choices = sChoices_OffOn,
        .help = gJadeRunHelp_PartyExp,
        .get = GetPartyExp,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("BATTLE ITEMS"),
        .choices = sChoices_OnOff,
        .help = gJadeRunHelp_BattleItems,
        .get = JadeTier_BlocksBagVsTrainers,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("SLEEP CLAUSE"),
        .choices = sChoices_OffOn,
        .help = gJadeRunHelp_SleepClause,
        .get = GetSleepClause,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
    {
        .label = COMPOUND_STRING("INVERSE TYPES"),
        .choices = sChoices_OffOn,
        .help = gJadeRunHelp_InverseTypes,
        .get = GetInverseTypes,
        .count = 2,
        .message = JADE_OPTION_NO_MESSAGE,
    },
};

// --- the pages ---------------------------------------------------------------------------------------------

struct OptionsPage
{
    const u8 *name;
    const struct JadeOption *options;
    u8 count;
    const u32 *iconGfx;
    const u16 *iconPal;
};

static const u32 sIconGame_Gfx[]     = INCGFX_U32("graphics/jade/options/game.png", ".4bpp");
static const u16 sIconGame_Pal[]     = INCGFX_U16("graphics/jade/options/game.png", ".gbapal");
static const u32 sIconBattle_Gfx[]   = INCGFX_U32("graphics/jade/options/battle.png", ".4bpp");
static const u16 sIconBattle_Pal[]   = INCGFX_U16("graphics/jade/options/battle.png", ".gbapal");
static const u32 sIconControls_Gfx[] = INCGFX_U32("graphics/jade/options/controls.png", ".4bpp");
static const u16 sIconControls_Pal[] = INCGFX_U16("graphics/jade/options/controls.png", ".gbapal");
static const u32 sIconDisplay_Gfx[]  = INCGFX_U32("graphics/jade/options/display.png", ".4bpp");
static const u16 sIconDisplay_Pal[]  = INCGFX_U16("graphics/jade/options/display.png", ".gbapal");
static const u32 sIconSound_Gfx[]    = INCGFX_U32("graphics/jade/options/sound.png", ".4bpp");
static const u16 sIconSound_Pal[]    = INCGFX_U16("graphics/jade/options/sound.png", ".gbapal");
static const u32 sIconRun_Gfx[]      = INCGFX_U32("graphics/jade/options/run.png", ".4bpp");
static const u16 sIconRun_Pal[]      = INCGFX_U16("graphics/jade/options/run.png", ".gbapal");

#define PAGE(name_, options_, icon_) {.name = COMPOUND_STRING(name_), .options = options_, .count = ARRAY_COUNT(options_), .iconGfx = icon_##_Gfx, .iconPal = icon_##_Pal}

static const struct OptionsPage sPages[JADE_OPTIONS_PAGE_COUNT] =
{
    [JADE_OPTIONS_PAGE_GAME]     = PAGE("GAME", sOptions_Game, sIconGame),
    [JADE_OPTIONS_PAGE_BATTLE]   = PAGE("BATTLE", sOptions_Battle, sIconBattle),
    [JADE_OPTIONS_PAGE_CONTROLS] = PAGE("CONTROLS", sOptions_Controls, sIconControls),
    [JADE_OPTIONS_PAGE_DISPLAY]  = PAGE("DISPLAY", sOptions_Display, sIconDisplay),
    [JADE_OPTIONS_PAGE_SOUND]    = PAGE("SOUND", sOptions_Sound, sIconSound),
    [JADE_OPTIONS_PAGE_RUN]      = PAGE("RUN", sOptions_Run, sIconRun),
};

static const u8 sText_KeyL[] = _("{L_BUTTON}");
static const u8 sText_KeyR[] = _("{R_BUTTON}");
static const u8 sText_FrameType[] = _("TYPE ");
// Project Jade (user 2026-12-31: "put version numbers in option screen"): the version and the build's commit, under the
// tabs' help. jade.py build writes jade_build_id.h into the build copy; without it (tests) the commit reads "dev".
#if __has_include("jade_build_id.h")
#include "jade_build_id.h"
#endif
#ifndef JADE_BUILD_ID
#define JADE_BUILD_ID "dev"
#endif
#define JADE_VERSION "0.1"
static const u8 *const sHelp_Tabs[2] = {COMPOUND_STRING("Left and Right change the page."), COMPOUND_STRING("PROJECT JADE v" JADE_VERSION " (build " JADE_BUILD_ID ")")};

// --- graphics ----------------------------------------------------------------------------------------------

static const u8 sColors_Bar[]       = {COL_BAR, COL_WHITE, COL_BAR_SH};
static const u8 sColors_OpenTab[]   = {COL_CARD, COL_INK, COL_LABEL_SH};
static const u8 sColors_FocusTab[]  = {COL_CREAM, COL_INK, COL_LABEL_SH};
static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_TABS] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 3,
        .paletteNum = PAL_CHROME,
        .baseBlock = TILE_TABS,
    },
    [WIN_ROWS] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 3,
        .width = 30,
        .height = 13,
        .paletteNum = PAL_ROWS,
        .baseBlock = TILE_ROWS,
    },
    [WIN_HELP] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 16,
        .width = 30,
        .height = 4,
        .paletteNum = PAL_CHROME,
        .baseBlock = TILE_HELP,
    },
    [WIN_MESSAGE] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 27,
        .height = 4,
        .paletteNum = PAL_MESSAGE,
        .baseBlock = TILE_MSG,
    },
    DUMMY_WIN_TEMPLATE
};

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0,
    },
    {
        .bg = 1,
        .charBaseIndex = 2,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0,
    },
};

static const struct OamData sOam_Icon =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 0,
};

static void Task_FadeIn(u8 taskId);
static void Task_Input(u8 taskId);
static void Task_FadeOut(u8 taskId);

// --- the settings' logic (also used by the tests) ----------------------------------------------------------

const u8 *JadeOptions_GetPageName(enum JadeOptionsPage page)
{
    return sPages[page].name;
}

u32 JadeOptions_GetCount(enum JadeOptionsPage page)
{
    return sPages[page].count;
}

const struct JadeOption *JadeOptions_Get(enum JadeOptionsPage page, u32 index)
{
    return &sPages[page].options[index];
}

bool32 JadeOptions_IsLocked(const struct JadeOption *option)
{
    return option->set == NULL || (option->isLocked != NULL && option->isLocked());
}

void JadeOptions_GetValueText(const struct JadeOption *option, u32 value, u8 *dst)
{
    if (option->isVolume)
    {
        ConvertIntToDecimalStringN(dst, value, STR_CONV_MODE_LEFT_ALIGN, 2);
    }
    else if (option->choices != NULL)
    {
        StringCopy(dst, option->choices[value]);
    }
    else
    {
        dst = StringCopy(dst, sText_FrameType);
        ConvertIntToDecimalStringN(dst, value + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
    }
}

bool32 JadeOptions_Change(const struct JadeOption *option, s32 step)
{
    if (JadeOptions_IsLocked(option))
        return FALSE;
    if (option->isVolume)
    {
        s32 value = (s32)option->get() + step;

        if (value < 0 || value >= option->count)
            return FALSE;
        option->set(value);
        return TRUE;
    }
    option->set((option->get() + option->count + step) % option->count);
    return TRUE;
}

// --- drawing -----------------------------------------------------------------------------------------------

static void DrawTabs(void)
{
    u32 i, x = TABS_LEFT;
    u32 openWidth = TABS_WIDTH - TAB_WIDTH * (JADE_OPTIONS_PAGE_COUNT - 1);

    FillWindowPixelBuffer(WIN_TABS, PIXEL_FILL(COL_BAR));
    AddTextPrinterParameterized3(WIN_TABS, FONT_NORMAL, 3, 4, sColors_Bar, TEXT_SKIP_DRAW, sText_KeyL);
    AddTextPrinterParameterized3(WIN_TABS, FONT_NORMAL, 237 - GetStringWidth(FONT_NORMAL, sText_KeyR, 0), 4, sColors_Bar, TEXT_SKIP_DRAW, sText_KeyR);

    for (i = 0; i < JADE_OPTIONS_PAGE_COUNT; i++)
    {
        u32 iconX;

        if (i == sPage)
        {
            u32 textWidth = GetStringWidth(FONT_NORMAL, sPages[i].name, 0);

            iconX = x + (openWidth - 20 - textWidth) / 2;
            JadeSettingsUi_DrawBox(WIN_TABS, sOnTabs ? COL_CREAM : COL_CARD, sOnTabs ? COL_ORANGE : COL_BORDER, x, 2, openWidth - 1, 26 - 2, 4);
            AddTextPrinterParameterized3(WIN_TABS, FONT_NORMAL, iconX + 20, 4, sOnTabs ? sColors_FocusTab : sColors_OpenTab, TEXT_SKIP_DRAW, sPages[i].name);
            x += openWidth;
        }
        else
        {
            iconX = x + 2;
            JadeSettingsUi_DrawBox(WIN_TABS, COL_BORDER, COL_BAR_LINE, x, 3, TAB_WIDTH - 1, 26 - 3, 4);
            x += TAB_WIDTH;
        }
        gSprites[sIconSprites[i]].x = iconX + 8;
        gSprites[sIconSprites[i]].y = 4 + 8;
    }
    // The tabs' bottoms are cut off by the line; the last pixel row shows the stripes.
    FillWindowPixelRect(WIN_TABS, PIXEL_FILL(COL_BAR_LINE), 0, 22, DISPLAY_WIDTH, 1);
    FillWindowPixelRect(WIN_TABS, PIXEL_FILL(0), 0, 23, DISPLAY_WIDTH, 1);
    CopyWindowToVram(WIN_TABS, COPYWIN_GFX);
}

static bool32 HasScrollBar(void)
{
    return sPages[sPage].count > ROWS_VISIBLE;
}

static void DrawRow(u32 row)
{
    u8 text[32];
    const struct JadeOption *option = &sPages[sPage].options[row];
    struct JadeSettingsRow view =
    {
        .label = option->label,
        .value = text,
        .choice = option->get(),
        .count = option->count,
        .selected = (row == sRow && !sOnTabs),
        .locked = JadeOptions_IsLocked(option),
        .bars = option->isVolume,
    };

    if (row < sScroll || row >= sScroll + ROWS_VISIBLE)
        return;
    JadeOptions_GetValueText(option, view.choice, text);
    JadeSettingsUi_DrawRow(WIN_ROWS, &view, PANEL_LEFT + 2, HasScrollBar() ? PANEL_RIGHT - 9 : PANEL_RIGHT - 2,
                           1 + (row - sScroll) * 16, FALSE);
}

static void DrawPanel(void)
{
    u32 i;

    FillWindowPixelBuffer(WIN_ROWS, PIXEL_FILL(0));
    JadeSettingsUi_DrawBox(WIN_ROWS, ROW_CARD, ROW_BORDER, PANEL_LEFT, 0, PANEL_RIGHT - PANEL_LEFT + 1, PANEL_HEIGHT, 4);
    FillWindowPixelRect(WIN_ROWS, PIXEL_FILL(ROW_BAR_LINE), 0, PANEL_HEIGHT, DISPLAY_WIDTH, 1);
    FillWindowPixelRect(WIN_ROWS, PIXEL_FILL(ROW_BAR), 0, PANEL_HEIGHT + 1, DISPLAY_WIDTH, 13 * 8 - PANEL_HEIGHT - 1);
    for (i = 0; i < sPages[sPage].count; i++)
        DrawRow(i);
    if (HasScrollBar())
    {
        u32 height = PANEL_HEIGHT - 8;
        u32 count = sPages[sPage].count;

        FillWindowPixelRect(WIN_ROWS, PIXEL_FILL(ROW_LABEL_SH), PANEL_RIGHT - 5, 4, 3, height);
        FillWindowPixelRect(WIN_ROWS, PIXEL_FILL(ROW_BORDER), PANEL_RIGHT - 5, 4 + height * sScroll / count, 3, height * ROWS_VISIBLE / count);
    }
    CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
}

static bool32 IsFrameRow(void)
{
    return !sOnTabs && sPages[sPage].options[sRow].get == GetFrame;
}

// The FRAME setting shows a small window with the chosen border over the help box's right side.
static void DrawFrameSample(void)
{
    static const u8 sPart[] = {0, 1, 2};
    u32 row, col;

    if (!IsFrameRow())
    {
        if (sSampleShown)
        {
            sSampleShown = FALSE;
            PutWindowTilemap(WIN_HELP);
            CopyBgTilemapBufferToVram(0);
        }
        return;
    }
    LoadBgTiles(0, GetWindowFrameTilesPal(GetFrame())->tiles, 9 * TILE_SIZE_4BPP, TILE_FRAME);
    LoadPalette(GetWindowFrameTilesPal(GetFrame())->pal, BG_PLTT_ID(PAL_FRAME), PLTT_SIZE_4BPP);
    if (sSampleShown)
        return;
    sSampleShown = TRUE;
    for (row = 0; row < SAMPLE_HEIGHT; row++)
    {
        for (col = 0; col < SAMPLE_WIDTH; col++)
        {
            u32 partX = sPart[col == 0 ? 0 : col == SAMPLE_WIDTH - 1 ? 2 : 1];
            u32 partY = sPart[row == 0 ? 0 : row == SAMPLE_HEIGHT - 1 ? 2 : 1];

            FillBgTilemapBufferRect(0, TILE_FRAME + partY * 3 + partX, SAMPLE_LEFT + col, SAMPLE_TOP + row, 1, 1, PAL_FRAME);
        }
    }
    CopyBgTilemapBufferToVram(0);
}

static void DrawHelp(void)
{
    const struct JadeOption *option = &sPages[sPage].options[sRow];
    const u8 *const *help;
    u32 i;

    if (sOnTabs)
        help = sHelp_Tabs;
    else if (option->lockedHelp != NULL && JadeOptions_IsLocked(option))
        help = option->lockedHelp;
    else
        help = option->help[option->oneHelp ? 0 : option->get()];

    FillWindowPixelBuffer(WIN_HELP, PIXEL_FILL(COL_BAR));
    for (i = 0; i < 2; i++)
        AddTextPrinterParameterized3(WIN_HELP, JadeSettingsUi_PickFont(help[i], JADE_OPTION_HELP_WIDTH), 10, i * 16, sColors_Bar, TEXT_SKIP_DRAW, help[i]);
    CopyWindowToVram(WIN_HELP, COPYWIN_GFX);
    DrawFrameSample();
}

static void CreateIcons(void)
{
    u32 i;

    for (i = 0; i < JADE_OPTIONS_PAGE_COUNT; i++)
    {
        struct SpriteSheet sheet = {sPages[i].iconGfx, 4 * TILE_SIZE_4BPP, TAG_ICON + i};
        struct SpritePalette palette = {sPages[i].iconPal, TAG_ICON + i};
        struct SpriteTemplate template =
        {
            .tileTag = TAG_ICON + i,
            .paletteTag = TAG_ICON + i,
            .oam = &sOam_Icon,
            .anims = gDummySpriteAnimTable,
            .images = NULL,
            .affineAnims = gDummySpriteAffineAnimTable,
            .callback = SpriteCallbackDummy,
        };

        LoadSpriteSheet(&sheet);
        LoadSpritePalette(&palette);
        sIconSprites[i] = CreateSprite(&template, 0, 0, 0); // placed by DrawTabs
    }
}

// --- the screen --------------------------------------------------------------------------------------------

static void MainCB2(void)
{
    RunTasks();
    JadeSettingsUi_MoveStripes();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_InitOptionMenu(void)
{
    switch (gMain.state)
    {
    default:
    case 0:
        SetVBlankCallback(NULL);
        gMain.state++;
        break;
    case 1:
        DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        ChangeBgX(0, 0, BG_COORD_SET);
        ChangeBgY(0, 0, BG_COORD_SET);
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        SetGpuReg(REG_OFFSET_BLDY, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 3:
        // Below the settings only corners of the frame sample let BG1 show: the bar's colour there.
        JadeSettingsUi_LoadStripes(PAL_CHROME, SAMPLE_TOP);
        LoadPalette(&gJadeSettingsChrome_Pal[COL_BAR_LINE], BG_PLTT_ID(0), PLTT_SIZEOF(1)); // the backdrop
        LoadPalette(gJadeSettingsChrome_Pal, BG_PLTT_ID(PAL_CHROME), PLTT_SIZE_4BPP);
        LoadPalette(gJadeSettingsRows_Pal, BG_PLTT_ID(PAL_ROWS), PLTT_SIZE_4BPP);
        LoadMessageBoxGfx(WIN_MESSAGE, TILE_MSG_FRAME, BG_PLTT_ID(PAL_MESSAGE));
        gMain.state++;
        break;
    case 4:
        sPage = 0;
        sRow = 0;
        sScroll = 0;
        sOnTabs = FALSE;
        sSampleShown = FALSE;
        CreateIcons();
        PutWindowTilemap(WIN_TABS);
        PutWindowTilemap(WIN_ROWS);
        PutWindowTilemap(WIN_HELP);
        DrawTabs();
        DrawPanel();
        gMain.state++;
        break;
    case 5:
        DrawHelp();
        CopyBgTilemapBufferToVram(0);
        CreateTask(Task_FadeIn, 0);
        gMain.state++;
        break;
    case 6:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB);
        SetMainCallback2(MainCB2);
        return;
    }
}

static void Task_FadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_Input;
}

static void ChangePage(s32 step)
{
    PlaySE(SE_SELECT);
    sPage = (sPage + JADE_OPTIONS_PAGE_COUNT + step) % JADE_OPTIONS_PAGE_COUNT;
    sRow = 0;
    sScroll = 0;
    DrawTabs();
    DrawPanel();
    DrawHelp();
}

// Moves the cursor to a row, or to the tabs, and redraws only what changed.
static void MoveCursor(u32 row, bool32 onTabs)
{
    u32 oldRow = sRow;
    u32 oldScroll = sScroll;
    bool32 tabsChanged = (onTabs != sOnTabs);

    PlaySE(SE_SELECT);
    sRow = row;
    sOnTabs = onTabs;
    if (sRow < sScroll)
        sScroll = sRow;
    else if (sRow >= sScroll + ROWS_VISIBLE)
        sScroll = sRow - ROWS_VISIBLE + 1;

    if (tabsChanged)
        DrawTabs();
    if (sScroll != oldScroll)
    {
        DrawPanel();
    }
    else
    {
        DrawRow(oldRow);
        DrawRow(sRow);
        CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
    }
    DrawHelp();
}

static void Task_CloseMessage(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        ClearDialogWindowAndFrame(WIN_MESSAGE, FALSE);
        FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 32, 20);
        PutWindowTilemap(WIN_TABS);
        PutWindowTilemap(WIN_ROWS);
        PutWindowTilemap(WIN_HELP);
        CopyBgTilemapBufferToVram(0);
        gTasks[taskId].func = Task_Input;
    }
}

// Called in the frame the text finishes. With INSTANT text that can be the frame of the press that turned to the
// last page, so the close press is only read from the next frame on.
static void Task_MessagePrinted(u8 taskId)
{
    gTasks[taskId].func = Task_CloseMessage;
}

static void Task_Input(u8 taskId)
{
    const struct JadeOption *option = &sPages[sPage].options[sRow];
    u32 lastRow = sPages[sPage].count - 1;
    s32 step = JOY_REPEAT(DPAD_RIGHT) ? 1 : JOY_REPEAT(DPAD_LEFT) ? -1 : 0;

    if (JOY_NEW(A_BUTTON)) // L too when L=A is on, so L changes no page then
    {
        if (sOnTabs)
        {
            MoveCursor(0, FALSE);
        }
        else if (option->message != JADE_OPTION_NO_MESSAGE)
        {
            PlaySE(SE_SELECT);
            JadeRun_BuildSettingMessage(gStringVar4, option->message);
            DisplayMessageAndContinueTask(taskId, WIN_MESSAGE, TILE_MSG_FRAME, PAL_MESSAGE, FONT_NORMAL,
                                          GetPlayerTextSpeedDelay(), gStringVar4, Task_MessagePrinted);
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_FadeOut;
    }
    else if (JOY_NEW(L_BUTTON))
    {
        ChangePage(-1);
    }
    else if (JOY_NEW(R_BUTTON))
    {
        ChangePage(1);
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        if (sOnTabs)
            MoveCursor(lastRow, FALSE);
        else if (sRow == 0)
            MoveCursor(0, TRUE);
        else
            MoveCursor(sRow - 1, FALSE);
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (sOnTabs)
            MoveCursor(0, FALSE);
        else if (sRow == lastRow)
            MoveCursor(0, TRUE);
        else
            MoveCursor(sRow + 1, FALSE);
    }
    else if (step != 0 && sOnTabs)
    {
        ChangePage(step);
    }
    else if (step != 0 && JadeOptions_Change(option, step))
    {
        PlaySE(SE_SELECT);
        DrawRow(sRow);
        CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
        DrawHelp();
    }
}

static void Task_FadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        FreeAllWindowBuffers();
        ResetSpriteData();
        FreeAllSpritePalettes();
        SetMainCallback2(gMain.savedCallback);
    }
}
