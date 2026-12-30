# 70 DexNav with the overworld encounters

Goal 14, built 2026-12-15 (decision G14 in [ROADMAP.md](../ROADMAP.md)); not playtested. The expansion's
DexNav (`src/dexnav.c`, `include/config/dexnav.h`) is switched on and rewired: the searched Pokémon is a
visible overworld encounter, not a rustling tile. Code: `src/dexnav.c` (search, levels, battle Pokémon),
`src/wild_encounter_ow.c` (`OWE_*DexNav*`: despawn, spawn, release; battle hook), `src/start_menu.c`,
`src/jade_run_settings.c` and `src/option_menu.c` (the Nuzlocke switch). Tests: `test/jade_dexnav.c`,
`test/jade_difficulty.c` (settings rows), `test/save.c`. In-game test: `jade.py play --dexnav` (section E).

## A. Getting it and starting a search

```mermaid
flowchart TD
    DEX["Pokédex received<br/>FLAG_SYS_POKEDEX_GET = DN_FLAG_DEXNAV_GET"] --> AV{"DexNav_IsAvailable<br/>FLAG_JADE_DEXNAV_OFF clear?"}
    AV -->|"no: switched off for this Nuzlocke run"| NONE["No START entry; R does nothing"]
    AV -->|"yes"| MENU["START → DEXNAV: the map's land (12), water (5),<br/>hidden (3) species for this time of day;<br/>unseen ones are '?'"]
    MENU -->|"A on a seen species"| GO["Back to the field → InitDexNavSearch"]
    MENU -->|"R on a seen species"| REG["VAR_JADE_DEXNAV_SPECIES = species | environment"]
    REG --> RF["R in the field (TryStartDexNavSearch)"] --> GO
    GO --> CHK{"Too dark (Flash)?<br/>Species in this map's table?"}
    CHK -->|"dark"| DARK["'It's too dark to search'"]
    CHK -->|"not here"| NF["'It couldn't be found nearby'"]
    CHK -->|"ok"| DES["OWE_DespawnForDexNav: every generated wild Pokémon<br/>leaves, except those that never despawn (shinies, S-2)"]
    DES --> SP["SpawnSearchTarget: shiny rolled with the chain's extra rolls,<br/>gender rolled → OWE_SpawnDexNavTarget: a random free encounter tile<br/>on screen, 3-9 steps away (water tile for a water species),<br/>reachable by the player in their mode (S-5)"]
    SP -->|"no tile or spawn slot"| NF
    SP -->|"spawned"| T["Target: generated OWE, category OWE_CATEGORY_DEXNAV,<br/>no-despawn flag, calm wander (MOVEMENT_TYPE_WANDER_AROUND_OWE);<br/>spawn cry or shiny sparkle"]
    T --> WIN["Search window (top of the screen): name, level, chain, arrow.<br/>Within 4 steps, by search level: over 1 its first move ('MOVE:'),<br/>over 2 ability and held item, over 4 potential stars<br/>(guaranteed perfect IVs, not the IVs themselves).<br/>FLAG_JADE_DEXNAV_SEARCHING (special flag, not saved):<br/>no other Pokémon spawn"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class DEX,AV,NONE,MENU,GO,REG,RF,CHK,DARK,NF,DES,SP,T,WIN done
```

## B. During the search, and the battle

