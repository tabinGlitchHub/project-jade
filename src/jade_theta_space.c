// Project Jade, Theta chapter T6, draft B (user, 2026-12-25): the space cutscene after the meteor run. See
// include/jade_theta_space.h and THETA_CHAPTER.md (T6).
//
// The art is the user's five Mega Rayquaza images, downscaled by jade/art/drafts/space/mega_draft.py, and the graphics
// files come from jade/tools/theta_space_gfx.py. The player rides Rayquaza all through (user: no floating in the suit).
//   1. Side view in space, the great meteor ahead: Rayquaza roars.
//   2. Mega Evolution as the battle shows it (gBattleAnimGeneral_MegaEvolution: energy particles drawn in, a yellow
//      pulse, the Mega Stone orb, a white flash, the cry, a shake and the Mega symbol), with the battle's own sprites.
//   3. Dragon Ascent on the move's own battle background (BG_COSMIC, sliding, in its green blend): the two dash frames
//      (a 512x512 BG layer, so the image never wraps into view) cross the screen into the great meteor.
//   4. The hit: a shake and a white flash; the meteor is gone.
//   5. Face to face: Mega Rayquaza from behind rises into view, purple pieces fly out, Theta-Deoxys appears among
//      them (its battle picture). Then a fade to black: the battle (T7) starts from the script.
//
// Screen: BG3 the cutscene backdrop (the meteor run's), BG2 BG_COSMIC, BG1 the dash; sprites for the rest.

#include "global.h"
#include "bg.h"
#include "gpu_regs.h"
#include "jade_meteor_run.h"
#include "jade_theta_space.h"
#include "main.h"
#include "malloc.h"
#include "overworld.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "util.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

#include "data/jade_theta_space.h"

// ------------------------------------------------------------------ graphics
static const u32 sBackdropTiles[] = INCBIN_U32("graphics/jade_meteor_run/backdrop_tiles.bin");
static const u16 sBackdropMap[] = INCBIN_U16("graphics/jade_meteor_run/backdrop_map.bin");
static const u16 sBackdropPal[] = INCBIN_U16("graphics/jade_meteor_run/backdrop.gbapal.bin");
static const u32 sGreatGfx[] = INCBIN_U32("graphics/jade_meteor_run/great.bin");
static const u16 sGreatPal[] = INCBIN_U16("graphics/jade_meteor_run/great.gbapal.bin");
static const u32 sBeforeGfx[] = INCBIN_U32("graphics/jade_theta_space/side_before.bin");
static const u16 sBeforePal[] = INCBIN_U16("graphics/jade_theta_space/side_before.gbapal.bin");
static const u32 sAfterGfx[] = INCBIN_U32("graphics/jade_theta_space/side_after.bin");
static const u16 sAfterPal[] = INCBIN_U16("graphics/jade_theta_space/side_after.gbapal.bin");
static const u32 sBackGfx[] = INCBIN_U32("graphics/jade_theta_space/back.bin");
static const u16 sBackPal[] = INCBIN_U16("graphics/jade_theta_space/back.gbapal.bin");
static const u32 sDeoxysGfx[] = INCBIN_U32("graphics/jade_theta_space/deoxys.bin");
static const u16 sDeoxysPal[] = INCBIN_U16("graphics/jade_theta_space/deoxys.gbapal.bin");
static const u32 sShardsGfx[] = INCBIN_U32("graphics/jade_theta_space/shards.bin");
static const u32 sStoneGfx[] = INCBIN_U32("graphics/jade_theta_space/mega_stone.bin");
static const u16 sStonePal[] = INCBIN_U16("graphics/jade_theta_space/mega_stone.gbapal.bin");
static const u32 sSymbolGfx[] = INCBIN_U32("graphics/jade_theta_space/mega_symbol.bin");
static const u16 sSymbolPal[] = INCBIN_U16("graphics/jade_theta_space/mega_symbol.gbapal.bin");
static const u32 sParticlesGfx[] = INCBIN_U32("graphics/jade_theta_space/mega_particles.bin");
static const u16 sParticlesPal[] = INCBIN_U16("graphics/jade_theta_space/mega_particles.gbapal.bin");
static const u32 sCosmicTiles[] = INCBIN_U32("graphics/jade_theta_space/cosmic_tiles.bin");
static const u16 sCosmicMap[] = INCBIN_U16("graphics/jade_theta_space/cosmic_map.bin");
static const u16 sCosmicPal[] = INCBIN_U16("graphics/jade_theta_space/cosmic.gbapal.bin");
static const u32 sDashTiles[] = INCBIN_U32("graphics/jade_theta_space/dash_tiles.bin");
static const u16 sDash1Map[] = INCBIN_U16("graphics/jade_theta_space/dash1_map.bin");
static const u16 sDash2Map[] = INCBIN_U16("graphics/jade_theta_space/dash2_map.bin");
static const u16 sDashPal[] = INCBIN_U16("graphics/jade_theta_space/dash.gbapal.bin");

#define SPACE_MUSIC MUS_AWAKEN_LEGEND

