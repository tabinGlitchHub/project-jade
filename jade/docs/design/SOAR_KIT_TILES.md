# How the tiles work

Emerald's maps are grids of 16x16 tiles. They look natural because every tile agrees with its neighbours, and because the
map maker avoided long straight runs. The engine does the first part. The second part is yours.

## 1. Neighbours (guide/02)

A tile is chosen by the terrain at its **four corners**. Two terrains give 16 cases: none, one corner, a side, a diagonal,
three corners, all. Two tiles side by side share two corners, so they always agree on where the edge between them runs.

Each terrain is an overlay that is empty outside its ragged edge. A tile stacks them, lowest first, in the order of the
table below. So any two terrains join, and so do three or four at one point.

What follows from corners:

- A corner takes the terrain most of its four cells have. A lone cell, or a line one cell wide, never wins a corner and
  **vanishes**. Paint everything at least 3 cells wide.
- On a real map's edge the real map's terrain wins the corner. The change always happens on your side, inside the gap.
- Edges cross a tile's side at one of two places, so even a plain border has some life in it. That hides nothing at 1/4
  zoom: the shape of the border is still what the eye sees.

## 2. Borders that don't read as lines (guide/06)

A border is a seam when the eye can lay a ruler on it. Level, upright and slanted lines are all equally wrong. A staircase
of even steps is a slanted line.

- **Wander at three sizes**: big bends (20 to 40 cells), medium bulges (8 to 14), small nicks (2 to 4).
  `kit.noise(x, y, size, seed)` gives all three together; `kit.wobble(o, amp, scale, seed)` applies them to every border.
- **Vary the width** of every band. A beach of 2 to 7 cells looks like a beach; 4 all the way along looks like a stripe.
- **Interrupt**: let a spur of rock reach the sea, a wood close over a strip of grass, a bay cut a beach in two.
- **Leave stragglers**: islands of one terrain just inside the other, at least 12 cells each. Lone trees and stones are added
  for you round every wood and mountain.

## 3. From one land to another (guide/05)

Colours that jump make a border hard even when its shape is good. Lava rock next to green trees will always look cut out.
Go through the terrains in between:

- lava rock > `scree_lava` > `drygrass` > trees
- ash rock > `scree_ash` > `ashgrass` > grass; `ashwood` > `ashpine` > `jungle`
- lava rock > `rock_rust` > brown rock > `rock_dust` > ash rock; lava rock > `rock_cinder` > ash rock
- brown rock > `scree` > trees, or > grass > trees
- sand > `scrubsand` or grass > trees

Emerald has no tiles for most of these. The ones marked **made** below were made for this kit from the game's own colours.
Give each step 2 to 6 cells, uneven. `kit.bridge(o)` fills in any that are missing, taking the shortest way through this
table:

| Terrain | May touch |
|---|---|
{{TOUCH}}

Trees and rock may also meet water or each other directly in the two cells behind walkable ground, where nothing open fits.

## 4. Elevation (guide/03)

Paint levels in the height layer. The engine draws a cliff wherever two levels meet.

- Light comes from the top left: a bright lip on top, a lit left side, a dark right side, and a tall dark **south face**. The
  south face carries the look of height, so give a mountain more length facing south.
- One level at a time. A mountain is 0, 1, 2, 3 like a wedding cake, each step at least 3 cells wide and never the same
  width all round.
- Only rock is raised, and a cliff's lip is always rock. Woods or grass can sit on top if they stay a cell back.
- Foot of the mountain: 1 to 3 cells of flat rock, then scree, then grass or trees.
- A cliff may run off into a real map only where that map has its own cliff at the edge. Otherwise bring the level down to 0
  about 2 cells before the edge.
- `kit.settle(o)` lowers anything that skips a level.

## 5. Coasts (guide/04)

Three edges, never mixed at random. The engine picks the rim; you pick the terrain that meets the water.

- **Beach**: grass, `sand`, `shoal`, `sea`, `deep`. Gentle land and bays. Foam line.
- **Bank**: trees, grass, `sea`. The usual shore of a wood. An earth lip and shaded water.
- **Cliff**: rock raised to level 1 at the water. Headlands and mountain coasts. No sand under it.

Change from one kind to another at a headland or the back of a bay, not halfway along a straight shore. `deep` touches only
`sea` and stays 10 or more cells from land. Water depth has borders too, and they need the same wandering.

`pond` is still water and never touches `sea`. Rivers that reach the coast are `sea`. Lakes: at least 5 cells across, not
round, with a meadow or reeds on one side.

## 6. Woods

Trees are drawn whole. `forest` and `ashwood` trees are 2x2 cells, lined up with the nearest real map's own trees, so woods
run on through a map's edge. Where a whole one doesn't fit, a small tree or undergrowth stands in.

Two kinds of wood may touch, but their greens differ and at 1/4 zoom the change shows as a patch with an outline. The draft has
this between `forest` and `jungle` south-east of Rustboro. Break it up: interlock long fingers of each, scatter groves of one
inside the other (12 cells or more, thinning out over 15 to 25 cells), or part them with clearings, a ridge or a river. The
audit doesn't check this.

Woods end in a fringe. Leave 2 to 5 cells of open ground between a wood and anything that isn't grass. Clearings are
irregular, 6 to 20 cells across, and not evenly spaced.

## 7. Where the gap meets a real map (guide/07)

This is where the last attempt failed most. For each map edge, in order:

1. See what the map shows there. Continue it: trees go on as the same trees, rock as the same rock, sea as sea.
2. Carry it an uneven distance, 3 to 8 cells or more.
3. Only then start changing, through the steps in section 3.
4. Where two maps with different ground face each other, meet somewhere in the middle, nearer one than the other, and
   never at the halfway line all along.

## 8. The terrains, lowest first

| Name | Colour in terrain.png | Family | Source | For |
|---|---|---|---|---|
{{TERRAINS}}

## 9. Helpers in kit/soarkit.js

All change `o.terrain` or `o.height` in place and never touch a real map.

| Call | Does |
|---|---|
| `kit.blob(o, name, cx, cy, rx, ry, rough, seed)` | A natural-edged patch. |
| `kit.wobble(o, amp, scale, seed)` | Bends every border. |
| `kit.smooth(o, passes)` | Rounds off stair-steps. |
| `kit.despeck(o, min)` | Removes patches under `min` cells. |
| `kit.barrier(o)` | Closes open ground behind walkable ground. |
| `kit.bridge(o, lo, hi, seed)` | Lays the steps between terrains, `lo` to `hi` cells wide. |
| `kit.mend(o)` | Fixes single cells where three terrains meet. |
| `kit.settle(o)` | Makes cliffs drop one level at a time. |
| `kit.loosen(o, found.STRAIGHT, seed)` | Breaks up runs the audit called straight. |
| `kit.audit(kit.world(o), {visible: o.visible})` | Checks everything: `ok`, `count`, `found` as `[x, y, note]`. |
| `kit.noise(x, y, size, seed)` | -1 to 1, the shape of a natural border. |

Terrains and heights are numbers in flat arrays: `o.terrain[y * o.W + x] = kit.id.jungle`.
