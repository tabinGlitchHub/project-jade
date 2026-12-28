#include "global.h"
#include "jade_quests.h"
#include "jade_settings_ui.h"
#include "option_menu.h"
#include "bg.h"
#include "gpu_regs.h"
#include "item.h"
#include "line_break.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "pokemon.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Project Jade (G19-a, flow 85): the quest log, opened from the PokéNav's QUESTS. It looks like the Options menu
// (src/option_menu.c, src/jade_settings_ui.c): three tabs (MAIN, SIDE, REQUESTS) switched with L and R, a card of
// quests, and the selected quest's current objective in the bar below. A shows a quest's page: its text, the stages
// reached and the reward. START tracks a quest: its objective becomes the current one (start menu, pop-ups).
//
// A tab lists the quests in the log (taken ones: never the unstarted, G19-g): active and paused first in story
// order, then failed, then done with the last finished on top. A dot marks a quest new or changed since it was
// last selected; a flag the tracked one.

enum
{
    WIN_TABS,
    WIN_ROWS,
    WIN_HELP,
};

#define TILE_TABS  0x001 // 30x3
#define TILE_ROWS  0x05B // 30x13
#define TILE_HELP  0x1E1 // 30x4

#define PAL_CHROME 1
#define PAL_ROWS   2

#define ROWS_VISIBLE  6
#define PANEL_LEFT    4
#define PANEL_RIGHT   235
#define PANEL_HEIGHT  (ROWS_VISIBLE * 16 + 2)
#define TABS_LEFT     21
#define TABS_WIDTH    198
#define TAB_GAP       2

#define LINE_HEIGHT   12
#define LINES_VISIBLE 7
#define MAX_LINES     48
#define LINE_CHARS    64
#define TEXT_WIDTH    (PANEL_RIGHT - PANEL_LEFT - 30)

enum LineKind
{
    LINE_TITLE,
    LINE_TEXT,
    LINE_HEAD,
    LINE_STAGE_DONE,
    LINE_STAGE_NOW,
    LINE_REWARD,
    LINE_BLANK,
};

struct DetailLine
{
    u8 kind:7;
    u8 more:1; // a wrapped line's second row on: no marker
    u8 text[LINE_CHARS];
};

struct QuestLog
{
    void (*returnTo)(void);
    u8 list[JADE_QUEST_CAPACITY];
    u8 count;
    u8 tab;
    u8 row;
    u8 scroll;
    bool8 details;
    u8 lineCount;
    u8 lineScroll;
    struct DetailLine lines[MAX_LINES];
};

static EWRAM_DATA struct QuestLog *sLog = NULL;

static const u8 *const sTabNames[JADE_QUEST_CATEGORY_COUNT] =
{
    [JADE_QUEST_MAIN]    = COMPOUND_STRING("MAIN"),
    [JADE_QUEST_SIDE]    = COMPOUND_STRING("SIDE"),
    [JADE_QUEST_REQUEST] = COMPOUND_STRING("REQUESTS"),
};

static const u8 *const sEmptyText[JADE_QUEST_CATEGORY_COUNT] =
{
    [JADE_QUEST_MAIN]    = COMPOUND_STRING("No main quest yet."),
    [JADE_QUEST_SIDE]    = COMPOUND_STRING("No side quests yet. People around HOENN may need a hand."),
    [JADE_QUEST_REQUEST] = COMPOUND_STRING("No requests yet. Some people ask for small favours."),
};

static const u8 sText_KeyL[]       = _("{L_BUTTON}");
static const u8 sText_KeyR[]       = _("{R_BUTTON}");
static const u8 sText_Done[]       = _("DONE");
static const u8 sText_Failed[]     = _("FAILED");
static const u8 sText_Paused[]     = _("PAUSED");
static const u8 sText_Slash[]      = _("/");
static const u8 sText_Steps[]      = _("PROGRESS");
static const u8 sText_Reward[]     = _("REWARD");
static const u8 sText_Times[]      = _(" x");
static const u8 sText_Completed[]  = _("Completed.");
static const u8 sText_FailedLine[] = _("This quest failed.");
static const u8 sText_PausedLine[] = _("On hold for now.");
static const u8 sText_HintList[]   = _("{A_BUTTON} DETAILS  {START_BUTTON} TRACK  {B_BUTTON} BACK");
static const u8 sText_HintDetail[] = _("{DPAD_UPDOWN} SCROLL  {START_BUTTON} TRACK  {B_BUTTON} BACK");
static const u8 sText_HintEmpty[]  = _("{L_BUTTON}{R_BUTTON} OTHER TABS  {B_BUTTON} BACK");
static const u8 sText_Tracked[]    = _("Tracked: this is your current objective.");

