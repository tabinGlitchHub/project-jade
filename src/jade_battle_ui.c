// Project Jade, goal 29 (flow 95 §12; decisions G29-a to G29-d): Sword/Shield-style battle menus.
#include "global.h"
#include "battle.h"
#include "bg.h"
#include "graphics.h"
#include "malloc.h"
#include "task.h"
#include "test_runner.h"
#include "move.h"
#include "string_util.h"
#include "strings.h"
#include "menu.h"
#include "safari_zone.h"
#include "palette.h"
#include "sound.h"
#include "text.h"
#include "window.h"
#include "constants/battle_anim.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "jade_battle_ui.h"
#include "jade_move_info.h"

extern const u32 gJadeBattleTextboxTilemap[];

bool32 JadeBattleUi_IsOn(void)
{
    if (HasAnyBattleFlags(BATTLE_TYPE_ARENA))
        return FALSE;
    if (IS_FRLG && HasAnyBattleFlags(BATTLE_TYPE_FIRST_BATTLE | BATTLE_TYPE_CATCH_TUTORIAL))
        return FALSE;
    return TRUE;
}

const u32 *JadeBattleUi_GetTextboxTilemap(void)
{
    return JadeBattleUi_IsOn() ? gJadeBattleTextboxTilemap : gBattleTextboxTilemap;
}

// Every battle background has the player's platform in BG3 rows 12-13 (its top half; the old box hid the rest) over
// plain ground in rows 10-11, and nothing from row 14 down. The bar now starts at y 124, so rows 11-13 move down one
// tile and row 15 is row 13 flipped upside down (the platform's widest row, mirrored: the start of its lower half).
// Rows 16-19, under the bar, get the plain ground of row 11: they show beside the bar, behind the command and move
// stacks. Both 32x32 halves of the 64x32 map. Backgrounds drawn to the bottom (space) are left alone.
static void LowerPlayerPlatformInHalf(vu16 *m)
{
    for (u32 col = 0; col < 32; col++)
    {
        u16 row13 = m[13 * 32 + col];
        m[15 * 32 + col] = row13 ^ (1 << 11); // vertical flip
        m[14 * 32 + col] = row13;
        m[13 * 32 + col] = m[12 * 32 + col];
        m[12 * 32 + col] = m[11 * 32 + col];
        m[16 * 32 + col] = m[17 * 32 + col] = m[18 * 32 + col] = m[19 * 32 + col] = m[11 * 32 + col];
    }
}

void JadeBattleUi_LowerPlayerPlatform(void)
{
    vu16 *map = (vu16 *)BG_SCREEN_ADDR(26);

    if (!JadeBattleUi_IsOn())
        return;
    for (u32 half = 0; half < 2; half++)
    {
        vu16 *m = map + half * 32 * 32;
        if (m[14 * 32] != 0 || m[15 * 32] != 0 || m[13 * 32] == m[11 * 32])
            continue;
        LowerPlayerPlatformInHalf(m);
    }
}

// The terrain backgrounds (a terrain's background while it lasts, and its move's fadetobg; user 2026-12-31: "the
// misty terrain seems to be cut off behind the old battle ui so now it only shows complete black"). They were drawn
// for the old text box: rows 0-13, with rows 14-19 empty or stray tiles. The foe's whole platform (rows 4-9, cols
// 14-29, over one plain tile) is copied under the player's Pokemon in place of its cut-off half (rows 12-13, cols
// 0-15; the same spot as the foe's rows 6-7), one tile lower like the battle backgrounds' lowered platform: rows 11-16,
// cols 0-15. The rest of rows 14-19 is plain ("repeat the opponent's platform under the player's pokemon matching the
// position"). The other move backgrounds get their bottom rows drawn into their art (jade/tools/move_bg_kit.py).
static bool32 IsTerrainBg(u32 bgId)
{
    return B_NEW_TERRAIN_BACKGROUNDS && (bgId == BG_ELECTRIC_TERRAIN || bgId == BG_GRASSY_TERRAIN || bgId == BG_MISTY_TERRAIN || bgId == BG_PSYCHIC_TERRAIN);
}

static void CopyFoePlatformToPlayer(vu16 *m)
{
    u16 plain = m[10 * 32];

    for (u32 row = 14; row < 20; row++)
        for (u32 col = 0; col < 32; col++)
            m[row * 32 + col] = plain;
    for (u32 row = 0; row < 6; row++)
        for (u32 col = 0; col < 16; col++)
            m[(11 + row) * 32 + col] = m[(4 + row) * 32 + 14 + col];
}

