"""The Mirage spots' islands on the soaring screen (G13-f): graphics/jade_soar/mirage.bin and mirage_palettes.bin.

One picture per type (cave, forest, island, mountain, as JADE_MIRAGE_*), spring to winter, each 128x128 pixels in four 64x64
sprites (top left, top right, bottom left, bottom right) with 16 colours: 0 see-through, 1 the dark rim, 2-15 the island.

They are drawn from the maps the way soar_seasons.sky_isle draws the floating island, at the ground maps' 4 pixels a metatile or
less when the island would not fit:
  island    MAP_MIRAGE_ISLAND, everything but the open sea (the shallows stay)
  forest    MAP_MIRAGE_FOREST and mountain MAP_MIRAGE_MOUNTAIN: closed in by trees and rock on every side, so an oval of the map
  cave      the cave is underground: the rock islet of Navel Rock's outside (its dock left out) stands for its way in

Run: python jade/tools/soar_mirage_gfx.py [--png DIR]
"""
from __future__ import annotations

import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mapview as mv          # noqa: E402
import soarmap as sm          # noqa: E402
from soar_seasons import SEASONS, Tables, season_pair   # noqa: E402

ROOT = mv.ROOT
OUT = ROOT / "graphics" / "jade_soar"
SIZE = 128
SEA = {"MB_OCEAN_WATER", "MB_DEEP_WATER"}
WHIRLPOOL = {0x150, 0x151, 0x158, 0x159}   # sea too: left out, so the rocks beside the island go with them


class Crop:
    """A layout, or a part of one, like mapview.Layout."""
    def __init__(self, layout_id: str, x0: int = 0, y0: int = 0, w: int | None = None, h: int | None = None):
        lay = mv.layouts()[layout_id]
        full_w = lay["width"]
        data = (ROOT / lay["blockdata_filepath"]).read_bytes()
        blocks = [int.from_bytes(data[i:i + 2], "little") for i in range(0, 2 * full_w * lay["height"], 2)]
        self.width, self.height = w or full_w, h or lay["height"]
        self.blocks = [blocks[(y0 + y) * full_w + x0 + x] for y in range(self.height) for x in range(self.width)]
        self.primary = mv.tileset(lay["primary_tileset"])
        self.secondary = mv.tileset(lay["secondary_tileset"])
        self.key = (lay["primary_tileset"], lay["secondary_tileset"])

    metatile = mv.Layout.metatile
    palette = mv.Layout.palette
    tile = mv.Layout.tile


def _layout_of(map_id: str) -> str:
    return mv.map_json(map_id)["layout"]


TYPES = [   # as JADE_MIRAGE_CAVE, _FOREST, _ISLAND, _MOUNTAIN
    ("cave", lambda: Crop("LAYOUT_NAVEL_ROCK_EXTERIOR", 0, 0, 21, 14), "land"),
    ("forest", lambda: Crop(_layout_of("MAP_MIRAGE_FOREST")), "oval"),
    ("island", lambda: Crop(_layout_of("MAP_MIRAGE_ISLAND")), "land"),
    ("mountain", lambda: Crop(_layout_of("MAP_MIRAGE_MOUNTAIN")), "oval"),
]


