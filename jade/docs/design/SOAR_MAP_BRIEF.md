# Soaring map redesign: brief for Claude Design

> **Replaced 2026-12-27** by the soar kit ([SOAR_KIT_README.md](SOAR_KIT_README.md), G13-h). Kept as the record of the first attempt.

**Goal:** one cohesive, seamless world map of Hoenn for the soaring screen. It should read like the Town Map
come to life, drawn only with Emerald's own tiles, used the way Emerald uses them.

The current map is correct but boring. Between the real towns and routes it is mostly flat forest and flat sea,
with no sense of the mountains, coasts, rivers, desert and islands the Town Map shows. Your job is to design
what fills those gaps so that the whole picture looks like one hand-made map.

---

## 1. Context

**Project Jade** is a personal Pokémon Emerald ROM hack. It adds ORAS-style **soaring**: the player rides a
Lati over a picture of all of Hoenn and can land at towns and routes.

**The picture is built from metatiles.** A metatile is the 16x16 px block that Emerald's maps are made of.
- The real maps (every town and route) are pasted onto one world grid exactly as the game draws them.
- The space between them (**gap cells**) has to be filled. That fill is what you are designing.
- The game shows the picture at **1/4 zoom**. Each metatile becomes one 4x4 px block of its average colour.
- The screen is 240x160 px, so it shows 60x40 metatiles around the rider.

**At 1/4 zoom, large shapes and colour carry the look.** Coastlines, mountain ranges, forest edges, rivers and
beaches read clearly. Single-tile detail mostly blurs. Wrong edges still show, though: a tile whose edge
doesn't continue its neighbour leaves a hard line, a notch or a stray colour block. They also show at full size
in the editor, where the user checks the work.

## 2. What's in the pack

| Path | What it is |
|---|---|
| `HANDOVER_SPEC.md` | **What to hand back, and in what shape** (section 10). Read it before you deliver. |
| `handover_template/` | A filled-in example `manifest.json` and a `HANDOVER.md` skeleton. |
| `map/overview_annotated.png` | The whole world at 1/4 zoom. Real maps are outlined and named, the flight bounds are a red line, and a grid line runs every 50 metatiles. Start here. |
| `map/current_quarter_zoom.png` | The same picture without labels: roughly what the player sees. |
| `map/current_in_game_gba_colours.png` | The same picture after the game's colour reduction (section 5). |
| `map/full_16px/chunk_xX_yY.png` | The whole world at full size (16 px per metatile) in 8 chunks. The file name gives each chunk's top-left cell. |
| `map/mask_real_maps.png` | 1 px per metatile. White = a real map cell, which is **fixed**. Black = a gap cell, yours to design. |
| `map/mask_flight_bounds.png` | White = cells the rider may fly over. |
| `map/mask_visible.png` | White = cells the camera can ever show. Black cells are never seen, so any plain fill will do there. |
| `map/mask_user_painted.png` | Gap cells the user painted by hand (section 7, rule S7). |
| `map/terrain_classes_now.png` | Each cell's current class: blue water, light green ground, dark green trees, brown rock or building. |
| `map/world_cells.json` | Every cell as data: tileset pair and metatile per cell; the masks; every real map's rectangle, tileset pair, Town Map section and border pattern. The encoding is described in the file. |
| `map/soar_paint_current.json` | The user's painting, in the format you deliver (section 10). |
| `region_map/town_map.png`, `town_map_x4.png` | Emerald's Town Map: **the look to aim for**. |
| `region_map/town_map_over_current.png` | The Town Map stretched over the current world, at 45%. |
| `region_map/town_map_on_world_grid.png` | The Town Map resampled to 1 px per metatile of the world. |
| `bounds/` | **Where the player walks and where the rider flies**, as pictures and data, with its own guide (`bounds/README.md`). Read it before phase 3. |
| `region_map/sections.json` | Each Town Map section's cell rectangle, and the straight-line fit from Town Map cells to world metatiles. |
| `tiles/index.json` | The 10 tile groups and the 15 tileset pairs, with their folders. |
| `tiles/00_General_primary/` | The shared primary tileset (ids 0x000–0x1FF), which works with every pair. |
| `tiles/NN_<Name>/` | One folder per secondary tileset (ids 0x200 and up). |

