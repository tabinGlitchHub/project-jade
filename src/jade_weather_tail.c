#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "jade_season.h"
#include "jade_weather_tail.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "region_map.h"
#include "rtc.h"
#include "string_util.h"
#include "strings.h"
#include "constants/map_groups.h"
#include "constants/weather.h"

// Project Jade (G25-j, flow 85): The Weather Tail. Scripts: data/scripts/jade_weather_tail.inc.

extern const u8 JadeTail_EventScript_WestClearing[];
extern const u8 JadeTail_EventScript_Pool[];
extern const u8 JadeTail_EventScript_Fog[];
extern const u8 JadeTail_EventScript_Lake[];

static u32 CurrentMap(void)
{
    return gSaveBlock1Ptr->location.mapGroup << 8 | (u8)gSaveBlock1Ptr->location.mapNum;
}

static bool32 InRect(s32 x, s32 y, s32 left, s32 top, s32 right, s32 bottom)
{
    return x >= left && x <= right && y >= top && y <= bottom;
}

// ---------------------------------------------------------------- the lost Castform's weather, by place

#define LAKE_STEPS 5 // steps per weather at the lake

u32 JadeWeatherTail_GetZoneWeather(u32 mapId, s32 x, s32 y, u32 state, u32 step)
{
    static const u8 sLake[] = {WEATHER_DROUGHT, WEATHER_RAIN, WEATHER_SNOW};

    if (state < JADE_TAIL_SEARCH || state > JADE_TAIL_LAKE)
        return WEATHER_NONE;
    if (mapId == MAP_FORTREE_LILYCOVE_JUNGLE_NORTH)
    {
        if ((state == JADE_TAIL_SEARCH || state == JADE_TAIL_POOL_DONE) && InRect(x, y, 8, 8, 16, 18))
            return WEATHER_SNOW;
        if ((state == JADE_TAIL_SEARCH || state == JADE_TAIL_WEST_DONE) && InRect(x, y, 25, 7, 34, 18))
            return WEATHER_DROUGHT;
        if (state == JADE_TAIL_BOTH_DONE && y >= 28)
            return WEATHER_FOG_HORIZONTAL;
        return WEATHER_SUNNY;
    }
    if (mapId == MAP_FORTREE_LILYCOVE_JUNGLE)
    {
        if (state == JADE_TAIL_LAKE && InRect(x, y, 22, 6, 50, 28))
            return sLake[step / LAKE_STEPS % ARRAY_COUNT(sLake)];
        return WEATHER_SUNNY;
    }
    return WEATHER_NONE;
}

static EWRAM_DATA u8 sSteps = 0;

const u8 *JadeWeatherTail_OnStep(void)
{
    u32 state = VarGet(VAR_JADE_WEATHER_TAIL), map = CurrentMap(), weather;
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;

    weather = JadeWeatherTail_GetZoneWeather(map, x, y, state, ++sSteps);
    if (weather == WEATHER_NONE)
        return NULL;
    if (GetSavedWeather() != weather)
        SetWeather(weather);
    // Where each scene takes the player: a tile straight ahead with nobody on the way.
    if (map == MAP_FORTREE_LILYCOVE_JUNGLE_NORTH)
    {
        if ((state == JADE_TAIL_SEARCH || state == JADE_TAIL_POOL_DONE) && InRect(x, y, 11, 12, 14, 16))
        {
            gSpecialVar_0x8004 = 12;
            gSpecialVar_0x8005 = 13;
            return JadeTail_EventScript_WestClearing;
        }
        if ((state == JADE_TAIL_SEARCH || state == JADE_TAIL_WEST_DONE) && (InRect(x, y, 26, 15, 28, 17) || InRect(x, y, 29, 16, 30, 17)))
        {
            gSpecialVar_0x8004 = 28;
            gSpecialVar_0x8005 = 15;
            return JadeTail_EventScript_Pool;
        }
        if (state == JADE_TAIL_BOTH_DONE && (InRect(x, y, 18, 40, 21, 44) || InRect(x, y, 25, 39, 28, 43)))
        {
            gSpecialVar_0x8004 = x < 23 ? 22 : 24;
            gSpecialVar_0x8005 = 41;
            return JadeTail_EventScript_Fog;
        }
    }
    else if (map == MAP_FORTREE_LILYCOVE_JUNGLE && state == JADE_TAIL_LAKE
          && (InRect(x, y, 29, 9, 33, 11) || InRect(x, y, 39, 9, 44, 11)))
    {
        gSpecialVar_0x8004 = x < 36 ? 33 : 39;
        gSpecialVar_0x8005 = 10;
        return JadeTail_EventScript_Lake;
    }
    return NULL;
}

