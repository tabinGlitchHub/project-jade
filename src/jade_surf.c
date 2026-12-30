#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_effect_helpers.h"
#include "field_weather.h"
#include "jade_surf.h"
#include "pokemon.h"
#include "sprite.h"
#include "task.h"
#include "constants/field_effects.h"
#include "constants/map_types.h"
#include "constants/rgb.h"

// Project Jade, goal 16 (G18-a): Surf mounts. See jade_surf.h and flows/80-inherent-hms.md's neighbour, flows/90-surf-mounts.md.

#define TAG_JADE_SURF_MOUNT_PAL 0xD7A1
#define SHINY_BIT 0x8000

// Directions as the blob's animations number them.
enum { DIR_S, DIR_N, DIR_W, DIR_E };

#include "data/jade_surf_mounts.h"


// Every direction has two pictures, the foam's two phases (the foam is part of the mount's picture: a sprite of its own cost a
// slot of the 64 and 8 tiles, and on a crowded map that starved the shadows, which showed as bright halos under every object).
static const union AnimCmd sAnimFaceSouth[] = { ANIMCMD_FRAME(0, 16), ANIMCMD_FRAME(1, 16), ANIMCMD_JUMP(0) };
static const union AnimCmd sAnimFaceNorth[] = { ANIMCMD_FRAME(2, 16), ANIMCMD_FRAME(3, 16), ANIMCMD_JUMP(0) };
static const union AnimCmd sAnimFaceWest[] = { ANIMCMD_FRAME(4, 16), ANIMCMD_FRAME(5, 16), ANIMCMD_JUMP(0) };
static const union AnimCmd sAnimFaceEastFlipped[] = { ANIMCMD_FRAME(4, 16, .hFlip = TRUE), ANIMCMD_FRAME(5, 16, .hFlip = TRUE), ANIMCMD_JUMP(0) };
static const union AnimCmd sAnimFaceEastOwn[] = { ANIMCMD_FRAME(6, 16), ANIMCMD_FRAME(7, 16), ANIMCMD_JUMP(0) };
static const union AnimCmd *const sAnimsFlipped[] = { sAnimFaceSouth, sAnimFaceNorth, sAnimFaceWest, sAnimFaceEastFlipped };
static const union AnimCmd *const sAnimsOwnEast[] = { sAnimFaceSouth, sAnimFaceNorth, sAnimFaceWest, sAnimFaceEastOwn };

static EWRAM_DATA struct SpriteFrameImage sMountImages[8] = {0};
static EWRAM_DATA struct SpriteTemplate sMountTemplate = {0};
static EWRAM_DATA u8 sMountSpriteId = 0;
static EWRAM_DATA const struct JadeSurfMount *sMount = NULL;     // the mount being drawn
// The two palettes are loaded by the first update, once the weather has taken its own palette slot (see TryLoadPalettes).
static EWRAM_DATA const u16 *sMountPalette = NULL;
static EWRAM_DATA bool8 sPalettesPending = FALSE;
static EWRAM_DATA u16 sClimbTimer = 0;                           // frames into a waterfall climb, 0 when not climbing
static EWRAM_DATA u8 sTopTimer = 0;                              // frames left of the splash at the top, 0 when none
static EWRAM_DATA struct SpriteTemplate sSprayTemplate = {0};

const struct JadeSurfMount *JadeSurf_Find(enum Species species)
{
    for (u32 i = 0; i < ARRAY_COUNT(sJadeSurfMounts); i++)
    {
        if (sJadeSurfMounts[i].species == species)
            return &sJadeSurfMounts[i];
    }
    return NULL;
}

void JadeSurf_RememberMount(u32 partySlot)
{
    struct Pokemon *mon;
    u32 value;

    if (partySlot >= PARTY_SIZE)
        return;
    mon = &gParties[B_TRAINER_PLAYER][partySlot];
    value = GetMonData(mon, MON_DATA_SPECIES);
    if (IsMonShiny(mon))
        value |= SHINY_BIT;
    VarSet(VAR_JADE_SURF_MON, value);
}

