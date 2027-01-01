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

// G19-r (B1, QUEST_DRAFTS 7c): Articuno (winter, over Shoal Cave), Zapdos (autumn, New Mauville) and Moltres (summer,
// the crater above Lavaridge) fly a loop on the soaring map, after the first Hall of Fame, with their shadow below.
// Flying into one starts its battle (Lv60); after it the rider is back in the air where they were. Caught, it is gone;
// defeated, it is back JADE_SOAR_BIRD_RETURN_STEPS later (never in a Nuzlocke run, where the sky over each landmark
// is its own area, MAPSEC_*_SKY). The first flight in its season: its cry and "A cry rang out across the sky...".
// G13-m: Ho-Oh is the fourth (JADE_SOAR_BIRD_HO_OH): it circles Mt. Pyre under a rainbow, in any season, on the first flight
// after the player walked in rain (FLAG_JADE_SOAR_AFTER_RAIN, used up at take-off) while holding the Rainbow Wing (G19-t);
// its cry and "After the rain, a rainbow arcs over MT. PYRE..." on that take-off. Lv70; caught, defeated and run from as
// the birds; the sky over Mt. Pyre is its Nuzlocke area (MAPSEC_MT_PYRE_SKY). On its flight the season's bird stays away.
#define JADE_SOAR_BIRD_COUNT 4
#define JADE_SOAR_BIRD_HO_OH 3
#define JADE_SOAR_BIRD_LEVEL 60
#define JADE_SOAR_HO_OH_LEVEL 70
#define JADE_SOAR_BIRD_RETURN_STEPS 500
s32 JadeSoar_GetBirdOut(void);                        // the bird flying this season, or -1
u16 JadeSoar_GetBirdSpecies(u32 bird);
u32 JadeSoar_GetBirdMapsec(u32 bird);
void JadeSoar_GetBirdPos(u32 bird, u16 timer, s32 *x, s32 *y); // in the air, soaring-map pixels, at that frame count
bool32 JadeSoar_IsBirdBattle(void);                   // in one of their battles, or a cloud's (G13-j)
bool32 JadeSoar_HasSkyMount(u16 species);              // G13-o: a Sky Trainer's ace has its ride sprite (jade/tools/sky_mounts.py)
bool32 JadeSoar_IsSkyBattle(void);                    // G13-o: any battle started while soaring (a bird's, a cloud's or a Sky Trainer's)
u32 JadeSoar_GetBattleBirdMapsec(void);               // that battle's Nuzlocke area (a cloud's: the place under it)
void JadeSoar_SetBirdBattle(s32 bird);                // for tests: -1 = none
void JadeSoar_OnBirdBattleEnd(u32 bird, u32 outcome); // B_OUTCOME_*
void JadeSoar_StepBirdReturns(void);                  // every step (also JadeSoar_StepRain)
void JadeSoar_StepRain(void);                         // rain on the player readies Ho-Oh's rainbow (G13-m)
bool32 JadeSoar_IsBirdDone(u16 species);              // caught, or defeated in a Nuzlocke run (the quest log)
void JadeSoar_OnSeasonChange(void);                   // the cries can be heard again

// G13-j: rustling clouds. About once a minute of flight a cloud shakes near the rider; flying into it starts a wild
// battle with one of the sky's eight families (Starly, Pidove, Fletchling, Drifloon, Noibat, Rufflet, Vullaby, Hawlucha:
// found nowhere else), at levels set by the Badges, the stage its level has reached. In a Nuzlocke run it counts as the
// place under the cloud. JadeSoar_IsBirdBattle() is TRUE in these battles too (the sky background).
u32 JadeSoar_CountCloudMons(void);
u32 JadeSoar_GetCloudWeight(u32 i);                   // out of 100
void JadeSoar_GetCloudLevels(u32 *min, u32 *max);
// G25-m: the hidden places (and their caves) have the clouds' levels, by the Badges; their tables' species stay as they
// are (no stage by level). Called with the table's level; gives it back anywhere else.
bool32 JadeSoar_IsHiddenPlaceMap(u32 mapGroup, u32 mapNum);
u32 JadeSoar_GetHiddenPlaceLevel(u32 tableLevel);
u16 JadeSoar_GetCloudSpecies(u32 roll, u32 level);    // roll 0-99
struct Pokemon;
void JadeSoar_CreateCloudMon(struct Pokemon *mon, u32 species, u32 level);
u32 JadeSoar_MapsecAt(s32 px, s32 py);                // the region map section under a soaring-map pixel
bool32 JadeSoar_IsCloudBattle(void);
void JadeSoar_SetCloudBattle(u32 mapsec);             // for tests: MAPSEC_NONE = none
void JadeSoar_DebugCloudSoon(void);                   // play --clouds: the first cloud at once, just ahead
void JadeSoar_DebugSkySoon(void);                     // play --sky (G13-o): today's two Sky Trainers just ahead

// G13-f: the Mirage spots' places on the soaring map (src/data/jade_soar_spots.h); include/jade_mirage.h has the rest.
u32 JadeSoar_CountMirages(void);
void JadeSoar_GetMiragePos(u32 i, s32 *px, s32 *py);  // the island's middle, soaring-map pixels
u32 JadeSoar_GetMirageType(u32 i);                    // JADE_MIRAGE_*
s32 JadeSoar_GetMirageSpot(void);                     // the spot number today's island has for JadeSoar_SpotAt and the rest

#endif // GUARD_JADE_SOAR_H
