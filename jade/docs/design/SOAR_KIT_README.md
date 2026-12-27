# Soaring map of Hoenn: brief for Claude Design

You are designing the land and sea between the real maps of Hoenn, for a flying screen in a personal Pokémon Emerald
hack. The real towns and routes are fixed. Everything between them is yours.

**The one thing that matters most: no visible seams.** Nobody looking at the finished map should be able to point at a
straight line, a slanted line, or a hard border where two kinds of land meet. The last attempt failed on this. This kit
is built so that you can't fail on it by accident, as long as the audit passes and you look at the result.

Pack `{{PACK_ID}}`, world {{W}} x {{H}} cells. One cell is one 16x16 tile. The game shows the map at 4 px a cell.

## How it works

You don't pick tiles. You paint two pictures, one pixel per cell:

- **terrain**: what the ground is. 29 terrains, each with its own colour;
- **height**: 0 to 3, for cliffs.

The engine (`kit/soarkit.js`) turns them into tiles: ragged edges, shore foam, cliff faces, whole trees, lone trees and
stones thinning out round a wood or a mountain. The game's importer runs the same file, so what you see is what ships.

## Start here

1. Read `TILE_GUIDE.md` and look at `guide/01` to `guide/08`. They teach how the tiles behave.
2. Open `studio.html`. It shows the world with a mechanical **draft** already in the gaps. Click an audit line to jump to
   each problem. Drag to pan, scroll to zoom, pick a terrain to paint.
3. Write your design in `design.js`. The studio runs it on every load. It is code, so you can shape a coastline with a
   function instead of placing thousands of cells. `window.studio` gives you `kit`, `o`, `goto(x, y, zoom)` and `check()`
   from the console or a script.

`world/town_map.png` is the look to aim for. `world/maps.json` lists every real map and where it sits.

## The draft

The draft carries each real map's edge outward, wanders the borders and lays the in-between bands. Its audit reads:
{{DRAFT}}. It is legal ground to build on, not a design: nothing in it was placed for a reason. Keep what works, replace
what is dull. **Your design should be clearly better than the draft**, not a light edit of it.

## What to make

Hoenn as the Town Map shows it, read as one country:

- **South-west** (Littleroot, Oldale, Petalburg): `forest`, soft clearings, a sandy west coast.
- **Rustboro and Meteor Falls**: a coastal strip under high `rock_ash`; the mountain between Routes 116 and 117.
- **The centre** (Mt. Chimney, Lavaridge, Fallarbor): the highest land. `rock_lava` round the volcano, fading through
  `rock_rust` to brown `rock` in the south and east, and through `rock_cinder` to `rock_ash` and ash woods in the north-west.
- **The desert** (Route 111): `sand` in the route itself, held in by brown rock.
- **The north-east** (Routes 119 to 121, Fortree): deep `jungle`, a few meadows and ponds.
- **The south coast and the open sea**: islets with beaches, `shoal` round them, `deep` far out. Sootopolis stays alone in
  its deep sea. No new large islands.

Vary at a scale of 5 to 20 cells: a bay, a headland, a clearing, a ridge. Big empty fields are dull; confetti is noise.

## Rules

**Must** (the importer refuses a delivery that breaks one):

1. **STRAIGHT: 0.** No border or cliff runs dead level or upright for 10 cells, or keeps to a slanted line for 16 steps.
2. **CONTACT: 0.** Only terrains that may touch do. `TILE_GUIDE.md` has the table; `kit.bridge(o)` lays the steps.
3. **BARRIER: 0.** Within 2 cells of ground the player walks on, use woods, rock or water, never open ground. Otherwise the
   map seems to have an exit the game doesn't have. `kit.barrier(o)` does it.
4. Real maps are never changed, and no towns, roads, bridges or buildings are invented.

**Should** (look at each, fix what shows):

- **EDGE**: ground that stops dead along a real map's edge. This is where a map's rectangle shows through. Carry the map's
  own terrain at least 3 to 8 cells out, by an uneven amount, before changing it.
- **THIN** and **SPECK**: patches too small to read. Nothing under 3 cells wide or 12 cells big.
- **HEIGHT**: cliffs that skip a level.
- Keep open ground (sand, grass, meadow) to clearings and coasts. Most land in the gaps is woods and mountains.
- The world goes on past the flight area. Nothing should follow its edge.

The audit can't see everything. Also look for: a border that wanders evenly like a wave, a band of the same width all the
way along, a repeated blob, two coasts that mirror each other. Those are seams too.

## Work in this order, and show the user after each step

1. **The big shapes**: coastlines, mountain ranges, forests, sea depth. Show the whole map at zoom 2 next to the Town Map.
2. **Height**: ridges and plateaus on the rock.
3. **Region by region** at zoom 4, then 16: the south-west, the west coast, the centre, the north-east, the south coast,
   the eastern sea. In each, follow every real map's edge all the way round.
4. **Final pass**: `finish(kit, o)`, audit at 0 for the three musts, then the whole map once more at zoom 4.

## What to deliver

One zip with three files, all made by the studio's **Download delivery files** button (or `studio.files()`):

| File | What |
|---|---|
| `terrain.png` | {{W}} x {{H}}, one pixel per cell, exact terrain colours, no smoothing. Real-map cells black. |
| `height.png` | The same size. Grey 0, 60, 120, 180 for height 0 to 3. |
| `design.json` | `schema`, `pack_id` `{{PACK_ID}}`, and `decor`: hand-placed single things. |

Include your `design.js` too, so the work can continue later; the importer doesn't run it. Don't rename terrains, resize
the pictures, or deliver a drawn picture of the map in place of `terrain.png`.

If the kit lacks something you need, say which two terrains or which object, and where. It can be added.

## In the pack

| Path | What |
|---|---|
| `studio.html`, `design.js` | Where you work. |
| `TILE_GUIDE.md`, `guide/` | How the tiles work, with pictures. |
| `kit/soarkit.js`, `kit/draft.js` | The engine and helpers; the draft, as a worked example. |
| `kit/atlas.png`, `kit/atlas.json` | Every tile and its index. `atlas.js` is the same, for the studio. |
| `world/draft_terrain.png`, `draft_height.png` | The draft, in the delivery format. |
| `world/town_map.png`, `maps.json`, `world.js` | The Town Map, the real maps' places, and the studio's data. |

This is for private use in one fan project. The art is Nintendo and Game Freak's; don't publish the pack.
