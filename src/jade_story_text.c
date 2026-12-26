// Project Jade: story text on a black screen (include/jade_story_text.h). First used by the Theta chapter (G10-k
// T8): after the catch, the way home, before the summit scene. A page may carry glimpses (pictures of maps under
// its text, each shown once, with shards falling over them like ash); such a page turns by itself after the last.
#include "global.h"
#include "bg.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "overworld.h"
#include "palette.h"
#include "random.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "trig.h"
#include "util.h"
#include "window.h"
#include "menu.h"
#include "jade_story_text.h"
#include "constants/rgb.h"

#define MIN_FRAMES 40           // a page stays at least this long before a press turns it
#define LINE_HEIGHT 16
#define WIN_WIDTH 30            // one window over the whole screen (tiles 1-600 of BG0's char blocks 0-1)
#define WIN_HEIGHT 20
#define PLAIN_CENTER_Y 80       // text without glimpses: centred on the screen
#define GLIMPSE_TEXT_CENTER_Y 20    // with glimpses: in the rows above the picture

#define GLIMPSE_X 0             // tiles: the picture fills the screen's width below the text
#define GLIMPSE_Y 5
#define GLIMPSE_SHOW 140        // frames each glimpse stays; after the last the page turns by itself
#define GLIMPSE_FADE_STEP 2     // coefficient per frame (of 16) for the cut between glimpses
#define PANEL_LEFT (GLIMPSE_X * 8)
#define PANEL_TOP (GLIMPSE_Y * 8)

#define NUM_SHARDS 20
#define TAG_SHARD 0x7A40

#include "data/jade_story_glimpses.h"

#define PANEL_RIGHT ((GLIMPSE_X + GLIMPSE_W_TILES) * 8)
#define PANEL_BOTTOM ((GLIMPSE_Y + GLIMPSE_H_TILES) * 8)

enum
{
    STORY_INIT,
    STORY_DRAW,
    STORY_FADE_IN,
    STORY_WAIT,
    STORY_FADE_OUT,
    STORY_END,
};

enum
{
    GLIMPSE_STATE_SHOW,
    GLIMPSE_STATE_OUT,
    GLIMPSE_STATE_IN,
};

static EWRAM_DATA const u8 *const *sPages = NULL;
static EWRAM_DATA const struct JadeStoryPage *sPagesEx = NULL;
static EWRAM_DATA u8 sPageCount = 0;
static EWRAM_DATA u8 sPage = 0;
static EWRAM_DATA u8 sState = 0;
static EWRAM_DATA u16 sTimer = 0;
static EWRAM_DATA MainCallback sStoryNext = NULL;
static EWRAM_DATA u8 sGlimpse = 0;
static EWRAM_DATA u8 sGlimpseState = 0;
static EWRAM_DATA u8 sGlimpseCoeff = 0;
static EWRAM_DATA u16 sGlimpseTimer = 0;
static EWRAM_DATA u8 sShardIds[NUM_SHARDS] = {0};
static EWRAM_DATA bool8 sShardsShown = FALSE;

static const struct BgTemplate sStoryBgs[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0,
    },
    {
        .bg = 1,
        .charBaseIndex = 2,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0,
    },
};

static const struct WindowTemplate sStoryWindows[] =
{
    {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = WIN_WIDTH,
        .height = WIN_HEIGHT,
        .paletteNum = 15,
        .baseBlock = 1,
    },
    DUMMY_WIN_TEMPLATE,
};

static const u16 sStoryPal[16] = {RGB_BLACK, RGB_WHITE, RGB(9, 9, 12)};
static const u8 sStoryColors[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY};

static const struct OamData sOamShard =
{
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 1,
};

static void SpriteCB_Shard(struct Sprite *sprite);

