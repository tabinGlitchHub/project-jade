# 20 Run lifecycle: new game, lost runs, the park

All rules agreed 2026-12-07 (D3, D4, Q-a, Q-b, Q-c, Q-d, P-1, P-2). Battle-side rules are in
[21-nuzlocke-battle.md](21-nuzlocke-battle.md). Prose and storage details: [design/NUZLOCKE.md](../design/NUZLOCKE.md).

## A. New game and a new run

```mermaid
flowchart TD
    NG["New Game"] --> IN["Birch intro: name, gender"]
    IN --> SM["Settings screen<br/>jade_run_settings.c<br/>Difficulty: Easy / Normal / Hard / Radical<br/>Nuzlocke: Off / On"]
    SM --> NGI["NewGameInitData<br/>new_game.c (wipes the save)"]
    NGI --> LK["JadeRunSettings_ApplyPending:<br/>tier → VAR_JADE_DIFFICULTY, Nuzlocke → FLAG_JADE_NUZLOCKE<br/>locked for the whole run"]
    LK --> TR["Moving truck → Littleroot"]
    TR -->|"optional, any time,<br/>map always open"| PARK["Littleroot park → C"]
    TR --> R101["Route 101: Birch event,<br/>pick starter<br/>battle_setup.c: CB2_GiveStarter"]
    R101 --> HAS{"Party already holds<br/>a park Pokémon?"}
    HAS -->|"yes"| FIX["Move starter to slot 1<br/>before CB2_StartFirstBattle<br/>(else the park Pokémon fights)"]
    HAS -->|"no"| FB["First battle vs Zigzagoon"]
    FIX --> FB
    FB --> STORY["Story continues"]

    RISK1["Audit scripts that assume<br/>an empty party before the starter<br/>Littleroot, Route 101, Mom, follower"]
    FIX -.-> RISK1

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class NG,IN,NGI,TR,R101,FB,STORY,SM,LK done
    class PARK,HAS,FIX todo
    class RISK1 risk
```

## B. Whiteout and losing a run

```mermaid
flowchart TD
    WO["Whiteout<br/>overworld.c: CB2_WhiteOut"] --> NZ{"Nuzlocke on?<br/>JadeNuzlocke_TryLoseRun"}
    NZ -->|"no"| VAN["Vanilla whiteout<br/>lose money, wake at last Pokémon Center"]
    NZ -->|"yes"| TX["Park list := run catch log<br/>replaces the old park (Q-d)<br/>every Pokémon caught this run,<br/>dead, alive or boxed,<br/>as the species it was when caught"]
    TX --> NOGIFT["Never logged: starter, gifts,<br/>trades, eggs, fossils<br/>(they never pass through a ball catch)"]
    TX --> CLR["Clear run catch log<br/>mark the run lost (SaveBlock3)"]
    CLR --> SAVE1["Save at once<br/>a reset can't undo the loss"]
    SAVE1 --> END["'Your journey ends' text<br/>black screen, jade_run_settings.c:<br/>CB2_JadeRunLost"]
    CONT["Continue on a save<br/>of a lost run"] --> END
    END --> SM2["NEXT RUN SETTINGS<br/>Nuzlocke On/Off + difficulty<br/>start from the lost run's"]
    SM2 --> RST["Run reset = NewGameInitData, but keep:<br/>name, gender, trainer ID, options,<br/>park list<br/>Reset: items, money, flags, vars,<br/>badges, Pokédex, party, PC, Hall of Fame"]
    RST --> SKIP["Intro skipped (N-6)<br/>jade_nuzlocke.inc: truck, Mom, clock,<br/>TV, rival met; clock keeps its time"]
    SKIP --> SAVE2["Save at once (N-4)<br/>Continue on it: same spot"]
    SAVE2 --> TR2["Middle of Littleroot Town<br/>next: Birch's rescue on Route 101<br/>→ A: R101"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    class WO,VAN,NZ,TX,NOGIFT,CLR,SAVE1,END,CONT,SM2,RST,SKIP,SAVE2,TR2 done
```

## C. The Littleroot park (map designed later)

```mermaid
flowchart TD
    EN["Enter park map<br/>(open in every run)"] --> RUNTYPE{"This run's mode"}
    RUNTYPE -->|"not Nuzlocke (Q-c)"| QUIET["No spawns<br/>sign: 'the park is quiet'"]
    RUNTYPE -->|"Nuzlocke"| EMP{"Park list empty?<br/>(fresh New Game, or the<br/>lost run caught nothing)"}
    EMP -->|"yes"| QUIET
    EMP -->|"no"| ONE{"Already picked<br/>one this run?"}
    ONE -->|"yes"| QUIET
    ONE -->|"no"| SPAWN["Show up to 12 park objects<br/>random species from the park list<br/>(the object-event limit is about 16)"]
    SPAWN --> TOUCH["Player talks to or touches one"]
    TOUCH --> SAF["Safari-style battle<br/>no player Pokémon on the field<br/>menu: Ball / Run"]
    SAF -->|"Run"| SPAWN
    SAF -->|"Ball"| BALL["Park Ball: 100% catch"]
    BALL --> MK["Create a fresh Lv5 mon of that species<br/>natural Lv5 moveset<br/>pokemon.c: GiveMonInitialMoveset"]
    MK --> GIVE["To party, or PC if full<br/>forced nickname<br/>logged as a catch: goes back<br/>to the park if this run is lost"]
    GIVE --> RM["Remove it from the park list<br/>set run flag PARK_PICKED<br/>other park objects vanish"]

    RISK2["Verify: Safari-type battle<br/>with an EMPTY party<br/>battle_main.c BATTLE_TYPE_SAFARI paths"]
    SAF -.-> RISK2

    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class EN,EMP,QUIET,RUNTYPE,ONE,SPAWN,TOUCH,SAF,BALL,MK,GIVE,RM todo
    class RISK2 risk
```

## Storage (no change to the existing save blocks' layout)

| Data | Where | Size |
|---|---|---|
| Park list (species IDs of the last lost run) | SaveBlock3 `jadeParkSpecies` + `jadeParkCount` (built, 5b: filled when a run is lost, kept by the run reset) | u16 × 120 + 1 = 241 B |
| Run catch log | SaveBlock3 `jadeCatchLog` + `jadeCatchLogCount` (built, 5b) | u16 × 120 + 1 = 241 B |
| Run lost (Continue opens the next run's settings) | SaveBlock3 `jadeRunLost` (built, 5b) | 1 B |
| Used areas (one bit per map section) | SaveBlock3 `jadeAreaUsed` (built, 5b) | 32 B |
| Difficulty | `VAR_JADE_DIFFICULTY` (0x404E), 0 = Normal (built, goal 5) | |
| Nuzlocke on | `FLAG_JADE_NUZLOCKE` (0x20) (built; battle rules enforced, 5b) | |
| PARK_PICKED | a free flag (374 unused) | |

The run reset keeps the park list and trainer ID itself (`JadeNuzlocke_KeepAcrossReset` / `RestoreAcrossReset`
around `NewGameInitData`'s `ClearSav3()` and `InitPlayerTrainerId()`). A New Game from the title screen keeps
neither.
