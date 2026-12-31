#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_anim_speed.h"
#include "palette.h"
#include "sprite.h"
#include "trig.h"
#include "jade_battle_weather.h"
#include "constants/battle.h"
#include "constants/rgb.h"

// Project Jade: weather that stays on screen for the whole battle (flow 95 §11). Rain falls and splashes, snow and
// hail drift, sand and wind blow; sun and fog tint the background. It replaces the weather icon and the
// "rain continues" animation of every turn.
//
// Sprites are a shared, limited table (a full one is a crash screen in Jade): particles only appear while at least
// FREE_SLOTS_KEPT slots are free, and a full table takes a particle's slot instead of failing (sprite.c). The
// particles use their own random numbers, so the battle's never change.

extern const u8 gWeatherRainTiles[];
extern bool8 gJadeMoveBgShown;

enum
{
    KIND_NONE,
    KIND_RAIN,
    KIND_HEAVY_RAIN,
    KIND_SNOW,
    KIND_HAIL,
    KIND_SAND,
    KIND_WIND,
    KIND_SUN,
    KIND_HARSH_SUN,
    KIND_FOG,
};

#define TAG_PARTICLES   0x7830
#define TAG_RAIN        0x7831
#define TAG_PALETTE     0x7830
#define FREE_SLOTS_KEPT 12
#define FIELD_BOTTOM    112   // the text box starts here
#define BG_COLORS       (3 * 16) // the battle background's palettes 2 to 4

static const u16 sParticlesPal[] = INCGFX_U16("graphics/jade/battle_weather/particles.png", ".gbapal");
static const u32 sParticlesGfx[] = INCGFX_U32("graphics/jade/battle_weather/particles.png", ".4bpp");

static const struct SpriteSheet sRainSheet = {gWeatherRainTiles, 16 * 192 / 2, TAG_RAIN};
static const struct SpriteSheet sParticlesSheet = {sParticlesGfx, 16 * 32 / 2, TAG_PARTICLES};
static const struct SpritePalette sParticlesPalette = {sParticlesPal, TAG_PALETTE};

static const struct OamData sOam_Rain =
{
    .shape = SPRITE_SHAPE(16x32),
    .size = SPRITE_SIZE(16x32),
    .priority = 1,
};

static const struct OamData sOam_Small =
{
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 1,
};

static const struct OamData sOam_Wind =
{
    .shape = SPRITE_SHAPE(16x8),
    .size = SPRITE_SIZE(16x8),
    .priority = 1,
};

// Emerald's own rain frames (field_weather_effect.c): a falling streak, then a splash
static const union AnimCmd sAnim_RainFall[] = {ANIMCMD_FRAME(0, 16), ANIMCMD_JUMP(0)};
static const union AnimCmd sAnim_RainSplash[] = {ANIMCMD_FRAME(8, 3), ANIMCMD_FRAME(32, 2), ANIMCMD_FRAME(40, 2), ANIMCMD_END};
static const union AnimCmd sAnim_HeavySplash[] = {ANIMCMD_FRAME(8, 3), ANIMCMD_FRAME(16, 3), ANIMCMD_FRAME(24, 4), ANIMCMD_END};
static const union AnimCmd *const sAnims_Rain[] = {sAnim_RainFall, sAnim_RainSplash, sAnim_HeavySplash};

