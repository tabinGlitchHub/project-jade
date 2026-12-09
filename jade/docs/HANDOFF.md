# Session handoff (2026-12-09)

Where the last session stopped, for the next one. Read [flows/README.md](flows/README.md) first, then
this. Decisions are in [ROADMAP.md](ROADMAP.md) (the source of truth); this page only says what is in
flight. Replace it at the end of each session.

## State of the tree

- Last commit: `d88caad3db` (goal 3 part 1). **Everything since is uncommitted** (~107 files). The user
  hasn't asked to commit. When they do, check `git status` for `.gba`, `.sav` or the ROM folder first
  (the remote is public).
- `py jade/tools/jade.py build`: OK. `py jade/tools/jade.py check`: 5,733 passed, 0 failed, 2
  assumption failures that were there before (Tera Revelation Dance).
- Flows render cleanly: 10 diagrams, 0 errors.

Uncommitted work, by goal:

| Work | Status |
|---|---|
| Goal 3: tickets from NPCs, shops selling evolution items, placer item mode, generated statics/items (G3-a to G3-i) | Built and tested. `jade.py avail` = 430/432 (Zorua/Zoroark wait for Zorua part 2). The user places Pokémon, statics and items with `jade.py placer`; **Claude never chooses placements**. |
| Goal 10, rogue Zorua part 1 (G10-a): Route 102 theft, Petalburg sighting, Woods chase battle | Built and tested. The user played it in the test ROM: the scenes work. |
| Dev boot ROMs: `py jade/tools/jade.py play --rogue` / `--battle` | Built. The rogue test save follows the vanilla flag order up to Oldale and leaves Petalburg untouched (`Debug_EventScript_JadeRogueTest_Setup` in `data/scripts/debug.inc`). |
| Park gate, N-8 changed (user, 2026-12-09): open-sided gate, no gatehouse map | Built and tested ("Park gate" tests in `test/jade_park.c`), **not yet playtested**. |

## Park gate details (new this session)

- Littleroot: a lab-style 3×4 gate at x 0–2, y 15–18, open on the right; walk-in tile (2,18) = warp 3 →
  park warp 0. Sign at (3,17). The old hut area (x 0–2, y 11–16) is grass now.
- Park: the mirrored gate at x 15–17, y 3–6; walk-in tile (15,6) → Littleroot warp 3. The attendant
  (Camper, `LittlerootPark_EventScript_Attendant`) stands at (14,5).
- Four new blocks were appended to `gTileset_Petalburg`: metatiles 656/657 (open side facing right, upper/lower)
  and 658/659 (facing left); the lower ones are `MB_NON_ANIMATED_DOOR`. 12 tiles were also appended to
  `tiles.png` (now 128×88, still 4-bit indexed).
- `data/maps/LittlerootTown_ParkGate` is deleted (it was last in `gMapGroup_IndoorLittleroot`).
- Previews: `jade/tools/mapview.py` renders any map (`mapview.render_map("MAP_...")` returns PNG bytes).

## Next steps (waiting on the user)

1. The user playtests the rebuilt `out/project-jade-rogue.gba` (`play --rogue`) and the park gate; fix
   what they report.
2. The user places items/statics in the placer. After any direct edit to `jade/input/placements.json`,
   tell them to reload the placer page.
3. The user writes Zorua part 2 (encounters up to the guaranteed catch at the Victory Road entrance).
4. Later cycle, not now: a walkable pond in the park where water Pokémon appear (user, 2026-12-09).
5. Goal 2 (PSS team fixes) is paused after batch 1; two open calls are written in ROADMAP goal 2. Ask
   about them only when it resumes.
6. Still-open offers: Fairy TMs; restoring 9 Gen 7+ Fairy level-up moves.

Ask before starting any new goal.

## Rules the user stressed this session

- Don't disturb vanilla story flags. Jade features use their own vars/flags (Zorua: `VAR_JADE_ROGUE_ZORUA`
  0x4083, `FLAG_JADE_CHASE_BATTLE` 0x4D, `FLAG_JADE_NO_RUNNING`, temp flags 1D–1F).
- Test setups must reproduce the vanilla state at that point of the story, not shortcuts. If a shortcut
  leaves something odd in the world (trucks, early Scott), the user reads it as a bug.

## Gotchas learned

- Overworld script tests (`RUN_OVERWORLD_SCRIPT`) can't run `msgbox`/`lockall`: put the testable part
  in a `_Setup` label that `return`s.
- Battle tests: `FINALLY` needs `PARAMETRIZE`; flee messages start with `{PLAY_SE SE_FLEE}`; every
  player Pokémon needs a Speed when speeds are compared.
- A wild Pokémon can't steal with Thief in this engine (`CanStealItem`).
- `tiles.png` of a tileset must be saved as 4-bit indexed.
- Edge headless check of the flows: run it from PowerShell with its own `--user-data-dir`. From Git
  Bash it produced an empty file.