Each tile folder holds:
- `all.png`: every metatile at 2x, labelled with its id and group.
- `group_NN_<group>.png`: one sheet per group, most-used first. "x123" means it appears 123 times on Hoenn's
  outdoor maps.
- `catalog.json`: every metatile with these fields:
  - `group`;
  - `behavior`: the game's metatile behaviour, such as `MB_TALL_GRASS` or `MB_OCEAN_WATER`;
  - `class_on_maps`: water, land, tree or rock;
  - `edges`: the colour along each side, N/E/S/W;
  - `colour_at_quarter_zoom`: its average colour;
  - `uses_on_outdoor_maps`;
  - **`neighbours_in_vanilla`**: for each side, every metatile vanilla maps put there and how often (complete, not trimmed);
  - `used_near`: what vanilla puts within 2 cells.
- `patches.png` / `patches.json`: blocks that vanilla repeats (tree clusters, shore runs, rock piles), and whole
  structures (buildings, cliff blocks, ponds), as small metatile grids.

**Where the Town Map and the world disagree:** the Town Map overlay is a best fit, not an exact match. The real
maps keep their own sizes, so Town Map shapes land a few cells off in places, more in the far east. **The real
maps' positions are the truth.** Use the Town Map for what goes where (relative positions, shapes, kinds of
land), not as a tracing.

## 3. The world grid

- **Size:** about 896x489 metatiles; `world_cells.json` has the exact size. Cell (0,0) is top-left. x grows
  right, y grows down.
- **Real maps (fixed):** 53 maps. The mainland and sea routes are joined the way the game joins them. The
  Battle Frontier and Southern Island sit at their Town Map places with sea all round.
- **Gap cells:** about 305,000, of which about 218,000 can ever be on screen (`mask_visible.png`). Those are your priority.
- **Margin:** a 48-metatile ring of sea or land surrounds everything, so the camera never runs off the
  picture.
- **Flight bounds:** the red line in the overview. It runs 12 metatiles round every map, all in one piece.
  Cells outside it are still drawn and seen; the rider just can't fly there.

## 4. Tiles: how they work

- **A metatile is 2x2 tiles of 8x8 px**, drawn from one **tileset pair**: the shared primary (`General`, ids
  0x000–0x1FF) plus one secondary (`Petalburg`, `Rustboro`, `Fortree`…, ids 0x200 and up).
  - A cell always names its pair.
  - Primary metatiles look the same in every pair.
  - Secondary ids mean different metatiles in different pairs. 0x210 in Fortree is not 0x210 in Slateport.
- **Every real map uses one pair.** `world_cells.json` → `maps[].pair_index` tells you which, and
  `tiles/NN_*` holds that pair's own metatiles.
- **Objects span several cells.** A tree is 2x2 metatiles, a house 4x4 to 6x6, a cliff has top, face and base
  rows. They only look right whole and in their own order.
- **Neighbours are the best guide.** `neighbours_in_vanilla` records every side-by-side pair Hoenn's maps
  actually use. A neighbour that vanilla uses many times is safe. A neighbour vanilla never uses needs a reason
  (section 7, rule S2).
  - **General next to General counts in every pair.** If any pair's maps put two General tiles side by side,
    that pairing is fine in every pair. The General catalog lists them summed over all pairs; the importer
    checks it the same way.
  - Pairings that involve a secondary tile come from that pair's own maps only.
- **The groups** (`tiles/index.json`) come from the game's behaviours, how vanilla uses each tile and its
  colours. They are a helpful first sort, not gospel. Check the picture.

| Group | What it holds |
|---|---|
| `water_open` | Water on every side: sea, lakes. |
| `water_special` | Currents, waterfalls, seaweed, dive water. Only where the story has them. |
| `shore` | Where water meets land: beach edges and corners, banks, cliffs into water. |
| `sand` | Beach and desert sand, and its edges. |
| `ground` | Grass, dirt, paths, flowers. |
| `tall_grass` | Wild-encounter grass. |
| `trees` | Forest interior, canopy edges, single trees. |
| `cliff_rock` | Mountains, cliffs, ledges, boulders, volcanic ground. |
| `building` | Houses, walls, fences, signs, bridges, docks. |
| `unused_outdoors` | Never used on an outdoor map of Hoenn. |

