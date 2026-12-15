#include "global.h"
#include "bg.h"
#include "difficulty.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "jade_difficulty.h"
#include "jade_nuzlocke.h"
#include "jade_run_settings.h"
#include "main.h"
#include "menu.h"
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

// Project Jade, goals 5 and 5b: the new-game settings screen. It looks like the Options menu: a header,
// the rows (difficulty with its four choices on a second line, Nuzlocke, DexNav (G14), Start) and a help box that
// explains the highlighted row. Birch's speech hands over to it; it hands over to CB2_NewGame.
// After a lost Nuzlocke run (CB2_JadeRunLost) it first shows the "journey ends" text on a black screen,
// then the same screen picks the next run's settings; NewGameInitData then keeps what a run carries over.

#define tSelection data[0]
#define tDifficulty data[1]
#define tNuzlocke data[2]
#define tDexNav data[3]

enum
{
    WIN_HEADER,
    WIN_ROWS,
    WIN_HELP,
    WIN_STORY, // the lost-run text, white on black
};

// Pixel rows inside WIN_ROWS. Difficulty uses two lines: its label, then the choices.
#define YPOS_DIFFICULTY         0
#define YPOS_DIFFICULTY_CHOICES 16
#define YPOS_NUZLOCKE           32
#define YPOS_DEXNAV             48
#define YPOS_START              64
#define ROWS_WINDOW_TOP_PX      32 // tilemapTop 4

#define FRAME_TILES   0x1A2
#define FRAME_PALETTE 7
#define TEXT_PALETTE  1
#define STORY_PALETTE 15
#define STORY_TILES   0x1B0 // after the frame tiles

EWRAM_DATA static bool8 sHasPending = FALSE;
EWRAM_DATA static u8 sPendingDifficulty = 0;
EWRAM_DATA static bool8 sPendingNuzlocke = FALSE;
EWRAM_DATA static bool8 sPendingDexNavOff = FALSE;
EWRAM_DATA static bool8 sPendingNextRun = FALSE; // chosen on the lost-run screen
EWRAM_DATA static bool8 sNextRunMode = FALSE;    // the screen is choosing the run after a lost one
EWRAM_DATA static bool8 sShowStory = FALSE;      // show the lost-run text before the settings

static void CB2_SetUpScreen(void);
static void Task_LostRunStory(u8 taskId);
static void Task_RunSettingsFadeIn(u8 taskId);
static void Task_RunSettingsInput(u8 taskId);
static void Task_RunSettingsFadeOut(u8 taskId);

static const u8 sText_Header[] = _("NEW GAME SETTINGS");
static const u8 sText_HeaderNextRun[] = _("NEXT RUN SETTINGS");
static const u8 sText_Difficulty[] = _("DIFFICULTY");
static const u8 sText_Nuzlocke[] = _("NUZLOCKE");
static const u8 sText_DexNav[] = _("DEXNAV");
static const u8 sText_Start[] = _("START");

static const u8 sText_Easy[]    = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}EASY");
static const u8 sText_Normal[]  = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}NORMAL");
static const u8 sText_Hard[]    = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}HARD");
static const u8 sText_Radical[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}RADICAL");
static const u8 sText_Off[]     = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}OFF");
static const u8 sText_On[]      = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}ON");

// Easy..Radical, in DifficultyLevel order.
static const u8 *const sDifficultyChoices[] =
{
    [DIFFICULTY_EASY]    = sText_Easy,
    [DIFFICULTY_NORMAL]  = sText_Normal,
    [DIFFICULTY_HARD]    = sText_Hard,
    [DIFFICULTY_RADICAL] = sText_Radical,
};
#define PLAYER_DIFFICULTY_COUNT ARRAY_COUNT(sDifficultyChoices)

