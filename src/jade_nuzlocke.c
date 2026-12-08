#include "global.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "difficulty.h"
#include "event_data.h"
#include "item.h"
#include "jade_nuzlocke.h"
#include "jade_run_settings.h"
#include "load_save.h"
#include "mail.h"
#include "main.h"
#include "new_game.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "save.h"
#include "script.h"
#include "trainer_hill.h"
#include "constants/battle.h"
#include "constants/map_groups.h"

// Project Jade, goal 5b: the Nuzlocke rules (jade/docs/design/NUZLOCKE.md §2, flows/21-nuzlocke-battle.md).
//
// Death: the personalities of the player's Pokémon alive at the start of a battle are kept. At its end any of
// them at 0 HP died in it and is released (held item to the bag, or lost on Radical, N-3). One that was
// already fainted when the battle began (from a battle where faints don't count) is left alone. The dead
// are released again after LoadPlayerParty, because a partner battle restores the saved party afterwards.
//
// First encounter: decided when a wild battle starts. A catchable encounter uses up its area right away;
// that is the same as "when the battle ends", since nothing in between depends on it.

#define MAX_EVOLUTION_DEPTH 4

EWRAM_DATA static u32 sAliveAtStart[PARTY_SIZE] = {0};
EWRAM_DATA static u8 sAliveAtStartCount = 0;
EWRAM_DATA static u32 sDead[PARTY_SIZE] = {0};
EWRAM_DATA static u8 sDeadCount = 0;
EWRAM_DATA static u8 sDeadItemHandled = 0; // bit per sDead entry: its held item was already returned or dropped
EWRAM_DATA static u8 sCatchRule = JADE_CATCH_ALLOWED;

// A recorded battle being played back never kills. Test battles always run as recorded playbacks
// (SetVariablesForRecordedBattle adds the flag), so tests ignore it; a real playback is also FRONTIER or
// RECORDED_LINK, which still count there.
#define RECORDED_PLAYBACK_FLAG (TESTING ? 0 : BATTLE_TYPE_RECORDED)

static bool32 IsBattleWithoutWhiteout(void)
{
    if (HasAnyBattleFlags(BATTLE_TYPE_LINK | RECORDED_PLAYBACK_FLAG | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER
                        | BATTLE_TYPE_TRAINER_HILL | BATTLE_TYPE_SECRET_BASE | BATTLE_TYPE_EREADER_TRAINER
                        | BATTLE_TYPE_FIRST_BATTLE | BATTLE_TYPE_CATCH_TUTORIAL))
        return TRUE;
    if (CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE || InBattlePike() || InTrainerHillChallenge())
        return TRUE;
    if (B_FLAG_NO_WHITEOUT != 0 && FlagGet(B_FLAG_NO_WHITEOUT))
        return TRUE;
    return FALSE;
}

bool32 JadeNuzlocke_BattleCanKill(void)
{
    return JadeRun_IsNuzlocke() && !IsBattleWithoutWhiteout();
}

static bool32 WasAliveAtStart(u32 personality)
{
    for (u32 i = 0; i < sAliveAtStartCount; i++)
    {
        if (sAliveAtStart[i] == personality)
            return TRUE;
    }
    return FALSE;
}

static bool32 IsLivingMon(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE
        && !GetMonData(mon, MON_DATA_IS_EGG)
        && GetMonData(mon, MON_DATA_HP) != 0;
}

bool32 JadeNuzlocke_LosesHeldItems(void)
{
    return GetCurrentDifficultyLevel() == DIFFICULTY_RADICAL;
}

// The battler's faint kills it: one of the player's own Pokémon (not a partner's) in a battle that can kill.
bool32 JadeNuzlocke_IsDeathFaint(u32 battler)
{
    return JadeNuzlocke_BattleCanKill() && GetBattlerTrainer(battler) == B_TRAINER_PLAYER;
}

// A party Pokémon that died earlier in the current battle. Revives can't bring it back.
bool32 JadeNuzlocke_IsDeadInBattle(struct Pokemon *mon)
{
    if (!gMain.inBattle || !JadeNuzlocke_BattleCanKill())
        return FALSE;
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_HP) != 0)
        return FALSE;
    return WasAliveAtStart(GetMonData(mon, MON_DATA_PERSONALITY));
}

