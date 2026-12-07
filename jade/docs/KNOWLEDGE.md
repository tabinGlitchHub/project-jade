# ROM hacking knowledge base (pokeemerald-expansion 1.18.0)

A working reference for this project. Paths are relative to the repo root (project-jade/).
Facts here were checked against the 1.18.0 source. Recheck them after upstream merges.

## 1. How this kind of hack works

There are three ways to mod a GBA Pokémon game:

| Approach | What it is | Why not / why |
|---|---|---|
| Binary hacking | Hex-edit the .gba with tools like HMA / AdvanceMap, repoint data into free space | Fast for tiny edits. Engine changes (the split, difficulty tiers, animation speed) mean hand-written ARM assembly. Fragile, no history. |
| **Decompilation (pret/pokeemerald)** | The game rebuilt from C source that compiles back to the same ROM | Every system is editable C/data, with git history and diffs |
| **pokeemerald-expansion** (RHH) | pret's decomp plus a modern battle engine, Gen 1–9 data, trainer-difficulty support, a test suite and many config switches | **This project.** It already covers most of the six goals as config or data. |

The ROM is a build output (`make` → `pokeemerald.gba`). The user's original ROM is the
legal reference copy. A finished hack is shared as a **patch** (.bps) applied to a clean
ROM, never as a ROM.

## 2. Toolchain and build

- `arm-none-eabi-gcc` 13 (Ubuntu package) compiles the C. Host `gcc` builds helper tools in
  `tools/` (gbagfx for graphics, mid2agb/wav2agb for audio, mapjson for maps, trainerproc for
  `.party`, preproc for text strings, scaninc for dependencies).
- `make` (via `jade.py build`) runs: generated data (maps JSON → `.inc`, `.party` → C,
  learnsets JSON → `teachable_learnsets.h`), then compile, link, fix the header.
- Modes: default (`build/emerald`), `DEBUG=1` (-Og -g, `build/emerald-debug`),
  `RELEASE=1` (LTO, NDEBUG, debug menus off, `build/emerald-release`), `make check` (test ROM).
- `DINFO=1` adds `-g` only (no code change). `jade.py dump` needs it.
- The expansion also builds FireRed/LeafGreen (`make firered`). We only build Emerald.

## 3. Where things live

| Thing | File(s) | Notes |
|---|---|---|
| Config switches | `include/config/*.h` | Read these first. `GEN_LATEST` = `GEN_9`. |
| Species data (stats, types, abilities, sprites…) | `src/data/pokemon/species_info/gen_N_families.h` | Many values are `P_UPDATED_* >= GEN_x ? new : old` |
| Which species exist | `include/config/species_enabled.h` (`P_GEN_N_POKEMON`, form toggles) | Turning gens off cuts ROM size and build time |
| Level-up learnsets | `src/data/pokemon/level_up_learnsets/gen_N.h` | Which set is used: `P_LVL_UP_LEARNSETS` |
| TM/tutor compatibility | `src/data/pokemon/all_learnables.json` → generated `teachable_learnsets.h` | Keys are species without `SPECIES_` |
| Egg moves | `src/data/pokemon/egg_moves.h` | |
| TM list (which move is TM01…) | `include/constants/tms_hms.h` (`FOREACH_TM`) | |
| Move data | `src/data/moves_info.h` (`gMovesInfo`) | `.category` = physical/special/status |
| Move constants | `include/constants/moves.h` (`enum Move`) | |
| Item data | `src/data/items.h` (`gItemsInfo`) | `.importance = 1` = not consumed |
| Trainers | `src/data/trainers.party` | Showdown-style text, `Difficulty:` per variant |
| Trainer AI flags | `include/constants/battle_ai.h` | Set per trainer with the `AI:` line |
| Wild encounters | `src/data/wild_encounters.json` | Also editable in Porymap |
| Maps, events, warps | `data/maps/<Map>/map.json` + `scripts.inc` | Use Porymap |
| Event scripts | `data/maps/*/scripts.inc`, `data/scripts/*.inc` | Macro-assembly script language |
| Text | `data/text/*.inc`, `src/strings.c`, `src/battle_message.c` | |
| Flags / vars | `include/constants/flags.h`, `vars.h` | 375 `FLAG_UNUSED_0x…` and 23 `VAR_UNUSED_0x…` free in 1.18.0 |
| New game init | `src/new_game.c` (`NewGameInitData`) | Sets the default difficulty |
| Options menu | `src/option_menu.c` | |
| Difficulty lookup | `src/difficulty.c`, `include/constants/difficulty.h` | |
| Battle engine | `src/battle_*.c`, `data/battle_scripts_*.s` | |
| Battle animations | `src/battle_anim*.c`, `data/battle_anim_scripts.s` | |
| Main loop / sound | `src/main.c` (`VBlankIntr` → `m4aSoundMain`) | Music is serviced in VBlank |
| Save layout | `include/global.h` (`SaveBlock1`, `SaveBlock2`) | Changing it breaks existing saves |

## 4. Key mechanics for our goals

### Physical/special split
- Gen 1–3: the move's **type** sets the category. Physical types: Normal, Fighting, Flying, Poison,
  Ground, Rock, Bug, Ghost, Steel. Special types: Fire, Water, Grass, Electric, Psychic, Ice, Dragon, Dark.
- Gen 4+: each move has its own category (`.category` in `gMovesInfo`).
- `B_PHYSICAL_SPECIAL_SPLIT` picks the rule. It is `GEN_LATEST` (split on) by default.
- Moves that change category under the split include the elemental punches, Shadow Ball,
  Crunch and Hidden Power. `jade.py pss-audit` lists every case in the trainer data.

