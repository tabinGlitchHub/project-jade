#include "global.h"
#include "bg.h"
#include "difficulty.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "jade_difficulty.h"
#include "jade_nuzlocke.h"
#include "jade_run_settings.h"
#include "jade_settings_ui.h"
#include "main.h"
#include "menu.h"
#include "option_menu.h"
#include "overworld.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Project Jade, goals 5, 5b and 24 (G24-c, flow 95 §9): the new-game settings, asked in steps so nobody scrolls.
// Difficulty, Nuzlocke (DexNav only when it's on), Leveling, Battle Rules, Speed (text and animations, G24-m), then a summary. A goes on, B goes back,
// START skips to the summary. Birch's speech hands over to it; it hands over to CB2_NewGame.
// After a lost Nuzlocke run (CB2_JadeRunLost) it first shows the "journey ends" text on a black screen,
// then the same steps pick the next run's settings; NewGameInitData then keeps what a run carries over.
//
// The settings are JadeOptions like the Options menu's (sRunOptions), which work on sChoices until the game starts.
// To add one: a row in enum JadeRunSettingsRow, an entry in sRunOptions and in its step in sStepRows, a field in
// struct JadeRunSettings with its flag in GetCurrent and ApplyPending, and a row on the Options menu's RUN page.

enum
{
    WIN_HEADER,
    WIN_BODY,
    WIN_HELP,
    WIN_STORY, // the lost-run text, white on black
};

#define TILE_HEADER 0x001 // 30x3
#define TILE_BODY   0x05B // 30x11
#define TILE_HELP   0x1A5 // 30x6
#define TILE_STORY  0x259 // 26x5

#define PAL_CHROME 1
#define PAL_ROWS   2
#define PAL_STORY  15

#define BODY_HEIGHT  84 // above the help box's line
#define ROW_LEFT     12
#define ROW_RIGHT    227
#define ROW_SPACING  21

#define LIST_LEFT    50 // the difficulty list
#define LIST_WIDTH   140
#define LIST_TOP     6

#define SUMMARY_LEFT   4
#define SUMMARY_WIDTH  232
#define SUMMARY_COLUMN 116
#define SUMMARY_ROWS   5
#define SUMMARY_LINE   14 // px a row

#define TAG_ICON 0x7A60

EWRAM_DATA static bool8 sHasPending = FALSE;
EWRAM_DATA static struct JadeRunSettings sPending = {0};
EWRAM_DATA static struct JadeRunSettings sChoices = {0}; // while the steps are open
EWRAM_DATA static bool8 sPendingNextRun = FALSE; // chosen after a lost run
EWRAM_DATA static bool8 sNextRunMode = FALSE;    // the steps are choosing the run after a lost one
EWRAM_DATA static bool8 sShowStory = FALSE;      // show the lost-run text before the settings
EWRAM_DATA static u8 sStep = 0;
EWRAM_DATA static u8 sSelected = 0;              // index into the step's rows

static void CB2_SetUpScreen(void);
static void Task_LostRunStory(u8 taskId);
static void Task_FadeIn(u8 taskId);
static void Task_Input(u8 taskId);
static void Task_FadeOut(u8 taskId);

// --- the settings ------------------------------------------------------------------------------------------

static const u8 sText_On[]  = _("ON");
static const u8 sText_Off[] = _("OFF");
static const u8 *const sChoices_OffOn[] = {sText_Off, sText_On};
static const u8 *const sChoices_OnOff[] = {sText_On, sText_Off};

#define HELP(line1, line2) {COMPOUND_STRING(line1), COMPOUND_STRING(line2)}

static const u8 *const sDifficultyNames[] =
{
    [DIFFICULTY_EASY]    = COMPOUND_STRING("EASY"),
    [DIFFICULTY_NORMAL]  = COMPOUND_STRING("NORMAL"),
    [DIFFICULTY_HARD]    = COMPOUND_STRING("HARD"),
    [DIFFICULTY_RADICAL] = COMPOUND_STRING("RADICAL"),
};
#define PLAYER_DIFFICULTY_COUNT ARRAY_COUNT(sDifficultyNames)

static const u8 *const sHelp_Difficulty[][2] =
{
    [DIFFICULTY_EASY]    = HELP("Weaker trainers: lower levels and", "no IVs. All else as in NORMAL."),
    [DIFFICULTY_NORMAL]  = HELP("The original game: vanilla", "trainers and rules."),
    [DIFFICULTY_HARD]    = HELP("Tougher, smarter trainers. Level", "caps, SET style, no bag vs. trainers."),
    [DIFFICULTY_RADICAL] = HELP("HARD rules, even stronger trainers", "and lower level caps. Unfair!"),
};

static const u8 *const sHelp_Nuzlocke[2][2] =
{
    HELP("Play without NUZLOCKE rules.", ""),
    HELP("Fainted POKéMON are lost, one catch", "per area. A whiteout ends the run."),
};