// BG layout (keep PAL_COSMIC and PAL_DASH in step with theta_space_gfx.py)
#define MAP_COSMIC   26
#define MAP_BACKDROP 27
#define MAP_DASH     28         // 28-31: 512x512
#define PAL_BACKDROP 0
#define PAL_COSMIC   1
#define PAL_DASH     2          // 2-7: three per dash frame
#define COSMIC_TILE_BASE 600    // after the backdrop's tiles in char block 0

#define COSMIC_TINT        RGB(21, 31, 27)   // Dragon Ascent's blend (gBattleAnimMove_DragonAscent)
#define COSMIC_TINT_LEVEL  6                 // of 16
#define MEGA_PULSE_COLOR   RGB(31, 31, 11)   // the Mega Evolution pulse

#define TAG_BEFORE  0x7A40
#define TAG_AFTER   0x7A41
#define TAG_BACK    0x7A42
#define TAG_DEOXYS  0x7A43
#define TAG_GREAT   0x7A44
#define TAG_SHARDS  0x7A45
#define TAG_STONE   0x7A46
#define TAG_SYMBOL  0x7A47
#define TAG_PART    0x7A48

// Where things are (screen pixels). The side views' 128x128 canvas; the effects meet at Rayquaza's middle.
#define SIDE_LEFT    109
#define SIDE_TOP     26
#define MEGA_X       (SIDE_LEFT + 66)
#define MEGA_Y       (SIDE_TOP + 70)
#define SYMBOL_X     126            // the Mega symbol above Mega Rayquaza's head (user, 2026-12-25)
#define SYMBOL_Y     26
#define GREAT_SIDE_X 36             // the great meteor ahead in the side view: at its own size at first, then it
#define GREAT_SIDE_Y 36             // grows as it nears (user, 2026-12-25), its centre drifting in a little
#define GREAT_NEAR_X 50
#define GREAT_NEAR_Y 44
#define GREAT_NEAR_SCALE 448        // 1.75x when the side views end
#define GREAT_APPROACH   330        // frames of the side views it takes (fade-in, roar, Mega Evolution, reveal)
#define GREAT_HIT_X  8              // in the attack scene, at double size, the dash's goal
#define GREAT_HIT_Y  4
#define DASH_START_X 240            // the dash's top-left corner: from off the bottom right to the meteor
#define DASH_START_Y 168
#define DASH_END_X   0
#define DASH_END_Y   (-14)
#define BACK_LEFT    56             // the back view's canvas in the face-off
#define BACK_TOP     44
#define BACK_RISE    80             // it rises this far into place
#define DEOXYS_X     120
#define DEOXYS_Y     32
#define DEOXYS_RISE  12
#define SHARD_X      120            // where the meteor was, for the face-off
#define SHARD_Y      24

// Timing (frames)
#define ROAR_FRAMES       70
#define PARTICLE_ROUNDS   3
#define PARTICLES_A_ROUND 6
#define PARTICLE_GAP      3
#define PARTICLE_TRAVEL   16
#define MEGA_SE_GAP       13
#define PULSE_PERIOD      10        // the yellow pulse: up and down every 10 frames, 6 times
#define PULSE_PEAK        11
#define STONE_AT          60
#define STONE_GROW        24
#define WHITE_AT          (STONE_AT + STONE_GROW)
#define REVEAL_FRAMES     120       // Mega Rayquaza shown: the fade from white, the shake, the symbol, a pause
#define REVEAL_SHAKE      14
#define SYMBOL_FRAMES     48
#define DASH_FRAMES       44
#define DASH_FRAME_SWAP   4
#define HIT_SHAKE         12
#define BACK_RISE_FRAMES  40
#define DEOXYS_AT         50        // into the face-off, after the fade from white
#define DEOXYS_FADE       32
#define FACE_FRAMES       200
#define NUM_SHARDS        12

#define OAM_DATA(dim) {.shape = SPRITE_SHAPE(dim), .size = SPRITE_SIZE(dim), .priority = 1}
static const struct OamData sOam64x64 = OAM_DATA(64x64);
static const struct OamData sOam16x16 = OAM_DATA(16x16);
static const struct OamData sOamAffine64 = {.affineMode = ST_OAM_AFFINE_DOUBLE, .shape = SPRITE_SHAPE(64x64),
                                            .size = SPRITE_SIZE(64x64), .priority = 1};
// The orb is see-through, as in the battle (setalpha 12, 8). A see-through sprite blends only with the
// backgrounds, never with other sprites, and Rayquaza here is sprites (in the battle it is a background): so the
// orb glows behind Rayquaza, over space, while Rayquaza itself turns white.
static const struct OamData sOamStone = {.affineMode = ST_OAM_AFFINE_DOUBLE, .objMode = ST_OAM_OBJ_BLEND,
                                         .shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 2};
static const struct OamData sOamAffine32 = {.affineMode = ST_OAM_AFFINE_DOUBLE, .shape = SPRITE_SHAPE(32x32),
                                            .size = SPRITE_SIZE(32x32), .priority = 0};
static const struct OamData sOamShard = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 0};

#define TEMPLATE(tile, pal, oamData) {.tileTag = tile, .paletteTag = pal, .oam = oamData, .anims = gDummySpriteAnimTable, \
    .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy}
