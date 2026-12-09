# 00 Project map

Goals by status. Arrows mean "depends on / builds on". Details: [ROADMAP.md](../ROADMAP.md).
Priority: G8 followers first, then the rest, with G9 at medium.

```mermaid
flowchart LR
    G0["G0 Setup<br/>WSL build, jade.py, tests"]
    D["Decisions D1–D6, Q1–Q3<br/>Gen 1–3 pool, ORAS learnsets,<br/>modern moves + Fairy"]
    G8["G8 Following Pokémon<br/>OW_FOLLOWERS_ENABLED"]
    G9["G9 Visible encounters only<br/>WE_OW_ENCOUNTERS, no random<br/>shinies 1/2048, sparkle, stay (S-1–S-3)"]
    G4["G4 Reusable TMs<br/>I_REUSABLE_TMS"]
    G6a["G6 ORAS level-up learnsets<br/>GEN_6, trainer moves frozen"]
    G6b["G6 Movepool changes<br/>from user's lists"]
    G1["G1 Instant text +<br/>anim speed x1/x2/x4/x8"]
    G5["G5 Difficulty tiers<br/>Easy/Normal/Hard/Radical<br/>+ new-game settings screen"]
    G5b["G5b Nuzlocke + lost runs<br/>+ Littleroot park"]
    G2["G2 PSS move rework<br/>gyms → E4 → rivals → routes<br/>batch 1 done, rest paused"]
    G3["G3 Availability<br/>all 430 species obtainable"]
    G7["G7 Custom trainers<br/>sprites + teams"]
    G10["G10 Side stories<br/>rogue Zorua part 1 built (G10-a)"]
    CHK["In-game check<br/>by the user in mGBA"]

    G0 --> D
    D --> G8 & G9 & G4 & G6a
    G9 & G4 --> CHK
    D --> G6b
    G6a --> G2
    G6b --> G2
    G0 --> G1
    G0 --> G5 --> G5b
    G2 -->|"Hard/Radical teams<br/>start from fixed Normal"| G5
    D --> G3
    G9 --> G3
    G0 --> G7
    G3 --> G10

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class G0,D,G8,G9,G4,G6a done
    class G6b,G2,G7 todo
    class G10 todo
    class G3 done
    class G5 done
    class G1 done
    class G5b done
    class CHK risk
```

| Node | Status (2026-12-07) |
|---|---|
| G8 | Done, checked in game 2026-12-08 (following works). |
| G3 | Built (in-game checks pending): `jade.py avail` reaches 430 of 430. Decisions G3-a to G3-j. Built: placement page (`jade.py placer` → `jade/input/placements.json`; refuses saves from a stale tab), apply step (`jade.py placements apply` generates wild_encounters.json, the placed statics and their flags; static rules G3-h), the Magnezone at New Mauville's generator, the Route 113 Cubone, post-game NPCs giving the four island tickets, evolution items in Slateport market and the Lilycove Department Store, Twin Beam for Girafarig, the placer's item mode (item balls and hidden items), and every evolution item twice in the world (39 item balls, 12 NPC gifts in `jade_gifts.inc`, G3-j). Next: in-game check of the gifts; Prism Scale side quest; the user's own items, statics and story. |
| G10 | Rogue Zorua arc part 1 (G10-a) built 2026-12-09, awaiting a playtest: a Zorua posing as Mew takes the TM case on Route 102 (the TM pocket is hidden), shows up in Petalburg after Scott and at the Woods' west door, battles at 38,35 (no catch or run; HP stops at 10%, then it flees; the area's Nuzlocke encounter stays) and gives the case back. Part 2 (more encounters, the catch at Victory Road) to be written. Capacity: about 21 more arcs (one story var each). |
| G9, G4 | Built and tests pass. Waiting on the user's in-game check. G9 shinies (2026-12-08, S-1 to S-3): 1 in 2,048, sparkle and sound on appearing, never despawn while the player stays on their map, gone after their battle or when leaving the map. |
| G5 | Done, checked in game 2026-12-08: settings screen, tier boosts, AI, Set style, no bag, level caps (G5-a to G5-g). Options shows the run's tier and Nuzlocke read-only; A explains them in a dialogue box (to check). Flow: [40-difficulty-tiers.md](40-difficulty-tiers.md). |
| G5b | Built 2026-12-08: battle rules (deaths, release, catch log, nicknames, area rule, dupes, shinies), losing a run (park list, saves, next run's settings, run reset; the next run starts in Littleroot, intro done; playtested), the starter slot fix and the Littleroot park (placeholder map behind a gatehouse in Littleroot, its Pokémon appearing in the grass like overworld encounters from the whole park list, Safari battle with Ball / Run, Park Ball; park Pokémon keep the nature, IVs and shininess they had, N-10). Next: the user's park playtest, then the user redraws the map ([PARK_MAP.md](../PARK_MAP.md)). Design: [design/NUZLOCKE.md](../design/NUZLOCKE.md). Flows: [20-run-lifecycle.md](20-run-lifecycle.md), [21-nuzlocke-battle.md](21-nuzlocke-battle.md). |
| G1 | Done. Instant text, Battle Scene x1/x2/x4/x8 (OFF = x8); checked in game 2026-12-07. |
| G6a | ORAS (`GEN_6`) level-up learnsets replace Emerald's and the Fairy pass (D6). Trainers that used default moves now list their Emerald moves, so Normal is unchanged. |
| G2 | Batch 1 (first gyms, Elite Four, Wallace) applied: 4 moves changed. Batch 2 analysed; paused until the mechanics are in place (G2-b). |
