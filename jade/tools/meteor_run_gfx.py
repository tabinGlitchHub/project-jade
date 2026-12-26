"""The meteor run's graphics and wave table (Theta chapter T5b, src/jade_meteor_run.c), from the space art drafts.

Reads jade/art/drafts/space/ (space_bg.png, ride_back_96.png, meteors_16/32/64.png, great_meteor.png) and writes:
  graphics/jade_meteor_run/backdrop_tiles.bin   4bpp tiles of the cutscene backdrop (deduplicated, with flips)
  graphics/jade_meteor_run/backdrop_map.bin     32x20 u16 BG map entries (palette 0)
  graphics/jade_meteor_run/backdrop.gbapal.bin  16 colours
  graphics/jade_meteor_run/ride.bin             the 96-tall ride, plain then Dragon Rush, each on an 80x96 canvas cut
                                                into 64x64 + 64x32 + three 16x32 OAM pieces (120 tiles a frame)
  graphics/jade_meteor_run/ride.gbapal.bin
  graphics/jade_meteor_run/meteors_64.bin, meteors_32.bin, meteors_16.bin, meteors.gbapal.bin
  graphics/jade_meteor_run/great.bin, great.gbapal.bin
  graphics/jade_meteor_run/gold.gbapal.bin      the rock palette tinted gold (the 1% gold meteor, user 2026-12-25)
  src/data/jade_meteor_run.h                    rock counts and hit radii, and the wave table
The wave table is made from a fixed seed, so the run plays the same every time. From the repo root:
py -I jade/tools/meteor_run_gfx.py
"""
import random
import sys
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
ART = ROOT / "jade/art/drafts/space"
OUT = ROOT / "graphics/jade_meteor_run"
HEADER = ROOT / "src/data/jade_meteor_run.h"

RIDE_H, RIDE_PLAIN_W, RIDE_W = 96, 48, 80
BIG_ROCKS = (9, 5, 12, 6, 7, 10)          # the six biggest 64s, leaving out 11 (the great meteor's source)

# Wave table (travel units: one a frame in normal flight, two in Dragon Rush). Keep in step with jade_meteor_run.c.
RUN_LENGTH = 7200                          # 120 s without boosts or hits (was 70 s; user, 2026-12-26: "it all seemed to go by quick")
APPROACH = 420                             # the last 7 s: no more rocks, the great meteor comes into view
SEED = 0x7A5B


def gba_pal(im):
    p = im.getpalette()[:48]
    out = []
    for i in range(16):
        r, g, b = p[i * 3:i * 3 + 3]
        out.append((r >> 3) | (g >> 3) << 5 | (b >> 3) << 10)
    return np.array(out, dtype="<u2").tobytes()


def tile_bytes(t):
    """8x8 array of 4-bit indices -> 32 bytes of GBA 4bpp."""
    t = t.astype(np.uint8)
    return (t[:, 0::2] | (t[:, 1::2] << 4)).tobytes()


def tiles_of(a, w, h):
    """The w x h pixel block a cut into 8x8 tiles, row-major (OBJ 1D order)."""
    return b"".join(tile_bytes(a[y:y + 8, x:x + 8]) for y in range(0, h, 8) for x in range(0, w, 8))


def backdrop():
    im = Image.open(ART / "space_bg.png")
    a = np.array(im)
    seen, tiles, entries = {}, [], []
    for ty in range(20):
        for tx in range(30):
            t = a[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]
            for flip, v in ((0, t), (1, t[:, ::-1]), (2, t[::-1, :]), (3, t[::-1, ::-1])):
                k = v.tobytes()
                if k in seen:
                    entries.append(seen[k] | flip << 10)
                    break
            else:
                seen[t.tobytes()] = len(tiles)
                entries.append(len(tiles))
                tiles.append(tile_bytes(t))
    rows = []
    for ty in range(20):
        rows += entries[ty * 30:ty * 30 + 30] + [0, 0]
    (OUT / "backdrop_tiles.bin").write_bytes(b"".join(tiles))
    (OUT / "backdrop_map.bin").write_bytes(np.array(rows, dtype="<u2").tobytes())
    (OUT / "backdrop.gbapal.bin").write_bytes(gba_pal(im))
    return len(tiles)


def ride():
    im = Image.open(ART / "ride_back_96.png")
    a = np.array(im)
    assert a.shape == (RIDE_H, RIDE_PLAIN_W + RIDE_W), a.shape
    frames = []
    for x0, w in ((0, RIDE_PLAIN_W), (RIDE_PLAIN_W, RIDE_W)):
        c = np.zeros((RIDE_H, RIDE_W), np.uint8)
        off = (RIDE_W - w) // 2
        c[:, off:off + w] = a[:, x0:x0 + w]
        frames.append(tiles_of(c[0:64, 0:64], 64, 64) + tiles_of(c[64:96, 0:64], 64, 32)
                      + b"".join(tiles_of(c[y:y + 32, 64:80], 16, 32) for y in (0, 32, 64)))
    (OUT / "ride.bin").write_bytes(b"".join(frames))
    (OUT / "ride.gbapal.bin").write_bytes(gba_pal(im))