// Project Jade (G14). ON, OFF.
static const u8 *const sHelp_DexNav[2][2] =
{
    HELP("Search for a chosen wild POKéMON", "with DEXNAV, from the POKéDEX on."),
    HELP("No DEXNAV: catch only the POKéMON", "that appear by themselves."),
};

const u8 *const gJadeRunHelp_LevelCap[2][2] =
{
    HELP("POKéMON can always gain levels.", ""),
    HELP("No EXP. Points past the level of", "the next LEADER's best POKéMON."),
};

const u8 *const gJadeRunHelp_PartyExp[2][2] =
{
    HELP("Only POKéMON that battled, or hold", "an EXP. SHARE, get EXP. Points."),
    HELP("The whole party gets EXP. Points", "from every battle."),
};

// ON, OFF.
const u8 *const gJadeRunHelp_BattleItems[2][2] =
{
    HELP("Use items from the BAG in battle.", ""),
    HELP("No BAG in TRAINER battles. Items", "POKéMON hold still work."),
};

const u8 *const gJadeRunHelp_SleepClause[2][2] =
{
    HELP("Any number of POKéMON can be", "put to sleep."),
    HELP("Only one POKéMON on each side can", "be put to sleep at a time."),
};

const u8 *const gJadeRunHelp_InverseTypes[2][2] =
{
    HELP("The usual type chart.", ""),
    HELP("The type chart is turned around:", "FIRE beats WATER, and so on."),
};

// What the chosen difficulty forces (JadeTier_* ask about the save's).
static bool32 IsStrictTier(void)
{
    return sChoices.difficulty == DIFFICULTY_HARD || sChoices.difficulty == DIFFICULTY_RADICAL;
}

static u32 GetDifficulty(void)
{
    return sChoices.difficulty;
}

static void SetDifficulty(u32 value)
{
    sChoices.difficulty = value;
}

static u32 GetNuzlocke(void)
{
    return sChoices.nuzlocke;
}

static void SetNuzlocke(u32 value)
{
    sChoices.nuzlocke = value;
}

static u32 GetDexNavOff(void)
{
    return sChoices.nuzlocke && sChoices.dexNavOff;
}

static void SetDexNavOff(u32 value)
{
    sChoices.dexNavOff = value;
}

static u32 GetLevelCap(void)
{
    return IsStrictTier() || sChoices.levelCap;
}

static void SetLevelCap(u32 value)
{
    sChoices.levelCap = value;
}

static u32 GetPartyExp(void)
{
    return sChoices.partyExp;
}

static void SetPartyExp(u32 value)
{
    sChoices.partyExp = value;
}

static u32 GetNoBattleItems(void)
{
    return IsStrictTier() || sChoices.noBattleItems;
}

static void SetNoBattleItems(u32 value)
{
    sChoices.noBattleItems = value;
}

static u32 GetSleepClause(void)
{
    return sChoices.sleepClause;
}

static void SetSleepClause(u32 value)
{
    sChoices.sleepClause = value;
}

static u32 GetInverseTypes(void)
{
    return sChoices.inverseTypes;
}

static void SetInverseTypes(u32 value)
{
    sChoices.inverseTypes = value;
}

static u32 GetTextSpeed(void)
{
    return sChoices.textSpeed != 0 ? sChoices.textSpeed - 1u : OPTIONS_TEXT_SPEED_MID;
}

static void SetTextSpeed(u32 value)
{
    sChoices.textSpeed = value + 1;
}

static u32 GetAnimations(void)
{
    return sChoices.animations != 0 ? sChoices.animations - 1u : OPTIONS_ANIM_SPEED_X1;
}

static void SetAnimations(u32 value)
{
    sChoices.animations = value + 1;
}

#define SETTING(label_, choices_, help_, get_, set_, ...) {.label = COMPOUND_STRING(label_), .choices = choices_, .help = help_, .get = get_, .set = set_, .count = ARRAY_COUNT(choices_), .message = JADE_OPTION_NO_MESSAGE, __VA_ARGS__}

