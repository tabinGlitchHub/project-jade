#include "global.h"
#include "bg.h"
#include "decompress.h"
#include "dma3.h"
#include "international_string_util.h"
#include "item.h"
#include "jade_quests.h"
#include "line_break.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "pokemon.h"
#include "pokenav.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/songs.h"

// Project Jade (G19-a, flow 85): the quest log, a PokéNav page like MATCH CALL in jade (user, 2026-12-28: "B: jade
// panels"). The QUESTS header slides in, the left plate names the tab (MAIN, SIDE, REQUESTS; L/R or left/right switch
// them), the box below it shows the selected quest's progress and current objective, and the list on the right is the
// PokéNav's own list (cursor, scrolling, sounds). A opens a quest's page over the list: its text, the stages reached
// and the reward, scrolled with up/down. START tracks a quest: its objective becomes the current one (start menu,
// pop-ups). B goes back to the main menu with the cursor on QUESTS.
//
// A tab lists the quests in the log (taken ones: never the unstarted, G19-g): active and paused first in story
// order, then failed, then done with the last finished on top. A dot marks a quest new or changed since it was
// last selected; a flag the tracked one. The graphics come from jade/tools/quests_pokenav_gfx.py.

#define ROWS_VISIBLE   8
#define ROW_WIDTH      (16 * 8)
#define TITLE_X        16 // in the list's window; the text printer starts at 8
#define TITLE_ROOM     (ROW_WIDTH - TITLE_X - 3)
#define TITLE_CHARS    40

#define LINE_HEIGHT    12
#define LINES_VISIBLE  10
#define MAX_LINES      48
#define LINE_CHARS     64
#define PAGE_LEFT      6
#define TEXT_WIDTH     (ROW_WIDTH - PAGE_LEFT - 12)
#define STAGE_INDENT   10

#define INFO_WIDTH     (11 * 8)
#define INFO_LINES     4

// graphics/pokenav/quests/list.pal: the list and the page
#define LC_PANEL  1
#define LC_INK    2
#define LC_SHADOW 3
#define LC_FLAG   6
#define LC_POLE   7
#define LC_MARK   8
// graphics/pokenav/quests/ui.pal: the frame, the plate and the box
#define UC_PLATE  1
#define UC_INK    2
#define UC_SHADOW 3
#define UC_ARROW  5
#define UC_FLAG   12

enum
{
    QUESTS_FUNC_NONE,
    QUESTS_FUNC_DOWN,
    QUESTS_FUNC_UP,
    QUESTS_FUNC_TAB,
    QUESTS_FUNC_OPEN_PAGE,
    QUESTS_FUNC_CLOSE_PAGE,
    QUESTS_FUNC_SCROLL_PAGE,
    QUESTS_FUNC_TRACK,
    QUESTS_FUNC_EXIT,
};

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

struct Pokenav_Quests
{
    u32 (*callback)(struct Pokenav_Quests *);
    u8 list[JADE_QUEST_CAPACITY];
    u8 count;
    u8 tab;
    u8 startIndex;
    bool8 page;
    u8 lineCount;
    u8 lineScroll;
    struct DetailLine lines[MAX_LINES];
};

struct Pokenav_QuestsGfx
{
    bool32 (*isTaskActiveCB)(void);
    u32 loopTaskId;
    u16 plateWindowId;
    u16 infoWindowId;
    u16 pageWindowId;
    u16 listWindowId;
    u16 leftIndex;
    u8 rowOf[JADE_QUEST_CAPACITY]; // the list window's row each quest was last printed on
    u8 bgTilemapBuffer1[BG_SCREEN_SIZE];
    u8 bgTilemapBuffer2[BG_SCREEN_SIZE];
};

static u32 HandleListInput(struct Pokenav_Quests *);
static u32 HandlePageInput(struct Pokenav_Quests *);
static u32 GetExitQuestsMenuId(struct Pokenav_Quests *);
static bool32 GetCurrentLoopedTaskActive(void);
static u32 LoopedTask_OpenQuests(s32);
static u32 QuestsCursorDown(s32);
static u32 QuestsCursorUp(s32);
static u32 QuestsChangeTab(s32);
static u32 QuestsOpenPage(s32);
static u32 QuestsClosePage(s32);
static u32 QuestsScrollPage(s32);
static u32 QuestsTrack(s32);
static u32 ExitQuests(s32);

static const u16 sQuestsUI_Pal[] = INCGFX_U16("graphics/pokenav/quests/ui.pal", ".gbapal");
static const u32 sQuestsUI_Gfx[] = INCGFX_U32("graphics/pokenav/match_call/ui.png", ".4bpp.smol", "-num_tiles 13 -Wnum_tiles");
static const u32 sQuestsUI_Tilemap[] = INCGFX_U32("graphics/pokenav/match_call/ui.bin", ".smolTM");
static const u16 sQuestsList_Pal[] = INCGFX_U16("graphics/pokenav/quests/list.pal", ".gbapal");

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

