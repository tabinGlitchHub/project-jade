#include "global.h"
#include "option_menu.h"
#include "bg.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "difficulty.h"
#include "jade_difficulty.h"
#include "jade_run_settings.h"
#include "gba/m4a_internal.h"
#include "constants/rgb.h"

#define tMenuSelection data[0]
#define tTextSpeed data[1]
#define tBattleScene data[2] // Project Jade: OPTIONS_ANIM_SPEED_X1..X8, or BATTLE_SCENE_CHOICE_OFF
#define tBattleStyle data[3]
#define tSound data[4]
#define tButtonMode data[5]
#define tWindowFrameType data[6]
#define tAutoRun data[7] // Project Jade (G21-i)
#define tSizes data[8] // Project Jade (goal 23): TRUE = Pokémon sizes on

enum
{
    MENUITEM_TEXTSPEED,
    MENUITEM_BATTLESCENE,
    MENUITEM_BATTLESTYLE,
    MENUITEM_SOUND,
    MENUITEM_BUTTONMODE,
    MENUITEM_FRAMETYPE,
    MENUITEM_AUTORUN, // Project Jade (G21-i)
    MENUITEM_SIZES, // Project Jade (goal 23)
    // Project Jade, goal 5: read-only rows showing this run's settings. A on one opens a dialogue box
    // that explains it (the Nuzlocke one lists the rules). The list scrolls, OPTION_ROWS_VISIBLE rows
    // at a time.
    MENUITEM_DIFFICULTY,
    MENUITEM_NUZLOCKE,
    MENUITEM_DEXNAV, // Project Jade (G14)
    MENUITEM_CANCEL,
    MENUITEM_COUNT
};

#define OPTION_ROWS_VISIBLE 7

enum
{
    WIN_HEADER,
    WIN_OPTIONS,
    WIN_MESSAGE, // Project Jade: the dialogue box for the read-only rows
};

// Project Jade: the dialogue box is the overworld one (message box frame and palette). Its tiles go
// after the options frame tiles (0x1A2..0x1AA); palette 15 is unused here.
#define MSG_BOX_FRAME_TILES 0x1B0
#define MSG_BOX_PALETTE     15

// Project Jade: rows scroll, so a row's y depends on the first visible row (sScroll).
#define YPOS_TEXTSPEED    RowY(MENUITEM_TEXTSPEED)
#define YPOS_BATTLESCENE  RowY(MENUITEM_BATTLESCENE)
#define YPOS_BATTLESTYLE  RowY(MENUITEM_BATTLESTYLE)
#define YPOS_SOUND        RowY(MENUITEM_SOUND)
#define YPOS_BUTTONMODE   RowY(MENUITEM_BUTTONMODE)
#define YPOS_FRAMETYPE    RowY(MENUITEM_FRAMETYPE)
#define YPOS_AUTORUN      RowY(MENUITEM_AUTORUN)
#define YPOS_SIZES        RowY(MENUITEM_SIZES)

static void Task_OptionMenuFadeIn(u8 taskId);
static void Task_OptionMenuProcessInput(u8 taskId);
static void Task_OptionMenuSave(u8 taskId);
static void Task_OptionMenuFadeOut(u8 taskId);
static void HighlightOptionMenuItem(u8 selection);
static u8 TextSpeed_ProcessInput(u8 selection);
static void TextSpeed_DrawChoices(u8 selection);
static u8 BattleScene_ProcessInput(u8 selection);
static void BattleScene_DrawChoices(u8 selection);
static u8 BattleStyle_ProcessInput(u8 selection);
static void BattleStyle_DrawChoices(u8 selection);
static u8 Sound_ProcessInput(u8 selection);
static void Sound_DrawChoices(u8 selection);
static u8 FrameType_ProcessInput(u8 selection);
static void FrameType_DrawChoices(u8 selection);
static u8 ButtonMode_ProcessInput(u8 selection);
static void ButtonMode_DrawChoices(u8 selection);
static u8 AutoRun_ProcessInput(u8 selection);
static void AutoRun_DrawChoices(u8 selection);
static void Sizes_DrawChoices(u8 selection);
static void DrawHeaderText(void);
static void DrawOptionMenuTexts(void);
static void DrawBgWindowFrames(void);
static void DrawAllOptionRows(u8 taskId);
static void ScrollToSelection(u8 taskId);
static void ShowRunSettingMessage(u8 taskId, enum JadeRunSettingsRow row);

