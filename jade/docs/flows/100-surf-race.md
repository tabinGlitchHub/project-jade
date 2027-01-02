# 100 Surf race

Goal 30. **Built 2026-12-29, not playtested by the user since G30-h to m.** A race on the water from Slateport's beach
(Route 109): the player and five rivals, there and back along Route 108. Decisions G30-a to G30-n in ROADMAP.md.
Code: `src/jade_surf_race.c` (the race, the records window), `data/scripts/jade_surf_race.inc` (the organiser, the
prize on the beach), `src/data/jade_surf_race.h` and `graphics/jade/surf_race/riders_m.png`/`riders_f.png` (written by
`jade/tools/surf_race.py --apply`; never hand-edit), tests `test/jade_surf_race.c`.
Try it: `jade.py play --surfrace` (the organiser one step below, ¥10000, Starmie/Sharpedo/Lapras/Swellow). Capture:
`jade.py shot surfrace jade/tools/shot/surf_race.txt` (the autopilot swims the best line on Starmie at Speed 200, then
talks again and opens Attempts).

```mermaid
flowchart TD
    ORG["the organiser on Route 109's beach (18,23)"] --> CAN{"JadeSurfRace_CanEnter"}
    CAN -->|"no Balance Badge"| NO1["comes back later"]
    CAN -->|"no party Pokémon can use Surf<br/>(knows it or can learn it: inherent HMs, flow 80)"| NO2["needs a surfer"]
    CAN -->|"ok"| FIRST{"FLAG_JADE_SURF_RACE_RULES?"}
    FIRST -->|"not yet"| RULES1["intro + the rules, once (G30-j)"]
    FIRST -->|"set"| HI["Ahoy, PLAYER! Back for the waves?"]
    RULES1 & HI --> MENU{"Participate / How it works? /<br/>Attempts / Exit"}
    MENU -->|"How it works?"| RULES["the rules again"] --> MENU
    MENU -->|"Attempts"| REC["records window: races, wins, last race,<br/>5 best times (G30-k)"] --> MENU
    MENU -->|"Participate"| FEE{"¥500 to enter? (G30-d)"}
    FEE -->|"yes, and has it"| PICK["choose a Pokémon in the party menu;<br/>one that can't Surf is refused"]
    PICK --> SLOT["start slot from the last race's place (G30-l):<br/>1st far left (shortest line), 2nd-6th slots 1-5, out far right;<br/>first race slot 3 of 6; one empty tile between racers"]
    SLOT --> PREP["JadeSurfRace_Prepare: fee paid, the chosen Pokémon<br/>is the surf mount for the race (its Speed: flow 90 §B2),<br/>warp onto the water at the slot's x, y 26"]
    PREP --> CB["FieldCB_SurfRaceStart (warps reset tasks):<br/>5 rivals in the other slots, levelled to the next badge's cap (G30-h),<br/>7 buoys, player faces south, the race task"]
    CB --> CD["countdown 3, 2, 1, GO! in the HUD"]
    CD --> RUN["RUNNING: the race clock counts while the player can move<br/>HUD: place, time, the way to the next buoy's line<br/>(one arrow) and its name; the next buoy flashes;<br/>a chime as each buoy is passed"]
    RUN --> CLEAR["while it runs: no map objects spawn (trainers, NPCs),<br/>no visible wild Pokémon, no map name or quest pop-ups<br/>(they slide bg0, the HUD's layer; quest ones wait),<br/>can't land; START asks to give up"]
    RUN -->|"every buoy's line reached in order,<br/>then any tile at y 25 or above"| FIN["place = rivals already over the line + 1"]
    RUN -->|"gives up, or leaves Routes 108/109"| OUT["out: no place"]
    FIN & OUT --> REC2["JadeSurfRace_RecordFinish on the water: the place and time<br/>said, records saved, win count, prize picked"]
    REC2 --> END["JadeSurfRace_ReturnToBeach: sprites and HUD gone,<br/>the old surf mount put back; warp to the beach (18,22)"]
    END --> PRIZE["on the beach, facing the organiser (G30-i):<br/>1st random PP Up, Rare Candy or Exp. Candy XL, once a day<br/>(FLAG_DAILY_JADE_SURF_RACE_PRIZE; later wins that day ¥5,000, A7);<br/>2nd Big Pearl; 3rd Pearl (G30-e)"]
    PRIZE -->|"1st"| WINS["VAR_JADE_SURF_RACE_WINS + 1;<br/>at 1 win: Mystic Water"]
    WINS --> MILE["JadeSurfRace_CheckMilestone (A7, G3-n): 3 wins: the Choice Scarf<br/>from 6 Badges; 10 wins: 3 Lucky Eggs from 8 Badges.<br/>Without the Badges: said on that win, given on a later talk"]
    HI --> MILE
    PRIZE & WINS --> Q["quests (hidden until the first race, FLAG_JADE_SURF_RACE_TRIED):<br/>Riding the waves 1 win, Making waves 3, Master of the waves 10;<br/>the last two: a second stage, collect the prize with the Badges"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class ORG,CAN,NO1,NO2,FIRST,RULES1,HI,MENU,RULES,REC,FEE,PICK,SLOT,PREP,CB,CD,RUN,CLEAR,FIN,OUT,REC2,END,PRIZE,WINS,MILE,Q done
```