static const u8 sText_Now[]        = _("NOW");
static const u8 sText_Done[]       = _("DONE");
static const u8 sText_Failed[]     = _("FAILED");
static const u8 sText_Paused[]     = _("ON HOLD");
static const u8 sText_Slash[]      = _("/");
static const u8 sText_Steps[]      = _("PROGRESS");
static const u8 sText_Reward[]     = _("REWARD");
static const u8 sText_Times[]      = _(" x");
static const u8 sText_Ellipsis[]   = _("…");
static const u8 sText_Completed[]  = _("Completed.");
static const u8 sText_FailedLine[] = _("This quest failed.");
static const u8 sText_PausedLine[] = _("On hold for now.");

static const u8 sColors_PlateInk[] = {TEXT_COLOR_TRANSPARENT, UC_INK, UC_SHADOW};
static const u8 sColors_Ink[]      = {TEXT_COLOR_TRANSPARENT, LC_INK, LC_SHADOW};
static const u8 sColors_Grey[]     = {TEXT_COLOR_TRANSPARENT, LC_SHADOW, LC_MARK};
static const u8 sColors_Head[]     = {TEXT_COLOR_TRANSPARENT, LC_POLE, LC_MARK};

static const struct BgTemplate sQuestsBgTemplates[3] =
{
    {
        .bg = 1,
        .charBaseIndex = 3,
        .mapBaseIndex = 0x1F,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 0x06,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0x80
    },
    {
        .bg = 3,
        .charBaseIndex = 1,
        .mapBaseIndex = 0x07,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    }
};

// The tab's name, where Match Call names the trainer's place.
static const struct WindowTemplate sPlateWindowTemplate =
{
    .bg = 2,
    .tilemapLeft = 0,
    .tilemapTop = 5,
    .width = 11,
    .height = 2,
    .paletteNum = 2,
    .baseBlock = 16
};

static const struct WindowTemplate sInfoWindowTemplate =
{
    .bg = 2,
    .tilemapLeft = 0,
    .tilemapTop = 9,
    .width = 11,
    .height = 8,
    .paletteNum = 2,
    .baseBlock = 38
};

// A quest's page, and the empty tab's message, over the list. Clear (transparent) while the list shows.
static const struct WindowTemplate sPageWindowTemplate =
{
    .bg = 1,
    .tilemapLeft = 13,
    .tilemapTop = 1,
    .width = 16,
    .height = 16,
    .paletteNum = 1,
    .baseBlock = 1
};

static const LoopedTask sQuestsLoopTaskFuncs[] =
{
    [QUESTS_FUNC_NONE]        = NULL,
    [QUESTS_FUNC_DOWN]        = QuestsCursorDown,
    [QUESTS_FUNC_UP]          = QuestsCursorUp,
    [QUESTS_FUNC_TAB]         = QuestsChangeTab,
    [QUESTS_FUNC_OPEN_PAGE]   = QuestsOpenPage,
    [QUESTS_FUNC_CLOSE_PAGE]  = QuestsClosePage,
    [QUESTS_FUNC_SCROLL_PAGE] = QuestsScrollPage,
    [QUESTS_FUNC_TRACK]       = QuestsTrack,
    [QUESTS_FUNC_EXIT]        = ExitQuests,
};

// --- the quests --------------------------------------------------------------------------------------------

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

static void BuildList(struct Pokenav_Quests *state)
{
    u32 group, quest;
    s32 i;

    state->count = 0;
    for (group = 0; group < 3; group++)
    {
        for (i = 0; i < JADE_QUEST_COUNT; i++)
        {
            quest = (group == 2) ? JADE_QUEST_COUNT - 1 - i : i; // done: the last finished on top
            if (JadeQuests_GetInfo(quest)->category == state->tab && JadeQuests_IsInLog(quest) && SortGroup(quest) == group)
                state->list[state->count++] = quest;
        }
    }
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

static u32 SelectedQuest(struct Pokenav_Quests *state)
{
    u32 index;

    if (state->count == 0)
        return JADE_QUEST_COUNT;
    index = PokenavList_GetSelectedIndex();
    return index < state->count ? state->list[index] : JADE_QUEST_COUNT;
}

static bool32 IsFinished(u32 quest)
{
    enum JadeQuestStatus status = JadeQuests_GetStatus(quest);

    return status == JQS_DONE || status == JQS_FAILED;
}

// Opens on the tab of the tracked quest, on that quest.
static void PickStart(struct Pokenav_Quests *state)
{
    u32 i, tracked = JadeQuests_GetTracked();

    state->tab = JADE_QUEST_MAIN;
    state->startIndex = 0;
    if (tracked < JADE_QUEST_COUNT)
        state->tab = JadeQuests_GetInfo(tracked)->category;
    BuildList(state);
    for (i = 0; i < state->count; i++)
    {
        if (state->list[i] == tracked)
        {
            state->startIndex = i;
            break;
        }
    }
}

static bool32 ToggleTrack(struct Pokenav_Quests *state)
{
    u32 quest = SelectedQuest(state);

    if (quest == JADE_QUEST_COUNT || JadeQuests_GetStatus(quest) != JQS_ACTIVE)
        return FALSE;
    if (JadeQuests_GetTracked() == quest)
        JadeQuests_SetTracked(JADE_QUEST_COUNT); // back to the newest main quest
    else
        JadeQuests_SetTracked(quest);
    return TRUE;
}

// --- a quest's page ----------------------------------------------------------------------------------------

static void AddLine(struct Pokenav_Quests *state, u32 kind, const u8 *text)
{
    struct DetailLine *line;
    u32 i = 0;

    if (state->lineCount >= MAX_LINES)
        return;
    line = &state->lines[state->lineCount++];
    line->kind = kind;
    line->more = FALSE;
    if (text != NULL)
    {
        for (; i < LINE_CHARS - 1 && text[i] != EOS; i++)
            line->text[i] = text[i];
    }
    line->text[i] = EOS;
}

// Wraps text to the page's width and adds a line per row.
static void AddWrapped(struct Pokenav_Quests *state, u32 kind, const u8 *text, u32 indent)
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
            AddLine(state, kind, start);
            if (start != buffer && state->lineCount != 0)
                state->lines[state->lineCount - 1].more = TRUE;
            if (c == EOS)
                break;
            start = &buffer[i + 1];
        }
    }
}

