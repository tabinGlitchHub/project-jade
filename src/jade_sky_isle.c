#include "global.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "jade_sky_isle.h"
#include "constants/map_groups.h"
#include "constants/metatile_behaviors.h"

// Project Jade (G25-k, flow 60): until the shadow is found the island is neither in the sky nor a place to land on ("needs" in
// jade/input/hidden_places.json). Script: data/scripts/jade_sky_isle.inc.

extern const u8 JadeSkyIsle_EventScript_Shadow[];

bool32 JadeSkyIsle_IsShadow(u32 mapId, u32 metatileBehavior)
{
    return mapId == MAP_LITTLEROOT_SLATEPORT_COAST && metatileBehavior == MB_DEEP_WATER;
}

const u8 *JadeSkyIsle_GetStepScript(void)
{
    s16 x, y;

    if (FlagGet(FLAG_JADE_SEEN_SKY_ISLAND_SHADOW) || !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        return NULL;
    PlayerGetDestCoords(&x, &y);
    if (!JadeSkyIsle_IsShadow(gSaveBlock1Ptr->location.mapGroup << 8 | (u8)gSaveBlock1Ptr->location.mapNum, MapGridGetMetatileBehaviorAt(x, y)))
        return NULL;
    return JadeSkyIsle_EventScript_Shadow;
}