static const struct JadeOption sRunOptions[JADE_RUN_ROW_COUNT] =
{
    [JADE_RUN_ROW_DIFFICULTY]    = SETTING("DIFFICULTY", sDifficultyNames, sHelp_Difficulty, GetDifficulty, SetDifficulty),
    [JADE_RUN_ROW_NUZLOCKE]      = SETTING("NUZLOCKE", sChoices_OffOn, sHelp_Nuzlocke, GetNuzlocke, SetNuzlocke),
    [JADE_RUN_ROW_DEXNAV]        = SETTING("DEXNAV", sChoices_OnOff, sHelp_DexNav, GetDexNavOff, SetDexNavOff),
    [JADE_RUN_ROW_LEVEL_CAP]     = SETTING("LEVEL CAP", sChoices_OffOn, gJadeRunHelp_LevelCap, GetLevelCap, SetLevelCap, .isLocked = IsStrictTier),
    [JADE_RUN_ROW_PARTY_EXP]     = SETTING("PARTY EXP.", sChoices_OffOn, gJadeRunHelp_PartyExp, GetPartyExp, SetPartyExp),
    [JADE_RUN_ROW_BATTLE_ITEMS]  = SETTING("BATTLE ITEMS", sChoices_OnOff, gJadeRunHelp_BattleItems, GetNoBattleItems, SetNoBattleItems, .isLocked = IsStrictTier),
    [JADE_RUN_ROW_SLEEP_CLAUSE]  = SETTING("SLEEP CLAUSE", sChoices_OffOn, gJadeRunHelp_SleepClause, GetSleepClause, SetSleepClause),
    [JADE_RUN_ROW_INVERSE_TYPES] = SETTING("INVERSE TYPES", sChoices_OffOn, gJadeRunHelp_InverseTypes, GetInverseTypes, SetInverseTypes),
    [JADE_RUN_ROW_TEXT_SPEED]    = SETTING("TEXT SPEED", gJadeChoices_TextSpeed, gJadeHelp_TextSpeed, GetTextSpeed, SetTextSpeed),
    [JADE_RUN_ROW_ANIMATIONS]    = SETTING("ANIMATIONS", gJadeChoices_Animations, gJadeHelp_Animations, GetAnimations, SetAnimations),
};

// --- the steps ---------------------------------------------------------------------------------------------

static const u8 *const sStepNames[JADE_RUN_STEP_COUNT] =
{
    [JADE_RUN_STEP_DIFFICULTY]   = COMPOUND_STRING("DIFFICULTY"),
    [JADE_RUN_STEP_NUZLOCKE]     = COMPOUND_STRING("NUZLOCKE"),
    [JADE_RUN_STEP_LEVELING]     = COMPOUND_STRING("LEVELING"),
    [JADE_RUN_STEP_BATTLE_RULES] = COMPOUND_STRING("BATTLE RULES"),
    [JADE_RUN_STEP_SPEED]        = COMPOUND_STRING("SPEED"),
    [JADE_RUN_STEP_READY]        = COMPOUND_STRING("READY?"),
};

// The first row of each step; its rows end where the next step's begin.
static const u8 sStepRows[JADE_RUN_STEP_COUNT] =
{
    [JADE_RUN_STEP_DIFFICULTY]   = JADE_RUN_ROW_DIFFICULTY,
    [JADE_RUN_STEP_NUZLOCKE]     = JADE_RUN_ROW_NUZLOCKE,
    [JADE_RUN_STEP_LEVELING]     = JADE_RUN_ROW_LEVEL_CAP,
    [JADE_RUN_STEP_BATTLE_RULES] = JADE_RUN_ROW_BATTLE_ITEMS,
    [JADE_RUN_STEP_SPEED]        = JADE_RUN_ROW_TEXT_SPEED,
    [JADE_RUN_STEP_READY]        = JADE_RUN_ROW_COUNT,
};

static const u8 sHints_First[] = _("{A_BUTTON} NEXT   {START_BUTTON} SKIP TO THE END");
static const u8 sHints_Step[]  = _("{A_BUTTON} NEXT   {B_BUTTON} BACK   {START_BUTTON} SKIP TO THE END");
static const u8 sHints_Ready[] = _("{A_BUTTON} START THE GAME   {B_BUTTON} BACK");

static const u8 *const sHelp_Ready[2][2] =
{
    HELP("Begin with these settings? The rules", "stay; the speeds are in OPTIONS."),
    HELP("Begin the next run like this? The", "rules stay; the speeds are in OPTIONS."),
};

// Shown on a black screen after a lost Nuzlocke run, one page per A press.
static const u8 sText_LostRun[] = _("Your last POKéMON has fallen.\p"
                                    "{PLAYER}'s journey ends here.\p"
                                    "But a new journey can begin.\n"
                                    "Choose the settings for the next run.\p");
// After a run that caught something: its catches now make up the Littleroot park (NUZLOCKE.md §5).
static const u8 sText_LostRunPark[] = _("Your last POKéMON has fallen.\p"
                                        "{PLAYER}'s journey ends here.\p"
                                        "The POKéMON you caught on it\n"
                                        "now wait in LITTLEROOT PARK.\p"
                                        "On a Nuzlocke run, you may take\n"
                                        "one of them with you.\p"
                                        "But a new journey can begin.\n"
                                        "Choose the settings for the next run.\p");
static const u8 sStoryColors[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY};