static const union AnimCmd sAnim_ShardTwinkle[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnims_Shard[] = {sAnim_ShardTwinkle};

static const struct SpriteTemplate sShardTemplate =
{
    .tileTag = TAG_SHARD,
    .paletteTag = TAG_SHARD,
    .oam = &sOamShard,
    .anims = sAnims_Shard,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Shard,
};

static void CB2_JadeStoryText(void);

static void StartStory(void (*next)(void))
{
    sPage = 0;
    sState = STORY_INIT;
    sStoryNext = next;
    gMain.state = 0;
    SetMainCallback2(CB2_JadeStoryText);
}

void JadeStoryText_Start(const u8 *const *pages, u32 count, void (*next)(void))
{
    sPages = pages;
    sPagesEx = NULL;
    sPageCount = count;
    StartStory(next);
}

void JadeStoryText_StartPages(const struct JadeStoryPage *pages, u32 count, void (*next)(void))
{
    sPages = NULL;
    sPagesEx = pages;
    sPageCount = count;
    StartStory(next);
}

static const u8 *PageText(void)
{
    return sPagesEx != NULL ? sPagesEx[sPage].text : sPages[sPage];
}

static u32 PageGlimpseCount(void)
{
    return sPagesEx != NULL ? sPagesEx[sPage].glimpseCount : 0;
}

static void VBlankCB_JadeStoryText(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

// ------------------------------------------------------------------ glimpses
// One glimpse into BG1: its tiles from tile 1 (tile 0 stays empty), its tilemap at (GLIMPSE_X, GLIMPSE_Y), its
// palettes at BG palette 1 on, held at the given fade (16: black) until the fade brings them in.
static void LoadGlimpse(u32 n, u32 coeff)
{
    const struct JadeStoryGlimpse *g = &sPagesEx[sPage].glimpses[n];
    u16 *map = GetBgTilemapBuffer(1);

    LoadBgTiles(1, g->tiles, g->tilesSize, 1);
    for (u32 y = 0; y < GLIMPSE_H_TILES; y++)
    {
        for (u32 x = 0; x < GLIMPSE_W_TILES; x++)
            map[(GLIMPSE_Y + y) * 32 + GLIMPSE_X + x] = g->map[y * GLIMPSE_W_TILES + x] + 1;
    }
    CopyBgTilemapBufferToVram(1);
    LoadPalette(g->pals, BG_PLTT_ID(GLIMPSE_FIRST_PAL), g->numPals * PLTT_SIZE_4BPP);
    BlendPalette(BG_PLTT_ID(GLIMPSE_FIRST_PAL), g->numPals * 16, coeff, RGB_BLACK);
}

static void ClearGlimpse(void)
{
    FillBgTilemapBufferRect_Palette0(1, 0, 0, 0, 32, 32);
    CopyBgTilemapBufferToVram(1);
}

// A shard falls slowly with a little sway, twinkling; below the picture it starts again above it, somewhere else.
#define sY      data[0]     // 1/16 px
#define sSpeed  data[1]     // 1/16 px a frame
#define sBaseX  data[2]
#define sPhase  data[3]
#define sSway   data[4]

static void ResetShard(struct Sprite *sprite, bool32 anywhere)
{
    sprite->sBaseX = PANEL_LEFT + 4 + Random() % (PANEL_RIGHT - PANEL_LEFT - 8);
    sprite->sY = (anywhere ? PANEL_TOP + Random() % (PANEL_BOTTOM - PANEL_TOP) : PANEL_TOP - 4 - Random() % 24) * 16;
    sprite->sSpeed = 5 + Random() % 6;
    sprite->sPhase = Random() % 256;
    sprite->sSway = 3 + Random() % 4;
}

static void SpriteCB_Shard(struct Sprite *sprite)
{
    s32 y;

    sprite->sY += sprite->sSpeed;
    sprite->sPhase = (sprite->sPhase + 2) & 0xFF;
    y = sprite->sY / 16;
    if (y > PANEL_BOTTOM - 4)
    {
        ResetShard(sprite, FALSE);
        y = sprite->sY / 16;
    }
    sprite->x = sprite->sBaseX + Sin(sprite->sPhase, sprite->sSway);
    sprite->y = y;
    sprite->invisible = y < PANEL_TOP + 4 || sprite->x < PANEL_LEFT + 4 || sprite->x > PANEL_RIGHT - 4;
}

static void ShowShards(void)
{
    struct SpriteSheet sheet = {sGlimpseShardTiles, sizeof(sGlimpseShardTiles), TAG_SHARD};
    struct SpritePalette pal = {sGlimpseShardPal, TAG_SHARD};

    if (sShardsShown)
        return;
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&pal);
    BlendPalette(OBJ_PLTT_ID(IndexOfSpritePaletteTag(TAG_SHARD)), 16, 16, RGB_BLACK);
    for (u32 i = 0; i < NUM_SHARDS; i++)
    {
        u8 id = CreateSprite(&sShardTemplate, 0, 0, 0);

        sShardIds[i] = id;
        if (id < MAX_SPRITES)
        {
            ResetShard(&gSprites[id], TRUE);
            SeekSpriteAnim(&gSprites[id], Random() % 4);    // not all twinkling together
            SpriteCB_Shard(&gSprites[id]);
        }
    }
    sShardsShown = TRUE;
}

static void HideShards(void)
{
    if (!sShardsShown)
        return;
    for (u32 i = 0; i < NUM_SHARDS; i++)
    {
        if (sShardIds[i] < MAX_SPRITES)
            DestroySprite(&gSprites[sShardIds[i]]);
    }
    FreeSpriteTilesByTag(TAG_SHARD);
    FreeSpritePaletteByTag(TAG_SHARD);
    sShardsShown = FALSE;
}

// While the page waits: each glimpse stays a while, then a quick cut through black to the next. TRUE once the
// last one has had its time: the page turns (user, 2026-12-26: no cycling, no waiting for a press).
static bool32 UpdateGlimpses(void)
{
    u32 count = PageGlimpseCount();
    const struct JadeStoryGlimpse *g;

    g = &sPagesEx[sPage].glimpses[sGlimpse];
    switch (sGlimpseState)
    {
    case GLIMPSE_STATE_SHOW:
        if (++sGlimpseTimer >= GLIMPSE_SHOW)
        {
            if (sGlimpse + 1 >= count)
                return TRUE;
            sGlimpseCoeff = 0;
            sGlimpseState = GLIMPSE_STATE_OUT;
        }
        break;
    case GLIMPSE_STATE_OUT:
        sGlimpseCoeff += GLIMPSE_FADE_STEP;
        BlendPalette(BG_PLTT_ID(GLIMPSE_FIRST_PAL), g->numPals * 16, sGlimpseCoeff, RGB_BLACK);
        if (sGlimpseCoeff >= 16)
        {
            sGlimpse++;
            LoadGlimpse(sGlimpse, 16);
            sGlimpseState = GLIMPSE_STATE_IN;
        }
        break;
    case GLIMPSE_STATE_IN:
        sGlimpseCoeff -= GLIMPSE_FADE_STEP;
        BlendPalette(BG_PLTT_ID(GLIMPSE_FIRST_PAL), g->numPals * 16, sGlimpseCoeff, RGB_BLACK);
        if (sGlimpseCoeff == 0)
        {
            sGlimpseTimer = 0;
            sGlimpseState = GLIMPSE_STATE_SHOW;
        }
        break;
    }
    return FALSE;
}

// ------------------------------------------------------------------ the page
// Each line centred, the block centred where the page puts its text.
static void DrawPage(void)
{
    u8 line[128];
    const u8 *s;
    u32 lines = 1, width = sStoryWindows[0].width * 8;
    s32 y;
    bool32 glimpses = PageGlimpseCount() != 0;

    StringExpandPlaceholders(gStringVar4, PageText());
    for (s = gStringVar4; *s != EOS; s++)
    {
        if (*s == CHAR_NEWLINE)
            lines++;
    }
    y = (glimpses ? GLIMPSE_TEXT_CENTER_Y : PLAIN_CENTER_Y) - (s32)lines * LINE_HEIGHT / 2;
    if (y < 0)
        y = 0;

    FillWindowPixelBuffer(0, PIXEL_FILL(0));
    s = gStringVar4;
    while (TRUE)
    {
        u32 n = 0;
        while (*s != EOS && *s != CHAR_NEWLINE && n < sizeof(line) - 1)
            line[n++] = *s++;
        line[n] = EOS;
        AddTextPrinterParameterized3(0, FONT_NORMAL, (width - GetStringWidth(FONT_NORMAL, line, 0)) / 2, y,
                                     sStoryColors, TEXT_SKIP_DRAW, line);
        y += LINE_HEIGHT;
        if (*s == EOS)
            break;
        s++;
    }
    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_FULL);

    if (glimpses)
    {
        sGlimpse = 0;
        sGlimpseState = GLIMPSE_STATE_SHOW;
        sGlimpseTimer = 0;
        LoadGlimpse(0, 16);
        ShowShards();
    }
    else
    {
        HideShards();
        ClearGlimpse();
    }
}

