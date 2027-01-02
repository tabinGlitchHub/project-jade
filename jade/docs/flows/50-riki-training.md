# 50 Riki's training (EVs and IVs)

Goal 12, built 2026-12-14 (decision G12 in [ROADMAP.md](../ROADMAP.md)); not playtested. Code:
`src/jade_riki.c` (party swap, Ditto's level, IV/EV changes), `data/scripts/jade_riki.inc` (talk, trial,
services, sparring Pokémon), map `Route106_CoastHouse` (door at Route 106 tile 66,16, the coast house north
of Dewford). Tests: `test/jade_riki.c`.

## A. Talking to Riki

```mermaid
flowchart TD
    TALK["Talk to Black Belt Riki"] --> ST{"Trial fought?"}
    ST -->|"no"| MET{"FLAG_JADE_RIKI_MET?"}
    MET -->|"no"| INTRO["Explains: potential drawn out or held back (IVs),<br/>sparring partners (EVs); no 'EV'/'IV' words"] --> ASK
    MET -->|"yes"| ASK{"Ready for my trial?"}
    ASK -->|"no / cancel"| BYE["Come back when you're ready"]
    ASK -->|"yes"| PICK["Pick one party Pokémon<br/>(not an Egg)"] --> TRIAL["B. The trial"]
    ST -->|"won (trainer flag)"| MENU
    ST -->|"lost (FLAG_JADE_RIKI_LOST)"| CH{"Champion once?<br/>FLAG_JADE_CHAMPION_ONCE"}
    CH -->|"yes, first time"| CONG["Congratulates; free for good<br/>(FLAG_JADE_RIKI_CONGRATS)"] --> MENU
    CH -->|"no, or already congratulated"| MENU{"POTENTIAL / FRESH START / NOTHING"}
    MENU -->|"POTENTIAL"| IV["Pick Pokémon → ALL, HP, ATK, DEF, SP. ATK, SP. DEF, SPEED<br/>→ FULL (31) or NONE (0)"]
    IV --> PAY{"Lost the trial and<br/>never champion?"}
    PAY -->|"yes"| MONEY["¥2,000 per stat, ¥10,000 for ALL"] --> SET
    PAY -->|"no"| SET["JadeRiki_SetIv: IV set, hyper training cleared,<br/>CalculateMonStats at once (damage taken kept)"]
    MENU -->|"FRESH START"| EV0["Pick Pokémon → all EVs 0, stats recalculated (free)"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class TALK,ST,MET,INTRO,ASK,BYE,PICK,TRIAL,CH,CONG,MENU,IV,PAY,MONEY,SET,EV0 done
```

## B. The trial (1v1, every tier the same)

```mermaid
flowchart TD
    S["JadeRiki_StartTrial<br/>party saved in EWRAM, fighter alone in slot 0, healed"] --> NW["FLAG_JADE_NO_WHITEOUT<br/>(= B_FLAG_NO_WHITEOUT)"]
    NW --> B["trainerbattle_no_intro TRAINER_JADE_RIKI (id 853)<br/>Ditto: Imposter, Shell Bell, IVs 31, 252 HP EVs<br/>own Easy/Hard/Radical blocks, so no tier boost<br/>(Transform animation on Ditto: upstream fix #11194)<br/>after the Transform: totem aura, +1 Speed (G12-b)"]
    B --> LV["battle_setup.c: CreateNPCTrainerParty<br/>+ JadeRiki_GetLevelShift: Ditto Lv1 → fighter's level"]
    LV --> END["JadeRiki_EndTrial<br/>fighter healed, back in its slot with what it gained;<br/>party whole again"]
    END --> R{"Outcome"}
    R -->|"won"| W["Free services; trainer flag set"]
    R -->|"lost"| L["FLAG_JADE_RIKI_LOST: no rematch;<br/>IV changes paid until champion once.<br/>Nuzlocke: a no-whiteout battle never kills"]
    W & L --> MONS["Six sparring Pokémon appear in a white flash<br/>(FLAG_JADE_RIKI_MONS_HIDE cleared; set again on map load<br/>until the trial is fought); MOVEMENT_TYPE_JADE_IDLE:<br/>walk in place, look around"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class S,NW,B,LV,END,R,W,L,MONS done
```

## C. Sparring partners (EVs, always free)

```mermaid
flowchart LR
    T["Talk to one"] --> F["FLAG_JADE_NO_CATCHING (= WE_FLAG_NO_CATCHING)"] --> WB["Wild battle, Lv1, Memento only"]
    WB --> EV["It faints (Memento or a hit):<br/>its natural yield, 3 EVs in one stat"]
    EV --> STAY["It stays; repeat at will.<br/>Nuzlocke: no-catch battles don't use the area"]
    subgraph Partners
        P1["Walrein: HP"]
        P2["Shiftry: Attack"]
        P3["Aggron: Defense"]
        P4["Gardevoir: Sp. Atk"]
        P5["Ludicolo: Sp. Def"]
        P6["Sceptile: Speed"]
    end

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class T,F,WB,EV,STAY,P1,P2,P3,P4,P5,P6 done
```

252 EVs in one stat take 84 battles; 42 with a Macho Brace or Pokérus, 23 with a Power item.

## D. Checking the result

The summary's skills page (expansion's IV/EV view, Jade controls): **L** shows EVs, **R** IVs, **A** the stats
again. The top-right prompt shows the controls. Numbers, not letter grades.