// Dialogue boxes for the Options menu's read-only rows (A on the row). Two lines a page: \n starts the
// second line, \p waits for A or B and starts a new page.
static const u8 sText_DifficultyBoxStart[] = _("This run's difficulty is ");
static const u8 sText_DifficultyBoxEnd[] = _(".\p");
static const u8 sText_NuzlockeOffBox[] = _("NUZLOCKE is off for this run.");
// Project Jade (G14): the DEXNAV row's box, and how to use it.
static const u8 sText_DexNavOffBox[] = _("DEXNAV is off for this NUZLOCKE run.");
static const u8 sText_DexNavOnBox[] = _("DEXNAV is on for this run.\p"
                                        "Once you have the POKéDEX, open\n"
                                        "DEXNAV from the START menu.\p"
                                        "Choose a POKéMON seen here: A\n"
                                        "searches now, R registers it.\p"
                                        "Then press R outside to search\n"
                                        "for the registered POKéMON.\p"
                                        "The other wild POKéMON leave\n"
                                        "(shinies stay), and it appears.\p"
                                        "Walk up to it to battle. If you\n"
                                        "run or ride a BIKE, it flees!\p"
                                        "Each one you beat or catch raises\n"
                                        "the species' search level.\p"
                                        "Higher levels bring egg moves,\n"
                                        "hidden abilities, items and IVs.");

// Goal 5b's rules, one page each (jade/docs/design/NUZLOCKE.md §2, built in src/jade_nuzlocke.c).
static const u8 sText_NuzlockeOnBox[] = _("NUZLOCKE is on for this run.\n"
                                          "These are its rules.\p"
                                          "A POKéMON that faints is dead. It's\n"
                                          "released when the battle ends.\p"
                                          "Only the first wild POKéMON met\n"
                                          "in each area can be caught.\p"
                                          "A POKéMON from a family you've\n"
                                          "caught doesn't use up the area.\p"
                                          "A shiny can always be caught and\n"
                                          "doesn't use up the area.\p"
                                          "Every catch must get a nickname.\p"
                                          "Gifts and statics use up their area,\n"
                                          "but your starter doesn't.\p"
                                          "If you white out, the run is lost.");

// --- graphics ----------------------------------------------------------------------------------------------

static const u32 sIcon_Gfx[] = INCGFX_U32("graphics/jade/options/run.png", ".4bpp");
static const u16 sIcon_Pal[] = INCGFX_U16("graphics/jade/options/run.png", ".gbapal");

static const u8 sColors_Bar[] = {TEXT_COLOR_TRANSPARENT, COL_WHITE, COL_BAR_SH};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_HEADER] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 3,
        .paletteNum = PAL_CHROME,
        .baseBlock = TILE_HEADER,
    },
    [WIN_BODY] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 3,
        .width = 30,
        .height = 11,
        .paletteNum = PAL_ROWS,
        .baseBlock = TILE_BODY,
    },
    [WIN_HELP] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 14,
        .width = 30,
        .height = 6,
        .paletteNum = PAL_CHROME,
        .baseBlock = TILE_HELP,
    },
    [WIN_STORY] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 7,
        .width = 26,
        .height = 5,
        .paletteNum = PAL_STORY,
        .baseBlock = TILE_STORY,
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
        .bg = 1, // the stripes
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

// --- the choices, before and after the wipe ----------------------------------------------------------------

void JadeRunSettings_SetPending(const struct JadeRunSettings *settings)
{
    sPending = *settings;
    if (!sPending.nuzlocke) // only a Nuzlocke run may switch DexNav off
        sPending.dexNavOff = FALSE;
    sPendingNextRun = FALSE;
    sHasPending = TRUE;
}

// The pending settings start the run after a lost one: NewGameInitData keeps the trainer ID and park.
void JadeRunSettings_SetPendingNextRun(const struct JadeRunSettings *settings)
{
    JadeRunSettings_SetPending(settings);
    sPendingNextRun = TRUE;
}

bool32 JadeRunSettings_IsNextRun(void)
{
    return sHasPending && sPendingNextRun;
}

static void SetFlagTo(u32 flag, bool32 on)
{
    if (on)
        FlagSet(flag);
    else
        FlagClear(flag);
}

// Called at the end of NewGameInitData, after the save was wiped. Without a pending choice (the dev
// boot-into-battle ROM skips the screen) the run stays Normal with everything else off.
void JadeRunSettings_ApplyPending(void)
{
    if (!sHasPending)
        return;
    sHasPending = FALSE;
    sPendingNextRun = FALSE;

    SetCurrentDifficultyLevel(sPending.difficulty);
    SetFlagTo(FLAG_JADE_NUZLOCKE, sPending.nuzlocke);
    SetFlagTo(FLAG_JADE_DEXNAV_OFF, sPending.dexNavOff);
    SetFlagTo(FLAG_JADE_LEVEL_CAP, sPending.levelCap);
    SetFlagTo(FLAG_JADE_PARTY_EXP, sPending.partyExp);
    SetFlagTo(FLAG_JADE_NO_BATTLE_ITEMS, sPending.noBattleItems);
    SetFlagTo(FLAG_JADE_SLEEP_CLAUSE, sPending.sleepClause);
    SetFlagTo(FLAG_JADE_INVERSE_RUN, sPending.inverseTypes);
    if (JadeTier_ForcesSetStyle())
        gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SET;
    if (sPending.textSpeed != 0)
        gSaveBlock2Ptr->optionsTextSpeed = sPending.textSpeed - 1;
    if (sPending.animations != 0)
    {
        u32 animations = sPending.animations - 1;

        gSaveBlock2Ptr->optionsBattleSceneOff = (animations == BATTLE_SCENE_CHOICE_OFF);
        if (animations != BATTLE_SCENE_CHOICE_OFF)
            gSaveBlock2Ptr->optionsAnimSpeed = animations;
    }
}

