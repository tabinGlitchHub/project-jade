#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "jade_nuzlocke.h"
#include "jade_park.h"
#include "jade_run_settings.h"
#include "pokemon.h"
#include "random.h"
#include "wild_encounter_ow.h"
#include "constants/battle.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "jade_size.h"
#include "script.h"
#include "string_util.h"
#include "constants/map_event_ids.h"
#include "constants/vars.h"

void GetFollowerAction(struct ScriptContext *ctx); // event_object_movement.c, the getfolloweraction command

// Project Jade, goal 5b: the Littleroot park (jade/docs/design/NUZLOCKE.md §5, flows/20-run-lifecycle.md C).
//
// The park list holds the species caught in the last lost run (jade_nuzlocke.c). A Nuzlocke run may take one
// of them. The park map is reached through a gatehouse in Littleroot. While the player is on it, its Pokémon
// keep appearing in its tall grass like the overworld encounters on a route (wild_encounter_ow.c), drawn from
// the whole park list, a few at a time, the oldest replaced by a new one every few seconds. Touching one
// starts a Safari-style battle with none of the player's Pokémon in it (menu Ball / Run) against a fresh Lv5
// of that species, and the Park Ball always catches it. The Lv5 has the nature, IVs and shininess its park
// entry kept from the lost run (N-10). The catch goes to the party or the PC like any
// other, so it gets the Nuzlocke nickname and is logged. Then the species leaves the park list and the park
// stays empty for the rest of the run.


EWRAM_DATA static bool8 sParkBattle = FALSE;
EWRAM_DATA static u8 sParkBattleEntry = 0; // read only while sParkBattle
EWRAM_DATA static u8 sSpawnEntry[OWE_SPAWNS_MAX] = {0}; // the park entry each generated OWE slot shows
EWRAM_DATA static u8 sTalkSlot = 0;     // the party slot of the park Pokémon being talked to + 1, 0 = none
EWRAM_DATA static u8 sTalkObject = 0;   // its object event
EWRAM_DATA static u8 sTalkLocalId = 0;  // its own local id, given back by JadePark_EndTalk

bool32 JadePark_IsOpen(void)
{
    return JadeRun_IsNuzlocke() && JadeNuzlocke_GetParkCount() != 0 && !FlagGet(FLAG_JADE_PARK_PICKED);
}

bool32 JadePark_IsParkMap(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_LITTLEROOT_PARK)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_LITTLEROOT_PARK);
}

static bool32 IsValidParkSpecies(u32 species)
{
    return species != SPECIES_NONE && species < NUM_SPECIES && IsSpeciesEnabled(species);
}

static bool32 IsSpeciesOut(u32 species)
{
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (IsOverworldWildEncounter(&gObjectEvents[i], OWE_GENERATED) && OW_SPECIES(&gObjectEvents[i]) == species)
            return TRUE;
    }
    return FALSE;
}

static u32 GetSpawnSlot(u32 localId)
{
    return IS_LOCALID_GENERATED_OWE(localId) ? LOCALID_OW_ENCOUNTER_END - localId : OWE_SPAWNS_MAX;
}

// A fresh Lv5 of a park entry with its natural Lv5 moveset and the player's OT (it obeys, like a catch of the
// player's own). Nature, IVs and shininess are the entry's, unless it came from an old save that only kept
// the species. gender: MON_MALE, MON_FEMALE or MON_GENDER_RANDOM.
void JadePark_CreateMon(struct Pokemon *mon, const struct JadeParkMon *record, u32 gender)
{
    u32 nature = (record->hasStats && record->nature < NUM_NATURES) ? record->nature : NATURE_RANDOM;
    u32 personality = GetMonPersonality(record->species, gender, nature, RANDOM_UNOWN_LETTER);

    CreateMon(mon, record->species, JADE_PARK_MON_LEVEL, personality, OTID_STRUCT_PLAYER_ID);
    if (record->hasStats)
    {
        bool32 isShiny = record->isShiny;

        for (u32 stat = 0; stat < NUM_STATS; stat++)
        {
            u32 iv = JadeNuzlocke_GetRecordIV(record, stat);

            SetMonData(mon, MON_DATA_HP_IV + stat, &iv);
        }
        SetMonData(mon, MON_DATA_IS_SHINY, &isShiny);
        CalculateMonStats(mon);
    }
    GiveMonInitialMoveset(mon);
}