EWRAM_DATA static bool8 sArrowPressed = FALSE;
EWRAM_DATA static u8 sScroll = 0; // Project Jade: first visible row

static s32 RowY(u32 row)
{
    return ((s32)row - sScroll) * 16;
}

static const u8 gText_Option[]             = _("OPTION");
static const u8 gText_TextSpeedSlow[]      = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}SLOW");
static const u8 gText_TextSpeedMid[]       = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}MID");
static const u8 gText_TextSpeedFast[]      = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}FAST");
static const u8 gText_TextSpeedInstant[]   = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}INSTANT");
static const u8 gText_AnimSpeedX1[]        = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}x1");
static const u8 gText_AnimSpeedX2[]        = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}x2");
static const u8 gText_AnimSpeedX4[]        = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}x4");
static const u8 gText_AnimSpeedX8[]        = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}x8");
static const u8 gText_BattleSceneOff[]     = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}OFF");
static const u8 gText_AutoRunOn[]          = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}ON");
static const u8 gText_AutoRunOff[]         = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}OFF");

// Project Jade, goal 1: the Battle Scene row is "x1 x2 x4 x8 OFF". x1..x8 play animations at that
// speed (optionsAnimSpeed); OFF skips them as in vanilla (optionsBattleSceneOff).
#define BATTLE_SCENE_CHOICE_OFF (OPTIONS_ANIM_SPEED_X8 + 1)

static const u8 *const sTextSpeedChoices[] =
{
    [OPTIONS_TEXT_SPEED_SLOW]    = gText_TextSpeedSlow,
    [OPTIONS_TEXT_SPEED_MID]     = gText_TextSpeedMid,
    [OPTIONS_TEXT_SPEED_FAST]    = gText_TextSpeedFast,
    [OPTIONS_TEXT_SPEED_INSTANT] = gText_TextSpeedInstant,
};

static const u8 *const sBattleSceneChoices[] =
{
    [OPTIONS_ANIM_SPEED_X1]   = gText_AnimSpeedX1,
    [OPTIONS_ANIM_SPEED_X2]   = gText_AnimSpeedX2,
    [OPTIONS_ANIM_SPEED_X4]   = gText_AnimSpeedX4,
    [OPTIONS_ANIM_SPEED_X8]   = gText_AnimSpeedX8,
    [BATTLE_SCENE_CHOICE_OFF] = gText_BattleSceneOff,
};
static const u8 gText_BattleStyleShift[]   = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}SHIFT");
static const u8 gText_BattleStyleSet[]     = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}SET");
static const u8 gText_SoundMono[]          = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}MONO");
static const u8 gText_SoundStereo[]        = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}STEREO");
static const u8 gText_FrameType[]          = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}TYPE");
static const u8 gText_FrameTypeNumber[]    = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}");
static const u8 gText_ButtonTypeNormal[]   = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}NORMAL");
static const u8 gText_ButtonTypeLR[]       = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}LR");
static const u8 gText_ButtonTypeLEqualsA[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}L=A");

static const u16 sOptionMenuText_Pal[] = INCGFX_U16("graphics/interface/option_menu_text.pal", ".gbapal");
// note: this is only used in the Japanese release
static const u8 sEqualSignGfx[] = INCGFX_U8("graphics/interface/option_menu_equals_sign.png", ".4bpp");

static const u8 *const sOptionMenuItemsNames[MENUITEM_DIFFICULTY] =
{
    [MENUITEM_TEXTSPEED]   = COMPOUND_STRING("TEXT SPEED"),
    [MENUITEM_BATTLESCENE] = COMPOUND_STRING("BATTLE SCENE"),
    [MENUITEM_BATTLESTYLE] = COMPOUND_STRING("BATTLE STYLE"),
    [MENUITEM_SOUND]       = COMPOUND_STRING("SOUND"),
    [MENUITEM_BUTTONMODE]  = COMPOUND_STRING("BUTTON MODE"),
    [MENUITEM_FRAMETYPE]   = COMPOUND_STRING("FRAME"),
    [MENUITEM_AUTORUN]     = COMPOUND_STRING("AUTO RUN"),
    [MENUITEM_SIZES]       = COMPOUND_STRING("POKéMON SIZES"),
};
static const u8 gText_OptionCancel[]   = _("CANCEL");
static const u8 gText_OptionDifficulty[] = _("DIFFICULTY");
static const u8 gText_OptionNuzlocke[] = _("NUZLOCKE");
static const u8 gText_OptionDexNav[]   = _("DEXNAV");
static const u8 gText_OptionOn[]       = _("ON");
static const u8 gText_OptionOff[]      = _("OFF");