static const struct SpriteTemplate sBeforeTemplate = TEMPLATE(TAG_BEFORE, TAG_BEFORE, &sOam64x64);
static const struct SpriteTemplate sAfterTemplate = TEMPLATE(TAG_AFTER, TAG_AFTER, &sOam64x64);
static const struct SpriteTemplate sBackTemplate = TEMPLATE(TAG_BACK, TAG_BACK, &sOam64x64);
static const struct SpriteTemplate sDeoxysTemplate = TEMPLATE(TAG_DEOXYS, TAG_DEOXYS, &sOam64x64);
static const struct SpriteTemplate sGreatTemplate = TEMPLATE(TAG_GREAT, TAG_GREAT, &sOamAffine64);
static const struct SpriteTemplate sStoneTemplate = TEMPLATE(TAG_STONE, TAG_STONE, &sOamStone);
static const struct SpriteTemplate sSymbolTemplate = TEMPLATE(TAG_SYMBOL, TAG_SYMBOL, &sOamAffine32);
static const struct SpriteTemplate sParticleTemplate = TEMPLATE(TAG_PART, TAG_PART, &sOam16x16);
static const struct SpriteTemplate sShardTemplate = TEMPLATE(TAG_SHARDS, TAG_GREAT, &sOamShard);

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 1, .charBaseIndex = 2, .mapBaseIndex = MAP_DASH,     .screenSize = 3, .paletteMode = 0, .priority = 0},
    {.bg = 2, .charBaseIndex = 0, .mapBaseIndex = MAP_COSMIC,   .screenSize = 0, .paletteMode = 0, .priority = 3},
    {.bg = 3, .charBaseIndex = 0, .mapBaseIndex = MAP_BACKDROP, .screenSize = 0, .paletteMode = 0, .priority = 3},
};

// The Mega Evolution particles' starting offsets (the battle's, doubled for the bigger picture)
static const s8 sParticleFrom[PARTICLES_A_ROUND][2] = {{80, -20}, {-70, -20}, {30, -80}, {-20, -64}, {50, -40}, {-80, -40}};
static const s8 sShake[][2] = {{-3, 0}, {3, -1}, {-2, 2}, {2, 0}, {-3, 1}, {3, 0}, {0, -2}, {1, 2}};
static const s8 sShardDirs[NUM_SHARDS][2] = {{-40, -6}, {40, -8}, {-30, 16}, {32, 18}, {-14, 26}, {16, 28},
                                              {-48, 6}, {46, 4}, {-24, -16}, {26, -14}, {-6, 32}, {8, -20}};

enum
{
    SP_FADE_IN,
    SP_ROAR,
    SP_MEGA,
    SP_MEGA_WHITE,
    SP_REVEAL,
    SP_TO_ATTACK,
    SP_DASH,
    SP_HIT,
    SP_FACE,
    SP_END_FADE,
};

struct ThetaSpace
{
    u8 state;
    u16 timer;              // frames in the current state
    u8 beforeIds[4];
    u8 afterIds[4];
    u8 backIds[4];
    u8 deoxysId;
    u8 greatId;
    u8 stoneId;
    u8 symbolId;
    u8 shardIds[NUM_SHARDS];
    u8 dashFrame;           // 0 or 1; dashPending: the map to copy at the next VBlank
    bool8 dashPending;
    s16 dashX, dashY;
    u16 cosmicX, cosmicY;
    u8 shake;
    u16 approach;           // frames of the side views so far: the great meteor's approach
};

static EWRAM_DATA struct ThetaSpace *sSpace = NULL;
static EWRAM_DATA u16 sFadeColor = 0;
static EWRAM_DATA MainCallback sNext = NULL;  // where the scene goes when it ends (NULL: back to the field's script)

static void CB2_JadeThetaSpace(void);

u32 JadeThetaSpace_Length(void)
{
    // the fades: in (up to 48), Mega white out and in (32 + 32), to the attack (16 + 16), the hit (16), the face-off
    // (48 in), the end (48)
    return 48 + ROAR_FRAMES + WHITE_AT + 32 + REVEAL_FRAMES + 32 + DASH_FRAMES + HIT_SHAKE + 16 + FACE_FRAMES + 48;
}

// ------------------------------------------------------------------ starting
#define tState data[0]

static void Task_JadeThetaSpaceFadeOut(u8 taskId)
{
    switch (gTasks[taskId].tState)
    {
    case 0:
        if (gPaletteFade.y == 16 && !gPaletteFade.active)
        {
            sFadeColor = gPaletteFade.blendColor;   // already faded out by the script
        }
        else
        {
            sFadeColor = RGB_BLACK;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        }
        gTasks[taskId].tState++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
            CleanupOverworldWindowsAndTilemaps();
            SetMainCallback2(CB2_JadeThetaSpace);
            DestroyTask(taskId);
        }
        break;
    }
}

#undef tState

void JadeThetaSpace_Start(void)
{
    CreateTask(Task_JadeThetaSpaceFadeOut, 10);
}

// The meteor run hands over here when it ends, its white fade still on screen.
static void CB2_JadeThetaSpace_AfterRun(void)
{
    sFadeColor = RGB_WHITE;
    SetMainCallback2(CB2_JadeThetaSpace);
}