static void ReleaseMon(struct Pokemon *mon, bool32 handleItem)
{
    enum Item item = GetMonData(mon, MON_DATA_HELD_ITEM);

    if (handleItem && item != ITEM_NONE)
    {
        if (ItemIsMail(item))
            TakeMailFromMon(mon); // frees the mail slot
        if (!JadeNuzlocke_LosesHeldItems())
            AddBagItem(item, 1);
    }
    ZeroMonData(mon);
}

void JadeNuzlocke_ReleaseDeadMons(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    bool32 released = FALSE;

    for (u32 dead = 0; dead < sDeadCount; dead++)
    {
        for (u32 i = 0; i < PARTY_SIZE; i++)
        {
            if (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_NONE
             || GetMonData(&party[i], MON_DATA_PERSONALITY) != sDead[dead])
                continue;
            ReleaseMon(&party[i], !(sDeadItemHandled & (1u << dead)));
            sDeadItemHandled |= 1u << dead;
            released = TRUE;
        }
    }
    if (released)
    {
        CompactPartySlots();
        CalculatePlayerPartyCount();
    }
}

bool32 JadeNuzlocke_IsAreaUsed(u32 mapsec)
{
    if (mapsec >= JADE_AREA_BYTES * 8)
        return FALSE;
    return (gSaveBlock3Ptr->jadeAreaUsed[mapsec / 8] >> (mapsec % 8)) & 1;
}

void JadeNuzlocke_UseArea(u32 mapsec)
{
    if (mapsec < JADE_AREA_BYTES * 8)
        gSaveBlock3Ptr->jadeAreaUsed[mapsec / 8] |= 1 << (mapsec % 8);
}

static bool32 IsSpeciesOrEvolutionCaught(u32 species, u32 depth)
{
    const struct Evolution *evolutions;

    if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT))
        return TRUE;
    if (depth >= MAX_EVOLUTION_DEPTH)
        return FALSE;
    evolutions = GetSpeciesEvolutions(species);
    for (u32 i = 0; evolutions != NULL && evolutions[i].method != EVOLUTIONS_END; i++)
    {
        if (evolutions[i].targetSpecies != SPECIES_NONE
         && IsSpeciesOrEvolutionCaught(evolutions[i].targetSpecies, depth + 1))
            return TRUE;
    }
    return FALSE;
}

// Dupes clause: any member of the species' evolution family (from its first stage, babies included) is
// marked caught in this run's Pokédex. The starter and gifts count too.
bool32 JadeNuzlocke_IsFamilyCaught(u32 species)
{
    u32 base = species;

    for (u32 depth = 0; depth < MAX_EVOLUTION_DEPTH; depth++)
    {
        u32 preEvolution = GetSpeciesPreEvolution(base);
        if (preEvolution == SPECIES_NONE)
            break;
        base = preEvolution;
    }
    return IsSpeciesOrEvolutionCaught(base, 0);
}

// The first-encounter rule applies: a wild battle the player can catch in, from the Pokédex on (N-2).
static bool32 IsAreaRuleBattle(void)
{
    if (!JadeRun_IsNuzlocke() || !FlagGet(FLAG_SYS_POKEDEX_GET))
        return FALSE;
    if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | RECORDED_PLAYBACK_FLAG | BATTLE_TYPE_RECORDED_LINK
                        | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_FIRST_BATTLE | BATTLE_TYPE_CATCH_TUTORIAL))
        return FALSE;
    return CurrentBattlePyramidLocation() == PYRAMID_LOCATION_NONE && !InBattlePike();
}

static enum JadeCatchRule DecideCatchRule(void)
{
    struct Pokemon *wildMon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 mapsec = gMapHeader.regionMapSectionId;

    if (IsMonShiny(wildMon))
        return JADE_CATCH_ALLOWED; // shiny exception: catchable, and the area stays as it is
    if (JadeNuzlocke_IsAreaUsed(mapsec))
        return JADE_CATCH_BLOCKED_AREA;
    if (JadeNuzlocke_IsFamilyCaught(GetMonData(wildMon, MON_DATA_SPECIES)))
        return JADE_CATCH_BLOCKED_DUPE;
    JadeNuzlocke_UseArea(mapsec);
    return JADE_CATCH_ALLOWED;
}

void JadeNuzlocke_OnBattleStart(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    sAliveAtStartCount = 0;
    sDeadCount = 0;
    sDeadItemHandled = 0;
    sCatchRule = JADE_CATCH_ALLOWED;
    if (!JadeRun_IsNuzlocke())
        return;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (IsLivingMon(&party[i]))
            sAliveAtStart[sAliveAtStartCount++] = GetMonData(&party[i], MON_DATA_PERSONALITY);
    }
    if (IsAreaRuleBattle())
        sCatchRule = DecideCatchRule();
}