void JadeRunSettings_GetCurrent(struct JadeRunSettings *dst)
{
    dst->difficulty = GetCurrentDifficultyLevel();
    if (dst->difficulty >= PLAYER_DIFFICULTY_COUNT)
        dst->difficulty = DIFFICULTY_NORMAL;
    dst->nuzlocke = FlagGet(FLAG_JADE_NUZLOCKE);
    dst->dexNavOff = FlagGet(FLAG_JADE_DEXNAV_OFF);
    dst->levelCap = FlagGet(FLAG_JADE_LEVEL_CAP);
    dst->partyExp = FlagGet(FLAG_JADE_PARTY_EXP);
    dst->noBattleItems = FlagGet(FLAG_JADE_NO_BATTLE_ITEMS);
    dst->sleepClause = FlagGet(FLAG_JADE_SLEEP_CLAUSE);
    dst->inverseTypes = FlagGet(FLAG_JADE_INVERSE_RUN);
    dst->textSpeed = gSaveBlock2Ptr->optionsTextSpeed + 1;
    dst->animations = (gSaveBlock2Ptr->optionsBattleSceneOff ? BATTLE_SCENE_CHOICE_OFF : gSaveBlock2Ptr->optionsAnimSpeed) + 1;
}

bool32 JadeRun_IsNuzlocke(void)
{
    return FlagGet(FLAG_JADE_NUZLOCKE);
}

bool32 JadeRun_IsInverse(void)
{
    return FlagGet(FLAG_JADE_INVERSE_RUN);
}

const u8 *JadeRunSettings_GetLostRunText(void)
{
    return JadeNuzlocke_GetParkCount() != 0 ? sText_LostRunPark : sText_LostRun;
}

const u8 *JadeRun_GetDifficultyName(enum DifficultyLevel difficulty)
{
    return sDifficultyNames[difficulty < PLAYER_DIFFICULTY_COUNT ? difficulty : DIFFICULTY_NORMAL];
}

// The text of the Options menu's dialogue box for a read-only row, for this run.
void JadeRun_BuildSettingMessage(u8 *dst, enum JadeRunSettingsRow row)
{
    if (row == JADE_RUN_ROW_DIFFICULTY)
    {
        enum DifficultyLevel difficulty = GetCurrentDifficultyLevel();
        const u8 *const *help = sHelp_Difficulty[difficulty < PLAYER_DIFFICULTY_COUNT ? difficulty : DIFFICULTY_NORMAL];

        dst = StringCopy(dst, sText_DifficultyBoxStart);
        dst = StringAppend(dst, JadeRun_GetDifficultyName(difficulty));
        dst = StringAppend(dst, sText_DifficultyBoxEnd);
        dst = StringAppend(dst, help[0]);
        dst = StringAppend(dst, gText_NewLine);
        StringAppend(dst, help[1]);
    }
    else if (row == JADE_RUN_ROW_DEXNAV)
    {
        StringCopy(dst, FlagGet(FLAG_JADE_DEXNAV_OFF) ? sText_DexNavOffBox : sText_DexNavOnBox);
    }
    else
    {
        StringCopy(dst, JadeRun_IsNuzlocke() ? sText_NuzlockeOnBox : sText_NuzlockeOffBox);
    }
}

// --- the steps' logic --------------------------------------------------------------------------------------

struct JadeRunSettings *JadeRunSettings_GetChoices(void)
{
    return &sChoices;
}

const struct JadeOption *JadeRunSettings_GetOption(enum JadeRunSettingsRow row)
{
    return &sRunOptions[row];
}

const u8 *JadeRunSettings_GetStepName(enum JadeRunStep step)
{
    return sStepNames[step];
}

const u8 *JadeRunSettings_GetStepHints(enum JadeRunStep step)
{
    if (step == JADE_RUN_STEP_READY)
        return sHints_Ready;
    return step == JADE_RUN_STEP_DIFFICULTY ? sHints_First : sHints_Step;
}