void JadeThetaSpace_SetNext(MainCallback cb)
{
    sNext = cb;
}

// From a black screen anywhere (T7: after a lost battle, to play the space scene again).
void CB2_JadeThetaSpace_FromBlack(void)
{
    sFadeColor = RGB_BLACK;
    SetMainCallback2(CB2_JadeThetaSpace);
}

void JadeThetaSpace_StartAfterRun(void)
{
    JadeMeteorRun_SetNext(CB2_JadeThetaSpace_AfterRun);
    JadeMeteorRun_Start();
}

// ------------------------------------------------------------------ helpers
// A colour blended toward another by coeff/16, as the palette fades do.
static u16 Blend(u16 c, u16 to, u32 coeff)
{
    s32 r = c & 0x1F, g = (c >> 5) & 0x1F, b = (c >> 10) & 0x1F;
    s32 tr = to & 0x1F, tg = (to >> 5) & 0x1F, tb = (to >> 10) & 0x1F;
    r += ((tr - r) * (s32)coeff) >> 4;
    g += ((tg - g) * (s32)coeff) >> 4;
    b += ((tb - b) * (s32)coeff) >> 4;
    return RGB(r, g, b);
}

static void BlendSpritePal(u16 tag, u32 coeff, u16 color)
{
    u32 i = IndexOfSpritePaletteTag(tag);
    if (i != 0xFF)
        BlendPalette(OBJ_PLTT_ID(i), 16, coeff, color);
}

static void CreateBig(u8 *ids, const struct SpriteTemplate *t)
{
    u32 i;
    for (i = 0; i < 4; i++)
    {
        ids[i] = CreateSprite(t, 0, 0, 10);
        if (ids[i] != MAX_SPRITES)
            gSprites[ids[i]].invisible = TRUE;
    }
}

// The four 64x64 pieces of a 128x128 canvas whose top-left corner is (left, top).
static void PlaceBig(const u8 *ids, u16 tag, s32 left, s32 top, bool32 visible)
{
    u32 i, base = GetSpriteTileStartByTag(tag);
    for (i = 0; i < 4; i++)
    {
        struct Sprite *s;
        if (ids[i] == MAX_SPRITES)
            continue;
        s = &gSprites[ids[i]];
        s->x = left + (i & 1) * 64 + 32;
        s->y = top + (i >> 1) * 64 + 32;
        s->oam.tileNum = base + i * 64;
        s->invisible = !visible;
    }
}

static void ShakeBig(const u8 *ids, s32 dx, s32 dy)
{
    u32 i;
    for (i = 0; i < 4; i++)
    {
        if (ids[i] != MAX_SPRITES)
        {
            gSprites[ids[i]].x2 = dx;
            gSprites[ids[i]].y2 = dy;
        }
    }
}

static void SetScale(u8 spriteId, u32 scale)   // 256 = its own size
{
    u32 inv;
    if (spriteId == MAX_SPRITES)
        return;
    if (scale < 8)
        scale = 8;
    inv = 0x10000 / scale;
    SetOamMatrix(gSprites[spriteId].oam.matrixNum, inv, 0, 0, inv);
}

static u8 CreateAffine(const struct SpriteTemplate *t, s32 x, s32 y)
{
    u8 id = CreateSprite(t, x, y, 5);
    if (id != MAX_SPRITES)
    {
        gSprites[id].affineAnimPaused = TRUE;
        gSprites[id].invisible = TRUE;
    }
    return id;
}

// ------------------------------------------------------------------ sprite callbacks
// A Mega Evolution particle: from its start to Rayquaza's middle in PARTICLE_TRAVEL frames, cycling its 3 frames.
#define sStartX data[0]
#define sStartY data[1]
#define sTime   data[2]
static void SpriteCB_Particle(struct Sprite *s)
{
    s32 t = ++s->sTime;
    s->x = s->sStartX + (MEGA_X - s->sStartX) * t / PARTICLE_TRAVEL;
    s->y = s->sStartY + (MEGA_Y - s->sStartY) * t / PARTICLE_TRAVEL;
    s->oam.tileNum = GetSpriteTileStartByTag(TAG_PART) + ((t / 4) % SPACE_PARTICLE_FRAMES) * 4;
    if (t >= PARTICLE_TRAVEL)
        DestroySprite(s);
}
#undef sStartX
#undef sStartY
#undef sTime

// A piece of the great meteor: out from where it was, slowing, then drifting (1/16 px).
#define sPosX data[0]
#define sPosY data[1]
#define sVelX data[2]
#define sVelY data[3]
static void SpriteCB_Shard(struct Sprite *s)
{
    s->sPosX += s->sVelX;
    s->sPosY += s->sVelY;
    if (s->sVelX > 4 || s->sVelX < -4)
        s->sVelX -= s->sVelX / 16;
    if (s->sVelY > 4 || s->sVelY < -4)
        s->sVelY -= s->sVelY / 16;
    s->x = s->sPosX >> 4;
    s->y = s->sPosY >> 4;
}
#undef sPosX
#undef sPosY
#undef sVelX
#undef sVelY

