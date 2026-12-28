#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "jade_season.h"
#include "jade_weather_tail.h"
#include "overworld.h"
#include "constants/map_groups.h"
#include "constants/weather.h"

// Project Jade (G25-j): The Weather Tail: the lost Castform's weather and the old Treecko's forecasts.

static void ClearForecasts(void)
{
    VarSet(VAR_JADE_FORECAST_DAY, 0);
    VarSet(VAR_JADE_FORECAST_TODAY, 0);
    VarSet(VAR_JADE_FORECAST_TOMORROW, 0);
}

static u32 GetForetoldArea(u16 day, u32 *weather) // the area with a forecast for that day, or the count
{
    u32 i;

    for (i = 0; i < JadeForecast_GetAreaCount(); i++)
    {
        *weather = JadeForecast_GetWeatherOn(JadeForecast_GetAreaMap(i), day);
        if (*weather != WEATHER_NONE)
            break;
    }
    return i;
}

TEST("Weather Tail: every forecast area can have the season's weather, and each is listed once")
{
    for (u32 i = 0; i < JadeForecast_GetAreaCount(); i++)
    {
        u32 map = JadeForecast_GetAreaMap(i);

        EXPECT(JadeSeason_CanMapHaveWeather(Overworld_GetMapHeaderByGroupAndId(map >> 8, map & 0xFF), map));
        for (u32 j = 0; j < i; j++)
            EXPECT_NE(JadeForecast_GetAreaMap(j), map);
    }
}

TEST("Weather Tail: a forecast is for one place, for the whole next day only")
{
    u32 weather, area;

    ClearForecasts();
    JadeForecast_Roll(100, 7, 11);
    EXPECT_EQ(GetForetoldArea(100, &weather), JadeForecast_GetAreaCount());
    area = GetForetoldArea(101, &weather);
    EXPECT_EQ(area, 7);
    EXPECT_NE(weather, WEATHER_SUNNY);
    EXPECT_EQ(GetForetoldArea(102, &weather), JadeForecast_GetAreaCount());
    ClearForecasts();
}

TEST("Weather Tail: asking again the same day keeps the forecast; the next day's leaves today's alone")
{
    u32 weather, other;

    ClearForecasts();
    JadeForecast_Roll(100, 7, 11);
    JadeForecast_Roll(100, 9, 0);
    EXPECT_EQ(GetForetoldArea(101, &weather), 7);
    JadeForecast_Roll(101, 7, 0); // the same place would come up again: the next one is taken
    EXPECT_EQ(GetForetoldArea(101, &other), 7);
    EXPECT_EQ(other, weather);
    EXPECT_EQ(GetForetoldArea(102, &weather), 8);
    EXPECT_EQ(weather, WEATHER_SUNNY); // clear skies hold all day, too
    JadeForecast_Roll(105, 3, 0); // days later nothing old is left
    EXPECT_EQ(GetForetoldArea(105, &weather), JadeForecast_GetAreaCount());
    EXPECT_EQ(GetForetoldArea(106, &weather), 3);
    ClearForecasts();
}

TEST("Weather Tail: the Castform changes a forecast once, and only the weather")
{
    u32 weather;

    ClearForecasts();
    EXPECT(!JadeForecast_ChangeTo(100, JADE_SKY_RAIN)); // nothing foretold yet
    JadeForecast_Roll(100, 7, 0);
    EXPECT(JadeForecast_ChangeTo(100, JADE_SKY_SNOW));
    EXPECT_EQ(GetForetoldArea(101, &weather), 7);
    EXPECT_EQ(weather, WEATHER_SNOW);
    EXPECT(!JadeForecast_ChangeTo(100, JADE_SKY_RAIN));
    EXPECT_EQ(GetForetoldArea(101, &weather), 7);
    EXPECT_EQ(weather, WEATHER_SNOW);
    JadeForecast_Roll(101, 20, 0); // a new forecast can be changed again
    EXPECT(JadeForecast_ChangeTo(101, JADE_SKY_RAIN));
    EXPECT_EQ(GetForetoldArea(101, &weather), 7);
    EXPECT_EQ(weather, WEATHER_SNOW);
    ClearForecasts();
}

TEST("Weather Tail: every weather a season brings has a sign")
{
    for (u32 season = 0; season < JADE_SEASON_COUNT; season++)
    {
        for (u32 roll = 0; roll < 12; roll++)
        {
            u32 weather = JadeSeason_PickRealWeather(season, roll);

            EXPECT_NE(weather, WEATHER_SUNNY);
            EXPECT_EQ(JadeForecast_SkyToWeather(JadeForecast_WeatherToSky(weather)), weather);
        }
    }
    EXPECT_EQ(JadeForecast_WeatherToSky(WEATHER_NONE), JADE_SKY_NONE);
}

TEST("Weather Tail: each clearing has its weather until its scene is done, and the jungle none outside the story")
{
    u32 north = MAP_FORTREE_LILYCOVE_JUNGLE_NORTH, south = MAP_FORTREE_LILYCOVE_JUNGLE;

    EXPECT_EQ(JadeWeatherTail_GetZoneWeather(north, 12, 13, JADE_TAIL_SEARCH, 0), WEATHER_SNOW);
    EXPECT_EQ(JadeWeatherTail_GetZoneWeather(north, 28, 15, JADE_TAIL_SEARCH, 0), WEATHER_DROUGHT);
    EXPECT_EQ(JadeWeatherTail_GetZoneWeather(north, 19, 3, JADE_TAIL_SEARCH, 0), WEATHER_SUNNY);
    EXPECT_EQ(JadeWeatherTail_GetZoneWeather(north, 12, 13, JADE_TAIL_WEST_DONE, 0), WEATHER_SUNNY);
    EXPECT_EQ(JadeWeatherTail_GetZoneWeather(north, 28, 15, JADE_TAIL_POOL_DONE, 0), WEATHER_SUNNY);
    EXPECT_EQ(JadeWeatherTail_GetZoneWeather(north, 22, 41, JADE_TAIL_BOTH_DONE, 0), WEATHER_FOG_HORIZONTAL);
    EXPECT_NE(JadeWeatherTail_GetZoneWeather(south, 30, 10, JADE_TAIL_LAKE, 0), JadeWeatherTail_GetZoneWeather(south, 30, 10, JADE_TAIL_LAKE, 5));
    EXPECT_EQ(JadeWeatherTail_GetZoneWeather(south, 30, 10, JADE_TAIL_CALMED, 0), WEATHER_NONE);
    EXPECT_EQ(JadeWeatherTail_GetZoneWeather(north, 12, 13, JADE_TAIL_NONE, 0), WEATHER_NONE);
    EXPECT_EQ(JadeWeatherTail_GetZoneWeather(MAP_ROUTE101, 12, 13, JADE_TAIL_SEARCH, 0), WEATHER_NONE);
}