// wild_encounter_ow.c: CreateEnemyPartyOWE on the park map, for the spawn slot of localId. A random entry of the
// park list, preferring a species that isn't out already. It goes in the enemy party's first slot; the map
// shows its gender and shininess.
bool32 JadePark_CreateSpawnMon(u32 localId)
{
    u32 count = JadeNuzlocke_GetParkCount();
    u32 slot = GetSpawnSlot(localId);
    s32 chosen = -1;

    if (!JadePark_IsOpen())
        return FALSE;
    for (u32 attempt = 0; attempt < JADE_PARK_SPAWN_TRIES; attempt++)
    {
        u32 index = Random() % count;

        if (!IsValidParkSpecies(JadeNuzlocke_GetParkSpecies(index)))
            continue;
        chosen = index;
        if (!IsSpeciesOut(JadeNuzlocke_GetParkSpecies(index)))
            break;
    }
    if (chosen < 0)
        return FALSE;
    if (slot < OWE_SPAWNS_MAX)
        sSpawnEntry[slot] = chosen;
    ZeroEnemyPartyMons();
    JadePark_CreateMon(&gParties[B_TRAINER_OPPONENT_A][0], JadeNuzlocke_GetParkMon(chosen), MON_GENDER_RANDOM);
    return TRUE;
}

// The park entry an OWE shows: the one recorded for its slot, else (after loading a save made in the park) the
// first entry of its species, preferring the same shininess. JADE_PARK_NO_ENTRY if none.
u32 JadePark_GetEntryForOWE(u32 localId, u32 species, bool32 isShiny)
{
    u32 slot = GetSpawnSlot(localId);
    u32 first = JADE_PARK_NO_ENTRY;

    if (slot < OWE_SPAWNS_MAX && JadeNuzlocke_GetParkSpecies(sSpawnEntry[slot]) == species)
        return sSpawnEntry[slot];
    for (u32 i = 0; i < JadeNuzlocke_GetParkCount(); i++)
    {
        const struct JadeParkMon *record = JadeNuzlocke_GetParkMon(i);

        if (record->species != species)
            continue;
        if (first == JADE_PARK_NO_ENTRY)
            first = i;
        if (!record->hasStats || record->isShiny == isShiny)
            return i;
    }
    return first;
}

void JadePark_ClearSpawns(void)
{
    DespawnAllOverworldWildEncounters(OWE_GENERATED, 0);
}

void JadePark_SetBattleEntry(u32 index)
{
    sParkBattleEntry = index;
    sParkBattle = TRUE;
}

// wild_encounter_ow.c: StartWildBattleWithOWE on the park map, from LittlerootPark_EventScript_ParkMon, which
// waits with waitstate and then reads the outcome. The battle's Pokémon is made from the entry the OWE shows,
// with the gender and shininess shown on the map.
void JadePark_StartBattle(u32 localId, u32 species, u32 gender, bool32 isShiny)
{
    u32 index = JadePark_GetEntryForOWE(localId, species, isShiny);
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];

    ZeroEnemyPartyMons();
    if (index != JADE_PARK_NO_ENTRY)
    {
        JadePark_CreateMon(mon, JadeNuzlocke_GetParkMon(index), gender);
        if (!JadeNuzlocke_GetParkMon(index)->hasStats)
            SetMonData(mon, MON_DATA_IS_SHINY, &isShiny);
    }
    else
    {
        CreateRandomMon(mon, species, JADE_PARK_MON_LEVEL);
    }
    JadeSize_ApplyPendingWild(mon); // Project Jade (goal 23): the size seen on the map
    JadePark_SetBattleEntry(index);
    BattleSetup_StartJadeParkBattle();
}

// Read by the Safari battle code (safari_zone.c, battle_safari.c, battle_controller_safari.c,
// battle_interface.c, battle_main.c) and by the Nuzlocke area rule.
bool32 JadePark_IsParkBattle(void)
{
    return sParkBattle && HasAnyBattleFlags(BATTLE_TYPE_SAFARI);
}

// battle_setup.c: CB2_EndJadeParkBattle. A catch uses up the run's pick.
void JadePark_EndBattle(void)
{
    if (sParkBattle && gBattleOutcome == B_OUTCOME_CAUGHT)
    {
        JadeNuzlocke_RemoveParkEntry(sParkBattleEntry);
        FlagSet(FLAG_JADE_PARK_PICKED);
    }
    sParkBattle = FALSE;
    sParkBattleEntry = JADE_PARK_NO_ENTRY;
}

// --- Outside a Nuzlocke run: the party comes out to play (N-12) ---

bool32 JadePark_IsPlayPark(void)
{
    return !JadeRun_IsNuzlocke();
}

