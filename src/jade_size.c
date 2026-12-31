#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "bg.h"
#include "decompress.h"
#include "battle_util.h"
#include "event_object_movement.h"
#include "jade_size.h"
#include "pokemon.h"
#include "sprite.h"
#include "wild_encounter_ow.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"

// Project Jade, goal 23: Pokémon sizes (flow 99, ROADMAP G23). Every Pokémon is S, M, L or XL; nothing changes but how
// big its normal sprite is drawn, through an OAM matrix (sprite.c: SetSpriteJadeScale). Purely visual (G23-d): Heavy
// Slam, Low Kick and the rest read the species' weight as before.
//
// - New Pokémon: CreateBoxMon stores JadeSize_FromPersonality, so a trainer's Pokémon (made from the same personality
//   each time) always has the same size, and a wild one is random. 15% S, 55% M, 20% L, 10% XL (G23-b).
// - Drawn size: Options > POKéMON SIZES OFF draws everything M; a legendary or mythical with a base stat total of 600
//   or more is always L; Theta Deoxys and its formes are always M (G23-c); any other legendary or mythical is never
//   drawn S, at least M (G23-g); otherwise the stored size.
// - Battle: S 0.8x, M 1x, L 1.1x, XL 1.15x (G23-a). Each frame (BattleMainCB2) the battlers' Pokémon sprites get
//   their scale, the feet staying where they were; where it fits, a clean filter draws the picture (baked
//   pictures, below); the Gen 4 shadow under a foe is scaled with it
//   (battle_gfx_sfx_util.c: SpriteCB_EnemyShadow). The doll of a Substitute stays M; Illusion shows the disguise's
//   size, Transform the user's own size on the new species. A big sprite can run off the top of the screen: the
//   edge cuts it (G23-c). A move animation that moves a battler onto a background (monbg) gets the picture drawn
//   there at the same size (JadeSize_DrawBattlerOnBg); its copies of a battler's sprite copy the scale.
// - Field: the same scales (G23-a): the follower (the first Pokémon that can follow), the visible wild
//   Pokémon (wild_encounter_ow.c: their size comes from the spawn, and the battle's Pokémon gets the same one) and
//   any other Pokémon object (M, or L for a locked legendary). Each frame from OverworldBasic; shadows copy their
//   object's scale (field_effect_helpers.c: UpdateShadowFieldEffect).

// S 0.8x, L 1.1x, XL 1.15x, in battle and on the field (user, 2026-12-27: bigger steps made the pixels jarring).
static const u16 sScales[JADE_SIZE_COUNT] =
{
    [JADE_SIZE_M]  = Q_8_8(1),
    [JADE_SIZE_S]  = 205, // 0.8x (204.8)
    [JADE_SIZE_L]  = 282, // 1.1x (281.6)
    [JADE_SIZE_XL] = 294, // 1.15x (294.4)
};

EWRAM_DATA static u8 sPendingWildSize = 0; // + 1; 0 = none

// G19-i: map objects drawn at a set size: a quest giver's prize Pokémon (the Dewford fisherman's L Magikarp).
static const struct { u8 mapGroup; u8 mapNum; u8 localId; u8 size; } sSizedObjects[] =
{
    {MAP_GROUP(MAP_DEWFORD_TOWN), MAP_NUM(MAP_DEWFORD_TOWN), LOCALID_DEWFORD_KARP, JADE_SIZE_L},
};

static u32 GetMapObjectSize(const struct ObjectEvent *obj)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sSizedObjects); i++)
    {
        if (obj->mapGroup == sSizedObjects[i].mapGroup && obj->mapNum == sSizedObjects[i].mapNum
         && obj->localId == sSizedObjects[i].localId)
            return sSizedObjects[i].size;
    }
    return JADE_SIZE_M;
}

// The same personality always gives the same size. The personality's bits also decide the nature, gender, ability
// and shininess, so they are mixed first (Fibonacci hashing) for a size that doesn't follow any of them.
u32 JadeSize_FromPersonality(u32 personality)
{
    u32 roll = ((personality * 2654435769u) >> 16) % 100;

    if (roll < JADE_SIZE_ODDS_S)
        return JADE_SIZE_S;
    if (roll < JADE_SIZE_ODDS_S + JADE_SIZE_ODDS_M)
        return JADE_SIZE_M;
    if (roll < JADE_SIZE_ODDS_S + JADE_SIZE_ODDS_M + JADE_SIZE_ODDS_L)
        return JADE_SIZE_L;
    return JADE_SIZE_XL;
}

bool32 JadeSize_AreOn(void)
{
    return !gSaveBlock2Ptr->optionsSizesOff;
}

// G23-c: the Theta chapter's Deoxys and its formes are always M (user, 2026-12-27).
bool32 JadeSize_IsLockedM(enum Species species)
{
    switch (SanitizeSpeciesId(species))
    {
    case SPECIES_DEOXYS_THETA:
    case SPECIES_DEOXYS_THETA_ATTACK:
    case SPECIES_DEOXYS_THETA_DEFENSE:
    case SPECIES_DEOXYS_THETA_SPEED:
        return TRUE;
    default:
        return FALSE;
    }
}

// G23-c: big legendaries (and mythicals) are always L, "menacing but not weird"; the Theta chapter's Deoxys is M.
bool32 JadeSize_IsLockedL(enum Species species)
{
    const struct SpeciesInfo *info;

    species = SanitizeSpeciesId(species);
    if (JadeSize_IsLockedM(species))
        return FALSE;
    info = &gSpeciesInfo[species];
    if (!info->isRestrictedLegendary && !info->isSubLegendary && !info->isMythical)
        return FALSE;
    return info->baseHP + info->baseAttack + info->baseDefense + info->baseSpeed + info->baseSpAttack
         + info->baseSpDefense >= JADE_SIZE_LOCK_BST;
}

