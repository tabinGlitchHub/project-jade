# 40 Difficulty tiers

Goal 5, built 2026-12-07 (decisions G5-a to G5-f in [ROADMAP.md](../ROADMAP.md)). Code:
`src/jade_difficulty.c` (rules), `src/jade_run_settings.c` (new-game screen), `src/difficulty.c` (storage).
The tier is picked once on the settings screen ([20-run-lifecycle.md](20-run-lifecycle.md)) and
stored in `VAR_JADE_DIFFICULTY`: 0 Normal, 1 Hard, 2 Radical, 3 Easy (0 = Normal keeps old saves on Normal).

## A. Building an opponent's party

```mermaid
flowchart TD
    TB["Trainer battle starts<br/>battle_setup.c: CreateNPCTrainerParty"] --> PART{"Partner trainer?<br/>(Steven at Mossdeep)"}
    PART -->|"yes"| AS["Team as written,<br/>no boost"]
    PART -->|"no"| OWN{"Has a team for this tier?<br/>Difficulty: Easy / Hard / Radical block"}
    OWN -->|"yes"| AS
    OWN -->|"no, or tier is Normal"| NB{"Tier"}
    NB -->|"Normal"| VAN["Normal team, vanilla"]
    NB -->|"Easy"| EZ["Normal team<br/>levels −10%, IVs 0"]
    NB -->|"Hard"| HD["Normal team<br/>levels +10%, IVs 31"]
    NB -->|"Radical"| RD["Normal team<br/>levels +20%, IVs 31,<br/>EVs 252/252/6 in its best base stats"]
    EZ & HD & RD --> GEN["trainer_util.c: GenerateMonFromTrainerMon<br/>reads TrainerGenerator.jadeBoostTier"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class TB,PART,AS,OWN,NB,VAN,EZ,HD,RD,GEN done
```

Radical never falls back to a Hard team: a trainer without a Radical team gets the boosted Normal team.

Exception to "Normal team, vanilla": every champion's Normal team (Wallace included, ROADMAP G11-a) is its Hard
team at IVs 20, with its items and full EVs, at Normal levels (ace 58).

Tier teams come from the team editor page (G5-i): `jade.py trainers` saves `jade/input/trainers.json`,
`jade.py trainers apply` writes each as a `Difficulty:` block in trainers.party. On the page an automatic tier shows
exactly the boosted team above, and editing it turns it into the tier's own team ("yes" branch: no boost).

## B. Rules during play

```mermaid
flowchart LR
    T{"Tier"} -->|"Easy, Normal"| V["Vanilla AI, rules and EXP<br/>level cap and no-bag rule only if<br/>chosen at new game (G24-c)"]
    T -->|"Hard"| H["AI + Smart Trainer<br/>Set style forced<br/>no bag in trainer battles<br/>cap = next leader's Hard ace"]
    T -->|"Radical"| X["AI + Smart Trainer + Prediction<br/>Set style forced<br/>no bag in trainer battles<br/>cap = vanilla ace level"]
    H & X --> CAP["Hard cap: no EXP and no Rare Candy<br/>past the cap (caps.c: GetCurrentLevelCap)"]
    CAP --> LV["Caps by badge: 15, 19, 24, 29, 31, 33, 42, 46,<br/>then the Champion's ace until FLAG_IS_CHAMPION<br/>(Hard: each +10%, e.g. Roxanne 17, Wallace 64)"]

    CHK["Checked in game 2026-12-08:<br/>screen, difficulty"]
    H & X -.-> CHK

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class T,V,H,X,CAP,LV,CHK done
```

| Hook | Where |
|---|---|
| Boost choice | `jade_difficulty.c: JadeTier_GetTrainerBoost` (called from `CreateNPCTrainerParty`) |
| Extra AI flags | `battle_ai_main.c: GetAiFlags` ORs in `JadeTier_GetExtraAiFlags` |
| Set style | `battle_main.c` where `gBattleScripting.battleStyle` is read; `option_menu.c` locks the row |
| No bag | `battle_util.c: IsAllowedToUseBag` |
| Level cap | `caps.c: GetCurrentLevelCap` → `JadeTier_GetLevelCap`; Easy/Normal only with LEVEL CAP on (G24-c) |
| Shown to the player | `option_menu.c`, RUN page: locked DIFFICULTY and NUZLOCKE rows; A opens a dialogue box (tier description, or the Nuzlocke rules one per page; text from `JadeRun_BuildSettingMessage`) |