u32 JadePark_GetPlaySlot(u32 localId)
{
    if (localId >= LOCALID_LITTLEROOT_PARK_MON_0 && localId < LOCALID_LITTLEROOT_PARK_MON_0 + PARTY_SIZE)
        return localId - LOCALID_LITTLEROOT_PARK_MON_0;
    return PARTY_SIZE;
}

// A Pokémon that would come out of its ball: no egg, not fainted.
static bool32 ComesOut(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG)
        && GetMonData(mon, MON_DATA_HP) != 0;
}

static void AddFriendship(struct Pokemon *mon, u32 amount)
{
    u32 friendship = GetMonData(mon, MON_DATA_FRIENDSHIP) + amount;

    if (friendship > MAX_FRIENDSHIP)
        friendship = MAX_FRIENDSHIP;
    SetMonData(mon, MON_DATA_FRIENDSHIP, &friendship);
}

void JadePark_SetupPlay(void)
{
    bool32 play = JadePark_IsPlayPark();
    u32 shown = 0;

    sTalkSlot = 0;
    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];

        if (play && ComesOut(mon))
        {
            u32 species = GetMonData(mon, MON_DATA_SPECIES);
            VarSet(VAR_OBJ_GFX_ID_0 + slot, GetGraphicsIdForMon(species, IsMonShiny(mon), GetMonGender(mon) == MON_FEMALE));
            FlagClear(FLAG_TEMP_11 + slot);
            shown++;
        }
        else
        {
            FlagSet(FLAG_TEMP_11 + slot);
        }
    }
    gSpecialVar_Result = FALSE;
    if (!play)
        return;
    FlagSet(FLAG_TEMP_HIDE_FOLLOWER); // the lead is out with the others
    if (shown != 0 && !FlagGet(FLAG_DAILY_JADE_PARK_PLAY))
    {
        for (u32 slot = 0; slot < PARTY_SIZE; slot++)
        {
            if (ComesOut(&gParties[B_TRAINER_PLAYER][slot]))
                AddFriendship(&gParties[B_TRAINER_PLAYER][slot], JADE_PARK_PLAY_FRIENDSHIP);
        }
        FlagSet(FLAG_DAILY_JADE_PARK_PLAY);
        gSpecialVar_Result = TRUE;
    }
}

void JadePark_PrepareTalk(struct ScriptContext *ctx)
{
    u32 slot = JadePark_GetPlaySlot(gSpecialVar_LastTalked);
    struct Pokemon *mon;

    sTalkSlot = 0;
    if (slot >= PARTY_SIZE)
        return;
    mon = &gParties[B_TRAINER_PLAYER][slot];
    AddFriendship(mon, JADE_PARK_TALK_FRIENDSHIP);
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    gSpecialVar_0x8005 = GetMonData(mon, MON_DATA_SPECIES);
    sTalkSlot = slot + 1;
}

void JadePark_TalkAction(struct ScriptContext *ctx)
{
    u32 objectId = GetObjectEventIdByLocalIdAndMap(gSpecialVar_LastTalked, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);

    if (sTalkSlot == 0 || objectId >= OBJECT_EVENTS_COUNT || GetFollowerObject() != NULL)
    {
        sTalkSlot = 0;
        return;
    }
    sTalkObject = objectId;
    sTalkLocalId = gObjectEvents[objectId].localId;
    gObjectEvents[objectId].localId = OBJ_EVENT_ID_FOLLOWER;
    GetFollowerAction(ctx);
}

void JadePark_EndTalk(void)
{
    if (sTalkSlot != 0 && gObjectEvents[sTalkObject].localId == OBJ_EVENT_ID_FOLLOWER)
        gObjectEvents[sTalkObject].localId = sTalkLocalId;
    sTalkSlot = 0;
}

struct Pokemon *JadePark_GetTalkMon(void)
{
    return sTalkSlot != 0 ? &gParties[B_TRAINER_PLAYER][sTalkSlot - 1] : NULL;
}

const u8 *JadePark_GetTalkEndScript(void)
{
    return sTalkSlot != 0 ? LittlerootPark_EventScript_PartyMonEnd : NULL;
}

// CB2_GiveStarter, after the starter joined the party. A park Pokémon taken before the starter is in slot 0,
// so the starter moves in front of it: it fights Birch's battle, and the lab offers to nickname slot 0.
void JadePark_PutStarterFirst(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    u32 count = CalculatePlayerPartyCount();
    struct Pokemon starter;

    if (count < 2)
        return;
    starter = party[count - 1];
    for (u32 slot = count - 1; slot > 0; slot--)
        party[slot] = party[slot - 1];
    party[0] = starter;
}