// G23-g (user, 2026-12-30, after an S Articuno: "lets limit all legendaries to minimum of M"): no legendary or
// mythical is drawn S.
bool32 JadeSize_IsAtLeastM(enum Species species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[SanitizeSpeciesId(species)];

    return info->isRestrictedLegendary || info->isSubLegendary || info->isMythical;
}

// The size a Pokémon of this species with this stored size is drawn at.
u32 JadeSize_Shown(enum Species species, u32 storedSize)
{
    if (!JadeSize_AreOn() || JadeSize_IsLockedM(species))
        return JADE_SIZE_M;
    if (JadeSize_IsLockedL(species))
        return JADE_SIZE_L;
    if (storedSize >= JADE_SIZE_COUNT || (storedSize == JADE_SIZE_S && JadeSize_IsAtLeastM(species)))
        return JADE_SIZE_M;
    return storedSize;
}

u32 JadeSize_BattleScale(u32 size)
{
    return sScales[size < JADE_SIZE_COUNT ? size : JADE_SIZE_M];
}

u32 JadeSize_FieldScale(u32 size)
{
    return sScales[size < JADE_SIZE_COUNT ? size : JADE_SIZE_M];
}

// battle_controllers.c and reshow_battle_screen.c, where a battler's Pokémon sprite is made. Only marked sprites
// are scaled: gBattlerSpriteIds also holds the trainer's picture during the intro, and an old id after a faint.
void JadeSize_MarkBattlerSprite(u32 spriteId, enum BattlerId battler)
{
    SetSpriteJadeMark(spriteId, battler + 1);
}

static struct Pokemon *GetBattlerShownMon(enum BattlerId battler)
{
    if (gBattleStruct != NULL && gBattleStruct->illusion[battler].state == ILLUSION_ON
     && gBattleStruct->illusion[battler].mon != NULL)
        return gBattleStruct->illusion[battler].mon; // read directly: GetIllusionMonPtr can set the illusion up
    return GetBattlerMon(battler);
}

u32 JadeSize_GetBattlerScale(enum BattlerId battler)
{
    u32 scale = Q_8_8(1);

    if (gBattleSpritesDataPtr == NULL || battler >= gBattlersCount)
        return scale;
    if (JadeSize_AreOn() && !gBattleSpritesDataPtr->battlerData[battler].behindSubstitute) // a substitute shows the doll
        scale = JadeSize_BattleScale(JadeSize_Shown(GetBattlerVisualSpecies(battler),
                                                    GetMonData(GetBattlerShownMon(battler), MON_DATA_JADE_SIZE)));
    // Project Jade (goal 28, user 2026-12-28): in triples the three foes are drawn 4% smaller, so their side breathes
    if (IsTripleBattle() && !IsOnPlayerSide(battler))
        scale = (scale * 96) / 100;
    return scale;
}

// A battler's drawn scale, and the y shift that keeps its feet where they were: the rows under the picture's drawn
// part are MON_PIC_HEIGHT / 2 - yOffset below its centre.
static u32 GetBattlerScaleAndShift(enum BattlerId battler, s32 *yShift)
{
    u32 scale = JadeSize_GetBattlerScale(battler);
    enum Species species = SanitizeSpeciesId(GetBattlerVisualSpecies(battler));
    u32 yOffset = IsOnPlayerSide(battler) ? gSpeciesInfo[species].backPicYOffset : gSpeciesInfo[species].frontPicYOffset;

    *yShift = ((s32)(MON_PIC_HEIGHT / 2 - yOffset) * (Q_8_8(1) - (s32)scale)) / 256;
    return scale;
}

// Baked pictures (user, 2026-12-28: the OAM matrix's nearest-pixel scaling breaks outlines and doubles lines). A
// battler's picture at another size is drawn into its picture buffer by a pixel-art scaler, Scale2x (smooth
// diagonals, no new colours), sampled once per pixel at the new size (RotSprite's idea): two rounds (4x) when it
// grows, one (2x) when it shrinks, where a second looked the same. The sprite is then drawn as it is, with no matrix,
// so move animations that rotate or squash it work on the clean picture and monbg's BG copy is the buffer as it is.
// A shrunk picture always fits its 64x64 box; a grown one only when nothing drawn would leave it, else the matrix
// draws it as before (a sprite can't be bigger than 64x64). The logical scale (shadows, the clones some animations
// make from a fresh picture) stays JadeSize_GetBattlerScale.
//
// Baking takes a few frames of CPU, so it runs a row at a time in what is left of each frame (main.c, after the
// callbacks: no hitch) into its own buffer; until it is done the matrix draws the picture. The finished picture
// replaces the buffer in JadeSize_SyncBattleSprites, in the same frame the sprite stops being scaled.
struct JadeBakedPic
{
    u32 personality;
    u16 species;
    u16 bakedScale;   // what the buffer holds: Q_8_8(1) as loaded
    u16 noFitScale;   // a grown size that didn't fit (0: none)
    s8 bakedShift;
    s8 noFitShift;
    u8 gen;           // bumped by every load into the buffer: a bake of an older picture is dropped
    bool8 isFront;
    bool8 isMonPic;   // FALSE: a trainer, the Substitute doll, the ghost: left alone
};