### Trainer difficulty
- `trainers.party` is compiled into `gTrainers[DIFFICULTY_COUNT][TRAINERS_COUNT]`.
- `GetTrainerDifficultyLevel(id)` returns the current difficulty if that trainer has a block for it,
  otherwise Normal. So harder tiers only define trainers that differ.
- `B_VAR_DIFFICULTY` must be set to a free var for this to work at all (0 = always Normal).
  Scripts change it with `Script_SetDifficulty`.

### Default trainer movesets
A `.party` mon without `- Move` lines gets the last four distinct level-up moves at or below its
level (`GiveBoxMonInitialMoveset`). 1389 of the 1825 vanilla trainer mons work this way, so
changing a species' level-up learnset also changes those trainers' moves.

**The expansion defaults to Gen 9 (Scarlet/Violet) level-up learnsets** (`P_LVL_UP_LEARNSETS GEN_LATEST`).
`GEN_3` selects the original Ruby/Sapphire/Emerald learnsets. Other values select Yellow,
Crystal, HGSS, B2W2, ORAS, USUM or the Gen 8 mix. Species that didn't exist in the chosen gen use
their first appearance.

### Text and battle pacing
- `include/config/text.h`: `TEXT_SPEED_INSTANT` (forces it), per-speed modifiers, `FLAG_TEXT_SPEED_INSTANT`.
- `include/config/battle.h`: `B_WAIT_TIME_MULTIPLIER` (16 = vanilla pause length), `B_FAST_HP_DRAIN`,
  `B_FAST_EXP_GROW`, `B_FAST_INTRO_PKMN_TEXT`, `B_FAST_INTRO_NO_SLIDE`.
- Battle frame: `BattleMainCB2` runs `AnimateSprites`, `BuildOamBuffer`, `RunTextPrinters`,
  `UpdatePaletteFade` and `RunTasks` once per frame. Running the logic parts several times per frame
  speeds the game up while music (VBlank) stays at normal speed.

### TMs
- `I_REUSABLE_TMS` (`include/config/item.h`) makes every TM non-consumable. Single TMs can also be set
  with `.importance = 1` in `src/data/items.h`.

### Rules for harder tiers (existing switches)
- Level caps: `include/config/caps.h` (`B_EXP_CAP_TYPE` hard/soft, `B_LEVEL_CAP_TYPE` flag list or var, `B_RARE_CANDY_CAP`).
- No bag in trainer battles: `B_VAR_NO_BAG_USE` (1 = trainer battles, 2 = all battles).
- No whiteout: `B_FLAG_NO_WHITEOUT`. Sleep clause: `B_FLAG_SLEEP_CLAUSE` / `B_SLEEP_CLAUSE`.
- EXP: `B_EXP_CATCH`, `B_SCALED_EXP`, `I_EXP_SHARE_FLAG`.
- AI quality: per-trainer `AI:` flags, e.g. `Check Bad Move / Try To Faint / Check Viability /
  Smart Switching / Omniscient`.
- There is no Nuzlocke mode in the expansion. That needs new code.

## 5. Testing

- `make check` builds a test ROM and runs it headless in mGBA (`tools/mgba-rom-test-hydra`), in parallel.
  Battle tests sit in `test/battle/**`, using macros such as `SINGLE_BATTLE_TEST("...")` with
  `GIVEN { PLAYER(SPECIES_X) ...; OPPONENT(...) } WHEN { TURN { MOVE(player, MOVE_Y); } } SCENE { ... } THEN { ... }`.
- Debug builds have an overworld debug menu (hold R, press Start) for flags, vars, giving Pokémon,
  warping, and a battle debug menu (Select). Both are off in `RELEASE=1`.
- Manual testing: mGBA (`C:\Program Files\mGBA\mGBA.exe out\project-jade.gba`). Keep test saves in `out/saves/`.

## 6. Pitfalls

- **Save compatibility**: adding fields to SaveBlock1/2, or changing their order, invalidates old
  saves. Use free flags/vars instead where possible.
- **Flags/vars**: only use ones marked `UNUSED`. Many vanilla flags are set by scripts in places you
  wouldn't expect.
- **ROM size**: 32 MB maximum. The expansion with all gens enabled is large. Check with
  `--print-memory-usage` in the link step output.
- **EWRAM/IWRAM**: 256 KB / 32 KB. New global state goes in EWRAM. IWRAM is nearly full.
- **Line endings**: the build tools need LF. `core.autocrlf=false` is set in the repo.
- **Generated files** (git-ignored): `teachable_learnsets.h`, `*.inc` from maps, `trainers.h` from
  `.party`. Edit the sources, not the generated output.
- **Showdown pastes** default to Lv100 and may include Tera Type or bracketed Hidden Power. `jade.py validate` catches these.
- **Upstream merges**: remote `upstream` = rh-hideout. `git fetch upstream --tags`, then merge the newer
  `expansion/x.y.z` tag into `main`. Merging is the main way to get engine bug fixes.

## 7. External references

- Expansion docs and tutorials: `docs/` in the repo (mdBook). Changelogs: `docs/changelogs/`.
- Expansion wiki and Discord: RH Hideout (rh-hideout on GitHub).
- pret decomp docs: github.com/pret/pokeemerald/wiki.
- Porymap manual: huderlem.github.io/porymap.
- Showdown team format: github.com/smogon/pokemon-showdown/blob/master/sim/TEAMS.md.