static const struct JadeRunSettingsHelp sDifficultyHelp[] =
{
    [DIFFICULTY_EASY]    = {COMPOUND_STRING("Weaker trainers: lower levels and"),
                            COMPOUND_STRING("no IVs. All else as in NORMAL.")},
    [DIFFICULTY_NORMAL]  = {COMPOUND_STRING("The original game: vanilla"),
                            COMPOUND_STRING("trainers, no level caps.")},
    [DIFFICULTY_HARD]    = {COMPOUND_STRING("Tougher, smarter trainers. Level"),
                            COMPOUND_STRING("caps, SET style, no bag vs. trainers.")},
    [DIFFICULTY_RADICAL] = {COMPOUND_STRING("HARD rules, even stronger trainers"),
                            COMPOUND_STRING("and lower level caps. Unfair!")},
};

static const struct JadeRunSettingsHelp sNuzlockeHelp[] =
{
    [FALSE] = {COMPOUND_STRING("Play without NUZLOCKE rules."),
               COMPOUND_STRING("")},
    [TRUE]  = {COMPOUND_STRING("Fainted POKéMON are lost, one catch"),
               COMPOUND_STRING("per area. A whiteout ends the run.")},
};

// Project Jade (G14).
static const struct JadeRunSettingsHelp sDexNavHelp[] =
{
    [FALSE] = {COMPOUND_STRING("No DEXNAV: catch only the POKéMON"),
               COMPOUND_STRING("that appear by themselves.")},
    [TRUE]  = {COMPOUND_STRING("Search for a chosen wild POKéMON"),
               COMPOUND_STRING("with DEXNAV, from the POKéDEX on.")},
    [JADE_DEXNAV_HELP_ALWAYS_ON] = {COMPOUND_STRING("DEXNAV can only be turned off"),
                                    COMPOUND_STRING("in a NUZLOCKE run.")},
};

static const struct JadeRunSettingsHelp sStartHelp =
{
    COMPOUND_STRING("Begin with these settings. They"),
    COMPOUND_STRING("can't be changed later."),
};

static const struct JadeRunSettingsHelp sStartHelpNextRun =
{
    COMPOUND_STRING("Begin the next run with these"),
    COMPOUND_STRING("settings. They can't be changed later."),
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

// Plain names for the Options menu's read-only DIFFICULTY row.
static const u8 *const sDifficultyNames[] =
{
    [DIFFICULTY_EASY]    = COMPOUND_STRING("EASY"),
    [DIFFICULTY_NORMAL]  = COMPOUND_STRING("NORMAL"),
    [DIFFICULTY_HARD]    = COMPOUND_STRING("HARD"),
    [DIFFICULTY_RADICAL] = COMPOUND_STRING("RADICAL"),
};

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

static const u16 sText_Pal[] = INCGFX_U16("graphics/interface/option_menu_text.pal", ".gbapal");
static const u16 sBg_Pal[] = {RGB(17, 18, 31)};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_HEADER] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 1,
        .width = 26,
        .height = 2,
        .paletteNum = TEXT_PALETTE,
        .baseBlock = 2,
    },
    [WIN_ROWS] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 4,
        .width = 26,
        .height = 10,
        .paletteNum = TEXT_PALETTE,
        .baseBlock = 2 + 26 * 2,
    },
    [WIN_HELP] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 26,
        .height = 4,
        .paletteNum = TEXT_PALETTE,
        .baseBlock = 2 + 26 * 2 + 26 * 10, // ends at FRAME_TILES
    },
    [WIN_STORY] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 7,
        .width = 26,
        .height = 5,
        .paletteNum = STORY_PALETTE,
        .baseBlock = STORY_TILES,
    },
    DUMMY_WIN_TEMPLATE
};

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 0,
        .charBaseIndex = 1,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    }
};

void JadeRunSettings_SetPending(enum DifficultyLevel difficulty, bool32 nuzlocke, bool32 dexNav)
{
    sPendingDifficulty = difficulty;
    sPendingNuzlocke = nuzlocke;
    sPendingDexNavOff = nuzlocke && !dexNav; // only a Nuzlocke run may switch DexNav off
    sPendingNextRun = FALSE;
    sHasPending = TRUE;
}

// The pending settings start the run after a lost one: NewGameInitData keeps the trainer ID and park.
void JadeRunSettings_SetPendingNextRun(enum DifficultyLevel difficulty, bool32 nuzlocke, bool32 dexNav)
{
    JadeRunSettings_SetPending(difficulty, nuzlocke, dexNav);
    sPendingNextRun = TRUE;
}