// special: the object VAR_0x8004 (a Pokemon) takes the sprite of the species VAR_0x8005: the Castform's forms.
void JadeWeatherTail_SetSpecies(void)
{
    u32 objId = GetObjectEventIdByLocalId(gSpecialVar_0x8004);

    if (objId < OBJECT_EVENTS_COUNT)
        ObjectEventSetSpecies(&gObjectEvents[objId], gSpecialVar_0x8005);
}

static bool32 IsTreeckoLine(u32 species)
{
    return species == SPECIES_TREECKO || species == SPECIES_GROVYLE || species == SPECIES_SCEPTILE;
}

// specialvar: TRUE if the first Pokemon that can walk along is a Treecko, Grovyle or Sceptile; its name goes in STR_VAR_1.
bool8 JadeWeatherTail_LeadsTreecko(void)
{
    struct Pokemon *mon = GetFirstLiveMon();

    if (mon == NULL || !IsTreeckoLine(GetMonData(mon, MON_DATA_SPECIES)))
        return FALSE;
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    return TRUE;
}

// ---------------------------------------------------------------- the signs

static const u8 sSign_Clear[] = _("Its tail points straight up.");
static const u8 sSign_Sun[] = _("Its tail points straight up, stiff\nand dry.");
static const u8 sSign_Rain[] = _("Its tail curls around its feet.");
static const u8 sSign_Storm[] = _("Its tail curls around its feet, and\nthe tip twitches.");
static const u8 sSign_Snow[] = _("Its tail is wrapped tight. It's\nshivering.");
static const u8 sSign_Fog[] = _("Its tail hangs down, limp and damp.");
static const u8 sSign_Clouds[] = _("Its tail is only half raised.");

static const u8 sSky_Clear[] = _("clear skies");
static const u8 sSky_Sun[] = _("harsh sunlight");
static const u8 sSky_Rain[] = _("rain");
static const u8 sSky_Storm[] = _("a thunderstorm");
static const u8 sSky_Snow[] = _("snow");
static const u8 sSky_Fog[] = _("fog");
static const u8 sSky_Clouds[] = _("clouds");

static const struct
{
    u8 weather;
    const u8 *sign;
    const u8 *name;
} sSkies[JADE_SKY_COUNT] =
{
    [JADE_SKY_NONE]   = {WEATHER_NONE,              gText_EmptyString2, gText_EmptyString2},
    [JADE_SKY_CLEAR]  = {WEATHER_SUNNY,             sSign_Clear,  sSky_Clear},
    [JADE_SKY_SUN]    = {WEATHER_DROUGHT,           sSign_Sun,    sSky_Sun},
    [JADE_SKY_RAIN]   = {WEATHER_RAIN,              sSign_Rain,   sSky_Rain},
    [JADE_SKY_STORM]  = {WEATHER_RAIN_THUNDERSTORM, sSign_Storm,  sSky_Storm},
    [JADE_SKY_SNOW]   = {WEATHER_SNOW,              sSign_Snow,   sSky_Snow},
    [JADE_SKY_FOG]    = {WEATHER_FOG_HORIZONTAL,    sSign_Fog,    sSky_Fog},
    [JADE_SKY_CLOUDS] = {WEATHER_SHADE,             sSign_Clouds, sSky_Clouds},
};

