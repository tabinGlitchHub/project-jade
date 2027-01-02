"""Project Jade (G3-p): the Secret Power bush (Fortree's 3x2 shrub) in the route tilesets that need it.

Fortree's shrub is three metatiles of leaves the player walks behind (over Fortree's tall grass) and a solid row with
the Secret Power spot in its middle, which opens to a hole. Its tiles use palette 2, the General tileset's tree palette,
so they copy into any secondary tileset (the hole's one tile in Fortree's palette 9 is recoloured into palette 2).

Each target tileset gets eight metatiles: LEAF_L/M/R (the leaves over General's plain grass), ROW_L/M/R (the solid row;
the middle is a plain wall, not a secret base spot: no base can be made in it), OPEN (the hole, MB_NON_ANIMATED_DOOR,
a warp when walked into; arriving on it, the player steps out south) and EXIT (the same hole as MB_SOUTH_ARROW_WARP: a
grove's way back on its bottom edge, where the player arrives standing and leaves by pressing down). Fortree keeps its tiles and only gets the seven metatiles.

Writes include/constants/jade_bush_metatiles.h (METATILE_<Tileset>_JadeBush_<Part>) for scripts and src/jade_bush.c.
Re-runnable: alloc.json remembers the tile slots and metatile ids taken, and a new run writes over them.
Run: python -I jade/art/drafts/bush/export_bush.py
"""
import json
import struct
from pathlib import Path

from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
TS = ROOT / "data" / "tilesets"
ALLOC = HERE / "alloc.json"
HEADER = ROOT / "include" / "constants" / "jade_bush_metatiles.h"
GRAPHICS_H = ROOT / "src" / "data" / "tilesets" / "graphics.h"

MB_NON_ANIMATED_DOOR = 0x60
MB_SOUTH_ARROW_WARP = 0x65
LAYER_NORMAL, LAYER_COVERED = 0, 1

# Fortree's metatiles (vanilla): the leaf row over tall grass, the solid row, the opened middle.
SRC = {"LEAF_L": 0x281, "LEAF_M": 0x282, "LEAF_R": 0x283, "ROW_L": 0x270, "ROW_M": 0x271, "ROW_R": 0x272, "OPEN": 0x278, "EXIT": 0x278}
PARTS = list(SRC)
GRASS = [(2, 0), (3, 0), (3, 0), (2, 0)]   # General's plain grass (metatile 1's bottom layer), palette 2
HOLE_TILE = 612                            # Fortree palette 9 -> palette 2, by nearest colour
HOLE_COLOURS = {2: 2, 3: 3, 4: 4, 8: 8, 14: 2}

# name, tileset symbol, folder, tiles loaded (graphics.h -num_tiles, None = the whole png)
TARGETS = [
    ("Mauville", "gTileset_Mauville", "mauville"),
    ("Fallarbor", "gTileset_Fallarbor", "fallarbor"),
    ("Lilycove", "gTileset_Lilycove", "lilycove"),
    ("Fortree", "gTileset_Fortree", "fortree"),
]


def words(folder, mid):
    mt = (TS / "secondary" / folder / "metatiles.bin").read_bytes()
    return list(struct.unpack_from("<8H", mt, (mid - 0x200) * 16))


def entry(tile, hflip, vflip, pal):
    return tile | hflip << 10 | vflip << 11 | pal << 12


def num_tiles(folder):
    """Tiles the game loads: graphics.h's -num_tiles for the folder's tiles.png, else the whole png."""
    for line in GRAPHICS_H.read_text().splitlines():
        if f"secondary/{folder}/tiles.png" in line:
            if "-num_tiles" in line:
                return int(line.split("-num_tiles")[1].split()[0])
    return None


def map_usage(symbol):
    """Metatile ids on every layout (and border) that uses the tileset."""
    used = set()
    for lay in json.loads((ROOT / "data" / "layouts" / "layouts.json").read_text())["layouts"]:
        if lay.get("secondary_tileset") != symbol:
            continue
        for key in ("blockdata_filepath", "border_filepath"):
            b = (ROOT / lay[key]).read_bytes()
            used |= {v & 0x3FF for v in struct.unpack(f"<{len(b) // 2}H", b)}
    return used


def labelled(name):
    text = (ROOT / "include" / "constants" / "metatile_labels.h").read_text()
    return {int(line.split()[2], 16) for line in text.splitlines() if line.startswith(f"#define METATILE_{name}_")}


