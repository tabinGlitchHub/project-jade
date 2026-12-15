# Session handoff (2026-12-14)

This is where the last session stopped. Read [flows/README.md](flows/README.md) first, then this page.
Decisions live in [ROADMAP.md](ROADMAP.md), which is the source of truth; this page only says what is in
flight. Replace it at the end of each session.

## State of the tree

- **Git:** goals 5, 11 and 12 are pushed (`origin/main` at `08ec946694`). Goal 14 (DexNav) is committed on top,
  not pushed. Goal 13 (soaring, a parallel session) is not committed yet. `jade/input/trainers.before-draft.json`
  stays untracked on purpose (a local backup; delete once the user is happy). `upstream/master` was fetched for the
  Imposter fix; nothing else from it is merged. Commit or push only when the user asks. Before any push, check
  `git status` for `.gba`, `.sav` or the ROM folder (the remote is public).
- **Build:** OK (2026-12-14, goal 12 and its playtest fixes included). EWRAM 87.65% used. One upstream warning
  (`SwapFusionMonMoves` unused in `party_menu.c`) is not ours.
- **Tests:** full `check` passed 2026-12-14 with goal 12 and its playtest fixes: 5767 passed, 0 failed (18 known-failing, 9 expect-failing, 393 TO_DO, 2 tera assumptions; 6189 total). `test/jade_riki.c` 6/6, `test/battle/ability/jade_imposter.c` 2/2.
- **Teams:** `jade/input/trainers.json` now also holds the 20 goal 11 trainers (60 teams), applied to
  `trainers.party`. Backups (untracked, delete once the user is happy): `jade/input/trainers.before-draft.json`,
  and the scratchpad copy from before the champion teams.

## Done this session

