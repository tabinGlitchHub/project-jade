# 85 Quests

G19-a (the engine and the log) and G19-i (the user's own first quests). **Built 2026-12-27, not playtested by the user.**
Written on the quest page (`jade.py quests` → `jade/input/quests.json`); `jade.py quests apply` (`jade/tools/quest_apply.py`)
writes `include/constants/jade_quests.h` (QUEST_* = the quest's place in the file, kept in `jade/data/quest_ids.json`:
reordering is refused, since the number is the save slot) and `src/data/jade_quests.h` (the conditions compiled).
Engine `src/jade_quests.c`, log `src/pokenav_quests.c` (a PokéNav page, G19-o), the user's quests' people `src/jade_quest_npcs.c`.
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
    LOG["PokéNav > QUESTS, a page like MATCH CALL in jade (G19-o):<br/>MAIN / SIDE / REQUESTS tabs (L/R),<br/>A: the quest's page, START: track it"] --> TRACK["the tracked objective in the start menu's bottom bar"]
    TRACK --> MAPFLAG["a blinking flag on its stage's place in the town, fly and PokéNav maps;<br/>the PokéNav box shows the objective there (G19-p)"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class JSON,APPLY,HOOKS,EVAL,GIVER,TAKE,TALK,UNLOGGED,SCRIPT,STAGE,NEXT,FAIL,DONE,POP,LOG,TRACK,MAPFLAG done
```

- **Save** (said to the user): `struct JadeQuestSave` (252 B) appended to SaveBlock1: a state byte per quest (status, stage),
  unseen bits, the tracked quest, a step counter and 8 timers. Room for 192 quests. A save from before it loads all
  zero; the first update then catches the quests up **silently** (no pop-ups for what was done long ago).
- **The map flag** (G19-p): `quest_apply.py` gives each stage the map section of its first map pointer (`MAPSEC_NONE` without one); `JadeQuests_GetTrackedMapSec()` reads it for the tracked quest. `CreateRegionMapQuestFlag()` (`src/region_map.c`, after the player icon) puts a blinking pennant on the section's middle square in the fly map, the town map (`field_region_map.c`) and the PokéNav map (`pokenav_region_map.c`, which also prints the objective in its info box). Captures: `shot quests jade/tools/shot/quest_flag.txt`, `quest_flag_info.txt`, `quest_flag_fly.txt`.
- **The log page** (G19-o, `src/pokenav_quests.c`): menu id `POKENAV_QUESTS`, header `POKENAV_GFX_QUESTS_MENU` (kept
  after the other headers so their numbers stay), help bar texts `HELPBAR_QUESTS_*`. Graphics from
  `jade/tools/quests_pokenav_gfx.py` (Match Call's frame and list in jade, the header's letters from the other headers).
  The list is the PokéNav's own (`CreatePokenavList`: an item is a quest id); the flag and dot are drawn by its icon
  function; a quest's page and an empty tab's message are a window on BG1 over the list. Capture:
  `shot quests jade/tools/shot/quests_page.txt`.
- **Dots after QUESTS** (fixed 2026-12-28): the old log left the PokéNav and came back; `InitWindows` then left BG1's
  window buffer NULL, and `AddWindow` gave BG1 an empty tilemap. `SetWindowBgTilemapBufferOwnedElsewhere` (`src/window.c`)
  keeps a screen's own buffer; the main menu's description window and the quest page call it.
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

## Legendary quests (G19-k): all four built

The drafts are in [design/QUEST_DRAFTS.md](../design/QUEST_DRAFTS.md) §7. **7a Atlas' Lair is built** (2026-12-28, not
playtested): the island and lair scenes by the soaring session (flow 60), the log entry `QUEST_REGIGIGAS` (id 91) here. It
starts the moment the third Regi is caught (`JQCHECK_THREE_REGIS`), then follows `FLAG_JADE_ATLAS_CAVE_OPEN`, the wall's
first reading (`AtlasLair_EventScript_QuestReadWall`), `FLAG_JADE_ATLAS_WALL_OPEN` and `FLAG_JADE_DEFEATED_REGIGIGAS`
(caught or defeated). Test in `test/jade_quests.c`; capture `jade.py shot lair jade/tools/shot/lair_gigas.txt`.
**7b The Forgotten Regis is built** (2026-12-29, not playtested): scenes by the soaring session (`src/jade_storm_cave.c`),
the log entry `QUEST_REGI_FORGOTTEN` (id 92): starts on `FLAG_JADE_HEARD_FORGOTTEN_REGIS` (the small braille plate),
stage 1 ends on `FLAG_JADE_STORM_CAVE_FOUND` (the lightning scene), stage 2 when the storm's hunt is over
(`JQCHECK_FORGOTTEN_REGIS`: both caught; in a Nuzlocke run caught or defeated). Capture `jade.py shot storm jade/tools/shot/storm_cave.txt`.
**7c Wings of the Seasons is built** (2026-12-29, not playtested): the birds in the air by the soaring session (G19-r,
flow 60), the log entry `QUEST_LEGEND_BIRDS` (id 93, visible): from the first Hall of Fame, one stage that ends on
`JQCHECK_THREE_BIRDS` (`JadeSoar_IsBirdDone` for all three: caught, or defeated in a Nuzlocke run; a Galarian Articuno
doesn't count). The three in the log: `jade.py shot quests jade/tools/shot/quests_legends.txt`.
**7d The Guardian of the Seas is built** (2026-12-29, not playtested): Lugia by the soaring session (G19-s,
`src/jade_lugia.c`), the log entry `QUEST_LUGIA` (id 94): starts on `FLAG_JADE_LUGIA_STIRRED` (the "Far below the waves..."
note on the first flight after the three birds), stage 1 on `FLAG_JADE_LUGIA_SHADOW_SEEN`, stage 2 on
`FLAG_JADE_DEFEATED_LUGIA` (caught or defeated, as Regigigas). Capture `jade.py shot lugia jade/tools/shot/lugia.txt`.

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
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class B2,R0,RA,RP,RG,RB,RE,B1,C0,BC,L0,LU done
```

## Rogue reports that repeat (G19-l): built 2026-12-28, not playtested

Drafts: [design/QUEST_DRAFTS.md](../design/QUEST_DRAFTS.md) §8. Engine: `src/jade_rogue_reports.c` (KNOWLEDGE "Rogue reports
that repeat"), boot `play --rogues`. The champion's first report is always The Thousand-Year Tree (below); while it runs, at
most one random report is open beside it.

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

## The rogue story trio (G19-f, G19-b, G19-e): built 2026-12-28, not playtested

Drafts: [design/QUEST_DRAFTS.md](../design/QUEST_DRAFTS.md) §3, §2, §1. Scripts `data/scripts/jade_rogue_story.inc` (Woods, Tree)
and `data/scripts/jade_absol_omen.inc` (Omen); the step triggers are in `JadeRogueReports_GetStepScript`. Boots `play --woods`,
`--tree`, `--omen`; captures `jade.py shot woods|tree|omen jade/tools/shot/<name>.txt`.

```mermaid
flowchart TD
    B4["badge 4, before badge 5"] -->|"500 steps"| VC["Birch's call: The Sleepless Woods"]
    VC --> V1["Route 104: the keeper and her sleepless Slakoth"]
    V1 --> V2["Petalburg Woods: the Vigoroth's uproar, crashes every 64 steps"]
    V2 --> V3["Rogue Vigoroth Lv30 at (42,18)"]
    V3 -->|"beaten or caught"| V4["Leftovers; Birch's thanks call 50 steps on"]

    CH["champion title"] -->|"300 steps, never inside Fortree's PC"| TC["Birch's call: The Thousand-Year Tree"]
    TC --> T1["Fortree PC: Chansey heals at the counter, Joy gone;<br/>the Gentleman points to Route 120"]
    T1 --> T2{"Route 120's forest edge: 2 Nuzleaf sentries.<br/>a Zorua in the party?"}
    T2 -->|"yes"| T3["Zorua turns into a Nuzleaf, the sentries hop off,<br/>it slips into the bush at the great tree's foot"]
    T2 -->|"no"| T3b["one sentry hops off, the younger runs into the bush"]
    T3 --> TB["the bush opens (stages 2-4): a door into the great tree"]
    T3b --> TB
    TB --> TR["inside (secret base tiles): the guide drops its illusion or hides;<br/>camera up the room: Joy asleep, Nuzleaf and Seedot on the walls,<br/>3 Nuzleaf before the Shiftry"]
    TR -->|"2 tiles from the gang"| TN["wild double battle: 2 Nuzleaf Lv54<br/>(stays a double, G28-k)"]
    TN -->|"won"| T4["two flee up the trunk, the third steps aside;<br/>Rogue Shiftry Lv60 leaps down (+SpA +SpD)"]
    T4 -->|"beaten or caught"| T5["Joy gets up; Leaf Stone from the Zorua or a Seedot;<br/>warp to Fortree PC: 3 Lum Berries, Chansey stays beside Joy"]
    TN -->|"whited out"| T6["Chansey heals; the bush stays open, the gang or the Shiftry waits"]
    T4 -->|"whited out"| T6
    T6 --> TR

    FV["Fortree, any time (not while the Tree runs)"] --> O1["the treehouse couple on the walkway:<br/>an Absol was seen, they go to drive it off"]
    O1 --> O2["Route 120: thunderstorm (weather tiles off);<br/>row 19: the Absol crosses the path"]
    O2 --> O3["meadow (rows 24-27): the player is walked beside the couple,<br/>the Absol roars, all three pushed back"]
    O3 --> O4["lightning on the tile the player left, a scorch (sprites)"]
    O4 --> O5["warp to the treehouse: Scope Lens"]
    O5 --> O6["the Absol waits at (2,28): Lv30, catchable,<br/>back each visit until caught (flag 0xB40)"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class B4,VC,V1,V2,V3,V4,CH,TC,T1,T2,T3,T3b,TB,TR,TN,T4,T5,T6,FV,O1,O2,O3,O4,O5,O6 done
```

## Story scenes in the log (G19-g): built 2026-12-28, not playtested

Zorua's meetings 2-8 and the Theta chapter were built before the quest log, so their scripts don't call `quest_*`. Their
entries (`QUEST_ZORUA_2`..`_8`, Side; `QUEST_JADE_THETA_1`..`_4`, Main, titled as in QUEST_DRAFTS §4/§5) only read the
story vars, `VAR_JADE_ROGUE_ZORUA` and `VAR_JADE_THETA`. Tests in `test/jade_quests.c`; capture `jade.py shot quests
jade/tools/shot/quests_story.txt`.

```mermaid
flowchart TD
    ZV["VAR_JADE_ROGUE_ZORUA"] --> Z2["2 The Kadabra's spoon: open from SPOON (5) until KADABRA (6)"]
    ZV --> ZD["3, 5, 6, 7: logged DONE as each scene sets its stage<br/>(NET 7, SHELLY 10, FAIR 11, STANDIN 12)"]
    ZV --> Z4{"4 The second COZMO (optional)"}
    Z4 -->|"var is VISION/STAR (8/9),<br/>or its Star Piece was taken"| Z4d["logged DONE"]
    Z4 -->|"skipped: NET straight to SHELLY"| Z4n["never shown"]
    ZV --> Z8["8 It chooses you: from WAITING (13), open only while<br/>Zorua waits by the PC; DONE at JOINED (14)"]
    TV["VAR_JADE_THETA"] --> T1q["1 Falling stars (1-4): meet Cozmo, the sample, bring it back"]
    T1q --> T2q["2 Written in the stars (4-7): the Director, wait for the call, the briefing"]
    T2q --> T3q["3 The Dragon Lord (7-9): Zinnia, then the ride and the meteor<br/>(one stage: the game has none between)"]
    T3q --> T4q["4 A distant roar (10-11): Rayquaza on the summit"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class Z2,ZD,Z4,Z4d,Z4n,Z8,T1q,T2q,T3q,T4q done
```

An existing save past these scenes gets their "QUEST COMPLETE" pop-ups once, at the next update (the catch-up is silent
only for saves from before the log).

## The quest givers' quests (G25-d, G25-e): built 2026-12-28, not playtested

The five people placed for quests (QUEST_DRAFTS §6) now give them. Scripts `data/scripts/jade_givers.inc`, code
`src/jade_givers.c` (the sketch check, a walk builder, two step triggers chained after the rogue reports'). Each quest
keeps its progress in its stage; flags `0xB3F`-`0xB38` hold what a stage can't. Boot `play --givers`; captures
`jade.py shot givers jade/tools/shot/givers_hiding.txt` (also `_sketch`, `_openball`, `_openball_home`, `_bottles`, `_wave`).
Tests in `test/jade_quests.c`.

```mermaid
flowchart TD
    H0["Still hiding: the boy on Route 101 (after the first Pokémon)"] --> H1["Oldale: his friend forgot the game, runs off"]
    H1 --> H2["back within 3 tiles of the boy: FOUND YOU!<br/>Smoke Ball, both leave"]
    S0["The pond sketchbook (Request): the girl at Route 102's pond"] --> S1["show today's page's Pokémon, any of its family, not an Egg<br/>one page a day (daily flag): Net Ball / Dive Ball"]
    S1 --> S2["page 12 (LUVDISC, needs a free party slot): SMEARGLE Egg"]
    O0["The ball that wouldn't close: Rustboro engineer (badge 1)"] --> O1["three pebbles on Route 116"]
    O1 --> O2{"the old Nosepass by its ball"}
    O2 -->|"take it home"| O3["it waits in the engineer's house"]
    O2 -->|"let it choose"| O4["Nosepass Lv18 joins, Hard Stone<br/>(a gift: Nuzlocke rule P-2)"]
    O3 --> O5["engineer: the stones are rough;<br/>from the 5th Badge a polished Fire, Water or Thunder Stone (G3-m)"]
    O4 --> O5
    B0["Letters in bottles: old woman, Slateport"] --> B1["bottles on Dewford, Route 109, Route 104 (Letters No. 1-3)"]
    B1 --> B2["read in order: Mystic Water; her brother in Pacifidlog"]
    B2 --> B3["he writes back (Letter No. 5): 3 Rare Candies"]
    W0["The wave that went back: the hermit (Route 118's hidden channel)"] --> W1["the islet at night: a Wailord swims against the tide, dives"]
    W1 --> W2["the hidden channel: a Wailmer stuck in rocks; Strength (inherent) frees it"]
    W2 --> W3["hermit: Splash Plate. After that, a Big Pearl on the islet at night"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class H0,H1,H2,S0,S1,S2,O0,O1,O2,O3,O4,O5,B0,B1,B2,B3,W0,W1,W2,W3 done
```

## The Weather Tail (G19-n): built 2026-12-28, not playtested

Treecko Village's story. Text and design: [design/TREECKO_VILLAGE.md](../design/TREECKO_VILLAGE.md). Scripts
`data/scripts/jade_weather_tail.inc`, code `src/jade_weather_tail.c`, stage `VAR_JADE_WEATHER_TAIL`. Boot `play --weathertail`;
captures `jade.py shot weathertail jade/tools/shot/tail_a.txt` (to `tail_f.txt`).

```mermaid
flowchart TD
    W0["Weather Institute freed, first walk up to the village square"] --> W1["the old Treecko's tail says rain, all run, the sun shines,<br/>then it pours; the grandchild takes you to its house"]
    W1 --> W2["elder's house: three signs<br/>up = sun, around the feet = rain, wrapped tight = snow"]
    W2 --> W3["jungle north, either order"]
    W3 --> W3a["west clearing: it snows on a Shroomish. answer SUN"]
    W3 --> W3b["pool: harsh sun on a Lotad. answer RAIN"]
    W3a --> W4["both done: fog further south. answer ALL OF THEM"]
    W3b --> W4
    W4 --> W5["forest lake: weather changes every 5 steps;<br/>the grandchild calms the lost Castform (no battle)"]
    W5 --> W6["village: the tail says rain, and it rains.<br/>The Castform stays, quest done"]
    W6 --> W7{"take the grandchild along?"}
    W7 -->|"yes"| W8["Treecko Lv30, Miracle Seed, Unburden"]
    W7 -->|"no"| W9["it waits on the deck, ask any time"]
    W6 --> F1["talk to the elder: tomorrow's weather for one random<br/>town or route (one forecast a clock day)"]
    F1 --> F2["ask the Castform: change it once<br/>(clear, harsh sun, rain, snow)"]
    F1 --> F3["the next clock day that place has this weather all day"]
    F2 --> F3
    W8 --> F4["a Treecko, Grovyle or Sceptile walking behind you<br/>shows the weather coming with the next half hour"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class W0,W1,W2,W3,W3a,W3b,W4,W5,W6,W7,W8,W9,F1,F2,F3,F4 done
```

A wrong answer costs nothing: the grandchild shakes its head and shows the sign again.

## The Rainbow Wing (G19-t): built 2026-12-29, not playtested

Ho-Oh's story, the user's idea (2026-12-29). Draft and texts: [design/QUEST_DRAFTS.md](../design/QUEST_DRAFTS.md) §9a. Log
entry `QUEST_HO_OH` (id 95, hidden until it starts); scripts `data/scripts/jade_rainbow_wing.inc`, code
`src/jade_rainbow_wing.c`; Miles is `TRAINER_JADE_POKEFAN_MILES` (866, a Jade id with its flag in SaveBlock3); the hidden peak
is a new map, `MAP_MT_CHIMNEY_SUMMIT` (Jagged Pass's top rows with a strip of peak, reached through a cave mouth that opens
behind Mt. Chimney's rocks once the quest has started). Boot `play --rainbow`; capture `jade.py shot rainbow jade/tools/shot/rainbow.txt`.

```mermaid
flowchart TD
    H0["Entei, Raikou and Suicune caught<br/>(JQCHECK_THREE_BEASTS)"] --> H1["Lavaridge: a Pokéfan asks about Ho-Oh,<br/>quest starts, he runs off"]
    H1 --> H2["Mt. Chimney: he waits by the rocks,<br/>'Too slow!', goes into the new cave"]
    H2 --> H3["Mt. Chimney's summit (new map):<br/>no Ho-Oh, only its Rainbow Wing; he takes it"]
    H3 --> H4["battle: Azurill Lv21, Whismur Lv22,<br/>no plan, only grief"]
    H4 --> H5["he runs off to Mt. Pyre's summit<br/>(the orb couple hidden for the scene)"]
    H5 --> H6["he calls Ho-Oh with the wing; it cannot bring back the dead,<br/>it leaves Sacred Ash and flies away"]
    H6 --> H7["Mt. Pyre 2F, no music: the ash on his Skitty's grave,<br/>a faint cry, he smiles and walks away"]
    H7 --> H8["he leaves the Rainbow Wing to the player;<br/>his mother on 2F has new words"]
    H8 -.-> H9["later: the wing opens Ho-Oh's meeting<br/>in the sky after rain (G13-m, flow 60;<br/>quest QUEST_HO_OH_SKY)"]

    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class H0,H1,H2,H3,H4,H5,H6,H7,H8 done
```

**The Celebi and Jirachi hints** (QUEST_DRAFTS §9b/9c, built 2026-12-29, not playtested): one new line each from someone who
knows a tale, then a log entry that ends when the static the user placed is caught or beaten (its `FLAG_JADE_STATIC_<n>_HIDE`,
KNOWLEDGE quests). Scripts `data/scripts/jade_legend_hints.inc`.

```mermaid
flowchart TD
    C0["Hall of Fame, The Thousand-Year Tree<br/>and The Bad Omen done"] --> C1["Fortree treehouse man: the great tree's guardian<br/>went to the cave where all things began"]
    C1 --> C2["Voice of the Forest: CAVE OF ORIGIN B1F,<br/>Celebi Lv24 caught or beaten"]
    J0["Hall of Fame"] --> J1["Prof. Cozmo: a wishing star sleeps<br/>where the meteors fell, behind the falling water"]
    J1 --> J2["The Wishing Star: METEOR FALLS B1F 2R,<br/>Jirachi Lv40 caught or beaten"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class C0,C1,C2,J0,J1,J2 done
```

## Bubbles over quest and gift givers (G19-u): built 2026-12-31, not playtested

```mermaid
flowchart TD
    GEN["jade/tools/npc_markers.py: every map's people and the scripts they reach<br/>(own file + data/scripts/jade_*.inc, 6 jumps deep)"] --> HDR["src/data/jade_npc_markers.h<br/>map, local id, QUEST + quest / GIFT + flag"]
    FRAME["each overworld frame: 2 object slots (all 16 in 8 frames)"] --> KIND{"JadeNpcMarkers_GetKind"}
    HDR --> KIND
    ENGINE["the engine's NPC givers (quests.json)"] --> KIND
    KIND -->|"a quest offered: not taken (or failed + redo), unlock holds"| Q["yellow bubble with !"]
    KIND -->|"else a gift flag still clear"| G["yellow bubble with a Poké Ball"]
    KIND -->|"else"| N["no bubble"]
    Q --> FOLLOW["the bubble follows the person (hidden while a scene plays, a talk runs or the player can't move, G19-v) (its tail a pixel above the head, bobbing up to 2 px),<br/>hides with them, goes when they do"]
    G --> FOLLOW
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class GEN,HDR,FRAME,KIND,ENGINE,Q,G,N,FOLLOW done
```

- A script counts as a gift when it runs giveitem, giveitem_msg, givemon, giveegg, givedecoration or Jade's `jade_gift`
  and sets a flag within 6 lines before or after it that it also checks with `goto_if_set` (else a RECEIVED/GOT flag it
  checks and sets elsewhere: Rydel's bike, Castform). A person can hold several gifts (the Trick Master's 7): the bubble
  stays while any is left. Left out: trainers (trainerbattle), objects whose graphics are stones, balls or rocks, the
  Mystery Gift man, and event tickets (they would never go).
- A row also stores the flags the script's path needs set or clear to reach that gift or `quest_start` (G19-v,
  2027-01-01): the script is walked path by path (`goto_if_set`/`goto_if_unset`, flags the path sets itself taken into
  account); of several paths the one needing fewest flags is kept. Var conditions are not read.
- Re-run `npc_markers.py` after adding people, gifts or `quest_start`s; `--check` says whether the header is current.
  Art: `jade/tools/npc_markers_gfx.py` writes `graphics/jade/npc_markers/bubbles.png` (two 16x16 frames).
- Sprite palette tag 0x4A4E; no bubble when no sprite palette is free. Test `test/jade_npc_markers.c`. Captures:
  `bubbles_givers.txt` (boot `givers`), `bubbles_karp.txt` (`karp`), `bubbles_gift.txt` (`givers`, warped to Route 104).

## Lived-in world (G31-a, G31-b)

Built 2026-12-30, not playtested. `data/scripts/jade_folk.inc`: a vanilla townsperson's script first calls
`JadeFolk_EventScript_X`; when its condition holds it says Jade's line and ends, else it returns to the vanilla line.

```mermaid
flowchart LR
    TALK["Talk to a townsperson"] --> CALL["call JadeFolk_EventScript_X"]
    CALL -->|"condition holds"| NEW["Jade's line, end"]
    CALL -->|"else: return"| OLD["the vanilla line"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class TALK,CALL,NEW,OLD done
```

- Batch 1 (G31-a, 12 people): Theta during/after (Fallarbor, Mossdeep x2, Lavaridge during only), seasons (Fortree,
  Slateport, Pacifidlog), battle weather (Slateport), soaring (Lilycove sailor after the Hall of Fame; Fortree man and
  Lilycove art dealer with the Eon Flute; Pacifidlog girl with the Rainbow Wing).
- Batch 2 (G31-b, 7 people): Verdanturf man (Mewtwo's rumour after the Hall of Fame, "it moved on" once met), Rustboro
  woman (hidden places, with the Eon Flute), Dewford woman (surf race), Mauville maniac (Delibird's mail), Mauville woman
  (the QUESTS log, once the player has a Bike), Rustboro boy (Route 121's triple grass, from Badge 6), Verdanturf camper
  (Pokémon sizes).
- Wally's extra battle (G5-s): at the foot of Mossdeep's beach stairs from Badge 6, once; he travels alone now and
  surfed there, his Ralts is a Gallade (`MossdeepCity_EventScript_JadeWally`).

## Quest plan 2 (G19-w): built 2027-01-02, not playtested

19 side quests and 12 requests ([design/QUEST_PLAN_2.md](../design/QUEST_PLAN_2.md) §6). Code `src/jade_plan2.c`, scripts
`data/scripts/jade_plan2.inc`. Tests `test/jade_plan2.c`.

```mermaid
flowchart TD
    subgraph start["How they start"]
        T1["a person's talk: quest_start (bubble while offered)"]
        T2["a walk-by scene: JadePlan2_GetStepScript<br/>(Rustboro's page, Route 104's boys, Holt at Petalburg Gym's door,<br/>Route 133's raft, Verdanturf's camper at night)"]
        T3["a found thing: the glint, a log page, the derby poster<br/>(quest_setstage 0: no bubble)"]
        T4["a PokéNav call on the next outdoor step once the chapter's unlock holds<br/>(Field notes II/III, Fan mail II, Rydel II, Holt II)"]
    end
    T1 --> Q["stage by stage: flags (FLAG_JADE_P2_*), items, the Pokédex's seen marks,<br/>steps since the stage (Rydel's 600/900)"]
    T2 --> Q
    T3 --> Q
    T4 --> Q
    Q --> R["the person's talk gives the reward, quest_complete"]
    subgraph req["Requests"]
        D["the day's task = (days + trainer id + request) mod tasks<br/>weekly: days / 7"] --> K{"done today / this week?<br/>daily flag / 5-flag week stamp"}
        K -->|"no"| S["quest_start again: NEW REQUEST<br/>(bubble only the first time: IsOffered is false once done)"]
        S --> C["JadeP2_RequestCheck: berry, lead's type, item, hatched species,<br/>move, size, party rule, route + weather, Pokéblock, crate, landing"]
        C --> P["JadeP2_RequestPay: takes the item, pays, names the rewards"]
    end
    TR["Holt, Roland, Koji, Derek: JadePlan2_GetLevelShift<br/>puts their ace at the next Gym's cap"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class T1,T2,T3,T4,Q,R,D,K,S,C,P,TR done
```

- People that come and go are shown by their map's OnTransition (`JadeP2_EventScript_Setup<Map>`, temp flags).
- Bubbles: `npc_markers.py` reads only `quest_start`; found things use `quest_setstage QUEST, 0`, which takes the quest
  the same way. A person can carry a quest row and gift rows (Rydel, Victoria). A body's trailing comment lines no longer
  count as falling through into the next label (that had put bubbles on the wrong person).