const u8 *const *JadeRunSettings_GetReadyHelp(bool32 nextRun)
{
    return sHelp_Ready[nextRun != FALSE];
}

u32 JadeRunSettings_GetStepRows(enum JadeRunStep step, u8 *rows)
{
    u32 row, count = 0;

    if (step >= JADE_RUN_STEP_READY)
        return 0;
    for (row = sStepRows[step]; row < sStepRows[step + 1]; row++)
    {
        if (row != JADE_RUN_ROW_DEXNAV || sChoices.nuzlocke)
            rows[count++] = row;
    }
    return count;
}

// The first row from start on, going by step (-1 or 1) with wrap, that the cursor can stand on. Every step has one.
static u32 FindFreeRow(const u8 *rows, u32 count, u32 start, s32 step)
{
    u32 i, index = start;

    for (i = 0; i < count; i++)
    {
        if (!JadeOptions_IsLocked(&sRunOptions[rows[index]]))
            return index;
        index = (index + count + step) % count;
    }
    return start;
}

// --- drawing -----------------------------------------------------------------------------------------------

static void DrawHeader(void)
{
    u32 i;

    FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(COL_BAR));
    AddTextPrinterParameterized3(WIN_HEADER, FONT_NORMAL, 27, 4, sColors_Bar, TEXT_SKIP_DRAW, sStepNames[sStep]);
    for (i = 0; i < JADE_RUN_STEP_COUNT; i++) // done, now, to come
        JadeSettingsUi_FillRounded(WIN_HEADER, i == sStep ? COL_ORANGE : i < sStep ? COL_CARD : COL_BORDER, 234 - (JADE_RUN_STEP_COUNT - 1 - i) * 13 - 10, 8, 10, 6, 2);
    FillWindowPixelRect(WIN_HEADER, PIXEL_FILL(COL_BAR_LINE), 0, 22, DISPLAY_WIDTH, 1);
    FillWindowPixelRect(WIN_HEADER, PIXEL_FILL(0), 0, 23, DISPLAY_WIDTH, 1); // stripes
    CopyWindowToVram(WIN_HEADER, COPYWIN_GFX);
}

static void DrawDifficultyList(void)
{
    u32 i;

    JadeSettingsUi_DrawBox(WIN_BODY, ROW_CARD, ROW_BORDER, LIST_LEFT, LIST_TOP, LIST_WIDTH, PLAYER_DIFFICULTY_COUNT * 16 + 8, 4);
    for (i = 0; i < PLAYER_DIFFICULTY_COUNT; i++)
    {
        const u8 *name = sDifficultyNames[i];
        bool32 selected = (i == sChoices.difficulty);
        u32 y = LIST_TOP + 4 + i * 16;

        if (selected)
            JadeSettingsUi_DrawBox(WIN_BODY, ROW_CREAM, ROW_ORANGE, LIST_LEFT + 2, y, LIST_WIDTH - 4, 16, 3);
        AddTextPrinterParameterized3(WIN_BODY, FONT_NORMAL, LIST_LEFT + (LIST_WIDTH - GetStringWidth(FONT_NORMAL, name, 0)) / 2, y,
                                     selected ? gJadeSettingsColors_RowSelected : gJadeSettingsColors_Row, TEXT_SKIP_DRAW, name);
    }
}

static void DrawRows(void)
{
    u8 rows[JADE_RUN_ROW_COUNT];
    u32 count = JadeRunSettings_GetStepRows(sStep, rows);
    u32 top = 40 - count * 10;
    u32 i;

    for (i = 0; i < count; i++)
    {
        u8 text[32];
        const struct JadeOption *option = &sRunOptions[rows[i]];
        struct JadeSettingsRow view =
        {
            .label = option->label,
            .value = text,
            .choice = option->get(),
            .count = option->count,
            .selected = (i == sSelected),
            .locked = JadeOptions_IsLocked(option),
        };

        JadeOptions_GetValueText(option, view.choice, text);
        JadeSettingsUi_DrawRow(WIN_BODY, &view, ROW_LEFT, ROW_RIGHT, top + i * ROW_SPACING, TRUE);
    }
}

static void DrawSummary(void)
{
    u32 i;

    JadeSettingsUi_DrawBox(WIN_BODY, ROW_CARD, ROW_BORDER, SUMMARY_LEFT, 4, SUMMARY_WIDTH, SUMMARY_ROWS * SUMMARY_LINE + 6, 4);
    FillWindowPixelRect(WIN_BODY, PIXEL_FILL(ROW_LABEL_SH), 119, 8, 1, SUMMARY_ROWS * SUMMARY_LINE - 2);
    for (i = 0; i < JADE_RUN_ROW_COUNT; i++)
    {
        u8 text[32];
        const struct JadeOption *option = &sRunOptions[i];
        u32 x = SUMMARY_LEFT + 6 + (i / SUMMARY_ROWS) * SUMMARY_COLUMN;
        u32 y = 7 + (i % SUMMARY_ROWS) * SUMMARY_LINE;

        JadeOptions_GetValueText(option, option->get(), text);
        AddTextPrinterParameterized3(WIN_BODY, FONT_SMALL, x, y, gJadeSettingsColors_Row, TEXT_SKIP_DRAW, option->label);
        AddTextPrinterParameterized3(WIN_BODY, FONT_SMALL, x + SUMMARY_COLUMN - 12 - GetStringWidth(FONT_SMALL, text, 0), y,
                                     gJadeSettingsColors_RowValue, TEXT_SKIP_DRAW, text);
    }
}

