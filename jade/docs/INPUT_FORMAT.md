# Sending changes to Project Jade

Paste changes straight into the chat, or save them as `.txt` files in `jade/input/`.
Every team is validated against the game's real data before it goes in. You'll hear about
unknown names, missing levels and moves a Pokémon can't learn.

## 1. Trainer teams (Showdown format)

**Easiest: the team editor page.** Run `py jade/tools/jade.py trainers`, pick a group, a trainer and a tier,
and edit each Pokémon (species, level, moves, ability, item, nature, IVs, EVs). It saves by itself to
`jade/input/trainers.json`; tell me when you're done and I'll apply, build and test it. The page also
imports and exports Showdown pastes. Or send a paste here:

Put a header line with the trainer and the tier, then a normal Showdown export:

```
=== TRAINER_ROXANNE_1 ===
Difficulty: Hard

Nosepass @ Sitrus Berry
Ability: Sturdy
Level: 16
Modest Nature
IVs: 31 HP / 0 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe
- Rock Tomb
- Thunder Wave
- Block
- Power Gem
```

Rules:
- **Always give `Level:`.** Showdown leaves it out at Lv100. The game would use 100.
- Tiers are `Easy`, `Normal` (vanilla), `Hard`, `Radical`. Leave `Difficulty:` out to change the vanilla (Normal) team.
- A team you send for a tier is used exactly as written: levels, IVs and EVs are not boosted. Trainers you
  don't send a tier team for use their Normal team with the tier's automatic boost (ROADMAP goal 5). The tier's
  AI, Set style, no-bag rule and level cap apply either way.
- You don't need to repeat Name, Class, Pic or Music. They're copied from the vanilla trainer.
  Add them only to change them, e.g. `AI: Smart Trainer`.
- Optional fields: `Ability`, `Nature` (or `Modest Nature`), `IVs`, `EVs`, `@ Item`, nickname
  (`Rocky (Nosepass)`), gender `(M)`/`(F)`, `Shiny: Yes`, `Ball: Ultra`.
- With no moves listed, the Pokémon gets its last four level-up moves at that level.
- Write `Hidden Power`, not `Hidden Power [Fire]`. Its type comes from the IVs.
- Leave out `Tera Type` unless you want that trainer to Terastallize.
- Not sure of the ID? Write "Roxanne, first fight" or "Route 104 fisherman" and I'll look it up.

## 2. Movepool changes

Easiest: `py jade/tools/jade.py movepool` opens a local page. Pick a Pokémon, then drag moves from
"Could learn (legal)" or "All moves" into its level-up, TM/tutor or egg list (or use the Lv / TM / Egg
buttons: an attack is then placed by power). Drop a move between two moves to give it a level between
theirs, drag rows to reorder, × removes. Changes flow to the evolutions; "Families side by side" shows the
whole line at once. D marks it reviewed and opens the next; Ctrl+Z undoes. It saves by itself to
`jade/input/movepools.json`. Abilities: the three boxes at the top of the page (ability 1, ability 2,
hidden); ↺ puts back the original ones. Base stats: the six sliders beside them move in steps of 5 and stop
at the original value (▾); ↺ resets one, "↺ all" all six.
Then `py jade/tools/jade.py movepools apply` and build (or ask me to).

Or one line per change, Showdown spelling:

```
Alakazam: level-up +Thunder Punch @ 28, -Kinesis
Alakazam: TM +Focus Blast
Gardevoir: egg +Wish
Machamp: level-up Cross Chop @ 40 -> 36
```

## 3. Wild encounters

```
Route 102 grass: +Ralts 10%, -Zigzagoon 10%
Route 119 Super Rod: +Feebas 20%
Petalburg Woods grass: Slakoth 5% -> 15%
```

Encounter slots have fixed rates per method, so I'll tell you how a request maps onto them.
Grass uses 12 slots at 20/20/10/10/10/10/5/5/4/4/1/1 %.

## 4. Anything else

Describe it in plain words: "make Steven's Metagross hold Lum Berry on Hard". I'll find the
right file.