enum
{
    BAKE_IDLE,
    BAKE_UNPACK, // unpack the next frame (and check the first one fits)
    BAKE_ROWS,   // one output row a step
    BAKE_READY,  // done: waits for JadeSize_SyncBattleSprites
};

struct JadeBakeJob
{
    u16 scale;
    s8 yShift;
    u8 position;
    u8 battler;
    u8 gen;
    u8 state;
    u8 frame;
    u8 frames;
    u8 row;
    bool8 twice;     // two rounds of Scale2x (it grows)
    u8 xFirst, xLast;
    u8 col[MON_PIC_WIDTH], colL[MON_PIC_WIDTH], colR[MON_PIC_WIDTH], colRight[MON_PIC_WIDTH];
};

EWRAM_DATA static struct JadeBakedPic sBakedPics[MAX_BATTLERS_COUNT] = {0};
EWRAM_DATA static struct JadeBakeJob sBakeJob = {0};
EWRAM_DATA ALIGNED(4) static u8 sBakeOut[MAX_MON_PIC_FRAMES][MON_PIC_SIZE] = {0}; // the picture being baked
EWRAM_DATA static u8 sBakeSrc[MON_PIC_WIDTH * MON_PIC_HEIGHT] = {0};         // one frame, a byte a pixel
EWRAM_DATA static u8 sBakeRows[4][MON_PIC_WIDTH * 2] = {0};                  // Scale2x rows, by row index & 3
EWRAM_DATA static s16 sBakeRowIds[4] = {0};
EWRAM_DATA static u8 sBakeColLo = 0, sBakeColHi = 0;                         // the frame's drawn columns
EWRAM_DATA static u8 sBakeRowLo = 0, sBakeRowHi = 0;                         // and rows
EWRAM_DATA static u8 sBakeRowFirst[MON_PIC_HEIGHT] = {0};                    // each row's first and last drawn
EWRAM_DATA static u8 sBakeRowLast[MON_PIC_HEIGHT] = {0};                     // column (first > last: empty)
static const u8 sBakeEmptyRow[MON_PIC_WIDTH * 2] = {0};

// One frame, a byte a pixel; also finds what is drawn. FALSE: nothing is.
static bool32 UnpackPicFrame(const u8 *frame)
{
    u32 x, y, colLo = MON_PIC_WIDTH, colHi = 0, rowLo = MON_PIC_HEIGHT, rowHi = 0;

    for (y = 0; y < MON_PIC_HEIGHT; y++)
    {
        u8 *dst = &sBakeSrc[y * MON_PIC_WIDTH];
        const u8 *src = &frame[(y / 8) * 8 * TILE_SIZE_4BPP + (y % 8) * 4];

        sBakeRowFirst[y] = MON_PIC_WIDTH;
        sBakeRowLast[y] = 0;
        for (x = 0; x < MON_PIC_WIDTH / 8; x++, src += TILE_SIZE_4BPP)
        {
            u32 word = *(const u32 *)src, i;

            if (word == 0)
            {
                for (i = 0; i < 8; i++)
                    *dst++ = 0;
                continue;
            }
            if (x * 8 < sBakeRowFirst[y])
                sBakeRowFirst[y] = x * 8;
            sBakeRowLast[y] = x * 8 + 7;
            for (i = 0; i < 8; i++, word >>= 4)
                *dst++ = word & 0xF;
        }
        if (sBakeRowFirst[y] <= sBakeRowLast[y])
        {
            if (sBakeRowFirst[y] < colLo)
                colLo = sBakeRowFirst[y];
            if (sBakeRowLast[y] > colHi)
                colHi = sBakeRowLast[y];
            if (y < rowLo)
                rowLo = y;
            rowHi = y;
        }
    }
    sBakeColLo = colLo;
    sBakeColHi = colHi;
    sBakeRowLo = rowLo;
    sBakeRowHi = rowHi;
    return rowLo <= rowHi;
}

// Row y of the picture itself, NULL when empty (the edges repeat their pixels).
static const u8 *GetSourceRow(s32 y)
{
    if (y < 0)
        y = 0;
    else if (y >= MON_PIC_HEIGHT)
        y = MON_PIC_HEIGHT - 1;
    if (sBakeRowFirst[y] > sBakeRowLast[y])
        return NULL;
    return &sBakeSrc[y * MON_PIC_WIDTH];
}

// Row r of the picture at 2x (Scale2x), across the drawn columns and two more each side (what a bake reads). NULL:
// the row is empty (Scale2x reads only a row and its neighbours).
static const u8 *GetScale2xRow(s32 r)
{
    u8 *dst;
    const u8 *rowB, *rowE, *rowH;
    s32 y, x, lo, hi;
    bool32 lower;

    if (r < 0)
        r = 0;
    else if (r >= MON_PIC_HEIGHT * 2)
        r = MON_PIC_HEIGHT * 2 - 1;
    y = r >> 1;
    if (y + 1 < sBakeRowLo || y - 1 > sBakeRowHi)
        return NULL;
    dst = sBakeRows[r & 3];
    if (sBakeRowIds[r & 3] != r)
    {
        sBakeRowIds[r & 3] = r;
        lower = r & 1;
        rowE = &sBakeSrc[y * MON_PIC_WIDTH];
        rowB = (y > 0) ? rowE - MON_PIC_WIDTH : rowE;
        rowH = (y < MON_PIC_HEIGHT - 1) ? rowE + MON_PIC_WIDTH : rowE;
        lo = (s32)sBakeColLo - 2 > 0 ? (s32)sBakeColLo - 2 : 0;
        hi = sBakeColHi + 2 < MON_PIC_WIDTH - 1 ? sBakeColHi + 2 : MON_PIC_WIDTH - 1;
        for (x = lo; x <= hi; x++)
        {
            u32 e = rowE[x], b = rowB[x], h = rowH[x];
            u32 d = rowE[x > 0 ? x - 1 : 0], f = rowE[x < MON_PIC_WIDTH - 1 ? x + 1 : x];

            if (b != h && d != f)
            {
                u32 v = lower ? h : b;
                dst[x * 2] = (d == v) ? d : e;
                dst[x * 2 + 1] = (v == f) ? f : e;
            }
            else
            {
                dst[x * 2] = dst[x * 2 + 1] = e;
            }
        }
    }
    return dst;
}

