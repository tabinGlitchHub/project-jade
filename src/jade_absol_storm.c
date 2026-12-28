#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "jade_absol_storm.h"
#include "jade_quests.h"
#include "script.h"
#include "sprite.h"
#include "task.h"
#include "constants/jade_quests.h"
#include "constants/maps.h"

// Project Jade (G19-e, flow 85): The Bad Omen's lightning strike on Route 120 (jade/docs/design/QUEST_DRAFTS.md §1).
// special JadeAbsolStorm_Strike: a bolt lands on map tile (VAR_0x8004, VAR_0x8005): three 32x32 pieces stacked above
// the tile (strike, flash, fade), the ground flash on it, then the scorch, which glows for 2 seconds and cools. The
// script waits (waitstate) until the bolt is gone; special JadeAbsolStorm_ClearScorch takes the scorch away before the
// screen fades out. Art: graphics/jade/absol_storm/ (from jade/art/drafts/absol_storm/export_storm_gfx.py).

#define PALTAG_STORM_BOLT   0x4AB0
#define PALTAG_STORM_SCORCH 0x4AB1

#define BOLT_PIECES      3
#define BOLT_FRAME_TIME  4   // frames per bolt picture
#define BOLT_TIME        (BOLT_FRAME_TIME * 3 + 4)
#define IMPACT_DELAY     BOLT_FRAME_TIME
#define SCORCH_COOL_TIME 120 // about 2 seconds of embers

static const u16 sBoltPal[] = INCGFX_U16("graphics/jade/absol_storm/bolt.png", ".gbapal");
static const u32 sBoltGfx[] = INCGFX_U32("graphics/jade/absol_storm/bolt.png", ".4bpp");
static const u32 sImpactGfx[] = INCGFX_U32("graphics/jade/absol_storm/impact.png", ".4bpp");
static const u16 sScorchPal[] = INCGFX_U16("graphics/jade/absol_storm/scorch.png", ".gbapal");
static const u32 sScorchGfx[] = INCGFX_U32("graphics/jade/absol_storm/scorch.png", ".4bpp");

#define TILES_32x32 (16 * TILE_SIZE_4BPP)
#define TILES_16x16 (4 * TILE_SIZE_4BPP)

// bolt.png: strike, flash and fade, each as its top, middle and bottom piece.
static const struct SpriteFrameImage sBoltImages[] =
{
    {(const u8 *)sBoltGfx + 0 * TILES_32x32, TILES_32x32},
    {(const u8 *)sBoltGfx + 1 * TILES_32x32, TILES_32x32},
    {(const u8 *)sBoltGfx + 2 * TILES_32x32, TILES_32x32},
    {(const u8 *)sBoltGfx + 3 * TILES_32x32, TILES_32x32},
    {(const u8 *)sBoltGfx + 4 * TILES_32x32, TILES_32x32},
    {(const u8 *)sBoltGfx + 5 * TILES_32x32, TILES_32x32},
    {(const u8 *)sBoltGfx + 6 * TILES_32x32, TILES_32x32},
    {(const u8 *)sBoltGfx + 7 * TILES_32x32, TILES_32x32},
    {(const u8 *)sBoltGfx + 8 * TILES_32x32, TILES_32x32},
};

static const union AnimCmd sBoltAnim_Top[] = {ANIMCMD_FRAME(0, BOLT_FRAME_TIME), ANIMCMD_FRAME(3, BOLT_FRAME_TIME), ANIMCMD_FRAME(6, BOLT_FRAME_TIME), ANIMCMD_END};
static const union AnimCmd sBoltAnim_Middle[] = {ANIMCMD_FRAME(1, BOLT_FRAME_TIME), ANIMCMD_FRAME(4, BOLT_FRAME_TIME), ANIMCMD_FRAME(7, BOLT_FRAME_TIME), ANIMCMD_END};
static const union AnimCmd sBoltAnim_Bottom[] = {ANIMCMD_FRAME(2, BOLT_FRAME_TIME), ANIMCMD_FRAME(5, BOLT_FRAME_TIME), ANIMCMD_FRAME(8, BOLT_FRAME_TIME), ANIMCMD_END};
static const union AnimCmd *const sBoltAnims[] = {sBoltAnim_Top, sBoltAnim_Middle, sBoltAnim_Bottom};

