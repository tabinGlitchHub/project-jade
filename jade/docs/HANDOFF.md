# Session handoff (2026-12-31)

This is where the last session stopped. Read [flows/README.md](flows/README.md) first, then this page.
Decisions live in [ROADMAP.md](ROADMAP.md), which is the source of truth; this page only says what is in
flight. Replace it at the end of each session.

## State of the tree

- **Git (2026-12-23):** Zorua meeting 7 (`ec6c18f6ec`), the surfing-spawn fix and the reachable-spawn/cutscene work (S-4, S-5) are committed and pushed. Before that: everything up to Zorua meeting 5 (`360b89c782`) and Drake's revised sprites (`fff39849b6`, 2026-12-22) is committed and pushed. Zorua meeting 6 and Drake's placeholder trainer (`TRAINER_JADE_CHAMP_DRAKE_ORANGE`, id 864, from the other session) are committed and pushed after them (2026-12-22). Earlier: Zorua meeting 2, the Southern Island Lati rule G13-e, the vanilla quest catalogue G19-g, all pushed to `origin/main` (goals 13 to 16, the follow-ups, Lisia's
  introduction and contest entry, Condensed Will, the Lisia/Zinnia sprites, the quest drafts), so a cloud session can work
  from GitHub. `.claude/` (local Claude settings) stays untracked. `upstream/master` was fetched once for the Imposter fix; nothing else from it is merged.
  Commit or push only when the user asks. Before any push, check `git status` for `.gba`, `.sav` or the ROM folder (the remote is public).
- **Build:** OK (2026-12-21; ROM 18.7 of 32 MB). One upstream warning (`SwapFusionMonMoves` unused in `party_menu.c`) is not ours.
- **Tests:** full `check` passed 2026-12-21 (after the playtest fix): 5811 passed, 0 failed (18 known-failing, 9 expect-failing, 393 TO_DO, 3
  assumptions; 6234 total). The `leek.c` assumption is explained: it assumes Farfetch'd's vanilla base Speed 60, and the
  user's movepool page set it to 100 (G6-c), so the test skips itself. Not a bug.
- **Inputs synced (2026-12-20):** movepools, placements and trainers applied after the user's last edits; the 34 stale trainer
  abilities were re-picked (G6-e); Steven's Lati (G5-o).
- **Backups:** `jade/input/soar_paint.before-design-*.json` is kept (region 5 is still to come); the other backups and the
  older soar import reports were removed 2026-12-20 (they stay in git history). Boot ROM copies in out/ are made by `play`.

## Session 2026-12-31: feedback batch, v0.2.0; on the Mac (Docker), uncommitted