// Project Jade: greyed-out (read-only) text. This palette maps the GREEN slot to dark grey and
// LIGHT_GREEN to light grey (unselected choices use them too); normal labels are orange.
static const u8 sGreyedTextColors[] = {TEXT_COLOR_WHITE, TEXT_COLOR_GREEN, TEXT_COLOR_LIGHT_GREEN};

static const struct WindowTemplate sOptionMenuWinTemplates[] =
{
    [WIN_HEADER] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 1,
        .width = 26,
        .height = 2,
        .paletteNum = 1,
        .baseBlock = 2
    },
    [WIN_OPTIONS] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 5,
        .width = 26,
        .height = 14,
        .paletteNum = 1,
        .baseBlock = 0x36
    },
    // Project Jade: a full-width dialogue box at the bottom, like an overworld message. It is on bg1
    // (the frames' layer, drawn above the rows); closing it redraws the options frame.
    [WIN_MESSAGE] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 27,
        .height = 4,
        .paletteNum = MSG_BOX_PALETTE,
        .baseBlock = MSG_BOX_FRAME_TILES + 14
    },
    DUMMY_WIN_TEMPLATE
};

static const struct BgTemplate sOptionMenuBgTemplates[] =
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

static const u16 sOptionMenuBg_Pal[] = {RGB(17, 18, 31)};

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
        InitBgsFromTemplates(0, sOptionMenuBgTemplates, ARRAY_COUNT(sOptionMenuBgTemplates));
        ChangeBgX(0, 0, BG_COORD_SET);
        ChangeBgY(0, 0, BG_COORD_SET);
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        ChangeBgX(2, 0, BG_COORD_SET);
        ChangeBgY(2, 0, BG_COORD_SET);
        ChangeBgX(3, 0, BG_COORD_SET);
        ChangeBgY(3, 0, BG_COORD_SET);
        InitWindows(sOptionMenuWinTemplates);
        DeactivateAllTextPrinters();
        SetGpuReg(REG_OFFSET_WIN0H, 0);
        SetGpuReg(REG_OFFSET_WIN0V, 0);
        // Project Jade: bg1 inside the highlight too, so the dialogue box isn't cut where it covers the
        // highlighted row (bg1 has nothing else there).
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG0 | WININ_WIN0_BG1);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_CLR);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_DARKEN);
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
        LoadBgTiles(1, GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->tiles, 0x120, 0x1A2);
        gMain.state++;
        break;
    case 4:
        LoadPalette(sOptionMenuBg_Pal, BG_PLTT_ID(0), sizeof(sOptionMenuBg_Pal));
        LoadPalette(GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->pal, BG_PLTT_ID(7), PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 5:
        LoadPalette(sOptionMenuText_Pal, BG_PLTT_ID(1), sizeof(sOptionMenuText_Pal));
        gMain.state++;
        break;
    case 6:
        PutWindowTilemap(WIN_HEADER);
        DrawHeaderText();
        gMain.state++;
        break;
    case 7:
        LoadMessageBoxGfx(WIN_MESSAGE, MSG_BOX_FRAME_TILES, BG_PLTT_ID(MSG_BOX_PALETTE)); // Project Jade
        gMain.state++;
        break;
    case 8:
        sScroll = 0;
        PutWindowTilemap(WIN_OPTIONS);
        gMain.state++;
        [[fallthrough]];
    case 9:
        DrawBgWindowFrames();
        gMain.state++;
        break;
    case 10:
    {
        u8 taskId = CreateTask(Task_OptionMenuFadeIn, 0);

        gTasks[taskId].tMenuSelection = 0;
        gTasks[taskId].tTextSpeed = gSaveBlock2Ptr->optionsTextSpeed;
        gTasks[taskId].tBattleScene = gSaveBlock2Ptr->optionsBattleSceneOff ? BATTLE_SCENE_CHOICE_OFF : gSaveBlock2Ptr->optionsAnimSpeed;
        // Project Jade, goal 5: Hard and Radical lock the battle style to Set.
        gTasks[taskId].tBattleStyle = JadeTier_ForcesSetStyle() ? OPTIONS_BATTLE_STYLE_SET : gSaveBlock2Ptr->optionsBattleStyle;
        gTasks[taskId].tSound = gSaveBlock2Ptr->optionsSound;
        gTasks[taskId].tButtonMode = gSaveBlock2Ptr->optionsButtonMode;
        gTasks[taskId].tWindowFrameType = gSaveBlock2Ptr->optionsWindowFrameType;
        gTasks[taskId].tAutoRun = gSaveBlock2Ptr->optionsAutoRun;
        gTasks[taskId].tSizes = !gSaveBlock2Ptr->optionsSizesOff;

        DrawAllOptionRows(taskId);
        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);

        CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
        gMain.state++;
        break;
    }
    case 11:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB);
        SetMainCallback2(MainCB2);
        return;
    }
}