void JadeBattleUi_FillMoveBg(u32 bgId, u32 tilemapRows)
{
    vu16 *map = (vu16 *)BG_SCREEN_ADDR(26);

    if (!JadeBattleUi_IsOn() || !IsTerrainBg(bgId))
        return;
    for (u32 half = 0; half < 2; half++)
    {
        if (tilemapRows >= half * 32 + 14) // the tilemap reaches this half
            CopyFoePlatformToPlayer(map + half * 32 * 32);
    }
}

// ---- the command stack (step 2) ---------------------------------------------------------------------------------
// Fight, Pokemon, Bag and Run as slanted buttons that run off the right edge, under the player's HP box. They are
// drawn into B_WIN_ACTION_MENU (BG0 action page, cols 21-29, rows 33-39: x 168-240, y 104-160), so they show and
// hide with that page like Emerald's menu did. In Emerald's own colours (G29-f): cream buttons like the HP boxes, dark
// text, a small muted colour tab at the left (Fight red, Pokemon green, Bag yellow, Run blue); the chosen one slides
// 6 px left and gets the bar frame's red rim. BG palette 13: see CMDCOL_*. Up and down move along the stack, round
// from the end to the start.

#define STACK_PAL      13
#define COL_INK        1
#define COL_WHITE      2
#define COL_PILL(i, k) (4 + (i) * 3 + (k)) // k: 0 light, 1 fill, 2 dark
#define PILL_H         13
#define PILL_SLANT     3
#define PILL_SLIDE     6
#define CMD_WIN_X      168  // the window's left edge on screen
#define CMD_WIN_Y      104
#define CMD_PILL_X     176
#define STACK_TOP      108
#define MOVE_STACK_BYTES (13 * 7 * TILE_SIZE_4BPP) // the larger stack window (B_WIN_JADE_MOVES)

static const u8 sCmdColors[4][3] = { // the tabs, by colour slot, 8-bit RGB (G29-a, muted by G29-f)
    {184, 96, 80}, {96, 152, 104}, {192, 160, 80}, {88, 128, 176},
};

enum { // palette 13 for the command stack
    CMDCOL_CLEAR, CMDCOL_INK, CMDCOL_LIGHT, CMDCOL_CREAM, CMDCOL_CREAM_DARK, CMDCOL_TEXT, CMDCOL_RIM, CMDCOL_TAB,
};
#define CMD_TAB_W      4

struct CommandMenu
{
    u8 count;
    u8 cursor[4]; // gActionSelectionCursor of each button, top to bottom
    u8 color[4];  // sCmdColors slot of each button
    const u8 *label[4];
};

static const struct CommandMenu sMenus[] = {
    { // gActionSelectionCursor keeps Emerald's 2x2 numbering: 0 Fight, 1 Bag, 2 Pokemon, 3 Run
        4, {0, 2, 1, 3}, {0, 1, 2, 3},
        {COMPOUND_STRING("Fight"), COMPOUND_STRING("Pokémon"), COMPOUND_STRING("Bag"), COMPOUND_STRING("Run")},
    },
    [1 + SAFARI_ACTIONS_RSE] = {
        4, {0, 1, 2, 3}, {0, 1, 2, 3},
        {COMPOUND_STRING("Ball"), COMPOUND_STRING("Pokéblock"), COMPOUND_STRING("Go Near"), COMPOUND_STRING("Run")},
    },
    [1 + SAFARI_ACTIONS_FRLG] = {
        4, {0, 1, 2, 3}, {0, 1, 2, 3},
        {COMPOUND_STRING("Ball"), COMPOUND_STRING("Bait"), COMPOUND_STRING("Rock"), COMPOUND_STRING("Run")},
    },
    [1 + SAFARI_ACTIONS_JADE_PARK] = { // the park's menu has one row: Ball and Run
        2, {0, 1}, {0, 3}, {COMPOUND_STRING("Ball"), COMPOUND_STRING("Run")},
    },
};

static u8 sCmdCursor;

static const struct CommandMenu *GetMenu(void)
{
    if (HasAnyBattleFlags(BATTLE_TYPE_SAFARI))
        return &sMenus[1 + GetSafariActions()];
    return &sMenus[0];
}

static u16 Rgb8(u32 r, u32 g, u32 b)
{
    return RGB(min(r, 255u) >> 3, min(g, 255u) >> 3, min(b, 255u) >> 3);
}

