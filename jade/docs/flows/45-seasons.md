# Seasons (goal 27)

Status: stages 1 to 4 built 2026-12-27, not playtested; 5 and 6 todo. Decisions G27-a to f in ROADMAP.

## 1. When the season changes

```mermaid
flowchart TD
    NEW["new game, or a save from before seasons"] -->|"the clock's month"| BASE["jadeSeasonBase"]
    BASE --> CUR["JadeSeason_GetCurrent"]
    BADGE["Badges 2, 4, 6 and 8"] -->|"+1 each"| CUR
    STEP["champion: every 15,000 steps<br/>jadeSeasonSteps"] -->|"base +1"| BASE
    CUR -->|"a map loads (not walking over a map's edge)"| SHOWN["JadeSeason_GetShown"]
    SHOWN --> COL["colours outdoors (built)"]
    SHOWN --> TILES["new tiles, things in the air (built)"]
    SHOWN --> PLAY["ponds, weather, battles, wild Pokémon, Berries (built)"]
```

- Spring starts in March, summer in June, autumn in September, winter in December. A clock without a valid month counts as summer.
- An older save starts in the date's season whatever Badges it has. The save uses three filler bytes of SaveBlock2, so no save breaks.
- The shown season waits for a map load because neighbouring maps share half their palettes.

## 2. Colours

- `src/jade_season.c` swaps the greens all Hoenn tilesets share while their palettes load (`LoadTilesetPalette` in `src/fieldmap.c`), and
  in the rustling grass's palette (`src/field_effect.c`). Summer changes nothing. Indoors, caves and underwater keep their colours.
- Flowers change by their place in palette 2 (entries 9 to 11), since roofs have the same reds.
- A new tileset with its own greens needs a row in `sSeasonColors`. No result may equal another row's summer colour, or it could be
  swapped twice.
- DAY TINT works on top: it tints what the season drew.

## 3. Tiles (stage 2)

- **Trees:** `DrawMetatileAt` (`src/field_camera.c`) asks `JadeSeason_ChangeMetatile`, which gives some trees another palette. Palette 12 is
  free in every tileset with these trees, a second one (11 or 6) in Petalburg's, Lilycove's, Dewford's, Sootopolis's and Rustboro's.
  The other tilesets have two tree colours instead of three. A new tileset that uses palette 12 must be left out by hand.
- **Keep it fast:** `JadeSeason_ChangeMetatile` runs for 16 squares in one frame at every step. It remembers the last two trees per square
  (a crown and the tip of the tree below alternate), tile numbers go through a table (`sTreeParts`), and the colour pick is `Mod10`
  (Thumb has no division). Walking over a map's edge that moves the third colour redraws only the trees whose colour changes
  (`JadeSeason_TreeColourMovesAt`, a table built on the first map load); see flow 30 (S-9).
- A tree's colour comes from its place on its own map (`HashPlace`), so it is the same however the player arrives.
- **Petals and leaves:** four ground tiles on the general tileset's unused tiles 490 to 493, more of them beside trees.
- **Snow on roofs:** `jade/tools/seasons_gfx.py` repaints roof tiles with the whites of their own palette and writes
  `src/data/jade_seasons_gfx.h`; the game copies them over the tileset's (`JadeSeason_LoadTiles`). Add a town's roofs to `ROOFS`.
  Bare on purpose: Lavaridge (hot springs), Dewford, Fallarbor, Rustboro's brown and Mauville's green roofs (no whites in their
  palettes), Slateport's green hut, Pacifidlog, Sootopolis, Ever Grande.
- **In the air:** petals, leaves or snowflakes on clear days (`JadeSeason_FieldUpdate`; real weather replaces them). They use the weather
  sprites' palette. Only its colours 10 and 11 are free: 9 is the shadow under people.

## 3b. Frozen ponds (stage 3, G27-d)

```mermaid
flowchart TD
  A[a map loads outdoors] --> B{winter?}
  B -->|no| W[ponds are water]
  B -->|yes| C{Sootopolis, Safari Zone, Mt. Pyre summit,<br/>or Petalburg before the player met Dad? G27-j}
  C -->|yes| W
  C -->|no| I[every MB_POND_WATER and MB_PUDDLE is MB_FROZEN_POND: walkable, as high as its banks]
  I --> F{rod used facing a pond's ice?}
  F -->|yes, nothing stands there| H[a small round hole opens, the map's usual fishing Pokémon bite, the hole closes]
  A --> P{player already on a pond? battle, menu, continued save}
  P -->|on foot| K[stays winter until the next map]
  P -->|surfing| O[stays unfrozen until the next map]
```