static void Task_OptionMenuFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_OptionMenuProcessInput;
}

static void Task_OptionMenuProcessInput(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        if (gTasks[taskId].tMenuSelection == MENUITEM_CANCEL)
            gTasks[taskId].func = Task_OptionMenuSave;
        else if (gTasks[taskId].tMenuSelection == MENUITEM_DIFFICULTY)
            ShowRunSettingMessage(taskId, JADE_RUN_ROW_DIFFICULTY);
        else if (gTasks[taskId].tMenuSelection == MENUITEM_NUZLOCKE)
            ShowRunSettingMessage(taskId, JADE_RUN_ROW_NUZLOCKE);
        else if (gTasks[taskId].tMenuSelection == MENUITEM_DEXNAV)
            ShowRunSettingMessage(taskId, JADE_RUN_ROW_DEXNAV);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].func = Task_OptionMenuSave;
    }
    else if (JOY_NEW(DPAD_UP))
    {
        if (gTasks[taskId].tMenuSelection > 0)
            gTasks[taskId].tMenuSelection--;
        else
            gTasks[taskId].tMenuSelection = MENUITEM_CANCEL;
        ScrollToSelection(taskId);
        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        if (gTasks[taskId].tMenuSelection < MENUITEM_CANCEL)
            gTasks[taskId].tMenuSelection++;
        else
            gTasks[taskId].tMenuSelection = 0;
        ScrollToSelection(taskId);
        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
    }
    else
    {
        u8 previousOption;

        switch (gTasks[taskId].tMenuSelection)
        {
        case MENUITEM_TEXTSPEED:
            previousOption = gTasks[taskId].tTextSpeed;
            gTasks[taskId].tTextSpeed = TextSpeed_ProcessInput(gTasks[taskId].tTextSpeed);

            if (previousOption != gTasks[taskId].tTextSpeed)
                TextSpeed_DrawChoices(gTasks[taskId].tTextSpeed);
            break;
        case MENUITEM_BATTLESCENE:
            previousOption = gTasks[taskId].tBattleScene;
            gTasks[taskId].tBattleScene = BattleScene_ProcessInput(gTasks[taskId].tBattleScene);

            if (previousOption != gTasks[taskId].tBattleScene)
                BattleScene_DrawChoices(gTasks[taskId].tBattleScene);
            break;
        case MENUITEM_BATTLESTYLE:
            previousOption = gTasks[taskId].tBattleStyle;
            gTasks[taskId].tBattleStyle = BattleStyle_ProcessInput(gTasks[taskId].tBattleStyle);

            if (previousOption != gTasks[taskId].tBattleStyle)
                BattleStyle_DrawChoices(gTasks[taskId].tBattleStyle);
            break;
        case MENUITEM_SOUND:
            previousOption = gTasks[taskId].tSound;
            gTasks[taskId].tSound = Sound_ProcessInput(gTasks[taskId].tSound);

            if (previousOption != gTasks[taskId].tSound)
                Sound_DrawChoices(gTasks[taskId].tSound);
            break;
        case MENUITEM_BUTTONMODE:
            previousOption = gTasks[taskId].tButtonMode;
            gTasks[taskId].tButtonMode = ButtonMode_ProcessInput(gTasks[taskId].tButtonMode);

            if (previousOption != gTasks[taskId].tButtonMode)
                ButtonMode_DrawChoices(gTasks[taskId].tButtonMode);
            break;
        case MENUITEM_FRAMETYPE:
            previousOption = gTasks[taskId].tWindowFrameType;
            gTasks[taskId].tWindowFrameType = FrameType_ProcessInput(gTasks[taskId].tWindowFrameType);

            if (previousOption != gTasks[taskId].tWindowFrameType)
                FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);
            break;
        case MENUITEM_AUTORUN:
            previousOption = gTasks[taskId].tAutoRun;
            gTasks[taskId].tAutoRun = AutoRun_ProcessInput(gTasks[taskId].tAutoRun);

            if (previousOption != gTasks[taskId].tAutoRun)
                AutoRun_DrawChoices(gTasks[taskId].tAutoRun);
            break;
        case MENUITEM_SIZES:
            previousOption = gTasks[taskId].tSizes;
            gTasks[taskId].tSizes = AutoRun_ProcessInput(gTasks[taskId].tSizes); // ON or OFF, like AUTO RUN

            if (previousOption != gTasks[taskId].tSizes)
                Sizes_DrawChoices(gTasks[taskId].tSizes);
            break;
        default:
            return;
        }

        if (sArrowPressed)
        {
            sArrowPressed = FALSE;
            CopyWindowToVram(WIN_OPTIONS, COPYWIN_GFX);
        }
    }
}

