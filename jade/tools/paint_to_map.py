"""Copy the user's soaring-painter cells (jade/input/soar_paint.json) onto a real overworld map.

The painter paints the soaring picture, which shows every outdoor map. With Lock off it can paint over a map's
own cells; this writes those cells into the map's data/layouts/<Layout>/map.bin so the game shows them too
(user, 2026-12-14: "is it possible to use this tilemap for overworld? i like the new park entrance i made here").

    py jade/tools/paint_to_map.py MAP_LITTLEROOT_TOWN [--dry-run]

Only cells drawn with the map's own tileset pair can be copied; others are listed and left alone. A map.bin cell
also holds collision (0 walkable, 1 solid) and elevation, which the painter doesn't record. They come from how
vanilla uses that metatile: this map's own cells first, then every map with the same tilesets, then every map with
the same primary tileset. A metatile vanilla uses both ways (less than 3/4 one way) is made solid, so a painted
house never gets a walkable roof; check those in Porymap.
"""
from __future__ import annotations

import argparse
import json
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mapview as mv  # noqa: E402

ROOT = mv.ROOT
PAINT = ROOT / "jade" / "input" / "soar_paint.json"
SOLID = (1, 0)


def _votes() -> tuple[dict, dict, dict]:
    """(collision, elevation) counts per metatile: by layout id, by tileset pair, by primary tileset."""
    by_layout, by_pair, by_primary = defaultdict(lambda: defaultdict(Counter)), defaultdict(Counter), defaultdict(Counter)
    for lid, lay in mv.layouts().items():
        p = ROOT / lay.get("blockdata_filepath", "")
        if not lay.get("blockdata_filepath") or not p.exists():
            continue
        pair = (lay["primary_tileset"], lay["secondary_tileset"])
        d = p.read_bytes()
        for i in range(0, len(d) - 1, 2):
            v = int.from_bytes(d[i:i + 2], "little")
            mid, ce = v & 0x3FF, ((v >> 10) & 3, v >> 12)
            by_layout[lid][mid][ce] += 1
            by_pair[(pair, mid)][ce] += 1
            if mid < 512:
                by_primary[(pair[0], mid)][ce] += 1
    return by_layout, by_pair, by_primary


class Collisions:
    def __init__(self):
        self.by_layout, self.by_pair, self.by_primary = _votes()

    def of(self, layout_id: str, mid: int) -> tuple[tuple[int, int], str]:
        """(collision, elevation) for metatile `mid` on this layout, and where it came from."""
        lay = mv.layouts()[layout_id]
        pair = (lay["primary_tileset"], lay["secondary_tileset"])
        for name, c in (("this map", self.by_layout[layout_id].get(mid)), ("same tilesets", self.by_pair.get((pair, mid))),
                        ("same primary", self.by_primary.get((pair[0], mid)) if mid < 512 else None)):
            if c:
                ce, n = c.most_common(1)[0]
                if n * 4 >= sum(c.values()) * 3:
                    return ce, name
                return SOLID, f"{name}, mixed -> solid"
        return SOLID, "never used -> solid"


def pack(mid: int, ce: tuple[int, int]) -> int:
    return mid | (ce[0] << 10) | (ce[1] << 12)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("map", help="map id, e.g. MAP_LITTLEROOT_TOWN")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()
    import soarmap
    w = soarmap.world()
    if args.map not in w["maps"]:
        sys.exit(f"{args.map} is not on the soaring map")
    at = w["maps"][args.map]
    lid = mv.map_json(args.map)["layout"]
    lay = mv.layouts()[lid]
    pair = [lay["primary_tileset"], lay["secondary_tileset"]]
    paint = json.loads(PAINT.read_text(encoding="utf-8"))
    names = [list(t) for t in paint["tilesets"]]
    path = ROOT / lay["blockdata_filepath"]
    data = bytearray(path.read_bytes())
    col = Collisions()
    changed, other = [], []
    for x, y, t, mid in paint["cells"]:
        mx, my = x - at["x"], y - at["y"]
        if not (0 <= mx < at["w"] and 0 <= my < at["h"]):
            continue
        if names[t] != pair:
            other.append((mx, my, names[t][1]))
            continue
        i = 2 * (my * at["w"] + mx)
        old = int.from_bytes(data[i:i + 2], "little")
        ce, why = col.of(lid, mid)
        new = pack(mid, ce)
        if new != old:
            data[i:i + 2] = new.to_bytes(2, "little")
            changed.append((mx, my, old & 0x3FF, mid, ce, why))
    for mx, my, o, n, ce, why in changed:
        print(f"  ({mx:2},{my:2}) metatile {o:#05x} -> {n:#05x}  collision {ce[0]} elevation {ce[1]}  ({why})")
    for mx, my, ts in other:
        print(f"  ({mx:2},{my:2}) skipped: painted with {ts}, not this map's tilesets")
    print(f"{args.map}: {len(changed)} cells changed, {len(other)} skipped" + (" (dry run)" if args.dry_run else ""))
    if changed and not args.dry_run:
        path.write_bytes(bytes(data))


if __name__ == "__main__":
    main()
