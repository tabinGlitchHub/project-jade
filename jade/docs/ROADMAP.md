# Project Jade roadmap

Base: pokeemerald-expansion 1.18.0, built from source. The user's clean Emerald ROM
(SHA1 `f3ae0881…d07b7`) is the legal reference copy. The expansion rebuilds the game
from the decompiled source.

Status keys: `todo`, `doing`, `done`, `needs check` (built and tested, waiting on an in-game look),
`blocked (question)`.

Priority order (set by the user 2026-12-07): **8 following Pokémon** first, then 1–6 and 9,
with 9 overworld encounters at medium priority.

## Phase 0: setup (done 2026-12-07)

- WSL2 Ubuntu 24.04 with arm-none-eabi-gcc 13.2, libpng, pkg-config, python3, gdb-multiarch
- Expansion 1.18.0 (full history) is the repo root, branch `main`, pushed to
  github.com/tabinGlitchHub/project-jade (public). Baseline commit `d7aff89170`.
- Full build about 2 minutes, no-change rebuild about 15 s. Unmodified test suite: 6079 tests,
  5659 pass, 0 unexpected failures.
- `jade.py` toolkit: build, check, sync, dump, learnset, validate, pss-audit, apply, where, route
- mGBA 0.10.5 installed. Porymap 6.3.1 in `external/porymap/`.

## Phase 1: decisions applied (2026-12-07)

| Setting | File | Effect |
|---|---|---|
| `P_GEN_4..9_POKEMON FALSE` (cross-gen evos and regional forms stay on) | `include/config/species_enabled.h` | 386 Gen 1–3 species plus 44 later evolutions/pre-evolutions (Magnezone, Togekiss, Gallade, Sylveon, Kleavor, Annihilape…). ROM use fell from 80.7% to 50.7%. |
| `P_LVL_UP_LEARNSETS GEN_6` (was `GEN_3` until 2026-12-07, D6) | `include/config/pokemon.h` | Omega Ruby/Alpha Sapphire level-up learnsets |
| `I_REUSABLE_TMS TRUE` | `include/config/item.h` | Every TM is a reusable key item |
| `OW_FOLLOWERS_ENABLED TRUE` | `include/config/overworld.h` | HGSS-style following Pokémon, with talk-to-follower messages |
| `WE_OW_ENCOUNTERS TRUE`, `WE_VANILLA_RANDOM FALSE` | `include/config/wild_encounter.h` | Visible wild Pokémon only: no random battles in grass, caves or surf water. Fishing, Rock Smash and Sweet Scent unchanged. |
| Fairy pass (retired with the switch to ORAS learnsets; tool and edits are in git history) | was `gen_3.h` | 28 Fairy attacks added to 18 Fairy-type Emerald learnsets. ORAS already has 19 of them; the other 9 come from Gen 7–9 games and were left out. |
| `T_SAVEBLOCK1_SIZE 15564` | `test/save.c` | The save-size guard test now checks our layout (smaller Pokédex arrays) |

PSS audits after these changes: `jade/reports/pss_audit_explicit_moves.md` (hand-picked movesets:
219 of 436 have a split-changed move, 119 use their weaker attack stat) and
`jade/reports/pss_audit_all.md` (all 1825 trainer mons: 907 flagged, 549 weaker-stat).

## Goals

### 1. Faster text and animations, music at normal speed (done, checked in game 2026-12-07)

Music runs in the VBlank interrupt (`m4aSoundMain` in `src/main.c`), independent of game
logic. Anything we speed up in the game loop leaves the music alone, unlike emulator fast-forward.

| Piece | What was built | Where |
|---|---|---|
| Text | Options > Text Speed: **SLOW / MID / FAST / INSTANT**. The engine already supported Instant; the menu now offers it. | `src/option_menu.c` |
| Battle animations | Options > Battle Scene: **x1 / x2 / x4 / x8 / OFF** (D5). While a battle animation plays, the main loop runs the frame's logic N times and draws once. Sped up: move, status and stat animations, hit flash, ball throws, send-outs, the encounter transition on the field, the battle intro (background slide, wild Pokémon appearing) and a Pokémon fainting (cry to "fainted!" message). OFF skips move animations as in vanilla, and runs the rest at x8. | `src/battle_anim_speed.c`, `src/main.c: RunExtraBattleAnimFrames` |
| Sound at x2/x4/x8 | Music keeps its normal speed. Sound effects started while a sped-up animation plays are **muted** and come back when it ends (user decision, 2026-12-07: overlapping effects were too messy). Cries and the low-HP alarm still play. | `src/sound.c: PlaySE*`, `BattleAnimSpeed_MuteSfx` |
| Battle message pauses | Kept at vanilla `B_WAIT_TIME_MULTIPLIER 16`: with Instant text the pause is the only reading time. Can be lowered later. | `include/config/battle.h` |
| HP/EXP bars | `B_FAST_HP_DRAIN`, `B_FAST_EXP_GROW` (already TRUE) | `include/config/battle.h` |

How the speed-up stays safe:
- Extra passes run only on the battle screen (or during the field encounter transition), only while
  an animation plays, and never in link battles.
- Button presses count in the first pass only, and extra passes skip the text printers, so text
  keeps its speed and the "press A" arrow blinks normally.
- A frame budget (scanline counter) stops the passes before the next VBlank, so heavy animations
  slow down rather than tear.
- Palette fades and other VBlank-paced effects keep their pace; everything else plays N times faster.
- Engine fix found by the tests: a finishing hardware palette fade flipped its 1-bit "finishing" flag
  on every extra update and could hang an animation (Psychic) forever. `palette.c:
  UpdateHardwarePaletteFade` now waits for VBlank once the fade is finishing.
- Tests: `test/battle/jade_anim_speed.c` (x8 moves finish without leaks and mute their sound effects;
  a faint at x8 lets the battle go on; OFF runs the rest at x8; x1 runs no extra passes and mutes
  nothing). The whole move-animation suite was also run once at x8.
- Headless check of the real ROM (boot-into-battle ROM in `mgba-rom-test`, 2026-12-07), x1 → x8:
  encounter transition 89 → 34 frames, intro 377 → 66, Snore animation 93 → 12, a faint about 80 → 10.
  Every sound effect started during a sped-up animation was muted.

Save: `optionsAnimSpeed:2` took 2 of SaveBlock2's 4 padding bits in the options word, so the layout
is unchanged and old saves load at x1.

### 2. Physical/special split and trainer move re-evaluation (closed 2026-12-15: nothing left to fix, G15-b)

- The split is on: `B_PHYSICAL_SPECIAL_SPLIT GEN_LATEST`, with modern move data (D1).
- `jade.py pss-audit` lists every trainer Pokémon whose damaging moves are on its weaker attack stat
  or changed category under the split.
- Work order: gym leaders, Elite Four and Champion first, then rivals and evil-team admins, then
  route trainers. Changes go to the Normal team in `src/data/trainers.party`. The user signs off per batch.
- What gets fixed: a move whose category the split changed **and** that now uses the Pokémon's
  weaker attack stat. Moves already on the weaker stat in vanilla stay (Normal = vanilla). Losses of
  about 20% or less stay too. The fix is the move closest to vanilla damage, Gen 4+ moves allowed
  (G2-a). Damage is compared as base stat x power x STAB x accuracy against vanilla.
  `py jade/tools/pss_batch.py "<trainer regex>"` lists the hits with ranked replacements.
- Every trainer mon now lists its moves: the 1389 that used default level-up moves were written out
  with their Emerald moves, so the switch to ORAS learnsets (D6) left Normal teams unchanged.
- **Batch 1 done (2026-12-07):** first gym fights, Elite Four, Wallace. 58 mons, 7 hit, 4 changed:
  Wattson's Voltorb Spark → Charge Beam (55% → 77% of vanilla), Phoebe's two Banette Shadow Ball →
  Shadow Claw (72% → 88%), Wallace's Gyarados Hyper Beam → Giga Impact (48% → 100%). Kept: Phoebe's
  Sableye (87%) and Dusclops (86%) Shadow Ball, Glacia's Sealeo Ice Ball (80%).
- **Batch 2 analysed, not applied** (paused, G2-b): gym rematches, rivals, Wally, Aqua/Magma, Steven.
  Proposed: Hyper Beam → Giga Impact (Roxanne 5 Aerodactyl, Norman 2–5 Slaking, Winona 5 Dragonite);
  Shadow Ball → Shadow Claw (Norman 2–5 Slaking, Steven's Metagross); Bite → Snarl (Wattson 2–5
  Manectric); Mud Shot → Bulldoze (rival Marshtomp, Route 110/119/Lilycove); Ancient Power → Rock Tomb
  (Steven's Armaldo). Open: keep moves at 75–80% (Crobat Air Cutter, rival Grovyle Leaf Blade/Pursuit)
  and the rival's Lv15 Mudkip Mud-Slap? Re-run `pss_batch.py` before applying.

### 3. More Pokémon available (built: 430/430 reachable; the user places items, extra statics and story next)

- Pool (D2): all 386 Gen 1–3 species plus the 44 later relatives. Goal: every one obtainable.
- Encounter tables: `src/data/wild_encounters.json` is **generated** by `jade.py placements apply` from the
  vanilla file (tag `expansion/1.18.0`) plus `jade/input/placements.json`. Don't edit it by hand or in
  Porymap's Wild Pokémon tab: the next apply overwrites it. Change placements.json (the placer) instead.
- Static gifts/encounters: `data/maps/<Map>/scripts.inc`.
- Gen 4+ evolution methods need items or places Emerald lacks (Electirizer, Magmarizer, Protector,
  Reaper Cloth, Dubious Disc, Razor Claw/Fang, Dusk/Dawn/Shiny Stone, Oval Stone, moss/ice rocks,
  magnetic field, "knows Ancient Power", Black Augurite, Peat Block…). Each must be placed or remapped.
- Tools: `jade.py where <species>` and `jade.py route <map>`.
- Deliverable: an availability sheet, species → where/how, checked against the pool.
- **Sheet done (2026-12-08):** `py jade/tools/jade.py avail` writes `jade/reports/availability.md`
  (tool: `jade/tools/availability.py`; `jade.py dump` now also exports evolutions, egg groups, gender
  ratios and wild held items). It counts Emerald maps only, follows evolutions (items, moves, maps,
  regions, trades) and breeding (incense, Ditto), and lists the items no source gives.
  Result: **236 of 430** obtainable; 194 missing in 97 families. Most are Kanto/Johto families Emerald
  never had (Bulbasaur… Larvitar), the version exclusives Emerald lacks (Surskit, Meditite, Roselia,
  Zangoose, Lunatone), the legendaries and mythicals outside Hoenn, the Gen 4+ relatives of missing
  families, and evolutions blocked by items no Emerald source gives: Dawn Stone (Gallade, Froslass),
  Linking Cord (Alakazam, Machamp, Golem), Protector, Reaper Cloth, Razor Fang, Peat Block, and the
  Pure/Rock/Odd Incense. Farigiraf needs Twin Beam, which Girafarig can't learn. Obstagoon, Perrserker,
  Cursola, Sirfetch'd, Mr. Rime and Clodsire need regional forms that nothing gives. One per game:
  Hoenn starter, Johto starter, Root/Claw fossil, Latias/Latios.
- **Placement decided (2026-12-08, G3-a to G3-d):** the user places each missing Pokémon and each
  legendary personally, opens the Mystery Gift islands, and wants the evolution items both found and sold.
- **Placement tool built (2026-12-08):** `py jade/tools/jade.py placer` serves a local page
  (`jade/tools/placer.py`, `jade/tools/placer/index.html`, 127.0.0.1:8765). It shows the Hoenn region
  map drawn from the game's own tiles, with a pin for each dungeon and buttons for the off-map islands.
  On the left are the 430 Pokémon in the pool plus the regional forms, coloured by status: obtainable,
  planned, not obtainable, or lost. The list filters by status, generation, type and forms (each chip shows
  how many it holds) and groups by generation or by family, so a whole line is always seen together. Clicking one shows where it is found now and why it can't be had.
  Drag it (or pick it up and click) onto a wild slot of any table, a new table, or a map's static/gift box.
  Every change saves to `jade/input/placements.json` and reruns the availability check with the
  placements on top. The check counts evolutions and breeding, so the whole family turns obtainable
  at once, and the page warns when a replaced slot was the last source of something.
  The islands count as reachable here (G3-b). Morning / Day / Evening / Night tabs edit the time-of-day
  tables (G3-e); placements.json keeps them under `wild_times`. `--file <path>` serves another placements file.
  Static encounters get a tile: "Show map" draws the map from its tilesets (`jade/tools/mapview.py`) and
  the user clicks or drops onto a tile. Red tiles can't be used (objects, wandering NPCs' areas, trainers'
  sight lines, cutscene paths traced from the map's `applymovement` scripts, warps, triggers, hidden items,
  tiles under roofs or treetops); blocked tiles are dark, water is blue (Surf only), and tiles that look walled
  off are yellow (a warning). Each static stores x, y and the tile's elevation.
- **Apply step built (2026-12-09):** `py jade/tools/jade.py placements apply` (then build) writes, from
  placements.json: `src/data/wild_encounters.json`, `data/scripts/jade_statics.inc` (one battle or gift script
  per static, the new-game and Hall of Fame hooks), `src/data/jade_special_abilities.h`, the static objects in
  each map.json (`LOCALID_JADE_STATIC_<n>`, own sprite), their hide/caught flags in `include/constants/flags.h`
  (from 0x25 up, ids kept in `jade/data/static_registry.json`) and `test/jade_statics_generated.c`.
  `placements check` shows what would change. Rules: G3-h. The placer refuses to save from a page loaded
  before placements.json changed on disk (409: reload the page), so a stale tab can't undo an outside edit.
- **Tickets and shops built (2026-12-09, G3-i):** the four event tickets come from post-game NPCs; Slateport
  market and the Lilycove Department Store sell the evolution items. Twin Beam at Lv32 for Girafarig (G3-d).
  `jade.py avail`: **430 of 430**, and every one-per-game choice (starters, fossils, Latis) is also found
  another way. Islands count as reachable once a game script sets their ferry flag.
- **Item mode built (2026-12-09, G3-i):** the placer's left panel switches between Pokémon and Items. The item
  list filters by evolution items, no source yet, placed by you, or all; drag an item onto a map tile, or click it to
  pick it up and click a tile or a place's Items box. Each map block's Items box also takes a typed item name and sets
  item ball or hidden item and how many (● ball, ✦ hidden on the map preview). Saved under
  `items` in placements.json; `placements apply` writes an item ball as a map object (`LOCALID_JADE_ITEM_<n>`,
  `Common_EventScript_FindItem`, at most 15) and a hidden item as a bg_event, each with its own flag
  (`FLAG_JADE_ITEM_<n>`; a hidden item's is 0x1F4 or more). 165 free flags are left for items.
- **Mega Stones and extra flags (2026-12-26, G3-l):** the placer's item list has a **Mega Stones** filter: the 53
  stones whose Pokémon are in the game, each tagged with that Pokémon (⚠ when it can't be caught in Jade yet).
  A placed Mega Stone (ball or hidden) **starts hidden and appears when Zinnia gives the Mega Ring** (G19-j; it was the
  Theta chapter's end): `placements apply` sets its flag in `JadeStatics_EventScript_OnNewGame` and clears it in
  `JadeStatics_EventScript_OnMegaRing` (called in Zinnia's win scene). A Mega Stone item ball is drawn as the Mega
  twinkle (`OBJ_EVENT_GFX_JADE_MEGA_TWINKLE`), not a Poké Ball. The free flags below the trainer flags had run out (the Granite Cave B2F Kadabra
  couldn't be applied), so 512 **extra flags** (0x960–0xB5F) live in SaveBlock3 (`jadeExtraFlags`, 64 bytes,
  appended: older saves load them unset); `placements apply` gives them out after the old pool and names them in a
  generated block of `flags.h`. The stones themselves are the user's to place.
- **Evolution items placed (2026-12-09, G3-j):** every evolution item the pool uses (30) can be found at least
  twice, counting vanilla finds; shops don't count. 39 item balls in placements.json (note "evolution item", chosen by
  Claude at the user's request, on dead ends away from entrances, checked against NPCs, sight lines, cutscene paths
  and HM gates) and 12 NPC gifts in `data/scripts/jade_gifts.inc` (flags `FLAG_JADE_GIFT_*`, 0x2A0–0x2AB; test
  `test/jade_gifts.c`). Every item has a copy before gym 6. The later ones are all second copies: the new Shoal
  Cave Ice Stone and Seafloor Cavern Deep Sea Scale, and the vanilla Mossdeep King's Rock and Space Center Sun Stone. Prism Scale has one
  item ball (Route 119); its second copy is kept for a side quest the user will write.
- Next: the user places items, extra statics and story of their own.

### 4. TMs never run out (done, needs check)

- `I_REUSABLE_TMS TRUE`. To check in game: TMs show no quantity, and TM shop prices make sense
  for a one-time purchase.

### 5. Difficulty tiers: Easy, Normal (vanilla), Hard, Radical (done, checked in game 2026-12-08)

Built 2026-12-07 (decisions G5-a to G5-f). A **new-game settings screen** after Birch's speech
(`src/jade_run_settings.c`) picks the tier and Nuzlocke On/Off, locked for the run (D4). The choice is
applied at the end of `NewGameInitData`. The tier lives in `VAR_JADE_DIFFICULTY` (0x404E, was unused),
stored counted from Normal so saves from before goal 5 read as Normal. Nuzlocke is `FLAG_JADE_NUZLOCKE`
(0x20) and does nothing until goal 5b. Rules are in `src/jade_difficulty.c`:

| Tier | Trainers without a team for the tier | AI | Rules | Level cap (hard: no EXP, no Rare Candy past it) |
|---|---|---|---|---|
| Easy | Normal team, levels −10%, IVs 0 | vanilla | vanilla | none |
| Normal | vanilla | vanilla | vanilla | none |
| Hard | Normal team, levels +10%, IVs 31 | + smart AI | Set style forced, no bag in trainer battles | next gym leader's Hard ace (Roxanne 17 … Wallace 64) |
| Radical | Normal team, levels +20%, IVs 31, 252/252/6 EVs in its best three base stats | + smart AI + prediction | same as Hard | vanilla aces: 15, 19, 24, 29, 31, 33, 42, 46, 58 |

- A trainer with a block for the tier (`Difficulty: Hard`, `Difficulty: Radical`…) plays it as
  written, AI and rules still apply. Radical does not fall back to Hard teams.
- Partner trainers (Steven at Mossdeep) are never boosted. Wild Pokémon are unchanged.
- Levels round to the nearest level. The cap after the 8th badge is the Champion's ace.
- Teams (G5-i, 2026-12-10): built on the **team editor page**, `py jade/tools/jade.py trainers` (127.0.0.1:8767,
  `jade/tools/teams.py`, `jade/tools/teams/index.html`). Columns open left to right: group (Elite Four, gym
  leaders, rivals, Team Aqua and Magma, strong trainers, special, everyone else) > trainer (rematches and the
  rival's three starter versions are one entry with fight chips) > team for the tier picked in the header >
  one Pokémon > one editor (species, moves, ability, held item, nature, IVs and EVs, the trainer's items).
  An automatic tier shows the boosted Normal team; the first change makes it the tier's own team. Saves
  `jade/input/trainers.json`; `jade.py trainers apply` writes the blocks into trainers.party, each with a
  comment holding the block it replaced, and puts that back when a team leaves the file. Showdown pastes
  still work (`jade.py apply`, or Import on the page).
- Options menu (user feedback 2026-12-08, G5-g, G5-h): greyed-out, read-only rows show the run's
  DIFFICULTY and NUZLOCKE. A on one opens an overworld-style dialogue box: the tier and its description,
  or with Nuzlocke on, its rules one per page. The menu scrolls (9 rows, 7 visible).
- Tests: `test/jade_difficulty.c` (11 tests).
- The user's playtest (2026-12-08): difficulty works, the settings screen looks good. To check: the
  Options rows and their dialogue boxes.

### 5b. Nuzlocke mode and lost runs (built; park map is a placeholder; design in jade/docs/design/NUZLOCKE.md)

A separate toggle that stacks with any tier, locked for the run (D3, D4). Rules (2026-12-07):
death on faint, first encounter per area, dupes clause, shiny exception, forced nicknames.
Losing a run sends **every Pokémon caught that run** (dead, alive or boxed) to a **park in Littleroot**,
as the species it was when caught, with the nature, IVs and shininess it had at death or when the run was
lost (N-10). Starter, gifts, trades, eggs and fossils never go there (Q-a, Q-b).
The park holds only the last lost run. The next run may catch **one** of them, only if it is a
Nuzlocke run: a Safari-style battle with no player Pokémon, a Park Ball that always catches, and a fresh
Lv5 Pokémon with its natural moveset and its kept nature, IVs and shininess. Non-Nuzlocke runs see the park map, empty. Dead Pokémon are
released after the battle. After a lost run the player picks Nuzlocke on/off and the difficulty again.
The run then resets: name, gender, trainer ID, options and the park are kept; items, flags, Pokédex,
party and PC are reset; the game restarts in Littleroot with the intro done (N-6). All rules agreed; ready to build after goal 5's
settings menu. Flowcharts: `jade/docs/flows/20-*`, `21-*`.

- Built 2026-12-08 (build steps 2 and 3, decisions N-1 to N-3): the battle rules in
  `src/jade_nuzlocke.c`. Deaths only in battles where losing whites out; an "is dead" message saying
  where the held item goes (bag, or lost on Radical); release after the battle; Revives refused; a win
  with nobody left alive counts as a loss. Catch log, forced nickname, area rule from the Pokédex on,
  dupes clause, shiny exception, gifts use up their area. New SaveBlock3 fields (catch log, park list,
  area bits); SaveBlock1/2 unchanged, older saves load them empty.
- Built 2026-12-08 (step 4, N-4): losing a run. A whiteout with Nuzlocke on moves the catch log to the
  park list, saves the loss at once, shows "journey ends" on a black screen, then NEXT RUN SETTINGS. The
  run reset keeps name, gender, trainer ID, options and the park; the new run is saved at once. A New
  Game from the title keeps nothing.
- The user's playtest (2026-12-08): items and saves work. Changed after it: the starter no longer uses
  up Route 101 (N-5); the next run starts in the middle of Littleroot with the clock set and the rival
  met, Birch's rescue next (N-6, `data/scripts/jade_nuzlocke.inc`).
- Built 2026-12-08 (steps 5 and 6, N-7): the Littleroot park (`src/jade_park.c`,
  `data/maps/LittlerootPark`). A placeholder 20×20 map behind a gate on Littleroot's west side
  (N-8; open-sided since 2026-12-09). Park Pokémon keep appearing in its tall grass while the player is there, any species of the
  park list (N-9); touching one starts a Safari battle with Ball / Run and a Park Ball
  that always catches a fresh Lv5. The catch is logged, nicknamed, leaves the park list and uses up the
  run's one pick. A park Pokémon taken before the starter moves behind it before Birch's battle, and the
  start menu shows POKéMON for it. The "journey ends" text has a park page.
- Built 2026-12-08 (N-10): park Pokémon keep their nature (with mints), IVs (31 where hyper-trained) and
  shininess. The catch log and park list hold 6-byte records, 100 each; each caught Pokémon carries its
  log index in 8 unused bits of its data, so its entry is updated when it dies and when the run is lost
  (party, PC, Day Care). SaveBlock3 is now 1240 of 1624 B; saves from the first layout are converted on
  load (their park Pokémon keep random stats). SaveBlock1/2 unchanged.
- Tests: `test/jade_nuzlocke.c` (18), `test/jade_park.c` (10), `test/battle/jade_nuzlocke.c` (3),
  `test/battle/jade_park.c` (1). The park's own battle can't run in the battle test runner: it needs the
  user's playtest.
- Next: the user's playtest of the park; the user redraws the map in Porymap ([PARK_MAP.md](PARK_MAP.md)).

### 6. Movepool changes (the user's pass done and applied 2026-12-10)

- **Applied (2026-12-10):** the user finished the movepool page. `movepools apply` wrote 80 level-up lists,
  abilities for 61 species and base stats for 38 (Ledian's final line is 90/100/80/35/85/110). Built and
  dumped, so the team editor's species data, stats and legality follow it. Nine vanilla tests depended on
  the old Zigzagoon, Slaking, Pidgeot, Raichu, Zangoose and Grovyle; each now sets the vanilla numbers it
  needs (marked `Project Jade (G6)`). Later movepool edits need the same apply, build and check.
- **Movepool page built (2026-12-09, G6-a):** `py jade/tools/jade.py movepool` serves a local page
  (`jade/tools/movepools.py`, `jade/tools/movepool/index.html`, 127.0.0.1:8766). Per Pokémon in the pool:
  its lists in this game (level-up with editable levels, TM/tutor, egg), the moves it could legally learn
  (any generation's level-up, egg, pre-evolutions, TM/tutor/event in other games, with a suggested level),
  and every move (illegal ones marked, still allowed). Drag, buttons, or click-then-click to add. It saves
  `jade/input/movepools.json`; `jade.py movepools apply` rewrites only the edited arrays in `gen_6.h` and
  `egg_moves.h` (marked `// Project Jade (G6)`) and adds/removes keys in `all_learnables.json`, then build.
  Apply and the page warn when a species loses the move it needs to evolve (Girafarig: Twin Beam).
  Teachable additions only take moves that are TMs or tutors in this game. Forms sharing a list are named
  on the page ("Same lists as").
- **Family flow (2026-12-09, user: "I expect its evolution to also have it"):** with "Changes flow to
  evolutions" on (default), every level-up or TM change to a Pokémon is repeated down its evolutions. Levels
  are shifted by the nearest move both ORAS lists share (Bulbasaur Double-Edge 27 → Ivysaur 31, so a move
  added at 27 lands at 31). Changes made earlier, or with flow off, show on the evolution as a "From
  <pre-evolution>" panel (take / take all / skip; skips are kept in movepools.json `dismissed`), and the
  list's "↓ Waiting" filter finds them. Egg moves don't flow (only the first stage has them).
- **Speed features (2026-12-09, the user's picks):** review marks (D = done and next, a counter, "not reviewed"
  filter; in side-by-side mode D marks the whole family); undo/redo (Ctrl+Z / Ctrl+Y, one step per action,
  flowed changes included); families side by side (every stage's level-up list next to each other, rows
  draggable between stages); power · accuracy · PP shown under every move; sorting by level, name, type, power,
  accuracy, PP or legal-first; tags where it already has a move (Lv ✓ / TM ✓ / Egg ✓, and TM on level-up rows);
  an added attack is placed by power (after the last weaker attack, before the first stronger one), a status
  move at its level in other games; rows drag to reorder and a move dropped between two rows takes a level
  between theirs; a level-curve strip (gym and Elite Four ace levels from trainers.party, STAB dots, the
  levels a stage is used at) with warnings for STAB gaps and physical/special mismatches; "Gen 7 / 8 / 9"
  buttons replace the level-up list with that game's (each evolution takes its own with flow on).
  Z-moves and Max moves are left out of "All moves".
- **Move availability (2026-12-09, user asked to hide moves that aren't in the expansion or aren't animated):**
  checked in 1.18.0: every move from Gen 1 to 9 is implemented (none uses `EFFECT_PLACEHOLDER`) and has its own
  animation; only the G-Max moves have "ANIM TODO", and Z/Max moves are already hidden. The page now shows each
  move's generation and has a "Moves up to Gen N" filter for the right-hand columns. Five moves fail for anyone
  but their owner and carry a warning: Dark Void (Darkrai), Aura Wheel (Morpeko), Hyperspace Fury (Hoopa
  Unbound), Burn Up (Fire types), Double Shock (Electric types) (`LOCKED` in `movepools.py`).
  Colours (user, 2026-12-09: illegal moves are wanted sometimes): an illegal move is orange ("not legal", ◆ count
  in the list), never a warning; red ⚠ is only for real problems: a move that will fail for that Pokémon
  (e.g. Burn Up on a non-Fire type) or a lost evolution move. The list filters them separately.
- Fixed 2026-12-15 (G6-d, Hyper Drill at Lv26). Was: Dunsparce can't evolve. Dudunsparce needs Hyper Drill, which only Gen 9 learns (Lv32), and
  Dunsparce's ORAS list doesn't have it. Dudunsparce is still caught wild (Route 114). Fix offered to the user.
- Level-up: `src/data/pokemon/level_up_learnsets/gen_6.h` (ORAS learnsets are active, D6).
- TM/tutor compatibility: `src/data/pokemon/all_learnables.json` → generated `teachable_learnsets.h`.
- Egg moves: `src/data/pokemon/egg_moves.h`.
- Fairy moves: ORAS learnsets bring Gen 6's Fairy attacks. The Emerald Fairy pass (Q1) is retired.
  Fairy TMs added (G6-b): TM51 Dazzling Gleam, TM52 Play Rough, TM53 Moonblast, TM54 Draining Kiss
  (`include/constants/tms_hms.h`; the bag's TM pocket holds 64, now 62 used). Compatibility comes from
  `all_learnables.json` (every species that learns them by TM or tutor in some game): 98, 92, 26 and 68
  species; change it on the movepool page. Sources: TM54 Wanda's boyfriend (Verdanturf, once Rusturf
  Tunnel is open), TM52 the Day Care Lady (Route 117), TM53 an item ball on the lake island in Meteor
  Falls B1F 1R (15,12; late, past Waterfall), TM51 Lisia at the end of her Slateport show (goal 7, built
  2026-12-21). Test: `test/jade_gifts.c`.
- Verify with `jade.py learnset <species> --level N`.
- **Type and stat changes (G6-c, built 2026-12-10):** types hardcoded in `species_info/gen_1-3_families.h`, each line
  marked `// Project Jade (G6-c): was ...`. Types: Blastoise Water/Steel (Squirtle, Wartortle and Mega Blastoise stay Water); Celebi Grass/Fairy; Illumise, Volbeat Bug/Fairy; Psyduck,
  Golduck Water/Psychic; Onix Rock; Steelix Steel; Happiny, Chansey, Blissey Fairy; Gyarados Water/Dragon;
  Ledyba, Ledian Bug/Psychic; Misdreavus, Mismagius Ghost/Fairy; Sceptile Grass/Dragon; Plusle Electric/Psychic;
  Minun Electric/Dark; Glalie Ice/Dark; Huntail Water/Dark; Gorebyss Water/Psychic; Luvdisc Water/Fairy;
  Jirachi Steel/Fairy. Base stats (HP/Atk/Def/SpA/SpD/Spe): Ledian 80/85/80/35/110/110 (Atk and SpA swapped by the user on 2026-12-10), Plusle 70/60/50/110/95/120,
  Minun 70/50/60/95/110/120, Masquerain 76/50/80/120/110/100, Absol 95/130/80/50/80/90, Glalie 80/100/85/60/85/70.
  Megas and pre-evolutions not named keep theirs. The base stats were hardcoded first and then moved to the movepool
  page (`stats` in movepools.json) when the user asked for sliders the same day. Party stats are recalculated whenever a save loads
  (`JadeSave_RefreshPartyStats`, `src/load_save.c`), so an old save shows new base stats at once.
  Test: `test/jade_species.c`.
- **Abilities (G6-c):** set on the movepool page (three boxes at the top: ability 1, 2, hidden), saved as
  `abilities` in movepools.json, written by `movepools apply` into the species' entries. Masquerain: Water Bubble
  in both regular slots, Unnerve hidden. Form-changing abilities (Disguise, Zen Mode...) are flagged red when
  given to another Pokémon. Unown's can't be changed there (shared by all its forms).
- **Base stats on the page (G6-c, 2026-12-10):** six sliders at the top of the movepool page, 1-255, moving in steps
  of 5 and stopping at the original (vanilla) value, which a gold ▾ marks; ↺ per stat and "↺ all" put it back; the
  total and the change show beside them. Saved as `stats` ([HP, Atk, Def, SpA, SpD, Spe]); `movepools apply` writes
  the changed lines (`// Project Jade (G6): jade/input/movepools.json (was N)`) and puts unchanged ones back to the
  vanilla text. Exeggutor and Unown can't be changed there (their stats are written in a form the tool doesn't edit).

### 7. Custom trainers with custom sprites and teams (todo)

- Team: a new `=== TRAINER_X ===` block in `trainers.party` (`jade.py apply` once the block exists).
- Sprite: 64x64 indexed PNG, 16 colours, slot 0 = transparent, added as a new trainer pic
  (`docs/tutorials/how_to_trainer_front_pic.md`, back pic: `how_to_trainer_back_pic.md`).
- Overworld sprite: an object-event graphic (16x32 or 32x32 frames) if the trainer appears on a map.
- Placement: an object event in Porymap, trainer type set, script `trainerbattle_single` with intro/defeat text.
- The user supplies sprite art (or picks an existing class), name, class, team, map location and lines.
- **Lisia (user, 2026-12-09; G7-a).** A trainer and a possible champion (the random champion is goal 11). Her
  introduction plays as in ORAS and ends with her giving TM Dazzling Gleam (G6-b).
- **Built 2026-12-21; the user playtested the Fan Club version and approved it ("the walk feels fine, lock it
  in")** (`data/scripts/jade_lisia.inc`, KNOWLEDGE §4 "Lisia's introduction",
  `jade.py play --lisia`). After the Devon Parts are delivered, leaving Slateport by the north exit plays ORAS's
  "Lisia's Miraculous Contest Scouting", restaged as a fan meet-up outside the POKéMON FAN CLUB with a TV crew (user,
  2026-12-21): two Ace Trainers hear about it and run off, the player follows them down the city into the crowd's
  front row, a reporter interviews Lisia, Lisia and her Altaria Ali perform, the crowd chants,
  "Eenie… meenie… miney…" lands on the player, she announces them to the camera and gives TM Dazzling Gleam in
  place of the Contest Pass and Pokéblock Kit, ends the episode, the reporter hands back to the studio, and the shoot packs up (fade), leaving the player
  outside the Fan Club. Once only.
- Sources: Lisia's lines from Bulbapedia (https://bulbapedia.bulbagarden.net/wiki/Lisia/Quotes, read through epctex
  with JS rendering); the crowd's lines and the scene's order from Dragon Quill's transcript ("Pokemon Omega Ruby Day
  7", http://www.dragon-quill.net/pokemon-omega-ruby-day-7/); the trigger from https://oraswiki.com/walkthrough/part-5/.
  The two agree; Bulbapedia adds the show's title call. Jade's own lines: what
  the TM is, everything the reporter and cameraman say, the Ace Trainers' first line (the meet-up instead of "a shoot
  over there"), the Fan Club in Lisia's greeting, and "the CONTEST HALL in LILYCOVE CITY" instead of "right here". Her
  "Thanks for playing along" line is ORAS's first line inside the Contest Hall, moved to the end of the show.
- Left out (no Contest Hall in Slateport): ORAS's costume scene in the hall, the 100th-scouted-trainer line, and the
  later green-room scenes with Chaz.

### 8. Following Pokémon (highest priority) (done, checked in game 2026-12-08)

- `OW_FOLLOWERS_ENABLED TRUE`. The party lead follows the player, comes out of its own ball
  (`OW_FOLLOWERS_POKEBALLS`) and bobs while walking. Talking to it shows HGSS-style messages
  (`data/scripts/follower.inc`, `src/data/text/follower_messages.h`).
- The user's playtest (2026-12-08): following works. Still worth watching later in the story:
  cutscenes where NPCs walk into the follower, Weather Institute, Mt. Pyre summit, the Sootopolis cutscene.
- Possible extras: an Options or menu toggle (`B_FLAG_FOLLOWERS_DISABLED`), and
  `OW_FOLLOWERS_WEATHER_FORMS` for Castform.

### 9. Overworld (visible) wild encounters (medium priority) (done, needs check)

- Built in: `WE_OW_ENCOUNTERS` in `include/config/wild_encounter.h`. Spawns come from the same
  encounter tables. Per-species behaviour (`.overworldEncounterBehavior`: ignore, flee, approach…),
  repels/lures, roamers, outbreaks. Docs: `docs/tutorials/how_to_overworld_wild_encounters.md`.
- Decision Q3: **visible only**. Random step encounters are off in grass, caves and surf water.
  Fishing, Rock Smash and Sweet Scent still trigger battles directly.
- To check in game: spawn density, caves, surfing, Safari Zone, Battle Pike/Pyramid (spawn there too),
  how the follower and spawns share sprite memory, roamers (Latias/Latios) showing up as spawns.
- Shinies (2026-12-08, S-1 to S-3): new Pokémon of the player's are shiny about 1 in 2,048
  (`P_JADE_SHINY_EXTRA_ROLLS` 3 in `include/config/pokemon.h`: 4 rolls of 1 in 8,192; `SHINY_ODDS` is
  unchanged, so earlier Pokémon and trainers' Pokémon keep their shininess). A shiny overworld Pokémon
  shows its shiny sprite, appears with a sparkle and the shiny sound (`WE_OWE_SHINY_SPARKLE`) and never
  despawns while the player stays on its map (`WE_OWE_PREVENT_SHINY_DESPAWN`): not off-screen, not by
  Repel, not by its flee/notice behaviour, not when an NPC walks into it (the NPC is blocked), and a
  removal to free an object slot or sprite palette takes every other overworld Pokémon first
  (`GetOWESlotToForceRemove`). It stays through a save. It is gone after its battle (run or knocked out)
  and when the player leaves the map. Not in the Littleroot park, whose shinies are park entries that
  take turns. Tests: `test/jade_shiny.c` (4).
- Reachable spawns and cutscenes (2026-12-23, S-4 and S-5): `src/jade_spawn_reach.c` keeps a flood fill of what
  the player can reach (31x25 tiles around them, in their mode: land, surf or underwater), spread over several frames;
  `TrySelectTileForOWE` and the DexNav spawn use only reached tiles. A cutscene from a trigger tile or the map's own
  frame script sends every generated Pokémon off first (`OWE_DespawnForCutscene`), shinies and the DexNav target stay.
  Playtested OK by the user (2026-12-23, after a fix for stairs). Also the upstream fix for surfing spawns that reset every step in towns (PR #11259).
- Later polish: per-species behaviours (flee/approach) via `.overworldEncounterBehavior`.
- VRAM: followers and many visible spawns share sprite memory. `OW_GFX_COMPRESS` is `OGC_FAST`,
  which the docs recommend for this.

### 10. Side stories (the rogue Zorua arc: meeting 1 built 2026-12-09, meetings 2-6 built 2026-12-22, meeting 7 built 2026-12-23, meeting 8 built and playtested 2026-12-24; plan in `jade/docs/design/ZORUA_ARC.md`)

Resources (measured 2026-12-09, before part 1 took one var and one flag): 22 free story vars (`VAR_UNUSED_0x…`, one stage counter per arc), 205 free
general flags (shared with placed items and statics), 70 more system flags and 52 daily ones, temporary
flags/vars per map, 384 B left in SaveBlock3, 15.6 MiB of free ROM, an overworld sprite for every species.
The var count is the practical cap: about 22 elaborate arcs, more if small ones share a var.

**Rogue Zorua, part 1 (decision G10-a):** Oldale to Petalburg Woods. Later encounters lead to it joining the
player in Sootopolis (meeting 8, G10-j; first planned at Victory Road).
1. Route 102, the first time the player walks in from Oldale (triggers 3 tiles in, x=46, rows 8–13, where
   the trees leave room to circle; on rows 8 and 13 the player first steps to 9 or 12): a "Mew" runs in from
   the left edge of the screen (x=39) straight at the player, circles them, and runs back left out of sight.
   The player's TM case (the bag's TMs & HMs pocket) is gone. A save already past Scott skips part 1.
2. Petalburg City, Scott's first meeting: after Scott leaves, the Mew shows at the city's west edge (x=0,
   the player's row, or row 12 when trees are in the way), hops, and runs off west before the player can
   move.
3. Petalburg Woods, entering by the west south door (16,38) only: a Mew stands at 20,34 and runs right,
   out of view. By the east door the player just finds it waiting (step 4).
4. Petalburg Woods 38,35 (next to the hidden Potion), facing right: talking to it shows "…", it turns into
   Zorua and a wild battle starts.
5. After the battle the TM case is back.

Rules:
- Zorua: the only one in the region (no wild ones; Zoroark breeds more). Lv8 in the Woods; max IVs and a
  Naughty nature in every encounter, so it is the same individual; knows Thief at first meeting.
- The Woods battle: can't be caught or run from. Zorua's HP can't drop below 10% of its max, from any
  damage; when it reaches 10% it flees at once. Anything it steals with Thief is returned with the TM case.
- While the case is gone the bag doesn't show the TMs & HMs pocket. TMs got in the meantime still go into
  it, and the bag, shop Sell, PC deposit and party Give screens never land on the hidden pocket.
- Nuzlocke: chase battles don't use up the area's encounter, but faints still count as deaths. The
  final catch at Victory Road is guaranteed.
- Thief: a wild Pokémon can't steal in this engine (`CanStealItem` refuses a wild foe), so Zorua's Thief only deals damage and there is nothing to return. Any item a
  battle takes comes back anyway (`B_RESTORE_HELD_BATTLE_ITEMS`).
- The bag's five pocket dots still show the TM pocket's dot while it is hidden (cosmetic).
- Playtest (user, 2026-12-09, with the `play --rogue` test ROM): the plot scenes worked. The two
  trucks in Littleroot and talking to Scott before Norman's gym were test-ROM setup bugs, not part 1:
  the test save now sets only the flags the vanilla story has set by Oldale (the intro, Route 101,
  Birch's Pokédex, the rival's running shoes) and leaves Petalburg untouched, so Norman and Wally's
  tutorial come first. `test/jade_debug_battle_test.c` checks this. The part 1 scenes change no vanilla
  story flag: they use only `VAR_JADE_ROGUE_ZORUA`, `FLAG_JADE_CHASE_BATTLE`, `FLAG_JADE_NO_RUNNING`
  and temp flags 1D–1F.

How it is built:
- `P_FAMILY_ZORUA` is on (only that family; the Pokédex already reaches #980, so no save change). Hisuian
  Zorua and Zoroark come with it but have no source. `jade.py avail` skips `jade_rogue.inc` (the chase
  battle can't be caught), so Zorua and Zoroark show as missing until part 2.
- `VAR_JADE_ROGUE_ZORUA` (was `VAR_UNUSED_0x4083`) holds the stage: 0 none, 1 stolen, 2 seen in Petalburg,
  3 ran off in the Woods, 4 returned (`include/constants/jade_rogue.h`).
- `FLAG_JADE_CHASE_BATTLE` (was flag 0x4D) is `WE_FLAG_NO_CATCHING` and marks a chase battle
  (`src/jade_rogue.c`): damage to the wild Pokémon is clamped at its floor (`GetAdjustedDamage` for moves,
  `healthbarupdate`/`datahpupdate` for everything else), it flees (`B_OUTCOME_MON_FLED`) after the action
  that brought it there or at the end of the turn, and the Nuzlocke area rule skips the battle. The script
  also sets `FLAG_JADE_NO_RUNNING`. Both flags are cleared after the battle and on a whiteout.
- The bag skips the TM pocket while the stage is 1–3 (`src/item_menu.c`).
- Scenes: `data/scripts/jade_rogue.inc`. The cutscene Mews and the Zorua are map objects hidden by
  `FLAG_TEMP_1D`–`1F`, set in each map's OnTransition and shown with `addobject`.
- Tests: `test/jade_rogue.c` (5), `test/battle/jade_rogue.c` (4).

**Rogue Zorua, meeting 2: Granite Cave (decision G10-d, built 2026-12-22, playtested OK by the user the same day):**
1. Entering Granite Cave 1F after meeting 1: Zorua waits three tiles up (37,9), giggles, steps back and leaves an
   item ball, the Twisted Spoon, then runs off west into the cave. The player can take the spoon or leave it.
2. B1F, the one-tile corridor (x 3, y 16-18) on the way to the ladder up to Steven: stepping in, a raging
   Kadabra teleports in front of the player. With the spoon in the bag it glares at it; without, it blames
   the player anyway. A wild battle, Lv16, Inner Focus, Confusion/Kinesis/Disable; the area's Nuzlocke rule.
3. Beaten: it teleports away and the player keeps the spoon. Caught: it holds its spoon (the bag's, or the one
   still lying at the entrance, goes with it). Ran: it stays in the corridor until the player leaves the floor.
4. Then Zorua pops up where the Kadabra stood, giggles at the player and runs off down the corridor: "That
   ZORUA set you up!"
- Built: KNOWLEDGE §4 "Rogue Zorua, meeting 2"; `jade.py play --granite`. Tests: `test/jade_rogue.c` (+2),
  `test/battle/jade_rogue.c` (+2), `test/jade_debug_battle_test.c` (+1). Headless replay: both scenes run to the
  end (the beaten ending; the caught ending is covered by the catch test).

**Rogue Zorua, meeting 3: Slateport's pier (decision G10-e, built 2026-12-22, playtested OK by the user the same day):**
1. After the Devon Parts are delivered (and Scott's talk outside the museum), the next Slateport moment at stage
   KADABRA: a sailor shouts that Team Aqua has grabbed a Pokémon on the pier, and the screen fades to the pier east
   of Stern's Shipyard.
2. An Aqua grunt's Tentacool has Zorua wrapped up at the pier's end. Worn out, its illusion flickers to a Wingull
   and back. The grunt wants it for his boss ("Must've come from overseas"). There is no grunt battle.
3. The player fights the Tentacool as a wild battle (Lv16, Wrap/Acid/Supersonic/Poison Sting): no Bag, no Poké
   Balls (the R shortcut included), no running; it isn't the area's Nuzlocke encounter. A loss whites out as usual
   and the scene plays again on the next visit.
4. Won: the grunt calls the Tentacool back and runs off. Zorua slips free, stares at the player, looks out to sea
   and runs off. The sailor: it came in on a cargo ship months ago with a traveler from far away (Zinnia,
   unnamed), jumped ship before docking and has been alone at the docks since.
- Built: KNOWLEDGE §4 "Rogue Zorua, meeting 3"; `jade.py play --net`. Tests: `test/jade_rogue.c` (+3),
  `test/jade_debug_battle_test.c` (+1). Headless replay: the whole scene (call, pier, battle won, ending).

**Rogue Zorua, meeting 4: Meteor Falls (decision G10-f, built 2026-12-22; playtested "works" after the vision's rework, pushed ee0dda162b):**
1. At the end of the vanilla Magma/Aqua scene (meeting 3 done), the real Prof. Cozmo walks up from the crater,
   says his vanilla lines plus "I'd better go home to FALLARBOR", and walks out toward Route 114. He is home from
   then on (his wife says how sorry she feels for him, instead of "he went to Meteor Falls").
2. A second "Prof. Cozmo" stands in the north-east nook under a shaft of light (24,13), every visit until the
   player talks to it. It is optional.
3. Talked to: "…Zoru." It gazes up the light and the screen whites out into a vision through Zorua's eyes: Sky
   Pillar's summit, open to the sky: Rayquaza rises and hovers, a dark shadowy orb (Deoxys, never shown or named)
   glides in on a straight diagonal to hover below it, Rayquaza fires a beam of light straight down, the shadow slips
   left and strikes it (flash, shake); Rayquaza curls up and sinks with a weak cry. "Far above the clouds… something is fighting." White
   back to Meteor Falls: the illusion has dropped. Zorua looks at the player (the follower shows "?"), steps aside
   leaving a Star Piece item ball where it stood, and walks off east: "ZORUA left without playing a single trick…"
- Built: KNOWLEDGE §4 "Rogue Zorua, meeting 4"; `jade.py play --meteor`. Tests: `test/jade_rogue.c` (+2),
  `test/jade_debug_battle_test.c` (+1). Headless replays: the vanilla scene with Cozmo leaving; the talk, the vision
  and the return, Star Piece picked up. Not replayed: the follower's "?" (no follower in the test boot).

**Rogue Zorua, meeting 5: the Weather Institute (decision G10-g, built 2026-12-22, playtested "works"):**
1. While Team Aqua holds the Weather Institute, the first time the player steps off the stairs on 2F (meeting 3
   done; meeting 4 is optional), a "Shelly" comes up the stairs behind them: "Out of my way, kid!" She shoves the
   player aside and orders the two grunts by the stairs to Mt. Pyre. They run down the stairs and are gone for good,
   unbattled (no EXP or money from them).
2. The fake slips beside the bookshelf. The real Shelly storms out of the back room: "Where did my GRUNTS go?! Who
   sent my team away?!", looks around, calls them useless and goes back. Her battle is vanilla's.
3. The fake flickers into Zorua, which winks (the followers' music-note emote; the follower shows "!"), dashes down
   the stairs past the player: "It was ZORUA! It got two of the GRUNTS out of the way… …for you?"
- Built: KNOWLEDGE §4 "Rogue Zorua, meeting 5"; `jade.py play --shelly`. Tests: `test/jade_rogue.c` (+1, six
  cases), `test/jade_debug_battle_test.c` (+1). Headless replay: the whole scene. Not replayed: the follower's "!".

**Rogue Zorua, meeting 6: the Magma Hideout (decision G10-h, built 2026-12-22, playtested "works"):**
1. On the Magma Hideout's 4F, once meeting 5 is done and while Tabitha is unbeaten, two extra grunts stand near him:
   one beside him ("…Zoru-- er. Move along.") and one on the corridor up to him ("…Don't mind me. Just guarding.").
2. Stepping onto the corridor's top row (23-25,9) starts it in place of his trainer sight: Tabitha walks up and wants
   a fair fight, a double battle with his team's size on each side (4 on Normal and Easy, 5 on Hard, 6 on Radical).
   The grunt beside him walks to the player's side ("Make it fair, then. I'll stand with the kid."), spins and
   becomes Zorua (white flash, music-note emote). The grunt behind the player shows "!".
3. The player chooses one fewer than Tabitha's team (as for Steven's multi battle; fewer is allowed, a cancel asks
   again); Zorua leads them: Lv30 on Easy/Normal, 34 on Hard, 35 on Radical, meeting 1's Zorua (Naughty, IVs 31,
   Dark Pulse, Fake Tears, Taunt, Mimic, Illusion). Tabitha's battle is a double battle on every difficulty now.
4. When the battle ends, won or lost, the player's whole party comes back with what the battle did to the chosen
   ones; Zorua is gone. Its faint is no Nuzlocke death, it never evolves (Zorua evolves at 30), and making it
   uses up no area. A loss whites out and the scene plays again next time.
5. After the win Zorua shows a heart and runs back down the corridor right past the second grunt, who turns after it.
   She walks up below the player, a white flash, and she is "???" (Zinnia's sprite): she has chased the fox for
   months, wonders what it saw in the player, looks up ("…"), "Keep your eyes on the sky, kid. It knows something's
   coming. So do I.", and leaves. Tabitha says his vanilla post-battle line.
- Built: KNOWLEDGE §4 "Rogue Zorua, meeting 6"; `jade.py play --hideout`. Tests: `test/jade_rogue.c` (+3),
  `test/battle/jade_nuzlocke.c` (+1), `test/jade_debug_battle_test.c` (+1). Headless replay: the whole scene through
  a win (it found the battle needed `VAR_LAST_TALKED` set); not replayed: a loss.

**Rogue Zorua, meeting 7: Sky Pillar, Rayquaza's stand-in (decision G10-i, built 2026-12-23, playtested "works"):**
1. Once meeting 6 is done, vanilla's summit trigger (14,9) plays this instead of the awakening. The camera pans up:
   the real Rayquaza, hurt by the invader in meeting 4's vision, stirs with a weak cry but can't wake ("Its scales
   are scorched and cracked").
2. Zorua comes up the stairs behind the player (the player shows "!"), walks round to Rayquaza's side (18,9), looks
   at it ("…" emote), cries and takes its shape: the illusion flickers three times, then holds as a full Rayquaza.
3. The real Rayquaza rises (still on the ground) and roars, the camera shakes, and it lends the fake its power: the
   fake becomes the green-outlined Rayquaza (`OBJ_EVENT_GFX_JADE_RAYQUAZA_WILL`, the user's "Glow 2px" pick), which
   pulses to 70% green and back twice (the user's pick) with Dragon Rage's sound: "ZORUA's WILL grew stronger!" (a hint
   of the Condensed Will, G10-c).
4. The fake flies off like vanilla's Rayquaza: "ZORUA flew off toward SOOTOPOLIS in RAYQUAZA's shape…". The real one
   coils up and sinks back into its slumber. Vanilla's state is set as its awakening would (Sootopolis 5, Sky Pillar
   1). "Better follow ZORUA to SOOTOPOLIS!": the player is taken to Sootopolis's Pokémon Center door at once (vanilla
   left the trip to the player; the user's first playtest expected the scene right away), and Sootopolis's scene plays
   exactly as vanilla: no flicker, nobody notices Zorua (the user: it downplays Zorua's bravery).
5. From then on the real Rayquaza sleeps on the summit (talking to it: "RAYQUAZA is in a deep slumber. Its scales are
   scarred from a fierce battle…"); it can't be battled or caught until the Theta-Deoxys story. Its body is solid and
   can be talked to from any side.
- First playtest (user, 2026-12-23): the animations "look fine"; fixed: Rayquaza seemed to float (a shadow two tiles
  below its body, which the player could walk over) and Sootopolis's scene didn't follow the fly-off.
- Built: KNOWLEDGE §4 "Rogue Zorua, meeting 7"; `jade.py play --pillar`. Tests: `test/jade_rogue.c` (+2, four cases),
  `test/jade_debug_battle_test.c` (+1). Headless replay: the whole scene to `releaseall`.

**Rogue Zorua, meeting 8: Sootopolis, it chooses you (decision G10-j, built and playtested 2026-12-24):**
1. Vanilla's Rayquaza scene ends with its white fade to the Pokémon Center's door (43,32). At once, a rush of wind: Zorua
   drops out of the sky onto the next tile (44,32), swaying, still glowing green ("ZORUA dropped out of the sky!").
   Wallace, Steven, Maxie and Archie stand by the gym, off the screen.
2. The last of the glow pulses out of it and hardens into a small black stone (the Condensed Will's icon and description
   show). It looks up at the sky, then at the player (a heart), picks the stone up in its mouth: it wants to join the
   player's adventure and hops into one of their Poké Balls (a hop, a white flash, it shrinks away). The ball wobbles
   three times and clicks; "ZORUA joined {PLAYER}'s team!", the nickname prompt, then the PC if the party is full (the
   same scene either way: user, 2026-12-24, after the first playtest).
3. Lv40, Naughty, IVs 31, male, never shiny; Dark Pulse, Dragon Pulse, Taunt, Mimic; holding the Condensed Will; Moon
   Ball. Not a Nuzlocke catch: Sootopolis's stays open. If the party and every box are full, it waits by the door until
   the player talks to it with room.
- Built: KNOWLEDGE §4 "Rogue Zorua, meeting 8"; `jade.py play --sooto`. Tests: `test/jade_rogue.c` (+3, five cases),
  `test/jade_debug_battle_test.c` (+1). Headless replays: `--sooto` to the end (Zorua in the party, the player walks
  after), and `--pillar` through meeting 7, vanilla's scene and meeting 8 (a full party: Zorua to the PC).

**The Theta chapter (decision G10-k; planned 2026-12-24, T0–T4, T9, T10 built the same day):** the post-game story of Zinnia, Rayquaza and
Theta-Deoxys, from the user's storyboard. Plan: `jade/docs/design/THETA_CHAPTER.md` (§6 quests and story var, §7 open
questions O1–O15, §8 build chunks, §9 art register); quest blocks: `jade/docs/design/QUEST_DRAFTS.md` §5; flow 97.
Chunks, built in order, each with its own `play` boot and a playtest, the art approved piece by piece:
- [x] T0 foundations (vars, `jade_theta.*`, the step-call hook, METEOR SAMPLE and SPACE SUIT with icons), built 2026-12-24
- [x] T1 Cozmo's call and Meteor Falls (the Shelgon den), built 2026-12-24, `play --cozmo`
- [x] T2 the Space Center hand-over and the 500-step call, built 2026-12-24, `play --spacecenter`
- [x] T3 the briefing and Zinnia's reveal (the space suit), built 2026-12-24, `play --briefing`
- [x] T4 Sky Pillar and Zinnia's battle (class LOREKEEPER, 5/6/6 Dragon teams with Mega Dragonite; the MEGA RING), built 2026-12-24, `play --zinnia`; her battle pic (A2) from the user's art, 2026-12-24
- [x] T5 Rayquaza joins as the lead (the PC rule) and the take-off into the meteor run, built 2026-12-25, `play --ride` (until T7, a stand-in brings the player back to the summit after the run and Rayquaza leaves)
- [x] T5b the meteor run (mini-game: dodge or boost through meteors to the great meteor), built 2026-12-25, `play --meteorrun` (not yet called from the story: T5's take-off will)
- [x] T6 the space cutscene, draft B (Mega Evolution, Dragon Ascent through the great meteor, Mega Rayquaza from behind facing Theta-Deoxys), built 2026-12-25 from the user's Mega art, `play --space`; the take-off runs the meteor run then the cutscene
- [x] T7 the Theta-Deoxys battle (1% floor, mandatory catch, Cherish Ball), built 2026-12-25, `play --theta`; the take-off runs the meteor run, the cutscene and the battle; a loss replays the cutscene (a Nuzlocke loss whites out); until T8 a stand-in brings the player back to the summit and ends the chapter
- [x] Space Terrain for the space battle (user's rules; reusable in any `BATTLE_ENVIRONMENT_SPACE` battle) and the suited back pics (Brendan's approved, May's added), built 2026-12-25; only Delta Stream replaces the sun
- [x] T8 home: story pages on black, Rayquaza lands at the summit, the thank-you call, the Master Ball, built 2026-12-25, `play --home`; playtest fixes 2026-12-26
- [x] T9 a distant roar (after Kyogre and Groudon are caught; the 500-step returns outside Nuzlocke), built 2026-12-24, `play --roar`
- [x] T10 Birth Island: Deoxys only after quest 4's Rayquaza, no rune there, built 2026-12-24
- [ ] T11 the four quests in `quests.json` (after the quest engine)
- [ ] T12 Mega Evolution in the rest of the game: the user places Mega Stones

### 11. Champion title and rotation (built 2026-12-11; not playtested)

**Design (user, 2026-12-11):**
- The player claims the title by beating the Elite Four and then the current Champion. The Champion is picked
  at random as soon as the player beats the last Elite Four member.
- **First time** (before the first Hall of Fame): the pick is only from the FTC candidates: Lisia (Fairy),
  Wallace (Water), Scott (Swampert, Seviper, Umbreon, Slaking, Registeel, Articuno: the Frontier Brains),
  Vito Winstrate (anime + game team), Wally.
- **After that** every candidate can appear, plus the MC-only ones: Red, Leaf, Blue (travelling Kanto
  Champions). An Elite Four member can also be picked at random. Any Elite Four member who beats the player
  after their first title joins the candidates, and a random gym leader takes their room (Claude drafts
  those E4 teams for the gym leaders).
- **Title:** shown on the trainer card. The Elite Four, Birch and his aides, the gym leaders and Poké Mart
  clerks call the player "Champion {PLAYER}".
- **Perks while champion:** Poké Mart items half price; Amulet Coin prize money without holding it;
  x1.15 exp for the team on top of other bonuses; slightly better catch rate.
- **Challenges:** while the player holds the title, "Pokémon League" calls come through the PokéNav (any
  candidate can be the caller): a challenger beat the Elite Four and waits. At the League the
  "champ-in-the-making" guide intercepts the player and leads them through the Elite Four entrance, which
  warps them to the centre of the Champion room; the challenger walks up, talks, and battles.
- **Penalty:** not reporting within 1,000 steps of the call gives a call saying the title is lost for being
  absent. The title leaves the trainer card, the perks stop, champion-only side quests pause (not lost),
  and the player must beat the Elite Four again.
- **Responsibilities:** rogue Pokémon battles (goal 10, later) and side quests only champions can do (later).

**Measured budget (build of 2026-12-11; numbers from the ELF, the headers and the scripts):**
- Save: SaveBlock1 15,564 of 15,872 B (308 free), SaveBlock2 3,884 of 3,968 (84 free), SaveBlock3 1,240 of
  1,624 (384 free). The plan needs **no save-layout change**: about 4 flags (title held, champion once,
  challenge pending, League contact registered) of 271 unused, and about 5 vars (champion/challenger id,
  steps since the call, steps to the next call, the Elite Four lineup as 4 slots x 4 bits, defences won) of
  20 unused saved vars.
- Trainer IDs: trainer flags allow 864 IDs and 855 are defined, so 9 are free; 11 vanilla IDs are never
  used anywhere (Cindy 2, Dudley, Kaylee, Amy & Liv 3, Gina & Mia 2, Grunt Unused, Terry, Lucas 2, Mike 1, and
  the Brendan/May placeholders): **20 usable**. Red (851) and Leaf (852) already exist unused; Wallace
  keeps his ID. Needed: 5 new champions (Lisia, Blue, Scott, Vito, Wally) + 4 Elite Four as Champion + 8 gym
  leaders as Elite Four = **17, leaving 3**. More would mean moving trainer flags (a save-layout change).
- ROM: 16,205,508 B free of 32 MB. Each new trainer ID adds 208 B (4 tiers x 52 B, `gTrainers`); each
  Pokémon is 36 B, so a 6-Pokémon team is 216 B a tier. About 20 trainers x 3 drafted tiers is under
  15 KB; texts and graphics are a few tens of KB more. EWRAM (32,980 B free) and IWRAM aren't touched: the
  state lives in saved vars.
- Graphics: Red, Leaf and Blue (FRLG Champion picture and overworld sprite) are in the source; Blue's are
  dropped by the linker only because nothing uses them yet. Wallace, Wally, Scott (overworld), the Elite
  Four, the leaders and Vito (Cooltrainer) exist. **Missing:** Lisia (battle picture and overworld sprite)
  and Scott's battle picture. For scale, a compressed front picture is 536 to 888 B, a palette 32 B and a
  16x32 overworld sprite 2,304 B.
- Calls: step-counted scripted calls already exist (Wally's call counts 250 steps in a saved var, then
  runs a `pokenavcall` script, `field_control_avatar.c`), so the League call and the lost-title call reuse
  that pattern. The PokéNav contact list (`pokenav_match_call_data.c`, 21 entries) takes a "Pokémon League"
  entry behind one flag.
- Dialogue: lines that already name the player: Elite Four 10 of 25, gym leaders 10 of 85, Birch 19 of
  62, aides 0 of 7, the Mart clerk's greeting is one shared line (`mart_clerk.inc`). A new text placeholder
  that prints "Champion {PLAYER}" while the title is held changes those lines in place; characters
  that never say the name need new lines.
- Code points: Mart prices `shop.c` (4 places, already halved by Slateport's PokéNews), prize money
  `battle_util.c` (the Amulet Coin check), exp `ApplyExperienceMultipliers`, catch rate
  `ComputeCaptureOdds`, trainer card `trainer_card.c` (read the flag; the link card struct is untouched).
- Maps: League 1F (4 objects; the guide is added), the Champion room (3 objects: Wallace, Birch, the rival on
  VAR_0; the Wallace-only first-win cutscene becomes any Champion), the four Elite Four rooms (1 object each;
  their sprite moves to a VAR so a gym leader can stand in) and the Hall of Fame (Wallace object, same).

**Answers (user, 2026-12-11):**
- Losing a title defence loses the title (the usual whiteout), and the challenger who won becomes the
  fixed Champion for the next Elite Four run (no random pick then).
- League calls: while champion and with no challenge pending, every 500 steps a 10% chance of a call. No
  League calls at all while not champion.
- Each candidate has one Champion team per difficulty (no growth per defence).
- A promoted Elite Four member and their stand-in gym leader stay until they're defeated.
- Calling the League from the PokéNav: not champion → "The League awaits your challenge"; champion → a
  greeting, and "no new challengers" when none is waiting.
- Perks stack: Mart half price on top of the PokéNews half price (a quarter); the champion Amulet Coin
  on top of a held one (doubled again); catch rate +10%.
- Winning the title back replays the Hall of Fame.
- Steven joins the later candidates (not first time), with his own Champion team. (Correction: the source
  has no FRLG Champion Steven picture; his Champion team uses his Emerald picture, `TRAINER_PIC_STEVEN`.)
- Art: Claude looks online or makes Lisia's sprites and Scott's battle picture in the same palette size and
  resolution; the user draws their own if they don't like them. Searches (2026-12-11) found no ready Gen 3 style
  Lisia or Scott battle picture to use.
- Budget update: Steven's Champion team takes an 18th trainer ID (2 of 20 left); the fixed-Champion rule
  adds 1 flag (about 5 flags in all); the call roll reuses the steps var.

**Built (2026-12-11, user: "go ahead with placeholders"):**
- Code: `src/jade_champion.c`, `include/jade_champion.h`, `include/constants/jade_champion.h`; scripts and all
  dialogue in `data/scripts/jade_champion.inc`; teams by `jade/tools/team_draft_champions.py`; tests in
  `test/jade_champion.c`. How it fits together: KNOWLEDGE.md §4 "Champion system".
- State: flags 0x2AE-0x2B3 (`FLAG_JADE_CHAMPION`, `_ONCE`, `_LEAGUE_PENDING`, `_CHAMPION_FIXED`, `_DEFENDING`,
  `FLAG_ENABLE_LEAGUE_MATCH_CALL`) and vars 0x408B/0x4091/0x409B/0x409D, all unused before: **no save-layout
  change**. Trainer IDs: 9 new (855-863, `TRAINERS_COUNT_EMERALD` 864, trainer flag space now full) and 9
  unused vanilla IDs renamed (`TRAINER_JADE_CHAMP_BLUE`, `TRAINER_JADE_E4_<leader>`); Red and Leaf reused.
- Art (user, 2026-12-11, replacing the first placeholders): Lisia's and Scott's battle pictures are the
  user's images, cut to the 8-pixel grid they were drawn on (64x64), the semi-transparent watermark dropped,
  reduced to 15 colours plus transparent. Lisia's overworld sprite was the Lass sprite recoloured;
  since 2026-12-21 it is the user's own AI-generated sheet (Decision ART-1). Vito uses the Cooltrainer M picture and
  sprite.
- Teams (60, all three tiers; the automatic Easy): Lisia (Altaria ace, shiny Galarian Rapidash, Fairies),
  Scott (the user's six, legendaries kept), Vito (Alakazam ace; the sixth, Medicham, is his grandmother
  Vicky's: no reference has a sixth), Red (Pikachu ace), Leaf (Venusaur ace; Eevee with Eviolite), Blue
  (Arcanine ace, HGSS team), Wally, Steven, the Elite Four as Champion, the eight leaders as Elite Four. Radical
  legendaries for the match-call-only candidates: Red Zapdos, Leaf Moltres (her Masters partner), Blue
  Articuno, Steven Registeel. Leader stand-ins use Rematch 4 on Normal but **Rematch 2 on Hard/Radical**
  (Rematch 4 Hard is level 75-90; Rematch 2 Hard is 55-69, the Elite Four band), legendaries swapped for one of
  the leader's other Pokémon.
- **Reworked to the user's notes (2026-12-13, G11-a), applied:** champions only. Hard/Radical teams share no type
  except the specialists (Wallace, the Elite Four, Steven as a Steel specialist). Red: Espeon for Lapras, Radical
  Mewtwo (in place of Espeon; Zapdos overlapped Pikachu and Charizard). Leaf: sun (Ninetales; Radical Moltres with
  Drought), Hitmonlee for Arcanine. Blue: Hard unchanged (Gyarados is Water/Dragon here), Radical Raikou for
  Exeggutor (Articuno overlapped Pidgeot). Vito: Camerupt and Azumarill (Vivi Winstrate's lines) for Swellow and
  Medicham. Wally: Magnezone and Whiscash for Flygon and Gallade. Lisia: Milotic, Pikachu Pop Star, Bellossom,
  Glaceon with her Altaria and shiny Galarian Rapidash. Scott: Articuno Snow Cloak (snow is Glacia's). Steven:
  sand (Tyranitar leads), Blastoise kept as the Fire answer (user), Armaldo (Hard) and Scizor (Radical) out.
  Wallace: rain on Hard too (Pelipper leads). Glacia and Phoebe lead with Alolan Ninetales and Sableye on Hard.
  **Normal for every champion, Wallace included, is the Hard team at IVs 20** (items and full EVs kept). No
  champion fights in doubles. Applying also wrote two pending trainers.json edits that predated the rework:
  Blastoise in Steven's Meteor Falls Hard/Radical teams and Sniper on Drake's Hard Kingdra.

**User's review of Claude's choices (2026-12-11):**
- The lobby no longer stops a champion at the Elite Four door. A champion may run the Elite Four as usual; on
  reaching the champion room through Drake's door they walk to the champion's seat and a random challenger
  follows them in: the same defence as after a League call, with no call (`JadeChampion_StartDefence` picks the
  challenger when none is waiting). A won defence resets the Elite Four, as the Hall of Fame does.
- Kept as built: the guide heals before a defence; a champion stays seated until beaten; absence crowns the
  waiting challenger; challengers 85% candidates / 15% Elite Four; Vito's Medicham; the Radical legendaries;
  Red's unconfirmed Pokémon.
- Level curve: the Elite Four rooms' levels must always rise from the first room to the fourth, so a gym leader
  standing in must match the gap. Built: at battle time the stand-in's team moves by whole levels so its ace
  has the replaced member's ace level for the tier (`JadeChampion_GetStandInLevelShift`, applied after the
  tier boost in `CreateNPCTrainerParty`). The members' aces rise in every tier (Normal 49/51/53/55, Hard and
  Radical 54/56/58/61, Easy 44/46/48/50), so the stand-ins do too.
- Claude's choices that follow (open to change): a champion who loses to an Elite Four member on that run loses
  the title to them (the "an Elite Four member who beats the player after the first title is promoted" rule,
  now that a champion meets them); the Elite Four greet a champion with `{CHAMP_HAIL}` before their intro line.
- Dev shortcut: `jade.py play --soar` boots at the League door holding the title (KNOWLEDGE.md §5; `--champion` gave way to `--dexnav` on 2026-12-15).

**Claude's choices while building (open to change):**
- A champion, once picked, stays seated until the player beats them: losing to the champion doesn't reroll.
- Lost for absence: the challenger who was waiting becomes the champion (as with a lost defence).
- Challengers: any of Wallace, Lisia, Scott, Vito, Wally, Red, Leaf, Blue, Steven, Drake of the Orange Islands (G20-b) (85%) or an Elite Four member
  (15%). The champion the player just beat can call back.
- Steps toward the call count everywhere except inside the League; the call itself rings only on a town, city
  or route map (it waits until the player is outside).
- At the League the guide (Gym guide sprite) meets the champion on entry, heals the party ("the nurse will
  patch up your Pokémon") and leads them in; after a won defence the challenger leaves and the player is sent
  back to the lobby with a fanfare. (The Elite Four door rule here was replaced by the user's review above.)
- Trainer card: a red "CHAMPION" in place of "NAME:" on the player's own card (never on a link card).
- "Champion {PLAYER}": a new `{CHAMP_HAIL}` placeholder opens a box with "Oh! CHAMPION {PLAYER}!" before the Mart
  clerk's greeting, each gym leader's post-battle line, Birch's Pokédex rating and his lab aide's line;
  `{PLAYER_TITLE}` ("CHAMPION {PLAYER}" or the name) is used in the League's lines; the Elite Four's intros
  start with `{CHAMP_HAIL}` too (added after the review above).
- The Hall of Fame: the champion the player beat leads them in; the rival/Birch scene plays on every win, as in
  vanilla. Exp x1.15 is applied after every other exp bonus.

**User's playtest (2026-12-11), fixed:** an error screen before every champion battle (the room-started
battle had no `VAR_LAST_TALKED`); a challenger was called "CHAMPION" in battle text (now "CHALLENGER"); the
door guards said "TRAINER" (now `{TRAINER_TITLE}`); the trainer card turns gold while champion; the rival and
Birch scene only the first time (user's call); a second-long wait after sped-up send-outs (goal 1: the battle no
longer waits for the cry at x2-x8, D7 row). Generated walking frames for every Emerald person that had
standing frames only (the Elite Four, 7 gym leaders and 5 townsfolk; a promoted member slid to the Hall of Fame):
`jade/tools/walk_frames.py`. User's note on the first preview: the side step must overlap the legs like Wallace's,
with no split down the middle; fixed and approved by the user (2026-12-13).

**Still open:** playtest the fixes.

### 12. Riki's training: EVs and IVs (built 2026-12-14; not playtested)

The user's design (2026-12-13/14): a trainer who changes EVs and IVs, in his own house. Code:
`src/jade_riki.c`, `data/scripts/jade_riki.inc`, map `Route106_CoastHouse`, tests `test/jade_riki.c`. How it
fits together: [flows/50-riki-training.md](flows/50-riki-training.md).

- **Where:** a new house on Route 106's beach, just north of Dewford, its door at tile 66,16 (the first thing
  on the way to Granite Cave). The user picked the spot and had the shore filled with sand so the house stands on
  land (Route 106 rows 12-17 around x 64-70, drawn with the game's own shoreline tiles). Fisherman Ned moved
  from 65,14 to 64,15 and the hidden Heart Scale from 68,15 to 70,18 (both were under the house). Inside: a
  copy of Dewford House 1's room with the table and cushions taken out (`LAYOUT_ROUTE106_COAST_HOUSE`).
- **Riki** (Black Belt): explains his training without the words EV and IV, then asks for a 1v1. The player
  picks one Pokémon; the rest of the party sits out. His Ditto: Imposter, Shell Bell, all IVs 31, 252 HP EVs,
  the same on every tier, at the level of the player's Pokémon. No whiteout; the fighter comes back healed.
- **Won:** his services are free. **Lost:** no rematch; changing IVs costs ¥2,000 a stat (¥10,000 for all six)
  until the player has been champion once, then a one-time congratulation and free for good, even if the
  title is lost again.
- **IVs:** pick a Pokémon, a stat (All, HP, Attack, Defense, Sp. Atk, Sp. Def, Speed), then full (31) or
  none (0). The stats are recalculated at once; damage taken is kept; hyper training on that stat is cleared.
- **EVs:** six sparring Pokémon appear after the trial (win or lose), always free: Walrein (HP), Shiftry
  (Attack), Aggron (Defense), Gardevoir (Sp. Atk), Ludicolo (Sp. Def), Sceptile (Speed), each Gen 3 with a
  natural yield of 3 in one stat. Lv1, Memento only, can't be caught, never leave. A free EV reset to 0 too.
- **Budget** (checked in code): trainer flags were full (864), so Riki reuses the unused
  `TRAINER_BRENDAN_PLACEHOLDER` id 853; flags 0x27E-0x283 were unused; objects in the room 7 of 16; no
  save-layout change. `WE_FLAG_NO_CATCHING` is now its own flag (`FLAG_JADE_NO_CATCHING`); the rogue chase sets
  it alongside `FLAG_JADE_CHASE_BATTLE`. A battle that can't be caught doesn't use a Nuzlocke area.

**Still open:** playtest.

### 13. Soaring over Hoenn (map, screen and Lati story built 2026-12-14; first playtest fixed; Mirage spots built 2026-12-29; Ho-Oh after the rain built 2026-12-30, G13-m)

This is the user's idea (2026-12-14), "exactly like the soaring feature in ORAS". The player rides a
Latios/Latias over a zoomed-out Hoenn, landing only where they have been on foot. Mirage places appear only on
this map. Flow: [flows/60-soaring.md](flows/60-soaring.md). Decisions: G13 below.

**The user's design (2026-12-14):**
- 1/4 zoom, average colour, GBA limits.
- Gaps filled automatically, not by hand, using shores and tile edges so they look hand-drawn.
- Flight bounds that keep the player near routes and cities.
- Over a visited, clear place, an "A Land" prompt; landing fades to black and back, then plays Fly's landing.
- Soaring unlocks as in ORAS: a Steven cutscene, then the Latis' island. Both Latios and Latias are there; the
  one the player approaches joins without a battle, and the other becomes a roaming legend.
- The Eon Flute works wherever Fly does (not in caves), from the bag or Select. It plays the first half of
  Fly, fades to black, then fades in to the soaring map.
- Landing is allowed only at the marked places.
- All the Mirage spots, active once the player can soar, appearing and disappearing by ORAS's rules.
- All the off-grid places.

**ORAS, for reference (Serebii):**
- Steven gives the Eon Flute after Primal Groudon/Kyogre is caught or beaten; the player can "land at any time
  above a route, island or town that you have already been to"; the shoulder buttons speed up and slow down
  ([soar](https://www.serebii.net/omegarubyalphasapphire/soar.shtml)).
- Mirage spots: "Once a day, you will find a random island on the outskirts"; "As each day passes, one island
  disappears and the next island re-appears". There are 8 each of Mirage Cave, Forest, Island and Mountain,
  plus Crescent Isle ([soar](https://www.serebii.net/omegarubyalphasapphire/soar.shtml),
  [Crescent Isle](https://www.serebii.net/pokearth/hoenn/crescentisle.shtml),
  [Mirage Island](https://www.serebii.net/pokearth/hoenn/mirageisland.shtml)).
- Legendary spots (Nameless Cavern, Pathless Plain, Fabled Cave, Gnarled Den, Trackless Forest, the sky south
  of Dewford) hold mostly Gen 4-6 Pokémon, outside Jade's pool (D2), so what lives at them is the user's to
  place ([legendary](https://www.serebii.net/omegarubyalphasapphire/legendary.shtml)).

**Built (2026-12-14):**
- **The map:** `jade/tools/soarmap.py --export` (flow A). 49 outdoor maps plus Battle Frontier and Southern
  Island pasted at their region-map place: 896x489 metatiles, 9,329 tiles, ~770 KiB of ROM.
- **The places:** 54 marked places (16 towns and cities, Sootopolis included; 33 routes; Battle Frontier, Southern Island, Sky
  Pillar, Mt. Pyre, Safari Zone at Route 121's gate), each with a clear landing tile.
- **Visited routes:** new flags `FLAG_JADE_VISITED_ROUTE101..134` (0x284-0x29F, 0x2B4-0x2B9, were unused), set
  on entering a route. Towns use the vanilla `FLAG_VISITED_*`. The off-grid places use landmark flags (Battle
  Frontier, Southern Island, Sky Pillar) or their route's flag (Mt. Pyre, Safari Zone). No save-layout change.
- **The soaring screen:** `src/jade_soar.c`, the Eon Flute (`ITEM_EON_FLUTE` 874), landing.
  Dev boot `play --soar`. Tests: `test/jade_soar.c`, 6 of them.

**First playtest (user, 2026-12-14) and fixes:**
- **Fixed:**
  - The Eon Flute showed a "decompression failed" screen and no Lati was drawn: Pokémon overworld pictures
    are `.rlfast` with `OW_GFX_COMPRESS == OGC_FAST`, not LZ. They are now decoded frame by frame
    (`LoadMountGfx`, with a test).
  - The name and "A Land" plates now look like the map name pop-up of the place under the rider (its theme's
    background, frame and palette; `MapNamePopUp_DrawThemedPlate` in `src/map_name_popup.c`). The name plate
    sits where the pop-up does; "A Land" is in the bottom-right corner.
- **Decided:**
  - B does nothing while soaring (as built).
  - Soaring has its own music: `MUS_ROUTE119`, the Route 119 / sea routes theme (the user's pick).
  - The Lati event comes at Steven's Route 118 scene, "similar to ORAS". Emerald's scene: Steven jumps down a
    ledge at Route 118 (43-45, 11), across the water, so the player has Surf and 5 badges;
    `VAR_ROUTE118_STATE` becomes 1.
  - The Lati is Lv30.
- **Research:** Serebii places ORAS's Lv30 Lati on Southern Island; Steven gives the Mega Bracelet "after
  rescuing Latios/Latias" ([Southern Island](https://www.serebii.net/pokearth/hoenn/southernisland.shtml)).
  Serebii's Route 118 page doesn't mention the event, and its walkthrough page is gone (404).

**Claude's choices, open to change:**
- With no Lati chosen yet (a dev setup or an old save), the screen shows the first Lati in the party, else
  Latios.
- Route 122's marker is Mt. Pyre's: the sea round it has no other land.

**Still to do:**
- the Mirage spots: their maps and the daily rotation;
- the Lati in the take-off animation;
- an Eon Flute icon;
- the rider sprite drawn behind the Lati's head when facing down;

**The Lati story (user's answers 2026-12-14, built the same day, not playtested):**
`data/scripts/jade_soar.inc`.
- **Route 118:** after Steven's questions, Latios and Latias swoop down beside him. Steven sends the player
  with them, and a fade takes the player to Southern Island's clearing. Vanilla's scene end is kept:
  `VAR_ROUTE118_STATE` 1 and Steven hidden.
  - A save already past the scene gets the Latis alone, on the same trigger tiles.
- **Southern Island:**
  - Steven stands by the player. Latios waits left of the pond (9,11) and Latias right of it (17,11).
  - The path out is blocked until the player chooses.
  - Talking to one asks "Will you travel with it?". Yes gives it at Lv30, with a nickname prompt; a full
    party sends it to the PC. The other flies off and roams (`JadeSoar_StartRoamer`, Lv30).
  - Steven gives the Eon Flute, tells the player to fly home with it, and leaves.
  - `FLAG_LANDMARK_SOUTHERN_ISLAND` is set, so soaring can land there.
- **Emerald's Latis, ORAS style:**
  - After the Hall of Fame, Mom's TV news and its roamer are skipped once a Lati is chosen; the scene ends
    as vanilla's does.
  - The Eon stone, read with the Eon Ticket's ship enabled, gives the Soul Dew once instead of the Lv50
    battle.
- **Southern Island's dock:** the S.S. Tidal and its sailor appear only once the Eon Ticket's ship runs, so
  soaring there early can't sail the player to Lilycove.
- **Flags:**
  - `FLAG_JADE_LATI_CHOSEN` 0x2BA;
  - `FLAG_JADE_LATI_SCENE` 0x2BB;
  - `FLAG_HIDE_JADE_LATIS` 0x2D9;
  - `FLAG_JADE_RECEIVED_SOUL_DEW` 0x468;
  - `FLAG_HIDE_JADE_SOUTHERN_ISLAND_SHIP` 0x470.

  All five were unused. No save-layout change.
- **Dev boot:** `play --lati` (mode 6) starts on Route 118 below Steven's ledge. It uses the champion test's
  cleared game, not a vanilla badge-5 state: the Lv75 party of six sends the Lati to the PC.
- **Texts:** Claude wrote the lines for Steven and the Latis; they are open to the user's edits.

**Second playtest (user, 2026-12-14) and fixes:**
- **Gated places:** places behind a gate are only marked at it, not drawn (user: the player has to go through
  the gate anyway). The Safari Zone's maps are gone; its marker is at Route 121's gate. Mt. Pyre and Sky Pillar
  were already markers only. Battle Frontier and Southern Island stay drawn as islands.
- **Southern Island was a trap:** its flight bounds were a pocket cut off from the mainland. Every pocket now
  joins the mainland by a flight corridor, and `soarmap.py` refuses bounds that aren't one piece.
- **The wrong Lati:** the player chose Latias with a full party, so she went to the PC, and the screen fell back
  to Latios for Brendan. The choice is now recorded (`FLAG_JADE_PARTNER_LATIAS` 0x472, was unused) and the
  partner is found in the party or the PC. There is no gender rule.
- **Glitched shorelines, full sweep of the gap fill:**
  - Pasted islands are voted on by their own cells over a short reach, then sea, so Southern Island no longer
    grows a fake landmass. Their beaches use Route 109's tileset.
  - Gap rock stays within about 10 metatiles of a map's rock, with a wandering edge; further out is forest.
    Wide flat plateaus with straight diagonal edges are gone.
  - Shores are 2 cells of open ground between the sea and forest or rock. Coasts are straightened into
    horizontal and vertical runs, and a slow noise layer makes far-off coasts wander.
  - Edge metatiles come from the nearest map's own tileset first; mixing tilesets drew shores on both sides
    and left specks. Odd-coloured metatiles (lava rock, red flowers, signs) are never used.
  - Edge cells whose 4-neighbour pattern their tileset never draws take a neighbour's class.
  - Checked on contact sheets of gap-filled edges across the map. What looked odd there was vanilla map
    content, such as Route 115's diagonal beach.

**Third look (user, 2026-12-14) and changes:**
- **Hand-drawn gaps:** the shoreline sweep looked better, but many gap tiles were still wrong and there were
  floating islands. The user asked for a tile painter to redraw the gaps by hand. `py jade/tools/jade.py
  soarpaint` opens it (`jade/tools/soarpaint.py` + `soarpaint/index.html`). It saves to
  `jade/input/soar_paint.json`, and `soarmap.py` lays those cells over its own fill.
  - **Painting:** brush, rectangle, flood fill, pick (a cell or a block), erase (back to the automatic fill),
    undo. "Lock maps" (on by default) leaves the real maps' cells alone.
  - **Recommended tiles,** as the user asked: "Fits here" lists the tileset's metatiles that the real maps put
    beside the four neighbours of the cell under the cursor. "Used with" lists what the maps put within 2 cells
    of the brush tile. "Same kind" matches behaviour and look, so a sand tile gives other sand tiles.
  - **Patches,** as the user asked: buildings (walls and roofs in one piece, up to 10x10) and blocks of up to 5x5
    the maps repeat, per tileset and grouped by kind. Any picked block can be saved as the user's own patch.
  - **"Export to game"** runs `soarmap.py --export`; a build follows.
- **Walls are shown:** Southern Island's corridor worked, but the user had to feel along the invisible walls to
  find it. Vanilla has a fog texture: the fog weather's `graphics/weather/fog_horizontal.png` with `fog.pal`.
  The soaring map now lays it over every cell outside the flight bounds: 28% opaque at the wall, rising to 60%
  six metatiles out, and modulated by the texture. The land still shows through. The cost is 16,110 tiles instead of 9,329
  (+212 KiB of ROM). No Claude Design brief was needed.

**Fourth look (user, 2026-12-14), in the painter:** the learned fill still drew sand specks, pond water and
broken trees, because its four classes lump pond water with the sea and sand with grass, and it placed each
quarter of a 2x2 tree on its own. Two changes:
- **The gap base is back to map borders** (user's choice): every gap cell repeats its nearest map's border
  pattern, lined up from that map's corner as the game does, so trees are whole. Seams between two maps' areas
  are straight, and the user draws the coasts. The learned fill stays as `soarmap.py --fill auto`.
- **No fog:** off by default, with `--fog` to turn it back on. The painter's "Walls" is a red outline, off by
  default.

The painter also got keyboard shortcuts, and they keep working after a dropdown, checkbox or button is used:
- tools: B/1, R/2, F/3, I/4, E/5 (E again changes the eraser size);
- picking and boxes: right mouse or Alt+click picks, Shift+drag fills a box;
- tilesets and tabs: [ ] change the tileset, Tab switches Tileset and Patches;
- toggles: G, W, M, P, L;
- view and saving: 0 shows the whole map, Ctrl+S saves now, Esc cancels a box.

The export has 7,522 tiles.

**Try button (user, same day):** the painter's "Try" (T) flies over the map in the browser, from the middle of
the view. It uses the GBA's 240x160 screen and copies `src/jade_soar.c`:
- speeds 2 px a frame, 4 with R (Shift), 1 with L (Z), diagonals x181/256;
- the camera centred on the rider and held on the map;
- the bounds stop the rider, who slides along them;
- the Lati and rider sprites, the markers and the name plate.

It shows the painting as it is now, before Export, and the share of the screen outside the walls. O shades
outside the walls and V draws the wall line.

**Walls and "Fits here" (user, same day):**
- **Moving the walls:** the user wants to move them in or out. The painter's Walls tool (W) paints the flight
  bounds: drag to fly further, Shift+drag to pull a wall in, sizes up to 15x15, and "Reset walls". The edits
  are saved as `bounds.add`/`bounds.remove` in `soar_paint.json`.
- **Limits:**
  - The real maps always stay flyable, so every landing spot and take-off point is inside.
  - The picture's outer ring stays outside.
  - The flight area must stay one piece. The page warns as soon as it splits, and `soarmap.py` refuses to
    export until it's joined.
- **"Fits here":** the list changed as the cursor crossed other cells on the way to it. Now it follows a cell
  only once the cursor rests there (0.35 s, dashed box), and Q pins it (solid box).

**Dewford and the region map (user, same day):** "dewford town map looks very strange, can you just revert
everything back to vanilla map?" Dewford's own map is vanilla and none of the user's cells are on it. The
strange part was the base fill: Dewford's border tile is a tree, so a block of forest grew round the island town.
- **The gap base now follows Emerald's region map** (`FILL = "region"`). Each gap cell is land or sea as the
  Town Map draws that spot, read through the nearest map's region-map section.
  - Land is drawn with the nearest land map's border pattern, and sea with the nearest sea map's.
  - Land is only allowed next to a map whose border is land, so sea routes grow no forest islands.
  - Dewford is now an island in open sea, and the west coast is sea.
- **"Clear painting"** removes every painted cell (Undo brings them back). The wall edits stay. Claude didn't
  clear the user's 2,998 cells.
- **Brush sizes:** a one-tile brush paints 1x1, 3x3, 5x5, 7x7 or 15x15. B again, or the , and . keys, change
  the size.

**Map seams (user, same day):** "dewford town again looks terrible, the rightmost house is clipped and the extra
sand tile is blocking the way out of dewford town, how is this okay? and you said that you had verified it?" Claude
had only looked at Dewford zoomed out. The cause was the placement: vanilla's connection loops miss by 2 metatiles,
and the old search kept whichever placement it reached first. So Route 107 sat 2 rows off Dewford, Verdanturf
overlapped Route 116, and Route 114's path missed Fallarbor's.
- Now x and y are placed apart. A loop breaks by sliding two maps along their seam, never by overlapping them, at
  the seam the player sees least.
- Dewford/107, Verdanturf/116 and Fallarbor/114 line up, checked at full size.
- The one slide is at Route 103 -> Route 110: its path steps 2 rows, a small cliff step too. It could have gone at
  Petalburg -> Route 104, which looks slightly better, but that would have moved Routes 104-106 under 1,640 of the
  user's painted sea cells. Lock off, the user can paint over the 103/110 seam.
- Littleroot is pinned to its world cell, so later placement changes can't slide the painting. No painted cell
  was moved.

**Painting onto the overworld (user, same day):** "i have updated little root's tile maps, is it possible to use
this tilemap for overworld? i like the new park entrance i made here". `jade/tools/paint_to_map.py MAP_X` copies the
painter's cells on a map into that map. The house sat past Littleroot's west edge, so it got its own map (see N-8).
Claude's choices, open to change:
- A new map joined to Littleroot instead of widening Littleroot. Widening would have shifted every coordinate in
  Littleroot's scripts, warps and heal points.
- Arriving from the door, the player stands beside the park gate, not on it, so they don't walk on into the gate.
- The sign reads "LITTLEROOT PARK".
- The door-mat glow was painted one tile left of the door and left as drawn.

**A redesign by Claude Design (user, same day):** "this is very boring, pack the current soaring map along with
the entire tile set, labeled and grouped accordingly and make a plan with instructions and rule about seamless
mapping for claude design ... the goal should be to provide a cohesive and unified global map resembling the
world/town map."
- The brief is [design/SOAR_MAP_BRIEF.md](design/SOAR_MAP_BRIEF.md): MUST/SHOULD seam rules, a region-by-region
  look based on the Town Map, and a phased plan (zone map, then zone recipes, then tiles region by region, then a
  seam audit). Deliveries come back in `soar_paint.json` format.
- The pack (`soar_design_pack.py`) is built from the current game.
- Claude's choices, open to change:
  - Claude Design may improve the user's painted cells but keeps their coast shapes.
  - Two real-map cells may be touched up: the Route 103/110 seam and Route 108's grey-backed rock.
- **The handover (user, same day):** "also add what the expected output of claude design should be for you
  integrate it seamlessly in a handover file". The spec is
  [design/SOAR_MAP_HANDOVER.md](design/SOAR_MAP_HANDOVER.md): one zip per review step, with a manifest tied to the
  pack by `pack_id`. `jade/tools/soar_design_import.py` checks it and merges it.
  - It refuses a delivery that breaks a MUST rule:
    - a real-map cell;
    - a seam with a pairing vanilla never uses;
    - 1-cell ponds or islands;
    - bad ids;
    - split bounds.
  - It warns about SHOULD breaks.
- **Claude Design's first questions (user, same day; answered by Claude at the user's request):**
  - Route 130's Cave pairing is incidental (no Cave tile on it), so draw it as General + Mossdeep sea.
  - Deliver the first two regions one at a time, then two chunks per review round, sea-heavy chunks first.
  - Cells the camera never shows may be plain fill from the recipes.
- **Claude Design's second round (a new session, same day; Claude's answers, all confirmed against the data):**
  - **General next to General** counts in any pair. The importer and the General catalog were fixed: before,
    they only looked at the cell's own pair, which would have flagged every forest in 9 tilesets.
  - **Forest phase:** match each map's own phase at its edge, and change phase only where the forest breaks.
    The importer's phase check, which used the maps' corners, was wrong and was removed.
  - **Bounds:** never the outermost ring; no further out than today. The brief had wrongly said "out of the
    48-cell margin".
  - **Water:** ocean water for rivers and for water joined to the sea, pond water for still ponds, as vanilla does.
  - **Painted cells:** the 67 now on Littleroot and its park entrance are not delivered. The lone cell at
    (426, 217) may be overwritten.
  - **Regions:** may be any rectangle. Region 1 is x 0, y 230, 248x259, which holds Routes 103, 104 and 108 whole.
  - **The bay west of Littleroot** (the user's painting; the Town Map has land there): left to the user.
- **Claude Design after phase 1:**
  - **Map-edge tiles with no vanilla neighbour on their outer side:** the importer now skips them in the M3
    seam test and lists them to check by eye. With all-pair General neighbours there are 15 such cells. Claude
    Design counted 36 because it was working from the pack before the General catalog fix.
  - **The two real-map touch-ups** (Route 108's rock at (192, 414), the Route 103/110 seam; soaring picture only):
    Claude recommended using both. The user decides.
- **Walkable and soarable bounds for Claude Design** (the user asked, because Claude Design couldn't tell walkable
  space from the rest):
  - `jade/tools/soar_walk.py` classes every real-map cell from its own data: collision, behaviour, and a walk
    from doors and connections. The classes are walk, ledge, surf, blocked and scenery.
  - `soar_bounds_pack.py` draws `bounds/` with flat-colour maps, a guide (`design/SOAR_BOUNDS_GUIDE.md`) and data.
    It is included in the main pack, and alone as `out/soar_bounds_addon.zip`.
  - New rules:
    - M10 (MUST): a gap cell that shares a side with walkable ground is a blocked or water tile, judged by the
      tile's role on vanilla maps. The importer refuses a delivery that breaks it.
    - S9: cells 2-3 out are a barrier too. Nothing in the art follows the flight bounds' edge, and the band the
      camera sees beyond the bounds must look finished.
  - Today's map already passes M10: 0 of 317 cells break it.
- **Claude Design's region 1 (tiles_03), checked by Claude:**
  - **Route 108's grey pads** are vanilla shoal water, the same as round the Abandoned Ship. The touch-up is
    dropped, which reverses Claude's earlier recommendation; the brief no longer offers it.
  - **Catalog neighbour lists were cut** at the 12 or 24 most common neighbours, so Claude Design judged seams
    against shorter lists than the importer uses. The catalogs now list every neighbour.
  - **Three gap cells east of Route 101** (188, 319-321) sit beside the edge of a walkable grass patch. No
    vanilla neighbour there is a barrier. The brief now allows `exceptions` with rule "M3", cell by cell: the
    importer skips the seam test for those cells and still checks M10.

- **Claude Design's tiles 09, reviewed and merged (user, 2026-12-15):** "it was largely unsuccessful in filling the
  gaps appropriately ... carefully review each section and add to soaring map, leave the real world map untouched".
  - The Route 103/110 touch-up (24 real-map cells) is dropped: real maps stay untouched.
  - **Gap grass and sand become trees and rock (user):** walkable gap land was re-tiled as forest. Rock is used only
    where the delivery already had rock. Coastal banks next to water stay.
  - **Region 5 (north-west, not delivered): blend the seams only (user).** It keeps today's fill. The rows along
    y=230 and the columns at x=248 were re-tiled so the two sides join (44 region-5 cells changed).
  - Claude's choices, open to change:
    - Thin sandbars, sand-only slivers and the broken strip south of the Battle Frontier became sea.
    - Gap ponds under 15 cells became land.
    - Forest follows the 2x2 phase of the forest around it.
    - The handover's redraws of the user's painting in its 7 listed rectangles (marked "as you chose", including
      the bay west of Littleroot) were kept. Keeping the old painting there would leave about 220 seams vanilla
      never uses. The paint file before the merge is `jade/input/soar_paint.before-design-20261215-205905.json`.
  - Tools: the curated folder is `out/soar_design_curated_09/`, checked with 0 errors (168 S2 warnings against
    the delivery's 183; 9 S9, as delivered). The re-tiler scripts were scratch work and are not in the repo.

**Claude's choices in the story, open to change:**
- The roaming Lati is Lv30 like the partner (Emerald's roamer is Lv40).
- Steven leaves on foot.
- The Soul Dew needs the Eon Ticket's ship, as Serebii describes ORAS.

**Still to do:** the Mirage spots. The user decided each spot type (cave, forest, island, mountain) starts with a
copy of their Mirage Tower pool (1F-4F: Ditto, fossils, Paldean Tauros, Aerodactyl...), edited in the
placer. Their maps and the daily rotation are not built.

### 14. DexNav with the overworld encounters (built 2026-12-15; not playtested)

The user asked (2026-12-15) for the expansion's DexNav, "rewired for our overworld encounters". 1.18.0 ships
it switched off (`include/config/dexnav.h`): a menu of the map's species, then a search that makes a tile
rustle and starts a scripted battle when the player sneaks onto it. Here the searched Pokémon is a visible
overworld encounter instead. Flow: [flows/70-dexnav.md](flows/70-dexnav.md). Decision: G14 below.

**Built:**
- DexNav comes with the Pokédex (START menu; R searches for the species registered with R in DexNav).
- A search sends every wild Pokémon on the map away except shinies, and no others spawn while it runs. The
  searched one appears with its cry (or the shiny sparkle) on a free encounter tile on screen, 3-9 steps away,
  wandering calmly.
- A step while running or on a bike makes it flee. Walking, surfing or creeping (hold A) is fine.
- When a search ends on its map (the target fled, got away or was battled, or the player stopped), the usual
  encounters start appearing again after 5 seconds of free movement, unless a new search starts (user,
  2026-12-15).
- The search window at the top of the screen shows name, level, chain and an arrow; within 4 steps it adds,
  by search level, the first move (over 1), ability and held item (over 2) and potential stars (over 4). The
  search level itself is in the DexNav menu's info panel.
- Test boot: `jade.py play --dexnav` (Route 102's grass, every species seen, a spread of search levels; it
  replaced `--champion`, whose setup `--soar` keeps; KNOWLEDGE.md §5).
- Walking into it (or it into the player, or A on it) starts its battle: the shown species, gender and shininess
  with DexNav's level bonus, perfect IVs, Hidden Ability, egg move and held item.
- The chain (consecutive DexNav Pokémon beaten or caught on one map) adds levels and shiny rolls, as upstream.
- Search levels are saved 4 bits per wild species (SaveBlock3 +224 B; slots in `src/data/jade_dexnav_slots.h`,
  append-only, kept up to date by `jade.py placements apply`). 15 battles with a species reach the top bonuses.
- The new-game settings screen has a DEXNAV row: a Nuzlocke run may turn it off; Options shows it read-only and
  A explains how to use DexNav.
- Tests: `test/jade_dexnav.c`; the settings rows in `test/jade_difficulty.c`; `test/save.c` (1464 B).

**Claude's choices (open to change):** the spawn distance (3-9 steps, on screen), the calm wander, fleeing at any
distance, the count-to-level table (0, 1, 2, 3, 5, 7, 10, 13, 17, 21, 25, 32, 40, 50, 70, 100), upstream's
15-second limit and 20-step range, 448 slots. Opening the START menu or any other script during a search ends it
and the Pokémon leaves; on a map change it stays as an ordinary wild Pokémon. Detector mode (hidden Pokémon
while walking) is off; no map has hidden tables.

### 15. Move system: inherent HMs, move relearner, move tutor, newer TMs (built 2026-12-15; not playtested)

Priority 1 (user, 2026-12-15). Flow and code map: [flows/80-inherent-hms.md](flows/80-inherent-hms.md). Decisions G16-a and G17-a.

- **Inherent HMs.** The 8 HM items go. A Pokémon that can learn an HM move and is in the party uses it by itself:
  auto-Surf, auto-Waterfall, auto-Dive (A on a dive tile with nothing in front), auto-Cut, auto-Strength, auto-Rock
  Smash and so on. The moves also show in that Pokémon's party-menu list as if it knew them. Each unlocks with its
  usual gym badge, and that gym's leader tells the player how it works.
- **Damaging HMs become TMs** (user, 2026-12-15, so Surf and the rest stay as coverage moves). The old HM
  gifters give the matching TM instead.
- **Move relearner screen** (level-up, egg and tutor moves; no TM relearner) and a **move tutor** for extra moves such as
  the elemental punches. Who the tutor is: open (not the Wailmer Pail girl, who is the mulch seller).
- **More and newer-generation TMs.** Free TM slots after the swap: see the flow. Raising `BAG_TMHM_COUNT` changes the SaveBlock1 layout.
- Built 2026-12-15 (flow 80 has the table of what is where). Still to do: Lisia's TM (Dazzling Gleam), Moonblast's Meteor Falls ball, the 76 TMs with no source (the user places them), mail stays (user decision), `tutors apply` / `tmgifts apply` / `tms apply` after any change on the tutor page.

### 21. Menu and UI quality of life (all four features built 2026-12-24, 1 playtested OK; flow 95)

User, 2026-12-24: four features, built one at a time after the user approves each. Order (Claude's, approved): 1 → 2 → 4 → 3,
with 3's renders shown before any code. Decisions G21-a to G21-d. No save-layout change planned for any of them.

1. **Party icons in the TM pocket** (G21-a): the bag picture gives way to the party's icons; colour = can learn the
   highlighted TM, grey = can't (or already knows it). Choosing a TM goes straight to "Teach X to a POKéMON?".
2. **Party icons in the Berries pocket** (G21-b): the same panel; colour = the berry helps that Pokémon (rules to approve).
3. **Start menu as an icon grid** (G21-c): Sword/Shield-like grid with a label under each icon, D-pad in all four
   directions, R = save, L = DexNav, for every start menu (Safari, link, Frontier included). Renders first.
   Built: full screen, teal jade, stripes see-through at 31%.
4. **Evolve from the party menu** (G21-d): no forced level-up evolution; an EVOLVE option; a short pop-up after battle.
5. **Battle info menu** (G21-g, built and playtested OK 2026-12-25): the L-button Battle Status screen redesigned.
6. **Move info panel** (G21-h, built and playtested OK 2026-12-25): L in the FIGHT menu, with a damage estimate.
7. **Running Shoes from the start, AUTO RUN option** (G21-i, built 2026-12-26, not playtested).

### 22. Mail delivery and holiday gifts (deliveries and the gift page built 2026-12-26, holiday gifts 2026-12-27; not playtested; flow 98)

User, 2026-12-26: Mom hands over a key item, the MAIL BOX, where she used to give the Running Shoes. It switches on
Mail delivery: every X steps a roll may send a Delibird down from the top of the screen with a present from Mom or
another important character. Also gifts on set dates (New Year, Christmas…) from the Pokémon Center nurse. The user
will send the list of gifts and when each can come. Assessment, plan and open questions: [design/MAIL_DELIVERY.md](design/MAIL_DELIVERY.md).

### 23. Pokémon sizes S, M, L, XL (built 2026-12-27, playtested in two rounds; flow 99)

User, 2026-12-27: each Pokémon has a size, S, M, L or XL, drawn by scaling its normal sprite (the GBA's affine
OBJ mode), no extra sprites. Plan from the assessment: 2 of the 3 free bits in `PokemonSubstruct0` (`unused_04`),
0 = M so old saves read Medium; rolled at creation, a `Size:` line for trainer teams; battle hooks in
`SetSpriteRotScale`/`TrySetSpriteRotScale`, the sprite engine's affine anims, the per-move affine-off switch and the
direct matrix writers, double-size mode for L/XL, feet kept on the ground; summary screen and followers next; icons
and the Pokédex stay unscaled. Mocks (real captures, OAM matrices patched, smallest and biggest sprites of the 604
species): `out/shots/size_mock2/` (scripts kept outside the repo). Built as planned (G23-a to G23-e); the summary
screen, icons, contests and the evolution scene are not scaled. Try it: `jade.py play --sizes`.

### 24. More settings and a grouped Options menu (approved 2026-12-27; every setting built, not playtested)

22 new settings (G24-a), an Options menu in pages (G24-b) and new-game settings asked in steps (G24-c). Renders:
`py jade/tools/options_mock.py`; design and status in flow 95 §9. **Built 2026-12-27, not playtested:** the tabbed menu with
the existing settings and goal 23's POKéMON SIZES; the new-game steps with the five run settings (G24-e), also on the RUN page; the GAME page (G24-f), the BATTLE page (G24-g) with its type analysis unlock (G24-h) the CONTROLS page (G24-i), the DISPLAY page (G24-j) and the SOUND page (G24-k).
Try them: `jade.py play --newgame`. The run settings are flags 0x882-0x886, so no
save layout change. Save space for more: `filler_92` (6 bytes) in SaveBlock2; the 16 bits beside the options are used up (GAME 5, BATTLE 6, CONTROLS 2, DISPLAY 3); 0 must mean
today's behaviour.

### 26. HP bar redesign (D2 with calmed type colours built 2026-12-27; nothing left but the user's playtest; flow 95 §10)

User: work on the HP bar UI in battle once the settings are fully done. It must not stray far from the usual look: it has to keep
the Emerald feeling. It has to fit goal 24's TYPE ICONS and FOE HP PERCENT. **First round (A, B, C: colours only, `hpbar_mock.py`)
turned down 2026-12-27:** too close to Emerald's own boxes. Second round, waiting for the user's choice (`py -X utf8 jade/tools/hpbox_concepts.py`):
D Pokédex card with a header in the type colours, E Rayquaza (dark emerald and gold, ten bar segments), F a gem with the HP percentage.
All three: predicted damage of the selected move on the foe's bar, lost HP that drains after a moment, marks at 1/2 and 1/4, stat changes and
status on the box, whole type icons, the trainer's remaining Pokémon. **Chosen: D, "improve on it some more, a bit less colorful and more creative"; predicted damage left out.**
Third round, waiting for the choice (`py -X utf8 jade/tools/hpbox_dex.py`): D1 the device (lens in the HP colour), D2 the page (folder tab,
type ribbons), D3 the scanner (one-colour screen that turns amber, then red). **Chosen: D2, with the types moved from the edge into the notch at the top right, merged seamlessly**
(`page` in that tool), on calmed type colours. Built the same day: `src/jade_healthbox.c`.

### 27. Seasons (asked 2026-12-27; all 6 stages built, not playtested; flow 45)

User: a seasons feature; it would need palette swaps, or perhaps new sprites or replacements.

How seasons change (G27-a): the real date at the start of a new game sets the first season. Badges 2, 4, 6 and 8 each move it on by one.
Once the player is champion, it moves on every 15,000 steps.

Look (G27-b): "B", new colours plus new tiles: mixed pink, red and gold trees, snow on roofs, ice on ponds, petals, leaves and snow in
the air. Summer is Emerald's own look. Mock-ups: `jade/tools/seasons_mock.py` -> `out/seasons_mock/` (`town.png`, `route.png`).

Seasons also change (G27-c) wild Pokémon, weather, small ponds (frozen in winter: walkable, with shortcuts; sea and
story routes stay water) and Berries (a favourite season each). All six stages (when they change, colours, tiles, frozen ponds, weather, wild Pokémon G27-g, Berries G27-h) are built, 2026-12-27; the stages are in flow 45. DAY TINT tints on top of the season.

### 28. Triple battles (asked 2026-12-27; steps 1 to 5 built, merged into main 2026-12-28, flow 25; nothing left open, G28-k)

User: "a triple battle engine upgrade like in Black & White; only a handful of trainers will do triple battles and a handful of wild
encounters that are triple encounters". The expansion has no triple battles (Emerald's engine is built for at most two Pokémon a side),
so this is engine work: three positions a side, adjacency for moves and abilities, shifting, the battle screen and HP boxes. Steps: 1 engine core (three positions a side, allies,
neighbours), 2 moves and abilities (reach, spread moves; no Shift, G28-e), 3 the screen (six sprites and HP boxes, target selection; mock-up to
the user first), 4 AI, 5 content (trainers list to the user first, grass patches, `play --triple`). The full suite after each step.
The Thousand-Year Tree's Nuzleaf gang (G19-m) stays a wild double: the triple version was dropped (user, 2026-12-30, G28-k).

### 29. Sword/Shield-style battle menus (asked 2026-12-29; steps 1-5 built, triples 2026-12-30 (G29-j); flow 95 §12)

User: "a dynamic battle ui like sword and shield, with the Fight, Pokémon, Bag, Run menu staying in a stack on the right and
getting replaced by the moves in a similar vertical stack. The horizontal dialogue box that announces moves and effectiveness
stays but gets very short and gives us more space" (reference: Game UI Database, Sword and Shield). Mock-ups:
`py jade/tools/battleui_mock.py` (out/battleui_mock/, on the captures of `jade/tools/shot/ui_base.txt`). Steps: 1 the short bar,
the background and the player's Pokémon lower; 2 the command stack; 3 the move stack with the info bubble; 4 doubles and triples
(mock-up first); 5 the slides in and out.

Status 2026-12-29: steps 1-3 built and captured (`ui_bar.txt`, `ui_stack.txt`, `ui_moves.txt`), not playtested. The move page's bar
ends at x 112 so the tail to the chosen move is 24 px long; the move buttons start at x 142. Z-moves' view is not drawn on the stack
yet (no Z-Crystal is placed in Jade). Then (G29-e) the L panel became the bar opened upward, sliding; step 4 (triples) was on
hold at the user's word, doubles' player HP boxes are 4 px higher. 2026-12-30: the user asked for step 4; three layouts of the
player's HP cards captured (`ui_triple_cards_mock.txt`, `out/battleui_mock/triple_cards.png`); the user picked C with changes
and it is built (G29-j), not playtested.

### 30. Surf race at Slateport's beach (asked 2026-12-29; built, not playtested; flow 100)

User: "add a mini-game at the slateport beach, surf racing. Player chooses a pokemon that knows surf and races starting from
the beach. There is also a quest tied to this once player tries it once. The quests are to win the surf racing with 1st place
x1, x3 and X10 times / Player gets rewards for 1st, 2nd and 3rd place. The race has 5 npc and 1 player. There are 2 npc with
fast pokemon, they have pre-defined paths. The fastest trainer takes mostly optimal lines but makes 2 mistakes which is where
player gets to overtake. The second fastest makes 3 mistakes and the rest of the npc have X1 speed pokemon that make 3 mistakes
each. [...] When the race mini game is active the path is cleared of trainers and npc and repel is on internally".

Status 2026-12-29: built (G30-a to G30-n; G30-g to G30-m after the user's first tries), one full race captured (`jade/tools/shot/surf_race.txt`): countdown, HUD, buoys,
rivals, 1st place, the warp back, the prize and the first-win item on the beach, the menu and the Attempts window. Tests
`test/jade_surf_race.c` (10). G30-h to G30-m not playtested by the user.

### 32. Friendship heart meter (asked 2026-12-31; built 2026-12-31, not playtested)

User, 2026-12-31: "add a friendship indicator (not now, add as a goal), its a heart meter that fills with increase
friendship and turns yellow when at max." Then, same day: "begin the friendship tracker heart" (G32-a: summary screen,
smooth fill). Built in `src/pokemon_summary_screen.c` (`CreateJadeHeartSprite`): a 9x8 heart at the end of the nickname
row on the POKéMON INFO page, filling from the bottom a pixel row per 1/6 of 255, yellow at 255; hidden on the other
pages and for eggs. Capture `jade/tools/shot/summary_heart.txt` (boot `bag`). (Goal 31 is the lived-in world, G31-a/b.)

### 33. Hall of Fame journey record (asked 2026-12-31; built 2026-12-31, not playtested)

User, 2026-12-31: a new Hall of Fame screen that sums up the journey, shown after the Hall of Fame has featured every
Pokémon and the trainer, before the game saves. Mock `jade/tools/hof_stats_mock.py` (out/hof_stats_mock/). On the mock
(same day): drop Super effective, Ran away, Critical hits, Leaders beaten, Ledges jumped, Berries picked, Splash used and
Rained on; then no MOST USED and no MVP page ("not worth the cost"); "move on with the rest".

Built (G33-a): `src/jade_journey.c` (flow 95 §14). Four pages, JOURNEY, BATTLES, POKéMON, FUN FACTS; L/R or the D-pad turn
them, A goes on, B back; A on the last page saves and the credits start. The Hall of Fame keeps its team record but no
longer saves before showing the team (`Task_Hof_TrySaveData` removed); the save (`SAVE_HALL_OF_FAME`) is the record's
last step, and a continue still replays the Hall of Fame unsaved. Counters: game stats 53-63 (wins, losses, knockouts,
own fainted, money earned, eggs bred, shinies, first-ball catches, rematches won, close calls, one-hit KOs) and
`SaveBlock1.jadeJourney` (44 B: start day, win streaks, Rare Candies, Mega Evolutions, items found, Repels, soars, surf
races, Delibird mail, longest session, Nuzlocke deaths, seasons seen, 16 town visits). Measured: EWRAM +52 B. Older saves:
`JadeJourney_UpgradeSave` clears stats 53-63 once (raw zeros there read as the encryption key) and starts the counters at
0. Worked out on the screen: win rate, best friend (party's highest friendship), top ball and biggest Pokémon (party and
boxes), quests done, first champion (play time). Background `jade/tools/journey_gfx.py` → `src/data/jade_journey_gfx.h`.
Also fixed: an Egg in the party stopped the Hall of Fame (its front animation never ended), which would now have lost the
save. Tests `test/jade_journey.c`. Captures `journey_record.txt`, `journey_hof.txt`, `journey_hof_end.txt` (boot `bag`).

### 34. The space simulation chamber (asked 2026-12-31; built 2026-12-31, not playtested)

User, 2026-12-31: after the Theta chapter, on the next visit to the Space Center a scientist thanks the player as soon as
they step in and tells of a **simulation chamber** built to prepare for such days, to train against other **candidate
trainers**; a doorway with a scientist who lets the player in once they have **chosen 3 Pokémon**; inside, **a white room
with space colour paint** (matching the space battle background), an opponent already standing in a corner; the player
walks a few steps and the battle starts after the opponent's line; **5 candidates** with Pokémon and moves that fit Space
Terrain; a win pays and gives tech/space rewards; candidates use **Brendan's space suit sprite with a black visor**.
Asked (G34-a): **a gauntlet of 3 of the 5 at random, no healing between, no boss; unlimited; both sides capped at Lv50 as
in the Battle Frontier; money plus a random space item.** Then (user, same day): the opponents' battle sprite is **the
user's floating astronaut**, made low-resolution in the game's palette (`jade/art/drafts/space/candidate_pic.py`).
User, same day, on the first conversion ("a severe lack of details … even the pokeball is barely decipherable"):
redone at the whole 64 px height from the art's own pixels (its 4x4 cells), colours measured by exact area per output
pixel, a colour that covers part of a pixel and stands out from its surroundings keeps it (lines, visor, reds, the
ball's band and button), the sampling grid shifted to the offset that matches the art best (v0.5.3).
User, same day: **keep that sprite as it is** (approved; no crop, no hand-drawn ball).
User, same day, on the room's first draft ("it looks like a front view of a space craft"): **floor tiles, and a wall with
space as seen from a steep angle, purple for now**; and **the space battle background had a stretch mark above the move
selection UI** (it was laid out for the old, taller text box): remade from the user's original image.

Built (G34-b, flow 97 §C): `src/jade_sim_chamber.c`, map `MossdeepCity_SpaceCenter_SimChamber` (10x9, tileset
`gTileset_SimChamber` from `jade/art/drafts/sim_chamber/make_chamber.py`), Space Center 1F's door and scientist
(`data/maps/MossdeepCity_SpaceCenter_1F/scripts.inc`), trainers 872-876 (class CANDIDATE, pic `TRAINER_PIC_SPACE_CANDIDATE`,
overworld `OBJ_EVENT_GFX_JADE_SPACE_CANDIDATE` from `candidate.py`), `FLAG_JADE_SIM_THANKED` (0xB25). Tests
`test/jade_sim_chamber.c`; captures `sim_thanks.txt`, `sim_gauntlet.txt`, `sim_room.txt` (boot `bag`). The room (second
draft): the Space Center's own floor tiles (its 1F), side edges, its doormat, a black border, and a two-row wall of space
squashed into purple streaks. The battle background (user, same day): **a new image with more of the Earth, used as it
is** (`src/space_earth_full.png`, git-ignored; no shift, no backfill, no watermark patch, nothing repeated or cleared:
user, same day, on a draft that repeated the rows under the bar): only reduced to the three 16-colour palettes; it has
586 distinct tiles and BG3 holds 512 (filled to the last slot, the battle froze at its start), so
`theta_battle_bg.py` draws the 86 tiles closest to another with that one, to 500 (758 of 38,400 pixels change
slightly). User, same day: **no sunlight tint in space battles** (the weather visuals' sun tint, G26-e, washed it
out yellow; `UpdateTint`, `src/jade_battle_weather.c`); the sun's battle effects stay. Claude's choices, open to change:
two Pokémon per candidate (ORION sun: Venusaur, Charizard; LUNA ice: Lapras, Cloyster; VEGA psychic: Metagross, Xatu;
RIGEL meteors: Aerodactyl, Tyranitar; NOVA out of reach: Togekiss, Starmie); the room, the doorway (2F's stair opening
in 1F's top wall, x 4-6, placed only after the chapter); the texts; the party healed for the run and given back exactly
as it was; no experience; bag items allowed (Hard/Radical block them anyway); prize money each battle (class CANDIDATE,
¥5000 at Lv50) and one item at the end, weighted (Stardust, Star Piece, Comet Shard, Moon Stone, Metal Coat, Magnet,
Light Clay, Cell Battery, Upgrade, Electirizer, Dubious Disc); the chamber's battles don't count in the journey record.

## Decisions

| ID | Question | Decision (2026-12-07) |
|---|---|---|
| D1 | Battle mechanics | Modern move data, Fairy type included (expansion defaults kept) |
| D2 | Species pool | Gen 1–3 plus later evolutions/pre-evolutions of those lines. Exceptions: Zorua (G10-a), Regigigas, Regieleki, Regidrago (G19-k), and the eight cloud families Starly, Pidove, Fletchling, Drifloon, Noibat, Rufflet, Vullaby, Hawlucha (G13-j, user 2026-12-29), and the Mirage spots' 28 families Roggenrola, Drilbur, Woobat, Axew, Carbink, Riolu, Gible, Deerling, Foongus, Petilil, Phantump, Fomantis, Shinx, Pumpkaboo, Binacle, Clauncher, Frillish, Wimpod, Mareanie, Alomomola, Skrelp, Sandile, Litleo, Rockruff, Bergmite, Salandit, Druddigon, Larvesta (G13-f, user 2026-12-29), and the hidden places' 10 families Comfey, Ducklett, Morelull, Skiddo, Rolycoly, Chewtle, Pikipek, Sigilyph, Sandygast, Pyukumuku (G25-m, user 2026-12-30) |
| D3 | Nuzlocke | A standalone toggle that stacks with any difficulty tier, not a tier |
| D4 | Changing difficulty mid-game | No. Tier and Nuzlocke are fixed at new game. |
| D5 | Animation speed | Options entry: x1, x2, x4, x8 |
| D6 | Level-up learnsets | **ORAS (`GEN_6`)**, not Scarlet/Violet (user, 2026-12-07; replaces Emerald's `GEN_3` with the Fairy pass). Trainer movesets stay as in vanilla: they are written out in `trainers.party`. |
| G5-a | Trainers without a team for the tier | Boosted Normal team: Easy levels −10% and IVs 0; Hard +10% and IVs 31; Radical +20%, IVs 31 and EVs (user, 2026-12-07). Chosen by Claude, open to change: Radical ignores Hard teams; EVs 252/252/6 in the best base stats; rounding to the nearest level. |
| G5-b | Level caps | Hard cap on Hard and Radical. Hard: the next gym leader's Hard ace level. Radical: the vanilla ace levels, "as unfair as possible". None on Easy/Normal (user, 2026-12-07). |
| G5-c | Battle rules | Hard and Radical: Set style forced, no bag in trainer battles (user, 2026-12-07). |
| G5-d | Trainer AI | Hard: smart AI. Radical: smart AI plus prediction. Easy/Normal vanilla. Partners unchanged (user, 2026-12-07). |
| G5-e | Easy | Weaker trainers only: levels −10%, IVs 0 (user, 2026-12-07). |
| G5-g | Options menu | Read-only grey rows for difficulty and Nuzlocke (user, 2026-12-08). |
| G5-i | Building tier teams | A local page (`jade.py trainers`) with drill-down columns group > trainer > team > Pokémon > field, editing down to moves, IVs and EVs (user, 2026-12-10). Claude's detail: Hard is the default tier; Normal can be edited too but the page says it is the vanilla game; abilities are limited to the species' own (the game refuses others). A Pokémon added on the page starts with IVs 0 on Easy, 20 on Normal (user, 2026-12-10), 31 on Hard and Radical; vanilla teams keep their own IVs. |
| G5-j | Team rules for gym leaders, Elite Four, Champion | User, 2026-12-11, from the Roxanne teams: (1) illegal moves are fine when they fit the Pokémon (no punches without arms; Head Smash on Rock Head Aerodactyl is fine); (2) Normal never has a legendary or mythical, except in a leader's Rematch 4 (the last fight), where one joins Normal and so Easy at ace+1, replacing a Pokémon to keep the vanilla size (amended 2026-12-11); (3) every Radical post-game fight (Rematch 1 on) has exactly one legendary, one level above the ace, never Kyogre, Groudon or Rayquaza; (4) Normal (story trainers: gym leaders, Elite Four, rivals, Aqua/Magma admins and leaders, Wally; the IV and item parts don't apply to filler trainers such as grunts and regular trainers, user 2026-12-11, see G5-l): in first fights only the ace holds an item, in rematches every Pokémon does (amended 2026-12-11); no EVs, IVs 20, the vanilla team size, no repeated species; (5) Hard: every Pokémon a suitable item (Eviolite only for frail or defensive Pokémon such as Chansey; Radical may use it freely, amended 2026-12-11), IVs 31, an offensive or defensive EV spread that matches its moves; legendaries only from Rematch 3 (or level-70s teams); (6) Radical: Hard's rules plus unfair sets and combos (e.g. Sharpness Choice Kleavor); (7) evolved or early-evolved Pokémon need an anime/manga/media reference (TEAM_REFERENCES.md); (8) at most 2 Pokémon off the leader's type, each with a reason; (9) ace levels follow Roxanne's curve. Normal teams may now differ from vanilla (this replaces goal 2's Normal = vanilla for these trainers). Claude drafted the other 41 trainers (Steven included: post-game, one fight, Registeel on Hard and Radical) with `jade/tools/team_draft.py` (2026-12-11), levels from Roxanne's aces shifted by each leader's vanilla gap; Hard Rematch 4 ace = 81 (user confirmed by asking to fix Roxanne's Rematch 4 Hard to it). |
| G5-k | Rival and Aqua/Magma teams | User, 2026-12-11: on **Easy** the rival has the starter **weak** to the player's (Normal/Hard/Radical keep vanilla's strong one); this needs no code, as each rival ID is named after the player's starter and gets its own Easy team. **May** uses her anime team (Beautifly, Skitty, Munchlax, Glaceon) and Sapphire's manga team with its nicknames (Chaka, Ronono, Phadodo, Tororo, Wailulu, Relili); **Brendan** uses Ruby's manga team with its nicknames (Zuzu, Nana, Coco, Popo, Mimi, Ruru, plus Plusle). The starter takes the manga nickname when it's the manga's line (May's Torchic line, Brendan's Mudkip line). Claude's choices, open to change: the reference teams replace vanilla in Normal too (vanilla size and levels); Easy is that Normal team at -10% with IVs 0; Normal admins keep their vanilla Pokémon and moves under rule 4 (Tabitha's second Mt. Chimney Numel becomes his manga Torkoal: no repeats); Hard/Radical admins use their manga/Masters Pokémon; Maxie and Tabitha bring 3 at Mossdeep (a multi battle); grunts keep the automatic tier boost. Drafted with `jade/tools/team_draft_story.py`. Courtney isn't in Emerald. |
| G5-q | First rival fight (Route 103) | User, 2026-12-30, in the trainers page: Treecko loses Quick Attack (Hard), Mudkip loses Water Gun (Normal and Hard), Wurmple loses Bug Bite (Radical), and one Radical Wurmple gets **Rest** for Poison Sting (illegal at Lv5, learnt at 8; kept on the user's word). Normal's Mudkip without Water Gun is **an exception to goal 2** ("water gun in a rival against a fire starter is too strong for normal mode"). Same answer: Mudkip's **Water Gun moves from Lv4 to Lv7** (`movepools.json`, Claude's choice of level, still before Mud-Slap at 9), so the player's Mudkip learns it later too. Left as they were, now illegal by a level or more: the Easy Lv4 Mudkips (vs. Treecko) and the Radical Lv6 Mudkips (vs. Torchic) still know Water Gun. User, same day: those stay ("keep other mudkips"); and on **Hard and Radical** this fight has **no held items** (the Oran Berries and Radical Wurmple's Focus Sash) and **IVs 20** for every Pokémon, because "at this stage player doesnt have a proper way to train or catch mons"; Radical keeps its extra Pokémon (Poochyena or Wurmple). An exception to G5-j's Hard rules (items, IVs 31) for this fight only. Claude's choices, open to change: 20 (Normal's IVs) for "low IVs" on Radical too; natures and abilities kept. The user then took the **EVs off the Hard teams** in the page (Radical keeps them). |
| G5-r | Wally's post-game rematch (VR_2) | User, 2026-12-30: "post game let Wally's level curve be the same as when he appears as a champion or challenger". VR_2's levels on all three tiers now come from TRAINER_JADE_CHAMP_WALLY: his Pokémon, ranked by their old level, take the champion team's highest levels (Normal 56-58, Hard 61-64, Radical 62-64, Radical Latios at the ace +1, 65). Species, moves (illegal ones kept), items and IVs are unchanged; Normal keeps the vanilla species, so this is an exception to Normal = vanilla. Steven's Latios already has IVs 20 on Normal (31 on Hard/Radical), so it was left as it is. |
| G5-s | Wally's extra battle at Mossdeep | User, 2026-12-30: "add an extra wally rival battle so wallys efforts are more recognised and he doesn't just appear in victory road directly after gym 3"; "mossdeep city entrance, wally catches player offguard before climbing the stairs and talks about how he has learnt to travel by himself and surfed all the way here. Also wally doesn't have a gardevoir in this game, it evolves into gallade". Built: `TRAINER_JADE_WALLY_MOSSDEEP` (871), triggers one step below both beach stairs (25-26,26 and 32-33,28), from Badge 6, once (`FLAG_JADE_WALLY_MOSSDEEP` 0xB26); "Wait up!", Wally appears 4 tiles behind the player, walks up, talks, battles, leaves; a loss brings the scene back. *Claude's* choices: Normal team Altaria 37 (Dragon Pulse for Dragon Breath, not legal at 37), Delcatty 36, Roselia 37, Magneton 35, Gallade 39 @ Sitrus Berry (Psycho Cut, Leaf Blade, Night Slash, Swords Dance); Hard and Radical automatic; the lines. User, 2026-12-30: "make every gardevoir gallade for wally, his team should be inspired by oras" (an exception to goal 2): every Wally team's Gardevoir is a Gallade (Psycho Cut, Leaf Blade, Night Slash, Swords Dance); where a tier already had a Gallade (Victory Road Hard and Radical), the Gardevoir became a Magnezone (Thunderbolt, Flash Cannon, Tri Attack, Volt Switch), as ORAS's Magneton line. Capture `jade/tools/shot/wally_mossdeep.txt` (boot `hooh`). Not playtested. |
| S-6 | Walking spawns as often on small grass patches | User, 2026-12-30: "check the encounter rate in 101 route, it seems too low, i see very few spawns that are far apart, validate it is consistent throughout". Route 101's rate is 20 like its neighbours; walking spawns ignore it and try one random tile on screen per attempt, so the redrawn Route 101 (about 24 grass tiles in view, against 35-38 on Routes 103/104) failed more often. Now each attempt tries up to 6 tiles (`JADE_OWE_TILE_TRIES` in `src/wild_encounter_ow.c`): an attempt finds grass about 70% of the time on 101, 84% on 103, 50% on 117 (before: 18%, 26%, 11%); still at most 4 out. Not playtested. |
| S-7 | Walking spawns make way | User, 2026-12-31: spawns "stay forever or until i beat or catch one of the 4"; of Claude's three fixes the user chose "Oldest swaps out": `WE_OWE_SPAWN_REPLACEMENT` on, so with 4 out the oldest leaves and a new one comes every 8 s (`JADE_OWE_SPAWN_TIME_REPLACEMENT` 480 frames; 10 s at first, 8 s on the user's word; the Littleroot park keeps its 4 s). Shinies still stay. Not playtested. |
| S-12 | Smoother battles | User, 2026-12-31: "look for lag and performance improvements on battle screen both wild and trainer". Measured with `jade/tools/shot/battle_lag.txt` / `battle_hitch.txt` (boot `givers`: a wild Zigzagoon, then Roxanne, A every 20 frames): the wild battle dropped 79 frames. Fixed: the command/move stacks' slide-in (`jade_battle_ui.c`: per-pixel `BlitBitmapRectToWindow` every frame, ~2-3 frames of work a frame, the 14-frame slide took ~40) shifts words; the buttons' rows are filled a word at a time (`FillPixelRow`); `WriteSequenceToBgTilemapBuffer` (bg.c) computes entries in place with the screen-block arithmetic out of the inner loop (`ClearBattleAnimBg`'s two 32x64 fills cost 3 frames; every window and menu uses it; test/jade_palette.c checks it against the old helpers on all screen sizes); `TimeMixPalettes` (palette.c) remembers each palette's last mix for the whole buffers (1.1 KB EWRAM; a palette is matched by a 32-bit hash of its colours), so weather and palette fades stop re-mixing unchanged palettes every frame (the fade-in after a battle or a door at night in rain ran at half speed for ~18 frames). After: 27 (wild). Left: the battle's load (5-6 frames on the transition's last frame, mostly `MoveSaveBlocks_ResetHeap`'s save-block move, the base game's anti-cheat; it could be dropped), the menu text (2-4 frames when a menu appears), the HP boxes' first drawing (1 frame), the return to the field's load (~9 frames behind the fade), Surf's own wave effect. v0.7.1. |
| S-11 | No multiplayer | User, 2026-12-31: "We do not need union room, or anything multiplayer related, remove them or disable them is possible". Disabled, not removed: the link code is woven through the expansion (saves, battles, menus, tests) and removing it would make every upstream merge conflict. `IsWirelessAdapterConnected` returns FALSE at once (it froze ~31 frames per call: three on the main menu, the Pokémon Center door), `OW_UNION_DISABLE_CHECK` TRUE, every entry says it is closed (`Common_EventScript_JadeLinkClosed`): the three upstairs attendants of every Pokémon Center, the link contest receptionist, the link Berry Blender, the Battle Tower link multis attendant; the Cable Club tutorial is skipped; the main menu never shows MYSTERY GIFT. v0.7.0. |
| S-10 | The same slow-down fixes elsewhere | User, 2026-12-31: "check if the same improvements can be done in other places in the game". Surveyed with new shot steps (`lag`, `load`, `prof`, `hitch`; `jade/tools/shot/lag_survey.txt`, `prof_report.py`): idle, Start menu, a Pokémon Center door, ten map crossings, 146 dropped frames. Fixed: the area pop-up's background blit (~210k cycles, a frame at every pop-up) is a plain copy; the Start menu's card labels are filled a word at a time (7 → 5 frames to open); the clock chip is read once a frame (`rtc.c`); the NPC bubbles keep their map's rows and their sprites; the follower's size is read when its species changes or every 32 frames; the Pokémon Center's Union Room check is off (S-11, 36 → 5 frames entering). After: 70. Found on the way: a crash after some warps (text printers left listed across `InitHeap`, now forgotten there). Left: the outdoor fade-in after a door runs at half speed at night (the expansion's time-of-day mix of all palettes every frame); each walking spawn (~1 frame, creating the Pokémon and its palette); the Start menu's text (5 frames); a few frames at crossings with other tilesets. v0.7.0. |
| S-9 | No slow-down or flash walking over a map's edge | User, 2026-12-31: "very visible slow down and for a split second something flashes" walking out of Petalburg to the west; their GIF showed trees turning brown for ~2 of its frames. Measured with `map_cross_lag.txt`: Petalburg → Route 104 dropped 6 frames, Petalburg → Route 102 5. Causes: the map loads within one long frame whose VBlanks sent the new palettes before the redrawn map; the season trees' whole-view redraw (~1M cycles, also run at the next crossing after any warp by a leftover flag); reloading tilesets the next map shares; the colour pick's library division. Now the screen is held until the redrawn map goes out with its palettes and tiles in one VBlank, shared tilesets are not reloaded, the cry pick and pop-up wait a frame, only trees changing colour are redrawn. After: 4 and 1 frames. Left (not done): the base game's map init and tileset copy, the pop-up's text (~350k cycles, one frame half a second later), each walking spawn (~150-265k, one frame each). v0.6.6. |
| S-8 | Never more objects than slots | User, 2026-12-31, a crash on Route 116 by Rusturf Tunnel ("COULD NOT SPAWN GENERATED OVERWORLD ENCOUNTER. TOO MANY OBJECT EVENTS EXIST"; the map has 35 objects, the game 16 object slots): "if there are ever too many objects then new spawns should not be generated or if it is necessary then low priority objects must be hidden". A walking spawn comes only when an object slot stays free after it (`JadeOWE_HasRoomToSpawn`, `JADE_OWE_FREE_OBJECTS_KEPT` 1); people walking into view already take the oldest wild Pokémon's slot when none is free (the expansion's `GetAvailableObjectEventId`); the DexNav target frees its spawn slot / the oldest generated Pokémon's object first. Raising the 16 (explored, not done): SaveBlock1 saves every slot (36 bytes each) and has 248 bytes free, so at most 22 slots, and everything after `objectEvents` moves (old saves need an upgrade step); or extra slots kept out of the save for wild Pokémon only. Sprites (68), sprite palettes (16) and OBJ VRAM also cap what can show. v0.6.1. |
| G6-x | Level-1 moves in power order | User, 2026-12-31: "clean all pokemon's lvl1 moves, some of them are too overpowered to be taught by just a relearn at the start of the game, evaluate all pokemon with lvl 1 moves with power more than 40 and stat boost too overpowered like nasty plot, swords dance and so on. refresh their movepool and push them in the level up order of power." Built (script in the scratchpad, written into `jade/input/movepools.json`, then `movepools apply`): in 529 learnsets, 769 level-1 moves with power over 40, or a strong status move, moved to the level of the first later damaging move of at least the same power (the learnset's last level when none). *Claude's* list of strong status moves: stat boosts (Swords Dance, Nasty Plot, Dragon Dance, Quiver Dance, Shell Smash, Calm Mind, Bulk Up, Shift Gear, Coil, Belly Drum, Tail Glow, Geomancy, Victory Dance, Clangorous Soul, No Retreat, Cotton Guard, Agility, Rock Polish, Autotomize, Iron Defense, Amnesia, Acid Armor, Barrier, Cosmic Power, Tidy Up, Fillet Away, Curse; placed like an 80-power move), healing (Recover, Roost, Soft-Boiled, Slack Off, Milk Drink, Shore Up, Synthesis, Moonlight, Morning Sun, Strength Sap; like 80), sleep and status (Spore, Sleep Powder, Hypnosis, Dark Void, Lovely Kiss, Sing, Glare, Stun Spore, Thunder Wave, Will-O-Wisp, Toxic) and the small boosts Growth, Work Up, Hone Claws (like 45). A level-1 copy of a move learned again later is dropped. 25 learnsets whose level-1 moves were all strong keep the weakest at 1. Not playtested; tests not run. |
| G27-i | Fewer strong ice types early in winter | User, 2026-12-31: "i do want some ice spawns but i don't think too much variety is good ... hold back some good ice types like smoochum, snorunt, evaluate for other seasons as well." *Claude's* changes: early winter routes keep only Swinub, Delibird, Spheal and Seel (102: Swinub only; 104: Delibird for Snorunt; 117: Delibird for Smoochum; 114: Swinub for Snorunt; Petalburg Woods and Route 118's land lose Sneasel); Snorunt moves to Route 123 (for a Swinub), Sneasel stays on 120 and Jynx on 121; Smoochum is gone. Spring and autumn left as they were (their early swaps are baby or common Pokémon; Route 101's autumn Shroomish is already in Petalburg Woods). Statics' moves follow G6-x's learnsets (Rhyperior, Entei). Not playtested. |
| G5-l | Grunt and Wally teams | User asked 2026-12-11 ("yes go ahead"); Claude's choices, open to change. **Grunts** (the 52 an Emerald script uses): **user, 2026-12-11: rules 4 and 5's IVs and items are for story trainers only (filler trainers such as grunts and regular trainers are excluded); grunts hold no items in any tier, IVs Easy 0, Normal 15, Hard/Radical 20. Every Poochyena/Mightyena and Zubat/Golbat is replaced in all tiers, in turn, by Murkrow, Sneasel and Alolan Rattata plus Qwilfish, Krabby and Carvanha for Aqua (user: Aqua needs Water types, no Cacnea) and Slugma, Houndour and Cacnea for Magma, evolved as far as the level allows.** Normal = the vanilla team with those swaps; Hard = vanilla +10% (evolved where the level allows) plus one Pokémon of the team's type, Radical plus two; at most 2 off-type (Aqua Water, Magma Fire/Ground). **Wally:** Mauville Hard is his manga Kirlia, Radical adds Kecleon; Victory Road (VR_1) uses his manga and Masters Pokémon at ace +10%; VR_2 (after the Hall of Fame) follows Roxanne's Rematch 1 curve plus his vanilla gap (Hard 66, Radical 69) and Radical has **Latios** at 70 (Claude's pick, no source); VR_3-VR_5 are unreachable and get no teams. Normal VR_2 holds only the ace's item, like Steven. Drafted with `jade/tools/team_draft_grunts.py`. |
| G5-m | Strong and special trainer teams | User, 2026-12-11: same rules as gym leaders and rivals, **no legendaries for anyone**. Drafted by `jade/tools/team_draft_trainers.py` (Claude's choices, open to change) for the 82 Cooltrainers, Experts, Dragon Tamers and Winstrates and Gabby & Ty's 6 interviews. **Normal:** vanilla Pokémon, moves and size, IVs 20, no EVs; the ace holds a Sitrus Berry; rematch stages (and Gabby & Ty 2–6) give the others a type booster; a repeated species is swapped (Nicolas's first Altaria → Vibrava/Flygon, Carolina's first Manectric → Flaaffy), so the vanilla ace stays last. **Hard/Radical:** IVs 31, items and EVs to match the moves; Hard +1 and Radical +2 Pokémon (at most 6) from a pool per class (Cooltrainer: Hoenn and Johto mid-game picks; Expert: Fighting; Dragon Tamer: Dragon; Winstrate: early-route Pokémon); **Gabby & Ty** (one double-battle trainer; user, 2026-12-11: the team needs pairs that work together and an even size) get whole pairs instead: Hard 4 (Magnemite line spreading Discharge + Minun with Volt Absorb; Voltorb line with Soundproof and Electroweb + the Whismur line's spread sound moves as the ace pair), Radical 6 (adds Porygon line spreading Discharge + Plusle with Lightning Rod; Loudred/Exploud use Boomburst, which Soundproof Electrode ignores); Normal stays the vanilla 2; a rematch family keeps the same added Pokémon, evolved by level. No references exist for these trainers, so nothing evolves early: level evolutions only, trade and stone evolutions from Lv 30. Levels: route rematches open before the post-game, so every stage uses the first-fight rule (ace = vanilla ace +10%, the others up to 1 below). Experts and Dragon Tamers have at most 2 off-type. Hard Breloom has no Spore (Radical keeps it). The Frontier Brains are left out: their trainers.party entries are Lv 5 Beldum placeholders; their real teams come from the Frontier's own data. |
| G5-n | "Everyone else" trainer teams | User, 2026-12-11: these are weaklings: **no items, no EVs, IVs 0**, and their Pokémon come from the wild Pokémon of the map they stand on, so the world fits together. Drafted by `jade/tools/team_draft_others.py` (Normal only; Easy/Hard/Radical stay the automatic boost) for the 602 trainers of the group that are fought somewhere. A vanilla Pokémon whose family lives on the map stays (moves included); any other becomes a family from that map that fits the class (Bird Keeper Flying, Fisherman fished, Swimmer/Tuber/swimming Triathlete surfed or fished, Hiker Rock/Ground...), preferring one that shares a type with the Pokémon it replaces, evolved by level (level evolutions only), with no moves listed (level-up moves). No repeats while the map has another option. A themed class keeps its vanilla Pokémon when nothing on the map fits (88, mostly Black Belts, Battle Girls, Ruin Maniacs and Aroma Ladies). Rematch stages use their first fight's map; gyms, the Trick House, the S.S. Tidal, the Abandoned Ship and other maps without wild Pokémon keep their species; the Seashore House uses Route 109. **User, 2026-12-11: happy with every draft (G5-j to G5-n); all applied to trainers.party and built.** |
| G11 | Champion system | User, 2026-12-11: the design and answers under goal 11; "go ahead with placeholders" for art. Built the same day. The user's review of Claude's choices (same day): no Elite Four door block, a champion who runs the Elite Four meets a random challenger in the champion room; stand-in leaders must keep the rooms' levels rising (built as a level shift to the replaced member's ace); the rest kept. `play --champion` dev shortcut added. |
| G11-a | Champion team rework | User, 2026-12-11/13 (applied 2026-12-13): champions only; Hard/Radical avoid type overlap except specialists (Wallace, the Elite Four and Steven, Steel); Red gets Espeon for Lapras and Mewtwo on Radical; Leaf loses Arcanine; some single-battle teams lead with a setup or defensive Pokémon; one weather each on Hard and Radical (rain Wallace, sun Leaf, snow Glacia, sand Steven); Normal champion teams = the Hard sets with IVs 20 (items and full EVs for all), **Wallace included** (an exception to goal 2's vanilla Normal); Steven keeps Blastoise as his Fire answer; no champion fights in doubles. Draft: `jade/reports/champion_rework_draft.py`. |
| G12 | Riki's EV/IV training | User, 2026-12-13/14: Black Belt Riki in a new coast house on Route 106 at 66,16 (the shore filled with sand around it; Dewford spots rejected as too close to the other houses); a 1v1 against an Imposter Ditto (Shell Bell, IVs 31, 252 HP EVs, every tier) at the level of the player's Pokémon; no whiteout, fighter healed; no rematch after a loss; IVs ¥2,000 a stat, ¥10,000 for all, only after a lost trial and until champion once; EV sparring and the EV reset always free; partners Walrein, Shiftry, Aggron, Gardevoir, Ludicolo, Sceptile (Lv1, Memento). Playtest notes (2026-12-14): the partners appear in a white flash and idle (walk in place, look around); the Imposter animation must play on Ditto (upstream fix #11194 backported); the summary's skills page shows EVs on L, IVs on R, stats on A, with the controls in the top-right prompt. |
| G13 | Soaring | User, 2026-12-14: 1/4 zoom, average colour, GBA limits (G13-a); gaps filled automatically, made to look hand-drawn with shores and tile edges, not painted (G13-b); flight bounds near routes and cities; an "A Land" prompt over a visited place, landing with a black fade then Fly's landing; unlocked as in ORAS by a Steven cutscene and the Latis' island, where the Lati approached joins without a battle and the other roams (G13-c, G13-d); the Eon Flute wherever Fly works, from the bag or Select, playing the first half of Fly; landing only at marked places, towns and routes alike (G13-e); every Mirage spot, active from the start of soaring, with ORAS's daily rule (G13-f); every off-grid place (G13-g). Built the same day (map, screen, flute, landing); story and Mirage spots to do. **First playtest (user, same day):** the Lati event comes at Steven's Route 118 scene, "similar to ORAS", and the Lati is Lv30; soaring has its own music; B does nothing while soaring; the name and "A Land" plates use the map name pop-up's look, not a white box; the Lati was missing and the Eon Flute showed a decompression error (fixed: the Lati picture is `.rlfast`). **Story answers (same day):** the Latis swoop down at Steven's Route 118 scene and carry the player to Southern Island; Emerald's own Latis go ORAS style (no TV roamer after the Hall of Fame; the Eon Ticket visit gives the Soul Dew); soaring plays `MUS_ROUTE119`; each Mirage spot type starts with a copy of the user's Mirage Tower pool, edited in the placer. **Second playtest (same day):** places behind a gate or door (the Safari Zone and the like) appear only as a marker at their gate, not as drawn maps; the partner is the Lati the player chose, never one picked by gender; Southern Island was a trap (its bounds cut off) and the gap-filled shorelines were glitched: all fixed. **Third look (same day):** the user redraws the gap fill by hand in a tile painter (`jade.py soarpaint`) with recommended tiles and patches, instead of more auto-tiling; the walls are shown, with the vanilla fog weather's texture over everything outside the flight bounds (no new art needed). **Fourth look (same day):** the gap base goes back to each nearest map's border pattern (no learned fill); the fog is removed. **Seams (same day):** vanilla's 2-metatile loop errors may only slide maps along an unseen seam (one at Route 103 -> 110), never block Dewford's exit or overlap Verdanturf; Littleroot pinned so the painting never slides. **White haze (user, 2026-12-15):** "i like the 'shade outside the wall' overlay ... add that in but with a fading white that goes completely white outside ... it shows true boundaries so player's don't keep hitting the wall": the map is painted white outside the flight bounds, 30% at the wall rising to solid white 8 metatiles out (`soarmap.py`, default; `--no-haze` turns it off). This replaces the fog, which stays off. |
| G13-h | Soaring map redesign, second attempt | User, 2026-12-27: another try with Claude Design, from a compact pack that teaches how tiles work (elevation, neighbours, coasts, borders). The result must have no distinct seams: no straight lines, no diagonal borders between two kinds of area. Missing transition tiles (volcanic rock to trees and the like) are made by program before the handover. Claude's choices, open to change: Claude Design paints terrain and height pictures instead of tile ids; the made tiles exist only in the soaring picture; the 2026-12-15 rules stay (real maps untouched, no open ground right behind walkable ground); an applied design replaces the painted cells, whose file is kept. Pack and importer: `jade/tools/soar_kit.py`; brief: [design/SOAR_KIT_README.md](design/SOAR_KIT_README.md). |
| G13-i | Touched-up soaring map in the game | User, 2026-12-27: yes to our own touched-up map instead of a new Claude Design one, with the lighter haze (16% at the wall to 45%; before 30% to solid white) and no walls inside the region, so hidden places can be reached by soaring only. The hidden places themselves are still to come. Claude's choice: Route 122 is drawn with its old outline there, since its new shore ended in a straight line of forest. |
| G13-f | Mirage spots on the soaring map, built | User, 2026-12-29: "add mirage spots to the soaring map next. For it's encounter pool, let's add some handpicked later generation pokemon". The user chose one map per type (4 small maps: cave, forest, island, mountain; all 8 spots of a type lead to it, each spot keeping its own place on the soaring map), one spot a day as in ORAS by the game clock, a pool Claude drafts per type (the draft taken as it was: "Use this draft"), and the clouds' levels. This replaces the earlier plan of the Mirage Tower pool edited in the placer (G13 story answers). Built: the 32 ORAS spots (`soarmap.py` MIRAGE) are exported to `src/data/jade_soar_spots.h` (`sJadeSoarMirages`); each day the spot moves 13 down the list from a start the Trainer ID gives, so all 32 come round in 32 days and every save has its own order (`src/jade_mirage.c`). Today's island floats on the soaring screen (128x128 sprites per type and season, `jade/tools/soar_mirage_gfx.py`); over it the name plate and "A Land" show, and landing sets the player down on the type's map. The maps (*Claude*, copies of vanilla places hardly anyone sees, the user may redraw them in `mapedit`): `MAP_MIRAGE_ISLAND` is Emerald's Mirage Island (Route 130's other layout, its rocks, berry soil and outer whirlpools taken out), `MAP_MIRAGE_FOREST` Faraway Island's jungle, `MAP_MIRAGE_CAVE` Altering Cave with its way out walled up, `MAP_MIRAGE_MOUNTAIN` the top of Jagged Pass with the hideout's door rock again; the cave's picture from the air is Navel Rock's islet. Each map is its own Nuzlocke area (`MAPSEC_MIRAGE_ISLAND` is Emerald's own, unused before; `MAPSEC_MIRAGE_FOREST`, `_CAVE`, `_MOUNTAIN` are new). They are left with the Eon Flute, the cave too (no Escape Rope or Dig). Pools (out of 100, the stage set by level): cave Roggenrola 20, Drilbur 18, Woobat 18, Axew 14, Carbink 12, Riolu 10, Gible 8; forest Deerling 20 (its season's coat), Foongus 18, Petilil 16, Phantump 14, Fomantis 12, Shinx 12, Pumpkaboo 8 (any size); island, on land and water, Binacle 20, Clauncher 18, Frillish 16, Wimpod 14, Mareanie 12, Alomomola 12, Skrelp 8; mountain Sandile 20, Litleo 18, Rockruff 16 (Lycanroc Midday or, 18:00-5:59, Midnight), Bergmite 14, Salandit 12, Druddigon 12, Larvesta 8. Their tables in `placements.json` list them for the DexNav; the real pick is `JadeMirage_PickWildMon` in `TryGenerateWildMon`. `play --mirage`. |
| G13-l | The starter island | User, 2026-12-30: "One of the mirage island is supposed to have starters which appear by time, morning gen 1, evening gen 2 and night gen 3." Asked: **one of the 8 island spots** (the others keep the sea pool), and at **midday all three generations mixed**. Built: the island on Route 124 (`JADE_MIRAGE_STARTER_SPOT` 19) has only starters in its grass on its day: morning Bulbasaur, Charmander, Squirtle; midday all nine; evening Chikorita, Cyndaquil, Totodile; night Treecko, Torchic, Mudkip (`JadeMirage_GetStarter`, tested). Claude's choices, open to change: the Route 124 spot; even odds; the clouds' levels; user, same day: **always the first stage** ("Always keep the first stage of starter"); its water keeps the sea's Pokémon; `play --mirage` asks for it first. User, same day: "Why doesn't dexnav list them? Add them in": the DexNav lists a map's table, and the island's lists the sea's Pokémon on every island day, so on the starter island's day it now gets the time's starters in those slots (`JadeMirage_GetLandInfo` in `src/dexnav.c`); Squirtle, Totodile and Mudkip got DexNav slots (`dexnav_registry.py` reads the pools from `jade_mirage.c`). |
| G13-j | Rustling clouds on the soaring screen, built | User, 2026-12-29: "add rare soaring encounters, they can be found in the noisy floating clouds (like a shaking grass tiles of later generations) and encounter begins if player runs into them". The user chose one table for the whole sky, levels with the Badges, the place under the cloud as its Nuzlocke area, and about one cloud a minute; then, told that Jade's pool (D2) holds almost no flyer that isn't already wild, to add a few new flyers found only in the clouds. Built (`src/jade_soar.c`): 40-80 seconds into a flight a white cloud shakes 64-104 pixels from the rider (three frames and a pixel each way, like rustling grass), its shadow 22 pixels below, drifting on the wind; left alone it blinks away after 20 seconds. Flying into it: a gust, then a wild battle on the sky background, then back in the air where the rider was (a loss whites out). The table (*Claude*, the user may change it): Starly 18, Pidove 16, Fletchling 16, Drifloon 14, Noibat 10, Rufflet 9, Vullaby 9, Hawlucha 8 (out of 100), in the stage the level has reached (Staravia from 14, Staraptor 34; Tranquill 21, Unfezant 32; Fletchinder 17, Talonflame 35; Drifblim 28; Noivern 48; Braviary and Mandibuzz 54). Levels: 28-32 with up to 5 Badges, 32-36 with 6, 36-40 with 7, 40-45 with 8, 55-60 after the Hall of Fame (*Claude*). The place under the cloud is the stitched map the soaring map draws there, or over open sea the nearest one (`JadeSoar_MapsecAt`, from `sJadeSoarMapPos`); also the met location. The eight families are switched on in `include/config/species_enabled.h` (the Pokédex size and the save stay the same: the national count already runs to Hydrapple). Graphics: `graphics/jade_soar/cloud.png` from `jade/tools/soar_cloud_gfx.py`. `play --clouds`. |
| G13-k | Lati's boost: a whoosh and wind lines | User, 2026-12-30, after trying `--soar`: "add a boost sound effect and light visual effect when boosting on lati when holding R". Built: as a boost starts (R held while flying) the Fly move's whoosh (SE_M_FLY, not again within 40 frames), and thin white wind lines stream past the rider against the way of flight while it lasts (8 sprites drawn in code, `jade_soar.c`). Same report: a rustling cloud's Pokémon had no moves (a Staraptor that could only Struggle): since 1.18 `CreateMonFromTemplate` leaves empty move slots empty, so the cloud's Pokémon now asks for MOVE_DEFAULT (`JadeSoar_CreateCloudMon`, tested). Second look (2026-12-30): "when changing direction on lati boost, the wind gush effect from previous direction should disappear" (right, up, right, up made a + of lines): a change of the boost's direction now clears the lines still flying (capture `soar_turn.txt`). |
| G13-m | Ho-Oh after the rain on the soaring map, built | User, 2026-12-30: "proceed with steven and wally > ho-oh" (QUEST_DRAFTS §9a leaves the details to Claude). *Claude*: with the Rainbow Wing in the bag, a step in rain, a thunderstorm or a downpour sets `FLAG_JADE_SOAR_AFTER_RAIN`; the next flight shows Ho-Oh (any season, before the season's bird), its cry and "After the rain, a rainbow arcs over MT. PYRE...", a rainbow over Mt. Pyre and Ho-Oh (64x64) looping below it; the flight uses the rain up. Lv70, Sacred Fire, Brave Bird, Recover, Calm Mind. Defeated: back after 500 steps and new rain; never again in a Nuzlocke run, where MAPSEC_MT_PYRE_SKY is its area. A second quest, `QUEST_HO_OH_SKY` "After the Rain" (id 101), starts with the wing and ends on the catch. `play --hooh`. Save note: `VAR_JADE_BIRD_RETURN`'s step count moved up one bit (4 birds), so a save mid-countdown may misread it once; no layout change. Not playtested. |
| G13-n | Mewtwo's retreat on a Mirage island | User, 2026-12-30: "one of the mirage island to be a spot to find Mewtwo, so make it a 1% one time encounter chance in a meadow (as Mewtwo peaceful retreat after the first pokemon movie)"; then: remove the Mt. Pyre Mewtwo; running keeps it there, beaten it is gone for good with "Mewtwo has left this region to escape the humans once again"; a quest from the sailor who sees the player has caught Mew, hinting at a chance on a far island (not by name); a message about a mysterious strong presence each time the player lands there; the quest makes the island appear much more often. Built (`src/jade_mirage.c`, `data/scripts/jade_mewtwo.inc`, flow 60): the island spot by Route 114 (`JADE_MIRAGE_MEWTWO_SPOT` 18), 1 in 100 in its grass, Lv70; `FLAG_JADE_MIRAGE_MEWTWO_MET` (0xB27) set when caught or beaten; `QUEST_MEWTWO` (id 102) from Lilycove harbor's sailor once `FLAG_CAUGHT_MEW` is set. *Claude*, open to change: the Route 114 spot; Lv70; the harbor sailor (he runs the ferry to the islands); "more likely" = one day in three while the quest is open; caught: gone without the message; the quest title "A Strong Presence" and the lines. The Mt. Pyre 6F static (#17) removed. Not playtested; tests not run (the user's token budget). |
| G31-a | A lived-in world: townsfolk talk about Jade's additions | User, 2026-12-30: "fill NPCs that talk about some our new additions in the game like weather system, migration encounters (soaring), reaction to the theta episode (before and after texts about falling meteors) and so on. Make the world more lived in" (the user writes new quests meanwhile). First batch built (`data/scripts/jade_folk.inc`), *Claude's* lines on 12 vanilla townsfolk, called before their own line: Theta chapter during/after (Fallarbor gentleman, Mossdeep old man and girl; Lavaridge old man during only); seasons (Fortree old man spring/autumn/winter, Slateport sailor summer/winter, Pacifidlog fisherman); battle weather (Slateport Pokéfan); soaring (Lilycove sailor: the birds' seasons after the Hall of Fame; Fortree man: rustling clouds, and Lilycove art dealer: Mirage spots, both with the Eon Flute; Pacifidlog girl: Ho-Oh's rainbow with the Rainbow Wing). Special `JadeSeason_GetCurrentForScript`. Not playtested; tests not run. |
| G31-b | Townsfolk, second batch | User, 2026-12-30: "Go ahead with next batch". *Claude's* lines on 7 more vanilla townsfolk: Verdanturf man (Mewtwo's rumour after the Hall of Fame, without its name; once met, "it moved on"), Rustboro woman (the hidden places, with the Eon Flute), Dewford woman (the surf race), Mauville maniac (Delibird's mail), Mauville woman (the QUESTS log, once the player has a Bike), Rustboro boy (Route 121's triple grass, from Badge 6), Verdanturf camper (Pokémon sizes). Built; not playtested; tests not run. |
| G13-e | No leaving Southern Island without a Lati | User, 2026-12-22: "prevent player from leaving jade island without lati, steven stops you". Walking out, Steven already stopped the player (`JadeSoar_EventScript_EonIslandStay`); now Fly, Teleport, the PokéNav map's Fly and soaring are off there too until a Lati is chosen (`JadeSoar_LatiChoicePending`, checked in `Overworld_MapTypeAllowsTeleportAndFly`; match calls wait as well). Escape Rope and Dig were already off on that map. So the Lati choice always ends in the same visit and is not a quest (G19-g). |
| G14 | DexNav | User, 2026-12-15: the expansion's DexNav rewired to the overworld encounters (option B of Claude's report): when a species is selected for search, every other wild Pokémon on the map despawns except shinies and only the searched one spawns; running makes it flee, the player has to walk. A DexNav battle counts as the area's first encounter in a Nuzlocke run ("the player can't realistically improve the bonuses, as they are forced to catch the spawn anyway"); a Nuzlocke run can switch DexNav off, chosen at new game and read-only in Options afterwards. It comes with the Pokédex. No detector mode. Bonuses grow with saved search levels, compact (4 bits per wild species, SaveBlock3 +224 B). Same day: after a search ends (flee, battle), the usual encounters return after 5 s unless DexNav searches again; `play --dexnav` replaces `play --champion`. |
| G5-h | Options menu | The rules aren't rows: A on a grey row opens a dialogue box (Nuzlocke: the rules, one per page; difficulty: its description) (user, 2026-12-08; replaces listing the rules as rows). |
| G5-f | Settings screen | The vanilla tier is called "Normal". Difficulty and Nuzlocke rows both shown from goal 5 on; Nuzlocke has no effect until 5b (user, 2026-12-07). |
| G2-b | Goal 2 timing | Batch 2 onwards waits until all mechanics are in place (user, 2026-12-07). |
| G2-a | Trainer move fixes (goal 2) | Use the move closest to vanilla damage, even a Gen 4+ move the player can't teach in this game (Charge Beam, Shadow Claw, Giga Impact). |
| D7 | Sound at anim speed x2–x8 | Music at normal speed; battle sound effects muted while a sped-up animation plays, unmuted after. After the user's 2026-12-11 playtest (a second-long pause after every sped-up send-out): at x2–x8 the battle no longer waits for a send-out cry to end; the cry plays on (`BattleAnimSpeed_IsCryHolding`; x1, link and recorded battles still wait). |
| Q-a | Lost Nuzlocke run | All Pokémon caught that run go to the park, as caught, Lv5 with their natural moveset. A new Nuzlocke run may catch one, Safari-style, 100% ball. Empty park and the starter event with a park Pokémon in the party must work. |
| Q-b | What carries over | Keep name, gender, trainer ID, options; reset the rest incl. Pokédex; restart at the truck without Birch's speech (changed by N-6); non-Nuzlocke whiteouts stay vanilla; park outside the area rule. Gifts and the starter never go to the park. |
| Q-c | Park outside Nuzlocke | Park Pokémon can only be caught in a Nuzlocke run after a lost Nuzlocke run. Non-Nuzlocke runs still see the park map, with no Pokémon. |
| Q-d | Park contents | Only the last lost run (each lost run replaces the park). |
| P-1 | Dead Pokémon | Released after the battle, with a message. |
| P-2 | Gift in a used-up area | Still given. A gift uses up its area if the area is still open. |
| N-1 | Where a faint kills (Nuzlocke) | Only in battles where losing whites out: wild and trainer battles. Faints in the Battle Frontier (incl. Pyramid, Pike), Trainer Hill, secret bases and link battles are ordinary faints (user, 2026-12-08). |
| N-2 | When the area rule starts | Once the player has the Pokédex (FLAG_SYS_POKEDEX_GET; it comes with the first Poké Balls). Earlier wild battles don't use up their area. Gifts always use theirs (user, 2026-12-08); the starter no longer does (N-5). |
| N-3 | A dead Pokémon's held item | Goes back to the bag, except on Radical, where it is lost with the Pokémon (user, 2026-12-08). |
| N-4 | Saving after a lost run | The new run is saved right away, so a reset can't bring the lost run back (user, 2026-12-08). |
| N-5 | The starter and Route 101 (Nuzlocke) | The starter doesn't use up Route 101: its first wild encounter can still be caught (user's playtest, 2026-12-08). |
| N-6 | Where the next run starts | Not the truck: in the middle of Littleroot Town, as if the intro were done (clock set, rival met), with Birch's rescue next. Skips the clock and the rival again (user's playtest, 2026-12-08). |
| N-7 | The park map | For now a temporary empty square the size of Littleroot with some grass; the user redraws it later in Porymap (user, 2026-12-08). |
| N-8 | The park entrance | A gate, instead of walking off Littleroot's west edge (user, 2026-12-08). Changed after the playtest (user, 2026-12-09): the placeholder hut and its gatehouse map looked bad, so the gate is now an open-sided gate building with no inside map. It sits in Littleroot's bottom-left corner (x 0–2, y 15–18); the player walks left into its open right side and comes out of the same gate in the park, with one warp each way. The attendant stands in the park beside the gate. The user restyles or moves it in Porymap ([PARK_MAP.md](PARK_MAP.md)). A walkable pond with water Pokémon in the park is a later cycle (user, 2026-12-09). **Changed again (user, 2026-12-14):** the user painted a new entrance in the soaring painter, a red-roofed house in a clearing west of Littleroot, and asked for it in the overworld. It is a new 6x20 map, `MAP_LITTLEROOT_PARK_ENTRANCE`, joined to Littleroot's west edge; the house door leads into the park, which the player leaves through its gate as before. Littleroot's gate and sign became grass as painted; the park sign moved to the user's new sign. |
| N-9 | Which park Pokémon appear, and when | Any species of the park list, appearing while the player is in the park, with no need to leave and come back; more than 12 species must be possible (user, 2026-12-08). Claude's details: the expansion's overworld encounters, on tall grass, up to 4 at once, the oldest replaced every 4 seconds, all wandering calmly. |
| S-1 | Shiny odds | 1 in 2,048 for every new Pokémon of the player's (wild, gift, egg) instead of 1 in 8,192 (user, 2026-12-08). Claude's detail: done with extra rolls, so the shiny threshold itself and the shininess of existing and trainers' Pokémon don't change. |
| S-2 | How long a shiny overworld Pokémon stays | Never despawns while the player is on its map, stays through a save, is gone after its battle (run or knocked out) and when the player leaves the map (user, 2026-12-08). Claude's details: an NPC walking into it is blocked; if every overworld Pokémon out is a shiny and an object slot or sprite palette must be freed, the oldest shiny still goes (a missing NPC could block the story); park shinies take turns like the other park entries. |
| S-3 | Shiny spawn effect | A sparkle and the shiny sound when a shiny appears (user, 2026-12-08). |
| S-4 | Spawns when a cutscene starts | Every overworld Pokémon leaves when a cutscene begins, except shinies (and the DexNav target) (user, 2026-12-23). Scenes started by stepping on a trigger or by the map itself; not scenes started by talking, since signs, Cut trees and the PC start the same way. |
| S-5 | Where Pokémon spawn | Only on tiles the player can reach from where they stand without leaving the current mode: on land, land tiles reachable on foot (ledges and elevations respected); surfing, water tiles reachable by surfing (user, 2026-12-23). After switching mode the old spawns stay until they despawn normally; new ones use the new mode. |
| G3-a | Where the ~97 missing families go | The user assigns each one personally with a local drag-and-drop page on a Hoenn map that also shows where each Pokémon can already be caught (user, 2026-12-08). Built as `jade.py placer`. |
| G3-b | Legendaries and mythicals | Open the Mystery Gift islands (Faraway, Birth, Navel Rock, Southern Island) by making their tickets obtainable in-game. The user places static encounters one by one in the same tool (user, 2026-12-08). |
| G3-c | Evolution items Emerald lacks | Both: found in the world (item balls, hidden items) and sold in a shop (user, 2026-12-08). Shops and item placement: see G3-i. |
| G3-d | Extras | All four: place the regional forms needed for Obstagoon, Perrserker, Cursola, Sirfetch'd, Mr. Rime and Clodsire; all starters in one save (the unpicked Hoenn and Johto ones later, e.g. post-game gifts); both fossils and both Latis; Girafarig learns Twin Beam for Farigiraf (user, 2026-12-08). |
| G3-e | More room in encounter tables | Keep the slots and their rates as they are, and switch on time-of-day tables instead (user, 2026-12-08). `OW_TIME_OF_DAY_ENCOUNTERS` is TRUE. A map's plain table is the morning table, and the game also uses it for any time and method without a table of its own, so untouched maps play as before. The placement page has Morning / Day / Evening / Night tabs. A new day, evening or night table follows the morning table as it currently is, the user's morning changes included, and only the slots changed in that time's tab differ (user, 2026-12-08). Hours: Gen 6 (`OW_TIMES_OF_DAY` = GEN_6, user, 2026-12-08, for a longer evening): morning 4–11, day 11–18, evening 18–21, night 21–4. The day/night tint and time-based evolutions follow the same hours. |
| G3-f | New Mauville's generator | A Lv36 Magnezone feeding on the generator stands at tile 30,5 of New Mauville Inside, shown with its own overworld sprite. Stepping on the switch (33,6) starts the battle; the generator stops only once Magnezone is beaten or caught, and the battle can't be fled (user, 2026-12-08). Talking to it starts the same battle; after that the switch works as in vanilla. Built: `FLAG_JADE_NO_RUNNING` is `WE_FLAG_NO_RUNNING` (blocks Run, Roar, Whirlwind) and Project Jade also refuses Poké Doll and Fluffy Tail under it; `FLAG_HIDE_NEW_MAUVILLE_MAGNEZONE` hides it, and saves with the generator already off never see it. Statics follow the Nuzlocke chart as usual. Test: `test/jade_new_mauville.c`. |
| G3-g | Route 113's lost Cubone | A Lv24 Cubone stands at tile 53,4 of Route 113, shown with its own overworld sprite. Not a battle: talking to it asks whether to take it along (YES/NO; NO leaves it there to ask again). It has 31 Attack and 31 Defense IVs (the rest random) and knows Power-Up Punch, Rage, Bonemerang and Focus Energy. Power-Up Punch is not legal for Cubone; the user chose it anyway (user, 2026-12-09). As a gift it uses up Route 113's Nuzlocke area if still open (P-2). `FLAG_HIDE_ROUTE113_CUBONE` hides it once taken. Test: `test/jade_route113_cubone.c`. |
| G3-h | Placed static encounters (to build in the apply step) | Rules (user, 2026-12-09): every static the user placed is a special encounter shown with its own overworld sprite. Placed legendaries and mythicals appear only after the Elite Four (`FLAG_SYS_GAME_CLEAR`), except Kanto Articuno, Zapdos and Moltres, which are there from the start; placed non-legendary statics are there from the start. The vanilla legendaries are unchanged (Regis as vanilla, Kyogre/Groudon/Rayquaza story). Running away leaves it there; one that is knocked out comes back after the player next beats the Elite Four, like Emerald's Groudon/Kyogre/Rayquaza; a caught one is gone. A "special move" replaces its fourth move (it keeps its three newest level-up moves) and legality is ignored, per the notes in placements.json: Articuno Calm Mind, Zapdos Hurricane, Moltres Eruption, Entei Thunder Fang, Raikou Charge Beam, Suicune Life Dew, Mewtwo Psystrike, Celebi Geomancy (stays Lv24 on purpose), Togekiss Mystical Fire with Serene Grace and its sprite facing right. Mauville City Porygon (Lv5, tile 4,13): it escaped the Game Corner and is seeking refuge, so it is a YES/NO gift like the Route 113 Cubone, not a battle; it knows Conversion, Reflect Type, Revelation Dance and Tackle and has Adaptability (not a Porygon ability). Only this Porygon gets it: the species data stays as it is. Built as ability slot 3 (`JADE_SPECIAL_ABILITY_NUM`; the box's `abilityNum` has 2 bits and vanilla uses 0–2), which `GetAbilityBySpecies` maps to a per-evolution-line table (`src/data/jade_special_abilities.h`), so only a Pokémon created with slot 3 has it, and it stays through evolution. No save layout change. Ability Patch and the Day Care don't pass it on. |
| G3-i | Tickets, shops, found items, Treecko | Tickets (user, 2026-12-09), each after the Elite Four and opening its Lilycove ferry route: Eon Ticket from Dad in the post-game S.S. Ticket scene at home (Southern Island, the Lati not seen on TV); Old Sea Map from Mr. Briney, wherever he is moored (Faraway Island, Mew); Aurora Ticket from the Mossdeep Space Center 2F scientist (Birth Island, Deoxys); Mystic Ticket from the Mt. Pyre summit old lady (Navel Rock, Lugia and Ho-Oh). Saves already past Dad's scene don't get the Eon Ticket. Scripts: `data/scripts/jade_tickets.inc`; test: `test/jade_tickets.c`. Shops, always open (user, 2026-12-09): Slateport market's TM stall (11,47) also sells Galarica Cuff, Galarica Wreath, Peat Block, Deep Sea Scale, Deep Sea Tooth, Dragon Scale, Upgrade, Razor Claw and Razor Fang; the Lilycove Department Store 3F left clerk also sells all ten evolution stones, Electirizer, Magmarizer, Dubious Disc, Protector and Reaper Cloth. Found items: the placer gets an item mode, and the user places item balls and hidden items. Treecko: the user placed it (Route 120 grass). The user will add more statics, story and items of their own later, so those aren't flagged as missing. |
| G6-c | Types, stats, abilities | User, 2026-12-10: the type changes listed under goal 6 are the only ones wanted, so they are hardcoded (no page UI); abilities get a UI on the movepool page, all three slots. Later the same day the user asked for base stats on the page too: sliders in steps of 5 with the original marked and a reset, so the stat changes moved into movepools.json. New base stats must apply to Pokémon already in a save at once, not at their next level-up, so the party is recalculated on load. Megas left as they are. |
| G6-b | Fairy TMs | User, 2026-12-09: Dazzling Gleam, Play Rough, Moonblast and Draining Kiss become TM51-TM54 (added, nothing replaced), given by NPCs: Draining Kiss from Wanda's boyfriend, Play Rough from the Day Care Lady, Dazzling Gleam from Lisia at the end of her ORAS-style introduction (to be built with goal 7), Moonblast "at Meteor Falls" (Claude placed the ball on the B1F 1R lake island, late game; the user can move it in the placer). |
| G6-a | How movepools are edited | The user edits them on a local page, not by typing (user, 2026-12-09): per Pokémon the current ORAS-based lists, a column of legally learnable moves, and a column of all moves that can be dropped in even when illegal, for thematic fits. Built as `jade.py movepool` → `jade/input/movepools.json` → `jade.py movepools apply`. |
| G3-l | Mega Stones in the placer; extra flags | User, 2026-12-26: "let's start placing the mega stones around hoenn, add them to placer tool"; the user places them. The free flags had run out; the user chose **a new block of 512 flags at the end of SaveBlock3** (append-only, older saves load them unset) over the ~67 spare system flags. Claude's choice, open to change: a placed Mega Stone stays hidden until the Theta chapter is done (the shard page announces them; it fits the story; since G19-j: until Zinnia gives the Mega Ring), on any save started after the stone is placed (an older save shows it at once); only the 53 stones for Pokémon in the game are listed. |
| G3-k | Mints in the shops | User, 2026-12-24: the expansion's mints, from early in the game, in PokéMarts, for a Full Restore's price (3,000); every PokéMart sells only 3, and the department store all of them (the user said Celadon; Hoenn's is the **Lilycove Department Store**, 3F right clerk). Claude's split, open to change: ~~Oldale Adamant/Modest/Jolly~~ (user, same day: Oldale is too early, the player can't afford them; **no mints in Oldale**; Petalburg's and Rustboro's are in the lists those marts switch to after Norman's badge and after meeting the Devon employee, so the earliest mints are Rustboro's), Petalburg Timid/Bold/Impish, Rustboro Calm/Careful/Brave, Slateport Quiet/Relaxed/Sassy (the Trick Room natures), Mauville Lonely/Naughty/Hasty, Verdanturf Mild/Rash/Naive, Fallarbor Lax/Gentle/Serious, Lavaridge Adamant/Timid/Bold, Fortree Modest/Jolly/Careful, Mossdeep Calm/Impish/Brave, Sootopolis Quiet/Relaxed/Sassy, the League Adamant/Modest/Timid, the Battle Frontier Jolly/Calm/Bold: the most-used natures early and more than once, every mint at least once outside Lilycove. Built 2026-12-24. |
| G3-j | Evolution items in the world | User, 2026-12-09: Claude places them; at least 2 of each of the 30, existing vanilla finds count, none hidden, almost all before gym 6, each a reward (dead ends, behind trainers or HM obstacles, not by an entrance), nothing vanilla removed or moved. NPC gifts come on top of the NPC's usual reward, never instead of it, and no gym leader gives one except Wattson after TM Thunderbolt. Gifts: Trick House Master Linking Cord after puzzle 1, King's Rock after puzzle 2, Dubious Disc after puzzle 3 ("the most eccentric"); Mr. Stone the Upgrade on a visit after the Exp. Share; Steven Metal Coat (after TM Steel Wing); Capt. Stern Deep Sea Tooth (Oceanic Museum); Day Care Man Oval Stone; Pretty Petal Wailmer Pail girl Sun Stone; Wally's aunt (Wanda's house) Dawn Stone; Prof. Cozmo Moon Stone (after TM Return); Wattson Electirizer; Weather Institute scientist Ice Stone (after Castform). Prism Scale's second copy is kept for a side quest the user writes later. Item balls: see placements.json (note "evolution item"); the user moves them in the placer as they like. |
| G10-a | Rogue Zorua arc, part 1 | The user's plot (2026-12-09), steps and rules under goal 10: a Zorua posing as Mew takes the player's TM case on Route 102, shows up after Scott in Petalburg and at the Woods' west entrance (20,34), waits at 38,35, turns into Zorua when talked to, battles (no catch, no run, HP floor 10% then flees) and returns the case and anything it stole with Thief. Lv8, max IVs, Naughty, Thief at first. The only Zorua in the region; it joins the player for sure later (Sootopolis, meeting 8: G10-j). Nuzlocke: chase battles don't use the area's encounter, faints still kill. Woods scene from the west door only (user, 2026-12-09). Built 2026-12-09; a wild Pokémon can't steal with Thief in this engine, so there is nothing to give back besides the case. |
| N-10 | What a park Pokémon keeps | Its nature, IVs and shininess, as they were when it died or when the run was lost, so resources spent on them (mints, Hyper Training, IV items) aren't wasted. Every catch goes to the park, dead or alive (confirms Q-a). Still a fresh Lv5 with its natural moves (user, 2026-12-08). Claude's details: a hyper-trained stat counts as 31; the species stays as caught; old saves are converted and their entries get random stats. |
| G15-a | Expansion features switched on | User, 2026-12-15: berry upgrades (`OW_BERRY_MUTATIONS`, `MOISTURE`, `MULCH_USAGE`, `WEEDS`, `PESTS`, `SIX_STAGES` TRUE; `ALWAYS_WATERABLE` and `IMMORTAL` stay FALSE; no save change, the BerryTree struct already has the fields); `OW_FOLLOWERS_COPY_WILD_PKMN` TRUE (Ditto, Zorua and other Transform/Illusion/Imposter followers copy wild Pokémon); `OW_SHOW_ITEM_DESCRIPTIONS` ALWAYS (Claude's choice: FIRST_TIME grows SaveBlock3); all 16 `B_NEW_*_PARTICLE`/palette switches TRUE; `B_FLAG_INVERSE_BATTLE` = `FLAG_JADE_INVERSE_BATTLE` (0x495, cleared after every battle) so a script can set it before a trainer battle (an inverse-challenge trainer is planned). `B_NEW_TERRAIN_BACKGROUNDS` TRUE (user approved after `out/terrain_backgrounds.png`, 2026-12-15). Left off: victory-catch, random trainer abilities, mining minigame (explained, no decision yet), Megas and Dynamax (not yet), Tera (towards the end). Mulch has no source in Emerald (since the G3-j follow-up the Wailmer Pail girl in Route 104's flower shop sells all eight, G16-b). |
| G15-b | Priorities after goal 14 | User, 2026-12-15: next is a move tutor and newer-generation TMs plan; Lisia (goal 7) is top 3; rogue Pokémon battles (goal 11 responsibility) top 4. Goal 2 (split fixes): `pss_batch.py` finds 0 hits to fix on the current Normal teams, so it is closed. |
| G18-a | Surf mounts | User, 2026-12-16: replace Surf's blue blob with the Pokémon itself, half submerged, the rider on its back; facing down the rider sits behind its head so more of the Pokémon shows; only a slightly higher rider on small Pokémon; the mount is the first Pokémon that used Surf. The user approves the sprites before they go into the game. Tool: `py jade/tools/surf_mounts.py` writes `out/surf_mounts/` (mounts/<species>.png, ripples.png, meta.json, review sheets); it changes nothing in graphics/ or src/. Not integrated. |
| G18-a | Surf mounts | User, 2026-12-16: the Pokémon that used Surf replaces the blue blob, half submerged, the rider on its back and behind its head facing down, a slightly higher rider on small ones, the first Pokémon that used Surf; the user approved the sprite sheets (several rounds of per-species fixes, kept in the tables of `jade/tools/surf_mounts.py`) and then asked to put them in. Built 2026-12-16: `src/jade_surf.c`, `graphics/jade_surf/`, `src/data/jade_surf_mounts.h`, `test/jade_surf.c`, `play --surf`; 129 species, +224 KB of ROM; flow 90. Not seen in game. |
| G19-a | Quest system | User, 2026-12-20: a quest log with a current objective and Main, Side and Request sections, on the PokéNav (a QUESTS option; fallback a custom screen). Quests are recorded from the start and appear once the player has the PokéNav (option 1). Requests can repeat, fail and be redone; champion quests pause. Written on a local page, `jade.py quests` (`jade/input/quests.json`): quest giver, unlock / success / fail / pause conditions as pickers + notes, stages with map pointers picked on a map view, cutscenes as beats (actor, action, path or tile on the map, note), a fetch form (items or a Pokémon with criteria, validity, dialogue, random variants), rewards, and a World encounters tab for rogue, totem and event Pokémon (place, appearance condition, set, totem boost, battle rules). Save cost planned: about 130 B of SaveBlock1 (544 B free). Totems: Zorua leads the player to the first one as an introduction; the rest appear once the player has been champion; Zorua also leads to Mew, replacing the old Mew map event. |
| G19-b | First two quests (from the anime) | User, 2026-12-21: from the Advanced-era brainstorm (`jade/docs/design/ANIME_QUEST_IDEAS.md`) the first two to write are **The Bad Omen** (AG107) and **The Thousand-Year Tree** (AG037/AG007). Bad Omen: Fortree NPCs warn that Absol is a bad omen; on Route 120 in a thunderstorm the Absol crosses the player's path; further on, the player catches up with the same NPCs, the Absol appears and roars, all three are pushed back a tile and lightning strikes where the player stood; the Absol flees, the NPCs see it was a messenger, and all three warp to the NPCs' house for the reward. Thousand-Year Tree: Zorua turns into a Nuzleaf in front of the player and leads them to the tree (the first totem, Shiftry). Drafts with Claude's details (the FortreeCity_House5 couple, Scope Lens and a later catchable Absol, Nurse Joy missing, Lv33 totem with Def/SpD +1, rewards) in `jade/docs/design/QUEST_DRAFTS.md`, awaiting the user's review. User, 2026-12-28: picked **the rogue story trio** (The Sleepless Woods, The Thousand-Year Tree, The Bad Omen) to build next. **Thousand-Year Tree built 2026-12-28** (`play --tree`, flow 85), not playtested. Claude's choices: it is the champion's first rogue report (G19-l), so the Shiftry is Lv60 (Miracle Seed, Leaf Storm / Hurricane / Dark Pulse / Fake Out, +SpA +SpD), not Lv33; Birch calls 300 steps after the title, never inside Fortree's PC; Chansey heals at the counter while Joy is gone, white-outs included; the great tree is drawn at Route 120 (6-8, 73-76), moved from x4-6 to keep the secret-base shrub at (5,76); the scene is a single lead (a Zorua in the party turns into a Nuzleaf, otherwise the younger sentry leads); after a white-out the Shiftry returns at the meadow's mouth; rewards Leaf Stone from the hollow and 3 Lum Berries from Joy; Chansey stays beside Joy afterwards; quest id 72. **Reworked the same day after the user's first look (G19-m)**: a new great tree, the bush, the den inside it and the Nuzleaf double battle replace the tree at (6-8, 73-76), the single lead to it and the meadow's-mouth return. |
| G19-c | Rogue reports | User, 2026-12-21: **totems are rogue Pokémon**: they keep the totem aura, boosts and look, but the game calls them rogue Pokémon (the word "totem" isn't used). Rogue quests appear **only while the player holds the champion title**, and each one **starts with a PokéNav report**. A report arrives once its conditions hold and a step count has passed. **At most 2 reports are open at once**; a new one can arrive as soon as a slot is free and its conditions hold (user, 2026-12-21: not in waves). The order can be random or fixed per report. Replaces G19-a's "Zorua leads the player to the first totem before the title": The Thousand-Year Tree is now rogue report #1 (fixed order) after the League, with the player's own Zorua turning into a Nuzleaf (fallback if Zorua isn't in the party). Claude's pick, open to change: rogue quests sit under Main quest (champion duties) in the log. To build: the quest page needs a rogue-report section (conditions, step count, fixed position or random pool, the report text). |
| G19-d | Rogue difficulty and music | User, 2026-12-21: on Hard and Radical, rogue Pokémon get boosted levels. Rogue battle music: MUS_C_VS_LEGEND_BEAST (the Johto legendary beasts' theme) is fine. |
| G19-e | The Bad Omen, agreed | User, 2026-12-21: agreed with all of QUEST_ABSOL_OMEN as drafted (the FortreeCity_House5 couple, the storm, the push and the strike, Scope Lens, the later catchable Absol). The user asked for lightning and scorch sprites in the game's style and palette: drafts in `jade/art/drafts/absol_storm/` (a 3-frame bolt and 2-frame ground flash in the battle Thunder palette; a fresh and a cooled scorched-grass metatile in Route 120's BG palette 2; a storyboard), **approved by the user 2026-12-21**. Not yet in the build. **Built 2026-12-28** (`play --omen`, flow 85), not playtested. Claude's choices: the couple wait on the walkway outside their treehouse from the first visit (not while the Tree runs); talked to from the east they squeeze past in a short fade (the walkway is one tile wide); the storm covers all of Route 120 at stages 1-2 and stops its weather tiles; the Absol crosses the path at row 19 and the warning plays in the meadow below (rows 24-27, couple at 1-2,26); the bolt, flash and scorch are sprites rather than metatiles (the approved art); the messenger Absol (Lv30 Adamant, Super Luck, Night Slash / Future Sight / Swords Dance / Quick Attack) waits at (2,28) and is back on every visit until caught (flag 0xB40), not the next day; quest id 73. |
| G10-b | Zorua's backstory and arc | User, 2026-12-21: Zorua comes from a foreign region; Zinnia brought it (never named before her post-game Deoxys story). It escaped her through its mischief, noticed the player helping Prof. Birch, and steals to get their attention. Its real motive: it knows a greater threat is coming, **Theta-Deoxys** (a new Deoxys form; its forme, Cosmic Rune and ability Cosmic Reversion were built 2026-12-23, G6-f; the story is later), and is looking for a trustworthy trainer. Arc: suspicious → interesting → trustworthy → friend, over **8 meetings**: (1) the TM case (built); (2) Granite Cave: Zorua drops a Twisted Spoon at the entrance, a raging Lv16 Kadabra whose spoon was stolen attacks within 1 tile (unmissable static), Zorua giggles and leaves; (3-4) Zorua becomes interesting; (5-6) it helps the player in need; (7) Sky Pillar: Rayquaza lies injured from a fight with an "invader" (Deoxys, revealed later) and won't respond; Zorua takes Rayquaza's form and drives Groudon and Kyogre off; (8) at **Victory Road's exit** Zorua catches itself for the player (was "the entrance" in G10-a; **moved to Sootopolis, right after vanilla's Rayquaza scene**, by the user 2026-12-24, G10-j). Claude's proposals for 3-6 and refinements of 2, 7 and 8 are in `jade/docs/design/ZORUA_ARC.md`. User, 2026-12-21: keep 3 (Slateport harbor, the net), 4 (Meteor Falls, the second Cozmo) and 5 (Weather Institute, the wrong Shelly); 6 (the user's, after turning down the Seafloor Cavern heal and the Space Center partner battle): **Magma Hideout, side by side**: Tabitha demands a fair double battle with equal numbers, Zorua (disguised as a grunt) joins the party for that battle only and the player picks one fewer, it runs off afterwards; then **Zinnia appears for the first time as "???"**, taking off a grunt disguise, talks to herself about chasing Zorua and why it chose the player, and leaves. Draft QUEST_ZORUA_6 in QUEST_DRAFTS.md §4 (Tabitha's battle becomes a double on all difficulties). The refinements are still awaiting the user. |
| G19-f | One rogue before the title | User, 2026-12-21: at least one rogue encounter happens before the champion title, to set a precedent of what's to come, at a quiet time with a long walk, e.g. between the 4th and 5th gyms (the Cycling Road Ursaring was only an example). Claude's draft: **The Sleepless Woods** (QUEST_ROGUE_VIGOROTH in QUEST_DRAFTS.md §3): after badge 4 + 500 steps, Prof. Birch passes on a rogue report by PokéNav (the champion is away); a rogue Vigoroth Lv32 (Uproar) keeps Petalburg Woods awake and the Slakoth sleep on Route 104; reward Leftovers. **Agreed by the user 2026-12-21, with the Vigoroth at Lv30** (not 32), so a player who catches it can raise it before it evolves at 36. **Built 2026-12-28** (`play --woods`, flow 85), not playtested. Claude's choices: the Vigoroth stands at Petalburg Woods (42,18); its crashes come every 64 steps in the woods; the approach is worked out from where the player stands; Birch's thanks call rings 50 steps after the battle; quest id 71. |
| G19-g | Vanilla chores in the quest log | User, 2026-12-22: before new quests, every existing quest and request of the vanilla story becomes a PokéNav quest or request; every chore must be accounted for. Claude's catalogue: `jade/tools/vanilla_quests.py` (overview `jade/docs/design/VANILLA_QUESTS.md`): 21 Main chapters (the story, badge by badge, each unlocking after the last), 26 Side quests (one-off tasks: Cozmo's meteorite, Rusturf Tunnel, New Mauville, the Trick House, the Winstrates, the Seashore House, the fossils, Wingull's errand, the Coin Case, the Fan Club, Shoal Cave, the Berry Master's wife, contests and the museum, the Scanner, the Pokédexes, the Regis, the weather legendaries, the Frontier symbols, the four in-game trades…), 4 Requests (repeatable: the weekly Pacifidlog TM, the glassblower's ash, the Lotad/Seedot records, the Lilycove lady) and 4 Jade quests already built (Zorua part 1, the Lati partner, Riki, champion duties). Every stage succeeds on a flag or var the vanilla scripts already set, so no vanilla scene changes. 43 free hand-outs with no task (talk once, get an item; daily berries) stay out of the log and are listed in the overview. `--write` seeded `jade/input/quests.json` (55 entries) for the quest page. User, same day: free gifts stay out of the log; the Trick House stays one quest (8 stages); **a quest appears in the PokéNav only once it is acquired**: by talking to its NPC giver, by finding its object (the Mirage Tower fossil, the Scanner, the Sealed Chamber braille), or for Main chapters when the one before is done. Nothing shows as an unstarted task. All are "hidden until it starts". User, same day: **only a task left open counts.** A talk that starts and finishes the job in the same conversation is never logged (the engine adds a quest when the acquiring talk ends only if its last stage isn't done); carrying something to someone is a quest from the moment the player holds it (Cozmo: "Deliver the meteorite", acquired on taking it at Mt. Chimney; the Scanner: on picking it up, since Capt. Stern only asks when you hold it); optional exploration nobody asks for is not a quest (the Mirage Tower and Desert Underpass fossils). Claude applied the same test to the rest: also out as one-talk tasks are the Hidden Power coin guess, the Berry Master's wife, the weekly Pacifidlog TM, the Winstrates (one scripted gauntlet), Riki's trial (fought in the talk, no rematch), and the Lilycove quiz and contest ladies; out as exploration or a scene, the Regi braille and the National Dex upgrade (plays by itself after the Hall of Fame). The Hoenn Dex starts when Birch hands it over; the asks (Giga Drain girl, Coin Case, Fan Club, Shoal Cave, the trades, the Lotad records, the favour lady) are logged only if the player can't do them on the spot; the contest quest is given by the museum curator. User, same day: **the Regis stay a quest** (acquired on reading the Sealed Chamber braille); **the Winstrates stay out**; the Lati partner is out too, since the player can no longer leave Southern Island without one (G13-e). Now 46 quests (22 Main, 21 Side, 3 Requests); the dropped ones are listed in the overview under "Not quests". 2026-12-28 (user: "move on to next quests"), the Jade scenes built before the log got entries too: Zorua's meetings 2-8 (`QUEST_ZORUA_2`..`_8`, Side) and the Theta chapter's 4 quests (`QUEST_JADE_THETA_1`..`_4`, Main, QUEST_DRAFTS §5). Claude's choices, open to change: each meeting is its own quest (meeting 1 stays "The fox who steals"); they read only the story vars, so most meetings are logged DONE as their scene ends (the scenes are surprises on the main path; only meeting 2's Kadabra and meeting 8's full-PC wait show an open stage); the optional meeting 4 shows only when played; the Theta draft's stages 2 and 3 of "The Dragon Lord" are one stage (flow 85). |
| G19-h | Where PokéNav calls ring | User, 2026-12-24: **quest calls can ring anywhere** (caves and buildings included). Only a call that starts its own time-sensitive tracker, like the League's challenger call (G11, the absence countdown), waits for a town, city or route. Applied to the Theta chapter's two calls (Cozmo's, the Space Center's). |
| G19-i | The user's first own quests | User, 2026-12-27: "build the quest system now", with two quests written on the quest page. **There's always a bigger MAGIKARP** (Request): a Dewford fisherman (new NPC at 10,0) with his L Magikarp beside him wants to see a bigger one; the reward once is a Gyaradosite, or 10 Rage Candy Bars if the player already has one; a shiny XL Magikarp gets a surprise offer of his shiny Feebas (never hinted), also after the reward; after that trade he talks of retiring. **A Hot Delivery** (Side): after 4 badges and a first Day-Care stay, 200 steps later the Day-Care man waits outside the fence and asks for a Pokémon with Magma Armor or Flame Body, keeps it after a confirmation and gives the new key item **Incubator** (eggs hatch as with Flame Body); from then on he keeps up to 4 eggs warm (the player's or one the Day-Care found), 1000 per hatched Pokémon taken back; an egg taken back before it hatches costs its share of the warming done (cycles taken off since he took it, out of those it had then) of 1000, rounded up to the next 50, nothing if it has had none (user, 2026-12-27: "% of 1000 for unhatched eggs ... rounded up and factor of 50"). Also: Destiny Knot added to Wanda's boyfriend's rewards. Claude's choices (open to change, flow 85): "bigger" is XL by stored size, also with sizes off; the Magikarp may come from the PC; the Feebas is Modest and XL; he won't take the party's only fighter and returns its held item; a found egg goes into the incubator when the player turns it down or has no room. Save (said to the user): 328 B appended to PokemonStorage (it had 1568 B free), two hand-given extra flags, VAR 0x40FA. Built 2026-12-27, not playtested. |
| G19-j | Mega Stone quests | User, 2026-12-27: "Make these quests visible once key stone is received since almost every one of these require a revisit which the player wouldn't know. Also some of these like new mauville gives more than 1 mega stone for one quest. So you can hide them in the map instead, mega stones get a special twinkle in the overworld instead of a pokeball. Survey quests are just an indicator of where to find the mega stones. Some stones that are given by npc like steven and league stranger are visible in the quest board but the description says to talk to these people for more information." Answers: the map stones **appear with the Mega Ring** (changes G3-l, which had them after the Theta chapter); **the user's split**: 6 NPC givers (the League traveller: Venusaurite, Charizardite X and Y, Blastoisinite, Meganiumite, Feraligite; Prof. Birch: the 3 Hoenn starters' stones; Steven in Meteor Falls: Metagrossite, Aggronite, Steelixite, Mawilite, Sablenite, Scizorite; a Meteor Falls dragon elder: Salamencite, Altarianite, Dragoninite; Cozmo: Clefablite; Mr. Stone, "Last Requests": Latiasite, Latiosite, Mewtwonite X and Y) and 28 stones on the map behind 8 survey quests (Mt. Pyre, Storm Chaser, Safari, the sea, New Mauville, Fortree, Sootopolis, the desert); **Claude picks the spots**; **every stone twinkles** (none hidden). All 14 quests are Side quests, taken silently with the ring (one PokéNav line says leads were added). Claude's choices (open to change, flow 85): a survey stage is done when its stone is owned anywhere (bag, PC or held); a giver explains on the first talk with the ring (his met flag, stage 1), then hands over a stone for each of his Pokémon in the party not owned yet (stage 2 ends when all of his are owned); the existing givers keep their usual talk otherwise; the traveller (a hiker, League 1F 14,8) and the elder (Meteor Falls 1F 24,17, by the Route 114 way in) are new NPCs; Mr. Stone gives both Lati stones for either Lati. Save: six hand-given extra flags (0xB58–0xB5D), no layout change. Built 2026-12-27 (`play --megastones`), not playtested. |
| G19-k | Legendary quests (7a built, the rest waiting) | User, 2026-12-27: "add all regis to the game, regigigas if static encounter exists, should be moved to an island in area F of hidden map. it also has a braille puzzle much like the other regis, it only has an entrance once player has caught all 3 original regis. much like the other regi caves, it also has a puzzle in the first room explained on the wall in braille, it says bring all 3 regi in party and 3 fainted pokemon only then will the father appear"; "a visible quest to catch all legendary birds, but the legendary bird all appear as soaring encounters, they circle the map during their respective season. Articuno during winter, moltres during summer, zapdos during autumn (after becoming champion once)"; "regidrago and regieleki as optiona catch for regigigas quest, they are available as the forgotten regis quest, both can be found during a thunderstorm weather in a new cave in the rapids right to slateport"; "after catching all 3 bird trios, a quest to find the sea guardian appears around the sootopolis underwater area." **No code yet:** build when the mechanics are there. Answers: Lugia opens after **the Kanto trio only** (the Galarian birds stay in Artisan Cave, outside the quest); **all three birds** fly only after the first championship; in a **Nuzlocke run** Regigigas's puzzle wants **the 3 Regis and 3 empty slots** instead of 3 fainted Pokémon. No Regigigas static existed (Gen 4 is off), so it is new. Drafts, Claude's details and open points: `jade/docs/design/QUEST_DRAFTS.md` §7 (the rapids = Route 134's currents; Lv70 for the new legendaries; a defeat returns after 500 steps). **Build when ready:** B1 soaring encounters (birds, then Lugia), B2 area F's island (Regigigas, then the forgotten Regis). Then (user, 2026-12-27): **"go with your suggestions, birds Lv60"**, and the Regigigas quest is called **Atlas' Lair**: while the forgotten Regis' quest runs, Route 134 always storms in autumn; Lv70 for the new legendaries, the birds Lv60; a defeat returns after 500 steps; the birds' old spots stay empty. **Built (2026-12-28, user: "add regigigas in the second room next"):** Regigigas Lv70 in Atlas' Lair's second room (8,7, facing down), Crush Grip, Zen Headbutt, Payback and Revenge (*Claude*: its level-up set at 70 keeps Crush Grip, which the last four by level would drop), catchable, can run (back on the next visit), a defeat brings it back after 500 steps outside a Nuzlocke run (`JADE_LEGEND_REGIGIGAS`, `FLAG_JADE_DEFEATED_REGIGIGAS`), its deep cry from behind the door when the wall opens (*Claude*). `play --lair`. User, 2026-12-29: "add the Regigigas quest to the log": built, `QUEST_REGIGIGAS` (Side, "Atlas' Lair", 4 stages as drafted; it starts the moment the third Regi is caught in the Pokédex, stage 1 ends when the rock gives way, stage 2 on the wall's first reading, stage 4 on Regigigas caught or defeated). User, 2026-12-29: "add it once they commit": `QUEST_REGI_FORGOTTEN` (§7b, scenes G19-q) built: starts on reading the small braille plate, stage 1 ends with the lightning scene, stage 2 when the storm cave's hunt is over (*Claude*: so outside a Nuzlocke run both must be caught, as a defeated one comes back after 500 steps and the storm keeps opening the cave; the draft said "catch or defeat"). User, same day: "add it once they commit" for the birds: `QUEST_LEGEND_BIRDS` ("Wings of the Seasons", §7c, birds in the air G19-r) built: visible from the first Hall of Fame, one stage with the three birds as pointers, done when all three are caught (Nuzlocke: caught or defeated), checked with `JadeSoar_IsBirdDone`, so a Galarian Articuno from Artisan Cave doesn't count. User, same day: "add the Lugia quest once they commit": `QUEST_LUGIA` ("The Guardian of the Seas", §7d, scenes G19-s) built: starts with the "Far below the waves..." note (`FLAG_JADE_LUGIA_STIRRED`), stage 1 on the shadow seen, stage 2 on Lugia caught or defeated (as drafted, like Regigigas). |
| G19-q | The Forgotten Regis (G19-k §7b), built | User, 2026-12-29: "you can move onto overworld implementation of other regis" (the quest-log entry is another session's). Built as drafted: a small braille plate one tile right of the door's bulge in Atlas' Lair (11,20) tells of them and sets `FLAG_JADE_HEARD_FORGOTTEN_REGIS`. From then on, until Regieleki and Regidrago are both caught (in a Nuzlocke run: caught or defeated), Route 134's season weather in autumn is a thunderstorm whenever it has any (`JadeStormCave_GetWeather`). The vanilla 2x2 rock on the shallow patch at 25,26 became a sea rock of 5x3 with a mouth at 26,27 (*Claude*: the place, the rock): sealed ("A crack runs through the rock. It's sealed tight."), open in a storm once found. The first storm after the braille plays "Lightning shows the way": thunder and a flash, the camera to the rock, a second flash that opens it, the text, the camera back (`FLAG_JADE_STORM_CAVE_FOUND`). The cave, `SlateportPacifidlogCave` (*Claude*: name after G25-g, `MAPSEC_SLATEPORT_PACIFIDLOG_CAVE`, its own Nuzlocke area), is the Regi caves' first room widened to two doors, each to a chamber like Regigigas's: Regidrago Lv70 west (Dragon Dance, Thrash, Focus Energy, Dragon Energy: its last four by level), Regieleki Lv70 east (Thunder Cage, Thrash, Lock-On, Zap Cannon: *Claude*, Thunder Cage in place of Magnet Rise). Run: back on the next visit; a defeat: back after 500 steps, never in a Nuzlocke run. `play --storm` (always a storm in that ROM). The soaring map still shows the old small rock until its next export. |
| G19-r | The soaring birds (G19-k §7c, mechanic B1), built | User, 2026-12-29: "build soaring encounters for the legendary birds next" (the quest-log entry QUEST_LEGEND_BIRDS is the quest session's). Built as drafted (`src/jade_soar.c`): from the first Hall of Fame, in the season the ground below is drawn in, Articuno (winter) circles Shoal Cave's island, Zapdos (autumn) New Mauville's dome and Moltres (summer) the crater above Lavaridge, a loop of about 90x60 pixels every 8.5 seconds (*Claude*), its see-through shadow 22 pixels below. Flying into it: its cry, then a wild battle on the sky background (Rayquaza's), Lv60: Articuno Ice Beam, Brave Bird, Hail, Calm Mind; Zapdos Agility, Discharge, Rain Dance, Hurricane; Moltres Safeguard, Air Slash, Sunny Day, Eruption (the user's move plus the placer's rule for the rest). After it the rider is back in the air where they were and has to fly off before it can start again. Caught: gone. Ran: it flies on. Defeated: back after 500 steps, never in a Nuzlocke run (`VAR_JADE_BIRD_RETURN`, 0x40FE, was unused; flags 0xB35-0xB30). The first flight in its season while it is out: its cry and "A cry rang out across the sky..." (heard again after each season change). In a Nuzlocke run each sky is its own area: `MAPSEC_SHOAL_CAVE_SKY`, `MAPSEC_NEW_MAUVILLE_SKY`, `MAPSEC_MT_CHIMNEY_SKY` (also the met location). Out with the Pokédex: a Galarian form from Artisan Cave counts as the same species there, so the flags decide. The old statics (Shoal Cave's ice room, Route 133, Mt. Chimney) are out of placements.json; their places stay empty. `play --birds` asks which bird. |
| G19-s | The Guardian of the Seas (G19-k §7d, Lugia), built | User, 2026-12-29: "build lugia's guardian of the seas quest next" (the quest-log entry QUEST_LUGIA is the quest session's). Built as drafted (`src/jade_lugia.c`, `data/maps/Underwater_Route126`): Lugia wakes when Articuno, Zapdos and Moltres are all done for good (`JadeSoar_IsBirdDone`: caught, or defeated in a Nuzlocke run; not "Pokédex caught", which a Galarian bird from Artisan Cave would also count, *Claude*). The next soaring flight after the third bird shows "Far below the waves, something answered the birds' cries..." with Lugia's faint cry (`FLAG_JADE_LUGIA_STIRRED`). The next dive on Route 126: the screen trembles with a low rumble, a huge dark Lugia (its overworld sprite at twice the size, see-through) glides over the diver towards the trench, "Something enormous swam past...!" (`FLAG_JADE_LUGIA_SHADOW_SEEN`). The trench is the dead-end seaweed pocket north of Sootopolis (37-43, 12-20, *Claude*); Lugia rests at its end (41,18) and turns to the player as they swim in (37-39,16), its cry, then a wild battle, Lv70, its own level-up moves (Calm Mind, Aeroblast, Recover, Psychic). Caught: gone. Ran: "Lugia vanished into the deep!", back in the trench the next time the map loads (*Claude*). Defeated: back after 500 steps, never in a Nuzlocke run (`JADE_LEGEND_LUGIA` in `VAR_JADE_LEGEND_RETURN`, its step count now 9 bits, up to 511). Nuzlocke area: Underwater Route 126's (N-11). Flags 0xB2F-0xB2D. `play --lugia`. |
| G19-t | The Rainbow Wing (Ho-Oh) built 2026-12-29, not playtested (`QUEST_HO_OH`, `play --rainbow`, flow 85); the Celebi and Jirachi hints built 2026-12-29, not playtested (`QUEST_CELEBI`, `QUEST_JIRACHI`, `data/scripts/jade_legend_hints.inc`) | User, 2026-12-29: the Ho-Oh story (catch the three beasts; a Pokéfan races the player up Mt. Chimney's summit, a new hidden map, and takes the Rainbow Wing; Ho-Oh at Mt. Pyre's summit can't bring back his dead Skitty and gives Sacred Ash; the ash at Skitty's grave, then a faint cry). Answers: the Rainbow Wing goes to the player and opens a Ho-Oh meeting in the sky; the woman on Mt. Pyre 2F who mourns her Skitty is his mother, grave on 2F; he battles at Chimney's summit with a team that has no plan, "to display the helplessness and desperation of grief", 2 Pokémon around Lv20 picked by Claude (Azurill Lv21, Whismur Lv22); he waits in Lavaridge, title "The Rainbow Wing". The user also picked the Celebi (§9b) and Jirachi (§9c) log hints (built with Claude's givers: the Fortree treehouse man and Prof. Cozmo; done on the static's HIDE flag, so no BEATEN flag was needed). The Ho-Oh meeting in the sky (the wing after rain) waits for the soaring code. |
| G19-l | Rogue reports that repeat | User, 2026-12-28: "let's add quests to stop rogue pokemon around the map, rogue quests should be repeatable as in a rogue pokemon would be reported infinite times, there are spots where rogue pokemon spawn, each spawnpoint has a pool of possible rougue pokemon, after defeating the rogue mon player will recieve S, M, L, XL candies, mints, items and from pokenav pokedollar as reward. the reward intensity depends on the rogue defeated and difficulty, we have rogue difficulty by tiers I, II, III and IV (different from game difficulty, these are present for all game modes)"; 9 spots of 10 rogues each (1 tier I, 3 each of II, III, IV); "All rogue quests are reported by prof.birch to player through pokenav when holding champion title." Answers: **tier I is the strongest**, IV the weakest; **a rogue can be caught** (Claude: the same rewards as a defeat). The Thousand-Year Tree's report becomes a Birch call. Claude's draft, open to change (`jade/docs/design/QUEST_DRAFTS.md` §8): the 9 spots (Route 111's desert, Fiery Path and Jagged Pass, Route 119, Mt. Pyre, Shoal Cave and Route 125, Victory Road, Routes 128-131, Granite Cave and Route 106, New Mauville and Route 110) and their 90 rogues; Normal levels IV 55, III 60, II 65, I 70 (Easy -5, Hard +5, Radical +10); boosts +1 to 1/2/3/5 stats; drops 3 Exp. Candy S / 3 M / 2 L / 2 XL with an item from a pool per tier and mints from tier III up; Birch sends ₽3,000/6,000/10,000/20,000; candies and money x0.5 Easy, x1.5 Hard, x2 Radical; the random reports start after The Thousand-Year Tree. User, 2026-12-28: **"go with your suggestions, build the rogue engine"**. **Built 2026-12-28** (`src/jade_rogue_reports.c`, `play --rogues`), not playtested. Claude's choices in the build: the reports start once the title is held (the Tree isn't built yet; it comes first once it is); the sea spot is Routes 129-131; open reports don't pause without the title; spawn tiles live in `src/data/jade_rogue_spots.h`; save: vars 0x40FB-0x40FD, no layout change. Since the Tree was built (2026-12-28) it is always the first report, and while it runs one random report at most is open beside it. |
| G19-m | The Thousand-Year Tree's den | User, 2026-12-28, after the first look: the great tree is a custom tileset that blends with the forest (not the palm-like tree with another tree at its base); its base is a Secret Power bush and the player sees a Nuzleaf pass into it and follows (no "follow me" hint); the whole Shiftry fight is in a new room drawn with secret base tiles: Nurse Joy lying in the middle, Nuzleaf and Seedot lining the walls, the Shiftry at the far end, and first a wild battle against 3 Nuzleaf. Asked how to fight 3 before triple battles exist (goal 28): **double now, triple later**: a wild double against 2 Nuzleaf, the third stays put; it becomes a triple once goal 28's engine is in. **Built 2026-12-28**, not playtested. Claude's choices: the tree is 21 new Fortree metatiles (0x318-0x32C, crown in the top layer so it covers sprites, trunk in the bottom layer) drawn by `jade/art/drafts/great_tree/make_tree.py` and written by `export_tree.py`; the bush (8,76) is metatile 0x32B, its leaves only, sitting in the trunk's hollow (user, 2026-12-28: the first base tile with a square of ground didn't blend), with `MB_NON_ANIMATED_DOOR`, closed by `setmetatile` except at stages 2-4; the room is `MAP_ROUTE120_GREAT_TREE` (11x14, shrub pieces, `gMapGroup_IndoorFortree`); quest stages 2 follow, 3 the gang, 4 the Shiftry, 5 back at the PC; the Nuzleaf are Lv54; the camera pans up the room on arrival; the gang fights at 2 tiles, the Shiftry leaps down after; Joy is a lying-down sprite (`OBJ_EVENT_GFX_JADE_NURSE_LYING`, her bow frame turned); the Leaf Stone comes from the Zorua, or a Seedot from the wall; battles inside use the long-grass background. |
| G19-o | The quest log's look | User, 2026-12-28: the log should match the other PokéNav menus in sound, animation and colours; of two mock-ups (`jade/tools/quests_pokenav_mock.py`) **B: jade panels**. It is now a PokéNav page like MATCH CALL (`src/pokenav_quests.c`): a jade QUESTS header that slides in, the tab in the left plate, progress and the current objective in the box below, the PokéNav's own list on the right, A opens a quest's page over the list. Progress (2/3, DONE) moved from the list to the box: the list is too narrow for the longer titles. |
| G19-p | The tracked quest on the maps | User, 2026-12-28 ("Region maps"): a tracked quest shows a **blinking flag** on its current stage's place in the town map, the fly map and the PokéNav's Hoenn map (full and zoomed). The place is the stage's first map pointer on the quest page, turned into its map section by `jade.py quests apply` (`struct JadeQuestStage.mapSec`; a stage without one shows no flag). On the PokéNav map the info box also says QUEST and the objective while the cursor is on that place (in a town that can be flown to, in place of the city picture); the town and fly maps' name boxes are one line, so they show only the flag. |
| G19-n | The Weather Tail, Treecko Village's story | User, 2026-12-28: "go with the weather tail, add the elder's grandchild", then on the draft: build it as written, but **the Castform always stays**, **no battle at the lake**, and **the old Treecko foretells the next day's weather of a random area; if the player doesn't like it, the Castform can change it once**. The grandchild joins at Lv30 (Claude's suggestion, accepted). Built the same day (`design/TREECKO_VILLAGE.md`, flow 85), not playtested. Claude's details, open to change: starts once the Weather Institute is freed; "next day" is the clock's next day and lasts all of it; 32 towns and routes; the Castform offers clear skies, harsh sunlight, rain, snow; one forecast a day; a Treecko, Grovyle or Sceptile walking behind the player shows the weather coming to that place. |
| G10-d | Zorua meeting 2: Granite Cave | User, 2026-12-22: the spoon is an **item ball at the cave entrance** that the player can leave (not handed over); the raging Kadabra attacks in **B1F's corridor** (x 3, y 16-18, on the way to Steven); a player who **beats** it **keeps the spoon**, a **caught** Kadabra holds it. Claude's choices, open to change: Zorua leaves the ball at 37,9 on 1F and runs off west; the Kadabra teleports in; Zorua giggles from the Kadabra's tile instead of a ledge (B1F is dark before the Dewford badge); running from the Kadabra leaves it in the corridor; Lv16, Inner Focus, Confusion/Kinesis/Disable, random IVs and nature. Built 2026-12-22; user playtested it: "works". |
| G10-e | Zorua meeting 3: Slateport's pier | User, 2026-12-22: on the **pier east of Stern's Shipyard**, **only after the museum** (the Devon Parts delivered), a sailor calls the player there. No grunt battle: the **grunt's Tentacool holds Zorua with Wrap** and the player fights it as a **wild battle with the Bag and the R-button Poké Ball shortcut disabled**; beating it makes the Tentacool disappear and the **grunt runs away**. Claude's choices, open to change: the call happens right after Scott's talk (or on the next Slateport visit) and fades to the pier instead of a walk; running is also off; Lv16 Wrap/Acid/Supersonic/Poison Sting; Zorua flickers to a Wingull; it isn't the area's Nuzlocke encounter; the plan's ending (stares, looks out to sea, the sailor's cargo-ship story) kept. Built 2026-12-22; user playtested it: "works". |
| G10-f | Zorua meeting 4: Meteor Falls | User, 2026-12-22: **the real Cozmo walks out** after the Magma/Aqua scene (a change to vanilla); the fake Cozmo is an **optional talk**; the sky beat **pans the camera up a shaft of light** with a falling-star flash; the **Star Piece is an item ball** left where Zorua stood. Claude's choices, open to change: the fake stands in the north-east nook under the light (24,13) near the Route 114 exit; Cozmo adds "I'd better go home to FALLARBOR" and is shown at home from then on (his wife's pre-Chimney line becomes the "poor Cozmo" one); only at stage NET (if meeting 3 hasn't happened by then, Cozmo stays as in vanilla and the fake appears on a later visit beside him); the falling star is SE_M_DETECT. Built 2026-12-22. User's playtest, same day: works, but the camera pan up the cave's light shaft shows no sky and no meteor; Zorua should hint that **the invaders (Deoxys) and Rayquaza are already fighting, and this is where Rayquaza gets injured**. User's picks: a **silhouette vision at Sky Pillar** (Deoxys only a streak of light, no sprite) and **no names** in the text. Claude's choices: the vision is Sky Pillar's summit seen through Zorua's eyes (player hidden, no follower, no map name pop-ups), the streak is the glowing-orb sprite, it dives twice (the second leaves Rayquaza's cry weak), the player comes back to 24,14 whichever side they talked from. User's second playtest, same day: the streak's zigzag looks wrong and Rayquaza just sits there; **the streak moves in straight diagonals, Rayquaza floats straight up (front sprite only), the invader floats in below it, Rayquaza fires a beam straight down, the invader dodges left and then attacks**; new custom sprites only with the user's approval. Claude's choices: no new sprite yet, the beam is a column of six of the same orbs added top to bottom; Rayquaza uses its existing frames (fly-up while rising, upright front pose to fire, coiled while it sinks after the hit) and hovers with `levitate`; the streak comes in from off-screen lower right. Third look, same day: the fight "looks much better"; **the invader becomes a plain dark circle (no eyes)** instead of the light orb, picked over a Deoxys silhouette and a shadow wisp with eyes; **the beam stays the column of orbs** (a drafted beam sprite was turned down). Built as the light orb's pixels in a new dark palette (near-black core, dim violet rim). |
| G10-g | Zorua meeting 5: the Weather Institute | User, 2026-12-22: meeting 5 plays **always** once meeting 3 is done (skipping the optional meeting 4 only skips the vision and the Star Piece); the fake Shelly sends **the two grunts by the stairs** away (the middle grunt and Shelly still fight); the real Shelly **walks into view** and goes back; Zorua **dashes down the stairs**. Claude's choices, open to change: it triggers on the tile below the stairs (17,2); the fake shoves the player one step right; the fled grunts are hidden, not marked as beaten; the wink is the followers' music-note emote (no new art); the follower shows "!"; the closing line "It was ZORUA! It got two of the GRUNTS out of the way… …for you?". |
| G10-h | Zorua meeting 6: the Magma Hideout | User, 2026-12-21 (QUEST_DRAFTS §4): Tabitha wants a fair double battle, his team's size a side; Zorua offers to fight alongside and joins the party for that one battle, then runs off; "???" (Zinnia) drops her grunt disguise, wonders why Zorua took to the player, and leaves; Tabitha's battle becomes `Double Battle: Yes` on all three difficulties (teams unchanged; on Normal only the format changes from vanilla). User, 2026-12-22: "let's start Zorua meeting 6" (built from the draft). Claude's choices, open to change: the scene starts on the corridor's top row (23-25,9), the only way up, not from Tabitha's sight line; Zorua Lv30/34/35 (Easy and Normal 30); the player may choose fewer than the share; a cancel asks again; the Zorua is made in C so it doesn't use up the area; it can't evolve in the battle; Zorua stays standing beside the player through the battle (no poof afterwards); the in-battle defeat line is "Taken down again… and by a FOX. Hehe…"; the play-test boot raises its party to Lv32. |
| G10-i | Zorua meeting 7: Sky Pillar | User, 2026-12-22: the real Rayquaza is **asleep until Theta-Deoxys** (can't be battled or caught before that story); Zorua becomes **a full Rayquaza**, and the real one **gives it a power-up that enhances its WILL** (a hint at the Condensed Will): it roars, the fake's palette **pulses green** (70% and back, twice: their pick from `jade/art/drafts/rayquaza_will/will_mock.png`) and after the WILL text the fake has a **green outline** ("Glow 2px", a new 64x64 object `OBJ_EVENT_GFX_JADE_RAYQUAZA_WILL` with its own palette, tag 0x1174); it flies away and **vanilla's Sootopolis scene plays unchanged** (after the first playtest it follows at once: the player is warped to Sootopolis's Pokémon Center door) (no flicker: "no one notices, as it downplays Zorua's bravery"); the real Rayquaza **stays grounded** through the scene and **goes back to its slumber** at the end. Claude's choices, open to change: it plays at stage FAIR from vanilla's trigger (14,9); Zorua walks up the stairs and round to 18,9 beside the real one; three flickers into the shape; the real one's stir, wake and sleep use its coiled/upright frames; Dragon Rage's sound for the power-up; the talk text on the sleeping Rayquaza. |
| G10-j | Zorua meeting 8: it joins in Sootopolis | User, 2026-12-24: Zorua joins **earlier than Victory Road**, so players spend more time with it: in **Sootopolis, as soon as vanilla's Rayquaza scene ends** (their pick of: Sootopolis after the scene, outside Juan's gym after badge 8, before meeting 7 at the Space Center or Seafloor Cavern with meeting 7 reworked, Victory Road's entrance), **at once after the scene's white fade**, at the Pokémon Center's door, out of everyone's sight. It drops out of the sky still glowing green; the glow hardens into the **Condensed Will**. **Lv40, Naughty, IVs 31, male**; moves: its own kit, **Dark Pulse, Dragon Pulse, Taunt, Mimic** (the normal Dragon Pulse in place of Fake Tears: what is left of Rayquaza's power-up; they chose the normal move over a new one); in **a Moon Ball** (nothing taken from the bag). After the first playtest ("works") the user changed the ending: no more Moon Ball pulled out of its fur; **Zorua wants to join the adventure and hops into one of the player's Poké Balls** (still a Moon Ball in its data, they chose to keep it), and **a catch moment** (a hop, the white flash into a ball, three wobbles, a click) plays before the "joined" line in every case, also with a full party, when it goes to the PC after it. Not a Nuzlocke catch (G10-c's rule). |
| G10-k | The Theta chapter (post-game) | User, 2026-12-24: a post-game chapter of **at least 3 tasks** introducing Zinnia: her backstory, her tie to Rayquaza, her intentions, how she and the player cross paths. She shares her **dragon keeper heritage** (her duty: looking after the **dragon guardians**, Rayquaza among them) and her worry about **the threat from space**. Final beat: **Theta-Deoxys comes from space to fight a recovering Rayquaza**; after **a battle with Zinnia to prove themselves**, the player goes **to space with Rayquaza**, which **joins the party as its lead for that battle** (a full party sends one Pokémon to the PC); **a mandatory catch of Deoxys** with its HP gated, as Zorua's was; back on Earth Zinnia says Rayquaza has taken a liking to the player and to challenge it again sometime, and Rayquaza flies off. **Rayquaza can be caught only after both Kyogre and Groudon are caught**, announced by "a distant roar in the sky calls you". Step 1 (research of Zinnia in the games and manga, the adaptation and 12 open choices): `jade/docs/design/THETA_CHAPTER.md`. **The storyboard (user, 2026-12-24, second message):** after the championship **Prof. Cozmo calls** about unusually many falling meteorites and asks the player to meet him in **Meteor Falls** and guard him from the strong Pokémon deep inside (quest 1); Cozmo and **his wife** collect samples there; the player fetches **the last sample from a Shelgon's den** (a strong static, not a rogue), fights it, and brings the sample back; Cozmo sends them to **the Space Center** (quest 2; the user wrote Lilycove, it is in Mossdeep: O1), whose **lead on the top floor** takes it to analyse; **500 steps** later the Space Center calls them back **at once**: with the scientists and Cozmo there, the samples carry an **extraterrestrial virus** and **a huge meteor with the same signature** is heading for Hoenn; the scientists suggest **rockets**; one scientist warns it is **no ordinary meteor**, drops the **disguise**: **Zinnia of the Draconids, keeper of the dragon guardians**; only **Rayquaza, guardian of the sky**, can deal with it; she says to meet at **Sky Pillar** and storms off; the scientists need time for the rockets, so it's in the player's hands, and they give the player a **space suit** (as in ORAS). Final quest: at Sky Pillar Zinnia waits with **Rayquaza, awake**, recovering but better; she tells her story: she is meant to **ride Rayquaza to her doom and fulfil her purpose as the keepers before her did**, and is ready; **Rayquaza roars and chooses the player**; Zinnia hesitates, **remembers Zorua's trust** and battles the player: **all Dragon types, 5 on Normal, 6 on Hard and Radical**; **a loss changes nothing and the scene plays again**; a win gets her approval and the player rides Rayquaza to space (**Rayquaza takes the lead**). In space the camera pans to **a large meteor**; **Rayquaza goes alone and Dragon Ascents right through it**, destroying it; it comes back **as Mega Rayquaza** and **Theta-Deoxys comes out of the meteor**; the battle: Deoxys's **HP gated at 1%**, **a mandatory catch**, and **a Cherish Ball** in the bag if the player has no balls. After the catch **the screen flashes black** and the player is back on Sky Pillar with Rayquaza; Zinnia greets them with **happy tears**; Rayquaza **flies off to clean up the debris**; **the Space Center calls to thank** them; Zinnia gives **a Master Ball with a wink and her blessing**. Split into chunks; the new art is developed as the chunks come, **each piece with the user's approval**. Claude's plan (2026-12-24, open to change): four Main quests (QUEST_JADE_THETA_1–4: Falling stars, Written in the stars, The Dragon Lord, A distant roar), story var `VAR_JADE_THETA` with 12 stages plus a step var (no save-layout change), build chunks T0–T11 each with a `play` boot, art register A1–A17 (Zinnia's overworld, Mega Rayquaza's and Theta-Deoxys's sprites already exist; Zinnia's battle sprite, the space map, the meteor, the player riding Rayquaza and floating in the suit are new), open questions O1–O15 (THETA_CHAPTER.md §6–§9; quest blocks in QUEST_DRAFTS.md §5; flow 97). **Answers (user, 2026-12-24):** Mossdeep's Space Center; Cozmo's call **about 300 steps after becoming champion**; defeating or catching the Shelgon both count; **Mega Evolution opens up after this: Zinnia holds a Mega Ring and gives the player a Key Stone after they beat her** (Mega Stones to be placed in the world afterwards); her **sixth Pokémon on Hard and Radical is a Mega Dragonite**; **Theta-Deoxys Lv70 on Normal with Psycho Boost, Cosmic Power, Recover, Giga Impact**, and **any ball catches it at 1%**; **Rayquaza Lv70 with Dragon Ascent, Dragon Dance, Dragon Rush, Tailwind**; **losing in space puts the player back at the start of the space scene**; explore **a mini-game: riding Rayquaza north through space, dodging meteors or boosting through them with A, until the big meteor**, then the planned cutscene; the Pokémon sent to the PC **does not come back on its own**; Nuzlocke: **defeating Kyogre or Groudon counts** for the roar, and **in a normal run a defeated Kyogre or Groudon comes back after 500 steps** to be caught again; Zinnia's fate after the chapter undecided. Claude's follow-up (open to change): the Key Stone is the expansion's `ITEM_MEGA_RING` (the player's Mega gate); Zinnia heals the party before the ride and after a loss in space (no white-out; Nuzlocke deaths stand); the space scene restart is the space map's cutscene, not the mini-game; the mini-game ("the meteor run", THETA_CHAPTER §8b) is feasible on the soaring screen's skeleton, recommended unfailable (hits cost distance). Still open: O4, O6, O12, O13 (Birth Island), O14, O15 and the new O16 (Zinnia's Mega per tier), O17 (Deoxys on Hard/Radical), O18 (Rayquaza's 500-step return), O19 (the Key Stone item's name), O20 (the meteor run's rules). **Third round (user, 2026-12-24): "go with your suggestions"** for all of them (THETA_CHAPTER §7), except: the meteor run is **the same for every difficulty, a cutscene and not a challenge** (it can't be failed); **Birth Island holds a Deoxys only after the player catches Rayquaza**, holding nothing (no Cosmic Rune there), with **3 random IVs of 31**, while **the story Deoxys has 4 random IVs of 31**; the item stays **Mega Ring**. So: Zinnia's Mega is Salamence on Normal and Dragonite on Hard/Radical (Salamence plain there); Deoxys Lv77 Hard, 84 Radical; a defeated Rayquaza also returns after 500 steps. Only O14 (Zinnia afterwards) is open. **T0 built 2026-12-24:** `VAR_JADE_THETA` (0x40B8) and `VAR_JADE_THETA_STEPS` (0x40BB), `include/constants/jade_theta.h`, `src/jade_theta.c` (`JadeTheta_GetStepScript`, hooked after the League's calls in `field_control_avatar.c`), `data/scripts/jade_theta.inc` (Cozmo's call 300 steps after the Hall of Fame, the Space Center's 500 steps after the hand-over; both ring anywhere, G19-h), key items `ITEM_METEOR_SAMPLE` (927) and `ITEM_SPACE_SUIT` (928) with drawn icons, `test/jade_theta.c`. Live in the ROM: a cleared save gets Cozmo's call, though Meteor Falls has nothing yet (T1). User, 2026-12-24: Zinnia's teams as drafted are fine (Normal Flygon/Kingdra/Gyarados/Altaria/Mega Salamence Lv60–64; Hard/Radical add Mega Dragonite). User, 2026-12-24: sent the space backdrop and the meteor sheet (AI, to be fitted to the game with the watermarks removed) and asked Claude to make Rayquaza with the rider and Brendan in the space suit. User, 2026-12-25: the ride is seen from behind (Rayquaza looking up, the player on its back), from the user's AI sprites, with a Dragon Rush frame for the meteor run; the great meteor is the biggest rock at double size in the Cosmic Rune's purple; the battle gets its own backdrop with the Earth below, the first one is for cutscenes; lower-resolution versions go to the user for approval first. User, 2026-12-25 (second message): **the ride is 96 tall in the meteor run and 64 tall in cutscenes**; **Dragon Rush gets a shake animation and sound effects**; in the run **Rayquaza is shown down to the end of its first band, and a boost moves it fully into view** (THETA_CHAPTER §8b). User, 2026-12-25: "go ahead and build the meteor run": T5b built (`src/jade_meteor_run.c`, `play --meteorrun`). User, 2026-12-25 (replacing "can't be failed", O20): a 100 HP bar (small meteors 10, medium 20, big 40); at 0 HP the run restarts and the items picked up are lost, on every difficulty; on Radical the % HP lost carries over to the Theta-Deoxys battle (the lead, Rayquaza); the boost fills faster; a text box explains the controls and goal at the start; 10% of medium meteors hold a Nugget, 10% of big a Big Nugget, 1% are gold (medium, 10 Big Nuggets), collected only when Dragon Rush breaks them; counts top right with the item icon and xN. Then (user, 2026-12-25): no sparkle on meteors holding something (a surprise, not a target); Nuggets in 30% of medium meteors, Big Nuggets still 10% of big; gold meteors 5%, worth 10 Big Nuggets; HP 200 on Normal, 150 Hard, 130 Radical; big meteors 30 damage. Then: the Dragon Rush cooldown down to 2 s ("even on normal mode i am unable to defend myself"). User, 2026-12-25: "looks good, finalise these settings and move on to the next part": **the meteor run's settings are final** (on Hard, `play --meteorrun`); T5 built next. User, 2026-12-25: the take-off's overworld ride uses **a coiled pose** the user generated (the flying one was cut off halfway), downscaled in the same style (`ride_coiled.py`), its greens and reds then set to vanilla Rayquaza's shades (user, 2026-12-25); then the meteor run's ride too, and the suit gets a dark outline where it meets Rayquaza's body (user, 2026-12-25: it "lacks borders/black lines"). User, 2026-12-25, on T6's storyboard: **no floating in the suit** ("it might look weird and needs more assets and animation"): **the player stays on Rayquaza for Dragon Ascent**, and **the user supplies Mega Rayquaza's art**; so T6 goes on from the meteor run's screen at its scale (mock `t6_mock.py`, now **draft A**). Then the user sent five Mega images (side views before and after Mega Evolution, two Dragon Ascent dash frames, Mega Rayquaza from behind) for **draft B: a dedicated transformation and hit cutscene, the back view when Rayquaza and Deoxys come face to face, then the battle, with an apt background for the attack** (`mega_draft.py`, mock `t6_mock_b.py`: Dragon Ascent's own BG_COSMIC with its green blend). User, 2026-12-25: stray black and white pixels cleaned off the Mega sprites, the dash frames' suit colour fixed, then **"build B"**: T6 built as draft B (`src/jade_theta_space.c`, `play --space`; draft A stays a storyboard). User, 2026-12-25, on the build: **the Mega symbol above Rayquaza's head**; **the great meteor grows as it approaches** through the side views (it stayed the same size); **floating Brendan is not needed** (A17 dropped); **the partial-Earth battle backdrop is approved** (A13). User, 2026-12-25: **"Great meteor looks good too, let's move on to next part"** (A8 approved; T7 built). Claude's T7 choices (open to change): outside a Nuzlocke run a loss costs no money and the cutscene plays again; in a Nuzlocke run a loss is a normal white-out (the run is lost, as O9's dead stay dead); Zinnia hands over a Cherish Ball before the take-off if the bag has no balls, and a missed throw with an empty ball pocket gives another; caught, Deoxys is stored as Deoxys holding the Cosmic Rune (Theta again in battle); a full party sends it to the PC without the swap prompt. User, 2026-12-25: **a suited version** of the player's back pic in the space battle (Brendan's built, May's not yet; A18 awaits approval); **after the catch, text on black** tells of Rayquaza's return to Sky Pillar once the meteor invasion is stopped, then **they land in front of Zinnia, Rayquaza in its regular sprite**, and the scene plays out as planned (T8 built); **Space Terrain**, reusable, active by default in the space battle and not replaceable, with the user's rules (THETA_CHAPTER §8c: terrain, weather, Weather Ball, sound, wind and Ground moves fail except Thousand Arrows/Waves; Normal and Fighting contact moves -1 accuracy; Flying and Levitate +1 evasion; Vacuum Wave ×1.5; Psychic +5% Speed; Water moves deal Ice damage; Ice and Rock ×1.1; sun always on); **Rayquaza's Tailwind becomes Extreme Speed**. Claude's readings (open to change): Terrain Pulse and Steel Roller fail; Ominous/Silver/Razor Wind count as wind; weather abilities (Delta Stream too) can't replace the sun; turned-Ice Water moves get the Ice ×1.1; the evasion bonus is ignored like a stage; Zinnia and Whismur walk off after the home scene until O14 is settled. User, 2026-12-25 (next message): **the suited Brendan back pic approved**, **May gets one too**, and **only Rayquaza's Delta Stream replaces the permanent sun** (Claude's detail: the sun returns when the winds end). User's playtest, 2026-12-26: **no bracketed stage directions** for Zinnia (too expressive); **Zinnia and Whismur walk all the way off the screen**, and **all NPCs obey walls**; **a longer meteor run** (70 s → 120 s); **no shadow under Deoxys in space**; the star seen through Rayquaza in the send-out flash fixed (it was the backdrop's third palette not fading, and stars showing through its frills); **at 1% Deoxys the player is prompted to throw a ball** (Claude: a message at every turn's end, the cursor on BAG, the bag on the balls); **no stray Rayquaza follower** after the scene. Then (user, 2026-12-26): **no remnants after Rayquaza flies off** (its sign tiles and solid tiles); **an extra page after the catch: the meteor's pieces scattered over the region with a mysterious Mega energy, over glimpses of a couple of maps with shiny stuff falling like soot**, the sign that Mega Stones have dispersed for the player to collect. Claude's choices: the maps are Littleroot, Fortree and Mossdeep, the page comes third (before Rayquaza's dive), and the first page now says the pieces streaked across the sky (not that they all burned up). Then (user, 2026-12-26): the shards look right; **the shard page's text is compacted** (two lines), **more of each map shows** (full-width 240x120 glimpses), and **the page doesn't cycle or wait for a press: each glimpse shows once and it moves on by itself**. |
| G20-a | 32 more trainer IDs | User, 2026-12-22: they need at least 30 new trainers and not more; option A (no save-layout break). Built: `TRAINERS_COUNT`/`MAX_TRAINERS_COUNT` 864 → 896, so ids 864-895 are free (plus the old `TRAINER_MAY_PLACEHOLDER`, 854). SaveBlock1's trainer flag range stays 0x500-0x85F (864 trainers), so the system flags and vars don't move and old saves load unchanged; trainers 864+ keep their "beaten" flag in a 4-byte `jadeTrainerFlags` appended to SaveBlock3 (1464 → 1468 of 1624 B; old saves read it as all not beaten). The ROM grew 21 KB (the trainer table). Partner ids moved up by 32 (compile-time only). |
| G20-b | First new trainer: Drake of the Orange Islands | User, 2026-12-22: the first trainer on the new ids is Drake, the Orange League's head (the anime's, not Emerald's Elite Four Drake), from the user's AI-generated battle sprite and overworld sheet, corrected to Gen 3 standards with the watermark removed. Built: `TRAINER_PIC_DRAKE_ORANGE` and `OBJ_EVENT_GFX_DRAKE_ORANGE` (palette tag 0x1172). User's review, same day: the redrawn battle sprite looked cheaply made, so it is now the AI art kept as drawn: sampled to 64x64, its colours swapped for a 15-colour palette taken from the image, then cleanup only (halo, stray pixels, outline, a few pixels the sampler missed such as the eye whites, teeth and shirt logo). The overworld keeps the AI's eyes (white outside, pupil inside, brow above: "they look intense"), and its walking legs follow vanilla `hiker.png` (full-width stepping leg overlapping the tucked boot from the front, a wide stride from the side; a trouser highlight colour added). Still Claude's choices, open to change: the overworld side view's torso, near-black hair ramp. Then (user: "add drake to the champions roster so i can make his team in the tool"): trainer `TRAINER_JADE_CHAMP_DRAKE_ORANGE` = 864, class Champion, yellow mugshot, a placeholder Normal team, so the `jade.py trainers` page lists him under Elite Four & Champion. Then (user, same day): "make drake one of the champion that show up via phone calls. his lines hint where he came from and how he is travelling across the world in search of strong trainers": `JADE_CHAMP_DRAKE_ORANGE` = 14, an MC candidate (a challenger or a seated champion after the first title, never the first champion), named DRAKE; his lines play on the name ("Not the DRAKE you were expecting"), hint at an island League far south "where the oranges grow" and his voyage across the world for a trainer who can beat him (`data/scripts/jade_champion.inc`). Teams (user, 2026-12-23): the user wrote Normal (Ditto, Venusaur, Gengar, Electabuzz, Onix, Dragonite); Claude set the G11-a levels, IVs and EV spreads, and on Hard/Radical evolved Electabuzz to Electivire (Light Clay, Motor Drive) and Onix to Steelix (Leftovers) and gave every Pokémon an item. Radical swaps Venusaur for Lugia at Lv65 (the Orange Islands' legend; G5-j (3)), with Gengar on a Focus Sash. User's fixes: Dragonite keeps the user's special set with Hydro Pump on Normal (Hydro Pump added to its level-1 moves, G11-b); on Hard and Radical it is a physical Adamant Dragon Dance set (Outrage, Extreme Speed, Earthquake; Lum Berry on Hard, Weakness Policy on Radical). **Venusaur's hidden ability is Corrosion, not Poison Heal** (user: Poison types can't be poisoned, so Poison Heal did nothing). It applies to every Venusaur, through `movepools.json`. Drake's Venusaur runs that strategy instead of Synthesis and Solar Beam: Toxic, Venoshock, Earth Power and Giga Drain, holding Black Sludge. Red's Venusaur (Toxic Orb + Poison Heal before) now has Corrosion and Black Sludge, with Toxic in place of Sludge Bomb. |
| G21-a | Party icons in the TM pocket | User, 2026-12-24: in the TMs & HMs pocket the left side shows the party's icons instead of the bag, in colour if that Pokémon can learn the highlighted TM, grey if it can't; **a Pokémon that already knows the move is grey** (user's pick). Choosing a TM skips "Booted up a TM." and "It contained X." and goes straight to "Teach X to a POKéMON?"; after the playtest ("works") the user asked to **keep the boot-up sound** (`SE_PC_LOGIN`) as the TM is chosen. Claude's choices, open to change: a 3×2 grid where the bag was; colour icons wiggle, grey ones stay still; eggs and the lent partner Zorua are grey. |
| G21-b | Party icons in the Berries pocket | User, 2026-12-24: like G21-a, colour = the berry is relevant to that Pokémon (a type-resist berry for a Pokémon weak to that type; Oran and Sitrus help everyone), "the same logic for all berries". Claude's rules table, approved by the user ("go ahead with berries using those rules"); built 2026-12-24. **Rules (user approved 2026-12-24):** Oran, Sitrus, Leppa, Lum, Enigma, Jaboca, Rowap, Kee, Maranga, Ganlon, Apicot, Salac, Lansat, Starf, Micle and Custap: everyone. Type-resist berries (Occa…Roseli): the type is super effective on the Pokémon's types, an absorbing ability counting as immune (Flash Fire, Well-Baked Body; Water Absorb, Storm Drain, Dry Skin; Volt Absorb, Lightning Rod, Motor Drive; Sap Sipper; Levitate, Earth Eater). Chilan: anyone a Normal hit touches (not Ghosts). Cheri/Chesto/Pecha/Rawst/Aspear/Persim: grey if the type or ability blocks the status (Electric, Limber; Insomnia, Vital Spirit, Sweet Veil; Poison/Steel, Immunity, Pastel Veil, Poison Heal; Fire, Water Veil, Water Bubble, Thermal Exchange; Ice, Magma Armor; Own Tempo; Comatose and Purifying Salt for all five statuses). Figy/Wiki/Mago/Aguav/Iapapa: grey if the nature dislikes the flavour. Liechi/Petaya: knows a damaging physical/special move. Pomeg…Tamato: has EVs in that stat. Pokéblock-only berries (no hold effect): never. |
| G21-c | Start menu as an icon grid | User, 2026-12-24: a rectangular grid like Sword/Shield's menu, an icon with text under it per entry, up/down/left/right; while it is open **R saves and L opens DexNav**; renders before implementation; **every start menu** gets the grid (Safari, link, Battle Frontier/Pyramid too). Icons: search for pixel art online first; failing that, art from a later game, downscaled and fitted to a GBA palette. **After the renders (2026-12-24): layout B (full screen, 5×2 tiles, top/bottom bars) with the striped background see-through at 31% (GBA blend EVA 5/16) over the field**; the user asked for jade-coloured variants instead of blue and picked **teal jade** (blue-green; `JADE_THEMES` in the mock script). Icons: no usable free set online, so POKéMON/DEXNAV reuse the Poké Ball/Poké Radar item icons and the rest are drawn in item-icon style (`jade/tools/startmenu_mock.py`). **Built 2026-12-24** (`src/jade_start_menu.c`, flow 95 §3) for all start menus. Claude's choices, open to change: left/right wrap in reading order, up/down jump to the nearest card of the other row; R/L only act when that entry is in the menu (no L with the L=A button option); the top bar shows the name and money (Safari: steps and balls; Pyramid: the floor; link rooms: name only); in dark maps (Flash darkness, Battle Pyramid) the menu is solid, since the see-through would light the map up; the label under PLAYER is the player's name, as before. |
| G21-d | Evolve from the party menu | User, 2026-12-24: an EVOLVE option in the party menu instead of forced evolution at level-up (Everstone and Condensed Will may become pointless: fine). After the battle, **a pop-up slides in from the left, in the same style as the in-battle level-up box, saying only "BULBASAUR can evolve!"** (user confirmed: the battle's level-up banner, the one with the icon). **Built 2026-12-24:** after the battle, back in the overworld, the battle's level-up banner (its graphic, the icon, the name on the top row and "can evolve!" under it) slides in from the left at the top of the screen for each Pokémon that gained a level in that battle and can now evolve, one after another; EVOLVE in the field party menu (under SUMMARY) when the Pokémon meets its conditions now (level, friendship, time, held item...), back to the party menu after the scene. Claude's choices, open to change: the banner is drawn in the overworld (the battle screen has already faded out when post-battle evolution runs); it stays 2 seconds; a Rare Candy level-up says "X can evolve!" in the party menu and no longer evolves (also at the level cap); stones, trades and battle-end evolutions (none in Gen 1-3) unchanged; the Everstone and Condensed Will hide EVOLVE. |
| G21-e | Long party-menu lists | User, 2026-12-24: "handle long list menu with sub-menus in summary options". **Built 2026-12-24:** when a Pokémon's field party menu would list more than 7 entries, its field moves (known HMs/field moves and inherent HMs, goal 15) collapse into one FIELD MOVES entry (field-move colour) that opens them plus CANCEL; CANCEL or B goes back to the main list. Claude's choices, open to change: the threshold of 7; shorter lists keep the moves inline. |
| G21-f | Own icons for every Jade item | User, 2026-12-24: placeholder icons get "the future game's emerald version", and the process is saved so it happens without being asked. Every item Jade adds (or that borrowed another item's icon) gets its own Emerald-style icon: a later game's bag sprite adapted by `jade/tools/item_icon.py adapt` when one exists, else a new one drawn from a recipe (`draw`); `wire` hooks it up, `audit` checks none are left (KNOWLEDGE.md "New items"). **Done 2026-12-24:** Eon Flute (from the ORAS sprite, was the Poké Flute's), Cosmic Rune (drawn, was the Meteorite's). **Then (user, same day):** the rune "needs to look meteoric and have a theta sign on it": redrawn as a dark cratered meteorite with a theta on it; then (user) no red centre pixel, the theta in psychic pink, the rock's grain the same inside the sign, and rock tints to choose from (slate, gen3, charcoal, iron, indigo): **the user picked indigo** (deep space blue); and the Red and Blue Orbs get updated icons too: re-adapted from the later games' 80x80 art (Serebii item dex), replacing the expansion's files. |
| G21-g | Battle info menu redesign | User, 2026-12-25: more information on the overview: each Pokémon's stat changes, a row at the top for weather, terrain, rooms and anything that applies to all, bigger cards with condition icons; the information on the right follows the cursor; A opens a polished detail page. A foe's ability and item read **???** until revealed (Drought, Electric Surge...; Focus Sash, berries, gems), **a consumed item struck through**. After the mock: **multipliers only** (no +N / -N), icons taken from each state's own effect (the Spikes caltrop, Perish Song's note) with **a stroke and no white tile behind**, no text/icon overlap; then **side conditions once per side** (a strip per side, not on every card) and **foe HP as a percentage**; "go ahead and build it". Built 2026-12-25 (flow 95 §6). Claude's choices, open to change: dark ink background; the highlighted card is the cursor (no arrow); 4 condition icons per card (3 + "+N"); field names only when the whole row fits; the detail list's group headers (This Pokémon / side / Field) and an outlined row as its cursor; the detail page keeps its HP bar without numbers (no room); the reveal bits live in `PartyState` (battle memory, no save change). |
| G21-h | Move info panel with a damage estimate | User, 2026-12-25: update the L-button move info in the FIGHT menu and add "estimated move power after factoring all calculations". After the first mock: **both** a power line (base → after the user's boosts) and the damage per foe, **real stats are fine**. Then: **no move description**, **background at 40%** opacity, and under Damage **no list of stat boosts or defensive conditions** (too cluttered); then **70% opacity** and **the HP boxes kept in the UI**; "looks good, build it". Built 2026-12-25 (flow 95 §7). Claude's choices, open to change: the panel spans y 56..111 below the foes' HP boxes with your HP boxes on top at the right and the details in the left 128 px; the type icon dropped (the band's colour and the PP box show the type); a foe's unrevealed ability or item is left out of the estimate, its name dim with a ?; power is computed against the first foe; KO = even the lowest roll, KO? = only some rolls, N hits = at the lowest roll; stat-change status moves show the multipliers now → after, Skill Swap the ability each foe would give, any other status move the description's first two lines; no estimate in link battles. Then (user, 2026-12-25): **moves that depend on the target update on foe selection in doubles** (the blinking target). Built: A picks the move with the panel open; in target selection the power line is computed against the blinking target and its row is gold-marked, B goes back to the panel, A uses the move and closes it. Claude's choices: the panel stays only when there is a single target to choose (spread and self moves close it); with the cursor on your ally the rows show the ally. |
| G21-i | Running Shoes and AUTO RUN | User, 2026-12-26: Mom no longer gives the Running Shoes, the player has them from the start; an Options setting runs without holding B. Claude's details, open to change: OFF by default; with it ON, holding B walks; it rests during a DexNav search (the target flees from a runner); the booklet at home explains both. |
| G22-a | Mail delivery | User, 2026-12-26: Claude's suggestions, but a 10% roll every 1500 steps; Claude's: a present won while surfing, biking or indoors waits; holiday gifts come every year, on the day, with a longer window from Christmas to New Year, and again after a lost Nuzlocke run. Claude's details, open to change: steps count everywhere; a full Bag brings Delibird back 250 steps later; while some gifts can't come yet the others share their odds. SaveBlock3 grew by 16 bytes at its end (once-only gifts); old saves load. |
| G22-b | Gift page | User, 2026-12-26: a tool with items, sender, amount, notes for when it arrives, and an odds distributor that must total 100 (`jade.py mail`). Claude added: a "can arrive from" condition the game checks, only once / can repeat, and an optional message. |
| G22-c | Mail senders | User, 2026-12-26: a fixed list of senders with fixed odds of who sends. Before the first title: Mom 30, Dad 15, Prof. Birch 5, May 14, Wally 12, Steven 12, Devon 12. After: Mom 30, Dad 15, Prof. Birch 5, May 10, Wally 10, a random champion 20, Devon 10. Senders join once met; the page groups gifts by sender; Claude fills in items by theme (what champions hold, what their Pokémon evolve with). The user's 17 gifts from Mom stay as they were. Claude's choices, open to change: Wally is never the random champion; the champions met share the 20% evenly; strong held items come once only, evolution items and consumables can repeat; no Mega Stones (the user places those, T12); the Drake of the Orange Islands signs as ORANGE CREW DRAKE. Gift slots 128 -> 256: SaveBlock3 grows by another 16 bytes at its end; `VAR_JADE_CHAMPIONS_MET` is a formerly free var. |
| G22-d | Wally's Gardevoirite | User, 2026-12-27: it comes once, after the Theta chapter (the Mega Ring comes in it). The page has "After the Theta chapter" as a condition for any gift. |
| G22-e | Holiday gifts | User, 2026-12-27: Claude's draft of 15 holidays and gifts is good, and the nurse names the real holiday. Include the international public holidays. Dates and gifts: flow 98. |
| G23-a | Size scales | User, 2026-12-27: battle sprites S 0.875x, M 1.0x, L 1.125x, XL 1.25x; overworld sprites (followers, Pokémon on the map) the same but XL 1.2x. Then (user, 2026-12-27, after playing): **S 0.8x, M 1x, L 1.1x, XL 1.15x** ("the pixelation is a bit jarring for some pokemon"); Claude applied them on the field too (its own XL 1.2 dropped). |
| G23-b | Size odds | User, 2026-12-27: Claude's suggestion, 15% S, 55% M, 20% L, 10% XL. Claude's details, open to change: the size comes from the personality (`JadeSize_FromPersonality`), so a trainer's Pokémon is the same size every battle; a visible wild Pokémon's size comes from its spawn (no room on the object event), and its battle uses the same one. |
| G23-c | Screen edge, shadows, the L lock | User, 2026-12-27: a big sprite past the top of the screen is cut by the edge; **the shadow is scaled with its Pokémon** (the same-size shadow made them look like they float); **every legendary with a base stat total of 600 or more is always L** ("menacing but not weird"), the Theta chapter's sprites excluded. User, 2026-12-27 (next message): **Theta Deoxys (and its three formes) is always M**. User's playtest, 2026-12-27: Pokémon seemed to shrink and grow during moves; fixed by drawing the move animations' copies of a Pokémon (stat-change shine, Iron Defense, Double Team) at its size. User's playtest, 2026-12-27 (round 2): Dragon Pulse looked off, the background near Rayquaza wrong with the pulse moves: the moves that put a Pokémon on a background (monbg, hundreds of them) drew it at M, now drawn there at its size; and a G10-k edit had made background blends skip palettes 1 and 3 outside space (the platform under the player's Pokémon stayed bright), fixed. A run of every move's animation in both directions checks it (Claude's harness, not in the repo). Claude's reading, open to change: mythicals count (Mew, Deoxys...); the lock follows the species shown (a Transform into Rayquaza is L). |
| G23-d | Purely visual | User, 2026-12-27: sizes change nothing in battle. Weight moves (Low Kick, Grass Knot, Heavy Slam, Heat Crash, Sky Drop) read the species' weight as before; the user asked whether they could be linked: yes, through `GetBattlerWeight`, not done. |
| G23-e | Options switch | User, 2026-12-27: an option to turn the scaling off. Built: Options > POKéMON SIZES ON/OFF under AUTO RUN, in SaveBlock2's last options padding bit (`optionsSizesOff`, 0 = on: old saves and new games start with sizes on). OFF draws everything M; the stored sizes stay. |
| G23-f | Clean scaling (baked pictures) | User, 2026-12-28: the OAM matrix's nearest-pixel scaling pixelates and adds artefacts; of mocks (`scale_mock.py`, outside the repo) the user chose a RotSprite-style pass ("go ahead with this pass, looks better"). A battler's picture at another size is drawn into its buffer by Scale2x (twice when it grows, once when it shrinks, no new colours) sampled at the new size, and the sprite is drawn without a matrix. A grown picture that would leave the 64x64 box keeps the matrix (big Pokémon at L/XL). The bake runs in the frame's spare time (about 10 frames, no hitch); the matrix draws the picture until it is done. Battle only: the field's followers load a frame from ROM each step. |
| G23-g | Legendaries at least M | User, 2026-12-30, after an S Articuno: "lets limit all legendaries to minimum of M (i thought we already locked them at M)". Only those with a base stat total of 600 or more were locked (at L, G23-c). Built: any other legendary, sub-legendary or mythical stored S is drawn M; M, L and XL stay as rolled. |
| G24-a | New settings | User, 2026-12-27: all of Claude's suggested settings except map names. EXP. to the whole party, level cap, sleep clause, bag in battle, inverse run; effectiveness, type icons, foe HP, battle text; follower, nicknames, auto Repel, evolve notice, autosave; B in battle, auto text, bike, R button; low HP alarm, music and SFX volumes, day tint. The first five are run settings, picked at new game and read-only after. |
| G24-b | Options menu layout | User, 2026-12-27: layout A, icon tabs along the top (GAME, BATTLE, CONTROLS, DISPLAY, SOUND, RUN), L/R changes page. Goal 23's Pokémon Sizes gets its own row only after that session's work is finished. |
| G25-a | Map editor page | User, 2026-12-27: wants to extend the short routes between towns, add sections and hidden maps, with a page like the soaring painter. Built as `jade.py mapedit` (flow 96). Claude's choices, open to change: drafts per map, nothing reaches the game before "Put into the game"; new rows and columns start as a repeat of the last two; new people and signs stay in Porymap. |
| G25-b | Added parts and the soaring map | User, 2026-12-27: rows and columns added to a route, and maps made in the editor, never show on the soaring map, so it stays true to the Town Map. Taking off from an added part starts at the last tile before it. Repainted old tiles still show after the next export. |
| G25-c | First longer routes | User, 2026-12-27: drafts of land routes that are short in vanilla, with winding paths, grass and empty spaces, not a straight strip. Claude picked 101 (20x20 to 28x44), 102 (50 to 78 wide) and 117 (60 to 88 wide); put into the game 2026-12-27 on the user's OK ("put all three routes in once the tests pass"). No new trainers or items in them yet. |
| G25-d | Places for quest givers | User, 2026-12-27: an empty room on Route 117's added part for the user's own quest givers, and at least 2 new houses or people for original quests, scattered over the longer routes, towns and cities; in towns, filler buildings without a door come first. Built: `Route117_House` (empty, door 74,6); doors in Rustboro's grey south-east building (32,46, `RustboroCity_House4`, a retired Devon engineer) and in the right half of Slateport's harbour row house (25,44, `SlateportCity_House2`, an old woman); a boy on Route 101 (2,24) and a girl on Route 102 (39,5). Claude's choices, open to change: who they are, their opening lines and the quest ideas (QUEST_DRAFTS §6). They give no quest until the quest engine exists. Mauville's yellow building by the water was closed off by rocks; G25-e opened a way to it. User, 2026-12-28: "build all five as drafted, but first check if all assets and technicalities exist". Built (flow 85, `play --givers`). Claude's choices, open to change: the hermit gives a **Splash Plate** instead of a Water TM (all TMs are already given somewhere, Water Pulse is Juan's); the Nosepass that joins is a gift and follows Nuzlocke rule P-2 (given even in a used-up area) instead of the draft's "it goes home" fallback; the Route 116 stones use a new 16x16 pebble sprite (`OBJ_EVENT_GFX_JADE_PEBBLE`); the letters are 4 new key items (`ITEM_BOTTLE_LETTER_1`..`_3`, `ITEM_BROTHERS_LETTER`, own icons); the hiding boy's ending starts by a step within 3 tiles of him; the sketchbook's page is the quest stage, one page per clock day; the Big Pearl shows on the islet at night once the quest is done (not only the next night); the Oldale girl and the Wailmer leave by a way that depends on where the player stands. Flags 0xB3F-0xB38. |
| G25-e | Route 118's bay | User, 2026-12-27: Route 118 is where players first use Surf, so its water gets a longer, more interesting crossing; with the hidden house and its hermit, **no swimmers**, and a free spot on the islet for a future item. In the game: 80 to 110 wide, added at x 24; a direct way (48 steps), a winding way (50), sandbars, an islet that stays **empty** (42,12 is the spot kept for the item), and a hidden channel south of the rocks to Mauville's yellow building (door 38,15; `MauvilleCity_House3`, the hermit; idea in QUEST_DRAFTS §6). The door has its own tiles (Mauville tileset 3FE and 3FF) and opening picture (`door_anims/mauville_brick.png`), because the town's own door animation draws a bit of pink roof above it. **The Mauville tileset is now full** (512 of 512). Claude's review of the other routes: 122 and 107 next; 105, 130 and 131 can't grow. |
| G25-f | Routes 107 and 122 | User, 2026-12-27: "put both routes in, leave the red spots empty": in the game since that day, both free spots empty. First version turned down the same day: 107's rocks blocked **Mr. Briney's boat, which sails along row 8 from end to end** (Dewford to Slateport and back), and 122 had too many loose rocks. User on 122: it is an enclosed water, so more shore and sand, or one continuous rock line that looks less coarse. Second version (drafts now in `out/map_backups/20261227-174208/drafts/`), Claude's details, open to change: **107** (still 60x20) changes only rows 12 to 19: a curved sandbank with quiet water behind it (free spot 31,12); boat lane and swimmers untouched. **122** (40x40 to 59x46): a lake with one continuous wooded cliff shore, three sandbanks, six rocks, and a cove behind a wooded spit (free spot 51,17). The bank's grass has elevation 5, so a surfer can't climb it. On apply, 122's border (`data/layouts/Route122/border.bin`) becomes Route 123's forest (C6 C7 C7 C6). |
| G25-g | Hidden places, reached only by soaring | User, 2026-12-27: put the first one (the glade) into the game with a **"???" landing**. **Names:** the two closest towns or areas with a hyphen, then what it is ("petalburg-rustboro glade"). Built: `VerdanturfPetalburgGlade` (landing 11,9; free spots on the lake's islet 26,20, the lawn 30,29, the east nook 38,20 and the south nook 24,33; no wild Pokémon, people or items yet). Claude's details, open to change: nearest town first in the name; no marker from the air until the place has been visited, only "???" on the sign when you are above it; the pond's islet needs Surf. User, 2026-12-28: **all five places drafted for area B go in, "small room for the hollow's cave"**: `RustboroPetalburgLake` (free spots 15,8 and 8,11 by Surf, 26,17), `OldaleVerdanturfSpring` (21,5; 29,14; 8,21; 4 berry plots, tree ids 90-93, no save change), `VerdanturfRustboroHollow` (9,16; 20,14; 23,8) with `VerdanturfRustboroHollowCave`, `VerdanturfMauvilleMeadow` (8,13; 13,10; 17,19), `PetalburgRustboroClearing` (7,7; 17,7). No wild Pokémon, people or items yet. **Rule from the user, same day:** the lake round the islet had straight shore pieces on its corners; "be very careful for such artifacts and do a layout check each time you draw a map": `jade/tools/layout_check.py`. It also found and fixed odd tiles in the parts added to Routes 101, 102, 117 and 122. |
| G25-h | Plans for the empty areas (letters as on the overview picture) | User, 2026-12-27, one by one, **B first**. **B** (Verdanturf to Petalburg): small, self-contained places. **A** (north of Rustboro) and **D** (west of Route 119): longer hidden routes. **E** (between Fortree and Lilycove): a longer hidden route that can host a hidden **Treecko village**, found through a quest from an explorer who is looking for a starter's hidden village. **C** (west of Slateport): a huge route by land and sea with a floating island, limited Pokémon and hidden quests. **F** (the inland and eastern sea): landlocked islands, sand dunes surrounded by water, small hidden places. **A is in the game, 2026-12-28** (user: "the trail itself looks good, so add it in once you are done fixing the tiles", soaring view shown first): the **Lavaridge-Verdanturf Trail**, `LavaridgeVerdanturfTrail` (landing 71,34) and `LavaridgeVerdanturfTrailNorth`. About 240 steps up, 185 down over the ledges. Free spots: south map nook 84,11 and 57,18, the hollow's lawn 41,13; north map 38,45 (east nook), 9,35 (west nook), 9,56 (west shelf), the summit 52,5. Claude's details, open to change: Route 112's music, no wild Pokémon, people or items yet; the lake in the old soaring picture there is gone, since the trail has its own. |
| G24-c | New-game settings in steps | User, 2026-12-27: grouped and asked one group after the other, so nobody scrolls a long list. Claude's steps, open to change: Difficulty, Nuzlocke (DexNav appears only with Nuzlocke on), Leveling, Battle rules, then a summary; A next, B back, START skips to the summary. |
| G24-d | Moving stripes | User, 2026-12-27: the background stripes slide slowly on both the Options menu and the new-game steps: 1 px every 12 frames (half the first preview's speed). The start menu's stripes stay still. |
| G24-e | What the run settings do | Claude's choices, 2026-12-27, open to change: LEVEL CAP on Easy/Normal is the ace level of the next leader's team as met on that tier, hard like the tiers' cap; BATTLE ITEMS off closes the bag in trainer battles only; PARTY EXP. gives half the Exp. Points (and the EVs) to Pokémon that didn't battle, as from Gen 6 on; SLEEP CLAUSE and INVERSE TYPES hold in every battle. What Hard/Radical force isn't stored, so the player's own choice comes back when the next run is easier. |
| G24-f | The GAME page, and two run-setting defaults | User, 2026-12-27: LEVEL CAP is off by default on Easy and Normal but can be chosen; INVERSE TYPES is off by default and can only be chosen at the start of a new game; build the GAME page next. **Claude's reading, to confirm:** LEVEL CAP is also chosen at new game only, as in G24-a. PARTY EXP. and a held Exp. Share don't stack (tested). Claude's details on the GAME page, open to change: REPEL AUTO uses the weakest one in the Bag and covers Lures; NICKNAMES SKIP is for catches only; AUTOSAVE runs after the nurse, other full heals (Mom, rest stops) and badges, once the scene is over, and never makes a new game's first save, which could replace another game. |
| G24-g | The BATTLE page | User, 2026-12-27: build it after the GAME page. Claude's details, open to change: BATTLE TEXT FAST halves the waits around messages (not in link battles); a foe whose types the setting hides shows a "?" icon; the "seen" check looks at an Illusion's disguise; FOE HP PERCENT shows bar and percentage in single battles, while double battles have no room and swap to it with START; the move info panel (L) always shows its damage estimate. |
| G24-h | Type analysis is unlocked | User, 2026-12-27: the type check is unlocked after the first gym; Prof. Birch calls to say he has updated the Pokédex to analyse types in battle. Claude's details, open to change: "type check" covers EFFECTIVENESS and TYPE ICONS (off and locked before the call) and foes' types in the battle info menu ("?"), but not the move info panel's damage estimate; the player has no PokéNav yet, so the Pokédex rings, on the third step outside after the badge; older saves with the badge get the call too. User, 2026-12-30: "the hp bar still has missing type indicators". TYPE ICONS was left OFF by the call (OFF is its saved default and the row was locked), so the HP boxes never showed types; the call now sets it to **ALWAYS** (user: "Change the type info to ALWAYS, I don't want to add unnecessary complications"; SEEN showed "?" for a species met for the first time, as the Pokédex marks it seen only when the battle ends), and so does the `--battle` boot (`JadeTypeAnalysis_DefaultTypeIcons`). Saves that already had the call keep OFF until it is changed in Options > BATTLE. |
| G24-i | The CONTROLS page | User, 2026-12-27: build it after the BATTLE page. Claude's details, open to change: BIKE changes the bike in the Bag, as Rydel does, so it needs a bike and can't be done while riding; B IN BATTLE is NOTHING by default, as the game was, and covers Safari battles. |
| G24-j | The DISPLAY page | User, 2026-12-27: build it after the CONTROLS page. Claude's details, open to change: AUTO TEXT goes on after 2.5 seconds, also closing the last page of a message and phone calls, while questions, menus and braille wait; DAY TINT OFF also hides lit windows and lamps; encounters, evolutions and music follow the clock whatever the tint. |
| G25-i | Area D: the Mauville-Fortree Gorge | User, 2026-12-28, after two rounds on the draft: the left bank rocky, because dry sand right beside lush water and green looked odd; a stair moved off a cliff corner; a house by the river's source for a quest person who comes later; then "Yes go ahead". In the game: `MauvilleFortreeGorge` (landing 28,15) and `MauvilleFortreeGorgeHouse` (door 25,11; an empty cottage). About 157 steps from the landing to the end; two bridges, three falls that only go down. Free spots: west rock by the lake 8,11, lookout 32,42, east grove 29,46, shelves 11,46 and 12,70, south of the berry hollow 16,103, end lawn 28,121; by water only: 18,26, sand island 20,87, rock cove 14,109 over the beach 13,121. The berry hollow's soil 12-15,99-100 is only drawn so far. Claude's details, open to change: Route 119's music, sunny (the seasons' weather on top), no wild Pokémon, people or items yet. |
| G25-j | Area E: the Fortree-Lilycove Jungle and Treecko Village | User, 2026-12-28, on the draft: put it in, soaring view first. **The elder is a very old Treecko**, not a Sceptile; take inspiration from the anime (AG007 "Tree's a Crowd"). **No quest for finding the village:** the person in the gorge's house mentions it, and only that talk sets the flag (`FLAG_JADE_HEARD_OF_TREECKO_VILLAGE`) that makes the "???" landing exist; before it not even the "???" appears. **The village needs a trouble to solve; which one is open** (Claude gave ideas, the user chooses). User, same day: **no sick or dying tree**, the Shiftry story (G19-b) has that already; look for other stories in the Pokédex entries and in how the line gets on with other Pokémon. In the game: `FortreeLilycoveJungle` (beach landing 76,19 in a cove west of Mt. Pyre, forest lake, lookout), `FortreeLilycoveJungleNorth`, `TreeckoVillage` (five treehouses, rope bridges, square, pool), `TreeckoVillage_EldersHouse` and `_House1` to `_House4` (User, 2026-12-28: **dens, no furniture**: bare old wood, leaf nests, a leaf mat; and **someone says it is an abandoned old town**: the explorer does. Own tileset `gTileset_TreeckoHut`, made by `jade/art/drafts/treecko_hut/make_hut.py`), and the explorer in `MauvilleFortreeGorgeHouse`. From the air the village isn't drawn, only unbroken wood. Free spots: lookout 56,6, lake islet 37,16 (Surf), berry hollow 12,22 (soil only drawn), hub 19,12; north map west nook 11,35, clearing 26,41, by the pool 28,15; village nooks 4,17 and 36,12, garden 31,31 (soil only drawn). Claude's details, open to change: the explorer is a Hiker whose grandfather saw the village, his words, Route 119's music in the jungle and Fortree's in the village, sunny. **The story, "The Weather Tail"** (G19-n), brought the villagers. Also fixed: two swapped beach corner tiles in the gorge, and the painted ponds on the soaring map now freeze in winter like the real ones (the pond south of Route 120 was half ice). |
| G25-k | Area C: the Littleroot-Slateport Coast and the Sky Island above it | User, 2026-12-28, on the draft: put both in; **the island only appears after the player has surfed into its shadow**; the tiles, above all the water in the dark spot and round the white rocks, must fit their neighbours; the red spots stay empty. In the game: `LittlerootSlateportCoast` (landing 28,19 on the beach) and `LittlerootSlateportCoastNorth`, closed off by white rock ridges, and `LittlerootSlateportSkyIsland` (landing 39,27; own tileset `gTileset_SkyIsle`) with `LittlerootSlateportSkyIslandCave`. User, same day, on the first island: **bigger, more grass patches and a small cave**, and its name is just **SKY ISLAND**, so it is about twice the size now, with ten patches of tall grass and the cave in a rock on its hill. The first time the player surfs into the dark water off the coast (`JadeSkyIsle_GetStepScript`) it goes dark, the player looks up, and `FLAG_JADE_SEEN_SKY_ISLAND_SHADOW` is set; from then on the island floats over its shadow on the soaring map and can be landed on. Free spots, south map: high-wood view 44,8, walled cove 66,7, rock island 77,22, the tree maze's heart 49,45, west sandbank 19,45. North map: glade 10,46, clearing 10,11, lawn 21,27, inlet beach 38,18, islet 43,34, sandbank 44,51. Island: the hill beside the cave 47,21, the north shore 40,10, the cave. Claude's details, open to change: the scene's words, Route 104's music on the coast, FireRed's Sevii Islands 6 and 7 music on the island, sunny. |
| G25-l | Area F: four small places in the sea south of Routes 118 and 123 | User, 2026-12-28: "landlocked islands and sand dunes surrounded by water, small hidden areas"; on the draft: go ahead. In the game: `MauvilleSlateportDunes` (landing 33,35; a dune island with a pool inside a ring of reefs), `MauvilleSlateportLagoon` (29,17; a wooded cliff ring round a landlocked lagoon, stairs up from the inner beach, four grass patches), `PacifidlogLilycoveRock` (28,29; a walled beach with a pool under a rock of three steps; six tinted rocks stand spread over the island's terraces in two columns, red, ice and steel from the top, the dots of Regigigas's face; user, same day: "rock in 3 different tints of red, steel and ice ... in the form of the dots on regigigas face", then "scatter them on the island in same order and relative position, right on the sand is too obvious") with its cave `AtlasLair` (user, same day: braille doesn't belong outdoors, "make a cave just like the regi trios and it has 2 rooms with the Braille wall turning into a door once conditions are satisfied"): plain rock until Regirock, Regice and Registeel are caught, then the rock gives way on the next visit; the braille wall of the first room becomes a door when it is read with those three able to battle and three fainted Pokémon, in a Nuzlocke run with the three alone; the second room holds Regigigas (G19-k), and `PacifidlogLilycoveSandbanks` (18,28; two dune islands and two small banks, by Surf; its sign says SANDBAR, SANDBANKS is too wide). Raised sand is new (`gTileset_Dunes`): up a dune from behind, down its front as a ledge; wild Pokémon, once there are any, live on the dunes. Free spots, empty until the user fills them: dunes 28,24, 43,20, 23,33, 45,34, 39,42; lagoon 29,26 (by water), 12,30, 21,38, 45,24; rock 22,29, 24,20, 38,36; sandbanks 22,23, and by water 60,33, 53,14, 39,43. Claude's details, open to change: names, desert music on the two dune maps, sunny, no wild Pokémon, items or people yet. |
| G25-m | Wild Pokémon in the hidden places, built | User, 2026-12-30, on Claude's list of rare families per place: levels "follow badges but unevolved pokemon stay unevolved"; "put it in, add 10 families in total along with currently rare encounters slightly raised but not common". Built (flow 60): a table per place in `placements.json` (18 places and the two caves' floors; Atlas' Lair and Treecko Village none); levels are the clouds' by the Badges (`JadeSoar_GetHiddenPlaceLevel`: land, Surf, rods, walking spawns and DexNav), the species never change with the level. New families (D2): Comfey (Glade), Ducklett (Lake, Sky Island water), Morelull (Hollow), Skiddo (Meadow), Rolycoly (Trail), Chewtle (Gorge, Jungle water), Pikipek (Jungle), Sigilyph (Sky Island and its cave), Sandygast (Dunes, Sandbanks), Pyukumuku (Coast, Lagoon, Sandbanks). User, same day, second look: "each place should have a different roster of unique families, and not the same families distributed across": rebuilt so every family lives in one hidden place only (105 families; a place's cave counts as the place; flow 60 lists them). *Claude*, open to change: within a table the families take the slots in turn, the prized ones last (about 16% each with four families); Spring's fireflies take its top slots at night. Not playtested. |
| G25-n | Items in the hidden places | User, 2026-12-30: "Sprinkle some items that are uncommon, throughout the hidden areas to feel more rewarding", then "Try to avoid putting only evolution items in hidden spots but more useful battle items also like a rocky helmet, ability patch, bottle cap etc". *Claude's* picks: 33 item balls, 1-2 per place, mostly battle items (Rocky Helmet, 2 Ability Patches, 2 Ability Capsules, 3 Bottle Caps, a Gold Bottle Cap, Choice Band/Specs/Scarf, Life Orb, Leftovers, Focus Sash, Weakness Policy, Assault Vest, Expert Belt, Muscle Band, Eviolite, Light Clay, Heat/Smooth Rock, Toxic/Flame Orb, Black Sludge, Air Balloon, Eject Button, Safety Goggles, Shell Bell), plus PP Max, Lucky Egg and a Rare Candy. Built (`placements.json`); not playtested. |
| G25-o | Trainers on the longer routes | User, 2026-12-30: "add some trainers in the extended path (if a trainer exists there already) their levels match the average trainer level in that area and their pokemon match the ones found in that route or nearest locality matching their trainer class". *Claude's* picks, ids 867-870 (no items, IVs 0, G5-n; Hard and Radical automatic): Route 102's added middle, Youngster Owen (Sentret 4, Nidoran♂ 5, 44,8) and Lass Nadia (Pichu 4, Marill 5, 30,16); Route 117's added east part, Bug Maniac Tobias (Surskit 15, Volbeat 16, Illumise 16, 66,12) and Breeder Rosa (Oddish 15, Snubbull 15, Psyduck 17, 80,10). Route 101 and 122 have no vanilla trainers, 118's bay no swimmers: none there. Route 107 left for later. Built; not playtested. |
| G24-k | The SOUND page | The last of G24-a's pages. User, 2026-12-27: other work comes "after the settings ui is fully done". Claude's details, open to change: SOUND EFFECTS also covers cries and the short tunes over the music (level up, item found); LOW HP ALARM ONCE beeps for 2.5 seconds. |
| G24-l | LEVEL CAP during a run | User, 2026-12-27: chosen at new game only, as built. |
| G24-m | Text speed and animations in the new-game steps | User, 2026-12-30: "For the option selection flow when starting a new game, also add option for text speed and animation speed". Built: a 5th step, SPEED, with TEXT SPEED (SLOW/MID/FAST/INSTANT) and ANIMATIONS (x1/x2/x4/x8/OFF), the Options menu's own choices and help; they start at the new game's MID and x1 (after a lost run: the last run's), are set when the game starts, and stay changeable in Options, so the RUN page doesn't list them. The summary has 5 rows a column now and says the rules stay and the speeds are in OPTIONS. Claude's choices, open to change: the step's place (last before the summary) and name; `jade/tools/shot/new_game_speed.txt`. |
| G26-a | HP box direction | User, 2026-12-27: not just a theme, functional improvements too; keep the same aesthetic but be creative with theming and functionality. |
| G26-c | HP box concept | User, 2026-12-27: D (Pokédex card), less colourful and more creative; no predicted damage on the bar. Then version D2 (the page), with the types merged into the notch at the top right instead of hanging at the edge. |
| G26-b | Type icons beside the HP boxes | User, 2026-12-27: draw them whole, with the HP box redesign. |
| G26-e | Weather in battle | User, 2026-12-27: the weather animation plays all the time instead of once a turn, and the weather icon goes. Claude's details, open to change: the turn's weather message stays; sun and fog are a tint of the background. User, 2026-12-30: "the fastforward for battle animation seems also to be applied to weather particles, as the snow falling unnaturally speeds up during move animation. can it be excluded?" Done: the extra passes of a sped-up animation (flow 30) skip the weather's update and its particles, their sprite animation too. |
| G26-d | HP box types | User, 2026-12-27: version 1, white signs on calmed type colours. Claude's details, open to change: types stay visible all battle; stat changes and the Trainer's remaining Pokémon only in single battles; the lost HP waits 24 frames before it drains. |
| G27-a | When seasons change | User, 2026-12-27: real date at the start of the game, then every 2 Gyms (corrected from 4 the same day), then every 15,000 steps after the championship. |
| G27-b | Season look | User, 2026-12-27: B, new tiles as well as new colours. |
| G27-c | What seasons change | User, 2026-12-27: wild Pokémon, weather, frozen ponds and Berries, all four. |
| G27-d | Frozen ponds | User, 2026-12-27: ponds freeze in every winter, a winter start included; Petalburg's Max Revive becomes a plain Revive because of it. Rods work on the ice, with a small round hole in front of the player. No new items in the ice. Sootopolis's lake (story), the Safari Zone's and Mt. Pyre's stay water. |
| G27-f | Seasonal weather | User, 2026-12-27: about 1 in 3 on clear routes. Spring rain and morning fog, summer harsh sun, autumn rain, thunderstorms and fog, winter snow and overcast skies; no terrains from any of them. Wild battles and everyday trainers start in it; Leaders, rivals and other bosses only get the season's background, outdoors. Desert, ash, Mt. Pyre, Routes 119, 120, 123 and story weather keep their own. |
| G27-g | Wild Pokémon per season | User, 2026-12-27: summer is Emerald's own tables. Spring, autumn and winter swap some grass and Surf species per route (the suggested lists: 18, 17 and 23 swaps), same slots, chances and levels; fishing and Rock Smash never change. The user tweaks them in the placer's season tabs (`wild_seasons` in placements.json). |
| G27-h | Berries' favourite seasons | User, 2026-12-27: by ORAS colour, pink = spring, green = summer, red and yellow = autumn, blue = winter. In its season a tree grows about a quarter faster and gives half as many Berries again (rounded up); other seasons as before. |
| G28-a | Triple battle rules | User, 2026-12-27: full Black & White rules. An edge Pokémon reaches the foes in front of it and in the middle; only "any target" moves reach the far edge; spread moves hit neighbours only; the middle Pokémon reaches everyone; Shift moves an edge Pokémon to the middle. |
| G28-b | Catching in wild triples | User, 2026-12-27: no Poké Ball until one wild Pokémon is left (as B/W wild doubles, X/Y hordes). |
| G28-c | How wild triples start | User, 2026-12-27: special grass patches placed on the map always start a triple battle (like B/W's dark grass gives doubles). |
| G28-e | No Shift | User, 2026-12-28: step 2 is built without Shift (an edge Pokémon swapping with the middle). |
| G28-f | HP cards in rails | User, 2026-12-28 (mock-up B, `jade/tools/triple_mock.py` on the branch): in a triple battle each Pokémon has a short card (name, level, types, bar, status) in its third of the screen, the foes' along the top, the player's above the text box. Chosen over two stacks as in doubles. |
| G28-g | Target choice dims what can't be reached | User, 2026-12-28 (mock-up X): while choosing a target, Pokémon out of the move's reach are dimmed and the cursor skips them; the move box stays as in Emerald (no reach map). |
| G28-d | Which trainers | User, 2026-12-27: Claude suggests a handful and sends the list before building; the trainers page gets a Triple switch. |
| G28-h | Triple trainers | User, 2026-12-28 (list sent first): Triathlete Jacob (Route 110), Rangers Jenna and Lorenzo (Route 120), Cooltrainer Braxton (Route 123) and Sailor Leonard (S.S. Tidal) fight triple battles on every tier; Winona only on Radical. Claude's rule: with fewer than three usable Pokémon the player gets a double (two) or single (one) battle, so no triple trainer blocks the way. |
| G28-i | Triple grass | User, 2026-12-28 (mock-up of three shades): the triple patches are deep green (shade B), a darker tall grass and a darker long grass that follow the seasons' colours; patches on Routes 110, 121 and 119. |
| G28-j | Triple battle layout | User, 2026-12-28, first test: the battle background's platform made wider for three Pokémon (the foes' platform is stretched by 4 tiles from its flat middle in triples), the middle Pokémon drawn in front of the two edges, and the three foes 4% smaller in triples (user, 2026-12-28, second look: 4% not 7%, only the opponents). |
| G28-k | The Nuzleaf gang stays a double | User, 2026-12-30: the triple version of the Thousand-Year Tree's Nuzleaf gang (G19-m) is dropped; the triple battle engine stays. Goal 28 has nothing left open. |
| G29-a | Battle menus' look | User, 2026-12-29, two rounds of mock-ups: Fight, Pokémon, Bag and Run as a stack of slanted buttons in the old command box's corner (right, under the player's HP box), Fight red, Pokémon green, Bag yellow, Run blue; Fight swaps them for the four moves as buttons in their type colours with PP. The HP boxes stay where they are. |
| G29-b | The message bar | User, 2026-12-29: Emerald's teal with the red frame (not the dark Sword/Shield bar), two lines tall (32 px of teal under a 4 px frame, not one line that scrolls). Beside the stacks it narrows to the left part: "What will X do?" by the commands; by the moves, the chosen move's category, power and effectiveness. |
| G29-c | Grounded player side | User, 2026-12-29 (first round: "move the self pokemon sprite and platform below so that they don't float"): the player's Pokémon 12 px lower and its platform one tile lower (the platform's widest row mirrored under it), so both meet the bar as they met the old box. |
| G29-d | Move info bubble | User, 2026-12-29: by the moves, the info bar has a speech-bubble tail from its right edge to the highlighted move (up from its top corner for the top move), in the bar's own frame. |
| G29-e | Move info in the bar | User, 2026-12-29 (after steps 1-3): "the move info section can be merged into the dialogue during move selection (still expandable and collapsible with L)"; of the mock-ups, the bar opening upward with the L panel's details (as wide as the old panel's text, so the tail is shorter while it is open) and it slides up and down rather than jumping. The triples layout (step 4) waits: "hold on to this". |
| G29-f | Gen 3 colours for the stacks | User, 2026-12-29: "the current style is too colorful for emerald game"; of four mock-ups (one Emerald window, cream pills, teal pills, cream pills with a colour tab) the commands are cream pills like the HP boxes with a small muted colour tab, the chosen one with the frame's red rim; the move stack keeps its type colours, muted. |
| G29-g | The Mega trigger stays | User, 2026-12-29: after seeing it with the new menus, and two mock-ups of a cream "Mega" pill left of the HP box: "the default icon was better". The expansion's trigger icon left of the player's HP box stays, START toggles it. |
| G29-h | Fixes after the user's first look at `--battle` | User, 2026-12-30. (1) "a frame of glitchiness while the battle info section slides open" (L, move info): its BG2 was switched on as L was pressed, before the details were drawn, and the damage rows take about 4 frames, which showed BG2 over the move names' tiles; BG2 now comes on once the bar's first picture is in VRAM (`EnableBar`). The 4-frame wait itself stays (the closed bar shows meanwhile). (2) "if a move has a background change it doesnt happen": the message window (28 wide since goal 29) reached BG0 tile 0xFF, which a move animation's monbg puts in every empty cell of BG1, so Psychic and the like showed a teal screen with a window round the target. It starts at 0x8F now (0x8F-0xFE). As the user suggested, the live weather also hides while a move shows its own background (`gJadeMoveBgShown`). (3) "the R shortcut for throwing pokeball seems to be gone": works in the current build (captured on the first and later turns and after the L menu); the test ROM keeps its save, and its 20 Ultra Balls come only on the first run, so with none left R does nothing. Second look (2026-12-30): the slide-in is clean, but "there is still a glitch on move info toggle off/slide down": the category icon (a sprite, which shows a frame after BG changes) stayed over the closed bar and the L chip came back a frame late. Closing now goes in steps (`closeStep`): the icon goes and the L chip comes back as the bar reaches the bottom, the next frame BG2 scrolls to blank rows and the closed bar comes back, and only then is BG2 put away (capture `ui_close.txt`, boot `battle`). Third look (2026-12-30): "the L move info glitch is still present, if you need 4 frames delay then add an effect or something but fix this glitch"; asked, it was the closing: the details became the closed bar's text in one frame. Now the closed bar fades in over the details for 6 frames once the panel is down (BG0 blended onto BG2 only, so the move stack doesn't fade; the tail shows from the fade's start). Fourth look (2026-12-30), the user's GIF of a trainer battle: "see the flash when expanding the battle info and the dotted flash when closing it". Trainer battles keep BG2 on (its VS banners), and the bar's map was written to VRAM while BG2 still had the battle's BG2CNT: one frame each way drew it wrongly (the captures used a wild battle, where BG2 is off). BG2 now goes off before its map changes and comes back with it (`BAR_WAIT_*`; capture `ui_trainer.txt`, boot `holiday`). |
| G29-i | Move info's damage rows | User, 2026-12-30: "the x hits and A-B (hp range) are too close together and hard to read, can you move the hp range below the damage bar?" (the range ran into the hits: "62-772 hits"). Each foe's row is now two lines: the bar (30 px wide, 4 px tall, was 22 x 5) with the range under it, the name and KO / N hits beside them, centred (`DMG_ROW_Y`). Claude's choices, open to change: the thinner bar and the spacing, so that a double battle's two rows still fit (the second ends at the screen's bottom); the bar starts 3 px after the name column. Captures `move_info_rows.txt` (doubles) and `move_info_row1.txt` (single), boot `holiday`. |
| G29-j | Triple battles' menus (step 4), built | User, 2026-12-30, of three mock-ups (A the row higher, B a column top left, C a column right): "C but raise the platform and opponent position a bit upwards; the dialogue tail length should be reduced to hide the player's pokemon's sprite getting cut off". Built: the player's three cards in a column at the right above the command and move stacks (left Pokémon on top, y 48-108); the foes and their platform one tile (8 px) higher; the top move's tail rises 8 px from 6 px left of the bar's corner instead of 10 px from 30 px (picture 8 of `jade_move_bar.png`, triples only). *Claude*: 8 px because the platform moves by whole tiles; the column sits 5 px lower than mock-up C so it meets the stacks, which leaves only the foe on the left's legs behind the top card. The foes' ability pop-ups (x 178) still show over the column for a moment. Not playtested. |
| G27-e | Seasons on the soaring map | User, 2026-12-27: asked for a preview of all four seasons. Then: yes, in the game. Same colours as the ground, a colour per tree, frozen ponds, snow on roofs. The season is the one the ground was drawn in at take-off. |
| G10-c | Zorua joins at Lv40 with the Condensed Will | User, 2026-12-21: Zorua joins at Victory Road's exit (moved to Sootopolis 2026-12-24, G10-j) at **Lv40** (an illusionist doesn't need to be strong, only to fake it; the player trains it and chooses whether to evolve it). It holds a new item, the **Condensed Will**: while held, Atk, Def, Sp. Atk and Sp. Def ×1.5 and the holder can't evolve; it works only on base-stage Pokémon that evolve once (110 species now). **Changed by the user the same day:** any base-stage Pokémon that evolves (Charmander, Caterpie… about 170), because the item is meant to make weak Pokémon usable. Look: an Eviolite-like stone, pitch black, a plain white twinkle in the centre. Spec in `jade/docs/design/ZORUA_ARC.md`; icon from `jade/art/drafts/condensed_will/`. The user then chose **one copy only** and asked to build it: **built 2026-12-21** (`ITEM_CONDENSED_WILL` 925, `HOLD_EFFECT_CONDENSED_WILL`; can't be sold or tossed; test `test/battle/hold_effect/condensed_will.c`). Given with Zorua in meeting 8 (G10-j, 2026-12-24). |
| N-11 | Static encounters in Nuzlocke | User, 2026-12-21: every static encounter is included in the Nuzlocke rules, the vanilla statics and the quest world encounters (rogue, event, the raging Kadabra): each is a wild battle under the area rule, so it **counts as the area's encounter and uses up that area's catch**; it can be caught only if the area is still open (dupes clause and shiny clause as for any wild battle). Vanilla statics already work this way; quest encounters will too, as plain wild battles. The rogue Zorua chase battles stay outside it (G10-a). Zorua joining at Victory Road is **not an encounter**: it uses no area (user, 2026-12-21). |
| N-12 | The park outside a Nuzlocke run | User, 2026-12-30: outside a Nuzlocke run the park is where the player meets the whole party at once. The party's Pokémon walk about the park, can't be battled, bumping into them does nothing, and talking to one plays the follower's lines for it. The day's first visit gives every Pokémon that comes out +10 friendship; each talk gives that one +2. The park map was redrawn the same day: a red-roofed house with a real door in place of the gate hut, path, pond, flowers. Claude's details: eggs and fainted Pokémon stay in their balls; the follower stays in its ball in the park (the lead is out with the others); the daily bonus is one per day for the party out at that visit, said by a message on arrival; talks have no daily limit. |
| G5-p | Weak trainers on Hard and Radical | User, 2026-12-20: the G5-n "everyone else" trainers keep the automatic boost, but Hard gives them IVs 10, no EVs and no items unless their team says otherwise; Radical keeps IVs 31 (and its EVs). Built as `JADE_TIER_BOOST_WEAK` (`jade_difficulty.c`) over the list `src/data/jade_weak_trainers.h`, written by `jade/tools/weak_trainers.py` on every `trainers apply` (603 trainers). Test in `test/jade_difficulty.c`. The user's 2026-12-20 ability edits also stranded 16 more slots: Electrode/Voltorb Soundproof became Static (Gabby & Ty lose their Boomburst immunity), Kingler Hyper Cutter became Tough Claws. |
| G5-o | Older team questions answered | User, 2026-12-20: (1) Steven's legendary is the Lati the player didn't choose on Southern Island: trainers.party has Latios (Fiery Dance, Recover, Dragon Pulse, Psychic; Normal Lv79 in Claydol's place, Hard/Radical in Registeel's place with Soul Dew); a player whose partner is Latios meets Latias (Stored Power, Recover, Dragon Pulse, Cosmic Power), swapped at battle start (`JadeSteven_SwapLati`, `battle_setup.c`). Champion Steven (goal 11) is unchanged. (2) Roxanne Rematch 3 Normal Golems keep Explosion only: a troll set, on purpose. (3) G5-m rematches above the Hard cap stay. (4) The Hard/Radical boost stays on for the G5-n weak trainers. (5) The 88 themed Pokémon stay. |
| G6-e | Stale trainer abilities | User, 2026-12-20: after the user's ability edits, Claude picked per team: Flygon Sand Veil everywhere (no team has a sand partner; Sand Stream would chip its own team, break Dragonite's Multiscale and is cancelled by Cloud Nine Altaria), Crobat Merciless with Tentacruel's Toxic Spikes (Archie Hard) and Infiltrator elsewhere (Taunt/Super Fang through screens and Substitute), Dodrio Reckless with Brave Bird/Double-Edge and Anger Point on the one set without recoil (Vito Hard). |
| G6-g | Stale trainer abilities fix themselves | User, 2026-12-24: any Pokémon whose abilities are changed gets its trainer teams updated automatically, with a fitting ability or a team change. Built as `jade/tools/ability_fix.py`, run by every `jade.py build` (after the dump; it rebuilds once when it changed a team) and `trainers apply`/`check`: it scores the species' legal abilities against the set (contact/punch/bite/slice/pulse/multi-hit/low-power/recoil/secondary-effect moves, STAB, item, set-up moves, physical/special lean, team weather, doubles partners) and takes the best. A status-orb holder whose new ability doesn't use the status gets Leftovers; a set that leaned on the old ability (weather it set or used, immunity to a partner's spread move, or a fit 1.5 below the old one) is printed as `review:` and listed in `jade/reports/ability_fixes.md`, for Claude to rework. First run: the 7 Hard Sneasels' Inner Focus became Tough Claws (contact sets). |
| G18-b | Surf mount fine-tuning | User, 2026-12-16/17: every mount sprite reworked by hand in `jade.py surfedit` (player position per direction, pixels, the picture each direction uses; `jade/input/surf_edits.json`). The foam is part of the mount picture (two phases), not sprites of its own: separate foam sprites starved the shadows on Route 119 (bright halos). Lugia raised 8 px before the water cuts it (`RAISE` in `surf_mounts.py`). Followers are drawn 1-4 px lower so they stand on the player's ground line (`follower_drop.py`, Lapras 2 px; art ending at row 26 or higher is left alone as a flier). |
| G18-c | Foam width and the waterfall climb | User, 2026-12-27: the foam ("ripple") should be as wide as the Pokémon; it used one width for all four directions, measured on the front view and rounded up to 16/24/32/40/48/64. Now each direction's foam is the body's width at the waterline plus 2 px on each side, centred there (`surf_mounts.py` `foam_span`; table field `foamW[4]`). Then "better animation, especially when using Waterfall": of Claude's four ideas the user picked the climb. Built: while climbing, the foam's phases every 4 frames instead of 16, mount and rider shudder 1 px, and the big splash of a jump into water bursts at the ends of the foam, one side then the other, every 10 frames (short-lived sprites, skipped when no slot or palette is free). Then (user, same day) the splash at the top too: as the climb ends, spray at both ends of the foam at once, a wider pair 8 frames later, and the mount dips up to 3 px and settles over 16 frames. Not picked: a wake while swimming, splashes when getting on and off. |
| G18-d | Surf speed from the surfing Pokémon's Speed | User, 2026-12-29: the player's surf speed follows the real Speed stat of the Pokémon surfing (after IVs and EVs, not the base stat), held between 0.8x and 2x. Of Claude's curves the user picked "1x at Speed 80": 0.8x at Speed 40 or less, 2x at 280 or more, a straight line between. Built: a Jade movement speed `MOVE_SPEED_JADE_SURF` whose step takes round(8 / multiplier) frames (10 to 4, 7 stages), only for the player's own steps on water (scripts, currents, DexNav creeping and Waterfall keep their speeds); the Speed is read live from the first party Pokémon matching VAR_JADE_SURF_MON (none: vanilla). No save change. Flow 90 §B2. Not playtested. |
| G30-a | Surf race course | User, 2026-12-29: of Claude's three courses, "B there and back": from Route 109's beach down past the west isle, west along Route 108 past the old ship to a turn buoy at its west end, back east past three rock gates to a home buoy and the beach. 7 buoys passed in order; the finish is any tile at y 25 or above after the last. Planned by `jade/tools/surf_race.py` (water from the maps, shortest paths), written to `src/data/jade_surf_race.h`. |
| G30-b | Rival speeds | User, 2026-12-29: "Fixed 1.6x / 1.33x / 1x": the leader RAY on Sharpedo at 5 frames a tile, MARINA on Starmie at 6, DUNCAN, CORAL and WADE (Golduck, Seaking, Kingler) at 8, whatever the player's surfer (the player's own speed comes from its Speed, G18-d). Tested balance: on the best line a player as fast as RAY wins by over a second; at 1.33x only a near perfect line catches RAY. Names, mounts and the recoloured Brendan/May riders are Claude's. |
| G30-c | Rival mistakes | User, 2026-12-29: "Mixed": wide swings, long ways round rocks and stalls (the rider stops, spins and shudders). RAY 2, MARINA 3, each 1x rival 3. |
| G30-d | Entry | User, 2026-12-29: an entry fee; Claude set ¥500. Needs the Balance Badge (Surf) and a party Pokémon that can use Surf: one that knows it or can learn it (inherent HMs, G17-a), as the player chooses in the party menu. That Pokémon is the surf mount for the race only. The organiser stands at Route 109 (18,23). While the race runs: no map objects (trainers, NPCs), no visible wild Pokémon, no map name pop-up, no landing; START asks to give up; leaving Routes 108/109 is out. |
| G30-e | Prizes | User, 2026-12-29: "Suggested set but also add exp candy xl to the mix. X10 gives x3 lucky eggs": 1st a random PP Up, Rare Candy or Exp. Candy XL; 2nd a Big Pearl; 3rd a Pearl; the 1st, 3rd and 10th wins also give Mystic Water, a Choice Scarf and 3 Lucky Eggs. |
| G30-g | Buoys count on their line | User, 2026-12-29, after the first try: "it is so vague it is almost impossible right now [...] if a player passes a floating thing without hitting it, it doesn't seem to register [...] the player's vertical position should be the mark on vertical path and horizontal position on horizontal paths and it should not be necessary to hit the boay". Built: each buoy has the way its leg runs; it counts on reaching the buoy's column (west/east legs) or row (north/south), anywhere across the water. The HUD arrow shows only that way; a chime plays as a buoy is passed; the organiser explains it. Rivals plan by the same rule (RAY's second mistake made a real wide line again). Also from that try: quest pop-ups wait until the race ends (they slid bg0 and garbled the HUD). |
| G30-h | Rivals at the next badge's cap | User, 2026-12-29: "maybe the difficulty is a bit much without being in the late game. adjust the rival pokemon's levels to match the upcoming gym badge's level cap, so it seems more fair". Built: the rivals' Pokémon are at the next badge's cap (`JadeTier_GetNextBadgeCap`: Hard the leader's ace, else the vanilla cap, whether caps are on or not; 58 after them all) and ride at the frames a tile their Speed stat gives, as the player's surfer does (G18-d). RAY's Sharpedo is Speed-trained (31 IVs, 252 EVs, a Speed nature), MARINA's Starmie has 31 IVs, the other three 15. At the 6th badge's cap (33): RAY 7 frames a tile, MARINA 8, the rest 9; a surfer with Speed 70 to 100 there (8) catches RAY on a clean run; by the last cap RAY and MARINA ride at the old 1.6x and 1.33x. Replaces G30-b's fixed speeds. |
| G30-m | Swimmer riders | User, 2026-12-29: "replace the placeholder brendan and may sprites with surfer and female swimmer sprite with different top colors". Built: the standing swimmers (`swimmer_m_land`, `swimmer_f_land`) ride the mounts, each rival with its own top colour (two shared palettes, `riders_m.png`/`riders_f.png` from `surf_race.py`: one palette each ran out of sprite palettes and hung the game): RAY red, DUNCAN green, WADE yellow (cap, goggles and trunks), MARINA blue, CORAL pink (swimsuit). |
| G30-j | Organiser menu | User, 2026-12-29: "the surfer first explains the rules once, after that it presents a menu for user which has 'Participate', 'How it works?', 'Attempts' (which has a leaderboard for the player and his previous times), Exit". Built: the rules on the first talk (FLAG_JADE_SURF_RACE_RULES 0xB2A), then the menu; Attempts opens a records window: races, wins, the last race and the five best times with their places. |
| G30-i | Prizes on the beach | User, 2026-12-29: "the rewards are not distributed at the surf itself but after player returns back out of the game". Built: on the water only the place and time; the race ends, the player is put back on the beach in front of the organiser, who hands out the prize and the win quests' items there. |
| G30-l | Start slots | User, 2026-12-29: "give a tile's space between the racers, previous podium position decides if player is towards extreme left (advantage, a perk of winning last race) or extreme right (disadvantage). first attempt player is on the centre". Built: six slots a tile apart (x 15 to 25 on y 26); the last race's place n puts the player in slot n (1st far left, 6th or out far right), the first race in slot 3 of 6 (Claude's pick: there is no middle slot of six); the rivals fill the rest in order. The far left's best line is 192 tiles, the far right's 202 (about 1.3 s at 8 frames a tile). Each rival has a line from each slot (`surf_race.py`). |
| G30-k | Race records in SaveBlock3 | Claude, 2026-12-29, for G30-j and G30-l: no free save vars were left, so `struct JadeSurfRaceRecords` (14 bytes: 5 best, the last race, the race count; time and place packed in 16 bits) is appended to SaveBlock3, as Jade's other extras are (1584 to 1600 bytes with padding, cap 1624; `test/save.c` updated). Older saves load it as zero (no races). No SaveBlock1/2 change. |
| G30-n | Wall past the turn buoy | User, 2026-12-30: "at the roundabout, add a temporary wall of some kind, it seems as soon as i go a bit beyond i get disqualified". Built: during the race the player can't step west off Route 108 (into Route 107, which put them out); a rope of red and white floats marks the edge on its water rows. The turn buoy is 2 tiles inside it, so passing it is unchanged. |
| G30-f | Win quests | User, 2026-12-29: quests appear after the first race (FLAG_JADE_SURF_RACE_TRIED): "Riding the waves" (1 win), "Making waves" (3, after the first), "Master of the waves" (10, after the second), counted in VAR_JADE_SURF_RACE_WINS (was VAR_UNUSED_0x40E5). No save layout change. |
| TS-a | Title screen banner | User, 2026-12-30: the title screen keeps the Pokémon logo; the banner under it says "JADE VERSION" instead of "EMERALD VERSION" in the same format and shape. Built: `graphics/title_screen/emerald_version.png` redrawn (file name, size, 16 greys kept, so no code change): A, D and E are EMERALD's own letters moved, the J is new in their shading; JADE sits centred over VERSION, flatter than EMERALD's arch since it has 4 letters. Parts sheet: `jade/tools/title_screen.py sheet` (KNOWLEDGE.md "Title screen"). Not seen in mGBA by the user yet. |
| TS-c | Title screen shortcut | User, 2026-12-31: hide the title screen's new-game shortcut, it was for debugging and starting a quick game. The expansion's Quickstart (SELECT on the title screen, and its corner marker) is off: `ENABLE_QUICKSTART` FALSE in `include/config/quickstart.h` (it was off only in release builds, and the plain build is the one played). |
| TS-b | Title background | User, 2026-12-30: Rayquaza resting coiled on a Pokémon globe, gradients and an effect in place of the clouds, drawn by Claude Design from `title_screen.py kit`; the user picked "Jade halo" (`jade_halo_final.zip`) and asked for it wired in with exactly its effects. Built: its backdrop gradient (one colour per row), globe layer with the halo pulse (4 steps, 16 frames), stars behind it rotating colours 1-3 every 24 frames, no scroll, the ring pulse on its ring colour, 5 sparkles rising 6 px/s and fading out at its positions. Claude's details (the notes don't say): a sparkle lives 240 frames (24 px), fades into the sky colour of its row, ages staggered, starts again at full strength; sparkles go behind the logo. KNOWLEDGE.md "Title screen". Not seen in mGBA by the user yet. |
| V-a | Versioning | User, 2026-12-31: "start updating versions for each change and follow the versioning conventions"; the version text drops "PROJECT JADE" so the commit fits. Semantic versioning in `include/jade_version.h`: PATCH for a fix, MINOR for a new feature or gameplay change (PATCH back to 0), MAJOR stays 0 until the first full release; every change is listed in `jade/CHANGELOG.md`. Claude's reading, open to change: one version per batch of changes sent together, MINOR when the batch adds a feature. 0.2.0 is the first (the 2026-12-31 feedback batch). |
| G27-j | Petalburg's pond in winter | User, 2026-12-31: the frozen pond let the player walk round the gym triggers before meeting Dad; "block off the water body in petalburg in winter". Claude's reading: it stays water (needs Surf) until `VAR_PETALBURG_CITY_STATE` leaves 0 (the gym visit), then freezes as before, so its Revive, Ether and hidden Rare Candy stay reachable on ice later (`HasFreezingPonds`, `src/jade_season.c`). |
| G5-t | Wally's catching tutorial | User, 2026-12-31: skip the scene; when Wally meets the Ralts only two lines: "WALLY weakened the RALTS with ZIGZAGOON's TACKLES!" and "WALLY caught the RALTS!". The walk, the tutorial battle and Wally's lines are gone (`PetalburgCity_EventScript_WallyTutorial`); the gym scene before and after is unchanged. |
| G29-k | Move info accuracy | User, 2026-12-31: the details' accuracy is the real one ("per true calculation": stages, abilities, items, weather, against the focused foe, `GetTotalAccuracy`), under 100 in yellow, over 100 in green; the closed bar's text ("pre move info text") is unchanged. Claude's choices, open to change: "-" in green when a move that checks accuracy cannot miss now (No Guard, Lock-On), white "-" for moves that never check; a foe's ability or item counts only once shown, as for the damage estimate. |
| G29-l | Move and terrain backgrounds under the shorter UI | User, 2026-12-31: "the misty terrain seems to be cut off behind the old battle ui so now it only shows complete black … this should have been caught". All 78 move backgrounds were captured behind the UI: the four terrains and 31 others (21 pictures) draw rows 0-13 only. Of Claude's previews the user chose for terrains "repeat the opponent's platform under the player's pokemon matching the position" (not the mirrored half): the foe's platform copied at rows 11-16, cols 0-15 (`JadeBattleUi_FillMoveBg`). The others: "give me the move backgrounds and I will use AI to backfill it" (`jade/tools/move_bg_kit.py`; no mirror, repeat or stretch fill in code). Also found: Surf's and Muddy Water's wave barely shows (not from the UI height; open). v0.6.2. The user sent 19 Gemini fills ("remove the watermarks and make any format corrections needed"): fitted to each original top (5x and reframed 4.875x pictures), sparkle patched from the best-matching nearby patch, colours kept to the top's own; hydro_cannon's second screen continues its stripes; Spacial Rend's tilemaps and the player sides' art split so each fits 512 tiles; Soulstealing keeps 81% of its fill pixels (closest-tile reuse), Black Hole Eclipse 99%, the rest 100%. Pictures switched to LZ77 (smol's heap buffer for 512 noisy tiles froze the battle). v0.6.3. Shattered Psyche added in v0.6.4 (100%, no merges); the second batch's other picture was a new Hydro Pump, not Inferno Overdrive, and Inferno Overdrive came after (v0.6.5): Gemini redrew the fire and it broke at y 112 (6.7x an ordinary row step), so its first 16 strip rows are stitched from its own texture (opt-in `STITCH`; the jump measure also flags real horizontal edges such as zmove_mountain's mountain foot). All 21 pictures in. |
| G21-j | Battle hint tabs | User, 2026-12-31: "speed up battle info, ball, move info sliders by 50%": the three tabs at the left (Battle Info, last-used Ball, Move Info) slide 1.5 px a frame instead of 1 (`JadeHintSlide`, `src/battle_interface.c`). The move info bar's own slide is unchanged. |
| G19-u | Bubbles over quest and gift givers | User, 2026-12-31: a yellow floating speech bubble over people who give quests until the player talks to them; for people who give items and gifts, a Poké Ball in the bubble. Built: "!" in a yellow bubble while talking would give a quest (the engine's NPC givers, and people whose script runs `quest_start`); a Poké Ball while a gift is left (giveitem/givemon/giveegg/jade_gift behind a flag). `jade/tools/npc_markers.py` finds them in the maps and scripts and writes `src/data/jade_npc_markers.h` (re-run after adding people or gifts; `--check`); `src/jade_npc_markers.c` shows them. Claude's choices, open to change: the "!" and the art (`npc_markers_gfx.py`); trainers, Mystery Gift and event tickets left out; a quest wins over a gift. User, same day: the bubble was too far away; it now sits with its tail a pixel above the head (people's heads start ~11 px down their 32-px frame), preview from the real sprites approved. |
| G32-a | Friendship heart: where and how | User, 2026-12-31, asked: the summary screen (not the party menu), a smooth fill. Claude's details: the end of the nickname row (the level row's end holds the gender symbol), 6 fill rows, POKéMON INFO page only. |
| G21-k | RELEARN in the party menu | User, 2026-12-31: "move 'relearn' option inside the pokemon party menu options alongside evolve and summary". A RELEARN entry after SUMMARY (and EVOLVE) when the Pokémon has a move to relearn in any list (level-up, egg, TM, tutor: `JadeParty_GetRelearnState`), not for eggs, the Battle Factory or the Slateport Battle Tent; it opens the expansion's relearner on the first list with moves (SELECT still switches lists), which returns to the party menu (`RELEARN_MODE_PARTY_MENU`). The summary's START RELEARN prompt is off (`P_SUMMARY_SCREEN_MOVE_RELEARNER` FALSE). The entry counts toward the 7-entry limit that folds field moves into FIELD MOVES. |
| G21-l | L/R between party members in the relearner | User, 2026-12-31: "in the move relearn screen, add L/R control to move between team members of the party". R / L show the next / previous party member with a move to relearn (eggs and ones with none skipped; stays on the same list if it has moves); leaving puts the party cursor on the last one shown. Not in a script's relearner (it teaches the one Pokémon it was given); with the L=A button mode, L stays A. Left/right alone now swap battle/contest details. v0.6.0. |
| G23-h | Size on the summary screen | User, 2026-12-31: "look for a spot somewhere in pokemon summary screens to show the size". Claude's spot, open to change: "SIZE/XL" at the end of the INFO page's TYPE row (the room after two type icons), in the TYPE/ label style; the drawn size (`JadeSize_Shown`); not for eggs or with POKéMON SIZES off. |
| BF-a | Plain-build crash at the Petalburg Woods Aqua ambush | User, 2026-12-31: "SRC/SCRCMD.C:1291 ... local id 0". Expansion 1.18's dynamic trainerbattle snippets always reveal the talked-to trainer; a battle started from a step trigger (`trainerbattle_no_intro`) has none, which asserts in the plain (non-release) build. Fixed in `BattleSetup_ConfigureTrainerBattle`: the reveal is skipped when that object isn't on the map (`EventSnippet_ClearSafeFollowerMovement` instead). Every scripted no-intro battle had the same crash. |
| G11-b | Champion team moves | User, 2026-12-17: every move in a goal-11 team (champions and the leaders as Elite Four) that the species can't learn at that level is added to its level-1 moves (36 moves, 33 species; `jade/tools/champ_lv1_moves.py`, then `movepools apply`). A move it learned later moves to level 1. |
| G17-f | Last Surf user | User, 2026-12-17: the PC refuses to release the last Pokémon (party or boxes) that can use Surf, knowing it or able to learn it (`pokemon_storage_system.c`, vanilla's "came back" sequence). Surf only. |
| G15-c | Mulch shop | User, 2026-12-17: the Wailmer Pail girl (Route 104 flower shop) sells all eight mulches at the Gen 6 price, ¥200 (what `items.h` already held), offered after the pail on every visit. |
| G3-k | Static encounter moves | User, 2026-12-17: every placed static has at least two attacking moves unless its entry lists `moves` or sets `anyMoves` (`ensure_attackers` in `placements_apply.py`: status moves the entry didn't ask for are swapped for the best STAB, then strongest, 70%+ accurate attacks it learns by level or TM). Statics can also hold an item (`heldItem`) and have set IVs (`ivs`). Alolan Ninetales (Shoal Cave): Blizzard, Moonblast, Hail, Aurora Veil, Icy Rock, 31 Sp. Atk/Speed/Sp. Def. Meteor Falls B1F ball: TM Moonblast; Mossdeep's (67,7): TM Hidden Power. |
| G17-e | Duplicate TMs | User, 2026-12-15: a TM the player already has (from a gift, an item ball or a hidden item) becomes a Rare Candy. Built in `obtain_item.inc` (`special JadeBag_ConvertOwnedTm`). |
| G17-d | TM gifts | User, 2026-12-15: before the game side is built, assign some TMs as NPC gifts. Claude suggested 21 thematic ones on top of the 8 decided (HM replacements and Natural Gift): Brine (Mr. Briney), Scorching Sands (glass maker), Bulldoze (Tunneler), Grassy Terrain (Berry Master), Mega Drain (Lotad and Seedot house), Curse (Mt. Pyre old woman), Incinerate (herb shop), Low Kick (Winstrates), Stored Power (Space Center), Power Gem (Cozmo), Fury Cutter (Pokémon School), Flash Cannon (Devon Corp.), Volt Switch (Lanette), U-turn (bike shop), Baby-Doll Eyes (Fan Club), Amnesia (Fortree House4), Payback / Fling / Nasty Plot (Trick Master after puzzles 4, 6, 8), Chilling Water (Seashore house), Liquidation (Mossdeep fisherman). They are edited on the Gifts tab of `py jade/tools/jade.py tutor`; the TMs left with no source (77 of 150) are for the placer. Endeavor at ¥10 is intentional: a nod to the FEAR strategy (user). |
| G17-c | TM list, tutors, TM pocket | User, 2026-12-15: 150 TMs (not 229) stored as 2-byte entries in SaveBlock1 (150 x 2 = 300 B, 44 B more than now); the user also asked to drop mail and TV shows, held until confirmed because the space is no longer needed (flow 80 section F); at most 3 tutors across the region, taking money, with an even Physical / Special / Status split; Granite Cave's Hiker gives Natural Gift as TM026 (tentative, Earthquake moves to TM062). The user then filled all 150 slots, and on 2026-12-15 Claude regrouped them by theme and weather partners (field moves TM001-007, weather and terrain 008-019, setup 020-028, then one block per type; Natural Gift is now TM053); backup `jade/input/tutor.before-rearrange.json`; the user lays the TM numbers and the tutor moves out on `py jade/tools/jade.py tutor` (150 fixed slots, drag or type a number, a move can't be picked twice). Built 2026-12-15, nothing reads `jade/input/tutor.json` yet. |
| G17-b | Inherent HM details | User, 2026-12-15: the vanilla way, so the player chooses on purpose (the existing prompts stay); the first eligible Pokémon in party order is the user; with a Flash-capable Pokémon in the party a dark cave lights on the first step in with the Flash animation, otherwise nothing happens; raise the TM pocket (`BAG_TMHM_COUNT`) to the newest generation's count by growing SaveBlock1, old saves may break (nothing is live); be careful with the SaveBlock1 budget (308 B free, flow 80 section F has the options). The Wailmer Pail girl sells the 8 mulches (to build). |
| G17-a | Inherent HMs | User, 2026-12-15: remove the HM items; a party Pokémon that can learn the move uses it automatically after the matching badge (the leader explains it). The move appears in the party menu list as if known. Gifters of the damaging HMs (Cut, Surf, Strength, Rock Smash, Waterfall, Fly, Dive) give the TM instead, so the moves stay usable in battle. Flash has no damage and gets no TM (open: what its gifter gives). Second priority after goal 15 is the Zorua plotline (goal 10 part 2); Lisia is third, rogue Pokémon battles fourth. |
| G16-a | Move relearner and move tutor | User, 2026-12-15: a move relearner screen (the expansion's `P_ENABLE_MOVE_RELEARNERS` family; the summary-screen level-up relearner is already on). The move tutor only teaches extra moves such as the elemental punches. Corrected the same day: the Pretty Petal Wailmer Pail girl is not the tutor, she is the mulch seller (her soft nature does not fit teaching punches); the tutor NPC is open. The tutor's moves are chosen on `py jade/tools/jade.py tutor`. More and newer-generation TMs wanted (goal 6 follow-up). No TM relearner (`P_TM_MOVES_RELEARNER` stays FALSE; user, 2026-12-15): the relearner covers level-up, egg and tutor moves. To plan: tutor move list and prices, new TM numbers (the bag's TM pocket holds 64, 62 used). Not built. |
| G6-f | Theta Deoxys and Cosmic Reversion | User, 2026-12-23: a new ability for Deoxys that changes form with the move used, like Stance Change: a status move → Defense Forme, kept until the next turn (and kept by further status moves); a damaging move → Attack Forme before the attack, Speed Forme after it; losing the ability (moves or abilities such as Neutralizing Gas) → the resting forme. Then (same day): the ability is **Cosmic Reversion** and only **Theta Deoxys** has it, like Primal Kyogre: Deoxys has Protean as standard and reverts to Theta when holding a new item, the **Cosmic Rune** (only works with Deoxys, can't be knocked off or tricked, Blue Orb conventions; its description is about unleashing the full potential of a certain Pokémon). The rune is received **when the player catches Deoxys**; it is not the story Meteorite, which ends up with Prof. Cozmo, and the Meteorite's old forme-changing use is **removed**. Theta **shifts into the existing Attack/Defense/Speed formes** and rests as Theta; losing the ability → **Theta**. Claude's details: Theta uses Normal Forme's stats/sprites and the rune the Meteorite's icon until the user sends their own; switching out and fainting also go back to Theta, the end of battle to Normal; moves called by another move change nothing (as Stance Change). KNOWLEDGE "Theta Deoxys and Cosmic Reversion". User, 2026-12-23 (sprites): Theta's markings are on the resting Theta Forme only (its own front, back and icon, drawn by the user in the battle sprite editor); the Attack, Defense and Speed Formes it shifts into keep their standard pictures. User, 2026-12-23 (later): Theta's markings on the shifted formes too, after a preview (drafts generated from their Theta drawing, polished by the user in the editor); wired in as new species, Theta-Attack/-Defense/-Speed (the standard formes' stats, Cosmic Reversion, their own pictures and palettes), so the standard formes are vanilla again (Pressure, no form changes). |
| G6-d | Dunsparce | User, 2026-12-15: Hyper Drill added to Dunsparce's level-up list at Lv26 (between Roost 25 and Glare 28) through movepools.json, so Dudunsparce can evolve. The apply also wrote Flygon's abilities from the page (Sand Force / Sand Veil / Sand Stream), an edit that was waiting. |

| G7-a | Lisia's introduction | User, 2026-12-21: recreate ORAS's Slateport scene (the crowd at the Contest Hall, Lisia's show, she notices the player) in Slateport, with the dialogue researched from Serebii and other online sources; at the end she gives TM Dazzling Gleam. User, 2026-12-21 (after the first playtest): the show is a fan meet-up outside the POKéMON FAN CLUB with a camera crew interviewing her, and the walk there is part of the scene. Claude's choices, open to change: the trigger is ORAS's (leaving by the north exit after the Devon Parts are delivered, also on old saves past that point); the TM replaces the Contest Pass and Pokéblock Kit; Lisia leaves after the show (fade) and the hall scenes are left out; music MUS_CONTEST during the show. User, 2026-12-21: playtested the Fan Club version, "the walk feels fine, lock it in". |
| G7-b | Lisia as a contest opponent | User, 2026-12-21: Lisia enters Master Rank contests with "the best meta moveset for Altaria" in Beauty. Built as `CONTEST_OPPONENT_LISIA` (Master Rank, Beauty pool only, any time, not only postgame): Altaria "ALI" with Sunny Day, Flamethrower, Dazzling Gleam, Round; conditions Beauty 255, Cute 220, Cool 180, sheen 255 (the highest in the Master Beauty pool). Sources: ORAS's set (Dazzling Gleam, Round, Mist, Draco Meteor; Serebii contest opponents) and Smogon's RSE contest guide (Sunny Day + Fire combo for Beauty); the moves were checked against Jade's contest data: Fire Blast left out (combo adds only its 1-heart base), Draco Meteor left out (Altaria can't learn it in Jade). `trainerGfxId` widened to u16 for her sprite (contestant struct 60 -> 64 bytes; link contests with unmodified games won't match). Claude's choices, open to change: Beauty only, available before the postgame, the condition values. |
| ART-1 | Lisia's and Zinnia's overworld sprites | User, 2026-12-21: the user's AI-generated sheets, cleaned by `jade/art/drafts/ow_sprites/ow_fix.py` (watermark removed, real 16x32 grid sampled, hand fixes in `fixes.py`). Both wear crop tops (the bare midriff stays). Walk frames reuse the stand frame 1px lower; side steps overlap the legs as one block, only the feet split, the front leg planted at full height (no tiny lifted front foot). In the game as `OBJ_EVENT_GFX_LISIA` (replaces the Lass recolour) and `OBJ_EVENT_GFX_ZINNIA`. |

## Open questions

| ID | Question |
|---|---|
| Q1 | Fairy upgrade → answered, then **superseded by D6**: ORAS learnsets carry Gen 6's Fairy moves |
| Q2 | Nuzlocke rules → **answered** (see goal 5b and Decisions Q-a to P-2) |
| Q3 | Overworld encounters → **answered**: visible only (done) |

## Later ideas (parked)

- Distribute as a .bps patch (never the ROM).
- Upstream updates: merge newer expansion tags (`git fetch upstream --tags`) into `main`.
