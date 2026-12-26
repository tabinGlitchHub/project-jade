"""The Theta chapter's space cutscene graphics (T6, draft B; src/jade_theta_space.c), from the art drafts.

Reads jade/art/drafts/space/ (mega_side_before_120.png, mega_side_after_120.png, mega_back_112.png, mega_dash1_136.png,
mega_dash2_136.png from mega_draft.py; great_meteor.png, meteors_16.png), Theta-Deoxys's battle picture, BG_COSMIC
(Dragon Ascent's battle background) and the battle's Mega Evolution sprites, and writes to graphics/jade_theta_space/:
  (tiles .bin, palettes .gbapal.bin: .4bpp and .gbapal are git-ignored build outputs)
  side_before, side_after, back                   each on a 128x128 canvas cut into four 64x64 OAM pieces (TL, TR,
                                                  BL, BR; 64 tiles each), with .gbapal
  deoxys                                         Theta-Deoxys's front picture, frame 0 (64x64)
  shards                                         the run's three 16x16 rocks in the great meteor's purples
  mega_stone, mega_symbol, mega_particles        the battle's Mega Evolution sprites, uncompressed
  cosmic_tiles, cosmic_map, cosmic                BG_COSMIC (32x32 map, palette PAL_COSMIC)
  dash_tiles, dash1_map, dash2_map, dash          the two Dragon Ascent frames on one tile set
                                                  (deduplicated with flips), 3 palettes each from PAL_DASH
and src/data/jade_theta_space.h (tile counts and the dash's size). From the repo root:
py -I jade/tools/theta_space_gfx.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
ART = ROOT / "jade/art/drafts/space"
OUT = ROOT / "graphics/jade_theta_space"
HEADER = ROOT / "src/data/jade_theta_space.h"
ANIM = ROOT / "graphics/battle_anims"

PAL_COSMIC = 1          # BG palettes; keep in step with jade_theta_space.c
PAL_DASH = 2            # frame 1: 2, 3, 4; frame 2: 5, 6, 7
CANVAS = 128


def gba_colors(rgb16):
    return np.array([(r >> 3) | (g >> 3) << 5 | (b >> 3) << 10 for r, g, b in rgb16], dtype="<u2").tobytes()


def pal_of(im, row=0):
    p = im.getpalette()[row * 48:row * 48 + 48]
    p += [0] * (48 - len(p))
    return [tuple(p[i * 3:i * 3 + 3]) for i in range(16)]


def tile_bytes(t):
    t = t.astype(np.uint8)
    return (t[:, 0::2] | (t[:, 1::2] << 4)).tobytes()


def tiles_of(a):
    h, w = a.shape
    return b"".join(tile_bytes(a[y:y + 8, x:x + 8]) for y in range(0, h, 8) for x in range(0, w, 8))


def write(name, data):
    # .4bpp and .gbapal are build outputs (git-ignored, made from PNGs), so these are .bin, as the meteor run's
    name = name.replace(".4bpp", ".bin").replace(".gbapal", ".gbapal.bin")
    (OUT / name).write_bytes(data)


def big(name, src):
    """A sprite on the 128x128 canvas (bottom-aligned, centred), as four 64x64 pieces."""
    im = Image.open(ART / src)
    a = np.array(im) % 16
    h, w = a.shape
    assert h <= CANVAS and w <= CANVAS, (src, a.shape)
    c = np.zeros((CANVAS, CANVAS), np.uint8)
    c[CANVAS - h:, (CANVAS - w) // 2:(CANVAS - w) // 2 + w] = a
    data = b"".join(tiles_of(c[y:y + 64, x:x + 64]) for y in (0, 64) for x in (0, 64))
    write(f"{name}.4bpp", data)
    write(f"{name}.gbapal", gba_colors(pal_of(im)))
    return (CANVAS - w) // 2, CANVAS - h, w, h


def plain(name, path, box=None):
    im = Image.open(path)
    a = np.array(im)
    if box:
        a = a[box[1]:box[3], box[0]:box[2]]
    write(f"{name}.4bpp", tiles_of(a % 16) if a.shape[1] > 8 and a.shape[0] % 8 == 0 else tiles_of(a % 16))
    write(f"{name}.gbapal", gba_colors(pal_of(im)))
    return a.shape


def frames16(name, path, gold_from=None):
    """A strip of 16x16 frames (vertical or horizontal) in OBJ order, one frame after another."""
    im = Image.open(path)
    a = np.array(im) % 16
    h, w = a.shape
    fr = [a[y:y + 16, x:x + 16] for y in range(0, h, 16) for x in range(0, w, 16)]
    write(f"{name}.4bpp", b"".join(tiles_of(f) for f in fr))
    return im, len(fr)


def shards():
    """The run's 16x16 rocks recoloured to the great meteor's purples by brightness."""
    rocks = Image.open(ART / "meteors_16.png")
    great = Image.open(ART / "great_meteor.png")
    rp, gp = pal_of(rocks), pal_of(great)
    lum = lambda c: 0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2]  # noqa: E731
    purple = [i for i in range(1, 16) if gp[i][2] > gp[i][0]]
    remap = [0] + [min(purple, key=lambda j: abs(lum(gp[j]) - lum(rp[i]))) for i in range(1, 16)]
    a = np.array(rocks)
    a = np.array(remap, np.uint8)[a]
    fr = [a[:, x:x + 16] for x in range(0, a.shape[1], 16)]
    write("shards.4bpp", b"".join(tiles_of(f) for f in fr))
    write("shards.gbapal", gba_colors(gp))
    return len(fr)


def cosmic():
    sheet = np.array(Image.open(ANIM / "backgrounds/cosmic.png"))
    tiles = [sheet[y:y + 8, x:x + 8] for y in range(0, sheet.shape[0], 8) for x in range(0, sheet.shape[1], 8)]
    write("cosmic_tiles.4bpp", b"".join(tile_bytes(t) for t in tiles))
    m = np.fromfile(ANIM / "backgrounds/cosmic.bin", dtype="<u2")
    m = (m & 0x0FFF) | (PAL_COSMIC << 12)
    write("cosmic_map.bin", m.astype("<u2").tobytes())
    write("cosmic.gbapal", gba_colors(pal_of(Image.open(ANIM / "backgrounds/cosmic.png"))))
    return len(tiles)


def dash():
    """Both dash frames on one deduplicated tile set; each map W x H tiles, palette per tile from PAL_DASH."""
    ims = [Image.open(ART / f"mega_dash{i}_136.png") for i in (1, 2)]
    shape = np.array(ims[0]).shape
    assert all(np.array(i).shape == shape for i in ims)
    h, w = shape
    th, tw = -(-h // 8), -(-w // 8)
    tileset, lookup, maps = [np.zeros((8, 8), np.uint8)], {}, []
    lookup[tileset[0].tobytes()] = (0, 0)
    for fi, im in enumerate(ims):
        a = np.zeros((th * 8, tw * 8), np.uint8)
        a[:h, :w] = np.array(im)
        m = []
        for ty in range(th):
            for tx in range(tw):
                blk = a[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]
                if not (blk % 16).any():
                    m.append(0)
                    continue
                pal = int(blk[blk % 16 != 0][0] // 16)
                t = blk % 16
                hit = None
                for flip, v in ((0, t), (0x400, t[:, ::-1]), (0x800, t[::-1]), (0xC00, t[::-1, ::-1])):
                    if v.tobytes() in lookup:
                        hit = lookup[v.tobytes()][0] | flip
                        break
                if hit is None:
                    lookup[t.tobytes()] = (len(tileset), 0)
                    hit = len(tileset)
                    tileset.append(t)
                m.append(hit | ((PAL_DASH + 3 * fi + pal) << 12))
        maps.append(np.array(m, dtype="<u2"))
    write("dash_tiles.4bpp", b"".join(tile_bytes(t) for t in tileset))
    for i, m in enumerate(maps):
        write(f"dash{i + 1}_map.bin", m.tobytes())
    write("dash.gbapal", b"".join(gba_colors(pal_of(im, r)) for im in ims for r in range(3)))
    return len(tileset), tw, th


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    pos = {n: big(n, src) for n, src in (("side_before", "mega_side_before_120.png"),
                                         ("side_after", "mega_side_after_120.png"), ("back", "mega_back_112.png"))}
    plain("deoxys", ROOT / "graphics/pokemon/deoxys/theta/anim_front.png", (0, 0, 64, 64))
    nshards = shards()
    plain("mega_stone", ANIM / "sprites/mega_stone.png")
    plain("mega_symbol", ANIM / "sprites/mega_symbol.png")
    im, nparts = frames16("mega_particles", ANIM / "sprites/mega_particles.png")
    write("mega_particles.gbapal", gba_colors(pal_of(im)))
    ncosmic = cosmic()
    ndash, dw, dh = dash()
    assert ndash <= 1024 - 0, ndash
    L = ["// Generated by jade/tools/theta_space_gfx.py. Don't edit.", "",
         f"#define SPACE_SHARD_FRAMES {nshards}", f"#define SPACE_PARTICLE_FRAMES {nparts}",
         f"#define SPACE_COSMIC_TILES {ncosmic}", f"#define SPACE_DASH_TILES {ndash}",
         f"#define SPACE_DASH_W {dw}      // tiles", f"#define SPACE_DASH_H {dh}"]
    for n, (x, y, w, h) in pos.items():
        L.append(f"#define SPACE_{n.upper()}_BOX {x}, {y}, {w}, {h}    // on the 128x128 canvas: x, y, w, h")
    HEADER.write_text("\n".join(L) + "\n", encoding="utf-8", newline="\n")
    print(f"dash {ndash} tiles ({dw}x{dh}), cosmic {ncosmic}, shards {nshards}, particles {nparts}; {HEADER}")


if __name__ == "__main__":
    sys.exit(main())
