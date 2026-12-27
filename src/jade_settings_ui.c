#include "global.h"
#include "jade_settings_ui.h"
#include "bg.h"
#include "gpu_regs.h"
#include "menu.h"
#include "option_menu.h"
#include "text.h"
#include "window.h"
#include "constants/rgb.h"

// Project Jade, goal 24 (flow 95 §9): drawing shared by the Options menu and the new-game steps.

#define VALUE_FIELD   88 // the arrows' outer edges
#define STRIPE_PERIOD 12
#define STRIPE_FRAMES 12 // game frames per pixel (user, 2026-12-27: slow)

static EWRAM_DATA u8 sStripeTimer = 0;
static EWRAM_DATA u8 sStripeX = 0;

const u16 gJadeSettingsChrome_Pal[] = INCGFX_U16("graphics/jade/start_menu/chrome.png", ".gbapal");
static const u32 sChrome_Gfx[] = INCGFX_U32("graphics/jade/start_menu/chrome.png", ".4bpp");
#define CHROME_STRIPE    0 // 3 phases: (column + row) % 3
#define CHROME_BAR       3
#define CHROME_TILES     4

const u16 gJadeSettingsRows_Pal[16] =
{
    [0]            = RGB(0, 0, 0),
    [ROW_CARD]     = RGB(27, 30, 30),
    [ROW_BORDER]   = RGB(2, 12, 12),
    [ROW_LABEL]    = RGB(3, 10, 10),
    [ROW_LABEL_SH] = RGB(24, 28, 28),
    [ROW_INK]      = RGB(5, 5, 6),
    [ROW_INK_SH]   = RGB(27, 25, 19),
    [ROW_ORANGE]   = RGB(31, 20, 4),
    [ROW_CREAM]    = RGB(31, 29, 20),
    [ROW_VALUE]    = RGB(25, 9, 2),
    [ROW_VALUE_SH] = RGB(31, 26, 19),
    [ROW_DOT]      = RGB(27, 23, 14),
    [ROW_GREY]     = RGB(16, 19, 19),
    [ROW_GREY_SH]  = RGB(25, 28, 28),
    [ROW_BAR]      = RGB(1, 9, 9),
    [ROW_BAR_LINE] = RGB(0, 7, 7),
};

const u8 gJadeSettingsColors_Row[]          = {TEXT_COLOR_TRANSPARENT, ROW_LABEL, ROW_LABEL_SH};
const u8 gJadeSettingsColors_RowSelected[]  = {TEXT_COLOR_TRANSPARENT, ROW_INK, ROW_INK_SH};
const u8 gJadeSettingsColors_RowValue[]     = {TEXT_COLOR_TRANSPARENT, ROW_VALUE, ROW_VALUE_SH};
static const u8 sColors_PlainValue[]        = {TEXT_COLOR_TRANSPARENT, ROW_BORDER, ROW_LABEL_SH};
static const u8 sColors_Locked[]            = {TEXT_COLOR_TRANSPARENT, ROW_GREY, ROW_GREY_SH};

// A filled rectangle with its corner pixels left alone.
void JadeSettingsUi_FillRounded(u32 windowId, u32 color, u32 x, u32 y, u32 width, u32 height, u32 radius)
{
    static const u8 sInsets[][3] =
    {
        [2] = {1, 0, 0},
        [3] = {2, 1, 0},
        [4] = {3, 1, 1},
    };
    u32 i;
    u32 rows = radius - 1;

    for (i = 0; i < rows; i++)
    {
        u32 inset = sInsets[radius][i];

        FillWindowPixelRect(windowId, PIXEL_FILL(color), x + inset, y + i, width - 2 * inset, 1);
        FillWindowPixelRect(windowId, PIXEL_FILL(color), x + inset, y + height - 1 - i, width - 2 * inset, 1);
    }
    FillWindowPixelRect(windowId, PIXEL_FILL(color), x, y + rows, width, height - 2 * rows);
}

void JadeSettingsUi_DrawBox(u32 windowId, u32 fill, u32 rim, u32 x, u32 y, u32 width, u32 height, u32 radius)
{
    JadeSettingsUi_FillRounded(windowId, rim, x, y, width, height, radius);
    JadeSettingsUi_FillRounded(windowId, fill, x + 1, y + 1, width - 2, height - 2, radius - 1);
}

u32 JadeSettingsUi_PickFont(const u8 *text, u32 width)
{
    if (GetStringWidth(FONT_NORMAL, text, 0) <= width)
        return FONT_NORMAL;
    if (GetStringWidth(FONT_SMALL, text, 0) <= width)
        return FONT_SMALL;
    return FONT_SMALL_NARROW;
}

static void DrawArrow(u32 windowId, u32 x, u32 y, bool32 left)
{
    u32 i;

    for (i = 0; i < 4; i++)
        FillWindowPixelRect(windowId, PIXEL_FILL(ROW_VALUE), left ? x + i : x + 3 - i, y - i, 1, 2 * i + 1);
}