// The three shades of one button: the fill is the colour (chosen) or 78% of it, the light row is the fill a third of
// the way to white, the dark shade 65% of the fill.
// The move stack's type colours are muted to Gen 3 tones (G29-f): 40% of the way to their grey, then 88% as bright.
static void SetPillShades(u16 *pal, u32 pill, const u8 *rgb, bool32 chosen)
{
    u32 k = chosen ? 100 : 78, c, fill[3];
    u32 grey = (rgb[0] * 30 + rgb[1] * 59 + rgb[2] * 11) / 100;

    for (c = 0; c < 3; c++)
        fill[c] = (rgb[c] * 60 + grey * 40) / 100 * 88 / 100 * k / 100;
    pal[COL_PILL(pill, 0)] = Rgb8(fill[0] + (255 - fill[0]) * 35 / 100, fill[1] + (255 - fill[1]) * 35 / 100,
                                  fill[2] + (255 - fill[2]) * 35 / 100);
    pal[COL_PILL(pill, 1)] = Rgb8(fill[0], fill[1], fill[2]);
    pal[COL_PILL(pill, 2)] = Rgb8(fill[0] * 65 / 100, fill[1] * 65 / 100, fill[2] * 65 / 100);
}

static void SetStackBaseColors(u16 *pal)
{
    pal[0] = 0;
    pal[COL_INK] = Rgb8(74, 65, 82); // the bar frame's dark edge, so the buttons and the bar match
    pal[COL_WHITE] = Rgb8(255, 255, 255);
    pal[3] = Rgb8(248, 112, 88); // low PP (the move stack)
}

// One button in a window: x, y its top-left inside the window, running to the window's right edge.
// Project Jade (S-12): one pixel row of a window filled 8 pixels (a 4bpp word) at a time, clipped like
// FillWindowPixelRect. The buttons are drawn a row at a time; through FillWindowPixelRect each pixel cost ~40 cycles
// and drawing a stack dropped several frames.
static void FillPixelRow(u32 windowId, s32 x, s32 y, s32 width, u32 color)
{
    u32 widthTiles = gWindows[windowId].window.width;
    s32 x1 = x + width, maxX = widthTiles * 8;
    u32 *row, fill = (color & 0xF) * 0x11111111;

    if (x < 0)
        x = 0;
    if (x1 > maxX)
        x1 = maxX;
    if (x >= x1 || y < 0 || y >= gWindows[windowId].window.height * 8)
        return;
    row = (u32 *)gWindows[windowId].tileData + (y / 8) * widthTiles * 8 + (y % 8);
    for (s32 c = x / 8; c * 8 < x1; c++)
    {
        s32 from = c * 8 > x ? 0 : x - c * 8, to = (c + 1) * 8 < x1 ? 8 : x1 - c * 8;
        u32 mask = (to - from == 8) ? 0xFFFFFFFF : (((1u << ((to - from) * 4)) - 1) << (from * 4));
        row[c * 8] = (row[c * 8] & ~mask) | (fill & mask);
    }
}

static void DrawPill(u32 windowId, u32 winWidth, s32 x, s32 y, u32 pill, bool32 chosen)
{
    s32 r;

    for (r = 0; r < PILL_H; r++)
    {
        s32 left = x + PILL_SLANT * (PILL_H - 1 - r) / (PILL_H - 1);
        u32 col;

        if (r == 0 || r == PILL_H - 1)
        {
            FillPixelRow(windowId, left, y + r, winWidth - left, COL_INK);
            continue;
        }
        col = r == 1 ? COL_PILL(pill, 0) : r >= PILL_H - 3 ? COL_PILL(pill, 2) : COL_PILL(pill, 1);
        FillPixelRow(windowId, left, y + r, 1, COL_INK);
        FillPixelRow(windowId, left + 1, y + r, winWidth - left - 1, col);
        if (chosen)
            FillPixelRow(windowId, left + 1, y + r, r == 1 ? winWidth - left - 1 : 1, COL_WHITE);
    }
}