const struct JadeSurfMount *JadeSurf_GetCurrent(enum Species *species, bool32 *shiny)
{
    u32 value = VarGet(VAR_JADE_SURF_MON);

    *species = value & ~SHINY_BIT;
    *shiny = (value & SHINY_BIT) != 0;
    return JadeSurf_Find(*species);
}

// G18-d: the surf speed. The multiplier in thousandths: 800 + 5 per point of Speed above 40, held to 800..2000.
#define SURF_SPEED_FLOOR 40
#define SURF_MULT_MIN 800
#define SURF_MULT_MAX 2000
#define SURF_MULT_PER_POINT 5
#define SURF_VANILLA_FRAMES 8       // MOVE_SPEED_FAST_1: 8 frames of 2 px

u32 JadeSurf_FramesPerTile(u32 speed)
{
    u32 mult = SURF_MULT_MIN;

    if (speed > SURF_SPEED_FLOOR)
        mult += (speed - SURF_SPEED_FLOOR) * SURF_MULT_PER_POINT;
    if (mult > SURF_MULT_MAX)
        mult = SURF_MULT_MAX;
    // 8 frames at 1x, rounded to the nearest frame
    return (SURF_VANILLA_FRAMES * 1000 * 2 + mult) / (2 * mult);
}

u32 JadeSurf_GetSurferSpeed(void)
{
    enum Species species;
    bool32 shiny;

    JadeSurf_GetCurrent(&species, &shiny);
    if (species == SPECIES_NONE)
        return 0;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (GetMonData(mon, MON_DATA_SPECIES) == species && !GetMonData(mon, MON_DATA_IS_EGG) && IsMonShiny(mon) == shiny)
            return GetMonData(mon, MON_DATA_SPEED);
    }
    return 0;
}

u32 JadeSurf_GetStepFrames(void)
{
    u32 speed = JadeSurf_GetSurferSpeed();

    if (speed == 0)
        return SURF_VANILLA_FRAMES;
    return JadeSurf_FramesPerTile(speed);
}

u32 JadeSurf_StepPixels(u32 frames, u32 i)
{
    return 16 * (i + 1) / frames - 16 * i / frames;
}

u32 JadeSurf_GetMountCount(void)
{
    return ARRAY_COUNT(sJadeSurfMounts);
}

const struct JadeSurfMount *JadeSurf_GetMountAt(u32 index)
{
    return &sJadeSurfMounts[index];
}

bool32 JadeSurf_IsMountSprite(struct Sprite *sprite)
{
    return sprite->images == sMountImages;
}

// The mount's centre is lower than the blob's by this much: the mount hangs `size / 5` below the player's frame (as the review
// sheets draw it), plus half the extra size of a 64x64 frame; the blob's centre is 8 below the player's.
static s32 MountYAdjust(const struct JadeSurfMount *mount)
{
    return mount->size / 5 + (mount->size - 32) / 2 - 8;
}

s32 JadeSurf_GetMountYAdjust(const struct JadeSurfMount *mount)
{
    return MountYAdjust(mount);
}

