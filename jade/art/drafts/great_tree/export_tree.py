"""Project Jade (G19-b): put the Thousand-Year Tree (make_tree.py) into the Fortree tileset and Route 120.

The crown's cells (6-10, 72-74) keep their original bottom layer and get the crown in their top layer (drawn over the
people behind the tree); the trunk's cells (7-9, 75-76) are flattened into the bottom layer (the player walks in front of
them). The bush cell (8,76) is MB_NON_ANIMATED_DOOR, passable, the warp into the tree. Every new tile uses palette 2, the
General tileset's tree palette, so the seasons recolour the tree with the forest.

Re-runnable: alloc.json remembers the tile slots and metatile ids taken, and a new run writes over them.
Run: python -I jade/art/drafts/great_tree/export_tree.py
"""
import json
import struct
import sys
from pathlib import Path

from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT / "jade" / "tools"))
import make_tree  # noqa: E402
import mapview  # noqa: E402

FORTREE = ROOT / "data" / "tilesets" / "secondary" / "fortree"
MAP_BIN = ROOT / "data" / "layouts" / "Route120" / "map.bin"
MAP_W = 40
ALLOC = HERE / "alloc.json"

# Route 120's metatiles at the tree's cells before G19-b (vanilla).
ORIGINAL = {
    (6, 72): 0x0CE, (7, 72): 0x0CE, (8, 72): 0x0CE, (9, 72): 0x242, (10, 72): 0x001,
    (6, 73): 0x0C7, (7, 73): 0x0C7, (8, 73): 0x0C7, (9, 73): 0x00F, (10, 73): 0x001,
    (6, 74): 0x0C7, (7, 74): 0x0C7, (8, 74): 0x0C7, (9, 74): 0x017, (10, 74): 0x001,
    (7, 75): 0x0C7, (8, 75): 0x017, (9, 75): 0x001,
    (7, 76): 0x017, (8, 76): 0x001, (9, 76): 0x001,
}
CROWN_ROWS = (72, 73, 74)
BUSH = make_tree.BUSH_CELL
MB_NON_ANIMATED_DOOR = mapview.behaviors().index("MB_NON_ANIMATED_DOOR")