// A command button: cream with the HP boxes' dark outline, its colour tab at the left; the chosen one has a red rim.
static void DrawCommandPill(u32 windowId, u32 winWidth, s32 x, s32 y, u32 tab, bool32 chosen)
{
    s32 r;

    for (r = 0; r < PILL_H; r++)
    {
        s32 left = x + PILL_SLANT * (PILL_H - 1 - r) / (PILL_H - 1);
        u32 col;

        if (r == 0 || r == PILL_H - 1)
        {
            FillPixelRow(windowId, left, y + r, winWidth - left, CMDCOL_INK);
            continue;
        }
        col = r == 1 ? CMDCOL_LIGHT : r >= PILL_H - 3 ? CMDCOL_CREAM_DARK : CMDCOL_CREAM;
        if (chosen && (r == 1 || r == PILL_H - 2))
            col = CMDCOL_RIM;
        FillPixelRow(windowId, left, y + r, 1, CMDCOL_INK);
        FillPixelRow(windowId, left + 1, y + r, winWidth - left - 1, col);
        FillPixelRow(windowId, left + 1, y + r, CMD_TAB_W, CMDCOL_TAB + tab);
        if (chosen)
            FillPixelRow(windowId, left + 1, y + r, 1, CMDCOL_RIM);
    }
}

static void PrintOnPill(u32 windowId, u32 fontId, s32 x, s32 y, u32 pill, const u8 *str)
{
    u8 colors[3] = {TEXT_COLOR_TRANSPARENT, COL_WHITE, COL_PILL(pill, 2)};

    AddTextPrinterParameterized4(windowId, fontId, x, y, 0, 0, colors, TEXT_SKIP_DRAW, str);
}

// ---- the slide in (step 5) ---------------------------------------------------------------------------------------
// When a stack appears its buttons slide in from the right, one after another, easing to a stop. The finished stack is
// drawn into the window as usual, kept in sSlideCache, and every frame Task_SlideStack copies each button's band of it
// back into the window further left. A redraw while it slides (the cursor moved) updates the cache. One stack slides
// at a time; the cache is freed when it ends (or kept for the next one if the task was cut short).

#define SLIDE_FRAMES   8
#define SLIDE_STAGGER  2
#define SLIDE_DIST     72
#define SLIDE_END      (SLIDE_FRAMES + 3 * SLIDE_STAGGER)

static u8 *sSlideCache;
static u8 sSlideWindow; // only meaningful while Task_SlideStack runs (RAM data starts zeroed)
static u8 sSlideFrame;

static void Task_SlideStack(u8 taskId);

static u32 WindowBytes(u32 windowId)
{
    return gWindows[windowId].window.width * gWindows[windowId].window.height * TILE_SIZE_4BPP;
}

// Project Jade (S-12): pixel rows [y0, y1) of the cached stack moved right by off pixels into the window (the pixels
// left of off stay as cleared), a word at a time. The per-pixel blit took 2-3 frames a frame: the 14-frame slide ran
// at a third of the speed.
static void ShiftRowsRight(u32 y0, u32 y1, u32 off)
{
    u32 widthTiles = gWindows[sSlideWindow].window.width;
    u32 q = off / 8, s = (off % 8) * 4;

    for (u32 y = y0; y < y1; y++)
    {
        u32 base = (y / 8) * widthTiles * 8 + (y % 8);
        const u32 *src = (const u32 *)sSlideCache + base;
        u32 *dst = (u32 *)gWindows[sSlideWindow].tileData + base;

        for (u32 c = q; c < widthTiles; c++)
        {
            u32 word = src[(c - q) * 8] << s;
            if (s != 0 && c > q)
                word |= src[(c - q - 1) * 8] >> (32 - s);
            dst[c * 8] = word;
        }
    }
}

static void ComposeSlide(void)
{
    u32 w = gWindows[sSlideWindow].window.width * 8, h = gWindows[sSlideWindow].window.height * 8;
    u32 row;

    FillWindowPixelBuffer(sSlideWindow, PIXEL_FILL(0));
    for (row = 0; row < 4; row++)
    {
        s32 t = sSlideFrame - (s32)row * SLIDE_STAGGER, left;
        u32 y = STACK_TOP - CMD_WIN_Y + row * PILL_H, off;

        t = t < 0 ? 0 : t > SLIDE_FRAMES ? SLIDE_FRAMES : t;
        left = SLIDE_FRAMES - t;
        off = SLIDE_DIST * left * left / (SLIDE_FRAMES * SLIDE_FRAMES); // eases to a stop
        if (off < w)
            ShiftRowsRight(y, y + PILL_H > h ? h : y + PILL_H, off);
    }
    CopyWindowToVram(sSlideWindow, COPYWIN_GFX);
}

static bool32 IsSliding(u32 windowId)
{
    return sSlideWindow == windowId && FuncIsActiveTask(Task_SlideStack);
}

