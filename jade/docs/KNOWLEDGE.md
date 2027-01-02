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
| Bag party panel (G21-a, G21-b) | `src/jade_bag_party.c`, hooks in `src/item_menu.c`, `src/item_use.c` | In the TM and Berries pockets the party's icons replace the bag picture and the item box: colour = can learn the highlighted TM and doesn't know it / the berry helps it (`IsBerryRelevant`, rules in flow 95), grey otherwise (eggs too). Grey = the icon's frames decompressed to RAM and remapped to one shared grey ramp (no grey copy per icon palette). The box tiles it clears (`TILE_STRIPES`, `TILE_DESC_TOP`, columns 0-4 rows 8-12) are `graphics/bag/menu.bin`'s: recheck if that file changes. Choosing a TM asks "Teach X to a POKéMON?" at once. Flow 95. |
| Start menu grid (G21-c) | `src/jade_start_menu.c`, `src/start_menu.c` (`OpenStartMenuGrid`, `HandleStartMenuInput`), graphics from `jade/tools/startmenu_mock.py export` | Full-screen grid on BG0 (scrolled 4 px), see-through by alpha blending with the cards in the OBJ window and the bars in WIN0/WIN1; solid in dark maps. BG tiles 0x001-0x17B, BG palettes 13-15 (14/15 reloaded on close). Anything that leaves the field from the menu must call `JadeStartMenu_Close` first (`RemoveExtraStartMenuWindows` does). Flow 95 §3. |
| Evolving by choice (G21-d) | `src/jade_evolve.c`, hooks in `battle_main.c` (`TryEvolvePokemon`), `overworld.c` (`CB2_Overworld`), `party_menu.c` | Level-ups don't evolve: the battle queues a notice (personalities), the overworld shows the battle's level-up banner as sprites sliding in from the left, the field party menu has EVOLVE (`MENU_EVOLVE`, `JadeEvolve_CanEvolve` = `EVO_MODE_NORMAL`). Rare Candy says "X can evolve!" instead. The party menu's `actions[]` is 16 long now; a list over 7 entries collapses the field moves into FIELD MOVES (`MENU_FIELD_MOVES_SUB`, `CursorCb_FieldMovesSub`, `CollectFieldMoveActions`; G21-e). Flow 95. |
| TM/tutor compatibility | `src/data/pokemon/all_learnables.json` → generated `teachable_learnsets.h` | Keys are species without `SPECIES_` |
| Egg moves | `src/data/pokemon/egg_moves.h` | |
| Movepool edits (goal 6) | `jade/input/movepools.json` (written by the `jade.py movepool` page) | `jade.py movepools apply` rewrites the arrays named there in `level_up_learnsets/gen_6.h` and `egg_moves.h` (declaration line marked `// Project Jade (G6)`) and the TM/tutor keys in `all_learnables.json`. Other arrays are left alone, so hand edits elsewhere survive; a hand edit to a marked array is overwritten. Its `abilities` key (SPECIES_X → [slot 1, slot 2, hidden]) replaces that species' `.abilities` in `species_info`, and `stats` (SPECIES_X → [HP, Atk, Def, SpA, SpD, Spe]) its six `.base*` lines (marked the same way; a marked entry no longer in the file goes back to vanilla). The page-only keys `dismissed` (skipped inherited changes per species) and `reviewed` (species marked done) are ignored by apply. Arrays are shared by forms (and some by whole families through species_info macros, e.g. Unown) |
| TM list (which move is TM01…) | `include/constants/tms_hms.h` (`FOREACH_TM`) | |
| Move data | `src/data/moves_info.h` (`gMovesInfo`) | `.category` = physical/special/status |
| Move constants | `include/constants/moves.h` (`enum Move`) | |
| Item data | `src/data/items.h` (`gItemsInfo`) | `.importance = 1` = not consumed |
| Trainers | `src/data/trainers.party` | Showdown-style text, `Difficulty:` per variant |
| Trainer AI flags | `include/constants/battle_ai.h` | Set per trainer with the `AI:` line |
| Wild encounters | `src/data/wild_encounters.json` | **Generated**: `jade.py placements apply` writes it from the vanilla file (tag `expansion/1.18.0`) plus `jade/input/placements.json`, so don't edit it by hand or in Porymap's Wild tab. Change placements with `jade.py placer` (local drag-and-drop page), then apply and build. The same step writes the placed statics (`data/scripts/jade_statics.inc`, map objects, flags; G3-h) and the placed item balls and hidden items (map.json objects and bg_events, `FLAG_JADE_ITEM_<n>`; G3-i). Placed Mega Stones start hidden, appear when Zinnia gives the Mega Ring (`JadeStatics_EventScript_OnMegaRing`, G3-l, G19-j) and are drawn as the Mega twinkle (`OBJ_EVENT_GFX_JADE_MEGA_TWINKLE`, `graphics/object_events/pics/misc/jade_mega_twinkle.png`, 4 frames). Availability of the whole pool: `jade.py avail` (goal 3). Time-of-day tables are on (G3-e): an entry whose `base_label` ends in `_Day`, `_Evening` or `_Night` is that time's table; the plain one is morning and the fallback (`include/config/overworld.h`) |
| DexNav (goal 14) | `src/dexnav.c`, `include/config/dexnav.h`, `include/constants/jade_dexnav.h`, `OWE_*DexNav*` in `src/wild_encounter_ow.c` | Rewired: the search despawns the map's wild Pokémon (shinies stay) and spawns the target as a generated OWE (`OWE_CATEGORY_DEXNAV`, no-despawn); running/biking ends it; meeting it (`DexNav_OnEncounterEngaged`) keeps its rolls for `StartWildBattleWithOWE`. Comes with the Pokédex (`DN_FLAG_DEXNAV_GET` = `FLAG_SYS_POKEDEX_GET`); `FLAG_JADE_DEXNAV_OFF` (0x494) from the new-game settings; `FLAG_JADE_DEXNAV_SEARCHING` is special flag 0x4003 (not saved); `VAR_JADE_DEXNAV_SPECIES` (0x40FF) the R-registered species. Search levels: slots in `src/data/jade_dexnav_slots.h` (committed, append-only; `placements apply` appends new wild species via `jade/tools/dexnav_registry.py`); 4 bits per slot in SaveBlock3. Flow: [flows/70-dexnav.md](flows/70-dexnav.md) |
| Overworld wild encounters | `src/wild_encounter_ow.c`, `include/config/wild_encounter.h` (`WE_OWE_*`) | Every wild Pokémon on land and water is a visible spawn (goal 9). Shinies sparkle and don't despawn on their map (S-2, S-3); forced removals use `GetOWESlotToForceRemove`. **Upstream fix backported (2026-12-23):** in 1.18.0 `CameraUpdate` called `TryDespawnOWEsCrossingMapConnection` on every tile the camera moved, so in a town or city (`WE_OWE_DESPAWN_ON_ENTER_TOWN`) every step despawned all generated Pokémon: water spawns while surfing in Pacifidlog, Lilycove, Mossdeep etc. vanished each step and new ones appeared (user's report; reproduced headless). rh-hideout PR #11259 (commit 09791b20c1, after 1.18.0) calls it only when `CameraMove` crossed a map connection; applied unchanged, should merge cleanly with a newer tag. **Reachable spawns (S-5, 2026-12-23):** `src/jade_spawn_reach.c` flood-fills the 31x25 tiles around the player in their mode (land = not surfable water, surf = surfable only, underwater = any), following the same rules as walking: collision, directional blocks (`gDirectionBlockedMetatileFuncs` and the opposite set), ledge jumps (land only), elevation (a transition tile, 0, lets the next step go to any elevation, as the game sets the player's to 0 there; 15 keeps the current one) and solid objects (not the follower, not wild spawns). Time-sliced from `UpdateOverworldWildEncounter` (`JadeReach_Update`): 40 tile reads, then 16 fill steps per frame, about 50 scanlines at worst; a full fill takes about 40 frames, and is reused until the player moves 8 tiles from its origin, changes map or mode, or stands on a tile it did not reach. Until it is done nothing spawns. `TrySelectTileForOWE` and `IsDexNavSpawnTile` ask `JadeReach_IsTileReachable`; a detour that leaves the window counts as unreachable. **Cutscene despawn (S-4):** `OWE_DespawnForCutscene` (same as the DexNav despawn: shinies and the target stay) runs in `field_control_avatar.c` when a coord event script or an ON_FRAME map script starts; talk-started scenes (`lockall`) are not hooked. Park hooks: `JadePark_` A spawn attempt tries up to 6 random tiles (`JADE_OWE_TILE_TRIES`, 2026-12-30), so small grass patches spawn about as often as big fields. |
| Shiny odds | `ComputePlayerShinyOdds` (pokemon.c), `P_JADE_SHINY_EXTRA_ROLLS` (`include/config/pokemon.h`) | 1 in 2,048 for the player's new Pokémon (S-1). Don't change `SHINY_ODDS`: it is the threshold every existing Pokémon's shininess is judged by |
| Custom overworld sprites | `graphics/object_events/pics/people/<name>.png` (144x32, 9 frames) + `palettes/<name>.pal`; `object_event_graphics.h`, `object_event_pic_tables.h` (`overworld_ascending_frames`), `object_event_graphics_info.h`, `object_event_graphics_info_pointers.h`, `OBJ_EVENT_GFX_*` and `OBJ_EVENT_PAL_TAG_*` (`include/constants/event_objects.h`; Jade tags from 0x1170), the palette table in `src/event_object_movement.c` | Lisia (`OBJ_EVENT_GFX_LISIA`), Zinnia (`OBJ_EVENT_GFX_ZINNIA`) and Drake of the Orange Islands (`OBJ_EVENT_GFX_DRAKE_ORANGE`) are the user's AI-generated sheets, cleaned by `jade/art/drafts/ow_sprites/ow_fix.py` (grid sampling, palette, hand fixes in `fixes.py`, walk frames built from the stand frame shifted 1px down); the AI source sheets in `ow_sprites/src/` and the work files cut from them in `work/` are git-ignored and stay local, never committed (user, 2026-12-21). Side steps: legs overlap as one block, only the feet split, front leg planted at full height (user, 2026-12-21). Frame order: face down, up, left, walk down x2, up x2, left x2; right is the left mirrored |
| Custom trainer front pics | `graphics/trainers/front_pics/<name>.png` (64x64, 16 colours, palette in the PNG, index 0 transparent); `gTrainerFrontPic_*`/`gTrainerPalette_*` and the `gTrainerPicInfo` entry in `src/data/graphics/trainers.h`, `TRAINER_PIC_*` at the end of the enum in `include/constants/trainers.h`; a `.party` file names it as `Pic: Drake Orange` | Drake's (`TRAINER_PIC_DRAKE_ORANGE`) is the user's AI image cleaned by `jade/art/drafts/trainer_pics/tp_fix.py`, **keeping the AI art as drawn** (the user rejected a hand redraw as looking cheap): the AI image is a 64x64 grid at 16x, sampled per cell; the grey background is flood-filled from the border (the watermark goes with it); each AI colour cluster maps to one palette entry (`PALETTES`, cluster centres from a k-means of the figure); the grey-brown halo the AI blurs around the figure is peeled from the outside in (halo-coloured pixels left inside are real greys); then `REMAP` region swaps, `HOLES` (background seen through the bent arm), despeckle, an outline that is drawn outside light edges (so thin shapes keep their width) and replaces dark ones, `POINTS` for the few pixels the centre sampler misses (the AI's pixels sit a little off the 16 px grid: eye whites, teeth, shirt logo), and `SHIFT_DOWN` so the feet touch the bottom edge like vanilla pics. Overworld walk legs follow vanilla `hiker.png`. `src/` and `work/` are git-ignored like the overworld ones |
| Maps, events, warps | `data/maps/<Map>/map.json` + `scripts.inc` | Tiles, size, new maps, doors: `jade.py mapedit` (goal 25, [flows/96-map-editor.md](flows/96-map-editor.md)); it moves every position that depends on a lengthened map. New people, signs and scripts: Porymap |
| Event scripts | `data/maps/*/scripts.inc`, `data/scripts/*.inc` | Macro-assembly script language |
| Text | `data/text/*.inc`, `src/strings.c`, `src/battle_message.c` | |
| Flags / vars | `include/constants/flags.h`, `vars.h` | 375 `FLAG_UNUSED_0x…` and 23 `VAR_UNUSED_0x…` free in 1.18.0; Project Jade uses 0x20–0x24 by hand (`FLAG_JADE_*`, `FLAG_HIDE_NEW_MAUVILLE_MAGNEZONE`, `FLAG_HIDE_ROUTE113_CUBONE`); from 0x25 up, `placements apply` renames free flags to `FLAG_JADE_STATIC_<n>_HIDE`/`_CAUGHT` (ids in `jade/data/static_registry.json`). The event tickets reuse vanilla `FLAG_RECEIVED_*` and `FLAG_ENABLE_SHIP_*` (G3-i). The evolution item gifts (`data/scripts/jade_gifts.inc`, G3-j) use `FLAG_JADE_GIFT_*` at 0x2A0–0x2AB, and the Fairy TM gifts (G6-b) 0x2AC–0x2AD (Lisia's TM: `FLAG_JADE_GIFT_TM_DAZZLING_GLEAM`, 0x4F9, goal 7); a gift is a `jade_gift` macro line that the NPC's script `call`s, and `jade.py avail` reads those lines as item sources. Side stories (goal 10) take one story var each and name their flags by hand: the rogue Zorua uses `VAR_JADE_ROGUE_ZORUA` (0x4083) and `FLAG_JADE_CHASE_BATTLE` (0x4D, also `WE_FLAG_NO_CATCHING`); the Theta chapter uses `VAR_JADE_THETA` (0x40B8) and `VAR_JADE_THETA_STEPS` (0x40BB); a renamed flag is no longer `FLAG_UNUSED_…`, so `placements apply` won't hand it out. **Extra flags (G3-l):** 0x960–0xB5F (`JADE_EXTRA_FLAGS_START`, 512) are stored in SaveBlock3's `jadeExtraFlags` (`GetFlagPointer` in `src/event_data.c`); `placements apply` gives them out once the free flags below 0x500 are gone (they were by 2026-12-26) and writes their names between the "extra flags" markers in `flags.h` (don't take one by hand: the registry owns the block) |
| New game init | `src/new_game.c` (`NewGameInitData`) | Ends with `JadeRunSettings_ApplyPending()` (goal 5) |
| New-game settings in steps (goal 24) | `src/jade_run_settings.c`, drawing shared with the Options menu in `src/jade_settings_ui.c` | Birch's speech → this → `CB2_NewGame`. To add a run setting: the list at the top of the file. Flow 95 §9 |
| Options menu (goal 24) | `src/option_menu.c`, `include/option_menu.h`, icons from `jade/tools/options_mock.py export` | Pages of settings under icon tabs. A setting is one entry in its page's table (label, choices, help per choice, get/set on the save); a page is one entry in `sPages`. BG0 = windows drawn by pixel, BG1 = the sliding stripes, tab icons = sprites. RUN rows are read-only; A opens a dialogue box (`JadeRun_BuildSettingMessage`). AUTO RUN (G21-i) is read by `JadeAutoRun_WantsToRun` in `src/field_player_avatar.c`. Flow 95 §9 |
| GAME, BATTLE, CONTROLS, DISPLAY and SOUND pages of the Options menu (G24-f to G24-k) | `src/jade_game_options.c`, `data/scripts/jade_type_analysis.inc`, `data/scripts/jade_autosave.inc`, `data/scripts/repel.inc` | To autosave after something new: `callnative JadeAutosave_Request` in its script; the save waits until the controls are free. `B_SHOW_TYPES` and `B_HP_PERCENTAGE_DISPLAY` are no longer read: the player chooses. A test boot that needs type icons or the effectiveness mark sets `FLAG_JADE_TYPE_ANALYSIS`; one that sets `FLAG_BADGE01_GET` without it gets Birch's call on the third step outside. What should look like night reads `JadeDayTint_GetDrawnTime()`, what should happen at night `gTimeOfDay`. Flow 95 §9 |
| Mail delivery (goal 22) | `src/jade_mail.c`, `data/scripts/jade_mail.inc`, `src/data/jade_mail_gifts.h` (generated: `jade.py mail apply`; the senders and their odds are `SENDERS` in `jade/tools/mail.py`) | Flow 98. Called last in `TryStartStepCountScript`'s story block. `CheckBagHasSpace` says yes for a second berry stack that `AddBagItem` refuses, so scripts should trust `giveitem`'s result. A sprite template with `.images` needs a real `ANIMCMD_FRAME` animation: with `gDummySpriteAnimTable` its picture never reaches VRAM |
| Holiday gifts (G22-e) | `src/jade_holiday.c`, `include/constants/jade_holiday.h`, `data/scripts/jade_holiday.inc` | Flow 98. The nurse's shared script calls it first. Real date = `RtcGetInfo` (BCD), not `GetMonth`/`GetDay`, which count from the clock Mom has the player set. New holidays go at the end (a save byte each) |
| Difficulty lookup | `src/difficulty.c`, `include/constants/difficulty.h` | Tier rules: `src/jade_difficulty.c` |
| Nuzlocke rules | `src/jade_nuzlocke.c` | Goal 5b. Hooks: `BattleStartClearSetData` and `ReturnFromBattleToOverworld` (battle_main.c), `DoFaintedEffectsBlock` and `Cmd_trygivecaughtmonnick` (battle_script_commands.c), `BufferStringBattle` (battle_message.c), `GetBallThrowableState` and the Revive check (item_use.c), the `ScriptGive*` gifts, `LoadPlayerParty` |
| Losing a Nuzlocke run | `src/jade_nuzlocke.c`, `src/jade_run_settings.c` (`CB2_JadeRunLost`), `data/scripts/jade_nuzlocke.inc` (the next run's intro skip) | Hooks: `CB2_WhiteOut`, `CB2_NewGame`, `CB2_ContinueSavedGame` (overworld.c), start, middle and end of `NewGameInitData` (new_game.c) |
| Seasons | `src/jade_season.c` (when they change, colours, tiles, ponds, weather, battle backgrounds, wild Pokémon swaps from `wild_seasons` in placements.json via `src/data/jade_season_wild.h`, Berries' favourite seasons read by `src/berry.c` and the Berry tag); a new behaviour `MB_FROZEN_POND` replaces pond water and puddles in winter; flow 45 |
| HP boxes in battle | `src/jade_healthbox.c` (everything drawn inside a card), `src/battle_interface.c` (sprites, bar timing), art and type signs from `jade/tools/hpbox_art.py`; flow 95 §10 |
| Weather on screen in battle | `src/jade_battle_weather.c` (particles, background tint), a full sprite table takes a particle's slot (`src/sprite.c`); flow 95 §11 |
| Littleroot park | `src/jade_park.c`, `data/maps/LittlerootPark` (24x22, redrawn 2026-12-30, attendant inside), entrance: the house door (5,12) on `MAP_LITTLEROOT_PARK_ENTRANCE` (an 8x20 map joined to Littleroot's west edge; a map joined on the west or north must be at least 7 = `MAP_OFFSET` wide/tall, else the seam shows tiles of the wrong row) ↔ the park house's door (18,6), warp 0 on both; the old gate blocks (`gTileset_Petalburg` 656–659) are on no map now | Its Pokémon are the expansion's generated overworld encounters: park hooks in `wild_encounter_ow.c` (look for `JadePark_`) make them from the park list's records (species, nature, IVs, shininess) and start the park battle. Specials `JadePark_IsOpen`, `JadePark_ClearSpawns` (end of `data/specials.inc`). The battle is a Safari battle with a third action set, `SAFARI_ACTIONS_JADE_PARK` (`safari_zone.c`, `battle_safari.c`, `battle_controller_safari.c`, `battle_interface.c`, `battle_main.c`); `BattleSetup_StartJadeParkBattle` (battle_setup.c); Park Ball guaranteed in `ComputeBallData`. Starter slot fix in `CB2_GiveStarter`. Outside a Nuzlocke run (N-12): the party walks about the park as six map objects (`JadePark_SetupPlay`), talking to one runs `GetFollowerAction` for it (hooks `JadePark_GetTalkMon` / `JadePark_GetTalkEndScript` in event_object_movement.c), +10 friendship once a day (`FLAG_DAILY_JADE_PARK_PLAY`), +2 a talk. Map how-to: [PARK_MAP.md](PARK_MAP.md) |
| Battle engine | `src/battle_*.c`, `data/battle_scripts_*.s` | |
| Battle animations | `src/battle_anim*.c`, `data/battle_anim_scripts.s` | |
| Main loop / sound | `src/main.c` (`VBlankIntr` → `m4aSoundMain`) | Music is serviced in VBlank |
| Save layout | `include/global.h` (`SaveBlock1`, `SaveBlock2`) | Changing it breaks existing saves |
| Spare save block | `include/global.h` `SaveBlock3` | Fields appended at its end load as 0 from older saves; 1624 B capacity (STATIC_ASSERT). Project Jade: Nuzlocke catch log and park list (6-byte `struct JadeParkMon` records, 100 each), used-area bits; then DexNav search levels (goal 14, 448 slots x 4 bits = 224 B); 1584 B in all with the trainer flags, the extra flags and the delivered mail gifts and the holiday gifts' years (`test/save.c`). Changing their layout needs a converter like `JadeNuzlocke_UpgradeSave` (marker `JADE_SAVE_MAGIC`). Expansion options that also use it (item description flags, Apricorn trees, Safari saving; not `USE_DEXNAV_SEARCH_LEVELS`, 1 B per species) must fit in the 60 B left |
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

### Team editor (goal 5, G5-i)
- `jade.py trainers` serves the page; `jade.py trainers apply|check` writes `jade/input/trainers.json` into
  `src/data/trainers.party`. The file holds whole teams per trainer and tier (`items`, `double`, `mons`).
- A written block carries `/* Project Jade (G5): written from jade/input/trainers.json ... Before: */` after
  its header: the replaced block indented by 4 spaces, or `Before: automatic` when the tier had none. Apply
  restores that when the team leaves the file, so the comment is the only record of the original: don't
  edit marked blocks by hand (the next apply overwrites them) and don't delete the comment.
- The page reads the original from that comment, so it always compares with the pre-edit team.
- Trainer Pokémon abilities must be one of the species' three: `SetCorrectAbilityNum` asserts otherwise.
  No Ability line = slot 1 (`B_TRAINER_MON_RANDOM_ABILITY 0`); no Nature line = Hardy.
- Stale abilities fix themselves (G6-g): `jade/tools/ability_fix.py` runs in every `jade.py build` (after the
  dump, then a second make when it changed a team), `trainers apply` and `trainers check` (in memory). A Pokémon whose
  ability its species lost (an `abilities` edit in movepools.json) gets the best-scoring legal one, in trainers.json and
  in the unmarked blocks of trainers.party. Scores: `BASE` (the ability alone) plus the set's rules in `score()`. A
  status-orb holder whose new ability ignores the status gets Leftovers. `review:` lines (weather it set or used,
  immunity to a partner's spread move, a fit 1.5 below the old ability) need a human team change: Claude reworks those
  teams on sight. Log: `jade/reports/ability_fixes.md`, newest run first. `py jade/tools/ability_fix.py --dry-run`
  shows what it would do. When the user's open trainers page saves stale data, the next apply fixes it again.
- The team column's blue "when" box explains each rematch family's fights. **Rematch rules (vanilla Emerald, unchanged):**
  - **Route trainers:** Rematch 1 needs `OW_REMATCH_BADGE_COUNT` (5) badges and the trainer registered in the
    PokéNav. It comes from a 31% roll on entering their map after 255 steps, or from a phone call.
  - **Gym leaders:** Rematch 1 is post-game only, from a 31% roll every 20 trainer or 60 wild battles, and it
    is a double battle. Wattson only joins after his New Mauville errand.
  - **After Rematch 1:** once it is won, talking to the trainer again starts the next stage straight away
    (`WasSecondRematchWon`). So every later stage of a route trainer can come with only 5 badges. The last
    stage repeats.
  - **Wally (Victory Road):** VR_3–VR_5 look unreachable. Nothing sets his `trainerRematches` entry.
- **Move legality** (page `learnMap` and `jade.py: GameData.legal_moves`, same rules): own level-up up to the
  level, own TM/tutor, earlier stages' level-up and TM/tutor, and egg moves of the whole chain. Egg moves are
  stored only on the family's base (`eggMoves` of Larvitar, not Tyranitar). Evolution `target`s in
  gamedata.json are `SPECIES_` constants, not ids.
- **Export > Copy** posts the text to `/api/clipboard`, and the Python server writes the Windows clipboard
  (`teams.py: set_clipboard`). In the user's Vivaldi 8.2 the page could never write the clipboard, not even
  with a selection and Ctrl+C, while Edge could. The browser clipboard API and `execCommand("copy")` remain
  as fallbacks, and the page says so when all of them fail.
- **Theme:** dark by default (user, 2026-12-22: "prioritise dark mode from now"); the header's Light/Dark button
  switches and `localStorage["jade-theme"]` remembers it. Every colour in the stylesheet is a variable set in
  `:root` (light) and `:root[data-theme=dark]`; add new colours to both. The movepool and placer pages work the same way
  (2026-12-23; their map overlays keep fixed colours). The quests, tutor, surf, soar map and soar paint pages were
  built dark-only. New tool pages start dark too.

### Champion system (goal 11)

- **Logic** `src/jade_champion.c` (API and state in `include/jade_champion.h`, ids in
  `include/constants/jade_champion.h`). `VAR_JADE_CHAMPION` holds a candidate id (1 Wallace ... 9 Steven, 10-13 the
  Elite Four, 14 Drake of the Orange Islands, an MC candidate added after the Elite Four so saved ids keep their
  meaning; `IsEliteFour` checks `JADE_CHAMP_LAST_E4` and challengers come from the `sChallengers` list): the seated champion while `FLAG_JADE_CHAMPION_FIXED`, or the waiting challenger while the player
  holds the title (`FLAG_JADE_CHAMPION`) and `FLAG_JADE_LEAGUE_PENDING`. `VAR_JADE_E4_LINEUP` keeps 4 bits per
  Elite Four room: 0 its own member, 1-8 a gym leader standing in for a member who became champion.
- **Battles**: `trainerbattle` takes a fixed trainer id, so `data/scripts/jade_champion.inc` has one branch per
  candidate (champion room as challenger: `JadeChampion_EventScript_ChampionBattle`; title defence:
  `JadeChampion_EventScript_Defence`) and per stand-in leader (`JadeChampion_EventScript_StandIn`). Each Elite
  Four room script sets `VAR_TEMP_2` to its room and asks `JadeChampion_GetStandInState` first; Drake's room
  (and a stand-in in it) calls `JadeChampion_PickChampion`, which does nothing for a player who holds the title:
  the champion room's on-transition script then starts a defence against a random challenger
  (`JadeChampion_EventScript_ChampionRoomSetup`). Entered through the door (`VAR_TEMP_4` = 1), the challenger
  object is hidden by `FLAG_TEMP_12` until the player has walked to the seat, then `addobject` brings it in.
- **Stand-in levels**: `CreateNPCTrainerParty` adds `JadeChampion_GetStandInLevelShift` to every level of a
  gym leader seated in an Elite Four room (after the tier boost), so their ace has the replaced member's ace
  level (`JadeTier_GetTrainerAceLevel`) and the rooms keep rising.
- **Sprites**: the champion room's and Hall of Fame's champion object and each Elite Four room's object use
  `OBJ_EVENT_GFX_VAR_1`, set on transition by `JadeChampion_SetupChampionRoom` / `JadeChampion_SetupE4Room`.
  Every Emerald person that had standing frames only (the Elite Four, 7 gym leaders, 5 townsfolk) now has 9
  frames made by `jade/tools/walk_frames.py` (pic tables use `overworld_ascending_frames`), so a promoted member
  walks to the Hall of Fame instead of sliding. A new standing-only sprite: add it to the script's `SPRITES`.
- **Hooks**: `TryStartStepCountScript` (League call / absence call), `CB2_WhiteOut` before `DoWhiteOut` (lost
  defence; Elite Four promotion), `shop.c` (one more `>>`), `battle_main.c` (money multiplier 2 with the Amulet
  Coin flag set, so a held coin adds nothing), `ApplyExperienceMultipliers`, `ComputeCaptureOdds`,
  `trainer_card.c` (`PrintNameOnCardFront`), the PokéNav contact `MC_HEADER_LEAGUE`.
- **Text placeholders**: `{PLAYER_TITLE}` (FD 0F) prints "CHAMPION name" while champion, else the name;
  `{CHAMP_HAIL}` (FD 10) prints "Oh! CHAMPION name!" and a new box while champion, else nothing: put it at the
  start of a line to greet the champion; `{TRAINER_TITLE}` (FD 11) prints "CHAMPION" while champion, else
  "TRAINER" (the League's door guards). Field text only: battle strings read FD codes differently.
- **Challenger class**: during a defence (`FLAG_JADE_DEFENDING`) battle text calls the opponent "CHALLENGER"
  instead of their trainer class (`JadeChampion_GetOpponentClassName` in `BattleStringGetOpponentClassByTrainerId`).
- **Room-started battles**: `trainerbattle` always runs `EventSnippet_RevealTrainer`, which moves
  `VAR_LAST_TALKED`. A battle started by a map script (not by talking) must set `VAR_LAST_TALKED` to the
  trainer's local id first, or debug builds stop on an "applymovement ... local id 0" error screen.
- **Title regained**: the rival and Birch scene plays only for the first title (`FLAG_JADE_CHAMPION_ONCE` unset
  before the win); later wins go straight to the Hall of Fame (`JadeChampion_EventScript_StraightToHallOfFame`).
- **Trainer card**: the player's own card uses the gold (4-star) palette while champion.
- **Trainers**: candidates are Class Champion (champion music and victory theme); stand-ins Class Elite Four.
  Teams come from `jade/tools/team_draft_champions.py` → `trainers.json` → `trainers apply`. Riki (goal 12) took
  the unused id 853. Free trainer ids (G20-a): 854 (`TRAINER_MAY_PLACEHOLDER`) and 865-895 (864 is `TRAINER_JADE_CHAMP_DRAKE_ORANGE`, G20-b; see "Trainer ids and
  flags" below). Test builds don't load the real trainer table, so `test/jade_champion.c` checks ids, not parties.

#### Trainer ids and flags (G20-a)
- `include/constants/opponents.h`: `TRAINERS_COUNT_EMERALD` = `MAX_TRAINERS_COUNT_EMERALD` = 896. A new trainer gets
  a `#define TRAINER_X 864` (up to 895) there and a `=== TRAINER_X ===` block in `src/data/trainers.party`.
- Their "beaten" flags: ids below `JADE_TRAINER_FLAGS_IN_SB1` (864) use SaveBlock1's flags `TRAINER_FLAGS_START + id`
  (0x500-0x85F, unchanged so the system flags after it stay put); ids 864+ use bits in SaveBlock3's
  `jadeTrainerFlags` (4 bytes, appended last, so old saves read them as not beaten; ClearSav3 clears them on a new
  game). Code must use `HasTrainerBeenFought` / `SetTrainerFlag` / `ClearTrainerFlag` (`src/battle_setup.c`), never
  `FlagGet(TRAINER_FLAGS_START + id)`: for an id 864+ that would be a system flag. The script commands
  (`checktrainerflag`, `settrainerflag`, `cleartrainerflag`, `trainerbattle`'s "already beaten") all go through them;
  the debug menu's trainer toggles too. Partner ids (`TRAINER_PARTNER`) start at 896 and have no flag.
- Tests: `test/jade_trainer_flags.c`. More ids later: raise both counts in steps of 8 (one byte each); SaveBlock3
  has 156 B free.

### Riki's training (goal 12)
- Map `Route106_CoastHouse` (door at Route 106 66,16), scripts `data/scripts/jade_riki.inc`, engine
  `src/jade_riki.c`, flow [flows/50-riki-training.md](flows/50-riki-training.md).
- **1v1 with the player's own pick:** `JadeRiki_StartTrial` copies the party to EWRAM and leaves the chosen
  Pokémon alone in slot 0; `JadeRiki_EndTrial` heals it and puts it back in its slot. Riki's Ditto is Lv1 in
  `trainers.party`; `JadeRiki_GetLevelShift` (added to the stand-in shift in `CreateNPCTrainerParty`) raises it
  to the fighter's level. He has his own Easy/Hard/Radical blocks, so no tier boost applies.
- **Switches now in use:** `B_FLAG_NO_WHITEOUT` = `FLAG_JADE_NO_WHITEOUT` (a lost trainer battle continues the
  script, and the Nuzlocke doesn't kill in it); `WE_FLAG_NO_CATCHING` = `FLAG_JADE_NO_CATCHING` (set by scripts;
  the rogue chase sets it too). Scripts clear both after the battle: the engine resets them only after a whiteout.
- **New maps and shores:** a new map needs `map.json` + `scripts.inc` in `data/maps/<Name>/`, an entry at the end
  of a group in `map_groups.json` (appending keeps old saves' map numbers), and an `.include` in
  `data/event_scripts.s`. In the Dewford tileset the beach edge is drawn inside the edge tiles: top edges (284)
  and inner corners (317 water top-left, 318 top-right) are sand cells (elevation 3); side edges (291 left,
  293 right) and outer corners (283 top-left, 285 top-right) are water cells (elevation 1); open water is 368.
- **The partners:** they come out in a white flash (`fadescreenspeed FADE_TO_WHITE` around the `addobject`s, with
  `SE_BALL_OPEN`) and idle with `MOVEMENT_TYPE_JADE_IDLE` (new, `src/event_object_movement.c`): a slow walk in
  place, so Pokémon sprites bob like a resting follower, turning a random way after about one cycle in six.
- **Imposter animation (upstream fix backported):** in 1.18.0 Imposter's Transform animation played on
  `gBattlerAttacker`, the player's Pokémon at the start of a battle, so the player's sprite changed and Ditto's
  didn't. rh-hideout PR #11194 (commit 5a69f89ead, after 1.18.0) gives `playmoveanimation` attacker/target
  arguments and sends the target to the controller; it is applied here unchanged. Expect it to merge cleanly
  when a newer tag comes in. Test: `test/battle/ability/jade_imposter.c`.
- **IVs and EVs in the summary:** expansion's own `P_SUMMARY_SCREEN_IV_EV_INFO`, `_TILESET` (the STATS label
  turns into IVs/EVs) and `_VALUES` (numbers, not letter grades) are on. Jade changed the controls in
  `src/pokemon_summary_screen.c`: on the skills page L shows EVs, R IVs, A the stats again; the top-right
  prompt shows "L EV R IV" (or "A STATS"). L is checked before A, as the L=A button mode reports L as A too.

### Soaring (goal 13)
- Flow [flows/60-soaring.md](flows/60-soaring.md).
- **The map is generated:** `py -X utf8 jade/tools/soarmap.py --export` writes:
  - `graphics/jade_soar/` (tiles, map and palettes for each season; bounds);
  - `include/constants/jade_soar.h`;
  - `src/data/jade_soar_spots.h`.

  Re-run it after editing an outdoor map's layout, connections or Fly point. Without `--export` it only writes
  the preview page `out/soar/index.html`.
- **Hand-drawn cells:** the user redraws the gap fill in `py jade/tools/jade.py soarpaint` (port 8768). It
  saves `jade/input/soar_paint.json`: tileset pairs by name plus `[x, y, tileset, metatile]` cells, and the
  user's patches. `Grid.apply_paint` lays the cells over the fill before rendering, so a change to the
  automatic fill never undoes them. The file is the user's: don't hand-edit it while their page is open.
  `--no-paint` leaves the cells out. The page's "Try" view copies `src/jade_soar.c`'s `Fly()`, camera and
  sprite offsets in JavaScript. Keep the two in step when the screen's movement changes.
- **Wall edits:** `soar_paint.json` `bounds.add` / `bounds.remove` (`[x, y]` metatiles), applied by
  `apply_bounds` after `Grid.bounds`. Map cells are forced inside and the outer ring outside.
  `check_one_piece` stops the export when the area splits. The tests need spots inside and corners outside.
- **Claude Design pack:** `py jade/tools/soar_design_pack.py` writes `out/soar_design_pack/` and a zip of it
  (git-ignored: it holds Emerald's graphics). It contains:
  - the map at full size in chunks, at 1/4 zoom, and annotated;
  - masks: real maps, bounds, painted, visible;
  - every cell as data;
  - the Town Map and its fit to the world;
  - per tileset pair: every metatile sheet, grouped and labelled, with a catalog of vanilla neighbours and
    patches.

  The brief, [design/SOAR_MAP_BRIEF.md](design/SOAR_MAP_BRIEF.md), is copied in as README.md. Claude Design
  returns `soar_paint.json`-format files.
- **Soar kit (G13-h, replaces the pack above and the handover below for new work):** `jade/tools/soar_kit.py`
  `pack` / `check` / `apply` / `remove`. Needs node.
  - `soarkit/atlas.py`: the tiles and the lists that define them (`TERRAINS` in stacking order, `TOUCH` for who may meet). A cell is
    drawn from its four corners' terrain; each terrain has 4 fills and 80 edge overlays (14 corner masks, 2 crossing places per side).
  - `soarkit/soarkit.js`: tile choice, audit and helpers, the only copy of that logic; `cli.js` runs it for Python, `studio.html` in
    the browser. `draft.js` makes the starting draft, `guide.py` the teaching pictures.
  - `apply` saves `jade/input/soar_design/` (the pictures, `atlas.png`, `cells.npz`). While that exists `Grid.render` draws the gaps
    from it and `soar_paint.json`'s cells are skipped (its wall edits still count).
  - Adding a terrain: a row in `TERRAINS`, its fill in `build()`, its pairs in `TOUCH`, then `pack`. Older deliveries still read, as
    pictures go by colour.
- **What Claude Design handed back (first attempt):** [design/SOAR_MAP_HANDOVER.md](design/SOAR_MAP_HANDOVER.md), in the pack as
  `HANDOVER_SPEC.md` with the pack's `pack_id` filled in, plus `handover_template/`.
  - A delivery is a zip: `manifest.json` (schema `jade-soar-handover/1`, pack_id, phase, regions, exceptions,
    new neighbours), `HANDOVER.md`, the zone map, recipes, and per region a cell file plus previews.
  - `py jade/tools/soar_design_import.py ZIP` checks it and writes `jade/reports/soar_design_import_*.md` and
    previews in `out/soar_design_import/`.
  - `--apply` backs up `soar_paint.json`, then merges.
  - `pack_id` hashes the world's size and every real-map cell, with tileset pairs by name. A map edit changes it,
    and old deliveries are then refused.
  - `stitch()` returns maps in discovery order, so pair numbering is the same every run (a set made it vary).
- **Painted cells onto a real map:** `py jade/tools/paint_to_map.py MAP_X [--dry-run]` writes the painter's
  cells that sit on that map into its `map.bin`, if they use the map's own tilesets. Collision and elevation
  come from how vanilla uses each metatile (this map, then same tilesets, then same primary); a metatile used
  both ways is made solid. Cells beyond a map's edge need a map there first (Littleroot's park entrance got
  its own map, `MAP_LITTLEROOT_PARK_ENTRANCE`, 8x20 since 2026-12-30: a map joined on the west must be at least `MAP_OFFSET` = 7 wide).
- **Map placement:** `stitch()` places x and y apart. Vanilla's connection loops miss by 2 metatiles, so one
  connection per loop can't hold. A break may slide two maps along their seam or leave a gap across it, never
  overlap them, and the set the player sees least wins (`_seam_weight`: 10 per walkable cell along the seam, 1
  per water cell). `KEEP_SEAMS` forbids the breaks that would move maps under the user's painting, so the one
  slide is Route 103 -> 110. `ANCHOR` pins Littleroot's world cell because `soar_paint.json` stores world
  cells; `world()` stops rather than shift the origin.
- **Gap base:** `FILL = "region"`. `Grid.region_fill` reads land or sea off the region map (`region_land()`,
  the placer's crop: grid cell (0,0) at pixel (8,8)) through the nearest map's region-map section. It then
  draws each gap cell with the nearest land or sea map's `border.bin` pattern, lined up from that map's corner
  like `GetBorderBlockAt`. `--fill border` uses the nearest map's pattern only; `--fill auto` uses the old
  learned fill.
- **Fog:** `fog()` lays the fog weather's texture over cells outside the flight bounds. It's off since the
  user said to remove it; `--fog` turns it back on.
- **The screen:** `src/jade_soar.c`.
  - BG1 is a 32x32 ring. Each cell owns VRAM tile slot `(ty&31)*32+(tx&31)` and is refilled as the camera
    moves.
  - BG0 holds the text windows (palette 15).
  - Positions are in 1/16 px; the bounds are 1 bit per metatile.
- **The Eon Flute** (`ITEM_EON_FLUTE`, `ItemUseOutOfBattle_EonFlute`) works where
  `Overworld_MapTypeAllowsTeleportAndFly` allows. Take-off reuses `FLDEFF_USE_FLY`'s first half;
  `gSkipShowMonAnim` is set when no Lati is in the party.
- **Landing:** `SetWarpDestination`, `WarpIntoMap`, `CB2_LoadMap`, then `SetFieldCallbackFlyIntoMap` (new in
  `field_effect.c`) plays Fly's landing.
- **Adding a hidden place (G25-g):**
  1. Make the map with `mapedit` (no exits) and give it its own `MAPSEC_` at the end of `region_map_sections.json`.
     Name: `<NEAREST>-<SECOND NEAREST> <KIND>`, under 40 characters and at most 112 pixels in the narrowest font (the save menu; tested).
  2. Give it a `FLAG_JADE_FOUND_...` in `include/constants/flags.h` (these go downwards: 0xB57 to 0xB4F are used, 0xB4E is Treecko Village's hint, 0xB4D the Weather Tail's, 0xB4C to 0xB4A area C's, 0xB49 to 0xB44 area F's, 0xB43 Regigigas's (G19-k), 0xB42-0xB41 and 0xB37-0xB36 the Forgotten Regis', 0xB35-0xB30 the soaring birds' (G19-r), 0xB2F-0xB2D Lugia's (G19-s), 0xB2C is next; 0xB40 to 0xB38 are taken).
  3. Add the map to both theme tables in `src/map_name_popup.c`.
  4. Add it to `jade/input/hidden_places.json` and run `soarmap.py --export`.
  5. Run the layout check (below) and look at the pictures, the map's own and the one from the air.
  - **A landing that must be told of first** gets `"needs": "FLAG_..."`: no sign and no landing until that flag is set (Treecko Village, G25-j).
  - **A place above the map** (the Sky Island, G25-k) gets `"sky": true`: nothing is drawn into the picture. `soarmap.py --export` makes a picture of it per season (four 64x64 sprites)
    (`soar_seasons.sky_isle`), and `src/jade_soar.c` shows it once its `needs` flag is set.
    Its weather is plain sun: `WEATHER_SUNNY_CLOUDS` draws cloud reflections on every tile whose ground is on the bottom layer (grass under a tree, sky).
  - **A place the air must not give away** gets `"blend": "jungle"` with `"canopy": true`: only wood is drawn over it.
  - **A place too big for one map** (at most (w+15) x (h+14) = 10240 tiles): two maps joined by a connection, with the same MAPSEC and
    flag; only the one with the landing has `"land"`. `OW_HIDE_REPEAT_MAP_POPUP` is TRUE for this: no name sign between two maps of
    the same place (also inside the Safari Zone, and between Littleroot and its park entrance).
  - **A place on red rock** gets `"blend": true`: run `soar_kit.py blend` before the export. It grows the red mountain round the paths
    with a wandering, scorched edge (`jade/tools/soarkit/blend.py`), always starting from `terrain_before.png`/`height_before.png`.
  - **Small islands in open water** get `"blend": "isles"` (G25-l): all but the open sea is drawn from their maps, and islets the kit had
    painted under or beside them go.
  - **A place with a ground of its own** (the gorge) gets `"blend": "<name>"` and its own function in `blend.py`: it says which ground lies round the
    map, and which of the map's tiles are drawn. Every place starts from the same "before" pictures, so the others don't change.
    Draw the map whole up to its edge and grow only the ground outside it: leaving out tiles far from a path cut a roof in half (user, 2026-12-28:
    "a tree tile bleeding into the house"). Look at the whole place enlarged from the air, and at the haze: `open_gaps` in `soarmap.py` must
    cover the place, or the haze lies on it with straight edges.
  - Draw 7 tiles beyond the outermost path at the sides and 5 above and below, or the player sees cliffs stop at the map's edge.
- **Brown rock beside water (General + Fortree, the gorge):** banks 379 N, 121 S, 378 W, 380 E, corners 372 370 388 386, inside 180 116 137. Rock that
  looks down on rock uses the inner tiles (124, 117, 125), rock over grass the outer ones (145, 114, 122). Stairs need plain cliff on both sides, never
  a corner (user, 2026-12-28). A house, door and water are Route 119's own tiles; a house stands with its door row on plain ground.
- **Red rock (General + Lavaridge), how cliffs join (user, 2026-12-28: tiles were wrong "where 2 elevations meet"):**
  - Three heights never meet in one point. Beside a terrace the rock is one step higher, and its own cliff runs one row further up,
    so joints are inside corners (634 over 635, 632 over 636). A cliff face never stands next to a face of another height.
  - The rim of a hollow and the floor beside it must be the same step; put a two-tile ridge between two floors that differ.
  - Rims and cliffs step by 2 tiles or more.
  - Ground 625. Faces 632 628 634 (over grass 627 633 629), sides 624 626 (grass 611 796), rims 616 617 618 (grass 619 620 621),
    inside corners 636 SW, 635 SE, 639 NE, 638 NW, planks 687, ledge 748 746 747, tall grass 518, ash grass 519.
  - A hot spring's top row *is* the cliff face, as in Lavaridge: the pool goes into the cliff's row, not below it.
- **Layout check, for every map that is drawn (user, 2026-12-28):** `jade/tools/layout_check.py MAP_X` (or `--drafts FILE.json`,
  `--changed`, `--png DIR`, `--suggest`). It learns from the original game's maps which tiles touch, and lists pairs and 2x2 corners they
  never use. Water in a picture made from `tiles.png` looks broken where it isn't: tiles 0x1C6 to 0x1CD hold a resting picture that is no frame of the
  animation. Draw with a real frame before judging water. Some hits are fine (a combination that just never came up), so look at each one. What the original maps do:
  - Water: a pond's inside corners are 192 (NW) and 194 (NE), never a straight shore piece. The ground right under water carries the rim: 2,
    or 211/212 at the ends, 488/489 with a treetop, 29 with a jungle crown. No tall grass or path there. A shore steps by 2 tiles or more.
  - The ground under the end of a cliff has the rim too (2).
  - Light paths right above big trees: 624-626 on even columns, 632-634 on odd ones; 480-482 cut the treetops flat.
  - No flowers or tall grass right above a tree: that tile holds the treetop (462/463).
  - Sand and paths stay one tile away from trees and cliffs.
  - Mossdeep's round trees, where two overlap on a slant: in shallows 805 (lower right of the upper + upper left of the lower) and 804 (the other slant), on grass 854
    and 853, on sand 854. A rock on grass takes 104 105 106 (top), 112 114 (sides), 120 122 (lower corners);
    128 to 130, 136, 138, 144 and 146 are the same on sand. Shallows stay 2 tiles off white rock ridges, or the sea's hard corners show (G25-k).
  - **Raised sand** (`gTileset_Dunes`, G25-l): `jade/art/drafts/dunes/make_dunes.py OUT_DIR` makes the tileset and the blocks of the three maps that use it from
    `plan.json` (dune: 1 low, 2 a second one on top). `dune.py` paints a tile from its 3x3 neighbours, in palette 5's four sand tones. A front is
    `MB_JUMP_SOUTH` only where the tile below is free: the jump doesn't check where it lands. A grass rim (metatile 2) over lower ground needs its collision bit.
  - **Tinted rocks** (same tileset): the brown rock's seven colours are only in palette 3 (numbers 8 to 14), so the game's own rock tiles in another palette
    give a rock of any colour. They stand on rock ground (the tile's lower layer becomes 113). `tint` rectangles in `plan.json`, colours in `TINTS`. Palette 12 (in some tilesets also 11 or 6) belongs to the seasons' trees.
  - **Braille walls belong in caves (user, 2026-12-28), never on a cliff outdoors:** carved dots in smooth stone, three tiles wide (Cave 565 under 553), each tile
    with the script. `AtlasLair` is the pattern for a wall that becomes a door. A line fits 14 letters, a window four lines; the rest is cut off without a warning.
    A single Cave 565 on a bulge's face reads as a small plate (Atlas' Lair 11,20, G19-k).
  - **A place that opens with the weather** (G19-k, `src/jade_storm_cave.c`): ON_LOAD asks `GetSavedWeather()` (set before ON_TRANSITION and ON_LOAD, after a warp
    and over a map's edge) and swaps the metatile; the player standing on the mouth (just out of the cave) keeps it open. A scene at the map's start goes in
    ON_TRANSITION (a VAR_TEMP) plus an ON_FRAME table. `JadeStormCave_CameraStep` walks the camera object (`SpawnCameraObject`) one step at a time to any
    spot and back to the player, so a pan needs no fixed movement list.
- **Colours of the soaring map:** `gba_quantize` has 15 palettes for the whole region. Common colours count more (`MAJOR`), reds more still
  (`RED`, for the roofs), and near-equal shades of one common colour are drawn the same (`same_shades`), so forests show no squares.

  `test/jade_soar.c` checks that every place name fits the sign (two lines, broken after the hyphen), the save menu and the
  buffers. The region map shortens a name that is too long for its box.
- **Visited places:** `JadeSoar_OnMapLoaded` (called at the end of `LoadCurrentMapData`) sets
  `FLAG_JADE_VISITED_ROUTE*` on entering a route. Towns use the vanilla `FLAG_VISITED_*`.
- **Pokémon overworld pictures** (`gObjectEventPic_<Species>`) are `INCGFX_COMP`. With
  `OW_GFX_COMPRESS == OGC_FAST` that means `.rlfast`, decoded per frame with `RlFastUncomp`, not LZ: decoding
  them with `DecompressDataWithHeaderWram` gives the blue "decompression failed" screen.
- **Plates in the pop-up's look:** `MapNamePopUp_DrawThemedPlate(window, mapsec, frameTile)` in
  `src/map_name_popup.c` draws any 3-tile-high window with a place's GEN_3 pop-up theme (background, frame,
  palette).
- **The Lati story:** `data/scripts/jade_soar.inc`, hooked into Route 118's Steven scene, Southern Island
  (interior and exterior) and the post-Hall-of-Fame TV scene in `players_house.inc`. Until a Lati is chosen the
  player can't leave the island: Steven's coord triggers on the exit (VAR_TEMP_5 = 2) and
  `JadeSoar_LatiChoicePending`, which makes `Overworld_MapTypeAllowsTeleportAndFly` say no (Fly, Teleport,
  PokéNav Fly, soaring, match calls). The roamer uses
  `TryAddRoamer` (`ROAMER_COUNT` is 1).

#### Contest opponents
- `src/data/contest_opponents.h` (`gContestOpponents`, included by `src/contest.c`): rank (`whichRank`), category
  pools (`aiPool_*`), `filter` (postgame only / never postgame), four moves, condition values. `SetContestants` picks 3
  at random from the rank + category pool. Jade adds `CONTEST_OPPONENT_LISIA` (Master Beauty, G7-b) and
  `gContestOpponentsCount` for `test/jade_contest.c`. `trainerGfxId` is u16 in Jade (was u8; new sprites are past 255).
- Move contest data is in `src/data/moves_info.h` (`contestEffect`, `contestCategory`, combo starter/moves) with
  `C_UPDATED_MOVE_EFFECTS`/`CATEGORIES` = GEN_LATEST, i.e. ORAS values; effect appeal/jam in `src/data/contest_moves.h`.
  A combo adds the second move's *base* appeal (`comboAppealBonus` in `contest.c`), so a move with a low base appeal
  gains little from a combo. The contest AI (`data/contest_ai_scripts.s`, `CONTEST_AI_COMMON`) finishes combos
  when it can.

#### Rogue Zorua, meeting 2: Granite Cave (G10-d)
- Scenes in `data/scripts/jade_rogue.inc` (after meeting 1). Stages 5 `JADE_ROGUE_SPOON` and 6
  `JADE_ROGUE_KADABRA` in `include/constants/jade_rogue.h`.
- 1F: an ON_FRAME entry on stage 4 (returned) plays the entrance scene: Zorua at 37,9 leaves the Twisted Spoon ball
  (`LOCALID_GRANITE_ROGUE_SPOON`, `FLAG_JADE_GRANITE_SPOON` = 0x4FA) and runs off. `JadeRogue_EventScript_GraniteSetup`
  (1F and B1F OnTransition; B1F's then `goto`s the vanilla `CaveHole_FixCrackedGround`) keeps the spoon flag set
  until the drop, so before it the flag means "not dropped", after it "picked up / gone with the Kadabra".
- B1F: coord events at 3,16 and 3,18 on stage 5. The Kadabra (Lv16, Inner Focus, Confusion/Kinesis/Disable, no
  Teleport, `move4=MOVE_NONE` so `createmon` doesn't fill in Teleport) is a plain wild battle under the area's
  Nuzlocke rule. Ran or lost: it stays. Beaten: it teleports away and the player keeps the spoon. Caught: it
  holds the spoon, and the bag's spoon or the ball at the entrance goes with it.
- **Trainer battle from a coord trigger:** `trainerbattle_no_intro` first moves `VAR_LAST_TALKED` (Movement_RevealTrainer).
  In a scene started by a trigger it still names an object of the last map talked on, so the debug build stops on
  an assert ("apply movement for local id ... but no object found", scrcmd.c). `setvar VAR_LAST_TALKED, LOCALID_...`
  of the trainer just before it (The Rainbow Wing's summit, G19-t).
- **Music off before a warp:** `fadeoutbgm` only pauses the track (m4aMPlayFadeOutTemporarily), and the warp's task waits
  for the map music to stop, so a `warp...` after it never happens (black screen). Use `special Script_FadeOutMapMusic`
  (it waits itself), and put `waitstate` after every `warp...` (else the assert "Leaving script while a warp is in progress").
- **Held item on a catch:** `special JadeRogue_SetCatchHeldItem` (item in `VAR_0x8004`) before a scripted wild
  battle; the catch (`GIVECAUGHTMON_GIVE_AND_SHOW_MSG` in `battle_script_commands.c`, next to the Nuzlocke catch
  log) gives that item to the caught Pokémon if it holds nothing, once; `special JadeRogue_ClearCatchHeldItem`
  after. This works wherever catch-swap sends the Pokémon (party slot or PC). Tested in `test/battle/jade_rogue.c`.
- **`givemon`/`createmon` with the same move four times hangs the game** (found by the headless replay,
  2026-12-22). `createmon` on the player's side from a field script also hung. Use distinct moves.

#### Rogue Zorua, meeting 3: Slateport's pier (G10-e)
- Scenes in `data/scripts/jade_rogue.inc` (after meeting 2). Stage 7 `JADE_ROGUE_NET`.
- `JadeRogue_EventScript_SlateportSetup` (Slateport OnTransition, after Lisia's) arms `VAR_TEMP_8` at stage 6 once
  `FLAG_DELIVERED_DEVON_GOODS` is set; the ON_FRAME entry sits after Scott's, so a player leaving the museum gets
  Scott first, then the sailor. Off the pier tile the sailor only calls and `warpsilent`s the player to 32,40; on
  load there the setup shows the scene (grunt, Tentacool, scene sailor: `FLAG_TEMP_1C`; Zorua: `FLAG_TEMP_1B`;
  the Wingull it flickers into: `FLAG_TEMP_1A`, added by the script) and hides the pier's own sailor (37,41, now
  `FLAG_TEMP_19`, shown on every other load) who would stand in Zorua's way.
- The battle: `FLAG_JADE_NO_CATCHING` (no Poké Balls, the R shortcut too, and no use of the area's Nuzlocke
  encounter), `FLAG_JADE_NO_RUNNING`, and `VAR_JADE_NO_BAG_USE` = `NO_BAG_IN_BATTLE`.
- **No Bag in one battle:** `VAR_JADE_NO_BAG_USE` (0x40A8, was unused) is the expansion's `B_VAR_NO_BAG_USE` (1 =
  no Bag against trainers, 2 = no Bag at all). A script sets it before the battle and clears it after; a whiteout
  clears it too (`Overworld_ResetBattleFlagsAndVars`, with the catch/run flags). With no Bag, `CanThrowBall` and
  so the R button's last-used ball are off as well.
- A setup that moves a vanilla object with `setobjectxyperm` fails in `RUN_OVERWORLD_SCRIPT` tests (no template on
  the test map). Hide it with a temp flag and add a scene copy instead.

#### Rogue Zorua, meeting 4: Meteor Falls (G10-f)
- Scenes in `data/scripts/jade_rogue.inc` (after meeting 3). Stage 8 `JADE_ROGUE_VISION` (only while the vision plays),
  stage 9 `JADE_ROGUE_STAR`.
- The vanilla Magma/Aqua scene (`MeteorFalls_1F_1R_EventScript_MagmaStealsMeteoriteScene`) calls
  `JadeRogue_EventScript_MeteorCozmoLeaves` before its `releaseall` at stage NET: the real Cozmo
  (`LOCALID_METEOR_FALLS_COZMO`, given a local id) says `Text_MeetProfCozmo`, sets `FLAG_MET_PROF_COZMO`, walks out
  east and is removed (`FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO`); `FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO` is cleared so he
  is home, and his wife's script then uses her "poor Cozmo" line before Mt. Chimney.
- `JadeRogue_EventScript_MeteorSetup` (new 1F OnTransition): the fake Cozmo (24,13, `FLAG_TEMP_11`) shows at stage
  NET once `VAR_METEOR_FALLS_STATE` ≥ 1; Zorua (`FLAG_TEMP_12`) is only added by the scene; the Star Piece ball
  (`FLAG_JADE_METEOR_STAR_PIECE` = 0x4FF, was unused) is kept hidden until Zorua leaves it, like the Granite spoon.
- The reveal is a **vision on another map**: the talk sets stage VISION, hides the map name pop-up and
  `warpwhitefade`s to Sky Pillar Top (14,4). There: `JadeRogue_EventScript_SkyPillarSetup` (its OnTransition) hides the
  invader (`LOCALID_SKY_PILLAR_VISION_STREAK`, `OBJ_EVENT_GFX_JADE_SHADOW_ORB`: the light orb's pixels,
  `gFieldEffectObjectPicTable_BallLight`, in a dark palette, `graphics/object_events/palettes/jade_shadow_orb.pal`,
  made by `jade/art/drafts/vision_shadow/make_shadow_orb.py`; `FLAG_TEMP_11`) and the beam
  (`_BEAM_1`-`_6`, the same orb at 14,4-14,9) and sets `FLAG_TEMP_HIDE_FOLLOWER` (no follower spawns; temp, so gone
  on the next warp); its ON_WARP table's first entry `hideplayer`s, adds Rayquaza and turns it east. Its ON_FRAME is
  the fight: Rayquaza rises 14,7 → 14,3 and hovers, the shadow orb glides in on a straight diagonal from off-screen
  (21,13) to hover below it (14,6), Rayquaza fires straight down (the six orbs added top to bottom, 2 frames apart,
  then removed), the shadow slips left to 11,6, strikes diagonally into Rayquaza (14,3; white flash,
  `special ShakeCamera`) and flies off; Rayquaza curls up and sinks with a weak cry. Then it warps white back to
  Meteor Falls 24,14.
- **Rayquaza's object frames** (`sAnimTable_Rayquaza`, 64x64, Sootopolis' sprite): facing south or north and walking
  south are "coiled asleep", walking north is "fly up", facing or walking east is the upright "normal" front pose,
  walking west is "coiled, mouth open" (at fast speed "coiled, awake"). So `turnobject … DIR_EAST` or
  `walk_in_place_fast_right` shows it upright, `walk_up` flies it, `walk_slow_down` reads as curled and sinking.
- **Hovering:** `levitate` bobs an object's sprite (±4 px) from a task kept in `warpArrowSpriteId`; stop it with
  `destroy_extra_task` (waits until it is level) before that object moves on or is removed. Never use
  `destroy_extra_task` on an object that isn't levitating: it destroys whatever task that id names.
- **Fast diagonals:** `walk_fast_diag_northwest`/`northeast`/`southwest`/`southeast` (8 frames a tile) are Jade's
  macros in `asm/macros/movement.inc` for the engine's existing `MOVEMENT_ACTION_WALK_FAST_DIAGONAL_*`; normal
  (`walk_diag_*`) and slow (`walk_slow_diag_*`) diagonals were already there. Meteor Falls' ON_WARP turns the player up, its setup shows Zorua
  instead of the fake Cozmo, and its ON_FRAME plays the rest and sets STAR. The trick generalises: a cutscene on
  another map needs a stage value both maps' ON_FRAME tables key on, a fixed return tile, and the map name pop-up off.
- **Emote over the follower:** `special JadeRogue_IsFollowerShown` (VAR_RESULT) before
  `applymovement OBJ_EVENT_ID_FOLLOWER, …`; with no follower out, waiting on its movement would hang.

#### Rogue Zorua, meeting 5: the Weather Institute (G10-g)
- Scenes in `data/scripts/jade_rogue.inc` (after meeting 4). Stage 10 `JADE_ROGUE_SHELLY`. Plays from stage NET or
  STAR, so skipping the optional meeting 4 doesn't stop the arc (meeting 4's fake Cozmo is hidden from STAR on).
- `JadeRogue_EventScript_WeatherSetup` (first call in 2F's OnTransition) arms `VAR_TEMP_8` while Aqua holds the
  Institute (`VAR_WEATHER_INSTITUTE_STATE` 0, `FLAG_HIDE_ROUTE_119_TEAM_AQUA` clear); a coord event on 17,2 (the tile
  below the stairs) starts the scene. The fake Shelly (17,1, `FLAG_TEMP_11`, the same AQUA_MEMBER_F sprite as Shelly)
  and Zorua (15,2, `FLAG_TEMP_12`) are added by the scene.
- **Sending vanilla trainers away for good:** the two grunts by the stairs (`_2F_GRUNT_1` 15,6 and `_2F_GRUNT_4` 19,6)
  had `FLAG_HIDE_ROUTE_119_TEAM_AQUA`, which also hides Shelly, so they now use `FLAG_TEMP_13`, and the setup sets it
  when that Aqua flag is set (vanilla's hide, copied) or once the stage is SHELLY (they fled). Their trainer flags
  stay unset: hidden objects can't battle. Vanilla's `removeobject` of them after Shelly's defeat still works.
- **Objects out of view aren't spawned:** Shelly (4,6) is beyond the camera's range from the stairs, so the scene
  `addobject`s her before `applymovement`; moving an object that isn't spawned hangs the following `waitmovement`.
- **Flicker without re-adding:** `hideobjectat`/`showobjectat` swap the fake and Zorua where they stand
  (`removeobject` + `addobject` would put the fake back on its template tile).
- **Emotes over any object:** `special JadeRogue_ObjectEmote` (local id in `VAR_0x8004`, emotion in `VAR_0x8005`:
  `JADE_EMOTE_PENSIVE` "…", `JADE_EMOTE_LOVE` heart, `JADE_EMOTE_MUSIC` note, in `include/constants/jade_rogue.h`)
  starts `FLDEFF_EMOTE` with that `FOLLOWER_EMOTION_*`; wait with `waitfieldeffect FLDEFF_EMOTE`. Movement scripts only
  have "!", "?", "!!", "X" and the heart. The follower sheet (`graphics/misc/emotes.png`) also has happy, neutral, sad,
  upset, angry, surprise, curious and poisoned frames: add a `JADE_EMOTE_*` (with its static assert) to use one.

#### Rogue Zorua, meeting 6: the Magma Hideout (G10-h)
- Scenes in `data/scripts/jade_rogue.inc` (after meeting 5). Stage 11 `JADE_ROGUE_FAIR`. 4F had no map scripts; its
  new OnTransition calls `JadeRogue_EventScript_MagmaSetup`, which arms `VAR_TEMP_8` at stage SHELLY while Tabitha is
  unbeaten and `FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS` is clear. Coord events on 23-25,9 (the corridor's top row: players
  can only reach Tabitha from below, the 20,21 warp loop is one-way) start `JadeRogue_EventScript_MagmaFairFight`.
- Objects: the disguised Zorua (MAGMA_MEMBER_M 21,4, `FLAG_TEMP_11`), the disguised traveller (MAGMA_MEMBER_F 26,10,
  `FLAG_TEMP_12`), Zorua (23,9, `FLAG_TEMP_13`) and Zinnia (24,10, `FLAG_TEMP_14`); the last two are added by the scene
  where the disguises end up. The cave is elevation 0 throughout, so the triggers are elevation 0. The battle is
  `trainerbattle_no_intro` from a coord script, so `VAR_LAST_TALKED` is set to Tabitha first (without it the game
  stopped as the battle started; found in the headless replay).
- **A Pokémon lent for one battle** (`src/jade_rogue.c`): `special JadeRogue_SetupFairFight` puts Tabitha's team size
  for this difficulty (`GetTrainerPartySizeFromId`) in STR_VAR_1, one fewer in STR_VAR_2 and `VAR_0x8005` (for
  `special ChoosePartyForBattle`, which is `waitstate`: the party menu resumes the script), Zorua's level in
  `VAR_0x8006`. After `SavePlayerParty`, the choice and `ReducePlayerPartyToSelectedMons`,
  `special JadeRogue_AddPartnerZorua` shifts the chosen ones down a slot, makes Zorua in slot 0 with
  `CreateMonFromTemplate` (not `createmon`, whose player side counts as a gift and uses up the area) and marks it by
  personality (`JadeRogue_SetPartnerMon`). `ReturnFromBattleToOverworld` calls `JadeRogue_EndPartnerBattle` before the
  Nuzlocke end: each chosen Pokémon is written over its saved copy (matched by personality, so switches, evolutions and
  deaths carry over), then `LoadPlayerParty`. While marked, `JadeNuzlocke_IsDeathFaint` and `JadeNuzlocke_OnBattleStart`
  skip it and `TryEvolvePokemon` passes over it. The mark lives in EWRAM, which is fine: a reset mid-battle goes back
  to the last save, made before the scene with the player's own party.
- **Test builds have their own `gTrainers`** (`src/data.c` `#if !TESTING`), so a test can't read real team sizes;
  compare with the same lookup. In battle tests the party is `PLAYER_PARTY` (the runner's copy, put into gParties
  when the battle starts) and test Pokémon share one personality unless their nature or gender differs.

#### Rogue Zorua, meeting 7: Sky Pillar (G10-i)
- `JadeRogue_EventScript_SkyStandIn` in `data/scripts/jade_rogue.inc` (after meeting 6). Stage 12 `JADE_ROGUE_STANDIN`.
  Vanilla's `SkyPillar_Top_EventScript_AwakenRayquaza` (the 14,9 trigger) goes there first at stage FAIR. The scene
  ends by setting vanilla's vars as the awakening would (`VAR_SOOTOPOLIS_CITY_STATE` 5, `VAR_SKY_PILLAR_STATE` 1,
  `VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE` 1), but never removes the real Rayquaza (`LOCALID_RAYQUAZA_SLEEPING`, 14,7).
- Objects: Zorua (12,14, `FLAG_TEMP_12`), the plain fake (`OBJ_EVENT_GFX_RAYQUAZA`, 18,9, `FLAG_TEMP_13`) and the
  powered-up fake (`OBJ_EVENT_GFX_JADE_RAYQUAZA_WILL`, 18,9, `FLAG_TEMP_14`); `JadeRogue_EventScript_SkyPillarSetup`
  (meeting 4's) hides all three on every load. Zorua is swapped for the fake with `hideobjectat`/`showobjectat`.
- **Rayquaza's frames** (`sAnimTable_Rayquaza`): south/north = coiled asleep, west = coiled with its mouth open,
  east = upright, walking north = flying up. So `walk_in_place_slow_left` stirs it, `walk_in_place_right` stands it
  up without leaving the ground, `walk_in_place_slow_down` puts it back to sleep.
- **The green outline** is its own object (`graphics/object_events/pics/pokemon_old/jade_rayquaza_will.png`, made by
  `jade/art/drafts/rayquaza_will/make_will.py` from `rayquaza_cutscene.png`): the 5 frames with a 2px ring in indices
  1 (inner, pale lime) and 7 (outer, green), which vanilla's Rayquaza never uses, and its own palette
  (`jade_rayquaza_will.pal`, a copy of `npc_3.pal` with those two changed; tag `OBJ_EVENT_PAL_TAG_JADE_RAYQUAZA_WILL`
  0x1174), so the tint can't touch the real Rayquaza, which shares NPC 3 with the item ball.
- **`special JadeRogue_PulseObjectGreen`** (`waitstate`; local id in `VAR_0x8004`): a task blends that object's
  palette (`gSprites[...].oam.paletteNum`) toward `RGB(12,31,12)` and back with `BlendPalettes`, twice, peaking at
  11/16 over 16 frames each way, then restores it and resumes the script.
- **After the scene:** `JadeRogue_EventScript_SkyPillarKeepAsleep`, called last in Sky Pillar Top's OnTransition, keeps
  the sleeping one shown and vanilla's battle Rayquaza (`FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL`, 14,6, shown from
  `VAR_SKY_PILLAR_STATE` 2) hidden from stage STANDIN. The sleeping one's talk script,
  `JadeRogue_EventScript_RayquazaSlumbers`, says it sleeps (before STANDIN it does nothing, as vanilla's 0x0).
  The Theta-Deoxys story will lift this.
- **A 64x64 object's footprint is its one tile:** the coiled frame is drawn at rows 16-45 of the canvas, whose bottom
  sits on the object's tile, so the body shows over x 13-15, y 5-6 with only 14,7 solid. `JadeRogue_EventScript_SkyPillarOnLoad`
  (Sky Pillar Top's ON_LOAD, from STANDIN while the sleeping one is shown) calls `special JadeRogue_BlockSleepingRayquaza`
  (`MapGridSetMetatileImpassabilityAt` on those six tiles), and six sign bg_events there run the slumber text.
  Expansion gives every object a shadow at its canvas bottom (`OW_OBJECT_VANILLA_SHADOWS FALSE`): `OBJ_EVENT_GFX_RAYQUAZA`
  and the WILL fake have `SHADOW_SIZE_NONE` (vanilla had none), or it floats two tiles above its shadow.
- **After the fly-off the scene warps the player to Sootopolis (43,32, Fly's landing tile)**, where vanilla's
  `SootopolisCity_OnFrame` (`VAR_SKY_PILLAR_STATE` 1) starts the Rayquaza scene. `fadeinbgm` must come before the
  `warp`: the warp waits for the music to stop, which a temporary `fadeoutbgm` never does, and the game hangs (found
  in the headless replay).

#### Rogue Zorua, meeting 8: Sootopolis (G10-j)
- `JadeRogue_EventScript_SootopolisJoin` in `data/scripts/jade_rogue.inc` (after meeting 7). Stages 13
  `JADE_ROGUE_WAITING` (only with the party and every box full) and 14 `JADE_ROGUE_JOINED`.
- **Trigger:** `SootopolisCity_OnFrame`'s entry `VAR_JADE_ROGUE_ZORUA` == STANDIN, placed **after** vanilla's
  `VAR_SKY_PILLAR_STATE` 1 entry: arriving from meeting 7, vanilla's Rayquaza scene runs first (state 1), and its end
  (state 3, white-fade warp to 43,32) lets ours run as soon as the warp ends. The first matching entry wins.
- **Object:** Zorua at 44,32 (`LOCALID_SOOTOPOLIS_ROGUE_ZORUA`, `FLAG_TEMP_11`), hidden by
  `JadeRogue_EventScript_SootopolisSetup` (end of Sootopolis's OnTransition) except at stage WAITING. The drop:
  `addobject` + `hideobjectat`, then `fly_up` (unseen), `set_visible`, `fly_down` (falls a screen's height, 8 px a
  frame). The follower stands on the player's tile after the warp, so 44,32 is free.
- **The Pokémon:** `special JadeRogue_GiveZorua` (`src/jade_rogue.c`): `CreateMonFromTemplate` +
  `GiveScriptedMonToPlayer`, **not** `givemon`/`createmon`, which call `JadeNuzlocke_OnGiftMon` and would use up
  Sootopolis's catch. VAR_RESULT is the usual `MON_GIVEN_TO_PARTY` / `_PC` / `MON_CANT_GIVE`; the script copies it to
  `VAR_TEMP_0` before the texts. The Condensed Will's icon shows with `showitemdescription` (`VAR_0x8006`).
- **Catch moment** (the same for party and PC): `jump_in_place_left` + `enter_pokeball` (the follower's movement action:
  white flash, affine shrink, a few frames of ball graphic, then invisible; on a non-follower object it shows the plain
  Poké Ball and restores the species graphic before hiding), `removeobject`, then three `SE_BALL` wobbles and
  `SE_RG_BALL_CLICK`. The ball in the data stays `BALL_MOON`.
- Boot `jade play --sooto` (mode 8) below.

#### Lisia's introduction (goal 7)
- `data/scripts/jade_lisia.inc`; `SlateportCity_OnTransition` calls `JadeLisia_EventScript_SlateportSetup`. The
  ORAS Slateport show, staged as a fan meet-up outside the POKéMON FAN CLUB (door 4,26) with a TV crew
  interviewing Lisia (Emerald has no Contest Hall there; user, 2026-12-21), ending with TM Dazzling Gleam (`JadeGifts_EventScript_LisiaDazzlingGleam` in `jade_gifts.inc`) instead of the Contest Pass.
- Armed from the Devon Parts delivery (`FLAG_DELIVERED_DEVON_GOODS`) until `FLAG_JADE_GIFT_TM_DAZZLING_GLEAM`:
  setup sets `VAR_TEMP_9` to 1, and coord events at x 16-20, y 5 (the north exit) start the scene.
- The show's 10 objects in Slateport's `map.json` (`LOCALID_SLATEPORT_LISIA*`) are hidden by temp flags set on every
  load: `FLAG_TEMP_1D` (the reporter 3,27, Lisia 4,27, Ali 5,27, the cameraman 6,27, four fans at 2-3,28-30) and
  `FLAG_TEMP_1E` (two Ace Trainers, templates 14,13 and 15,13 below the north exit). The scene adds the Ace Trainers
  there; once they have run off-screen it removes them, moves their templates into the crowd (`setobjectxyperm` 5,30
  and 6,30) and clears both flags, so the whole crowd spawns as the camera nears it (`UpdateObjectEventsForCameraUpdate`
  spawns objects 2-4 tiles outside the screen). The player walks 38 steps: column 18 down to row 16, column 17 down to
  row 29 (west of the POKéMON CENTER), row 29 west to the front-row gap at 4,29. `removeobject` hides them all at the
  end. An object added with `addobject` while its flag is set must stay within that range, or the next camera step
  removes it for good.
- **FRLG people don't exist in Emerald builds.** `include/constants/event_objects.h` names the FRLG overworld sprites
  (`OBJ_EVENT_GFX_COOLTRAINER_M`, `_F`, `BOY`, `ROCKER`… the block after the Green sprites) in every build, but their
  graphics are only compiled `#if IS_FRLG`. Placing one builds fine; spawning it calls through a NULL pointer and the
  game restarts (the first Lisia playtest, 2026-12-21). Emerald's Cooltrainers are `OBJ_EVENT_GFX_MAN_3` and
  `OBJ_EVENT_GFX_WOMAN_5`. `test/jade_map_objects.c` checks every Emerald map's objects.

#### The Theta chapter (G10-k; post-game; T0–T4, T9, T10 built 2026-12-24)
- Plan, stages and chunks: `jade/docs/design/THETA_CHAPTER.md`; flow 97; quest blocks `QUEST_DRAFTS.md` §5.
- **State:** `VAR_JADE_THETA` (0x40B8) holds the stage (`JADE_THETA_*`, `include/constants/jade_theta.h`, included
  by `data/event_scripts.s`); `VAR_JADE_THETA_STEPS` (0x40BB) counts steps toward the next call. Scripts:
  `data/scripts/jade_theta.inc`; engine: `src/jade_theta.c`.
- **The two calls:** `JadeTheta_GetStepScript` runs on every field step, right after the League's calls in
  `TryStartStepCountScript` (`field_control_avatar.c`). At stage NONE with `FLAG_SYS_GAME_CLEAR` it counts to 300
  (Prof. Cozmo); at ANALYSING to 500 (the Space Center's Director). Steps count anywhere and the call rings
  anywhere: **quest calls ring wherever the player is; only a call that starts its own countdown (the League's
  challenger call) waits for a town, city or route** (user, 2026-12-24, G19-h). The call's script (`pokenavcall`) moves the stage on (CALLED, URGENT) and the
  counter goes back to 0. A save that cleared the game before this build starts counting at its first step.
- **Key items:** `ITEM_METEOR_SAMPLE` (927) and `ITEM_SPACE_SUIT` (928), `POCKET_KEY_ITEMS`, importance 1, icons
  drawn by `item_icon.py draw meteor_sample` / `space_suit` (`item_icon_recipes.py`).
- **Meteor Falls (T1):** Cozmo (`LOCALID_METEOR_FALLS_THETA_COZMO`, 25,13, FLAG_TEMP_13) and his wife (27,13,
  FLAG_TEMP_14) stand in 1F 1R from CALLED to DELIVER (`JadeTheta_EventScript_MeteorSetup`, ON_TRANSITION). The den is
  B1F 2R's top ledge: the Shelgon (4,4, FLAG_TEMP_11, a static at `JadeTheta_ShelgonLevel()`: 55/61/66, read by
  `special JadeTheta_GetShelgonLevel` into `VAR_0x8004` for `createmon`) shows at FETCH; caught or defeated gives
  DEN_CLEAR and the sample's item ball (4,3, FLAG_TEMP_12) until it is picked up. A loss leaves FETCH.
- **The Space Center (T2, T3):** 2F, `JadeTheta_EventScript_SpaceCenterSetup` (ON_TRANSITION): the Director (9,2,
  FLAG_TEMP_11) from DELIVER on; at URGENT the staff (7–8,2), Cozmo (10,2) and the disguised scientist (6,3) for the
  ON_FRAME `JadeTheta_EventScript_Briefing`, which swaps the disguise for Zinnia (6,3) and Whismur (5,3) with
  `addobject` (FLAG_TEMP_16/17 are never cleared by the setup), sends them down the stairs, gives the SPACE SUIT and
  sets TO_PILLAR. The player is walked from the stairs (13,1) to 12,3, so the scene must stay within x 5–19 on screen.
- **Sky Pillar's summit (T4):** `JadeTheta_EventScript_SummitSetup` (ON_TRANSITION, after the rogue arc's
  KeepAsleep) shows Zinnia (14,9, FLAG_TEMP_15) and Whismur (13,9, FLAG_TEMP_16) from TO_PILLAR to PROVEN, with the
  sleeping Rayquaza (14,7); at PROVEN Rayquaza is awake (faces east) and talking to it goes to
  `JadeTheta_EventScript_SummitRayquaza` (from `JadeRogue_EventScript_RayquazaSlumbers`). The ON_FRAME scene at
  TO_PILLAR walks the player from the stairs (16,14) round the cracks to 14,11, pans the camera up two tiles, and ends
  in `trainerbattle_no_intro TRAINER_JADE_ZINNIA` (VAR_LAST_TALKED set to her first). A loss whites out and replays it.
  The win gives `ITEM_MEGA_RING` (Mega Evolution for the player: `HasPlayerUnlockedGimmick` checks the bag), heals,
  sets PROVEN. **Zinnia the trainer:** id 865, class `TRAINER_CLASS_LOREKEEPER` (appended to the class enum, 50
  money, Ultra Ball, `MUS_VS_CHAMPION` in `GetBattleBGM`), pic `TRAINER_PIC_ZINNIA` (`graphics/trainers/front_pics/zinnia.png`), the user's second, lower-resolution AI image (80x80 grid sampled 1:1, 15 colours, 8 rows and 5 columns of cloak and legs dropped so she stands 61 tall, the face untouched), by `jade/art/drafts/trainer_pics/zinnia_pic.py` (source in its git-ignored src/); Normal 5 in
  `trainers.party`, Hard and Radical 6 in `trainers.json`. A trainer Mega-evolves when it holds its stone.
- **Quest 4 (T9):** `JadeTheta_IsLegendDone(species)`: caught (the Pokédex), or defeated in a Nuzlocke run (vanilla's
  `FLAG_DEFEATED_KYOGRE/GROUDON` are set on a catch too). At stage DONE the first step with both done runs
  `JadeTheta_EventScript_DistantRoar` (anywhere) and sets ROAR. The summit is empty from DONE on except at ROAR,
  where vanilla's battle Rayquaza (14,6) waits unless `FLAG_DEFEATED_RAYQUAZA`; vanilla's
  `SkyPillar_Top_EventScript_Rayquaza` goes to `JadeTheta_EventScript_RoarRayquaza` ("RAYQUAZA remembers you!",
  Lv70). Caught: RAYQUAZA_DONE; defeated in a Nuzlocke run: RAYQUAZA_DONE too. **The 500-step returns:** a won
  battle with Kyogre (Marine Cave), Groudon (Terra Cave) or that Rayquaza calls `special JadeTheta_OnLegendDefeated`
  (VAR_0x8004 = species); outside a Nuzlocke run `VAR_JADE_LEGEND_RETURN` (0x40DB; bits 0-2 pending, the rest a
  step count shared by all) clears their `FLAG_DEFEATED_*` 500 steps after the last defeat. Kyogre and Groudon then
  come back the vanilla way: the Weather Institute 2F scientist starts abnormal weather for the one not defeated.
- **Birth Island (T10):** `BirthIsland_Exterior_EventScript_TryShowDeoxysPuzzle` hides the triangle before
  RAYQUAZA_DONE. Its Deoxys is vanilla's (Lv30, no item; the expansion's 3 perfect IVs for legendaries already give
  the user's "3 random IVs of 31"); no Cosmic Rune on its catch any more.
- **Boots:** `play --cozmo` (Route 114, the call one step away), `--spacecenter` (1F, holding the sample at
  DELIVER), `--briefing` (1F, at URGENT), `--zinnia` (Sky Pillar 5F below the stairs, at TO_PILLAR), `--roar` (the
  same place at DONE with Kyogre and Groudon caught); headless replays `jade/tools/shot/theta_*.txt` (the first Up of a replay
  only turns the player).
- Tests: `test/jade_theta.c`.
- **T5, Rayquaza joins and takes off (built 2026-12-25):** talking to Zinnia at PROVEN
  (`JadeTheta_EventScript_SummitZinnia`): Yes; a full party picks one for the PC (`special ChoosePartyMon`, then
  `JadeTheta_SendChosenMonToPC`, VAR_RESULT FALSE if the boxes are full); `special JadeTheta_RayquazaJoins` (Lv70,
  IVs 31, Adamant, Dragon Ascent/Dragon Dance/Dragon Rush/Extreme Speed, in front) marks it with
  `JadeRogue_SetLentPartnerMon`: meeting 6's partner rules (no Nuzlocke death, no evolving, not counted alive) but
  `JadeRogue_EndPartnerBattle` leaves it in the party, so it lasts through T7's battles; `JadeTheta_RayquazaLeaves`
  takes it out. The take-off: Zinnia steps aside by where the player talked from, the player walks to 14,8,
  Rayquaza's coiled frame (`walk_in_place_fast_left`), the player hops and turns invisible, `hideobjectat` the
  Rayquaza and `addobject` the ride (`OBJ_EVENT_GFX_JADE_RAYQUAZA_RIDE`, 14,7, FLAG_TEMP_17, inanimate; one 64x64 frame,
  Rayquaza coiled, from `py -I jade/art/drafts/space/ride_coiled.py` then `ride_ow.py`), which walks up off the screen into `fadescreenspeed FADE_TO_WHITE`; the
  meteor run then fades in from white (it skips its own fade-out when the screen is already faded). **Returning to
  the field keeps objects' state** (invisible, frame), so after the run the script shows Rayquaza (upright:
  `walk_in_place_right`) and the player again. Until T7: the Nuggets (`JadeTheta_EventScript_GiveRunLoot`), a
  stand-in line, Rayquaza leaves. Boot `play --ride` (5F, then a warp to 14,10 below Zinnia, PROVEN, the full
  party); headless `jade/tools/shot/theta_ride.txt`.
- **The meteor run (T5b, built 2026-12-25; about 120 s clean since 2026-12-26, `RUN_LENGTH` in `jade/tools/meteor_run_gfx.py`):** `src/jade_meteor_run.c`, `include/jade_meteor_run.h`,
  `special JadeMeteorRun_Start` (`waitstate=1`; it fades the field out, runs its own screen
  on the soaring screen's skeleton, then `CB2_ReturnToFieldContinueScriptPlayMapMusic` continues the calling script
  with VAR_RESULT = % HP lost, VAR_0x8004/8005 = Nuggets/Big Nuggets for the script to `giveitem`, VAR_0x8006 =
  restarts; the % is also kept in `VAR_JADE_METEOR_DAMAGE` (0x40DC, a free var), and `special
  JadeMeteorRun_ApplyDamage` (for T7) takes it off the party lead's HP on Radical only, never below 1). BG3 the
  cutscene backdrop (static), BG2/BG1 two star layers drawn in code (the near one's stars turn to streaks in the
  rush), BG0 the HUD (row 1: progress bar with the purple goal, the A icon and the boost meter; row 2: HP, the bar scaled to the difficulty's max; tiles
  drawn in code), the Nugget counts top right (item icon sprites + a FONT_SMALL "xN" window, each shown from its
  first pickup) and the message box (vanilla frame, BG palette 13) with the intro's 4 pages and the HP-out page. The 96-tall ride is five OAM pieces (64x64, 64x32, three
  16x32) on an 80x96 canvas, the plain frame centred in it; normal flight at y 96 (rows 0-63 on screen), Dragon
  Rush up to y 64 and back (RUSH_RISE/HOLD/FALL); it smashes every rock. Rocks by a fixed wave table keyed on
  travel; each rolls its loot as it appears (`JadeMeteorRun_RollLoot`: 5% gold, which turns medium with the gold
  palette; 30% of medium a Nugget, 10% of big a Big Nugget; nothing marks the plain ones), paid only when the
  rush breaks them. A hit costs 10/20/30 HP by size, out of `JadeMeteorRun_MaxHp` (200 Normal and Easy, 150 Hard,
  130 Radical), then 90 frames of grace; at 0 HP a fade to black,
  everything back to the start (Nuggets lost) and the HP-out box. The last METEOR_RUN_APPROACH units: no new rocks,
  the great meteor grows (affine, double size) from the top; full bar: white fade. Music `METEOR_RUN_MUSIC`.
  **Graphics and waves are generated:** `py -I jade/tools/meteor_run_gfx.py` reads `jade/art/drafts/space/` and
  writes `graphics/jade_meteor_run/*.bin` and `src/data/jade_meteor_run.h` (run it again after changing an art
  draft or the wave rules). Boot `play --meteorrun` (Route 101 on Hard, the run at once, then the damage, restarts and the
  Nuggets given, and another go);
  headless `jade/tools/shot/meteor_run.txt` (`wait none`: frames from boot). `render_shot.py` draws affine sprites
  through their OAM matrix (scaled, double size) since 2026-12-25; before that it drew them at their own size. Tests `test/jade_meteor_run.c`.
  Where it starts and ends in the story is T5 and T6's job: T5's take-off calls the special, T6 warps into space.
  `JadeMeteorRun_SetNext(cb)` makes the run's end go to `cb` instead of the field (once; T6 uses it).
- **The space cutscene (T6, draft B, built 2026-12-25):** `src/jade_theta_space.c`, `include/jade_theta_space.h`.
  `special JadeThetaSpace_StartAfterRun` (the take-off's) runs the meteor run and then the cutscene from its white
  fade; `special JadeThetaSpace_Start` runs the cutscene alone (both `waitstate=1`); it ends on black and returns
  through `CB2_ReturnToFieldContinueScriptPlayMapMusic`. Music `MUS_AWAKEN_LEGEND`. The steps, all on the meteor
  run's backdrop (BG3): Rayquaza with the rider, side on (the user's art, 128x128 as four 64x64 sprites) roars at the
  great meteor (top left); Mega Evolution as the battle does it (the particles, `SE_M_MEGA_KICK` x3, the yellow
  pulse, `SE_M_SOLAR_BEAM` and the Mega Stone orb, then white; the orb glows *behind* Rayquaza, since a see-through
  sprite blends only with backgrounds and Rayquaza turns white instead); under the white the Mega side view and the
  Mega cry, a shake and the Mega symbol (above the head, SYMBOL_X/Y, user); the great meteor nears through all the
  side views (`ApproachGreat`: 1x to 1.75x, growing with the square of the time, user); then a white cut to the attack scene: BG2 Dragon Ascent's own BG_COSMIC
  (`cosmic.png` tiles, blended 6/16 toward RGB(21,31,27) like the move), sliding, the great meteor at 2x, and BG1
  the user's two diagonal dash frames (one 19x17-tile map each, 431 tiles shared, swapped every 4 frames with the
  map copied in VBlank) sweeping from bottom right to the meteor; the hit (`SE_M_MEGA_KICK2`, shake,
  `SE_M_EXPLOSION`, white); then the face-off: the meteor's shards fly out, the Mega back view rises from below and
  Theta-Deoxys (its battle front) fades in from white above with its cry; fade to black. Graphics are generated:
  `py -I jade/tools/theta_space_gfx.py` reads the drafts made by `py -I jade/art/drafts/space/mega_draft.py`
  (from the user's images in the git-ignored `src/`) and writes `graphics/jade_theta_space/*.bin` and
  `src/data/jade_theta_space.h`. Boot `play --space` (Route 101, the cutscene at once, then another go); headless
  `jade/tools/shot/theta_space.txt`. Draft A (`t6_mock.py`, the run's own sprites) stays a storyboard only.
- **The Theta-Deoxys battle (T7, built 2026-12-25):** `src/jade_theta.c` ("T7"). The take-off's
  `special JadeTheta_StartSpaceAndBattle` (`waitstate=1`) runs the meteor run, then the cutscene, whose end hands
  over (`JadeThetaSpace_SetNext`) to `CB2_StartDeoxysBattle`: keeps the run's loot counts (VAR_0x8004-0x8006) for
  the catch; `JadeTheta_CreateDeoxys` (`SPECIES_DEOXYS_THETA`, Lv70/77/84 by difficulty, the Cosmic Rune, Psycho
  Boost, Cosmic Power, Recover, Giga Impact, random IVs raised until 4 are 31); the partner Rayquaza becomes
  `SPECIES_RAYQUAZA_MEGA` (`JadeTheta_SetRayquazaForm`, so Delta Stream starts at once; no Mega button, it is
  already Mega); the run's Radical HP loss; `FLAG_JADE_THETA_BATTLE` (0x881) and `WE_FLAG_NO_RUNNING`; a
  `BATTLE_TYPE_LEGENDARY` battle with `MUS_RG_VS_DEOXYS`. `JadeTheta_IsDeoxysBattle()` (the flag, a wild battle)
  is checked by: `jade_rogue.c` (the 1% HP floor, `JadeTheta_DeoxysHpFloor`, through the rogue clamp but without
  its flee), `battle_script_commands.c` (any ball catches at the floor; after a missed throw an empty ball
  pocket gets a Cherish Ball, `JadeTheta_TopUpBalls`; no party-swap prompt, so a full party sends Deoxys to the
  PC; `jumpifnowhiteout` also jumps when `JadeTheta_IsReplayLoss()`, so a replayed loss costs no money and says
  nothing of it), `battle_setup.c` (`BATTLE_ENVIRONMENT_SPACE`) and `jade_nuzlocke.c` (not an area-rule
  battle; `battle_end_turn.c` `ENDTURN_JADE_CATCH_PROMPT`: once Deoxys is at its floor, every turn's end says "The wild
  Deoxys can barely move! Now's the chance: throw a Poké Ball!", puts the action cursor on BAG and the bag on the
  Poké Balls pocket, `JadeTheta_ShouldPromptCatch`). Caught, Deoxys is stored as `SPECIES_DEOXYS_NORMAL` holding the rune (Theta is its battle forme, G6-f).
  `CB2_EndDeoxysBattle` puts Rayquaza back, clears the flags, then: caught: back to the script; lost in a Nuzlocke
  run: a normal white-out (the run is lost, O9); otherwise lost: the party is healed and the cutscene plays again
  from black (`CB2_JadeThetaSpace_FromBlack`), then the battle. Zinnia gives a Cherish Ball before the take-off if
  the bag has no balls (`special JadeTheta_GiveCherishBallIfNoBalls`). The battle backdrop
  (`BATTLE_ENVIRONMENT_SPACE`, A13; also the simulation chamber's battles, G34) is `graphics/battle_environment/jade_space/`, written by
  `py -I jade/tools/theta_battle_bg.py` from `jade/art/drafts/space/battle_space_bg.png` (446 tiles, 3 palettes at
  BG palette 2-4, an empty entry layer, `PLAIN_BATTLE_INTRO_SLIDE`). Since 2026-12-31 `battle_bg.py` reads the user's newer image with more of
  the Earth (`src/space_earth_full.png`, git-ignored), used exactly as it is (`FULL = True`: no shift, no watermark patch,
  no rows repeated, no stars cleared; user, 2026-12-31). It has 586 distinct tiles; BG3 holds 512, and a
  tileset filling all 512 froze the battle at its start (2026-12-31), so `theta_battle_bg.py` keeps it to 500
  (`MAX_TILES`): `merge_near_duplicates` draws the tiles closest to another (in colour, under their palettes) with that
  one: no cell moves, 758 of 38,400 pixels change slightly. Stars may show through Mega Rayquaza's frills
  again (they were cleared before). Vanilla's background fades cover BG palettes 1-3
  only, so in space battles `GetBattlePalettesMask`, `AnimTask_BlendColorCycleExclude` and `LaunchBallFadeMonTask`
  (the send-out flash) add palette 4, or its tiles stayed dark in the flash; the stars behind the player's Pokémon
  (x 36-107, y 36-79) are cleared from the picture, since they showed through Mega Rayquaza's frills. No enemy shadow
  in space (`SpriteCB_EnemyShadow`). In this backdrop the player's back pic is the
  suited one (`TRAINER_PIC_BRENDAN_SPACE` / `TRAINER_PIC_MAY_SPACE`, `PlayerGetTrainerBackPicId`), written by
  `py -I jade/art/drafts/space/suit_back.py` (a palette remap of each back pic with a drawn helmet; May's throw frame
  hides the arm behind the helmet) and copied to `graphics/trainers/back_pics/brendan_space.png` and `may_space.png`. Boot `play --theta`: the summit with Rayquaza joined, an optional empty ball pocket (for the
  Cherish Ball), then the cutscene and the battle, again and again. Tests: `test/battle/jade_theta_deoxys.c`
  (floor, catch, Mega Rayquaza, no money lost) and `test/jade_theta.c` (Deoxys by difficulty, Rayquaza's forme,
  the Cherish Ball).
- **Space Terrain (built 2026-12-25, reusable):** `src/jade_space_terrain.c`, `include/jade_space_terrain.h`. It is on
  in **any battle whose environment is `BATTLE_ENVIRONMENT_SPACE`**, so a later space battle gets it by setting that
  environment. A field bit, `STATUS_FIELD_JADE_SPACE` (`gFieldStatuses` bit 8), set at battle start in
  `TryFieldEffects` (the overworld-weather step), together with permanent sun (`overworldWeatherPresent`): `TryChangeBattleWeather` fails for everything except
  **Delta Stream**, whose strong winds replace it; when they end (`TryClearPrimalWeather`), `JadeSpace_TryRestoreSun`
  (battle_util.c) brings the sun back with `BattleScript_JadeSpaceSunReturns` ("The harsh sunlight of space is back!"); `TryChangeBattleTerrain` fails
  too. Script `BattleScript_JadeSpaceTerrainStarts` ("The battle is in space! Space Terrain is in effect!", then the
  sun's text). Rules, each a small function the engine calls:
  `JadeSpace_IsMoveBanned` (the canceler beside the sky-battle one, `BattleScript_JadeSpaceMoveFailed` "But it can't
  work in Space Terrain!"; the AI scores these -20): weather moves, Weather Ball, terrain moves, Terrain Pulse,
  Steel Roller, sound moves, wind moves (the expansion's wind flag plus Air Slash, Ominous Wind, Silver Wind, Razor
  Wind), Ground moves except Thousand Arrows and Thousand Waves. `JadeSpace_AccuracyStageCut` (`GetTotalAccuracy`,
  after Unaware): Normal or Fighting contact moves -1 stage. `JadeSpace_EvasionStageBonus`: Flying types and Levitate
  +1 evasion stage (ignored like stages, e.g. by Keen Eye). `JadeSpace_PowerModifier`
  (`CalcMoveBasePowerAfterModifiers`): Vacuum Wave ×1.5, Ice and Rock ×1.1. `JadeSpace_ModifySpeed`: Psychic types
  ×1.05. `JadeSpace_ModifyMoveType`: Water moves become Ice (`GetDynamicMoveType` wraps the original, so they also
  get the Ice ×1.1; the move menu shows Ice). Info menu: three entries (Space Terrain, Space: moves, Space: aim) with
  a ringed-planet icon (`battleinfo_icons.py`). Tests: `test/battle/jade_space_terrain.c` (13).
- **The way home (T8, built 2026-12-25):** after the catch `CB2_JadeTheta_HomeText` (`src/jade_story_text.c`,
  `JadeStoryText_Start(pages, count, next)`: centred white pages on black, A or B turns the page, reusable;
  `JadeStoryText_StartPages` takes `struct JadeStoryPage` pages, which may carry **glimpses**: the text moves to the
  top two rows and full-width 30x15-tile map pictures follow each other below it on BG1 (140 frames each, a quick cut
  through black), with 20 shard sprites falling over them like ash; each picture shows once and after the last the
  page turns by itself, ignoring A/B (user, 2026-12-26: no cycling, no waiting for a press)) tells of the meteor's end, **the
  shards that rained down with Mega energy** (user, 2026-12-26: the sign that Mega Stones are scattered over Hoenn;
  glimpses of Littleroot, Fortree and Mossdeep, made by `py -I jade/tools/theta_glimpse_gfx.py` from
  `mapview.render_map` into `src/data/jade_story_glimpses.h`, preview `jade/art/drafts/space/glimpse_preview.png`)
  and Rayquaza's dive back to Sky Pillar, then returns to the take-off's script, which goes on in
  `JadeTheta_EventScript_Home`: Zinnia and Whismur (moved to 14,10 and 13,11 facing up at the take-off's white,
  `JadeTheta_EventScript_HomePlaceZinnia`; Whismur's own 13,9 is boxed in by rocks) see vanilla's Rayquaza drop
  in (`fly_up`, `set_visible`, `fly_down`, camera shake), the player hops off; her thanks (no stage directions in
  brackets: user, 2026-12-26); Rayquaza looks up at the debris, leaves the party (`JadeTheta_RayquazaLeaves`, which
  also calls `UpdateFollowingPokemon`, or the follower object kept Rayquaza's look for one step) and flies off; the
  Space Center Director's PokéNav call; the Master Ball; the run's loot (`JadeTheta_EventScript_GiveRunLoot`); Zinnia
  and Whismur walk the summit's walkable path (12,11 down the stairs to 12,15/16) off the bottom of the screen
  (O14 is still open) and the stage becomes `JADE_THETA_DONE`. Script movements ignore collision, so every NPC
  path here is checked against the layout's collision bits. Nothing stays behind once Rayquaza flies off: `special
  JadeRogue_UnblockSleepingRayquaza` frees the six tiles `JadeRogue_BlockSleepingRayquaza` made solid on load, and
  the map's sign events there (`JadeRogue_EventScript_RayquazaSlumbers`) stay silent while
  `FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA` is set (the removeobject sets it), on this visit and every later one. `special JadeTheta_ShowHomeText` (`waitstate=1`)
  fades out and shows the same pages from a script. Boot `play --home` (the summit with Rayquaza joined and loot of
  3 Nuggets and a Big Nugget, then the pages and the scene); headless `jade/tools/shot/theta_home.txt` (it ends by
  walking up through Rayquaza's spot and pressing A), `theta_shards.txt` (the shard page)
  (and `theta_battle.txt` on `--theta`: the suited intro, Space Terrain's texts, the info menu).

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

### Theta Deoxys and Cosmic Reversion (G6-f)
- **Theta Forme** (`SPECIES_DEOXYS_THETA`, appended after `SPECIES_CUSTOM_START`, in `sDeoxysFormSpeciesIdTable`;
  entry after Deoxys-Speed in `gen_3_families.h`) is Deoxys's primal-like forme. Placeholders until the user sends
  them: Normal Forme's stats, types and learnsets; its pictures started as copies of Normal Forme's. `.isPrimalReversion` like Primal Kyogre (upstream's
  `test/species.c` requires it of a Primal Reversion target; it also keeps Theta out of random mons), but
  `battle_gimmick.c` draws no Alpha/Omega mark on its healthbox. Its front, back and icon are its own files,
  `graphics/pokemon/deoxys/theta/` (declared in `src/data/graphics/pokemon.h`, Jade block after Deoxys's icons;
  GBA-style sprite configs fall back to Normal Forme's), drawn with Normal Forme's palettes, with the user's Theta
  markings (2026-12-23).
- **Theta's shifted formes** (`SPECIES_DEOXYS_THETA_ATTACK`, `_DEFENSE`, `_SPEED`, after Theta in `species.h` and
  `sDeoxysFormSpeciesIdTable`; entries after Theta's in `gen_3_families.h`) are copies of the standard formes'
  entries (stats, types, learnsets, overworld) with Cosmic Reversion and Theta's markings: pictures and palettes in
  `graphics/pokemon/deoxys/theta/<forme>/` (the forme's palette plus peach and the darkest purple in free slots;
  Attack's two near-unused browns gave theirs, which is the editor's `vanilla_remap`). Not `.isPrimalReversion`
  (battle-only like the old shifts; the Deoxys form table keeps them out of random mons). Started from drafts
  generated from rules read off the user's Theta drawing, then polished by the user. The standard
  Attack/Defense/Speed Formes are vanilla again: Pressure (no `movepools.json` entry) and no form changes
  (`sDeoxysNoFormChangeTable`; vanilla's Meteorite rows are gone).
  Edit with the battle sprite editor: `jade.py surfedit --battle`
  (`battle_sprites.py`, page `jade/tools/surfedit/battle.html`): pencil, eraser, fill, colour picker, a 4×4
  "Restore to vanilla" brush (puts only changed pixels back), "mark changed pixels", mirror line,
  both animation frames at once (or one; "Revert this frame to vanilla" resets just the shown frame), normal/shiny view, an animated in-battle preview and a vanilla/now comparison. Only
  the sprite's 16 palette colours can be used (index 0 is clear); icons use the shared icon palette `pal0.pal`.
  It writes the PNGs directly (4-bit, palette kept); "Revert to vanilla" restores a picture from `expansion/1.18.0`
  (Theta from Normal Forme's, a shifted forme from the standard forme). Add a species to `battle_sprites.SPRITES` to edit it;
  the server loads that list at start, so restart `surfedit` after changing it.
- **The Cosmic Rune** (`ITEM_COSMIC_RUNE`, the last item; `HOLD_EFFECT_PRIMAL_ORB`, can't be tossed, its own icon (an indigo meteorite with a psychic-pink theta)
  from the `cosmic_rune` recipe of `jade/tools/item_icon_recipes.py`) works like the Blue Orb: a Normal Forme Deoxys holding it reverts on entry
  (`FORM_CHANGE_BATTLE_PRIMAL_REVERSION` row; `TryPrimalReversion` runs `BattleScript_ThetaReversion`: the Primal
  Reversion animation, which shows the Mega glow for an item other than the two orbs, and "Deoxys's Cosmic
  Reversion! It unleashed its full potential!"). Without the rune Deoxys is a plain Normal Forme with Protean
  (movepool page). Knock Off, Trick, Thief and the like can't take it from any Deoxys forme or give it to one: a
  clause in `CanBattlerGetOrLoseItem` like the Ogerpon masks, because the upstream check only reads the current
  forme's table. Catching Deoxys on Birth Island gave one until 2026-12-24; now the Theta chapter's Deoxys brings it
  (T7) and Birth Island's Deoxys holds nothing and shows up only once quest 4's Rayquaza is caught (G10-k, T10).
  `EventScript_JadeGiveCosmicRune` (only if the bag has none) is kept for that catch. The story Meteorite (Meteor Falls, Cozmo) is a plain key item
  now: its vanilla use (changing Deoxys's forme) is gone.
- **Cosmic Reversion** (`ABILITY_COSMIC_REVERSION`, after the Gen 9 abilities) is Theta's ability. A status move
  puts Deoxys in Defense Forme before it acts, and it stays there until its next move (another status move keeps
  it, no popup). A damaging move puts it in Attack Forme before the move and Speed Forme after it, so the next
  turn's order uses Speed Forme. The shifts go to Theta's own formes (above), which have Cosmic Reversion too. Losing the ability (Gastro Acid, Neutralizing Gas, Core Enforcer, Skill Swap, Worry
  Seed, Simple Beam, Entrainment; Mummy, Lingering Aroma and Wandering Spirit too, though no Gen 1-3 species has
  them) puts a shifted Deoxys back in Theta Forme at once; switching out and fainting do too. Theta Forme comes back
  in without a second reversion. Every forme is Normal Forme again after the battle (`END_BATTLE` rows).
- **Where:** rows in the Deoxys form change tables (`form_change_tables.h`, `DEOXYS_COSMIC_REVERSION_*` macros):
  `FORM_CHANGE_BATTLE_BEFORE_MOVE_CATEGORY` like Stance Change (same canceler slot, so no change when Deoxys
  sleeps, flinches, is fully paralysed or hits itself in confusion), `FORM_CHANGE_BATTLE_AFTER_MOVE` with
  `MOVE_NONE` (Jade: any move) for Attack → Speed, and the new `FORM_CHANGE_BATTLE_ABILITY_LOST`.
- **Revert hooks** (`CosmicReversionNeedsRevert`, `battle_util.c`; script `BattleScript_CosmicReversionRevertAll`
  loops over all battlers): at `MOVEEND_FORM_CHANGE` before the after-move change (any move that took it), right
  after Neutralizing Gas's switch-in message, and at the end-of-turn form change step as a safety net. No
  `FORM_CHANGE_BATTLE_SWITCH_IN` rows: `switchinabilities` runs after every form change and would undo a shift.
- **Kept across its shifts:** `TryBattleFormChange` restores the battle's ability and types after
  `RecalcBattlerStats` when both species are Theta or a Theta forme (`IsCosmicReversionForm`). Otherwise reverting after Skill Swap would
  hand the ability back, and a Soak would be undone by the next attack. Stat stages stay as always. Power Trick,
  Power Split and Guard Split are recalculated away by any form change (upstream behaviour, Deoxys doesn't learn
  them).
- **Like Stance Change:** a move called by another (Metronome, Sleep Talk, Assist, Copycat) changes nothing. A
  Pokémon transformed into Deoxys (Transform, Imposter) never changes forme. A shifted forme *without* Cosmic
  Reversion counts as having lost it, which in game only happens by losing it. The standard formes have no form
  changes, so vanilla tests with Deoxys-Speed (`trace.c`) or Deoxys-Attack (`beat_up.c`) are unaffected.
- **AI:** no special logic. Its damage guesses use Deoxys's current forme, as they do for Aegislash.
- Tests: `test/battle/ability/jade_cosmic_reversion.c` (21), the rune gift's gate in `test/jade_gifts.c`. In game:
  `jade.py play --deoxys` (a double battle: a rune-holding Deoxys and Smeargle's Gastro Acid / Worry Seed / Simple
  Beam / Entrainment lead, Weezing's Neutralizing Gas and a Deoxys without the rune in the back; also R+Start >
  Scripts > Jade Deoxys test on a fresh party).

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

### Battle info menu (G21-g)

The L-button Battle Status menu is `src/battle_info.c` (expansion code, overview and detail reworked for Jade; flow 95
§6). What it may say about a foe goes through `BattleInfo_IsAbilityKnown` / `BattleInfo_GetShownItem`
(`include/battle_info.h`), fed by `PartyState.abilityShown` / `itemShown`, which `RecordAbilityBattle` /
`RecordItemEffectBattle` set. Don't read `gBattleHistory` for this: omniscient AI fills it on switch-in. A new
`enum BattleInfoLabels` entry needs a name/description in `sBattleInfoEffects` and, for its own picture, a line in
`LABEL_ICON` in `jade/tools/battleinfo_icons.py` plus `export` (else it gets the generic icon). The effect lists are
built per group: `BuildFieldEffects`, `BuildSideEffects(side)`, `BuildPersonalEffects(battler)`.

### Move info panel (G21-h)

L in the FIGHT menu opens `src/jade_move_info.c` (flow 95 §7) instead of the expansion's description box. Its damage estimate is `AI_CalcDamage` with `gAiLogicData->abilities` / `holdEffects` temporarily set to what the player knows (the battle info menu's reveal rules) and restored after; keep it that way rather than a second damage formula, so every engine change shows up in the panel. The estimate also saves and restores `gRngValue`/`gRng2Value` (Present rolls even in a dry run): anything new that calls the damage code outside a real hit must do the same, or opening a menu changes the battle's next roll. In doubles target selection the panel follows the cursor (`JadeMoveInfo_ShowTarget`). It draws on BG2 (alpha-blended) and a BG0 window and puts back every GPU register it touches; a new battle window must stay below BG0 tile 0x3F0 (the panel's BG2 tiles live at VRAM 0x7E00).

### Pokémon sizes (goal 23)
- Each Pokémon's size (`MON_DATA_JADE_SIZE`, `JADE_SIZE_M/S/L/XL`, 2 bits of `PokemonSubstruct0`) only changes how big
  its sprite is drawn. The rules are in `src/jade_size.c` (flow 99); the drawing is generic: `SetSpriteJadeScale(spriteId,
  scale 8.8, yShift)` in `sprite.c` makes `BuildOamBuffer` draw that sprite through a spare OAM matrix (its own matrix
  divided by the scale, or the scale with its flips), double-size when it grows. The sprite's own affine mode, matrix
  and position are never changed, so move animations, the send-out grow and the cry animations all run as before,
  scaled. `ResetSprite` clears it, so a new sprite in the slot starts at its own size.
- Who gets a scale is decided each frame: `JadeSize_SyncBattleSprites` (in `BattleMainCB2`) for battler sprites marked
  with `JadeSize_MarkBattlerSprite` where they are created (battle_controllers.c, reshow_battle_screen.c; never the
  trainer pictures `gBattlerSpriteIds` also holds), `JadeSize_SyncFieldSprites` (in `OverworldBasic`) for Pokémon
  object events. A new screen that shows a Pokémon sprite needs its own call to scale it.
- Move animations copy a battler's sprite (`CreateInvisibleSpriteCopy`: the stat-change and metallic shines' masks;
  `CloneBattlerSpriteWithBlend`: Double Team and others). Both call `CopySpriteJadeScale`, or the effect is drawn at M
  over a scaled Pokémon and it seems to shrink and grow (user's playtest, 2026-12-27).
- **monbg:** hundreds of move animations hide a battler's sprite and draw its picture on BG1/BG2 (`MoveBattlerSpriteToBG`),
  where no matrix applies. `JadeSize_DrawBattlerOnBg` draws it there already scaled (the matrix's own sampling), with
  tile (0,0) still 32 px left of and above the sprite's centre so every animation's BG offsets stay right; a grown
  picture spills over the tilemap's wrapped edges (columns 62-63, rows 30-31), cleared again in `ClearBattleAnimBg`.
  Transform and form changes reload the picture's tiles in vanilla order, so they call `JadeSize_RedrawBattlerOnBg`.
- **Baked pictures** (G23-f, flow 99): in battle a scaled Pokémon's picture is redrawn into its buffer by a
  Scale2x-based filter (in the frame's spare time, `JadeSize_BakeStep` from `AgbMainLoop`) and its sprite drawn with no
  matrix. New code that writes into `gMonSpritesGfxPtr->spritesGfx[position]` in battle must call
  `JadeSize_OnBattlerPicLoaded` (a Pokémon's picture) or `JadeSize_OnBattlerPicOther` (anything else), or a stale bake
  can land on it.
- Pitfall: `GetIllusionMonPtr` sets the illusion up on first call; per-frame code reads `gBattleStruct->illusion` instead.
- A grown follower one tile below the player sorts in front of them (lower on screen) and would hide them, so the field
  sync gives it a subpriority one past the player's.
- A map object can have a fixed size: `sSizedObjects` in `jade_size.c` (map, local id, size); the Dewford
  fisherman's Magikarp is L (G19-i).

### Quests (G19, flow 85)
- **Data:** the user writes quests on `jade.py quests` (`jade/input/quests.json`); `jade.py quests apply` compiles them
  into `src/data/jade_quests.h` and `include/constants/jade_quests.h`. `QUEST_*` is the quest's place in the file and
  its save slot: `jade/data/quest_ids.json` remembers the order and `apply` refuses a change to it (new quests go at
  the end). After editing quests.json by hand, the user reloads the page if it is open. Condition kinds the engine
  knows are in `compile_cond` (`quest_apply.py`); free-text ("other") conditions it knows are the `CUSTOM` list;
  anything else becomes "a script finishes it" and `quests check` says so. "the static X caught or beaten" (G19-t) is
  the placed static's `FLAG_JADE_STATIC_<n>_HIDE`, found by its comment in `flags.h`: set from a new game, cleared at
  each Hall of Fame for the ones not caught, set again on a catch or a win, so it suits quests that start after the Hall
  of Fame. After `placements apply` adds or moves a static, run `quests apply` again.
- **Quest checks must stay cheap (user, 2026-12-28: severe overworld lag):** the field looks at the quests all the time. Each "owns this
  Mega Stone" check read all 420 PC places, for every stone, at every step and every 16 frames: 12 to 13 frozen frames each time, standing still
  too. Now what the PC and party hold is read once (`ReadBoxes`) and kept until a script ends or a new screen opens (`JadeQuests_ForgetBoxes`,
  called by `SetMainCallback2`), and 4 quests are checked per frame. Never read the PC boxes from code that runs per frame or per step.
  `test/jade_quests.c` fails if, with a full PC, a step's check takes more than 1/8 of a frame or the one-time read more than one.
  To go through whole boxes use `GetBoxMonSpeciesAndItem` (`src/pokemon.c`): `GetBoxMonData` decrypts and encrypts the whole Pokémon
  for each question, about 1,100 cycles.
- **Engine** (`src/jade_quests.c`): state in SaveBlock1's `jadeQuests` (appended, 252 B). Hooks:
  `JadeQuests_OnTalk` (field_control_avatar.c, both places that set `gSpecialVar_LastTalked`), `JadeQuests_OnStep`,
  `JadeQuests_OnScriptEnd` (script.c), `JadeQuests_FieldUpdate` and `JadeQuests_HidePopup` (overworld.c,
  `DoCB1_Overworld`). An NPC giver's quest is taken when a talk with that object (map + local id) ends while it is
  unlocked, unless its last stage is done by then (never logged). A script can always start, set, finish or fail one
  (`quest_*` macros); a quest finished by script without being taken is never logged either. Rewards are the
  quest's script's job. Pop-ups need `FLAG_SYS_POKENAV_GET`; old saves and test boots catch up silently
  (`special JadeQuest_DebugCatchUp` in a boot script).
- **Map flag** (G19-p): a stage's place is `struct JadeQuestStage.mapSec`, written by `jade.py quests apply` from the stage's first map pointer (the map's `region_map_section` in `data/maps/*/map.json`). The region maps call `CreateRegionMapQuestFlag()` after `CreateRegionMapPlayerIcon`; the sprite is freed with the other icons in `FreeRegionMapIconResources`.
- **Log** (`src/pokenav_quests.c`, G19-o): PokéNav main menu > QUESTS (`POKENAV_MENUITEM_QUESTS`, the button's art
  `graphics/pokenav/options/quests.png`, teal palette tag 9) opens a PokéNav page like MATCH CALL in jade (menu id
  `POKENAV_QUESTS`, header `POKENAV_GFX_QUESTS_MENU`, graphics from `jade/tools/quests_pokenav_gfx.py`); B returns
  to the main menu with the cursor on QUESTS. A new PokéNav page: add a menu id before `POKENAV_MENU_IDS_END`, its
  callbacks in `PokenavMenuCallbacks`, substructs, and call `SetWindowBgTilemapBufferOwnedElsewhere` before adding
  windows to a BG whose tilemap buffer is the screen's own. The tracked objective also shows in the start menu's bottom bar (`jade_start_menu.c: DrawObjective`).
- **The user's quests' people** (`src/jade_quest_npcs.c`, G19-i): the Dewford Magikarp fisherman (`DewfordTown`
  scripts; the shiny Feebas is `INGAME_TRADE_JADE_FEEBAS`, `InGameTrade.isShiny` is Jade's) and the Route 117
  Day-Care man's A Hot Delivery and incubator (`data/scripts/day_care.inc`; `struct JadeIncubator` at the end of
  PokemonStorage; `Daycare_MakeEgg` builds the Day-Care's egg without giving it). Hand-given extra flags sit at the
  top of the G3-l range, below `// placements apply: extra flags end`; `placements apply` never gives those out.
- **Rogue reports that repeat** (G19-l, flow 85): `src/jade_rogue_reports.c`, tables in `src/data/jade_rogue_spots.h` In its battle `gJadeRogueBattle` (set by BattleSetup_StartJadeRogueBattle, cleared in CB2_EndScriptedWildBattle) makes `src/battle_message.c` say "The Rogue X" instead of "The wild X".
  (9 spots: name, quest, up to 3 spawn tiles, 10 rogues with tiers), scripts `data/scripts/jade_rogue_reports.inc`, constants
  `include/constants/jade_rogue_reports.h`. Two open reports in `VAR_JADE_ROGUE_SLOT_0/1` (0x40FB/0x40FC: spot+1 | rogue << 4 |
  spawn << 8) and the countdown in `VAR_JADE_ROGUE_STEPS` (0x40FD), no save-layout change. The step hook
  (`JadeRogueReports_GetStepScript`, `field_control_avatar.c`) counts only while the title is held and a slot is free, then opens
  a report and runs Birch's call, which takes the spot's repeatable Main quest (`QUEST_ROGUE_*`, giver script-only, repeat
  after done). Each spawn map has one object with script `JadeRogueReport_EventScript_Rogue` and flag `FLAG_TEMP_1D`
  (`FLAG_JADE_ROGUE_HIDE`); `JadeRogueReports_OnMapLoad` (`overworld.c`, after the templates load) moves that template to the
  spawn tile, gives it the species' follower sprite, or hides it. Battle: `JadeRogueReports_SetupBattle` (level by tier + difficulty,
  totem boosts queued in `gQueuedStatBoosts`), `BattleSetup_StartJadeRogueBattle` (MUS_C_VS_LEGEND_BEAST). The quest log's
  objective comes from `JadeQuests_GetStageObjective`, which asks `JadeRogueReports_GetObjective` first. To move a spawn tile, edit
  the table and move the object in that map's map.json (or add one to a new map). Test `test/jade_rogue_reports.c`; boot `play --rogues`.
- **The Weather Tail and forecasts** (G19-n, flow 85): `src/jade_weather_tail.c`. `JadeWeatherTail_OnStep` (from `field_control_avatar.c`) sets the weather by
  place while the Castform is loose and starts the jungle's scenes. `ObjectEventSetSpecies` (`event_object_movement.c`) changes an object's Pokémon on the spot, as
  for the Castform's forms. A forecast is one var a day: area + 1 (6 bits), sky (3 bits), changed (1 bit); areas and skies are tables there, and a test checks
  that each area can have seasonal weather. **Before `gText_NicknameThisPokemon`, buffer the species in STR_VAR_1**: with nothing in it, all text after it breaks,
  the naming screen's letters included.
- **A drawn room as its own tileset**: `jade/art/drafts/treecko_hut/make_hut.py` paints a room as a picture and `export` cuts it into tiles, metatiles, palettes
  (secondary slots 6-8) and the layouts' map.bin; walkability and the exit's behaviour come from Fortree's room. Copy it for other small rooms.
- **Rogue story quests** (G19-f/b/e, flow 85): one-off rogues with scenes, in the same step hook. `GetStepScript` asks, in
  order: The Sleepless Woods (`GetWoodsScript`, Petalburg Woods), The Thousand-Year Tree (`GetTreeScript`, Route 120 by
  position and stage), The Bad Omen (`JadeAbsolStorm_GetStepScript`, `src/jade_absol_storm.c`), then the calls. A story
  rogue battle: `setwildbattle`/`createmon` side 1, `special JadeRogueReports_SetupStoryRogue` (`VAR_0x8004` = boost mask),
  `special BattleSetup_StartJadeRogueBattle`, `waitstate`, with `FLAG_JADE_NO_RUNNING` set around it.
  - Tree: Fortree PC's Joy is `FLAG_TEMP_1B`, its Chansey `LOCALID_FORTREE_CHANSEY` (`FLAG_TEMP_1A`). A white-out heals
    through `JadeRogueReports_WhiteoutHealer` (`src/heal_location.c`) and `EventScript_AfterWhiteOutHeal` asks
    `JadeRogueReports_IsChanseyNurse`. Zorua's Nuzleaf form uses `OBJ_EVENT_GFX_VAR_0`, set by `JadeRogueReports_FindZorua`
    (any Zorua/Zoroark form in the party). The great tree is 21 Fortree metatiles (0x318-0x32C) in Route 120's map.bin
    around (6-10, 72-76), made by `jade/art/drafts/great_tree/make_tree.py` (the picture) and `export_tree.py` (tiles,
    metatiles, map; `alloc.json` keeps its tile slots so it can be re-run). Crown cells keep the forest's bottom layer and
    put the picture in the top layer (drawn over sprites); trunk cells are flattened into the bottom layer. The bush at
    (8,76) is `METATILE_JADE_GREAT_TREE_BUSH` with `MB_NON_ANIMATED_DOOR`, a warp into `MAP_ROUTE120_GREAT_TREE`;
    `JadeRogueStory_EventScript_GreatTreeBush` (Route120_OnLoad) closes it with `setmetatile ... TRUE` outside stages
    2-4. The den is an 11x14 room of secret-base shrub pieces (`gTileset_SecretBase` + `gTileset_SecretBaseShrub`).
    Objects only spawn within about 7 tiles above the player, so the arrival pans the camera up the room
    (`SpawnCameraObject`) before the gang reacts. Battles in the den use `BATTLE_ENVIRONMENT_LONG_GRASS`
    (`BattleSetup_GetEnvironmentId`).
- **Secret Power bushes and the Kecleon rooms** (G3-p, 0.13.0). Fortree's 3x2 shrub copied into the Mauville, Fallarbor
  and Lilycove tilesets, plus non-base variants in Fortree's, by `jade/art/drafts/bush/export_bush.py` (`alloc.json`
  keeps the slots; writes `include/constants/jade_bush_metatiles.h`). Eight metatiles a tileset: leaves over plain grass
  (drawn over the player), the solid row (the middle is a plain wall: no secret base), `Open` (`MB_NON_ANIMATED_DOOR`,
  the route side: arriving there the player steps out south) and `Exit` (`MB_SOUTH_ARROW_WARP`, a grove's way back on
  its bottom edge; a door there would walk the player off the map). Each bush is a north-facing sign on its middle tile
  (`data/scripts/jade_bushes.inc`: the vanilla shrub texts, `FLDEFF_USE_SECRET_POWER_SHRUB`), its flag
  `FLAG_JADE_BUSH_x`; `ToggleSecretBaseEntranceMetatile` calls `JadeBush_OpenInFront`, and the routes' ON_LOAD run
  `special JadeBush_OpenOnLoad`. Thirteen bushes (six groves, seven rooms). The rooms are new maps made from shrub layouts 1, 3 and 4
  without the PC (`Route1xxBushRoom`, indoor, the route's map section). Object 1 is the invisible Kecleon, object 2 its item ball;
  a row of coord events on `VAR_TEMP_1` starts `JadeBush_EventScript_KecleonAmbush`. `JadeKecleon_SetupBattle` makes it
  at `JadeTier_GetNextBadgeCap()` with its item and moves; `FLAG_JADE_SMART_WILD` (`WE_SMART_WILD_AI_FLAG`) and
  `FLAG_JADE_NO_RUNNING` are set only around its battle. Caught before it threw, `JadeKecleon_TakeCaughtItem` takes the
  item off it. Test: `test/jade_bushes.c`; boot: `jade.py play --bushes`.
- **Quest plan 2** (G19-w, 0.15.0, flow 85): `src/jade_plan2.c`, `data/scripts/jade_plan2.inc` (texts in `_text.inc`, written by `jade/tools/plan2_texts.py`, wrapped at
  34 characters). Reused people call `JadeP2_EventScript_*` at the top of their script (after `lock`/`faceplayer`); the
  call `return`s when it has nothing to say, else ends the talk. Walk-by scenes and PokéNav calls come from
  `JadePlan2_GetStepScript`, chained after the givers' in `JadeRogueReports_GetStepScript`. Requests: `JadeP2_RequestTask`
  / `RequestCheck` / `RequestPay` with the request in VAR_0x8004 (`include/constants/jade_plan2.h`); the task follows the
  clock and the trainer id, so no var is saved. A script flag can't go through a var (`setflag VAR_x` reads flag 0x800x):
  write one branch per flag. To start a quest without a bubble from an object's script, use `quest_setstage QUEST, 0`.
  The quests' trainers' levels: `JadePlan2_GetLevelShift` in `CreateNPCTrainerPartyInner`.
- **The frozen vault** (G3-s, 0.14.0): `MAP_SHOAL_CAVE_FROZEN_VAULT` (19x18, Shoal Cave's tiles), its ladder (2,15) to the
  low-tide ice room's new ladder (2,24) (ladder top `0x377` above each). Ice `0x38D` is `MB_ICE` (the player slides until
  blocked), rough ice `0x28F` and floor `0x385` stop a slide, rocks `0x37D`/`0x37E` block. The Amaura static (14,2) and the
  Never-Melt Ice ball (6,9) are placements, and both block slides: the room was generated and checked with them in place
  (solver in `out/mocks/hidden_areas/src/`, `gen.py`/`gen2.py`). A new species above #980 (the Pokédex's end, set by
  `P_PALDEAN_FORMS`) would need a bigger Pokédex, which changes the save layout: pick one at or below #980. Capture:
  `jade/tools/shot/vault_run.txt` (the `bushes` boot; a key must be held, `holdto`, as a tap only turns the player).
  - Omen: the couple's objects are on Fortree (13,14)/(14,14), Route 120 (1,26)/(2,26) and FortreeCity_House5. While it
    storms, `JadeAbsolStorm_IsStormHere` stops `DoCoordEventWeather` from changing the weather. The bolt, the ground
    flash and the scorch are sprites (`graphics/jade/absol_storm/`, from `jade/art/drafts/absol_storm/export_storm_gfx.py`),
    tinted with `UpdateSpritePaletteWithWeather`. Ground sprites use OAM priority 2 with subpriority 0xFF: priority 3 sits
    under the map's middle layer and vanishes on grass. The messenger Absol's flag is `FLAG_JADE_ABSOL_MESSENGER_CAUGHT` (0xB40).
  - White flashes in place use `fadescreenswapbuffers FADE_TO_WHITE`/`FADE_FROM_WHITE`. A `fadescreen` there tints the screen
    twice by the time of day, so it turns reddish at dusk and dark at night.
- **Mega Stone quests** (G19-j, flow 85): 14 Side quests unlocked by `hasItem ITEM_MEGA_RING`, taken silently in
  Zinnia's win scene (`special JadeQuest_UpdateSilently`, then one PokéNav line). A `hasItem` condition with
  `"where": "anywhere"` (op 1) counts the bag, the PC and held items (`JadeQuests_PlayerOwnsItem`). Survey stages
  wait for a placed stone (placements.json, note "Mega Stone (G19-j)"); giver stages wait for the giver's
  `FLAG_JADE_MEGA_MET_*` and then all his stones. The givers' table is `sJadeMegaGifts` in `src/jade_quest_npcs.c`;
  `data/scripts/jade_mega.inc` holds the shared talk (`JadeMega_EventScript_Talk`, giver in VAR_0x8009,
  `JADE_MEGA_GIVER_*`) and the two new NPCs; Birch, Cozmo, Mr. Stone and Steven call it from their own scripts.
  `play --megastones` (boot 37) starts on Route 120 below the Absolite with the ring; the captures
  `jade/tools/shot/megastones.txt`, `megagivers.txt` (warps to the traveller by a `c` line) and `megaelder.txt` use it.

### Title screen
- `src/title_screen.c` builds it from six images in `graphics/title_screen/`; a change to any one is a straight PNG swap
  as long as size and colour count stay. `jade/tools/title_screen.py sheet` renders `out/title_screen/sheet.png` (every
  part, labelled) and `screen.png` (the parts put together as the game places them; logo shine, blinking and
  Rayquaza's pulse frozen). `--src DIR` renders a folder of replacement PNGs instead, to preview before copying in.
- BG2 `pokemon_logo.png` (256x64, 256 colours from `pokemon_logo.pal`, only its first 224 are loaded; tiles placed by
  `pokemon_logo.bin`, affine, drawn 29 px right). BG0 `rayquaza.png` and BG1 `clouds.png` are **tile sheets** arranged by
  their `.bin` tilemaps, coloured by `rayquaza_and_clouds.pal` (BG palette 14; colour 15 pulses green in code,
  `UpdateLegendaryMarkingColor`); the clouds blend 6/16 over Rayquaza. Redrawing those two means new tiles **and** a new
  tilemap.
- Sprites: `emerald_version.png` (128x32, 16 colours, 8bpp: two 64x32 halves at x 66 and 130, y 50; Jade's says JADE
  VERSION, TS-a), `press_start.png` (PRESS START row and the copyright row, cut into 32x8 pieces starting one tile in),
  `logo_shine.png` (an OBJ window for the sweeping flash, never drawn itself). Colour 0 is see-through in each.
- **Jade's background (TS-b, Claude Design's "Jade halo").** Rayquaza and the clouds are replaced; the vanilla files
  stay in `graphics/title_screen/` unused. `title_screen.py apply ZIP` checks a delivery (globe and stars layers 240x160
  indexed <= 16 colours, sparkle 8x8, backdrop 1x160, notes.md), cuts the layers into tiles (flipped copies once) and
  writes `graphics/title_screen/jade/` and `src/data/jade_title_screen.h` (the gradient as RGB15, and the halo, star,
  ring and sparkle numbers it reads from notes.md). `title_screen.py mock` draws a still from those files.
  In the game: BG0 is the globe (palette 14, priority 2), BG1 the stars (palette 15, priority 3, no scroll, no blend,
  the old cloud wobble is gone); the logo keeps palettes 0-13. The gradient is a scanline effect writing BG colour 0
  (`PLTT`) each HBlank, started when the background appears (end of phase 2). Palette fades don't reach it, so
  `UpdateJadeBackdrop` (VBlank) fades it with `gPaletteFade.y`, and it stops itself once the title's callback is gone
  and no fade runs (every way off the title screen). Halo: globe colours 12-15 step every 16 frames; stars: colours 1-3
  rotate every 24; the ring pulse writes globe colour 2. Sparkles are 5 OBJs with a palette each (fade into their row's
  sky colour over 240 frames while rising 6 px/s, then start again; ages staggered; priority 2, behind the logo).

### New items
- Jade items take the ids after TM150 (goal 15 moved TM101-TM150 to 875-924); `ITEMS_COUNT` is the last Jade
  item + 1 and must stay at or below 1023 (`heldItem:10` in the box data). The Eon Flute (874) predates that.
- A new item needs: the id in `include/constants/items.h`, its entry in `src/data/items.h`, the icon in
  `graphics/items/icons/` (24x24, 4-bit indexed PNG) and `icon_palettes/`, the `INCGFX` lines in
  `src/data/graphics/items.h` **and** the `extern`s in `include/graphics.h`.
- **Item icons (`jade/tools/item_icon.py`).** Every Jade item gets its own Emerald-style icon, never another item's
  picture (user, 2026-12-24; do it without being asked). If a later game has the item, adapt its art: download
  Serebii's `https://www.serebii.net/itemdex/sprites/pgl/<itemname>.png` (80x80, adapts best) or `.../sprites/<itemname>.png`
  (ORAS bag, 40x40), or PokeAPI's `sprites/items/<item-name>.png` (often older marble-style art), into a new empty scratchpad
  folder, then `py -I jade/tools/item_icon.py adapt <png> <file_name>` (drops the source's outline, downscales to fit
  22x22, saturation x1.15, fits 14 colours + a new dark outline, centres it on 24x24). Otherwise add a recipe to
  `jade/tools/item_icon_recipes.py` (shapes and ramps from `pixel_icon.py`, the start menu's engine) and run
  `draw <recipe>`. Both write the PNG and `.pal` and a preview, `out/item_icons/<file_name>.png` (source | icon on
  the bag's background and on black | two vanilla icons for scale): look at it before going on. Then
  `wire ITEM_X <file_name>` writes the `INCGFX` lines, the externs and the item's `iconPic`/`iconPalette`.
  `audit` lists items still borrowing another item's icon outside the shared families (potions, mints, plates…);
  it should print 0. Done so far: Eon Flute (adapted from ORAS), Cosmic Rune (drawn: a meteorite with a psychic-pink theta; `ROCK_TINTS` holds the rock tints to compare), Meteor Sample and Space Suit (drawn, G10-k), Incubator (drawn: an egg under a glass dome on a heated base, G19-i),
  Red and Blue Orbs (re-adapted from the 80x80 art, `--colors 12`, saturation 1.1/1.4). The orbs overwrite the
  expansion's own `red_orb`/`blue_orb` files: on an upstream merge that touches them, keep ours.
- **Mints in the shops** (G3-k): the 21 mints (`ITEM_LONELY_MINT`..`ITEM_SERIOUS_MINT`, the expansion's) cost 3,000
  like a Full Restore (`.price` in `src/data/items.h`; `I_PRICE` would make them 20,000; test `test/jade_mints.c`).
  Each Hoenn PokéMart but Oldale's sells 3 (added at the end of its list in `data/maps/<Town>_Mart/scripts.inc`;
  Petalburg and Rustboro in their `_Expanded` lists, which replace the basic ones after Norman's badge
  (`FLAG_PETALBURG_MART_EXPANDED_ITEMS`) and after meeting the Devon employee (`FLAG_MET_DEVON_EMPLOYEE`)), and the Lilycove Department Store 3F's right clerk (after the X items) sells all 21. Which mart sells
  which: ROADMAP G3-k. Capture: `jade.py shot bag jade/tools/shot/mart_mints.txt` (the Petalburg clerk's list).
- Don't give a holdable item `.importance = 1`: the bag then refuses to let a Pokémon hold it.
- A new hold effect goes before `HOLD_EFFECT_COUNT` (which must stay at or below 127; the Condensed Will made it
  127, so the next new hold effect needs an unused one repurposed), with entries in `src/data/hold_effects.h` and
  `battle_debug.c`'s name list.
- **Condensed Will** (`ITEM_CONDENSED_WILL` 925, `HOLD_EFFECT_CONDENSED_WILL`, G10-c): ×1.5 Atk/SpA in
  `CalcAttackStat` and ×1.5 Def/SpD in `CalcDefenseStat` (`battle_util.c`), and no evolution in
  `GetEvolutionTargetSpecies` (`pokemon.c`), all only when `IsCondensedWillSpecies` (`pokemon.c`: evolves and
  has no pre-evolution; caches the last answer because the pre-evolution search walks every
  species). The bag offers no Toss for it (`item_menu.c`); price 0, so it can't be sold. Test:
  `test/battle/hold_effect/condensed_will.c`. Nothing gives it yet (Zorua's capture isn't built): the debug
  menu's give-item works.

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
- `jade play --dexnav` (mode 3, `out/project-jade-dexnav.gba`, goal 14): a new game in Route 102's middle patch
  of tall grass (21, 9) with DexNav ready (`Debug_EventScript_JadeDexNavTest`): the rogue test's story (just after
  the Pokédex) with Route 102's four trainers beaten and its rogue Zorua scene past, every species of the route
  seen (`DexNav_DebugPrepareArea`), search levels 0, 2, 3, 7 and 100 in turn by species so each search-window tier
  shows, Mudkip and Zigzagoon Lv10, a Lv15 Smeargle (False Swipe, Spore, Thunder Wave, Quick Attack), badge 1
  for obedience, 30 Poké Balls, 10 Great Balls, 10 Super Potions, the Mach Bike (run or ride to make the target
  flee), instant text and x8 animations. Mode 3 was `--champion` until 2026-12-15; `--soar` has its setup.
- The **champion test setup** (`Debug_EventScript_JadeChampionTest_Setup`, used by `--soar` and `--lati`): game
  cleared and **holding the champion title**: a Lv75 party (Metagross, Salamence, Swampert, Gardevoir, Blaziken,
  Tyranitar), all badges, PokéNav with the League's contact, 30 Full Restores, 15 Max Revives, 10 Max Elixirs,
  instant text and x8 animations; whiteouts go to the League lobby. Run the Elite Four to meet a random
  challenger. R+Start > Scripts has the champion test actions: **League call now** (a challenger calls and
  waits), **Absence in 10** (the waiting challenger takes the title after 10 steps on a town, city or route),
  **E4 takes title** (a random Elite Four member becomes champion and a gym leader fills the room), **Never
  champion** (back to before the first title, for the first-time pick).
- `jade play --riki` (mode 4, `out/project-jade-riki.gba`): a new game on Route 106 one step south of Riki's
  door (G12), the story set to just after Mr. Briney's first sail to Dewford (`Debug_EventScript_JadeRikiTest`):
  each block repeats a vanilla script's flags in story order (Wally's tutorial, Scott, Petalburg Woods,
  Roxanne, the stolen and returned Devon Goods, the PokéNav, May on Route 104, the sail). Letter and Devon Goods
  in the bag, Briney waiting at Dewford's dock, respawn at Dewford. Test extras: Mudkip and Zigzagoon Lv10,
  Wingull Lv15, Shroomish Lv16, ¥20,000. Save a state before the trial to try both a win and a loss.
- `jade play --meteor` (mode 13, `out/project-jade-meteor.gba`): a new game in Meteor Falls 1F two tiles east of the
  Magma/Aqua scene's trigger (G10-f), the Net boot's story with rogue Zorua meeting 3 done
  (`Debug_EventScript_JadeMeteorTest`): walk left for the vanilla scene; Cozmo leaves; the second Cozmo waits in the
  north-east nook (24,13), reached by the steps at 27,16.
- `jade play --shelly` (mode 14, `out/project-jade-shelly.gba`): a new game in the Weather Institute 1F below the
  stairs (17,2), the Meteor boot's story with rogue Zorua meeting 4 done and Team Aqua inside
  (`Debug_EventScript_JadeShellyTest`): go up and step off the stairs for meeting 5 (G10-g). Only the Institute is set
  up; the story outside is the Meteor boot's. Test extra: a Lv35 Manectric for Shelly's battle.
- `jade play --hideout` (mode 15, `out/project-jade-hideout.gba`): a new game in the Magma Hideout 4F on the corridor
  below Tabitha (28,12), the Shelly boot's story with rogue Zorua meeting 5 done and Team Aqua gone from the Institute
  (`Debug_EventScript_JadeHideoutTest`): walk left and up the corridor for meeting 6 (G10-h). The party (six from
  the boot story) is raised to Lv32 (`callnative Debug_JadeRaisePartyLevel` with a level byte, `src/debug.c`).
  Maxie and Groudon are still ahead; only 4F is set up.
- `jade play --pillar` (mode 16, `out/project-jade-pillar.gba`): a new game on Sky Pillar's summit one step below
  vanilla's Rayquaza trigger (14,10), the Hideout boot's story with meeting 6 done (Tabitha beaten), vanilla's story
  up to Wallace opening the pillar (Kyogre and Groudon in Sootopolis, `VAR_SOOTOPOLIS_CITY_STATE` 4), badges 1-7 and
  the party at Lv45 (`Debug_EventScript_JadePillarTest`): walk up for meeting 7 (G10-i). The map loaded with state 0,
  so its clean layout and hidden objects already match. The scene ends in Sootopolis for vanilla's Rayquaza scene.
- `jade play --sooto` (mode 8, `out/project-jade-sooto.gba`): Sootopolis as vanilla's Rayquaza scene ends, the Pillar
  boot's story with meeting 7 done and the party cut to five (`callnative Debug_JadeKeepPartyMons` with a count byte,
  `src/debug.c`) (`Debug_EventScript_JadeSootoTest`): after the message the scene's own white-fade warp to 43,32 runs,
  so Sootopolis loads with the story set, and meeting 8 starts (G10-j).
- `jade play --deoxys` (mode 17, `out/project-jade-deoxys.gba`): Route 101's grass like `--battle`, straight into a
  double battle against two Lv50 Blissey to try Theta Deoxys and Cosmic Reversion (G6-f,
  `Debug_EventScript_JadeDeoxysTest`): Deoxys holding the Cosmic Rune and Smeargle (Gastro Acid, Worry Seed, Simple
  Beam, Entrainment: aim them at Deoxys) lead, Weezing (Neutralizing Gas) and a Deoxys without the rune (Normal
  Forme, Protean) wait in the back; badges and fast options as `--battle`. R+Start >
  Scripts > Jade Deoxys test heals and starts another. Replayed headless 2026-12-23 (a first version with Cofagrigus
  hung at boot: Gen 5 is off, and `givemon` of a disabled species hangs).
- `jade play --bag` (mode 18, `out/project-jade-bag.gba`): Route 101 like `--battle`, no battle
  (`Debug_EventScript_JadeBagTest`): Pikachu, Geodude, Gyarados, Gengar (knows Shadow Ball), Blaziken and a Togepi egg; 8 TMs
  (Protect for all, Shadow Ball that Gengar knows), 13 berries, all badges, fast options. Open START > BAG (G21).
- `jade play --storm` (mode 46, `out/project-jade-storm.gba`, G19-k): Route 134 three steps below the Forgotten Regis' rock, the champion boot's save outside
  a Nuzlocke run, Swampert with Surf, the Eon Flute, the small braille read; that ROM always storms on Route 134, so the lightning scene plays at once
  (`Debug_EventScript_JadeStormTest`). Captures: `jade/tools/shot/storm_cave.txt` (the scene from afar, the sealed rock, both Regis, the braille).
- `jade play --clouds` (mode 49, `out/project-jade-clouds.gba`, G13-j): the soar boot's save (Ever Grande, champion, the Eon Flute, every place
  visited) outside a Nuzlocke run with 30 Ultra Balls (`Debug_EventScript_JadeCloudsTest`). Use the Eon Flute: after the season's bird cry
  (if one is out), the first rustling cloud shows up 64 pixels to the right after a second and a half. Captures: `jade/tools/shot/soar_clouds.txt`.
- `jade play --sky` (mode 54, `out/project-jade-sky.gba`, G13-o): the clouds boot's save; the boot asks whether to leave the Pokémon that fly in
  the PC (YES: see a Sky Trainer turn you down). Use the Eon Flute: today's two Sky Trainers hover just ahead, 60 px right and 40 px left; fly
  into one (`JadeSoar_DebugSkySoon`). Captures: `jade/tools/shot/sky_trainers.txt` (a win
  and the rewards), `sky_refuse.txt` (no flyer), `sky_ride.txt` (the two turning round on their aces). Their rides are tuned in
  `jade.py surfedit --sky` and baked by `jade/tools/sky_mounts.py --apply` (flow 60).
- `jade play --mirage` (mode 51, `out/project-jade-mirage.gba`, G13-f): the clouds boot's save at Ever Grande; the boot asks which type's Mirage spot
  is out today (the one of each type nearest Ever Grande: the island east of Shoal Cave, the forest east of Mossdeep, the mountain or the cave
  south-east, `Debug_EventScript_JadeMirageTest`). Captures: `jade/tools/shot/mirage.txt` (the cave and the mountain flown to and landed on, then each map).
- `jade play --rainbow` (mode 50, `out/project-jade-rainbow.gba`, G19-t): Lavaridge one step below the Pokéfan, 8 badges, Entei, Raikou
  and Suicune caught, Mt. Chimney and Mt. Pyre's story done, Blaziken, Gardevoir and Swellow with Fly (`Debug_EventScript_JadeRainbowTest`).
  Talk to him to start The Rainbow Wing, then Mt. Chimney (he waits by the rocks south of the cable car), its summit, Mt. Pyre's summit and 2F.
  Captures: `jade/tools/shot/rainbow.txt`.
- `jade play --surfrace` (mode 52, `out/project-jade-surfrace.gba`, goal 30): Route 109's beach one step above the surf race
  organiser, 5 badges, Starmie 60, Sharpedo 45, Lapras 35 and Swellow 40, ¥10000 (`Debug_EventScript_JadeSurfRaceTest`). Talk to him,
  pay and pick a surfer; START in the race asks to give up. Captures: `jade/tools/shot/surf_race.txt` (Starmie at Speed 200 on the
  autopilot, `JadeSurfRace_DebugAutopilot`). The course is planned by `jade/tools/surf_race.py` (`--png` draws it, `--apply` writes
  `src/data/jade_surf_race.h`); flow 100.
- `jade play --lugia` (mode 48, `out/project-jade-lugia.gba`, G19-s): underwater on Route 126 north of the seaweed trench, the champion boot's
  save outside a Nuzlocke run, the three soaring birds caught, Swampert with Surf and Dive, 30 Ultra Balls (`Debug_EventScript_JadeLugiaTest`).
  Lugia's shadow passes as the map opens; swim 4 right and 6 down into the trench for the battle. Captures: `jade/tools/shot/lugia.txt`.
- `jade play --birds` (mode 47, `out/project-jade-birds.gba`, G19-r): Route 125 in winter, the champion boot's save outside a Nuzlocke run, the
  Eon Flute and 30 Ultra Balls (`Debug_EventScript_JadeBirdsTest`). It asks which bird: YES stays for Articuno over Shoal Cave, then Zapdos
  (Route 110 in autumn) or Moltres (Lavaridge in summer). Use the Eon Flute: the cry, then the bird circles its landmark. Captures:
  `jade/tools/shot/soar_birds.txt`.
- `jade play --hooh` (mode 53, `out/project-jade-hooh.gba`, G13-m): Route 120 in rain, the champion boot's save outside a Nuzlocke run, the
  Eon Flute, the Rainbow Wing and 30 Ultra Balls (`Debug_EventScript_JadeHoOhTest`). Take one step in the rain, then use the Eon Flute:
  Ho-Oh's cry and a rainbow over Mt. Pyre, Ho-Oh looping below it (Lv70). Captures: `jade/tools/shot/soar_hooh.txt`.
- `jade play --lair` (mode 45, `out/project-jade-lair.gba`, G19-k): Atlas' Lair two steps below the braille wall, the champion boot's
  save outside a Nuzlocke run with Regirock, Regice and Registeel (Lv70) and three fainted Pokémon, 30 Ultra Balls and the Eon Flute
  (`Debug_EventScript_JadeLairTest`, `Debug_JadeLairSetParty`): read the wall, go through, Regigigas waits in the second room.
  Captures: `jade/tools/shot/lair_gigas.txt`.
- `jade play --holiday` (mode 31, `out/project-jade-holiday.gba`): Oldale's Pokémon Center below the nurse, the bag boot's
  party (`Debug_EventScript_JadeHolidayTest`): each talk gives the next holiday's gift, whatever the date (G22-e).
- `jade play --sizes` (mode 32, `out/project-jade-sizes.gba`, goal 23): Route 101 like `--battle`, a Lv50 party of fixed sizes
  (`Debug_EventScript_JadeSizesTest`, `Debug_JadeSizesSetParty`: Aggron XL, Shellder S, Natu L, Rayquaza stored S but drawn L,
  Diglett M, Wailord XL), badges and fast options, straight into a double wild battle against an XL Aggron and an S Natu
  (`Debug_JadeSizesSetFoes`). Afterwards the XL Aggron follows. Captures: `jade/tools/shot/sizes_battle.txt`, `sizes_field.txt`.
- `jade play --evolve` (mode 19, `out/project-jade-evolve.gba`): Route 101, straight into a wild battle against a Lv2
  Wurmple with Bulbasaur and Charmander (Exp. Share) one point short of Lv16 and a Lv10 Pidgey (`Debug_EventScript_JadeEvolveTest`,
  `callnative Debug_JadeSetExpToNextLevel`), 5 Rare Candies, badges, fast options: after the battle two banners, then
  START > POKéMON > EVOLVE (G21-d).
- `jade shot <boot> <steps>` (headless screen captures, 2026-12-24): copies the WSL build tree to `/root/jade-shot`,
  patches in the boot mode and the steps (`jade/tools/shot/patch_shot.py`: frame offsets from when the player first has
  control; `key`, `hold`, `repeat`, `dump <tag>`, `bag <POCKET>`, `c <C statement>`, `exit`; before them `wait battle` and `auto <N> <KEY>` get through a boot battle, and `wait none` counts from boot for a screen that takes control away at once), runs `mgba-rom-test` and prints
  DISPCNT/BG/blend/window registers, palettes, OAM and VRAM to the log at each `dump`. `jade/tools/shot/render_shot.py` draws
  mode 0 from that (text BGs and OBJs by priority, WIN0/WIN1/OBJ window and alpha blending; no brightness effects or
  rotation) into `out/shots/<name>/<tag>.png`. A boot that opens with a message needs `auto 30 B`.
  Examples: `jade/tools/shot/bag_tm.txt`, `bag_berries.txt`, `evolve.txt`, `start_menu.txt`, `start_menu_shortcuts.txt`. About 3 minutes (a make in the copy). Don't run it during `check` (same tree).
- `jade play --net` (mode 12, `out/project-jade-net.gba`): a new game in Slateport on the tile below the museum's
  door (G10-e), the Lisia boot's story (Devon Parts delivered, Scott's talk done) with rogue Zorua meeting 2 done
  (`Debug_EventScript_JadeNetTest`): meeting 3's sailor calls as soon as the boot message closes. Test extra: a
  Lv20 Mightyena. Lisia's show is still ahead at the north exit.
- `jade play --granite` (mode 11, `out/project-jade-granite.gba`): a new game on Route 106 one step below Granite
  Cave's door (G10-d), the Riki boot's story with rogue Zorua meeting 1 done (`Debug_EventScript_JadeGraniteTest`).
  Walk up for meeting 2's entrance scene; the Kadabra waits in B1F's corridor (x 3, y 16-18) on the way to the
  ladder up to Steven. Test extras: a Lv20 Mightyena (Psychic can't touch it) and 10 Poké Balls, to try both the
  beaten and the caught ending. B1F is dark (no Flash before the Dewford badge), as in vanilla.
- `jade play --lisia` (mode 10, `out/project-jade-lisia.gba`): a new game in Slateport one step below the north
  exit's trigger row (goal 7), the story set to just after the Devon Parts went to Capt. Stern and Scott's talk
  outside the museum (`Debug_EventScript_JadeLisiaTest`: the Riki setup, then Brawly, Steven's letter, the sail to
  Slateport, Dock, the museum grunts and Archie, Scott). Walk up one step for Lisia's show. The script re-runs
  `JadeLisia_EventScript_SlateportSetup`, because its flags are set after the map has loaded.
- `jade play --soar` (mode 5, `out/project-jade-soar.gba`): the champion setup in Ever Grande City one step south
  of the League's door (game cleared, holding the title; goal 11's playtest uses it), plus every town, route and off-grid place visited, a Lv50 Latios in the last party slot and the
  Eon Flute (`Debug_EventScript_JadeSoarTest`). Use the flute from the bag, or register it to Select.
- `jade play --lati` (mode 6, `out/project-jade-lati.gba`): the champion setup on Route 118, two steps below
  Steven's ledge, with his scene not seen yet (`Debug_EventScript_JadeLatiTest`). Walk up for Steven, the Latis
  and Southern Island. The party is full, so the Lati goes to the PC.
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
- Difficulty: a real new game shows the settings steps after Birch's speech; `play --newgame` opens on them. Quickstart and
  `--battle` skip them and play Normal. To switch tier in a running game: R+Start → Flags/Vars → set var
  `0x404E` to 0 Normal, 1 Hard, 2 Radical or 3 Easy (it applies to the next trainer battle).

## 6. Pitfalls

- **`givemon` of a disabled species hangs the game.** Only Gen 1-3 are on (`include/config/species_enabled.h`, plus the
  families switched on one by one: Zorua, Regigigas, Regieleki, Regidrago, the eight cloud families of G13-j and the Mirage spots' 28 of G13-f),
  but the test ROM enables every species, so a script test passes while the real game locks up (found 2026-12-23
  with Cofagrigus in the `--deoxys` boot). Check boot and debug scripts in a headless replay.
- **`gettimeofday` answers in `VAR_0x8000`**, not `VAR_RESULT` (found 2026-12-28 in the Big Pearl's setup).
- **Night in a capture**: `SetTimeOfDay(h)` only tints the screen and is reset by each map load. For scripts and
  `GetTimeOfDay()`, move the clock: `RtcCalcLocalTime(); RtcCalcLocalTimeOffset(gLocalTime.days, 23, 0, 0);` (see
  `jade/tools/shot/givers_wave.txt`). After a warp in a capture, the first press of a new direction only turns the
  player; B never starts a talk.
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
