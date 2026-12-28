# 85 Quests

G19-a (the engine and the log) and G19-i (the user's own first quests). **Built 2026-12-27, not playtested by the user.**
Written on the quest page (`jade.py quests` → `jade/input/quests.json`); `jade.py quests apply` (`jade/tools/quest_apply.py`)
writes `include/constants/jade_quests.h` (QUEST_* = the quest's place in the file, kept in `jade/data/quest_ids.json`:
reordering is refused, since the number is the save slot) and `src/data/jade_quests.h` (the conditions compiled).
Engine `src/jade_quests.c`, log `src/jade_quest_log.c`, the user's quests' people `src/jade_quest_npcs.c`.
Tests `test/jade_quests.c`, `test/jade_quest_npcs.c`. Try it: `play --quests` (pop-ups, PokéNav QUESTS, the log),
`play --karp`, `play --daycare`. Captures: `shot quests jade/tools/shot/quests.txt`, `shot karp jade/tools/shot/karp.txt`,
`shot daycare jade/tools/shot/daycare.txt`.

## The engine

```mermaid
flowchart TD
    JSON["jade/input/quests.json<br/>(the quest page)"] --> APPLY["jade.py quests apply<br/>src/data/jade_quests.h"]
    APPLY --> EVAL
    HOOKS["4 quests per frame on the map (all of them in about 18 frames),<br/>or all at once after a script ends or a quest changes (DoCB1_Overworld)"] --> EVAL{"each quest"}
    EVAL -->|"not taken, unlocked"| GIVER{"giver?"}
    GIVER -->|"none (Main chapters)"| TAKE["taken: NEW QUEST pop-up"]
    GIVER -->|"an NPC"| TALK{"a talk with it ended?"}
    TALK -->|"its last stage already done"| UNLOGGED["done, never shown (DONE_UNLOGGED)"]
    TALK -->|"open"| TAKE
    GIVER -->|"a script"| SCRIPT["quest_start / quest_setstage<br/>/ quest_complete in a script"] --> TAKE
    TAKE --> STAGE["stage n: its success conditions<br/>(flags, vars, badges, items, steps since the stage...)"]
    STAGE -->|"all/any met"| NEXT["next stage: objective pop-up"] --> STAGE
    STAGE -->|"fail conditions met"| FAIL["restart the stage or quest, or failed;<br/>QUEST FAILED pop-up"]
    NEXT -->|"last stage done"| DONE["QUEST / REQUEST COMPLETE pop-up<br/>repeatable: again after its cooldown days"]
    POP["pop-ups only once the player has the PokéNav,<br/>after the map name, hidden while a script runs"]
    LOG["PokéNav > QUESTS: MAIN / SIDE / REQUESTS tabs (L/R),<br/>A: the quest's page, START: track it"] --> TRACK["the tracked objective in the start menu's bottom bar"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class JSON,APPLY,HOOKS,EVAL,GIVER,TAKE,TALK,UNLOGGED,SCRIPT,STAGE,NEXT,FAIL,DONE,POP,LOG,TRACK done
```

- **Save** (said to the user): `struct JadeQuestSave` (252 B) appended to SaveBlock1: a state byte per quest (status, stage),
  unseen bits, the tracked quest, a step counter and 8 timers. Room for 192 quests. A save from before it loads all
  zero; the first update then catches the quests up **silently** (no pop-ups for what was done long ago).
- **Script commands** (`asm/macros/event.inc`): `quest_start`, `quest_advance`, `quest_setstage`, `quest_complete`,
  `quest_fail`, `quest_getstate` and `quest_getstage` (into VAR_RESULT; `QUEST_STATE_*`). Rewards are given by the
  quest's own script; the log only lists them.
- **Conditions the engine can't test** (a talk, an "other" note it doesn't know) compile to "a script finishes it";
  `quests check` lists them. Vanilla chores (G19-g) only read the flags vanilla scripts already set.

## The user's quests (G19-i)