// particles.png: snowflakes (tiles 0, 1), hail (2, 3), sand (4, 5), a wind streak (6 and 7)
static const union AnimCmd sAnim_Tile0[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sAnim_Tile1[] = {ANIMCMD_FRAME(1, 1), ANIMCMD_END};
static const union AnimCmd sAnim_Tile2[] = {ANIMCMD_FRAME(2, 1), ANIMCMD_END};
static const union AnimCmd sAnim_Tile3[] = {ANIMCMD_FRAME(3, 1), ANIMCMD_END};
static const union AnimCmd sAnim_Tile4[] = {ANIMCMD_FRAME(4, 1), ANIMCMD_END};
static const union AnimCmd sAnim_Tile5[] = {ANIMCMD_FRAME(5, 1), ANIMCMD_END};
static const union AnimCmd sAnim_Tile6[] = {ANIMCMD_FRAME(6, 1), ANIMCMD_END};
static const union AnimCmd *const sAnims_Particles[] = {sAnim_Tile0, sAnim_Tile1, sAnim_Tile2, sAnim_Tile3, sAnim_Tile4, sAnim_Tile5, sAnim_Tile6};

static void SpriteCB_Rain(struct Sprite *sprite);
static void SpriteCB_Drift(struct Sprite *sprite);

static const struct SpriteTemplate sTemplate_Rain =
{
    .tileTag = TAG_RAIN,
    .paletteTag = TAG_PALETTE,
    .oam = &sOam_Rain,
    .anims = sAnims_Rain,
    .callback = SpriteCB_Rain,
};

static const struct SpriteTemplate sTemplate_Small =
{
    .tileTag = TAG_PARTICLES,
    .paletteTag = TAG_PALETTE,
    .oam = &sOam_Small,
    .anims = sAnims_Particles,
    .callback = SpriteCB_Drift,
};

static const struct SpriteTemplate sTemplate_Wind =
{
    .tileTag = TAG_PARTICLES,
    .paletteTag = TAG_PALETTE,
    .oam = &sOam_Wind,
    .anims = sAnims_Particles,
    .callback = SpriteCB_Drift,
};

struct KindInfo
{
    u8 count;      // particles on screen at once
    u8 spawnDelay; // frames between two new ones
    u8 tintAmount; // out of 16, towards tintColor; 0 = the background as it is
    u16 tintColor;
};

static const struct KindInfo sKinds[] =
{
    [KIND_NONE]       = {0, 0, 0, 0},
    [KIND_RAIN]       = {10, 2, 2, RGB(4, 6, 10)},
    [KIND_HEAVY_RAIN] = {18, 1, 4, RGB(3, 4, 9)},
    [KIND_SNOW]       = {14, 4, 0, 0},
    [KIND_HAIL]       = {14, 2, 1, RGB(20, 24, 31)},
    [KIND_SAND]       = {24, 1, 4, RGB(26, 20, 10)},
    [KIND_WIND]       = {6, 8, 0, 0},
    [KIND_SUN]        = {0, 0, 4, RGB(31, 28, 16)},
    [KIND_HARSH_SUN]  = {0, 0, 5, RGB(31, 24, 10)},
    [KIND_FOG]        = {0, 0, 9, RGB(22, 23, 25)},
};

static EWRAM_DATA u8 sKind = 0;
static EWRAM_DATA u8 sSpawnTimer = 0;
static EWRAM_DATA bool8 sTinted = FALSE;
static EWRAM_DATA u16 sPulse = 0;
static EWRAM_DATA u32 sRandom = 0;
static EWRAM_DATA u16 sBgUntinted[BG_COLORS] = {0};
static EWRAM_DATA u16 sBgTinted[BG_COLORS] = {0};

// sprite data: position and speed in 1/16 pixels, where it lands, what it is
#define sX      data[0]
#define sY      data[1]
#define sDX     data[2]
#define sDY     data[3]
#define sGround data[4]
#define sState  data[5]
#define sWave   data[6]
#define sHeavy  data[7]

static u32 NextRandom(void)
{
    sRandom = sRandom * 1103515245 + 12345;
    return sRandom >> 16;
}

static u32 GetKind(void)
{
    u32 weather = gBattleWeather;

    if (weather & B_WEATHER_RAIN_PRIMAL)
        return KIND_HEAVY_RAIN;
    if (weather & (B_WEATHER_RAIN_NORMAL | B_WEATHER_RAIN_DOWNPOUR))
        return KIND_RAIN;
    if (weather & B_WEATHER_SUN_PRIMAL)
        return KIND_HARSH_SUN;
    if (weather & B_WEATHER_SUN_NORMAL)
        return KIND_SUN;
    if (weather & B_WEATHER_SANDSTORM)
        return KIND_SAND;
    if (weather & B_WEATHER_HAIL)
        return KIND_HAIL;
    if (weather & B_WEATHER_SNOW)
        return KIND_SNOW;
    if (weather & B_WEATHER_FOG)
        return KIND_FOG;
    if (weather & B_WEATHER_STRONG_WINDS)
        return KIND_WIND;
    return KIND_NONE;
}

static bool32 IsParticle(struct Sprite *sprite)
{
    return sprite->inUse && (sprite->callback == SpriteCB_Rain || sprite->callback == SpriteCB_Drift);
}

static void SetPosition(struct Sprite *sprite)
{
    sprite->x = sprite->sX >> 4;
    sprite->y = sprite->sY >> 4;
}

// A sped-up animation runs the sprites several times a frame (flow 30); the weather keeps its own pace, so the
// extra passes leave it alone, its sprite animation (the rain's splash) as well (user, 2026-12-30).
static bool32 IsExtraPass(struct Sprite *sprite)
{
    sprite->animPaused = gBattleAnimSpeedInExtraPass;
    return gBattleAnimSpeedInExtraPass;
}

static void SpriteCB_Rain(struct Sprite *sprite)
{
    if (IsExtraPass(sprite))
        return;
    if (sprite->sState == 0)
    {
        sprite->sX += sprite->sDX;
        sprite->sY += sprite->sDY;
        SetPosition(sprite);
        if (sprite->y >= sprite->sGround)
        {
            sprite->sState = 1;
            StartSpriteAnim(sprite, 1 + sprite->sHeavy);
        }
    }
    else if (sprite->animEnded)
    {
        DestroySprite(sprite);
    }
}

// snow, hail, sand and wind: straight on, snow and sand with a little sway
static void SpriteCB_Drift(struct Sprite *sprite)
{
    if (IsExtraPass(sprite))
        return;
    sprite->sX += sprite->sDX;
    sprite->sY += sprite->sDY;
    SetPosition(sprite);
    if (sprite->sWave)
    {
        sprite->sState = (sprite->sState + sprite->sWave) & 0xFF;
        sprite->x2 = gSineTable[sprite->sState] / 64;
    }
    if (sprite->y >= sprite->sGround || sprite->x < -16 || sprite->x > DISPLAY_WIDTH + 16)
        DestroySprite(sprite);
}

static void Spawn(u32 kind)
{
    u32 spriteId;
    s32 x, y;
    struct Sprite *sprite;

    switch (kind)
    {
    case KIND_RAIN:
    case KIND_HEAVY_RAIN:
        // Emerald's rain: down and to the left, faster when heavy
        x = NextRandom() % (DISPLAY_WIDTH + 64);
        y = -32 + (s32)(NextRandom() % 24);
        spriteId = CreateSpriteUnchecked(&sTemplate_Rain, x, y, 255);
        if (spriteId == MAX_SPRITES)
            return;
        sprite = &gSprites[spriteId];
        sprite->sHeavy = (kind == KIND_HEAVY_RAIN);
        sprite->sDX = sprite->sHeavy ? -0xA0 : -0x68;
        sprite->sDY = sprite->sHeavy ? 0x140 : 0xD0;
        sprite->sGround = 24 + NextRandom() % (FIELD_BOTTOM - 40);
        break;
    case KIND_SNOW:
    case KIND_HAIL:
        x = NextRandom() % (DISPLAY_WIDTH + 32);
        y = -8;
        spriteId = CreateSpriteUnchecked(&sTemplate_Small, x, y, 255);
        if (spriteId == MAX_SPRITES)
            return;
        sprite = &gSprites[spriteId];
        if (kind == KIND_SNOW)
        {
            StartSpriteAnim(sprite, NextRandom() % 2);
            sprite->sDX = -2 - (s32)(NextRandom() % 6);
            sprite->sDY = 6 + NextRandom() % 8;
            sprite->sWave = 2 + NextRandom() % 3;
        }
        else
        {
            StartSpriteAnim(sprite, 2 + NextRandom() % 2);
            sprite->sDX = -12 - (s32)(NextRandom() % 8);
            sprite->sDY = 40 + NextRandom() % 16;
        }
        sprite->sState = NextRandom() & 0xFF;
        sprite->sGround = FIELD_BOTTOM + 8; // under the text box
        break;
    case KIND_SAND:
        x = DISPLAY_WIDTH + 8;
        y = NextRandom() % FIELD_BOTTOM;
        spriteId = CreateSpriteUnchecked(&sTemplate_Small, x, y, 255);
        if (spriteId == MAX_SPRITES)
            return;
        sprite = &gSprites[spriteId];
        StartSpriteAnim(sprite, 4 + NextRandom() % 2);
        sprite->sDX = -64 - (s32)(NextRandom() % 40);
        sprite->sDY = 4 + NextRandom() % 10;
        sprite->sWave = 3;
        sprite->sState = NextRandom() & 0xFF;
        sprite->sGround = FIELD_BOTTOM + 8;
        break;
    case KIND_WIND:
        x = DISPLAY_WIDTH + 16;
        y = 8 + NextRandom() % (FIELD_BOTTOM - 24);
        spriteId = CreateSpriteUnchecked(&sTemplate_Wind, x, y, 255);
        if (spriteId == MAX_SPRITES)
            return;
        sprite = &gSprites[spriteId];
        StartSpriteAnim(sprite, 6);
        sprite->sDX = -96 - (s32)(NextRandom() % 48);
        sprite->sDY = 0;
        sprite->sGround = FIELD_BOTTOM + 8;
        break;
    default:
        return;
    }
    sprite->sX = x << 4;
    sprite->sY = y << 4;
}

static void DestroyParticles(void)
{
    for (u32 i = 0; i < MAX_SPRITES; i++)
        if (IsParticle(&gSprites[i]))
            DestroySprite(&gSprites[i]);
}

static void FreeGfx(void)
{
    if (IndexOfSpriteTileTag(TAG_RAIN) != 0xFF)
        FreeSpriteTilesByTag(TAG_RAIN);
    if (IndexOfSpriteTileTag(TAG_PARTICLES) != 0xFF)
        FreeSpriteTilesByTag(TAG_PARTICLES);
    if (IndexOfSpritePaletteTag(TAG_PALETTE) != 0xFF)
        FreeSpritePaletteByTag(TAG_PALETTE);
}

// TRUE when the kind's sprites and palette are in VRAM (they are lost when the battle screen is drawn again)
static bool32 LoadGfx(u32 kind)
{
    u32 tag = (kind == KIND_RAIN || kind == KIND_HEAVY_RAIN) ? TAG_RAIN : TAG_PARTICLES;

    if (IndexOfSpriteTileTag(tag) == 0xFF
     && LoadSpriteSheet(tag == TAG_RAIN ? &sRainSheet : &sParticlesSheet) == 0)
        return FALSE;
    if (IndexOfSpritePaletteTag(TAG_PALETTE) == 0xFF && LoadSpritePalette(&sParticlesPalette) == 0xFF)
        return FALSE;
    return TRUE;
}

static u32 CountSprites(u32 *particles)
{
    u32 used = 0;

    *particles = 0;
    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse)
        {
            used++;
            if (IsParticle(&gSprites[i]))
                (*particles)++;
        }
    }
    return MAX_SPRITES - used;
}