static void SpawnParticle(u32 n)
{
    u8 id = CreateSprite(&sParticleTemplate, MEGA_X + sParticleFrom[n][0], MEGA_Y + sParticleFrom[n][1], 2);
    if (id == MAX_SPRITES)
        return;
    gSprites[id].data[0] = gSprites[id].x;
    gSprites[id].data[1] = gSprites[id].y;
    gSprites[id].data[2] = 0;
    gSprites[id].oam.tileNum = GetSpriteTileStartByTag(TAG_PART);
    gSprites[id].callback = SpriteCB_Particle;
}

static void SpawnShards(void)
{
    u32 i;
    for (i = 0; i < NUM_SHARDS; i++)
    {
        u8 id = CreateSprite(&sShardTemplate, SHARD_X, SHARD_Y, 1);
        sSpace->shardIds[i] = id;
        if (id == MAX_SPRITES)
            continue;
        gSprites[id].data[0] = SHARD_X << 4;
        gSprites[id].data[1] = SHARD_Y << 4;
        gSprites[id].data[2] = sShardDirs[i][0];
        gSprites[id].data[3] = sShardDirs[i][1];
        gSprites[id].oam.tileNum = GetSpriteTileStartByTag(TAG_SHARDS) + (i % SPACE_SHARD_FRAMES) * 4;
        gSprites[id].callback = SpriteCB_Shard;
    }
}

// ------------------------------------------------------------------ the BG layers
static void CopyDashMap(void)
{
    const u16 *src = sSpace->dashFrame ? sDash2Map : sDash1Map;
    u16 *dst = (u16 *)BG_SCREEN_ADDR(MAP_DASH);
    u32 y;
    for (y = 0; y < SPACE_DASH_H; y++)
        CpuCopy16(src + y * SPACE_DASH_W, dst + y * 32, SPACE_DASH_W * 2);
}

static void SetScroll(void)
{
    s32 sx = 0, sy = 0;
    if (sSpace->shake)
    {
        sx = sShake[sSpace->shake % ARRAY_COUNT(sShake)][0];
        sy = sShake[sSpace->shake % ARRAY_COUNT(sShake)][1];
    }
    SetGpuReg(REG_OFFSET_BG1HOFS, (-sSpace->dashX + sx) & 0x1FF);
    SetGpuReg(REG_OFFSET_BG1VOFS, (-sSpace->dashY + sy) & 0x1FF);
    SetGpuReg(REG_OFFSET_BG2HOFS, (sSpace->cosmicX + sx) & 0xFF);
    SetGpuReg(REG_OFFSET_BG2VOFS, (sSpace->cosmicY + sy) & 0xFF);
    SetGpuReg(REG_OFFSET_BG3HOFS, sx & 0x1FF);
    SetGpuReg(REG_OFFSET_BG3VOFS, sy & 0x1FF);
    if (sSpace->greatId != MAX_SPRITES)
    {
        gSprites[sSpace->greatId].x2 = sx;
        gSprites[sSpace->greatId].y2 = sy;
    }
}

// ------------------------------------------------------------------ the scene
static void Next(u32 state)
{
    sSpace->state = state;
    sSpace->timer = 0;
}

static void ShowGreat(s32 x, s32 y, u32 scale)
{
    struct Sprite *s;
    if (sSpace->greatId == MAX_SPRITES)
        return;
    s = &gSprites[sSpace->greatId];
    s->x = x;
    s->y = y;
    s->invisible = FALSE;
    s->oam.tileNum = GetSpriteTileStartByTag(TAG_GREAT);
    SetScale(sSpace->greatId, scale);
}

// The great meteor nears through the side views: it grows ever faster (the square of the time) and drifts in.
static void ApproachGreat(void)
{
    u32 p;
    if (sSpace->approach < GREAT_APPROACH)
        sSpace->approach++;
    p = sSpace->approach * 256 / GREAT_APPROACH;  // 0-256
    p = p * p / 256;
    ShowGreat(GREAT_SIDE_X + (GREAT_NEAR_X - GREAT_SIDE_X) * (s32)p / 256,
              GREAT_SIDE_Y + (GREAT_NEAR_Y - GREAT_SIDE_Y) * (s32)p / 256,
              256 + (GREAT_NEAR_SCALE - 256) * p / 256);
}

static void Roar(void)
{
    if (sSpace->timer == 1)
        PlayCry_Normal(SPECIES_RAYQUAZA, 0);
    if (sSpace->timer >= ROAR_FRAMES)
        Next(SP_MEGA);
}