static void Task_OptionMenuSave(u8 taskId)
{
    gSaveBlock2Ptr->optionsTextSpeed = gTasks[taskId].tTextSpeed;
    if (gTasks[taskId].tBattleScene == BATTLE_SCENE_CHOICE_OFF)
    {
        gSaveBlock2Ptr->optionsBattleSceneOff = TRUE; // the last speed is kept for when it's turned back on
    }
    else
    {
        gSaveBlock2Ptr->optionsBattleSceneOff = FALSE;
        gSaveBlock2Ptr->optionsAnimSpeed = gTasks[taskId].tBattleScene;
    }
    gSaveBlock2Ptr->optionsBattleStyle = gTasks[taskId].tBattleStyle;
    gSaveBlock2Ptr->optionsSound = gTasks[taskId].tSound;
    gSaveBlock2Ptr->optionsButtonMode = gTasks[taskId].tButtonMode;
    gSaveBlock2Ptr->optionsWindowFrameType = gTasks[taskId].tWindowFrameType;
    gSaveBlock2Ptr->optionsAutoRun = gTasks[taskId].tAutoRun;
    gSaveBlock2Ptr->optionsSizesOff = !gTasks[taskId].tSizes;

    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_OptionMenuFadeOut;
}

static void Task_OptionMenuFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        FreeAllWindowBuffers();
        SetMainCallback2(gMain.savedCallback);
    }
}

static void HighlightOptionMenuItem(u8 index)
{
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(16, DISPLAY_WIDTH - 16));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(RowY(index) + 40, RowY(index) + 56));
}

static bool32 IsRowYVisible(s32 y)
{
    return y >= 0 && y < OPTION_ROWS_VISIBLE * 16;
}

static void DrawOptionMenuChoice(const u8 *text, u8 x, s32 y, u8 style)
{
    u8 dst[16];
    u16 i;

    if (!IsRowYVisible(y)) // Project Jade: scrolled out of view
        return;

    for (i = 0; *text != EOS && i < ARRAY_COUNT(dst) - 1; i++)
        dst[i] = *(text++);

    if (style != 0)
    {
        dst[2] = TEXT_COLOR_RED;
        dst[5] = TEXT_COLOR_LIGHT_RED;
    }

    dst[i] = EOS;
    AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, dst, x, y + 1, TEXT_SKIP_DRAW, NULL);
}

// Project Jade: Left/Right cycle through count choices.
static u8 CycleChoice(u8 selection, u8 count)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        selection = (selection + 1 < count) ? selection + 1 : 0;
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        selection = (selection != 0) ? selection - 1 : count - 1;
        sArrowPressed = TRUE;
    }
    return selection;
}

// Project Jade: draws count choices from left to right (right = right edge of the last one) with
// equal gaps, the selected one in red.
static void DrawChoicesSpread(const u8 *const *choices, u8 count, u8 selection, s32 y, s32 left, s32 right)
{
    s32 widths[8];
    s32 total = 0, gap, x;
    u8 i;

    for (i = 0; i < count; i++)
    {
        widths[i] = GetStringWidth(FONT_NORMAL, choices[i], 0);
        total += widths[i];
    }
    gap = (count > 1) ? (right - left - total) / (count - 1) : 0;

    for (i = 0, x = left; i < count; i++)
    {
        // The last choice is right-aligned so rounding never moves the row's right edge.
        if (i == count - 1)
            x = right - widths[i];
        DrawOptionMenuChoice(choices[i], x, y, i == selection);
        x += widths[i] + gap;
    }
}

