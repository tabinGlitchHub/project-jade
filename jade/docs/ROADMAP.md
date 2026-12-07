# Project Jade roadmap

Base: pokeemerald-expansion 1.18.0, built from source. The user's clean Emerald ROM
(SHA1 `f3ae0881…d07b7`) is the legal reference copy. The expansion rebuilds the game
from the decompiled source.

Status keys: `todo`, `doing`, `done`, `blocked (decision)`.

## Phase 0: setup (done 2026-12-07)

- WSL2 Ubuntu 24.04 with arm-none-eabi-gcc 13.2, libpng, pkg-config, python3, gdb-multiarch
- Expansion 1.18.0 (full history) is the repo root, branch `main`, pushed to github.com/tabinGlitchHub/project-jade. Full build in about 2 minutes (22 cores).
  Unmodified build uses ROM 80.7% of 32 MB, EWRAM 86.5%, IWRAM 85.4%.
- `jade.py` toolkit: build, check, sync, dump, learnset, validate, pss-audit, apply, where, route
- Game data dump: 1571 species, 935 moves, 320 abilities, 874 items (all gens enabled)
- mGBA 0.10.5 installed. Porymap 6.3.1 in `external/porymap/`.
- First PSS audits:
  - `jade/reports/pss_audit_explicit_moves.md`: trainer mons with hand-picked moves (436).
    219 have a move whose category changed, 119 have damaging moves on the weaker stat.
    This covers all gym leaders, Elite Four, Champion and rivals.
  - `jade/reports/pss_audit_all_gen9_learnsets.md`: everything, including the 1389 mons with default
    moves. Those depend on D6, so redo this after D6 is decided.

## Goals

### 1. Faster text and animations, music at normal speed (todo)

Music runs in the VBlank interrupt (`m4aSoundMain` in `src/main.c`), independent of game
logic. Anything we speed up in the game loop leaves the music alone, unlike emulator fast-forward.

| Piece | How | Where |
|---|---|---|
| Overworld/battle text | Add "Instant" to the Options text-speed choices (the expansion has `OPTIONS_TEXT_SPEED_INSTANT`), or force it with `TEXT_SPEED_INSTANT` | `include/config/text.h`, `src/option_menu.c` |
| Battle message pauses | `B_WAIT_TIME_MULTIPLIER` 16 → about 8 | `include/config/battle.h` |
| HP/EXP bars, intro | `B_FAST_HP_DRAIN`, `B_FAST_EXP_GROW`, `B_FAST_INTRO_PKMN_TEXT` (already TRUE), `B_FAST_INTRO_NO_SLIDE` | `include/config/battle.h` |
| Move animations | New code: while a battle animation is active, run the anim script, tasks and sprite callbacks N times per frame and draw once. The "Battle Scene: Off" option stays as the full skip. | `src/battle_main.c` (`BattleMainCB2`), `src/battle_anim.c` |
| Overworld | Optional: faster walk/run, quicker map fades | later |

Risk: some animations use per-frame GPU/HBlank effects (scanline waves, palette blends).
Each move with one needs a visual check at 2x/3x. A config switch keeps 1x available.

### 2. Physical/special split and trainer move re-evaluation (todo)

- The split is already on: `B_PHYSICAL_SPECIAL_SPLIT GEN_LATEST`, and each move has its own `.category`.
- `jade.py pss-audit` lists every trainer Pokémon whose damaging moves are now on its weaker attack
  stat, or whose moves changed category under the split. It includes trainers with no moves listed,
  whose moves the game fills from level-up. It suggests same-side level-up moves.
- Work order: gym leaders, Elite Four and Champion first, then rivals and evil-team admins, then
  route trainers. Changes go to the Normal team in `src/data/trainers.party`. The user signs off per batch.

### 3. More Pokémon available (todo, blocked on decision D2)

- Encounter tables: `src/data/wild_encounters.json` (land/water/rock smash/fishing per map),
  editable by hand or in Porymap's Wild Pokémon tab.
