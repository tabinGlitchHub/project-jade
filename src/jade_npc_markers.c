#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_weather.h"
#include "jade_npc_markers.h"
#include "jade_quests.h"
#include "sprite.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/jade_quests.h"
#include "constants/maps.h"

// Project Jade (user 2026-12-31, flow 85): the speech bubbles over quest and gift givers.
//
// Who: src/data/jade_npc_markers.h (jade/tools/npc_markers.py, from the maps' people and their scripts) lists the
// people whose script starts a quest (bubble while JadeQuests_IsOffered) or gives something behind a flag (bubble
// while the flag is clear); the quest engine's own NPC givers (jade/input/quests.json) are asked at run time. A quest
// wins over a gift. Art: graphics/jade/npc_markers/bubbles.png (jade/tools/npc_markers_gfx.py).
//
// How: each frame two object slots are looked at in turn (all 16 in 8 frames); a bubble is made or removed for them.
// A bubble's callback follows its person (above the head, bobbing a pixel or two) and removes itself when the person
// is gone, so nothing is kept across map loads.

struct JadeNpcMarker
{
    u16 map;
    u8 localId;
    u8 kind;
    u16 what; // the quest, or the flag
};

#include "data/jade_npc_markers.h"

#define TAG_JADE_NPC_MARKER 0x4A4E
#define SLOTS_PER_FRAME     2
// The bubble's centre this far below the top of the person's 32-px frame (user, 2026-12-31: it floated too far up):
// people's heads start about 11 px down their frame, so the tail ends a pixel above the head (the bob lifts it 2 more)
#define BELOW_FRAME_TOP     5

#define sObjectId  data[0]
#define sLocalId   data[1]
#define sMapNum    data[2]
#define sMapGroup  data[3]
#define sKind      data[4]
#define sTimer     data[5]

static const u32 sBubblesGfx[] = INCGFX_U32("graphics/jade/npc_markers/bubbles.png", ".4bpp");
static const u16 sBubblesPal[] = INCGFX_U16("graphics/jade/npc_markers/bubbles.png", ".gbapal");

static const struct SpritePalette sBubblesPalette = {sBubblesPal, TAG_JADE_NPC_MARKER};

static const struct OamData sBubbleOam =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 1,
};

static const struct SpriteFrameImage sBubbleImages[] =
{
    {sBubblesGfx, 16 * 16 / 2},
    {sBubblesGfx + 16 * 16 / 2 / sizeof(u32), 16 * 16 / 2},
};

static const union AnimCmd sAnimQuest[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sAnimGift[] = {ANIMCMD_FRAME(1, 1), ANIMCMD_END};
static const union AnimCmd *const sBubbleAnims[] = {sAnimQuest, sAnimGift};

static void SpriteCB_Bubble(struct Sprite *sprite);

static const struct SpriteTemplate sBubbleTemplate =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_JADE_NPC_MARKER,
    .oam = &sBubbleOam,
    .anims = sBubbleAnims,
    .images = sBubbleImages,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Bubble,
};

static const s8 sBob[16] = {0, 0, -1, -1, -1, -2, -2, -2, -2, -2, -1, -1, -1, 0, 0, 0};

enum JadeNpcMarkerKind JadeNpcMarkers_GetKind(u16 map, u8 localId)
{
    bool32 gift = FALSE;

    if (JadeQuests_IsOfferedByNpc(map, localId))
        return JADE_MARKER_QUEST;
    for (u32 i = 0; i < ARRAY_COUNT(sJadeNpcMarkers); i++)
    {
        const struct JadeNpcMarker *m = &sJadeNpcMarkers[i];

        if (m->map != map || m->localId != localId)
            continue;
        if (m->kind == JADE_MARKER_QUEST && JadeQuests_IsOffered(m->what))
            return JADE_MARKER_QUEST;
        if (m->kind == JADE_MARKER_GIFT && !FlagGet(m->what))
            gift = TRUE;
    }
    return gift ? JADE_MARKER_GIFT : JADE_MARKER_NONE;
}