static s32 FloorDiv(s32 n, s32 d)
{
    s32 q = n / d;
    return (n % d != 0 && n < 0) ? q - 1 : q;
}

// Where output pixel o (0-63) samples the picture at 4x (twice) or 2x: its centre, scaled about the box's centre.
static s32 BakeSample(s32 o, s32 shift, u32 scale, bool32 twice)
{
    s32 n = (2 * (o - shift) + 1 - MON_PIC_WIDTH) * (twice ? 512 : 256);
    return FloorDiv(n, scale) + (twice ? MON_PIC_WIDTH * 2 : MON_PIC_WIDTH);
}

// FALSE: something drawn in the unpacked frame would land outside the box.
static bool32 BakeFits(u32 scale, s32 yShift)
{
    s32 xLo, xHi, yLo, yHi, y;

    if (scale <= Q_8_8(1))
        return TRUE;
    xLo = BakeSample(0, 0, scale, TRUE) >> 2;
    xHi = BakeSample(MON_PIC_WIDTH - 1, 0, scale, TRUE) >> 2;
    yLo = BakeSample(0, yShift, scale, TRUE) >> 2;
    yHi = BakeSample(MON_PIC_HEIGHT - 1, yShift, scale, TRUE) >> 2;
    if (sBakeRowLo < yLo || sBakeRowHi > yHi)
        return FALSE;
    for (y = sBakeRowLo; y <= sBakeRowHi; y++)
    {
        const u8 *row = &sBakeSrc[y * MON_PIC_WIDTH];
        s32 x;

        if (sBakeRowFirst[y] > sBakeRowLast[y])
            continue;
        for (x = sBakeRowFirst[y]; x <= sBakeRowLast[y]; x++)
        {
            if (row[x] != 0 && (x < xLo || x > xHi))
                return FALSE;
        }
    }
    return TRUE;
}

// The columns each output pixel samples, for the unpacked frame.
static void SetUpBakeColumns(struct JadeBakeJob *job)
{
    s32 width = job->twice ? MON_PIC_WIDTH * 2 : MON_PIC_WIDTH; // the rows Scale2x reads
    s32 lo = job->twice ? sBakeColLo * 2 - 2 : sBakeColLo - 1;
    s32 hi = job->twice ? sBakeColHi * 2 + 3 : sBakeColHi + 1;
    s32 x, i, first = MON_PIC_WIDTH, last = -1;

    for (i = 0; i < 4; i++)
        sBakeRowIds[i] = -1;
    for (x = 0; x < MON_PIC_WIDTH; x++)
    {
        s32 X = BakeSample(x, 0, job->scale, job->twice), P = X >> 1;

        if (X < 0 || X >= width * 2 || P < lo || P > hi)
        {
            job->col[x] = 0xFF; // nothing drawn reaches here
            continue;
        }
        if (first == MON_PIC_WIDTH)
            first = x;
        last = x;
        job->col[x] = P;
        job->colL[x] = P > 0 ? P - 1 : 0;
        job->colR[x] = P < width - 1 ? P + 1 : P;
        job->colRight[x] = X & 1;
    }
    job->xFirst = (last < 0) ? 1 : (first & ~1); // whole bytes; first > last: nothing to draw
    job->xLast = (last < 0) ? 0 : (last | 1);
}

// Output row y of the frame being baked.
static void BakeRow(struct JadeBakeJob *job, u8 *frame, s32 y)
{
    bool32 twice = job->twice;
    s32 width = twice ? MON_PIC_WIDTH * 2 : MON_PIC_WIDTH;
    s32 sy = BakeSample(y, job->yShift, job->scale, twice), P, r, k, x, spanLo = MON_PIC_WIDTH, spanHi = -1;
    const u8 *rowB, *rowE, *rowH, *rowV;
    u8 *out;

    if (job->xFirst > job->xLast || sy < 0 || sy >= width * 2)
        return;
    P = sy >> 1;
    rowE = twice ? GetScale2xRow(P) : GetSourceRow(P);
    if (rowE == NULL)
        return; // Scale2x keeps an empty row empty
    rowB = twice ? GetScale2xRow(P - 1) : GetSourceRow(P - 1);
    rowH = twice ? GetScale2xRow(P + 1) : GetSourceRow(P + 1);
    if (rowB == NULL)
        rowB = sBakeEmptyRow;
    if (rowH == NULL)
        rowH = sBakeEmptyRow;
    rowV = (sy & 1) ? rowH : rowB;
    // the columns this row can draw: the source rows' drawn spans, one pixel wider
    r = twice ? P >> 1 : P;
    for (k = r - 2; k <= r + 2; k++)
    {
        if (k >= 0 && k < MON_PIC_HEIGHT && sBakeRowFirst[k] <= sBakeRowLast[k])
        {
            if (sBakeRowFirst[k] < spanLo)
                spanLo = sBakeRowFirst[k];
            if (sBakeRowLast[k] > spanHi)
                spanHi = sBakeRowLast[k];
        }
    }
    spanLo--;
    spanHi++;
    out = &frame[(y / 8) * 8 * TILE_SIZE_4BPP + (y % 8) * 4];
    for (x = job->xFirst; x <= job->xLast; x += 2)
    {
        u32 pair = 0, half;

        if (job->col[x] != 0xFF && job->col[x + 1] != 0xFF
         && ((twice ? job->col[x + 1] >> 1 : job->col[x + 1]) < spanLo || (twice ? job->col[x] >> 1 : job->col[x]) > spanHi))
            continue; // both pixels sample empty columns
        for (half = 0; half < 2; half++)
        {
            u32 c = job->col[x + half], e, b, h, d, f, v, px;

            if (c == 0xFF)
                continue;
            b = rowB[c];
            h = rowH[c];
            e = rowE[c];
            if (b == h)
            {
                px = e;
            }
            else
            {
                d = rowE[job->colL[x + half]];
                f = rowE[job->colR[x + half]];
                if (d == f)
                {
                    px = e;
                }
                else
                {
                    v = rowV[c];
                    if (job->colRight[x + half])
                        px = (v == f) ? f : e;
                    else
                        px = (d == v) ? d : e;
                }
            }
            pair |= px << (half * 4);
        }
        if (pair != 0)
            out[(x / 8) * TILE_SIZE_4BPP + (x % 8) / 2] = pair;
    }
}