enum JadeCatchRule JadeNuzlocke_GetCatchRule(void)
{
    return JadeRun_IsNuzlocke() ? sCatchRule : JADE_CATCH_ALLOWED;
}

bool32 JadeNuzlocke_ForcesNickname(void)
{
    return JadeRun_IsNuzlocke();
}

static void LogCatch(u32 species)
{
    if (species != SPECIES_NONE && gSaveBlock3Ptr->jadeCatchLogCount < JADE_CATCH_LOG_SIZE)
        gSaveBlock3Ptr->jadeCatchLog[gSaveBlock3Ptr->jadeCatchLogCount++] = species;
}

// After the evolutions, before the end-of-battle callbacks decide on a whiteout.
void JadeNuzlocke_OnBattleEnd(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    if (!JadeRun_IsNuzlocke())
        return;
    if (gBattleOutcome == B_OUTCOME_CAUGHT)
        LogCatch(gBattleResults.caughtMonSpecies);
    if (!JadeNuzlocke_BattleCanKill())
        return;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        u32 personality = GetMonData(&party[i], MON_DATA_PERSONALITY);

        if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(&party[i], MON_DATA_IS_EGG)
         && GetMonData(&party[i], MON_DATA_HP) == 0 && WasAliveAtStart(personality) && sDeadCount < PARTY_SIZE)
            sDead[sDeadCount++] = personality;
    }

    if (gBattleOutcome == B_OUTCOME_LOST || gBattleOutcome == B_OUTCOME_DREW)
        return; // a whiteout: the run is lost anyway

    JadeNuzlocke_ReleaseDeadMons();

    // A win can still leave no one alive (a last attacker fainting from recoil). Treat it as a loss.
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (IsLivingMon(&party[i]))
            return;
    }
    gBattleOutcome = B_OUTCOME_LOST;
}

void JadeNuzlocke_OnGiftMon(void)
{
    if (JadeRun_IsNuzlocke())
        JadeNuzlocke_UseArea(gMapHeader.regionMapSectionId);
}

u32 JadeNuzlocke_GetCatchLogCount(void)
{
    return gSaveBlock3Ptr->jadeCatchLogCount;
}

u32 JadeNuzlocke_GetCatchLogSpecies(u32 index)
{
    return index < gSaveBlock3Ptr->jadeCatchLogCount ? gSaveBlock3Ptr->jadeCatchLog[index] : SPECIES_NONE;
}

// ---------------------------------------------------------------------------------------------------------
// Losing a run (build step 4, NUZLOCKE.md §4, flows/20-run-lifecycle.md B).
//
// A whiteout with Nuzlocke on ends the run: the catch log becomes the park list, the loss is saved at once
// (so a reset can't undo it) and the next run's settings screen opens. Starting the next run is a new game
// that keeps the trainer ID and the park list. It skips the intro and starts in the middle of Littleroot
// Town, with the rival met and Birch to rescue (N-6), and it is saved there at once (N-4).

#define NEXT_RUN_START_X 10 // the middle of Littleroot Town
#define NEXT_RUN_START_Y 10

extern const u8 EventScript_JadeSkipIntro[];

EWRAM_DATA static bool8 sKeepAcrossReset = FALSE;
EWRAM_DATA static bool8 sNextRunStarting = FALSE; // from the run reset until the next run is saved
EWRAM_DATA static u8 sKeptTrainerId[TRAINER_ID_LENGTH] = {0};
EWRAM_DATA static u8 sKeptParkCount = 0;
EWRAM_DATA static u16 sKeptParkSpecies[JADE_CATCH_LOG_SIZE] = {0};

// The run's bookkeeping when it is lost: the park holds only the run just lost (Q-d).
void JadeNuzlocke_EndRun(void)
{
    u32 count = gSaveBlock3Ptr->jadeCatchLogCount;

    if (count > JADE_CATCH_LOG_SIZE)
        count = JADE_CATCH_LOG_SIZE;
    memset(gSaveBlock3Ptr->jadeParkSpecies, 0, sizeof(gSaveBlock3Ptr->jadeParkSpecies));
    memcpy(gSaveBlock3Ptr->jadeParkSpecies, gSaveBlock3Ptr->jadeCatchLog, count * sizeof(u16));
    gSaveBlock3Ptr->jadeParkCount = count;
    memset(gSaveBlock3Ptr->jadeCatchLog, 0, sizeof(gSaveBlock3Ptr->jadeCatchLog));
    gSaveBlock3Ptr->jadeCatchLogCount = 0;
    gSaveBlock3Ptr->jadeRunLost = TRUE;
}