bool32 JadeRunSettings_IsNextRun(void)
{
    return sHasPending && sPendingNextRun;
}

// Called at the end of NewGameInitData, after the save was wiped. Without a pending choice (the dev
// boot-into-battle ROM skips the screen) the run stays Normal without Nuzlocke.
void JadeRunSettings_ApplyPending(void)
{
    if (!sHasPending)
        return;
    sHasPending = FALSE;
    sPendingNextRun = FALSE;

    SetCurrentDifficultyLevel(sPendingDifficulty);
    if (sPendingNuzlocke)
        FlagSet(FLAG_JADE_NUZLOCKE);
    else
        FlagClear(FLAG_JADE_NUZLOCKE);
    if (sPendingDexNavOff)
        FlagSet(FLAG_JADE_DEXNAV_OFF);
    else
        FlagClear(FLAG_JADE_DEXNAV_OFF);
    if (JadeTier_ForcesSetStyle())
        gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SET;
}

bool32 JadeRun_IsNuzlocke(void)
{
    return FlagGet(FLAG_JADE_NUZLOCKE);
}

const struct JadeRunSettingsHelp *JadeRunSettings_GetHelp(enum JadeRunSettingsRow row, u32 value)
{
    switch (row)
    {
    case JADE_RUN_ROW_DIFFICULTY:
        return &sDifficultyHelp[value < PLAYER_DIFFICULTY_COUNT ? value : DIFFICULTY_NORMAL];
    case JADE_RUN_ROW_NUZLOCKE:
        return &sNuzlockeHelp[value != FALSE];
    case JADE_RUN_ROW_DEXNAV:
        return &sDexNavHelp[value < ARRAY_COUNT(sDexNavHelp) ? value : TRUE];
    default: // START: value is TRUE on the lost-run screen
        return value ? &sStartHelpNextRun : &sStartHelp;
    }
}

const u8 *JadeRunSettings_GetLostRunText(void)
{
    return JadeNuzlocke_GetParkCount() != 0 ? sText_LostRunPark : sText_LostRun;
}

const u8 *JadeRun_GetDifficultyName(enum DifficultyLevel difficulty)
{
    return sDifficultyNames[difficulty < ARRAY_COUNT(sDifficultyNames) ? difficulty : DIFFICULTY_NORMAL];
}