u32 JadeForecast_SkyToWeather(u32 sky)
{
    return sky < JADE_SKY_COUNT ? sSkies[sky].weather : WEATHER_NONE;
}

u32 JadeForecast_WeatherToSky(u32 weather)
{
    for (u32 sky = JADE_SKY_CLEAR; sky < JADE_SKY_COUNT; sky++)
    {
        if (sSkies[sky].weather == weather)
            return sky;
    }
    return JADE_SKY_NONE;
}

static void BufferSky(u32 sky) // the sign in STR_VAR_2, the weather's name in STR_VAR_3
{
    StringCopy(gStringVar2, sSkies[sky].sign);
    StringCopy(gStringVar3, sSkies[sky].name);
}

// specialvar: the player's own weather tail. After the story, a Treecko, Grovyle or Sceptile that walks along shows the weather
// coming to this place with the next half hour of play. JADE_SKY_NONE: it has nothing to show (indoors, or a place whose
// weather is its own), so it does what any follower does.
u16 JadeWeatherTail_FollowerSign(void)
{
    u32 sky;

    if (VarGet(VAR_JADE_WEATHER_TAIL) < JADE_TAIL_FIRST_DROP || !JadeWeatherTail_LeadsTreecko())
        return JADE_SKY_NONE;
    sky = JadeForecast_WeatherToSky(JadeSeason_PeekWeather());
    BufferSky(sky);
    return sky;
}

// ---------------------------------------------------------------- forecasts
// The old Treecko foretells tomorrow's weather for one town or route, and that place then has it all day. The save keeps the
// day it was told on, and what was foretold for that day (yesterday's forecast) and for the next one:
// area + 1 (6 bits), sky (3 bits), changed by the Castform (1 bit).

#define AREA_OF(forecast)  (((forecast) & 0x3F) - 1)
#define SKY_OF(forecast)   (((forecast) >> 6) & 7)
#define FORECAST_CHANGED   (1 << 9)
#define FORECAST(area, sky) (((area) + 1) | (sky) << 6)

// Towns and routes that can have the season's weather (JadeSeason_CanMapHaveWeather; tested).
static const u16 sAreas[] =
{
    MAP_LITTLEROOT_TOWN, MAP_OLDALE_TOWN, MAP_PETALBURG_CITY, MAP_RUSTBORO_CITY, MAP_DEWFORD_TOWN, MAP_SLATEPORT_CITY,
    MAP_MAUVILLE_CITY, MAP_VERDANTURF_TOWN, MAP_FALLARBOR_TOWN, MAP_LAVARIDGE_TOWN, MAP_FORTREE_CITY, MAP_LILYCOVE_CITY,
    MAP_MOSSDEEP_CITY, MAP_ROUTE101, MAP_ROUTE102, MAP_ROUTE103, MAP_ROUTE104, MAP_ROUTE105, MAP_ROUTE106, MAP_ROUTE107,
    MAP_ROUTE108, MAP_ROUTE109, MAP_ROUTE110, MAP_ROUTE112, MAP_ROUTE114, MAP_ROUTE115, MAP_ROUTE116, MAP_ROUTE117,
    MAP_ROUTE118, MAP_ROUTE121, MAP_ROUTE122, MAP_ROUTE124,
};

STATIC_ASSERT(ARRAY_COUNT(sAreas) <= JADE_FORECAST_AREAS_MAX, JadeForecastAreasFitSixBits);

u32 JadeForecast_GetAreaCount(void)
{
    return ARRAY_COUNT(sAreas);
}

u32 JadeForecast_GetAreaMap(u32 area)
{
    return sAreas[area];
}

