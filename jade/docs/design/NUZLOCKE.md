# Design: Nuzlocke mode, lost runs and the Littleroot park

Status: all rules agreed 2026-12-07 (D3, D4, Q2, Q-a, Q-b, Q-c, Q-d, P-1, P-2), details 2026-12-08
(N-1 to N-10). Built 2026-12-08; the park map is a placeholder until the user redraws it (N-7,
[PARK_MAP.md](../PARK_MAP.md)).
Roadmap goal 5b. Depends on the new-game settings menu (goal 5).

Flowcharts: [flows/20-run-lifecycle.md](../flows/20-run-lifecycle.md) (new game, lost run, park) and
[flows/21-nuzlocke-battle.md](../flows/21-nuzlocke-battle.md) (battle rules). This file holds the detail
behind them.

## 1. Settings

- Two settings, chosen together on one menu right after the new-game intro (name and gender):
  **Difficulty** (Easy / Normal / Hard / Radical) and **Nuzlocke** (On / Off). They stack.
- Both are locked for the run (D4). The only way to change them is the lost-run menu (§4).
- Storage: `VAR_JADE_DIFFICULTY` (0x404E) and `FLAG_JADE_NUZLOCKE` (0x20), set at the end of
  `NewGameInitData`, so the new-game wipe doesn't clear them. Built with goal 5 (`src/jade_run_settings.c`).

## 2. Rules while Nuzlocke is on

| Rule | Behaviour | Mechanism |
|---|---|---|
| Death | A Pokémon that faints in a battle where losing whites out (wild and trainer battles, N-1) is dead. Nothing can revive it. Its held item goes back to the bag, or on Radical is lost with it (N-3). | Mark on faint. After the battle it is released with a message (P-1, see §3). Faints in the Frontier, Trainer Hill, secret bases and link battles don't count. |
| First encounter | Only the first wild Pokémon met in each area can be caught. Later battles there are fine, for EXP only. The rule starts once the player has the Pokédex (N-2). | One flag per map section (`gMapHeader.regionMapSectionId`, about 90 in Hoenn, from the 375 unused flags). `WE_FLAG_NO_CATCHING` is set at battle start when the area is used up. The area flag is set when the battle ends: caught, knocked out or fled. |
| Dupes clause | If the first encounter belongs to an evolution family already caught this run, it doesn't use up the area. Next encounter, same rule. | This run's Pokédex caught flags, checked by family |
| Shiny exception | A shiny can always be caught and doesn't use up the area. | Check at battle start |
| Nicknames | Every catch opens the naming screen directly, without the yes/no question. | `Cmd_trygivecaughtmonnick` |
| Starter, gifts, statics | The starter doesn't use up Route 101 (N-5). Static Pokémon (Kecleon, legendaries…) are wild battles and follow the area rule. Quest world encounters (rogue, event) will be the same: wild battles under the area rule, so they use up their area and can be caught only if it's still open (N-11, user 2026-12-21). Zorua catching itself at Victory Road's exit is not an encounter and uses no area (N-11). A gift uses up its area if the area is still open; it is still given if the area is used (P-2). | Gift scripts set the area flag |
| Whiteout | The run is lost (§4). | `overworld.c: CB2_WhiteOut` branch |

Outside Nuzlocke, a whiteout keeps vanilla behaviour: lose some money, wake at the last Pokémon Center.

## 3. What the park is made from

The park doesn't store whole Pokémon. Each entry is a 6-byte record: the species *as caught*, plus the
nature, IVs and shininess (N-10). That keeps it small and needs no reserved PC boxes. Park Pokémon still
come back fresh at Lv5 (Q-a), but with the nature, IVs and shininess they had, so mints, Hyper Training
and other IV items used on them aren't wasted.

- **Run catch log.** Every successful ball catch this run appends a record to a log
  (`battle_script_commands.c: Cmd_givecaughtmon` → `JadeNuzlocke_LogCatch`). A Treecko that became
  Sceptile is logged as Treecko. Every catch goes to the park whether it later dies, stays in the party
  or sits in the PC.
