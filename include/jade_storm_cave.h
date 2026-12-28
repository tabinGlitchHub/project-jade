#ifndef GUARD_JADE_STORM_CAVE_H
#define GUARD_JADE_STORM_CAVE_H

#include "jade_season.h"

// Project Jade (G19-k §7b): the Forgotten Regis' cave in a rock on Route 134, open only in a thunderstorm.

#define JADE_STORM_CAVE_MOUTH_X 26
#define JADE_STORM_CAVE_MOUTH_Y 27

bool32 JadeStormCave_IsHuntOn(void); // the small braille was read, and Regieleki and Regidrago aren't both done
u32 JadeStormCave_GetWeather(u32 mapId, u32 weather, enum JadeSeason season); // the season's pick for a map, with Route 134's storms
bool8 JadeStormCave_IsMouthOpen(void);     // special, Route 134's ON_LOAD
bool8 JadeStormCave_IsLightningDue(void);  // special, Route 134's ON_TRANSITION: the scene that shows the cave
u16 JadeStormCave_CameraStep(void);        // special: the camera object's next step towards VAR_0x8004/5 (0xFFFF: the player)

#endif // GUARD_JADE_STORM_CAVE_H