def radius(block):
    """Hit radius: a little inside the rock's own extent, so grazes don't count."""
    ys, xs = np.nonzero(block)
    if not len(xs):
        return 0
    return int(round(0.4 * ((xs.max() - xs.min() + 1) + (ys.max() - ys.min() + 1)) / 2))


def meteors():
    out = {}
    pal = None
    for size, pick in ((64, BIG_ROCKS), (32, None), (16, None)):
        im = Image.open(ART / f"meteors_{size}.png")
        a = np.array(im)
        n = a.shape[1] // size
        pick = pick or tuple(range(n))
        blocks = [a[:, i * size:(i + 1) * size] for i in pick]
        (OUT / f"meteors_{size}.bin").write_bytes(b"".join(tiles_of(b, size, size) for b in blocks))
        out[size] = [radius(b) for b in blocks]
        p = gba_pal(im)
        assert pal is None or p == pal, "the meteor sheets must share one palette"
        pal = p
    (OUT / "meteors.gbapal.bin").write_bytes(pal)
    (OUT / "gold.gbapal.bin").write_bytes(gold_palette(pal))
    im = Image.open(ART / "great_meteor.png")
    (OUT / "great.bin").write_bytes(tiles_of(np.array(im), 64, 64))
    (OUT / "great.gbapal.bin").write_bytes(gba_pal(im))
    return out


def gold_palette(rock_pal):
    """The rock palette recoloured along a gold ramp by brightness: the gold meteor uses the medium rocks' tiles."""
    vals = np.frombuffer(rock_pal, dtype="<u2")
    lum = [((v & 31) * 3 + ((v >> 5) & 31) * 6 + ((v >> 10) & 31)) / 10 for v in vals]
    lo, hi = min(lum[1:]), max(lum[1:])
    ramp = ((7, 4, 1), (18, 12, 2), (27, 20, 4), (31, 28, 12), (31, 31, 24))
    out = [vals[0]]
    for l in lum[1:]:
        t = (l - lo) / (hi - lo) * (len(ramp) - 1)
        i = min(int(t), len(ramp) - 2)
        f = t - i
        r, g, b = (round(ramp[i][k] + (ramp[i + 1][k] - ramp[i][k]) * f) for k in range(3))
        out.append(r | g << 5 | b << 10)
    return np.array(out, dtype="<u2").tobytes()


def waves(radii):
    """(at, x, size, frame, vx, vy): rocks fall in from above the screen. Sparse at first, denser and bigger later;
    now and then a wall of three with a gap to fly through. vx and vy are in 1/16 px a frame (vy is added to the
    scroll speed)."""
    rng = random.Random(SEED)
    out, at = [], 90
    while at < RUN_LENGTH - APPROACH:
        t = at / (RUN_LENGTH - APPROACH)                    # 0 -> 1 through the run
        gap = int(80 - 44 * t) + rng.randint(-10, 10)
        if t > 0.25 and rng.random() < 0.12:
            hole = rng.randint(1, 4)                         # a wall: lanes of 48 px, one left open
            for lane in range(5):
                if lane != hole and abs(lane - hole) != 0 and rng.random() < 0.8:
                    size = 32 if rng.random() < 0.7 else 16
                    out.append((at, 24 + lane * 48, size, rng.randrange(len(radii[size])), 0, 10))
            at += gap + 30
            continue
        r = rng.random()
        big = 0.10 + 0.25 * t
        size = 64 if r < big else 32 if r < big + 0.45 else 16
        x = rng.randint(16, 224)
        vx = rng.choice((0, 0, 0, -3, 3, -6, 6))
        vy = rng.randint(4, 14) + (0 if size == 64 else 6)
        out.append((at, x, size, rng.randrange(len(radii[size])), vx, vy))
        at += gap
    return out


def header(radii, wave_list, ntiles):
    L = ["// Generated by jade/tools/meteor_run_gfx.py from jade/art/drafts/space/. Don't hand-edit.",
         "// The meteor run (Theta chapter T5b, src/jade_meteor_run.c).", "",
         f"#define METEOR_RUN_LENGTH {RUN_LENGTH}",
         f"#define METEOR_RUN_APPROACH {APPROACH}",
         f"#define METEOR_RUN_BACKDROP_TILES {ntiles}",
         f"#define METEOR_RUN_NUM_64 {len(radii[64])}",
         f"#define METEOR_RUN_NUM_32 {len(radii[32])}",
         f"#define METEOR_RUN_NUM_16 {len(radii[16])}", ""]
    for size in (64, 32, 16):
        L.append(f"static const u8 sRockRadius{size}[] = {{{', '.join(map(str, radii[size]))}}};")
    L += ["", "static const struct MeteorRunWave sMeteorRunWaves[] =", "{"]
    for at, x, size, frame, vx, vy in wave_list:
        L.append(f"    {{{at:5}, {x:4}, {size:2}, {frame:2}, {vx:3}, {vy:3}}},")
    L += ["};", ""]
    HEADER.write_text("\n".join(L), encoding="utf-8", newline="\n")


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    ntiles = backdrop()
    assert ntiles <= 1024 - 64, ntiles
    ride()
    radii = meteors()
    wl = waves(radii)
    header(radii, wl, ntiles)
    print(f"backdrop {ntiles} tiles, {len(wl)} rocks; radii {radii}")


if __name__ == "__main__":
    sys.exit(main())
