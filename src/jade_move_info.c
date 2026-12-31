#include "global.h"
#include "battle.h"
#include "battle_ai_util.h"
#include "battle_controllers.h"
#include "battle_dynamax.h"
#include "battle_gimmick.h"
#include "battle_info.h"
#include "battle_interface.h"
#include "battle_main.h"
#include "battle_util.h"
#include "bg.h"
#include "gpu_regs.h"
#include "jade_battle_ui.h"
#include "jade_move_info.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "random.h"
#include "sprite.h"
#include "task.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "constants/battle_move_effects.h"
#include "constants/characters.h"
#include "constants/rgb.h"

// Jade: the move info panel (L in the FIGHT menu, G21-h; flow 95 §7). It spans the screen's width between the
// foes' HP boxes and the move list (tile rows 7..13), its background on BG2 at 70% opacity over the battle (alpha
// blend 11/16 over 5/16), the player's HP boxes (sprites, priority 1) on top of it at the right. The move's details
// take the left part, on a BG0 window (solid text): name on a band in the type's colour, contact or target and the
// category icon; power (base -> after the user's own boosts) and accuracy; then for a damaging move a row per foe
// with its HP bar after the hit and the damage as a share of its max HP from the game's own damage formula (the
// AI's dry run: real stats, a foe's ability or item the battle has not shown is left out, the name dim with a ?),
// for a status move what it changes (stat stages, Skill Swap), else the description's first lines.

#define PANEL_TILE_TOP      7      // screen tile rows 7..13 (y 56..111)
#define PANEL_TILE_ROWS     7
#define PANEL_TILE_COLS     30
#define PANEL_PAL           12     // BG palette 12: free in battle (0-1 textbox, 2-4 terrain, 5 text, 6 banners, 7 menus, 8-11 battlers)
#define PANEL_BG2_TILE      0x1F0  // BG2 (charBase 1) tiles 0x1F0..0x1F8 = VRAM 0x7E00..: past every battle window's tiles (< 0x7B80)
#define PANEL_BG2_MAP       30     // BG2's own map base in battle
#define TEXT_WIN_TILE_W     16     // x 0..127: the player's HP boxes start at x 128
#define TEXT_WIN_BG0_TOP    47     // BG0 row shown at screen row 7 in the FIGHT menu (BG0 scrolled by 40 rows)
#define TEXT_WIN_BASE_BLOCK 0x350  // the expansion's description box's tiles, unused now

// Goal 29 (flow 95 §12, G29-e): with the Sword/Shield-style menus the panel is the move page's bar opened upward
// instead: the same details on the bar's teal, in its frame (x 0-123, from y BAR_OPEN_TOP), on BG2 so it can slide
// up out of the closed bar and back down (BG2's scroll); the tail to the chosen move is drawn on BG0 by
// jade_battle_ui.c once it is open. "Bar mode" is JadeBattleUi_IsOn(); the Battle Arena keeps the panel.
#define BAR_OPEN_TOP        98     // jade/tools/battleui_gfx.py OPEN_TOP
#define BAR_CLOSED_TOP      124    // the closed bar's frame
#define BAR_W               124    // x 0-123
#define BAR_MAP_ROW         20     // BG2 map rows 20-27 hold the bar (map y 160): scroll = 160 - top
#define BAR_WIN_ROWS        8
#define BAR_BG2_TILE        0xF0   // BG2 tiles 0xF0-0x16F = VRAM 0x5E00-0x6DFF: BG0's tiles 0x2F0-0x36F, the move names'
                                   // and the old description box's, which the move stack's battles never show
#define BAR_BLANK_TILE      0x1F0  // a blank BG2 tile (the panel's 9-slice place, unused in bar mode) for the rest of BG2
#define CLOSE_FADE_STEPS    6      // frames the closed bar takes to fade in over the details when it closes
#define BAR_PAD_Y           5      // the details start under the frame (4 px) and a pixel of teal
#define IsBarMode()         JadeBattleUi_IsOn()

#define RIGHT_EDGE          (IsBarMode() ? 117 : 125) // the details' right edge in the window
#define ROW_Y(i)            (29 + (i) * 12)
// A damage row is two lines (user, 2026-12-30: "the x hits and A-B (hp range) are too close together and hard to read,
// can you move the hp range below the damage bar?"): the bar, the range under it; the name and the hits beside, centred.
// A row is 13 px: the bar (4 px), a pixel, the range (7 px and its shadow). Two rows at most (doubles), from under the
// Power row's shadow to the screen's bottom (window y 30-56); the Arena's old panel has one row (singles only).
#define DMG_ROW_Y(i)        (30 + (i) * 14)
#define DMG_BAR_H           4
#define ROW_NAME_W          40
#define BAR_X               50     // 3 px after the name column (6-46): a long name ran into the range under the bar
#define HPBAR_W             30
#define CATEGORY_ICON_X     (RIGHT_EDGE - 16)

enum
{
    COL_CLEAR, COL_WHITE, COL_BLACK, COL_GOLD, COL_DIM, COL_LABEL, COL_UP, COL_BAND_LIGHT,
    COL_BAND_DARK, COL_INK, COL_RIM, COL_HP_GREEN, COL_HP_YELLOW, COL_HP_RED, COL_BAR_EMPTY, COL_DOWN,
};

static const u16 sPanelPalette[16] =
{
    [COL_CLEAR] = RGB(0, 0, 0),         [COL_WHITE] = RGB(31, 31, 31),     [COL_BLACK] = RGB(2, 2, 3),
    [COL_GOLD] = RGB(31, 27, 14),       [COL_DIM] = RGB(19, 19, 21),       [COL_LABEL] = RGB(26, 26, 25),
    [COL_UP] = RGB(21, 29, 31),         [COL_BAND_LIGHT] = RGB(29, 10, 17), [COL_BAND_DARK] = RGB(21, 6, 12),
    [COL_INK] = RGB(5, 5, 7),           [COL_RIM] = RGB(13, 17, 20),       [COL_HP_GREEN] = RGB(11, 26, 16),
    [COL_HP_YELLOW] = RGB(31, 26, 7),   [COL_HP_RED] = RGB(29, 9, 7),      [COL_BAR_EMPTY] = RGB(8, 8, 9),
    [COL_DOWN] = RGB(31, 23, 22),
};

// Bar mode (goal 29): the same slots on the bar's teal, in the Emerald frame's colours. The frame's red is the HP red.
static const u16 sBarPalette[16] =
{
    [COL_CLEAR] = RGB(0, 0, 0),         [COL_WHITE] = RGB(31, 31, 31),     [COL_BLACK] = RGB(9, 8, 10),   // frame's dark edge
    [COL_GOLD] = RGB(31, 29, 12),       [COL_DIM] = RGB(26, 25, 26),       [COL_LABEL] = RGB(28, 28, 27),
    [COL_UP] = RGB(21, 29, 31),         [COL_BAND_LIGHT] = RGB(29, 10, 17), [COL_BAND_DARK] = RGB(21, 6, 12),
    [COL_INK] = RGB(13, 20, 20),        [COL_RIM] = RGB(16, 17, 17),       [COL_HP_GREEN] = RGB(11, 26, 16), // teal, grey
    [COL_HP_YELLOW] = RGB(31, 26, 7),   [COL_HP_RED] = RGB(26, 9, 7),      [COL_BAR_EMPTY] = RGB(8, 8, 9),
    [COL_DOWN] = RGB(31, 23, 22),
};