- **Catch ID.** The caught Pokémon keeps its place in the log in 8 bits the Pokémon data didn't use
  (`MON_DATA_JADE_CATCH_ID`, 1 to 100, 0 = not a catch of this run). Through it the log entry is brought
  up to date twice: when the Pokémon dies (just before it is released) and when the run is lost (every
  caught Pokémon still in the party, the PC boxes or the Day Care). The record takes the nature with any
  mint (`MON_DATA_HIDDEN_NATURE`), each IV, or 31 where the stat is hyper-trained, and the shininess. A
  Pokémon with another OT (traded in) doesn't update anything, and a Shedinja gets no catch ID (only
  Nincada was caught). A Pokémon released from the PC keeps its last update, usually the catch itself.
- **Never logged** (Q-b, to avoid dupes): the starter, gifts, trades, eggs and fossils. They arrive
  through `script.c: ScriptGiveMon` or trade/daycare code, never through a ball catch.
- A park Pokémon caught in a later run is a ball catch, so it is logged again and goes back to the park
  if that run is lost too.
- **Dead Pokémon (P-1):** since the park comes from the log, a dead Pokémon needs no storage.
  It is released after the battle with a message, so all 14 PC boxes stay usable.

## 4. Losing a run (whiteout with Nuzlocke on)

1. The battle ends in a loss → a "your journey ends here" scene instead of the normal whiteout.
2. The park list is **replaced** by the run catch log: the park holds only the run just lost (Q-d).
   Then the log is cleared. A lost run with no catches leaves the park empty.
3. The settings menu (§1) opens again: Nuzlocke On/Off and difficulty.
4. Run reset: a copy of `NewGameInitData` (new_game.c) with these differences. Birch's speech is skipped
   (the name and gender already exist) and so is the intro (N-6): the run starts in the middle of
   Littleroot Town with the truck, Mom, the wall clock, Dad on TV and the rival done, and Birch's rescue
   on Route 101 next. `data/scripts/jade_nuzlocke.inc` sets the flags and vars the vanilla intro leaves.

| Kept across runs | Reset |
|---|---|
| Player name, gender, **trainer ID** (park Pokémon get the player's OT and obey), options (text/anim speed etc.), the wall clock's time, the park list, the new settings | Items and bag, money (back to 3000), PC items, all story and event flags and vars, badges, Pokédex, party, all PC boxes, berries, secret bases, TV, records, play time |

`NewGameInitData` calls `ClearSav3()` (wipes the park list) and `InitPlayerTrainerId()` (new ID). The run
reset saves both before and restores them right after `InitPlayerTrainerId()`, so everything later in
`NewGameInitData` (the Mauville old man, for one) sees the kept ID. A New Game from the title screen keeps
neither: the park is empty and the ID is new.

Built 2026-12-08 (`src/jade_nuzlocke.c`, `src/jade_run_settings.c`). Saving (N-4) happens twice:

- When the run is lost, before the "journey ends" text: a reset can't undo the loss. That save marks the
  run lost (`jadeRunLost`), so Continue on it goes straight to the text and the next run's settings.
- When the next run starts, right after the reset: Continue on it warps to the middle of Littleroot.
  Like any new game the first save wipes the Hall of Fame and other record sectors.
- The wall clock keeps the lost run's time (it lives in SaveBlock2, which the reset doesn't clear).

## 5. The Littleroot park

The map is designed later in Porymap (N-7, how-to in [PARK_MAP.md](../PARK_MAP.md)). Until then a
placeholder map holds the mechanism.

- **The map is always there**, in every run, Nuzlocke or not (Q-c). Only the Pokémon in it vary.
- **Who may catch:** only a Nuzlocke run that follows a lost Nuzlocke run, and exactly **one** park
  Pokémon in that run (run flag `PARK_PICKED`). A non-Nuzlocke run sees an empty park (Q-c). So does a
  Nuzlocke run started from a fresh New Game, because the park list starts empty.
