"""The Theta-Deoxys battle's background (Theta chapter T7, art A13): BATTLE_ENVIRONMENT_SPACE.

Reads jade/art/drafts/space/battle_space_bg.png (240x160, from battle_bg.py: palette p colour c at index 16p+c,
c never 0, one palette per 8x8 tile) and writes graphics/battle_environment/jade_space/ in the expansion's formats:
  tiles.png      the distinct tiles (deduplicated with flips), 16 tiles a row, 4-bit, colour numbers only
  map.bin        64x32 entries (BG3, screen size 1), palettes 2-4 (the battle loads 3 palettes at BG palette 2);
                 columns 30-63 repeat the picture, rows below the picture are blank
  palette.pal    the 3 palettes, JASC (CRLF)
  anim_tiles.png, anim_map.bin   an empty entry layer (nothing slides in over space)
From the repo root: py -I jade/tools/theta_battle_bg.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / "jade/art/drafts/space/battle_space_bg.png"
OUT = ROOT / "graphics/battle_environment/jade_space"
FIRST_PAL = 2
MAX_TILES = 512            # BG3's char block 2


def grey16():
    return [v for i in range(16) for v in (i * 17, i * 17, i * 17)]


def write_tiles(path, tiles):
    rows = -(-len(tiles) // 16)
    a = np.zeros((rows * 8, 128), np.uint8)
    for i, t in enumerate(tiles):
        a[(i // 16) * 8:(i // 16) * 8 + 8, (i % 16) * 8:(i % 16) * 8 + 8] = t
    im = Image.fromarray(a, "P")
    im.putpalette(grey16())
    im.save(path, bits=4)


def main():
    im = Image.open(SRC)
    a = np.array(im)
    h, w = a.shape
    assert (w, h) == (240, 160), (w, h)
    pal = im.getpalette()
    tiles, lookup = [np.zeros((8, 8), np.uint8)], {np.zeros((8, 8), np.uint8).tobytes(): 0}
    picture = np.zeros((h // 8, w // 8), np.uint16)
    for ty in range(h // 8):
        for tx in range(w // 8):
            blk = a[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]
            p = set((blk // 16).flatten().tolist())
            assert len(p) == 1, (tx, ty, p)
            t = blk % 16
            hit = None
            for flip, v in ((0, t), (0x400, t[:, ::-1]), (0x800, t[::-1]), (0xC00, t[::-1, ::-1])):
                if v.tobytes() in lookup:
                    hit = lookup[v.tobytes()] | flip
                    break
            if hit is None:
                hit = lookup[t.tobytes()] = len(tiles)
                tiles.append(t)
            picture[ty, tx] = hit | ((FIRST_PAL + p.pop()) << 12)
    assert len(tiles) <= MAX_TILES, len(tiles)
    m = np.zeros((32, 64), np.uint16)
    for y in range(h // 8):
        for x in range(64):
            m[y, x] = picture[y, x % (w // 8)]
    # screen size 1: two 32x32 screen blocks side by side
    out = np.concatenate([m[:, :32].flatten(), m[:, 32:].flatten()]).astype("<u2")
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "map.bin").write_bytes(out.tobytes())
    write_tiles(OUT / "tiles.png", tiles)
    lines = ["JASC-PAL", "0100", "48"] + [f"{pal[i * 3]} {pal[i * 3 + 1]} {pal[i * 3 + 2]}" for i in range(48)]
    (OUT / "palette.pal").write_bytes(("\r\n".join(lines) + "\r\n").encode())
    write_tiles(OUT / "anim_tiles.png", [np.zeros((8, 8), np.uint8)])
    (OUT / "anim_map.bin").write_bytes(bytes(2048))
    print(f"{OUT}: {len(tiles)} tiles")


if __name__ == "__main__":
    sys.exit(main())
