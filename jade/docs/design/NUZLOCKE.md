# Design: Nuzlocke mode, lost runs and the Littleroot park

Status: all rules agreed 2026-12-07 (D3, D4, Q2, Q-a, Q-b, Q-c, Q-d, P-1, P-2), details 2026-12-08
(N-1 to N-4). Being built.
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
| Starter, gifts, statics | The starter doesn't use up Route 101 (N-5). Static Pokémon (Kecleon, legendaries…) are wild battles and follow the area rule. A gift uses up its area if the area is still open; it is still given if the area is used (P-2). | Gift scripts set the area flag |
| Whiteout | The run is lost (§4). | `overworld.c: CB2_WhiteOut` branch |

Outside Nuzlocke, a whiteout keeps vanilla behaviour: lose some money, wake at the last Pokémon Center.

## 3. What the park is made from

The park doesn't store Pokémon, only species. That keeps it small, needs no reserved PC boxes, and
matches the rule that park Pokémon come back fresh (Q-a).

- **Run catch log.** Every successful ball catch this run appends the species *as caught* to a log
  (`battle_script_commands.c: Cmd_givecaughtmon`). A Treecko that became Sceptile is logged as Treecko.
  It doesn't matter whether the Pokémon later dies, stays in the party or sits in the PC.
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

The map is designed later in Porymap. Until then a placeholder map holds the mechanism.

- **The map is always there**, in every run, Nuzlocke or not (Q-c). Only the Pokémon in it vary.
- **Who may catch:** only a Nuzlocke run that follows a lost Nuzlocke run, and exactly **one** park
  Pokémon in that run (run flag `PARK_PICKED`). A non-Nuzlocke run sees an empty park (Q-c). So does a
  Nuzlocke run started from a fresh New Game, because the park list starts empty.
- **Spawns:** on map load, if the run is Nuzlocke, the list isn't empty and no pick was made yet, up to
  12 object events show random species from the park list (the object-event limit is about 16).
  Otherwise none show and a sign says the park is quiet.
- **Battle:** talking to or touching one starts a Safari-style battle with no player Pokémon on the field.
  Menu: Ball / Run. The Park Ball catches at 100%. Run returns to the map, and the player can choose
  another.
- **The catch:** a fresh Lv5 Pokémon of that species with its natural Lv5 moveset
  (`pokemon.c: GiveMonInitialMoveset`, which `CreateMon` already applies), random nature, IVs and
  gender, the player's OT. It goes to the party (or the PC if the party is full), the naming screen opens,
  and it is logged as a catch. Its species leaves the park list, `PARK_PICKED` is set, and the other
  objects vanish.
- The park is outside the first-encounter rule, and the dupes clause doesn't block it: it is the run's
  one free pick. It does count as caught for later dupes checks.
- Q-b said a knocked-out park Pokémon stays. With no player Pokémon in the battle it can't be knocked
  out, so that case doesn't arise.

## 6. Engine risks and how each is handled

| Risk | Handling |
|---|---|
| Empty park list | Spawn script checks the count first. No objects, a sign explains. The battle code is never reached. |
| Safari-type battle with an **empty party** (the player can visit before the starter) | The battle code assumes at least one party mon in several places (battler setup, HP boxes, end-of-battle EXP and party checks). Build a dedicated battle type or a Safari variant and test it with 0 mons in a battle test. |
| Starter event with a park Pokémon already in the party | `battle_setup.c: CB2_GiveStarter` gives the starter with `ScriptGiveMon`, which lands in slot 2. `CB2_StartFirstBattle` uses `BATTLE_TYPE_FIRST_BATTLE` with the party's first mon. Swap the starter into slot 1 before the battle, so the event plays out unchanged. |
| Scripts that assume an empty party before the starter | Audit Littleroot, Route 101, Mom's house and the follower scripts for `GetPartySize`/`specialvar` checks. The follower will show the park Pokémon before the starter, which is fine. |
| Park list wiped by the run reset | Handled (step 4): kept before `ClearSav3()`, put back after. `test/jade_nuzlocke.c` checks what is kept and what is reset. |
| New trainer ID after the reset | Handled (step 4): kept the same way, put back right after `InitPlayerTrainerId()`. |
| A reset between the loss and the next run's first save | Handled (step 4): the loss is saved before the "journey ends" text; Continue on that save opens the next run's settings. |

## 7. Storage (no change to the existing save blocks' layout)

| Data | Where | Size |
|---|---|---|
| Park list (species IDs of the last lost run) | SaveBlock3 `jadeParkSpecies`, `jadeParkCount` (expansion's extension block, 1624 B capacity) | u16 × 120 + 1 = 241 B |
| Run catch log | SaveBlock3 `jadeCatchLog`, `jadeCatchLogCount` | u16 × 120 + 1 = 241 B (a full log stops logging; a Nuzlocke run catches about 90) |
| Used areas | SaveBlock3 `jadeAreaUsed`, one bit per map section (209) | 32 B |
| Difficulty | `VAR_JADE_DIFFICULTY` (0x404E), built in goal 5 | |
| Nuzlocke on | `FLAG_JADE_NUZLOCKE` (0x20), built in goal 5 | |
| `PARK_PICKED` | a free flag (374 unused) | |

SaveBlock3 grows, but it is the expansion's spare block, so SaveBlock1 and SaveBlock2 keep their
layout. Saves made before this feature load with an empty park.

## 8. Build order

1. ~~Settings menu after the new-game intro (difficulty plus Nuzlocke), var and flag.~~ Built with goal 5
   (`src/jade_run_settings.c`); the lost-run flow reopens it.
2. ~~Run catch log, forced nicknames, death marking, release after battle.~~ Built 2026-12-08
   (`src/jade_nuzlocke.c`). The log is written when a battle ends with `B_OUTCOME_CAUGHT`.
3. ~~Area flags, dupes clause, shiny exception, gift handling.~~ Built 2026-12-08. The starter
   (`ScriptGiveMon`, used only by `CB2_GiveStarter`) uses no area (N-5); its slot fix is step 5.
4. ~~Lost-run flow: scene, log → park list, settings menu, run reset that keeps the trainer ID and park
   list.~~ Built 2026-12-08. The "not active yet" notes in the Options box and on the settings screen are
   gone. Step 6 adds a page to the "journey ends" text about the park, once the park exists.
5. Starter slot fix and the party-assumption audit.
6. Park: empty-party Safari battle, Park Ball, spawns, placeholder map.
7. Tests: battle tests for death marking, catch blocking and the empty-party park battle; a reset test
   that checks what is kept and what is cleared.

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
