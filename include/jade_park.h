#ifndef GUARD_JADE_PARK_H
#define GUARD_JADE_PARK_H

// Project Jade, goal 5b: the Littleroot park (jade/docs/design/NUZLOCKE.md §5, flows/20-run-lifecycle.md C).

struct ScriptContext;

#define JADE_PARK_MON_LEVEL     5
#define JADE_PARK_SPAWN_TRIES   8 // random picks per spawn while looking for a species that isn't out already
#define JADE_PARK_NO_ENTRY      0xFF

// A Nuzlocke run whose park list isn't empty and that hasn't taken its one park Pokémon yet.
bool32 JadePark_IsOpen(void);
// The player is on the park map (MAP_LITTLEROOT_PARK).
bool32 JadePark_IsParkMap(void);

// The park's Pokémon are the expansion's generated overworld encounters (wild_encounter_ow.c), stocked from the
// park list instead of a wild encounter table. CreateSpawnMon puts a Lv5 from a park entry in the enemy party's
// first slot, as the encounter tables do, and remembers the entry for the spawn slot of localId; FALSE when the
// park is closed.
bool32 JadePark_CreateSpawnMon(u32 localId);
// A fresh Lv5 of a park entry with the entry's nature, IVs and shininess (N-10). gender: MON_MALE, MON_FEMALE
// or MON_GENDER_RANDOM.
void JadePark_CreateMon(struct Pokemon *mon, const struct JadeParkMon *record, u32 gender);
// The park entry an OWE of the park shows: the one CreateSpawnMon used for its slot, else the first entry of its
// species, preferring the same shininess (after loading a save made in the park). JADE_PARK_NO_ENTRY if none.
u32 JadePark_GetEntryForOWE(u32 localId, u32 species, bool32 isShiny);
// Special: removes the park Pokémon that are out (after the run's pick).
void JadePark_ClearSpawns(void);
// The interaction script of the park's Pokémon, instead of InteractWithOverworldWildEncounter.
extern const u8 LittlerootPark_EventScript_ParkMon[];

// The park's Safari-style battle: no player Pokémon, Ball / Run, the Park Ball always catches.
// StartBattle (wild_encounter_ow.c: StartWildBattleWithOWE) makes the Pokémon from the park entry the OWE shows.
// SetBattleEntry marks the battle as the park's, for that park entry, without starting it (StartBattle and the
// tests). A catch removes that entry.
void JadePark_StartBattle(u32 localId, u32 species, u32 gender, bool32 isShiny);
void JadePark_SetBattleEntry(u32 index);
bool32 JadePark_IsParkBattle(void);
void JadePark_EndBattle(void);

// Outside a Nuzlocke run the park is where the party comes out to play (user, 2026-12-30, N-12): the
// Pokémon of the party that can battle walk about the park as objects LOCALID_LITTLEROOT_PARK_MON_0 to _5
// (graphics OBJ_EVENT_GFX_VAR_0 to _5, hidden by FLAG_TEMP_11 to _16), the follower stays in its ball, and
// talking to one plays the follower's lines for it. Each visit's first on a day gives them +10 friendship,
// every talk +2.
#define JADE_PARK_PLAY_FRIENDSHIP   10
#define JADE_PARK_TALK_FRIENDSHIP   2
// Outside a Nuzlocke run (special).
bool32 JadePark_IsPlayPark(void);
// The party slot a park object shows, or PARTY_SIZE.
u32 JadePark_GetPlaySlot(u32 localId);
// Special, the park's ON_TRANSITION: sets the objects' looks and hide flags and FLAG_TEMP_HIDE_FOLLOWER, and
// gives the day's friendship. VAR_RESULT: TRUE if it was given now (the park says so).
void JadePark_SetupPlay(void);
// callnative from LittlerootPark_EventScript_PartyMon: the talked-to object's Pokémon gets +2 friendship, its
// nickname goes to STR_VAR_1 and its species to VAR_0x8005 (for its cry).
void JadePark_PrepareTalk(struct ScriptContext *ctx);
// callnative: the follower's lines (GetFollowerAction) for that Pokémon. While they play the object stands in
// for the follower (OBJ_EVENT_ID_FOLLOWER, as the follower scripts move it), until JadePark_EndTalk.
void JadePark_TalkAction(struct ScriptContext *ctx);
void JadePark_EndTalk(void);
// For GetFollowerAction: the Pokémon being talked to in the park and the script to end with, else NULL.
struct Pokemon *JadePark_GetTalkMon(void);
const u8 *JadePark_GetTalkEndScript(void);
extern const u8 LittlerootPark_EventScript_PartyMonEnd[];

// CB2_GiveStarter (build step 5).
void JadePark_PutStarterFirst(void);

#endif // GUARD_JADE_PARK_H
