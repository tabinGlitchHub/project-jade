"""Move backgrounds under the shorter battle UI (user 2026-12-31: "give me the move backgrounds and I will use AI to
backfill it"). About 30 move-animation backgrounds (fadetobg) draw only rows 0-13 (the 112 px Emerald's old text box
left showing); rows 14-19 (y 112-160) now show under the Jade battle UI and are empty or stray tiles.

  pack   writes out/move_bg_kit/: one PNG per picture and tilemap (several moves share one with other palettes),
         256x160 (32x20 tiles; the screen shows the left 240), the part to fill in magenta, plus a x4 copy and a README;
         zipped as out/move_bg_kit.zip.
  fix RAW_DIR
         takes the filled pictures as they came back (any size: the image generator may scale or reframe them; each is
         fitted to the original's top 112 px), removes the generator's watermark (a sparkle 120 px in from the bottom
         right corner), reduces the colours to the ones the picture's top already uses and writes 256x160 indexed PNGs
         to jade/art/move_bg_fill/<name>.png, the source `apply` reads (touch these up by hand if needed), plus
         out/move_bg_fill_preview.png. A 512-wide background (hydro_cannon) gets its right half continued from its
         own stripes. A picture in STITCH (the generator redrew a busy texture instead of continuing it, so it
         jumps at the old line) gets the strip's first 16 rows stitched from its own texture.
  apply  cuts y 112-160 of each jade/art/move_bg_fill/*.png into tiles (reusing equal or flipped ones, and tiles no
         tilemap uses), adds the new tiles to the picture and writes rows 14-19 into the tilemap. If a picture would
         pass 512 tiles (BG0's map starts there), the closest tiles are merged and the count is printed. A newly
         filled picture must be `.4bpp.lz` in src/graphics.c, not `.4bpp.smol` (smol needs a heap buffer battle may lack).

Run from the repo root: python -I jade/tools/move_bg_kit.py pack | fix RAW_DIR | apply [NAME...]  (only those pictures)
"""
import re
import struct
import sys
import zipfile
from collections import Counter
from pathlib import Path

import numpy as np
from PIL import Image, ImageFilter

ROOT = Path(".")
OUT = ROOT / "out" / "move_bg_kit"
FILL = ROOT / "jade" / "art" / "move_bg_fill"
FILL_ROW = 14          # first row to fill
ROWS = 20              # visible rows
MAGENTA = (255, 0, 255)
TILE_LIMIT = 512       # BG3 char block 2: keep below char block 3

# The backgrounds that showed black below y 112 in battle (jade/tools/shot/battle_anim_bgs.txt), terrains excluded
# (their bottom is drawn in code: the foe's platform copied, JadeBattleUi_FillMoveBg).
AFFECTED = [28, 29, 31, 32, 33, 34, 36, 44, 49, 50, 51, 52, 53, 55, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69,
            70, 75, 76, 77, 80]


# Spacial Rend once shared Giga Impact's tilemaps and both shared one picture between the two sides; each pair has its
# own copies now (two fills on one picture left too few of the 512 tiles), but the kit went out with these names
ALIASES = {"spacial_rend__spacial_rend_opponent": "spacial_rend__giga_impact_opponent",
           "spacial_rend_player": "spacial_rend__giga_impact_player",
           "giga_impact_player": "giga_impact__giga_impact_player"}


def bg_names():
    names = {}
    for line in open(ROOT / "include/constants/battle_anim.h"):
        m = re.match(r"#define (BG_\w+) (\d+)", line)
        if m:
            names[int(m.group(2))] = m.group(1)
    return names


def table():
    rows = {}
    text = open(ROOT / "src/data/battle_anim.h").read()
    for m in re.finditer(r"\[(BG_\w+)\]\s*=\s*\{(gBattleAnimBgImage_\w+),\s*(gBattleAnimBgPalette_\w+),\s*(gBattleAnimBgTilemap_\w+)\}", text):
        rows[m.group(1)] = (m.group(2), m.group(3), m.group(4))
    return rows