// The header band per type: the type's colour as its top line, a darker shade under the name
#define BAND(r, g, b) {RGB((r) >> 3, (g) >> 3, (b) >> 3), RGB(((r) * 3 / 5) >> 3, ((g) * 3 / 5) >> 3, ((b) * 3 / 5) >> 3)}
static const u16 sTypeBand[NUMBER_OF_MON_TYPES][2] =
{
    [TYPE_NONE] = BAND(104, 160, 144),     [TYPE_NORMAL] = BAND(168, 168, 120),  [TYPE_FIGHTING] = BAND(192, 48, 40),
    [TYPE_FLYING] = BAND(168, 144, 240),   [TYPE_POISON] = BAND(160, 64, 160),   [TYPE_GROUND] = BAND(224, 192, 104),
    [TYPE_ROCK] = BAND(184, 160, 56),      [TYPE_BUG] = BAND(168, 184, 32),      [TYPE_GHOST] = BAND(112, 88, 152),
    [TYPE_STEEL] = BAND(184, 184, 208),    [TYPE_MYSTERY] = BAND(104, 160, 144), [TYPE_FIRE] = BAND(240, 128, 48),
    [TYPE_WATER] = BAND(104, 144, 240),    [TYPE_GRASS] = BAND(120, 200, 80),    [TYPE_ELECTRIC] = BAND(248, 208, 48),
    [TYPE_PSYCHIC] = BAND(248, 88, 136),   [TYPE_ICE] = BAND(152, 216, 216),     [TYPE_DRAGON] = BAND(112, 56, 248),
    [TYPE_DARK] = BAND(112, 88, 72),       [TYPE_FAIRY] = BAND(238, 153, 172),   [TYPE_STELLAR] = BAND(64, 176, 216),
};
#undef BAND

static const u8 sColor_White[] = {COL_CLEAR, COL_WHITE, COL_BLACK};
static const u8 sColor_Gold[] = {COL_CLEAR, COL_GOLD, COL_BLACK};
static const u8 sColor_Dim[] = {COL_CLEAR, COL_DIM, COL_BLACK};
static const u8 sColor_Label[] = {COL_CLEAR, COL_LABEL, COL_BLACK};
static const u8 sColor_Up[] = {COL_CLEAR, COL_UP, COL_BLACK};
static const u8 sColor_Down[] = {COL_CLEAR, COL_DOWN, COL_BLACK};
static const u8 sColor_AccLow[] = {COL_CLEAR, COL_HP_YELLOW, COL_BLACK};
static const u8 sColor_AccHigh[] = {COL_CLEAR, COL_HP_GREEN, COL_BLACK};

static const u8 *const sStatNames[NUM_BATTLE_STATS] =
{
    [STAT_ATK] = COMPOUND_STRING("Attack"),    [STAT_DEF] = COMPOUND_STRING("Defense"),
    [STAT_SPEED] = COMPOUND_STRING("Speed"),   [STAT_SPATK] = COMPOUND_STRING("Sp. Atk"),
    [STAT_SPDEF] = COMPOUND_STRING("Sp. Def"), [STAT_ACC] = COMPOUND_STRING("Accuracy"),
    [STAT_EVASION] = COMPOUND_STRING("Evasion"),
};
static const u8 *const sShortStatNames[NUM_BATTLE_STATS] =
{
    [STAT_ATK] = COMPOUND_STRING("Atk"), [STAT_DEF] = COMPOUND_STRING("Def"), [STAT_SPEED] = COMPOUND_STRING("Spe"),
    [STAT_SPATK] = COMPOUND_STRING("SpA"), [STAT_SPDEF] = COMPOUND_STRING("SpD"), [STAT_ACC] = COMPOUND_STRING("Acc"),
    [STAT_EVASION] = COMPOUND_STRING("Eva"),
};

static const struct WindowTemplate sTextWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 0,
    .tilemapTop = TEXT_WIN_BG0_TOP,
    .width = TEXT_WIN_TILE_W,
    .height = PANEL_TILE_ROWS,
    .paletteNum = PANEL_PAL,
    .baseBlock = TEXT_WIN_BASE_BLOCK,
};

// The bar's details are drawn in a BG0 window that is never put on BG0 (BG2's tilemap buffer is the battle
// animations'): its pixels are copied to BG2's tiles by CopyBarToVram, and OpenBar writes BG2's map itself
static const struct WindowTemplate sBarWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 0,
    .tilemapTop = 0,
    .width = BAR_W / 8 + 1,      // 16 tiles: x 124-127 stay clear
    .height = BAR_WIN_ROWS,
    .paletteNum = PANEL_PAL,
    .baseBlock = TEXT_WIN_BASE_BLOCK, // never copied there
};

struct MoveInfoPanel
{
    u16 savedMap[32 * 32]; // BG2's map: the rows the panel covers, or all of it for the bar
    u16 bldcnt, bldalpha, winin, winout, bg2cnt, dispcnt;
    u16 bg2x, bg2y;
    u8 windowId;
    u8 focus;   // the target the cursor is on while choosing one, else MAX_BATTLERS_COUNT
    bool8 promptHidden;
    s16 barTop;     // bar mode: where the bar's top is now, and where it slides to
    s16 barTarget;
    u8 barPending;    // bar mode: BAR_WAIT_* while BG2 is being switched over to the bar (EnableBar, Task_SlideBar)
    u8 closeStep;     // bar mode: frames since it reached the closed bar's place (Task_SlideBar)
    u32 waitFrame;    // bar mode: gMain.vblankCounter1 when BG2 was switched off
};

// Bar mode's way onto BG2. The battle keeps BG2 on in trainer battles (its VS and level-up banners, 512 px wide), and
// its map is written straight to VRAM while BG2CNT and the scroll change only at the next vblank: written while BG2
// showed, one frame drew the new map with the old BG2CNT (the user's GIF, 2026-12-30: a pink band on opening, the
// battle background dotted with teal on closing). So BG2 is always off while its map changes.
enum
{
    BAR_SHOWN,      // BG2 shows the bar
    BAR_WAIT_DRAW,  // opened: the first picture is not in VRAM yet
    BAR_WAIT_OFF,   // BG2 goes off at this frame's vblank
    BAR_WAIT_ON,    // BG2's map, BG2CNT and scroll are the bar's: BG2 comes on at this frame's vblank
};

static void Task_SlideBar(u8 taskId);

static EWRAM_DATA struct MoveInfoPanel *sPanel = NULL;

struct StatChange
{
    u8 stat;
    s8 stages;
};

// --- the panel's background: a 9-slice of BG2 tiles built here -------------------------------------------

static u32 PanelPixel(u32 x, u32 y)
{
    u32 w = PANEL_TILE_COLS * 8, h = PANEL_TILE_ROWS * 8;
    u32 dx = min(x, w - 1 - x), dy = min(y, h - 1 - y);

    if (dx + dy < 2)
        return COL_CLEAR;
    if (dx == 0 || dy == 0 || dx + dy == 2)
        return COL_BLACK;
    if (dx == 1 || dy == 1 || dx + dy == 3)
        return COL_RIM;
    return COL_INK;
}

// Tile kind = row part * 3 + column part (0 first, 1 middle, 2 last)
static void WritePanelTiles(void)
{
    u32 *dest = (u32 *)(BG_CHAR_ADDR(1) + PANEL_BG2_TILE * TILE_SIZE_4BPP);
    u32 kind, row, x;

    for (kind = 0; kind < 9; kind++)
    {
        u32 px = (kind % 3 == 0) ? 0 : (kind % 3 == 1) ? 8 : (PANEL_TILE_COLS - 1) * 8;
        u32 py = (kind / 3 == 0) ? 0 : (kind / 3 == 1) ? 8 : (PANEL_TILE_ROWS - 1) * 8;
        for (row = 0; row < 8; row++)
        {
            u32 line = 0;
            for (x = 0; x < 8; x++)
                line |= PanelPixel(px + x, py + row) << (x * 4);
            dest[kind * 8 + row] = line;
        }
    }
}

static void WritePanelMap(void)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(PANEL_BG2_MAP);
    u32 row, col;

    for (row = 0; row < PANEL_TILE_ROWS; row++)
    {
        u32 rowPart = (row == 0) ? 0 : (row == PANEL_TILE_ROWS - 1) ? 2 : 1;
        for (col = 0; col < PANEL_TILE_COLS; col++)
        {
            u32 colPart = (col == 0) ? 0 : (col == PANEL_TILE_COLS - 1) ? 2 : 1;
            map[(PANEL_TILE_TOP + row) * 32 + col] = (PANEL_BG2_TILE + rowPart * 3 + colPart) | (PANEL_PAL << 12);
        }
    }
}

static u32 SavedMapRow(void)
{
    return IsBarMode() ? 0 : PANEL_TILE_TOP;
}

