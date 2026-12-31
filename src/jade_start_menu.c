#include "global.h"
#include "jade_start_menu.h"
#include "jade_quests.h"
#include "battle_pyramid.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "malloc.h"
#include "map_name_popup.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/battle_frontier.h"

// Project Jade, goal 21 (G21-c, flow 95): the start menu as a full-screen grid in teal jade.
//
// Everything is drawn on BG0 (the field's text layer), which is scrolled 4 px left so that rows of 1-5 cards
// centre exactly. Layout (tiles): top bar rows 0-2, cards 5x6 tiles with a 1-tile gap (rows 4-9 and 11-16, or
// 7-12 for a single row), bottom bar rows 18-19, stripes everywhere else.
//  - Card frames and stripes are shared tiles (chrome.png); a card's bottom two rows are its label window,
//    whose pixels come from card_label.png with the stripes filled in for its position.
//  - Icons are BG0 tiles too (9 per card) in BG palettes 14/15, the window palettes, which are reloaded on close.
//  - See-through: BG0 is alpha-blended over the field at 5/16 (31%, the user's pick). The cards sit in the OBJ
//    window (one invisible card-shaped sprite each) and the bars in WIN0/WIN1, where colour effects are off, so
//    only the stripes blend. Dark maps (Flash, Battle Pyramid) drive WIN0 per scanline: there the menu is solid.

#define TILE_SHARED 0x001   // 24 tiles (chrome.png)
#define TILE_TOPBAR 0x020   // 30x3
#define TILE_BOTBAR 0x07A   // 30x2
#define TILE_LABELS 0x0B6   // 10 x 5x2
#define TILE_ICONS  0x11A   // 10 x 3x3, up to 0x17B; the message box window starts at 0x194

#define PAL_CHROME 13
#define PAL_ICONS  14       // and 15

// chrome.png tile order
#define CHROME_STRIPE   0   // + phase 0..2
#define CHROME_BAR      3
#define CHROME_BAR_LOW  4   // line on the last pixel row
#define CHROME_BAR_HIGH 5   // line on the first pixel row
#define CHROME_CARD     6   // normal card; the selected card follows at +9
#define CARD_TL 0           // + phase
#define CARD_T  3
#define CARD_TR 4           // + phase
#define CARD_L  7
#define CARD_R  8

#define COL_STRIPE_A 4
#define COL_STRIPE_B 5

#define BG0_SCROLL_X 4
#define BLEND_EVA    5      // 31% (user, 2026-12-24)

#define TAG_CARD_MASK 0x7A40

#define CARD_W 5
#define CARD_H 6

struct JadeStartMenu
{
    u8 count;
    u8 cursor;
    bool8 dark;
    u8 icons[JADE_SM_MAX_ENTRIES];
    const u8 *labels[JADE_SM_MAX_ENTRIES];
    u8 labelWin[JADE_SM_MAX_ENTRIES];
    u8 maskSprite[JADE_SM_MAX_ENTRIES];
    u8 topWin;
    u8 bottomWin;
    u8 regTask;
    u16 savedRegs[9];
    u8 iconTiles[JADE_SM_MAX_ENTRIES][9 * TILE_SIZE_4BPP] __attribute__((aligned(4)));
};

static EWRAM_DATA struct JadeStartMenu *sMenu = NULL;

static const u16 sChrome_Pal[] = INCGFX_U16("graphics/jade/start_menu/chrome.png", ".gbapal");
static const u32 sChrome_Gfx[] = INCGFX_U32("graphics/jade/start_menu/chrome.png", ".4bpp");
static const u32 sCardLabel_Gfx[] = INCGFX_U32("graphics/jade/start_menu/card_label.png", ".4bpp");
static const u32 sCardMask_Gfx[] = INCGFX_U32("graphics/jade/start_menu/card_mask.png", ".4bpp");
static const u16 sIconsA_Pal[] = INCGFX_U16("graphics/jade/start_menu/icons_a.png", ".gbapal");
static const u32 sIconsA_Gfx[] = INCGFX_U32("graphics/jade/start_menu/icons_a.png", ".4bpp");
static const u16 sIconsB_Pal[] = INCGFX_U16("graphics/jade/start_menu/icons_b.png", ".gbapal");
static const u32 sIconsB_Gfx[] = INCGFX_U32("graphics/jade/start_menu/icons_b.png", ".4bpp");

#include "data/jade_start_menu_icons.h"

static const u8 sColors_Bar[] = {6, 1, 8};
static const u8 sColors_Label[] = {9, 11, 12};
static const u8 sColors_LabelSelected[] = {1, 15, 3};