static void BuildPage(struct Pokenav_Quests *state, u32 quest)
{
    const struct JadeQuestInfo *info = JadeQuests_GetInfo(quest);
    u32 i, stage = JadeQuests_GetStage(quest);
    bool32 done = JadeQuests_GetStatus(quest) == JQS_DONE;
    u8 text[LINE_CHARS + 8];

    state->lineCount = 0;
    state->lineScroll = 0;
    AddLine(state, LINE_TITLE, info->title);
    if (info->description[0] != EOS)
        AddWrapped(state, LINE_TEXT, info->description, 0);

    AddLine(state, LINE_BLANK, NULL);
    AddLine(state, LINE_HEAD, sText_Steps);
    for (i = 0; i < info->numStages; i++)
    {
        if (done || i < stage || (i > stage && JadeQuests_IsStageDone(quest, i)))
            AddWrapped(state, LINE_STAGE_DONE, JadeQuests_GetStageObjective(quest, i), STAGE_INDENT);
        else if (i == stage)
            AddWrapped(state, LINE_STAGE_NOW, JadeQuests_GetStageObjective(quest, i), STAGE_INDENT);
    }

    if (info->numRewardItems || info->numRewardMons || info->rewardMoney || info->rewardNote)
    {
        AddLine(state, LINE_BLANK, NULL);
        AddLine(state, LINE_HEAD, sText_Reward);
        for (i = 0; i < info->numRewardItems; i++)
        {
            u8 *end = StringCopy(text, GetItemName(info->rewardItems[i].item));

            if (info->rewardItems[i].qty > 1)
            {
                end = StringCopy(end, sText_Times);
                ConvertIntToDecimalStringN(end, info->rewardItems[i].qty, STR_CONV_MODE_LEFT_ALIGN, 3);
            }
            AddLine(state, LINE_REWARD, text);
        }
        for (i = 0; i < info->numRewardMons; i++)
            AddLine(state, LINE_REWARD, GetSpeciesName(info->rewardMons[i]));
        if (info->rewardMoney)
        {
            ConvertIntToDecimalStringN(gStringVar1, info->rewardMoney, STR_CONV_MODE_LEFT_ALIGN, 7);
            StringExpandPlaceholders(text, gText_PokedollarVar1);
            AddLine(state, LINE_REWARD, text);
        }
        if (info->rewardNote)
            AddWrapped(state, LINE_REWARD, info->rewardNote, STAGE_INDENT);
    }
}

// --- the handler -------------------------------------------------------------------------------------------

bool32 PokenavCallback_Init_Quests(void)
{
    struct Pokenav_Quests *state = AllocSubstruct(POKENAV_SUBSTRUCT_QUESTS, sizeof(struct Pokenav_Quests));

    if (state == NULL)
        return FALSE;
    memset(state, 0, sizeof(*state));
    state->callback = HandleListInput;
    PickStart(state);
    return TRUE;
}

u32 GetQuestsCallback(void)
{
    struct Pokenav_Quests *state = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS);
    return state->callback(state);
}

void FreeQuestsSubstruct1(void)
{
    FreePokenavSubstruct(POKENAV_SUBSTRUCT_QUESTS);
}

static u32 HandleListInput(struct Pokenav_Quests *state)
{
    if (JOY_REPEAT(DPAD_UP) && state->count > 1)
        return QUESTS_FUNC_UP;
    if (JOY_REPEAT(DPAD_DOWN) && state->count > 1)
        return QUESTS_FUNC_DOWN;
    if (JOY_NEW(L_BUTTON | R_BUTTON | DPAD_LEFT | DPAD_RIGHT))
    {
        bool32 forward = JOY_NEW(R_BUTTON | DPAD_RIGHT);
        u32 quest = SelectedQuest(state);

        if (quest != JADE_QUEST_COUNT)
            JadeQuests_MarkSeen(quest);
        state->tab = (state->tab + (forward ? 1 : JADE_QUEST_CATEGORY_COUNT - 1)) % JADE_QUEST_CATEGORY_COUNT;
        state->startIndex = 0;
        BuildList(state);
        return QUESTS_FUNC_TAB;
    }
    if (JOY_NEW(A_BUTTON) && state->count)
    {
        u32 quest = SelectedQuest(state);

        JadeQuests_MarkSeen(quest);
        BuildPage(state, quest);
        state->page = TRUE;
        state->callback = HandlePageInput;
        return QUESTS_FUNC_OPEN_PAGE;
    }
    if (JOY_NEW(START_BUTTON))
    {
        if (ToggleTrack(state))
            return QUESTS_FUNC_TRACK;
        PlaySE(SE_FAILURE);
        return QUESTS_FUNC_NONE;
    }
    if (JOY_NEW(B_BUTTON))
    {
        u32 quest = SelectedQuest(state);

        if (quest != JADE_QUEST_COUNT)
            JadeQuests_MarkSeen(quest);
        state->callback = GetExitQuestsMenuId;
        return QUESTS_FUNC_EXIT;
    }
    return QUESTS_FUNC_NONE;
}