def main():
    fortree = TS / "secondary" / "fortree"
    fimg = Image.open(fortree / "tiles.png")
    fpx, fcols = fimg.load(), fimg.width // 8

    def fortree_tile(t):
        s = t - 512
        return [fpx[(s % fcols) * 8 + i % 8, (s // fcols) * 8 + i // 8] for i in range(64)]

    src = {p: words("fortree", m) for p, m in SRC.items()}
    for p in ("LEAF_L", "LEAF_M", "LEAF_R"):   # the leaves over plain grass, not tall grass
        src[p][:4] = [entry(t, h, 0, 2) for t, h in GRASS]
    needed = sorted({e & 0x3FF for w in src.values() for e in w if (e & 0x3FF) >= 512})

    alloc = json.loads(ALLOC.read_text()) if ALLOC.exists() else {}
    new_alloc, header = {}, []
    for name, symbol, folder in TARGETS:
        d = TS / "secondary" / folder
        mine = alloc.get(name, {"tiles": {}, "metatiles": {}})
        mt = bytearray((d / "metatiles.bin").read_bytes())
        attrs = bytearray((d / "metatile_attributes.bin").read_bytes())
        ours_mt = set(mine["metatiles"].values())

        if name == "Fortree":
            remap = {t: t for t in needed}
        else:
            img = Image.open(d / "tiles.png")
            assert img.mode == "P"
            px, cols = img.load(), img.width // 8
            loaded = num_tiles(folder) or cols * (img.height // 8)
            referenced = set()
            for i in range(len(mt) // 16):
                if 0x200 + i in ours_mt:
                    continue
                for e in struct.unpack_from("<8H", mt, i * 16):
                    if (e & 0x3FF) >= 512:
                        referenced.add((e & 0x3FF) - 512)

            def blank(s):
                return all(px[(s % cols) * 8 + i % 8, (s // cols) * 8 + i // 8] == 0 for i in range(64))

            kept = [int(s) for s in mine["tiles"].values()]
            free = kept + [s for s in range(1, loaded) if s not in referenced and s not in kept and blank(s)]
            if len(free) < len(needed):   # then tiles no metatile uses (dead art)
                free += [s for s in range(1, loaded) if s not in referenced and s not in free]
            if len(free) < len(needed):
                raise SystemExit(f"{name}: {len(needed)} tiles needed, {len(free)} free")
            remap = {}
            for t, slot in zip(needed, free):
                pix = fortree_tile(t)
                if t == HOLE_TILE:
                    pix = [HOLE_COLOURS.get(c, c) for c in pix]
                x0, y0 = (slot % cols) * 8, (slot // cols) * 8
                for i, c in enumerate(pix):
                    px[x0 + i % 8, y0 + i // 8] = c
                remap[t] = 512 + slot
            for s in kept:
                if s + 512 not in remap.values():
                    x0, y0 = (s % cols) * 8, (s // cols) * 8
                    for i in range(64):
                        px[x0 + i % 8, y0 + i // 8] = 0
            img.save(d / "tiles.png")

        # Metatiles: the ids from alloc.json, else blank ones no map uses and no label names, else appended.
        used, labels = map_usage(symbol), labelled(name)
        spare = [0x200 + i for i in range(1, len(mt) // 16)
                 if 0x200 + i not in used and 0x200 + i not in labels and 0x200 + i not in ours_mt
]
        spare.sort(key=lambda m: (bool(any(struct.unpack_from("<8H", mt, (m - 0x200) * 16))), -m), reverse=True)
        ids = {}
        for part in PARTS:
            mid = mine["metatiles"].get(part)
            if mid is None:
                if len(mt) // 16 < 512:
                    mid = 0x200 + len(mt) // 16
                    mt += b"\0" * 16
                    attrs += b"\0" * 2
                elif spare:
                    mid = spare.pop()
                else:
                    raise SystemExit(f"{name}: no metatile free")
            ids[part] = mid
            w = []
            for e in src[part]:
                t = e & 0x3FF
                if t >= 512:
                    e = (e & ~0x3FF) | remap[t]
                    if t == HOLE_TILE and name != "Fortree":
                        e = (e & 0x0FFF) | 2 << 12
                w.append(e)
            struct.pack_into("<8H", mt, (mid - 0x200) * 16, *w)
            if part.startswith("LEAF"):
                attr = LAYER_NORMAL << 12   # the leaves are drawn over the player
            elif part == "OPEN":
                attr = LAYER_COVERED << 12 | MB_NON_ANIMATED_DOOR
            elif part == "EXIT":
                attr = LAYER_COVERED << 12 | MB_SOUTH_ARROW_WARP
            else:
                attr = LAYER_COVERED << 12
            struct.pack_into("<H", attrs, (mid - 0x200) * 2, attr)
            header.append(f"#define METATILE_{name}_JadeBush_{part.title().replace('_', '')} {mid:#05x}")
        (d / "metatiles.bin").write_bytes(bytes(mt))
        (d / "metatile_attributes.bin").write_bytes(bytes(attrs))
        new_alloc[name] = {"tiles": {str(t): remap[t] - 512 for t in needed} if name != "Fortree" else {},
                           "metatiles": ids}
        print(name, {p: hex(v) for p, v in ids.items()})

    ALLOC.write_text(json.dumps(new_alloc, indent=1) + "\n", newline="\n")
    HEADER.write_text(
        "#ifndef GUARD_CONSTANTS_JADE_BUSH_METATILES_H\n#define GUARD_CONSTANTS_JADE_BUSH_METATILES_H\n\n"
        "// Project Jade (G3-p): the Secret Power bushes' metatiles, written by jade/art/drafts/bush/export_bush.py.\n"
        "// Don't edit: re-run the script.\n\n" + "\n".join(header) + "\n\n#endif // GUARD_CONSTANTS_JADE_BUSH_METATILES_H\n",
        newline="\n")


if __name__ == "__main__":
    main()