static bool32 IsBakeJobCurrent(void)
{
    struct JadeBakeJob *job = &sBakeJob;

    return gMain.inBattle && gBattleSpritesDataPtr != NULL && gMonSpritesGfxPtr != NULL
        && job->position < MAX_BATTLERS_COUNT && gMonSpritesGfxPtr->spritesGfx[job->position] != NULL
        && sBakedPics[job->position].isMonPic && sBakedPics[job->position].gen == job->gen;
}

bool32 JadeSize_IsBaking(void)
{
    return sBakeJob.state == BAKE_UNPACK || sBakeJob.state == BAKE_ROWS;
}

// Scanlines the next step may take (measured in mGBA, with room to spare): an unpack, or an output row.
u32 JadeSize_BakeStepLines(void)
{
    return sBakeJob.state == BAKE_UNPACK ? 48 : 20;
}

// main.c, in what is left of a frame: one step of the bake (an unpack, or an output row).
void JadeSize_BakeStep(void)
{
    struct JadeBakeJob *job = &sBakeJob;
    struct JadeBakedPic *pic;

    if (!JadeSize_IsBaking())
        return;
    if (!IsBakeJobCurrent())
    {
        job->state = BAKE_IDLE;
        return;
    }
    pic = &sBakedPics[job->position];
    if (job->state == BAKE_UNPACK)
    {
        const u8 *frame = gMonSpritesGfxPtr->spritesGfx[job->position] + job->frame * MON_PIC_SIZE;
        bool32 drawn = UnpackPicFrame(frame);

        if (job->frame == 0 && drawn && !BakeFits(job->scale, job->yShift))
        {
            pic->noFitScale = job->scale; // the matrix draws it
            pic->noFitShift = job->yShift;
            job->state = BAKE_IDLE;
            return;
        }
        CpuFill32(0, (u32 *)sBakeOut[job->frame], MON_PIC_SIZE);
        SetUpBakeColumns(job);
        job->row = 0;
        job->state = drawn ? BAKE_ROWS : BAKE_UNPACK;
        if (!drawn) // stays empty
            job->frame++;
    }
    else
    {
        BakeRow(job, sBakeOut[job->frame], job->row);
        if (++job->row >= MON_PIC_HEIGHT)
        {
            job->frame++;
            job->state = BAKE_UNPACK;
        }
    }
    if (job->state == BAKE_UNPACK && job->frame >= job->frames)
        job->state = BAKE_READY;
}

// The sprite's tiles in VRAM again from the buffer: its frame now.
static void RefreshBattlerSpriteTiles(enum BattlerId battler, u32 position)
{
    u32 spriteId = gBattlerSpriteIds[battler], frame = 0;
    struct Sprite *sprite;

    if (spriteId >= MAX_SPRITES || !gSprites[spriteId].inUse || GetSpriteJadeMark(spriteId) != battler + 1)
        return;
    sprite = &gSprites[spriteId];
    if (sprite->images != gMonSpritesGfxPtr->frameImages[position] || sprite->usingSheet)
        return;
    if (sprite->anims != NULL && sprite->anims[sprite->animNum][sprite->animCmdIndex].type >= 0)
        frame = sprite->anims[sprite->animNum][sprite->animCmdIndex].frame.imageValue;
    if (frame >= MAX_MON_PIC_FRAMES)
        frame = 0;
    RequestSpriteFrameImageCopy(frame, sprite->oam.tileNum, sprite->images, sprite->compressedFast);
}