static u32 HandlePageInput(struct Pokenav_Quests *state)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        state->page = FALSE;
        state->callback = HandleListInput;
        return QUESTS_FUNC_CLOSE_PAGE;
    }
    if (JOY_NEW(START_BUTTON))
    {
        if (ToggleTrack(state))
            return QUESTS_FUNC_TRACK;
        PlaySE(SE_FAILURE);
        return QUESTS_FUNC_NONE;
    }
    if (JOY_REPEAT(DPAD_DOWN) && state->lineScroll + LINES_VISIBLE < state->lineCount)
    {
        state->lineScroll++;
        return QUESTS_FUNC_SCROLL_PAGE;
    }
    if (JOY_REPEAT(DPAD_UP) && state->lineScroll > 0)
    {
        state->lineScroll--;
        return QUESTS_FUNC_SCROLL_PAGE;
    }
    return QUESTS_FUNC_NONE;
}

static u32 GetExitQuestsMenuId(struct Pokenav_Quests *state)
{
    Pokenav_SetCursorOnQuests();
    return POKENAV_MAIN_MENU_CURSOR_ON_MAP;
}

// --- drawing -----------------------------------------------------------------------------------------------

static void DrawDot(u32 windowId, u32 x, u32 y, u32 color)
{
    FillWindowPixelRect(windowId, PIXEL_FILL(color), x + 1, y, 2, 4);
    FillWindowPixelRect(windowId, PIXEL_FILL(color), x, y + 1, 4, 2);
}

static void DrawFlag(u32 windowId, u32 x, u32 y)
{
    FillWindowPixelRect(windowId, PIXEL_FILL(LC_POLE), x, y, 1, 10);
    FillWindowPixelRect(windowId, PIXEL_FILL(LC_FLAG), x + 1, y, 5, 2);
    FillWindowPixelRect(windowId, PIXEL_FILL(LC_FLAG), x + 1, y + 2, 4, 2);
    FillWindowPixelRect(windowId, PIXEL_FILL(LC_FLAG), x + 1, y + 4, 5, 1);
}

// A triangle 4 wide and 7 high pointing right (or left).
static void DrawTriangle(u32 windowId, u32 x, u32 y, u32 color, bool32 left)
{
    u32 i;

    for (i = 0; i < 4; i++)
        FillWindowPixelRect(windowId, PIXEL_FILL(color), left ? x + 3 - i : x + i, y + i, 1, 7 - 2 * i);
}

// A triangle 7 wide and 4 high pointing up (or down).
static void DrawUpDown(u32 windowId, u32 x, u32 y, u32 color, bool32 down)
{
    u32 i;

    for (i = 0; i < 4; i++)
        FillWindowPixelRect(windowId, PIXEL_FILL(color), x + i, down ? y + i : y + 3 - i, 7 - 2 * i, 1);
}

static u32 FitFont(const u8 *text, u32 width)
{
    if (GetStringWidth(FONT_NARROW, text, 0) <= width)
        return FONT_NARROW;
    if (GetStringWidth(FONT_SMALL_NARROW, text, 0) <= width)
        return FONT_SMALL_NARROW;
    return FONT_SMALL_NARROWER;
}

// Copies a quest's title, cut with an ellipsis where even the narrowest font doesn't fit it.
static void CopyFittedTitle(u8 *dst, const u8 *title, u32 width)
{
    u32 n, ellipsis;

    StringCopyN(dst, title, TITLE_CHARS);
    dst[TITLE_CHARS] = EOS;
    if (GetStringWidth(FONT_SMALL_NARROWER, dst, 0) <= width)
        return;
    ellipsis = GetStringWidth(FONT_SMALL_NARROWER, sText_Ellipsis, 0);
    for (n = StringLength(dst); n > 0; n--)
    {
        dst[n] = EOS;
        if (GetStringWidth(FONT_SMALL_NARROWER, dst, 0) + ellipsis <= width)
            break;
    }
    StringAppend(dst, sText_Ellipsis);
}

// The list's line for a quest: its title in the font that fits it, grey once finished.
static void BufferQuestRow(struct PokenavListItem *item, u8 *dst)
{
    u32 quest = *(const u8 *)item;
    u8 title[TITLE_CHARS + 4];

    CopyFittedTitle(title, JadeQuests_GetInfo(quest)->title, TITLE_ROOM);
    *dst++ = EXT_CTRL_CODE_BEGIN;
    *dst++ = EXT_CTRL_CODE_SKIP;
    *dst++ = TITLE_X - 8;
    if (IsFinished(quest))
    {
        *dst++ = EXT_CTRL_CODE_BEGIN;
        *dst++ = EXT_CTRL_CODE_COLOR;
        *dst++ = LC_SHADOW;
        *dst++ = EXT_CTRL_CODE_BEGIN;
        *dst++ = EXT_CTRL_CODE_SHADOW;
        *dst++ = LC_MARK;
    }
    *dst++ = EXT_CTRL_CODE_BEGIN;
    *dst++ = EXT_CTRL_CODE_FONT;
    *dst++ = FitFont(title, TITLE_ROOM);
    StringCopy(dst, title);
}