// After a stack is drawn into its window: start it sliding in, or (already sliding) take the new picture.
// FALSE when it neither slides nor is sliding: the caller copies the window to VRAM as usual.
static bool32 TrySlide(u32 windowId, bool32 start)
{
    if (!IsSliding(windowId))
    {
        if (!start || gTestRunnerEnabled)
            return FALSE;
        if (FuncIsActiveTask(Task_SlideStack))
            DestroyTask(FindTaskIdByFunc(Task_SlideStack)); // the other stack's page is gone: it needs no last frame
        if (sSlideCache == NULL)
            sSlideCache = Alloc(MOVE_STACK_BYTES);
        if (sSlideCache == NULL)
            return FALSE;
        sSlideWindow = windowId;
        sSlideFrame = 0;
        CreateTask(Task_SlideStack, 3);
    }
    memcpy(sSlideCache, gWindows[windowId].tileData, WindowBytes(windowId));
    ComposeSlide();
    return TRUE;
}

static void Task_SlideStack(u8 taskId)
{
    if (++sSlideFrame < SLIDE_END)
    {
        ComposeSlide();
        return;
    }
    memcpy(gWindows[sSlideWindow].tileData, sSlideCache, WindowBytes(sSlideWindow));
    CopyWindowToVram(sSlideWindow, COPYWIN_GFX);
    Free(sSlideCache);
    sSlideCache = NULL;
    sSlideWindow = 0;
    DestroyTask(taskId);
}

bool32 JadeBattleUi_DrawsCommands(void)
{
    return JadeBattleUi_IsOn() && gBattleScripting.windowsType == B_WIN_TYPE_NORMAL;
}

static void DrawCommands(bool32 slideIn)
{
    const struct CommandMenu *menu = GetMenu();
    u32 winWidth = gWindows[B_WIN_ACTION_MENU].window.width * 8;
    u16 pal[16];
    u32 row;

    static const u8 sCmdText[3] = {TEXT_COLOR_TRANSPARENT, CMDCOL_TEXT, CMDCOL_CREAM_DARK};

    memset(pal, 0, sizeof(pal));
    pal[CMDCOL_INK] = Rgb8(49, 74, 65);         // the HP boxes' outline
    pal[CMDCOL_LIGHT] = Rgb8(255, 255, 255);
    pal[CMDCOL_CREAM] = Rgb8(255, 255, 222);    // the HP boxes' cream and its shade
    pal[CMDCOL_CREAM_DARK] = Rgb8(222, 213, 180);
    pal[CMDCOL_TEXT] = Rgb8(65, 65, 65);
    pal[CMDCOL_RIM] = Rgb8(213, 74, 57);        // the bar frame's red
    for (row = 0; row < ARRAY_COUNT(sCmdColors); row++)
        pal[CMDCOL_TAB + row] = Rgb8(sCmdColors[row][0], sCmdColors[row][1], sCmdColors[row][2]);
    FillWindowPixelBuffer(B_WIN_ACTION_MENU, PIXEL_FILL(0));
    for (row = 0; row < menu->count; row++) // a shorter menu sits at the bottom
    {
        bool32 chosen = menu->cursor[row] == sCmdCursor;
        s32 x = CMD_PILL_X - CMD_WIN_X - (chosen ? PILL_SLIDE : 0);
        s32 y = STACK_TOP - CMD_WIN_Y + (4 - menu->count + row) * PILL_H;

        DrawCommandPill(B_WIN_ACTION_MENU, winWidth, x, y, menu->color[row], chosen);
        AddTextPrinterParameterized4(B_WIN_ACTION_MENU, FONT_SMALL, x + PILL_SLANT + CMD_TAB_W + 5, y, 0, 0, sCmdText,
                                     TEXT_SKIP_DRAW, menu->label[row]);
    }
    LoadPalette(pal, BG_PLTT_ID(STACK_PAL), PLTT_SIZE_4BPP);
    PutWindowTilemap(B_WIN_ACTION_MENU);
    CopyWindowToVram(B_WIN_ACTION_MENU, COPYWIN_MAP);
    if (!TrySlide(B_WIN_ACTION_MENU, slideIn))
        CopyWindowToVram(B_WIN_ACTION_MENU, COPYWIN_GFX);
}

void JadeBattleUi_DrawCommands(void) // the menu is printed: it slides in
{
    DrawCommands(TRUE);
}