static const u8 sColors_Bar[]       = {COL_BAR, COL_WHITE, COL_BAR_SH};
static const u8 sColors_BarDim[]    = {COL_BAR, COL_CREAM, COL_BAR_SH};
static const u8 sColors_OpenTab[]   = {COL_CARD, COL_INK, COL_LABEL_SH};
static const u8 sColors_ClosedTab[] = {COL_BORDER, COL_CREAM, COL_BAR_LINE};
static const u8 sColors_Ink[]       = {TEXT_COLOR_TRANSPARENT, ROW_INK, ROW_INK_SH};
static const u8 sColors_Label[]     = {TEXT_COLOR_TRANSPARENT, ROW_LABEL, ROW_LABEL_SH};
static const u8 sColors_Grey[]      = {TEXT_COLOR_TRANSPARENT, ROW_GREY, ROW_GREY_SH};
static const u8 sColors_Value[]     = {TEXT_COLOR_TRANSPARENT, ROW_VALUE, ROW_VALUE_SH};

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

static void Task_FadeIn(u8 taskId);
static void Task_Input(u8 taskId);
static void Task_FadeOut(u8 taskId);

// --- the list ----------------------------------------------------------------------------------------------

static u32 SortGroup(u32 quest)
{
    switch (JadeQuests_GetStatus(quest))
    {
    case JQS_ACTIVE:
    case JQS_PAUSED:
        return 0;
    case JQS_FAILED:
        return 1;
    default:
        return 2;
    }
}

static void BuildList(void)
{
    u32 group, quest;
    s32 i;

    sLog->count = 0;
    for (group = 0; group < 3; group++)
    {
        for (i = 0; i < JADE_QUEST_COUNT; i++)
        {
            quest = (group == 2) ? JADE_QUEST_COUNT - 1 - i : i; // done: the last finished on top
            if (JadeQuests_GetInfo(quest)->category == sLog->tab && JadeQuests_IsInLog(quest) && SortGroup(quest) == group)
                sLog->list[sLog->count++] = quest;
        }
    }
    if (sLog->row >= sLog->count)
        sLog->row = sLog->count ? sLog->count - 1 : 0;
    if (sLog->scroll > sLog->row)
        sLog->scroll = sLog->row;
    if (sLog->row >= sLog->scroll + ROWS_VISIBLE)
        sLog->scroll = sLog->row - ROWS_VISIBLE + 1;
}

static bool32 TabHasUnseen(u32 tab)
{
    u32 quest;

    for (quest = 0; quest < JADE_QUEST_COUNT; quest++)
    {
        if (JadeQuests_GetInfo(quest)->category == tab && JadeQuests_IsInLog(quest) && JadeQuests_IsUnseen(quest))
            return TRUE;
    }
    return FALSE;
}

static u32 SelectedQuest(void)
{
    return sLog->count ? sLog->list[sLog->row] : JADE_QUEST_COUNT;
}

// --- drawing -----------------------------------------------------------------------------------------------

static void DrawDot(u32 windowId, u32 x, u32 y, u32 color)
{
    FillWindowPixelRect(windowId, PIXEL_FILL(color), x + 1, y, 2, 4);
    FillWindowPixelRect(windowId, PIXEL_FILL(color), x, y + 1, 4, 2);
}

static void DrawFlag(u32 windowId, u32 x, u32 y)
{
    FillWindowPixelRect(windowId, PIXEL_FILL(ROW_BORDER), x, y, 1, 10);
    FillWindowPixelRect(windowId, PIXEL_FILL(ROW_ORANGE), x + 1, y, 5, 2);
    FillWindowPixelRect(windowId, PIXEL_FILL(ROW_ORANGE), x + 1, y + 2, 4, 2);
    FillWindowPixelRect(windowId, PIXEL_FILL(ROW_ORANGE), x + 1, y + 4, 5, 1);
}

