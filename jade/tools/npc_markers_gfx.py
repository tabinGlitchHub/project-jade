#!/usr/bin/env python3
"""Project Jade (user 2026-12-31): draws the speech bubbles over quest and gift givers (src/jade_npc_markers.c).

Writes graphics/jade/npc_markers/bubbles.png: 16x32, 4-bit indexed, two 16x16 frames: a yellow bubble with a "!"
(a quest to take) and a yellow bubble with a Poké Ball (a gift to collect). No third-party modules.

    python jade/tools/npc_markers_gfx.py
"""
import struct
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "graphics" / "jade" / "npc_markers" / "bubbles.png"

PALETTE = [
    (0, 0, 0),        # . transparent (ignored by the hardware)
    (56, 40, 16),     # O outline, dark brown
    (248, 208, 48),   # Y yellow fill
    (255, 240, 152),  # H highlight
    (208, 152, 24),   # S shade
    (232, 56, 40),    # R ball red
    (248, 248, 248),  # W white
    (24, 24, 32),     # K ink
] + [(0, 0, 0)] * 8
KEYS = ".OYHSRWK"

BUBBLE = [
    "..OOOOOOOOOOOO..",
    ".OHHHHHHHHHHHHO.",
    "OHYYYYYYYYYYYYYO",
    "OYYYYYYYYYYYYYYO",
    "OYYYYYYYYYYYYYYO",
    "OYYYYYYYYYYYYYYO",
    "OYYYYYYYYYYYYYYO",
    "OYYYYYYYYYYYYYYO",
    "OYYYYYYYYYYYYYYO",
    "OYYYYYYYYYYYYYSO",
    ".OSSSSSSSSSSSSO.",
    "..OOOOSSOOOOOO..",
    ".....OSO........",
    ".....OO.........",
    "................",
    "................",
]

# drawn over the bubble from (x, y)
EXCLAIM = (7, 2, [
    "KK",
    "KK",
    "KK",
    "KK",
    "KK",
    "..",
    "KK",
])
BALL = (4, 2, [
    "..KKKK..",
    ".KRRRRK.",
    "KRWRRRRK",
    "KKKWWKKK",
    "KWWWWWWK",
    ".KWWWWK.",
    "..KKKK..",
])


def frame(overlay):
    rows = [list(r) for r in BUBBLE]
    x0, y0, art = overlay
    for dy, line in enumerate(art):
        for dx, c in enumerate(line):
            if c != ".":
                rows[y0 + dy][x0 + dx] = c
    return ["".join(r) for r in rows]


def write_png(path, rows):
    h, w = len(rows), len(rows[0])
    raw = b""
    for r in rows:
        idx = [KEYS.index(c) for c in r]
        raw += b"\x00" + bytes((idx[i] << 4) | idx[i + 1] for i in range(0, w, 2))

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xFFFFFFFF)

    png = b"\x89PNG\r\n\x1a\n"
    png += chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 4, 3, 0, 0, 0))
    png += chunk(b"PLTE", b"".join(bytes(c) for c in PALETTE))
    png += chunk(b"IDAT", zlib.compress(raw, 9))
    png += chunk(b"IEND", b"")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(png)


def main():
    rows = frame(EXCLAIM) + frame(BALL)
    write_png(OUT, rows)
    print(OUT.relative_to(ROOT))
    for r in rows:
        print("  " + r)


if __name__ == "__main__":
    main()