## The course (G30-a)

```mermaid
flowchart LR
    S["start line<br/>Route 109 y 26"] --> W["WEST ISLE<br/>west to 109 x 6"] --> SH["OLD SHIP<br/>west to 108 x 28"] --> T["TURN BUOY<br/>west to 108 x 2"]
    T --> R1["ROCKS 1<br/>east to 108 x 12"] --> R2["ROCKS 2<br/>east to 108 x 35"] --> R3["ROCKS 3<br/>east to 108 x 52"] --> H["HOME BUOY<br/>north to 109 y 37"] --> F["finish<br/>y 25 or above"]
```

- Coordinates are Route 109's tiles; Route 108 joins 109's left edge 40 rows down, so 108 (x, y) is course (x - 60, y + 40).
- A buoy counts when a racer reaches its line, in order: its column on a leg that runs west or east, its row on one that
  runs north or south, anywhere across the water (G30-g; the first build needed a small gate round the buoy, which the user
  found impossible to read). So the best line goes out and back along one lane, and the rock buoys mark distance.
  The player's place on the HUD compares buoys passed, then the tiles to the next line.
- A wall at Route 108's west edge (G30-n): past the turn buoy the player can't step off Route 108 into Route 107
  (which would put them out). `JadeSurfRace_BlocksPlayerAt` in `CheckForObjectEventCollision`; a rope of floats
  (`graphics/jade/surf_race/barrier.png`, the buoy's palette) is drawn on the blocked column where 108's edge is water.
- The finish counts as the step onto the line starts (the player's coordinates change then), for rivals the same way.

## Rivals (G30-b, G30-c, G30-h)

Each rival's level is the cap of the next gym badge (`JadeTier_GetNextBadgeCap`: the leader's ace on Hard, else the
vanilla cap; 58 after every badge), so the race is as hard as the part of the game the player is in. Their Speed is
worked out like a real Pokémon's (base, IV, EV, nature, level) and turned into frames a tile by the same rule as the
player's mount (flow 90 §B2).

| Rival | Mount, top | Speed | Mistakes |
|---|---|---|---|
| RAY | Sharpedo, red | IV 31, EV 252, + nature | 2: a long stall on leg 2, a wide line on leg 5 |
| MARINA | Starmie, blue | IV 31 | 3: wide at the turn, a stall, wide on the home leg |
| DUNCAN, CORAL, WADE | Golduck green, Seaking pink, Kingler yellow | IV 15 | 3 each, mixed wide lines and stalls |

- Their lines are runs of {direction, tiles} (direction 0 = a stall of that many frames: the rider spins and shudders),
  planned by `surf_race.py` for each of the 6 start slots with shortest water paths (fewest tiles, then fewest turns)
  over each buoy's line, the same rule as the player, and the mistake detours (RAY's wide line: through Route 108
  (44,12) on the way back). Rivals ignore collisions; they ride through each other and the player.
- The player's best line by slot: 192, 194, 196, 198, 200, 202 tiles (far left to far right).
- Balance at the race's first cap, L33, from slot 3 (tested): RAY 7 frames a tile (1567 frames), MARINA 8 (1828), the
  others 9. A player at 8 frames a tile on the best line takes 1560 and just beats RAY; at 9 it beats the back three; as
  fast as RAY it wins by over a second. At L58 RAY is at 5 frames a tile and MARINA at 6.
- Over the line, a rival leaves the water 30 frames later (its line may end on the player's tile).

## Notes

- The race state is a static EWRAM struct (~600 B), not the heap: the map load after the warp starts the heap afresh.
- Hooks: `TrySpawnObjectEvents` (no objects), `UpdateOverworldWildEncounter` (no wild Pokémon), `CanStopSurfing` (no
  landing), `ProcessPlayerFieldInput` (START = give up; all input eaten outside RUNNING), `ShowMapNamePopup`.
- New save data: `VAR_JADE_SURF_RACE_WINS` (was VAR_UNUSED_0x40E5), `FLAG_JADE_SURF_RACE_TRIED` (0xB2B),
  `FLAG_JADE_SURF_RACE_RULES` (0xB2A), and `struct JadeSurfRaceRecords` (14 bytes: 5 best, last, attempts) appended to
  the end of SaveBlock3 (G30-k), which grows from 1584 to 1600 bytes (padding; the cap is 1624, `test/save.c`). SaveBlock1/2 unchanged; old saves load with empty records. An entry is the race's
  frames (13 bits) and its place above them (1-6, 7 = out).
- Riders (G30-m): the male and female swimmer overworld sprites standing on the mounts, tops recoloured per rival.
  Only two palettes (`riders_m.png` for RAY, DUNCAN, WADE; `riders_f.png` for MARINA, CORAL), each top on its own
  colour slots: one palette per rival ran out of the 16 sprite palettes once the mounts and the map's NPCs were loaded,
  and the game hung after the countdown. Five slots stay free now.
- Buoys `graphics/jade/surf_race/buoy.png` (2 frames).
- The prize waits for the beach: the warp's field callback fades in and starts `JadeSurfRace_EventScript_Prize`.
