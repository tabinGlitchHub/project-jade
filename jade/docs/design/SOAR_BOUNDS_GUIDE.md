# Walkable and soarable bounds

This folder answers two questions the main brief leaves to judgement:

1. **Where can the player walk on the real maps?** Everything the player can't reach lies behind the playable
   area. Paint it as scenery that reads as a barrier: tree walls, water, rock, cliffs.
2. **Where can the rider fly, and what does the camera show?** That tells you which cells must look finished
   and which can be plain fill.

Every picture has a legend across its top and cell coordinates along its top and left edges. The coordinates are
world metatiles, the same grid as `map/full_16px/` and your handover.

| File | What it is |
|---|---|
| `walkable_overview.png` | The whole world, 4 px per metatile, flat colours. Start here for Part 1. |
| `walkable_over_map.png` | The same over the current picture, for orientation. |
| `walkable_chunks/walk_xX_yY.png` | 8 px per metatile. Each one covers the same cells as `map/full_16px/chunk_xX_yY.png`. Grid every 10 cells. |
| `soarable_overview.png` | The whole world, 4 px per metatile. Start here for Part 2. |
| `soarable_chunks/soar_xX_yY.png` | 8 px per metatile, same chunks, grid every 10 cells. |
| `walkable.json` | Each cell's class, the barrier bands, the open edges, and every tile's role on vanilla maps. |
| `soarable.json` | The flight bounds, the visible and never-visible cells, the outer ring, Mirage spots, the user's wall edits. |

## Part 1: walkable bounds

### What the colours mean

| Colour | Class | Meaning |
|---|---|---|
| orange | walk | Ground the player can reach on foot. |
| dark orange | ledge | A one-way jump ledge. |
| blue | surf | Water the player can reach by Surf. |
| dark grey | blocked | Trees, rock, cliffs, buildings, fences: the map's collision. |
| olive | scenery | Open ground or water on a real map that nothing reaches (behind a tree wall, say). It looks open but isn't player space. |
| red | gap, band 1 | A gap cell that shares a side with walk or ledge. **Must** be a barrier (M10). |
| pink | gap, band 2–3 | Gap cells 2–3 cells from walk or ledge. Should be a barrier (S9). |
| light blue | sea band | Gap cells within 3 cells of the player's water: the sea goes on. |
| light grey | other gap | Scenery, designed to the Town Map. |
| magenta mark | open edge | Player space runs right up to the map's edge here, and the gap lies beyond. The mark sits on the side that faces the gap. |

The classes come from each map's own data: the collision bit of every cell, its behaviour (water, ledge), and a
walk from every door, map connection, person and trigger over open cells. They're exact for the cell data, not
guessed from the picture.

### What to paint behind the playable area

The player never stands in the gap: in the game, walking off a map edge that has no connection is blocked. So
the gap must never look like ground the player should be able to reach.