// The list's icon function: the flag of the tracked quest, or the dot of a new one. It clears the row first.
static void DrawRowMarker(u16 windowId, u32 index, u32 row)
{
    struct Pokenav_Quests *state = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS);
    struct Pokenav_QuestsGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS_GFX);
    u32 quest, y = row * 16;

    if (index >= state->count)
        return;
    quest = state->list[index];
    gfx->listWindowId = windowId;
    gfx->rowOf[index] = row;
    FillWindowPixelRect(windowId, PIXEL_FILL(LC_PANEL), 0, y, ROW_WIDTH, 16);
    if (JadeQuests_GetTracked() == quest)
        DrawFlag(windowId, 9, y + 3);
    else if (JadeQuests_IsUnseen(quest))
        DrawDot(windowId, 10, y + 6, LC_FLAG);
}

static void RedrawRow(struct Pokenav_Quests *state, struct Pokenav_QuestsGfx *gfx, u32 index)
{
    u32 top, row;
    u8 *text = gStringVar4;

    if (index >= state->count)
        return;
    top = PokenavList_GetTopIndex();
    if (index < top || index >= top + ROWS_VISIBLE)
        return;
    row = gfx->rowOf[index];
    DrawRowMarker(gfx->listWindowId, index, row);
    BufferQuestRow((struct PokenavListItem *)&state->list[index], text);
    AddTextPrinterParameterized(gfx->listWindowId, FONT_NARROW, text, 8, row * 16 + 1, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(gfx->listWindowId, COPYWIN_GFX);
}

static void RedrawVisibleRows(struct Pokenav_Quests *state, struct Pokenav_QuestsGfx *gfx)
{
    u32 i, top;

    if (state->count == 0)
        return;
    top = PokenavList_GetTopIndex();
    for (i = top; i < top + ROWS_VISIBLE && i < state->count; i++)
        RedrawRow(state, gfx, i);
}

// The plate: ◀ TAB ▶, with a dot by the arrow whose tab has something new.
static void DrawPlate(struct Pokenav_Quests *state, struct Pokenav_QuestsGfx *gfx)
{
    u32 win = gfx->plateWindowId;
    u32 prev = (state->tab + JADE_QUEST_CATEGORY_COUNT - 1) % JADE_QUEST_CATEGORY_COUNT;
    u32 next = (state->tab + 1) % JADE_QUEST_CATEGORY_COUNT;

    FillWindowPixelBuffer(win, PIXEL_FILL(UC_PLATE));
    DrawTriangle(win, 4, 5, UC_ARROW, TRUE);
    DrawTriangle(win, INFO_WIDTH - 8, 5, UC_ARROW, FALSE);
    if (TabHasUnseen(prev))
        DrawDot(win, 10, 7, UC_FLAG);
    if (TabHasUnseen(next))
        DrawDot(win, INFO_WIDTH - 14, 7, UC_FLAG);
    AddTextPrinterParameterized3(win, FONT_NARROW, GetStringCenterAlignXOffset(FONT_NARROW, sTabNames[state->tab], INFO_WIDTH), 1,
                                 sColors_PlateInk, TEXT_SKIP_DRAW, sTabNames[state->tab]);
    CopyWindowToVram(win, COPYWIN_GFX);
}

// The box: the selected quest's state and progress, then its current objective.
static void DrawInfo(struct Pokenav_Quests *state, struct Pokenav_QuestsGfx *gfx)
{
    u32 win = gfx->infoWindowId, quest = SelectedQuest(state);
    const u8 *label, *line;
    u8 progress[8];
    u8 *text = gStringVar4;
    u32 i, y;

    FillWindowPixelBuffer(win, PIXEL_FILL(UC_PLATE));
    if (quest != JADE_QUEST_COUNT)
    {
        const struct JadeQuestInfo *info = JadeQuests_GetInfo(quest);

        progress[0] = EOS;
        switch (JadeQuests_GetStatus(quest))
        {
        case JQS_DONE:
            label = sText_Done;
            line = sText_Completed;
            break;
        case JQS_FAILED:
            label = sText_Failed;
            line = sText_FailedLine;
            break;
        case JQS_PAUSED:
            label = sText_Paused;
            line = sText_PausedLine;
            break;
        default:
            label = sText_Now;
            line = JadeQuests_GetObjective(quest);
            if (info->numStages > 1)
            {
                u8 *end = ConvertIntToDecimalStringN(progress, JadeQuests_GetStage(quest) + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
                end = StringCopy(end, sText_Slash);
                ConvertIntToDecimalStringN(end, info->numStages, STR_CONV_MODE_LEFT_ALIGN, 2);
            }
            break;
        }
        AddTextPrinterParameterized3(win, FONT_NARROW, 4, 1, sColors_PlateInk, TEXT_SKIP_DRAW, label);
        if (progress[0] != EOS)
            AddTextPrinterParameterized3(win, FONT_NARROW, INFO_WIDTH - 4 - GetStringWidth(FONT_NARROW, progress, 0), 1,
                                         sColors_PlateInk, TEXT_SKIP_DRAW, progress);
        if (JadeQuests_GetTracked() == quest)
        {
            FillWindowPixelRect(win, PIXEL_FILL(UC_SHADOW), 4 + GetStringWidth(FONT_NARROW, label, 0) + 4, 4, 1, 10);
            FillWindowPixelRect(win, PIXEL_FILL(UC_FLAG), 4 + GetStringWidth(FONT_NARROW, label, 0) + 5, 4, 5, 5);
        }

        StringCopy(text, line);
        BreakStringAutomatic(text, INFO_WIDTH - 8, 0xFF, FONT_SMALL, HIDE_SCROLL_PROMPT);
        for (i = 0, y = 17; i < INFO_LINES; i++, y += 11)
        {
            u8 *start = text;

            while (*text != EOS && *text != CHAR_NEWLINE && *text != CHAR_PROMPT_SCROLL && *text != CHAR_PROMPT_CLEAR)
                text++;
            if (*text != EOS)
                *text++ = EOS;
            else
                i = INFO_LINES; // the last line
            AddTextPrinterParameterized3(win, FONT_SMALL, 4, y, sColors_PlateInk, TEXT_SKIP_DRAW, start);
        }
    }
    CopyWindowToVram(win, COPYWIN_GFX);
}

static void ClearPage(struct Pokenav_QuestsGfx *gfx)
{
    FillWindowPixelBuffer(gfx->pageWindowId, PIXEL_FILL(0));
    CopyWindowToVram(gfx->pageWindowId, COPYWIN_GFX);
}

static void DrawEmpty(struct Pokenav_Quests *state, struct Pokenav_QuestsGfx *gfx)
{
    u8 *text = gStringVar4;

    FillWindowPixelBuffer(gfx->pageWindowId, PIXEL_FILL(LC_PANEL));
    StringCopy(text, sEmptyText[state->tab]);
    BreakStringAutomatic(text, TEXT_WIDTH, 0xFF, FONT_SMALL, HIDE_SCROLL_PROMPT);
    AddTextPrinterParameterized3(gfx->pageWindowId, FONT_SMALL, PAGE_LEFT, 4, sColors_Ink, TEXT_SKIP_DRAW, text);
    CopyWindowToVram(gfx->pageWindowId, COPYWIN_GFX);
}

static void DrawPage(struct Pokenav_Quests *state, struct Pokenav_QuestsGfx *gfx)
{
    u32 i, win = gfx->pageWindowId;
    bool32 tracked = JadeQuests_GetTracked() == SelectedQuest(state);

    FillWindowPixelBuffer(win, PIXEL_FILL(LC_PANEL));
    for (i = 0; i < LINES_VISIBLE && state->lineScroll + i < state->lineCount; i++)
    {
        const struct DetailLine *line = &state->lines[state->lineScroll + i];
        u32 x = PAGE_LEFT, y = 3 + i * LINE_HEIGHT;

        switch (line->kind)
        {
        case LINE_TITLE:
            if (tracked)
            {
                DrawFlag(win, x, y + 2);
                x += 9;
            }
            AddTextPrinterParameterized3(win, FitFont(line->text, TEXT_WIDTH - (x - PAGE_LEFT)), x, y - 2, sColors_Ink, TEXT_SKIP_DRAW, line->text);
            break;
        case LINE_HEAD:
            AddTextPrinterParameterized3(win, FONT_SMALL, x, y, sColors_Head, TEXT_SKIP_DRAW, line->text);
            break;
        case LINE_STAGE_DONE:
            if (!line->more)
                FillWindowPixelRect(win, PIXEL_FILL(LC_SHADOW), x + 1, y + 6, 4, 2);
            AddTextPrinterParameterized3(win, FONT_SMALL, x + STAGE_INDENT, y, sColors_Grey, TEXT_SKIP_DRAW, line->text);
            break;
        case LINE_STAGE_NOW:
            if (!line->more)
                DrawTriangle(win, x + 1, y + 3, LC_FLAG, FALSE);
            AddTextPrinterParameterized3(win, FONT_SMALL, x + STAGE_INDENT, y, sColors_Ink, TEXT_SKIP_DRAW, line->text);
            break;
        case LINE_REWARD:
            if (!line->more)
                DrawDot(win, x + 1, y + 5, LC_POLE);
            AddTextPrinterParameterized3(win, FONT_SMALL, x + STAGE_INDENT, y, sColors_Ink, TEXT_SKIP_DRAW, line->text);
            break;
        case LINE_TEXT:
            AddTextPrinterParameterized3(win, FONT_SMALL, x, y, sColors_Ink, TEXT_SKIP_DRAW, line->text);
            break;
        }
    }
    if (state->lineScroll > 0)
        DrawUpDown(win, ROW_WIDTH - 10, 2, LC_POLE, FALSE);
    if (state->lineScroll + LINES_VISIBLE < state->lineCount)
        DrawUpDown(win, ROW_WIDTH - 10, 16 * 8 - 6, LC_POLE, TRUE);
    CopyWindowToVram(win, COPYWIN_GFX);
}

static void CreateQuestList(struct Pokenav_Quests *state)
{
    struct PokenavListTemplate template;

    template.list = (struct PokenavListItem *)state->list;
    template.count = state->count;
    template.itemSize = sizeof(state->list[0]);
    template.startIndex = state->startIndex;
    template.item_X = 13;
    template.windowWidth = 16;
    template.listTop = 1;
    template.maxShowed = ROWS_VISIBLE;
    template.fillValue = 3;
    template.fontId = FONT_NARROW;
    template.bufferItemFunc = BufferQuestRow;
    template.iconDrawFunc = DrawRowMarker;
    CreatePokenavList(&sQuestsBgTemplates[2], &template, 2);
}

// The page window covers the list while a page or the empty tab's message shows. The list's cursor hides then: its
// sprite is a pixel wider than the list, on the panel's edge.
static void DrawPageOrEmpty(struct Pokenav_Quests *state, struct Pokenav_QuestsGfx *gfx)
{
    if (state->count == 0)
        DrawEmpty(state, gfx);
    else if (state->page)
        DrawPage(state, gfx);
    else
        ClearPage(gfx);
    PokenavList_SetCursorInvisible(state->count == 0 || state->page);
}

// --- the screen --------------------------------------------------------------------------------------------

bool32 OpenQuests(void)
{
    struct Pokenav_QuestsGfx *gfx = AllocSubstruct(POKENAV_SUBSTRUCT_QUESTS_GFX, sizeof(struct Pokenav_QuestsGfx));

    if (gfx == NULL)
        return FALSE;
    memset(gfx, 0, sizeof(*gfx));
    gfx->loopTaskId = CreateLoopedTask(LoopedTask_OpenQuests, 1);
    gfx->isTaskActiveCB = GetCurrentLoopedTaskActive;
    return TRUE;
}

void CreateQuestsLoopedTask(s32 index)
{
    struct Pokenav_QuestsGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS_GFX);

    gfx->loopTaskId = CreateLoopedTask(sQuestsLoopTaskFuncs[index], 1);
    gfx->isTaskActiveCB = GetCurrentLoopedTaskActive;
}

bool32 IsQuestsLoopedTaskActive(void)
{
    struct Pokenav_QuestsGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS_GFX);
    return gfx->isTaskActiveCB();
}