- **Entrance (N-8, now):** a house west of Littleroot, drawn by the user (2026-12-14), on a small map joined
  to Littleroot's west edge. Its door leads into the park, out of a red-roofed house's door there (2026-12-30; it was an open-sided gate), and back.
- **Entrance (N-8, first design):** a gatehouse on Littleroot's west side. Its door leads into a gate building with an
  attendant, and the gate's other door leads into the park. The park is its own map, joined by warps
  only, so it can be any size.
- **Spawns (N-9):** while the player is in the park, if the run is Nuzlocke, the list isn't empty and no
  pick was made yet, park Pokémon keep appearing in its tall grass the way overworld encounters do on a
  route. Each is a random entry of the whole park list, so any number of park species can turn up over
  time without leaving the map. Up to 4 are out at once (the expansion's limit, `OWE_SPAWNS_MAX`); in
  the park the oldest is replaced every 4 seconds. They all wander calmly: none runs away or hides.
  Otherwise none appear, and the attendant says the park is quiet.
- **Outside a Nuzlocke run (N-12, 2026-12-30):** the park is where the party comes out to play. Every Pokémon
  of the party that can battle (no eggs, none fainted) walks about the park as an object
  (`LOCALID_LITTLEROOT_PARK_MON_0`–`5`, graphics `OBJ_EVENT_GFX_VAR_0`–`5`, hidden by `FLAG_TEMP_11`–`16`, set up by
  `JadePark_SetupPlay` on the map's ON_TRANSITION), the follower stays in its ball. They can't be battled and
  bumping into them does nothing. Talking to one gives it +2 friendship, plays its cry and then the follower's
  lines for it (`JadePark_TalkAction`: the object stands in for the follower while `GetFollowerAction` runs). The
  day's first visit gives each of them +10 friendship (`FLAG_DAILY_JADE_PARK_PLAY`) and says so.
- **Battle:** talking to or touching one starts a Safari-style battle with no player Pokémon on the field.
  Menu: Ball / Run. The Park Ball catches at 100%. Run returns to the map; the Pokémon run from leaves,
  as overworld encounters do, and others keep appearing.
- **The catch:** a fresh Lv5 Pokémon of that species with its natural Lv5 moveset, the nature, IVs and
  shininess of its park entry (N-10), the gender shown on the map, the player's OT. It goes to the party
  (or the PC if the party is full), the naming screen opens, and it is logged as a catch. Its entry leaves
  the park list, `PARK_PICKED` is set, and the other park Pokémon vanish.
- The park is outside the first-encounter rule, and the dupes clause doesn't block it: it is the run's
  one free pick. It does count as caught for later dupes checks.
- Q-b said a knocked-out park Pokémon stays. With no player Pokémon in the battle it can't be knocked
  out, so that case doesn't arise.

How it is built (2026-12-08, `src/jade_park.c`):

| Part | Where and how |
|---|---|
| Map | `data/maps/LittlerootPark` (layout `data/layouts/LittlerootPark`), 24×22 (redrawn 2026-12-30): a tree border, five tall-grass patches where the Pokémon appear (no encounter table), a sand path, a flower bed, a pond, and a red-roofed house whose door (18,6) is the only warp. No map connection. Map section `MAPSEC_LITTLEROOT_TOWN`, no name popup, Littleroot's music. Appended last to `gMapGroup_TownsAndRoutes` and to `layouts.json`, so no existing map or layout number moves. |
| Gate (N-8, open-sided since 2026-12-09) | No inside map. Littleroot: a lab-style 3×4 gate at x 0–2, y 15–18, open on its right side; the walk-in tile (2,18) = warp 3 → park warp 0, a "LITTLEROOT PARK" sign at (3,17). Park: the mirrored gate at x 15–17, y 3–6, walk-in tile (15,6) → Littleroot warp 3. The walk-in tiles are new `gTileset_Petalburg` metatiles 657/659 with `MB_NON_ANIMATED_DOOR`, so the warp fires on stepping in and the arrival steps the player one tile on (`Task_ExitNonAnimDoor`); 656/658 are the open side's upper half. A Camper at (14,5) in the park says whether the park is open, quiet or already picked from. The old gatehouse map `LittlerootTown_ParkGate` was removed; it was last in `gMapGroup_IndoorLittleroot`, so no map number moved. Tests: "Park gate" in `test/jade_park.c`. |
| Spawns (N-9) | The expansion's generated overworld encounters (`wild_encounter_ow.c`), with Jade hooks for the park map (`JadePark_IsParkMap`): the map counts as having land encounters; `CreateEnemyPartyOWE` calls `JadePark_CreateSpawnMon`, which picks a random park-list entry (trying 8 times for a species that isn't out already), makes the Lv5 from it (`JadePark_CreateMon`: the entry's nature, IVs and shininess, the player's OT) and remembers which entry each of the 4 spawn slots shows, so a shiny entry looks shiny on the map; Repel and lead abilities don't block it; the movement is always `MOVEMENT_TYPE_WANDER_AROUND_OWE`; spawn replacement is on (`UseSpawnReplacementOWE`). When the park closes, the update loop removes them all. Spawns need a tall-grass tile within the 15×9 tiles around the player. |
| Touching one | Talking to it or bumping into it runs `LittlerootPark_EventScript_ParkMon` instead of the expansion's `InteractWithOverworldWildEncounter` (`GetGeneratedOWEScript`): it walks up, a cry, then `tryoverworldwildencounter`. In `StartWildBattleWithOWE` the park branch calls `JadePark_StartBattle`, which finds the entry the Pokémon shows (`JadePark_GetEntryForOWE`: the one its spawn slot remembers, else, after loading a save made in the park, the first entry of that species with the same shininess), makes the Lv5 from it with the gender shown on the map, and starts `battle_setup.c: BattleSetup_StartJadeParkBattle`, a `BATTLE_TYPE_SAFARI` battle whose end (`CB2_EndJadeParkBattle`) returns to the waiting script. |
| The battle | The expansion's Safari code chooses menus by action set (`safari_zone.h`); the park is a third set, `SAFARI_ACTIONS_JADE_PARK`: menu "Ball / Run" on one row, the ball thrown is the Park Ball, no ball count is used, the escape factor is 0, the healthbox says "Park Ball". `battle_script_commands.c` makes the Park Ball a guaranteed catch (Ultra Beasts too). |
| After a catch | `JadePark_EndBattle` removes that entry from the park list (another entry of the same species stays) and sets `FLAG_JADE_PARK_PICKED` (0x21). The script then removes the other park Pokémon (`JadePark_ClearSpawns`) and no more appear. The catch log, forced nickname and party/PC handling are the normal catch path. |
| Before the Pokédex | A park pick can come before Birch's Pokédex: the species is still marked caught (the dupes clause counts it) but no Pokédex page is shown. The start menu shows POKéMON when the party isn't empty, since `FLAG_SYS_POKEMON_GET` only comes with Birch's bag. |
| Nuzlocke rules | Safari battles (the Safari Zone too) can't kill: none of the player's Pokémon fight, so running from the park with an empty party isn't a loss. The area rule skips the park battle only; the Safari Zone keeps it. |
| "Journey ends" text | When the lost run caught anything it adds a page: the catches now wait in LITTLEROOT PARK, and a Nuzlocke run may take one. |

## 6. Engine risks and how each is handled

| Risk | Handling |
|---|---|
| Empty park list | Handled: `JadePark_IsOpen` is checked before anything spawns. Nothing appears; the gate's attendant says the park is quiet. The battle code is never reached. |
| Overworld-encounter code on a map with no encounter table | Handled: the park hooks come before every use of the map's encounter header in `wild_encounter_ow.c` (spawn check, species, battle start). `test/jade_park.c` tests the species pick; the spawning itself needs the playtest. |
| Safari-type battle with an **empty party** (the player can visit before the starter) | Handled by using the expansion's Safari battle, which already keeps the player's side out: it zeroes the player battler, has no party summary, no EXP (`BattleTypeAllowsExp`), no faint handling, and its own healthbox. The battle test runner can't start a Safari battle, so `test/jade_park.c` calls the park's hooks directly and `test/battle/jade_park.c` tests the Park Ball. The full battle needs a playtest. |
| Starter event with a park Pokémon already in the party | Handled: `CB2_GiveStarter` calls `JadePark_PutStarterFirst` after `ScriptGiveMon`, so the starter is in slot 1 for `CB2_StartFirstBattle` and the park Pokémon moves behind it. |
| Scripts that assume an empty party before the starter | Audited 2026-12-08: Littleroot, the houses, Mom, Route 101, the lab and the follower scripts. The lab names slot 1 and reads the lead Pokémon, both right with the slot fix. Only the start menu's POKéMON entry depended on `FLAG_SYS_POKEMON_GET`; it now also shows with a non-empty party. The rival's mother still keys on that flag, which stays story-correct. The follower shows the park Pokémon until the starter joins. |
| Park list wiped by the run reset | Handled (step 4): kept before `ClearSav3()`, put back after. `test/jade_nuzlocke.c` checks what is kept and what is reset. |
| Saves from before the catch records (N-10) | Handled: `JadeNuzlocke_UpgradeSave` (called by `save.c: LoadGameSave`) converts them; see §7. |
| New trainer ID after the reset | Handled (step 4): kept the same way, put back right after `InitPlayerTrainerId()`. |
| A reset between the loss and the next run's first save | Handled (step 4): the loss is saved before the "journey ends" text; Continue on that save opens the next run's settings. |

## 7. Storage (SaveBlock1 and SaveBlock2 unchanged)

| Data | Where | Size |
|---|---|---|
| Layout marker | SaveBlock3 `jadeSaveMagic` = `JADE_SAVE_MAGIC` (0x4A44), set by every new game | 2 B |
| Park list (records of the last lost run) | SaveBlock3 `jadePark`, `jadeParkCount` (expansion's extension block, 1624 B capacity) | `struct JadeParkMon` (6 B: species 11 bits, nature 5, six IVs of 5, shiny 1, has-stats 1) × 100 + 1 = 601 B |
| Run catch log | SaveBlock3 `jadeCatchLog`, `jadeCatchLogCount` | 6 B × 100 + 1 = 601 B (a full log stops logging; a Nuzlocke run catches one per map section with wild Pokémon, about 65, plus shinies and the park pick) |
| Catch ID | Each Pokémon: `MON_DATA_JADE_CATCH_ID`, the 6 + 2 unused bits of `struct PokemonSubstruct0` (`jadeCatchIdLow`, `jadeCatchIdHigh`) | 0 B extra |
| Used areas | SaveBlock3 `jadeAreaUsed`, one bit per map section (209) | 32 B |
| Difficulty | `VAR_JADE_DIFFICULTY` (0x404E), built in goal 5 | |
| Nuzlocke on | `FLAG_JADE_NUZLOCKE` (0x20), built in goal 5 | |
| Park pick used | `FLAG_JADE_PARK_PICKED` (0x21), cleared by the run reset | |

SaveBlock3 is 1464 of its 1624 B (`test/save.c`), the expansion's spare block, so SaveBlock1 and
SaveBlock2 keep their layout. After the Nuzlocke fields come DexNav's search levels (goal 14: 4 bits for each
of 448 wild-species slots, 224 B), since the expansion's own (1 B per species) don't fit. Other expansion
features that also live there (item description flags, Apricorn trees, Safari saving) would need the 160 B left. Saves from before the Nuzlocke data load with an empty park. Saves from the
first layout (species-only lists of 120, 2026-12-08) have no marker: on load they are converted, keeping
species, counts, used areas and the lost-run flag. Their entries have `hasStats` FALSE, and the park gives
those Pokémon a random nature and IVs as before.

## 8. Build order

1. ~~Settings menu after the new-game intro (difficulty plus Nuzlocke), var and flag.~~ Built with goal 5
   (`src/jade_run_settings.c`); the lost-run flow reopens it.
2. ~~Run catch log, forced nicknames, death marking, release after battle.~~ Built 2026-12-08
   (`src/jade_nuzlocke.c`). The log is written by `Cmd_givecaughtmon`, before the catch goes to the party
   or PC; since N-10 it holds records, brought up to date at death and at the run's loss.
3. ~~Area flags, dupes clause, shiny exception, gift handling.~~ Built 2026-12-08. The starter
   (`ScriptGiveMon`, used only by `CB2_GiveStarter`) uses no area (N-5); its slot fix is step 5.
4. ~~Lost-run flow: scene, log → park list, settings menu, run reset that keeps the trainer ID and park
   list.~~ Built 2026-12-08. The "not active yet" notes in the Options box and on the settings screen are
   gone. Step 6 adds a page to the "journey ends" text about the park, once the park exists.
5. ~~Starter slot fix and the party-assumption audit.~~ Built 2026-12-08 (`JadePark_PutStarterFirst`,
   the start menu's POKéMON entry).
6. ~~Park: empty-party Safari battle, Park Ball, spawns, placeholder map.~~ Built 2026-12-08 (see §5).
   The "journey ends" text has its park page.
7. ~~Tests.~~ `test/jade_nuzlocke.c`, `test/jade_park.c`, `test/battle/jade_nuzlocke.c`,
   `test/battle/jade_park.c`. The park's own battle can't run in the battle test runner (see §6).

## 9. Answered questions (2026-12-07)

| ID | Question | Answer |
|---|---|---|
| Q-c | May a non-Nuzlocke run catch from the park? | No. The park is only stocked after a lost Nuzlocke run, for a Nuzlocke run. Non-Nuzlocke runs still see the park map, empty. |
| Q-d | Park cumulative over lost runs, or only the last? | Only the last lost run. |
| P-1 | Release dead Pokémon after the battle? | Yes. |
| P-2 | Still give a gift when its area is already used? | Yes. |

## 10. Answered details (2026-12-08)

| ID | Question | Answer |
|---|---|---|
| N-1 | Do faints kill where losing doesn't white out (Frontier, Trainer Hill, secret bases, link)? | No. Only wild and trainer battles where a loss whites out. |
| N-2 | Do wild battles before the Pokédex (no Poké Balls yet) use up their area? | No. The area rule starts with FLAG_SYS_POKEDEX_GET. Gifts always use their area (the starter no longer does, N-5). |
| N-3 | What happens to a dead Pokémon's held item? | Back to the bag; on Radical it is lost with the Pokémon. |
| N-4 | Save automatically after a lost run? | Yes: the new run is saved right away. |
| N-5 | (Playtest) Can Route 101 still be caught on? | Yes: the starter doesn't use up Route 101. |
| N-6 | (Playtest) Where does the next run start? | In the middle of Littleroot Town, intro done (clock set, rival met); Birch's rescue is next. Not the truck. |
| N-7 | What does the park map look like for now? | A temporary empty square the size of Littleroot with some grass; the user redraws it later. |
| N-8 | (Park review) How does the player get into the park? | Through a gate: a gatehouse with doors, not by walking off Littleroot's edge. |
| N-9 | (Park review) Which park Pokémon appear, and when? | Any species of the park list, appearing while the player is there, without leaving and coming back; more than 12 species must be possible. (Details chosen by Claude: overworld encounters on tall grass, up to 4 at once, the oldest replaced every 4 seconds, calm wandering.) |
| N-10 | (Park review) Do park Pokémon keep anything from the lost run? | Their nature, IVs and shininess, as they were at death or when the run was lost, so resources spent on IVs and natures (mints, Hyper Training) carry into the park. Every catch goes to the park, dead or alive (confirms Q-a's catch log). Still a fresh Lv5 with its natural moves. |
