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

### 2. Physical/special split and trainer move re-evaluation (paused after batch 1, G2-b)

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
- Teams: the user sends Showdown pastes per trainer per tier, inserted with `jade.py apply`.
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

### 6. Movepool changes (todo)

- Level-up: `src/data/pokemon/level_up_learnsets/gen_6.h` (ORAS learnsets are active, D6).
- TM/tutor compatibility: `src/data/pokemon/all_learnables.json` → generated `teachable_learnsets.h`.
- Egg moves: `src/data/pokemon/egg_moves.h`.
- Fairy moves: ORAS learnsets bring Gen 6's Fairy attacks. The Emerald Fairy pass (Q1) is retired.
  Possible follow-up: Fairy TMs (Dazzling Gleam, Play Rough…), since Emerald's TM list has none.
- Verify with `jade.py learnset <species> --level N`.

### 7. Custom trainers with custom sprites and teams (todo)

- Team: a new `=== TRAINER_X ===` block in `trainers.party` (`jade.py apply` once the block exists).
- Sprite: 64x64 indexed PNG, 16 colours, slot 0 = transparent, added as a new trainer pic
  (`docs/tutorials/how_to_trainer_front_pic.md`, back pic: `how_to_trainer_back_pic.md`).
- Overworld sprite: an object-event graphic (16x32 or 32x32 frames) if the trainer appears on a map.
- Placement: an object event in Porymap, trainer type set, script `trainerbattle_single` with intro/defeat text.
- The user supplies sprite art (or picks an existing class), name, class, team, map location and lines.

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
- Later polish: per-species behaviours (flee/approach) via `.overworldEncounterBehavior`.
- VRAM: followers and many visible spawns share sprite memory. `OW_GFX_COMPRESS` is `OGC_FAST`,
  which the docs recommend for this.

### 10. Side stories (the rogue Zorua arc: part 1 built 2026-12-09, awaiting a playtest; part 2 to be written)

Resources (measured 2026-12-09, before part 1 took one var and one flag): 22 free story vars (`VAR_UNUSED_0x…`, one stage counter per arc), 205 free
general flags (shared with placed items and statics), 70 more system flags and 52 daily ones, temporary
flags/vars per map, 384 B left in SaveBlock3, 15.6 MiB of free ROM, an overworld sprite for every species.
The var count is the practical cap: about 22 elaborate arcs, more if small ones share a var.

**Rogue Zorua, part 1 (decision G10-a):** Oldale to Petalburg Woods. Later encounters lead to its capture at
the Victory Road entrance (to be written).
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

## Decisions