// G30: a mount for someone else (the surf race's rivals): the caller keeps the pictures and the template, the palette gets its own
// tag. The sprite has no callback; the caller places it every frame. MAX_SPRITES when the species has no mount or nothing is free.
u32 JadeSurf_CreateOtherMount(enum Species species, struct SpriteFrameImage *images, struct SpriteTemplate *template, u16 paletteTag,
                              s16 x, s16 y, u8 subpriority)
{
    const struct JadeSurfMount *mount = JadeSurf_Find(species);
    u16 palette[16];
    u32 frameBytes, paletteNum;

    if (mount == NULL || gSpeciesInfo[species].overworldPalette == NULL)
        return MAX_SPRITES;
    if (IndexOfSpritePaletteTag(paletteTag) == 0xFF)
    {
        CpuCopy16(gSpeciesInfo[species].overworldPalette, palette, sizeof(palette));
        if (mount->foamOver & 1)
            palette[mount->foamIdx[0]] = RGB(31, 31, 31);
        if (mount->foamOver & 2)
            palette[mount->foamIdx[1]] = RGB(21, 26, 31);
        paletteNum = LoadSpritePalette(&(struct SpritePalette){ .data = palette, .tag = paletteTag });
        if (paletteNum >= 16)
            return MAX_SPRITES;
        UpdateSpritePaletteWithWeather(paletteNum, FALSE);
    }
    frameBytes = mount->size * mount->size / 2;
    for (u32 i = 0; i < mount->frames * 2; i++)
    {
        images[i].data = (const u8 *)mount->gfx + i * frameBytes;
        images[i].size = frameBytes;
    }
    *template = (struct SpriteTemplate){
        .tileTag = TAG_NONE,
        .paletteTag = paletteTag,
        .oam = mount->size == 64 ? &gObjectEventBaseOam_64x64 : &gObjectEventBaseOam_32x32,
        .anims = mount->frames == 4 ? sAnimsOwnEast : sAnimsFlipped,
        .images = images,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    };
    return CreateSprite(template, x, y + MountYAdjust(mount), subpriority);
}

// Sprite palettes are only 16 slots and a crowded map (Route 119) fills them. When the player is already surfing as the map
// loads, the mount is made before the weather takes its slot; if the mount took the last one the weather had none and every
// shadow was drawn with a stray palette (bright blue outlines under the player and the objects). So the mount waits, hidden,
// until the weather palette exists, and only then takes its own.
static bool32 TryLoadPalettes(void)
{
    u32 paletteNum;
    u16 palette[16];

    if (!sPalettesPending)
        return TRUE;
    if (IndexOfSpritePaletteTag(PALTAG_WEATHER) == 0xFF)
        return FALSE;
    FreeSpritePaletteByTag(TAG_JADE_SURF_MOUNT_PAL);
    // The foam has no palette of its own (a second slot starved the shadows of a crowded map): its two colours are written into
    // indices of the Pokémon's palette that its frames never use (or, when it has none to spare, the foam borrows the nearest
    // colour the Pokémon has).
    CpuCopy16(sMountPalette, palette, sizeof(palette));
    if (sMount->foamOver & 1)
        palette[sMount->foamIdx[0]] = RGB(31, 31, 31);
    if (sMount->foamOver & 2)
        palette[sMount->foamIdx[1]] = RGB(21, 26, 31);
    paletteNum = LoadSpritePalette(&(struct SpritePalette){ .data = palette, .tag = TAG_JADE_SURF_MOUNT_PAL });
    if (paletteNum >= 16)
        return FALSE;
    UpdateSpritePaletteWithWeather(paletteNum, FALSE);
    sPalettesPending = FALSE;
    return TRUE;
}

// Gives the palette slot back once the mount sprite is gone (landed, Dive): a slot held for good starves other things on a
// crowded map.
static void Task_JadeSurfWatch(u8 taskId)
{
    struct Sprite *sprite = &gSprites[sMountSpriteId];

    if (!sprite->inUse || !JadeSurf_IsMountSprite(sprite))
    {
        FreeSpritePaletteByTag(TAG_JADE_SURF_MOUNT_PAL);
        sPalettesPending = FALSE;
        DestroyTask(taskId);
    }
}