bool32 JadeNuzlocke_IsRunLost(void)
{
    return gSaveBlock3Ptr->jadeRunLost;
}

static u8 SaveGameNow(void)
{
    if (gDifferentSaveFile == TRUE)
    {
        gDifferentSaveFile = FALSE;
        return TrySavingData(SAVE_OVERWRITE_DIFFERENT_FILE);
    }
    return TrySavingData(SAVE_NORMAL);
}

// CB2_WhiteOut, after its black screen. With Nuzlocke on the normal whiteout is replaced.
bool32 JadeNuzlocke_TryLoseRun(void)
{
    if (!JadeRun_IsNuzlocke())
        return FALSE;

    JadeNuzlocke_EndRun();
    gGameContinueCallback = CB2_JadeRunLost; // where the save-failed screen goes on, if it is shown
    if (SaveGameNow() == SAVE_STATUS_ERROR && gDamagedSaveSectors != 0)
        return TRUE; // the save-failed screen took over (same check as the Hall of Fame)
    gGameContinueCallback = NULL;
    SetMainCallback2(CB2_JadeRunLost);
    return TRUE;
}

// NewGameInitData, before its wipe: a run started from the lost-run screen keeps the trainer ID (park
// Pokémon carry the player's OT and obey) and the park list.
void JadeNuzlocke_KeepAcrossReset(void)
{
    sKeepAcrossReset = JadeRunSettings_IsNextRun();
    sNextRunStarting = sKeepAcrossReset;
    if (!sKeepAcrossReset)
        return;
    memcpy(sKeptTrainerId, gSaveBlock2Ptr->playerTrainerId, TRAINER_ID_LENGTH);
    sKeptParkCount = gSaveBlock3Ptr->jadeParkCount;
    memcpy(sKeptParkSpecies, gSaveBlock3Ptr->jadeParkSpecies, sizeof(sKeptParkSpecies));
}

// NewGameInitData, right after ClearSav3 and InitPlayerTrainerId, so everything after sees the kept ID.
void JadeNuzlocke_RestoreAcrossReset(void)
{
    if (!sKeepAcrossReset)
        return;
    sKeepAcrossReset = FALSE;
    memcpy(gSaveBlock2Ptr->playerTrainerId, sKeptTrainerId, TRAINER_ID_LENGTH);
    gSaveBlock3Ptr->jadeParkCount = sKeptParkCount;
    memcpy(gSaveBlock3Ptr->jadeParkSpecies, sKeptParkSpecies, sizeof(sKeptParkSpecies));
}

// The end of NewGameInitData (N-6): the next run skips the intro (EventScript_JadeSkipIntro) and starts in
// the middle of Littleroot Town instead of the truck. A New Game from the title screen is unchanged.
void JadeNuzlocke_SkipIntroForNextRun(void)
{
    if (!sNextRunStarting)
        return;
    RunScriptImmediately(EventScript_JadeSkipIntro);
    SetWarpDestination(MAP_GROUP(MAP_LITTLEROOT_TOWN), MAP_NUM(MAP_LITTLEROOT_TOWN), WARP_ID_NONE,
                       NEXT_RUN_START_X, NEXT_RUN_START_Y);
    WarpIntoMap();
}

// CB2_NewGame, after NewGameInitData (N-4): saves the next run at once. Continue on that save warps to where
// it starts. If the save fails the run just goes on unsaved. Returns whether this new game is the next run.
bool32 JadeNuzlocke_SaveNextRun(void)
{
    if (!sNextRunStarting)
        return FALSE;
    sNextRunStarting = FALSE;
    gSaveBlock1Ptr->continueGameWarp = gSaveBlock1Ptr->location;
    SetContinueGameWarpStatus();
    SaveGameNow();
    ClearContinueGameWarpStatus(); // only the saved copy has it: a later save must not warp back here
    return TRUE;
}

u32 JadeNuzlocke_GetParkCount(void)
{
    return gSaveBlock3Ptr->jadeParkCount;
}

u32 JadeNuzlocke_GetParkSpecies(u32 index)
{
    return index < gSaveBlock3Ptr->jadeParkCount ? gSaveBlock3Ptr->jadeParkSpecies[index] : SPECIES_NONE;
}