static void Mega(void)
{
    u32 t = sSpace->timer, round;

    // the energy drawn in: three rounds of six, one every 3 frames, with the battle's looping sound
    round = t / (PARTICLES_A_ROUND * PARTICLE_GAP);
    if (round < PARTICLE_ROUNDS && t % PARTICLE_GAP == 0)
        SpawnParticle((t / PARTICLE_GAP) % PARTICLES_A_ROUND);
    if (t < MEGA_SE_GAP * 3 && t % MEGA_SE_GAP == 0)
        PlaySE(SE_M_MEGA_KICK);
    // the yellow pulse on Rayquaza, until the orb comes out and Rayquaza turns white
    if (t < 6 * PULSE_PERIOD && t < STONE_AT)
    {
        u32 phase = t % PULSE_PERIOD;
        u32 level = phase < PULSE_PERIOD / 2 ? phase : PULSE_PERIOD - phase;
        BlendSpritePal(TAG_BEFORE, level * PULSE_PEAK / (PULSE_PERIOD / 2), MEGA_PULSE_COLOR);
    }
    else if (t == 6 * PULSE_PERIOD && t < STONE_AT)
    {
        BlendSpritePal(TAG_BEFORE, 0, MEGA_PULSE_COLOR);
    }
    // the Mega Stone's orb grows over Rayquaza
    if (t == STONE_AT)
    {
        PlaySE(SE_M_SOLAR_BEAM);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_ALL | BLDCNT_EFFECT_BLEND);
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(12, 8));
        if (sSpace->stoneId != MAX_SPRITES)
            gSprites[sSpace->stoneId].invisible = FALSE;
    }
    if (t >= STONE_AT && sSpace->stoneId != MAX_SPRITES)
        SetScale(sSpace->stoneId, 32 + (t - STONE_AT) * 400 / STONE_GROW);
    if (t >= STONE_AT)
        BlendSpritePal(TAG_BEFORE, (t - STONE_AT) * 12 / STONE_GROW, RGB_WHITE);
    if (t >= WHITE_AT)
    {
        // the fade starts from the unblended palettes: keep Rayquaza's white there (its sprites go under the white)
        u32 i = IndexOfSpritePaletteTag(TAG_BEFORE);
        if (i != 0xFF)
            CpuCopy16(&gPlttBufferFaded[OBJ_PLTT_ID(i)], &gPlttBufferUnfaded[OBJ_PLTT_ID(i)], PLTT_SIZE_4BPP);
        BeginNormalPaletteFade(PALETTES_ALL, 1, 0, 16, RGB_WHITE);
        Next(SP_MEGA_WHITE);
    }
}

static void MegaWhite(void)
{
    if (sSpace->stoneId != MAX_SPRITES)
        SetScale(sSpace->stoneId, 432 + sSpace->timer * 4);
    if (gPaletteFade.active)
        return;
    // under the white: the swap, the cry, then the fade back
    PlaceBig(sSpace->beforeIds, TAG_BEFORE, SIDE_LEFT, SIDE_TOP, FALSE);
    PlaceBig(sSpace->afterIds, TAG_AFTER, SIDE_LEFT, SIDE_TOP, TRUE);
    if (sSpace->stoneId != MAX_SPRITES)
        gSprites[sSpace->stoneId].invisible = TRUE;
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    PlayCry_Normal(SPECIES_RAYQUAZA_MEGA, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 1, 16, 0, RGB_WHITE);
    Next(SP_REVEAL);
}

static void Reveal(void)
{
    u32 t = sSpace->timer;

    if (t < REVEAL_SHAKE)
        ShakeBig(sSpace->afterIds, (t & 2) ? 5 : -5, 0);
    else if (t == REVEAL_SHAKE)
        ShakeBig(sSpace->afterIds, 0, 0);
    // the Mega symbol over it, growing, then gone
    if (sSpace->symbolId != MAX_SPRITES)
    {
        if (t == 2)
            gSprites[sSpace->symbolId].invisible = FALSE;
        if (t >= 2 && t < 2 + SYMBOL_FRAMES)
            SetScale(sSpace->symbolId, 128 + (t - 2) * 256 / SYMBOL_FRAMES);
        else if (t == 2 + SYMBOL_FRAMES)
            gSprites[sSpace->symbolId].invisible = TRUE;
    }
    if (t >= REVEAL_FRAMES)
    {
        PlaySE(SE_M_FLY);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITE);
        Next(SP_TO_ATTACK);
    }
}

static void ToAttack(void)
{
    if (gPaletteFade.active)
        return;
    // under the white: the side view goes, Dragon Ascent's background and the dash come in
    PlaceBig(sSpace->afterIds, TAG_AFTER, SIDE_LEFT, SIDE_TOP, FALSE);
    HideBg(3);
    ShowBg(2);
    ShowBg(1);
    sSpace->dashX = DASH_START_X;
    sSpace->dashY = DASH_START_Y;
    ShowGreat(GREAT_HIT_X, GREAT_HIT_Y, 512);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_WHITE);
    PlaySE(SE_M_DETECT);
    Next(SP_DASH);
}

static void Dash(void)
{
    u32 t = sSpace->timer;
    s32 u = t * t * 256 / (DASH_FRAMES * DASH_FRAMES);   // speeding up

    sSpace->dashX = DASH_START_X + (DASH_END_X - DASH_START_X) * u / 256;
    sSpace->dashY = DASH_START_Y + (DASH_END_Y - DASH_START_Y) * u / 256;
    sSpace->cosmicX -= 4;
    sSpace->cosmicY -= 3;
    if (t % DASH_FRAME_SWAP == 0)
    {
        sSpace->dashFrame ^= 1;
        sSpace->dashPending = TRUE;
    }
    if (t == DASH_FRAMES / 2)
        PlaySE(SE_M_DOUBLE_TEAM);
    if (t >= DASH_FRAMES)
    {
        PlaySE(SE_M_MEGA_KICK2);
        sSpace->shake = HIT_SHAKE;
        Next(SP_HIT);
    }
}