static bool32 IsPerson(const struct ObjectEvent *obj)
{
    return obj->active && !obj->isPlayer && obj->localId != OBJ_EVENT_ID_FOLLOWER && !IS_OW_MON_OBJ(obj)
        && obj->spriteId < MAX_SPRITES;
}

static void PlaceBubble(struct Sprite *sprite, const struct ObjectEvent *obj)
{
    const struct Sprite *body = &gSprites[obj->spriteId];

    sprite->x = body->x + body->x2;
    sprite->y = body->y + body->y2 + body->centerToCornerVecY + BELOW_FRAME_TOP * (-2 * body->centerToCornerVecY) / 32;
    sprite->y2 = sBob[(sprite->sTimer >> 2) & 15];
    sprite->invisible = obj->invisible || body->invisible;
    sprite->subpriority = 0;
}

static void DestroyBubble(struct Sprite *sprite)
{
    u32 paletteNum = sprite->oam.paletteNum;

    DestroySprite(sprite);
    FieldEffectFreePaletteIfUnused(paletteNum);
}

static void SpriteCB_Bubble(struct Sprite *sprite)
{
    const struct ObjectEvent *obj = &gObjectEvents[sprite->sObjectId];

    if (!IsPerson(obj) || obj->localId != sprite->sLocalId || obj->mapNum != sprite->sMapNum
     || obj->mapGroup != sprite->sMapGroup)
    {
        DestroyBubble(sprite);
        return;
    }
    sprite->sTimer++;
    PlaceBubble(sprite, obj);
}

static struct Sprite *FindBubble(u32 objectId)
{
    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        struct Sprite *sprite = &gSprites[i];

        if (sprite->inUse && sprite->callback == SpriteCB_Bubble && sprite->sObjectId == objectId)
            return sprite;
    }
    return NULL;
}

static void UpdateSlot(u32 objectId)
{
    const struct ObjectEvent *obj = &gObjectEvents[objectId];
    struct Sprite *bubble = FindBubble(objectId);
    enum JadeNpcMarkerKind kind = JADE_MARKER_NONE;
    u8 spriteId;

    if (IsPerson(obj))
        kind = JadeNpcMarkers_GetKind((obj->mapGroup << 8) | obj->mapNum, obj->localId);

    if (bubble != NULL && (bubble->sKind != kind || bubble->sLocalId != obj->localId))
    {
        DestroyBubble(bubble);
        bubble = NULL;
    }
    if (bubble != NULL || kind == JADE_MARKER_NONE)
        return;

    if (LoadSpritePalette(&sBubblesPalette) == 0xFF)
        return; // no free sprite palette here: no bubble
    UpdateSpritePaletteWithWeather(IndexOfSpritePaletteTag(TAG_JADE_NPC_MARKER), FALSE);
    spriteId = CreateSprite(&sBubbleTemplate, 0, 0, 0);
    if (spriteId == MAX_SPRITES)
    {
        FieldEffectFreePaletteIfUnused(IndexOfSpritePaletteTag(TAG_JADE_NPC_MARKER));
        return;
    }
    bubble = &gSprites[spriteId];
    bubble->coordOffsetEnabled = TRUE;
    bubble->sObjectId = objectId;
    bubble->sLocalId = obj->localId;
    bubble->sMapNum = obj->mapNum;
    bubble->sMapGroup = obj->mapGroup;
    bubble->sKind = kind;
    bubble->sTimer = objectId * 8; // people near each other don't bob together
    StartSpriteAnim(bubble, kind == JADE_MARKER_QUEST ? 0 : 1);
    PlaceBubble(bubble, obj);
}

void JadeNpcMarkers_Update(void)
{
    static u8 sNextSlot;

    for (u32 i = 0; i < SLOTS_PER_FRAME; i++)
    {
        UpdateSlot(sNextSlot);
        sNextSlot = (sNextSlot + 1) % OBJECT_EVENTS_COUNT;
    }
}