static const struct SpriteFrameImage sImpactImages[] =
{
    {(const u8 *)sImpactGfx, TILES_32x32},
    {(const u8 *)sImpactGfx + TILES_32x32, TILES_32x32},
};
static const union AnimCmd sImpactAnim[] = {ANIMCMD_FRAME(0, 4), ANIMCMD_FRAME(1, 6), ANIMCMD_END};
static const union AnimCmd *const sImpactAnims[] = {sImpactAnim};

static const struct SpriteFrameImage sScorchImages[] =
{
    {(const u8 *)sScorchGfx, TILES_16x16},
    {(const u8 *)sScorchGfx + TILES_16x16, TILES_16x16},
};
static const union AnimCmd sScorchAnim_Fresh[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sScorchAnim_Cooled[] = {ANIMCMD_FRAME(1, 1), ANIMCMD_END};
static const union AnimCmd *const sScorchAnims[] = {sScorchAnim_Fresh, sScorchAnim_Cooled};

// The bolt comes down from the sky in front of everyone (priority 1, over the people and the tree tops: it lands on the tile
// south of the player, nearer the camera); the ground flash is in front of the people; the scorch lies on the ground, under them
// (priority 2 like the people, last in line: priority 3 would put it under the map's middle layer, where the grass is).
static const struct OamData sOam32 = {.shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 2};
static const struct OamData sOam32Sky = {.shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 1};
static const struct OamData sOam16 = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 2};