// Brings the buffer toward the scale asked for. TRUE: it holds the picture baked at that scale (draw it unscaled).
static bool32 UpdateBakedPic(enum BattlerId battler, u32 scale, s32 yShift)
{
    u32 position = GetBattlerPosition(battler);
    struct JadeBakedPic *pic;
    struct JadeBakeJob *job = &sBakeJob;
    u8 *buffer;

    if (IsContest() || position >= MAX_BATTLERS_COUNT || gMonSpritesGfxPtr == NULL)
        return FALSE;
    pic = &sBakedPics[position];
    buffer = gMonSpritesGfxPtr->spritesGfx[position];
    if (!pic->isMonPic || buffer == NULL)
        return FALSE;
    if (pic->bakedScale == scale && pic->bakedShift == yShift)
        return scale != Q_8_8(1);

    // a bake of this picture at this scale that is done: it goes in now, with the sprite unscaled this frame
    if (job->state == BAKE_READY && job->position == position)
    {
        if (job->gen == pic->gen && job->scale == scale && job->yShift == yShift)
        {
            CpuCopy32((const u32 *)sBakeOut, (u32 *)buffer, MON_PIC_SIZE * job->frames);
            pic->bakedScale = scale;
            pic->bakedShift = yShift;
            job->state = BAKE_IDLE;
            RefreshBattlerSpriteTiles(battler, position);
            return TRUE;
        }
        job->state = BAKE_IDLE; // an old one
    }
    if (pic->bakedScale != Q_8_8(1)) // baked at another size: back to the picture as it was loaded
    {
        HandleLoadSpecialPokePic(pic->isFront, buffer, pic->species, pic->personality);
        pic->bakedScale = Q_8_8(1);
        pic->bakedShift = 0;
        RefreshBattlerSpriteTiles(battler, position);
    }
    if (scale == Q_8_8(1) && yShift == 0)
    {
        pic->bakedShift = 0;
        return FALSE;
    }
    if (scale == Q_8_8(1) || (pic->noFitScale == scale && pic->noFitShift == yShift))
        return FALSE;
    if (job->state != BAKE_IDLE
     && !(job->position == position && (job->gen != pic->gen || job->scale != scale || job->yShift != yShift)))
        return FALSE; // another battler's bake goes first (or this one runs)
    job->position = position;
    job->battler = battler;
    job->gen = pic->gen;
    job->scale = scale;
    job->yShift = yShift;
    job->twice = (scale > Q_8_8(1));
    job->frame = 0;
    job->frames = pic->isFront ? MAX_MON_PIC_FRAMES : 1; // a back picture has one frame; the rest is stale
    job->state = BAKE_UNPACK;
    return FALSE;
}

// battle_gfx_sfx_util.c, right after a battler's Pokémon picture is loaded into its buffer (sent out, Transform,
// Illusion's end, a form change). The bake starts with the next frame's sync.
void JadeSize_OnBattlerPicLoaded(enum BattlerId battler, bool32 isFront, enum Species species, u32 personality)
{
    u32 position = GetBattlerPosition(battler);
    struct JadeBakedPic *pic;

    if (IsContest() || position >= MAX_BATTLERS_COUNT)
        return;
    pic = &sBakedPics[position];
    pic->isMonPic = TRUE;
    pic->isFront = isFront;
    pic->species = species;
    pic->personality = personality;
    pic->bakedScale = Q_8_8(1);
    pic->bakedShift = 0;
    pic->noFitScale = 0;
    pic->gen++;
}

// Something else went into the buffer (a trainer's picture, the Substitute doll, the ghost).
void JadeSize_OnBattlerPicOther(enum BattlerId battler)
{
    u32 position = GetBattlerPosition(battler);

    if (position < MAX_BATTLERS_COUNT)
    {
        sBakedPics[position].isMonPic = FALSE;
        sBakedPics[position].gen++;
    }
}

// The scale and shift the sprite is drawn with: none when its picture is baked.
static u32 GetBattlerDrawnScaleAndShift(enum BattlerId battler, s32 *yShift)
{
    u32 scale = GetBattlerScaleAndShift(battler, yShift);

    if (UpdateBakedPic(battler, scale, *yShift))
    {
        *yShift = 0;
        return Q_8_8(1);
    }
    return scale;
}

// BattleMainCB2, before the OAM buffer is built.
void JadeSize_SyncBattleSprites(void)
{
    u32 battler;

    if (gBattleSpritesDataPtr == NULL)
        return;
    for (battler = 0; battler < gBattlersCount; battler++)
    {
        u32 spriteId = gBattlerSpriteIds[battler];
        u32 scale;
        s32 yShift;

        if (spriteId >= MAX_SPRITES || !gSprites[spriteId].inUse || GetSpriteJadeMark(spriteId) != battler + 1)
            continue;
        scale = GetBattlerDrawnScaleAndShift(battler, &yShift);
        SetSpriteJadeScale(spriteId, scale, yShift);
    }
    if (sBakeJob.state == BAKE_READY) // its battler has no sprite now
        sBakeJob.state = BAKE_IDLE;
}

// A visible wild Pokémon has no Pokémon until its battle starts, and an object event has no room to keep a size, so
// its size comes from what it is and where it appeared: the same spawn, the same size, on the map and in the battle.
u32 JadeSize_ForOverworldEncounter(const struct ObjectEvent *owe)
{
    u32 seed = OW_SPECIES(owe);

    seed = seed * 31 + owe->trainerRange_berryTreeId; // the level (and its no-despawn flag)
    seed = seed * 31 + owe->localId;
    seed = seed * 31 + (u16)owe->initialCoords.x;
    seed = seed * 31 + (u16)owe->initialCoords.y;
    seed = seed * 31 + owe->mapNum;
    seed = seed * 31 + owe->mapGroup;
    return JadeSize_FromPersonality(seed);
}

// wild_encounter_ow.c: StartWildBattleWithOWE, once the battle's Pokémon is made.
void JadeSize_SetFromOverworldEncounter(struct Pokemon *mon, const struct ObjectEvent *owe)
{
    u32 size = JadeSize_ForOverworldEncounter(owe);
    SetMonData(mon, MON_DATA_JADE_SIZE, &size);
}