static const u16 sSavedRegOffsets[] = {
    REG_OFFSET_DISPCNT, REG_OFFSET_WININ, REG_OFFSET_WINOUT, REG_OFFSET_WIN0H, REG_OFFSET_WIN0V,
    REG_OFFSET_WIN1H, REG_OFFSET_WIN1V, REG_OFFSET_BLDCNT, REG_OFFSET_BLDALPHA,
};

static const struct OamData sOam_CardMask = {
    .objMode = ST_OAM_OBJ_WINDOW,
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 0,
};

static const struct SpriteSheet sSpriteSheet_CardMask = {sCardMask_Gfx, 64 * 64 / 2, TAG_CARD_MASK};

static const struct SpriteTemplate sSpriteTemplate_CardMask = {
    .tileTag = TAG_CARD_MASK,
    .paletteTag = TAG_NONE,
    .oam = &sOam_CardMask,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static u8 RowCount(u8 count, u8 row)
{
    if (row == 0)
        return min(count, JADE_SM_COLUMNS);
    return count > JADE_SM_COLUMNS ? count - JADE_SM_COLUMNS : 0;
}

void JadeStartMenu_GetCardTile(u8 index, u8 count, u8 *col, u8 *row)
{
    u8 r = index / JADE_SM_COLUMNS;
    u8 c = index % JADE_SM_COLUMNS;

    *col = 16 - 3 * RowCount(count, r) + 6 * c;
    if (count > JADE_SM_COLUMNS)
        *row = (r == 0) ? 4 : 11;
    else
        *row = 7;
}

u8 JadeStartMenu_Move(u8 cursor, u8 count, s8 dx, s8 dy)
{
    u8 r, target, best, col, row, i;
    s32 bestDist;

    if (count == 0)
        return 0;
    if (dx > 0)
        return (cursor + 1) % count;
    if (dx < 0)
        return (cursor + count - 1) % count;
    if (dy == 0 || count <= JADE_SM_COLUMNS)
        return cursor;

    r = cursor / JADE_SM_COLUMNS;
    target = 1 - r;  // two rows: up and down both lead to the other row
    JadeStartMenu_GetCardTile(cursor, count, &col, &row);
    best = 0;
    bestDist = 0x7FFF;
    for (i = 0; i < RowCount(count, target); i++)
    {
        u8 col2, row2;
        s32 dist;

        JadeStartMenu_GetCardTile(target * JADE_SM_COLUMNS + i, count, &col2, &row2);
        dist = (col2 > col) ? col2 - col : col - col2;
        if (dist < bestDist)
        {
            bestDist = dist;
            best = i;
        }
    }
    return target * JADE_SM_COLUMNS + best;
}

bool32 JadeStartMenu_IsOpen(void)
{
    return sMenu != NULL;
}

static u32 Phase(u32 col, u32 row)
{
    return (col + row) % 3;
}

// Project Jade (S-10): the stripes along one 8-pixel row of a tile, as a 4bpp word (pixel i in nibble i), for
// (x + y) % 12 == k at its first pixel: colour A where (x + y) / 6 is odd, B where it is even
static u32 StripeRow(u32 k)
{
    u32 i, word = 0;

    for (i = 0; i < 8; i++, k = (k == 11) ? 0 : k + 1)
        word |= (u32)(k >= 6 ? COL_STRIPE_A : COL_STRIPE_B) << (i * 4);
    return word;
}

static void PutTile(u16 *map, u32 col, u32 row, u32 tile, u32 pal)
{
    map[row * 32 + col] = tile | (pal << 12);
}

static void DrawCardFrame(u16 *map, u8 index, bool32 selected)
{
    u8 col, row, i;
    u32 base = TILE_SHARED + CHROME_CARD + (selected ? 9 : 0);

    JadeStartMenu_GetCardTile(index, sMenu->count, &col, &row);
    PutTile(map, col, row, base + CARD_TL + Phase(col, row), PAL_CHROME);
    for (i = 1; i < CARD_W - 1; i++)
        PutTile(map, col + i, row, base + CARD_T, PAL_CHROME);
    PutTile(map, col + CARD_W - 1, row, base + CARD_TR + Phase(col + CARD_W - 1, row), PAL_CHROME);
    for (i = 1; i <= 3; i++)
    {
        PutTile(map, col, row + i, base + CARD_L, PAL_CHROME);
        PutTile(map, col + CARD_W - 1, row + i, base + CARD_R, PAL_CHROME);
    }
}

static void DrawIcon(u16 *map, u8 index, bool32 selected)
{
    u8 col, row, r, c;
    u32 i;
    u8 strip = sJadeSmIconStrip[sMenu->icons[index]][0];
    u8 frame = sJadeSmIconStrip[sMenu->icons[index]][1];
    const u8 *src = (const u8 *)(strip ? sIconsB_Gfx : sIconsA_Gfx) + frame * 9 * TILE_SIZE_4BPP;
    u8 *dst = sMenu->iconTiles[index];
    u8 bg = selected ? 2 : 1;  // the card's fill (1) or the selected card's cream (2), in both icon palettes

    for (i = 0; i < 9 * TILE_SIZE_4BPP; i++)
    {
        u8 lo = src[i] & 0xF, hi = src[i] >> 4;
        dst[i] = (lo ? lo : bg) | ((hi ? hi : bg) << 4);
    }
    LoadBgTiles(0, dst, 9 * TILE_SIZE_4BPP, TILE_ICONS + index * 9);

    JadeStartMenu_GetCardTile(index, sMenu->count, &col, &row);
    for (r = 0; r < 3; r++)
        for (c = 0; c < 3; c++)
            PutTile(map, col + 1 + c, row + 1 + r, TILE_ICONS + index * 9 + r * 3 + c, PAL_ICONS + strip);
}

static void DrawLabel(u8 index, bool32 selected)
{
    u8 col, row, fontId;
    u32 x, y, i, stripes[12];
    u8 windowId = sMenu->labelWin[index];
    u32 *dst = (u32 *)gWindows[windowId].tileData;
    const u32 *art = sCardLabel_Gfx;
    const u8 *label = sMenu->labels[index];
    u32 width;

    JadeStartMenu_GetCardTile(index, sMenu->count, &col, &row);
    // Project Jade (S-10): a word (8 pixels) at a time, the art's colour-0 nibbles filled with the stripes at the
    // card's place on screen. Pixel by pixel, with a division for each stripe, it took about a frame for 10 cards.
    for (i = 0; i < 12; i++)
        stripes[i] = StripeRow(i);
    for (y = 0; y < 16; y++)
    {
        u32 srcY = y + (selected ? 16 : 0);
        const u32 *srcRow = &art[(srcY / 8) * CARD_W * 8 + srcY % 8];
        u32 *dstRow = &dst[(y / 8) * CARD_W * 8 + y % 8];
        u32 k = (col * 8 + (row + 4) * 8 + y) % 12;

        for (x = 0; x < CARD_W; x++, k = (k + 8) % 12)
        {
            u32 s = srcRow[x * 8];
            u32 set = (s | (s >> 1) | (s >> 2) | (s >> 3)) & 0x11111111; // 1 in each nibble that is not colour 0
            dstRow[x * 8] = s | (stripes[k] & ~(set * 0xF));
        }
    }
    fontId = FONT_SMALL;
    width = GetStringWidth(fontId, label, 0);
    if (width > 36)
    {
        fontId = FONT_SMALL_NARROW;
        width = GetStringWidth(fontId, label, 0);
    }
    AddTextPrinterParameterized3(windowId, fontId, (CARD_W * 8 - width) / 2, 1,
                                 selected ? sColors_LabelSelected : sColors_Label, TEXT_SKIP_DRAW, label);
    CopyWindowToVram(windowId, COPYWIN_GFX);
}

static void DrawCard(u16 *map, u8 index, bool32 selected)
{
    DrawCardFrame(map, index, selected);
    DrawIcon(map, index, selected);
    DrawLabel(index, selected);
}

static void Task_KeepBlend(u8 taskId)
{
    // Weather may rewrite the blend registers while the menu is open.
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2
                               | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_OBJ | BLDCNT_TGT2_BD);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(BLEND_EVA, 16 - BLEND_EVA));
}