static void DrawBody(void)
{
    FillWindowPixelBuffer(WIN_BODY, PIXEL_FILL(0));
    if (sStep == JADE_RUN_STEP_DIFFICULTY)
        DrawDifficultyList();
    else if (sStep == JADE_RUN_STEP_READY)
        DrawSummary();
    else
        DrawRows();
    FillWindowPixelRect(WIN_BODY, PIXEL_FILL(ROW_BAR_LINE), 0, BODY_HEIGHT, DISPLAY_WIDTH, 1);
    FillWindowPixelRect(WIN_BODY, PIXEL_FILL(ROW_BAR), 0, BODY_HEIGHT + 1, DISPLAY_WIDTH, 11 * 8 - BODY_HEIGHT - 1);
    CopyWindowToVram(WIN_BODY, COPYWIN_GFX);
}

static void DrawHelp(void)
{
    const u8 *const *help;
    u32 i;

    if (sStep == JADE_RUN_STEP_READY)
    {
        help = JadeRunSettings_GetReadyHelp(sNextRunMode);
    }
    else
    {
        u8 rows[JADE_RUN_ROW_COUNT];
        const struct JadeOption *option;

        JadeRunSettings_GetStepRows(sStep, rows);
        option = &sRunOptions[rows[sSelected]];
        help = option->help[option->get()];
    }

    FillWindowPixelBuffer(WIN_HELP, PIXEL_FILL(COL_BAR));
    for (i = 0; i < 2; i++)
        AddTextPrinterParameterized3(WIN_HELP, JadeSettingsUi_PickFont(help[i], JADE_OPTION_HELP_WIDTH), 10, i * 16, sColors_Bar, TEXT_SKIP_DRAW, help[i]);
    AddTextPrinterParameterized3(WIN_HELP, FONT_SMALL, 10, 33, sColors_Bar, TEXT_SKIP_DRAW, JadeRunSettings_GetStepHints(sStep));
    CopyWindowToVram(WIN_HELP, COPYWIN_GFX);
}

static void ShowStep(u32 step)
{
    u8 rows[JADE_RUN_ROW_COUNT];
    u32 count;

    sStep = step;
    count = JadeRunSettings_GetStepRows(step, rows);
    sSelected = FindFreeRow(rows, count, 0, 1);
    DrawHeader();
    DrawBody();
    DrawHelp();
}

static void CreateIcon(void)
{
    struct SpriteSheet sheet = {sIcon_Gfx, 4 * TILE_SIZE_4BPP, TAG_ICON};
    struct SpritePalette palette = {sIcon_Pal, TAG_ICON};
    struct SpriteTemplate template =
    {
        .tileTag = TAG_ICON,
        .paletteTag = TAG_ICON,
        .oam = &sOam_Icon,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    };

    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&palette);
    CreateSprite(&template, 6 + 8, 3 + 8, 0);
}

// --- the screen --------------------------------------------------------------------------------------------

