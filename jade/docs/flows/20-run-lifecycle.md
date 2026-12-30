# 20 Run lifecycle: new game, lost runs, the park

All rules agreed 2026-12-07 (D3, D4, Q-a, Q-b, Q-c, Q-d, P-1, P-2); park details N-7 to N-10 (2026-12-08). Battle-side rules are in
[21-nuzlocke-battle.md](21-nuzlocke-battle.md). Prose and storage details: [design/NUZLOCKE.md](../design/NUZLOCKE.md).

## A. New game and a new run

```mermaid
flowchart TD
    NG["New Game"] --> IN["Birch intro: name, gender"]
    IN --> SM["Settings in steps (G24-c)<br/>jade_run_settings.c<br/>1 Difficulty: Easy / Normal / Hard / Radical<br/>2 Nuzlocke, DexNav (only with Nuzlocke, G14)<br/>3 Level cap, party EXP.<br/>4 Battle items, sleep clause, inverse types<br/>5 Summary"]
    SM --> NGI["NewGameInitData<br/>new_game.c (wipes the save)"]
    NGI --> LK["JadeRunSettings_ApplyPending:<br/>tier → VAR_JADE_DIFFICULTY, Nuzlocke → FLAG_JADE_NUZLOCKE,<br/>DexNav off → FLAG_JADE_DEXNAV_OFF,<br/>the five others → a flag each (flow 95 §9)<br/>locked for the whole run"]
    LK --> TR["Moving truck → Littleroot"]
    TR -->|"optional, any time,<br/>map always open"| PARK["Littleroot park → C<br/>house west of Littleroot"]
    TR --> R101["Route 101: Birch event,<br/>pick starter<br/>battle_setup.c: CB2_GiveStarter"]
    R101 --> HAS{"Party already holds<br/>a park Pokémon?"}
    HAS -->|"yes"| FIX["Move starter to slot 1<br/>before CB2_StartFirstBattle<br/>JadePark_PutStarterFirst"]
    HAS -->|"no"| FB["First battle vs Zigzagoon"]
    FIX --> FB
    FB --> STORY["Story continues"]

    RISK1["Audited: only the start menu's<br/>POKéMON entry assumed it<br/>(now shown with any party)"]
    FIX -.-> RISK1

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class NG,IN,NGI,TR,R101,FB,STORY,SM,LK,PARK,HAS,FIX done
    class RISK1 risk
```

## B. Whiteout and losing a run

```mermaid
flowchart TD
    WO["Whiteout<br/>overworld.c: CB2_WhiteOut"] --> NZ{"Nuzlocke on?<br/>JadeNuzlocke_TryLoseRun"}
    NZ -->|"no"| VAN["Vanilla whiteout<br/>lose money, wake at last Pokémon Center"]
    NZ -->|"yes"| UPD["Catch records brought up to date (N-10)<br/>JadeNuzlocke_EndRun: party, PC boxes, Day Care<br/>nature with mints, IVs (hyper-trained = 31), shiny<br/>(the dead did it when released)"]
    UPD --> TX["Park list := run catch log<br/>replaces the old park (Q-d)<br/>every Pokémon caught this run,<br/>dead, alive or boxed,<br/>as the species it was when caught"]
    TX --> NOGIFT["Never logged: starter, gifts,<br/>trades, eggs, fossils<br/>(they never pass through a ball catch)"]
    TX --> CLR["Clear run catch log<br/>mark the run lost (SaveBlock3)"]
    CLR --> SAVE1["Save at once<br/>a reset can't undo the loss"]
    SAVE1 --> END["'Your journey ends' text<br/>black screen, with the park page if<br/>the run caught anything; jade_run_settings.c:<br/>CB2_JadeRunLost"]
    CONT["Continue on a save<br/>of a lost run"] --> END
    END --> SM2["The same steps, starting<br/>from the lost run's settings"]
    SM2 --> RST["Run reset = NewGameInitData, but keep:<br/>name, gender, trainer ID, options,<br/>park list<br/>Reset: items, money, flags, vars,<br/>badges, Pokédex, party, PC, Hall of Fame"]
    RST --> SKIP["Intro skipped (N-6)<br/>jade_nuzlocke.inc: truck, Mom, clock,<br/>TV, rival met; clock keeps its time"]
    SKIP --> SAVE2["Save at once (N-4)<br/>Continue on it: same spot"]
    SAVE2 --> TR2["Middle of Littleroot Town<br/>next: Birch's rescue on Route 101<br/>→ A: R101"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    class WO,VAN,NZ,UPD,TX,NOGIFT,CLR,SAVE1,END,CONT,SM2,RST,SKIP,SAVE2,TR2 done
```

## C. The Littleroot park (placeholder map, N-7; `src/jade_park.c`)

