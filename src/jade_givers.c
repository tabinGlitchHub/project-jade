#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "jade_givers.h"
#include "jade_quests.h"
#include "pokemon.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/event_object_movement.h"
#include "constants/jade_quests.h"
#include "constants/maps.h"
#include "constants/rtc.h"
#include "constants/species.h"

// Project Jade (G25-d, G25-e; flow 85): the quest givers' quests. See include/jade_givers.h.

extern const u8 JadeGivers_EventScript_FoundYou[];
extern const u8 JadeGivers_EventScript_AgainstTheTide[];

EWRAM_DATA u8 gJadeGiversWalk[40] = {0};

// The artist's pages (QUEST_POND_SKETCHBOOK's stages, in order).
static const u16 sSketchPages[] = {
    SPECIES_LOTAD, SPECIES_MARILL, SPECIES_SURSKIT, SPECIES_WINGULL, SPECIES_GOLDEEN, SPECIES_MAGIKARP,
    SPECIES_CORPHISH, SPECIES_BARBOACH, SPECIES_TENTACOOL, SPECIES_WAILMER, SPECIES_CLAMPERL, SPECIES_LUVDISC,
};

#define HIDING_BOY_X  2
#define HIDING_BOY_Y  24

static u32 CurrentMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
}

static bool32 IsMap(u32 map)
{
    return CurrentMap() == map;
}

#define MAP_ID(m) ((MAP_GROUP(m) << 8) | MAP_NUM(m))

static bool32 AtStage(u32 quest, u32 stage)
{
    return JadeQuests_GetStatus(quest) == JQS_ACTIVE && JadeQuests_GetStage(quest) == stage;
}

const u8 *JadeGivers_GetStepScript(void)
{
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;

    // Still hiding, stage 2: within 3 tiles of the hiding boy, his friend finds him.
    if (IsMap(MAP_ID(MAP_ROUTE101)) && AtStage(QUEST_STILL_HIDING, 1)
     && x - HIDING_BOY_X <= 3 && y - HIDING_BOY_Y <= 3 && HIDING_BOY_Y - y <= 3)
        return JadeGivers_EventScript_FoundYou;

    // The wave that went back, stage 1: on Route 118's islet, at night.
    if (IsMap(MAP_ID(MAP_ROUTE118)) && AtStage(QUEST_WRONG_WAVE, 0)
     && ((x == 42 && (y == 11 || y == 12)) || (x == 43 && y == 12)) && GetTimeOfDay() == TIME_NIGHT)
        return JadeGivers_EventScript_AgainstTheTide;

    return NULL;
}

// The species at the bottom of an evolution family (Lombre -> Lotad, Azumarill -> Azurill).
static u32 FamilyBase(u32 species)
{
    u32 i, pre;

    for (i = 0; i < 4; i++)
    {
        pre = GetSpeciesPreEvolution(species);
        if (pre == SPECIES_NONE)
            break;
        species = pre;
    }
    return species;
}

void JadeGivers_SketchCheck(void)
{
    u32 page = JadeQuests_GetStage(QUEST_POND_SKETCHBOOK), i, want;

    gSpecialVar_Result = FALSE;
    if (page >= ARRAY_COUNT(sSketchPages))
        page = ARRAY_COUNT(sSketchPages) - 1;
    StringCopy(gStringVar1, GetSpeciesName(sSketchPages[page]));
    ConvertIntToDecimalStringN(gStringVar2, page + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
    want = FamilyBase(sSketchPages[page]);
    for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
            continue;
        if (FamilyBase(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES)) == want)
        {
            gSpecialVar_Result = TRUE;
            return;
        }
    }
}

static bool32 PathHits(s32 x, s32 y, s32 tx, s32 ty, bool32 rowFirst, s32 px, s32 py)
{
    // Every tile entered along the L (the start excluded).
    s32 cx = x, cy = y;
    u32 leg;

    for (leg = 0; leg < 2; leg++)
    {
        bool32 horizontal = (leg == 0) == rowFirst;
        while (horizontal ? cx != tx : cy != ty)
        {
            if (horizontal)
                cx += cx < tx ? 1 : -1;
            else
                cy += cy < ty ? 1 : -1;
            if (cx == px && cy == py)
                return TRUE;
        }
    }
    return FALSE;
}

static u32 AddLeg(u32 n, s32 *c, s32 target, u8 dec, u8 inc)
{
    while (*c != target && n < ARRAY_COUNT(gJadeGiversWalk) - 2)
    {
        gJadeGiversWalk[n++] = *c < target ? inc : dec;
        *c += *c < target ? 1 : -1;
    }
    return n;
}

void JadeGivers_BuildWalk(void)
{
    u32 objId = GetObjectEventIdByLocalId(gSpecialVar_0x8004), n = 0;
    s32 x, y, tx = gSpecialVar_0x8005, ty = gSpecialVar_0x8006, px, py;
    bool32 rowFirst = TRUE;

    gJadeGiversWalk[0] = MOVEMENT_ACTION_STEP_END;
    if (objId >= OBJECT_EVENTS_COUNT)
        return;
    x = gObjectEvents[objId].currentCoords.x - MAP_OFFSET;
    y = gObjectEvents[objId].currentCoords.y - MAP_OFFSET;
    px = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.x - MAP_OFFSET;
    py = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.y - MAP_OFFSET;
    if (tx == px && ty == py)
        ty += (ty > y) ? -1 : 1; // never onto the player: the row before it
    if (PathHits(x, y, tx, ty, TRUE, px, py))
    {
        rowFirst = FALSE;
        if (PathHits(x, y, tx, ty, FALSE, px, py))
        {
            // Both ways cross the player: one row aside first (away from the player's row).
            s32 side = (py >= y) ? -1 : 1;
            gJadeGiversWalk[n++] = side < 0 ? MOVEMENT_ACTION_WALK_NORMAL_UP : MOVEMENT_ACTION_WALK_NORMAL_DOWN;
            y += side;
            rowFirst = TRUE;
        }
    }
    if (rowFirst)
    {
        n = AddLeg(n, &x, tx, MOVEMENT_ACTION_WALK_NORMAL_LEFT, MOVEMENT_ACTION_WALK_NORMAL_RIGHT);
        n = AddLeg(n, &y, ty, MOVEMENT_ACTION_WALK_NORMAL_UP, MOVEMENT_ACTION_WALK_NORMAL_DOWN);
    }
    else
    {
        n = AddLeg(n, &y, ty, MOVEMENT_ACTION_WALK_NORMAL_UP, MOVEMENT_ACTION_WALK_NORMAL_DOWN);
        n = AddLeg(n, &x, tx, MOVEMENT_ACTION_WALK_NORMAL_LEFT, MOVEMENT_ACTION_WALK_NORMAL_RIGHT);
    }
    gJadeGiversWalk[n] = MOVEMENT_ACTION_STEP_END;
}