def symbol_paths():
    paths = {}
    for line in open(ROOT / "src/graphics.c"):
        m = re.match(r"const u(?:16|32) (gBattleAnimBg\w+)\[\] = INCGFX_U(?:16|32)\(\"([^\"]+)\"", line)
        if m and m.group(1) not in paths:   # the first: B_NEW_TERRAIN_BACKGROUNDS is TRUE
            paths[m.group(1)] = m.group(2)
    return paths


def load_tilemap(path):
    data = open(path, "rb").read()
    return list(struct.unpack("<%dH" % (len(data) // 2), data))


def render(image_path, tilemap, mark=True):
    img = Image.open(image_path)
    assert img.mode == "P", image_path
    pal = img.getpalette()[:48]
    tiles_w = img.size[0] // 8
    src = img.load()
    out = Image.new("P", (256, ROWS * 8))
    out.putpalette(pal + list(MAGENTA) + [0] * (768 - 51))
    o = out.load()
    rows = len(tilemap) // 32
    for r in range(ROWS):
        for c in range(32):
            if r >= FILL_ROW and mark:
                for y in range(8):
                    for x in range(8):
                        o[c * 8 + x, r * 8 + y] = 16
                continue
            if r >= rows:
                continue
            v = tilemap[r * 32 + c]
            ti, hf, vf = v & 0x3FF, v >> 10 & 1, v >> 11 & 1
            tx, ty = (ti % tiles_w) * 8, (ti // tiles_w) * 8
            for y in range(8):
                for x in range(8):
                    sx, sy = tx + (7 - x if hf else x), ty + (7 - y if vf else y)
                    o[c * 8 + x, r * 8 + y] = (src[sx, sy] & 15) if sy < img.size[1] else 0
    return out


def combos():
    names, tab, paths = bg_names(), table(), symbol_paths()
    seen = {}
    for bid in AFFECTED:
        name = names[bid]
        image, _, tilemap = tab[name]
        key = (image, tilemap)
        seen.setdefault(key, []).append(name)
    for (image, tilemap), users in seen.items():
        img_png = ROOT / paths[image].replace(".4bpp", "").replace(".smol", "")
        bin_path = ROOT / paths[tilemap].replace(".smolTM", "")
        stem = Path(paths[tilemap]).name.split(".")[0]
        if Path(paths[image]).name.split(".")[0] != stem:
            stem = Path(paths[image]).name.split(".")[0] + "__" + stem
        yield stem, img_png, bin_path, users


def pack():
    OUT.mkdir(parents=True, exist_ok=True)
    lines = []
    for stem, img_png, bin_path, users in combos():
        tm = load_tilemap(bin_path)
        im = render(img_png, tm)
        im.save(OUT / f"{stem}.png")
        im.convert("RGB").resize((1024, 640), Image.NEAREST).save(OUT / f"{stem}_x4.png")
        ntiles = (Image.open(img_png).size[0] // 8) * (Image.open(img_png).size[1] // 8)
        lines.append(f"{stem}.png  ({', '.join(u[3:].lower() for u in users)}; tilemap {len(tm) // 32} rows, image {ntiles} tiles)")
        print(lines[-1])
    readme = f"""Project Jade: move backgrounds to backfill

Each picture is one move background as the battle draws it: 256x160 (the screen shows the left 240 px). The top
112 px are the original art. The MAGENTA band (y 112-160, the bottom 48 px) used to be hidden behind the old text box
and now shows under the battle UI: fill it so it continues the picture above.

- Keep the size (256x160) or the x4 copy's size (1024x640); any whole-number scale of 256x160 is fine.
- Leave the top 112 px as they are (only the bottom 48 px are taken back).
- The fill is reduced to the picture's own 16 colours, so keep to the colours already in it.
- Keep the file names. Several moves share one picture with other colours (listed below), so one fill covers them all.

{chr(10).join(lines)}
"""
    (OUT / "README.txt").write_text(readme)
    with zipfile.ZipFile(ROOT / "out" / "move_bg_kit.zip", "w", zipfile.ZIP_DEFLATED) as z:
        for f in sorted(OUT.iterdir()):
            z.write(f, f.name)
    print(ROOT / "out" / "move_bg_kit.zip")


def kit_name(stem):
    return ALIASES.get(stem, stem)


def palette_rgb(img_png):
    pal = Image.open(img_png).getpalette()[:48]
    return np.array(pal, float).reshape(16, 3)


def fit(raw, orig, top=FILL_ROW * 8):
    """Scale and offset that map the original's pixels onto the returned picture, fitted on the top part."""
    H, W, _ = raw.shape
    blur = np.asarray(Image.fromarray(raw.astype(np.uint8)).filter(ImageFilter.BoxBlur(2)), float)
    ys = np.arange(top)

    def sample(p, rows):
        sx, sy, ox, oy = p
        X = np.clip((ox + sx * (np.arange(orig.shape[1]) + 0.5)).astype(int), 0, W - 1)
        Y = np.clip((oy + sy * (rows + 0.5)).astype(int), 0, H - 1)
        return blur[Y][:, X]

    def err(p):
        return np.abs(sample(p, ys) - orig[:top]).mean()
    best = None
    w = orig.shape[1]
    for start in [(W / w, H / 160, 0, 0), (W / w, W / w, 0, 0), (W / w, W / w, 0, (H - W / 1.6) / 2),
                  (H / 160, H / 160, (W - H * 1.6) / 2, 0)]:
        p, e = list(start), err(start)
        for step in [8, 4, 2, 1, 0.5]:
            ds = [0.02 * step, 0.02 * step, step, step]
            better = True
            while better:
                better = False
                for i in range(4):
                    for d in (-ds[i], ds[i]):
                        q = p[:]
                        q[i] += d
                        eq = err(q)
                        if eq < e:
                            p, e, better = q, eq, True
        if best is None or e < best[0]:
            best = (e, p)
    return best


def inpaint(idx, rgb_of, mask, ring_px=3):
    """Fill the masked pixels with the patch elsewhere in the picture whose surroundings match best."""
    ys, xs = np.nonzero(mask)
    y0, y1, x0, x1 = ys.min() - ring_px, ys.max() + ring_px + 1, xs.min() - ring_px, xs.max() + ring_px + 1
    y0, x0 = max(y0, 0), max(x0, 0)
    y1, x1 = min(y1, idx.shape[0]), min(x1, idx.shape[1])
    m = mask[y0:y1, x0:x1]
    ring = np.zeros_like(m)
    for dy in range(-ring_px, ring_px + 1):
        for dx in range(-ring_px, ring_px + 1):
            ring |= np.roll(np.roll(m, dy, 0), dx, 1)
    ring &= ~m
    tgt = rgb_of[idx[y0:y1, x0:x1]]
    h, w = m.shape
    best = None
    for sy in range(0, idx.shape[0] - h + 1):
        for sx in range(0, idx.shape[1] - w + 1):
            if not (sy + h <= y0 or sy >= y1 or sx + w <= x0 or sx >= x1):
                continue
            src = rgb_of[idx[sy:sy + h, sx:sx + w]]
            e = (np.abs(src - tgt).sum(2) * ring).sum()
            if best is None or e < best[0]:
                best = (e, sy, sx)
    _, sy, sx = best
    patch = idx[sy:sy + h, sx:sx + w]
    idx[y0:y1, x0:x1][m] = patch[m]
    return sy, sx


def seam_jump(idx, pal, row=FILL_ROW * 8):
    """How much the picture jumps at the old line, against an ordinary step between two rows of the top."""
    rgb = pal[idx[:, :256]]
    step = np.abs(np.diff(rgb[:row], axis=0)).mean()
    return np.abs(rgb[row] - rgb[row - 1]).mean() / max(step, 1e-6)


def stitch_seam(idx, pal, row=FILL_ROW * 8, h=8, ctx=4, lap=2):
    """Redraw the strip's first rows block by block from the picture's own texture: each 8 px block takes the patch
    whose rows above match the original's last rows, whose rows below match the returned strip and whose left edge
    matches the block before it (for a busy texture the generator redrew rather than continued)."""
    rgb = pal[idx]
    H, W = idx.shape[0], 256
    cand = [sy for sy in range(ctx, H - h - ctx + 1) if sy + h + ctx <= row - ctx or sy - ctx >= row + h + ctx]
    for x in range(0, W, 8):
        best = None
        for sy in cand:
            for sx in range(lap, W - 8 + 1):
                above = np.abs(rgb[sy - ctx:sy, sx:sx + 8] - rgb[row - ctx:row, x:x + 8]).sum()
                below = np.abs(rgb[sy + h:sy + h + ctx, sx:sx + 8] - rgb[row + h:row + h + ctx, x:x + 8]).sum()
                left = np.abs(rgb[sy:sy + h, sx - lap:sx] - rgb[row:row + h, x - lap:x]).sum() if x else 0
                e = above + below + left
                if best is None or e < best[0]:
                    best = (e, sy, sx)
        _, sy, sx = best
        idx[row:row + h, x:x + 8] = idx[sy:sy + h, sx:sx + 8]
        rgb[row:row + h, x:x + 8] = rgb[sy:sy + h, sx:sx + 8]


# Pictures whose returned strip jumps at the old line because the generator redrew a busy texture instead of
# continuing it (user 2026-12-31, Inferno Overdrive): its first 16 rows are stitched from the picture's own texture.
# Not automatic: a real horizontal edge at the line (a mountain's foot, a band) measures the same.
STITCH = {"inferno_overdrive"}


def continue_stripes(comp, rows_from, rows_to, dy):
    """A diagonal pattern that wraps sideways: rows below continue rows above, shifted along the stripes."""
    H, W = comp.shape
    best = None
    for dx in range(-W // 2, W // 2):
        e = (np.roll(comp[rows_from - dy:rows_to - dy], -dx, 1) != comp[rows_from:rows_to]).mean()
        if best is None or e < best[0]:
            best = (e, dx)
    return best


def fix(raw_dir):
    raw_dir = Path(raw_dir)
    FILL.mkdir(parents=True, exist_ok=True)
    sheet = []
    for stem, img_png, bin_path, users in combos():
        name = kit_name(stem)
        raw_path = raw_dir / f"{name}.png"
        if not raw_path.exists():
            print(f"{name}: no picture in {raw_dir}")
            continue
        tm = load_tilemap(bin_path)
        orig_idx = np.asarray(render(img_png, tm, mark=False), int)
        pal = palette_rgb(img_png)
        orig = pal[orig_idx]
        raw = np.asarray(Image.open(raw_path).convert("RGB"), float)
        H, W, _ = raw.shape
        err, (sx, sy, ox, oy) = fit(raw, orig)
        # colours the top already uses; each art pixel takes the colour most of its cell's inside is closest to
        allowed = sorted(set(np.unique(orig_idx[:FILL_ROW * 8]).tolist()))
        ap = pal[allowed]
        near = np.array(allowed)[np.argmin(((raw[:, :, None, :] - ap[None, None]) ** 2).sum(3), 2)]
        idx = orig_idx.copy()
        for y in range(FILL_ROW * 8, ROWS * 8):
            ya, yb = oy + sy * y, oy + sy * (y + 1)
            ya, yb = int(np.ceil(ya + sy * 0.2)), int(np.floor(yb - sy * 0.2))
            ya, yb = min(max(ya, 0), H - 1), min(max(yb, ya + 1), H)
            for x in range(256):
                xa, xb = ox + sx * x, ox + sx * (x + 1)
                xa, xb = int(np.ceil(xa + sx * 0.2)), int(np.floor(xb - sx * 0.2))
                xa, xb = min(max(xa, 0), W - 1), min(max(xb, xa + 1), W)
                idx[y, x] = Counter(near[ya:yb, xa:xb].ravel().tolist()).most_common(1)[0][0]
        # the watermark: a sparkle about 24 px across, centred 120 px in from the bottom right corner
        cx, cy = ((W - 120) - ox) / sx - 0.5, ((H - 120) - oy) / sy - 0.5
        yy, xx = np.mgrid[0:ROWS * 8, 0:256]
        mask = ((xx - cx) ** 2 + (yy - cy) ** 2 <= 6.5 ** 2) & (yy >= FILL_ROW * 8)
        if mask.any():
            inpaint(idx, pal, mask)
        note = ""
        jump = seam_jump(idx, pal)
        if name in STITCH:
            stitch_seam(idx, pal)
            stitch_seam(idx, pal, row=FILL_ROW * 8 + 8)
            note = f"; jumped {jump:.1f}x an ordinary row step at the old line, first 16 rows stitched from its own " \
                   f"texture (now {seam_jump(idx, pal):.1f}x)"
        elif jump > 2:
            note = f"; {jump:.1f}x an ordinary row step at the old line (a seam, or an edge in the picture?)"
        if len(tm) > 32 * 32:   # a 512-wide picture: continue the second screen from its own stripes
            comp = np.zeros((ROWS * 8, 512), int)
            comp[:, :256] = idx
            comp[:, 256:] = np.asarray(render(img_png, tm[32 * 32:], mark=False), int)
            top = FILL_ROW * 8
            e, dx = continue_stripes(comp[:top], 48, top, 48)
            cont = np.roll(comp[top - 48:top], -dx, 1)
            comp[top:, 256:] = cont[:, 256:]
            agree = (cont[:, :256] == idx[top:]).mean()
            note = f"; right half continued along the stripes (shift {dx}, fits the top {100 - e * 100:.0f}%, " \
                   f"agrees with the returned left half {agree * 100:.0f}%)"
            idx = comp
        out = Image.fromarray(idx.astype(np.uint8), "P")
        out.putpalette(Image.open(img_png).getpalette())
        out.save(FILL / f"{stem}.png")
        print(f"{stem}: {W}x{H} fitted at x{sx:.3f}/x{sy:.3f} {ox:+.1f},{oy:+.1f} (top differs by {err:.1f}/255), "
              f"{len(allowed)} colours{note}")
        before = pal[orig_idx[:, :256]].copy()
        before[FILL_ROW * 8:] = (255, 0, 255)
        sheet.append((stem, before, pal[idx[:, :256]]))
    if sheet:
        cols = 3
        rows = (len(sheet) + cols - 1) // cols
        S = Image.new("RGB", (cols * (512 + 24), rows * (160 + 20)), (40, 40, 40))
        from PIL import ImageDraw
        d = ImageDraw.Draw(S)
        for i, (stem, b, a) in enumerate(sheet):
            x, y = (i % cols) * (512 + 24), (i // cols) * 180
            S.paste(Image.fromarray(b.astype(np.uint8)), (x, y + 14))
            S.paste(Image.fromarray(a.astype(np.uint8)), (x + 256, y + 14))
            d.text((x + 2, y + 1), stem, fill=(255, 255, 255))
        S = S.resize((S.size[0] * 2, S.size[1] * 2), Image.NEAREST)
        S.save(ROOT / "out" / "move_bg_fill_preview.png")
        print(ROOT / "out" / "move_bg_fill_preview.png")


def tiles_of(arr):
    """8x8 tiles of an index array, row by row."""
    h, w = arr.shape
    return [arr[r:r + 8, c:c + 8] for r in range(0, h, 8) for c in range(0, w, 8)]


def flips(t):
    return [(t, 0, 0), (t[:, ::-1], 1, 0), (t[::-1], 0, 1), (t[::-1, ::-1], 1, 1)]


def apply(only=()):
    groups = {}
    for stem, img_png, bin_path, users in combos():
        src = FILL / f"{stem}.png"
        if src.exists() and (not only or stem in only or kit_name(stem) in only):
            groups.setdefault(img_png, []).append((stem, bin_path, src))
    for img_png, items in groups.items():
        img = Image.open(img_png)
        tw = img.size[0] // 8
        pix = np.asarray(img, int) & 15
        existing = tiles_of(pix)
        E = len(existing)
        pal = palette_rgb(img_png)
        tms = {bin_path: load_tilemap(bin_path) for _, bin_path, _ in items}
        # all tilemaps that use this picture, the ones not being filled included
        names, tab, paths = bg_names(), table(), symbol_paths()
        image_sym = [i for i, _, _ in tab.values() if paths[i].replace(".4bpp", "").replace(".smol", "") == str(img_png)]
        used = set()
        for i, _, t_sym in tab.values():
            if i in image_sym:
                tm = load_tilemap(ROOT / paths[t_sym].replace(".smolTM", ""))
                for half in range(0, len(tm), 32 * 32):
                    rows = tm[half:half + FILL_ROW * 32] if (len(tm) > 32 * 32 or bin_path_is_filled(tm)) else tm[half:half + 32 * 32]
                    used.update(v & 0x3FF for v in rows)
        free = [i for i in range(1, E) if i not in used]   # never tile 0: empty map entries point at it
        lookup = {}
        for i in sorted(used):
            if i < E:
                for t, hf, vf in flips(existing[i]):
                    lookup.setdefault(t.tobytes(), (i, hf, vf))
        # cells to fill: (bin_path, entry index, tile)
        cells = []
        for stem, bin_path, src in items:
            a = np.asarray(Image.open(src), int)
            tm = tms[bin_path]
            for half in range(0, max(len(tm), 32 * 32), 32 * 32):
                if half and len(tm) <= 32 * 32:
                    break
                band = a[FILL_ROW * 8:ROWS * 8, (half // (32 * 32)) * 256:(half // (32 * 32)) * 256 + 256]
                for k, t in enumerate(tiles_of(band)):
                    cells.append((bin_path, half + FILL_ROW * 32 + k, t))
        new = {}          # key -> [tile, count]
        for _, _, t in cells:
            if t.tobytes() in lookup:
                continue
            for f, _, _ in flips(t):
                if f.tobytes() in new:
                    new[f.tobytes()][1] += 1
                    break
            else:
                new[t.tobytes()] = [t, 1]
        # room: tiles no tilemap uses, then new rows at the end (whole rows; narrower if a row would pass 512)
        def capacity(width):
            return len(free) + ((TILE_LIMIT - E) // width) * width if E % width == 0 else -1
        width = max((w for w in (tw, 8, 4, 2, 1) if capacity(w) >= min(len(new), capacity(1))), key=lambda w: (w == tw, w))
        cap = capacity(width)
        merged = 0
        remap = {}        # new key -> other new key or ('old', (i, hf, vf))
        keys = list(new)
        D = ((pal[:, None, :] - pal[None, :, :]) ** 2).sum(2)
        old_ids = sorted(i for i in used if i < E)
        old_var = [(i, hf, vf, t) for i in old_ids for t, hf, vf in flips(existing[i])]
        old_arr = np.array([v[3].ravel() for v in old_var]) if old_var else np.zeros((0, 64), int)
        while len(keys) > cap:
            arr = np.array([new[k][0].ravel() for k in keys])
            cnt = np.array([new[k][1] for k in keys])
            best = None
            if len(old_arr):
                for s in range(0, len(arr), 32):
                    d = D[arr[s:s + 32, None, :], old_arr[None, :, :]].sum(2) * cnt[s:s + 32, None]
                    j = np.unravel_index(np.argmin(d), d.shape)
                    if best is None or d[j] < best[0]:
                        best = (d[j], s + j[0], ("old", old_var[j[1]][:3]))
            fl = np.array([np.array([f.ravel() for f, _, _ in flips(new[k][0])]) for k in keys])  # n,4,64
            for s in range(len(arr)):
                d = D[arr[s][None, None, :], fl].sum(2).min(1) * cnt[s]
                d[s] = np.inf
                j = int(np.argmin(d))
                if best is None or d[j] < best[0]:
                    best = (d[j], s, ("new", keys[j]))
            _, s, tgt = best
            k = keys.pop(s)
            if tgt[0] == "old":
                remap[k] = tgt
            else:
                remap[k] = ("new", tgt[1])
                new[tgt[1]][1] += new[k][1]
            merged += 1
        # place the new tiles
        slots = free + list(range(E, TILE_LIMIT))
        place = {}
        tiles = existing + []
        for k, s in zip(keys, slots):
            place[k] = s
            if s >= len(tiles):
                tiles += [np.zeros((8, 8), int)] * (s + 1 - len(tiles))
            tiles[s] = new[k][0]
        total = len(tiles)
        if total > E:
            total = E + -(-(total - E) // width) * width
            tiles += [np.zeros((8, 8), int)] * (total - len(tiles))
        assert total <= TILE_LIMIT, (img_png, total)

        # a merged tile takes whichever kept tile (old or new, any flip) is now closest to it
        kept_var = [(place[k], hf, vf, f) for k in keys for f, hf, vf in flips(new[k][0])]
        all_var = old_var + kept_var
        all_arr = np.array([v[3].ravel() for v in all_var]) if all_var else None

        def entry(t):
            if t.tobytes() in lookup:
                return lookup[t.tobytes()]
            for f, hf, vf in flips(t):
                k = f.tobytes()
                if k in place:
                    return place[k], hf, vf
            j = int(np.argmin(D[t.ravel()[None, :], all_arr].sum(1)))
            return all_var[j][:3]
        for bin_path, tm in tms.items():
            pal_bits = Counter(v >> 12 for v in tm[:FILL_ROW * 32]).most_common(1)[0][0]
            for b, pos, t in cells:
                if b != bin_path:
                    continue
                if pos >= len(tm):
                    tm += [0] * (pos + 1 - len(tm))
                i, hf, vf = entry(t)
                tm[pos] = i | hf << 10 | vf << 11 | pal_bits << 12
            rows = max(len(tm) // 32, ROWS)
            tm += [0] * (rows * 32 - len(tm))
            open(bin_path, "wb").write(struct.pack("<%dH" % len(tm), *tm))
        out_w = width if total > E and width != tw else tw
        if out_w != tw:
            print(f"  {img_png.name}: laid out {out_w} tiles wide to fit 512")
        h = -(-total // out_w)
        tiles += [np.zeros((8, 8), int)] * (h * out_w - total)
        a = np.zeros((h * 8, out_w * 8), np.uint8)
        for n, t in enumerate(tiles):
            a[(n // out_w) * 8:(n // out_w) * 8 + 8, (n % out_w) * 8:(n % out_w) * 8 + 8] = t
        o = Image.fromarray(a, "P")
        o.putpalette(img.getpalette())
        o.save(img_png)
        print(f"{img_png.name}: {E} tiles -> {h * out_w} ({len(keys)} new, {min(len(keys), len(free))} in unused slots, "
              f"{merged} merged into the closest tile) for {', '.join(s for s, _, _ in items)}")


def bin_path_is_filled(tm):
    return len(tm) >= ROWS * 32


if __name__ == "__main__":
    if len(sys.argv) > 1 and sys.argv[1] == "pack":
        pack()
    elif len(sys.argv) > 2 and sys.argv[1] == "fix":
        fix(sys.argv[2])
    elif len(sys.argv) > 1 and sys.argv[1] == "apply":
        apply(sys.argv[2:])
    else:
        print(__doc__)
