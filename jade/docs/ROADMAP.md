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
| `P_LVL_UP_LEARNSETS GEN_3` | `include/config/pokemon.h` | Emerald's own level-up learnsets again |
| `I_REUSABLE_TMS TRUE` | `include/config/item.h` | Every TM is a reusable key item |
| `OW_FOLLOWERS_ENABLED TRUE` | `include/config/overworld.h` | HGSS-style following Pokémon, with talk-to-follower messages |
| `WE_OW_ENCOUNTERS TRUE`, `WE_VANILLA_RANDOM FALSE` | `include/config/wild_encounter.h` | Visible wild Pokémon only: no random battles in grass, caves or surf water. Fishing, Rock Smash and Sweet Scent unchanged. |
| Fairy pass (`jade/tools/fairy_pass.py`) | `src/data/pokemon/level_up_learnsets/gen_3.h` | 28 Fairy attacks added to 18 Fairy-type learnsets, from their Gen 6–9 level-up sets |
| `T_SAVEBLOCK1_SIZE 15564` | `test/save.c` | The save-size guard test now checks our layout (smaller Pokédex arrays) |

PSS audits after these changes: `jade/reports/pss_audit_explicit_moves.md` (hand-picked movesets:
219 of 436 have a split-changed move, 119 use their weaker attack stat) and
`jade/reports/pss_audit_all.md` (all 1825 trainer mons: 907 flagged, 549 weaker-stat).

## Goals

### 1. Faster text and animations, music at normal speed (todo)

Music runs in the VBlank interrupt (`m4aSoundMain` in `src/main.c`), independent of game
logic. Anything we speed up in the game loop leaves the music alone, unlike emulator fast-forward.

| Piece | How | Where |
|---|---|---|
| Overworld/battle text | "Instant" text speed in Options (`OPTIONS_TEXT_SPEED_INSTANT` exists) | `include/config/text.h`, `src/option_menu.c` |
| Battle message pauses | `B_WAIT_TIME_MULTIPLIER` 16 → about 8 | `include/config/battle.h` |
| HP/EXP bars, intro | `B_FAST_HP_DRAIN`, `B_FAST_EXP_GROW` (already TRUE), `B_FAST_INTRO_NO_SLIDE` | `include/config/battle.h` |
| Move animations | New Options entry **Anim speed: x1 / x2 / x4 / x8** (D5). While a battle animation runs, step the anim script, tasks, sprite callbacks and palette fades N times per frame, and draw once. "Battle Scene: Off" stays as the full skip. | `src/battle_main.c` (`BattleMainCB2`), `src/battle_anim.c`, `src/option_menu.c` |

Risk: some animations use per-frame GPU/HBlank effects (scanline waves, palette blends). At x4/x8
some will skip visual frames. Each one with a hard dependency gets capped at a safe multiplier.
Save space (checked 2026-12-07): SaveBlock2's options word has `//u16 padding1:4` free next to
`optionsBattleSceneOff`. Anim speed needs 2 of those bits, so there's no save-layout change.
`optionsTextSpeed` is already 3 bits, so "Instant" (value 3) fits. The Options menu (`src/option_menu.c`,
`TextSpeed_ProcessInput` / `TextSpeed_DrawChoices`) only cycles Slow/Mid/Fast today, so it needs a
fourth choice drawn.

### 2. Physical/special split and trainer move re-evaluation (todo)

- The split is on: `B_PHYSICAL_SPECIAL_SPLIT GEN_LATEST`, with modern move data (D1).
- `jade.py pss-audit` lists every trainer Pokémon whose damaging moves are on its weaker attack stat
  or changed category under the split, including mons with default (level-up) movesets.
- Work order: gym leaders, Elite Four and Champion first, then rivals and evil-team admins, then
  route trainers. Changes go to the Normal team in `src/data/trainers.party`. The user signs off per batch.

### 3. More Pokémon available (todo)

- Pool (D2): all 386 Gen 1–3 species plus the 44 later relatives. Goal: every one obtainable.
- Encounter tables: `src/data/wild_encounters.json`, by hand or in Porymap's Wild Pokémon tab.
- Static gifts/encounters: `data/maps/<Map>/scripts.inc`.
- Gen 4+ evolution methods need items or places Emerald lacks (Electirizer, Magmarizer, Protector,
  Reaper Cloth, Dubious Disc, Razor Claw/Fang, Dusk/Dawn/Shiny Stone, Oval Stone, moss/ice rocks,
  magnetic field, "knows Ancient Power", Black Augurite, Peat Block…). Each must be placed or remapped.
- Tools: `jade.py where <species>` and `jade.py route <map>`.
- Deliverable: an availability sheet, species → where/how, checked against the pool.

### 4. TMs never run out (done, needs check)

- `I_REUSABLE_TMS TRUE`. To check in game: TMs show no quantity, and TM shop prices make sense
  for a one-time purchase.

### 5. Difficulty tiers: Easy, Medium (vanilla), Hard, Radical (todo)

Per-difficulty trainer teams exist: `Difficulty: Hard` blocks in `trainers.party`, selected through
`B_VAR_DIFFICULTY`. A trainer with no block for the current tier uses its Normal team.

Plan:
1. Add `DIFFICULTY_RADICAL` to `include/constants/difficulty.h`.
2. Fall back Radical → Hard → Normal (`GetTrainerDifficultyLevel` in `src/difficulty.c`).
3. Assign a free var to `B_VAR_DIFFICULTY`. A new-game menu after `NewGameInitData` sets the tier
   **once, locked for the run** (D4).
4. Rules per tier, mostly existing switches: level caps (`include/config/caps.h`), no bag in trainer
   battles (`B_VAR_NO_BAG_USE`), forced Set mode, stronger `AI:` flags per trainer.