static u16 GetForecastFor(u16 day)
{
    u16 told = VarGet(VAR_JADE_FORECAST_DAY);

    if (day == told)
        return VarGet(VAR_JADE_FORECAST_TODAY);
    if (day == (u16)(told + 1))
        return VarGet(VAR_JADE_FORECAST_TOMORROW);
    return 0;
}

u32 JadeForecast_GetWeatherOn(u32 mapId, u16 day)
{
    u16 forecast = GetForecastFor(day);

    if (forecast == 0 || AREA_OF(forecast) >= ARRAY_COUNT(sAreas) || sAreas[AREA_OF(forecast)] != mapId)
        return WEATHER_NONE;
    return JadeForecast_SkyToWeather(SKY_OF(forecast));
}

void JadeForecast_Roll(u16 day, u32 areaRoll, u32 skyRoll)
{
    u16 today = GetForecastFor(day), tomorrow = GetForecastFor(day + 1);

    if (tomorrow == 0)
    {
        u32 area = areaRoll % ARRAY_COUNT(sAreas), weather = WEATHER_SUNNY;

        if (today != 0 && area == AREA_OF(today)) // somewhere else than today's
            area = (area + 1) % ARRAY_COUNT(sAreas);
        if (skyRoll % 5 != 0) // one in five is a clear day
            weather = JadeSeason_PickRealWeather(JadeSeason_GetCurrent(), skyRoll / 5);
        tomorrow = FORECAST(area, JadeForecast_WeatherToSky(weather));
    }
    VarSet(VAR_JADE_FORECAST_DAY, day);
    VarSet(VAR_JADE_FORECAST_TODAY, today);
    VarSet(VAR_JADE_FORECAST_TOMORROW, tomorrow);
}

bool32 JadeForecast_ChangeTo(u16 day, u32 sky)
{
    u16 forecast = GetForecastFor(day + 1);

    if (forecast == 0 || (forecast & FORECAST_CHANGED) || sky == JADE_SKY_NONE || sky >= JADE_SKY_COUNT)
        return FALSE;
    VarSet(day == VarGet(VAR_JADE_FORECAST_DAY) ? VAR_JADE_FORECAST_TOMORROW : VAR_JADE_FORECAST_TODAY,
           FORECAST(AREA_OF(forecast), sky) | FORECAST_CHANGED);
    return TRUE;
}

static u16 GetToday(void)
{
    RtcCalcLocalTime();
    return gLocalTime.days;
}

static void BufferForecast(u16 forecast)
{
    u32 map = sAreas[AREA_OF(forecast)];

    GetMapName(gStringVar1, Overworld_GetMapHeaderByGroupAndId(map >> 8, map & 0xFF)->regionMapSectionId, 0);
    BufferSky(SKY_OF(forecast));
}

// specialvar: the old Treecko's forecast for tomorrow, made on the first talk of a day: the place in STR_VAR_1, the sign in
// STR_VAR_2, the weather in STR_VAR_3. TRUE if the Castform can still change it.
bool8 JadeForecast_Tell(void)
{
    u16 day = GetToday();

    JadeForecast_Roll(day, Random32(), Random32());
    BufferForecast(GetForecastFor(day + 1));
    return !(GetForecastFor(day + 1) & FORECAST_CHANGED);
}

// specialvar: for the Castform. 0 nothing foretold for tomorrow yet, 1 it can change it, 2 it has already.
u16 JadeForecast_GetState(void)
{
    u16 forecast = GetForecastFor(GetToday() + 1);

    if (forecast == 0)
        return 0;
    BufferForecast(forecast);
    return (forecast & FORECAST_CHANGED) ? 2 : 1;
}

// specialvar: tomorrow's weather becomes the sky VAR_0x8004. FALSE if the day turned over meanwhile.
bool8 JadeForecast_Change(void)
{
    u16 day = GetToday();

    if (!JadeForecast_ChangeTo(day, gSpecialVar_0x8004))
        return FALSE;
    BufferForecast(GetForecastFor(day + 1));
    return TRUE;
}