static bool32 IsPaletteQuiet(void)
{
    return !gPaletteFade.active && !gAnimScriptActive && gAnimVisualTaskCount == 0;
}

static void WriteBgColors(const u16 *colors)
{
    CpuCopy16(colors, &gPlttBufferUnfaded[BG_PLTT_ID(2)], sizeof(sBgTinted));
    CpuCopy16(colors, &gPlttBufferFaded[BG_PLTT_ID(2)], sizeof(sBgTinted));
}

// The background's tint follows the weather. A screen drawn again (after the Bag, a move that restores the
// background) brings back its own colours: they become the untinted ones, and the tint goes on top again.
static void UpdateTint(u32 kind)
{
    u32 amount = sKinds[kind].tintAmount;

    if (kind == KIND_SUN || kind == KIND_HARSH_SUN)
    {
        sPulse++;
        amount += (gSineTable[(sPulse / 2) & 0xFF] + 256) / 192; // 0 to 2
    }
    // No tint in space (user, 2026-12-31): Space Terrain's permanent sun washed the dark backdrop out yellow. The sun's
    // effects in battle stay; only the colour goes.
    if (gBattleEnvironment == BATTLE_ENVIRONMENT_SPACE)
        amount = 0;

    if (!IsPaletteQuiet())
        return;
    if (sTinted && memcmp(&gPlttBufferUnfaded[BG_PLTT_ID(2)], sBgTinted, sizeof(sBgTinted)) != 0)
        sTinted = FALSE; // drawn again: these are the background's own colours
    if (amount == 0)
    {
        if (sTinted)
            WriteBgColors(sBgUntinted);
        sTinted = FALSE;
        return;
    }
    if (!sTinted)
        CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(2)], sBgUntinted, sizeof(sBgUntinted));
    for (u32 i = 0; i < BG_COLORS; i++)
    {
        u32 c = sBgUntinted[i], t = sKinds[kind].tintColor;
        u32 r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31;

        r += (((s32)(t & 31) - (s32)r) * (s32)amount) / 16;
        g += (((s32)((t >> 5) & 31) - (s32)g) * (s32)amount) / 16;
        b += (((s32)((t >> 10) & 31) - (s32)b) * (s32)amount) / 16;
        sBgTinted[i] = RGB(r, g, b);
    }
    if (!sTinted || memcmp(&gPlttBufferUnfaded[BG_PLTT_ID(2)], sBgTinted, sizeof(sBgTinted)) != 0)
        WriteBgColors(sBgTinted);
    sTinted = TRUE;
}

