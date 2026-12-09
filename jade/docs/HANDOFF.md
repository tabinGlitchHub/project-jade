# Session handoff (2026-12-09, evening)

Where the last session stopped, for the next one. Read [flows/README.md](flows/README.md) first, then
this. Decisions are in [ROADMAP.md](ROADMAP.md) (the source of truth); this page only says what is in
flight. Replace it at the end of each session.

## State of the tree

- `main` is at `634a1be519` plus **uncommitted** work from this session (below). Nothing is pushed. Commit or
  push only when the user asks, and check `git status` for `.gba`, `.sav` or the ROM folder first (the
  remote is public).
- `py jade/tools/jade.py build`: OK. `py jade/tools/jade.py check`: 5,738 passed, 0 failed, 2
  assumption failures that were there before (Tera Revelation Dance).

## This session: evolution items (G3-j)

| Work | Status |
|---|---|
| Navel Rock Bottom Unown table | Removed at the user's request ("not important"). Navel Rock has no wild Pokémon, as in vanilla. |
| 39 evolution item balls | In `jade/input/placements.json` (note "evolution item") and applied to the maps. Chosen by Claude at the user's request; the user may move them in the placer. |
| 12 NPC gifts | `data/scripts/jade_gifts.inc`, flags `FLAG_JADE_GIFT_*` 0x2A0–0x2AB, test `test/jade_gifts.c`. **Not yet playtested.** |
| `jade.py avail` | Counts the gifts as item sources (`JADE_GIFT` pattern in `availability.py`). |

The full list and the rules the user set are in ROADMAP decision G3-j. Their corrections to the first
proposal: no gym-leader gifts except Wattson; Mr. Stone gives the Upgrade on a *later* visit (not with the
Exp. Share); the King's Rock comes from the Trick Master, not a fisherman; Prism Scale's second copy waits
for a side quest the user writes.

How the gifts behave:
- Each gift is a `jade_gift` macro line. The NPC's script `call`s it after its usual reward. It returns
  at once if the flag is set; with a full bag it shows "bag is full" and returns, so the NPC's script
  carries on.
- NPCs who stay in the world also call it from their later talk, so a full bag or an old save can
  still collect: Mr. Stone, Cozmo, Wattson, the Weather scientist, the flower shop girl, the Day Care
  Man, Wally's aunt. The Trick Master gives any missed gift with the next puzzle reward.
- Steven (Granite Cave) and Capt. Stern (Oceanic Museum) leave after their scene. Their gifts (Metal Coat,
  Deep Sea Tooth) are given once, and saves already past those scenes don't get them.
- Mr. Stone: the Exp. Share scene sets `FLAG_TEMP_1`, so the Upgrade comes on the next visit.

## Next steps

1. The user playtests the gifts and the item balls. Easy checks: Day Care Man (Oval Stone on first talk),
   flower shop girl (Sun Stone), Wally's aunt (Dawn Stone).
2. Prism Scale side quest: the user writes it; then add its reward (second Prism Scale).
3. Still waiting from last session: playtest of the open-sided park gate (N-8) and `play --rogue`; Zorua
   part 2 (the user writes it); the walkable pond in the park (later cycle); goal 2 PSS fixes (paused).
4. Still-open offers: Fairy TMs; restoring 9 Gen 7+ Fairy level-up moves.

Ask before starting any new goal.

## Rules the user stressed

- Don't disturb vanilla story flags. Jade features use their own vars/flags.
- Test setups must reproduce the vanilla state at that point of the story, not shortcuts.
- Rewards are on top of vanilla ones; don't remove or move vanilla items.
- After any direct edit to `jade/input/placements.json`, tell the user to reload the placer page.

## Gotchas learned

- `label::` doesn't work inside a gas `.macro` (the `::` shorthand is handled before macros expand): use
  `.global \label` and `\label:`.
- Finding item spots: berry-tree rows look like dead ends to a tile search. Skip soil and tiles next to
  berry trees. The scratch scripts used for this (tile stage by HM gate, dead-end ranking, contact sheets)
  were throwaway and are not in the repo; `mapview.tile_info` gives the safety reasons.
- Safari Zone Northeast and Southeast are the post-game extension; don't count them as before gym 6.
- Overworld script tests (`RUN_OVERWORLD_SCRIPT`) can't run `msgbox`: test the gates (a script that
  reaches a final `setvar` returned without giving anything).