u32 JadeSurf_CreateMount(s16 x, s16 y)
{
    enum Species species;
    bool32 shiny;
    const struct JadeSurfMount *mount = JadeSurf_GetCurrent(&species, &shiny);
    const void *palette;
    u32 frameBytes, spriteId;

    if (mount == NULL || gMapHeader.mapType == MAP_TYPE_UNDERWATER)
        return MAX_SPRITES;     // no sprite for it, or Dive: the old blob
    palette = shiny ? gSpeciesInfo[species].overworldShinyPalette : gSpeciesInfo[species].overworldPalette;
    if (palette == NULL)
        return MAX_SPRITES;

    // the species' own overworld palette, in a slot of its own, loaded by the first update (TryLoadPalettes)
    sMountPalette = palette;
    sPalettesPending = TRUE;

    sMount = mount;
    frameBytes = mount->size * mount->size / 2;
    for (u32 i = 0; i < mount->frames * 2; i++)
    {
        sMountImages[i].data = (const u8 *)mount->gfx + i * frameBytes;
        sMountImages[i].size = frameBytes;
    }
    sMountTemplate = (struct SpriteTemplate){
        .tileTag = TAG_NONE,
        .paletteTag = TAG_JADE_SURF_MOUNT_PAL,
        .oam = mount->size == 64 ? &gObjectEventBaseOam_64x64 : &gObjectEventBaseOam_32x32,
        .anims = mount->frames == 4 ? sAnimsOwnEast : sAnimsFlipped,
        .images = sMountImages,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = UpdateSurfBlobFieldEffect,
    };
    spriteId = CreateSpriteAtEndUnchecked(&sMountTemplate, x, y + MountYAdjust(mount), 150);
    if (spriteId == MAX_SPRITES)
    {
        sPalettesPending = FALSE;
    }
    else
    {
        gSprites[spriteId].invisible = TRUE;
        sMountSpriteId = spriteId;
        if (!FuncIsActiveTask(Task_JadeSurfWatch))
            CreateTask(Task_JadeSurfWatch, 0xFF);
    }
    return spriteId;
}

// Climbing a waterfall (user, 2026-12-27): the mount strains up through the falling water. The foam churns four times as fast,
// mount and rider shudder a pixel, and spray bursts up at the sides of the foam, one side then the other. The spray uses the
// big splash of a jump into water; its sprites live only for their animation (32 frames, so about three at once), so a crowded map (Route 119) loses no slot for
// long, and with no slot or palette free there is simply no spray.
// At the top (user, 2026-12-27) the mount bursts out: spray at both ends of the foam at once, a second, wider pair a few frames
// later, and the mount dips and settles as it levels out (sTopDip, one entry per frame).
#define CLIMB_SPRAY_EVERY 10
#define TOP_SECOND_BURST  8      // frames after the first burst
static const s8 sTopDip[] = {1, 2, 3, 3, 3, 2, 2, 1, 1, 1, 0, 0, -1, -1, 0, 0};

static bool32 IsClimbingWaterfall(void)
{
    return FieldEffectActiveListContains(FLDEFF_USE_WATERFALL) && !FieldEffectActiveListContains(FLDEFF_FIELD_MOVE_SHOW_MON);
}

#define sSprayDx data[0]
#define sSprayDy data[1]

static void SpriteCB_ClimbSpray(struct Sprite *sprite)
{
    struct Sprite *mount = &gSprites[sMountSpriteId];

    if (sprite->animEnded || !mount->inUse || !JadeSurf_IsMountSprite(mount))
    {
        FieldEffectFreeGraphicsResources(sprite);
        return;
    }
    sprite->x = mount->x + mount->x2 + sprite->sSprayDx;
    sprite->y = mount->y + sprite->sSprayDy;
    sprite->y2 = mount->y2;
    sprite->oam.priority = mount->oam.priority;
    sprite->subpriority = mount->subpriority > 0 ? mount->subpriority - 1 : 0;
}