static u32 SavedMapRows(void)
{
    return IsBarMode() ? 32 : PANEL_TILE_ROWS;
}

static void CopyBarToVram(void)
{
    // straight to VRAM: BG2CNT's char base (1) is set here, the BG library's idea of it may differ by now
    CpuFastCopy((const void *)GetWindowAttribute(sPanel->windowId, WINDOW_TILE_DATA),
                (void *)(BG_CHAR_ADDR(1) + BAR_BG2_TILE * TILE_SIZE_4BPP),
                sBarWindowTemplate.width * sBarWindowTemplate.height * TILE_SIZE_4BPP);
}

// The category icon moves at once; BG2 follows on the next frame (Task_SlideBar), since the battle builds its
// sprites before the tasks run and an icon moved by a task shows a frame later than BG2's scroll would
static void SetBarTop(s32 top)
{
    sPanel->barTop = top;
    if (gCategoryIconSpriteId != 0xFF)
        gSprites[gCategoryIconSpriteId].y = top + BAR_PAD_Y + 9;
}

// Bar mode: BG2 shows the bar, opaque, under BG0 (the move stack and the tail) and over the battlers
static bool32 OpenBar(void)
{
    u32 windowId = AddWindow(&sBarWindowTemplate);
    u16 *map = (u16 *)BG_SCREEN_ADDR(PANEL_BG2_MAP);

    if (windowId == WINDOW_NONE)
        return FALSE;
    sPanel = AllocZeroed(sizeof(*sPanel));
    if (sPanel == NULL)
    {
        RemoveWindow(windowId);
        return FALSE;
    }
    sPanel->windowId = windowId;
    sPanel->focus = MAX_BATTLERS_COUNT;
    sPanel->bg2cnt = GetGpuReg(REG_OFFSET_BG2CNT);
    sPanel->dispcnt = GetGpuReg(REG_OFFSET_DISPCNT);
    sPanel->bldcnt = GetGpuReg(REG_OFFSET_BLDCNT);
    sPanel->bldalpha = GetGpuReg(REG_OFFSET_BLDALPHA);
    sPanel->winin = GetGpuReg(REG_OFFSET_WININ);
    sPanel->winout = GetGpuReg(REG_OFFSET_WINOUT);
    sPanel->bg2x = gBattle_BG2_X;
    sPanel->bg2y = gBattle_BG2_Y;
    CpuCopy16(map, sPanel->savedMap, sizeof(sPanel->savedMap));

    LoadPalette(sBarPalette, BG_PLTT_ID(PANEL_PAL), PLTT_SIZE_4BPP);
    sPanel->barTop = BAR_CLOSED_TOP;     // the category icon is drawn here; EnableBar starts the slide up
    sPanel->barTarget = BAR_OPEN_TOP;
    sPanel->barPending = BAR_WAIT_DRAW;
    return TRUE;
}

// Shows BG2 once the bar's tiles are drawn (DrawPanel). The user, 2026-12-30: "there is a frame of glitchiness while
// the battle info section slides open". BG2 used to be switched on as L was pressed, before the details were drawn;
// the damage rows can take more than a frame, and that frame showed BG2 over tiles still holding the move names.
// Three frames from here (see BAR_WAIT_*): BG2 off; its map, BG2CNT and scroll set (Task_SlideBar); BG2 on.
static void EnableBar(void)
{
    sPanel->barPending = BAR_WAIT_OFF;
    sPanel->waitFrame = gMain.vblankCounter1;
    ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
    SetBarTop(BAR_CLOSED_TOP);
    if (gCategoryIconSpriteId != 0xFF) // made by DrawPanel; it comes with BG2
        gSprites[gCategoryIconSpriteId].invisible = TRUE;
    sPanel->barTarget = BAR_OPEN_TOP;
    if (!FuncIsActiveTask(Task_SlideBar))
        CreateTask(Task_SlideBar, 4);
}

// BG2 is off now: the bar's map, BG2CNT and scroll go in
static void WriteBarMap(void)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(PANEL_BG2_MAP);
    u32 row, col;

    CpuFill32(0, (void *)(BG_CHAR_ADDR(1) + BAR_BLANK_TILE * TILE_SIZE_4BPP), TILE_SIZE_4BPP);
    for (row = 0; row < 32; row++)
    {
        for (col = 0; col < 32; col++)
        {
            u32 barRow = row - BAR_MAP_ROW;
            if (barRow < BAR_WIN_ROWS && col < sBarWindowTemplate.width)
                map[row * 32 + col] = (BAR_BG2_TILE + barRow * sBarWindowTemplate.width + col) | (PANEL_PAL << 12);
            else
                map[row * 32 + col] = BAR_BLANK_TILE | (PANEL_PAL << 12);
        }
    }
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = BAR_MAP_ROW * 8 - BAR_CLOSED_TOP;
    SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(1) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(PANEL_BG2_MAP) | BGCNT_16COLOR | BGCNT_TXT256x256);
}

// Moves the bar a part of the way each frame (halving the rest, at least 2 px), then shows the tail or closes it
static void Task_SlideBar(u8 taskId)
{
    s32 d;

    if (sPanel == NULL)
    {
        DestroyTask(taskId);
        return;
    }
    if (sPanel->barPending == BAR_WAIT_DRAW)
        return;
    if (sPanel->barPending == BAR_WAIT_OFF)
    {
        if (gMain.vblankCounter1 == sPanel->waitFrame) // made this frame (the controllers run before the tasks)
            return;
        WriteBarMap();
        // a sprite changed by a task shows a frame late (BuildOamBuffer ran before the tasks): next frame, with BG2
        if (gCategoryIconSpriteId != 0xFF)
            gSprites[gCategoryIconSpriteId].invisible = FALSE;
        sPanel->barPending = BAR_WAIT_ON;
        return;
    }
    if (sPanel->barPending == BAR_WAIT_ON)
    {
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
        JadeBattleUi_SetMoveBarMode(JADE_MOVE_BAR_HIDDEN); // the closed bar goes; this one rises out of its place
        sPanel->barPending = BAR_SHOWN;
        return;
    }
    if (sPanel->closeStep <= CLOSE_FADE_STEPS)
        gBattle_BG2_Y = BAR_MAP_ROW * 8 - sPanel->barTop; // where the icon went last frame
    d = sPanel->barTarget - sPanel->barTop;
    if (d != 0)
    {
        s32 step = d / 2;
        if (step > -2 && step < 2)
            step = (d > 0) ? min(d, 2) : max(d, -2);
        SetBarTop(sPanel->barTop + step);
        return;
    }
    if (sPanel->barTarget == BAR_OPEN_TOP)
    {
        DestroyTask(taskId);
        JadeBattleUi_SetMoveBarMode(JADE_MOVE_BAR_OPEN);
        return;
    }
    // Down at the closed bar's place, the closed bar fades in over it (user, 2026-12-30: "the L move info glitch is still
    // present ... add an effect": the details swapped for the closed bar's in one frame). The closed bar is on BG0, above
    // BG2, so BG0 blends onto BG2 only (the move stack beside it is over the battle background and stays as it is), its
    // weight rising each frame. Sprites show a frame later than BG changes: the category icon goes halfway, the L prompt
    // comes back at the end. Then BG2 goes off; its map, BG2CNT and scroll are put back a frame later (JadeMoveInfo_Hide),
    // once it is off, and it comes back on with them if the battle had it on (see BAR_WAIT_*).
    if (sPanel->closeStep == 0)
    {
        JadeBattleUi_SetMoveBarMode(JADE_MOVE_BAR_CLOSED);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG2);
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(0, 16));
        sPanel->closeStep++;
        return;
    }
    if (sPanel->closeStep < CLOSE_FADE_STEPS)
    {
        u32 weight = sPanel->closeStep * 16 / CLOSE_FADE_STEPS;

        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(weight, 16 - weight));
        if (sPanel->closeStep == CLOSE_FADE_STEPS / 2 && gCategoryIconSpriteId != 0xFF)
        {
            DestroySprite(&gSprites[gCategoryIconSpriteId]);
            gCategoryIconSpriteId = 0xFF;
        }
        if (sPanel->closeStep == CLOSE_FADE_STEPS - 1 && sPanel->promptHidden && gBattleStruct->moveInfoSpriteId != MAX_SPRITES)
        {
            gSprites[gBattleStruct->moveInfoSpriteId].invisible = FALSE;
            sPanel->promptHidden = FALSE;
        }
        sPanel->closeStep++;
        return;
    }
    if (sPanel->closeStep == CLOSE_FADE_STEPS) // the closed bar whole: BG2 off
    {
        SetGpuReg(REG_OFFSET_BLDCNT, sPanel->bldcnt);
        SetGpuReg(REG_OFFSET_BLDALPHA, sPanel->bldalpha);
        ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
        sPanel->closeStep++;
        return;
    }
    DestroyTask(taskId);
    JadeMoveInfo_Hide();
}

