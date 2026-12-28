#ifndef GUARD_JADE_SKY_ISLE_H
#define GUARD_JADE_SKY_ISLE_H

// Project Jade (G25-k): the floating island off the hidden coast west of Slateport, found by its shadow on the sea.

bool32 JadeSkyIsle_IsShadow(u32 mapId, u32 metatileBehavior); // the dark water below the island
const u8 *JadeSkyIsle_GetStepScript(void); // the first time the player surfs into it; NULL otherwise

#endif // GUARD_JADE_SKY_ISLE_H