```mermaid
flowchart TD
    K0["Dewford, top of the channel: a fisherman (10,0)<br/>and his L Magikarp beside him (jade_size.c)"] --> K1["talk: show me a bigger MAGIKARP<br/>(taken when the talk ends: a Request)"]
    K1 --> K2{"shown (party or PC)"}
    K2 -->|"not Magikarp / S, M / L"| K1
    K2 -->|"XL, reward not given"| K3["Gyaradosite, or 10 Rage Candy Bars if the player<br/>has one (bag, PC, held); REQUEST COMPLETE"]
    K2 -->|"XL again"| K1
    K2 -->|"shiny XL"| K3 --> K4["surprise: his shiny Feebas for it?<br/>(Modest, XL, INGAME_TRADE_JADE_FEEBAS)"]
    K4 -->|"no"| K1
    K4 -->|"yes: trade scene"| K5["FLAG_JADE_KARP_TRADED: he talks of retiring"]

    D0["4 badges + a Pokémon left at the Day-Care once<br/>(FLAG_JADE_DAYCARE_DEPOSITED)"] --> D1["200 steps (VAR_JADE_HOT_DELIVERY_STEPS)"]
    D1 --> D2["Route 117: the Day-Care man waits outside the fence (47,6)<br/>asks for a Pokémon with MAGMA ARMOR or FLAME BODY"]
    D2 --> D3{"one in the party, not the last fighter?"}
    D3 -->|"no / declined"| D2
    D3 -->|"yes, confirmed"| D4["he keeps it (its item back to the bag),<br/>gives the INCUBATOR (key item 930)"]
    D4 --> D5["Incubator in the bag: party eggs hatch as with Flame Body"]
    D4 --> D6["his incubator: 4 eggs (end of PokemonStorage)<br/>the player's, or the egg the Day-Care found"]
    D6 --> D7["they hatch as the player walks, at the Incubator's speed;<br/>he waits outside the fence when one has"]
    D7 --> D8["1000 each to take it home: the hatching scene;<br/>an egg not hatched yet: its share of the warming done,<br/>of 1000, rounded up to 50 (0 if none), asked egg by egg"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class K0,K1,K2,K3,K4,K5,D0,D1,D2,D3,D4,D5,D6,D7,D8 done
```

- **Save** (said to the user): `struct JadeIncubator` (328 B, 4 eggs and the cycles each had when left) appended to PokemonStorage, whose sectors had
  1568 B free; old saves load it empty. Two hand-given extra flags at the top of the G3-l range (0xB5F, 0xB5E;
  `placements apply` skips any number defined by hand) and VAR 0x40FA.
- Claude's choices (open to change): the fisherman judges the stored size, also with POKéMON SIZES off; "bigger than
  his" means XL; the shown Magikarp can come from the PC; the reward needs bag room, else the quest stays open; the
  Feebas trade can be offered again after a "no". The Day-Care man won't take the party's only Pokémon that can
  battle; he returns its held item; an egg the Day-Care found goes into the incubator when the player says no to it,
  or has no room; the hatched Pokémon is met on Route 117 (the hatching scene's map); Steam Engine doesn't count.

## Mega Stone quests (G19-j)

```mermaid
flowchart TD
    Z["Sky Pillar: Zinnia beaten, gives the MEGA RING"] --> Z1["JadeStatics_EventScript_OnMegaRing:<br/>the 28 placed stones appear (twinkle objects)"]
    Z --> Z2["JadeQuest_UpdateSilently: 14 Side quests taken,<br/>one line: leads were added to the QUESTS log"]
    Z2 --> S["8 survey quests: Mt. Pyre, Storm Chaser, Safari,<br/>Deep Sea, New Mauville, Fortree, Sandstorm, Sootopolis"]
    S --> S1["a stage per stone: done when it is owned<br/>(bag, PC or held: hasItem where anywhere)"]
    Z2 --> G["6 giver quests: League traveller, Birch, Steven,<br/>Meteor Falls elder, Cozmo, Mr. Stone"]
    G --> G1["stage 1: talk to him with the ring:<br/>he explains, FLAG_JADE_MEGA_MET_* set"]
    G1 --> G2{"his Pokémon in the party,<br/>stone not owned yet?"}
    G2 -->|"yes"| G3["he gives each such stone (sJadeMegaGifts)"]
    G2 -->|"no"| G4["existing givers: their usual talk;<br/>new NPCs: who to bring"]
    G3 --> G5["stage 2 done when all his stones are owned"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class Z,Z1,Z2,S,S1,G,G1,G2,G3,G4,G5 done
```

- 53 Mega Stones are in the game: Gyaradosite (the Magikarp fisherman) and Gardevoirite (mail) were already given; the
  givers hand out 23, the map holds 28 (placements.json, notes "Mega Stone (G19-j): <quest>"). Rayquaza needs none.
- Givers and their stones: the traveller (hiker, League 1F 14,8): Venusaurite, Charizardite X and Y, Blastoisinite,
  Meganiumite, Feraligite; Prof. Birch: Sceptilite, Blazikenite, Swampertite; Steven (after his Meteor Falls battle):
  Metagrossite, Aggronite, Steelixite, Mawilite, Sablenite, Scizorite; the elder (Meteor Falls 1F 24,17):
  Salamencite, Altarianite, Dragoninite; Cozmo: Clefablite; Mr. Stone: Latiasite and Latiosite (either Lati),
  Mewtwonite X and Y.
- Claude's choices (open to change): every stone twinkles (user's choice) and none is hidden; spots are on walkable
  open ground off chokepoints and 2+ tiles from objects; Birch, Cozmo and Mr. Stone take the talk only when they have
  something to say about the stones; Steven talks after his battle line.