// While a move shows its own background (Psychic's and the like) the particles hide and no new ones come
static void HideParticles(bool32 hide)
{
    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        if (IsParticle(&gSprites[i]))
            gSprites[i].invisible = hide;
    }
}

void JadeBattleWeather_Reset(void)
{
    gJadeMoveBgShown = FALSE;
    sKind = KIND_NONE;
    sSpawnTimer = 0;
    sTinted = FALSE;
    sRandom = 0x4A414445; // its own sequence: the battle's random numbers never move
}

void JadeBattleWeather_Update(void)
{
    u32 kind, free, particles;

    if (TESTING || gBattleAnimSpeedInExtraPass)
        return;
    kind = GetKind();
    if (kind != sKind)
    {
        DestroyParticles();
        FreeGfx();
        sKind = kind;
        sSpawnTimer = 0;
    }
    UpdateTint(kind);
    if (sKinds[kind].count == 0 || !LoadGfx(kind))
        return;
    HideParticles(gJadeMoveBgShown);
    if (gJadeMoveBgShown)
        return;
    free = CountSprites(&particles);
    if (sSpawnTimer != 0)
        sSpawnTimer--;
    if (sSpawnTimer == 0 && particles < sKinds[kind].count && free > FREE_SLOTS_KEPT)
    {
        Spawn(kind);
        sSpawnTimer = sKinds[kind].spawnDelay;
    }
}

u32 JadeBattleWeather_TakeSpriteSlot(void)
{
    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        if (IsParticle(&gSprites[i]))
        {
            DestroySprite(&gSprites[i]);
            return i;
        }
    }
    return MAX_SPRITES;
}

bool32 JadeBattleWeather_ReplacesWeatherAnims(void)
{
    return !TESTING;
}
