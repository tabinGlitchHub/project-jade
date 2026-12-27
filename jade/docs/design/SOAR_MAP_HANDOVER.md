# Soaring map: what to hand back

> **Replaced 2026-12-27** by the soar kit ([SOAR_KIT_README.md](SOAR_KIT_README.md), G13-h). Kept as the record of the first attempt.

**Read this before you deliver anything.** Your deliveries go straight into the project's tools.
`soar_design_import.py` reads them, checks them against the brief's rules and merges them into the game's
soaring map. A delivery in exactly this shape lands with no hand-fixing; anything else comes back to you.

This pack's **pack_id is `{PACK_ID}`**. Put it in every manifest. It names the exact world you designed for.

## 1. One delivery = one zip

Send one zip per review step (the brief's plan, section 8), named
`soar_design_handover_<phase>_<n>.zip`, for example `soar_design_handover_tiles_03.zip`. Inside:

```
manifest.json            required: what is in the zip (section 2)
HANDOVER.md              required: notes for the user (section 6)
zones/zones.png          phase "zones" and later: the zone map
zones/key.json           the zone colours you used (must be the brief's key)
recipes/recipes.json     phase "recipes" and later
recipes/recipes.md       the same recipes, readable, with tile pictures if you like
tiles/<region>.json      phase "tiles" and "final": the cells, one file per region
previews/<region>_16px.png   full size, cropped exactly to the region
previews/<region>_4px.png    1/4 zoom (each metatile averaged to 4x4 px), same crop
```

The folder `handover_template/` in the pack has a filled-in `manifest.json` and a `HANDOVER.md` skeleton.
Copy them.

**Phases:**

| phase | Contains | What the user decides |
|---|---|---|
| `zones` | manifest, notes, zone map | The world's shape: coasts, mountains, forests, rivers, islands. |
| `recipes` | the above, plus recipes | Which tiles make each zone and each edge. |
| `tiles` | the above, plus one or more regions' cells and previews | That region, at full size and in the game's view. |
| `final` | every region, one manifest | Everything, merged. |

A later phase may repeat earlier files unchanged; send them again only if they changed.

## 2. manifest.json

```json
{
  "schema": "jade-soar-handover/1",
  "pack_id": "{PACK_ID}",
  "phase": "tiles",
  "created": "2026-12-15",
  "summary": "South-west mainland, first pass.",
  "zones": {"image": "zones/zones.png", "key": "zones/key.json"},
  "recipes": "recipes/recipes.json",
  "regions": [
    {"name": "south-west mainland", "x": 0, "y": 245, "w": 224, "h": 244,
     "file": "tiles/region_sw_mainland_x0_y245.json", "complete": true,
     "previews": ["previews/region_sw_mainland_x0_y245_16px.png",
                  "previews/region_sw_mainland_x0_y245_4px.png"]}
  ],
  "exceptions": [
    {"rule": "M1", "cells": [[247, 255], [248, 257]], "why": "Route 103/110 seam: path and cliff lined up"},
    {"rule": "M3", "cells": [[188, 319]], "why": "edge of a walkable grass patch; no listed neighbour is a barrier"}
  ],
  "new_neighbours": [
    {"a": [100, 470], "b": [101, 470], "why": "both plain grass, the picture runs on"}
  ],
  "user_cells_changed": [
    {"x": 120, "y": 300, "w": 10, "h": 6, "why": "beach corner redrawn with corner pieces; coast shape kept"}
  ],
  "bounds": {"add": [], "remove": []},
  "questions": ["Should Route 111's desert spill east of the route?"]
}
```

| Field | Rule |
|---|---|
| `schema` | Exactly `jade-soar-handover/1`. |
| `pack_id` | This pack's id. A delivery for another pack is refused: the maps have moved since. |
| `phase` | One of `zones`, `recipes`, `tiles`, `final`. |
| `zones`, `recipes` | Paths inside the zip, or leave the key out. |
| `regions` | Rectangles in world metatiles: `x`, `y` is the top-left cell, `w`, `h` the size. Use the `full_16px` chunks' rectangles unless you have a reason. Regions may touch but shouldn't overlap. If they do, the later one in the list wins. |
| `complete` | `true` means the file sets **every** gap cell in the rectangle. Use `true` for finished regions; `false` for touch-ups. |
| `exceptions` | Cells excused from a MUST rule, each listed cell by cell, with why: real-map cells of the Route 103/110 touch-up (M1), and gap cells where no vanilla neighbour of the map tile is also a barrier (M3). |
| `new_neighbours` | Every side-by-side pair of cells (`a`, `b`, world x,y) whose two metatiles vanilla never puts side by side in that order (rule S2), with why it still looks continuous. |
| `user_cells_changed` | Rectangles where you redrew the user's painting (rule S7). |
| `bounds` | Flight-bound edits, as `[x, y]` cells (rule S8). Optional. |
| `questions` | Anything the user should decide. |

## 3. The cell files: `tiles/<region>.json`

The same format as the pack's `map/soar_paint_current.json`:

```json
{
  "version": 1,
  "tilesets": [["gTileset_General", "gTileset_Petalburg"], ["gTileset_General", "gTileset_Dewford"]],
  "cells": [[112, 300, 0, 468], [113, 300, 0, 469], [112, 301, 0, 476]],
  "patches": [],
  "bounds": {"add": [], "remove": []}
}
```

- **`tilesets`:** the pairs this file uses, spelled exactly as in `world_cells.json` → `tilesets`.
- **`cells`:** `[x, y, tilesetIndex, metatileId]`, all integers.
  - `x`, `y` are world metatiles. `tilesetIndex` points into this file's `tilesets`.
  - **`metatileId` is decimal.** Primary (General) ids run 0–511 and secondary ids from 512. The catalogs and
    sheets show hex: `0x1D4` = 468, `0x210` = 528.
  - One entry per cell; don't set a cell twice.
- **Only gap cells.** A cell on a real map (`mask_real_maps.png` white) is refused unless the manifest lists it as
  an exception.
- **Stay inside the region's rectangle.**
- **Keep `patches` empty.** It is the painter's own list.

## 4. Zones and recipes

- **`zones/zones.png`:** RGB, exactly the world's width x height (`world_cells.json`), 1 px per metatile.
  - Only the brief's key colours, exact values, no anti-aliasing and no blending.
  - Real-map cells pure black (0,0,0); no gap cell black.
- **`zones/key.json`:** `{"deep sea": [20, 40, 120], ...}`, the brief's key, plus any zone you added and why
  (ask first).
- **`recipes/recipes.json`:** a list, one entry per zone and tileset pair:

```json
[
  {"zone": "forest", "pair": ["gTileset_General", "gTileset_Petalburg"],
   "fill": [[468, 1], [469, 1], [476, 1], [477, 1]],
   "fill_rule": "2x2 forest repeat in phase with the nearest map (M5)",
   "edges": {"grassland": {"N": [[454, 455]], "S": [[462, 463]]}},
   "accents": [{"patch": "tiles/01_Petalburg/patches.json#12", "per_100_cells": 2}],
   "notes": "clearings every 8-15 cells"}
]
```

- **Ids** are decimal metatile ids of that pair.
- **`edges`** gives, per neighbouring zone and side, the tile rows that make the transition, in reading order.
- **`accents`** points at the pack's patches by file and index.
- The recipes are for the user's review. The cells are what gets merged.

## 5. Previews

- **The 16 px preview** is the region exactly, 16 px per metatile, with the real maps in it as they are.
- **The 4 px preview** is the same crop with each metatile averaged to 4x4 px: how the game shows it.
- **Name** them after the region file (`<region>_16px.png`, `<region>_4px.png`), with the world origin in the
  name.

The import draws its own previews of the merged result. Yours show what you meant, so a difference shows up
at once.

## 6. HANDOVER.md (notes for the user)

Short, in this order:
1. **Done:** what this delivery covers, region by region.
2. **Rules broken, and why:** every SHOULD you broke, with cells; MUST exceptions only from the brief's list.
3. **Changed from the user's painting:** where, and what was kept.
4. **Checked:** seams, one line per map edge in the region: fine, or what you fixed.
5. **Questions** for the user.

## 7. What happens on our side

```
py jade/tools/soar_design_import.py soar_design_handover_tiles_03.zip           # check, report, previews
py jade/tools/soar_design_import.py soar_design_handover_tiles_03.zip --apply   # then merge
```

**The check refuses (nothing merged) when:**
- the schema or pack_id is wrong;
- a file is missing or isn't valid JSON;
- a tileset isn't one the world uses;
- a metatile id doesn't exist in its tileset;
- a cell is off the world;
- a real-map cell isn't listed as an exception;
- a seam cell isn't a vanilla neighbour of the map cell it touches (M3). Map-edge tiles that list no
  neighbour at all on their outer side are skipped and listed for checking by eye;
- a cell touching the player's ground isn't a `blocked` or `water` tile (M10; `bounds/README.md`). Walkable tiles
  2–3 cells out are a warning (S9);
- there is a 1-cell pond or island (M6);
- the flight bounds split.

**It warns, and merges anyway, about:**
- neighbours vanilla never uses that aren't in `new_neighbours` (S2);
- forest tiles out of 2x2 phase (M5);
- tiles never used outdoors in vanilla;
- cells outside their region;
- a `complete` region with gap cells unset;
- missing previews.

**Merging:**
1. The user's `soar_paint.json` is backed up.
2. Your cells replace whatever was at those places; every other cell of the user's painting stays.
3. The soaring map is rebuilt from it, the ROM is built and the test suite is run.
4. The user reviews the region at full size in the painter and flies over it in the painter's fly view.

**Feedback** comes back as a list of cells or rectangles with what to change. Answer it with a new delivery
of the same region: the whole region file again, not a patch of it.
