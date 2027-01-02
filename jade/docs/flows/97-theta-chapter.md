# 97 The Theta chapter (built: T0-T12)

Decision G10-k in [ROADMAP.md](../ROADMAP.md). The storyboard is the user's (2026-12-24). The plan, open questions
O1–O20 (most answered 2026-12-24), build chunks T0–T12 and art register A1–A20 are in [THETA_CHAPTER.md](../design/THETA_CHAPTER.md). Quest
blocks: [QUEST_DRAFTS.md §5](../design/QUEST_DRAFTS.md). **T0–T5, T5b, T9 and T10 are built** (T5 and T5b 2026-12-25: Rayquaza joins and takes off into the meteor run, `--ride`; a stand-in brings the player back to the summit until T7) (2026-12-24: foundations, Meteor Falls `--cozmo`, the Space Center hand-over `--spacecenter`, the briefing `--briefing`, Zinnia on Sky Pillar `--zinnia`, the roar and quest 4's Rayquaza `--roar`, Birth Island's gate); **T5b, the meteor run, built 2026-12-25** (`--meteorrun`; T5's take-off calls it); T5 and T5b playtested OK; **T6, the space cutscene, built 2026-12-25** (draft B from the user's Mega art, `--space`; the take-off runs the meteor run and then it); **T7, the Theta-Deoxys battle, built 2026-12-25** (`--theta`; a loss replays the cutscene, a Nuzlocke loss whites out; a suited back pic and Space Terrain, a reusable rule set for space battles); **T8, the way home, built 2026-12-25** (`--home`; story pages on black, then the summit scene). T11 (the quest entries QUEST_JADE_THETA_1-4, G19-g) and T12 (Mega Stones placed by the user, G3-l, and the 14 Mega Stone quests, G19-j) are built too. Story var: `VAR_JADE_THETA`
(stage names in THETA_CHAPTER §6).

## A. The story, quest by quest

```mermaid
flowchart TD
    HOF["Hall of Fame (becoming champion)<br/>+ about 300 steps"] --> CALL1["Prof. Cozmo calls (PokéNav):<br/>meteorites keep falling; come to METEOR FALLS<br/>QUEST_JADE_THETA_1 'Falling stars'"]
    CALL1 --> MF["Meteor Falls 1F: Cozmo and his wife collect samples (O12)<br/>one last sample, deep inside"]
    MF --> DEN["B1F 2R: the Shelgon's den (a strong static)<br/>defeat or catch it -> METEOR SAMPLE"]
    DEN -->|"white out"| DEN
    DEN --> BACK["back to Cozmo: 'take it to the SPACE CENTER'<br/>QUEST_JADE_THETA_2 'Written in the stars'"]
    BACK --> SC1["Mossdeep Space Center 2F (O1): the Director takes the sample (O4)"]
    SC1 --> WAIT["the player is free: 500 steps<br/>(VAR_JADE_THETA_STEPS, like vanilla's Wally call)"]
    WAIT --> CALL2["the Space Center calls: come back right now"]
    CALL2 --> BRIEF["the briefing: an alien virus; a huge meteor with the same signature;<br/>rockets? 'no ordinary meteor': a scientist drops the disguise -> ZINNIA<br/>of the Draconids, keeper of the dragon guardians; 'meet me at SKY PILLAR'<br/>she storms off; the SPACE SUIT<br/>QUEST_JADE_THETA_3 'The Dragon Lord'"]
    BRIEF --> SP["Sky Pillar summit: Rayquaza awake, recovering<br/>Zinnia's story: keepers ride to their doom (Aster, O15)<br/>Rayquaza roars and chooses the player; Zorua's trust"]
    SP --> ZB{"battle Zinnia (all Dragons)<br/>Normal 5, Hard/Radical 6 + Mega Dragonite"}
    ZB -->|"lose: nothing changes,<br/>the scene plays again"| SP
    ZB -->|"win"| KEY["Zinnia gives a MEGA RING:<br/>Mega Evolution open from now on<br/>she heals the party"]
    KEY --> JOIN["Rayquaza joins as the lead (Lv70: Dragon Ascent,<br/>Dragon Dance, Dragon Rush, Extreme Speed)<br/>full party: one Pokémon to the PC, where it stays<br/>the ride up"]
    JOIN --> RUN["the meteor run (the same on every tier):<br/>fly north, dodge meteors or boost through with A<br/>until the great meteor; HP 200 Normal / 150 Hard / 130 Radical<br/>(10/20/30 a hit); 0 HP: start over, Nuggets lost;<br/>rush-broken meteors may drop Nuggets (5% gold: 10 Big Nuggets)<br/>Radical: the HP lost carries to Theta-Deoxys"]
    RUN --> SPACE["space: camera pans to the meteor; the player floats in the suit<br/>Rayquaza alone: Dragon Ascent through it, it shatters<br/>Rayquaza comes back as MEGA RAYQUAZA; Theta-Deoxys emerges"]
    SPACE --> TB{"Theta-Deoxys Lv70 (Normal): Psycho Boost, Cosmic Power,<br/>Recover, Giga Impact; totem aura: +1 Atk/Def/Spe/SpA/SpD (G10-l)<br/>HP floor 1%, no running<br/>any ball catches at 1%; no balls -> a Cherish Ball"}
    TB -->|"lost"| PROVEN["no white-out: the party is healed,<br/>back to the start of the space scene"]
    PROVEN --> SPACE
    TB -->|"caught"| HOME["black flash, back on the summit<br/>Zinnia's happy tears; 'challenge it someday'<br/>Rayquaza flies off to clear the debris; Rayquaza leaves the party<br/>the Space Center calls to thank you<br/>a MASTER BALL with a wink; Zinnia leaves (O14)"]
    HOME --> KG{"Kyogre and Groudon both caught?<br/>Nuzlocke: defeated counts<br/>normal run: a defeated one returns after 500 steps"}
    KG -->|"yes (now or later)"| ROAR["'A distant roar in the sky calls you...'<br/>QUEST_JADE_THETA_4"]
    ROAR --> RQ["Rayquaza on the summit: the vanilla static, under N-11<br/>a defeat: back after 500 steps"]
    RQ --> BI["Rayquaza caught: Birth Island's Deoxys appears<br/>(no rune, 3 random IVs of 31)"]
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    class JOIN,SPACE,TB,HOME,RUN,PROVEN done
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class HOF,CALL1,MF,DEN,BACK,SC1,WAIT,CALL2,BRIEF,SP,ZB,KEY,KG,ROAR,RQ,BI done
```