static void StartSeeThrough(void)
{
    u32 i;
    u8 col, row;

    for (i = 0; i < ARRAY_COUNT(sSavedRegOffsets); i++)
        sMenu->savedRegs[i] = GetGpuReg(sSavedRegOffsets[i]);

    LoadSpriteSheet(&sSpriteSheet_CardMask);
    for (i = 0; i < sMenu->count; i++)
    {
        JadeStartMenu_GetCardTile(i, sMenu->count, &col, &row);
        sMenu->maskSprite[i] = CreateSprite(&sSpriteTemplate_CardMask, col * 8 - BG0_SCROLL_X + 32, row * 8 + 32, 0);
    }
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, DISPLAY_WIDTH));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(0, 24));
    SetGpuReg(REG_OFFSET_WIN1H, WIN_RANGE(0, DISPLAY_WIDTH));
    SetGpuReg(REG_OFFSET_WIN1V, WIN_RANGE(144, DISPLAY_HEIGHT));
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN1_BG_ALL | WININ_WIN1_OBJ);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR
                               | WINOUT_WINOBJ_BG_ALL | WINOUT_WINOBJ_OBJ);
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_WIN1_ON | DISPCNT_OBJWIN_ON);
    Task_KeepBlend(0);
    sMenu->regTask = CreateTask(Task_KeepBlend, 250);
}