static void MainCB2(void)
{
    RunTasks();
    if (!sShowStory)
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

// Birch's speech: settings for a new game.
void CB2_JadeRunSettings(void)
{
    static const struct JadeRunSettings sDefaults = {.difficulty = DIFFICULTY_NORMAL};

    sChoices = sDefaults;
    sNextRunMode = FALSE;
    sShowStory = FALSE;
    SetMainCallback2(CB2_SetUpScreen);
}

// A lost Nuzlocke run (CB2_WhiteOut, or Continue on a save of one): the text, then the next run's settings.
void CB2_JadeRunLost(void)
{
    JadeRunSettings_GetCurrent(&sChoices); // the next run starts from the lost run's settings (not yet reset)
    sNextRunMode = TRUE;
    sShowStory = TRUE;
    SetMainCallback1(NULL); // the field's, still set after a battle
    SetMainCallback2(CB2_SetUpScreen);
}

static void CB2_SetUpScreen(void)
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
        if (sShowStory)
        {
            static const u16 sBlack[] = {RGB_BLACK};

            LoadPalette(sBlack, BG_PLTT_ID(0), sizeof(sBlack));
            Menu_LoadStdPalAt(BG_PLTT_ID(PAL_STORY));
        }
        else
        {
            JadeSettingsUi_LoadStripes(PAL_CHROME, 32);
            LoadPalette(&gJadeSettingsChrome_Pal[COL_BAR_LINE], BG_PLTT_ID(0), PLTT_SIZEOF(1)); // the backdrop
            LoadPalette(gJadeSettingsChrome_Pal, BG_PLTT_ID(PAL_CHROME), PLTT_SIZE_4BPP);
            LoadPalette(gJadeSettingsRows_Pal, BG_PLTT_ID(PAL_ROWS), PLTT_SIZE_4BPP);
        }
        gMain.state++;
        break;
    case 4:
        if (sShowStory)
        {
            FillWindowPixelBuffer(WIN_STORY, PIXEL_FILL(0));
            PutWindowTilemap(WIN_STORY);
            CopyWindowToVram(WIN_STORY, COPYWIN_FULL);
            CreateTask(Task_LostRunStory, 0);
        }
        else
        {
            CreateIcon();
            PutWindowTilemap(WIN_HEADER);
            PutWindowTilemap(WIN_BODY);
            PutWindowTilemap(WIN_HELP);
            ShowStep(JADE_RUN_STEP_DIFFICULTY);
            CopyBgTilemapBufferToVram(0);
            CreateTask(Task_FadeIn, 0);
        }
        gMain.state++;
        break;
    case 5:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB);
        SetMainCallback2(MainCB2);
        return;
    }
}

#define tStoryState data[0]

static void Task_LostRunStory(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tStoryState)
    {
    case 0:
        if (gPaletteFade.active)
            break;
        StringExpandPlaceholders(gStringVar4, JadeRunSettings_GetLostRunText());
        gTextFlags.canABSpeedUpPrint = TRUE;
        AddTextPrinterParameterized4(WIN_STORY, FONT_NORMAL, 0, 1, 0, 0, sStoryColors, GetPlayerTextSpeedDelay(), gStringVar4);
        tStoryState++;
        break;
    case 1:
        RunTextPrinters();
        if (IsTextPrinterActiveOnWindow(WIN_STORY))
            break;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        tStoryState++;
        break;
    case 2:
        if (gPaletteFade.active)
            break;
        DestroyTask(taskId);
        FreeAllWindowBuffers();
        sShowStory = FALSE;
        SetMainCallback2(CB2_SetUpScreen); // the same screen again, now with the settings
        break;
    }
}

#undef tStoryState

static void Task_FadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_Input;
}

static void MoveSelection(s32 step)
{
    u8 rows[JADE_RUN_ROW_COUNT];
    u32 count = JadeRunSettings_GetStepRows(sStep, rows);
    u32 selected;

    if (count == 0)
        return;
    selected = FindFreeRow(rows, count, (sSelected + count + step) % count, step);
    if (selected == sSelected)
        return;
    PlaySE(SE_SELECT);
    sSelected = selected;
    DrawBody();
    DrawHelp();
}

static void ChangeSelected(s32 step)
{
    u8 rows[JADE_RUN_ROW_COUNT];

    if (sSelected < JadeRunSettings_GetStepRows(sStep, rows) && JadeOptions_Change(&sRunOptions[rows[sSelected]], step))
    {
        PlaySE(SE_SELECT);
        DrawBody(); // all of it: NUZLOCKE shows or hides DEXNAV
        DrawHelp();
    }
}

static void Task_Input(u8 taskId)
{
    s32 vertical = JOY_REPEAT(DPAD_DOWN) ? 1 : JOY_REPEAT(DPAD_UP) ? -1 : 0;
    s32 horizontal = JOY_REPEAT(DPAD_RIGHT) ? 1 : JOY_REPEAT(DPAD_LEFT) ? -1 : 0;

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (sStep == JADE_RUN_STEP_READY)
        {
            if (sNextRunMode)
                JadeRunSettings_SetPendingNextRun(&sChoices);
            else
                JadeRunSettings_SetPending(&sChoices);
            sNextRunMode = FALSE;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gTasks[taskId].func = Task_FadeOut;
        }
        else
        {
            ShowStep(sStep + 1);
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        if (sStep != JADE_RUN_STEP_DIFFICULTY)
        {
            PlaySE(SE_SELECT);
            ShowStep(sStep - 1);
        }
    }
    else if (JOY_NEW(START_BUTTON)) // never starts the game: the summary does, with A
    {
        if (sStep != JADE_RUN_STEP_READY)
        {
            PlaySE(SE_SELECT);
            ShowStep(JADE_RUN_STEP_READY);
        }
    }
    else if (vertical != 0)
    {
        if (sStep == JADE_RUN_STEP_DIFFICULTY) // a list: the row is the choice
            ChangeSelected(vertical);
        else
            MoveSelection(vertical);
    }
    else if (horizontal != 0)
    {
        ChangeSelected(horizontal);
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
        SetMainCallback2(CB2_NewGame);
    }
}
