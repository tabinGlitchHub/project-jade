#ifndef GUARD_JADE_NUZLOCKE_H
#define GUARD_JADE_NUZLOCKE_H

// Project Jade, goal 5b: the Nuzlocke rules while FLAG_JADE_NUZLOCKE is set (jade/docs/design/NUZLOCKE.md,
// jade/docs/flows/21-nuzlocke-battle.md). Storage is at the end of SaveBlock3.

struct Pokemon;

enum JadeCatchRule
{
    JADE_CATCH_ALLOWED,
    JADE_CATCH_BLOCKED_AREA, // the area's first encounter is used up
    JADE_CATCH_BLOCKED_DUPE, // its evolution family was already caught this run (the area stays open)
};

// Battle hooks (battle_main.c).
void JadeNuzlocke_OnBattleStart(void);
void JadeNuzlocke_OnBattleEnd(void);

// Death (N-1): a faint kills only in battles where losing whites out.
bool32 JadeNuzlocke_BattleCanKill(void);
bool32 JadeNuzlocke_IsDeathFaint(u32 battler);
bool32 JadeNuzlocke_IsDeadInBattle(struct Pokemon *mon);
bool32 JadeNuzlocke_LosesHeldItems(void);
void JadeNuzlocke_ReleaseDeadMons(void);

// Catching.
enum JadeCatchRule JadeNuzlocke_GetCatchRule(void);
bool32 JadeNuzlocke_ForcesNickname(void);
bool32 JadeNuzlocke_IsFamilyCaught(u32 species);
void JadeNuzlocke_OnGiftMon(void);

// Areas (map sections) and the run catch log. LogCatch: Cmd_givecaughtmon, before the Pokémon is given, so
// it carries its log entry's number (MON_DATA_JADE_CATCH_ID). The entry takes the Pokémon's nature, IVs and
// shininess again when it dies and when the run is lost.
bool32 JadeNuzlocke_IsAreaUsed(u32 mapsec);
void JadeNuzlocke_UseArea(u32 mapsec);
void JadeNuzlocke_LogCatch(struct Pokemon *mon);
u32 JadeNuzlocke_GetCatchLogCount(void);
u32 JadeNuzlocke_GetCatchLogSpecies(u32 index);
const struct JadeParkMon *JadeNuzlocke_GetCatchLogMon(u32 index); // NULL past the end
u32 JadeNuzlocke_GetRecordIV(const struct JadeParkMon *record, u32 stat); // stat 0-5 in MON_DATA_HP_IV order

// Losing a run and starting the next (build step 4). TryLoseRun: CB2_WhiteOut. Keep/RestoreAcrossReset and
// SkipIntroForNextRun: NewGameInitData. SaveNextRun: CB2_NewGame. IsRunLost: CB2_ContinueSavedGame.
bool32 JadeNuzlocke_TryLoseRun(void);
void JadeNuzlocke_EndRun(void);
bool32 JadeNuzlocke_IsRunLost(void);
void JadeNuzlocke_KeepAcrossReset(void);
void JadeNuzlocke_RestoreAcrossReset(void);
void JadeNuzlocke_SkipIntroForNextRun(void);
bool32 JadeNuzlocke_SaveNextRun(void);
u32 JadeNuzlocke_GetParkCount(void);
u32 JadeNuzlocke_GetParkSpecies(u32 index);
const struct JadeParkMon *JadeNuzlocke_GetParkMon(u32 index); // NULL past the end
void JadeNuzlocke_RemoveParkEntry(u32 index);

// save.c: LoadGameSave. Converts a save from before the catch records (species only) to the current layout.
void JadeNuzlocke_UpgradeSave(void);

#endif // GUARD_JADE_NUZLOCKE_H
