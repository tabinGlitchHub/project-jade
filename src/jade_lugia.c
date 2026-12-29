// Project Jade (G19-s): The Guardian of the Seas. See include/jade_lugia.h and jade/docs/flows/60-soaring.md.

#include "global.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "jade_lugia.h"
#include "jade_soar.h"
#include "malloc.h"
#include "palette.h"
#include "script.h"
#include "sprite.h"
#include "task.h"
#include "constants/flags.h"
#include "constants/rgb.h"
#include "constants/species.h"

extern const u32 gObjectEventPic_Lugia[];

#define TAG_LUGIA_SHADOW 0x7A20
#define SHADOW_FRAMES 150        // the glide across the screen
#define SHADOW_FRAME_SIZE (64 * 64 / 2)

bool32 JadeLugia_HasAwoken(void)
{
    return JadeSoar_IsBirdDone(SPECIES_ARTICUNO) && JadeSoar_IsBirdDone(SPECIES_ZAPDOS)
        && JadeSoar_IsBirdDone(SPECIES_MOLTRES);
}

u32 JadeLugia_GetState(void)
{
    u32 state;

    if (!JadeLugia_HasAwoken())
        state = JADE_LUGIA_ASLEEP;
    else if (!FlagGet(FLAG_JADE_LUGIA_SHADOW_SEEN))
        state = JADE_LUGIA_SHADOW;
    else if (FlagGet(FLAG_JADE_DEFEATED_LUGIA))
        state = JADE_LUGIA_GONE;
    else
        state = JADE_LUGIA_IN_TRENCH;
    gSpecialVar_Result = state;
    return state;
}

// ------------------------------------------------------------------ the shadow
// Lugia's overworld pic (six 64x64 frames: down, up, left, two each) drawn in one dark colour, twice its size, half
// see-through where the field blends sprites.

static const struct OamData sOam_Shadow =
{
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_BLEND,
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 1,
};

static const union AffineAnimCmd sAffine_Double[] =
{
    AFFINEANIMCMD_FRAME(0x200, 0x200, 0, 0),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd sAffine_DoubleFlipped[] =
{
    AFFINEANIMCMD_FRAME(-0x200, 0x200, 0, 0),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sAffines_Shadow[] = {sAffine_Double, sAffine_DoubleFlipped};

static const struct SpriteTemplate sShadowTemplate =
{
    .tileTag = TAG_LUGIA_SHADOW,
    .paletteTag = TAG_LUGIA_SHADOW,
    .oam = &sOam_Shadow,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sAffines_Shadow,
    .callback = SpriteCallbackDummy,
};

#define tTimer   data[0]
#define tSprite  data[1]
#define tX0      data[2]
#define tY0      data[3]
#define tX1      data[4]
#define tY1      data[5]

// The two frames of one direction (first = 0 down, 2 up, 4 left) into dest.
static void LoadShadowFrames(u8 *dest, u32 first)
{
    const u32 *pic = gObjectEventPic_Lugia;

    if (IsCompressedData(pic))
    {
        u8 *all = Alloc(SHADOW_FRAME_SIZE * 6);

        DecompressDataWithHeaderWram(pic, all);
        memcpy(dest, all + first * SHADOW_FRAME_SIZE, SHADOW_FRAME_SIZE * 2);
        Free(all);
    }
    else if (OW_GFX_COMPRESS == OGC_FAST)
    {
        RlFastUncomp((const u8 *)pic, dest, first, SHADOW_FRAME_SIZE);
        RlFastUncomp((const u8 *)pic, dest + SHADOW_FRAME_SIZE, first + 1, SHADOW_FRAME_SIZE);
    }
    else
    {
        memcpy(dest, (const u8 *)pic + first * SHADOW_FRAME_SIZE, SHADOW_FRAME_SIZE * 2);
    }
}

static void Task_ShadowPass(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    struct Sprite *shadow = &gSprites[task->tSprite];

    task->tTimer++;
    shadow->x = task->tX0 + (task->tX1 - task->tX0) * task->tTimer / SHADOW_FRAMES;
    shadow->y = task->tY0 + (task->tY1 - task->tY0) * task->tTimer / SHADOW_FRAMES;
    shadow->oam.tileNum = GetSpriteTileStartByTag(TAG_LUGIA_SHADOW) + ((task->tTimer >> 4) & 1) * 64; // slow wingbeats
    if (task->tTimer < SHADOW_FRAMES)
        return;
    DestroySpriteAndFreeResources(shadow);
    DestroyTask(taskId);
    ScriptContext_Enable();
}

// From behind the player, over them and on out of sight, the way the trench lies.
void JadeLugia_ShadowPass(void)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s32 dx = JADE_LUGIA_TRENCH_X - player->currentCoords.x + MAP_OFFSET;
    s32 dy = JADE_LUGIA_TRENCH_Y - player->currentCoords.y + MAP_OFFSET;
    s32 len = max(abs(dx), abs(dy)) + min(abs(dx), abs(dy)) * 3 / 8; // about the distance
    u32 first, taskId;
    bool32 flip = FALSE;
    u8 *gfx = Alloc(SHADOW_FRAME_SIZE * 2);
    u16 palette[16];
    struct SpriteSheet sheet = {gfx, SHADOW_FRAME_SIZE * 2, TAG_LUGIA_SHADOW};
    struct SpritePalette pal = {palette, TAG_LUGIA_SHADOW};
    u8 spriteId;

    if (len == 0)
    {
        dy = 1;
        len = 1;
    }
    if (abs(dx) >= abs(dy))
    {
        first = 4;
        flip = (dx > 0);
    }
    else
    {
        first = dy > 0 ? 0 : 2;
    }
    LoadShadowFrames(gfx, first);
    for (u32 i = 0; i < 16; i++)
        palette[i] = RGB(2, 3, 8);
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&pal);
    Free(gfx);

    spriteId = CreateSprite(&sShadowTemplate, 0, 0, 0);
    StartSpriteAffineAnim(&gSprites[spriteId], flip);
    taskId = CreateTask(Task_ShadowPass, 80);
    gTasks[taskId].tSprite = spriteId;
    gTasks[taskId].tX0 = DISPLAY_WIDTH / 2 - dx * 200 / len;
    gTasks[taskId].tY0 = DISPLAY_HEIGHT / 2 - dy * 160 / len;
    gTasks[taskId].tX1 = DISPLAY_WIDTH / 2 + dx * 240 / len;
    gTasks[taskId].tY1 = DISPLAY_HEIGHT / 2 + dy * 200 / len;
    gSprites[spriteId].x = gTasks[taskId].tX0;
    gSprites[spriteId].y = gTasks[taskId].tY0;
}