static void Hit(void)
{
    sSpace->cosmicX -= 4;
    sSpace->cosmicY -= 3;
    if (sSpace->shake)
        sSpace->shake--;
    if (sSpace->timer == HIT_SHAKE)
    {
        PlaySE(SE_M_EXPLOSION);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITE);
    }
    if (sSpace->timer > HIT_SHAKE && !gPaletteFade.active)
    {
        // under the white: back in space, the meteor gone, its pieces flying out, Mega Rayquaza from behind
        HideBg(1);
        HideBg(2);
        ShowBg(3);
        sSpace->shake = 0;
        if (sSpace->greatId != MAX_SPRITES)
            gSprites[sSpace->greatId].invisible = TRUE;
        SpawnShards();
        PlaceBig(sSpace->backIds, TAG_BACK, BACK_LEFT, BACK_TOP + BACK_RISE, TRUE);
        BeginNormalPaletteFade(PALETTES_ALL, 2, 16, 0, RGB_WHITE);
        Next(SP_FACE);
    }
}

static void Face(void)
{
    u32 t = sSpace->timer;

    if (t <= BACK_RISE_FRAMES)
    {
        s32 u = 256 - (BACK_RISE_FRAMES - t) * (BACK_RISE_FRAMES - t) * 256 / (BACK_RISE_FRAMES * BACK_RISE_FRAMES);
        PlaceBig(sSpace->backIds, TAG_BACK, BACK_LEFT, BACK_TOP + BACK_RISE - BACK_RISE * u / 256, TRUE);
    }
    // Theta-Deoxys out of the pieces: white at first, rising into place
    if (t >= DEOXYS_AT && sSpace->deoxysId != MAX_SPRITES && !gPaletteFade.active)
    {
        u32 d = t - DEOXYS_AT;
        struct Sprite *s = &gSprites[sSpace->deoxysId];
        if (d == 0)
        {
            s->invisible = FALSE;
            s->oam.tileNum = GetSpriteTileStartByTag(TAG_DEOXYS);
            PlaySE(SE_M_TELEPORT);
        }
        if (d <= DEOXYS_FADE)
        {
            BlendSpritePal(TAG_DEOXYS, 16 - d * 16 / DEOXYS_FADE, RGB_WHITE);
            s->y = DEOXYS_Y + DEOXYS_RISE - DEOXYS_RISE * d / DEOXYS_FADE;
        }
        if (d == DEOXYS_FADE)
            PlayCry_Normal(SPECIES_DEOXYS, 0);
    }
    if (t >= FACE_FRAMES)
    {
        BeginNormalPaletteFade(PALETTES_ALL, 2, 0, 16, RGB_BLACK);
        FadeOutBGM(4);
        Next(SP_END_FADE);
    }
}

static void FreeScene(void)
{
    ResetSpriteData();
    FreeAllSpritePalettes();
    TRY_FREE_AND_SET_NULL(sSpace);
}

static void Task_JadeThetaSpace(u8 taskId)
{
    sSpace->timer++;
    if (sSpace->state <= SP_REVEAL)
        ApproachGreat();
    switch (sSpace->state)
    {
    case SP_FADE_IN:
        if (!gPaletteFade.active)
            Next(SP_ROAR);
        break;
    case SP_ROAR:
        Roar();
        break;
    case SP_MEGA:
        Mega();
        break;
    case SP_MEGA_WHITE:
        MegaWhite();
        break;
    case SP_REVEAL:
        Reveal();
        break;
    case SP_TO_ATTACK:
        ToAttack();
        break;
    case SP_DASH:
        Dash();
        break;
    case SP_HIT:
        Hit();
        break;
    case SP_FACE:
        Face();
        break;
    case SP_END_FADE:
        if (!gPaletteFade.active)
        {
            MainCallback next = sNext;

            DestroyTask(taskId);
            FreeScene();
            sNext = NULL;
            SetMainCallback2(next != NULL ? next : CB2_ReturnToFieldContinueScriptPlayMapMusic);
            return;
        }
        break;
    }
    SetScroll();
}