// "INSTANT" doesn't fit in the usual space from x=104, so this row starts right after its label.
#define TEXT_SPEED_CHOICES_LEFT 72

static u8 TextSpeed_ProcessInput(u8 selection)
{
    return CycleChoice(selection, ARRAY_COUNT(sTextSpeedChoices));
}

static void TextSpeed_DrawChoices(u8 selection)
{
    DrawChoicesSpread(sTextSpeedChoices, ARRAY_COUNT(sTextSpeedChoices), selection, YPOS_TEXTSPEED, TEXT_SPEED_CHOICES_LEFT, 198);
}

static u8 BattleScene_ProcessInput(u8 selection)
{
    return CycleChoice(selection, ARRAY_COUNT(sBattleSceneChoices));
}

static void BattleScene_DrawChoices(u8 selection)
{
    DrawChoicesSpread(sBattleSceneChoices, ARRAY_COUNT(sBattleSceneChoices), selection, YPOS_BATTLESCENE, 104, 198);
}

static u8 BattleStyle_ProcessInput(u8 selection)
{
    if (JadeTier_ForcesSetStyle())
        return selection;
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        selection ^= 1;
        sArrowPressed = TRUE;
    }

    return selection;
}

static void BattleStyle_DrawChoices(u8 selection)
{
    u8 styles[2];

    styles[0] = 0;
    styles[1] = 0;
    styles[selection] = 1;

    DrawOptionMenuChoice(gText_BattleStyleShift, 104, YPOS_BATTLESTYLE, styles[0]);
    DrawOptionMenuChoice(gText_BattleStyleSet, GetStringRightAlignXOffset(FONT_NORMAL, gText_BattleStyleSet, 198), YPOS_BATTLESTYLE, styles[1]);
}

static u8 Sound_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        selection ^= 1;
        SetPokemonCryStereo(selection);
        sArrowPressed = TRUE;
    }

    return selection;
}

static void Sound_DrawChoices(u8 selection)
{
    u8 styles[2];

    styles[0] = 0;
    styles[1] = 0;
    styles[selection] = 1;

    DrawOptionMenuChoice(gText_SoundMono, 104, YPOS_SOUND, styles[0]);
    DrawOptionMenuChoice(gText_SoundStereo, GetStringRightAlignXOffset(FONT_NORMAL, gText_SoundStereo, 198), YPOS_SOUND, styles[1]);
}

static u8 FrameType_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < WINDOW_FRAMES_COUNT - 1)
            selection++;
        else
            selection = 0;

        LoadBgTiles(1, GetWindowFrameTilesPal(selection)->tiles, 0x120, 0x1A2);
        LoadPalette(GetWindowFrameTilesPal(selection)->pal, BG_PLTT_ID(7), PLTT_SIZE_4BPP);
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != 0)
            selection--;
        else
            selection = WINDOW_FRAMES_COUNT - 1;

        LoadBgTiles(1, GetWindowFrameTilesPal(selection)->tiles, 0x120, 0x1A2);
        LoadPalette(GetWindowFrameTilesPal(selection)->pal, BG_PLTT_ID(7), PLTT_SIZE_4BPP);
        sArrowPressed = TRUE;
    }
    return selection;
}

static void FrameType_DrawChoices(u8 selection)
{
    u8 text[16] = {EOS};
    u8 n = selection + 1;
    u16 i;

    for (i = 0; gText_FrameTypeNumber[i] != EOS && i <= 5; i++)
        text[i] = gText_FrameTypeNumber[i];

    // Convert a number to decimal string
    if (n / 10 != 0)
    {
        text[i] = n / 10 + CHAR_0;
        i++;
        text[i] = n % 10 + CHAR_0;
        i++;
    }
    else
    {
        text[i] = n % 10 + CHAR_0;
        i++;
        text[i] = CHAR_SPACER;
        i++;
    }

    text[i] = EOS;

    DrawOptionMenuChoice(gText_FrameType, 104, YPOS_FRAMETYPE, 0);
    DrawOptionMenuChoice(text, 128, YPOS_FRAMETYPE, 1);
}

static u8 ButtonMode_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection <= 1)
            selection++;
        else
            selection = 0;

        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != 0)
            selection--;
        else
            selection = 2;

        sArrowPressed = TRUE;
    }
    return selection;
}