| ID | Question | Decision (2026-12-07) |
|---|---|---|
| D1 | Battle mechanics | Modern move data, Fairy type included (expansion defaults kept) |
| D2 | Species pool | Gen 1–3 plus later evolutions/pre-evolutions of those lines |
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
| G5-h | Options menu | The rules aren't rows: A on a grey row opens a dialogue box (Nuzlocke: the rules, one per page; difficulty: its description) (user, 2026-12-08; replaces listing the rules as rows). |
| G5-f | Settings screen | The vanilla tier is called "Normal". Difficulty and Nuzlocke rows both shown from goal 5 on; Nuzlocke has no effect until 5b (user, 2026-12-07). |
| G2-b | Goal 2 timing | Batch 2 onwards waits until all mechanics are in place (user, 2026-12-07). |
| G2-a | Trainer move fixes (goal 2) | Use the move closest to vanilla damage, even a Gen 4+ move the player can't teach in this game (Charge Beam, Shadow Claw, Giga Impact). |
| D7 | Sound at anim speed x2–x8 | Music at normal speed; battle sound effects muted while a sped-up animation plays, unmuted after |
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
| N-8 | The park entrance | A gate, instead of walking off Littleroot's west edge (user, 2026-12-08). Changed after the playtest (user, 2026-12-09): the placeholder hut and its gatehouse map looked bad, so the gate is now an open-sided gate building with no inside map. It sits in Littleroot's bottom-left corner (x 0–2, y 15–18); the player walks left into its open right side and comes out of the same gate in the park, with one warp each way. The attendant stands in the park beside the gate. The user restyles or moves it in Porymap ([PARK_MAP.md](PARK_MAP.md)). A walkable pond with water Pokémon in the park is a later cycle (user, 2026-12-09). |
| N-9 | Which park Pokémon appear, and when | Any species of the park list, appearing while the player is in the park, with no need to leave and come back; more than 12 species must be possible (user, 2026-12-08). Claude's details: the expansion's overworld encounters, on tall grass, up to 4 at once, the oldest replaced every 4 seconds, all wandering calmly. |
| S-1 | Shiny odds | 1 in 2,048 for every new Pokémon of the player's (wild, gift, egg) instead of 1 in 8,192 (user, 2026-12-08). Claude's detail: done with extra rolls, so the shiny threshold itself and the shininess of existing and trainers' Pokémon don't change. |
| S-2 | How long a shiny overworld Pokémon stays | Never despawns while the player is on its map, stays through a save, is gone after its battle (run or knocked out) and when the player leaves the map (user, 2026-12-08). Claude's details: an NPC walking into it is blocked; if every overworld Pokémon out is a shiny and an object slot or sprite palette must be freed, the oldest shiny still goes (a missing NPC could block the story); park shinies take turns like the other park entries. |
| S-3 | Shiny spawn effect | A sparkle and the shiny sound when a shiny appears (user, 2026-12-08). |
| G3-a | Where the ~97 missing families go | The user assigns each one personally with a local drag-and-drop page on a Hoenn map that also shows where each Pokémon can already be caught (user, 2026-12-08). Built as `jade.py placer`. |
| G3-b | Legendaries and mythicals | Open the Mystery Gift islands (Faraway, Birth, Navel Rock, Southern Island) by making their tickets obtainable in-game. The user places static encounters one by one in the same tool (user, 2026-12-08). |
| G3-c | Evolution items Emerald lacks | Both: found in the world (item balls, hidden items) and sold in a shop (user, 2026-12-08). Shops and item placement: see G3-i. |
| G3-d | Extras | All four: place the regional forms needed for Obstagoon, Perrserker, Cursola, Sirfetch'd, Mr. Rime and Clodsire; all starters in one save (the unpicked Hoenn and Johto ones later, e.g. post-game gifts); both fossils and both Latis; Girafarig learns Twin Beam for Farigiraf (user, 2026-12-08). |
| G3-e | More room in encounter tables | Keep the slots and their rates as they are, and switch on time-of-day tables instead (user, 2026-12-08). `OW_TIME_OF_DAY_ENCOUNTERS` is TRUE. A map's plain table is the morning table, and the game also uses it for any time and method without a table of its own, so untouched maps play as before. The placement page has Morning / Day / Evening / Night tabs. A new day, evening or night table follows the morning table as it currently is, the user's morning changes included, and only the slots changed in that time's tab differ (user, 2026-12-08). Hours: Gen 6 (`OW_TIMES_OF_DAY` = GEN_6, user, 2026-12-08, for a longer evening): morning 4–11, day 11–18, evening 18–21, night 21–4. The day/night tint and time-based evolutions follow the same hours. |
| G3-f | New Mauville's generator | A Lv36 Magnezone feeding on the generator stands at tile 30,5 of New Mauville Inside, shown with its own overworld sprite. Stepping on the switch (33,6) starts the battle; the generator stops only once Magnezone is beaten or caught, and the battle can't be fled (user, 2026-12-08). Talking to it starts the same battle; after that the switch works as in vanilla. Built: `FLAG_JADE_NO_RUNNING` is `WE_FLAG_NO_RUNNING` (blocks Run, Roar, Whirlwind) and Project Jade also refuses Poké Doll and Fluffy Tail under it; `FLAG_HIDE_NEW_MAUVILLE_MAGNEZONE` hides it, and saves with the generator already off never see it. Statics follow the Nuzlocke chart as usual. Test: `test/jade_new_mauville.c`. |
| G3-g | Route 113's lost Cubone | A Lv24 Cubone stands at tile 53,4 of Route 113, shown with its own overworld sprite. Not a battle: talking to it asks whether to take it along (YES/NO; NO leaves it there to ask again). It has 31 Attack and 31 Defense IVs (the rest random) and knows Power-Up Punch, Rage, Bonemerang and Focus Energy. Power-Up Punch is not legal for Cubone; the user chose it anyway (user, 2026-12-09). As a gift it uses up Route 113's Nuzlocke area if still open (P-2). `FLAG_HIDE_ROUTE113_CUBONE` hides it once taken. Test: `test/jade_route113_cubone.c`. |
| G3-h | Placed static encounters (to build in the apply step) | Rules (user, 2026-12-09): every static the user placed is a special encounter shown with its own overworld sprite. Placed legendaries and mythicals appear only after the Elite Four (`FLAG_SYS_GAME_CLEAR`), except Kanto Articuno, Zapdos and Moltres, which are there from the start; placed non-legendary statics are there from the start. The vanilla legendaries are unchanged (Regis as vanilla, Kyogre/Groudon/Rayquaza story). Running away leaves it there; one that is knocked out comes back after the player next beats the Elite Four, like Emerald's Groudon/Kyogre/Rayquaza; a caught one is gone. A "special move" replaces its fourth move (it keeps its three newest level-up moves) and legality is ignored, per the notes in placements.json: Articuno Calm Mind, Zapdos Hurricane, Moltres Eruption, Entei Thunder Fang, Raikou Charge Beam, Suicune Life Dew, Mewtwo Psystrike, Celebi Geomancy (stays Lv24 on purpose), Togekiss Mystical Fire with Serene Grace and its sprite facing right. Mauville City Porygon (Lv5, tile 4,13): it escaped the Game Corner and is seeking refuge, so it is a YES/NO gift like the Route 113 Cubone, not a battle; it knows Conversion, Reflect Type, Revelation Dance and Tackle and has Adaptability (not a Porygon ability). Only this Porygon gets it: the species data stays as it is. Built as ability slot 3 (`JADE_SPECIAL_ABILITY_NUM`; the box's `abilityNum` has 2 bits and vanilla uses 0–2), which `GetAbilityBySpecies` maps to a per-evolution-line table (`src/data/jade_special_abilities.h`), so only a Pokémon created with slot 3 has it, and it stays through evolution. No save layout change. Ability Patch and the Day Care don't pass it on. |
| G3-i | Tickets, shops, found items, Treecko | Tickets (user, 2026-12-09), each after the Elite Four and opening its Lilycove ferry route: Eon Ticket from Dad in the post-game S.S. Ticket scene at home (Southern Island, the Lati not seen on TV); Old Sea Map from Mr. Briney, wherever he is moored (Faraway Island, Mew); Aurora Ticket from the Mossdeep Space Center 2F scientist (Birth Island, Deoxys); Mystic Ticket from the Mt. Pyre summit old lady (Navel Rock, Lugia and Ho-Oh). Saves already past Dad's scene don't get the Eon Ticket. Scripts: `data/scripts/jade_tickets.inc`; test: `test/jade_tickets.c`. Shops, always open (user, 2026-12-09): Slateport market's TM stall (11,47) also sells Galarica Cuff, Galarica Wreath, Peat Block, Deep Sea Scale, Deep Sea Tooth, Dragon Scale, Upgrade, Razor Claw and Razor Fang; the Lilycove Department Store 3F left clerk also sells all ten evolution stones, Electirizer, Magmarizer, Dubious Disc, Protector and Reaper Cloth. Found items: the placer gets an item mode, and the user places item balls and hidden items. Treecko: the user placed it (Route 120 grass). The user will add more statics, story and items of their own later, so those aren't flagged as missing. |
| G3-j | Evolution items in the world | User, 2026-12-09: Claude places them; at least 2 of each of the 30, existing vanilla finds count, none hidden, almost all before gym 6, each a reward (dead ends, behind trainers or HM obstacles, not by an entrance), nothing vanilla removed or moved. NPC gifts come on top of the NPC's usual reward, never instead of it, and no gym leader gives one except Wattson after TM Thunderbolt. Gifts: Trick House Master Linking Cord after puzzle 1, King's Rock after puzzle 2, Dubious Disc after puzzle 3 ("the most eccentric"); Mr. Stone the Upgrade on a visit after the Exp. Share; Steven Metal Coat (after TM Steel Wing); Capt. Stern Deep Sea Tooth (Oceanic Museum); Day Care Man Oval Stone; Pretty Petal Wailmer Pail girl Sun Stone; Wally's aunt (Wanda's house) Dawn Stone; Prof. Cozmo Moon Stone (after TM Return); Wattson Electirizer; Weather Institute scientist Ice Stone (after Castform). Prism Scale's second copy is kept for a side quest the user writes later. Item balls: see placements.json (note "evolution item"); the user moves them in the placer as they like. |
| G10-a | Rogue Zorua arc, part 1 | The user's plot (2026-12-09), steps and rules under goal 10: a Zorua posing as Mew takes the player's TM case on Route 102, shows up after Scott in Petalburg and at the Woods' west entrance (20,34), waits at 38,35, turns into Zorua when talked to, battles (no catch, no run, HP floor 10% then flees) and returns the case and anything it stole with Thief. Lv8, max IVs, Naughty, Thief at first. The only Zorua in the region; caught for sure at the Victory Road entrance later. Nuzlocke: chase battles don't use the area's encounter, faints still kill. Woods scene from the west door only (user, 2026-12-09). Built 2026-12-09; a wild Pokémon can't steal with Thief in this engine, so there is nothing to give back besides the case. |
| N-10 | What a park Pokémon keeps | Its nature, IVs and shininess, as they were when it died or when the run was lost, so resources spent on them (mints, Hyper Training, IV items) aren't wasted. Every catch goes to the park, dead or alive (confirms Q-a). Still a fresh Lv5 with its natural moves (user, 2026-12-08). Claude's details: a hyper-trained stat counts as 31; the species stays as caught; old saves are converted and their entries get random stats. |


## Open questions

| ID | Question |
|---|---|
| Q1 | Fairy upgrade → answered, then **superseded by D6**: ORAS learnsets carry Gen 6's Fairy moves |
| Q2 | Nuzlocke rules → **answered** (see goal 5b and Decisions Q-a to P-2) |
| Q3 | Overworld encounters → **answered**: visible only (done) |

## Later ideas (parked)

- Distribute as a .bps patch (never the ROM).
- Upstream updates: merge newer expansion tags (`git fetch upstream --tags`) into `main`.