static void CB2_JadeStoryText(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    RunTextPrinters();
    UpdatePaletteFade();
    DoScheduledBgTilemapCopiesToVram();

    switch (sState)
    {
    case STORY_INIT:
        SetVBlankCallback(NULL);
        SetHBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        ScanlineEffect_Stop();
        ResetPaletteFade();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetTasks();
        DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sStoryBgs, ARRAY_COUNT(sStoryBgs));
        SetBgTilemapBuffer(0, AllocZeroed(BG_SCREEN_SIZE));
        SetBgTilemapBuffer(1, AllocZeroed(BG_SCREEN_SIZE));
        InitWindows(sStoryWindows);
        DeactivateAllTextPrinters();
        LoadPalette(sStoryPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
        LoadPalette(sStoryPal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 16, RGB_BLACK);
        for (u32 bg = 0; bg < 2; bg++)
        {
            SetGpuReg(REG_OFFSET_BG0HOFS + bg * 4, 0);
            SetGpuReg(REG_OFFSET_BG0VOFS + bg * 4, 0);
        }
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_BG1_ON);
        ShowBg(0);
        ShowBg(1);
        sShardsShown = FALSE;
        SetVBlankCallback(VBlankCB_JadeStoryText);
        sState = STORY_DRAW;
        break;
    case STORY_DRAW:
        if (gPaletteFade.active)
            break;
        DrawPage();
        BeginNormalPaletteFade(PALETTES_ALL, 1, 16, 0, RGB_BLACK);
        sTimer = 0;
        sState = STORY_FADE_IN;
        break;
    case STORY_FADE_IN:
        if (!gPaletteFade.active)
            sState = STORY_WAIT;
        break;
    case STORY_WAIT:
        if (PageGlimpseCount() != 0)
        {
            if (UpdateGlimpses())
            {
                BeginNormalPaletteFade(PALETTES_ALL, 1, 0, 16, RGB_BLACK);
                sState = STORY_FADE_OUT;
            }
        }
        else if (sTimer < MIN_FRAMES)
            sTimer++;
        else if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            BeginNormalPaletteFade(PALETTES_ALL, 1, 0, 16, RGB_BLACK);
            sState = STORY_FADE_OUT;
        }
        break;
    case STORY_FADE_OUT:
        if (gPaletteFade.active)
            break;
        if (++sPage < sPageCount)
        {
            sState = STORY_DRAW;
            break;
        }
        sState = STORY_END;
        break;
    case STORY_END:
        HideShards();
        FreeAllWindowBuffers();
        for (u32 bg = 0; bg < 2; bg++)
        {
            Free(GetBgTilemapBuffer(bg));
            UnsetBgTilemapBuffer(bg);
        }
        SetMainCallback2(sStoryNext != NULL ? sStoryNext : CB2_ReturnToFieldContinueScriptPlayMapMusic);
        sStoryNext = NULL;
        break;
    }
}