static bool32 OpenPanel(void)
{
    u32 windowId;
    u16 *map = (u16 *)BG_SCREEN_ADDR(PANEL_BG2_MAP);

    if (IsBarMode())
        return OpenBar();
    windowId = AddWindow(&sTextWindowTemplate);

    if (windowId == WINDOW_NONE)
        return FALSE;
    sPanel = AllocZeroed(sizeof(*sPanel));
    if (sPanel == NULL)
    {
        RemoveWindow(windowId);
        return FALSE;
    }
    sPanel->windowId = windowId;
    sPanel->focus = MAX_BATTLERS_COUNT;
    sPanel->bldcnt = GetGpuReg(REG_OFFSET_BLDCNT);
    sPanel->bldalpha = GetGpuReg(REG_OFFSET_BLDALPHA);
    sPanel->winin = GetGpuReg(REG_OFFSET_WININ);
    sPanel->winout = GetGpuReg(REG_OFFSET_WINOUT);
    sPanel->bg2cnt = GetGpuReg(REG_OFFSET_BG2CNT);
    sPanel->dispcnt = GetGpuReg(REG_OFFSET_DISPCNT);
    sPanel->bg2x = gBattle_BG2_X;
    sPanel->bg2y = gBattle_BG2_Y;
    CpuCopy16(&map[PANEL_TILE_TOP * 32], sPanel->savedMap, PANEL_TILE_ROWS * 32 * 2);

    LoadPalette(sPanelPalette, BG_PLTT_ID(PANEL_PAL), PLTT_SIZE_4BPP);
    WritePanelTiles();
    WritePanelMap();
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(1) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(PANEL_BG2_MAP) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_ALL | WININ_WIN1_ALL);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_ALL | WINOUT_WINOBJ_ALL);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_OBJ | BLDCNT_TGT2_BD);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(11, 5));
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
    return TRUE;
}

void JadeMoveInfo_Hide(void)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(PANEL_BG2_MAP);

    if (sPanel == NULL)
        return;
    if (FuncIsActiveTask(Task_SlideBar))
        DestroyTask(FindTaskIdByFunc(Task_SlideBar));

    if (gCategoryIconSpriteId != 0xFF)
    {
        DestroySprite(&gSprites[gCategoryIconSpriteId]);
        gCategoryIconSpriteId = 0xFF;
    }
    if (!IsBarMode()) // the bar's window was never put on BG0
    {
        FillWindowPixelBuffer(sPanel->windowId, PIXEL_FILL(0));
        ClearWindowTilemap(sPanel->windowId);
        CopyBgTilemapBufferToVram(0);
    }
    RemoveWindow(sPanel->windowId);

    CpuCopy16(sPanel->savedMap, &map[SavedMapRow() * 32], SavedMapRows() * 32 * 2);
    SetGpuReg(REG_OFFSET_BLDCNT, sPanel->bldcnt);
    SetGpuReg(REG_OFFSET_BLDALPHA, sPanel->bldalpha);
    SetGpuReg(REG_OFFSET_WININ, sPanel->winin);
    SetGpuReg(REG_OFFSET_WINOUT, sPanel->winout);
    SetGpuReg(REG_OFFSET_BG2CNT, sPanel->bg2cnt);
    if (sPanel->dispcnt & DISPCNT_BG2_ON) // with its BG2CNT and scroll, at the same vblank (bar mode: it was off)
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
    else
        ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
    gBattle_BG2_X = sPanel->bg2x;
    gBattle_BG2_Y = sPanel->bg2y;

    if (sPanel->promptHidden && gBattleStruct->moveInfoSpriteId != MAX_SPRITES)
        gSprites[gBattleStruct->moveInfoSpriteId].invisible = FALSE;
    FREE_AND_SET_NULL(sPanel);
    if (IsBarMode())
        JadeBattleUi_SetMoveBarMode(JADE_MOVE_BAR_CLOSED);
}

void JadeMoveInfo_Close(void)
{
    if (sPanel == NULL)
        return;
    if (!IsBarMode())
    {
        JadeMoveInfo_Hide();
        return;
    }
    // bar mode: the tail goes, the bar slides back down into the closed one, then Task_SlideBar hides it
    JadeBattleUi_SetMoveBarMode(JADE_MOVE_BAR_HIDDEN);
    sPanel->barTarget = BAR_CLOSED_TOP;
    if (!FuncIsActiveTask(Task_SlideBar))
        CreateTask(Task_SlideBar, 4);
}

// --- what the player knows: a foe's ability and item count only once the battle has shown them ----------

static bool32 IsFoeInfoHidden(enum BattlerId battler)
{
    u32 item;
    return !BattleInfo_IsAbilityKnown(battler) || BattleInfo_GetShownItem(battler, &item) == B_INFO_ITEM_HIDDEN;
}

// The battle's true data, kept while an estimate runs on what the player knows
struct TrueBattlerData
{
    enum Ability abilities[MAX_BATTLERS_COUNT];
    enum HoldEffect holdEffects[MAX_BATTLERS_COUNT];
    rng_value_t rng, rng2;
};

// gAiLogicData's ability and hold-effect arrays set to what the player knows; the battle's random state saved too
// (Present rolls its power even in a dry run), all put back by RestoreTrueBattlerData
static void UseKnownBattlerData(struct TrueBattlerData *saved)
{
    saved->rng = gRngValue;
    saved->rng2 = gRng2Value;
    for (enum BattlerId battler = 0; battler < gBattlersCount; battler++)
    {
        u32 item;
        saved->abilities[battler] = gAiLogicData->abilities[battler];
        saved->holdEffects[battler] = gAiLogicData->holdEffects[battler];
        gAiLogicData->abilities[battler] = BattleInfo_IsAbilityKnown(battler) ? GetBattlerAbilityIgnoreMoldBreaker(battler) : ABILITY_NONE;
        gAiLogicData->holdEffects[battler] = (BattleInfo_GetShownItem(battler, &item) == B_INFO_ITEM_HIDDEN) ? HOLD_EFFECT_NONE : GetBattlerHoldEffect(battler);
    }
}

static void RestoreTrueBattlerData(const struct TrueBattlerData *saved)
{
    gRngValue = saved->rng;
    gRng2Value = saved->rng2;
    for (enum BattlerId battler = 0; battler < gBattlersCount; battler++)
    {
        gAiLogicData->abilities[battler] = saved->abilities[battler];
        gAiLogicData->holdEffects[battler] = saved->holdEffects[battler];
    }
}