// The park's battle makes its Pokémon itself (jade_park.c): the size waits here until then.
void JadeSize_SetPendingWild(u32 size)
{
    sPendingWildSize = size + 1;
}

void JadeSize_ApplyPendingWild(struct Pokemon *mon)
{
    if (sPendingWildSize != 0)
    {
        u32 size = sPendingWildSize - 1;
        SetMonData(mon, MON_DATA_JADE_SIZE, &size);
        sPendingWildSize = 0;
    }
}

// OverworldBasic, before the OAM buffer is built.
void JadeSize_SyncFieldSprites(void)
{
    struct ObjectEvent *follower = GetFollowerObject();
    u32 i;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *obj = &gObjectEvents[i];
        u32 spriteId = obj->spriteId;
        u32 size, scale, height;
        enum Species species;

        if (!obj->active || spriteId >= MAX_SPRITES || !gSprites[spriteId].inUse)
            continue;
        if (!IS_OW_MON_OBJ(obj) || !JadeSize_AreOn())
        {
            SetSpriteJadeScale(spriteId, Q_8_8(1), 0);
            continue;
        }
        species = OW_SPECIES(obj);
        if (obj == follower)
        {
            // Project Jade (S-10): the lead's size, read from the party (each read decrypts the Pokémon) when the
            // follower's species changes or every 32 frames, not every frame
            static u16 sFollowerSpecies;
            static u8 sFollowerSize, sFollowerAge;
            if (species != sFollowerSpecies || sFollowerAge == 0)
            {
                struct Pokemon *mon = GetFirstLiveMon();
                sFollowerSpecies = species;
                sFollowerSize = mon != NULL ? GetMonData(mon, MON_DATA_JADE_SIZE) : JADE_SIZE_M;
                sFollowerAge = 32;
            }
            sFollowerAge--;
            size = JadeSize_Shown(species, sFollowerSize);
        }
        else if (IsOverworldWildEncounter(obj, OWE_ANY))
        {
            size = JadeSize_Shown(species, JadeSize_ForOverworldEncounter(obj));
        }
        else
        {
            size = JadeSize_Shown(species, GetMapObjectSize(obj));
        }
        scale = JadeSize_FieldScale(size);
        // An overworld Pokémon stands on the bottom of its frame: the bottom stays on the tile.
        height = gOamDimensions[gSprites[spriteId].oam.shape][gSprites[spriteId].oam.size].height;
        SetSpriteJadeScale(spriteId, scale, ((s32)(height / 2) * (Q_8_8(1) - (s32)scale)) / 256);
    }
}

// battle_anim.c: MoveBattlerSpriteToBG. Many move animations (monbg) hide a battler's sprite and draw its picture on
// BG1 or BG2, where no matrix can scale it, so the picture is drawn there already scaled, pixel for pixel as the OAM
// matrix samples it. The BG's tile (0, 0) stays 32 px left of and above the sprite's centre, as in vanilla, so every
// animation's BG offsets stay right; a grown picture spills over the tilemap's wrapped edges (columns 62-63, rows
// 30-31), the second screen block's part kept here. FALSE: draw it the vanilla way (not scaled, a contest, no room).
#define BG_PIC_TILES      (0x1000 / TILE_SIZE_4BPP) // the room vanilla loads for the picture
#define BG_PIC_FIRST_TILE (-2)                      // the tiles drawn: -2..9 across and down
#define BG_PIC_TILE_SPAN  12

struct JadeBgPic
{
    u8 *tiles;
    u16 *tilemap;
    u16 tilesOffset;
    u8 battler;
    u8 battlerPosition;
    u8 paletteId;
    bool8 active;
};

EWRAM_DATA static u16 sBgWrapTilemap[2][32 * 32] = {0}; // BG1, BG2: their tilemap's second screen block
EWRAM_DATA static bool8 sBgWrapUsed[2] = {0};
EWRAM_DATA static struct JadeBgPic sBgPic[2] = {0}; // the battler on BG1, BG2, for a picture swap (Transform)

static u16 BgEmptyEntry(u32 bgId)
{
    return bgId == 1 ? 0xFFFF : 0; // what MoveBattlerSpriteToBG fills each BG's tilemap with
}

