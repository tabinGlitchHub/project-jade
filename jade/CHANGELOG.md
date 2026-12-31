# Changelog

Project Jade's versions (`include/jade_version.h`, shown in the main menu's bottom-left corner with the build's commit).
Semantic versioning (ROADMAP V-a): PATCH for a fix, MINOR for a new feature or gameplay change, MAJOR 0 until the first
full release. Every change raises the version and gets a line here.

## 0.6.5 (2026-12-31)

- Inferno Overdrive's background reaches the bottom of the screen: all 21 backfilled move backgrounds are in. The
  returned fire was redrawn rather than continued and broke at the old line, so its first 16 rows are stitched from
  the picture's own texture. (G29-l)

## 0.6.4 (2026-12-31)

- Shattered Psyche's background reaches the bottom of the screen too (the user's backfilled picture, watermark
  removed). Inferno Overdrive is the last one still to come. (G29-l)

## 0.6.3 (2026-12-31)

- 31 move backgrounds no longer turn black below the old text box line: their bottoms are the user's backfilled
  pictures (19 of 21; Inferno Overdrive and Shattered Psyche are still to come), watermark removed, fitted to the
  original art and reduced to each picture's colours. Hydro Cannon / Hyper Beam's second screen continues its own
  stripes. Spacial Rend and the player's side of Giga Impact got their own copies of the art so every fill fits in
  the 512 tiles; Soulstealing 7-Star Strike's fill reuses its closest tiles for about a fifth of its pixels. The filled
  pictures are stored LZ77-compressed: smol's heap buffer for Spacial Rend's 512 tiles (~14.7 KB) froze the battle. (G29-l)

## 0.6.2 (2026-12-31)

- Electric, Grassy, Misty and Psychic Terrain's backgrounds no longer turn black below the old text box line: the
  player's Pokémon stands on a copy of the foe's platform, as low as on the normal backgrounds. (G29-l)
- `jade/tools/move_bg_kit.py` packs the 21 other move backgrounds that end at the old line, for their bottoms to be
  drawn. (G29-l)

## 0.6.1 (2026-12-31)

- No more crash when a route has many people in view (Route 116 by Rusturf Tunnel: "TOO MANY OBJECT EVENTS EXIST"):
  a wild Pokémon only appears when an object slot is left over, and the DexNav's Pokémon makes room for itself.
  People still take a wild Pokémon's place when they walk into view. (S-8)

## 0.6.0 (2026-12-31)

- In the move relearner (party menu > RELEARN), L and R move to the previous / next party member with a move to
  relearn; back in the party menu the cursor is on the last one shown. Left/right still swap the battle and contest
  details. (G21-l)

## 0.5.3 (2026-12-31)

- The simulation chamber candidates' battle picture keeps more of the user's art: the chest panel, suit folds and the
  Poké Ball's band and button now show (the whole 64 px height, colours measured by exact area, small contrasting
  details kept). (G34)

## 0.5.2 (2026-12-31)

- The quest and gift bubbles sit just above people's heads (they floated about 13 px too high). (G19-u)

## 0.5.1 (2026-12-31)

- The title screen no longer has the debug shortcut (SELECT started a quick new game, with a small marker in the
  corner): the expansion's Quickstart is off. (TS-c)

## 0.5.0 (2026-12-31)

- The Space Center's SIMULATION CHAMBER after the Theta chapter: a scientist thanks the player on their first visit and
  tells of it; at the door, choose three Pokémon (Lv50 for the run) and face three of five space-suited candidates in a
  row in space (Space Terrain), no healing between; prize money each win and a space item for clearing it. The party
  comes back as it was. New map, tileset, trainer class, battle sprite (the user's astronaut) and overworld sprite. (G34)
- Fixed: the space battle background showed stretched streaks above the battle menu; replaced with the user's new image
  with more of the Earth, and no sunlight tint in space battles (Space Terrain's sun washed it out yellow). (G34)

## 0.4.0 (2026-12-31)

- The Hall of Fame JOURNEY RECORD: after the team and the trainer, four pages (journey, battles, Pokémon, fun facts),
  then A saves the game and the credits start. The Hall of Fame no longer saves before showing the team. New counters
  in the 11 free game-stat slots and 44 bytes at the end of SaveBlock1; older saves start them at 0. (goal 33)

## 0.3.0 (2026-12-31)

- RELEARN is in the party menu's list, beside SUMMARY and EVOLVE; the summary screen's START RELEARN prompt is gone. The
  relearner returns to the party menu. (G21-k)
- The summary screen's INFO page shows the Pokémon's size (SIZE/S, M, L, XL) at the end of the TYPE row. (G23-h)

## 0.2.0 (2026-12-31)

The 2026-12-31 feedback batch.

- Fixed: the plain build stopped with "TRYING TO APPLY MOVEMENT FOR LOCAL ID 0" when the Aqua grunt in Petalburg Woods
  started his battle (any battle started from a step trigger did the same). (BF-a)
- The version text reads "v0.2.0 (commit)": "PROJECT JADE" was dropped so it fits. (V-a)
- Petalburg's pond stays water in winter until the player has met Dad at the gym. (G27-j)
- Move info: the accuracy is the real one (stages, abilities, items, weather), yellow under 100, green over 100. (G29-k)
- Wally's catching tutorial is two lines. (G5-t)
- The Battle Info, Ball and Move Info tabs slide 50% faster. (G21-j)
- Speech bubbles over people with a quest ("!") or a gift (a Poké Ball) for the player. (G19-u)
- The friendship heart on the summary screen's first page. (goal 32, G32-a)

## 0.1 (2026-12-31)

The first version shown on the main menu.