- No map is edited: `MapGridGetMetatileBehaviorAt` and `MapGridGetElevationAt` (`src/fieldmap.c`) answer differently in winter. The sea,
  rivers and currents have other behaviours and never freeze.
- The ice is the tileset's plain water tile in palette 12, with glints and shade on tiles 490 to 494 (the other seasons' litter uses 490 to
  493). Its colours 5, 9 and 10 are the only ones trees leave free in that palette; `seasons_gfx.py check` watches it.
- Petalburg's pond stays water until `VAR_PETALBURG_CITY_STATE` leaves 0 (user, 2026-12-31: on ice the player walked round the
  gym triggers and skipped meeting Dad).
- Opened without Surf in winter: Petalburg (Revive, Ether, hidden Rare Candy; once Dad is met), Route 104 (PP Up), Route 111 (HP Up), Route 120 (Full Heal,
  hidden Rare Candy, Raikou). Nothing that Surf does not reach; no two main parts of a map are joined (simulated with height levels).
- The fishing hole lies at the height of the player's feet when they face left or right (user, 2026-12-27), with a line from the rod's tip that
  follows the rod's frames.
- Clouds are not mirrored on ice (Route 120).

## 3c. Weather and battles (stage 4, G27-f)

```mermaid
flowchart TD
  A[a map is entered: warp or map edge] --> B{outdoors, clear in Emerald, no story weather,<br/>not one of the places below?}
  B -->|no| V[Emerald's own weather]
  B -->|yes| R{roll: map + half hour of play time + trainer ID}
  R -->|2 in 3| S[clear, petals, leaves or flakes in the air]
  R -->|1 in 3| W["spring: rain, fog in the morning<br/>summer: harsh sun<br/>autumn: rain, thunderstorm, fog<br/>winter: snow, overcast"]
  W --> F{battle}
  F -->|wild, everyday trainer| G[starts in that weather; moves and abilities can replace it]
  F -->|Leader, rival, Elite Four, Champion, Aqua and Magma Admins and Leaders, Lorekeeper| H[starts clear]
```

- The roll is not random at the door: going into a house and back, or loading a save, keeps the weather for that half hour.
- Places that keep their own weather: Routes 111, 113, 119, 120 and 123, Sootopolis, every map whose header is not sunny (Mt. Pyre and
  so on), and any map while Kyogre's or Groudon's weather is out there (`CanHaveSeasonWeather`).
- **The park entrance and the park share Littleroot's weather** (2026-12-30): `GetCurrentMapId` gives them Littleroot's id, so the
  weather doesn't change over the entrance's edge.
- **A grove behind a Secret Power bush has its route's weather** (G3-p, 2027-01-02): `GetCurrentMapId` gives each of the six groves its
  route's id (Routes 115, 117, 118, 119, 121 and 123).
- **A forecast comes first** (G19-n): after The Weather Tail, the old Treecko foretells the weather of one town or route for the next
  clock day, and `JadeSeason_GetMapWeather` gives that place that weather all day (`JadeForecast_GetWeatherOn`, `src/jade_weather_tail.c`).
- Seasonal storms and fog bring no terrain. So fog changes nothing in battle: under the current rules its only effect was Misty Terrain.
  Emerald's own storms (Route 119) still bring Electric Terrain.
- `JadeSeason_GetBattleWeather` is what `TryFieldEffects` (`src/battle_util.c`) reads. The rule that overworld weather cannot be replaced
  (`B_OVERWORLD_WEATHER_OVERRIDE`) is off for seasonal weather only.
- **Backgrounds:** tall grass, long grass, plain ground and ponds take the season's colours in every outdoor battle
  (`JadeSeason_GetBattlePalette`, `src/battle_bg.c`; made by `battle_palettes` in `seasons_gfx.py`), with an ice version for frozen ponds.
  Summer is Emerald's. Leaders keep their own background, like in vanilla.