void JadeBattleUi_SetCommandCursor(u32 cursor)
{
    sCmdCursor = cursor;
    DrawCommands(FALSE);
}

u32 JadeBattleUi_NextCommandCursor(u32 cursor, bool32 up)
{
    const struct CommandMenu *menu = GetMenu();
    u32 row;

    for (row = 0; row < menu->count - 1u && menu->cursor[row] != cursor; row++)
        ;
    return menu->cursor[(row + (up ? menu->count - 1 : 1)) % menu->count];
}

u32 JadeBattleUi_NextMoveCursor(u32 cursor, u32 count, bool32 up)
{
    if (count <= 1)
        return 0;
    return (cursor + (up ? count - 1 : 1)) % count;
}

bool32 JadeBattleUi_ActionDpad(u8 *cursor)
{
    if (!JadeBattleUi_DrawsCommands() || !JOY_NEW(DPAD_ANY))
        return FALSE;
    if (!JOY_NEW(DPAD_UP | DPAD_DOWN))
        return TRUE; // left and right do nothing in a stack
    *cursor = JadeBattleUi_NextCommandCursor(*cursor, JOY_NEW(DPAD_UP));
    PlaySE(SE_SELECT);
    JadeBattleUi_SetCommandCursor(*cursor);
    return TRUE;
}

// ---- the move stack and the move's info (step 3) ----------------------------------------------------------------
// The moves as buttons in their types' colours (name and PP) at x 142-240, the chosen one 6 px further left, in
// B_WIN_JADE_MOVES (cols 17-29, rows 53-59 of the move page, palette 14: the command stack's layout). The bar on that
// page is B_WIN_JADE_MOVE_BAR (cols 0-16, palette 0): one of four pictures from jade_move_bar.png, the bar with a
// speech-bubble tail to the chosen move's row (jade/tools/battleui_gfx.py), and on it the move's category and power
// and how well it works on the foe (or its accuracy).

#define MOVE_PAL        14
#define MOVE_WIN_X      136
#define MOVE_PILL_X     142
#define MOVE_BAR_TILES  (17 * 7)
#define MOVE_BAR_TRIPLE_TOP 8 // jade_move_bar.png's picture for a triple battle's top row
#define TIP_X           136   // the first column of the move window: the tail's point meets the chosen button there
#define COL_GOOD        8     // palette 0's unused colour 8: "Super effective" (set here)

extern const u32 gJadeMoveBarGfx[];

static struct JadeMoveButton sBarChosen; // what the move page's bar shows, kept for a redraw when its mode changes
static u8 sBarRow;
static u8 sBarEffectiveness;
static bool8 sBarKnown;
static u8 sBarMode;

static void RedrawMoveBar(void);

static const u8 sTypeColors[NUMBER_OF_MON_TYPES][3] = { // the move info panel's type colours (jade_move_info.c)
    [TYPE_NONE] = {104, 160, 144},   [TYPE_NORMAL] = {168, 168, 120}, [TYPE_FIGHTING] = {192, 48, 40},
    [TYPE_FLYING] = {168, 144, 240}, [TYPE_POISON] = {160, 64, 160},  [TYPE_GROUND] = {224, 192, 104},
    [TYPE_ROCK] = {184, 160, 56},    [TYPE_BUG] = {168, 184, 32},     [TYPE_GHOST] = {112, 88, 152},
    [TYPE_STEEL] = {184, 184, 208},  [TYPE_MYSTERY] = {104, 160, 144}, [TYPE_FIRE] = {240, 128, 48},
    [TYPE_WATER] = {104, 144, 240},  [TYPE_GRASS] = {120, 200, 80},   [TYPE_ELECTRIC] = {248, 208, 48},
    [TYPE_PSYCHIC] = {248, 88, 136}, [TYPE_ICE] = {152, 216, 216},    [TYPE_DRAGON] = {112, 56, 248},
    [TYPE_DARK] = {112, 88, 72},     [TYPE_FAIRY] = {238, 153, 172},  [TYPE_STELLAR] = {64, 176, 216},
};