static void ButtonMode_DrawChoices(u8 selection)
{
    s32 widthNormal, widthLR, widthLA, xLR;
    u8 styles[3];

    styles[0] = 0;
    styles[1] = 0;
    styles[2] = 0;
    styles[selection] = 1;

    DrawOptionMenuChoice(gText_ButtonTypeNormal, 104, YPOS_BUTTONMODE, styles[0]);

    widthNormal = GetStringWidth(FONT_NORMAL, gText_ButtonTypeNormal, 0);
    widthLR = GetStringWidth(FONT_NORMAL, gText_ButtonTypeLR, 0);
    widthLA = GetStringWidth(FONT_NORMAL, gText_ButtonTypeLEqualsA, 0);

    widthLR -= 94;
    xLR = (widthNormal - widthLR - widthLA) / 2 + 104;
    DrawOptionMenuChoice(gText_ButtonTypeLR, xLR, YPOS_BUTTONMODE, styles[1]);

    DrawOptionMenuChoice(gText_ButtonTypeLEqualsA, GetStringRightAlignXOffset(FONT_NORMAL, gText_ButtonTypeLEqualsA, 198), YPOS_BUTTONMODE, styles[2]);
}

// Project Jade (G21-i): ON or OFF.
static u8 AutoRun_ProcessInput(u8 selection)
{
    return CycleChoice(selection, 2);
}

static void AutoRun_DrawChoices(u8 selection)
{
    DrawOptionMenuChoice(gText_AutoRunOn, 104, YPOS_AUTORUN, selection == TRUE);
    DrawOptionMenuChoice(gText_AutoRunOff, GetStringRightAlignXOffset(FONT_NORMAL, gText_AutoRunOff, 198), YPOS_AUTORUN, selection == FALSE);
}

// Project Jade (goal 23): ON draws each Pokémon at its size (S, M, L, XL), OFF draws them all M.
static void Sizes_DrawChoices(u8 selection)
{
    DrawOptionMenuChoice(gText_AutoRunOn, 104, YPOS_SIZES, selection == TRUE);
    DrawOptionMenuChoice(gText_AutoRunOff, GetStringRightAlignXOffset(FONT_NORMAL, gText_AutoRunOff, 198), YPOS_SIZES, selection == FALSE);
}

static void DrawHeaderText(void)
{
    FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, gText_Option, 8, 1, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(WIN_HEADER, COPYWIN_FULL);
}

static void DrawGreyedText(const u8 *text, u8 x, s32 y)
{
    if (IsRowYVisible(y))
        AddTextPrinterParameterized3(WIN_OPTIONS, FONT_NORMAL, x, y + 1, sGreyedTextColors, TEXT_SKIP_DRAW, text);
}

// Labels of the visible rows. The run rows are greyed out: they can't be changed.
static void DrawOptionMenuTexts(void)
{
    u32 row;

    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    for (row = sScroll; row < sScroll + OPTION_ROWS_VISIBLE && row < MENUITEM_COUNT; row++)
    {
        if (row < MENUITEM_DIFFICULTY)
            AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, sOptionMenuItemsNames[row], 8, RowY(row) + 1, TEXT_SKIP_DRAW, NULL);
        else if (row == MENUITEM_DIFFICULTY)
            DrawGreyedText(gText_OptionDifficulty, 8, RowY(row));
        else if (row == MENUITEM_NUZLOCKE)
            DrawGreyedText(gText_OptionNuzlocke, 8, RowY(row));
        else if (row == MENUITEM_DEXNAV)
            DrawGreyedText(gText_OptionDexNav, 8, RowY(row));
        else
            AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, gText_OptionCancel, 8, RowY(row) + 1, TEXT_SKIP_DRAW, NULL);
    }
}

// Project Jade, goal 5: the run's difficulty and Nuzlocke setting, right-aligned like a choice.
static void DrawRunSettingValues(void)
{
    const u8 *difficulty = JadeRun_GetDifficultyName(GetCurrentDifficultyLevel());
    const u8 *nuzlocke = JadeRun_IsNuzlocke() ? gText_OptionOn : gText_OptionOff;
    const u8 *dexNav = FlagGet(FLAG_JADE_DEXNAV_OFF) ? gText_OptionOff : gText_OptionOn;

    DrawGreyedText(difficulty, GetStringRightAlignXOffset(FONT_NORMAL, difficulty, 198), RowY(MENUITEM_DIFFICULTY));
    DrawGreyedText(nuzlocke, GetStringRightAlignXOffset(FONT_NORMAL, nuzlocke, 198), RowY(MENUITEM_NUZLOCKE));
    DrawGreyedText(dexNav, GetStringRightAlignXOffset(FONT_NORMAL, dexNav, 198), RowY(MENUITEM_DEXNAV));
}