static void ClimbSpray(struct Sprite *mount, u32 dir, bool32 left, s32 wider)
{
    u32 paletteSlot, spriteId;
    bool32 loaded = IndexOfSpritePaletteTag(gSpritePalette_GeneralFieldEffect0.tag) != 0xFF;
    s32 half = sMount->foamW[dir] / 2;

    paletteSlot = LoadSpritePalette(&gSpritePalette_GeneralFieldEffect0);
    if (paletteSlot == 0xFF)
        return;
    if (!loaded)
    {
        SetPaletteColorMapType(paletteSlot + 16, COLOR_MAP_DARK_CONTRAST);
        UpdateSpritePaletteWithWeather(paletteSlot, FALSE);
    }
    sSprayTemplate = *gFieldEffectObjectTemplatePointers[FLDEFFOBJ_JUMP_BIG_SPLASH];
    sSprayTemplate.callback = SpriteCB_ClimbSpray;
    spriteId = CreateSpriteAtEndUnchecked(&sSprayTemplate, mount->x, mount->y, 0);
    if (spriteId == MAX_SPRITES)
    {
        if (!loaded)
            FieldEffectFreePaletteIfUnused(paletteSlot);
        return;
    }
    gSprites[spriteId].coordOffsetEnabled = TRUE;
    // its 16x16 picture standing on the waterline, its middle 2 px inside the end of the foam
    gSprites[spriteId].sSprayDx = sMount->foamDx[dir] + (left ? -(half - 2 + wider) : half - 2 + wider);
    gSprites[spriteId].sSprayDy = sMount->waterline[dir] - sMount->size / 2 - 7;
    gSprites[spriteId].hFlip = left;
    SpriteCB_ClimbSpray(&gSprites[spriteId]);
}

#undef sSprayDx
#undef sSprayDy

void JadeSurf_UpdateMount(struct Sprite *mount, struct Sprite *playerSprite, u8 bobState, bool32 hasPlayerOffset)
{
    u32 dir = mount->animNum;

    if (dir > DIR_E || sMount == NULL)
        return;
    if (!TryLoadPalettes())
    {
        mount->invisible = TRUE;
        return;
    }
    mount->invisible = FALSE;
    mount->x2 = -sMount->riderDx[dir];
    mount->oam.paletteNum = IndexOfSpritePaletteTag(TAG_JADE_SURF_MOUNT_PAL);
    if (bobState == BOB_PLAYER_AND_MON)
    {
        // the blob's update has put the blob at the player's centre + 8 and the player at the blob's bob: move the mount to
        // where the review sheets draw it and the rider by this Pokémon's offset
        mount->y += MountYAdjust(sMount);
        // While fishing the player's offset is frozen (fishing.c) with the seat already in it: adding it again lifted the rider.
        if (!hasPlayerOffset)
            playerSprite->y2 += sMount->riderDy[dir];
    }
    // facing down the Pokémon is in front of the rider (its head); in the other views the rider is in front of it
    // (a lower subpriority is drawn in front)
    if (dir == DIR_S)
        mount->subpriority = playerSprite->subpriority > 0 ? playerSprite->subpriority - 1 : 0;
    else
        mount->subpriority = playerSprite->subpriority < 255 ? playerSprite->subpriority + 1 : 255;

    if (dir == DIR_N && bobState == BOB_PLAYER_AND_MON && IsClimbingWaterfall())
    {
        sClimbTimer++;
        if (mount->animDelayCounter > 3)
            mount->animDelayCounter = 3;     // the foam's phases every 4 frames instead of 16
        if (sClimbTimer & 4)
        {
            mount->y -= 1;                   // the blob's update sets y each frame (y2 holds the bob), so this lasts one frame
            playerSprite->y2 -= 1;
        }
        if (sClimbTimer % CLIMB_SPRAY_EVERY == 1)
            ClimbSpray(mount, dir, (sClimbTimer / CLIMB_SPRAY_EVERY) & 1, 0);
        return;
    }
    if (sClimbTimer != 0 && dir == DIR_N && bobState == BOB_PLAYER_AND_MON)
    {
        // the climb has just ended: out over the top
        ClimbSpray(mount, dir, TRUE, 0);
        ClimbSpray(mount, dir, FALSE, 0);
        sTopTimer = ARRAY_COUNT(sTopDip);
    }
    sClimbTimer = 0;
    if (sTopTimer != 0)
    {
        u32 i = ARRAY_COUNT(sTopDip) - sTopTimer;

        sTopTimer--;
        if (bobState != BOB_PLAYER_AND_MON)
            return;
        mount->y += sTopDip[i];
        playerSprite->y2 += sTopDip[i];
        if (i == TOP_SECOND_BURST)
        {
            ClimbSpray(mount, dir, TRUE, 4);
            ClimbSpray(mount, dir, FALSE, 4);
        }
    }
}
