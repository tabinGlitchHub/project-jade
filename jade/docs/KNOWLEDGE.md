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
| Wild encounters | `src/data/wild_encounters.json` | **Generated**: `jade.py placements apply` writes it from the vanilla file (tag `expansion/1.18.0`) plus `jade/input/placements.json`, so don't edit it by hand or in Porymap's Wild tab. Change placements with `jade.py placer` (local drag-and-drop page), then apply and build. The same step writes the placed statics (`data/scripts/jade_statics.inc`, map objects, flags; G3-h) and the placed item balls and hidden items (map.json objects and bg_events, `FLAG_JADE_ITEM_<n>`; G3-i). Availability of the whole pool: `jade.py avail` (goal 3). Time-of-day tables are on (G3-e): an entry whose `base_label` ends in `_Day`, `_Evening` or `_Night` is that time's table; the plain one is morning and the fallback (`include/config/overworld.h`) |
| Overworld wild encounters | `src/wild_encounter_ow.c`, `include/config/wild_encounter.h` (`WE_OWE_*`) | Every wild Pokémon on land and water is a visible spawn (goal 9). Shinies sparkle and don't despawn on their map (S-2, S-3); forced removals use `GetOWESlotToForceRemove`. Park hooks: `JadePark_` |
| Shiny odds | `ComputePlayerShinyOdds` (pokemon.c), `P_JADE_SHINY_EXTRA_ROLLS` (`include/config/pokemon.h`) | 1 in 2,048 for the player's new Pokémon (S-1). Don't change `SHINY_ODDS`: it is the threshold every existing Pokémon's shininess is judged by |
| Maps, events, warps | `data/maps/<Map>/map.json` + `scripts.inc` | Use Porymap |
| Event scripts | `data/maps/*/scripts.inc`, `data/scripts/*.inc` | Macro-assembly script language |
| Text | `data/text/*.inc`, `src/strings.c`, `src/battle_message.c` | |
| Flags / vars | `include/constants/flags.h`, `vars.h` | 375 `FLAG_UNUSED_0x…` and 23 `VAR_UNUSED_0x…` free in 1.18.0; Project Jade uses 0x20–0x24 by hand (`FLAG_JADE_*`, `FLAG_HIDE_NEW_MAUVILLE_MAGNEZONE`, `FLAG_HIDE_ROUTE113_CUBONE`); from 0x25 up, `placements apply` renames free flags to `FLAG_JADE_STATIC_<n>_HIDE`/`_CAUGHT` (ids in `jade/data/static_registry.json`). The event tickets reuse vanilla `FLAG_RECEIVED_*` and `FLAG_ENABLE_SHIP_*` (G3-i). The evolution item gifts (`data/scripts/jade_gifts.inc`, G3-j) use `FLAG_JADE_GIFT_*` at 0x2A0–0x2AB; a gift is a `jade_gift` macro line that the NPC's script `call`s, and `jade.py avail` reads those lines as item sources. Side stories (goal 10) take one story var each and name their flags by hand: the rogue Zorua uses `VAR_JADE_ROGUE_ZORUA` (0x4083) and `FLAG_JADE_CHASE_BATTLE` (0x4D, also `WE_FLAG_NO_CATCHING`); a renamed flag is no longer `FLAG_UNUSED_…`, so `placements apply` won't hand it out |
| New game init | `src/new_game.c` (`NewGameInitData`) | Ends with `JadeRunSettings_ApplyPending()` (goal 5) |
| New-game settings screen | `src/jade_run_settings.c` | Difficulty + Nuzlocke; Birch's speech → this → `CB2_NewGame` |
| Options menu | `src/option_menu.c` | Scrolls (7 rows visible). Read-only grey rows: difficulty, Nuzlocke; A opens a dialogue box (text in `jade_run_settings.c`) |
| Difficulty lookup | `src/difficulty.c`, `include/constants/difficulty.h` | Tier rules: `src/jade_difficulty.c` |
| Nuzlocke rules | `src/jade_nuzlocke.c` | Goal 5b. Hooks: `BattleStartClearSetData` and `ReturnFromBattleToOverworld` (battle_main.c), `DoFaintedEffectsBlock` and `Cmd_trygivecaughtmonnick` (battle_script_commands.c), `BufferStringBattle` (battle_message.c), `GetBallThrowableState` and the Revive check (item_use.c), the `ScriptGive*` gifts, `LoadPlayerParty` |
| Losing a Nuzlocke run | `src/jade_nuzlocke.c`, `src/jade_run_settings.c` (`CB2_JadeRunLost`), `data/scripts/jade_nuzlocke.inc` (the next run's intro skip) | Hooks: `CB2_WhiteOut`, `CB2_NewGame`, `CB2_ContinueSavedGame` (overworld.c), start, middle and end of `NewGameInitData` (new_game.c) |
| Littleroot park | `src/jade_park.c`, `data/maps/LittlerootPark` (placeholder map, attendant inside), open-sided gate: Littleroot walk-in tile (2,18) ↔ park (15,6), gate blocks are `gTileset_Petalburg` metatiles 656–659 | Its Pokémon are the expansion's generated overworld encounters: park hooks in `wild_encounter_ow.c` (look for `JadePark_`) make them from the park list's records (species, nature, IVs, shininess) and start the park battle. Specials `JadePark_IsOpen`, `JadePark_ClearSpawns` (end of `data/specials.inc`). The battle is a Safari battle with a third action set, `SAFARI_ACTIONS_JADE_PARK` (`safari_zone.c`, `battle_safari.c`, `battle_controller_safari.c`, `battle_interface.c`, `battle_main.c`); `BattleSetup_StartJadeParkBattle` (battle_setup.c); Park Ball guaranteed in `ComputeBallData`. Starter slot fix in `CB2_GiveStarter`. Map how-to: [PARK_MAP.md](PARK_MAP.md) |
| Battle engine | `src/battle_*.c`, `data/battle_scripts_*.s` | |
| Battle animations | `src/battle_anim*.c`, `data/battle_anim_scripts.s` | |
| Main loop / sound | `src/main.c` (`VBlankIntr` → `m4aSoundMain`) | Music is serviced in VBlank |
| Save layout | `include/global.h` (`SaveBlock1`, `SaveBlock2`) | Changing it breaks existing saves |
| Spare save block | `include/global.h` `SaveBlock3` | Fields appended at its end load as 0 from older saves; 1624 B capacity (STATIC_ASSERT). Project Jade: Nuzlocke catch log and park list (6-byte `struct JadeParkMon` records, 100 each), used-area bits; 1240 B in all (`test/save.c`). Changing their layout needs a converter like `JadeNuzlocke_UpgradeSave` (marker `JADE_SAVE_MAGIC`). Expansion options that also use it (DexNav search levels, item description flags, Apricorn trees, Safari saving) must fit in what is left |
| Pokémon data bits | `include/pokemon.h` `struct PokemonSubstruct0` | Project Jade uses the 6 + 2 bits that were `unused_02` / `unused_0A` for `MON_DATA_JADE_CATCH_ID` (the Nuzlocke catch log index). Check them when merging upstream: an expansion update may claim those bits |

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
- Project Jade (goal 5): `B_VAR_DIFFICULTY` = `VAR_JADE_DIFFICULTY` (0x404E). The var stores the tier
  counted from Normal: **0 Normal, 1 Hard, 2 Radical, 3 Easy** (so old saves read as Normal). Always go
  through `Get/SetCurrentDifficultyLevel`. `DIFFICULTY_RADICAL` sits after Hard (and before the test-only
  `DIFFICULTY_TEST`).
- Tier rules (`src/jade_difficulty.c`): `CreateNPCTrainerParty` asks `JadeTier_GetTrainerBoost` and
  passes the boost in `TrainerGenerator.jadeBoostTier` (a former padding byte); `GenerateMonFromTrainerMon`
  applies the level, IVs and EVs. `CreateNPCTrainerPartyFromTrainer` (partners, upstream tests) never
  boosts. AI: `GetAiFlags` ORs in `JadeTier_GetExtraAiFlags`. Set style: `battle_main.c` where
  `battleStyle` is read. Bag: `IsAllowedToUseBag`. Cap: `GetCurrentLevelCap` → `JadeTier_GetLevelCap`
  (`B_EXP_CAP_TYPE EXP_CAP_HARD`, but the cap is 100 on Easy/Normal, which changes nothing).

### Default trainer movesets
A `.party` mon without `- Move` lines gets the last four distinct level-up moves at or below its
level (`GiveBoxMonInitialMoveset`), so a learnset change would also change its trainer's moves.
In vanilla 1389 of the 1825 trainer mons worked this way. **They were all written out explicitly
on 2026-12-07** (their Emerald `GEN_3` defaults, checked move for move), so Normal teams no longer
depend on `P_LVL_UP_LEARNSETS`. Give every new trainer mon its moves too.

**Level-up learnsets: ORAS** (`P_LVL_UP_LEARNSETS GEN_6`, D6), in
`src/data/pokemon/level_up_learnsets/gen_6.h`. The expansion default is Gen 9 (`GEN_LATEST`); other
values select Yellow, Crystal, RSE, HGSS, B2W2, USUM or the Gen 8 mix. Species that didn't exist in
the chosen gen use their first appearance (Kleavor, Annihilape… use their Gen 8/9 data).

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
Goal 5 uses the cap and the no-bag rule through `src/jade_difficulty.c`, per tier, not these global switches.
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
- Battle tests run as recorded battles (`BATTLE_TYPE_RECORDED`), headless, with animations skipped
  unless `FORCE_MOVE_ANIM(TRUE)`. Script tests: `RUN_OVERWORLD_SCRIPT(...)` (`test/bag.c`). `EXPECT_EQ`
  can't take a bit-field (cast to `u32`). `jade check --filter` takes a file path, not a folder with `/`.

### Quick in-game test (mGBA 0.10.5, `C:\Program Files\mGBA\mGBA.exe`)
- `jade play` launches `out/project-jade.gba` (mGBA loads the battery save `out/project-jade.sav`
  next to it). `--build` builds first, `--fresh` moves the save aside for a new game, `--state FILE`
  loads a save state. Set `MGBA=<path>` if mGBA lives elsewhere.
- Fastest battle check: `jade play --battle` (add `--build` to build first). It writes
  `out/project-jade-battle.gba`, a copy of the built ROM with `gJadeDevBootMode` set to 1 (address
  from the `.map`; `src/jade_dev.c`), which skips the copyright screen, intro and title, starts a new
  game in Route 101's tall grass and runs the **Jade battle test** script at once. It always starts a
  new game; its battery save is `out/project-jade-battle.sav`. `jade play --rogue` does the same with mode 2 (`out/project-jade-rogue.gba`): a new game at Oldale's west exit, set up just after the Pokédex with Petalburg's Wally visit done (`Debug_EventScript_JadeRogueTest`), to try the rogue Zorua scenes (G10-a).
- The same script by hand: title screen → **Select** (Quickstart: new game in the truck) →
  **R+Start** → Scripts → **Jade battle test**. The first run gives a Lv50 test party (Alakazam,
  Gyarados, Gardevoir with Psychic/Surf/Earthquake/Thunderbolt…), all 8 badges, 20 Ultra Balls,
  Instant text and Battle Scene x8; every run heals and starts a wild Snorlax battle
  (`data/scripts/debug.inc`).
- Obedience: `B_OBEDIENCE_MECHANICS GEN_LATEST` makes even the player's own Pokémon disobey when their
  **met level** is above the badge cap (10, +10 per badge, none with the 8th badge;
  `battle_util.c: GetAttackerObedienceForAction`). Any high-level gift or test Pokémon needs badges.
  Battle tests never show it: recorded battles always obey.
- Headless runs: `tools/mgba/mgba-rom-test -S 3 -R r0 -l15 ROM` (in the WSL clone) runs any ROM
  without a window until it calls `swi 0x3`; `DebugPrintf` lines come out as `GBA Debug:`. The
  boot-into-battle ROM plus temporary autoplay/trace code measured goal 1's speed-ups this way.
- Within one build: mGBA **Shift+F1** saves a state to slot 1, **F1** loads it. Save states hold all of
  RAM, so they break after a rebuild; battery saves survive rebuilds while the save layout is unchanged.
- mGBA 0.10.5 has no command-line scripting (Lua runs only from Tools > Scripting), so input can't be
  automated from `jade play`. Close an old mGBA window before testing a new build: mGBA does not
  reload a ROM that changed on disk.
- Quickstart and the debug menus exist only in non-release builds (`jade build`, not `--release`).
- Difficulty: a real new game shows the settings screen after Birch's speech. Quickstart and
  `--battle` skip it and play Normal. To switch tier in a running game: R+Start → Flags/Vars → set var
  `0x404E` to 0 Normal, 1 Hard, 2 Radical or 3 Easy (it applies to the next trainer battle).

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
