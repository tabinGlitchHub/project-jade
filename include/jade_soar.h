#ifndef GUARD_JADE_SOAR_H
#define GUARD_JADE_SOAR_H

#include "jade_season.h"

// Project Jade goal 13: soaring over Hoenn on Latios/Latias (ORAS style). The Eon Flute plays the first half
// of the Fly animation, then opens the soaring screen (a shrunk Hoenn built by jade/tools/soarmap.py). Over a
// marked place the player has visited, "A Land" fades to black and lands them with Fly's landing animation.

// Field: the Eon Flute may be used here (outdoors, like Fly).
bool32 JadeSoar_CanUseHere(void);
// The player is on Southern Island and hasn't chosen a Lati yet: no Fly, Teleport or soaring out (user,
// 2026-12-22: the player can't leave without one; walking out, Steven stops them).
bool32 JadeSoar_LatiChoicePending(void);
// Field: take off (Fly's take-off animation, then the soaring screen). Called with field controls free.
void JadeSoar_StartFromField(void);
// Every map load: the first visit to a route sets its FLAG_JADE_VISITED_* flag.
void JadeSoar_OnMapLoaded(void);

// For tests and the soaring screen.
bool32 JadeSoar_IsPictureComplete(enum JadeSeason season); // every cell's tile and palette exist
bool32 JadeSoar_IsInsideBounds(s32 px, s32 py);       // soaring-map pixel inside the flight bounds
s32 JadeSoar_SpotAt(s32 px, s32 py);                  // the marked place under a pixel, or -1
bool32 JadeSoar_IsSpotLandable(s32 spot);             // visited, or a hidden place
bool32 JadeSoar_IsSpotSecret(s32 spot);               // a hidden place the player hasn't been to: "???", no marker (G25-g)
s32 JadeSoar_GetSkyIsleSpot(void);                   // the floating island's landing; -1 until its shadow was found (G25-k)
u32 JadeSoar_NumSpots(void);
void JadeSoar_GetDrawnPos(u16 map, s32 *x, s32 *y);  // map coordinates -> the tile the soaring map draws (added rows and columns left out)
void JadeSoar_GetStartPos(s32 *px, s32 *py);          // above the player's current place
void JadeSoar_GetSpotPos(s32 spot, s32 *px, s32 *py);
void JadeSoar_GetSpotLand(s32 spot, u16 *map, s32 *x, s32 *y);
void JadeSoar_DebugPartnerInParty(void);
void JadeSoar_StartRoamer(void);
u16 JadeSoar_GetPartnerSpecies(void);

#endif // GUARD_JADE_SOAR_H