static void DrawTriangle(u32 windowId, u32 x, u32 y, u32 color)
{
    u32 i;

    for (i = 0; i < 4; i++)
        FillWindowPixelRect(windowId, PIXEL_FILL(color), x + i, y + i, 1, 7 - 2 * i);
}

static void DrawTabs(void)
{
    u32 i, x = TABS_LEFT;
    u32 closedWidth = 56, openWidth = TABS_WIDTH - 2 * closedWidth;

    FillWindowPixelBuffer(WIN_TABS, PIXEL_FILL(COL_BAR));
    AddTextPrinterParameterized3(WIN_TABS, FONT_NORMAL, 3, 4, sColors_Bar, TEXT_SKIP_DRAW, sText_KeyL);
    AddTextPrinterParameterized3(WIN_TABS, FONT_NORMAL, 237 - GetStringWidth(FONT_NORMAL, sText_KeyR, 0), 4, sColors_Bar, TEXT_SKIP_DRAW, sText_KeyR);
    for (i = 0; i < JADE_QUEST_CATEGORY_COUNT; i++)
    {
        u32 width = (i == sLog->tab) ? openWidth : closedWidth;
        u32 font = (i == sLog->tab) ? FONT_NORMAL : FONT_SMALL;
        u32 textX = x + (width - TAB_GAP - GetStringWidth(font, sTabNames[i], 0)) / 2;

        if (i == sLog->tab)
        {
            JadeSettingsUi_DrawBox(WIN_TABS, COL_CARD, COL_BORDER, x, 2, width - TAB_GAP, 26 - 2, 4);
            AddTextPrinterParameterized3(WIN_TABS, font, textX, 4, sColors_OpenTab, TEXT_SKIP_DRAW, sTabNames[i]);
        }
        else
        {
            JadeSettingsUi_DrawBox(WIN_TABS, COL_BORDER, COL_BAR_LINE, x, 3, width - TAB_GAP, 26 - 3, 4);
            AddTextPrinterParameterized3(WIN_TABS, font, textX, 6, sColors_ClosedTab, TEXT_SKIP_DRAW, sTabNames[i]);
        }
        if (TabHasUnseen(i))
            DrawDot(WIN_TABS, x + width - TAB_GAP - 9, 7, COL_ORANGE);
        x += width;
    }
    FillWindowPixelRect(WIN_TABS, PIXEL_FILL(COL_BAR_LINE), 0, 22, DISPLAY_WIDTH, 1);
    FillWindowPixelRect(WIN_TABS, PIXEL_FILL(0), 0, 23, DISPLAY_WIDTH, 1);
    CopyWindowToVram(WIN_TABS, COPYWIN_GFX);
}

