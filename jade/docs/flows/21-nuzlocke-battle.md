# 21 Nuzlocke battle rules

Applies only while the run's Nuzlocke flag is set. Run start/end: [20-run-lifecycle.md](20-run-lifecycle.md).

## A. Can this wild Pokémon be caught?

```mermaid
flowchart TD
    W["Wild battle starts<br/>visible spawn, fishing, Rock Smash,<br/>static (Kecleon, legendaries…)"] --> NZ{"Nuzlocke on?"}
    NZ -->|"no"| NORMAL["Normal battle"]
    NZ -->|"yes"| PARKB{"Park battle?"}
    PARKB -->|"yes"| PARKRULE["Exempt from the area rule<br/>(see 20-C)"]
    PARKB -->|"no"| SH{"Shiny?"}
    SH -->|"yes"| OK1["Catchable<br/>doesn't use the area"]
    SH -->|"no"| AREA{"Area flag for this<br/>map section set?"}
    AREA -->|"yes"| NOCATCH["Fight only, for EXP<br/>WE_FLAG_NO_CATCHING set"]
    AREA -->|"no"| DUPE{"Its evolution family is<br/>already caught this run?<br/>(Pokédex caught flags)"}
    DUPE -->|"yes, dupe"| NOCATCH2["Not catchable<br/>area stays open"]
    DUPE -->|"no"| OK2["Catchable<br/>area flag set when the battle ends<br/>(caught, KO'd or fled)"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    class NORMAL done
    class W,NZ,PARKB,PARKRULE,SH,OK1,AREA,NOCATCH,DUPE,NOCATCH2,OK2 todo
```

## B. Catch, faint, whiteout

```mermaid
flowchart TD
    CATCH["Ball succeeds<br/>battle_script_commands.c:<br/>Cmd_givecaughtmon"] --> LOG["Append species (as caught)<br/>to the run catch log, SaveBlock3"]
    LOG --> NICK["Forced naming screen<br/>Cmd_trygivecaughtmonnick:<br/>skip the yes/no"]
    GIFT["Starter, gifts, trades, eggs<br/>script.c: ScriptGiveMon"] --> NOLOG["Not logged<br/>never goes to the park"]

    FAINT["A player Pokémon faints<br/>in any battle"] --> DEAD["Marked dead"]
    DEAD --> AFTER["After battle: leaves the party<br/>released, with a message"]
    ALL{"Whole party fainted?"}
    FAINT --> ALL
    ALL -->|"yes"| LOST["Run lost → 20-B"]
    ALL -->|"no"| CONT["Battle continues"]

    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    class CATCH,LOG,NICK,GIFT,NOLOG,FAINT,DEAD,AFTER,ALL,LOST,CONT todo
```

Notes:
- "Area" = map section (`gMapHeader.regionMapSectionId`), about 90 in Hoenn. Each gets one free flag.
  The flags reset with the run.
- The dupes clause uses this run's Pokédex caught flags. The Pokédex resets with the run (Q-b).
- The starter counts as Route 101's encounter. Statics are wild battles and follow chart A. A gift
  uses up its area if the area is still open, and is still given if not (P-2).
- Dead Pokémon are released after the battle (P-1). The park comes from the catch log, so they don't
  need storing, and players keep all 14 PC boxes.
- Answers to all design questions: [design/NUZLOCKE.md](../design/NUZLOCKE.md) §9.