// ------------------------------------------------------------------ G10-k T8: the way home
static const u8 sText_Home1[] = _("The great meteor was gone.\nIts pieces streaked through the sky\nabove HOENN like shooting stars.");
static const u8 sText_Home2[] = _("With THETA-DEOXYS caught, the\nmeteor invasion was over.");
// User, 2026-12-26: the shards carry Mega energy, the sign that Mega Stones lie all over Hoenn.
static const u8 sText_HomeShards[] = _("Meteor shards rained down on HOENN,\nglowing with a mysterious MEGA energy…");
static const u8 sText_Home3[] = _("RAYQUAZA's Mega glow faded.\nWith {PLAYER} on its back, it dove\nthrough the clouds, all the way home\nto the top of SKY PILLAR…");
static const struct JadeStoryPage sHomePages[] =
{
    {sText_Home1},
    {sText_Home2},
    {sText_HomeShards, sThetaShardGlimpses, ARRAY_COUNT(sThetaShardGlimpses)},
    {sText_Home3},
};

void CB2_JadeTheta_HomeText(void)
{
    JadeStoryText_StartPages(sHomePages, ARRAY_COUNT(sHomePages), CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

#define tState data[0]
static void Task_JadeThetaHomeTextFadeOut(u8 taskId)
{
    switch (gTasks[taskId].tState)
    {
    case 0:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].tState++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
            CleanupOverworldWindowsAndTilemaps();
            DestroyTask(taskId);
            CB2_JadeTheta_HomeText();
        }
        break;
    }
}
#undef tState

void JadeTheta_ShowHomeText(void)
{
    CreateTask(Task_JadeThetaHomeTextFadeOut, 10);
}
