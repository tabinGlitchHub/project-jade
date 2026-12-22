# 21 Nuzlocke battle rules

Applies only while the run's Nuzlocke flag is set. Run start/end: [20-run-lifecycle.md](20-run-lifecycle.md).
Code: `src/jade_nuzlocke.c`, the lent Pokémon in `src/jade_rogue.c` (hooks in battle_main.c, battle_script_commands.c, battle_message.c, item_use.c,
script_pokemon_util.c, load_save.c); the park's battle is `src/jade_park.c`. Tests: `test/jade_nuzlocke.c`,
`test/jade_park.c`, `test/battle/jade_nuzlocke.c`, `test/battle/jade_park.c`.

## A. Can this wild Pokémon be caught?

Decided once, when the wild battle starts (`JadeNuzlocke_OnBattleStart`).

```mermaid
flowchart TD
    W["Wild battle starts<br/>visible spawn, DexNav target (G14),<br/>fishing, Rock Smash, static (Kecleon, legendaries…),<br/>quest encounter: rogue, event (N-11, todo)"] --> NZ{"Nuzlocke on?"}
    NZ -->|"no"| NORMAL["Normal battle"]
    NZ -->|"yes"| DEX{"Has the Pokédex?<br/>FLAG_SYS_POKEDEX_GET (N-2)"}
    DEX -->|"no"| FREE["No area rule yet"]
    DEX -->|"yes"| PARKB{"Park battle?<br/>JadePark_IsParkBattle"}
    PARKB -->|"yes"| PARKRULE["Exempt from the area rule<br/>and the dupes clause (see 20-C)<br/>The Safari Zone keeps both"]
    PARKB -->|"no"| CHASE{"Rogue chase battle?<br/>FLAG_JADE_CHASE_BATTLE (G10-a)"}
    CHASE -->|"yes"| CHASERULE["Not catchable (WE_FLAG_NO_CATCHING)<br/>doesn't use the area<br/>faints still kill"]
    CHASE -->|"no"| SH{"Shiny?"}
    SH -->|"yes"| OK1["Catchable<br/>doesn't use the area"]
    SH -->|"no"| AREA{"Area bit for this<br/>map section set?<br/>SaveBlock3 jadeAreaUsed"}
    AREA -->|"yes"| NOCATCH["Fight only, for EXP<br/>ball: 'Only the first POKéMON met…'"]
    AREA -->|"no"| DUPE{"Its evolution family is<br/>already caught this run?<br/>(Pokédex caught flags)"}
    DUPE -->|"yes, dupe"| NOCATCH2["Not catchable<br/>ball: 'You already caught one of its family'<br/>area stays open"]
    DUPE -->|"no"| OK2["Catchable<br/>area bit set right away<br/>(same as caught, KO'd or fled)"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    class NORMAL,W,NZ,DEX,FREE,SH,OK1,AREA,NOCATCH,DUPE,NOCATCH2,OK2,PARKB,PARKRULE,CHASE,CHASERULE done
```

## B. Catch, faint, whiteout

```mermaid
flowchart TD
    CATCH["Ball succeeds<br/>Cmd_givecaughtmon"] --> LOG["JadeNuzlocke_LogCatch: append a record<br/>species as caught, nature, IVs, shiny<br/>to the run catch log, SaveBlock3;<br/>the Pokémon keeps its catch ID (N-10)"]
    CATCH --> NICK["Forced naming screen<br/>Cmd_trygivecaughtmonnick:<br/>skip the yes/no"]
    GIFT["Gifts, eggs<br/>script_pokemon_util.c:<br/>ScriptGiveMonParameterized, ScriptGiveEgg"] --> NOLOG["Not logged, never goes to the park<br/>uses up the area if still open (P-2)"]
    STARTER["Starter<br/>CB2_GiveStarter → ScriptGiveMon"] --> NOAREA["Not logged, uses no area (N-5)<br/>Route 101's catch stays open"]

    FAINT["A player Pokémon faints"] --> KILL{"Battle where losing<br/>whites out? (N-1)<br/>not link, Frontier, Hill,<br/>secret base, tutorial,<br/>Safari (Zone, park)…"}
    KILL -->|"no"| JUSTFAINT["Just a faint"]
    KILL -->|"yes"| LENT{"Lent for this battle?<br/>Zorua at the Magma Hideout (G10-h)<br/>JadeRogue_IsPartnerMon"}
    LENT -->|"yes"| JUSTFAINT
    LENT -->|"no"| DEAD["'X is dead' message<br/>says where its item goes (N-3)<br/>Revives refused"]
    DEAD --> AFTER["Battle ends: its catch record is<br/>brought up to date (N-10), then released<br/>item to the BAG, lost on Radical"]
    AFTER --> PARTNER["Also after a partner battle<br/>restores the party (LoadPlayerParty)"]
    ENDLENT["Battle with a lent Pokémon ends, won or lost<br/>JadeRogue_EndPartnerBattle, first:<br/>the chosen Pokémon go back over their saved copies,<br/>the whole party is restored, the lent one is gone"] --> AFTER
    ALL{"Nobody left alive?"}
    AFTER --> ALL
    ALL -->|"yes"| LOST["Outcome = LOST<br/>→ whiteout → run lost, 20-B"]
    ALL -->|"no"| CONT["Back to the overworld"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    class CATCH,LOG,NICK,GIFT,NOLOG,STARTER,NOAREA,FAINT,KILL,JUSTFAINT,DEAD,AFTER,PARTNER,ALL,LOST,CONT,LENT,ENDLENT done
```

Notes:
- "Area" = map section (`gMapHeader.regionMapSectionId`), about 90 in Hoenn. One bit each in
  `gSaveBlock3Ptr->jadeAreaUsed`. The bits reset with the run.
- The dupes clause uses this run's Pokédex caught flags. The Pokédex resets with the run (Q-b).
- The starter uses no area, so Route 101's first encounter can still be caught (N-5). Statics are wild
  battles and follow chart A; so will the quest encounters (rogue, event: N-11, not built yet). A gift uses up its area if the area is still open, and is still given if
  not (P-2).
- Dead Pokémon are released after the battle (P-1). The park comes from the catch log, so they don't
  need storing, and players keep all 14 PC boxes. Just before the release the log entry takes the nature
  (with mints), IVs (31 where hyper-trained) and shininess the Pokémon died with (N-10).
- A lent Pokémon (Zorua in Tabitha's fair fight, G10-h) is marked by its personality while the battle runs: its faint
  is no death, it isn't counted among the player's Pokémon alive at the start, and it never evolves. It is made in C
  (`JadeRogue_AddPartnerZorua`), not by `createmon`, so it doesn't use up the area. The chosen Pokémon's deaths
  count as usual once the party is restored.
- A Pokémon already fainted when a battle starts (from a battle where faints don't kill) isn't killed
  by it later.
- Test battles always run as recorded playbacks, so the "recorded" flag is ignored only in test builds.
- Answers to all design questions: [design/NUZLOCKE.md](../design/NUZLOCKE.md) §9 and §10.