static void DrawLock(u32 windowId, u32 x, u32 y, u32 background)
{
    FillWindowPixelRect(windowId, PIXEL_FILL(ROW_GREY), x + 1, y, 5, 3);
    FillWindowPixelRect(windowId, PIXEL_FILL(background), x + 2, y + 1, 3, 2);
    FillWindowPixelRect(windowId, PIXEL_FILL(ROW_GREY), x, y + 3, 7, 6);
    FillWindowPixelRect(windowId, PIXEL_FILL(background), x + 3, y + 5, 1, 2);
}

static void DrawBars(u32 windowId, const struct JadeSettingsRow *row, u32 middle, u32 y)
{
    u32 i, bars = row->count - 1, x = middle - 5 * bars / 2;

    for (i = 0; i < bars; i++)
    {
        u32 height = 3 + i * 6 / (bars - 1);
        u32 color = i >= row->choice ? ROW_DOT : row->selected ? ROW_VALUE : ROW_BORDER;

        FillWindowPixelRect(windowId, PIXEL_FILL(color), x + i * 5, y + 13 - height, 4, height);
    }
}

void JadeSettingsUi_DrawRow(u32 windowId, const struct JadeSettingsRow *row, u32 left, u32 right, u32 y, bool32 boxed)
{
    u32 middle = right - 8 - VALUE_FIELD / 2;
    const u8 *labelColors = gJadeSettingsColors_Row;
    const u8 *valueColors = sColors_PlainValue;
    u32 font;

    if (row->selected)
    {
        labelColors = gJadeSettingsColors_RowSelected;
        valueColors = row->locked ? gJadeSettingsColors_RowSelected : gJadeSettingsColors_RowValue;
    }
    else if (row->locked)
    {
        labelColors = valueColors = sColors_Locked;
    }

    if (!boxed)
        FillWindowPixelRect(windowId, PIXEL_FILL(ROW_CARD), left, y, right - left + 1, 16);
    if (row->selected)
        JadeSettingsUi_DrawBox(windowId, ROW_CREAM, ROW_ORANGE, left, y, right - left + 1, 16, 3);
    else if (boxed)
        JadeSettingsUi_DrawBox(windowId, ROW_CARD, ROW_BORDER, left, y, right - left + 1, 16, 3);

    font = JadeSettingsUi_PickFont(row->label, JADE_OPTION_LABEL_WIDTH);
    AddTextPrinterParameterized3(windowId, font, left + 6, y, labelColors, TEXT_SKIP_DRAW, row->label);
    if (row->bars)
    {
        DrawBars(windowId, row, middle, y);
    }
    else
    {
        font = JadeSettingsUi_PickFont(row->value, JADE_OPTION_VALUE_WIDTH);
        AddTextPrinterParameterized3(windowId, font, middle - GetStringWidth(font, row->value, 0) / 2,
                                     (row->selected && !row->locked) ? y - 1 : y, valueColors, TEXT_SKIP_DRAW, row->value);
    }

    if (row->locked)
    {
        DrawLock(windowId, right - 10, y + 3, row->selected ? ROW_CREAM : ROW_CARD);
    }
    else if (row->selected)
    {
        DrawArrow(windowId, middle - VALUE_FIELD / 2, y + 7, TRUE);
        DrawArrow(windowId, middle + VALUE_FIELD / 2 - 4, y + 7, FALSE);
        if (row->count <= 5)
        {
            u32 i, x = middle - (row->count * 6 - 2) / 2;

            for (i = 0; i < row->count; i++)
                FillWindowPixelRect(windowId, PIXEL_FILL(i == row->choice ? ROW_VALUE : ROW_DOT), x + i * 6, y + 13, 4, 1);
        }
    }
}

void JadeSettingsUi_LoadStripes(u32 bgPalette, u32 barTop)
{
    u32 row, col;
    u16 *map = (u16 *)BG_SCREEN_ADDR(31);

    sStripeTimer = 0;
    sStripeX = 0;
    LoadBgTiles(1, sChrome_Gfx, CHROME_TILES * TILE_SIZE_4BPP, 0);
    for (row = 0; row < 32; row++)
    {
        for (col = 0; col < 32; col++)
        {
            u32 tile = (row >= barTop) ? CHROME_BAR : CHROME_STRIPE + (col + row) % 3;

            map[row * 32 + col] = tile | (bgPalette << 12);
        }
    }
}

// The pattern repeats every STRIPE_PERIOD px, so the jump back to 0 can't be seen.
void JadeSettingsUi_MoveStripes(void)
{
    if (++sStripeTimer < STRIPE_FRAMES)
        return;
    sStripeTimer = 0;
    if (++sStripeX == STRIPE_PERIOD)
        sStripeX = 0;
    SetGpuReg(REG_OFFSET_BG1HOFS, sStripeX);
}