static void DrawMoveInfo(const struct JadeMoveButton *chosen, u32 screenRow, u32 effectiveness)
{
    static const u8 sInfoWhite[3] = {TEXT_COLOR_TRANSPARENT, 1, 6};
    static const u8 sInfoGood[3] = {TEXT_COLOR_TRANSPARENT, COL_GOOD, 6};
    static const u8 sInfoDim[3] = {TEXT_COLOR_TRANSPARENT, 7, 6};
    u8 *buf = gWindows[B_WIN_JADE_MOVE_BAR].tileData;
    u8 line[40], *end;
    const u8 *second;
    const u8 *color2 = sInfoWhite;
    enum Move move = chosen->move;
    u32 power = GetMovePower(move), accuracy = GetMoveAccuracy(move);
    u16 good = Rgb8(255, 236, 96);

    LoadPalette(&good, BG_PLTT_ID(0) + COL_GOOD, PLTT_SIZEOF(1));
    // Picture 8: a triple battle's top row has a shorter tail, which hides less of the player's right Pokemon
    // (goal 29 step 4, user 2026-12-30).
    memcpy(buf, (const u8 *)gJadeMoveBarGfx + (screenRow == 0 && IsTripleBattle() ? MOVE_BAR_TRIPLE_TOP : screenRow)
                                              * MOVE_BAR_TILES * TILE_SIZE_4BPP, MOVE_BAR_TILES * TILE_SIZE_4BPP);

    switch (GetMoveCategory(move))
    {
    case DAMAGE_CATEGORY_PHYSICAL:
        end = StringCopy(line, COMPOUND_STRING("Physical"));
        break;
    case DAMAGE_CATEGORY_SPECIAL:
        end = StringCopy(line, COMPOUND_STRING("Special"));
        break;
    default:
        end = StringCopy(line, COMPOUND_STRING("Status"));
        break;
    }
    if (GetMoveCategory(move) != DAMAGE_CATEGORY_STATUS)
    {
        end = StringCopy(end, COMPOUND_STRING(" · "));
        if (power > 1)
            ConvertIntToDecimalStringN(end, power, STR_CONV_MODE_LEFT_ALIGN, 3);
        else
            StringCopy(end, COMPOUND_STRING("--"));
    }

    switch (effectiveness)
    {
    case EFFECTIVENESS_EXTREMELY_EFFECTIVE:
        second = COMPOUND_STRING("Extremely effective"), color2 = sInfoGood;
        break;
    case EFFECTIVENESS_SUPER_EFFECTIVE:
        second = COMPOUND_STRING("Super effective"), color2 = sInfoGood;
        break;
    case EFFECTIVENESS_NORMAL:
        second = COMPOUND_STRING("Effective");
        break;
    case EFFECTIVENESS_NOT_VERY_EFFECTIVE:
        second = COMPOUND_STRING("Not very effective"), color2 = sInfoDim;
        break;
    case EFFECTIVENESS_MOSTLY_INEFFECTIVE:
        second = COMPOUND_STRING("Mostly ineffective"), color2 = sInfoDim;
        break;
    case EFFECTIVENESS_NO_EFFECT:
        second = COMPOUND_STRING("No effect"), color2 = sInfoDim;
        break;
    default: // not known yet, or a status move: its accuracy
        if (accuracy == 0)
        {
            second = COMPOUND_STRING("Never misses");
        }
        else
        {
            end = StringCopy(gStringVar4, COMPOUND_STRING("Accuracy "));
            end = ConvertIntToDecimalStringN(end, accuracy, STR_CONV_MODE_LEFT_ALIGN, 3);
            StringCopy(end, COMPOUND_STRING("%"));
            second = gStringVar4;
        }
        break;
    }
    // Text as on the message bar (y 129 and 145): the window starts at y 104
    AddTextPrinterParameterized4(B_WIN_JADE_MOVE_BAR, FONT_NORMAL, 6, 25, 0, 0, sInfoWhite, TEXT_SKIP_DRAW, line);
    AddTextPrinterParameterized4(B_WIN_JADE_MOVE_BAR, GetFontIdToFit(second, FONT_NORMAL, 0, 104), 6, 41, 0, 0,
                                 color2, TEXT_SKIP_DRAW, second);
    PutWindowTilemap(B_WIN_JADE_MOVE_BAR);
    CopyWindowToVram(B_WIN_JADE_MOVE_BAR, COPYWIN_FULL);
}