void FreeQuestsSubstruct2(void)
{
    struct Pokenav_QuestsGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS_GFX);

    DestroyPokenavList();
    RemoveWindow(gfx->pageWindowId);
    RemoveWindow(gfx->infoWindowId);
    RemoveWindow(gfx->plateWindowId);
    FreePokenavSubstruct(POKENAV_SUBSTRUCT_QUESTS_GFX);
}

static bool32 GetCurrentLoopedTaskActive(void)
{
    struct Pokenav_QuestsGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS_GFX);
    return IsLoopedTaskActive(gfx->loopTaskId);
}

static u32 LoopedTask_OpenQuests(s32 taskState)
{
    struct Pokenav_Quests *state = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS);
    struct Pokenav_QuestsGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS_GFX);

    switch (taskState)
    {
    case 0:
        InitBgTemplates(sQuestsBgTemplates, ARRAY_COUNT(sQuestsBgTemplates));
        ChangeBgX(2, 0, BG_COORD_SET);
        ChangeBgY(2, 0, BG_COORD_SET);
        DecompressAndCopyTileDataToVram(2, sQuestsUI_Gfx, 0, 0, 0);
        SetBgTilemapBuffer(2, gfx->bgTilemapBuffer2);
        CopyToBgTilemapBuffer(2, sQuestsUI_Tilemap, 0, 0);
        CopyBgTilemapBufferToVram(2);
        CopyPaletteIntoBufferUnfaded(sQuestsUI_Pal, BG_PLTT_ID(2), sizeof(sQuestsUI_Pal));
        return LT_INC_AND_PAUSE;
    case 1:
        if (FreeTempTileDataBuffersIfPossible())
            return LT_PAUSE;
        BgDmaFill(1, 0, 0, 1);
        SetBgTilemapBuffer(1, gfx->bgTilemapBuffer1);
        FillBgTilemapBufferRect_Palette0(1, 0x1000, 0, 0, 32, 20);
        CopyPaletteIntoBufferUnfaded(sQuestsList_Pal, BG_PLTT_ID(1), sizeof(sQuestsList_Pal));
        CopyPaletteIntoBufferUnfaded(sQuestsList_Pal, BG_PLTT_ID(3), sizeof(sQuestsList_Pal));
        CopyBgTilemapBufferToVram(1);
        return LT_INC_AND_PAUSE;
    case 2:
        if (FreeTempTileDataBuffersIfPossible())
            return LT_PAUSE;
        CreateQuestList(state);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsCreatePokenavListTaskActive())
            return LT_PAUSE;
        // The screens' tilemaps are their own: AddWindow mustn't swap in an empty one (see src/window.c).
        SetWindowBgTilemapBufferOwnedElsewhere(1);
        SetWindowBgTilemapBufferOwnedElsewhere(2);
        gfx->plateWindowId = AddWindow(&sPlateWindowTemplate);
        gfx->infoWindowId = AddWindow(&sInfoWindowTemplate);
        gfx->pageWindowId = AddWindow(&sPageWindowTemplate);
        PutWindowTilemap(gfx->plateWindowId);
        PutWindowTilemap(gfx->infoWindowId);
        PutWindowTilemap(gfx->pageWindowId);
        DrawPlate(state, gfx);
        DrawInfo(state, gfx);
        DrawPageOrEmpty(state, gfx);
        CopyBgTilemapBufferToVram(1);
        CopyBgTilemapBufferToVram(2);
        return LT_INC_AND_PAUSE;
    case 4:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        ShowBg(2);
        ShowBg(3);
        ShowBg(1);
        LoadLeftHeaderGfxForIndex(POKENAV_GFX_QUESTS_MENU);
        ShowLeftHeaderGfx(POKENAV_GFX_QUESTS_MENU, TRUE, FALSE);
        if (state->count == 0)
            PrintHelpBarText(HELPBAR_QUESTS_EMPTY);
        PokenavFadeScreen(POKENAV_FADE_FROM_BLACK);
        return LT_INC_AND_PAUSE;
    case 5:
        if (IsPaletteFadeActive() || AreLeftHeaderSpritesMoving())
            return LT_PAUSE;
        return LT_FINISH;
    }
    return LT_FINISH;
}

