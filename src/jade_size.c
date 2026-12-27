#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "bg.h"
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
//   or more is always L; Theta Deoxys and its formes are always M (G23-c); otherwise the stored size.
// - Battle: S 0.8x, M 1x, L 1.1x, XL 1.15x (G23-a). Each frame (BattleMainCB2) the battlers' Pokémon sprites get
//   their scale, the feet staying where they were; the Gen 4 shadow under a foe is scaled with it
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

// The size a Pokémon of this species with this stored size is drawn at.
u32 JadeSize_Shown(enum Species species, u32 storedSize)
{
    if (!JadeSize_AreOn() || JadeSize_IsLockedM(species))
        return JADE_SIZE_M;
    if (JadeSize_IsLockedL(species))
        return JADE_SIZE_L;
    return storedSize < JADE_SIZE_COUNT ? storedSize : JADE_SIZE_M;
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
    if (!JadeSize_AreOn() || gBattleSpritesDataPtr == NULL || battler >= gBattlersCount)
        return Q_8_8(1);
    if (gBattleSpritesDataPtr->battlerData[battler].behindSubstitute)
        return Q_8_8(1); // the sprite shows the doll
    return JadeSize_BattleScale(JadeSize_Shown(GetBattlerVisualSpecies(battler),
                                               GetMonData(GetBattlerShownMon(battler), MON_DATA_JADE_SIZE)));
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
        scale = GetBattlerScaleAndShift(battler, &yShift);
        SetSpriteJadeScale(spriteId, scale, yShift);
    }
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
            struct Pokemon *mon = GetFirstLiveMon();
            size = JadeSize_Shown(species, mon != NULL ? GetMonData(mon, MON_DATA_JADE_SIZE) : JADE_SIZE_M);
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
        // A big follower walking behind the player (below on the screen, so drawn in front) would hide them: it is
        // drawn behind the player instead. The object code sets its subpriority each frame, before this.
        if (obj == follower && scale > Q_8_8(1))
        {
            struct Sprite *player = &gSprites[gObjectEvents[gPlayerAvatar.objectEventId].spriteId];
            if (player->inUse && player->oam.priority == gSprites[spriteId].oam.priority
             && player->subpriority < 0xFF && gSprites[spriteId].subpriority <= player->subpriority)
                gSprites[spriteId].subpriority = player->subpriority + 1;
        }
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
    scale = GetBattlerScaleAndShift(battler, &yShift);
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