## 5. How the game shows it (technical limits)

- **Fixed rendering:** each metatile is averaged to 4x4 px, so a 2x2 block of metatiles becomes one 8x8
  screen tile.
- **Colours:** the whole picture gets **15 palettes of 15 colours**, chosen automatically. Every 8x8 screen tile
  uses one palette.
  - A 2x2 block that mixes many unlike colours (red roof, blue water, yellow sand and green tree all in one
    block) loses colour.
  - Big smooth areas and clean edges come through best.
- **Size:** identical 8x8 screen tiles are stored once. Repeating textures (sea, forest interior) cost almost
  nothing; unique detail costs ROM. There is no hard cap (about 7,500 unique tiles today), but don't make
  every block unique for its own sake.

## 6. The target: a world that looks like the Town Map

Read `region_map/town_map_x4.png` side by side with `map/overview_annotated.png`.

**What the Town Map's colours mean:**
- **Dark green:** coasts and lowland forest.
- **Bright and yellow-green, with lighter rings:** rising ground and hills; the central massif.
- **Light blue bands:** sea routes.
- **Deeper blue square:** the deep sea around Mossdeep and Sootopolis.

**What Hoenn should look like, region by region** (from the game's own maps and story):

- **South-west mainland** (Littleroot, Oldale, Petalburg, Routes 101–104):
  - Gentle green country with scattered tree groups and meadows.
  - Petalburg Woods: dense forest in the north half of Route 104.
  - A sandy west coast along Route 104 running down into the sea of Routes 105–106.
- **West coast** (Rustboro, Routes 115–116):
  - Route 115 is a coastal strip with beaches, under cliffs.
  - Meteor Falls is rocky high ground north of Rustboro.
  - Route 116 runs east into Rusturf Tunnel's mountain, which separates it from Verdanturf.
- **The central massif** (Routes 111–114, Fallarbor, Lavaridge, Mt. Chimney):
  - The highest land, around Mt. Chimney between Routes 112 and 113, with Lavaridge at its southern foot.
  - Cliffs, ledges and rocky ground, layered the way Route 112's and 114's cliffs are.
  - Ash-grey ground round Route 113 and Fallarbor, which use the volcanic-ash look.
  - Route 111's desert is sand in the middle of that route; it can spread a little into the gaps beside it.
  - Route 114 has a river and rocky banks.
- **The centre** (Mauville, Routes 110, 117, 118):
  - Lowland and flowers round Mauville.
  - Route 118 crosses a stretch of water that needs Surf.
  - Route 110 runs south to the coast at Slateport.
- **The north-east** (Routes 119–123, Fortree, Lilycove):
  - Route 119 and 120 are rain forest, the densest jungle in Hoenn, with Route 119's long river and waterfall.
  - Fortree sits in the trees.
  - Route 121 and 123 are open country; the Safari Zone is gated (Route 121).
  - Lilycove sits on the east coast, at the mouth of a cove.
  - Mt. Pyre (Route 122) is a lone island peak in the bay, shown only as its route.
- **The southern coast** (Slateport, Route 109, Dewford, Routes 105–108):
  - Slateport's beach.
  - Dewford is a small island town; Granite Cave sits in its north.
  - Routes 105–108 are sea with rock spires and small islets.
- **The open sea** (Routes 124–134):
  - Mossdeep is a large island.
  - Sootopolis is a crater island: a ring of cliffs in Route 126's deep sea.
  - Ever Grande is a far-east island with a great waterfall.
  - Pacifidlog is a floating log town.
  - Routes 132–134 have strong currents.
  - Shallow, reefy water round the islands; darker, open water further out.
  - Sky Pillar (Route 131) is a gated tower on a rocky islet.
  - The Battle Frontier and Southern Island are islands in the south-east and south.

**The Town Map's islands:** wherever the Town Map shows islets in open sea, put small, believable islands there:
beach rings, a few trees, rocks. Keep them clear of real maps' sea lanes; the flight bounds don't have to reach
them.

## 7. Rules for seamless mapping

**MUST** rules are hard. **SHOULD** rules are strong defaults: break one only with a reason, and say where you did.

**M1. Never change a real map cell.** Cells white in `mask_real_maps.png` are the game's real towns and routes.
They stay exactly as they are. Only one place may be touched up, in the soaring picture only:
- **The Route 103 / Route 110 seam:** the maps' own data puts them 2 rows apart. You may repaint up to 3 cells
  either side of the seam so its path and cliff look continuous.

The light grey pads round some of Route 108's rocks are vanilla shoal water, the same as round the Abandoned
Ship: keep them.

**M3 exceptions:** where a map-edge tile's vanilla list has no tile that also passes M10 (a walkable decal
right at a map's edge, say), use the barrier that looks right and list those gap cells under `exceptions` with
rule `"M3"` and why. The importer skips the M3 test for listed cells but still applies M10.

**M2. One pair per cell, and secondary tiles only with their own pair.** Use primary (General) tiles freely
anywhere. A secondary tile goes only in a cell whose pair is that secondary's pair.

**M3. Seams with real maps continue the map.** For the first 3–5 gap cells beyond any map edge, extend what the
edge shows:
- a tree wall goes on as forest;
- sea goes on as sea;
- a beach goes on as beach where it is scenery or runs along water, but where the player walks on it right up to
  the edge, close it off (M10);
- a cliff goes on as cliff, with its rows in line.

A cell beside a map edge must be a neighbour that metatile has on that side in `neighbours_in_vanilla`. Test
every seam cell this way. A few map-edge tiles (15 across the world) list nothing at all on their outer side,
because vanilla only ever shows them at a map's edge. The importer skips those cells and lists them for
checking by eye. Continue what the edge shows there, as above.

**M4. Don't invent ways out.** Real maps are closed except where they join each other. Never draw a path,
bridge, open beach or gap in a tree line that makes a map edge look walkable where the game has no exit there.

**M5. Whole objects.** Draw trees, rocks, buildings and cliff stacks whole, in the order vanilla uses.
- **No half trees,** except vanilla's own edge pieces: canopy edges and tree-bottom rows.
- **Forest tiles keep their 2x2 phase.** The General forest is a 2x2 repeat: 0x1D4 0x1D5 on the top row,
  0x1DC 0x1DD on the bottom row.
  - **At a map's edge,** match that map's own phase there. Maps differ: Route 115's edge forest is on odd world y,
    Route 104 has both, and Rustboro and Lilycove mix both.
  - **Change phase only where the forest breaks:** at a clearing, river, path, cliff or coast at least one cell
    wide. Inside unbroken forest a phase change shows as a line of half trees. The neighbour check catches it.
- **Islands:** the same rule applies; the phase comes from the island map's own forest.

**M6. Coasts are drawn with shore pieces.** Water never touches grass, trees or rock directly unless vanilla
does (see the neighbours). In between go:
- edge and corner shore pieces;
- sand where it's a beach;
- cliff-into-water pieces where the land is high.

Also:
- No 1-cell ponds, no 1- or 2-cell islands (3x3 is the smallest island), no single stray land or water cells.
- Inside and outside corners use the corner pieces the pair has. Check `patches.png` for vanilla's shore runs.

**M7. Cliffs read top-down, lit from the top-left, as in Emerald.** A raised area has:
- its top edge;
- its face rows on the south and visible sides;
- its base where it meets the ground below.

No floating cliff tops, no faces pointing up, no face rows cut short. Copy the stacking from Routes 112, 114
and 115.

**M8. Water types stay in their places.** Do what vanilla does:
- **ocean water** for the sea, for rivers (Routes 114 and 119) and for inland water joined to the sea (Routes 103
  and 118);
- **pond water** only for still ponds and lakes.

Use
currents, waterfalls, seaweed and dive water (`water_special`) only where the story has them: the Route 119
waterfall, Ever Grande's falls, the Route 132–134 currents, and Routes 105 and 124–129 for dive water. Never
leave them as random decoration.

**M9. No game furniture in the gaps.** In gap cells, don't use:
- doors and warp tiles;
- signs, mailboxes and items;
- ledges that look like a route;
- buildings, unless the Town Map or story puts something there.

Never invent towns. The gaps are land and sea, not new places.

**M10. Behind the playable area is a barrier.** The player never stands in a gap cell. A gap cell that shares a
side with ground the player walks on (red in `bounds/walkable_*.png`) uses a tile whose role in
`bounds/walkable.json` → `tile_roles` is `blocked` or `water`: tree, rock, cliff or water, never path, grass, sand
or flowers. `bounds/README.md` explains the classes and the bands.

**S1. Resemble the Town Map.** Land against sea, forest against open country, high ground, deserts, ash and
islands should sit where the Town Map puts them (section 6). Where the Town Map and the real maps disagree,
follow the real maps.

**S2. Prefer neighbours vanilla uses.** Every side-by-side pair should appear in `neighbours_in_vanilla`. If it
doesn't, the touching sides must match: the same `edges` label and a continuous picture, with no line, step or
colour jump. List any neighbour you use that vanilla doesn't.

**S3. Match the nearest map's pair, and change pairs only where nobody can tell.** Near a map, use that map's
pair. Change pair only across plain areas where the two pairs' tiles look identical: open sea, forest interior,
plain grass. Those are best drawn with General tiles, which every pair shares.

**S4. Variety at the right scale.** Boring comes from huge identical fields; noise comes from random single
cells. Vary land at a scale of about 3–15 metatiles:
- clearings in forests;
- meadows with flower and tall-grass patches;
- groves on open ground;
- sand bars and rock spires at sea;
- deeper and shallower water;
- rivers and lakes inland.

Build variety from the pair's own patches and repeated blocks. Make transitions gradual: forest thins to
groves, then meadow, then beach, then shallows, then open sea.

**S5. Think at 1/4 zoom as well as full size.** Check each region at both sizes:
- **At 1/4,** the colours should form clear, Town-Map-like regions.
- **At full size,** every edge should be clean.

Avoid 2x2 blocks that mix many unlike colours (section 5).

**S6. Spend effort where it's seen.** First the cells in `mask_visible.png`, near the flight bounds and real
maps. Cells the camera never shows can be plain deep sea or plain forest, matching their side.

**S7. Respect the user's painting.** `mask_user_painted.png` marks about 3,200 gap cells the user drew by hand,
mostly the coast and sea round Routes 104–106 and Littleroot. You may improve them, but keep their coastline
shapes and features unless a MUST rule forces a change, and list where you changed them. Littleroot's new park
entrance, west of the town, is now a real map (fixed).

**S8. Flight bounds may move** (optional). If a region's design calls for it, suggest bound edits as cell
lists. Bounds must stay one piece and include every real map. They may never take the picture's outermost cell
ring, and should reach no further out than they do today. Some maps sit right at the 48-cell margin (x 48,
y 50), so today's bounds already run into it in places, and that's fine. `bounds/README.md`, Part 2, shows the
bounds, what the camera sees beyond them, and the rules for edits.

**S9. Keep the barrier deep.** Cells 2–3 out from the player's ground (pink in `bounds/walkable_*.png`) are a
barrier too: tree wall, rock and cliff, or water. Open ground further out is scenery, walled off from the
player's ground. Nothing in the art may follow the flight bounds' edge: it is invisible in the game, so the world
carries on past it.

## 8. Plan

Work in phases. Stop for the user's review after phases 1, 2 and 3, and after each delivery in phase 4. Once the first two regions pass review, two chunks may go into one delivery; sea-heavy chunks first.

1. **Read and restate.** Summarise back in a few lines:
   - the grid;
   - fixed and free cells;
   - the pairs per region;
   - the Town Map's main shapes;
   - any rule you find unclear.
2. **Zone map (the big picture).** Paint a 1 px per metatile PNG at the world's exact size (`world_cells.json`
   width and height). Each gap cell gets a zone from the key below; real-map cells stay black. Show it beside
   the Town Map and over `current_quarter_zoom.png`. This is where the world gets its shape: coastlines,
   mountain ranges, forests, rivers, islands.

   | Zone | RGB |
   |---|---|
   | deep sea | 20 40 120 |
   | sea | 40 80 200 |
   | shallows / reef | 90 150 230 |
   | beach / sand | 230 210 140 |
   | desert sand | 210 170 90 |
   | grassland | 130 200 100 |
   | meadow (flowers, tall grass) | 170 220 90 |
   | forest | 40 130 60 |
   | rain forest (dense) | 20 90 40 |
   | hills / cliffs | 150 110 80 |
   | mountain / high rock | 110 80 60 |
   | volcanic ash | 160 160 150 |
   | river / lake | 60 160 230 |
   | marsh | 100 150 120 |
   | real map (fixed) | 0 0 0 |