## B. Build order (each chunk: build, check, its own `play` boot, playtest)

```mermaid
flowchart LR
    T0["T0 foundations<br/>vars, jade_theta.c/.inc/.h,<br/>step-call hook, METEOR SAMPLE,<br/>SPACE SUIT (icons A4, A5)"] --> T1["T1 Cozmo's call<br/>+ Meteor Falls<br/>--cozmo"]
    T1 --> T2["T2 Space Center<br/>hand-over, 500 steps<br/>--spacecenter"]
    T2 --> T3["T3 briefing,<br/>Zinnia's reveal<br/>--briefing"]
    T3 --> T4["T4 Sky Pillar,<br/>Zinnia's battle<br/>(A2 sprite, A3 class)<br/>--zinnia"]
    T4 --> T5["T5 Rayquaza joins,<br/>the ride (A7)<br/>--ride"]
    T5 --> T5b["T5b the meteor run<br/>(A18-A20)<br/>--meteorrun"]
    T5b --> T6["T6 the space cutscene (draft B):<br/>Mega Evolution, Dragon Ascent,<br/>face to face, user's Mega art<br/>--space"]
    T6 --> T7["T7 Theta battle:<br/>Mega partner, 1% floor,<br/>Space Terrain, catch prompt,<br/>catch, Cherish Ball<br/>--theta"]
    T7 --> T8["T8 home: story pages<br/>(Mega shards over Hoenn),<br/>Master Ball<br/>--home"]
    T8 --> T9["T9 a distant roar<br/>--roar"]
    T9 --> T10["T10 Birth Island<br/>and the rune (O13)"]
    T10 --> T11["T11 quest entries<br/>(after the quest engine)"]
    T11 --> T12["T12 Mega Stones placed<br/>by the user"]
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class T0,T1,T2,T3,T4,T5,T5b,T6,T7,T8,T9,T10,T11,T12 done
```

## C. After the chapter: the simulation chamber (G34, built 2026-12-31, not playtested)

```mermaid
flowchart TD
    DONE["VAR_JADE_THETA >= JADE_THETA_DONE"] --> DOOR["Space Center 1F: a doorway in the top wall (x 4-6),<br/>a scientist in front of it"]
    DONE --> THANK{"first time in from outside?<br/>(FLAG_JADE_SIM_THANKED)"}
    THANK -->|"yes"| SC["he walks to the doormat: thanks, tells of the chamber<br/>and the candidates, walks back"]
    DOOR --> TALK["talk to him: go in? (3 in a row, no healing, Lv50)"]
    TALK -->|"fewer than 3 (eggs don't count)"| NO["come back with three"]
    TALK -->|"yes"| PICK["party saved and healed; choose 3<br/>(cancel: the party back as it was)"]
    PICK --> PREP["JadeSim_Prepare: the party is the three, over Lv50 -> 50, healed;<br/>no white-out; he steps aside, the player goes in"]
    PREP --> ROOM["the chamber (white room, the space backdrop's paint):<br/>three of the five candidates at random"]
    ROOM --> R["walk in; a candidate in a corner: '!', a line, the battle<br/>in space: Space Terrain, Lv50 foes, no experience"]
    R -->|"won, more left"| NEXT["fade: the next candidate in the other corner"] --> R
    R -->|"lost"| END["SIMULATION ENDED"]
    R -->|"all three"| WIN["SIMULATION COMPLETE: a space item<br/>(¥5000 came with each win)"]
    END & WIN --> BACK["JadeSim_Restore: the whole party as it was; back on 1F at the door"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class DONE,DOOR,THANK,SC,TALK,NO,PICK,PREP,ROOM,R,NEXT,END,WIN,BACK done
```

- One locked script from the door to the way back: the game can't be saved while the party is only the three.
- `JadeSim_IsActive()` (on the chamber map) gives the space backdrop (`BattleSetup_GetEnvironmentId`), pins the candidates
  to Lv50 after the tier boost (`trainer_util.c`), stops experience (`BattleTypeAllowsExp`) and keeps the journey record out.
- Candidates: `TRAINER_JADE_SIM_ORION`..`NOVA` (872-876), two Pokémon each built on Space Terrain's rules (ROADMAP goal 34).
- The room (user, second draft): top-down, the Space Center's floor tiles and doormat, a black border, a purple wall of
  space seen at a steep angle. Battles use the space backdrop, now the user's image with more of the Earth, as it is (no streaks above the bar).
- Art: room `jade/art/drafts/sim_chamber/make_chamber.py` (preview/export), overworld `jade/art/drafts/space/candidate.py`
  (suit.py's suit, black visor), battle `candidate_pic.py` (the user's astronaut, 64x64, 16 colours).