static const struct SpriteTemplate sBoltTemplate =
{
    .tileTag = TAG_NONE,
    .paletteTag = PALTAG_STORM_BOLT,
    .oam = &sOam32Sky,
    .anims = sBoltAnims,
    .images = sBoltImages,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sImpactTemplate =
{
    .tileTag = TAG_NONE,
    .paletteTag = PALTAG_STORM_BOLT,
    .oam = &sOam32,
    .anims = sImpactAnims,
    .images = sImpactImages,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sScorchTemplate =
{
    .tileTag = TAG_NONE,
    .paletteTag = PALTAG_STORM_SCORCH,
    .oam = &sOam16,
    .anims = sScorchAnims,
    .images = sScorchImages,
    .callback = SpriteCallbackDummy,
};

#define tTimer       data[0]
#define tScorch      data[1]
#define tBolt(i)     data[2 + (i)]
#define tImpact      data[5]
#define tX           data[6]
#define tY           data[7]
#define tWaiting     data[8] // the script still waits for the bolt

static u8 CreateStormSprite(const struct SpriteTemplate *template, s16 x, s16 y, u8 subpriority, u8 anim)
{
    u8 spriteId = CreateSprite(template, x, y, subpriority);

    if (spriteId < MAX_SPRITES)
    {
        gSprites[spriteId].coordOffsetEnabled = TRUE;
        StartSpriteAnim(&gSprites[spriteId], anim);
    }
    return spriteId;
}

static void DestroyStormSprite(s16 *spriteId)
{
    if (*spriteId < MAX_SPRITES)
        DestroySprite(&gSprites[*spriteId]);
    *spriteId = MAX_SPRITES;
}

static u8 LoadStormPalette(const u16 *pal, u16 tag)
{
    u8 index = LoadSpritePaletteWithTag(pal, tag);

    if (index != 0xFF)
        UpdateSpritePaletteWithWeather(index, FALSE); // the storm's darkness and the time of day, like the map around it
    return index;
}

// Screen position of the middle of the tile's top edge.
static void TileTopMiddle(s16 mapX, s16 mapY, s16 *x, s16 *y)
{
    SetSpritePosToMapCoords(mapX + MAP_OFFSET, mapY + MAP_OFFSET, x, y);
    *x += 8;
}

static void Task_Strike(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s16 x, y;
    u32 i;

    tTimer++;
    if (tTimer == IMPACT_DELAY)
    {
        TileTopMiddle(tX, tY, &x, &y);
        tImpact = CreateStormSprite(&sImpactTemplate, x, y, 0x10, 0);
    }
    if (tTimer == BOLT_TIME)
    {
        for (i = 0; i < BOLT_PIECES; i++)
            DestroyStormSprite(&tBolt(i));
        DestroyStormSprite(&tImpact);
        TileTopMiddle(tX, tY, &x, &y);
        tScorch = CreateStormSprite(&sScorchTemplate, x, y + 8, 0xFF, 0);
        if (tWaiting)
        {
            tWaiting = FALSE;
            ScriptContext_Enable();
        }
    }
    if (tTimer == BOLT_TIME + SCORCH_COOL_TIME && tScorch < MAX_SPRITES)
        StartSpriteAnim(&gSprites[tScorch], 1);
}

void JadeAbsolStorm_Strike(void)
{
    u8 taskId = CreateTask(Task_Strike, 80);
    s16 *data = gTasks[taskId].data;
    s16 x, y;
    u32 i;

    tX = gSpecialVar_0x8004;
    tY = gSpecialVar_0x8005;
    tScorch = tImpact = MAX_SPRITES;
    LoadStormPalette(sBoltPal, PALTAG_STORM_BOLT);
    LoadStormPalette(sScorchPal, PALTAG_STORM_SCORCH);
    TileTopMiddle(tX, tY, &x, &y);
    // The bolt's bottom piece ends 8 pixels into the tile, where the ground flash is.
    for (i = 0; i < BOLT_PIECES; i++)
        tBolt(i) = CreateStormSprite(&sBoltTemplate, x, y + 8 - 16 - 32 * (BOLT_PIECES - 1 - i), 0, i);
    tWaiting = TRUE; // the script's waitstate
}

void JadeAbsolStorm_ClearScorch(void)
{
    u8 taskId = FindTaskIdByFunc(Task_Strike);
    s16 *data;
    u32 i;

    if (taskId == TASK_NONE)
        return;
    data = gTasks[taskId].data;
    for (i = 0; i < BOLT_PIECES; i++)
        DestroyStormSprite(&tBolt(i));
    DestroyStormSprite(&tImpact);
    DestroyStormSprite(&tScorch);
    DestroyTask(taskId);
    FreeSpritePaletteByTag(PALTAG_STORM_BOLT);
    FreeSpritePaletteByTag(PALTAG_STORM_SCORCH);
}

// --- the quest's state ---------------------------------------------------------------------------------------

#define OMEN_STAGE_FOLLOW  1 // follow the couple onto Route 120
#define OMEN_STAGE_CATCHUP 2 // catch up with them in the storm

extern const u8 JadeOmen_EventScript_CrossingPaths[];
extern const u8 JadeOmen_EventScript_Warning[];

static bool32 OnMap(u32 mapGroup, u32 mapNum)
{
    return gSaveBlock1Ptr->location.mapGroup == mapGroup && gSaveBlock1Ptr->location.mapNum == mapNum;
}

// Before the quest the couple wait on the walkway from the first visit on, unless the Thousand-Year Tree is running
// (Fortree's Nurse Joy is missing then; one worry at a time).
bool8 JadeAbsolStorm_CoupleOutside(void)
{
    return JadeQuests_GetStatus(QUEST_ABSOL_OMEN) == JQS_NONE && JadeQuests_GetStatus(QUEST_ROGUE_SHIFTRY) != JQS_ACTIVE;
}

bool8 JadeAbsolStorm_CoupleAway(void)
{
    return JadeAbsolStorm_CoupleOutside()
        || (JadeQuests_GetStatus(QUEST_ABSOL_OMEN) == JQS_ACTIVE && JadeQuests_GetStage(QUEST_ABSOL_OMEN) <= OMEN_STAGE_CATCHUP);
}

bool8 JadeAbsolStorm_IsStormHere(void)
{
    u32 stage;

    if (!OnMap(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120)) || JadeQuests_GetStatus(QUEST_ABSOL_OMEN) != JQS_ACTIVE)
        return FALSE;
    stage = JadeQuests_GetStage(QUEST_ABSOL_OMEN);
    return stage == OMEN_STAGE_FOLLOW || stage == OMEN_STAGE_CATCHUP;
}

// Route 120 south of the long bridge: at stage 1 the path's row 19 (x 3-7, the only way south) has the Absol cross
// it; at stage 2 the meadow below (x 0-8, rows 24-27) brings the player up to the couple sheltering at (1,26), (2,26).
const u8 *JadeAbsolStorm_GetStepScript(void)
{
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;

    if (!JadeAbsolStorm_IsStormHere())
        return NULL;
    if (JadeQuests_GetStage(QUEST_ABSOL_OMEN) == OMEN_STAGE_FOLLOW)
        return (y == 19 && x >= 3 && x <= 7) ? JadeOmen_EventScript_CrossingPaths : NULL;
    return (y >= 24 && y <= 27 && x >= 0 && x <= 8) ? JadeOmen_EventScript_Warning : NULL;
}