void JadeBattleUi_DrawMoves(const struct JadeMoveButton *buttons, u32 count, u32 cursor, u32 effectiveness, bool32 slideIn)
{
    u32 winWidth = gWindows[B_WIN_JADE_MOVES].window.width * 8;
    u16 pal[16];
    u32 i, chosenRow = 3;

    if (count == 0 || count > MAX_MON_MOVES)
        return;
    SetStackBaseColors(pal);
    FillWindowPixelBuffer(B_WIN_JADE_MOVES, PIXEL_FILL(0));
    for (i = 0; i < count; i++)
    {
        const struct JadeMoveButton *b = &buttons[i];
        bool32 chosen = i == cursor;
        u32 row = MAX_MON_MOVES - count + i; // fewer moves sit at the bottom
        s32 x = MOVE_PILL_X - MOVE_WIN_X - (chosen ? PILL_SLIDE : 0);
        s32 y = STACK_TOP - CMD_WIN_Y + row * PILL_H;
        u8 ppColors[3] = {TEXT_COLOR_TRANSPARENT, COL_WHITE, COL_PILL(i, 2)};
        u8 pp[8], *end;
        u32 font;

        if (chosen)
            chosenRow = row;
        SetPillShades(pal, i, sTypeColors[b->type < NUMBER_OF_MON_TYPES ? b->type : TYPE_NONE], chosen);
        DrawPill(B_WIN_JADE_MOVES, winWidth, x, y, i, chosen);
        if (chosen) // the tail's point (the bar picture ends one pixel short of the button)
            FillWindowPixelRect(B_WIN_JADE_MOVES, COL_INK, TIP_X - MOVE_WIN_X, y + PILL_H / 2, 1, 1);
        if (!b->hidePp)
        {
            end = ConvertIntToDecimalStringN(pp, b->pp, STR_CONV_MODE_LEFT_ALIGN, 2);
            *end++ = CHAR_SLASH;
            ConvertIntToDecimalStringN(end, b->maxPp, STR_CONV_MODE_LEFT_ALIGN, 2);
            if (b->pp * 4 <= b->maxPp)
                ppColors[1] = 3; // a quarter left or less
            AddTextPrinterParameterized4(B_WIN_JADE_MOVES, FONT_SMALL, winWidth - 3 - GetStringWidth(FONT_SMALL, pp, 0),
                                         y, 0, 0, ppColors, TEXT_SKIP_DRAW, pp);
        }
        font = GetFontIdToFit(b->name, FONT_SMALL, 0, winWidth - 3 - 24 - (x + PILL_SLANT + 5));
        PrintOnPill(B_WIN_JADE_MOVES, font, x + PILL_SLANT + 5, y, i, b->name);
    }
    LoadPalette(pal, BG_PLTT_ID(MOVE_PAL), PLTT_SIZE_4BPP);
    PutWindowTilemap(B_WIN_JADE_MOVES);
    CopyWindowToVram(B_WIN_JADE_MOVES, COPYWIN_MAP);
    if (!TrySlide(B_WIN_JADE_MOVES, slideIn))
        CopyWindowToVram(B_WIN_JADE_MOVES, COPYWIN_GFX);
    sBarChosen = buttons[cursor < count ? cursor : 0];
    sBarRow = chosenRow;
    sBarEffectiveness = effectiveness;
    sBarKnown = TRUE;
    if (slideIn && !JadeMoveInfo_IsOpen())
        sBarMode = JADE_MOVE_BAR_CLOSED;
    RedrawMoveBar();
}

// The bar as its mode says: closed with the chosen move's info, nothing (the open bar slides), or the open bar's tail
static void RedrawMoveBar(void)
{
    u8 *buf = gWindows[B_WIN_JADE_MOVE_BAR].tileData;

    switch (sBarMode)
    {
    case JADE_MOVE_BAR_CLOSED:
        if (sBarKnown)
            DrawMoveInfo(&sBarChosen, sBarRow, sBarEffectiveness);
        return;
    case JADE_MOVE_BAR_HIDDEN:
        FillWindowPixelBuffer(B_WIN_JADE_MOVE_BAR, PIXEL_FILL(0));
        break;
    case JADE_MOVE_BAR_OPEN:
        memcpy(buf, (const u8 *)gJadeMoveBarGfx + (4 + sBarRow) * MOVE_BAR_TILES * TILE_SIZE_4BPP, MOVE_BAR_TILES * TILE_SIZE_4BPP);
        break;
    }
    PutWindowTilemap(B_WIN_JADE_MOVE_BAR);
    CopyWindowToVram(B_WIN_JADE_MOVE_BAR, COPYWIN_FULL);
}

void JadeBattleUi_SetMoveBarMode(enum JadeMoveBarMode mode)
{
    sBarMode = mode;
    if (JadeBattleUi_IsOn())
        RedrawMoveBar();
}