bool32 JadeSize_DrawBattlerOnBg(u32 bgId, enum BattlerId battler, u32 battlerPosition, u32 paletteId, u8 *tiles,
                                u16 *tilemap, u32 tilesOffset)
{
    s8 srcX[BG_PIC_TILE_SPAN * 8], srcY[BG_PIC_TILE_SPAN * 8];
    u32 spriteId, scale, inv, nextTile, which, i, tx, ty, row, col;
    s32 yShift;
    const u8 *src;
    u16 empty;

    if (IsContest() || battler >= MAX_BATTLERS_COUNT || (bgId != 1 && bgId != 2))
        return FALSE;
    which = bgId - 1;
    sBgPic[which].tiles = tiles;
    sBgPic[which].tilemap = tilemap;
    sBgPic[which].tilesOffset = tilesOffset;
    sBgPic[which].battler = battler;
    sBgPic[which].battlerPosition = battlerPosition;
    sBgPic[which].paletteId = paletteId;
    sBgPic[which].active = TRUE;
    spriteId = gBattlerSpriteIds[battler];
    if (spriteId >= MAX_SPRITES || GetSpriteJadeMark(spriteId) != battler + 1)
        return FALSE;
    scale = GetBattlerDrawnScaleAndShift(battler, &yShift); // a baked picture is copied as it is
    if (scale == Q_8_8(1))
        return FALSE;
    inv = 0x10000 / scale;
    src = gMonSpritesGfxPtr->spritesGfx[battlerPosition];
    empty = BgEmptyEntry(bgId);

    // The source pixel for each column and row drawn (-1: none). The OAM matrix samples (inv * d) >> 8 from the
    // picture's centre, d the distance from the drawn sprite's centre (32, 32 + yShift in BG pixels).
    for (i = 0; i < BG_PIC_TILE_SPAN * 8; i++)
    {
        s32 d = (s32)i + BG_PIC_FIRST_TILE * 8 - 32;
        s32 sx = ((d * (s32)inv) >> 8) + 32;
        s32 sy = (((d - yShift) * (s32)inv) >> 8) + 32;
        srcX[i] = (sx >= 0 && sx < 64) ? sx : -1;
        srcY[i] = (sy >= 0 && sy < 64) ? sy : -1;
    }

    for (i = 0; i < 32 * 32; i++)
        sBgWrapTilemap[which][i] = empty;
    nextTile = 0;
    for (ty = 0; ty < BG_PIC_TILE_SPAN; ty++)
    {
        for (tx = 0; tx < BG_PIC_TILE_SPAN; tx++)
        {
            ALIGNED(4) u8 tile[TILE_SIZE_4BPP];
            bool32 blank = TRUE;
            s32 mapX = (s32)tx + BG_PIC_FIRST_TILE, mapY = (s32)ty + BG_PIC_FIRST_TILE;
            u16 *entry;
            u32 y, x;

            for (y = 0; y < 8; y++)
            {
                s32 sy = srcY[ty * 8 + y];
                for (x = 0; x < 8; x += 2)
                {
                    u32 pair = 0, half;
                    for (half = 0; half < 2; half++)
                    {
                        s32 sx = srcX[tx * 8 + x + half];
                        if (sx >= 0 && sy >= 0)
                        {
                            u8 b = src[((sy / 8) * 8 + sx / 8) * TILE_SIZE_4BPP + (sy % 8) * 4 + (sx % 8) / 2];
                            pair |= ((sx & 1) ? (b >> 4) : (b & 0xF)) << (half * 4);
                        }
                    }
                    tile[y * 4 + x / 2] = pair;
                    if (pair != 0)
                        blank = FALSE;
                }
            }
            row = (u32)mapY & 31;
            col = (u32)mapX & 63;
            entry = (col < 32) ? &tilemap[row * 32 + col] : &sBgWrapTilemap[which][row * 32 + col - 32];
            if (blank)
            {
                *entry = empty;
                continue;
            }
            if (nextTile >= BG_PIC_TILES)
                return FALSE; // can't happen at 1.15x (at most 110 tiles); the vanilla picture then
            memcpy(&tiles[nextTile * TILE_SIZE_4BPP], tile, TILE_SIZE_4BPP);
            *entry = (tilesOffset + nextTile) | (paletteId << 12);
            nextTile++;
        }
    }
    LoadBgTiles(bgId, tiles, 0x1000, tilesOffset);
    LoadBgTilemap(bgId, tilemap, BG_SCREEN_SIZE, 0);
    LoadBgTilemap(bgId, sBgWrapTilemap[which], BG_SCREEN_SIZE, 32 * 32);
    sBgWrapUsed[which] = TRUE;
    return TRUE;
}

// battle_anim_mons.c: ClearBattleAnimBg (clearmonbg and the effects that reuse the BG): its own clearing leaves
// the second screen block alone.
void JadeSize_ClearBattlerBg(u32 bgId)
{
    u32 which = bgId - 1, i;

    if ((bgId != 1 && bgId != 2) || !sBgWrapUsed[which])
        return;
    for (i = 0; i < 32 * 32; i++)
        sBgWrapTilemap[which][i] = BgEmptyEntry(bgId);
    LoadBgTilemap(bgId, sBgWrapTilemap[which], BG_SCREEN_SIZE, 32 * 32);
    sBgWrapUsed[which] = FALSE;
    sBgPic[which].active = FALSE;
}

// battle_anim_effects_3.c: AnimTask_TransformMon and AnimTask_HideSwapSprite (Transform, form changes, Mega
// Evolution) load the battler's new picture into its BG's tiles in vanilla order, under the tilemap drawn here. The
// picture is drawn again at the new species' size, or the vanilla tilemap is put back if that is 1x.
void JadeSize_RedrawBattlerOnBg(enum BattlerId battler)
{
    u32 which, i, j;

    for (which = 0; which < 2; which++)
    {
        struct JadeBgPic *pic = &sBgPic[which];
        u32 bgId = which + 1;

        if (!pic->active || pic->battler != battler)
            continue;
        if (JadeSize_DrawBattlerOnBg(bgId, battler, pic->battlerPosition, pic->paletteId, pic->tiles, pic->tilemap,
                                     pic->tilesOffset))
            continue;
        if (!sBgWrapUsed[which])
            continue; // the vanilla tilemap is still there
        for (i = 0; i < 32 * 32; i++)
            pic->tilemap[i] = BgEmptyEntry(bgId);
        for (i = 0; i < 8; i++)
        {
            for (j = 0; j < 8; j++)
                pic->tilemap[i * 32 + j] = (pic->tilesOffset + i * 8 + j) | (pic->paletteId << 12);
        }
        LoadBgTilemap(bgId, pic->tilemap, BG_SCREEN_SIZE, 0);
        JadeSize_ClearBattlerBg(bgId);
        pic->active = TRUE;
    }
}