static void StopSeeThrough(void)
{
    u32 i;

    for (i = 0; i < sMenu->count; i++)
    {
        if (sMenu->maskSprite[i] < MAX_SPRITES)
            DestroySprite(&gSprites[sMenu->maskSprite[i]]);
    }
    FreeSpriteTilesByTag(TAG_CARD_MASK);
    DestroyTask(sMenu->regTask);
    for (i = 0; i < ARRAY_COUNT(sSavedRegOffsets); i++)
        SetGpuReg(sSavedRegOffsets[i], sMenu->savedRegs[i]);
}

static u8 AddMenuWindow(u8 left, u8 top, u8 width, u8 height, u16 baseBlock)
{
    struct WindowTemplate template = {
        .bg = 0,
        .tilemapLeft = left,
        .tilemapTop = top,
        .width = width,
        .height = height,
        .paletteNum = PAL_CHROME,
        .baseBlock = baseBlock,
    };
    return AddWindow(&template);
}

// Project Jade (G19-a): the current objective (the tracked quest's stage) on the right of the bottom bar, cut short
// with "..." if it doesn't fit. Only once the quest log exists (the PokéNav).
static void DrawObjective(u8 windowId, u32 left)
{
    static const u8 sText_Ellipsis[] = _("...");
    u32 quest, right = 234 + BG0_SCROLL_X, width, i;
    const u8 *objective;
    u8 text[64];

    if (!JadeQuests_HasLog() || (quest = JadeQuests_GetTracked()) >= JADE_QUEST_COUNT)
        return;
    objective = JadeQuests_GetObjective(quest);
    if (objective == NULL || left + 24 >= right)
        return;
    width = right - left - 8;
    StringCopyN(text, objective, sizeof(text) - 4);
    text[sizeof(text) - 4] = EOS;
    if (GetStringWidth(FONT_SMALL_NARROW, text, 0) > width)
    {
        for (i = StringLength(text); i > 0; i--)
        {
            StringCopy(&text[i], sText_Ellipsis);
            if (GetStringWidth(FONT_SMALL_NARROW, text, 0) <= width)
                break;
        }
    }
    i = right - GetStringWidth(FONT_SMALL_NARROW, text, 0);
    FillWindowPixelRect(windowId, PIXEL_FILL(13), i - 7, 6, 1, 7); // a small orange arrow
    FillWindowPixelRect(windowId, PIXEL_FILL(13), i - 6, 7, 1, 5);
    FillWindowPixelRect(windowId, PIXEL_FILL(13), i - 5, 8, 1, 3);
    FillWindowPixelRect(windowId, PIXEL_FILL(13), i - 4, 9, 1, 1);
    AddTextPrinterParameterized3(windowId, FONT_SMALL_NARROW, i, 2, sColors_Bar, TEXT_SKIP_DRAW, text);
}