// The power line: the move's power against battlerDef after its own modifiers, STAB and weather
static u32 EstimatePower(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move, enum Gimmick gimmick)
{
    struct DamageContext ctx = {0};
    bool32 toggledGimmick = FALSE;
    u32 power;

    if (gimmick != GIMMICK_NONE && GetActiveGimmick(battlerAtk) == GIMMICK_NONE)
    {
        toggledGimmick = TRUE;
        SetActiveGimmick(battlerAtk, gimmick);
    }
    gBattleStruct->magnitudeBasePower = 70;
    gBattleStruct->presentBasePower = 80;

    ctx.aiCalc = TRUE;
    ctx.battlerAtk = battlerAtk;
    ctx.battlerDef = battlerDef;
    ctx.move = ctx.chosenMove = ctx.baseMove = move;
    ctx.randomFactor = FALSE;
    ctx.updateFlags = FALSE;
    ctx.weather = AI_GetWeather();
    ctx.terrain = gFieldTimers.terrain;
    for (enum BattlerId battler = 0; battler < gBattlersCount; battler++)
    {
        if (battler == battlerAtk)
            ctx.abilities[battler] = gAiLogicData->abilities[battler];
        else
            ctx.abilities[battler] = AI_GetMoldBreakerSanitizedAbility(battlerAtk, gAiLogicData->abilities[battlerAtk], gAiLogicData->abilities[battler], gAiLogicData->holdEffects[battler], move);
        ctx.holdEffects[battler] = gAiLogicData->holdEffects[battler];
    }
    SetDynamicMoveCategory(battlerAtk, battlerDef, move);
    SetTypeBeforeUsingMove(move, battlerAtk, ctx.abilities[battlerAtk], ctx.holdEffects[battlerAtk]);
    ctx.moveType = GetBattleMoveType(move);
    ctx.typeEffectivenessModifier = CalcTypeEffectivenessMultiplier(&ctx);
    power = GetMoveInfoPower(&ctx);

    if (toggledGimmick)
        SetActiveGimmick(battlerAtk, GIMMICK_NONE);
    gBattleStruct->dynamicMoveType = TYPE_NONE;
    gBattleStruct->dynamicMoveCategory = DAMAGE_CATEGORY_NONE;
    gBattleStruct->battlerState[battlerAtk].ateBoost = FALSE;
    gSpecialStatuses[battlerAtk].gemBoost = FALSE;
    return power;
}

static struct SimulatedDamage EstimateDamage(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move, enum Gimmick gimmick, uq4_12_t *effectiveness)
{
    struct SimulatedDamage damage;
    struct AiCalcValues aiCalc =
    {
        .move = move,
        .gimmickAtk = gimmick,
        .gimmickDef = GIMMICK_NONE,
        .weather = AI_GetWeather(),
        .terrain = gFieldTimers.terrain,
    };

    damage = AI_CalcDamage(&aiCalc, battlerAtk, battlerDef);
    *effectiveness = aiCalc.typeEffectiveness;
    return damage;
}

// The damage the panel shows for battlerAtk's move on battlerDef: the lowest and highest roll
static u32 GetShownAccuracy(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move);

u32 JadeMoveInfo_GetAccuracy(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move)
{
    struct TrueBattlerData saved;
    u32 accuracy;

    if (HasAnyBattleFlags(BATTLE_TYPE_LINK) || gAiLogicData == NULL)
        return GetMoveAccuracy(move);
    UseKnownBattlerData(&saved);
    accuracy = GetShownAccuracy(battlerAtk, battlerDef, move);
    RestoreTrueBattlerData(&saved);
    return accuracy;
}

void JadeMoveInfo_EstimateDamage(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move, s32 *low, s32 *high)
{
    struct TrueBattlerData saved;
    uq4_12_t effectiveness;
    struct SimulatedDamage damage;

    UseKnownBattlerData(&saved);
    damage = EstimateDamage(battlerAtk, battlerDef, move, GIMMICK_NONE, &effectiveness);
    RestoreTrueBattlerData(&saved);
    *low = damage.minimum;
    *high = damage.maximum;
}

// --- drawing --------------------------------------------------------------------------------------------

static void Print(const u8 *str, u32 font, u32 x, u32 y, const u8 *color)
{
    AddTextPrinterParameterized4(sPanel->windowId, font, x, y + (IsBarMode() ? BAR_PAD_Y : 0), 0, 0, color, TEXT_SKIP_DRAW, str);
}

static void PrintRight(const u8 *str, u32 font, u32 right, u32 y, const u8 *color)
{
    s32 width = GetStringWidth(font, str, 0);
    Print(str, font, (width < (s32)right) ? right - width : 0, y, color);
}

// Prints str and returns the x after it
static u32 PrintAt(const u8 *str, u32 font, u32 x, u32 y, const u8 *color)
{
    Print(str, font, x, y, color);
    return x + GetStringWidth(font, str, 0);
}

static void FillRect(u32 color, u32 x, u32 y, u32 w, u32 h)
{
    if (w > 0 && h > 0)
        FillWindowPixelRect(sPanel->windowId, PIXEL_FILL(color), x, y + (IsBarMode() ? BAR_PAD_Y : 0), w, h);
}

// Bar mode: teal under the old box's frame along the top and the right edge (dark, red, red, grey), the top right
// corner rounded as on the closed bar (jade/tools/battleui_gfx.py T_CORNER)
static void DrawBarBackground(void)
{
    static const u8 sRing[4] = {COL_BLACK, COL_HP_RED, COL_HP_RED, COL_RIM};
    // depth of the corner's pixels (x 120-123, y 0-3): -1 outside, 0-3 the ring, 4 teal
    static const s8 sCorner[4][4] = {{0, 0, -1, -1}, {1, 1, 0, -1}, {2, 1, 1, 0}, {3, 2, 1, 0}};
    u32 id = sPanel->windowId, y, x;

    FillWindowPixelBuffer(id, PIXEL_FILL(0));
    FillWindowPixelRect(id, PIXEL_FILL(COL_INK), 0, 4, BAR_W - 4, BAR_WIN_ROWS * 8 - 4);
    for (y = 0; y < 4; y++)
        FillWindowPixelRect(id, PIXEL_FILL(sRing[y]), 0, y, BAR_W - 4, 1);
    for (x = 0; x < 4; x++)
        FillWindowPixelRect(id, PIXEL_FILL(sRing[3 - x]), BAR_W - 4 + x, 4, 1, BAR_WIN_ROWS * 8 - 4);
    for (y = 0; y < 4; y++)
    {
        for (x = 0; x < 4; x++)
        {
            s32 d = sCorner[y][x];
            if (d >= 0)
                FillWindowPixelRect(id, PIXEL_FILL(d < 4 ? sRing[d] : COL_INK), BAR_W - 4 + x, y, 1, 1);
        }
    }
}

static void DrawHeader(enum Move move, enum Type type, enum DamageCategory category, const u8 *tag)
{
    u32 tagWidth = (tag[0] != EOS) ? GetStringWidth(FONT_SMALL_NARROWER, tag, 0) : 0;
    u32 nameRight = CATEGORY_ICON_X - 3 - (tagWidth ? tagWidth + 4 : 0);
    const u8 *name = GetMoveName(move);
    u32 font = GetFontIdToFit(name, FONT_NORMAL, 0, nameRight - 6);

    LoadPalette(sTypeBand[type < NUMBER_OF_MON_TYPES ? type : TYPE_NONE], BG_PLTT_ID(PANEL_PAL) + COL_BAND_LIGHT, PLTT_SIZEOF(2));
    FillRect(COL_BAND_DARK, 3, 2, RIGHT_EDGE - 2, 14);
    FillRect(COL_BAND_DARK, 2, 3, RIGHT_EDGE, 12);
    FillRect(COL_BAND_LIGHT, 3, 3, RIGHT_EDGE - 2, 2);
    Print(name, font, 6, 1, sColor_White);
    if (tagWidth)
        PrintRight(tag, FONT_SMALL_NARROWER, CATEGORY_ICON_X - 3, 4, sColor_Label);

    if (gCategoryIconSpriteId == 0xFF)
        gCategoryIconSpriteId = CreateSprite(&gSpriteTemplate_CategoryIcons, CATEGORY_ICON_X + 8,
                                             IsBarMode() ? sPanel->barTop + BAR_PAD_Y + 9 : PANEL_TILE_TOP * 8 + 9, 0);
    StartSpriteAnim(&gSprites[gCategoryIconSpriteId], category);
}

static const u8 *GetTargetTag(enum BattlerId battler, enum Move move)
{
    switch (GetBattlerMoveTargetType(battler, move))
    {
    case TARGET_USER:
        return COMPOUND_STRING("Self");
    case TARGET_ALLY:
        return COMPOUND_STRING("Ally");
    case TARGET_USER_AND_ALLY:
    case TARGET_USER_OR_ALLY:
        return COMPOUND_STRING("Your side");
    case TARGET_BOTH:
    case TARGET_OPPONENTS_FIELD:
        return COMPOUND_STRING("Foes");
    case TARGET_FOES_AND_ALLY:
        return COMPOUND_STRING("All others");
    case TARGET_FIELD:
    case TARGET_ALL_BATTLERS:
        return COMPOUND_STRING("Field");
    default:
        return COMPOUND_STRING("One target");
    }
}