```mermaid
flowchart TD
    STEP["Each player step: OnStep_DexNavSearch"] --> GONE{"Target still there?"}
    GONE -->|"no"| AWAY["'The Pokémon got away!'"]
    GONE -->|"yes"| FAR{"More than 20 steps away?"}
    FAR -->|"yes"| LOST["'The signal was lost!'"]
    FAR -->|"no"| RUN{"Running or on a BIKE?"}
    RUN -->|"yes"| FLEE["It flees: 'Try moving more slowly'<br/>(walking, surfing or creeping with A is fine)"]
    RUN -->|"no"| TIME{"Over 15 s (DEXNAV_TIMEOUT)?"}
    TIME -->|"yes"| AWAY
    TIME -->|"no"| STEP
    AWAY & LOST & FLEE --> END1["Target despawns; chain reset to 0"]
    END1 --> PAUSE["OWE_PauseSpawnsAfterDexNav: the usual encounters<br/>come back after 5 s of free movement (300 frames,<br/>counted only while the player can move);<br/>a new search keeps them away"]
    STEP -.->|"player walks into it, it walks into the player,<br/>or A on it"| ENG["DexNav_OnEncounterEngaged:<br/>DexNav rolls kept (level, potential, ability, item, moves)"]
    ENG --> LOCK["Script locks → EndDexNavSearch: window closed,<br/>the engaged target stays"]
    LOCK --> PAUSE
    LOCK --> BAT["StartWildBattleWithOWE → DexNav_TryCreateBattleMon:<br/>species/gender/shiny as shown, the DexNav rolls,<br/>gDexNavSpecies set; an ordinary wild battle"]
    BAT --> NUZ["Nuzlocke: counts as the area's first encounter<br/>like any wild battle (G14)"]
    BAT --> OUT{"Beaten or caught?"}
    OUT -->|"yes"| UP["dexNavChain +1 (resets on a map change or any other battle);<br/>species' search count +1 (max 15)"]
    OUT -->|"no (ran, lost)"| CH0["Chain reset to 0"]
    OTHER["Any other lock (START menu, a trainer, a shiny<br/>bumping into the player)"] --> END1
    MAP["Map change (ResetDexNavSearch)"] --> REL["Search ends; target left as an ordinary wild Pokémon;<br/>no pause on the new map"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class STEP,GONE,FAR,RUN,TIME,AWAY,LOST,FLEE,END1,PAUSE,ENG,LOCK,BAT,NUZ,OUT,UP,CH0,OTHER,MAP,REL done
```

## C. Search levels (saved)

```mermaid
flowchart LR
    REGI["jade/tools/dexnav_registry.py<br/>(run by jade.py placements apply;<br/>the wild tables + the starter island's pools)"] --> H["src/data/jade_dexnav_slots.h (committed)<br/>gJadeDexNavSlotBySpecies, append-only:<br/>a species keeps its slot"]
    H --> SAVE["SaveBlock3 jadeDexNavLevels: 448 slots x 4 bits = 224 B<br/>(394 used 2026-12-30); old saves load as 0"]
    SAVE --> LVL["Count 0-15 → search level<br/>0,1,2,3,5,7,10,13,17,21,25,32,40,50,70,100"]
    LVL --> BON["config/dexnav.h tables: egg move, Hidden Ability<br/>(caught before), held item, 1-3 perfect IVs"]
    RESET["New game / next Nuzlocke run: all 0 (ResetDexNav)"] --> SAVE

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class REGI,H,SAVE,LVL,BON,RESET done
```

## D. The Nuzlocke switch

```mermaid
flowchart LR
    SET["New-game settings: DEXNAV row<br/>(OFF/ON only when NUZLOCKE is ON;<br/>always ON otherwise)"] --> AP["JadeRunSettings_ApplyPending:<br/>FLAG_JADE_DEXNAV_OFF set only for Nuzlocke + OFF"]
    LOSTRUN["Next run after a lost one: starts from<br/>the lost run's choice"] --> SET
    AP --> OPT["Options: read-only DEXNAV row;<br/>A explains how to use it"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class SET,AP,LOSTRUN,OPT done
```

## E. Test boot

```mermaid
flowchart LR
    PLAY["jade.py play --dexnav<br/>(boot mode 3, was --champion)"] --> R102["New game in Route 102's middle grass (21, 9):<br/>12 grass species, its 4 trainers beaten,<br/>rogue Zorua scene past"]
    R102 --> SETUP["Debug_EventScript_JadeDexNavTest_Setup:<br/>story just after the Pokédex, every route species seen,<br/>search levels 0, 2, 3, 7, 100 in turn (DexNav_DebugPrepareArea),<br/>False Swipe/Spore Smeargle, 30 Poké Balls,<br/>10 Great Balls, Mach Bike, fast text"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class PLAY,R102,SETUP done
```

## Not used

- Detector mode (hidden Pokémon found while walking): not needed, since the search is the overworld spawn.
  `DN_FLAG_DETECTOR_MODE` and `DN_VAR_STEP_COUNTER` are 0. (Upstream's `TryFindHiddenPokemon` can't fire
  anyway: it returns early when no search is running.)
- No map has hidden tables yet, so DexNav's hidden row shows empty slots.
