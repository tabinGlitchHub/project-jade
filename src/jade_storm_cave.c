#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "jade_dev.h"
#include "jade_storm_cave.h"
#include "jade_theta.h"
#include "constants/event_objects.h"
#include "constants/maps.h"
#include "constants/species.h"
#include "constants/weather.h"

// Project Jade (G19-k §7b, flow 60): the Forgotten Regis. The small braille in Atlas' Lair tells of them; then, in autumn, Route
// 134's season weather is always a thunderstorm (the one time in three it has any), until Regieleki and Regidrago are both done.
// The first storm there shows the cave (Route134_EventScript_LightningShowsTheWay); after that every storm opens it.
// Scripts: data/maps/Route134/scripts.inc, data/maps/SlateportPacifidlogCave/scripts.inc.

bool32 JadeStormCave_IsHuntOn(void)
{
    return FlagGet(FLAG_JADE_HEARD_FORGOTTEN_REGIS)
        && !(JadeTheta_IsLegendDone(SPECIES_REGIELEKI) && JadeTheta_IsLegendDone(SPECIES_REGIDRAGO));
}

u32 JadeStormCave_GetWeather(u32 mapId, u32 weather, enum JadeSeason season)
{
    if (mapId != MAP_ROUTE134 || !JadeStormCave_IsHuntOn())
        return weather;
    if (JadeDev_IsBootRom() && gJadeDevBootMode == JADE_DEV_BOOT_STORM)
        return WEATHER_RAIN_THUNDERSTORM;
    if (season == JADE_AUTUMN && weather != WEATHER_SUNNY)
        return WEATHER_RAIN_THUNDERSTORM;
    return weather;
}

static bool32 IsStorm(void)
{
    return GetSavedWeather() == WEATHER_RAIN_THUNDERSTORM;
}

// Open in a storm once found, and always under the player who just came out of the cave.
bool8 JadeStormCave_IsMouthOpen(void)
{
    if (gSaveBlock1Ptr->pos.x == JADE_STORM_CAVE_MOUTH_X && gSaveBlock1Ptr->pos.y == JADE_STORM_CAVE_MOUTH_Y)
        return TRUE;
    return FlagGet(FLAG_JADE_STORM_CAVE_FOUND) && IsStorm();
}

bool8 JadeStormCave_IsLightningDue(void)
{
    return FlagGet(FLAG_JADE_HEARD_FORGOTTEN_REGIS) && !FlagGet(FLAG_JADE_STORM_CAVE_FOUND) && IsStorm();
}

u16 JadeStormCave_CameraStep(void)
{
    u32 id = GetObjectEventIdByLocalId(LOCALID_CAMERA);
    s32 x, y, toX, toY;

    if (id >= OBJECT_EVENTS_COUNT)
        return DIR_NONE;
    x = gObjectEvents[id].currentCoords.x;
    y = gObjectEvents[id].currentCoords.y;
    if (gSpecialVar_0x8004 == 0xFFFF)
    {
        toX = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.x;
        toY = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.y;
    }
    else
    {
        toX = gSpecialVar_0x8004 + MAP_OFFSET;
        toY = gSpecialVar_0x8005 + MAP_OFFSET;
    }
    if (x != toX)
        return x < toX ? DIR_EAST : DIR_WEST;
    if (y != toY)
        return y < toY ? DIR_SOUTH : DIR_NORTH;
    return DIR_NONE;
}