#define ACC_SURE_HIT JADE_ACC_SURE_HIT // a move that needs an accuracy check, but cannot miss now (No Guard, Lock-On...)

// The accuracy the hit check would use against the target (GetTotalAccuracy), with only the abilities and items the
// player knows (gAiLogicData after UseKnownBattlerData). 0: the move never checks accuracy.
static u32 GetShownAccuracy(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move)
{
    u32 accuracy = GetMoveAccuracy(move), weather;
    enum BattlerId savedItemBattler = gPotentialItemEffectBattler;
    struct BattleCalcValues cv = {.battlerAtk = battlerAtk, .battlerDef = battlerDef, .move = move};

    if (accuracy == 0 || battlerDef >= gBattlersCount || battlerDef == battlerAtk)
        return accuracy;

    for (enum BattlerId battler = 0; battler < gBattlersCount; battler++)
    {
        if (battler == battlerAtk)
            cv.abilities[battler] = gAiLogicData->abilities[battler];
        else
            cv.abilities[battler] = AI_GetMoldBreakerSanitizedAbility(battlerAtk, gAiLogicData->abilities[battlerAtk],
                                        gAiLogicData->abilities[battler], gAiLogicData->holdEffects[battler], move);
        cv.holdEffects[battler] = gAiLogicData->holdEffects[battler];
    }
    weather = AI_GetWeather();
    if (CanMoveSkipAccuracyCalc(&cv, weather, AI_CHECK))
        accuracy = ACC_SURE_HIT;
    else
        accuracy = GetTotalAccuracy(&cv, weather);
    gPotentialItemEffectBattler = savedItemBattler;
    return accuracy;
}

static void DrawNumbers(u32 basePower, u32 power, u32 accuracy, bool32 isStatus)
{
    u8 text[16];
    u32 x = PrintAt(COMPOUND_STRING("Power"), FONT_SMALL, 6, 17, sColor_Gold) + 3;

    if (isStatus || (basePower <= 1 && power <= 1))
    {
        Print(gText_BattleSwitchWhich5, FONT_SMALL, x, 17, sColor_White);
    }
    else if (basePower <= 1 || power == basePower || power <= 1)
    {
        ConvertIntToDecimalStringN(text, (basePower <= 1) ? power : basePower, STR_CONV_MODE_LEFT_ALIGN, 3);
        Print(text, FONT_SMALL, x, 17, sColor_White);
    }
    else
    {
        ConvertIntToDecimalStringN(text, basePower, STR_CONV_MODE_LEFT_ALIGN, 3);
        x = PrintAt(text, FONT_SMALL, x, 17, sColor_White) + 3;
        x = PrintAt(COMPOUND_STRING("{RIGHT_ARROW}"), FONT_SMALL, x, 17, sColor_Dim) + 3;
        ConvertIntToDecimalStringN(text, power, STR_CONV_MODE_LEFT_ALIGN, 3);
        Print(text, FONT_SMALL, x, 17, (power > basePower) ? sColor_Up : sColor_Down);
    }

    // user 2026-12-31: the accuracy the hit check would use; under 100 yellow, over 100 green ("-" green: a sure hit)
    if (accuracy == 0 || accuracy == ACC_SURE_HIT)
        StringCopy(text, gText_BattleSwitchWhich5);
    else
        ConvertIntToDecimalStringN(text, accuracy, STR_CONV_MODE_LEFT_ALIGN, 3);
    x = RIGHT_EDGE - GetStringWidth(FONT_SMALL, text, 0);
    Print(text, FONT_SMALL, x, 17, (accuracy == ACC_SURE_HIT || accuracy > 100) ? sColor_AccHigh
                                  : (accuracy != 0 && accuracy < 100) ? sColor_AccLow : sColor_White);
    PrintRight(COMPOUND_STRING("Acc."), FONT_SMALL, x - 3, 17, sColor_Gold);
}

// The row's Pokémon name, dim with a ? when the estimate could not count its ability or item; gold with a mark at
// its left while the target cursor is on it
static void DrawRowName(enum BattlerId battler, u32 y, bool32 hidden)
{
    u8 name[POKEMON_NAME_LENGTH + 3];
    bool32 focused = (battler == sPanel->focus);

    GetMonData(BattleInfo_GetDisplayMon(battler), MON_DATA_NICKNAME, name);
    StringGet_Nickname(name);
    if (hidden)
        StringAppend(name, COMPOUND_STRING("?"));
    if (focused)
        FillRect(COL_GOLD, 3, y + 3, 2, 7);
    Print(name, GetFontIdToFit(name, FONT_SMALL_NARROW, 0, ROW_NAME_W), 6, y, focused ? sColor_Gold : hidden ? sColor_Dim : sColor_White);
}

// HP now with the hit taken off: certain loss red, the roll's spread yellow, what is left green
static void DrawDamageBar(u32 y, u32 hp, u32 maxHp, u32 low, u32 high)
{
    u32 inner = HPBAR_W - 2;
    u32 hpPx = (hp * inner + maxHp - 1) / maxHp;
    u32 leftHigh = (high >= hp) ? 0 : (hp - high) * inner / maxHp;
    u32 leftLow = (low >= hp) ? 0 : (hp - low) * inner / maxHp;

    FillRect(COL_BLACK, BAR_X, y, HPBAR_W, DMG_BAR_H);
    FillRect(COL_BAR_EMPTY, BAR_X + 1, y + 1, inner, DMG_BAR_H - 2);
    FillRect(COL_HP_GREEN, BAR_X + 1, y + 1, leftHigh, DMG_BAR_H - 2);
    FillRect(COL_HP_YELLOW, BAR_X + 1 + leftHigh, y + 1, leftLow - leftHigh, DMG_BAR_H - 2);
    FillRect(COL_HP_RED, BAR_X + 1 + leftLow, y + 1, hpPx - leftLow, DMG_BAR_H - 2);
}