static u32 MoveCursor(s32 taskState, bool32 down)
{
    struct Pokenav_Quests *state = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS);
    struct Pokenav_QuestsGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS_GFX);

    switch (taskState)
    {
    case 0:
        gfx->leftIndex = PokenavList_GetSelectedIndex();
        switch (down ? PokenavList_MoveCursorDown() : PokenavList_MoveCursorUp())
        {
        case 0:
            return LT_FINISH;
        case 1:
            PlaySE(SE_SELECT);
            return LT_SET_STATE(2);
        default:
            PlaySE(SE_SELECT);
            return LT_INC_AND_PAUSE;
        }
    case 1:
        if (PokenavList_IsMoveWindowTaskActive())
            return LT_PAUSE;
        return LT_INC_AND_CONTINUE;
    case 2:
        // The row left behind loses its dot: it has been seen.
        JadeQuests_MarkSeen(state->list[gfx->leftIndex]);
        RedrawRow(state, gfx, gfx->leftIndex);
        DrawPlate(state, gfx);
        DrawInfo(state, gfx);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 QuestsCursorDown(s32 taskState)
{
    return MoveCursor(taskState, TRUE);
}

static u32 QuestsCursorUp(s32 taskState)
{
    return MoveCursor(taskState, FALSE);
}

static u32 QuestsChangeTab(s32 taskState)
{
    struct Pokenav_Quests *state = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS);
    struct Pokenav_QuestsGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS_GFX);

    switch (taskState)
    {
    case 0:
        PlaySE(SE_SELECT);
        DestroyPokenavList();
        CreateQuestList(state);
        DrawPlate(state, gfx);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsCreatePokenavListTaskActive())
            return LT_PAUSE;
        DrawPageOrEmpty(state, gfx);
        DrawInfo(state, gfx);
        PrintHelpBarText(state->count ? HELPBAR_QUESTS_LIST : HELPBAR_QUESTS_EMPTY);
        return LT_INC_AND_PAUSE;
    case 2:
        if (IsDma3ManagerBusyWithBgCopy() || WaitForHelpBar())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 QuestsOpenPage(s32 taskState)
{
    struct Pokenav_Quests *state = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS);
    struct Pokenav_QuestsGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS_GFX);

    switch (taskState)
    {
    case 0:
        PlaySE(SE_SELECT);
        PokenavList_ToggleVerticalArrows(TRUE);
        PokenavList_SetCursorInvisible(TRUE);
        DrawPage(state, gfx);
        DrawPlate(state, gfx);
        PrintHelpBarText(HELPBAR_QUESTS_PAGE);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy() || WaitForHelpBar())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 QuestsClosePage(s32 taskState)
{
    struct Pokenav_Quests *state = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS);
    struct Pokenav_QuestsGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS_GFX);

    switch (taskState)
    {
    case 0:
        PlaySE(SE_SELECT);
        ClearPage(gfx);
        PokenavList_ToggleVerticalArrows(FALSE);
        PokenavList_SetCursorInvisible(FALSE);
        RedrawRow(state, gfx, PokenavList_GetSelectedIndex());
        PrintHelpBarText(HELPBAR_QUESTS_LIST);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy() || WaitForHelpBar())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 QuestsScrollPage(s32 taskState)
{
    struct Pokenav_Quests *state = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS);
    struct Pokenav_QuestsGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS_GFX);

    switch (taskState)
    {
    case 0:
        PlaySE(SE_SELECT);
        DrawPage(state, gfx);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 QuestsTrack(s32 taskState)
{
    struct Pokenav_Quests *state = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS);
    struct Pokenav_QuestsGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_QUESTS_GFX);

    switch (taskState)
    {
    case 0:
        PlaySE(SE_SELECT);
        RedrawVisibleRows(state, gfx);
        DrawInfo(state, gfx);
        if (state->page)
            DrawPage(state, gfx);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 ExitQuests(s32 taskState)
{
    switch (taskState)
    {
    case 0:
        PlaySE(SE_SELECT);
        PokenavFadeScreen(POKENAV_FADE_TO_BLACK);
        SlideMenuHeaderDown();
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsPaletteFadeActive() || MainMenuLoopedTaskIsBusy())
            return LT_PAUSE;
        SetLeftHeaderSpritesInvisibility();
        break;
    }
    return LT_FINISH;
}