// The text of the Options menu's dialogue box for a read-only row, for this run.
void JadeRun_BuildSettingMessage(u8 *dst, enum JadeRunSettingsRow row)
{
    if (row == JADE_RUN_ROW_DIFFICULTY)
    {
        enum DifficultyLevel difficulty = GetCurrentDifficultyLevel();
        const struct JadeRunSettingsHelp *help = JadeRunSettings_GetHelp(JADE_RUN_ROW_DIFFICULTY, difficulty);

        dst = StringCopy(dst, sText_DifficultyBoxStart);
        dst = StringAppend(dst, JadeRun_GetDifficultyName(difficulty));
        dst = StringAppend(dst, sText_DifficultyBoxEnd);
        dst = StringAppend(dst, help->line1);
        dst = StringAppend(dst, gText_NewLine);
        StringAppend(dst, help->line2);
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

static void MainCB2(void)
{
    RunTasks();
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

// Same as the Options menu: a choice is green, or red when selected.
static void DrawChoice(const u8 *text, u32 x, u32 y, bool32 selected)
{
    u8 dst[16];
    u32 i;

    for (i = 0; *text != EOS && i < ARRAY_COUNT(dst) - 1; i++)
        dst[i] = *(text++);
    if (selected)
    {
        dst[2] = TEXT_COLOR_RED;
        dst[5] = TEXT_COLOR_LIGHT_RED;
    }
    dst[i] = EOS;
    AddTextPrinterParameterized(WIN_ROWS, FONT_NORMAL, dst, x, y + 1, TEXT_SKIP_DRAW, NULL);
}

static void ClearRowArea(u32 x, u32 y, u32 width)
{
    FillWindowPixelRect(WIN_ROWS, PIXEL_FILL(1), x, y, width, 16);
}

static void DrawDifficultyChoices(u32 selection)
{
    const s32 left = 24, right = 198;
    s32 widths[PLAYER_DIFFICULTY_COUNT];
    s32 total = 0, gap, x;
    u32 i;

    ClearRowArea(0, YPOS_DIFFICULTY_CHOICES, 26 * 8);
    for (i = 0; i < PLAYER_DIFFICULTY_COUNT; i++)
    {
        widths[i] = GetStringWidth(FONT_NORMAL, sDifficultyChoices[i], 0);
        total += widths[i];
    }
    gap = (right - left - total) / (s32)(PLAYER_DIFFICULTY_COUNT - 1);
    for (i = 0, x = left; i < PLAYER_DIFFICULTY_COUNT; i++)
    {
        if (i == PLAYER_DIFFICULTY_COUNT - 1)
            x = right - widths[i];
        DrawChoice(sDifficultyChoices[i], x, YPOS_DIFFICULTY_CHOICES, i == selection);
        x += widths[i] + gap;
    }
}

static void DrawNuzlockeChoices(bool32 on)
{
    ClearRowArea(104, YPOS_NUZLOCKE, 26 * 8 - 104);
    DrawChoice(sText_Off, 104, YPOS_NUZLOCKE, !on);
    DrawChoice(sText_On, GetStringRightAlignXOffset(FONT_NORMAL, sText_On, 198), YPOS_NUZLOCKE, on);
}

// Project Jade (G14): without Nuzlocke only ON is shown, since DexNav can't be turned off.
static void DrawDexNavChoices(bool32 on, bool32 nuzlocke)
{
    ClearRowArea(104, YPOS_DEXNAV, 26 * 8 - 104);
    if (nuzlocke)
        DrawChoice(sText_Off, 104, YPOS_DEXNAV, !on);
    DrawChoice(sText_On, GetStringRightAlignXOffset(FONT_NORMAL, sText_On, 198), YPOS_DEXNAV, on || !nuzlocke);
}

static void DrawRowLabels(void)
{
    FillWindowPixelBuffer(WIN_ROWS, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_ROWS, FONT_NORMAL, sText_Difficulty, 8, YPOS_DIFFICULTY + 1, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(WIN_ROWS, FONT_NORMAL, sText_Nuzlocke, 8, YPOS_NUZLOCKE + 1, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(WIN_ROWS, FONT_NORMAL, sText_DexNav, 8, YPOS_DEXNAV + 1, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(WIN_ROWS, FONT_NORMAL, sText_Start, 8, YPOS_START + 1, TEXT_SKIP_DRAW, NULL);
}

static void DrawHeader(void)
{
    FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, sNextRunMode ? sText_HeaderNextRun : sText_Header, 8, 1, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(WIN_HEADER, COPYWIN_FULL);
}

static void DrawHelp(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 value;

    if (tSelection == JADE_RUN_ROW_DIFFICULTY)
        value = tDifficulty;
    else if (tSelection == JADE_RUN_ROW_NUZLOCKE)
        value = tNuzlocke;
    else if (tSelection == JADE_RUN_ROW_DEXNAV)
        value = tNuzlocke ? tDexNav : JADE_DEXNAV_HELP_ALWAYS_ON;
    else
        value = sNextRunMode;
    const struct JadeRunSettingsHelp *help = JadeRunSettings_GetHelp(tSelection, value);

    FillWindowPixelBuffer(WIN_HELP, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_HELP, FONT_NORMAL, help->line1, 8, 1, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(WIN_HELP, FONT_NORMAL, help->line2, 8, 17, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(WIN_HELP, COPYWIN_GFX);
}

// The highlighted row is drawn normally; the rest of the rows window is darkened (see the GPU setup).
static void HighlightRow(u32 row)
{
    u32 top, bottom;

    switch (row)
    {
    case JADE_RUN_ROW_DIFFICULTY:
        top = YPOS_DIFFICULTY;
        bottom = YPOS_DIFFICULTY_CHOICES + 16;
        break;
    case JADE_RUN_ROW_NUZLOCKE:
        top = YPOS_NUZLOCKE;
        bottom = YPOS_NUZLOCKE + 16;
        break;
    case JADE_RUN_ROW_DEXNAV:
        top = YPOS_DEXNAV;
        bottom = YPOS_DEXNAV + 16;
        break;
    default:
        top = YPOS_START;
        bottom = YPOS_START + 16;
        break;
    }
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(16, DISPLAY_WIDTH - 16));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(ROWS_WINDOW_TOP_PX + top, ROWS_WINDOW_TOP_PX + bottom));
}

static void DrawFrame(u32 top, u32 height)
{
    // A window frame around tile rows top+1 .. top+height, columns 2..27, like the Options menu.
    FillBgTilemapBufferRect(1, FRAME_TILES + 0,  1, top,              1,  1,      FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILES + 1,  2, top,              26, 1,      FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILES + 2, 28, top,              1,  1,      FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILES + 3,  1, top + 1,          1,  height, FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILES + 5, 28, top + 1,          1,  height, FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILES + 6,  1, top + height + 1, 1,  1,      FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILES + 7,  2, top + height + 1, 26, 1,      FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILES + 8, 28, top + height + 1, 1,  1,      FRAME_PALETTE);
}

// Project Jade (G14): the rows frame shares its top edge with the header's bottom edge and its bottom edge
// with the help's top edge, so the five rows fit on the screen.
static void DrawFrames(void)
{
    DrawFrame(0, 2);  // header
    DrawFrame(3, 10); // rows
    DrawFrame(14, 4); // help
    CopyBgTilemapBufferToVram(1);
}

// Birch's speech: settings for a new game.
void CB2_JadeRunSettings(void)
{
    sNextRunMode = FALSE;
    sShowStory = FALSE;
    SetMainCallback2(CB2_SetUpScreen);
}

// A lost Nuzlocke run (CB2_WhiteOut, or Continue on a save of one): the text, then the next run's settings.
void CB2_JadeRunLost(void)
{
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
        SetGpuReg(REG_OFFSET_WIN0H, 0);
        SetGpuReg(REG_OFFSET_WIN0V, 0);
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG0 | WININ_WIN0_BG1);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_CLR);
        SetGpuReg(REG_OFFSET_BLDCNT, sShowStory ? 0 : BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_DARKEN);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        SetGpuReg(REG_OFFSET_BLDY, 4);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        gMain.state++;
        break;
    case 3:
        if (sShowStory)
        {
            static const u16 sBlack[] = {RGB_BLACK};

            LoadPalette(sBlack, BG_PLTT_ID(0), sizeof(sBlack));
            Menu_LoadStdPalAt(BG_PLTT_ID(STORY_PALETTE));
            gMain.state++;
            break;
        }
        // Frame 0: the save's frame type isn't set yet on a new game.
        LoadBgTiles(1, GetWindowFrameTilesPal(0)->tiles, 0x120, FRAME_TILES);
        LoadPalette(sBg_Pal, BG_PLTT_ID(0), sizeof(sBg_Pal));
        LoadPalette(GetWindowFrameTilesPal(0)->pal, BG_PLTT_ID(FRAME_PALETTE), PLTT_SIZE_4BPP);
        LoadPalette(sText_Pal, BG_PLTT_ID(TEXT_PALETTE), sizeof(sText_Pal));
        gMain.state++;
        break;
    case 4:
        if (sShowStory)
        {
            FillWindowPixelBuffer(WIN_STORY, PIXEL_FILL(0));
            PutWindowTilemap(WIN_STORY);
            CopyWindowToVram(WIN_STORY, COPYWIN_FULL);
            gMain.state++;
            break;
        }
        PutWindowTilemap(WIN_HEADER);
        PutWindowTilemap(WIN_ROWS);
        PutWindowTilemap(WIN_HELP);
        DrawHeader();
        DrawRowLabels();
        DrawFrames();
        gMain.state++;
        break;
    case 5:
    {
        u8 taskId;
        s16 *data;

        if (sShowStory)
        {
            CreateTask(Task_LostRunStory, 0);
            gMain.state++;
            break;
        }
        taskId = CreateTask(Task_RunSettingsFadeIn, 0);
        data = gTasks[taskId].data;
        tSelection = JADE_RUN_ROW_DIFFICULTY;
        // The next run starts from the lost run's settings (not yet reset).
        tDifficulty = sNextRunMode ? GetCurrentDifficultyLevel() : DIFFICULTY_NORMAL;
        if (tDifficulty >= PLAYER_DIFFICULTY_COUNT)
            tDifficulty = DIFFICULTY_NORMAL;
        tNuzlocke = sNextRunMode ? JadeRun_IsNuzlocke() : FALSE;
        tDexNav = sNextRunMode ? !FlagGet(FLAG_JADE_DEXNAV_OFF) : TRUE;
        DrawDifficultyChoices(tDifficulty);
        DrawNuzlockeChoices(tNuzlocke);
        DrawDexNavChoices(tDexNav, tNuzlocke);
        CopyWindowToVram(WIN_ROWS, COPYWIN_FULL);
        DrawHelp(taskId);
        HighlightRow(tSelection);
        gMain.state++;
        break;
    }
    case 6:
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
        StringExpandPlaceholders(gStringVar4, sText_LostRun);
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

static void Task_RunSettingsFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_RunSettingsInput;
}

static void MoveSelection(u8 taskId, s32 delta)
{
    s16 *data = gTasks[taskId].data;

    tSelection = (tSelection + JADE_RUN_ROW_COUNT + delta) % JADE_RUN_ROW_COUNT;
    HighlightRow(tSelection);
    DrawHelp(taskId);
}

static void Task_RunSettingsInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 step = JOY_NEW(DPAD_RIGHT) ? 1 : JOY_NEW(DPAD_LEFT) ? -1 : 0;

    if (JOY_NEW(A_BUTTON))
    {
        if (tSelection == JADE_RUN_ROW_START)
        {
            PlaySE(SE_SELECT);
            if (sNextRunMode)
                JadeRunSettings_SetPendingNextRun(tDifficulty, tNuzlocke, tDexNav);
            else
                JadeRunSettings_SetPending(tDifficulty, tNuzlocke, tDexNav);
            sNextRunMode = FALSE;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gTasks[taskId].func = Task_RunSettingsFadeOut;
        }
        else
        {
            MoveSelection(taskId, 1);
        }
    }
    else if (JOY_NEW(START_BUTTON))
    {
        tSelection = JADE_RUN_ROW_START;
        MoveSelection(taskId, 0);
    }
    else if (JOY_NEW(DPAD_UP))
    {
        MoveSelection(taskId, -1);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        MoveSelection(taskId, 1);
    }
    else if (step != 0 && tSelection == JADE_RUN_ROW_DIFFICULTY)
    {
        tDifficulty = (tDifficulty + PLAYER_DIFFICULTY_COUNT + step) % PLAYER_DIFFICULTY_COUNT;
        DrawDifficultyChoices(tDifficulty);
        CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
        DrawHelp(taskId);
    }
    else if (step != 0 && tSelection == JADE_RUN_ROW_NUZLOCKE)
    {
        tNuzlocke = !tNuzlocke;
        DrawNuzlockeChoices(tNuzlocke);
        DrawDexNavChoices(tDexNav, tNuzlocke);
        CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
        DrawHelp(taskId);
    }
    else if (step != 0 && tSelection == JADE_RUN_ROW_DEXNAV && tNuzlocke)
    {
        tDexNav = !tDexNav;
        DrawDexNavChoices(tDexNav, tNuzlocke);
        CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
        DrawHelp(taskId);
    }
}

static void Task_RunSettingsFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        FreeAllWindowBuffers();
        SetGpuReg(REG_OFFSET_WIN0H, 0);
        SetGpuReg(REG_OFFSET_WIN0V, 0);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDY, 0);
        SetMainCallback2(CB2_NewGame);
    }
}
