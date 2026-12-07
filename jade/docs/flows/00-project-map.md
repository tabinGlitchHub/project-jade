# 00 Project map

Goals by status. Arrows mean "depends on / builds on". Details: [ROADMAP.md](../ROADMAP.md).
Priority: G8 followers first, then the rest, with G9 at medium.

```mermaid
flowchart LR
    G0["G0 Setup<br/>WSL build, jade.py, tests"]
    D["Decisions D1–D6, Q1–Q3<br/>Gen 1–3 pool, GEN_3 learnsets,<br/>modern moves + Fairy"]
    G8["G8 Following Pokémon<br/>OW_FOLLOWERS_ENABLED"]
    G9["G9 Visible encounters only<br/>WE_OW_ENCOUNTERS, no random"]
    G4["G4 Reusable TMs<br/>I_REUSABLE_TMS"]
    G6a["G6 Fairy pass<br/>28 moves, 18 learnsets"]
    G6b["G6 Movepool changes<br/>from user's lists"]
    G1["G1 Instant text +<br/>anim speed x1/x2/x4/x8"]
    G5["G5 Difficulty tiers<br/>Easy/Normal/Hard/Radical<br/>+ new-game settings menu"]
    G5b["G5b Nuzlocke + lost runs<br/>+ Littleroot park"]
    G2["G2 PSS move rework<br/>gyms → E4 → rivals → routes"]
    G3["G3 Availability<br/>all 430 species obtainable"]
    G7["G7 Custom trainers<br/>sprites + teams"]
    CHK["In-game check<br/>by the user in mGBA"]

    G0 --> D
    D --> G8 & G9 & G4 & G6a
    G8 & G9 & G4 --> CHK
    D --> G6b
    G6a --> G2
    G6b --> G2
    G0 --> G1
    G0 --> G5 --> G5b
    G2 -->|"Hard/Radical teams<br/>start from fixed Normal"| G5
    D --> G3
    G9 --> G3
    G0 --> G7

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class G0,D,G8,G9,G4,G6a done
    class G6b,G1,G5,G2,G3,G7 todo
    class G5b todo
    class CHK risk
```

| Node | Status (2026-12-07) |
|---|---|
| G8, G9, G4 | Built and tests pass. Waiting on the user's in-game check. |
| G5b | All rules agreed, ready to build after G5's settings menu. Design: [design/NUZLOCKE.md](../design/NUZLOCKE.md). Flows: [20-run-lifecycle.md](20-run-lifecycle.md), [21-nuzlocke-battle.md](21-nuzlocke-battle.md). |
| G1 | Next to build. Fits in the spare save option bits, so no save-layout change. |
