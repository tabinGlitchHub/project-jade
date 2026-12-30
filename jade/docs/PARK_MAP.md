# Redrawing the Littleroot park in Porymap

The park is a 24×22 square (redrawn 2026-12-30, user: the old gate hut didn't look like a house): a tree
border, a red-roofed house in the top right, a sand path from its door, five patches of tall grass, a
flower bed and a pond. The way in is a red-roofed house the user painted west of Littleroot (2026-12-14),
on its own small map joined to Littleroot's west edge: its door leads out of the park house's door. The
player leaves the park through that door and comes out of the entrance's. This page explains how to redraw them and how to make your
own tiles. The mechanics are in [design/NUZLOCKE.md](design/NUZLOCKE.md) §5.

## What is there now

| Part | Where |
|---|---|
| Park map | `MAP_LITTLEROOT_PARK`, folder `data/maps/LittlerootPark/` (`map.json`, `scripts.inc`) |
| Park layout (the tiles) | `LAYOUT_LITTLEROOT_PARK`, `data/layouts/LittlerootPark/` (`map.bin`, `border.bin`) |
| Tilesets | Littleroot's: primary `gTileset_General`, secondary `gTileset_Petalburg` |
| Gate tiles (unused since 2026-12-30) | Four new blocks appended to `gTileset_Petalburg` (secondary metatiles 656–659, 12 new tiles at the end of `tiles.png`): the open side of a lab-style building, upper and lower, facing right (656, 657) and facing left (658, 659). The lower ones have the behaviour `MB_NON_ANIMATED_DOOR`, so stepping onto them warps. Nothing existing was drawn over. |
| Entrance | `MAP_LITTLEROOT_PARK_ENTRANCE` (`data/maps/LittlerootParkEntrance/`, layout 8×20, Littleroot's tilesets), joined to Littleroot's west edge with offset 0, same map section (no name pop-up). The house door (5, 12) is warp 0, to the park's warp 0. A "LITTLEROOT PARK" sign at (7, 12). It was 6 wide until 2026-12-30; a map joined on the west must be at least 7 wide (`MAP_OFFSET`: the game copies 7 columns of it), else Littleroot's edge shows tiles of the row above, an extra sign and an invisible wall (user's report). Two tree columns were added on its west side. Drawn by the user in the soaring painter and copied over by `jade/tools/paint_to_map.py`. Littleroot's old gate (x 0–2, y 15–18) is grass now. |
| Park side | Petalburg's 5-wide red-roofed house at x 16–20, y 3–6, the General tileset's animated door (block 33) at (18, 6): warp 0, to the entrance's door, and where the player arrives (they step down out of it onto the path). Drawn by `layout_check`-clean pieces of vanilla Petalburg: path, pond, flowers, tall grass. |
| Attendant | A Camper in the park at (19, 7), right of the path below the door, facing it. He tells the player whether the park is open, quiet or already picked from (`LittlerootPark_EventScript_Attendant`). |
| Park Pokémon | Nuzlocke: no objects, they appear by themselves in the park's **tall grass** (below). Otherwise the party's Pokémon: six objects `LOCALID_LITTLEROOT_PARK_MON_0`–`5` that wander on the lawn, shown or hidden by the map script (N-12). Keep them on open ground if you move them. |

The park is joined to Littleroot only by warps, with no map connection, so it can be any size and shape.

## How the park Pokémon appear

While you are in the park, Pokémon from the park list pop out of the tall grass near you, the way
overworld encounters do on a route. Up to 4 are out at once. In the park the oldest is replaced by a new
one every 4 seconds, so every species in the list gets its turn without leaving the map. They wander
and never run from you. Talk to one or walk into it to start the park battle.

What this means for the drawing:

- **Tall grass is where they appear.** A spawn needs a tall-grass block (behaviour
  `MB_TALL_GRASS`) within about 7 tiles left or right and 4 up or down of the player, not right next
  to them. Put grass where you want Pokémon; a park without tall grass stays empty.
- A Pokémon keeps to the kind of ground it appeared on, so it stays in its patch.
- **Wild Pokémon tab: leave it empty.** The park's grass takes its Pokémon from the park list, not from
  an encounter table.

## 1. Open the project

1. Run `external/porymap/porymap.exe`.
2. `File > Open Project…` and pick the repo root (`project-jade`), the folder with `Makefile`.
3. In the map list on the left, find **LittlerootPark** under `gMapGroup_TownsAndRoutes`.

Porymap's manual is at https://huderlem.github.io/porymap/. It shows each panel this page mentions.

## 2. Redraw the park with the existing tiles

**Map tab.** Pick a block from the tileset panel on the right and paint with the pencil. Right-click a
block on the map to copy it. The fill bucket fills an area. Use **Change Dimensions** to resize the map.

**Collision tab** (next to the tileset panel). Each block also has a collision value and an elevation,
painted separately. Use the same values as Littleroot:

- Ground the player walks on, tall grass included: passable, elevation 3.
- Trees, walls, signs and other obstacles: impassable.

Trees are made of several blocks: top, middle and the base that meets the grass. Copy an existing tree
edge from Littleroot (right-click it in that map) to get the right block for each position.

**Events tab.** The park has two events: the warp on the house's door and the attendant. If you
move the house, move the warp with it, onto the door block (33). Keep its destination:
`MAP_LITTLEROOT_PARK_ENTRANCE`, warp 0. The tile below the door must be walkable and free of objects:
arriving players step down onto it.

**Header tab.** Leave the map section as Littleroot Town. A "LITTLEROOT PARK" name popup would need a
new map section; ask me for it.

Save with `Ctrl+S`.

## 3. The gate

Both gates are gone: Littleroot's on 2026-12-14, the park's on 2026-12-30 (a house door now). The table is
how they were built, kept in case one comes back.

You can restyle or move both gates. Each is the lab's roof and wall blocks with one of the new
open-side blocks in the column facing the town (or the park):

| Littleroot (x 0–2, y 15–18) | Park (x 15–17, y 3–6) |
|---|---|
| 524 525 526 | 524 525 526 |
| 532 533 534 | 532 533 534 |
| 542 527 **656** | **658** 527 543 |
| 550 535 **657** (warp) | **659** (warp) 535 551 |

- **In Littleroot**, put warp 3 (destination `MAP_LITTLEROOT_PARK`, warp 0) on block 657. The player
  walks left onto it, so the tile to its right must be walkable. The sign event at (3, 17) can move or go.
- **In the park**, put warp 0 (destination `MAP_LITTLEROOT_TOWN`, warp 3) on block 659, with walkable
  ground to its left. Keep the attendant next to the gate but off that tile.
- Every other gate block is impassable in the Collision tab; the walk-in block is passable.

`test/jade_park.c` checks the park house's door, its warp and the attendant ("Park entrance", "Park house" tests); tell me if you move the house and I'll update them.

Porymap shows a warp's number in the Events tab. Changing the order of warps changes their numbers, so
tell me if you add or remove one.

## 4. Making your own tiles

The tiles come from two tilesets. `gTileset_General` (primary) is used by almost every outdoor map.
`gTileset_Petalburg` (secondary) is shared with Littleroot, Oldale, Petalburg and Routes 101–103.
**Don't draw over either of them**: the change would show in all those places. Give the park its own secondary tileset.
Since the park has no map connection, nothing of it is ever drawn with Littleroot's tiles, so the whole
park can use the new tileset.

1. Create a secondary tileset with Porymap's **Add New Tileset** command (the Tools menu in 6.x; the
   manual's "Creating New Tilesets" page shows it if the menu has moved). Call it something like
   `LittlerootPark`. Porymap writes the files and the code that lists the tilesets.
2. In the **Header tab**, set the park's secondary tileset to the new one. Keep `gTileset_General` as the
   primary.
3. Open the **Tileset Editor** (the Tools menu). Import your tile sheet into the secondary tileset, then
   build blocks ("metatiles") from the tiles.

Tile sheet rules (the GBA's):

- An indexed PNG, 4 bits per pixel, 128 pixels wide, made of 8×8 tiles.
- Up to 512 tiles in the secondary tileset.
- 7 palettes of 16 colours for the secondary tileset (palettes 6–12). Colour 0 of each palette is
  transparent. Each 8×8 tile uses one palette.
- A block is 16×16: 2×2 tiles on a bottom layer and 2×2 on a top layer. The top layer draws over the
  player, which is how tree tops hide the player.
- Each block has a **behaviour**: normal ground, tall grass (rustles, and park Pokémon appear on it),
  sign, door, water, and so on. Copy the behaviour of the vanilla block you're replacing.
- An image editor that keeps indexed colour works: Aseprite, GraphicsGale, or GIMP in Indexed mode.

The gate blocks 656–659 were added at the end of `gTileset_Petalburg` the same way: new tiles and blocks
after the last vanilla ones, so no other map changes. A door in your own tileset also needs an opening animation, which is code (`src/field_door.c`). Either
reuse a vanilla door block, or tell me which block is the door and I'll add it.

## 5. Afterwards

Save in Porymap, then tell me. I'll build, run the tests, render the maps to check the collision and the
warps, and fix anything the scripts need. To build it yourself: `py jade/tools/jade.py build`, then
`py jade/tools/jade.py play`.

Don't rename the maps, the layout or the script labels in the `scripts.inc` files: the code refers to them.