- When snow gives way to other weather, the last flakes need about 10 seconds to leave (Emerald's rule); a capture must wait for it.

## 3d. Wild Pokémon (stage 5, G27-g)

```mermaid
flowchart TD
  P["placer page: Spring, Autumn, Winter tabs<br/>(Summer = the normal tables)"] -->|saves| J["jade/input/placements.json<br/>wild_seasons: season, map, grass or Surf, from -> to"]
  J -->|placements apply: checks each 'from' is in that table| H[src/data/jade_season_wild.h]
  J --> D[DexNav slots get the new species]
  H --> G{a wild Pokémon is picked on grass or Surf}
  G -->|summer, or no swap here| E[Emerald's species]
  G -->|this season swaps it| S["the season's species, same slot, chance and levels"]
```

- A swap takes one species' slots on one map's grass or Surf table, at every time of day. Fishing and Rock Smash are the same in
  every season. Summer is Emerald's (user, 2026-12-27).
- What reads the swap: wild battles (`TryGenerateWildMon`), DexNav's lists, search and level ranges, Match Call's "seen on this
  route", and the Pokédex area map (`JadeSeason_GetWildSpeciesAt`/`Here`). Repel and Lure levels don't change.
- The lists the user accepted: spring 18 swaps, autumn 17, winter 23 (no species loses its last place in a season). Tweak them in
  the placer; `jade.py route ROUTE101` prints each season's swaps.

## 3e. Berries (stage 6, G27-h)

```mermaid
flowchart TD
  C["the Berry's colour (ORAS colours)"] --> F{"pink: spring<br/>green: summer<br/>red, yellow: autumn<br/>blue: winter"}
  F --> Q{is it the season now? JadeSeason_GetCurrent}
  Q -->|no| N[Emerald's growth and harvest]
  Q -->|yes| Y["each stage a quarter shorter<br/>half as many Berries again, rounded up (at most 31)"]
  F --> T["Berry tag: 'Best in Autumn' right of the name"]
```

- A stage's length is fixed when it starts (`GetSeasonStageDuration`, `src/berry.c`), so a season change counts from the next
  stage. The harvest is counted when the tree goes from budding to ripe (`GetSeasonBerryYield`). How long ripe Berries stay before
  they fall is not shortened. Mulch, water, weeds and pests work as before on top.
- Spring 12 Berries, summer 15, autumn 25, winter 14 (user, 2026-12-27: by colour).

## 4. Checks against vanilla (user, 2026-12-27: for every changed tile)

Run both after any change to season tiles or trees, each in under a minute:

- `seasons_gfx.py check`: every changed tile keeps vanilla's outline and see-through pixels and only roof surface changes; the litter
  tiles are blank and unused in vanilla; on all outdoor maps, snow does not stop at a tile's edge where the roof runs on. One known
  line, `(8, 16)`: the snow on Petalburg's houses ends at the gutter.
- `seasons_gfx.py compare [reach=N] PNG MAP season x y ...`: every 8x8 tile of a capture must be vanilla's tile for that place in one of
  the season's versions. What it lists must be a person, Pokémon, sign or reflection; look at each place. Captures:
  `season_check.txt` (boot `holiday`): a walk from Petalburg to Route 104, where the third tree colour changes palettes, then the
  Mart, Pokémon Center, house and Gym in winter.
- `seasons_gfx.py` alone draws real buildings from the maps, vanilla above snow, to `out/seasons_mock/roofs.png`.

- **Soaring map (G27-e):** one picture per season, made by `soarmap.py --export` from this file's colours, trees and roof snow (`jade/tools/soar_seasons.py`).
  After changing one of them, export again. It shows the season the ground had at take-off.

## 5. Stages

| Stage | What | Status |
|---|---|---|
| 1 | when seasons change, colours | built |
| 2 | mixed trees, petals and leaves on the ground and in the air, snow on roofs | built, not playtested |
| 3 | frozen small ponds: walkable, ice fishing | built, not playtested |
| 4 | weather, battle weather, battle backgrounds | built, not playtested |
| 5 | wild Pokémon per season, tabs in the placer | built, not playtested |
| 6 | Berries' favourite seasons, shown on the Berry tag | built, not playtested |

Tests: `test/jade_season.c`. Captures (boot `holiday`): `jade/tools/shot/seasons.txt`, `season_tiles.txt`, `season_ponds.txt`, `season_fish.txt`, `season_weather.txt`, `season_roll.txt` (the real roll, a map edge,
indoors and back), `wb_*.txt` (battles), `season_wild.txt` (300 Route 101 picks in winter and in summer), `season_berry.txt` (boot `bag`: four Berry tags). Mock-ups: `jade/tools/seasons_mock.py`.