Worked on a Mac without the ARM toolchain or WSL: `jade/tools/docker/jade-docker.sh` (image / build / check / shot) does what
`jade.py build/check/shot` do on the PC (Docker volume `jade-build`, the repo's `mgba-rom-test-mac`). The user can't run mGBA
here; everything below was checked with headless captures.

- **BF-a** crash fixed: `trainerbattle_no_intro` from a step trigger (Petalburg Woods' Aqua grunt) asserted in the plain build
  ("applymovement for local id 0"): the reveal is skipped when no talked-to object is on the map (`battle_setup.c`). Capture
  `woods_ambush.txt` (boot `woods`): the scene runs into the battle.
- **V-a** versioning: `JADE_VERSION` 0.2.0, the text "v0.2.0 (commit)"; `jade/CHANGELOG.md`. Raise it with every change.
- **G27-j** Petalburg's pond stays water in winter until Dad is met. **G5-t** Wally's tutorial is two lines.
- **G29-k** move info accuracy: `JadeMoveInfo_GetAccuracy`, yellow < 100, green > 100 (capture `move_info_acc.txt`).
  The yellow (the HP bar's) is close to the gold "Acc." label on the teal bar: ask the user if it reads well.
- **G21-j** the Battle Info / Ball / Move Info tabs slide 1.5 px a frame.
- **G19-u** bubbles over quest givers ("!") and gift givers (Poké Ball): `jade/tools/npc_markers.py` → `src/data/jade_npc_markers.h`
  (11 quest rows, 131 gift rows) + the engine's 21 NPC givers at run time; `src/jade_npc_markers.c`. Captures
  `bubbles_givers.txt`, `bubbles_karp.txt`, `bubbles_gift.txt`. Re-run the generator after adding people or gifts.
- **Goal 32 / G32-a** friendship heart on the summary INFO page (end of the nickname row), capture `summary_heart.txt`.
- Tests added: `test/jade_npc_markers.c`, two accuracy tests in `test/battle/jade_move_info.c`.
- **Build OK; full `check` 2026-12-31 (Mac/Docker):** 6161 passed, 0 failed (18 known-failing, 9 expect-failing, 393 TO_DO,
  4 assumptions: leek.c as before, plus Kingdra's base stats in `ai_calc_best_move_score.c` and two `P_GEN_7_POKEMON` ones in
  `terastal.c`, from Jade's data choices, not this batch); 6585 total.
- **0.3.0, same day:** RELEARN moved into the party menu (G21-k; summary START prompt off; back to the party menu
  after), size on the summary INFO page's TYPE row (G23-h). Captures `party_relearn.txt`, `summary_heart.txt` (XL).
- **0.4.0, goal 33 built:** the Hall of Fame JOURNEY RECORD (`src/jade_journey.c`, flow 95 §14): MOST USED and MVP dropped
  by the user; the save moved after the record; save layout: game stats 53-63 + `SaveBlock1.jadeJourney` (44 B), old saves
  upgraded once. Fixed an Egg stopping the Hall of Fame. Captures `journey_record.txt`, `journey_hof.txt`, `journey_hof_end.txt`.
- **0.5.0, goal 34:** the Space Center's simulation chamber (flow 97 §C): thanks scene, door scientist, choose 3, a gauntlet
  of 3 of 5 candidates at Lv50 in space, rewards, party restored. Art drafts sent to the user (astronaut battle sprite,
  black-visor overworld suit, the room); not yet approved. Captures `sim_thanks.txt`, `sim_gauntlet.txt`.
- **0.5.1:** the title screen's Quickstart shortcut (SELECT, corner marker) is off (TS-c). The space battle background
  is now the user's full-Earth image used as is (tiles merged to 500: 512 froze the battle), no sunlight tint in space.
- **Not done / next:** user playtest of all of it; commit when asked (bump to 0.2.1+ for the next change).

## Session 2026-12-30 (later): Wally's VR_2 levels, Ho-Oh after the rain, the triples layout, hidden-place Pokémon; uncommitted

- **Wally VR_2** (G5-r): levels on all tiers from TRAINER_JADE_CHAMP_WALLY's curve (`trainers.json`, `trainers apply`). Steven's
  Latios already had IVs 20 on Normal. `team_draft_grunts.py` drafts VR_2: re-running it would undo these levels.
- **Ho-Oh after the rain** (G13-m, flow 60, `play --hooh`, quest `QUEST_HO_OH_SKY` id 101): built and captured
  (`jade/tools/shot/soar_hooh.txt`: rain flag set by a step, Ho-Oh out, cry + rainbow text, rainbow over Mt. Pyre, flag used
  up). Not playtested. `VAR_JADE_BIRD_RETURN`'s step count moved up one bit (4 birds).
- **Docs:** goal entries brought up to date (13, 26, 28 with G28-k: the Nuzleaf gang stays a double; G15-a Mulch), flows 00, 25,
  60, 80, 85, 96, 97 and README statuses fixed, re-rendered.
- **Goal 29 step 4, triples (G29-j):** the user picked C with changes; built: the player's cards in a column at the right,
  the foes and their platform a tile higher, a shorter tail to the top move (triples only). Capture `ui_triple.txt`. Not playtested.
- **Hidden places' wild Pokémon (G25-m):** tables for 18 places and the two caves in `placements.json` (applied; the 24 map.json
  object reorders the apply makes were restored, as before), 10 new families (D2), levels by the Badges
  (`JadeSoar_GetHiddenPlaceLevel`), species never change with the level. `test/jade_hidden_places.c`, capture
  `hidden_spawns.txt` (boot `hooh`). The shot patch now includes `wild_encounter.h`. Not playtested.
- **Second look (G25-m, G13-n):** every family in one hidden place only (105); Mewtwo on the Route 114 Mirage island (1%, Lv70; ran: stays, beaten: leaves with a message), quest
  QUEST_MEWTWO from Lilycove harbor's sailor once Mew is caught (island out 1 day in 3 while open); Mt. Pyre's Mewtwo removed. Built; **tests not run** (the user's token budget): run the full `check` first next session.
- **Lived-in world (G31-a):** 12 townsfolk with new lines on Theta, seasons, battle weather and soaring
  (`data/scripts/jade_folk.inc`). Batch 2 (G31-b): 7 more on Mewtwo's rumour, hidden places, surf race, mail, quests,
  triples and sizes (flow 85).
- **Wally at Mossdeep (G5-s):** an extra rival battle at the beach stairs from Badge 6, Gallade Lv39 (trainer 871,
  flag 0xB26). Open: Victory Road's Normal Wally still has vanilla's Gardevoir.
- **Hidden-place items (G25-n):** 33 item balls, mostly battle items (flow 60). **Route trainers (G25-o):** 4 new
  trainers, ids 867-870, on Route 102's and 117's added parts. Built 2026-12-30; tests not run.
- **Desk list:** play `--hooh`; `--triple` for the new triple layout; soar to a hidden place; reload the trainers, quests
  and placer pages if they are open.

## Session 2026-12-30: title screen says JADE VERSION (TS-a) and has the "Jade halo" background (TS-b); uncommitted, not seen in mGBA by the user

- TS-b: `title_screen.py apply ~/Downloads/jade_halo_final.zip` wrote `graphics/title_screen/jade/` and
  `src/data/jade_title_screen.h`; `src/title_screen.c` loads them, runs the gradient as a scanline effect on BG colour 0,
  cycles the halo and stars, and moves 5 sparkles. Headless capture: `jade/tools/shot/title.txt` (boot mode 0, run by hand).

- `graphics/title_screen/emerald_version.png` now reads JADE VERSION in the same silver style (A, D, E moved from
  EMERALD, a new J). New `jade/tools/title_screen.py sheet` renders every title screen part and a mock of the screen to
  `out/title_screen/` (KNOWLEDGE.md "Title screen"). The user may swap other parts next (logo, Rayquaza, clouds).

## Session 2026-12-30: the user's first looks at `--soar` and `--battle`, and the surf race's wall; pushed 729d12fc00

- **Second look (uncommitted, waiting for the user's word):** move info's slide down now ends in steps (`closeStep`, the
  icon sprite lingered a frame over the closed bar; capture `ui_close.txt`), and a turn during Lati's boost clears the old
  way's wind lines (they crossed in a +; capture `soar_turn.txt`). Both in the G29-h / G13-k rows.
- **Third look (uncommitted):** HP-box types were hidden because TYPE ICONS stayed OFF after Birch's call (now ALWAYS, the
  user's choice, and in the `--battle` boot; G24-h); the battle weather keeps its pace at x2-x8 (G26-e); the starter island (G13-l, Route
  124's Mirage island, by time of day; `play --mirage` asks for it first). Wild Pokémon in the hidden places were tried and
  undone on the user's word (they stay empty for now). The user may report again if the lengthened Routes 101/102/117 have no
  spawns in their new parts (their grass is the vanilla tile; not looked into further).
- **Then (uncommitted):** starters on the island always the first stage and listed by the DexNav (3 new DexNav slots:
  Squirtle, Totodile, Mudkip); TYPE ICONS goes to ALWAYS at Birch's call; the new-game steps got a SPEED step (G24-m).
  `struct JadeRunSettings` is 10 bytes now and padded to 12 by the compiler: compare it field by field, not with memcmp.
  Move info's close now fades the closed bar in over the details (the user still saw the one-frame swap).
  Then the user's GIF of a trainer battle showed a frame each way (BG2 is on there): BG2 now goes off while its map changes.
  Move info's damage rows have the range under the bar (G29-i).
  The user's Route 103 rival edits are in (G5-q: Water Gun off Normal's Mudkip too, Rest on a Radical Wurmple), and Mudkip's
  Water Gun moved from Lv4 to Lv7; the Easy Lv4 and Radical Lv6 Mudkips keep it (user's word). Hard and Radical in this
  fight: no held items, IVs 20; Hard has no EVs either (G5-q).

- **Surf race wall (G30-n):** past the turn buoy the player can't step off Route 108 into Route 107 (which put them out);
  a rope of floats marks the edge (`barrier.png`). Full check passed (6139).
- **Sizes (G23-g):** legendaries, sub-legendaries and mythicals are never drawn S (an S Articuno); the 600+ BST ones stay L.
- **Soaring (G13-k):** R boost whooshes (SE_M_FLY) and draws wind lines; rustling-cloud Pokémon get level-up moves
  (MOVE_DEFAULT: they had none since 1.18's CreateMonFromTemplate, a Staraptor only Struggled).
- **Battle (G29-h):** move info's BG2 comes on after its picture is drawn (drawing takes ~4 frames, that was the glitch
  frame); the message window moved to 0x8F so BG0 tile 0xFF stays blank (move backgrounds like Psychic's were a teal
  screen); live weather hides while a move shows its own background. R ball shortcut works in captures (the test ROM's
  save may simply be out of balls).
- **Poké Park:** the "Soaring map redesign handoff" session redid the exit hut and the layout (its files: the park's
  map/layout, entrance map.json, test/jade_park.c, PARK_MAP.md, KNOWLEDGE.md's park row, NUZLOCKE.md, flow 20,
  shot/park.txt). Keep each session's files in its own commit.
- **Desk list:** play `--surfrace` (rope at the turn), `--soar` (boost, a cloud battle's moves), `--battle` (L move info,
  Psychic's background, R ball with balls in the bag).

## Session 2026-12-29: surf speed (G18-d, pushed e76d44b234) and the surf race (goal 30, flow 100, pushed db8d24080b); not playtested

- **Surf speed G18-d:** committed and pushed (e76d44b234). Not playtested.
- **Surf race (goal 30):** committed and pushed 2026-12-30 (db8d24080b). Decisions G30-a to G30-m; flow 100 says how it works. After the user's first try (G30-g): buoys count on reaching their line, and quest pop-ups wait for the race to end (they garbled the HUD).
  After the second (G30-h to m): rivals at the next badge's cap with real Speed stats, swimmer riders with coloured tops
  (two shared palettes: one per rival used up the 16 sprite palettes and hung the game after the countdown), rules once then
  a menu (Participate / How it works? / Attempts / Exit), prizes on the beach after the warp back, six start slots a tile
  apart picked by the last race's place, records in a 14-byte struct appended to SaveBlock3 (tell the user; no SaveBlock1/2 change).
  New flag FLAG_JADE_SURF_RACE_RULES 0xB2A (next free going down: 0xB29); riders `graphics/jade/surf_race/riders_m.png`/`riders_f.png` from `surf_race.py --apply`.
  New files: `src/jade_surf_race.c`, `include/jade_surf_race.h`, `src/data/jade_surf_race.h` (from `jade/tools/surf_race.py --apply`),
  `data/scripts/jade_surf_race.inc`, `graphics/jade/surf_race/buoy.png`, `test/jade_surf_race.c` (10 pass),
  `jade/tools/shot/surf_race.txt`. Hooks in event_object_movement.c, field_player_avatar.c, field_control_avatar.c,
  wild_encounter_ow.c, map_name_popup.c. Organiser object in Route109/map.json; 3 quests in quests.json (applied).
  New ids: `VAR_JADE_SURF_RACE_WINS` (was VAR_UNUSED_0x40E5), `FLAG_JADE_SURF_RACE_TRIED` 0xB2B,
  boot mode 52 `play --surfrace`.
- **Bugs met:** the race state on the heap was garbage after the warp (the map load starts the heap afresh): it is a static
  EWRAM struct now. The map name pop-up blanked the HUD (same corner of bg0): off during the race.
- **Tests:** full check 2026-12-29 after G30-h to m: 6137 passed, 1 failed (test/save.c pins SaveBlock3 at 1584; now 1600, the pin updated and save.c passes).
- **Next:** the user's playtest (`play --surfrace`): the rivals at the cap, the riders' look, the menu and records, the start slots.

## Session 2026-12-29: The Rainbow Wing and the Celebi and Jirachi hints (G19-t, flow 85); committed and pushed 2026-12-29, not playtested by the user

The user's Ho-Oh story (QUEST_DRAFTS §9a, ROADMAP G19-t). Other sessions share the tree: commit only your own hunks and
message the "Soaring map redesign handoff" session first. The placements-apply map.json edits (rogue reports ahead of item
balls, 23 maps incl. MtPyre_Summit) are not this session's and stay uncommitted for the user to decide.

- **Quest:** `QUEST_HO_OH` (id 95, hidden), unlocked by `JQCHECK_THREE_BEASTS` (Entei, Raikou, Suicune caught); stages: race
  up Mt. Chimney, follow him to Mt. Pyre's summit, stay at Skitty's grave. Script `data/scripts/jade_rainbow_wing.inc`, code
  `src/jade_rainbow_wing.c` (beasts check, music off for the grave, music back).
- **Maps:** new `MAP_MT_CHIMNEY_SUMMIT` (layout `MtChimney_Summit`, 30x22, layout_check 0 odd places), a cave mouth opened
  by setmetatile on Mt. Chimney (warp 4 at 22,22) once the quest has started; objects and calls in Lavaridge, Mt. Chimney,
  Mt. Pyre's summit (the orb couple now hide on FLAG_TEMP_11) and Mt. Pyre 2F (the mourning woman is his mother).
- **New ids:** `ITEM_RAINBOW_WING` (935, key item, icon from Serebii's sprite), `TRAINER_JADE_POKEFAN_MILES` (866: Azurill 21,
  Whismur 22, no AI), `FLAG_JADE_HOOH_FAN_AHEAD` 0xB2C (next free going down: 0xB2B).
- **Boot** `play --rainbow` (50). Capture `jade.py shot rainbow jade/tools/shot/rainbow.txt` runs the whole quest (about 15
  minutes): stages 0, 1, 2, done; the wing in the Key Items pocket. Test in `test/jade_quests.c` (20 pass).
- **Bugs met** (both in KNOWLEDGE): `trainerbattle_no_intro` from a coord trigger needs `setvar VAR_LAST_TALKED`; `fadeoutbgm`
  before a warp blocks it (use `special Script_FadeOutMapMusic`, `waitstate` after the warp).
- **Celebi and Jirachi hints (§9b/9c):** `QUEST_CELEBI` (96, the man of FortreeCity_House5 after The Thousand-Year Tree, The
  Bad Omen and the Hall of Fame) and `QUEST_JIRACHI` (97, Prof. Cozmo after the Hall of Fame), `data/scripts/jade_legend_hints.inc`.
  Done on the static's HIDE flag through the new quest condition "the static X caught or beaten" (quest_apply.py
  `STATIC_DONE`), so no BEATEN flag was needed. Capture `jade.py shot rainbow jade/tools/shot/legend_hints.txt`; test in
  `test/jade_quests.c` (21 pass).
- **Checks:** full `check` 2026-12-29 with everything: 6121 passed, 0 failed (18 known-failing upstream).
- **Sky meeting:** built 2026-12-30 (G13-m, `play --hooh`, flow 60), not playtested.
- **Desk list:** play `--rainbow` (music silence at the grave and the faint Skitty cry need sound); reload the quests page
  (quests.json changed).

## Session 2026-12-28/29: story quests in the log (G19-g), the five quest givers' quests (G25-d/e) and the legendary quests in the log (G19-k); committed and pushed 2026-12-29, not playtested by the user

Other sessions share the tree: commit only your own hunks, and message the "Soaring map redesign handoff" session before
committing to main. This work uses flags 0xB38-0xB3F. The Guardian of the Seas (`QUEST_LUGIA`, id 94, §7d) is built 2026-12-29 on Lugia's flags (G19-s, pushed 5a2d092301), committed and pushed; test in `test/jade_quests.c` (19 pass), capture `jade.py shot lugia jade/tools/shot/lugia.txt`.

- **Story scenes in the log (G19-g, flow 85):** `QUEST_ZORUA_2`..`_8` and `QUEST_JADE_THETA_1`..`_4` (ids 75-85) read only
  `VAR_JADE_ROGUE_ZORUA` / `VAR_JADE_THETA`. Capture `jade/tools/shot/quests_story.txt` on the `quests` boot.
- **The five quest givers' quests (G25-d/e, flow 85, QUEST_DRAFTS §6):** Still hiding (86), The pond sketchbook (87),
  The ball that wouldn't close (88), Letters in bottles (89), The wave that went back (90).
  - Files: `data/scripts/jade_givers.inc`, `src/jade_givers.c` + `include/jade_givers.h` (step triggers chained in
    `src/jade_rogue_reports.c`), map objects and OnTransition calls on Route 101/104/109/116/118, Oldale, Dewford, Pacifidlog,
    Rustboro House4, Slateport House2, Mauville House3; 4 key items 931-934 with icons; pebble sprite
    `OBJ_EVENT_GFX_JADE_PEBBLE`; `FLAG_DAILY_JADE_SKETCH` (was `FLAG_UNUSED_0x923`); flags 0xB38-0xB3F.
  - Boot `play --givers` (44); warps `Debug_EventScript_JadeGiversTo*` in `data/scripts/debug.inc`.
  - Captures `jade/tools/shot/givers_hiding.txt`, `_sketch`, `_openball`, `_openball_home`, `_bottles`, `_wave`: all five
    run start to finish. Tests: 2 new in `test/jade_quests.c` (15 pass). Full `check` 2026-12-28: 6082 passed; 2 failed: the brother's letter description (1 px too wide, since fixed, `test/text.c` passes) and `test/jade_soar.c:127` (area F's Sandbanks landing, fixed in the soaring session's push 0b597e9cf0).
  - Claude's choices (ROADMAP G25-d): Splash Plate instead of a Water TM, Nosepass gift under rule P-2, Big Pearl every
    night after the quest, pebble sprite, letter key items.
- **Atlas' Lair in the log (G19-k, 2026-12-29):** `QUEST_REGIGIGAS` (id 91), unlocked by the new `JQCHECK_THREE_REGIS`; the wall's first reading sets stage 2 (`AtlasLair_EventScript_QuestReadWall` in `data/maps/AtlasLair/scripts.inc`, the soaring session's file). Test in `test/jade_quests.c` (16 pass); `test/jade_atlas_lair.c` 5 pass.
- **The Forgotten Regis in the log (G19-k §7b, 2026-12-29):** `QUEST_REGI_FORGOTTEN` (id 92), `JQCHECK_FORGOTTEN_REGIS`; scenes are the soaring session's (pushed 7fae82634c). Test in `test/jade_quests.c` (17 pass). Next free hand-allocated flag going down: 0xB35.
- **Wings of the Seasons in the log (G19-k §7c, 2026-12-29):** `QUEST_LEGEND_BIRDS` (id 93), `JQCHECK_THREE_BIRDS` (`JadeSoar_IsBirdDone`); birds in the air are the soaring session's (pushed 275a16d324). Test in `test/jade_quests.c` (18 pass); capture `quests_legends.txt`. Next free hand-allocated flag going down: 0xB2F.
- **Desk list:** reload the quests page (quests.json changed); play `--givers`, `--lair`, `--storm` and `--lugia`; still from before: `--tree`, `--omen`.

## Session 2026-12-28 (later): the rogue story trio (G19-f, G19-b, G19-e, flow 85); committed and pushed (e94ddb9079), not playtested by the user

The user picked these three from QUEST_DRAFTS.md (§3, §2, §1). Committed and pushed (e94ddb9079).
Commit only these hunks, and message the "Soaring map redesign handoff" session before committing to main.

- **The Sleepless Woods** (`QUEST_ROGUE_VIGOROTH`, id 71):
  - after badge 4 + 500 steps (before badge 5), Birch calls about Petalburg Woods;
  - the keeper and her Slakoth wait on Route 104;
  - the Vigoroth's uproar crashes every 64 steps in the woods, and the Lv30 rogue stands at (42,18);
  - rewards: Leftovers, then Birch's thanks call 50 steps later.
- **The Thousand-Year Tree** (`QUEST_ROGUE_SHIFTRY`, id 72):
  - the champion's first rogue report: Birch calls 300 steps after the title, never inside Fortree's PC;
  - in Fortree's PC, Chansey heals at the counter (white-outs too) and the Gentleman points the way;
  - on Route 120, two Nuzleaf sentries guard the forest edge; a Zorua in the party turns into a Nuzleaf, otherwise the younger sentry runs off;
  - either way a Nuzleaf slips into the bush at the great tree's foot (8,76), which opens as a door (stages 2-4);
  - reworked after the user's first look (ROADMAP G19-m): the great tree is new Fortree metatiles (0x318-0x32C) from
    `jade/art/drafts/great_tree/`, and the fight is in a den inside it (`MAP_ROUTE120_GREAT_TREE`, secret-base shrub tiles):
    Joy asleep in the middle (a lying sprite), Nuzleaf and Seedot on the walls, a wild double against 2 Lv54 Nuzleaf
    (a triple later, goal 28), then the Lv60 Rogue Shiftry leaps down from its perch;
  - rewards: Leaf Stone from the Zorua or a Seedot, then a warp to the PC for 3 Lum Berries.
- **The Bad Omen** (`QUEST_ABSOL_OMEN`, id 73):
  - the treehouse couple wait on Fortree's walkway;
  - on Route 120 it storms at stages 1-2, and the Absol crosses the path at row 19;
  - in the meadow the player is walked beside the couple, the roar pushes all three back, and lightning plus a scorch (sprites) hit the tile they left;
  - in the treehouse: Scope Lens;
  - the Lv30 messenger Absol then waits at (2,28) until caught (flag 0xB40).
- **Files:**
  - `data/scripts/jade_rogue_story.inc`, `data/scripts/jade_absol_omen.inc`
  - `src/jade_absol_storm.c` + `include/jade_absol_storm.h`
  - `graphics/jade/absol_storm/` (from `jade/art/drafts/absol_storm/export_storm_gfx.py`)
  - additions in `src/jade_rogue_reports.c` and `src/heal_location.c`, plus `EventScript_AfterWhiteOutHeal` in `data/event_scripts.s`
  - `src/coord_event_weather.c` (no weather tiles during the storm)
  - map objects and scripts: Route 104, Petalburg Woods, Route 120 (+ `map.bin`), Fortree, Fortree PC, FortreeCity_House5
  - quests 71-73 in `jade/input/quests.json` (reload the quests page)
  - boots `play --woods` (39), `--tree` (40), `--omen` (41)
  - steps `jade/tools/shot/woods.txt`, `woods_end.txt`, `tree.txt`, `tree_nozorua.txt`, `omen.txt`
  - the den: `data/maps/Route120_GreatTree/`, `data/layouts/Route120_GreatTree/`, `OBJ_EVENT_GFX_JADE_NURSE_LYING`
  - tests in `test/jade_rogue_reports.c` (10 pass)
- **Seen in captures:** all three quests run start to finish (tree with and without a Zorua; omen up to the catchable Absol's battle).
  - Fixed along the way: in-place white flashes tinted the screen twice at dusk/night, so they now use `fadescreenswapbuffers` (also in `jade_rogue.inc`);
  - the scorch was hidden under the grass layer (priority 3 → 2);
  - the couple would walk through a player standing east of them on the 1-wide walkway (now a short fade).
- **Claude's choices:** ROADMAP G19-b, G19-e, G19-f.
- **Fixed after the user's first look (2026-12-28):** the lightning bolt now draws in front of the player (OAM priority 1,
  on the tile south of them); the treehouse couple stand at the foot of the ladder (10,17)/(11,17), off the walkway.
- **Full check 2026-12-28 after the rework:** 6048 passed, 0 failed (6472 total). Later the same day the bush cell lost its
  square of ground (only its leaves, in the trunk's hollow), rebuilt and captured.
- **To do:** the user's playtest (sound, timing, the great tree, the den and the bolt in motion).
- **After committing Route 120's map.bin and the Fortree tiles:** the soaring map was exported without the great tree
  (soaring session, 2026-12-28): run `soar_kit.py blend`, then `soarmap.py --export`, so the tree shows from the air.

## Session 2026-12-28: rogue reports that repeat (G19-l, flow 85); committed and pushed 2026-12-28 (f9b68e8c6f), not playtested by the user

- **What:** while the champion title is held, PROF. BIRCH calls (PokéNav, anywhere) about a rogue at one of 9 spots, 500 to
  1,000 steps after a report slot frees (2 at most, never 2 at one spot). Each spot has 10 rogues (1 tier I, 3 each of II, III,
  IV). The rogue stands on a spawn tile with its follower sprite. Its wild battle has the totem aura (+1 to 1, 2, 3 or all 5 stats)
  and MUS_C_VS_LEGEND_BEAST. Beaten or caught, it drops Exp. Candies, an item and mints, and Birch's call pays money. Levels and
  rewards scale with tier and difficulty. One repeatable Main quest per spot (`QUEST_ROGUE_*`, quest ids 62-70); the log's
  objective names the rogue.
- **Files:**
  - `src/jade_rogue_reports.c`, `src/data/jade_rogue_spots.h`, `include/jade_rogue_reports.h`,
    `include/constants/jade_rogue_reports.h`, `data/scripts/jade_rogue_reports.inc`
  - hooks in `overworld.c` (map load), `field_control_avatar.c` (steps), `battle_setup.c` (`BattleSetup_StartJadeRogueBattle`),
    `jade_quests.c` / `jade_quest_log.c` (`JadeQuests_GetStageObjective`)
  - one rogue object in each of 20 maps (flag `FLAG_TEMP_1D`)
  - 9 quests appended to `jade/input/quests.json` (reload the quests page)
  - vars 0x40FB-0x40FD, no save-layout change
  - boot `play --rogues` (38), steps `jade/tools/shot/rogues.txt` and `rogues_call.txt`
  - test `test/jade_rogue_reports.c` (5 passed)
- **Seen in captures:** the rogue on its tile; "aura flared to life" with the tier II boosts; the drops (2 Exp. Candy L,
  Bottle Cap, a mint); Birch's ₽10,000 call; QUEST COMPLETE; then Birch's next report (a tier I Gengar at Mt. Pyre).
- **Claude's choices (ROADMAP G19-l):**
  - the reports start once the title is held, because The Thousand-Year Tree isn't built (it should come first once it is);
  - open reports don't pause without the title;
  - an item that doesn't fit in the bag is lost.
- **Not done:** the playtest. (The story rogues were built in the later session above.)

## Waiting to build: legendary quests (G19-k), drafted 2026-12-27

The user asked for four quests to be drafted now and built once the mechanics exist: Regigigas on an island in area F (Atlas' Lair), the forgotten Regis (Regieleki, Regidrago) in a storm-only cave on Route 134, the Kanto birds circling the soaring map in their seasons, then Lugia under Sootopolis. Drafts: [design/QUEST_DRAFTS.md](design/QUEST_DRAFTS.md) §7; decision ROADMAP G19-k.

- **Trigger 1:** when area F's hidden island is in the game (G25-h), build §7a and §7b.
- **Trigger 2:** when soaring encounters work (a Pokémon flying a loop on the soaring map, contact starts a wild battle), build §7c and then §7d.
- Any session that finishes one of those two mechanics: tell the user these quests can be built now.

## Session 2026-12-27 (later): the Mega Stone quests (G19-j, flow 85); committed and pushed 2026-12-27, not playtested by the user

- **What:** 14 Side quests, unlocked by the Mega Ring and taken silently in Zinnia's win scene
  (`data/scripts/jade_theta.inc`, `special JadeQuest_UpdateSilently` + one PokéNav line). 8 survey quests point at
  28 stones placed on the map (placements.json items 111–138, note "Mega Stone (G19-j)"); 6 giver quests send the
  player to the League traveller (new hiker, League 1F 14,8), Prof. Birch, Steven (after his Meteor Falls battle),
  a dragon elder (new, Meteor Falls 1F 24,17), Cozmo and Mr. Stone ("Last Requests").
- **Twinkle:** `OBJ_EVENT_GFX_JADE_MEGA_TWINKLE` (`graphics/object_events/pics/misc/jade_mega_twinkle.png`, 4 frames,
  pal tag 0x1176). `placements apply` draws every Mega Stone ball with it; the stones appear in
  `JadeStatics_EventScript_OnMegaRing` (renamed from OnThetaDone, the "afterTheta" rule is now "mega").
- **Engine:** `hasItem` with `"where": "anywhere"` (op 1, `JadeQuests_PlayerOwnsItem`: bag, PC, held); the quest page
  has the field. Givers: `sJadeMegaGifts` + `JadeMega_GiverState`/`JadeMega_NextGift` in `src/jade_quest_npcs.c`,
  `data/scripts/jade_mega.inc` (`JadeMega_EventScript_Talk`, giver in VAR_0x8009), hooks in the Birch lab, Cozmo's
  house, Devon 3F and Steven's cave scripts. Flags `FLAG_JADE_MEGA_MET_*` 0xB58–0xB5D (hand-given extra flags).
- **Boot and captures:** `play --megastones` (37, Route 120 below the Absolite, ring held); `shot megastones
  megastones.txt` (twinkle, pickup, log), `megagivers.txt` (warps beside the traveller with a Charizard: both
  Charizardites), `megaelder.txt` (Salamencite). All checked.
- **Tests:** `test/jade_quests.c` has a survey test and a giver test (9 pass); full check 2026-12-27: 6031 passed, 0 failed (18 known-failing, 4 assumptions).
- **Inputs edited directly:** `jade/input/quests.json` (62 quests) and `jade/input/placements.json`: the user must
  reload the quests and placer pages before saving from them.
- **Committed and pushed 2026-12-27**, split by hunk from the other sessions' uncommitted work (seasons, goal 24 and
  more), which stays in the tree for their own commits.
- **Next:** the user's playtest (`play --megastones`; Birch/Steven/Cozmo/Mr. Stone need a save with the ring).

## Session 2026-12-27: the quest system (G19-a) and the user's first two quests (G19-i, flow 85); committed and pushed 2026-12-27, not playtested by the user

- **What:** the engine (`src/jade_quests.c`) reads `jade/input/quests.json` through `jade.py quests apply`
  (`jade/tools/quest_apply.py` → `src/data/jade_quests.h`, `include/constants/jade_quests.h`; `jade/data/quest_ids.json`
  pins the order = save slots). Pop-ups (NEW QUEST/REQUEST, stage, COMPLETE, FAILED) once the PokéNav is had; PokéNav >
  QUESTS opens the log (`src/jade_quest_log.c`: MAIN/SIDE/REQUESTS tabs, a quest's page, START tracks); the tracked
  objective shows in the start menu's bottom bar. Script macros `quest_start/advance/setstage/complete/fail/getstate/getstage`.
- **Save layout (told to the user):** `struct JadeQuestSave` (252 B) appended to SaveBlock1 (15580 of 15872 B);
  `struct JadeIncubator` (328 B) appended to PokemonStorage (34472 B, sectors hold 35712). Old saves load zeros and catch up silently.
- **The user's quests (G19-i):** There's always a bigger MAGIKARP (new fisherman `LOCALID_DEWFORD_KARP_FISHERMAN` at
  Dewford 10,0, his L Magikarp at 9,0 drawn L by `sSizedObjects` in `jade_size.c`; Gyaradosite or 10 Rage Candy Bars;
  shiny XL → `INGAME_TRADE_JADE_FEEBAS`, shiny, Modest, XL; then `FLAG_JADE_KARP_TRADED`). A Hot Delivery (Route 117
  Day-Care man; `VAR_JADE_HOT_DELIVERY_STEPS`, `FLAG_JADE_DAYCARE_DEPOSITED`; new key item `ITEM_INCUBATOR` 930 with a
  drawn icon; the incubator service with 4 eggs, 1000 each hatched; an unhatched egg costs its share of the warming, rounded up to 50). Code `src/jade_quest_npcs.c`, scripts in
  `data/maps/DewfordTown/scripts.inc`, `data/scripts/day_care.inc`, `data/maps/Route117/scripts.inc`.
  quests.json got their stages, descriptions and the Incubator reward (the user should reload the quests page).
- **Tags:** ROADMAP already had G19-b (the anime quests), so the user's quests are **G19-i**.
- **Boots and captures:** `play --quests`, `--karp`, `--daycare`; `shot quests quests.txt`, `shot quests quests_track.txt`,
  `shot karp karp.txt` (request, decline → NEW REQUEST, XL → reward → REQUEST COMPLETE), `shot karp karp_trade.txt`
  (the shiny Feebas trade, retirement), `shot daycare daycare.txt` (request, Slugma, Incubator, egg left, hatched, paid), `shot daycare daycare_takeback.txt` (an
  unhatched egg taken back for 35% = 350).
  The shot folder is named after the steps file. Every step of both quests looked right in the captures.
- **Tests:** `test/jade_quests.c` (7), `test/jade_quest_npcs.c` (7), `test/save.c` sizes. Full `check` 2026-12-27: 6021 passed,
  0 failed (4 assumption skips: Revelation Dance x2, Leek, AI Focus Energy, none ours).
- **Next:** the user's playtest (sound, timing, the log by hand); more of the user's quests as they come; the anime
  quests (G19-b/e/f) and rogue reports (G19-c) still need building; the quest page's fetch and cutscene forms are only
  read as notes so far (a script does the work).

## Session 2026-12-27 (parallel session): map editor page (goal 25, flow 96); committed and pushed, not playtested by the user

- **What:** `jade.py mapedit` (port 8774): redraw, lengthen and add overworld maps. `jade/tools/mapedit.py`, `mapedit/index.html`.
- **Tested before use** on a copy of the project: page flow in headless Edge, apply and
  take-back byte for byte, and a ROM with Route 101 twice as long and a new map reached and left through its door.
- **Soaring map vs. the real maps (user's question):** all 53 towns and routes match; only colours differ a little.
- **Added parts stay off the soaring map (G25-b):** `soarmap.py` (`stretch`, `drawn`, `--spots`), `src/jade_soar.c`
  (`JadeSoar_GetDrawnPos`), `jade/input/map_stretch.json` (written on apply). Positions and tiles were identical before and after.
- **In the game (G25-c, user's OK):** Routes 101 (28x44), 102 (78 wide), 117 (88 wide). Test boots moved with them (`BOOT_BATTLE_Y`, `BOOT_DEXNAV_X`).
- **Quest places (G25-d):** `Route117_House` (empty, for the user), `RustboroCity_House4`, `SlateportCity_House2`, a boy on Route 101, a girl on Route 102;
  opening lines only, ideas in QUEST_DRAFTS §6. The soaring picture doesn't show the two new town doors until G13-i's export (below).
- **Test fix:** `test/jade_rogue.c` (Zorua meeting 6) failed when it ran right after the Nuzlocke release test; it now starts like a battle does.
- **Route 118 (G25-e, committed and pushed separately, not playtested by the user):** the bay is in the game (110 wide), with Mauville's hidden
  house (`MauvilleCity_House3`, a hermit) behind it. The islet is empty on purpose: 42,12 is kept for a future item. `BOOT_LATI_X` moved to 74.
  Mauville's tileset has no free metatiles left. Surfed both ways, house, Steven's scene, landing and the joins to 119 and 123 tried in a headless run.
  The soaring picture shows the old rocks until G13-i's export (below).
- **Routes 107 and 122 (G25-f):** in the project 2026-12-27, committed and pushed. Free spots 107 (31,12) and 122 (51,17) are empty on
  purpose. Tested in the game: Briney's boat both ways, both routes across and back, Mt. Pyre's door, the cove, soaring; full suite
  5,970 passed on the last commit plus this change, 6,021 on the whole project plus this change. A save made on Route 122 should be
  moved to another map first. The soaring picture shows the old rocks until G13-i's export (below).
- **Touched-up soaring map in four seasons (G13-i, G27-e):** in the game since 2026-12-27, committed with the
  seasons (goal 27). `soarmap.py --export` (about 1 min) writes all four seasons to `graphics/jade_soar/`
  (4 MB together) through `jade/tools/soar_seasons.py`, which reads the ground's colours from `src/jade_season.c`: export again after
  changing a season colour or roof snow. Route 122 is drawn as it was (`as_before` in `map_stretch.json`). Tested in the game
  (`jade.py shot holiday jade/tools/shot/soar_seasons.txt`: take-off, a former wall, landing, the outer wall) and full suite 6,025 passed.
- **Six hidden places for area B (G25-g), committed and pushed 2026-12-28, not playtested by the user:** glade, lake, spring (4 working berry plots, tree ids 90-93),
  hollow with a small cave room, meadow, clearing (names and free spots: ROADMAP G25-g). Tried in the game: landings from "???", the cave
  in and out, the winter ice, planting a berry. Full suite 6,034 passed, 0 failed. No wild Pokémon, people or items in them yet: ask the user first. Next free flag
  going down: 0xB51. Next areas, one by one: A, D, E, C, F (G25-h).
- **Overworld lag fixed (user's report on `--megastones`), committed and pushed 2026-12-28, not playtested by the user:** the quest checks read the whole
  PC for each Mega Stone (KNOWLEDGE.md "Quest checks must stay cheap"). Measured on Route 120 and in every weather on Route 102: from about 88 of
  120 frames lost to none on Route 120, at most single dropped frames elsewhere (rain, snow, a wild Pokémon appearing). Also faster: season trees
  (same picture on every square of 4 maps in 4 seasons) and the rustling grass's colours. Full suite, together with the hidden places and the
  rogue reports: 6,041 passed, 0 failed (2026-12-28).
- **Area A is in the game (G25-h), 2026-12-28, full suite 6,041 passed, 0 failed:** the Lavaridge-Verdanturf Trail, `LavaridgeVerdanturfTrail` (landing) and
  `LavaridgeVerdanturfTrailNorth`, joined at row 140 of the soaring map. The user approved the trail and asked for the cliff joints to be
  fixed first (rules in KNOWLEDGE.md "Red rock"). New: `soar_kit.py blend` fits it into the soaring map; captures with
  `jade.py shot holiday jade/tools/shot/trail.txt`. The drawing scripts are in `out/drafts/area_a/` (only on this PC): change `plan.py`
  there, not the map by hand. Empty so far: no wild Pokémon, people or items (free spots in ROADMAP G25-h).
  `layout_check.py` now knows the red rock: numbers from 512 on differ per tileset.
- **Area D is in the game (G25-i), 2026-12-28, full suite 6,041 passed, 0 failed:** the Mauville-Fortree Gorge, `MauvilleFortreeGorge` (40x134, one map, at 288,54 on the
  soaring map) and `MauvilleFortreeGorgeHouse`, the empty cottage by the spring lake for the user's quest person. `soar_kit.py blend` learned its ground
  (`gorge` in `blend.py`). Captures: `jade.py shot holiday jade/tools/shot/gorge.txt`. Scripts in `out/drafts/area_d/` (only on this PC; change `plan.py`, not
  the map by hand). No wild Pokémon, people or items yet (free spots in ROADMAP G25-i).
- **Area E is in the game (G25-j), 2026-12-28, pushed, not playtested by the user:** the Fortree-Lilycove Jungle (two joined maps), Treecko Village with five empty rooms, and the explorer
  in the gorge's house, whose talk makes the "???" landing exist (`"needs"` in `hidden_places.json`, `needs` in `sJadeSoarSpots`). Full suite 6,041 passed, 0 failed.
  Captures: `jade.py shot holiday jade/tools/shot/treecko.txt`. Scripts in `out/drafts/area_e/` (only on this PC).
- **Area C is in the game (G25-k), 2026-12-28, committed and pushed the same day, not playtested by the user:** the Littleroot-Slateport Coast (two joined maps) and the Sky Island with a small cave, whose
  landing and picture on the soaring map appear once the player has surfed into its shadow (`src/jade_sky_isle.c`, `data/scripts/jade_sky_isle.inc`). Full suite: 6,075 passed, 0 failed.
  Captures: `jade.py shot holiday jade/tools/shot/coast.txt`. The island's tileset is made by `jade/art/drafts/sky_isle/make_isle.py` from `plan.json` (`out/drafts/area_c/k/isle_plan.py` draws the plan, `out/drafts/area_c/isle2.py` puts it into the game); the maps' drawing scripts are in `out/drafts/area_c/`
  (only on this PC). No wild Pokémon, people or items yet (free spots in ROADMAP G25-k). Area F is below.
- **Area F is in the game (G25-l), 2026-12-28, committed and pushed the same day, not playtested by the user:** the Mauville-Slateport Dunes and Lagoon, the Pacifidlog-Lilycove Rock and Sandbar, four small places
  in the sea south of Routes 118 and 123, each with its own "???" landing. New raised-sand tiles (`gTileset_Dunes`, `jade/art/drafts/dunes/`). Full suite: 6,078 passed, 0 failed.
  Captures: `jade.py shot holiday jade/tools/shot/isles.txt`. Drawing scripts in `out/drafts/area_f/` (only on this PC). No wild Pokémon, people or items yet (free spots in ROADMAP G25-l).
  All six areas are done. The Rock has the cave for G19-k §7a (`AtlasLair`, two rooms, opens after the three Regis; flow 60). Captures: `jade/tools/shot/atlas_lair.txt`. Regigigas waits in the second room (G19-k, 2026-12-28, `play --lair`, captures `jade/tools/shot/lair_gigas.txt`); §7b, the Forgotten Regis, is built too (G19-q, 2026-12-29, `play --storm`, captures `jade/tools/shot/storm_cave.txt`): the braille plate in Atlas' Lair, Route 134's autumn storms, the lightning scene and `SlateportPacifidlogCave` with Regidrago and Regieleki. Their quest-log entry is the quest session's.
- **Rustling clouds (G13-j), 2026-12-29:** about once a minute of soaring a cloud shakes near the rider; flying into it starts a wild battle with one of
  eight new flyer families found only there (Starly, Pidove, Fletchling, Drifloon, Noibat, Rufflet, Vullaby, Hawlucha), levels with the Badges, the place
  under the cloud as its Nuzlocke area (`src/jade_soar.c`, flow 60, `play --clouds`, `test/jade_soar_clouds.c`, captures `jade/tools/shot/soar_clouds.txt`).
- **Mirage spots (G13-f), 2026-12-29:** one of the 32 ORAS spots is out a day; its island floats on the soaring screen and leads to its type's map
  (`MAP_MIRAGE_CAVE`, `_FOREST`, `_ISLAND`, `_MOUNTAIN`, copies of vanilla places), each with a pool of later-generation Pokémon picked with the user
  (28 new families), the clouds' levels (`src/jade_mirage.c`, flow 60, `play --mirage`, `test/jade_mirage.c`, captures `jade/tools/shot/mirage.txt`).
  `jade.py placements apply` (run for the maps' tables) also moves the rogue report Pokémon in 23 map.json files ahead of the item balls: those
  edits are not part of G13-f and were left uncommitted in the tree.
- **The Guardian of the Seas (G19-s), 2026-12-29:** once the three soaring birds are done, the sky says something answered from the deep;
  the next dive on Route 126 shows Lugia's huge shadow gliding to the seaweed trench north of Sootopolis, where Lugia (Lv70) waits
  (`src/jade_lugia.c`, `data/maps/Underwater_Route126`, flow 60, `play --lugia`, `test/jade_lugia.c`, captures `jade/tools/shot/lugia.txt`).
  QUEST_LUGIA in the log is the quest session's.
- **The soaring birds (G19-r), 2026-12-29:** Articuno, Zapdos and Moltres circle Shoal Cave, New Mauville and the crater above Lavaridge on the soaring map,
  each in its season after the first Hall of Fame; flying into one starts its Lv60 battle, then the rider is back in the air (`src/jade_soar.c`, flow 60, `play --birds`,
  `test/jade_soar_birds.c`, captures `jade/tools/shot/soar_birds.txt`). The three old statics are out of placements.json. QUEST_LEGEND_BIRDS is the quest session's.
- **The Weather Tail (G19-n), 2026-12-28, built, committed and pushed the same day, not playtested by the user:** Treecko Village's story with the user's changes
  (Castform stays, no battle, forecast for a random area that the Castform can change once). Flow 85, `design/TREECKO_VILLAGE.md`, `play --weathertail` (boot 43),
  `test/jade_weather_tail.c`. The five rooms are dens of their own now (`gTileset_TreeckoHut`, drawn by `jade/art/drafts/treecko_hut/make_hut.py export`; captures
  `jade/tools/shot/treecko_dens.txt`), Fortree's houses are untouched. No save layout change (vars 0x4064-0x4067 were unused). The uncommitted Berry-season work (G27-h) in the same tree is another
  session's: `src/jade_season.c`, `include/jade_season.h` and the docs hold hunks of both. Next free flag going down: 0xB49.
  The soaring map was exported without the Great Tree that the Rogue-story work adds to Route 120: run `soar_kit.py blend` and `soarmap.py --export` when that work is committed.
- **Layout check (user's rule, 2026-12-28):** run `jade/tools/layout_check.py` on every map that is drawn, and look at what it lists. The hits
  still listed on Routes 107, 117 and 122 (sandbars, houses, fences) were looked at and are fine.
- **Soaring colours:** `gba_quantize` changed (common colours the same everywhere, KNOWLEDGE.md); all four seasons are exported with it.
- **Building from an empty clone** stops at `mining_minigame/enums.h` (upstream's make order). Make `enums.h`, `objects.h` and `tile_data.h` in
  `src/data/mining_minigame/` first, delete `mining_minigame.d` under `build/`, then build. The normal build clone isn't affected.
- **Next:** the user's playtest; people for Route 117's room; landing spots
  for hidden maps reached only by soaring, and wild Pokémon and names for new maps.

## Session 2026-12-27: Options menu in tabs (goal 24, flow 95 §9); built, not committed, not playtested by the user

- **What:** `src/option_menu.c` rewritten: icon tabs (GAME, BATTLE, CONTROLS, DISPLAY, SOUND, RUN), current value + help per choice,
  slow moving stripes, FRAME sample. Same settings and saved bits as before; goal 23's POKéMON SIZES is on DISPLAY.
- **New-game steps (same day):** `src/jade_run_settings.c` rewritten: Difficulty, Nuzlocke, Leveling, Battle Rules, Ready?; the five
  new run settings work in battle and show on the RUN page, which now scrolls (8 rows). Try: `jade.py play --newgame`. Shared
  drawing moved to `src/jade_settings_ui.c`. Fixed on the way: the lost-run text never showed its Littleroot Park page.
- **GAME page (same day):** first tab; FOLLOWER, NICKNAMES, REPEL, EVOLVE NOTICE, AUTOSAVE (`src/jade_game_options.c`), 5 of the 16
  padding bits in SaveBlock2, so old saves load unchanged. Captures: `options_game.txt` (boot `holiday`).
- LEVEL CAP stays locked after the start of a run (user, G24-l).
- **BATTLE page (same day):** BATTLE TEXT, EFFECTIVENESS, TYPE ICONS, FOE HP (6 more padding bits).
- **Type analysis unlock (same day, G24-h):** Birch calls through the Pokédex on the third step outside after Roxanne; until then
  both type settings are off and locked. Captures: `type_analysis.txt`.
- **CONTROLS page (same day, G24-i):** BIKE (changes the bike in the Bag), B IN BATTLE, R IN BATTLE (2 more bits, 3 left).
- **DISPLAY page (same day, G24-j):** AUTO TEXT, DAY TINT (the last 3 padding bits).
- **SOUND page (same day, G24-k):** MUSIC, SOUND EFFECTS, LOW HP ALARM (2 bytes of `filler_90`, 6 left). Every approved setting is built.
- **HP boxes (goal 26, same day, flow 95 §10):** `src/jade_healthbox.c` draws them; `battle_interface.c` lost its old box drawing. Not
  playtested by the user. Look at in play: `--battle`, a Trainer, a Mega Evolution, a level up.
  Full suite with it: 6009 passed, no new failures (2026-12-27). `MAX_SPRITES` is now 68. Not captured: the Mega trigger in doubles,
  2-vs-1 and link battles. Two sessions building at once break each other's link: check nothing runs in `/root/jade-build` first.
- **Weather on screen in battle (G26-e, same day, flow 95 §11):** rain, snow, hail, sand and wind particles all battle long, sun and fog
  tint the background; the weather icon and the turn's weather animations are gone. Not playtested.
- **Seasons (goal 27, same day, flow 45):** all six stages built (when they change, colours, tiles, things in the air, frozen ponds with ice fishing, weather and battle backgrounds, wild Pokémon per season with Spring/Autumn/Winter tabs in the placer G27-g, Berries' favourite seasons G27-h), not playtested.
- **Goal 28, triple battles (in progress):** choices G28-a to g made (ROADMAP). Engine work is on the branch `triple-battles` in a
  separate clone, `C:\Users\tabin\MyProjects\project-jade-triple` (origin = this repo), with its own WSL copy. Build there with
  `MSYS2_ENV_CONV_EXCL=JADE_WSL_SRC JADE_WSL_SRC=/root/jade-build-triple/pokeemerald ~/AppData/Local/Python/bin/python.exe jade/tools/jade.py build`
  (Git Bash; the first variable stops it rewriting the path). Design and steps: that branch's `jade/docs/flows/25-triple-battles.md`.
  **Steps 1-5 built and merged into main 2026-12-28 (6906c284c6, pushed; full suite 6067 passed, 0 failed)** (flow 25 §4-§9): engine core; moves and abilities (reach,
  spread moves, allies, no Shift G28-e); the screen (rails of short cards G28-f, out-of-reach targets dimmed G28-g, pop-ups,
  "Go! X, Y and Z!"); the AI (aims within reach, plans with the ally next to it); content: triple trainers (G28-h, fewer
  than 3 usable Pokémon gives a double or single), dark grass patches on Routes 110, 121, 119 (G28-i), balls refused while
  more than one foe stands, `play --triple`. `test/jade_triple.c` has 21 tests. Screen checks: `jade.py shot holiday
  jade/tools/shot/triple.txt` and `jade.py shot triple jade/tools/shot/triple_wild.txt` (with the two variables above, plus
  `JADE_SHOT_TREE=/root/jade-shot-triple` and `MSYS2_ENV_CONV_EXCL="JADE_WSL_SRC;JADE_SHOT_TREE"`: other sessions shoot in
  /root/jade-shot, and sharing it once deleted a running shot). Sprite memory is nearly full in a triple battle: count tiles before adding sprites (§7).
  `play --triple` is boot 42 (main took 39 for `--woods`). Next: the user playtests `play --triple`. Still open: the AI's "both
  foes" checks ignore the foes' middle; trainer slide-ins for middles. The branch changes map.bin of Routes 110, 119, 121, the general tileset
  and jade.py: expect merge work where main changed them too. In the clone, `git diff` once
  showed `tools/` files changed in line endings only (CRLF); `git checkout -- tools/` put them back.

## Session 2026-12-27 (parallel session): soar kit for Claude Design's second attempt at the soaring map (G13-h); committed and pushed

- **Ready to hand over:** `out/soar_kit.zip` (2.2 MB, pack `347de3dd48e6`; git-ignored, rebuild with
  `py -X utf8 jade/tools/soar_kit.py pack`, about 1 min). Claude Design starts at its `README.md`, then `TILE_GUIDE.md`.
- **What changed from the first attempt:** Claude Design no longer picks metatile ids. It paints two pictures, 1 px per cell:
  terrain (29 kinds) and height (0-3). `jade/tools/soarkit/soarkit.js` picks the tiles; the importer runs the same file.
- **Made because Emerald has none:** 11 in-between terrains (scorched ground, three screes, ash grass, dry grass, tufted sand,
  three rock blends, dusty and singed trees) and ragged edges for every terrain, so any two can meet.
- **Seams are checked:** the audit refuses straight runs of 10 cells, slanted runs of 16 steps, terrains that need a step
  between them, and open ground behind walkable ground.
- **A draft fills every gap already** and passes those checks; 45 notes remain where ground stops along a real map's edge.
  The game still uses the 2026-12-15 map: nothing in `graphics/jade_soar/` or `soar_paint.json` changed.
- **When a delivery comes back:** `soar_kit.py check FILE.zip` (picture in `out/soar_kit_check/map.png`), look at it with the
  user, `soar_kit.py apply FILE.zip`, `soarmap.py --export` (about 2 min), build, `check`, `play --soar`. `soar_kit.py remove`
  goes back to the painted map. The draft measured 14,644 tiles with the haze (10,413 today).
- **Tested:** a good, a seamed, a wrong-pack and a wrong-colour delivery; the studio page in Edge, and its export through the
  importer; `soarmap.py` draws an applied design exactly as `check` shows it, and today's map unchanged without one. No game code
  changed, so the game's test suite wasn't run.
- **Known limits:** the painter (`jade.py soarpaint`) doesn't show an applied design. Moving or editing a real map changes the
  pack id: pack again.
- **Touch-ups (user, 2026-12-27: Claude Design may not be needed):** `soar_kit.py touchup` puts `soarkit/touchup.js` on the draft:
  the two woods mixed, ground carried across real map edges, lakes, clearings, a ridge and 13 islets. Pictures and
  `touchup_design.zip` (ready for `apply`) in `out/soar_maps/`. In the game since the same day (G13-i).
- **Secret areas (user's idea, not decided in detail):** no walls in the enclosed gaps, so places there are reached only by
  soaring. The walls are gone and the haze is lighter in the game (`open_gaps()` in `soarmap.py`, G13-i). Still needed: landing
  spots and the maps themselves.
- **Was open for the user:** keep the white haze outside the flight area once the gaps look good? It hides most of the new land.

## Session 2026-12-27: Surf foam width, the waterfall climb and the top splash (G18-c, flow 90); committed and pushed
- **Foam:** each direction's foam is the body's width at the waterline plus 2 px a side (`surf_mounts.py` `foam_span`, table
  field `foamW[4]` replacing the unused `foam` index); all 129 mount pictures re-baked. Rider offsets unchanged.
- **Climb:** `JadeSurf_UpdateMount` while Waterfall climbs: foam phases every 4 frames, 1 px shudder, big-splash spray at the
  foam's ends every 10 frames. Captures `jade/tools/shot/surf_waterfall.txt` / `surf_waterfall_gif.txt` (boot `surf`, needs `auto 30 B`).
- **Top splash:** when the climb ends, spray at both foam ends, the mount dips and settles
  (`sTopDip`, 16 frames), a wider pair 8 frames in. Capture `surf_waterfall_top.txt` (frames 420-520; the top is ~456-500).
- **Not playtested by the user;** seen only in headless captures with Lapras. Check big mounts (Wailord) at the desk.

## Session 2026-12-27: Pokémon sizes S/M/L/XL (goal 23, flow 99); committed and pushed, playtested by the user in two rounds

- **What:** each Pokémon has a size, drawn by scaling its one sprite with an affine OAM matrix (no extra graphics). Battle
  S 0.8 / M 1.0 / L 1.1 / XL 1.15, on the field too (G23-a; first 0.875/1.125/1.25, field XL 1.2). Odds 15/55/20/10 from the personality, so trainer Pokémon
  are fixed (G23-b). Purely visual (G23-d). Legendaries/mythicals with BST 600+ always L; Theta Deoxys and its formes
  always M (G23-c). Shadows scale too; the screen edge may cut big sprites. Options > POKéMON SIZES (G23-e).
- **Save:** 2 bits of `PokemonSubstruct0` (was `unused_04:3`, 0 = M, so old Pokémon read M) and SaveBlock2's last
  options padding bit (`optionsSizesOff`). No layout change.
- **How:** `src/sprite.c` applies a per-sprite scale at OAM-build time with a spare matrix (sprite state untouched, so
  animations keep working); `src/jade_size.c` sets the scales each frame (`BattleMainCB2`, `OverworldBasic`). Battler
  sprites are marked when made (battle_controllers.c, reshow_battle_screen.c). Visible wild Pokémon hash their size from
  species/level/spawn and pass it to the battle (wild_encounter_ow.c, jade_park.c). The rule that drew an L or XL
  follower behind the player when it stood below them is gone (user, 2026-12-28: it looked wrong): any size is drawn as M is.
- **Playtest fix (2026-12-27):** move animations' copies of a Pokémon (stat-change shine, Iron Defense, Double Team)
  were drawn at M, so the Pokémon seemed to shrink and grow; they now copy its scale (`CopySpriteJadeScale`).
- **Playtest round 2 (2026-12-27):** scales changed to 0.8/1/1.1/1.15; move animations that put a battler on a
  background (monbg: Dragon Pulse and hundreds more) drew it at M, now scaled (`JadeSize_DrawBattlerOnBg`). Also fixed
  a Theta-session bug in `GetBattlePalettesMask` (G10-k): outside space, a background blend/flash covered only palette
  2, so the player's platform stayed bright during Dragon Pulse and the like (test in `test/battle/jade_space_terrain.c`).
- **Not scaled:** summary/party/PC pictures, icons, contests, reflections.
- **Test boot:** `play --sizes` (double battle, party of fixed sizes, then the follower on Route 101). Captures:
  `jade/tools/shot/sizes_battle.txt`, `sizes_field.txt`. Test file `test/jade_size.c` (10 tests).
- **Build OK; full `check` of the commit alone, on a clean clone, 2026-12-27: 5969 passed, 0 failed, 6393 total** (18 known-failing, 9 expect-failing, 393 TO_DO,
  the usual 4 assumptions). Move animations checked with every Pokémon forced XL: `test/battle/move_animations/all_anims.c`
  (leak tests, singles and all four doubles directions, all PASS); a headless sweep of moves 1-307 counted no failed, unscaled
  or fallback BG picture (harness outside the repo).
- **Next:** more playtesting by the user; then, if wanted, the summary screen or Pokédex at the Pokémon's size.

## Session 2026-12-26: Mega Stones in the placer and 512 extra flags (G3-l); committed and pushed

- **Built, the stones not placed yet** (the user places them in `jade.py placer`, Items > **Mega Stones**: the 53
  stones for Pokémon in the game, tagged with the Pokémon, ⚠ if it can't be caught yet). Restart a running placer
  server (SERVER_VERSION 8, the page needs it) and reload the page.
- A placed Mega Stone starts hidden at a new game and appears when the Theta chapter reaches `JADE_THETA_DONE`
  (`JadeStatics_EventScript_OnThetaDone`, generated; called in `data/scripts/jade_theta.inc`). A save started before a
  stone was placed shows it at once. Generated test "Placed Mega Stones" appears once a stone is placed (checked with
  two temporary stones, then removed).
- **Extra flags:** the free flags below 0x500 had run out, which also blocked the user's Granite Cave B2F Kadabra
  (placed 2026-12-21, now applied: `FLAG_JADE_STATIC_22_*` = 0x960/0x961). User's choice: 512 flags 0x960–0xB5F in
  SaveBlock3 `jadeExtraFlags` (64 bytes, **put before the parallel session's `jadeMailGiven`**, so it can be
  committed without G22: then `T_SAVEBLOCK3_SIZE` is 1532; with G22's 32 bytes 1564). `GetFlagPointer` routes them;
  `placements apply` hands them out after the old pool. Test `test/jade_extra_flags.c`. Apply also moved Jade objects
  to the end of six maps' object lists (its normal order; Theta objects had been added after them).
- Files: `jade/tools/availability.py` (`mega_stone_species`), `placer.py`, `placer/index.html`,
  `placements_apply.py`, `include/constants/flags.h`, `include/global.h`, `src/event_data.c`, `test/save.c`,
  `test/jade_extra_flags.c`, `data/scripts/jade_theta.inc`, plus the apply outputs.

## Session 2026-12-26: Running Shoes from the start, AUTO RUN (G21-i); mail delivery (G22); committed and pushed

- **Built, not playtested by the user:** the shoes from a new game's start, Mom's Littleroot scene without them, Options >
  AUTO RUN (flow 95 §8). Files: `src/field_player_avatar.c`, `src/option_menu.c`, `src/new_game.c`, `include/global.h`
  (a padding bit, no layout change), the two Littleroot scripts, `test/jade_auto_run.c`, `jade/tools/shot/auto_run.txt`.
  The quest log's "Get the Running Shoes" stage became "Say goodbye to Mom" (`quests.json`: reload an open quest page).
  Build OK; headless capture OK (runs without B, walks with B). Full `check` 2026-12-26: 5940 passed, 0 failed, 6364 total (18 known-failing, 9 expect-failing, 393 TO_DO, the usual 4 assumptions).
- **Goal 22 built, not playtested by the user** (G22-a, G22-b, flow 98): the Mail Box (item 929, own
  icon), Mom's hand-over (Littleroot, or at home for older saves), the rolls, Delibird's scene, `play --mail`, the page
  `jade.py mail` (port 8773). G22-c (same day): fixed senders and odds, champions met (`VAR_JADE_CHAMPIONS_MET`), 150 gifts applied; 2026-12-27: the user's edit applied (155 gifts: Gardevoirite from Wally once, after the Theta chapter (G22-d, a new condition on the page), EXP. Candy L and Brave Mint from Red, Sassy Mint from Leaf, Adamant Mint from Blue; Mom's incenses except Luck come once; Dubious Disc from badge 7), committed and pushed; full `check` 5952 passed, 0 failed, 6376 total..
  SaveBlock3 grew by 32 bytes at its end (1564 of 1624 with the parallel session's `jadeExtraFlags`). Full `check` 2026-12-26 on a clean clone of the commit: 5951 passed, 0 failed, 6375 total (the usual 4 assumptions); use a separate clone when two sessions test at once, since in the shared one they replace each other's test filter. Captures redone after G22-c (delivery, Mail Box, AUTO RUN) OK; the full-Bag delivery wasn't in them (its test passes).
- **Holiday gifts (M4, G22-e) built 2026-12-27, committed and pushed, not playtested by the user:** 15 holidays (flow 98), `play --holiday`. SaveBlock3 +20 bytes at its
  end (1584 of 1624). Captures OK: all 15, the real date (Christmas), a second talk, a full Bag. Full `check` 2026-12-27: 5958 passed, 0 failed, 6382 total (the usual 4 assumptions).
- **Next:** the user's playtest of deliveries and holiday gifts, and their edits on the gift page (then `mail apply` and a build).

## Session 2026-12-25: space art, the meteor run (T5b), the take-off (T5) committed; the space cutscene (T6), the Theta-Deoxys battle (T7), Space Terrain and the way home (T8) committed and pushed 2026-12-26

- Committed and pushed earlier this session: `91402ba4eb` (Theta T0-T4, T9, T10, the ability auto-fix, Zinnia's
  battle pic) and `0ef359d665` (the first space art drafts). **Then committed 2026-12-25 (user: "plays fine, commit the
  work so far"), not pushed:** the back-view ride, the great meteor, the battle backdrop, the run mocks, T5b and T5,
  both playtested OK by the user. Not in that commit: the parallel session's battle info menu (G21-g, below), which
  still waits for its playtest. Later the same day the user approved the battle backdrop and the great meteor and
  dropped floating Brendan (A17). T6, T7, Space Terrain and T8 were playtested by the user over two rounds of fixes and committed
  and pushed 2026-12-26 (user: "playtested fine, commit and push it"); only the Theta chapter's files, so the
  parallel session's AUTO RUN (G21-i) and mail delivery (G22) above were committed separately, after it.

## Session 2026-12-25 (parallel session): the battle info menu redesign (G21-g) and the move info panel (G21-h); committed and pushed

- **Playtested OK by the user and committed 2026-12-25** (only this session's files; the Theta T6/T7 work above
  stays uncommitted, waiting for its own playtest).
- **Battle info menu (G21-g):** the L-button Battle Status menu (`src/battle_info.c`): overview with a field bar, one
  strip of side conditions per side, bigger cards (HP numbers for yours, % for foes, up to 4 condition icons), a panel
  that follows the cursor (owner, ability, item, stat multipliers); detail page with ??? reveals, struck-through used
  items, multipliers, grouped effect rows with icons. Decision G21-g, flow 95 §6, KNOWLEDGE "Battle info menu".
  Files: `src/battle_info.c`, `include/battle_info.h`, `include/constants/battle_info.h`, `include/battle.h`
  (`PartyState.abilityShown/itemShown`, battle memory only, no save change), `src/battle_ai_record.c`,
  `graphics/jade/battle_info/` + `src/data/jade_battle_info_gfx.h` (generated by `jade/tools/battleinfo_icons.py export`),
  `jade/tools/battleinfo_mock.py` (approval renders), `test/battle/jade_battle_info.c` (4 tests).
- **Move info panel (G21-h):** L in the FIGHT menu opens `src/jade_move_info.c` (70% see-through panel under the foes'
  HP boxes, your HP boxes on top; name band, power base → after boosts, accuracy, a damage row per foe: HP bar after
  the hit, min-max %, KO / KO? / N hits; status moves: stat multipliers, Skill Swap's abilities, else the
  description). In doubles target selection it stays and follows the blinking target (power line against it, its
  row gold-marked). Estimate = `AI_CalcDamage` with the player's knowledge, RNG saved and restored. Also touched:
  `src/battle_controller_player.c` (hooks), `src/battle_util.c` (`GetMoveInfoPower`). Mock `jade/tools/moveinfo_mock.py`;
  test `test/battle/jade_move_info.c` (3). Decision G21-h, flow 95 §7.
- **Shared with the Theta work:** the Space Terrain labels and icon in the battle info menu (`INFO_SPACE_TERRAIN*`,
  `BINFO_ICON_SPACE`) went in with G21-g; the three lines that show them (`TryAddActiveFieldStatus(INFO_SPACE_TERRAIN…`
  in `BuildFieldEffects`) need `STATUS_FIELD_JADE_SPACE` and go in with T7.
- **Next:** nothing open for goal 21.

## Session 2026-12-24, quests: the Theta chapter planned, T0–T4, T9, T10 built (G10-k), ability auto-fix (G6-g); uncommitted

- **The user gave the full storyboard** of the post-game Theta chapter: Prof. Cozmo's call, Meteor Falls and a Shelgon's den,
  the Mossdeep Space Center (the user wrote Lilycove), the 500-step call, Zinnia's reveal in a scientist's disguise, the
  space suit, her Dragon battle at Sky Pillar (5/6/6), Rayquaza as the lead into space, Mega Rayquaza through the meteor,
  the mandatory Theta-Deoxys catch (1% floor, a Cherish Ball if no balls), the return with tears and a Master Ball, and
  Rayquaza back once Kyogre and Groudon are caught. Recorded verbatim-close in ROADMAP G10-k and THETA_CHAPTER.md §1b.
- **Planned (Claude, open to change):** four Main quests (QUEST_DRAFTS.md §5, with draft lines), the story var and its
  12 stages, build chunks T0–T11 (ROADMAP goal 10 checklist), the art register A1–A17, flow 97.
- **The user answered most of the questions** (THETA_CHAPTER §1c, §7; ROADMAP G10-k):
  - Mossdeep; the call about 300 steps after becoming champion; the Shelgon counts whether defeated or caught.
  - **Mega Evolution opens up via Zinnia's Key Stone** (`ITEM_MEGA_RING`); her sixth on Hard and Radical is Mega Dragonite.
  - Deoxys and Rayquaza both Lv70, with the user's moves; any ball catches Deoxys at 1%.
  - A loss in space goes back to the start of the space scene; the Pokémon sent to the PC stays there.
  - Under Nuzlocke, defeating Kyogre or Groudon counts; in normal runs they come back 500 steps after a defeat.
  - The user's meteor-dodging mini-game was explored: feasible on the soaring screen's skeleton (§8b, chunk T5b).
- **Still open:** O4, O6, O12, O13 (Birth Island), O14 (Zinnia afterwards, "undecided for now"), O15, O16 (her Mega per
  tier), O17 (Deoxys on Hard/Radical), O18, O19, O20 (the meteor run's rules). None of them blocks T0–T3. Each art
  piece is shown for approval before it goes in.
- **Third round (user):** "go with your suggestions" for every question except: the meteor run is the same on every
  tier and can't be failed (a cutscene you steer); Birth Island's Deoxys appears only after Rayquaza is caught, holds
  nothing, 3 random IVs of 31 (the story Deoxys 4); the item stays Mega Ring. Only O14 (Zinnia afterwards) is open.
- **T0 built** (KNOWLEDGE "The Theta chapter"): the two story vars, `jade_theta.*`, the step-call hook (Cozmo's call
  300 steps after the Hall of Fame, the Space Center's 500 after the hand-over), `ITEM_METEOR_SAMPLE` 927 and
  `ITEM_SPACE_SUIT` 928 with drawn icons, `test/jade_theta.c`. Build OK; full `check` 2026-12-24: 5888 passed, 0 failed, 6312 total (18 known-failing, 9 expect-failing, 393 TO_DO; 4 assumptions: the usual 3 plus the AI Focus Energy test, which T0 doesn't touch). Not playtested. Uncommitted. Note: a cleared save now
  gets Cozmo's call, but Meteor Falls has nothing until T1.
- **User, after T0:** quest calls ring anywhere; only a call that starts its own tracker (the League's challenger call)
  waits for a town, city or route (G19-h). The Theta calls now ring anywhere.
- **T1–T3 built** (KNOWLEDGE "The Theta chapter"): Cozmo and his wife in Meteor Falls 1F 1R, the Shelgon den on
  B1F 2R's top ledge (`play --cozmo`); the Director's hand-over on Space Center 2F (`--spacecenter`); the briefing,
  Zinnia's reveal from the disguise and the Space Suit (`--briefing`). Headless replays `jade/tools/shot/theta_*.txt`
  showed each scene end to end (the den's battle was not driven headlessly). Full `check` after T3: 5892 passed,
  0 failed (6316 total). Not playtested by the user.
- **T4 built (Zinnia on Sky Pillar, `play --zinnia`):** trainer `TRAINER_JADE_ZINNIA` (865, the second G20-a id),
  new class `TRAINER_CLASS_LOREKEEPER` (vs. champion music), teams: Normal 5 in `trainers.party` (Lv60-64, Mega
  Salamence), Hard and Radical 6 in `trainers.json` (x1.1, x1.2; Mega Dragonite, plain Salamence). Drafted by
  Claude from Jade's Gen 1-3 Dragons (Flygon, Kingdra, Gyarados, Altaria, Salamence, Dragonite); the user approved them. **Her battle pic (A2) is in: `TRAINER_PIC_ZINNIA` (`graphics/trainers/front_pics/zinnia.png`), the user's second, lower-resolution AI image (80x80 grid sampled 1:1, 15 colours, 8 rows and 5 columns of cloak and legs dropped so she stands 61 tall, the face untouched), by `jade/art/drafts/trainer_pics/zinnia_pic.py` (source in its git-ignored src/).**
  The scene starts on arrival (ON_FRAME at TO_PILLAR) and walks the player round the cracks; a loss whites out and
  replays it; the win gives the MEGA RING (Mega Evolution opens), heals, stage PROVEN. Talking to her at PROVEN is a
  stand-in line until T5. Bug found and fixed while testing: a scripted `trainerbattle_no_intro` needs
  `setvar VAR_LAST_TALKED` first (the reveal step hit an assert screen with local id 0).
- **Stale trainer abilities now fix themselves (G6-g, user):** `jade/tools/ability_fix.py`, run by every build and
  `trainers apply`: a set naming an ability its species lost gets the best legal fit (scored on its moves, item, team
  weather, doubles partners), an orb holder that loses its status ability gets Leftovers, and sets that leaned on the
  old ability print `review:` (also in `jade/reports/ability_fixes.md`) for Claude to rework. First run: the seven Hard
  Sneasels' Inner Focus became Tough Claws (contact sets); `trainers apply` runs again. Calibrated on the 2075 legal
  hand-picked sets (73% same pick; the rest are judgment calls). Zinnia's teams: the user approved the draft.
- **Space art (after the commit 91402ba4eb; drafts, not wired in yet), in `jade/art/drafts/space/`:** from the user's two
  AI images (sources in its git-ignored `src/`): the backdrop `space_bg.png` (240x160, 16 colours, watermark patched,
  `space_bg.py`) and the meteors `meteors_16/32/64.png` (all 28 rocks 1:1, one palette, watermark filled, `meteors.py`).
  Drawn by Claude from vanilla frames, **waiting for the user's approval**: suited Brendan `brendan_suit_walking.png` and
  `brendan_suit_sitting.png` (`suit.py`; A17 floats with sitting frames 0-1). Mock scene: `work/space_mock.png`.
  2026-12-25 (user): the front-facing ride was wrong and is deleted; the ride is now from behind, from the user's AI
  sprites (`ride_back.py`: 64, 96 and 128 tall, plain + Dragon Rush), the great meteor is in the rune's purple
  (`great_meteor.py`), and the battle has its own Earth backdrop (`battle_bg.py`). **Ride sizes chosen (user): 96 in
  the meteor run, 64 in cutscenes.** The run shows Rayquaza down to the end of its first band (sprite rows 0-63, y 96)
  and Dragon Rush raises it fully into view (y 64) with a shake and vanilla sound effects (THETA_CHAPTER §8b; mock
  `run_anim.py` -> `work/run_anim.gif`). **The great meteor, the battle backdrop and suited Brendan still wait for
  the user's approval**.
- **T5b, the meteor run, built 2026-12-25 (user: "go ahead and build the meteor run"), not yet playtested by the
  user:** `src/jade_meteor_run.c` (`special JadeMeteorRun_Start`), graphics and the wave table generated by
  `py -I jade/tools/meteor_run_gfx.py` from the space drafts, `play --meteorrun` (Route 101, the run at once, then
  the hits and another go), tests `test/jade_meteor_run.c`, headless `jade/tools/shot/meteor_run.txt` (new `wait none`
  option in patch_shot.py; render_shot.py no longer crashes on a pixel no layer covers). Checked in captures: the
  framing, the rush (rise, shake, streaks, glow), the HUD, rocks, the great meteor's approach, the white fade and the
  return to the script. Uses the draft great meteor (not yet approved) and Brendan's ride for May too. Music
  `MUS_VS_RAYQUAZA` for now. Not called from the story yet: T5's take-off calls it, T6 then warps into space.
- **The meteor run, second pass (user, 2026-12-25, after "looks great"):** a 100 HP bar (10/20/40 by meteor
  size; hits no longer cost distance); 0 HP restarts the run and loses the items picked up (every tier); Radical
  keeps the % HP lost in `VAR_JADE_METEOR_DAMAGE` (0x40DC, free) for T7 to apply with `special
  JadeMeteorRun_ApplyDamage`; the boost refills in 3 s (was 5); an intro text box (4 pages) replaces the hint;
  Nuggets (10% of medium), Big Nuggets (10% of big) and the 1% gold meteor (10 Big Nuggets), paid only when Dragon
  Rush breaks them, so the rush now breaks big meteors too; counts top right. The calling script gives the items
  (VAR_0x8004/8005; the debug script does). Checked in captures, including a throwaway build with gold common and
  no damage (gold look, sparkles, counters, the end and the items given). **T7 must call JadeMeteorRun_ApplyDamage
  before Theta-Deoxys's battle.**
- **Third pass (user, 2026-12-25):** the sparkle is gone (what a meteor holds is a surprise); Nuggets 30% of medium,
  Big Nuggets 10% of big, gold 5% (10 Big Nuggets); HP 200 Normal (and Easy), 150 Hard, 130 Radical; big meteors
  cost 30. Then the boost's cooldown went to 2 s (METER_FULL 120): the user couldn't defend themselves on Normal.
  `play --meteorrun` now boots on Hard. **User: "looks good, finalise these settings and move on to the next part".**
- **T5 built 2026-12-25 (not yet playtested by the user):** Zinnia's "Ready?" at PROVEN, the PC choice for a full
  party (the one picked stays in the PC), Rayquaza joins as the lent lead (a partner that stays through battles:
  `JadeRogue_SetLentPartnerMon`), the take-off (Zinnia steps aside, the player walks up, Rayquaza lowers itself, the
  player climbs on, the new 64-tall ride object rises into a white fade) and the meteor run from white. Until T6, a
  stand-in after the run gives the Nuggets, says the space trip comes next, and Rayquaza leaves. Boot `play --ride`;
  tests in `test/jade_theta.c`; checked in headless captures (`theta_ride.txt`), including the end (Nuggets given,
  Rayquaza upright again, the player visible). **Playtested OK by the user ("plays fine").**
- **The ride's art, after the user's notes (2026-12-25):** the take-off's overworld ride is a coiled pose the user
  generated (`src/ride_coiled_ai.png`, git-ignored; `ride_coiled.py` -> `ride_coiled_64.png` -> `ride_ow.py`), since
  the flying 64 was cut off halfway; every ride now has vanilla Rayquaza's greens and reds (the aura keeps its own),
  the suit is outlined where it meets the body, and its seams are cleaned up (`ride_back.py` step 6). Rerun
  `py -I jade/tools/meteor_run_gfx.py` after changing `ride_back_96.png`.
- **T6 storyboards (user, 2026-12-25):** no floating in the suit; the player stays on for Dragon Ascent (draft A,
  `t6_mock.py`, the run's sprites; a storyboard only). The user then sent five Mega images (`src/mega_*_ai.png`,
  git-ignored) for **draft B**: `mega_draft.py` (vanilla tones, specks and pale fringe cleaned, three palettes per dash
  frame so the suit stays white) -> `mega_*.png`; storyboard `t6_mock_b.py`. User: "build B".
- **T6 built 2026-12-25 (draft B), not yet playtested by the user, uncommitted:** `src/jade_theta_space.c` (KNOWLEDGE
  "The space cutscene"), graphics from `py -I jade/tools/theta_space_gfx.py`, `JadeMeteorRun_SetNext` in the meteor run;
  the take-off now calls `special JadeThetaSpace_StartAfterRun` (the run, then the cutscene); the stand-in after it
  says the Theta-Deoxys battle comes next. Boot `play --space` (mode 27); headless `jade/tools/shot/theta_space.txt`
  checked every step (roar, particles, the orb, white, Mega reveal with the symbol, the dash on BG_COSMIC, the hit,
  shards, the back view, Deoxys from white, fade, back to the script). Fix found in captures: a see-through sprite
  doesn't blend with sprites, so the Mega Stone orb glows behind Rayquaza and Rayquaza whitens instead. User's notes on it
  (2026-12-25), done: the Mega symbol above the head; the great meteor grows as it approaches (1x to 1.75x through
  the side views); floating Brendan dropped; the partial-Earth battle backdrop approved (for T7). Found then:
  `render_shot.py` drew affine sprites unscaled (the orb and meteor looked fixed in captures); it now applies the OAM
  matrix. The great meteor approved (user: "Great meteor looks good too, let's move on to next part").
- **T7 built 2026-12-25, not yet playtested by the user, uncommitted** (KNOWLEDGE "The Theta-Deoxys battle"): the
  take-off now calls `special JadeTheta_StartSpaceAndBattle` (run, cutscene, battle); `CB2_StartDeoxysBattle` /
  `CB2_EndDeoxysBattle` in `src/jade_theta.c`; `FLAG_JADE_THETA_BATTLE` took the free system flag 0x881 (no save
  change); hooks in `jade_rogue.c` (1% floor), `battle_script_commands.c` (catch, Cherish top-up, no swap prompt,
  no money lost on a replay), `battle_setup.c` (space backdrop, Deoxys music), `jade_nuzlocke.c`; the backdrop
  from `py -I jade/tools/theta_battle_bg.py`. Zinnia gives a Cherish Ball before the take-off if the bag has none.
  The stand-in after the catch ends the chapter (stage DONE) until T8. Boot `play --theta` (mode 28). Headless
  captures checked: the Earth backdrop, "Go! Rayquaza!" as Mega with Delta Stream, Cosmic Reversion, the quick
  throw (R) catching at the floor, the dex entry and the PC; a forced loss replays the cutscene from black and
  then the battle (after fixing a "You panicked and dropped ¥3000" message on the replay). Tests: 7 in
  `test/battle/jade_theta_deoxys.c`, 3 more in `test/jade_theta.c`. Known: the player's back sprite in the
  battle's intro is plain Brendan (no suit); the Nuzlocke white-out after a loss leaves the chapter at PROVEN with
  the run lost.
  Full `check` 2026-12-25 after T7: 5922 passed, 0 failed (6346 total; the usual 4 assumptions).
- **The user's next message (2026-12-25), built the same day, uncommitted, not playtested** (ROADMAP G10-k,
  THETA_CHAPTER §8c, KNOWLEDGE "Space Terrain" and "The way home"):
  - **Suited back pics (A18):** `jade/art/drafts/space/suit_back.py` → `graphics/trainers/back_pics/brendan_space.png`
    and `may_space.png`, `TRAINER_PIC_BRENDAN_SPACE` / `TRAINER_PIC_MAY_SPACE`, used when the environment is space.
    Brendan's approved by the user; May's added after (headless `jade/tools/shot/theta_battle_may.txt`).
  - **Space Terrain:** `src/jade_space_terrain.c`, field bit `STATUS_FIELD_JADE_SPACE`; on in any
    `BATTLE_ENVIRONMENT_SPACE` battle with permanent sun; hooks in `battle_util.c` (weather/terrain blocked, start,
    accuracy, evasion, power), `battle_main.c` (Speed, Water → Ice in `GetDynamicMoveType`), `battle_move_resolution.c`
    (banned moves fail), `battle_ai_main.c`, `battle_controller_player.c` (move menu type, back pic), three info menu
    entries. 13 tests in `test/battle/jade_space_terrain.c`. Only Delta Stream replaces the sun (user); when its
    winds end the sun comes back (`JadeSpace_TryRestoreSun`). Rayquaza's Tailwind is now Extreme Speed (75% accurate in Space Terrain: a Normal
    contact move).
  - **T8:** `src/jade_story_text.c` (`JadeStoryText_Start`, reusable story pages on black), `CB2_JadeTheta_HomeText`
    after the catch, `JadeTheta_EventScript_Home` in `data/scripts/jade_theta.inc` (replaces the stand-in). Zinnia and
    Whismur walk off at the end, a placeholder until O14. Boot `play --home` (mode 29). Headless:
    `jade/tools/shot/theta_home.txt` (on `--home`), `theta_battle.txt` (on `--theta`); both checked.
  - Full `check` 2026-12-25 after all of it (May's suit and the Delta Stream change included): 5935 passed, 0 failed (6359 total; the usual 4 assumptions).
- **The user's playtest (2026-12-26), fixed the same day, uncommitted:** bracketed texts gone; Zinnia and Whismur
    walk off screen on walkable tiles (Whismur placed at 13,11); the meteor run 120 s (`meteor_run_gfx.py`
    `RUN_LENGTH`, test updated); no enemy shadow in space; the space backdrop's palette 4 now fades with the rest
    (send-out flash, BG blends) and the stars behind the player's Pokémon cleared; the 1% catch prompt
    (`ENDTURN_JADE_CATCH_PROMPT`, test added); `UpdateFollowingPokemon` after Rayquaza leaves. Headless:
    `theta_home.txt` (now with two steps after the scene), `theta_prompt.txt` (on `--theta`, Deoxys set to 2 HP).
    Full `check` after these fixes: 5936 passed, 0 failed (6360 total).
- **Second playtest round (2026-12-26), uncommitted:** the summit's sign tiles and solid tiles no longer outlive
    Rayquaza (`JadeRogue_UnblockSleepingRayquaza`, the sign script checks `FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA`); a new
    story page after the catch about the Mega-energy shards with glimpses of Littleroot, Fortree and Mossdeep and
    falling shards (`JadeStoryText_StartPages`, `jade/tools/theta_glimpse_gfx.py`, art A19 awaiting approval);
    headless `theta_shards.txt` (on `--home`). Then reworked (user): two lines of text, full-width 30x15-tile glimpses,
    20 shards, each glimpse shown once (140 frames) and the page turns by itself. **Mega Stones themselves are not
    placed yet** (the page only announces them; the placer can place them since G3-l, see the 2026-12-26 Mega Stones
    session).
    Full `check` after the rework: 5940 passed, 0 failed (6364 total).
- **Next:** a look at May's suit and a playtest of `--theta` and `--home` (or the whole chapter from
  `--ride`); then O14 (Zinnia afterwards), T11/T12.
- **T9 and T10 built (art-free, so ahead of T5–T8):** the distant roar at DONE once Kyogre and Groudon are caught
  (Nuzlocke: defeated counts), quest 4's Rayquaza on the summit, the 500-step returns of a defeated Kyogre, Groudon
  or Rayquaza outside Nuzlocke (`VAR_JADE_LEGEND_RETURN`, 0x40DB, a free var: no save-layout change), `play --roar`;
  Birth Island's Deoxys only from RAYQUAZA_DONE, no Cosmic Rune there. Not reachable in play until T5–T8 exist
  (stage DONE comes from T8).
- **Capture tool:** `jade/tools/shot/patch_shot.py` now includes `battle.h`, so a `c` step can drive a battle
  (`theta_zinnia.txt` drops her side to 1 HP and keeps the lead at full HP so A wins; set
  `optionsBattleStyle = OPTIONS_BATTLE_STYLE_SET` or A answers the Shift prompt).
- **Art still open:** May's version of the ride.

## Session 2026-12-24, last: tutors checked, mints in the shops (G3-k)

- **Move tutors:** the three planned tutors are in the game (Rustboro House1, Mauville House2, Fortree House3; 14
  moves each, `data/scripts/jade_tutors.inc`); `jade.py tutors` reports nothing to change against `jade/input/tutor.json`.
- **Mints (G3-k):** the expansion's 21 mints now cost 3,000 (a Full Restore's price); every Hoenn PokéMart sells 3 (none in Oldale: too early, user)
  and the Lilycove Department Store 3F (right clerk) all 21 (the user said Celadon, which is Kanto). Split in ROADMAP
  G3-k. Test `test/jade_mints.c`; captured the Petalburg clerk's list (`shot bag jade/tools/shot/mart_mints.txt`).
  Full `check`: 5885 passed, 0 failed (6309 total). Committed and pushed 2026-12-24. Next: the user playtests the marts.

## Session 2026-12-24, later: goal 21, menu and UI quality of life (all built and playtested; item icons)

- **The user asked** for four UI features, one at a time after approval each (ROADMAP goal 21, G21-a to G21-d, flow 95):
  (1) party icons in the TM pocket, grey if the Pokémon can't learn the TM, and no "Booted up a TM"/"It contained" lines;
  (2) the same for berries by relevance; (3) a Sword/Shield-like start menu grid, R = save, L = DexNav, renders first, for
  every start menu; (4) an EVOLVE party option instead of forced evolution, and a pop-up after battle sliding in from the
  left "in the same UI as the in-battle level-up box", saying only "BULBASAUR can evolve!". Order 1 → 2 → 4 → 3 (approved).
  User's picks: a Pokémon that already knows the TM's move is grey; start-menu icons: pixel art found online, else
  later-game art downscaled and fitted to a GBA palette.
- **Built (feature 1, uncommitted, not playtested):** `src/jade_bag_party.c` + hooks (KNOWLEDGE §3 "Bag party panel"),
  `test/jade_bag_party.c` (3 tests), boot `jade.py play --bag` (mode 18, `Debug_EventScript_JadeBagTest`, setup test in
  `test/jade_debug_battle_test.c`). Checked headless with the new `jade.py shot` tool (KNOWLEDGE §5): the panel, colour/grey
  per TM (Protect all colour, egg grey; Shadow Ball grey on Gengar who knows it), the bag back in the Berries pocket, and the
  TM going straight to "Teach Flamethrower to a POKéMON?". Grey ramp lifted to 10-25 after the first capture (too dark).
  Full `check` 2026-12-24: 5875 passed, 0 failed (same 4 assumptions, 6299 total).
- **Playtested OK** ("works"). The user asked to keep the TM boot-up sound (`SE_PC_LOGIN` as the TM is chosen) and
  approved the berry rules: **feature 2 built** (`IsBerryRelevant` in `src/jade_bag_party.c`, rules in flow 95 / G21-b),
  3 more tests in `test/jade_bag_party.c` (Jade's Gyarados is Water/Dragon, G6-c: Electric is neutral on it, the test
  uses Haban). Captured with `jade.py shot bag jade/tools/shot/bag_berries.txt` (out/shots/bag_berries/): Cheri greys
  Pikachu, Rawst Blaziken, Chilan Gengar; Oran all colour; Razz and Pomeg all grey; Rindo only Geodude; Liechi greys
  Pikachu and Gengar (no physical move).
- **Then** the user confirmed the pop-up is the battle's level-up banner and said go ahead: **feature 4 built** (G21-d,
  `src/jade_evolve.c`, flow 95 §4): no level-up evolution after battle or from Rare Candy; the battle queues a notice and
  the overworld slides the level-up banner in from the left ("Bulbasaur / can evolve!", with the icon) for each one;
  EVOLVE in the field party menu under SUMMARY, back to the party menu after the scene. Boot `play --evolve` (mode 19).
  Tests `test/jade_evolve.c` (2) + a setup test. Captured (`jade.py shot evolve jade/tools/shot/evolve.txt`): both
  banners one after another, EVOLVE in the list, the scene, Ivysaur back in the party menu. The shot tool learned
  `wait battle`, `auto`, `repeat`. The party menu's `actions[8]` became 16: with every badge the inherent HMs already
  give Bulbasaur 9 entries; a Pokémon with more than 9 would overflow the window (open in flow 95).
- **Then** the user asked to handle long lists with sub-menus: **FIELD MOVES sub-list built** (G21-e, flow 95 §4):
  over 7 entries, the field moves collapse into one FIELD MOVES entry (moves + CANCEL; B goes back). Captured
  (`jade.py shot evolve jade/tools/shot/party_field_moves.txt`): Bulbasaur lists SUMMARY, EVOLVE, FIELD MOVES, SWITCH,
  ITEM, CANCEL; the sub-list is Cut, Flash, Rock Smash, Strength, CANCEL. Full `check` after it (2026-12-24):
  5881 passed, 0 failed (same 4 assumptions, 6305 total).
- **Feature 3 renders** (G21-c, not code): `jade/tools/startmenu_mock.py` draws the icons and 240x160 screens in the
  game's fonts over a field capture (`jade.py shot bag jade/tools/shot/start_menu.txt`): out/startmenu/layouts.png
  (B full-screen 5x2 vs A 3x3 panel), variants.png (Safari, link, Pyramid, Pike, debug, early game), icons.png. Online
  search found no usable free set (Rotom-phone menu: no licence; Spriters Resource blocks automated fetches, epctex
  stalled on the free plan and was aborted).
- **The user picked** layout B, the stripes see-through at 31%, teal jade. **Feature 3 built** (G21-c, flow 95 §3):
  `src/jade_start_menu.c` + `OpenStartMenuGrid`/input in `src/start_menu.c`; graphics exported by
  `py jade/tools/startmenu_mock.py export` (icons fitted into two palettes). Tests `test/jade_start_menu.c` (3).
  render_shot.py learned windows and blending. Captured: `shot bag .../start_menu.txt` (open, D-pad, close) and
  `shot dexnav .../start_menu_shortcuts.txt` (R = save prompt, cancel back to the grid; L = DexNav and back).
  Not captured: Safari, Pyramid (solid menu in the dark), link/Union Room.
  Full `check` after it (2026-12-24): 5884 passed, 0 failed (same 4 assumptions, 6308 total).
- **Playtested OK** ("works and looks good"); the user asked to polish the gear icon: redrawn symmetric
  (`icon_option` in the mock script, re-exported). Full `check` after it: 5884 passed, 0 failed.
- **The user then said all of goal 21 is playtested** and asked for the placeholder item icons to get "the future
  game's emerald version", with the process saved so it happens without being asked (**G21-f**, flow 95 §5,
  KNOWLEDGE "New items"). The icon engine moved out of the mock script into `jade/tools/pixel_icon.py` (the start-menu
  export is byte-identical). New `jade/tools/item_icon.py`: `adapt` (later-game bag sprite → 24x24, 15 colours, new
  outline), `draw` (recipes in `jade/tools/item_icon_recipes.py`), `wire`, `audit`. The audit found two real
  placeholders: the **Eon Flute** (Poké Flute's icon; now adapted from the ORAS sprite, PokeAPI
  sprites/items/eon-flute.png) and the **Cosmic Rune** (Meteorite's; now drawn: purple rune stone, cyan theta, red
  core; then, on the user's ask, redrawn as a cratered meteorite with a psychic-pink theta; five rock tints shown in
  out/item_icons/cosmic_rune_tints.png; the user picked **indigo**, the recipe's default). The **Red and Blue Orbs**
  were re-adapted from Serebii's 80x80 art (the user asked to update them; `adapt` now peels thick outlines and
  lifts pure-black outlines). `audit` prints 0. Captured in the bag: `jade.py shot bag jade/tools/shot/item_icons.txt`
  (out/shots/item_icons/). Memory note `feedback-item-icons-auto`. Full `check` after it: 5884 passed, 0 failed.
- **Committed and pushed 2026-12-24:** all of goal 21 (G21-a to G21-f) and the item icon tools. **Next:** the user playtests the new icons in game.

## Session 2026-12-23, last: battle sprite editor for Theta Deoxys's markings

- **The user asked:** (after playtesting Theta Deoxys OK: "everything works as expected") commit and push (done:
  `928e076cc5` movepool page edits, `f533d5890b` Theta Deoxys), and extend the sprite editor to edit Deoxys's sprite
  with the palette's colours, to add Theta markings on Theta Deoxys's formes.
- **Built:** `jade.py surfedit --battle` opens `/battle` on the Surf mount editor's server
  (`jade/tools/battle_sprites.py`, `jade/tools/surfedit/battle.html`): front (2 frames), back and icon of Theta,
  Attack, Defense and Speed Forme (and Normal for reference), only in their game palettes; saves into the PNGs.
  Theta now has its own files, `graphics/pokemon/deoxys/theta/` (copies of Normal Forme's for now), used by its
  species entry.
  Checked: build, `test/species.c`, the API (save, bad colours refused, revert), and the page driven in headless
  Chromium (draw, mirror, fill + undo, both frames / one frame, save). Full `check`: 5865 passed, 0 failed (same 4
  assumptions, 6289 total).
- Added on request: "Revert this frame to vanilla" (resets only the shown animation frame, undoable).
- **Done:** the user drew Theta's markings (front both frames, back, icon) and saved; built into the ROM. User:
  only the resting Theta Forme is marked; the shifted Attack/Defense/Speed Formes keep their standard pictures
  (ROADMAP G6-f). Committed and pushed with the editor.
- **Then:** the user asked to see Theta's markings on the other formes before deciding. Generated drafts for
  Attack/Defense/Speed (front both frames, back, icon) from rules read off their Theta drawing, showed them as
  sheets and in a throwaway preview ROM, then loaded them in the editor (with a new 4×4 "Restore to vanilla" brush
  and "mark changed pixels"). The user polished them ("done") and asked to wire them in as new species.
- **Built (uncommitted until the user asks):** `SPECIES_DEOXYS_THETA_ATTACK/_DEFENSE/_SPEED` (KNOWLEDGE "Theta's
  shifted formes"): Cosmic Reversion now shifts into them; the standard formes are vanilla again (Pressure via
  `movepools apply` after removing their `movepools.json` entries; `sDeoxysNoFormChangeTable`). Tests: the 21
  Cosmic Reversion tests retargeted, plus 2 new (same stats/types and own pictures; the standard formes never
  change and keep Pressure): 23 pass, `test/species.c` 8 pass. Full `check`: 5867 passed, 0 failed (same 4
  assumptions, 6291 total). The user's movepool page was open: it must be
  reloaded before saving, or it would put the three ability entries back.
- **Next:** the user playtests `play --deoxys`; commit and push when asked.

## Session 2026-12-23, earlier: Theta Deoxys, Cosmic Reversion and the Cosmic Rune (G6-f)

- **The user asked:** first a Stance Change-like ability for Deoxys (status move → Defense Forme until it next acts;
  damaging move → Attack Forme for the attack, then Speed Forme; losing the ability → resting forme), then a
  redesign: only **Theta Deoxys** has it, named **Cosmic Reversion**; Deoxys keeps Protean and reverts to Theta
  holding the new **Cosmic Rune** (Blue Orb conventions, can't be knocked off or tricked, given on catching
  Deoxys; not the story Meteorite). Answers: shift into the existing formes, losing the ability → Theta, the
  Meteorite's old forme change removed. ROADMAP G6-f.
- **Built (uncommitted, not playtested; full `check` 2026-12-23: 5865 passed, 0 failed, 4 assumptions (the usual 3 + the Kingdra AI test below), 6289 total):** `SPECIES_DEOXYS_THETA` (appended,
  id 1573; placeholder stats/sprites = Normal Forme's), `ITEM_COSMIC_RUNE` (926, Meteorite icon placeholder),
  `ABILITY_COSMIC_REVERSION`, `FORM_CHANGE_BATTLE_ABILITY_LOST`, the Deoxys form tables, revert hooks, the rune
  clause in `CanBattlerGetOrLoseItem`, `BattleScript_ThetaReversion`, the Birth Island gift
  (`EventScript_JadeGiveCosmicRune`). Details: KNOWLEDGE "Theta Deoxys and Cosmic Reversion". Tests: 21 in
  `test/battle/ability/jade_cosmic_reversion.c`, one in `test/jade_gifts.c`.
- **Placeholders for the user:** Theta's stats, types, sprites, icon and learnset; the rune's icon; the reversion
  animation (the Mega glow, as any non-orb item gets) and no healthbox mark; the catch message ("Something glows
  where Deoxys appeared…").
- **Also applied:** `movepools apply` picked up the user's unapplied movepool-page edits of 2026-12-23 (Horsea line,
  Sneasel/Weavile, Remoraid/Octillery, Mantine, Slugma/Magcargo, Skarmory, Donphan, Delibird: moves, abilities,
  stats; also stats of Hitmontop, Houndoom, Smeargle and Houndoom's abilities) along with Deoxys's abilities.
  `jade.py validate src/data/trainers.party` now warns about 7 Hard-team Sneasel with Inner Focus (Sneasel has
  Defiant/Tough Claws/Pickpocket now; Museum 2, Aqua Hideout 6, Seafloor 5, Space Center 3, Weather Inst. 5, Magma
  Hideout 8 and 13 grunts). Not re-picked: the user's call, as in G6-e.
  Kingdra's new HP/Sp. Atk broke upstream's "AI will use Focus Energy to boost crit rate" (its expected moves need
  vanilla's stats): it now ASSUMEs them and skips itself, like `leek.c` with Farfetch'd.
- **Playtest:** `py jade/tools/jade.py play --deoxys` (mode 17): a double battle against two Blissey; the lead
  Deoxys holds the rune (Theta on entry), Smeargle (Gastro Acid, Worry Seed, Simple Beam, Entrainment) beside it,
  Weezing (Neutralizing Gas) and a Deoxys without the rune (Protean) in the back. Replayed headless to the first
  turn: double battle, lead Theta Deoxys with Cosmic Reversion holding the rune, the party as described. Found earlier:
  `givemon` of a disabled species (Gen 4+ are off) hangs the game; the boot is Gen 1-3 only.

## Session 2026-12-24 (goal 10: rogue Zorua meeting 8, Sootopolis)

- **The user asked** to move Zorua's joining earlier than Victory Road's end, so players spend more time with it,
  and picked (G10-j): Sootopolis, as soon as vanilla's Rayquaza scene ends; Lv40, Naughty, IVs 31, male; Dark Pulse,
  Dragon Pulse (normal move, a remnant of the power-up), Taunt, Mimic; a Moon Ball; the Condensed Will.
- **Built, playtested OK by the user, committed and pushed:** `JadeRogue_EventScript_SootopolisJoin` and friends in
  `data/scripts/jade_rogue.inc`, Sootopolis OnTransition/OnFrame hooks, a Zorua object in Sootopolis's map.json
  (44,32, `FLAG_TEMP_11`), `special JadeRogue_GiveZorua`, stages WAITING 13 / JOINED 14, boot `jade.py play --sooto`
  (mode 8, `Debug_JadeKeepPartyMons` keeps five). KNOWLEDGE §4 "Rogue Zorua, meeting 8"; ROADMAP goal 10 + G10-j;
  ZORUA_ARC §8.
- **Headless replays (scratchpad `patch_sooto.py`/`sooto_replay.sh`, `patch_chain.py`/`chain_replay.sh`):** `--sooto`:
  the scene runs, Zorua lands at 44,32, the player turns to it, Zorua joins (species 570, Lv40, item 925, ball 17, moves
  Dark Pulse / Dragon Pulse / Taunt / Mimic), stage 14, controls come back and the player walks. `--pillar` all the
  way: meeting 7, vanilla's Sootopolis scene, then meeting 8 at once; with that boot's full party Zorua goes to the PC.
  (A first replay looked stuck: it had stopped pressing B before the nickname question; not a bug.)
- **Full `check` (2026-12-24):** 5871 passed, 0 failed (6295 total). 4 assumptions now: the new one is the Kingdra AI test (`ai_calc_best_move_score.c:310`), which skips itself since the other session's movepool commit 928e076cc5 raised Kingdra's stats; not from this work.
- **To playtest:** `py jade/tools/jade.py play --sooto` (or `--pillar` for the whole run from Sky Pillar). Not
  checked headless: how the drop, the green pulse on Zorua's palette and the item icon look on screen.
- **The user playtested it ("works"), then asked for two changes (playtested OK too, committed and pushed):** the Moon Ball pulled out of
  its fur is gone; Zorua "wants to join you on your adventure" and "hopped into one of your POKé BALLS" (the data keeps
  `BALL_MOON`, their pick); and a catch moment before "joined" in every case, also with a full party (PC after it): a
  hop, `enter_pokeball` (white flash into a ball), three `SE_BALL` wobbles, `SE_RG_BALL_CLICK`. ROADMAP G10-j updated. Replays: `--sooto` (party) and `--pillar` (full party, to the PC) both run
  the catch moment and end at stage 14 with controls back. Full `check`: 5871 passed, 0 failed (6295 total).

## Session 2026-12-23, later: spawns only where the player can reach, cutscenes clear spawns (S-4, S-5)

- **The user asked:** (1) every spawn but shinies should go when a cutscene starts (Cozmo's Meteor Falls scene had
  Pokémon standing in it); (2) no spawns on tiles the player cannot reach (an island that needs Surf), and spawns in
  the player's mode only (land when walking, water when surfing; after switching, old ones stay but no new ones).
- **Built (playtested OK by the user, committed and pushed):** `src/jade_spawn_reach.c`/`.h` (time-sliced flood fill, KNOWLEDGE
  "Overworld wild encounters"), hooks in `TrySelectTileForOWE`/`IsDexNavSpawnTile`, `OWE_DespawnForCutscene` called
  from `field_control_avatar.c` for coord scripts and ON_FRAME map scripts. Decisions S-4, S-5.
- **Headless replays (scratchpad):** Route 118 on land at 14,10: west bank reachable, river and east bank not;
  surfing at 24,10: the river reachable, land and a separate pond not, every water spawn on a reached tile. Route 103
  walking left and right: one fill (40 frames), 4 spawns while walking, worst frame slice 47 scanlines (a first
  non-sliced version cost 3-5 frames, rewritten). `--meteor` walking into 14,18: the coord script starts and every
  spawn leaves; spawns resume after the scene.
- **Limits to tell the user:** talk-started scenes (`lockall`) are not hooked (signs, Cut trees and the PC use the
  same path); a detour longer than the 31x25 window counts as unreachable; spawning pauses about 40 frames after
  moving 8 tiles, changing map or switching mode, while the fill reruns.
- **Full `check` (2026-12-23):** 5843 passed, 0 failed (the same 3 assumptions; 6266 total).
- **User's playtest: "very few spawns, and they stayed a long while" (real, fixed):** the fill kept the player's
  elevation on a transition tile (0: stairs, ramps), but the game sets it to 0 there so the next step may go to any
  elevation. Every floor past a staircase counted as unreachable. Measured headless (`patch_rate.py`/`rate_replay.sh`
  in the scratchpad: stand still, clear the spawns every 450 frames, count new ones; battles off), spawns per window
  with the check on / off: Meteor Falls 1F 0.79 / 2.45 before the fix, 2.43 / 2.48 after; Route 102's flat grass
  1.93 / 1.89 (never affected). "They stay long" is vanilla: at most 4 spawns at once
  (`OWE_SPAWNS_MAX`), and one leaves only when it goes off-screen (`WE_OWE_SPAWN_REPLACEMENT` FALSE), so with few
  spawns the same ones stood around.
- **Full `check` after the elevation fix (2026-12-23):** 5843 passed, 0 failed (the same 3 assumptions; 6266 total).

## Session 2026-12-23, after meeting 7: surfing spawns reset at every step (bug fix)

- **The user reported:** water Pokémon that spawn while surfing disappear at each step and different ones appear at once.
- **Cause (reproduced headless, `surf_replay.sh`/`patch_surf.py` in the session scratchpad: the Surf boot moved to
  Pacifidlog's water, walking back and forth, every OWE removal logged with its caller):** expansion 1.18.0's
  `CameraUpdate` called `TryDespawnOWEsCrossingMapConnection` on every camera step, and in a town or city that despawns
  all generated Pokémon (957 removals in the run, all from it). Only water spawns show it, because towns have no grass.
- **Fix:** upstream's own, rh-hideout PR #11259 (commit 09791b20c1, merged 2026-12-22): only when `CameraMove` crossed
  a map connection. Applied unchanged to `src/field_camera.c` (playtested OK, committed and pushed). Same replay after it: one spawn stayed
  out until it went off-screen, the next one walked up and started a battle. KNOWLEDGE "Overworld wild encounters".
- **Full `check` with the fix (2026-12-23):** 5843 passed, 0 failed (the same 3 assumptions; 6266 total).
- **For the playtest:** surf in Pacifidlog or Lilycove: spawns should stay and wander; crossing into a town from a
  route still clears the route's spawns (the option's purpose). Note: the `--surf` boot has a Repel on (250 steps,
  party Lv40), so it shows no wild spawns at all on Route 119.

## Session 2026-12-23 (goal 10: rogue Zorua meeting 7, Sky Pillar)

Built, tested headless, **playtested by the user ("works" after two fixes), committed and pushed (`ec6c18f6ec`)**: `py jade/tools/jade.py play --pillar` (mode 16) boots on
Sky Pillar's summit one step below the Rayquaza trigger, with meeting 6 done, Kyogre and Groudon in Sootopolis, seven
badges and the party at Lv45; walk up one step. Decision G10-i, ROADMAP goal 10, KNOWLEDGE §4 "Rogue Zorua, meeting 7".

- **The user picked:** the real Rayquaza sleeps until Theta-Deoxys; Zorua becomes a full Rayquaza; the real one roars
  and powers up its WILL (a green pulse, then a green outline: "Glow 2px" and "as shown" from
  `jade/art/drafts/rayquaza_will/will_mock.png`); it flies off; Sootopolis stays vanilla (no flicker); the real one stays
  grounded and goes back to sleep.
- **Built:** stage 12 `JADE_ROGUE_STANDIN`; the new object `OBJ_EVENT_GFX_JADE_RAYQUAZA_WILL` (64x64, 5 frames, own
  palette tag 0x1174; `make_will.py` writes the png and pal); `special JadeRogue_PulseObjectGreen`; 3 objects on Sky
  Pillar Top; vanilla's awakening goes to `JadeRogue_EventScript_SkyStandIn` at stage FAIR; after it,
  `SkyPillarKeepAsleep` keeps vanilla's battle Rayquaza hidden and the sleeping one shown; it got a talk script.
- **Tests:** `test/jade_rogue.c` (+2; 19/19), `test/jade_debug_battle_test.c` (+1; 11/11).
- **Full `check` 2026-12-23:** 5843 passed, 0 failed (18 known-failing, 9 expect-failing, 393 TO_DO, the same 3 assumptions; 6266 total).
- **Headless replay** (`pillar_replay.sh`/`patch_pillar.py` in the session scratchpad, boot at 14,9 straight into the
  awakening, auto-A): the whole scene to `releaseall`. Zorua ends at 18,9 facing west; the plain fake is shown there,
  then the WILL fake (palette slot 3, its own) pulses twice at 11/16 and flies to 18,2 and is removed; the real Rayquaza
  is upright (east) during it and asleep (south) at the end; vars end Sootopolis 5, Sky Pillar 1, cry done 1, stage 12.
  No follower was out on the summit in the replay.
- **First playtest (user, 2026-12-23):** the Zorua and Rayquaza animations look fine. Two issues, fixed:
  (1) Rayquaza seemed to levitate: expansion's every-object shadow sat at its 64x64 canvas bottom, two tiles below the
  coiled body, and only that tile was solid, so the player walked over the body and could talk only to the shadow.
  Now no shadow on the Rayquaza objects, the body tiles (13-15, 5-6) are made solid on load from stage STANDIN, and
  sign events there give the slumber text. (2) Sootopolis's scene didn't follow (vanilla waits for the player to go
  there): the scene now warps the player to Sootopolis's Pokémon Center door, and vanilla's scene starts.
  Replays: the scene runs on into Sootopolis's whole vanilla scene (it first hung at the warp: `fadeinbgm` had been
  dropped, fixed); a later visit (stage STANDIN, after Sootopolis) shows the six body tiles solid.
- **Full `check` after the fixes (2026-12-23):** 5843 passed, 0 failed (the same 3 assumptions; 6266 total).
- **For the re-playtest:** Rayquaza no longer floating; walking round it and talking from each side; the warp and
  Sootopolis's scene; the summit after Sootopolis (asleep, no battle).
- **Next:** meeting 8 (Victory Road's exit, ZORUA_ARC §8).

## Session 2026-12-22, late night (goal 10: rogue Zorua meeting 6, the Magma Hideout)

Built, tested headless, **playtested by the user ("works")**, committed and pushed: `py jade/tools/jade.py play --hideout` (mode 15) boots in
the Magma Hideout 4F on the corridor below Tabitha with meeting 5 done and the party at Lv32; walk left and up.
Decision G10-h, ROADMAP goal 10, KNOWLEDGE §4 "Rogue Zorua, meeting 6".

- **The user said** "let's start Zorua meeting 6"; built from their story in QUEST_DRAFTS §4 (2026-12-21). Claude's
  choices, all open to change, are listed in G10-h (trigger row 23-25,9; Zorua Lv30/34/35; fewer than the share
  allowed; Zorua stays beside the player through the battle; the defeat line "…and by a FOX").
- **Built:** stage 11 `JADE_ROGUE_FAIR`; 4F's first map script (OnTransition), 4 objects and 3 coord events;
  `special JadeRogue_ObjectEmote` replaces meeting 5's `JadeRogue_EmoteMusicNote` (emotion in `VAR_0x8005`);
  `JadeRogue_SetupFairFight` / `JadeRogue_AddPartnerZorua` / `JadeRogue_EndPartnerBattle` (a Pokémon lent for one
  battle; hook in `ReturnFromBattleToOverworld`, Nuzlocke and evolution skip it); Tabitha's battle is
  `Double Battle: Yes` on Normal, Hard and Radical (`trainers.json`, then `trainers apply`: **reload the trainers page**);
  `Debug_JadeRaisePartyLevel` (debug native) for the boot.
- **Tests:** `test/jade_rogue.c` (+3), `test/battle/jade_nuzlocke.c` (+1), `test/jade_debug_battle_test.c` (+1).
- **Headless replay** (`hideout_replay.sh`/`patch_hideout.py` in the session scratchpad: the party choice is made in
  code, since auto-A can't drive the party menu, and in the battle Tabitha's Pokémon start at 1 HP so auto-A wins): the whole scene to `releaseall`:
  Zorua leads Manectric, Mightyena and Shroomish; after the win the party is the six again in their order; Zorua,
  the traveller and Zinnia end where planned and are removed. It found one bug, fixed: the battle started from a
  coord script without `VAR_LAST_TALKED`, and the game stopped as it began. Not replayed: a loss (the whiteout),
  Hard/Radical sizes, the cancel loop. The follower was inside its ball (invisible) after the grunt's walk.
- **Full `check` 2026-12-22:** 5839 passed, 0 failed (18 known-failing, 9 expect-failing, 393 TO_DO, the same 3 assumptions; 6262 total).
- **For the playtest:** the party menu (choose 3 on Normal), Illusion opening the battle as two of the same
  Pokémon, Zorua's run past the traveller, the two white flashes, text fitting the boxes, the follower during it all.
- **Next:** meeting 7 (Sky Pillar, Zorua poses as Rayquaza; ZORUA_ARC §7) and 8.

## Session 2026-12-22, night (goal 10: rogue Zorua meeting 5, the Weather Institute)

Built, tested headless, **playtested by the user ("works")**, committed and pushed: `py jade/tools/jade.py play --shelly` (mode 14) boots in
the Weather Institute 1F below the stairs with meeting 4 done and Team Aqua inside; go up and step off the stairs.
Decision G10-g, ROADMAP goal 10, KNOWLEDGE §4 "Rogue Zorua, meeting 5".

- **User's picks:** always after meeting 3 (meeting 4 optional), the two grunts by the stairs leave, the real Shelly
  walks into view, Zorua dashes down the stairs.
- **Built:** stage 10 `JADE_ROGUE_SHELLY`; `special JadeRogue_EmoteMusicNote` (the followers' music note over any
  object); the two stair grunts' object flag moved to `FLAG_TEMP_13` (the setup copies vanilla's Aqua hide onto it).
- **Tests:** `test/jade_rogue.c` (+1, six cases), `test/jade_debug_battle_test.c` (+1); headless replay of the whole
  scene (it first hung: Shelly at 4,6 is out of view and wasn't spawned; the scene now adds her).
  Full `check` 2026-12-22: 5834 passed, 0 failed (the same 3 assumptions; 6257 total).
- **Next:** meeting 6 (Magma Hideout, Tabitha's fair double battle with Zorua in the party,
  Zinnia as "???"; QUEST_DRAFTS.md §4).

## Session 2026-12-22, Drake's sprites (G20-b), alongside uncommitted Zorua work

- **User asked for** the first trainer on the new ids (G20-a): Drake of the Orange Islands (the anime's, not the
  Elite Four). They sent an AI battle sprite and an AI overworld sheet, to be corrected to Gen 3 standards with the
  watermark removed. **His team comes next** (they said "we will make his team after this"), then id, class and place.
- **Revised after the user's review (committed and pushed 2026-12-22; the first version went out in `ee0dda162b`):** the battle sprite is now the
  AI art kept as drawn (sampled, palette-reduced, cleaned; `tp_fixes.py` and its hand redraw are deleted), the overworld has
  the AI's intense eyes back and hiker-style walking legs (front: full-width stepping leg over the tucked boot; side: wide
  stride), plus a trouser highlight colour. Review sheet: `jade/art/drafts/trainer_pics/work/drake_review.png` (git-ignored).
  Full `check` after the revision: 5834 passed, 0 failed (the same 3 assumptions; 6257 total).
  Next: his team (Showdown paste), then trainer id, class and place.
- **Trainer added (committed with Zorua meeting 6, `54fc60934b`):** `TRAINER_JADE_CHAMP_DRAKE_ORANGE` = 864 (`opponents.h`, a Champion block with a placeholder
  Pikachu at the end of `trainers.party`), so the teams page lists him under Elite Four & Champion. The user writes his teams
  there, then `trainers apply`. Full `check` after adding him: 5839 passed, 0 failed (6262 total).
- **Match-call champion (committed and pushed 2026-12-23):** `JADE_CHAMP_DRAKE_ORANGE` = 14 (after the Elite Four ids, so saved ids keep their
  meaning); `IsEliteFour` now stops at `JADE_CHAMP_LAST_E4`, `PickChallenger` draws from `sChallengers`. Intro, challenge
  and defeat lines in `jade_champion.inc` (ROADMAP G20-b). New test in `test/jade_champion.c`. Not playtested: easiest
  via `play --soar`, R+Start > Scripts > League call now, until he is the caller.
  Full `check` 2026-12-22: 5840 passed, 0 failed (6263 total), after adding `ZeroPlayerPartyMons()` to the five Zorua
  boot-setup tests in `test/jade_debug_battle_test.c` (the Shelly one failed when a test that fills the party ran first
  in the same worker).
- **Drake's teams (committed and pushed 2026-12-23):** Normal is the user's team at G11-a levels, IVs and EVs. Hard is
  Electivire and Steelix with items. Radical has Lugia Lv65 in Venusaur's place. Dragonite is physical on Hard and
  Radical. Venusaur's hidden ability is now Corrosion (`movepools.json`), and Red's Venusaur was updated with it (ROADMAP G20-b).
  Level-1 moves: Dragonite Hydro Pump; also Lanturn Heal Bell, which `champ_lv1_moves.py` was already listing from another champion's team.
  Full `check` 2026-12-23: 5843 passed, 0 failed (6266 total).
- **Dark theme (committed and pushed 2026-12-23):** the teams, movepool and placer pages are dark by default, with a
  Light/Dark button (KNOWLEDGE "Theme"). The other tool pages were already dark.
- **Movepool page edits applied (committed and pushed 2026-12-23):** the user's edits from `6670555b2b` (Eeveelutions,
  Togetic/Togekiss and Yanma/Yanmega level-up lists, 15 ability sets, 6 base-stat changes) are now in the learnsets and
  species_info. They had dropped Umbreon's Foul Play and Jolteon's Hyper Voice from level 1. Both are back (user's call; G11-b)
  because Scott's Umbreon and Wattson's Radical Jolteon use them.
- **Built:** `TRAINER_PIC_DRAKE_ORANGE` (`graphics/trainers/front_pics/drake_orange.png`, `jade/art/drafts/trainer_pics/tp_fix.py`) and `OBJ_EVENT_GFX_DRAKE_ORANGE` (`drake_orange.png`/`.pal`, palette tag 0x1172; the existing
  `ow_fix.py`/`fixes.py`/`quant.py`, which still rebuild Lisia's and Zinnia's byte-identically). KNOWLEDGE §table, ROADMAP G20-b.
  The user's raw AI images are in the git-ignored `trainer_pics/src/` and `ow_sprites/src/`.
- **Tests:** full `check` 2026-12-22 with this and the uncommitted Zorua work: 5831 passed, 0 failed (18 known-failing,
  9 expect-failing, 393 TO_DO, the same 3 assumptions; 6254 total).
- **Not seen in game yet:** no map object or trainer uses them. Not committed.
- **Other work in the tree:** uncommitted Zorua changes (Meteor Falls, `jade_rogue.*`, `debug.inc`, `jade_dev.*`, tests)
  from another session were already there; Drake's sprite work did not touch those files.

## Session 2026-12-22, evening (goal 10: rogue Zorua meeting 4, Meteor Falls)

Built, tested headless, **playtested by the user ("works")**, pushed as `ee0dda162b`: `py jade/tools/jade.py play --meteor` (mode 13) boots in
Meteor Falls 1F before the Magma/Aqua scene with meeting 3 done; walk left. Decision G10-f, ROADMAP goal 10,
KNOWLEDGE §4 "Rogue Zorua, meeting 4".

- **User's picks:** the real Cozmo walks out after the scene (vanilla change), the fake Cozmo is optional, the camera
  pans up a light shaft for the falling star, the Star Piece is an item ball.
- **Built:** stage 8 `JADE_ROGUE_STAR`; `FLAG_JADE_METEOR_STAR_PIECE` = 0x4FF (was unused); `special
  JadeRogue_IsFollowerShown`; Cozmo's wife's pre-Chimney line follows him home.
- **Tests:** `test/jade_rogue.c` (+3), `test/jade_debug_battle_test.c` (+1); headless replays (scene + Cozmo leaving;
  the talk, the vision and the return with the Star Piece picked up).
- **User's playtest:** works, but the pan up showed no sky; redone as a **silhouette vision at Sky Pillar** (Deoxys a
  streak of light striking Rayquaza, no names). Second playtest: the zigzag looked wrong and Rayquaza sat still;
  redone as a fight (Rayquaza rises and hovers, the streak glides in diagonally below it, Rayquaza beams straight
  down, the streak dodges left and strikes, Rayquaza curls and sinks). The beam is six existing orb sprites in a
  column (the user kept it over a drafted beam sprite). Then the user asked for the invader as a shadowy figure and
  picked a plain dark circle with no eyes: `OBJ_EVENT_GFX_JADE_SHADOW_ORB`, the light orb's pixels in a new dark
  palette (`jade_shadow_orb.pal`, tag 0x1173). Headless replay: the whole vision and the return
  run through. Not playtested yet.
  Full `check` 2026-12-22 after the fight rewrite: 5832 passed, 0 failed (same 3 assumptions; 6255 total).

## Session 2026-12-22, later (goal 10: rogue Zorua meeting 3, Slateport's pier)

Built, tested headless, **playtested by the user ("works")**, committed and pushed: `py jade/tools/jade.py play --net` (mode 12) boots below the
Oceanic Museum's door with the Devon Parts delivered and meeting 2 done; the sailor calls when the boot message closes.
Decision G10-e, ROADMAP goal 10, KNOWLEDGE §4 "Rogue Zorua, meeting 3".

- **User's picks:** the pier east of Stern's Shipyard, only after the museum, a sailor calls the player. They replaced
  the grunt battle: the grunt's Tentacool holds Zorua with Wrap, fought as a wild battle with no Bag and no R-button
  ball; beaten, it disappears and the grunt runs.
- **Built:** stage 7 `JADE_ROGUE_NET`; `VAR_JADE_NO_BAG_USE` (0x40A8, was unused) is now the expansion's
  `B_VAR_NO_BAG_USE`; the pier's vanilla sailor got `FLAG_TEMP_19` (hidden only during the scene).
- **Tests:** `test/jade_rogue.c` (+3), `test/jade_debug_battle_test.c` (+1); headless replay ran the whole scene (won).
  Full `check` 2026-12-22: 5824 passed, 0 failed (same 3 assumptions; 6247 total).
- **User asked for a trainer-ID estimate** (they want more trainers later; one free ID is left, TRAINER_MAY_PLACEHOLDER):
  options given in that answer: extra trainer flags appended to SaveBlock3 (old saves keep working) or a bigger trainer
  range in SaveBlock1 (shifts every system flag and var, needs a save converter). **They picked A with 864 → 896
  (32 new ids); built (G20-a), committed and pushed.** Ids 864-895 and 854 are free; flags for 864+ live in SaveBlock3.
  Full `check` 2026-12-22: 0 failed after `test/save.c`'s SaveBlock3 size was moved to 1468 (5828 passed, 6251 total).

## Session 2026-12-22 (goal 10: rogue Zorua meeting 2, Granite Cave)

Built, tested headless and **playtested by the user ("works")**, committed and pushed: `py jade/tools/jade.py play --granite` (mode 11) boots on
Route 106 one step below Granite Cave's door with meeting 1 done; walk up. Decision G10-d, ROADMAP goal 10, KNOWLEDGE §4
"Rogue Zorua, meeting 2".

- **User's picks:** spoon as an item ball at the entrance (skippable), the Kadabra in B1F's corridor, beaten = the player
  keeps the spoon, caught = the Kadabra holds it.
- **The scenes** (`data/scripts/jade_rogue.inc`, after meeting 1): 1F ON_FRAME on stage 4 (Zorua drops the ball at 37,9 and
  runs west; stage 5 `JADE_ROGUE_SPOON`); B1F coord events at 3,16 / 3,18 on stage 5 (Kadabra teleports in, Lv16 wild
  battle; Zorua giggles from the Kadabra's tile and runs; stage 6 `JADE_ROGUE_KADABRA`). New flag
  `FLAG_JADE_GRANITE_SPOON` = 0x4FA (was unused). New catch hook: `JadeRogue_SetCatchHeldItem` / `ClearCatchHeldItem`.
- **Claude's choices, open to change:** see G10-d (teleport-in, giggle on the Kadabra's tile since B1F is dark, a fled
  battle leaves it there, Inner Focus with Confusion/Kinesis/Disable).
- **Tests:** `test/jade_rogue.c` (+2), `test/battle/jade_rogue.c` (+2), `test/jade_debug_battle_test.c` (+1). Headless replay ran
  both scenes to the end (beaten ending). Found: `givemon` with one move four times hangs the game (KNOWLEDGE).
- **Full `check` 2026-12-22:** 5820 passed, 0 failed (18 known-failing, 9 expect-failing, 393 TO_DO, the same 3 assumptions; 6243 total).
- **Not done:** the quest catalogue (`jade/input/quests.json`, `vanilla_quests.py`, both untracked) has no entry for meeting 2.

## Session 2026-12-21 (goal 7: Lisia's introduction)

Built, tested headless, and the Fan Club version **playtested and approved by the user** ("the walk feels fine, lock it in"): `py jade/tools/jade.py play --lisia` (mode 10) boots in Slateport one step
below the north exit with the Devon Parts delivered; walk up one step. Decision G7-a, ROADMAP goal 7, KNOWLEDGE §4
"Lisia's introduction".

- **The scene:** `data/scripts/jade_lisia.inc`, hooked into `SlateportCity_OnTransition`; 10 objects and 5 coord events
  (x 16-20, y 5) in Slateport's `map.json`. ORAS's "Lisia's Miraculous Contest Scouting", restaged (user's second
  request) as a fan meet-up outside the POKéMON FAN CLUB with a reporter and cameraman: Ace Trainers hear about it and
  run off, the player walks 38 steps down the city into the crowd's front row (4,29), the reporter interviews Lisia,
  Lisia and Ali perform, "Eenie… meenie… miney…",
  she announces the player and gives TM Dazzling Gleam (`JadeGifts_EventScript_LisiaDazzlingGleam`,
  `FLAG_JADE_GIFT_TM_DAZZLING_GLEAM` = 0x4F9, was unused), then the shoot packs up behind a fade.
- **Research:** the earlier session's fetches were interrupted; this one read Bulbapedia's Lisia/Quotes, Dragon Quill's ORAS
  transcript and the ORAS wiki through the epctex fetch tool. Bulbapedia only answers with `jsRender: true` (403 without);
  Serebii's Slateport page has no dialogue. Sources are in the script header and ROADMAP goal 7.
- **Tests:** `test/jade_gifts.c` (+3: the trigger's gate, the gift's "already gave" path), `test/jade_debug_battle_test.c`
  (+1: the `--lisia` setup is vanilla's state after the museum).
- **User's first playtest (2026-12-21):** walking out north restarted the game. Cause: the two Ace Trainers used
  `OBJ_EVENT_GFX_COOLTRAINER_M/F`, FRLG sprites with no graphics in Emerald (NULL pointer, reset). Now
  `OBJ_EVENT_GFX_MAN_3`/`WOMAN_5`; new `test/jade_map_objects.c` fails on any map object without graphics. The user also
  asked about the Contest Hall: Emerald has none in Slateport (the Battle Tent replaced it).
- **Headless replay (how the crash was found):** a scratch copy of the WSL tree with the boot mode hardcoded, the debug
  script `goto`ing the scene, A pressed every 20 frames in `ReadKeys`, and `DebugPrintf("S %x %d")` per script command in
  `RunScriptCommand`; run `timeout 120 stdbuf -oL ./tools/mgba/mgba-rom-test -l 70 pokeemerald.gba` (without `stdbuf`
  the log's tail is lost when `timeout` kills it). The last traced command shows where it died; addresses from
  `pokeemerald.map`. After the fix the whole scene ran to `end`. It shows no pictures, so looks still need the user.
- **Fan Club rework (same day):** 10 objects now (a reporter, `OBJ_EVENT_GFX_REPORTER_M`, joins). The Ace Trainers
  are added below the north exit, removed once off-screen and their templates moved into the crowd with
  `setobjectxyperm`. The headless replay (plus a dump of `gObjectEvents` at `playbgm` and `releaseall`) shows the player
  on 4,29 with all 10 show objects spawned in place, and none left at the end. Reporter lines are Jade's own.
- **Lisia as a contest opponent (G7-b):** `CONTEST_OPPONENT_LISIA` in `src/data/contest_opponents.h`, Master Rank Beauty,
  Altaria "ALI" with Sunny Day, Flamethrower, Dazzling Gleam, Round (research and reasoning in the entry's comment and
  ROADMAP G7-b). `trainerGfxId` widened to u16. `test/jade_contest.c` (+3). Not seen in a contest yet: reaching Master
  Rank needs a save that has won Hyper Rank; she is one of 8 in the Master Beauty pool (11 after the postgame), so she
  shows up in about a third of entries.
- **What only a playtest shows:** the crowd appearing off screen as the camera walks down, the length of the walk, the Ace Trainers' run, text
  fitting the box, MUS_CONTEST as the show music, Ali's sprite (the Altaria follower picture) beside Lisia.

## Sessions 2026-12-15 to 2026-12-20 (goal 15 follow-ups, goal 16 Surf mounts)

All built, none playtested unless said. Decisions G15-c, G17-f, G18-a, G18-b, G11-b, G3-k in ROADMAP.

- **Surf mounts (goal 16):** `src/jade_surf.c`, `include/jade_surf.h`, `jade/tools/surf_mounts.py` (generator, `--apply` writes
  `graphics/jade_surf/mounts/` and `src/data/jade_surf_mounts.h`), flow `flows/90-surf-mounts.md`. Foam is baked into the mount
  picture (2 phases) in palette indices the Pokémon never uses. The user playtested `play --surf` (Route 119 pool, already
  surfing, all badges, Repel): halo, double blob and foam lag fixed; the user confirmed "all looks good".
- **Surf mount editor:** `py jade/tools/jade.py surfedit` (127.0.0.1:8771): player offset per direction (incl. sideways
  `riderDx`), draw/erase in the species palette, swap which overworld frame each direction uses, preview with the D-pad. Saves
  `jade/input/surf_edits.json`; "Save and apply" runs `surf_mounts.py --apply`, then build. The user reworked every species.
- **Followers:** drawn 1-4 px lower so they stand on the player's ground line (`jade/tools/follower_drop.py` writes
  `src/data/jade_follower_drop.h`; hook in `FollowerSetGraphics`/`RefreshFollowerGraphics`). Not playtested.
- **Dev boots:** `play --surf` and `play --surf-blob` (old blob, for comparison).
- **PC:** won't release the last Pokémon that can use Surf (G17-f). **Mulch:** the Wailmer Pail girl sells 8 mulches (G15-c).
- **Champion moves:** 36 illegal moves added at level 1 (G11-b, `jade/tools/champ_lv1_moves.py`).
- **Placements:** the user placed all TMs; `placements_apply.py` now knows `ITEM_TM_<MOVE>` names, statics get `heldItem`,
  `ivs`, `specialMoves`, `anyMoves`, and at least two attacking moves (G3-k).

## Next steps (user's order)

1. Commit when the user asks (Steven's Lati, the abilities, the docs).
2. **Quest system (G19-a):** the authoring page `jade.py quests` is built (tested headless: quests, conditions, stages,
   cutscene beats, map picking, encounters, save). Next: the user writes quests; then the game side (save array, script
   commands, PokéNav QUESTS screens, pop-ups) and a generator from quests.json.
   For brainstorming quests in another session: [QUEST_HANDOFF.md](QUEST_HANDOFF.md) (the project, the decided
   story threads, every field of the quest maker, limits, and the format to hand ideas back in).
2. **Zorua plotline** (goal 10): meetings 2-5 built and playtested 2026-12-22; meeting 6 built and playtested 2026-12-22 (`play --hideout`); meeting 7 built 2026-12-23 (`play --pillar`, awaiting a playtest); meeting 8 per ZORUA_ARC.md next, the capture at Victory Road.
3. **Lisia's introduction** (goal 7): built 2026-12-21; the user playtests with `play --lisia`.
4. **Rogue Pokémon battles.** Then Tera last (Megas and Dynamax stay off).
5. Playtests still waiting: Lisia (goal 7), goals 11-15, followers' drop, PC release block, mulch shop, the Lati story, DexNav, Riki.
6. Smaller: soaring Mirage spots and region 5; Surf with fishing, save/reload while surfing, 64x64 mounts, female overworld sprites.
7. The older team questions are all answered (G5-o).

## Earlier sessions (2026-12-11 to 2026-12-15)

### Done that session (2026-12-11 to 2026-12-14)

| Work | Where |
|---|---|
| **Goal 11 built** (user: "go ahead with placeholders") | `src/jade_champion.c`, `include/jade_champion.h`, `include/constants/jade_champion.h`, `data/scripts/jade_champion.inc`, the League maps (lobby, Elite Four rooms, champion room, Hall of Fame), hooks in `field_control_avatar.c`, `overworld.c`, `shop.c`, `battle_main.c`, `battle_script_commands.c`, `trainer_card.c`, `string_util.c`, the PokéNav League contact, `test/jade_champion.c` (10 tests). How it works: KNOWLEDGE §4 "Champion system". Design, build notes and Claude's open choices: ROADMAP goal 11. |
| **Champion teams** | `jade/tools/team_draft_champions.py`: hand-written Lisia, Scott (the user's six), Vito, Red, Leaf, Blue; derived Wally, Steven, the Elite Four as champion and the 8 gym leaders as Elite Four. Sources: TEAM_REFERENCES "Champion candidates". |
| **Trainer IDs** | 9 new (855-863) + 9 renamed unused vanilla IDs; Red/Leaf now Class Champion. Trainer flag space (864) is full. |
| **Champion art** | Battle pictures `graphics/trainers/front_pics/lisia.png` and `scott.png` from the user's images (64x64, watermark dropped, 15 colours); Overworld sprites from the user's AI sheets, cleaned by `jade/art/drafts/ow_sprites/ow_fix.py` (2026-12-21): Lisia `OBJ_EVENT_GFX_LISIA` (replaces the Lass recolour) and Zinnia `OBJ_EVENT_GFX_ZINNIA` (not placed on any map yet). Preview sheet: `out/jade_sprite_preview.png`. |
| **Playtest fixes (user, 2026-12-11)** | Error screen before champion battles (`VAR_LAST_TALKED` set before room-started battles); "CHALLENGER" in defence battle text; `{TRAINER_TITLE}` on the League guards; gold trainer card while champion; rival/Birch scene only for the first title; no wait for send-out cries at x2-x8 (`BattleAnimSpeed_IsCryHolding`). ROADMAP goal 11 "User's playtest". |
| **Walking frames for 16 standing-only people** (user: side steps must overlap like Wallace's, no split; "do that for all characters lacking a walking animation") | `jade/tools/walk_frames.py` built 6 walking frames for the Elite Four, 7 gym leaders (Juan, Norman and Wallace already walk), Cook, Old Man, Game Boy kid, Mystery Event deliveryman, Union Room attendant; pngs now 144x32, pic tables `overworld_ascending_frames`. Side step: the whole leg shape moved forward/back over the darker far leg, soles apart. User approved the GIFs (2026-12-13); rerun the script without `--write` on vanilla pngs for previews. |
| **Champion team rework (user's notes, applied 2026-12-13)** | ROADMAP G11-a and goal 11: no shared types on Hard/Radical except specialists, one weather each (rain Wallace, sun Leaf, snow Glacia, sand Steven), setup/defensive leads, Normal = the Hard team at IVs 20 for every champion (Wallace too), no doubles. `jade/tools/team_draft_champions.py --write --champions` then `jade.py trainers apply`; the approved draft is kept in `jade/reports/champion_rework_draft.py`. Also applied two pending trainers.json edits (Steven's Meteor Falls Blastoise, Drake's Kingdra Sniper). |
| **Goal 12: Riki's EV/IV training (user's design, 2026-12-13/14)** | New coast house on Route 106 (door 66,16; shore filled around it with the tileset's edge tiles, Ned and the hidden Heart Scale moved off its footprint); map `Route106_CoastHouse` + `LAYOUT_ROUTE106_COAST_HOUSE`; `src/jade_riki.c`, `include/jade_riki.h`, `data/scripts/jade_riki.inc`, hook in `battle_setup.c: CreateNPCTrainerParty`, Nuzlocke area exemption for no-catch battles, `TRAINER_JADE_RIKI` (id 853, was an unused placeholder), flags 0x27E-0x283, `B_FLAG_NO_WHITEOUT` and `WE_FLAG_NO_CATCHING` now set; `test/jade_riki.c` 6/6. ROADMAP goal 12 + G12, flows/50-riki-training.md, KNOWLEDGE §4. |
| **Goal 12 playtest fixes (2026-12-14)** | The partners appear in a white flash and idle with the new `MOVEMENT_TYPE_JADE_IDLE` (walk in place, random turns). Imposter's Transform animation played on the player's Pokémon: upstream fix #11194 backported, `test/battle/ability/jade_imposter.c` 2/2. Summary skills page: expansion's IV/EV view on (values, alternate STATS label), Jade controls L = EVs, R = IVs, A = stats, prompt top right. `play --riki` boot mode (mode 4) with a vanilla story setup through the first sail to Dewford. |
| **Greetings** | `{PLAYER_TITLE}` and `{CHAMP_HAIL}` placeholders; the hail is on the Mart clerk, the 8 leaders' post-battle lines, Birch's Pokédex rating and his aide, and (since the review) the Elite Four's intros. |
| **User's review of goal 11 (applied)** | No Elite Four door block: a champion who runs the Elite Four walks to the seat and a random challenger follows them in (`JadeChampion_EventScript_ChampionRoomSetup`, `TakeTheSeat`). Stand-in gym leaders are levelled at battle time to the replaced member's ace (`JadeChampion_GetStandInLevelShift`, `CreateNPCTrainerParty`). A champion who loses to an Elite Four member loses the title to them (Claude's choice). ROADMAP goal 11 "User's review". |
| **Champion test setup** | `Debug_EventScript_JadeChampionTest_Setup`: game cleared, holding the title, Lv75 party; `play --soar` boots with it at the League door (boot mode 3 is `--dexnav` since 2026-12-15). Debug menu Scripts 2-5: League call now, Absence in 10, E4 takes title, Never champion. KNOWLEDGE §5. Tests: `test/jade_champion.c` 13, `test/jade_debug_battle_test.c` +1. |

## Goal 13: soaring (later the same day, not committed)

The user asked for ORAS-style soaring and gave the full design. It is recorded in ROADMAP goal 13 and its G13
decision row; the flow is flows/60-soaring.md.

**Built:**
- **The 1/4 soaring map:** `jade/tools/soarmap.py --export`; preview page `out/soar/index.html`.
- **The soaring screen:** `src/jade_soar.c`.
- **The Eon Flute:** item 874; from the bag or Select, wherever Fly works.
- **Landing:** "A Land" over a visited place, a black fade, then Fly's landing.
- **Route visited flags.**
- **Dev boot:** `play --soar` (mode 5).

**The user's first playtest (same day), fixed:**
- The Eon Flute showed a "decompression failed" screen and no Lati was drawn: the Lati picture is `.rlfast`,
  now decoded per frame.
- The name and "A Land" plates now use the map pop-up's look.
- Soaring plays `MUS_ROUTE119`; B does nothing.

**The Lati story, built after the user's answers (same day), not playtested:** `data/scripts/jade_soar.inc`.
- At Steven's Route 118 scene the Latis swoop down and carry the player to Southern Island.
- The Lati the player walks up to joins at Lv30; the other roams.
- Steven gives the Eon Flute.
- No Emerald TV roamer after the Hall of Fame; the Eon Ticket visit gives the Soul Dew.
- The S.S. Tidal waits at Southern Island only with the ticket.
- Dev boot: `play --lati` (mode 6).
- Tests: `test/jade_soar.c`, 9/9.

mGBA 0.10.5 runs no Lua from the command line, so nothing was seen in game.

**The user's second playtest (same day), fixed:**
- Gated places (Safari Zone) are only a marker at their gate.
- Southern Island's bounds were a trap; every pocket now has a corridor to the mainland, checked by the tool.
- The partner is the Lati the player chose (`FLAG_JADE_PARTNER_LATIAS`), in the party or the PC. There is no
  gender rule.
- Full sweep of the gap fill: island vote, rock reach, 2-cell shores, straightened coasts, per-tileset edges,
  odd-coloured metatiles excluded.
- Tests 9/9.

**The user's third look (same day), built:**
- The user will redraw the gap fill by hand instead of more auto-tiling: `py jade/tools/jade.py soarpaint`
  opens the tile painter. It offers recommended tiles (fits the cell, used with, same kind) and patches
  (buildings, repeated blocks, the user's own). It saves `jade/input/soar_paint.json`, and its "Export to
  game" button runs `soarmap.py --export`; then build. Tested headless in Chromium: paint, pick, undo,
  patches and zoom all worked with no script errors. The user hasn't used it yet.
- The fog was removed again on the user's next look.

**The user's fourth look (same day), done:** the learned fill drew sand specks, pond water and broken trees.
- **Gap base:** each nearest map's border pattern (user's choice: "Map borders"). The user draws coasts in the
  painter.
- **Fog:** gone.
- **Painter:** shortcuts that keep working after the toolbar is used, and walls shown as a red outline.
- **Painter's "Try" (T):** fly over the current painting on a 240x160 screen with the game's camera, speeds
  and walls. It shows how much of the screen is outside the walls. Tested headless.
- **Painter's Walls tool (W):** moves the flight bounds; the maps stay flyable, and the area must stay one
  piece. "Fits here" waits for the cursor to rest on a cell; Q pins it. Tested headless. The user has painted
  262 cells so far, not exported.
- **Region-map base:** Dewford looked strange because its border tile is a tree. Gaps now follow the region map's
  land and sea; Dewford is an island. Also new: "Clear painting" and brush sizes 1x1 to 15x15. The user's cells
  (2,998 by then) were kept and exported on top.
- **Map seams:** the user found Route 107 blocking Dewford's sea exit and clipping its house. The cause was
  vanilla's connection loops, which miss by 2 metatiles. `stitch()` now puts the break where it is least seen,
  sliding along a seam, never overlapping: one slide at Route 103 -> 110. Dewford/107, Verdanturf/116 and
  Fallarbor/114 were checked at full size. `ANCHOR` pins Littleroot so the painting can't slide; no painted cell
  moved. The painter server must be restarted (the world is now 896x489).
- **Painted park entrance in the overworld:** the user painted a red-roofed house west of Littleroot. It is now
  a real map, `MAP_LITTLEROOT_PARK_ENTRANCE` (6x20, joined to Littleroot's west edge), whose door leads into the
  park. Littleroot's old gate is grass. `jade/tools/paint_to_map.py MAP_X` copies painted cells onto any map.
  Park tests rewritten; not playtested.
- **Claude Design pack:** `py jade/tools/soar_design_pack.py` -> `out/soar_design_pack.zip` (about 17 MiB).
  Brief: `jade/docs/design/SOAR_MAP_BRIEF.md`. The user takes it to Claude Design. What comes back
  as zips is checked with `py jade/tools/soar_design_import.py ZIP`, then merged with `--apply`
  (`soar_paint.json` is backed up first). After that, export, build and run the full check. The format is
  `jade/docs/design/SOAR_MAP_HANDOVER.md`. A test on the user's own painting flagged 4 one-cell
  ponds/islands and one Route 106 seam tile in it.
- **Export:** 7,510 tiles, with the user's 3,061 painted cells.
- **Claude Design's tiles 09 merged (2026-12-15, curated by Claude; ROADMAP goal 13):**
  - Real maps untouched: the Route 103/110 touch-up is dropped.
  - Gap grass and sand re-tiled as forest (rock only where rock was delivered).
  - Specks fixed: sandbars to sea, tiny ponds to land.
  - Region 5's seams blended; region 5 itself is still today's fill.
  - The folder `out/soar_design_curated_09/` passes the importer with 0 errors.
  - Paint backup: `jade/input/soar_paint.before-design-20261215-205905.json`.
  - Export: 8,212 tiles. Build OK; full `check` passed: 5786 passed, 0 failed (6208 total).
  - The re-tiling scripts live in the session scratchpad only: ask before reusing them for region 5.
- **White haze outside the flight bounds (user, 2026-12-15):** `soarmap.py` paints the map white outside the
  walls: 30% at the wall, solid white 8 metatiles out (`HAZE_EDGE`, `HAZE_RAMP`; `--no-haze` turns it off). The
  painter's "Export to game" includes it. Export: 10,413 tiles (+70 KiB of ROM from the fade's tile variants).
  Not seen in game yet: `play --soar`.

**New files (untracked):**
- `graphics/jade_soar/`;
- `include/constants/jade_soar.h`, `include/jade_soar.h`;
- `src/jade_soar.c`, `src/data/jade_soar_spots.h`;
- `data/scripts/jade_soar.inc`;
- `test/jade_soar.c`;
- `jade/tools/soarmap.py`, `jade/tools/soarmap_page.html`;
- `jade/tools/soarpaint.py`, `jade/tools/soarpaint/index.html` (and later `jade/input/soar_paint.json`);
- `jade/docs/flows/60-soaring.md`.

**Not built:**
- **The Mirage spots:** their maps and the daily rotation. Each type starts with a copy of the user's Mirage
  Tower pool, edited in the placer (user's decision).
- **Polish:**
  - the Lati in the take-off animation (it still uses the generic bird);
  - an Eon Flute icon;
  - the rider drawn behind the Lati's head when facing down.

## Goal 14: DexNav (2026-12-15, a separate session while soaring continued; committed as `b115ba12c2`, not pushed)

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

## Goal 15: moves (2026-12-15, same day as goal 14; not committed, not playtested)

The user asked for the expansion features to be switched on, then a move system: **inherent HMs, a move tutor, newer TMs, a relearner.**
Flow and table of what is where: [flows/80-inherent-hms.md](flows/80-inherent-hms.md). Decisions G15-a, G15-b, G16-a, G17-a to G17-e in ROADMAP.

**Config switches (G15-a):** berry upgrades, follower copy-wild, item descriptions (always), all battle particles, new terrain backgrounds,
`B_FLAG_INVERSE_BATTLE` = `FLAG_JADE_INVERSE_BATTLE` (0x495, for a script to set). Mail stays (user). Left off: victory-catch, random trainer
abilities, mining minigame, Megas, Dynamax, Tera (end).

**The tutor page** `py jade/tools/jade.py tutor` (127.0.0.1:8769, `jade/input/tutor.json`) is the user's workspace for TMs (150 slots), three tutors
and the NPC gifts (Gifts tab). After any change there run, in this order: `jade.py tms apply`, `jade.py tutors apply`, `jade.py tmgifts apply`, build.
The user has laid out all 150 TMs and the three tutors (Rustboro House1, Mauville House2, Fortree House3); I regrouped the TMs by theme. The Gifts
tab still holds my suggestions (the file has no `gifts` key until the user edits it); `tmgifts apply` used them.

**Built:**
- 150 TMs, `BAG_TMHM_COUNT` 150, one bit per TM in the save (`bag.tmBits`), the pocket in EWRAM; HM items gone; `jade_tm_items.h` generated.
- Inherent HMs (`src/jade_hm.c`), Flash auto-lights a dark cave, Secret Power inherent, gym leaders explain it, HM givers give TMs.
- Tutors (`data/scripts/jade_tutors.inc`, objects in the three houses), NPC TM gifts (`jade_tm_gifts.inc`, 18 NPCs + the Trick Master),
  a TM already owned becomes a Rare Candy (`obtain_item.inc`), egg-move relearner after the Pokédex, placer lists TMs with a no-source filter.
- Replacements for vanilla TMs the 150 dropped (ROADMAP G17-c).
- Tests: `test/jade_hm.c`, `test/save.c` (SaveBlock1 15564 -> 15328).

**Not done:**
- Lisia's TM (Dazzling Gleam) and Moonblast's Meteor Falls ball; 76 TMs have no source (the user places them in the placer).
- Tutor moves are **not** in the relearner (tutors sell them); say so if the user wants them.
- Mulch: the Wailmer Pail girl in Route 104's flower shop sells all 8 (built in the G3-j follow-up, G16-b).
- Mail and TV shows stay (not dropped).
- The auto-use and tutors are untested in game: Flash on the first step in a dark cave, the party menu entries, the tutor menu and prices,
  NPC gift hooks, the PC release limits for Surf (`pokemon_storage_system.c` still refuses to release the last Pokémon that knows Surf).

## Next steps (as of 2026-12-15; superseded by the list at the top)

0. **Goal 13:**
   - The user playtests:
     - `play --soar`: the flute, the Lati sprite, the plates, the music, landing.
     - `jade.py soarpaint`: the gaps now hold Claude Design's tiles 09 (curated). Reload the page first. The user
       touches up by hand, including the corner at x 246-252, y 40-48 (region 5 meets region 6's rock), then
       Export to game and build.
   - Region 5 (north-west, x 0-247, y 0-229) still needs a delivery from Claude Design.
     - `play --lati`: walk up to Steven, the Latis' swoop, Southern Island, the choice, the roamer, the flute,
       then fly home.
   - Then build the Mirage spots.
1. **Playtest goal 12 again with `py jade/tools/jade.py play --riki`.** The user's first playtest (2026-12-14)
   gave four notes, all fixed but not yet seen in game:
   - the partners' white flash and their idle (walk in place, random turns; they all start facing down);
   - Ditto's Transform animation on Ditto, with its sprite changing (upstream fix #11194);
   - the summary skills page: L = EVs, R = IVs, A = stats, hint "L EV R IV" / "A STATS" top right, the STATS
     label switching to IVs/EVs.
   Still to try: a loss (no whiteout, paid IVs with the ¥20,000), the six sparring battles (EVs gained, can't be
   caught, they stay), the EV reset, and the champion congratulation (`play --soar` with
   FLAG_JADE_RIKI_LOST set via the debug menu). Save a state before the trial to try both outcomes.
1. **Playtest goal 11 with `py jade/tools/jade.py play --soar`** (it holds the champion title at the League door). Things only a playtest shows: the walk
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