def layer_pixels(layout, entries):
    """A layer's 4 tile entries as 16x16 (palette, index) or None for index 0."""
    out = [[None] * 16 for _ in range(16)]
    for k, e in enumerate(entries):
        t, hf, vf, p = e & 0x3FF, (e >> 10) & 1, (e >> 11) & 1, e >> 12
        px = layout.tile(t)
        for y in range(8):
            for x in range(8):
                c = px[y * 8 + x]
                if c:
                    out[(k // 2) * 8 + (7 - y if vf else y)][(k % 2) * 8 + (7 - x if hf else x)] = (p, c)
    return out


def tiles_of(grid):
    """16x16 palette-2 indices (0 = transparent) -> 4 tiles of 64 indices, in metatile order."""
    return [tuple(grid[ty * 8 + y][tx * 8 + x] for y in range(8) for x in range(8)) for ty in (0, 1) for tx in (0, 1)]


def main():
    layout = mapview.Layout("MAP_ROUTE120")
    cv, bush = make_tree.compose()

    cells = {}
    for (cx, cy) in make_tree.CELLS:
        orig = layout.metatile(ORIGINAL[(cx, cy)])[0]
        bottom, top = layer_pixels(layout, orig[:4]), layer_pixels(layout, orig[4:])
        grid = [[0] * 16 for _ in range(16)]
        for y in range(16):
            for x in range(16):
                pic = cv[(cy - 72) * 16 + y][(cx - 6) * 16 + x]
                if (cx, cy) == BUSH and bush[y][x] is not None:
                    pic = bush[y][x]
                if cy in CROWN_ROWS:
                    below = top[y][x]
                    if below and below[0] != 2:
                        raise SystemExit(f"cell {cx},{cy}: top layer not in palette 2")
                    grid[y][x] = pic if pic is not None else (below[1] if below else 0)
                else:
                    under = top[y][x] or bottom[y][x]
                    if under and under[0] != 2:
                        raise SystemExit(f"cell {cx},{cy}: not palette 2")
                    grid[y][x] = pic if pic is not None else (under[1] if under else 0)
        cells[(cx, cy)] = (orig, tiles_of(grid))

    # Tile slots: blank and unreferenced in Fortree's tiles.png, remembered in alloc.json.
    img = Image.open(FORTREE / "tiles.png")
    assert img.mode == "P"
    px = img.load()
    cols = img.width // 8
    count = 493  # src/data/tilesets/graphics.h loads only "-num_tiles 493" of Fortree's tiles
    mt = bytearray((FORTREE / "metatiles.bin").read_bytes())
    attrs = bytearray((FORTREE / "metatile_attributes.bin").read_bytes())
    alloc = json.loads(ALLOC.read_text()) if ALLOC.exists() else {"tiles": [], "metatiles": {}}
    referenced = set()
    ours_mt = {int(v) for v in alloc["metatiles"].values()}
    for i in range(0, len(mt), 2):
        mid = 0x200 + i // 16
        if mid in ours_mt:
            continue
        t = struct.unpack_from("<H", mt, i)[0] & 0x3FF
        if t >= 512:
            referenced.add(t - 512)

    def blank(slot):
        x0, y0 = (slot % cols) * 8, (slot // cols) * 8
        return all(px[x0 + i, y0 + j] == 0 for i in range(8) for j in range(8))

    free = [s for s in alloc["tiles"]] + [s for s in range(1, count)
                                          if s not in referenced and s not in alloc["tiles"] and blank(s)]
    unique = {}
    for orig, tiles in cells.values():
        for tile in tiles:
            if any(tile) and tile not in unique:
                unique[tile] = None
    if len(unique) > len(free):
        raise SystemExit(f"{len(unique)} tiles needed, {len(free)} free")
    used_slots = []
    for tile, slot in zip(list(unique), free):
        unique[tile] = slot
        used_slots.append(slot)
        x0, y0 = (slot % cols) * 8, (slot // cols) * 8
        for i, c in enumerate(tile):
            px[x0 + i % 8, y0 + i // 8] = c
    for slot in alloc["tiles"]:
        if slot not in used_slots:  # a slot the tree no longer needs goes back to blank
            x0, y0 = (slot % cols) * 8, (slot // cols) * 8
            for i in range(64):
                px[x0 + i % 8, y0 + i // 8] = 0
    img.save(FORTREE / "tiles.png")

    def entry(tile):
        return 0 if not any(tile) else (2 << 12) | (512 + unique[tile])

    # Metatiles: reuse the ids from alloc.json, else append.
    blob_map = bytearray(MAP_BIN.read_bytes())
    new_alloc = {}
    for (cx, cy), (orig, tiles) in cells.items():
        key = f"{cx},{cy}"
        if cy in CROWN_ROWS:
            words = list(orig[:4]) + [entry(t) for t in tiles]
        else:
            words = [entry(t) for t in tiles] + [0, 0, 0, 0]
        mid = alloc["metatiles"].get(key)
        if mid is None:
            mid = 0x200 + len(mt) // 16
            mt += b"\0" * 16
            attrs += b"\0" * 2
        struct.pack_into("<8H", mt, (mid - 0x200) * 16, *words)
        behavior = MB_NON_ANIMATED_DOOR if (cx, cy) == BUSH else 0
        struct.pack_into("<H", attrs, (mid - 0x200) * 2, behavior)  # layer type 0 (normal)
        new_alloc[key] = mid
        collision, elevation = (0, 3) if (cx, cy) == BUSH else (1, 0)
        struct.pack_into("<H", blob_map, (cy * MAP_W + cx) * 2, mid | collision << 10 | elevation << 12)
    (FORTREE / "metatiles.bin").write_bytes(bytes(mt))
    (FORTREE / "metatile_attributes.bin").write_bytes(bytes(attrs))
    MAP_BIN.write_bytes(bytes(blob_map))
    ALLOC.write_text(json.dumps({"tiles": used_slots, "metatiles": new_alloc}, indent=1) + "\n", newline="\n")
    print(f"{len(unique)} tiles, {len(new_alloc)} metatiles ({min(new_alloc.values()):#x}-{max(new_alloc.values()):#x})")


if __name__ == "__main__":
    main()