5. Teams: the user sends Showdown pastes per trainer per tier, inserted with `jade.py apply`.

### 5b. Nuzlocke mode and lost runs (todo, design in jade/docs/design/NUZLOCKE.md)

A separate toggle that stacks with any tier, locked for the run (D3, D4). Rules (2026-12-07):
death on faint, first encounter per area, dupes clause, shiny exception, forced nicknames.
Losing a run sends **every Pokémon caught that run** (dead, alive or boxed) to a **park in Littleroot**,
as the species it was when caught. Starter, gifts, trades, eggs and fossils never go there (Q-a, Q-b).
The park holds only the last lost run. The next run may catch **one** of them, only if it is a
Nuzlocke run: a Safari-style battle with no player Pokémon, a Park Ball that always catches, and a fresh
Lv5 Pokémon with its natural moveset. Non-Nuzlocke runs see the park map, empty. Dead Pokémon are
released after the battle. After a lost run the player picks Nuzlocke on/off and the difficulty again.
The run then resets: name, gender, trainer ID, options and the park are kept; items, flags, Pokédex,
party and PC are reset; the game restarts at the truck. All rules agreed; ready to build after goal 5's
settings menu. Flowcharts: `jade/docs/flows/20-*`, `21-*`.

### 6. Movepool changes (todo)

- Level-up: `src/data/pokemon/level_up_learnsets/gen_3.h` now (the GEN_3 set is active).
- TM/tutor compatibility: `src/data/pokemon/all_learnables.json` → generated `teachable_learnsets.h`.
- Egg moves: `src/data/pokemon/egg_moves.h`.
- Fairy pass (D6/Q1): **done.** Every damaging Fairy move each Fairy line learns by level-up in Gen 6–9
  was added at its most recent level (28 moves, 18 learnsets). Togepi and Azurill learn none in any
  generation, and Togekiss only Fairy Wind, because modern Togekiss gets Dazzling Gleam by TM.
  Possible follow-up: Fairy TMs (Dazzling Gleam, Play Rough…), since Emerald's TM list has none.
- Verify with `jade.py learnset <species> --level N`.

### 7. Custom trainers with custom sprites and teams (todo)

- Team: a new `=== TRAINER_X ===` block in `trainers.party` (`jade.py apply` once the block exists).
- Sprite: 64x64 indexed PNG, 16 colours, slot 0 = transparent, added as a new trainer pic
  (`docs/tutorials/how_to_trainer_front_pic.md`, back pic: `how_to_trainer_back_pic.md`).
- Overworld sprite: an object-event graphic (16x32 or 32x32 frames) if the trainer appears on a map.
- Placement: an object event in Porymap, trainer type set, script `trainerbattle_single` with intro/defeat text.
- The user supplies sprite art (or picks an existing class), name, class, team, map location and lines.

### 8. Following Pokémon (highest priority) (done, needs check)

- `OW_FOLLOWERS_ENABLED TRUE`. The party lead follows the player, comes out of its own ball
  (`OW_FOLLOWERS_POKEBALLS`) and bobs while walking. Talking to it shows HGSS-style messages
  (`data/scripts/follower.inc`, `src/data/text/follower_messages.h`).
- In-game check: walking, surfing, biking, doors, ledges, cutscenes where NPCs walk into the follower,
  Weather Institute, Mt. Pyre summit, the Sootopolis cutscene.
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
- Later polish: per-species behaviours (flee/approach) via `.overworldEncounterBehavior`.
- VRAM: followers and many visible spawns share sprite memory. `OW_GFX_COMPRESS` is `OGC_FAST`,
  which the docs recommend for this.

## Decisions

| ID | Question | Decision (2026-12-07) |
|---|---|---|
| D1 | Battle mechanics | Modern move data, Fairy type included (expansion defaults kept) |
| D2 | Species pool | Gen 1–3 plus later evolutions/pre-evolutions of those lines |
| D3 | Nuzlocke | A standalone toggle that stacks with any difficulty tier, not a tier |
| D4 | Changing difficulty mid-game | No. Tier and Nuzlocke are fixed at new game. |
| D5 | Animation speed | Options entry: x1, x2, x4, x8 |
| D6 | Level-up learnsets | Emerald's (`GEN_3`) for now, "with fairy upgrade to normal moves" (see goal 6) |
| Q-a | Lost Nuzlocke run | All Pokémon caught that run go to the park, as caught, Lv5 with their natural moveset. A new Nuzlocke run may catch one, Safari-style, 100% ball. Empty park and the starter event with a park Pokémon in the party must work. |
| Q-b | What carries over | Keep name, gender, trainer ID, options; reset the rest incl. Pokédex; restart at the truck without Birch's speech; non-Nuzlocke whiteouts stay vanilla; park outside the area rule. Gifts and the starter never go to the park. |
| Q-c | Park outside Nuzlocke | Park Pokémon can only be caught in a Nuzlocke run after a lost Nuzlocke run. Non-Nuzlocke runs still see the park map, with no Pokémon. |
| Q-d | Park contents | Only the last lost run (each lost run replaces the park). |
| P-1 | Dead Pokémon | Released after the battle, with a message. |
| P-2 | Gift in a used-up area | Still given. A gift uses up its area if the area is still open. |

## Open questions

| ID | Question |
|---|---|
| Q1 | Fairy upgrade → **answered**: add all attacking Fairy moves for the Fairy lines (done) |
| Q2 | Nuzlocke rules → **answered** (see goal 5b and Decisions Q-a to P-2) |
| Q3 | Overworld encounters → **answered**: visible only (done) |

## Later ideas (parked)

- Distribute as a .bps patch (never the ROM).
- Upstream updates: merge newer expansion tags (`git fetch upstream --tags`) into `main`.