| Work | Where |
|---|---|
| **Goal 11 built** (user: "go ahead with placeholders") | `src/jade_champion.c`, `include/jade_champion.h`, `include/constants/jade_champion.h`, `data/scripts/jade_champion.inc`, the League maps (lobby, Elite Four rooms, champion room, Hall of Fame), hooks in `field_control_avatar.c`, `overworld.c`, `shop.c`, `battle_main.c`, `battle_script_commands.c`, `trainer_card.c`, `string_util.c`, the PokéNav League contact, `test/jade_champion.c` (10 tests). How it works: KNOWLEDGE §4 "Champion system". Design, build notes and Claude's open choices: ROADMAP goal 11. |
| **Champion teams** | `jade/tools/team_draft_champions.py`: hand-written Lisia, Scott (the user's six), Vito, Red, Leaf, Blue; derived Wally, Steven, the Elite Four as champion and the 8 gym leaders as Elite Four. Sources: TEAM_REFERENCES "Champion candidates". |
| **Trainer IDs** | 9 new (855-863) + 9 renamed unused vanilla IDs; Red/Leaf now Class Champion. Trainer flag space (864) is full. |
| **Champion art** | Battle pictures `graphics/trainers/front_pics/lisia.png` and `scott.png` from the user's images (64x64, watermark dropped, 15 colours); Lisia's overworld sprite `graphics/object_events/pics/people/lisia.png` + `palettes/lisia.pal` (Lass recoloured), `OBJ_EVENT_GFX_LISIA`. Preview sheet: `out/jade_sprite_preview.png`. |
| **Playtest fixes (user, 2026-12-11)** | Error screen before champion battles (`VAR_LAST_TALKED` set before room-started battles); "CHALLENGER" in defence battle text; `{TRAINER_TITLE}` on the League guards; gold trainer card while champion; rival/Birch scene only for the first title; no wait for send-out cries at x2-x8 (`BattleAnimSpeed_IsCryHolding`). ROADMAP goal 11 "User's playtest". |
| **Walking frames for 16 standing-only people** (user: side steps must overlap like Wallace's, no split; "do that for all characters lacking a walking animation") | `jade/tools/walk_frames.py` built 6 walking frames for the Elite Four, 7 gym leaders (Juan, Norman and Wallace already walk), Cook, Old Man, Game Boy kid, Mystery Event deliveryman, Union Room attendant; pngs now 144x32, pic tables `overworld_ascending_frames`. Side step: the whole leg shape moved forward/back over the darker far leg, soles apart. User approved the GIFs (2026-12-13); rerun the script without `--write` on vanilla pngs for previews. |
| **Champion team rework (user's notes, applied 2026-12-13)** | ROADMAP G11-a and goal 11: no shared types on Hard/Radical except specialists, one weather each (rain Wallace, sun Leaf, snow Glacia, sand Steven), setup/defensive leads, Normal = the Hard team at IVs 20 for every champion (Wallace too), no doubles. `jade/tools/team_draft_champions.py --write --champions` then `jade.py trainers apply`; the approved draft is kept in `jade/reports/champion_rework_draft.py`. Also applied two pending trainers.json edits (Steven's Meteor Falls Blastoise, Drake's Kingdra Sniper). |
| **Goal 12: Riki's EV/IV training (user's design, 2026-12-13/14)** | New coast house on Route 106 (door 66,16; shore filled around it with the tileset's edge tiles, Ned and the hidden Heart Scale moved off its footprint); map `Route106_CoastHouse` + `LAYOUT_ROUTE106_COAST_HOUSE`; `src/jade_riki.c`, `include/jade_riki.h`, `data/scripts/jade_riki.inc`, hook in `battle_setup.c: CreateNPCTrainerParty`, Nuzlocke area exemption for no-catch battles, `TRAINER_JADE_RIKI` (id 853, was an unused placeholder), flags 0x27E-0x283, `B_FLAG_NO_WHITEOUT` and `WE_FLAG_NO_CATCHING` now set; `test/jade_riki.c` 6/6. ROADMAP goal 12 + G12, flows/50-riki-training.md, KNOWLEDGE §4. |
| **Goal 12 playtest fixes (2026-12-14)** | The partners appear in a white flash and idle with the new `MOVEMENT_TYPE_JADE_IDLE` (walk in place, random turns). Imposter's Transform animation played on the player's Pokémon: upstream fix #11194 backported, `test/battle/ability/jade_imposter.c` 2/2. Summary skills page: expansion's IV/EV view on (values, alternate STATS label), Jade controls L = EVs, R = IVs, A = stats, prompt top right. `play --riki` boot mode (mode 4) with a vanilla story setup through the first sail to Dewford. |
| **Greetings** | `{PLAYER_TITLE}` and `{CHAMP_HAIL}` placeholders; the hail is on the Mart clerk, the 8 leaders' post-battle lines, Birch's Pokédex rating and his aide, and (since the review) the Elite Four's intros. |
| **User's review of goal 11 (applied)** | No Elite Four door block: a champion who runs the Elite Four walks to the seat and a random challenger follows them in (`JadeChampion_EventScript_ChampionRoomSetup`, `TakeTheSeat`). Stand-in gym leaders are levelled at battle time to the replaced member's ace (`JadeChampion_GetStandInLevelShift`, `CreateNPCTrainerParty`). A champion who loses to an Elite Four member loses the title to them (Claude's choice). ROADMAP goal 11 "User's review". |
| **Champion test setup** | `Debug_EventScript_JadeChampionTest_Setup`: game cleared, holding the title, Lv75 party. Boot mode 3 (`play --champion`) became `play --dexnav` on 2026-12-15; goal 13's `play --soar` boots with this setup at the League door. Debug menu Scripts 2-5: League call now, Absence in 10, E4 takes title, Never champion. KNOWLEDGE §5. Tests: `test/jade_champion.c` 13, `test/jade_debug_battle_test.c` +1. |

## Goal 14: DexNav (2026-12-15, a separate session while soaring continued; committed)

The user asked for the expansion's DexNav, rewired for the overworld encounters, and chose option B plus the
rules in ROADMAP decision G14. Built, and the ROM builds. Flow: [flows/70-dexnav.md](flows/70-dexnav.md);
goal 14 in ROADMAP.

- **Code:** `src/dexnav.c` (search start/step/end, `DexNav_*` API, 4-bit search levels),
  `src/wild_encounter_ow.c` (`OWE_DespawnForDexNav`, `OWE_SpawnDexNavTarget`, `OWE_GetDexNavTarget`,
  `OWE_ReleaseDexNavTarget`, `OWE_CATEGORY_DEXNAV`, engage hooks, the battle hook in `StartWildBattleWithOWE`),
  `include/config/dexnav.h` (on), `src/start_menu.c`, `src/new_game.c`, the DEXNAV row in
  `src/jade_run_settings.c` (rows frame now shares its edges with the header and help frames) and
  `src/option_menu.c`.
- **Save:** SaveBlock3 grows 1240 → 1464 B (`jadeDexNavLevels`, appended; old saves load it as 0). The user was
  told.
- **Flags/vars:** `FLAG_JADE_DEXNAV_OFF` 0x494, `FLAG_JADE_DEXNAV_SEARCHING` = special flag 0x4003 (not saved),
  `VAR_JADE_DEXNAV_SPECIES` 0x40FF.
- **Slots:** `jade/tools/dexnav_registry.py`, run by `placements apply`, appends new wild species to the
  committed `src/data/jade_dexnav_slots.h` (the slot record; `jade/data/` is git-ignored). 359 of 448 used.
  `test/jade_dexnav.c` fails if a wild species has no slot.
- **Found, not fixed:** `jade/data/static_registry.json` (the statics' and items' flag assignments) is inside the
  git-ignored `/jade/data/`, so it isn't committed; a fresh clone would hand out flags anew. Told the user.
- **Follow-up (same day):** a search that ends on its map holds the usual encounters back for 5 s
  (`OWE_PauseSpawnsAfterDexNav`, counted only while the player can move; a map change clears it).
  `jade.py play --dexnav` (boot mode 3, `Debug_EventScript_JadeDexNavTest`) replaced `--champion`: Route 102's
  grass, trainers beaten, every species seen with search levels 0/2/3/7/100 (`DexNav_DebugPrepareArea`). The
  champion setup stays for `--soar`/`--lati`; goal 11's playtest now uses `--soar`. Tests: `test/jade_dexnav.c` 8.
- **Next:** the user's playtest with `play --dexnav`. Check the spawn and the flee feel right, the 5 s return, the settings screen layout (5 rows), the
  search window over the target, a shiny target, the A-explanation in Options.

## Next steps

0. **Playtest goal 12 again with `py jade/tools/jade.py play --riki`.** The user's first playtest (2026-12-14)
   gave four notes, all fixed but not yet seen in game:
   - the partners' white flash and their idle (walk in place, random turns; they all start facing down);
   - Ditto's Transform animation on Ditto, with its sprite changing (upstream fix #11194);
   - the summary skills page: L = EVs, R = IVs, A = stats, hint "L EV R IV" / "A STATS" top right, the STATS
     label switching to IVs/EVs.
   Still to try: a loss (no whiteout, paid IVs with the ¥20,000), the six sparring battles (EVs gained, can't be
   caught, they stay), the EV reset, and the champion congratulation (`play --soar`, goal 13, with
   FLAG_JADE_RIKI_LOST set via the debug menu). Save a state before the trial to try both outcomes.
1. **Playtest goal 11 with `py jade/tools/jade.py play --soar`** (goal 13; it holds the champion title at the League door). Things only a playtest shows: the walk
   to the seat and the challenger appearing at the door, the lobby guide after a League call, the PokéNav
   calls, stand-in sprites and levels, the Hall of Fame with a non-Wallace champion, the reworked champion teams
   (weather leads, Normal difficulty with full EVs and items).
2. **Open with the user:** a champion who loses to an Elite Four member loses the title (Claude's choice
   after the review); about 170 moves in the champion teams are TMs the species doesn't get here or above its
   level (rule 1; `py jade/tools/team_draft_champions.py` lists them).
3. **Older questions still open** (from the second session): Steven/Wally VR_2 and the Rematch 4 legendary
   rule, Roxanne Rematch 3 Golems' Explosion, the G5-m rematch levels above the Hard cap, G5-n Hard/Radical IVs,
   the 88 kept themed Pokémon, Dunsparce Hyper Drill, the legality check on `trainers check`.
4. **Playtests still waiting:** the G3-j gifts and item balls, the open-sided park gate (N-8), `play --rogue`.
5. **The user writes:** the Prism Scale side quest and Zorua part 2.
6. **Open goals (ask before starting):** Lisia's introduction (goal 7; TM51 waits for her), Megas, the walkable
   pond, the 9 Gen 7+ Fairy level-up moves, goal 2 PSS fixes (paused), champion-only side quests and rogue
   battles (goal 11 responsibilities, later).

## Rules the user stressed

- **Story flags:** don't disturb vanilla story flags. Jade features use their own vars and flags.
- **Test setups:** reproduce the vanilla state at that point of the story, with no shortcuts.
- **Rewards:** they come on top of vanilla ones. Don't remove or move vanilla items.
- **Reload notice:** after any direct edit to a `jade/input/*.json` that a page writes (placements,
  movepools, trainers), tell the user to reload that page.
- **No typing:** prefer a page or a question with options over a text format.
- **Citations:** research must be cited and never filled in from memory. Flag gaps instead.

## Gotchas learned

- **`open(path, "w", newline=...)` truncates first:** with a bad `newline` value it empties the file and
  then raises. This destroyed an untracked script once. Write to a `.tmp` file and `os.replace` it
  (team_draft.py does).
- **Vivaldi clipboard:** `navigator.clipboard` and `execCommand("copy")` both fail silently there
  (8.2, page on localhost). Use the server-side `/api/clipboard`.
- **Team page scripts are block-scoped** (`{ ... }`): their functions aren't on `window` in a headless test.
- **Headless page tests:**
  - Use Edge `--headless=new --remote-debugging-port=<port> --user-data-dir=<scratchpad dir>` plus a Node
    22 script with the built-in `WebSocket`. Playwright isn't installed. Port 9333 may be held by another
    session's Edge; pick another. Headless Vivaldi hangs.
  - Set the viewport (`setDeviceMetricsOverride`); the default is tiny.
  - Run the page server on a spare port with `--file <scratch copy>` so the user's JSON is never touched.
  - For real drags, use `Input.setInterceptDrags` plus `dispatchDragEvent`.
- **Range inputs with `step`:** setting `value` to an off-step number snaps to the nearest step, which can
  be higher. Clamp, then step down.
- **Learnset array regexes:** over `gen_6.h` and `egg_moves.h` they must allow an empty body (lazy
  optional), or a one-line array swallows the next one.
- **Learnsets in macros:** some families set learnsets and icons inside `#define FOO_MISC_INFO(...)`
  macros (Unown, Arceus, Vivillon…). Parse the macro.
- **Test-runner Pokémon:** they are Lv 100 with 0 IVs, 0 EVs and Hardy. Vanilla stats are
  HP = 2*base*L/100 + L + 10, and every other stat = 2*base*L/100 + 5. When a user stat change breaks a
  vanilla test, pin the vanilla numbers (`MaxHP`/`HP`/`Attack`/`SpAttack`) or switch to a stand-in species.
  Fix the test, not the user's choice.
- **Bash heredocs:** they mangle backslashes. Write files with the Write tool, or Python with `newline="\n"`.
- **Shell output:** the PowerShell/cp1252 console can't print "−" (U+2212). Use `py -X utf8`.
- **Python heredocs:** a `\n` inside a Python string in a bash heredoc becomes a real newline in the written
  file (it broke a `.string` line in `debug.inc`). Escape it as `\\n`, or use the Edit tool for script text.
- **Summary prompt window** (`PSS_LABEL_WINDOW_PROMPT_UTILITY`, top right) is 62 px wide: L/R icons are 16 px,
  A/B 8 px. Measure text against `gFontNormalLatinGlyphWidths` before using it.
- **`playmoveanimation` takes attacker/target** (backported #11194, default `BS_ATTACKER`, `BS_TARGET`), and
  `BtlController_EmitMoveAnimation` has a target argument. New calls must pass it.
- **New movement types** go in four places: `include/constants/event_object_movement.h` (before
  `NUM_MOVEMENT_TYPES`), the callbacks and initial-facing tables in `src/event_object_movement.c`, the step table
  in `src/data/object_events/movement_type_func_tables.h`, and the prototypes in `include/event_object_movement.h`.
- **Gas macros:** `label::` doesn't work inside a gas `.macro`. Use `.global \label` and `\label:`.
- **Overworld script tests:** `RUN_OVERWORLD_SCRIPT` can't run `msgbox`, so test the gates instead.
- **Test builds have no real trainer table** (`src/data.c`, `#if !TESTING`): `GetTrainerClassFromId` and party
  sizes read nothing useful in a test. Check trainer data with `jade.py trainers check` and the build.
- **Abilities in this build differ** from the official games for some species (Seviper Quick Draw/Toxic Chain,
  Articuno Snow Warning/Snow Cloak, Swampert Moxie/Dry Skin, the Kanto starters, Pidgeot): `conv` rejects a set
  with the wrong one, so read the species' abilities from gamedata before writing a set.