- Save: six hand-given extra flags (0xB58–0xB5D), nothing else.

## Legendary quests (G19-k): drafted, waiting on two mechanics

Not built. The drafts are in [design/QUEST_DRAFTS.md](../design/QUEST_DRAFTS.md) §7.

```mermaid
flowchart TD
    B2["B2: area F's hidden island (G25-h)"] --> R0["third of Regirock, Regice, Registeel caught"]
    R0 --> RA["7a Atlas' Lair: land on the island,<br/>the rock opens, braille wall"]
    RA --> RP{"party: 3 Regis + 3 fainted<br/>(Nuzlocke: 3 Regis, 3 empty slots)"}
    RP -->|"yes"| RG["Regigigas appears, Lv70"]
    RA --> RB["7b The Forgotten Regis (side braille wall):<br/>Route 134 cave, open only in a thunderstorm"]
    RB --> RE["Regieleki and Regidrago, Lv70"]
    B1["B1: soaring encounters"] --> C0["first Hall of Fame"]
    C0 --> BC["7c Wings of the Seasons (visible):<br/>Articuno winter, Moltres summer, Zapdos autumn,<br/>each circles its landmark on the soaring map"]
    BC --> L0["all three Kanto birds caught"]
    L0 --> LU["7d The Guardian of the Seas:<br/>a shadow under Sootopolis, Lugia in a trench, Lv70"]

    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    class B2,R0,RA,RP,RG,RB,RE,B1,C0,BC,L0,LU todo
```

## Rogue reports that repeat (G19-l): built 2026-12-28, not playtested

Drafts: [design/QUEST_DRAFTS.md](../design/QUEST_DRAFTS.md) §8. Engine: `src/jade_rogue_reports.c` (KNOWLEDGE "Rogue reports
that repeat"), boot `play --rogues`. The Thousand-Year Tree isn't built, so the reports start as soon as the title is held.

```mermaid
flowchart TD
    T["champion title held"] --> SL{"fewer than 2 reports open?"}
    SL -->|"yes, 500-1,000 steps later"| PICK["Birch calls: a spot of 9 (not one already open),<br/>then 1 of its 10 rogues (tier I 1 in 10)"]
    PICK --> MAP["rogue stands on one of the spot's spawn tiles"]
    MAP --> BAT{"battle: totem aura and boosts by tier"}
    BAT -->|"defeated or caught"| REW["drops: Exp. Candies, an item, mints (tier III up);<br/>Birch's call: money; x difficulty"]
    BAT -->|"ran or whited out"| MAP
    REW --> SL

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class T,SL,PICK,MAP,BAT,REW done
```
