#ifndef GUARD_JADE_MIRAGE_H
#define GUARD_JADE_MIRAGE_H

// Project Jade (G13-f): the Mirage spots. 32 places round Hoenn's edge (the ORAS list, jade/tools/soarmap.py MIRAGE), 8 of each
// type; one is out a day, by the game clock, in an order of the save's own. Its island floats on the soaring screen and can be
// landed on: every spot of a type leads to that type's map (MAP_MIRAGE_CAVE, _FOREST, _ISLAND, _MOUNTAIN), each a Nuzlocke area
// of its own. Their wild Pokémon are later generations' (user's pick, 2026-12-29), at the clouds' levels (by the Badges), the
// stage their level has reached; Deerling and Sawsbuck wear the season's coat, Lycanroc the time of day's.

#define JADE_MIRAGE_CAVE      0
#define JADE_MIRAGE_FOREST    1
#define JADE_MIRAGE_ISLAND    2
#define JADE_MIRAGE_MOUNTAIN  3
#define JADE_MIRAGE_TYPES     4
#define JADE_MIRAGE_MEWTWO_SPOT 18  // the island by Route 114: Mewtwo's quiet retreat, 1% in its grass, once (user, 2026-12-30)
#define JADE_MIRAGE_MEWTWO_LEVEL 70
#define JADE_MIRAGE_STARTER_SPOT 19 // the island on Route 124 (sJadeSoarMirages): starters in its grass, by the time of day
#define JADE_MIRAGE_SPOT_STEP 13   // days on, the spot moves this far down the list: 13 and 32 share no factor, so all 32 come round

u32 JadeMirage_GetSpotOnDay(u32 day);                 // the spot out on that day (0-31), for this save
s32 JadeMirage_GetTodaysSpot(void);                   // by the clock (or the --mirage boot's pick)
u32 JadeMirage_GetType(u32 spot);                     // JADE_MIRAGE_*
u16 JadeMirage_GetMap(u32 type);                      // MAP_MIRAGE_*
void JadeMirage_GetLanding(u32 type, s16 *x, s16 *y);
s32 JadeMirage_GetMapType(void);                      // the type of the map the player is on, or -1
bool32 JadeMirage_IsMirageMap(void);
u32 JadeMirage_CountMons(u32 type);
u32 JadeMirage_GetWeight(u32 type, u32 i);            // out of 100
u16 JadeMirage_GetSpecies(u32 type, u32 roll, u32 level); // roll 0-99: the family's stage by level, its base form
u16 JadeMirage_GetForm(u16 species, u32 roll);        // the season's Deerling, the hour's Lycanroc, a Pumpkaboo's size
bool32 JadeMirage_PickWildMon(u16 *species, u8 *level, bool32 onWater); // on a Mirage map: a wild Pokémon from its pool
u16 JadeMirage_GetStarter(u32 timeOfDay, u32 roll, u32 level); // the starter island's grass: TIME_MORNING Kanto, TIME_DAY all, TIME_EVENING Johto, TIME_NIGHT Hoenn
bool32 JadeMirage_IsMewtwoIslandToday(void);           // G13-n: Mewtwo's island, Mewtwo still there
bool32 JadeMirage_EndWildBattle(void);                // G13-n: after a wild battle; TRUE: Mewtwo was beaten and left
bool32 JadeMirage_IsStarterIsland(void);              // on the island map while the starter spot is today's
struct WildPokemonInfo;
const struct WildPokemonInfo *JadeMirage_GetLandInfo(const struct WildPokemonInfo *info); // the DexNav's land table: the starters there
void JadeMirage_DebugSetSpot(s32 spot);               // --mirage and the tests: -1 = by the clock

#endif // GUARD_JADE_MIRAGE_H