// ------------------------------------------------------------------ screen set-up
static void CB2_JadeThetaSpace_Run(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_JadeThetaSpace(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    if (sSpace != NULL && sSpace->dashPending)
    {
        CopyDashMap();
        sSpace->dashPending = FALSE;
    }
}

static void LoadSprites(void)
{
    static const struct SpriteSheet sSheets[] =
    {
        {sBeforeGfx, sizeof(sBeforeGfx), TAG_BEFORE},
        {sAfterGfx, sizeof(sAfterGfx), TAG_AFTER},
        {sBackGfx, sizeof(sBackGfx), TAG_BACK},
        {sDeoxysGfx, sizeof(sDeoxysGfx), TAG_DEOXYS},
        {sGreatGfx, sizeof(sGreatGfx), TAG_GREAT},
        {sShardsGfx, sizeof(sShardsGfx), TAG_SHARDS},
        {sStoneGfx, sizeof(sStoneGfx), TAG_STONE},
        {sSymbolGfx, sizeof(sSymbolGfx), TAG_SYMBOL},
        {sParticlesGfx, sizeof(sParticlesGfx), TAG_PART},
    };
    static const struct SpritePalette sPals[] =
    {
        {sBeforePal, TAG_BEFORE},
        {sAfterPal, TAG_AFTER},
        {sBackPal, TAG_BACK},
        {sDeoxysPal, TAG_DEOXYS},
        {sGreatPal, TAG_GREAT},
        {sStonePal, TAG_STONE},
        {sSymbolPal, TAG_SYMBOL},
        {sParticlesPal, TAG_PART},
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sSheets); i++)
        LoadSpriteSheet(&sSheets[i]);
    for (i = 0; i < ARRAY_COUNT(sPals); i++)
        LoadSpritePalette(&sPals[i]);
    CreateBig(sSpace->beforeIds, &sBeforeTemplate);
    CreateBig(sSpace->afterIds, &sAfterTemplate);
    CreateBig(sSpace->backIds, &sBackTemplate);
    sSpace->deoxysId = CreateSprite(&sDeoxysTemplate, DEOXYS_X, DEOXYS_Y + DEOXYS_RISE, 8);
    if (sSpace->deoxysId != MAX_SPRITES)
        gSprites[sSpace->deoxysId].invisible = TRUE;
    sSpace->greatId = CreateAffine(&sGreatTemplate, GREAT_SIDE_X, GREAT_SIDE_Y);
    sSpace->stoneId = CreateAffine(&sStoneTemplate, MEGA_X, MEGA_Y);
    sSpace->symbolId = CreateAffine(&sSymbolTemplate, SYMBOL_X, SYMBOL_Y);
    for (i = 0; i < NUM_SHARDS; i++)
        sSpace->shardIds[i] = MAX_SPRITES;
    PlaceBig(sSpace->beforeIds, TAG_BEFORE, SIDE_LEFT, SIDE_TOP, TRUE);
    ShowGreat(GREAT_SIDE_X, GREAT_SIDE_Y, 256);
}

static void LoadBgs(void)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(MAP_COSMIC);
    u32 i;

    CpuCopy32(sBackdropTiles, (void *)BG_CHAR_ADDR(0), sizeof(sBackdropTiles));
    CpuCopy16(sBackdropMap, (void *)BG_SCREEN_ADDR(MAP_BACKDROP), sizeof(sBackdropMap));
    LoadPalette(sBackdropPal, BG_PLTT_ID(PAL_BACKDROP), PLTT_SIZE_4BPP);
    // BG_COSMIC after the backdrop's tiles, in Dragon Ascent's green
    CpuCopy32(sCosmicTiles, (void *)(BG_CHAR_ADDR(0) + COSMIC_TILE_BASE * TILE_SIZE_4BPP), sizeof(sCosmicTiles));
    for (i = 0; i < ARRAY_COUNT(sCosmicMap); i++)
        map[i] = sCosmicMap[i] + COSMIC_TILE_BASE;
    LoadPalette(sCosmicPal, BG_PLTT_ID(PAL_COSMIC), PLTT_SIZE_4BPP);
    for (i = 0; i < 16; i++)
    {
        gPlttBufferUnfaded[BG_PLTT_ID(PAL_COSMIC) + i] = Blend(gPlttBufferUnfaded[BG_PLTT_ID(PAL_COSMIC) + i],
                                                               COSMIC_TINT, COSMIC_TINT_LEVEL);
        gPlttBufferFaded[BG_PLTT_ID(PAL_COSMIC) + i] = gPlttBufferUnfaded[BG_PLTT_ID(PAL_COSMIC) + i];
    }
    // the dash
    CpuCopy32(sDashTiles, (void *)BG_CHAR_ADDR(2), sizeof(sDashTiles));
    LoadPalette(sDashPal, BG_PLTT_ID(PAL_DASH), sizeof(sDashPal));
    CopyDashMap();
}

static void CB2_JadeThetaSpace(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SetHBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        sSpace = AllocZeroed(sizeof(*sSpace));
        if (sSpace == NULL)
        {
            sNext = NULL;
            SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
            return;
        }
        ResetPaletteFade();
        ResetSpriteData();
        FreeSpriteTileRanges();
        FreeAllSpritePalettes();
        ResetTasks();
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 1:
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        CpuFill16(0, (void *)BG_SCREEN_ADDR(MAP_COSMIC), BG_SCREEN_SIZE * 6);
        gMain.state++;
        break;
    case 2:
        LoadBgs();
        gMain.state++;
        break;
    case 3:
        LoadSprites();
        SetScroll();
        gMain.state++;
        break;
    case 4:
        BlendPalettes(PALETTES_ALL, 16, sFadeColor);
        BeginNormalPaletteFade(PALETTES_ALL, sFadeColor == RGB_BLACK ? 0 : 2, 16, 0, sFadeColor);
        SetVBlankCallback(VBlankCB_JadeThetaSpace);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        ShowBg(3);
        HideBg(2);
        HideBg(1);
        CreateTask(Task_JadeThetaSpace, 0);
        PlayNewMapMusic(SPACE_MUSIC);
        SetMainCallback2(CB2_JadeThetaSpace_Run);
        break;
    }
}