3. **Zone recipes.** For each zone and each pair it appears in, write a short table. It lists:
   - the fill tiles and their mix;
   - the edge and corner tiles towards each neighbouring zone;
   - the patches to sprinkle, and how often.

   Every tile is named by pair and id from the catalogs. This is where correct tile use is decided. Check every
   transition against `neighbours_in_vanilla`.
4. **Tiles, region by region.** Take one `full_16px` chunk at a time, starting with the south-west mainland
   (chunk x000 y245), where the user has started. For each region deliver:
   - a `soar_paint` JSON for its gap cells (section 10);
   - a 16 px preview;
   - a 1/4-zoom preview;
   - a list of the seams you checked and any rule you broke.
5. **Seam audit.** For every real map, check each edge at full size and list it as fine or fixed. Check the
   joins between your regions too.
6. **Hand-off.** A `final` delivery (HANDOVER_SPEC.md) with every region. It is checked, merged and
   built, and the user flies over it in the painter's fly view.

## 9. Self-check before you deliver a region

- [ ] No cell on a real map (`mask_real_maps.png`), except the Route 103/110 touch-up.
- [ ] Every secondary tile sits in a cell of its own pair.
- [ ] Every seam cell is a vanilla neighbour of the map cell it touches.
- [ ] Every gap cell touching the player's ground (red in `bounds/`) is a `blocked` or `water` tile; the pink band is barrier too.
- [ ] The amber band beyond the flight bounds is finished, and nothing follows the bounds' edge.
- [ ] Trees are whole and in 2x2 phase with the nearest map's forest.
- [ ] No 1-cell ponds or islands, no lone stray cells.
- [ ] Coasts have shore pieces all the way round, corners included.
- [ ] Cliffs have top, face and base, facing south.
- [ ] No doors, signs, warps or ledges; no new towns; no paths leading out of maps where the game has none.
- [ ] At 1/4 zoom the region reads like its part of the Town Map.
- [ ] At full size there are no hard lines, notches or colour jumps.

