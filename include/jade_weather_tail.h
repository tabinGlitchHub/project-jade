#ifndef GUARD_JADE_WEATHER_TAIL_H
#define GUARD_JADE_WEATHER_TAIL_H

#include "constants/jade_weather_tail.h"

// Project Jade (G25-j): The Weather Tail. The story's weather by place, and the old Treecko's forecasts.

u32 JadeWeatherTail_GetZoneWeather(u32 mapId, s32 x, s32 y, u32 state, u32 step); // WEATHER_NONE: not the story's
const u8 *JadeWeatherTail_OnStep(void); // sets the story's weather; the scene that starts here, or NULL

// Forecasts: tomorrow's weather for one town or route, kept for that whole day.
#define JADE_FORECAST_AREAS_MAX 63
u32 JadeForecast_GetAreaCount(void);
u32 JadeForecast_GetAreaMap(u32 area); // group << 8 | num
u32 JadeForecast_GetWeatherOn(u32 mapId, u16 day); // WEATHER_NONE: nothing was foretold for it
void JadeForecast_Roll(u16 day, u32 areaRoll, u32 skyRoll); // for the day after; keeps one that is there already
bool32 JadeForecast_ChangeTo(u16 day, u32 sky); // the Castform's, once a forecast
u32 JadeForecast_SkyToWeather(u32 sky);
u32 JadeForecast_WeatherToSky(u32 weather);

#endif // GUARD_JADE_WEATHER_TAIL_H
