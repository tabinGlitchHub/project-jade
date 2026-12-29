"""The rustling cloud on the soaring screen (G13-i): graphics/jade_soar/cloud.png, three 32x16 frames stacked
(the sprite's tiles in 1D order). Drawn from overlapping puffs, lit from the top left; frames 1 and 2 push the
puffs about and throw off a wisp, so the cloud looks like it shakes, like rustling grass.
usage: python jade/tools/soar_cloud_gfx.py [--preview out.png]"""
import sys
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "graphics" / "jade_soar" / "cloud.png"
# 0 transparent, 1 white, 2 light, 3 mid, 4 shade, 5 outline
PAL = [(0, 0, 0), (255, 255, 255), (230, 238, 248), (198, 214, 234), (160, 180, 212), (112, 130, 172)]
W, H = 32, 16

FRAMES = [
    # (cx, cy, r) puffs, wisps (x, y)
    ([(9, 10, 5.2), (15, 7, 6.2), (22, 9, 5.4), (12, 11, 4.6), (19, 11, 4.8), (26, 11, 3.4), (5, 12, 3.0)], []),
    ([(8, 9, 5.2), (16, 6, 6.2), (23, 10, 5.4), (12, 11, 4.6), (19, 11, 4.8), (27, 12, 3.2), (5, 11, 3.0)], [(2, 6), (29, 5)]),
    ([(10, 10, 5.2), (15, 7, 6.0), (21, 8, 5.6), (12, 11, 4.6), (20, 11, 4.8), (26, 10, 3.6), (4, 12, 3.0)], [(1, 9), (30, 8), (16, 0)]),
]


def frame(puffs, wisps):
    inside = [[any((x - cx) ** 2 + (y - cy) ** 2 <= r * r for cx, cy, r in puffs) for x in range(W)] for y in range(H)]
    px = [[0] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            if not inside[y][x]:
                continue
            edge = any(not (0 <= x + dx < W and 0 <= y + dy < H and inside[y + dy][x + dx])
                       for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))
            if edge:
                px[y][x] = 5 if y > 8 else 4
                continue
            # light from the top left: the nearest puff's own shading
            cx, cy, r = min(puffs, key=lambda p: ((x - p[0]) ** 2 + (y - p[1]) ** 2) / (p[2] * p[2]))
            d = ((x - cx + r * 0.35) ** 2 + (y - cy + r * 0.45) ** 2) ** 0.5 / r
            shade = 1 if d < 0.55 else 2 if d < 0.95 else 3
            if y >= 13:
                shade = max(shade, 3)
            if y >= 14:
                shade = 4
            px[y][x] = shade
    for x, y in wisps:
        for dx in (0, 1):
            if 0 <= x + dx < W and px[y][x + dx] == 0:
                px[y][x + dx] = 3
    return px


def main():
    img = Image.new("P", (W, H * len(FRAMES)))
    flat = [c for rgb in PAL for c in rgb] + [0] * (768 - 3 * len(PAL))
    img.putpalette(flat)
    for i, (p, w) in enumerate(FRAMES):
        f = frame(p, w)
        for y in range(H):
            for x in range(W):
                img.putpixel((x, i * H + y), f[y][x])
    img.save(OUT, transparency=0)
    print("wrote", OUT.relative_to(ROOT))
    if "--preview" in sys.argv:
        out = Path(sys.argv[sys.argv.index("--preview") + 1])
        bg = Image.new("RGB", (W * len(FRAMES) + 8 * len(FRAMES), H + 8), (96, 150, 96))
        rgb = img.convert("RGBA")
        for i in range(len(FRAMES)):
            bg.paste(rgb.crop((0, i * H, W, (i + 1) * H)), (4 + i * (W + 8), 4), rgb.crop((0, i * H, W, (i + 1) * H)))
        bg.resize((bg.width * 8, bg.height * 8), Image.NEAREST).save(out)


if __name__ == "__main__":
    main()
