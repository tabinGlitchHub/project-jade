# Redrawing the Littleroot park in Porymap

The park works today, but its maps are placeholders (decisions N-7, N-8). The park is a 20×20 square:
a tree border, four patches of tall grass and the outside of the gatehouse. In Littleroot, the gate is a
small hut on the west side, next to the lab. This page explains how to redraw them and how to make your
own tiles. The mechanics are in [design/NUZLOCKE.md](design/NUZLOCKE.md) §5.

## What is there now

| Part | Where |
|---|---|
| Park map | `MAP_LITTLEROOT_PARK`, folder `data/maps/LittlerootPark/` (`map.json`, `scripts.inc`) |
| Park layout (the tiles) | `LAYOUT_LITTLEROOT_PARK`, `data/layouts/LittlerootPark/` (`map.bin`, `border.bin`) |
| Tilesets | Littleroot's: primary `gTileset_General`, secondary `gTileset_Petalburg` |
| Gatehouse (inside) | `MAP_LITTLEROOT_TOWN_PARK_GATE`, `data/maps/LittlerootTown_ParkGate/`. It borrows the Seaside Cycling Road gate's layout; the attendant tells the player whether the park is open. |
| Littleroot side | A 3-wide hut at x 0–2, y 11–15 with its door at (1, 15) (warp 3), and a "LITTLEROOT PARK" sign at (0, 16) |
| Park side | The same hut at x 15–17, y 2–6, door at (16, 6): the park's only warp |
| Park Pokémon | No objects: they appear by themselves in the park's **tall grass** (below) |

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
3. In the map list on the left, find **LittlerootPark** under `gMapGroup_TownsAndRoutes`, and
   **LittlerootTown_ParkGate** under `gMapGroup_IndoorLittleroot`.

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

**Events tab.** The park's one event is the warp on the gatehouse door. If you move the door, move the
warp with it, onto the door block itself (the lower half of the door, the one with the door behaviour).
Keep its destination: `MAP_LITTLEROOT_TOWN_PARK_GATE`, warp 0. The tile below the door must be
walkable: the player steps out onto it.

**Header tab.** Leave the map section as Littleroot Town. A "LITTLEROOT PARK" name popup would need a
new map section; ask me for it.

Save with `Ctrl+S`.

## 3. The gate

You can restyle or move both huts.

- **In Littleroot**, the hut is built from Littleroot house blocks. Replace it with any building that
  has a door block, anywhere in town, and put Littleroot's warp 3 (destination
  `MAP_LITTLEROOT_TOWN_PARK_GATE`, warp 2) on the new door. The sign event at (0, 16) can move or go.
- **In the park**, do the same with the park's warp 0.
- **Inside**, the gatehouse can get its own layout. Keep two door mats with the same warps: the right
  pair (warps 2, 3) leads to Littleroot, the left pair (warps 0, 1) to the park. Keep the attendant's
  script, `LittlerootTown_ParkGate_EventScript_Attendant`.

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

A door in your own tileset also needs an opening animation, which is code (`src/field_door.c`). Either
reuse a vanilla door block, or tell me which block is the door and I'll add it.

## 5. Afterwards

Save in Porymap, then tell me. I'll build, run the tests, render the maps to check the collision and the
warps, and fix anything the scripts need. To build it yourself: `py jade/tools/jade.py build`, then
`py jade/tools/jade.py play`.

Don't rename the maps, the layout or the script labels in the `scripts.inc` files: the code refers to them.