- Static gifts/encounters: map scripts in `data/maps/<Map>/scripts.inc`.
- Tools: `jade.py where <species>` and `jade.py route <map>` before and after each change.
- Deliverable: an availability sheet, species → where/how, checked against the dex.

### 4. TMs never run out (todo, small)

- `I_REUSABLE_TMS TRUE` in `include/config/item.h`.
- Check after: TM prices in shops (one-time purchase makes sense), and that the bag shows no
  quantity for TMs.

### 5. Difficulty tiers: Easy, Medium (vanilla), Hard, Radical, Nuzlocke (todo, blocked on D3/D4)

The expansion already loads per-difficulty trainer teams: `Difficulty: Hard` blocks in `trainers.party`,
selected through `B_VAR_DIFFICULTY`. A trainer with no block for the current difficulty uses
its Normal team, so only changed trainers need writing.

Plan:
1. Add `DIFFICULTY_RADICAL` to `include/constants/difficulty.h`. Nuzlocke is a rule set, not
   a team set (see D3).
2. Make the lookup fall back Radical → Hard → Normal (`GetTrainerDifficultyLevel` in `src/difficulty.c`).
3. Assign a free var to `B_VAR_DIFFICULTY` and set it from a new-game menu (after `NewGameInitData`).
4. Rules per tier, mostly from existing switches:
   - Level caps: `include/config/caps.h` (`B_EXP_CAP_TYPE`, `B_LEVEL_CAP_TYPE`)
   - No items in trainer battles: `B_VAR_NO_BAG_USE`
   - Set mode, no switch prompt: `OPTIONS_BATTLE_STYLE`, forced
   - Smarter AI: `AI:` flags per trainer in `.party` (`include/constants/battle_ai.h`)
   - Nuzlocke (new code): fainted = unusable, one catch per area, dupes clause, nicknames prompt
5. Teams: the user sends Showdown pastes per trainer per tier, inserted with `jade.py apply`.

### 6. Movepool changes (todo)

- Level-up: `src/data/pokemon/level_up_learnsets/gen_N.h` (only the set chosen by `P_LVL_UP_LEARNSETS` is active).
- TM/tutor compatibility: `src/data/pokemon/all_learnables.json`. `teachable_learnsets.h` is regenerated at build.
- Egg moves: `src/data/pokemon/egg_moves.h`.
- Verify with `jade.py learnset <species> --level N`.

## Decisions (user's call)

| ID | Question | Recommendation | Status |
|---|---|---|---|
| D1 | Battle mechanics: modern (expansion default, Gen 9: Fairy type, 1.5x crits, new move powers, modern abilities) or Gen 3 with only the split changed? | Modern move data and engine, with Gen 3 crit/sleep/paralysis switches decided case by case. The split and modern move data were designed together. | open |
| D2 | Which Pokémon exist in the game: Gen 1–3 only (386), Gen 1–3 plus later evolutions/pre-evolutions of those lines (Gallade, Magnezone, Togekiss…), or all generations? | Gen 1–3 plus cross-gen evolutions. It stays Hoenn-flavoured and builds faster with a smaller ROM. | open |
| D3 | Nuzlocke: enforced by the game (fainted mons locked, one catch per route) or Hard teams plus a guide? Which team set does it use? | Enforced rules on top of Hard teams | open |
| D4 | Can the player change difficulty mid-game, or only at new game? | New game only, so Nuzlocke means something | open |
| D5 | Animation speed: one fixed speed (2x) or an Options entry (1x/2x/3x)? | Options entry | open |
| D6 | Level-up learnsets: Emerald's own (`P_LVL_UP_LEARNSETS GEN_3`) or Scarlet/Violet's (expansion default)? 1389 of 1825 trainer mons take their moves from these, and wild mons too. | `GEN_3`, then change movepools on purpose under goal 6. "Medium = as the game is now" needs it. | open |

## Later ideas (parked)

- Distribute as a .bps patch (never the ROM). Flips or the expansion's own tooling.
- Upstream updates: merge newer expansion tags (`git fetch upstream --tags`) into `main`.