static void GetStatusText(u32 quest, u8 *dst)
{
    const struct JadeQuestInfo *info = JadeQuests_GetInfo(quest);

    switch (JadeQuests_GetStatus(quest))
    {
    case JQS_DONE:
        StringCopy(dst, sText_Done);
        break;
    case JQS_FAILED:
        StringCopy(dst, sText_Failed);
        break;
    case JQS_PAUSED:
        StringCopy(dst, sText_Paused);
        break;
    default:
        *dst = EOS;
        if (info->numStages > 1)
        {
            dst = ConvertIntToDecimalStringN(dst, JadeQuests_GetStage(quest) + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
            dst = StringCopy(dst, sText_Slash);
            ConvertIntToDecimalStringN(dst, info->numStages, STR_CONV_MODE_LEFT_ALIGN, 2);
        }
        break;
    }
}

static bool32 IsFinished(u32 quest)
{
    enum JadeQuestStatus status = JadeQuests_GetStatus(quest);

    return status == JQS_DONE || status == JQS_FAILED;
}

static void DrawRow(u32 index, bool32 selected)
{
    u8 status[16];
    u32 quest = sLog->list[index];
    u32 y = 1 + (index - sLog->scroll) * 16;
    u32 left = PANEL_LEFT + 2, right = (sLog->count > ROWS_VISIBLE) ? PANEL_RIGHT - 9 : PANEL_RIGHT - 2;
    const u8 *title = JadeQuests_GetInfo(quest)->title;
    const u8 *colors = selected ? sColors_Ink : IsFinished(quest) ? sColors_Grey : sColors_Label;
    u32 statusWidth, font;

    FillWindowPixelRect(WIN_ROWS, PIXEL_FILL(ROW_CARD), left, y, right - left + 1, 16);
    if (selected)
        JadeSettingsUi_DrawBox(WIN_ROWS, ROW_CREAM, ROW_ORANGE, left, y, right - left + 1, 16, 3);
    if (JadeQuests_GetTracked() == quest)
        DrawFlag(WIN_ROWS, left + 4, y + 3);
    else if (JadeQuests_IsUnseen(quest))
        DrawDot(WIN_ROWS, left + 5, y + 6, ROW_ORANGE);

    GetStatusText(quest, status);
    statusWidth = GetStringWidth(FONT_SMALL, status, 0);
    font = JadeSettingsUi_PickFont(title, right - left - 22 - statusWidth);
    AddTextPrinterParameterized3(WIN_ROWS, font, left + 14, y, colors, TEXT_SKIP_DRAW, title);
    AddTextPrinterParameterized3(WIN_ROWS, FONT_SMALL, right - 6 - statusWidth, y + 1,
                                 IsFinished(quest) && !selected ? sColors_Grey : sColors_Value, TEXT_SKIP_DRAW, status);
}

static void DrawScrollBar(u32 first, u32 visible, u32 count)
{
    u32 height = PANEL_HEIGHT - 8;

    if (count <= visible)
        return;
    FillWindowPixelRect(WIN_ROWS, PIXEL_FILL(ROW_LABEL_SH), PANEL_RIGHT - 5, 4, 3, height);
    FillWindowPixelRect(WIN_ROWS, PIXEL_FILL(ROW_BORDER), PANEL_RIGHT - 5, 4 + height * first / count, 3, height * visible / count);
}

static void DrawPanelFrame(void)
{
    FillWindowPixelBuffer(WIN_ROWS, PIXEL_FILL(0));
    JadeSettingsUi_DrawBox(WIN_ROWS, ROW_CARD, ROW_BORDER, PANEL_LEFT, 0, PANEL_RIGHT - PANEL_LEFT + 1, PANEL_HEIGHT, 4);
    FillWindowPixelRect(WIN_ROWS, PIXEL_FILL(ROW_BAR_LINE), 0, PANEL_HEIGHT, DISPLAY_WIDTH, 1);
    FillWindowPixelRect(WIN_ROWS, PIXEL_FILL(ROW_BAR), 0, PANEL_HEIGHT + 1, DISPLAY_WIDTH, 13 * 8 - PANEL_HEIGHT - 1);
}

static void DrawList(void)
{
    u32 i;

    DrawPanelFrame();
    if (sLog->count == 0)
    {
        u8 *text = gStringVar4;

        StringCopy(text, sEmptyText[sLog->tab]);
        BreakStringAutomatic(text, TEXT_WIDTH, 4, FONT_NORMAL, HIDE_SCROLL_PROMPT);
        AddTextPrinterParameterized3(WIN_ROWS, FONT_NORMAL, PANEL_LEFT + 12, 10, sColors_Label, TEXT_SKIP_DRAW, text);
    }
    for (i = sLog->scroll; i < sLog->count && i < sLog->scroll + ROWS_VISIBLE; i++)
        DrawRow(i, i == sLog->row);
    DrawScrollBar(sLog->scroll, ROWS_VISIBLE, sLog->count);
    CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
}

static void DrawHelp(void)
{
    u32 quest = SelectedQuest();
    const u8 *line = NULL, *hint;

    FillWindowPixelBuffer(WIN_HELP, PIXEL_FILL(COL_BAR));
    if (sLog->details)
    {
        hint = sText_HintDetail;
        if (JadeQuests_GetTracked() == quest)
            line = sText_Tracked;
    }
    else if (quest == JADE_QUEST_COUNT)
    {
        hint = sText_HintEmpty;
    }
    else
    {
        hint = sText_HintList;
        switch (JadeQuests_GetStatus(quest))
        {
        case JQS_DONE:
            line = sText_Completed;
            break;
        case JQS_FAILED:
            line = sText_FailedLine;
            break;
        case JQS_PAUSED:
            line = sText_PausedLine;
            break;
        default:
            line = JadeQuests_GetObjective(quest);
            break;
        }
    }
    if (line != NULL)
    {
        u32 width = JADE_OPTION_HELP_WIDTH - 6;

        if (!sLog->details && JadeQuests_GetStatus(quest) == JQS_ACTIVE)
            DrawTriangle(WIN_HELP, 6, 5, COL_ORANGE);
        if (GetStringWidth(FONT_SMALL_NARROW, line, 0) > width)
        {
            // Too long for one row: it takes both, without the buttons' hint.
            StringCopy(gStringVar4, line);
            BreakStringAutomatic(gStringVar4, width, 2, FONT_SMALL, HIDE_SCROLL_PROMPT);
            AddTextPrinterParameterized3(WIN_HELP, FONT_SMALL, 14, 1, sColors_Bar, TEXT_SKIP_DRAW, gStringVar4);
            hint = NULL;
        }
        else
        {
            AddTextPrinterParameterized3(WIN_HELP, JadeSettingsUi_PickFont(line, width), 14, 0, sColors_Bar, TEXT_SKIP_DRAW, line);
        }
    }
    if (hint != NULL)
        AddTextPrinterParameterized3(WIN_HELP, FONT_SMALL, 14, 16, sColors_BarDim, TEXT_SKIP_DRAW, hint);
    CopyWindowToVram(WIN_HELP, COPYWIN_GFX);
}

// --- a quest's page ----------------------------------------------------------------------------------------

static void AddLine(u32 kind, const u8 *text)
{
    struct DetailLine *line;

    if (sLog->lineCount >= MAX_LINES)
        return;
    line = &sLog->lines[sLog->lineCount++];
    line->kind = kind;
    line->more = FALSE;
    if (text == NULL)
    {
        line->text[0] = EOS;
    }
    else
    {
        u32 i;

        for (i = 0; i < LINE_CHARS - 1 && text[i] != EOS; i++)
            line->text[i] = text[i];
        line->text[i] = EOS;
    }
}

// Wraps text to the page's width and adds a line per row.
static void AddWrapped(u32 kind, const u8 *text, u32 indent)
{
    u8 *buffer = gStringVar4, *start;
    u32 i;

    StringCopy(buffer, text); // quest texts are far shorter than gStringVar4
    BreakStringAutomatic(buffer, TEXT_WIDTH - indent, 0xFF, FONT_SMALL, HIDE_SCROLL_PROMPT);
    start = buffer;
    for (i = 0; ; i++)
    {
        u8 c = buffer[i];

        if (c == CHAR_NEWLINE || c == CHAR_PROMPT_SCROLL || c == CHAR_PROMPT_CLEAR || c == EOS)
        {
            buffer[i] = EOS;
            AddLine(kind, start);
            if (start != buffer && sLog->lineCount != 0)
                sLog->lines[sLog->lineCount - 1].more = TRUE;
            if (c == EOS)
                break;
            start = &buffer[i + 1];
        }
    }
}

static void BuildDetails(u32 quest)
{
    const struct JadeQuestInfo *info = JadeQuests_GetInfo(quest);
    u32 i, stage = JadeQuests_GetStage(quest);
    bool32 done = JadeQuests_GetStatus(quest) == JQS_DONE;
    u8 text[LINE_CHARS + 8];

    sLog->lineCount = 0;
    sLog->lineScroll = 0;
    AddLine(LINE_TITLE, info->title);
    if (info->description[0] != EOS)
        AddWrapped(LINE_TEXT, info->description, 0);

    AddLine(LINE_BLANK, NULL);
    AddLine(LINE_HEAD, sText_Steps);
    for (i = 0; i < info->numStages; i++)
    {
        if (done || i < stage || (i > stage && JadeQuests_IsStageDone(quest, i)))
            AddWrapped(LINE_STAGE_DONE, JadeQuests_GetStageObjective(quest, i), 12);
        else if (i == stage)
            AddWrapped(LINE_STAGE_NOW, JadeQuests_GetStageObjective(quest, i), 12);
    }

    if (info->numRewardItems || info->numRewardMons || info->rewardMoney || info->rewardNote)
    {
        AddLine(LINE_BLANK, NULL);
        AddLine(LINE_HEAD, sText_Reward);
        for (i = 0; i < info->numRewardItems; i++)
        {
            u8 *end = StringCopy(text, GetItemName(info->rewardItems[i].item));

            if (info->rewardItems[i].qty > 1)
            {
                end = StringCopy(end, sText_Times);
                ConvertIntToDecimalStringN(end, info->rewardItems[i].qty, STR_CONV_MODE_LEFT_ALIGN, 3);
            }
            AddLine(LINE_REWARD, text);
        }
        for (i = 0; i < info->numRewardMons; i++)
            AddLine(LINE_REWARD, GetSpeciesName(info->rewardMons[i]));
        if (info->rewardMoney)
        {
            ConvertIntToDecimalStringN(gStringVar1, info->rewardMoney, STR_CONV_MODE_LEFT_ALIGN, 7);
            StringExpandPlaceholders(text, gText_PokedollarVar1);
            AddLine(LINE_REWARD, text);
        }
        if (info->rewardNote)
            AddWrapped(LINE_REWARD, info->rewardNote, 12);
    }
}

static void DrawDetails(void)
{
    u32 i;

    DrawPanelFrame();
    for (i = 0; i < LINES_VISIBLE && sLog->lineScroll + i < sLog->lineCount; i++)
    {
        const struct DetailLine *line = &sLog->lines[sLog->lineScroll + i];
        u32 x = PANEL_LEFT + 10, y = 4 + i * LINE_HEIGHT + (line->kind == LINE_TITLE ? 0 : 3);

        switch (line->kind)
        {
        case LINE_TITLE:
            AddTextPrinterParameterized3(WIN_ROWS, JadeSettingsUi_PickFont(line->text, TEXT_WIDTH), x, y - 2, sColors_Ink, TEXT_SKIP_DRAW, line->text);
            break;
        case LINE_HEAD:
            AddTextPrinterParameterized3(WIN_ROWS, FONT_SMALL, x, y, sColors_Value, TEXT_SKIP_DRAW, line->text);
            break;
        case LINE_STAGE_DONE:
            if (!line->more)
                FillWindowPixelRect(WIN_ROWS, PIXEL_FILL(ROW_GREY), x + 2, y + 5, 4, 2);
            AddTextPrinterParameterized3(WIN_ROWS, FONT_SMALL, x + 12, y, sColors_Grey, TEXT_SKIP_DRAW, line->text);
            break;
        case LINE_STAGE_NOW:
            if (!line->more)
                DrawTriangle(WIN_ROWS, x + 2, y + 2, ROW_ORANGE);
            AddTextPrinterParameterized3(WIN_ROWS, FONT_SMALL, x + 12, y, sColors_Ink, TEXT_SKIP_DRAW, line->text);
            break;
        case LINE_REWARD:
            if (!line->more)
                DrawDot(WIN_ROWS, x + 2, y + 4, ROW_BORDER);
            AddTextPrinterParameterized3(WIN_ROWS, FONT_SMALL, x + 12, y, sColors_Label, TEXT_SKIP_DRAW, line->text);
            break;
        case LINE_TEXT:
            AddTextPrinterParameterized3(WIN_ROWS, FONT_SMALL, x, y, sColors_Label, TEXT_SKIP_DRAW, line->text);
            break;
        }
    }
    DrawScrollBar(sLog->lineScroll, LINES_VISIBLE, sLog->lineCount);
    CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
}

static void DrawAll(void)
{
    DrawTabs();
    if (sLog->details)
        DrawDetails();
    else
        DrawList();
    DrawHelp();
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

// Opens on the tab of the tracked quest, on that quest.
static void PickStart(void)
{
    u32 i, tracked = JadeQuests_GetTracked();

    sLog->tab = JADE_QUEST_MAIN;
    sLog->row = 0;
    sLog->scroll = 0;
    if (tracked < JADE_QUEST_COUNT)
        sLog->tab = JadeQuests_GetInfo(tracked)->category;
    BuildList();
    for (i = 0; i < sLog->count; i++)
    {
        if (sLog->list[i] == tracked)
        {
            sLog->row = i;
            break;
        }
    }
    BuildList();
}

void JadeQuestLog_Open(void (*returnTo)(void))
{
    sLog = AllocZeroed(sizeof(*sLog));
    if (sLog == NULL)
    {
        SetMainCallback2(returnTo);
        return;
    }
    sLog->returnTo = returnTo;
    gMain.state = 0;
    SetMainCallback2(CB2_JadeQuestLog);
}

void CB2_JadeQuestLog(void)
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
        JadeSettingsUi_LoadStripes(PAL_CHROME, 16);
        LoadPalette(&gJadeSettingsChrome_Pal[COL_BAR_LINE], BG_PLTT_ID(0), PLTT_SIZEOF(1)); // the backdrop
        LoadPalette(gJadeSettingsChrome_Pal, BG_PLTT_ID(PAL_CHROME), PLTT_SIZE_4BPP);
        LoadPalette(gJadeSettingsRows_Pal, BG_PLTT_ID(PAL_ROWS), PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 4:
        PickStart();
        PutWindowTilemap(WIN_TABS);
        PutWindowTilemap(WIN_ROWS);
        PutWindowTilemap(WIN_HELP);
        DrawAll();
        gMain.state++;
        break;
    case 5:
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

static void LeaveRow(void)
{
    if (sLog->count)
        JadeQuests_MarkSeen(sLog->list[sLog->row]);
}

static void ToggleTrack(void)
{
    u32 quest = SelectedQuest();

    if (quest == JADE_QUEST_COUNT || JadeQuests_GetStatus(quest) != JQS_ACTIVE)
    {
        PlaySE(SE_FAILURE);
        return;
    }
    if (JadeQuests_GetTracked() == quest)
        JadeQuests_SetTracked(JADE_QUEST_COUNT); // back to the newest main quest
    else
        JadeQuests_SetTracked(quest);
    PlaySE(SE_SELECT);
    DrawAll();
}

static void Task_Input(u8 taskId)
{
    if (sLog->details)
    {
        if (JOY_NEW(B_BUTTON | A_BUTTON))
        {
            PlaySE(SE_SELECT);
            sLog->details = FALSE;
            DrawAll();
        }
        else if (JOY_NEW(START_BUTTON))
        {
            ToggleTrack();
        }
        else if (JOY_REPEAT(DPAD_DOWN) && sLog->lineScroll + LINES_VISIBLE < sLog->lineCount)
        {
            sLog->lineScroll++;
            PlaySE(SE_SELECT);
            DrawDetails();
        }
        else if (JOY_REPEAT(DPAD_UP) && sLog->lineScroll > 0)
        {
            sLog->lineScroll--;
            PlaySE(SE_SELECT);
            DrawDetails();
        }
        return;
    }

    if (JOY_NEW(B_BUTTON))
    {
        LeaveRow();
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_FadeOut;
    }
    else if (JOY_NEW(A_BUTTON) && sLog->count)
    {
        PlaySE(SE_SELECT);
        LeaveRow();
        sLog->details = TRUE;
        BuildDetails(SelectedQuest());
        DrawAll();
    }
    else if (JOY_NEW(START_BUTTON))
    {
        ToggleTrack();
    }
    else if (JOY_NEW(L_BUTTON | R_BUTTON | DPAD_LEFT | DPAD_RIGHT))
    {
        bool32 forward = JOY_NEW(R_BUTTON | DPAD_RIGHT);

        LeaveRow();
        sLog->tab = (sLog->tab + (forward ? 1 : JADE_QUEST_CATEGORY_COUNT - 1)) % JADE_QUEST_CATEGORY_COUNT;
        sLog->row = 0;
        sLog->scroll = 0;
        BuildList();
        PlaySE(SE_SELECT);
        DrawAll();
    }
    else if (JOY_REPEAT(DPAD_DOWN | DPAD_UP) && sLog->count > 1)
    {
        LeaveRow();
        if (JOY_REPEAT(DPAD_DOWN))
            sLog->row = (sLog->row + 1) % sLog->count;
        else
            sLog->row = (sLog->row + sLog->count - 1) % sLog->count;
        BuildList();
        PlaySE(SE_SELECT);
        DrawAll();
    }
}

static void Task_FadeOut(u8 taskId)
{
    void (*returnTo)(void) = sLog->returnTo;

    if (gPaletteFade.active)
        return;
    DestroyTask(taskId);
    FreeAllWindowBuffers();
    ResetSpriteData();
    FreeAllSpritePalettes();
    // The PokéNav doesn't redraw every layer: it would show the stripes' map through.
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BG1HOFS, 0);
    DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
    FREE_AND_SET_NULL(sLog);
    SetMainCallback2(returnTo);
}
