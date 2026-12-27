#ifndef GUARD_JADE_SETTINGS_UI_H
#define GUARD_JADE_SETTINGS_UI_H

// Project Jade, goal 24: the look shared by the Options menu (src/option_menu.c) and the new-game steps
// (src/jade_run_settings.c): palettes, boxes, a setting's row, and the sliding stripes on BG1.

// gJadeSettingsChrome_Pal's colours (the start menu's chrome.png)
#define COL_WHITE     1
#define COL_BAR       6
#define COL_BAR_LINE  7
#define COL_BAR_SH    8
#define COL_CARD      9
#define COL_BORDER    10
#define COL_LABEL_SH  12
#define COL_ORANGE    13
#define COL_CREAM     14
#define COL_INK       15

// gJadeSettingsRows_Pal's colours
#define ROW_CARD      1
#define ROW_BORDER    2
#define ROW_LABEL     3
#define ROW_LABEL_SH  4
#define ROW_INK       5
#define ROW_INK_SH    6
#define ROW_ORANGE    7
#define ROW_CREAM     8
#define ROW_VALUE     9
#define ROW_VALUE_SH  10
#define ROW_DOT       11
#define ROW_GREY      12
#define ROW_GREY_SH   13
#define ROW_BAR       14
#define ROW_BAR_LINE  15

struct JadeSettingsRow
{
    const u8 *label;
    const u8 *value;
    u8 choice; // the marks under a selected row's value
    u8 count;
    bool8 selected;
    bool8 locked;
    bool8 bars; // choice out of count - 1 as rising bars instead of value
};

extern const u16 gJadeSettingsChrome_Pal[];
extern const u16 gJadeSettingsRows_Pal[];

// Text colours; the background is left as drawn.
extern const u8 gJadeSettingsColors_Row[];
extern const u8 gJadeSettingsColors_RowSelected[];
extern const u8 gJadeSettingsColors_RowValue[];

void JadeSettingsUi_FillRounded(u32 windowId, u32 color, u32 x, u32 y, u32 width, u32 height, u32 radius);
void JadeSettingsUi_DrawBox(u32 windowId, u32 fill, u32 rim, u32 x, u32 y, u32 width, u32 height, u32 radius);
u32 JadeSettingsUi_PickFont(const u8 *text, u32 width);
// left and right are the row's first and last pixel columns. boxed: an unselected row has a border of its own.
void JadeSettingsUi_DrawRow(u32 windowId, const struct JadeSettingsRow *row, u32 left, u32 right, u32 y, bool32 boxed);

// BG1, char base 2, map base 31. From tile row barTop down, the bar's plain colour instead of stripes.
void JadeSettingsUi_LoadStripes(u32 bgPalette, u32 barTop);
void JadeSettingsUi_MoveStripes(void); // every frame

#endif // GUARD_JADE_SETTINGS_UI_H