def body_of(lay: Crop, how: str) -> np.ndarray:
    """Which metatiles are the island."""
    W, H = lay.width, lay.height
    if how == "oval":
        yy, xx = np.mgrid[0:H, 0:W]
        return ((xx + .5 - W / 2) / (W / 2)) ** 2 + ((yy + .5 - H / 2) / (H / 2)) ** 2 <= 1
    beh = mv.behaviors()
    land = np.zeros((H, W), bool)
    for i, b in enumerate(lay.blocks):
        _mt, a = lay.metatile(b & 0x3FF)
        land[i // W, i % W] = beh[a & 0xFF] not in SEA and (b & 0x3FF) not in WHIRLPOOL
    parts, _ = sm._label(land)
    return parts == np.bincount(parts[parts > 0]).argmax()


def picture(make, how: str, season: str) -> tuple[np.ndarray, list]:
    lay = make()
    p = season_pair(sm.Pair(lay), lay.key, season, Tables())
    W, H = lay.width, lay.height
    body = body_of(lay, how)
    ys, xs = np.nonzero(body)
    x0, x1, y0, y1 = xs.min(), xs.max() + 1, ys.min(), ys.max() + 1
    big = np.concatenate([np.concatenate([p.metatile(lay.blocks[y * W + x] & 0x3FF) for x in range(x0, x1)], 1)
                          for y in range(y0, y1)])
    mask = np.kron(body[y0:y1, x0:x1], np.ones((16, 16))).astype(float)
    per = min(4.0, (SIZE - 4) / max(x1 - x0, y1 - y0))          # pixels a metatile
    w, h = max(1, round((x1 - x0) * per)), max(1, round((y1 - y0) * per))
    area = lambda a: np.asarray(Image.fromarray(a.astype(np.float32)).resize((w, h), Image.BOX))
    cover = area(mask)
    rgb = np.stack([area(big[..., c] * mask) for c in range(3)], -1) / np.maximum(cover, .01)[..., None]
    on_small = cover > .5
    on = np.zeros((SIZE, SIZE), bool)
    col = np.zeros((SIZE, SIZE, 3))
    ox, oy = (SIZE - w) // 2, (SIZE - h) // 2
    on[oy:oy + h, ox:ox + w], col[oy:oy + h, ox:ox + w] = on_small, rgb
    pad = np.pad(on, 1)
    rim = on & ~(pad[:-2, 1:-1] & pad[2:, 1:-1] & pad[1:-1, :-2] & pad[1:-1, 2:])
    im = Image.fromarray(np.clip((col - 128) * 1.12 + 128, 0, 255).astype(np.uint8)[on & ~rim][None])
    q = im.quantize(14, Image.Quantize.MAXCOVERAGE, kmeans=4, dither=Image.Dither.NONE)
    out = np.zeros((SIZE, SIZE), np.uint8)
    out[on & ~rim], out[rim] = np.asarray(q)[0] + 2, 1
    pal = q.getpalette()[:42]
    pal += [0] * (42 - len(pal))
    return out, [(0, 0, 0), (49, 41, 57)] + [tuple(pal[i:i + 3]) for i in range(0, 42, 3)]


def main() -> None:
    png = Path(sys.argv[sys.argv.index("--png") + 1]) if "--png" in sys.argv else None
    tiles, pals = bytearray(), bytearray()
    for name, make, how in TYPES:
        for s in SEASONS:
            a, pal = picture(make, how, s)
            for part in range(4):
                for tile in range(64):
                    y, x = (part >> 1) * 64 + (tile >> 3) * 8, (part & 1) * 64 + (tile & 7) * 8
                    t = a[y:y + 8, x:x + 8]
                    tiles += bytes((t[:, 0::2] | (t[:, 1::2] << 4)).reshape(-1))
            for r, g, b in pal:
                pals += (r >> 3 | (g >> 3) << 5 | (b >> 3) << 10).to_bytes(2, "little")
            if png:
                png.mkdir(parents=True, exist_ok=True)
                rgba = np.zeros((SIZE, SIZE, 4), np.uint8)
                for i, c in enumerate(pal):
                    rgba[a == i] = (*c, 0 if i == 0 else 255)
                Image.fromarray(rgba).save(png / f"{name}_{s}.png")
    (OUT / "mirage.bin").write_bytes(bytes(tiles))
    (OUT / "mirage_palettes.bin").write_bytes(bytes(pals))
    print(f"{len(TYPES)} islands x {len(SEASONS)} seasons -> {(OUT / 'mirage.bin').relative_to(ROOT)}")


if __name__ == "__main__":
    main()