## 10. What to deliver

**Follow `HANDOVER_SPEC.md` in the pack exactly.** It is how your work gets into the game without
hand-fixing. In short:
- **One zip per review step,** holding:
  - a `manifest.json` with this pack's `pack_id`;
  - `HANDOVER.md` notes;
  - the zone map and recipes from their phases on;
  - one cell file per region, with 16 px and 4 px previews.
- **Cell files** use the painter's format: `{"version": 1, "tilesets": [[primary, secondary], ...],
  "cells": [[x, y, tilesetIndex, metatileId], ...]}`.
  - Ids are decimal: secondary ids start at 512, so 0x210 = 528.
  - Gap cells only.
- **The manifest lists** every real-map exception, every neighbour vanilla doesn't use, and every area of the
  user's painting you redrew.
- **`handover_template/`** in the pack has a filled-in example manifest and a notes skeleton.
- **The project's importer checks every delivery** against the MUST rules before merging it, and lists the
  SHOULD rules you broke.

## 11. Known quirks

- **Real maps don't always meet perfectly.** Vanilla's map connections don't add up round a loop. The world
  places them so the one leftover 2-cell slip falls on the Route 103 / 110 seam (rule M1).
- **Grey squares.** Some metatiles draw part of themselves over the game's backdrop colour and show a flat grey
  square in the sheets. Don't use them in gaps.
- **Route 130's Cave pairing doesn't matter.** Its layout names the Cave secondary, but all 3,200 of its cells
  are General tiles. Draw the sea round it with General tiles in the neighbouring routes' pair (Mossdeep, as for
  Routes 128–129). No Cave secondary tile is used on any outdoor map, so none belongs in the gaps.
- **Gated places** (Safari Zone, Mt. Pyre's summit, Sky Pillar, the Battle Frontier's inside) appear only as
  their outside route or island.
- **Auto groups can be wrong.** The `edges` labels and groups come from pixel colours and usage. When a sheet
  and a label disagree, trust the sheet and the vanilla neighbours.
