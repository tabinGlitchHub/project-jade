# 60 Soaring (ORAS-style flying over Hoenn)

Goal 13 (the user's idea, 2026-12-14; decisions G13-a..g in [ROADMAP.md](../ROADMAP.md)). The map, the soaring
screen and the Lati story are built and pass their tests. The user's first playtest of the screen is fixed;
the story hasn't been playtested. The Mirage spots are built (G13-f, 2026-12-29), not playtested by the user.

Files:
- tile painter `py jade/tools/jade.py soarpaint` (`jade/tools/soarpaint.py`, `soarpaint/index.html`), saving
  `jade/input/soar_paint.json`;
- tool `jade/tools/soarmap.py`; `--export` writes `graphics/jade_soar/*.bin`, `include/constants/jade_soar.h`
  and `src/data/jade_soar_spots.h`. Re-run it after a map edit.
- soar kit for Claude Design `jade/tools/soar_kit.py` + `jade/tools/soarkit/` (pack, check, apply);
- preview page `out/soar/index.html`;
- engine `src/jade_soar.c`;
- tests `test/jade_soar.c`;
- dev boots `py jade/tools/jade.py play --soar` (soaring) and `--lati` (the Route 118 scene);
- story `data/scripts/jade_soar.inc`.

## A. Making the soaring map (built)

```mermaid
flowchart TD
    CON["map.json connections from Littleroot"] --> W["world(): 52 outdoor maps on one grid,<br/>Littleroot pinned at 168,330 so painted cells stay put:<br/>896x490 metatiles"]
    W --> MM["Vanilla's loops miss by 2 metatiles; x and y placed apart,<br/>breaks slide along a seam, never overlap,<br/>least-seen seam wins: one slide at Route 103 -> 110<br/>(Dewford/107, Verdanturf/116, Fallarbor/114 line up)"]
    W --> ISL["Off-grid islands pasted at their region-map place,<br/>sea all round: Battle Frontier, Southern Island.<br/>Gated places (Safari Zone, Mt. Pyre, Sky Pillar):<br/>a marker at the gate only"]
    W --> CLS["Each metatile classed water / land / tree / rock"]
    CLS --> GAP["Gaps: mainland class vote over 5 blur radii + 3 noise octaves;<br/>islands their own short vote; rock only near map rock;<br/>coasts straightened; 2 cells of shore before forest or rock"]
    W --> BORD["Gap base: land or sea as Emerald's region map<br/>draws it (through the nearest map's section);<br/>land = nearest land map's border pattern,<br/>sea = nearest sea map's; lined up from that map's corner"]
    BORD --> PAINT
    PAINT --> PACK["soar_design_pack.py: map, masks, Town Map fit,<br/>every tileset grouped + vanilla neighbours,<br/>bounds/: walkable + soarable maps (soar_bounds_pack.py,<br/>design/SOAR_BOUNDS_GUIDE.md; alone: soar_bounds_addon.zip)<br/>→ Claude Design (brief: design/SOAR_MAP_BRIEF.md)<br/>returns handover zips (design/SOAR_MAP_HANDOVER.md)"]
    PACK --> IMP["soar_design_import.py: pack_id, MUST rules (M3 seams, M10 barrier<br/>behind the player's ground...) → refuse;<br/>SHOULD rules → warn; --apply backs up and merges<br/>into soar_paint.json → export, build, check.<br/>Tiles 09 merged 2026-12-15, curated: no real-map cells,<br/>gap grass → forest, region 5 still today's fill (seams blended)"]
    KIT["soar_kit.py pack (G13-h, second attempt): 29 terrains, 11 of them made,<br/>edges for every pair, cliffs, a draft, a studio page and a tile guide<br/>→ Claude Design paints terrain.png + height.png<br/>(brief: design/SOAR_KIT_README.md)"] --> KCHK{"soar_kit.py check:<br/>straight or slanted borders,<br/>missing steps, open ground<br/>behind walkable ground?"}
    KCHK -->|"any"| KIT
    KCHK -->|"none: apply"| KDES["jade/input/soar_design/:<br/>draws the gaps instead of the painted cells"]
    KDES --> R
    GAP --> EDGE["Edge metatiles learned per tileset from the real maps<br/>(class + 8 neighbours), nearest map's tileset first;<br/>odd-coloured metatiles never used"]
    GAP --> ROCK["Rock: height map, a cliff face under each step"]
    EDGE -.->|"--fill auto only"| PAINT["The user's hand-drawn cells on top<br/>(jade/input/soar_paint.json, from jade.py soarpaint)"]
    ROCK -.-> PAINT
    PAINT --> R["render(): each metatile shrunk to 4 px (1/4 zoom),<br/>average colour (G13-a)"]
    B --> FOG["White haze outside the bounds (default; --no-haze):<br/>16% at the wall, 45% from 14 metatiles out (G13-i).<br/>The old fog texture: --fog"]
    FOG --> Q
    R --> Q["gba_quantize(): RGB555, 8x8 4bpp tiles,<br/>15 palettes x 15 colours (palette 15 for text), hue before brightness,<br/>common colours the same in every tile<br/>about 17,800 tiles a season"]
    W --> B["Flight bounds: 12 metatiles round every map<br/>and Mirage spot; every pocket joined to the mainland<br/>by a corridor (one piece, checked);<br/>no walls inside the region (open_gaps, G13-i)"]
    W --> SP["Spots: towns (Fly points), routes (a clear tile),<br/>Sootopolis, Battle Frontier, Southern Island,<br/>Sky Pillar, Mt. Pyre, Safari Zone"]
    Q --> EX["--export: graphics/jade_soar/*.bin, one picture per season<br/>(soar_seasons.py: the ground's own season colours, G27-e),<br/>constants + spots header"]
    B --> EX
    SP --> EX
    EX --> PG["Preview page out/soar/index.html:<br/>fly, A to land, bounds, next day"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class CON,W,MM,ISL,CLS,BORD,PAINT,R,Q,B,SP,EX,PG,FOG done
    class KIT,KCHK done
    class KDES done
    class GAP,EDGE,ROCK todo
```

The tile painter (`py jade/tools/jade.py soarpaint`, page on port 8768) shows the stitched world with the
base fill (map borders), the walls (a red outline) and the landing spots. It paints whole metatiles from the maps' tilesets and offers
recommended tiles (fits the cell's neighbours, used with the brush tile, same kind) and patches (buildings and
repeated blocks). It saves every stroke, and its "Export to game" button runs `soarmap.py --export`. "Try" (T)
flies over the current painting on a 240x160 screen with the game's camera, speeds and walls. It shows how much
of the screen is outside the walls. The Walls tool (W) moves the flight bounds. The maps stay flyable and the
area must stay one piece, which both the page and `soarmap.py` check.

The partner on the soaring screen is the Lati the player chose (`FLAG_JADE_PARTNER_LATIAS`), found in the party
or the PC.

Route 122 is the sea round Mt. Pyre and has no other clear land, so the Mt. Pyre marker stands for it: a route
marker within two marker radii of an off-grid place's marker is dropped. That leaves 54 spots, plus the hidden places.

### Hidden places (G25-g to G25-m)

Places inside the region that no road leads to. They are listed in `jade/input/hidden_places.json`: the map, its top-left cell on
the soaring map, the landing tile and the "visited" flag. Fifteen are in the game. Six lie between Verdanturf and Petalburg (area B):
Verdanturf-Petalburg Glade, Rustboro-Petalburg Lake, Oldale-Verdanturf Spring (4 berry plots), Verdanturf-Rustboro Hollow (a cave with
one small room), Verdanturf-Mauville Meadow and Petalburg-Rustboro Clearing. The seventh is a longer route (area A), the **Lavaridge-Verdanturf Trail**:
two joined maps climbing from a meadow over nine terraces to a lake at the top, with a hot spring hollow and four side nooks.
The eighth (area D) is the **Mauville-Fortree Gorge**: a river from a spring lake over three falls, a rocky left bank and a wooded right one,
and a house by the lake with an explorer in it. The ninth (area E) is the **Fortree-Lilycove Jungle**: a cove west of Mt. Pyre, a forest lake
and a jungle path up to **Treecko Village**, which the air doesn't show. Its landing doesn't exist, not even as "???", until the explorer has told of it.
The tenth (area C) is the **Littleroot-Slateport Coast**: high woods, beaches, a tree maze and a rock island inside a ring of white rocks. Dark water lies off it,
the shadow of the eleventh: the **Sky Island**, with a pond, a waterfall off its edge and a small cave on its hill.
The last four are small and lie in the sea south of Routes 118 and 123 (area F): the **Mauville-Slateport Dunes** in a ring of reefs, the **Mauville-Slateport Lagoon** inside a
wooded ring of cliffs, the **Pacifidlog-Lilycove Rock** with six tinted rocks spread over it in the colours and places of the dots on Regigigas's face, and the **Pacifidlog-Lilycove Sandbar**.

**Their wild Pokémon** (G25-m, built 2026-12-30, not playtested): 105 families, many rare elsewhere, 10 of them new, one table per place in `jade/input/placements.json` (grass or sand, Surf,
the rods; the two caves' floors). Atlas' Lair and Treecko Village have none. Levels are the clouds' by the Badges
(`JadeSoar_GetHiddenPlaceLevel` in `src/jade_soar.c`, for land, water, fishing and DexNav; the tables' 28-32 are only shown
in the tools), and the species stay the table's: nothing comes evolved. `test/jade_hidden_places.c`, capture
`jade/tools/shot/hidden_spawns.txt` (boot `hooh`).

**Their items** (G25-n, built 2026-12-30, not playtested): 33 item balls, 1 or 2 per place, mostly battle items
(Rocky Helmet, Ability Patch/Capsule, Bottle Caps and a Gold Bottle Cap, Choice items, Life Orb, Leftovers, Focus Sash,
Weakness Policy, Assault Vest, weather rocks, Light Clay, Eviolite...), plus PP Max, Lucky Egg and a Rare Candy. In
`placements.json` (note "hidden place reward (G25-n)").

```mermaid
flowchart TD
    STEP["A step in a hidden place's grass, sand or cave,<br/>Surf, a rod, a walking spawn or DexNav"] --> TBL["Its own table (placements.json):<br/>rare families, new ones"]
    TBL --> LV["Level: the clouds' by the Badges<br/>28-32 to 5 Badges ... 55-60 after the Hall of Fame"]
    LV --> MON["The table's species as it is<br/>(a Lv60 Ralts stays a Ralts)"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class STEP,TBL,LV,MON done
```

Every family lives in one place only (user, 2026-12-30: exploring the sky should find something no other place has).
In order of their odds (land: grass, sand or cave floor; then Surf; then the rods):

| Place | Its families |
|---|---|
| Glade | Comfey, Ralts, Snubbull, Eevee; Azurill; Goldeen |
| Lake | Ducklett, Surskit, Wooper; Ducklett, Lapras; Magikarp, Dratini |
| Spring | Ledyba, Yanma, Volbeat, Illumise (the fireflies most at night); Psyduck; Poliwag |
| Hollow, its cave | Morelull, Shroomish, Gulpin, Paras; cave: Nosepass, Mawile, Dunsparce, Sableye |
| Meadow | Skiddo, Tauros, Miltank, Plusle, Minun, Farfetch'd |
| Clearing | Heracross, Pinsir, Seedot, Slakoth |
| Trail | Rolycoly, Spoink, Spinda, Zangoose, Seviper; Slowpoke; Barboach |
| Trail North | Swablu, Natu, Gligar, Skarmory; Seel; Corphish |
| Gorge | Chewtle, Kecleon, Larvitar, Absol; Chewtle; Horsea |
| Jungle | Pikipek, Aipom, Scyther, Treecko; Lotad; Carvanha |
| Jungle North | Oddish, Bellsprout, Venonat, Tropius |
| Coast | Krabby, Pyukumuku, Anorith, Lileep; Tentacool, Mantyke; Relicanth |
| Coast North | Cubone, Shuckle, Kabuto, Omanyte; Shellder; Clamperl |
| Sky Island, its cave | Chimecho, Togepi, Sigilyph, Castform; Wingull; cave: Woobat, Sigilyph, Bagon |
| Dunes | Sandygast, Trapinch, Cacnea, Sandile; Wailmer; Luvdisc |
| Lagoon | Exeggcute, Wimpod; Corsola; Chinchou |
| Rock | Baltoy, Lunatone, Solrock, Carbink; Staryu; Qwilfish |
| Sandbanks | Sandshrew, Binacle; Clauncher, Skrelp; Remoraid |

**The cave on the Rock** (`AtlasLair`, checks in `src/jade_atlas_lair.c`), two rooms like the caves of the three Regis:

```mermaid
flowchart TD
    L["Land on the Pacifidlog-Lilycove Rock"] --> C{"Regirock, Regice and Registeel<br/>all caught?"}
    C -->|"no"| R["Plain rock, no sign of a cave"]
    C -->|"yes, first time"| G["The rock face crumbles:<br/>the entrance is open for good"]
    G --> W["First room: braille wall. BRING HIS THREE CHILDREN AND THREE WHO HAVE FALLEN.<br/>THEN THE FATHER WILL APPEAR."]
    W --> T{"Read with the right party?<br/>the three Regis able to battle and three fainted;<br/>Nuzlocke run: the three alone"}
    T -->|"no"| B["Only the braille"]
    T -->|"yes"| D["Three cries, a long shake,<br/>the wall becomes a door"]
    D --> S["Second room: Regigigas Lv70 (G19-k)"]
    S --> Q{"Battle"}
    Q -->|"caught"| QC["Gone for good"]
    Q -->|"defeated"| QD["Back after 500 steps;<br/>in a Nuzlocke run gone for good"]
    Q -->|"ran"| QR["Back on the next visit"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#ffe8cc,stroke:#d9480f,color:#000
    class L,C,R,G,W,T,B,D,S,Q,QC,QD,QR done
```

**The Forgotten Regis** (G19-k §7b, `src/jade_storm_cave.c`): the small braille beside that door sends the player to Route 134.

```mermaid
flowchart TD
    BR["Atlas' Lair: the small braille plate.<br/>TWO MORE WERE LOST... WAKE IN STORMS"] --> H["Hunt on until Regieleki and Regidrago<br/>are both caught (Nuzlocke: or defeated)"]
    H --> WX{"Route 134, autumn,<br/>the season brings weather?"}
    WX -->|"yes"| ST["Always a thunderstorm"]
    WX -->|"no"| CL["The rock is sealed: a crack"]
    ST --> F{"Seen the lightning before?"}
    F -->|"no"| SC["Thunder, flash, camera to the rock,<br/>second flash: the mouth opens"]
    F -->|"yes"| OP["The mouth is open"]
    SC --> OP
    OP --> CV["Slateport-Pacifidlog Cave: two doors"]
    CV --> RD["West: Regidrago Lv70"]
    CV --> RE["East: Regieleki Lv70"]
    RD --> OUT["Caught: gone. Ran: back next visit.<br/>Defeated: back after 500 steps (never in a Nuzlocke run)"]
    RE --> OUT
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class BR,H,WX,ST,CL,F,SC,OP,CV,RD,RE,OUT done
```

```mermaid
flowchart TD
    HP["jade/input/hidden_places.json"] --> DRAW["soarmap.py --export draws the real map into the gap<br/>(its plain forest border stays the soaring map's own woods),<br/>in all four seasons"]
    HP -->|"the big ones"| BL["soar_kit.py blend: the red mountain grows round the trail,<br/>rock, wood and river round the gorge, jungle round Treecko Village, wood and sea round the coast, open sea round the four islands, with uneven edges"] --> DRAW
    HP --> SPOT["A landing spot of kind HIDDEN"]
    SPOT --> KNOWN{"Does it need a hint<br/>(needs flag) not heard yet?"}
    KNOWN -->|"yes"| NONE["Nothing there: no sign, no landing"]
    SURF["The coast: first time surfing into the dark water:<br/>it goes dark, the player looks up (JadeSkyIsle_GetStepScript)"] --> SEEN["FLAG_JADE_SEEN_SKY_ISLAND_SHADOW:<br/>the island floats over its shadow on the soaring map"] -->|"the Sky Island's needs flag"| KNOWN
    KNOWN -->|"no"| OVER{"Lati above it:<br/>visited before?"}
    OVER -->|"no"| SEC["No marker; the sign says ???"]
    OVER -->|"yes"| NAME["Marker and the place's name"]
    SEC -->|"A"| LAND["Land on the place's landing tile;<br/>its flag is set on arrival"]
    NAME -->|"A"| LAND
    LAND --> OUT["The way out: soar again, or Fly"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class SURF,SEEN,HP,DRAW,BL,SPOT,KNOWN,NONE,OVER,SEC,NAME,LAND,OUT done
```

## B. Soaring in game

```mermaid
flowchart TD
    STORY["Steven's Route 118 scene (after Surf, 5 badges):<br/>the Latis swoop down and carry the player<br/>to Southern Island (G13-c)"] --> STAY["No leaving before choosing (G13-e):<br/>Steven stops the player at the exit;<br/>Fly, Teleport, PokéNav Fly off<br/>(JadeSoar_LatiChoicePending)"]
    STAY --> PICK["Latios and Latias both there:<br/>the one approached joins at Lv30, no battle (G13-d)"]
    PICK --> ROAM["The other flies off and roams (Lv30);<br/>no Emerald TV roamer after the Hall of Fame"]
    ROAM --> SOUL["Eon Ticket visit: the Soul Dew<br/>by the stone (ORAS style)"]
    PICK --> FLUTE["Steven gives the Eon Flute (key item)"]
    FLUTE --> USE{"Bag or Select:<br/>Fly allowed here?<br/>(not caves, not indoors)"}
    USE -->|"no"| NO["Dad's advice: can't use it here"]
    USE -->|"yes"| OUT["First half of Fly (the bird swoops in), fade to black"]
    OUT --> SCR["Soaring screen: streamed BG map,<br/>rider on Latios/Latias centred, 8 directions,<br/>R faster, L slower, held inside the bounds"]
    SCR --> SPOT{"Over a marked place?"}
    SPOT -->|"name plate in the place's<br/>pop-up theme"| VIS{"Visited on foot?<br/>towns FLAG_VISITED_*,<br/>routes FLAG_JADE_VISITED_ROUTE*"}
    VIS -->|"no"| GREY["Marker grey, no prompt"]
    VIS -->|"yes"| A["'A Land' shown"]
    A -->|"A"| LAND["Fade to black, warp to the spot's<br/>landing tile, Fly's landing animation"]
    SCR --> MUS["Soaring music: MUS_ROUTE119;<br/>B does nothing"]
    SCR --> MIR["Mirage spots (G13-f): one of 32 out a day,<br/>13 down the list a day from a start the Trainer ID gives;<br/>its island a 128x128 sprite in the season's colours"]
    MIR -->|"over it: plate + 'A Land'"| MLAND["The type's map: MIRAGE CAVE, FOREST,<br/>ISLAND or MOUNTAIN (vanilla copies),<br/>each its own Nuzlocke area; left by the Eon Flute"]
    MLAND --> MMON["Wild Pokémon from the type's pool of later<br/>generations (28 families), the clouds' levels,<br/>the stage by level (src/jade_mirage.c)"]
    MLAND -->|"the Route 124 island's day<br/>(JADE_MIRAGE_STARTER_SPOT)"| MSTART["Its grass: starters by the time of day,<br/>morning Kanto, midday all nine, evening Johto,<br/>night Hoenn, always the first stage;<br/>its water keeps the sea's; the DexNav lists them"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class FLUTE,USE,NO,OUT,SCR,SPOT,VIS,GREY,A,LAND,MUS done
    class STORY,PICK,ROAM,SOUL done
    class MIR,MLAND,MMON,MSTART done
```

**Mewtwo's retreat** (G13-n, `data/scripts/jade_mewtwo.inc`, quest `QUEST_MEWTWO` "A Strong Presence"):

```mermaid
flowchart TD
    MEW["MEW caught"] --> SAIL["Lilycove harbor's SAILOR: a far island that shows itself<br/>only on some days, something strong resting there; quest starts"]
    SAIL --> DAYS["While the quest is open: the island by Route 114<br/>is today's Mirage spot one day in three"]
    DAYS --> LAND["Landing there: 'A mysterious, strong presence<br/>fills this island...' (every time, while Mewtwo is there)"]
    LAND --> GRASS["Its grass: Mewtwo Lv70, 1 in 100"]
    GRASS -->|"ran"| LAND
    GRASS -->|"caught"| DONE["Quest done, gone for good"]
    GRASS -->|"beaten"| LEFT["'MEWTWO has left this region to escape<br/>the humans once again...' gone for good, quest done"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class MEW,SAIL,DAYS,LAND,GRASS,DONE,LEFT done
```

The Mt. Pyre 6F Mewtwo static is gone (user, 2026-12-30).

**The legendary birds** (G19-r, G19-k §7c): `src/jade_soar.c`, `test/jade_soar_birds.c`, `play --birds`.

```mermaid
flowchart TD
    UP["Soaring screen opens"] --> OUTQ{"First Hall of Fame done,<br/>the ground drawn in the bird's season,<br/>its flag not set?"}
    OUTQ -->|"winter"| AR["Articuno circles Shoal Cave's island"]
    OUTQ -->|"autumn"| ZA["Zapdos circles New Mauville's dome"]
    OUTQ -->|"summer"| MO["Moltres circles the crater above Lavaridge"]
    OUTQ -->|"spring, or none out"| EMPTY["The sky is empty"]
    AR --> CRY{"Its cry heard<br/>this season?"}
    ZA --> CRY
    MO --> CRY
    CRY -->|"no"| CS["Its cry, 'A cry rang out across the sky...'"]
    CRY -->|"yes"| FLY["A loop every 8.5 s, its shadow below"]
    CS --> FLY
    FLY -->|"the rider flies into it"| BT["Its cry, fade, wild battle Lv60<br/>(sky background; Nuzlocke: the sky is its own area)"]
    BT -->|"caught"| GONE["Gone for good"]
    BT -->|"defeated"| RET["Gone; back after 500 steps<br/>(never in a Nuzlocke run)"]
    BT -->|"ran"| AIR["Back in the air where the rider was;<br/>fly off before it can start again"]
    BT -->|"lost"| WO["Whiteout"]
    GONE --> AIR
    RET --> AIR
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class UP,OUTQ,AR,ZA,MO,EMPTY,CRY,CS,FLY,BT,GONE,RET,AIR,WO done
```

**Boost** (G13-k): R held while flying doubles the speed (L halves it); as a boost starts the Fly move's whoosh plays
(not again within 40 frames), and thin white wind lines stream past the rider while it lasts (`UpdateStreaks`, capture
`jade/tools/shot/soar_boost.txt`, boot `soar`). Turning during a boost clears the old way's lines (`soar_turn.txt`).

**Rustling clouds** (G13-j): `src/jade_soar.c`, `test/jade_soar_clouds.c`, `play --clouds`.

```mermaid
flowchart TD
    FL["Flying"] -->|"40-80 s"| SP["A cloud shakes 64-104 px from the rider,<br/>its shadow below, drifting on the wind"]
    SP -->|"20 s, or flown 200 px away"| GO["It blinks away"] --> FL
    SP -->|"the rider flies into it"| GU["A gust, fade"]
    GU --> BT["Wild battle on the sky background:<br/>Starly, Pidove, Fletchling, Drifloon, Noibat,<br/>Rufflet, Vullaby or Hawlucha, the stage its level reached"]
    LV["Levels: 28-32 up to 5 Badges, then 32-36, 36-40,<br/>40-45 with 8, 55-60 after the Hall of Fame"] --> BT
    BT -->|"Nuzlocke"| NZ["Counts as the place under the cloud"]
    BT --- MV["its level-up moves (MOVE_DEFAULT: the first build's had none, G13-k)"]
    BT -->|"won, caught or ran"| AIR["Back in the air where the rider was"] --> FL
    BT -->|"lost"| WO["Whiteout"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class FL,SP,GO,GU,BT,LV,NZ,AIR,WO,MV done
```

**Sky Trainers** (G13-o): `src/jade_sky_trainers.c`, their draft `src/data/jade_sky_trainers.h`, `src/jade_soar.c`,
`test/jade_sky_trainers.c`, `test/battle/jade_sky_battle.c`, `play --sky`, captures `jade/tools/shot/sky_trainers.txt`
(a win) and `sky_refuse.txt` (no flyer).

```mermaid
flowchart TD
    UP["Soaring screen opens"] --> DAY["Today's 2 of the 5 (the day and the Trainer ID):<br/>each by a route's marker, 36 px off, hovering;<br/>they never come to the rider; beaten today: not there"]
    DAY --> W{"The rider flies into one"}
    W --> TALK{"A Flying-type or Levitate Pokémon<br/>in the party, able to fight?"}
    TALK -->|"no"| NO["'Come back with one that can fly.'<br/>not again until the rider has flown off"]
    TALK -->|"yes"| LINE["Its line, fade, trainer battle on the sky background"]
    LINE --> PARTY["Only the flyers go in (the rest kept in the save block's party copy)"]
    PARTY --> BT["Sky Battle: ground moves fail.<br/>Team by Badges: 2 at Lv30-32 ... 5 at Lv58-60 after the Hall of Fame,<br/>each the stage its level reached, last 4 level-up moves that work in the sky"]
    BT --> BACK["Everyone back to their own slot (by personality)"]
    BACK -->|"won"| REW["Back in the air: Feathers (2-5) and its Gem (1-2);<br/>beaten for the day (FLAG_DAILY_JADE_SKY_n)"]
    BACK -->|"lost"| WO["Whiteout"]
    WILD["Birds, clouds, Ho-Oh"] --> SKY["Sky Battle move rules too, any Pokémon may fight"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class UP,DAY,W,TALK,NO,LINE,PARTY,BT,BACK,REW,WO,WILD,SKY done
```

In battle they use the user's two Sky Trainer sprites (`graphics/trainers/front_pics/sky_trainer_[mf].png`, made by
`jade/art/drafts/sky/sky_trainer_pics.py`). On the soaring screen each stands on their ace (the stage the Badges' level
reaches), in Emerald's Cooltrainer sprites (MAN_3, WOMAN_5) recoloured to their battle outfits:

- the rides: `jade/tools/sky_mounts.py --apply` bakes `graphics/jade_soar/sky_mounts/<species>.png` (eight 32x32 frames: down,
  up, left, right, two wing frames each, in the ace's overworld palette) and `src/data/jade_sky_mounts.h` (where the trainer's
  16x32 frame stands in the ace's per direction, and the two recoloured palettes);
- hand edits: `jade.py surfedit --sky` (the editor's /sky page) saves `jade/input/sky_edits.json`; "Save and apply" runs the bake,
  then build;
- layering as the Surf mounts: facing down the ace is in front of the trainer, otherwise the trainer is in front;
- capture: `jade/tools/shot/sky_ride.txt` (boot `sky`: the day's two turning round on their aces).

**The Guardian of the Seas** (G19-s, G19-k §7d): `src/jade_lugia.c`, `data/maps/Underwater_Route126/scripts.inc`, `test/jade_lugia.c`, `play --lugia`.

```mermaid
flowchart TD
    B3["Articuno, Zapdos and Moltres all done<br/>(caught; a Nuzlocke run: or defeated)"] --> SKY["Next soaring flight: Lugia's faint cry,<br/>'Far below the waves, something answered the birds' cries...'"]
    B3 --> DIVE["Next dive on Route 126"]
    DIVE --> SH["The screen trembles, a low rumble;<br/>a huge dark Lugia glides over the diver to the trench;<br/>'Something enormous swam past...!'"]
    SH --> TR["Lugia rests at the end of the seaweed trench<br/>north of Sootopolis"]
    TR -->|"the player swims in, or talks to it"| BT["It turns, its cry, wild battle Lv70<br/>(Nuzlocke: Underwater Route 126's area)"]
    BT -->|"caught"| GONE["Gone for good"]
    BT -->|"defeated"| RET["Gone; back in the trench after 500 steps<br/>(never in a Nuzlocke run)"]
    BT -->|"ran"| RAN["'Lugia vanished into the deep!'<br/>back the next time the map loads"]
    RET --> TR
    RAN --> TR
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class B3,SKY,DIVE,SH,TR,BT,GONE,RET,RAN done
```

**Ho-Oh after the rain** (G13-m, QUEST_DRAFTS §9a): `src/jade_soar.c` (bird 3 of `sJadeSoarBirds`), `test/jade_soar_birds.c`,
quest `QUEST_HO_OH_SKY` "After the Rain", `play --hooh`, capture `jade/tools/shot/soar_hooh.txt`.

```mermaid
flowchart TD
    WING["The Rainbow Wing in the bag<br/>(the Pokéfan's gift at the grave, G19-t)"] --> Q["Quest 'After the Rain' starts"]
    RAIN["A step in rain, thunderstorm or downpour<br/>(JadeSoar_StepRain sets FLAG_JADE_SOAR_AFTER_RAIN)"] --> UP
    WING --> UP{"Next soaring flight:<br/>wing + rain since the last flight,<br/>Ho-Oh not done?"}
    UP -->|"yes, any season, before the season's bird"| CS["Ho-Oh's cry, 'After the rain, a rainbow arcs over MT. PYRE...'<br/>the flight uses the rain up"]
    UP -->|"no"| SB["The season's bird, or an empty sky"]
    CS --> FLY["A rainbow over Mt. Pyre's island;<br/>Ho-Oh (64x64) loops below it"]
    FLY -->|"the rider flies into it"| BT["Its cry, fade, wild battle Lv70: Sacred Fire, Brave Bird,<br/>Recover, Calm Mind (Nuzlocke: MT. PYRE SKY is its own area)"]
    BT -->|"caught"| GONE["Gone for good, the quest is done"]
    BT -->|"defeated"| RET["Gone; back after 500 steps and new rain<br/>(never in a Nuzlocke run)"]
    BT -->|"ran"| AIR["Back in the air, Ho-Oh still flying"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class WING,Q,RAIN,UP,CS,SB,FLY,BT,GONE,RET,AIR done
```

**Built:**
- the Eon Flute (`ITEM_EON_FLUTE` 874; the Poké Flute icon for now);
- the take-off and the soaring screen;
- landing;
- 34 route visited flags, set on entering a route (`JadeSoar_OnMapLoaded`).
- the Mirage spots (G13-f): `src/jade_mirage.c`, the maps `data/maps/Mirage*`, the islands' pictures `jade/tools/soar_mirage_gfx.py`.

- the Lati story (`data/scripts/jade_soar.inc`): Route 118, Southern Island, the roamer, the Soul Dew; the
  S.S. Tidal hidden at Southern Island until the Eon Ticket.

**Not built yet:**
- the Lati in the take-off animation (it still uses the generic bird);
- the Eon Flute's own icon.

The partner is the Lati the player chose on Southern Island, in the party or the PC (no gender rule).

## C. Streaming the map (how the screen works)

- The map is 448x253 cells of 8x8 px and 8,491 unique tiles. VRAM holds 1,024 tiles, so BG1 is a 32x32 ring.
- Each ring cell owns one VRAM tile slot. When the camera brings a new cell into view, the tile is copied
  into the cell's slot and the cell's tilemap entry is written (`LoadCell`, `slotCell[]` keeps which world
  cell is loaded).
- BG0 holds the plates: the place name (10x3, where the field pop-up sits) and "A Land" (6x3, bottom
  right). They use the pop-up theme of the place under the rider, loaded into palette 15, with the frame's 30
  tiles at BG0 tile 0x40 (`MapNamePopUp_DrawThemedPlate`).
- The Lati's picture is `.rlfast` (`OW_GFX_COMPRESS == OGC_FAST`), decoded one frame at a time.
- Sprites:
  - the mount and the rider: the player's surfing pic over the Lati's overworld pic;
  - up to 24 place markers, grey when the place isn't visited yet.