static void DrawAllOptionRows(u8 taskId)
{
    DrawOptionMenuTexts();
    TextSpeed_DrawChoices(gTasks[taskId].tTextSpeed);
    BattleScene_DrawChoices(gTasks[taskId].tBattleScene);
    BattleStyle_DrawChoices(gTasks[taskId].tBattleStyle);
    Sound_DrawChoices(gTasks[taskId].tSound);
    ButtonMode_DrawChoices(gTasks[taskId].tButtonMode);
    FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);
    AutoRun_DrawChoices(gTasks[taskId].tAutoRun);
    Sizes_DrawChoices(gTasks[taskId].tSizes);
    DrawRunSettingValues();
}

// Scrolls just enough to show the selected row, and redraws if the view moved.
static void ScrollToSelection(u8 taskId)
{
    u32 selection = gTasks[taskId].tMenuSelection;
    u32 scroll = sScroll;

    if (selection < scroll)
        scroll = selection;
    else if (selection >= scroll + OPTION_ROWS_VISIBLE)
        scroll = selection - OPTION_ROWS_VISIBLE + 1;
    if (scroll != sScroll)
    {
        sScroll = scroll;
        DrawAllOptionRows(taskId);
        CopyWindowToVram(WIN_OPTIONS, COPYWIN_GFX);
    }
}

// Project Jade, goal 5: A on DIFFICULTY or NUZLOCKE. The text pages like an overworld message (A or B
// for the next page); A or B after the last page closes the box.
static void Task_OptionMenuCloseRunSettingMessage(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        ClearDialogWindowAndFrame(WIN_MESSAGE, TRUE);
        DrawBgWindowFrames(); // the box's clear also erased the bottom of the options frame
        gTasks[taskId].func = Task_OptionMenuProcessInput;
    }
}

// Called in the frame the text finishes. With INSTANT text that can be the frame of the press that
// turned to the last page, so the close press is only read from the next frame on.
static void Task_OptionMenuRunSettingMessagePrinted(u8 taskId)
{
    gTasks[taskId].func = Task_OptionMenuCloseRunSettingMessage;
}

static void ShowRunSettingMessage(u8 taskId, enum JadeRunSettingsRow row)
{
    JadeRun_BuildSettingMessage(gStringVar4, row);
    DisplayMessageAndContinueTask(taskId, WIN_MESSAGE, MSG_BOX_FRAME_TILES, MSG_BOX_PALETTE, FONT_NORMAL,
                                  GetPlayerTextSpeedDelay(), gStringVar4, Task_OptionMenuRunSettingMessagePrinted);
}

#define TILE_TOP_CORNER_L 0x1A2
#define TILE_TOP_EDGE     0x1A3
#define TILE_TOP_CORNER_R 0x1A4
#define TILE_LEFT_EDGE    0x1A5
#define TILE_RIGHT_EDGE   0x1A7
#define TILE_BOT_CORNER_L 0x1A8
#define TILE_BOT_EDGE     0x1A9
#define TILE_BOT_CORNER_R 0x1AA

static void DrawBgWindowFrames(void)
{
    //                     bg, tile,              x, y, width, height, palNum
    // Draw title window frame
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_L,  1,  0,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_EDGE,      2,  0, 27,  1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_R, 28,  0,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_LEFT_EDGE,     1,  1,  1,  2,  7);
    FillBgTilemapBufferRect(1, TILE_RIGHT_EDGE,   28,  1,  1,  2,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_L,  1,  3,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_EDGE,      2,  3, 27,  1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_R, 28,  3,  1,  1,  7);

    // Draw options list window frame
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_L,  1,  4,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_EDGE,      2,  4, 26,  1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_R, 28,  4,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_LEFT_EDGE,     1,  5,  1, 18,  7);
    FillBgTilemapBufferRect(1, TILE_RIGHT_EDGE,   28,  5,  1, 18,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_L,  1, 19,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_EDGE,      2, 19, 26,  1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_R, 28, 19,  1,  1,  7);

    CopyBgTilemapBufferToVram(1);
}