```mermaid
flowchart TD
    GATE["House west of Littleroot (entrance map, user-painted):<br/>door (3,12) ↔ park house door (18,6)<br/>attendant inside the park:<br/>open / quiet / picked (N-8)"] --> EN["Park map, every run<br/>overworld-encounter update<br/>runs each frame"]
    EN --> RUNTYPE{"This run's mode"}
    RUNTYPE -->|"not Nuzlocke (Q-c)"| PLAY["The party comes out to play (N-12)<br/>JadePark_SetupPlay: each Pokémon that can battle<br/>walks about, the follower stays in its ball<br/>first visit of the day: +10 friendship each"]
    PLAY --> PTALK["Talk to one: +2 friendship,<br/>its cry, the follower's lines for it<br/>bumping into one does nothing"]
    RUNTYPE -->|"Nuzlocke"| EMP{"Park list empty?<br/>(fresh New Game, or the<br/>lost run caught nothing)"}
    EMP -->|"yes"| QUIET["Nothing appears<br/>attendant: 'quiet'"]
    EMP -->|"no"| ONE{"Already picked<br/>one this run?"}
    ONE -->|"yes"| QUIET
    ONE -->|"no"| SPAWN["Park Pokémon keep appearing in tall grass (N-9)<br/>wild_encounter_ow.c → JadePark_CreateSpawnMon:<br/>random entry of the whole list, Lv5<br/>with the entry's nature, IVs, shininess,<br/>up to 4 out, oldest replaced every 4 s,<br/>all wander calmly"]
    SPAWN --> TOUCH["Player talks to or bumps into one<br/>LittlerootPark_EventScript_ParkMon"]
    TOUCH --> SAF["Safari battle, action set<br/>SAFARI_ACTIONS_JADE_PARK<br/>no player Pokémon on the field<br/>menu: Ball / Run"]
    SAF -->|"Run: that one leaves"| SPAWN
    SAF -->|"Ball"| BALL["Park Ball: 100% catch<br/>ComputeBallData"]
    BALL --> MK["The fresh Lv5 made when the battle started<br/>from the entry the Pokémon shows (N-10):<br/>its nature, IVs, shininess; natural Lv5 moveset,<br/>player's OT, gender as on the map<br/>JadePark_StartBattle"]
    MK --> GIVE["To party, or PC if full<br/>forced nickname<br/>logged as a catch: goes back<br/>to the park if this run is lost<br/>no Pokédex page before the Pokédex"]
    GIVE --> RM["JadePark_EndBattle: remove that entry<br/>from the park list, set<br/>FLAG_JADE_PARK_PICKED (0x21)<br/>JadePark_ClearSpawns: the others leave"]

    RISK2["Empty party: the Safari battle keeps<br/>the player's side out; Safari battles<br/>can't kill or lose a run.<br/>Needs a playtest (no battle-test support)"]
    SAF -.-> RISK2

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class GATE,EN,EMP,QUIET,RUNTYPE,ONE,SPAWN,TOUCH,SAF,BALL,MK,GIVE,RM,PLAY,PTALK done
    class RISK2 risk
```

## Storage (SaveBlock3: 1240 of 1624 B; SaveBlock1/2 unchanged)

| Data | Where | Size |
|---|---|---|
| Layout marker | SaveBlock3 `jadeSaveMagic` (built, N-10): saves without it are converted on load | 2 B |
| Park list (records of the last lost run) | SaveBlock3 `jadePark` + `jadeParkCount` (built, 5b: filled when a run is lost, kept by the run reset) | 6 B × 100 + 1 = 601 B |
| Run catch log (species as caught, nature, IVs, shiny) | SaveBlock3 `jadeCatchLog` + `jadeCatchLogCount` (built, 5b; records N-10) | 6 B × 100 + 1 = 601 B |
| A Pokémon's place in the log | `MON_DATA_JADE_CATCH_ID`: 8 unused bits of its data (built, N-10) | 0 B |
| Run lost (Continue opens the next run's settings) | SaveBlock3 `jadeRunLost` (built, 5b) | 1 B |
| Used areas (one bit per map section) | SaveBlock3 `jadeAreaUsed` (built, 5b) | 32 B |
| Difficulty | `VAR_JADE_DIFFICULTY` (0x404E), 0 = Normal (built, goal 5) | |
| Nuzlocke on | `FLAG_JADE_NUZLOCKE` (0x20) (built; battle rules enforced, 5b) | |
| Park pick used | `FLAG_JADE_PARK_PICKED` (0x21, built 5b), cleared by the run reset | |

The run reset keeps the park list and trainer ID itself (`JadeNuzlocke_KeepAcrossReset` / `RestoreAcrossReset`
around `NewGameInitData`'s `ClearSav3()` and `InitPlayerTrainerId()`). A New Game from the title screen keeps
neither.