static void DrawDamageRow(u32 row, enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move, enum Gimmick gimmick)
{
    u32 y = DMG_ROW_Y(row);
    u32 hp = gBattleMons[battlerDef].hp, maxHp = max(gBattleMons[battlerDef].maxHP, 1);
    uq4_12_t effectiveness;
    struct SimulatedDamage damage = EstimateDamage(battlerAtk, battlerDef, move, gimmick, &effectiveness);
    u32 low = max(damage.minimum, 0), high = max(damage.maximum, 0);
    u8 text[24], *end;

    DrawRowName(battlerDef, y - 1, IsFoeInfoHidden(battlerDef));
    if (high == 0)
    {
        Print(gText_BattleSwitchWhich5, FONT_SMALL_NARROW, BAR_X, y - 1, sColor_Dim);
        PrintRight(effectiveness == UQ_4_12(0.0) ? COMPOUND_STRING("Immune") : COMPOUND_STRING("No effect"), FONT_SMALL_NARROWER, RIGHT_EDGE, y, sColor_Dim);
        return;
    }

    DrawDamageBar(y, hp, maxHp, low, high);
    end = ConvertIntToDecimalStringN(text, min(low * 100 / maxHp, 999), STR_CONV_MODE_LEFT_ALIGN, 3);
    end = StringCopy(end, COMPOUND_STRING("-"));
    end = ConvertIntToDecimalStringN(end, min(high * 100 / maxHp, 999), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringCopy(end, COMPOUND_STRING("%"));
    Print(text, FONT_SMALL_NARROW, BAR_X, y + 1, sColor_White);

    if (low >= hp)
    {
        PrintRight(COMPOUND_STRING("KO"), FONT_SMALL_NARROWER, RIGHT_EDGE, y, sColor_Gold);
    }
    else if (high >= hp)
    {
        PrintRight(COMPOUND_STRING("KO?"), FONT_SMALL_NARROWER, RIGHT_EDGE, y, sColor_Gold);
    }
    else
    {
        u32 hits = min((hp + low - 1) / max(low, 1), 9);
        end = ConvertIntToDecimalStringN(text, hits, STR_CONV_MODE_LEFT_ALIGN, 1);
        StringCopy(end, (hits >= 9) ? COMPOUND_STRING("+ hits") : COMPOUND_STRING(" hits"));
        PrintRight(text, FONT_SMALL_NARROWER, RIGHT_EDGE, y, sColor_Label);
    }
}

// --- status moves ---------------------------------------------------------------------------------------

static const u8 *GetStageText(u32 stat, s32 stage)
{
    const u8 *text = BattleInfo_GetStageMultiplierText(stat, stage);
    return (text[0] == EOS) ? COMPOUND_STRING("×1") : text;
}

static const u8 *GetStageColor(s32 stage)
{
    return (stage > DEFAULT_STAT_STAGE) ? sColor_Up : (stage < DEFAULT_STAT_STAGE) ? sColor_Down : sColor_White;
}

// "×0.4 → ×0.5" from x; returns the x after it
static u32 PrintStageChange(u32 x, u32 y, u32 font, u32 stat, s32 now, s32 after)
{
    x = PrintAt(GetStageText(stat, now), font, x, y, GetStageColor(now)) + 2;
    x = PrintAt(COMPOUND_STRING("{RIGHT_ARROW}"), font, x, y, sColor_Dim) + 2;
    return PrintAt(GetStageText(stat, after), font, x, y, GetStageColor(after));
}

static s32 GetStageAfter(enum BattlerId battler, u32 stat, s32 stages)
{
    s32 now = gBattleMons[battler].statStages[stat];

    if (BattleInfo_IsAbilityKnown(battler))
    {
        enum Ability ability = GetBattlerAbilityIgnoreMoldBreaker(battler);
        if (ability == ABILITY_CONTRARY)
            stages = -stages;
        else if (ability == ABILITY_SIMPLE)
            stages *= 2;
    }
    return max(MIN_STAT_STAGE, min(MAX_STAT_STAGE, now + stages));
}

// The stat changes of a stat-change status move; returns how many, *self whether the effect is flagged as the user's
static u32 GetStatChanges(enum Move move, struct StatChange *changes, bool32 *self)
{
    u32 count = 0;

    for (u32 i = 0; i < GetMoveAdditionalEffectCount(move); i++)
    {
        const struct AdditionalEffect *effect = GetMoveAdditionalEffectById(move, i);
        s32 sign;
        u8 amounts[NUM_BATTLE_STATS] = {0};

        if (effect->moveEffect == STAT_CHANGE_EFFECT_PLUS)
            sign = 1;
        else if (effect->moveEffect == STAT_CHANGE_EFFECT_MINUS)
            sign = -1;
        else
            continue;

        *self = effect->self;
        amounts[STAT_ATK] = effect->attack;
        amounts[STAT_DEF] = effect->defense;
        amounts[STAT_SPATK] = effect->spAtk;
        amounts[STAT_SPDEF] = effect->spDef;
        amounts[STAT_SPEED] = effect->speed;
        amounts[STAT_ACC] = effect->accuracy;
        amounts[STAT_EVASION] = effect->evasion;
        for (u32 stat = STAT_ATK; stat < NUM_BATTLE_STATS && count < 4; stat++)
        {
            if (amounts[stat] == 0)
                continue;
            changes[count].stat = stat;
            changes[count].stages = sign * amounts[stat];
            count++;
        }
        break;
    }
    return count;
}

static u32 GetFoes(enum BattlerId battler, enum BattlerId *foes)
{
    u32 count = 0;
    enum BattlerPosition positions[] = {B_POSITION_OPPONENT_LEFT, B_POSITION_OPPONENT_RIGHT};

    for (u32 i = 0; i < (IsDoubleBattle() ? 2 : 1); i++)
    {
        enum BattlerId foe = GetBattlerAtPosition(positions[i]);
        if (foe < gBattlersCount && IsBattlerAlive(foe))
            foes[count++] = foe;
    }
    return count;
}

// The rows' Pokémon: the foes, or the ally alone while the target cursor is on it
static u32 GetRowTargets(enum BattlerId battler, enum BattlerId *targets)
{
    if (sPanel->focus < gBattlersCount && IsOnPlayerSide(sPanel->focus))
    {
        targets[0] = sPanel->focus;
        return 1;
    }
    return GetFoes(battler, targets);
}

static bool32 DrawStatChangeRows(enum BattlerId battler, enum Move move)
{
    struct StatChange changes[4];
    bool32 self = FALSE;
    u32 count = GetStatChanges(move, changes, &self);
    enum MoveTarget target = GetBattlerMoveTargetType(battler, move);
    enum BattlerId recipients[2];
    u32 recipientCount = 0;

    if (count == 0)
        return FALSE;

    if (self || target == TARGET_USER || target == TARGET_USER_OR_ALLY)
    {
        recipients[recipientCount++] = battler;
    }
    else if (target == TARGET_ALLY || target == TARGET_USER_AND_ALLY)
    {
        enum BattlerId partner = GetPartnerBattler(battler);
        if (target == TARGET_USER_AND_ALLY)
            recipients[recipientCount++] = battler;
        if (IsDoubleBattle() && IsBattlerAlive(partner))
            recipients[recipientCount++] = partner;
    }
    else
    {
        recipientCount = GetRowTargets(battler, recipients);
    }
    if (recipientCount == 0)
        return FALSE;

    if (recipientCount == 1 && count <= 2)
    {
        // one Pokémon, a row per stat: "Defense  ×0.4 → ×0.5"
        for (u32 i = 0; i < count; i++)
        {
            u32 stat = changes[i].stat;
            Print(sStatNames[stat], FONT_SMALL_NARROW, 6, ROW_Y(i), sColor_White);
            PrintStageChange(48, ROW_Y(i), FONT_SMALL_NARROW, stat, gBattleMons[recipients[0]].statStages[stat], GetStageAfter(recipients[0], stat, changes[i].stages));
        }
    }
    else if (recipientCount == 1)
    {
        // one Pokémon, three or four stats: two per row with short names
        for (u32 i = 0; i < count; i++)
        {
            u32 stat = changes[i].stat, x = 6 + (i % 2) * 61;
            x = PrintAt(sShortStatNames[stat], FONT_SMALL_NARROWER, x, ROW_Y(i / 2) + 1, sColor_White) + 2;
            PrintStageChange(x, ROW_Y(i / 2) + 1, FONT_SMALL_NARROWER, stat, gBattleMons[recipients[0]].statStages[stat], GetStageAfter(recipients[0], stat, changes[i].stages));
        }
    }
    else
    {
        // a row per Pokémon, its first stat: "Blissey  Atk ×1 → ×0.67"
        for (u32 i = 0; i < recipientCount; i++)
        {
            u32 stat = changes[0].stat, x;
            DrawRowName(recipients[i], ROW_Y(i), FALSE);
            x = PrintAt(sShortStatNames[stat], FONT_SMALL_NARROW, 48, ROW_Y(i), sColor_Label) + 3;
            PrintStageChange(x, ROW_Y(i), FONT_SMALL_NARROW, stat, gBattleMons[recipients[i]].statStages[stat], GetStageAfter(recipients[i], stat, changes[0].stages));
        }
    }
    return TRUE;
}

// Skill Swap: the ability each foe would give, ??? until the battle has shown it
static bool32 DrawSkillSwapRows(enum BattlerId battler)
{
    enum BattlerId foes[2];
    u32 count = GetRowTargets(battler, foes);

    for (u32 i = 0; i < count; i++)
    {
        u32 x;
        DrawRowName(foes[i], ROW_Y(i), FALSE);
        x = PrintAt(COMPOUND_STRING("gives"), FONT_SMALL_NARROW, 48, ROW_Y(i), sColor_Dim) + 3;
        if (BattleInfo_IsAbilityKnown(foes[i]))
            Print(gAbilitiesInfo[GetBattlerAbilityIgnoreMoldBreaker(foes[i])].name, GetFontIdToFit(gAbilitiesInfo[GetBattlerAbilityIgnoreMoldBreaker(foes[i])].name, FONT_SMALL_NARROW, 0, RIGHT_EDGE - x), x, ROW_Y(i), sColor_White);
        else
            Print(COMPOUND_STRING("???"), FONT_SMALL_NARROW, x, ROW_Y(i), sColor_Dim);
    }
    return count != 0;
}

// Any other status move: the description's first two lines, rewrapped to the panel's width
static void DrawDescription(enum Move move)
{
    u8 text[200], line[64];
    const u8 *src = GetMoveDescription(move);
    u32 len = 0, pos = 0;

    while (src[len] != EOS && len < sizeof(text) - 1)
    {
        text[len] = (src[len] == CHAR_NEWLINE) ? CHAR_SPACE : src[len];
        len++;
    }
    text[len] = EOS;

    for (u32 row = 0; row < 2 && text[pos] != EOS; row++)
    {
        u32 lineLen = 0;
        u32 width = (row == 1) ? RIGHT_EDGE - 6 - 8 : RIGHT_EDGE - 6;

        line[0] = EOS;
        while (text[pos] != EOS)
        {
            u32 end = pos, newLen = lineLen + (lineLen ? 1 : 0);
            while (text[end] != EOS && text[end] != CHAR_SPACE)
                end++;
            if (newLen + (end - pos) >= sizeof(line) - 4)
                break;
            if (lineLen)
                line[lineLen] = CHAR_SPACE;
            memcpy(&line[newLen], &text[pos], end - pos);
            line[newLen + end - pos] = EOS;
            if (lineLen != 0 && GetStringWidth(FONT_SMALL_NARROW, line, 0) > (s32)width)
            {
                line[lineLen] = EOS;
                break;
            }
            lineLen = newLen + end - pos;
            pos = end;
            while (text[pos] == CHAR_SPACE)
                pos++;
        }
        if (row == 1 && text[pos] != EOS)
            StringAppend(line, COMPOUND_STRING("…"));
        Print(line, FONT_SMALL_NARROW, 6, ROW_Y(row), sColor_Label);
    }
}

// --- the panel --------------------------------------------------------------------------------------------

static void DrawPanel(enum BattlerId battler)
{
    struct ChooseMoveStruct *moveInfo = (struct ChooseMoveStruct *)(&gBattleResources->bufferA[battler][4]);
    enum Move move = moveInfo->moves[gMoveSelectionCursor[battler]];
    enum DamageCategory category = GetBattleMoveCategory(move);
    enum Type type = CheckDynamicMoveType(GetBattlerMon(battler), move, battler, MON_IN_BATTLE);
    enum Gimmick gimmick = GIMMICK_NONE;
    enum Move shownMove = move;
    u32 basePower = GetMovePower(move), power = 0, accuracy = GetMoveAccuracy(move);
    s32 priority = GetMovePriority(move);
    enum BattlerId foes[2];
    u32 foeCount = GetRowTargets(battler, foes);
    enum BattlerId powerTarget = (sPanel->focus < gBattlersCount) ? sPanel->focus : foes[0];
    bool32 estimate = (category != DAMAGE_CATEGORY_STATUS) && !HasAnyBattleFlags(BATTLE_TYPE_LINK) && gAiLogicData != NULL;
    struct TrueBattlerData saved;
    u8 tag[16];

    if (GetActiveGimmick(battler) == GIMMICK_DYNAMAX || IsGimmickSelected(battler, GIMMICK_DYNAMAX))
    {
        gimmick = (GetActiveGimmick(battler) == GIMMICK_DYNAMAX) ? GIMMICK_NONE : GIMMICK_DYNAMAX;
        basePower = GetMaxMovePower(move, move);
        shownMove = GetMaxMove(battler, move);
        accuracy = 0;
    }
    else if (IsGimmickSelected(battler, GIMMICK_TERA))
    {
        gimmick = GIMMICK_TERA;
    }

    if (IsBarMode())
        DrawBarBackground();
    else
        FillWindowPixelBuffer(sPanel->windowId, PIXEL_FILL(0));

    if (priority != 0)
    {
        u8 *end = StringCopy(tag, COMPOUND_STRING("Priority "));
        if (priority > 0)
            end = StringCopy(end, COMPOUND_STRING("+"));
        else
            end = StringCopy(end, COMPOUND_STRING("-"));
        ConvertIntToDecimalStringN(end, (priority > 0) ? priority : -priority, STR_CONV_MODE_LEFT_ALIGN, 1);
    }
    else if (category != DAMAGE_CATEGORY_STATUS)
    {
        StringCopy(tag, MoveMakesContact(move) ? COMPOUND_STRING("Contact") : COMPOUND_STRING(""));
    }
    else
    {
        StringCopy(tag, GetTargetTag(battler, move));
    }
    DrawHeader(shownMove, type, category, tag);

    if (accuracy != 0 && foeCount != 0)
        accuracy = JadeMoveInfo_GetAccuracy(battler, powerTarget, move);

    if (estimate)
    {
        UseKnownBattlerData(&saved);
        if (gimmick != GIMMICK_DYNAMAX && GetActiveGimmick(battler) != GIMMICK_DYNAMAX && foeCount != 0)
            power = EstimatePower(battler, powerTarget, move, gimmick);
        else
            power = basePower;
        for (u32 i = 0; i < foeCount; i++)
            DrawDamageRow(i, battler, foes[i], move, gimmick);
        RestoreTrueBattlerData(&saved);
    }
    DrawNumbers(basePower, estimate ? power : basePower, accuracy, category == DAMAGE_CATEGORY_STATUS);

    if (category == DAMAGE_CATEGORY_STATUS)
    {
        if (GetMoveEffect(move) == EFFECT_STAT_CHANGE && DrawStatChangeRows(battler, move))
            ;
        else if (GetMoveEffect(move) == EFFECT_SKILL_SWAP && DrawSkillSwapRows(battler))
            ;
        else
            DrawDescription(move);
    }
    else if (!estimate)
    {
        DrawDescription(move);
    }

    if (IsBarMode())
    {
        CopyBarToVram();
        if (sPanel->barPending == BAR_WAIT_DRAW)
            EnableBar(); // BG2 comes on with the bar three frames later
    }
    else
    {
        PutWindowTilemap(sPanel->windowId);
        CopyWindowToVram(sPanel->windowId, COPYWIN_FULL);
    }

    // the "L Move info" prompt sits where the panel is (it comes back when target selection is left with B)
    if (gBattleStruct->moveInfoSpriteId != MAX_SPRITES && !gSprites[gBattleStruct->moveInfoSpriteId].invisible)
    {
        gSprites[gBattleStruct->moveInfoSpriteId].invisible = TRUE;
        sPanel->promptHidden = TRUE;
    }
}

void JadeMoveInfo_Show(enum BattlerId battler)
{
    if (sPanel != NULL && sPanel->closeStep > CLOSE_FADE_STEPS) // L again with BG2 already off: start afresh
    {
        JadeMoveInfo_Hide();
    }
    else if (sPanel != NULL && sPanel->closeStep > 0) // L again during the fade: the bar rises again from here
    {
        SetGpuReg(REG_OFFSET_BLDCNT, sPanel->bldcnt);
        SetGpuReg(REG_OFFSET_BLDALPHA, sPanel->bldalpha);
        sPanel->closeStep = 0;
        JadeBattleUi_SetMoveBarMode(JADE_MOVE_BAR_HIDDEN);
    }
    if (sPanel == NULL && !OpenPanel())
        return;
    if (IsBarMode() && sPanel->barTarget != BAR_OPEN_TOP) // opened again while it slid down
    {
        sPanel->barTarget = BAR_OPEN_TOP;
        if (!FuncIsActiveTask(Task_SlideBar))
            CreateTask(Task_SlideBar, 4);
    }
    sPanel->focus = MAX_BATTLERS_COUNT;
    DrawPanel(battler);
}

void JadeMoveInfo_ShowTarget(enum BattlerId battler, enum BattlerId target)
{
    if (sPanel == NULL)
        return;
    sPanel->focus = target;
    DrawPanel(battler);
}

bool32 JadeMoveInfo_IsOpen(void)
{
    return sPanel != NULL;
}