- **M10 (MUST): band 1 is a barrier.** A gap cell that shares a side with a walk or ledge cell (red) uses a
  tile whose role in `walkable.json` → `tile_roles` is `blocked` or `water`. Never walkable ground: path, short
  grass, tall grass, sand, flowers. The importer rejects a delivery that breaks this. M3 still applies: the
  barrier tile must also be a vanilla neighbour of the map cell it touches. A tree, rock or cliff tile next to
  grass or path almost always is. (Today's map passes: none of the 317 band-1 cells is walkable ground.)
- **S9: bands 2–3 are a barrier too, and nothing leads out.**
  - Fill the pink band with tree wall (General 2x2 forest, phase matched per M5), rock and cliff, or water.
    Prefer whatever the map's own edge shows beside it.
  - No path, road, bridge or stair in the gap may line up with a map's walkable ground, as if it led
    somewhere.
  - Further out, open ground (meadow, beach, desert sand) is fine as scenery. Keep it walled off from the
    player's ground by the barrier band.
- **Player water (blue) at a map edge: the sea goes on** (light blue band). Use open water first. Reefs, rocks
  and islets go 3 or more cells out.
- **Blocked edges (dark grey):** continue what the edge shows, as M3 says (tree wall goes on as forest, cliff
  as cliff).
- **Scenery cells (olive)** belong to the map's picture. Continue them like any map edge (M3). They need no
  barrier.

### Open edges

In 81 runs on 40 map sides, 318 walkable cells meet the gap directly. These are where band 1 matters most. The
largest:

- Route 117 north (22 cells);
- Route 116 south (16);
- Route 114 north (15);
- Littleroot Town south (14) and east (12);
- Fallarbor Town north (14) and south (10);
- Dewford Town south (12) and west (9);
- Route 123 south (several short runs);
- Rustboro City east (8 short runs).

`walkable.json` → `open_edges` lists every run: map, side, cells, land or water. A further 1,852 cells of
player water meet the gap. There the sea simply continues.

### Is a tile a barrier?

`walkable.json` → `tile_roles` gives every metatile used on an outdoor map, under `"General"` (ids 0–511) or its
secondary tileset. For each it gives the share of its vanilla cells that are walkable ground, water, blocked or
ledge, and its `role`, the largest share. Barrier = role `blocked` or `water`. Some tiles are mixed:
- a tree tile whose top row the player walks behind;
- a cliff top that is walkable on some maps.

Where the share is under 0.8, prefer a clearer barrier tile in band 1. A tile no outdoor map uses has no entry;
don't use it in band 1.

## Part 2: soarable bounds

### What the rider can do

The rider flies anywhere inside the flight bounds and lands on real maps. The bounds edge is an invisible wall:
nothing is drawn there, and the rider stops at it. The camera shows 60x40 metatiles centred on the rider, so
from the edge the player sees up to 30 cells further out sideways and 20 up or down.

### What the colours mean

| Colour | Meaning |
|---|---|
| white | Inside the bounds, gap: the rider flies over it. Full quality. |
| light grey | A real map (always inside). |
| red | The bounds edge: the last cells the rider reaches. |
| amber | Outside the bounds, but the camera shows it from the edge. **Full quality**: the player sees it. |
| dark | Never on screen. Plain fill is fine (S6). |
| cyan ring | A Mirage spot (label: its kind), radius 7. |
| green / dark red cell | The user's wall edits: cells added to or removed from the bounds. |
| magenta | The picture's outermost ring: never inside. |

### How the bounds are made

1. Start with every cell within 12 metatiles (a round reach) of a real map, plus every cell within 7 of a
   Mirage spot.
2. Apply the user's wall edits from the painter.
3. Take out the picture's outermost ring. The bounds must be one piece.

### What to paint

- **White and amber cells look finished, and the same on both sides of the red edge.** The edge is invisible,
  so nothing in the art may follow it: no coast, reef line, colour change or tree line tracing the bounds.
  The scenery must carry on past it as if the world went on. A straight edge where amber meets dark is fine:
  nobody sees it.
- **Dark cells:** plain recipe fill that matches its side (deep sea, plain forest, plain rock). Don't spend
  effort here.
- **Mirage circles:** keep them plain and in keeping with their surroundings: open sea at sea, plain ground or
  rock on land. No landmarks. On the days a spot appears, its own picture is drawn over the circle.
- **The Town Map's offshore islands** may sit in amber or dark cells. They don't need to be reachable.

### Moving the bounds (optional, S8)

Suggest bounds edits only where your design calls for it, for example to follow a mountain wall. Send them as
cell lists in the manifest's `bounds.add` / `bounds.remove`. The edited bounds must:
- stay one piece;
- keep every real map and every Mirage circle inside;
- never touch the outermost ring;
- reach no further out than today's white area plus its amber band;
- stay at least 8 cells from any real map.

Say why in HANDOVER.md. The importer rejects bounds that split.

## Self-check before you deliver

1. Every red (band 1) cell in your region uses a `blocked` or `water` tile.
2. No path, road or open ground in the gap lines up with a map's walkable edge.
3. Player water at map edges carries on as water for at least 3 cells.
4. Nothing in the art follows the red bounds edge, and the amber band is finished.
5. The Mirage circles are plain.