void JadeStartMenu_Open(const u8 *icons, const u8 *const *labels, u8 count, u8 cursor,
                        const u8 *topLeft, const u8 *topRight, const u8 *hints)
{
    u16 *map;
    u32 i, col, row;
    u8 cardCol, cardRow;

    // A menu still recorded here was left by a screen change that already reset sprites and windows.
    if (sMenu != NULL)
        Free(sMenu);
    sMenu = AllocZeroed(sizeof(*sMenu));
    if (count > JADE_SM_MAX_ENTRIES)
        count = JADE_SM_MAX_ENTRIES;
    sMenu->count = count;
    sMenu->cursor = (cursor < count) ? cursor : 0;
    for (i = 0; i < count; i++)
    {
        sMenu->icons[i] = icons[i];
        sMenu->labels[i] = labels[i];
    }
    sMenu->dark = (GetFlashLevel() != 0 || CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE);

    HideMapNamePopUpWindow();
    LoadBgTiles(0, sChrome_Gfx, 24 * TILE_SIZE_4BPP, TILE_SHARED);
    LoadPalette(sChrome_Pal, BG_PLTT_ID(PAL_CHROME), PLTT_SIZE_4BPP);
    LoadPalette(sIconsA_Pal, BG_PLTT_ID(PAL_ICONS), PLTT_SIZE_4BPP);
    LoadPalette(sIconsB_Pal, BG_PLTT_ID(PAL_ICONS + 1), PLTT_SIZE_4BPP);

    map = GetBgTilemapBuffer(0);
    for (row = 0; row < 20; row++)
    {
        for (col = 0; col < 32; col++)
        {
            u32 tile;
            if (row <= 1 || row == 19)
                tile = CHROME_BAR;
            else if (row == 2)
                tile = CHROME_BAR_LOW;
            else if (row == 18)
                tile = CHROME_BAR_HIGH;
            else
                tile = CHROME_STRIPE + Phase(col, row);
            PutTile(map, col, row, TILE_SHARED + tile, PAL_CHROME);
        }
    }

    sMenu->topWin = AddMenuWindow(0, 0, 30, 3, TILE_TOPBAR);
    FillWindowPixelBuffer(sMenu->topWin, PIXEL_FILL(6));
    FillWindowPixelRect(sMenu->topWin, PIXEL_FILL(7), 0, 23, 240, 1);
    AddTextPrinterParameterized3(sMenu->topWin, FONT_NORMAL, 6 + BG0_SCROLL_X, 4, sColors_Bar, TEXT_SKIP_DRAW, topLeft);
    if (topRight != NULL)
        AddTextPrinterParameterized3(sMenu->topWin, FONT_NORMAL, 234 + BG0_SCROLL_X - GetStringWidth(FONT_NORMAL, topRight, 0),
                                     4, sColors_Bar, TEXT_SKIP_DRAW, topRight);
    PutWindowTilemap(sMenu->topWin);
    CopyWindowToVram(sMenu->topWin, COPYWIN_GFX);

    sMenu->bottomWin = AddMenuWindow(0, 18, 30, 2, TILE_BOTBAR);
    FillWindowPixelBuffer(sMenu->bottomWin, PIXEL_FILL(6));
    FillWindowPixelRect(sMenu->bottomWin, PIXEL_FILL(7), 0, 0, 240, 1);
    AddTextPrinterParameterized3(sMenu->bottomWin, FONT_SMALL, 6 + BG0_SCROLL_X, 2, sColors_Bar, TEXT_SKIP_DRAW, hints);
    DrawObjective(sMenu->bottomWin, 6 + BG0_SCROLL_X + GetStringWidth(FONT_SMALL, hints, 0) + 12);
    PutWindowTilemap(sMenu->bottomWin);
    CopyWindowToVram(sMenu->bottomWin, COPYWIN_GFX);

    for (i = 0; i < count; i++)
    {
        JadeStartMenu_GetCardTile(i, count, &cardCol, &cardRow);
        sMenu->labelWin[i] = AddMenuWindow(cardCol, cardRow + 4, CARD_W, 2, TILE_LABELS + i * 10);
        PutWindowTilemap(sMenu->labelWin[i]);
        DrawCard(map, i, i == sMenu->cursor);
    }
    CopyBgTilemapBufferToVram(0);

    ChangeBgX(0, BG0_SCROLL_X << 8, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    if (!sMenu->dark)
        StartSeeThrough();
}

void JadeStartMenu_SetCursor(u8 cursor)
{
    u16 *map;

    if (sMenu == NULL || cursor >= sMenu->count || cursor == sMenu->cursor)
        return;
    map = GetBgTilemapBuffer(0);
    DrawCard(map, sMenu->cursor, FALSE);
    sMenu->cursor = cursor;
    DrawCard(map, cursor, TRUE);
    CopyBgTilemapBufferToVram(0);
}

void JadeStartMenu_Close(void)
{
    u32 i;

    if (sMenu == NULL)
        return;
    if (!sMenu->dark)
        StopSeeThrough();
    for (i = 0; i < sMenu->count; i++)
        RemoveWindow(sMenu->labelWin[i]);
    RemoveWindow(sMenu->topWin);
    RemoveWindow(sMenu->bottomWin);
    FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 32, 20);
    CopyBgTilemapBufferToVram(0);
    ChangeBgX(0, 0, BG_COORD_SET);
    LoadMessageBoxAndBorderGfx();  // the window palettes 14/15 held the icon palettes
    Free(sMenu);
    sMenu = NULL;
}
