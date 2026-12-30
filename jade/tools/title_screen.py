"""Title screen parts: a sheet of every image the title screen is built from, and a mock of the finished screen.

    python jade/tools/title_screen.py sheet [--src DIR] [--out DIR]
    python jade/tools/title_screen.py kit      # out/title_design_kit.zip: pack + brief for Claude Design
    python jade/tools/title_screen.py apply ZIP   # a Claude Design delivery -> graphics/title_screen/jade/ + header
    python jade/tools/title_screen.py mock     # out/title_screen/jade_screen.png from what apply wrote

Renders out/title_screen/sheet.png (each part at 3x, labelled, with its size and colour rules) and
out/title_screen/screen.png (the parts put together as src/title_screen.c lays them out once the
intro has finished: Pokemon logo, version banner, Rayquaza, clouds, PRESS START, copyright).
The mock is close but not exact: the logo shine, the blinking and the Rayquaza pulse are frozen.
"""
import argparse
import re
import shutil
import tempfile
import struct
import zipfile
from pathlib import Path

from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
GFX = ROOT / "graphics" / "title_screen"
OUT = ROOT / "out" / "title_screen"
W, H = 240, 160


def jasc(path):
    lines = Path(path).read_text().split("\n")
    n = int(lines[2])
    return [tuple(int(v) for v in lines[3 + i].split()) for i in range(n)]


def gba(c):
    # Round a colour to the GBA's 5 bits per channel, as the hardware shows it.
    return tuple((v >> 3) * 255 // 31 for v in c[:3])


def tiles(img, bpp_tiles_per_row=None):
    """8x8 tiles of an indexed PNG in reading order: list of 64 index values each."""
    px = img.load()
    out = []
    for ty in range(img.height // 8):
        for tx in range(img.width // 8):
            out.append([px[tx * 8 + x, ty * 8 + y] for y in range(8) for x in range(8)])
    return out


def bg_palettes(src):
    # gTitleScreenBgPalettes: pokemon_logo.pal (224 colours) then rayquaza_and_clouds.pal (palette 14).
    pal = jasc(src / "pokemon_logo.pal")[:224] + jasc(src / "rayquaza_and_clouds.pal")
    pal += [(0, 0, 0)] * (256 - len(pal))
    return [gba(c) for c in pal]


def render_text_bg(tile_png, tilemap_bin, pal, scroll_y=0, keep=None):
    """A 256x256 4bpp text background: returns {(x, y): rgb} for opaque pixels on screen.
    keep: only these colour numbers (0-15) are drawn."""
    t = tiles(Image.open(tile_png))
    data = Path(tilemap_bin).read_bytes()
    ent = struct.unpack("<%dH" % (len(data) // 2), data)
    pix = {}
    for sy in range(H):
        y = (sy + scroll_y) % 256
        for sx in range(W):
            e = ent[(y // 8) * 32 + sx // 8]
            tile, hf, vf, p = e & 0x3FF, e & 0x400, e & 0x800, e >> 12
            if tile >= len(t):
                continue
            px, py = sx % 8, y % 8
            if hf:
                px = 7 - px
            if vf:
                py = 7 - py
            v = t[tile][py * 8 + px]
            if v and (keep is None or v in keep):
                pix[(sx, sy)] = pal[p * 16 + v]
    return pix


def render_logo(src, pal, ref_x=-29, ref_y=0):
    """BG2: the affine 256-colour Pokemon logo. Screen pixel (sx, sy) shows map pixel (sx + ref_x, sy + ref_y)."""
    t = tiles(Image.open(src / "pokemon_logo.png"))
    m = (src / "pokemon_logo.bin").read_bytes()
    pix = {}
    for sy in range(H):
        for sx in range(W):
            x, y = sx + ref_x, sy + ref_y
            if not (0 <= x < 256 and 0 <= y < 256):
                continue
            v = t[m[(y // 8) * 32 + x // 8]][(y % 8) * 8 + x % 8]
            if v:
                pix[(sx, sy)] = pal[v]
    return pix


def sprite_pixels(img, box, pal, at):
    """Opaque pixels of a crop of an indexed sprite PNG placed with its top left at `at`."""
    px = img.load()
    x0, y0, x1, y1 = box
    out = {}
    for y in range(y0, y1):
        for x in range(x0, x1):
            v = px[x, y]
            if v:
                out[(at[0] + x - x0, at[1] + y - y0)] = pal[v]
    return out


def press_start_frames(img):
    """The PRESS START / copyright sheet as the game cuts it: 32x8 pieces (-mwidth 4 -mheight 1) in reading
    order, 48 tiles, frame N starting at tile 1 + 4N."""
    t = []
    px = img.load()
    for ty in range(img.height // 8):
        for tx in range(img.width // 8):
            t.append([[px[tx * 8 + x, ty * 8 + y] for x in range(8)] for y in range(8)])
    t = t[:48]

    def frame(n):
        f = Image.new("P", (32, 8))
        f.putpalette(img.getpalette())
        for i in range(4):
            k = 1 + 4 * n + i
            if k < len(t):
                for y in range(8):
                    for x in range(8):
                        f.putpixel((i * 8 + x, y), t[k][y][x])
        return f
    return [frame(n) for n in range(10)]


def compose(src, version_png=None):
    pal = bg_palettes(src)
    # Rayquaza's marking colour pulses (UpdateLegendaryMarkingColor); freeze it at its brightest green.
    pal[14 * 16 + 15] = gba((0, 255, 99))
    bg0 = render_text_bg(src / "rayquaza.png", src / "rayquaza.bin", pal)
    bg1 = render_text_bg(src / "clouds.png", src / "clouds.bin", pal)
    bg2 = render_logo(src, pal)

    ver = Image.open(version_png or src / "emerald_version.png")
    vpal = [gba(c) for c in zip(*[iter(ver.getpalette()[:48])] * 3)]
    # 64x32 halves centred at (98, 66) and (162, 66).
    spr = {}
    spr.update(sprite_pixels(ver, (0, 0, 64, 32), vpal, (98 - 32, 66 - 16)))
    spr.update(sprite_pixels(ver, (64, 0, 128, 32), vpal, (162 - 32, 66 - 16)))
    ps = Image.open(src / "press_start.png")
    ppal = [gba(c) for c in zip(*[iter(ps.getpalette()[:48])] * 3)]
    frames = press_start_frames(ps)
    for i in range(5):
        x = 128 - 64 + 32 * i - 16
        spr.update(sprite_pixels(frames[i], (0, 0, 32, 8), ppal, (x, 108 - 4)))
        spr.update(sprite_pixels(frames[5 + i], (0, 0, 32, 8), ppal, (x, 148 - 4)))

    img = Image.new("RGB", (W, H), (0, 0, 0))
    out = img.load()
    for y in range(H):
        for x in range(W):
            c = bg0.get((x, y), (0, 0, 0))
            if (x, y) in bg1:   # BG1 blends 6/16 over BG0 and the backdrop at 15/16
                a = bg1[(x, y)]
                c = tuple(min(255, (a[i] * 6 + c[i] * 15) // 16) for i in range(3))
            if (x, y) in bg2:
                c = bg2[(x, y)]
            if (x, y) in spr:
                c = spr[(x, y)]
            out[x, y] = c
    return img


def scaled(img, k):
    if img.mode == "P":   # colour 0 is see-through on the GBA
        img = img.copy()
        img.info["transparency"] = 0
    return img.convert("RGBA").resize((img.width * k, img.height * k), Image.NEAREST)


def layer_image(pix):
    im = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    for (x, y), c in pix.items():
        im.putpixel((x, y), c + (255,))
    return im


# Rayquaza's own colours in rayquaza_and_clouds.pal: 2 eyes, 11 body, 15 the pulsing rings. 3-10 are the sky.
RAYQUAZA_COLOURS = {2, 11, 15}
KIT_BRIEF = Path(__file__).resolve().parent / "title_design_brief.md"


def foreground(src, version_png=None):
    """The parts a background redesign must leave alone: logo, version banner, PRESS START, copyright."""
    pal = bg_palettes(src)
    pix = dict(render_logo(src, pal))
    ver = Image.open(version_png or src / "emerald_version.png")
    vpal = [gba(c) for c in zip(*[iter(ver.getpalette()[:48])] * 3)]
    pix.update(sprite_pixels(ver, (0, 0, 64, 32), vpal, (98 - 32, 66 - 16)))
    pix.update(sprite_pixels(ver, (64, 0, 128, 32), vpal, (162 - 32, 66 - 16)))
    ps = Image.open(src / "press_start.png")
    ppal = [gba(c) for c in zip(*[iter(ps.getpalette()[:48])] * 3)]
    frames = press_start_frames(ps)
    for i in range(5):
        x = 128 - 64 + 32 * i - 16
        pix.update(sprite_pixels(frames[i], (0, 0, 32, 8), ppal, (x, 108 - 4)))
        pix.update(sprite_pixels(frames[5 + i], (0, 0, 32, 8), ppal, (x, 148 - 4)))
    return pix


def cmd_kit(a):
    """out/title_design_kit/ + .zip: the pack for Claude Design's title background ideas."""
    src = GFX
    out = OUT.parent / "title_design_kit"
    if out.exists():
        for f in out.iterdir():
            f.unlink()
    out.mkdir(parents=True, exist_ok=True)
    screen = compose(src)
    scaled(screen, 3).save(out / "01_current_screen_x3.png")
    screen.save(out / "01_current_screen_240x160.png")

    pal = bg_palettes(src)
    pal[14 * 16 + 15] = gba((0, 255, 99))
    ray = layer_image(render_text_bg(src / "rayquaza.png", src / "rayquaza.bin", pal, keep=RAYQUAZA_COLOURS))
    ray.save(out / "02_rayquaza_only_240x160.png")
    scaled(ray, 3).save(out / "02_rayquaza_only_x3.png")

    fg = layer_image(foreground(src))
    fg.save(out / "03_foreground_keep_240x160.png")
    scaled(fg, 3).save(out / "03_foreground_keep_x3.png")

    # layout guide: the current screen dimmed, the fixed parts boxed and named
    k = 3
    g = scaled(screen, k)
    g.alpha_composite(Image.new("RGBA", g.size, (0, 0, 0, 150)))
    g.alpha_composite(scaled(fg, k))
    d = ImageDraw.Draw(g)
    boxes = [("logo (fixed)", (29, 0, 214, 62)), ("JADE VERSION (fixed)", (66, 50, 194, 82)),
             ("PRESS START (fixed, blinks)", (48, 104, 208, 112)), ("copyright (fixed)", (48, 144, 208, 152))]
    for name, (x0, y0, x1, y1) in boxes:
        d.rectangle([x0 * k, y0 * k, x1 * k - 1, y1 * k - 1], outline=(255, 210, 60), width=2)
        ty = y0 * k - 14 if y1 * k + 16 > H * k else y1 * k + 2
        d.text((x0 * k + 4, ty), name, fill=(255, 210, 60))
    d.text((6, 372), "240x160 GBA screen, shown 3x.", fill=(255, 255, 255))
    d.text((6, 386), "Everything outside the boxes is free.", fill=(255, 255, 255))
    g.save(out / "04_layout_guide_x3.png")

    sheet = OUT / "sheet.png"
    if not sheet.exists():
        cmd_sheet(argparse.Namespace(src=None, out=None))
    shutil.copy(sheet, out / "05_parts_sheet.png")
    shutil.copy(KIT_BRIEF, out / "BRIEF.md")
    z = out.parent / "title_design_kit.zip"
    with zipfile.ZipFile(z, "w", zipfile.ZIP_DEFLATED) as zf:
        for f in sorted(out.iterdir()):
            zf.write(f, f.name)
    print(out)
    print(z)


def cmd_sheet(a):
    src = Path(a.src) if a.src else GFX
    out = Path(a.out) if a.out else OUT
    out.mkdir(parents=True, exist_ok=True)
    screen = compose(src)
    screen.save(out / "screen.png")

    parts = [
        ("1  pokemon_logo.png  256x64, 256 colours (pokemon_logo.pal)",
         "BG2. The POKeMON word + TM. Tiles are placed by pokemon_logo.bin; slides up into place.", "pokemon_logo.png"),
        ("2  emerald_version.png  128x32, 16 colours, colour 0 = see-through (now JADE VERSION)",
         "Sprite, two 64x32 halves (cut at x=64). Fades in and drops under the logo. Keep the 16 greys.", "emerald_version.png"),
        ("3  rayquaza.png  128x128 tile sheet, 16 colours (rayquaza_and_clouds.pal)",
         "BG0. A tile sheet, not a picture: rayquaza.bin arranges the tiles into the dark Rayquaza.", "rayquaza.png"),
        ("4  clouds.png  128x56 tile sheet (rayquaza_and_clouds.pal)",
         "BG1. Arranged by clouds.bin, scrolls slowly, see-through over Rayquaza.", "clouds.png"),
        ("5  press_start.png  160x24, 16 colours",
         "Sprites: row 1 PRESS START (blinks), row 2 the copyright line.", "press_start.png"),
        ("6  logo_shine.png  64x64",
         "Never seen directly: a window that sweeps a white flash across the logo.", "logo_shine.png"),
    ]
    k = 3
    pad, label_h = 16, 34
    imgs = []
    for title, note, f in parts:
        im = Image.open(src / f)
        if f in ("rayquaza.png", "clouds.png"):
            # Show the tiles in their real colours (palette 14), not the placeholder PNG colours.
            p = bg_palettes(src)[14 * 16:15 * 16]
            im = im.copy()
            im.putpalette([v for c in p for v in c])
        im = scaled(im, k)
        if f in ("rayquaza.png", "clouds.png"):
            # beside the tile sheet: the layer as its .bin arranges it on screen (2x)
            pal = bg_palettes(src)
            pal[14 * 16 + 15] = gba((0, 255, 99))
            lay = layer_image(render_text_bg(src / f, src / (f[:-4] + ".bin"), pal)).resize((W * 2, H * 2), Image.NEAREST)
            both = Image.new("RGBA", (im.width + 12 + lay.width, max(im.height, lay.height)), (0, 0, 0, 0))
            both.alpha_composite(im, (0, 0))
            both.alpha_composite(lay, (im.width + 12, 0))
            im = both
        imgs.append((title, note, im))

    shot = scaled(screen, 3)
    col_w = max(i.width for _, _, i in imgs) + 2 * pad
    sheet_w = col_w + shot.width + 3 * pad
    left_h = sum(i.height + label_h + pad for _, _, i in imgs) + pad
    sheet_h = max(left_h, shot.height + 120)
    sheet = Image.new("RGBA", (sheet_w, sheet_h), (24, 26, 30, 255))
    d = ImageDraw.Draw(sheet)
    y = pad
    checker = (60, 60, 66, 255)
    for title, note, im in imgs:
        d.text((pad, y), title, fill=(235, 235, 235))
        d.text((pad, y + 14), note, fill=(160, 170, 180))
        y += label_h
        # checkerboard under see-through pixels
        bgc = Image.new("RGBA", im.size, (44, 44, 50, 255))
        bd = ImageDraw.Draw(bgc)
        for cy in range(0, im.height, 12):
            for cx in range(0, im.width, 12):
                if (cx // 12 + cy // 12) % 2:
                    bd.rectangle([cx, cy, cx + 11, cy + 11], fill=checker)
        sheet.alpha_composite(bgc, (pad, y))
        sheet.alpha_composite(im, (pad, y))
        y += im.height + pad
    sx = col_w + 2 * pad
    d.text((sx, pad), "Finished title screen (mock, 3x)", fill=(235, 235, 235))
    d.text((sx, pad + 14), "Logo shine, PRESS START blinking and Rayquaza's pulse frozen.", fill=(160, 170, 180))
    sheet.alpha_composite(shot, (sx, pad + label_h))
    sheet.save(out / "sheet.png")
    print(out / "sheet.png")
    print(out / "screen.png")


# ---------------------------------------------------------------------------------------------------------------
# Jade's own title background (TS-b): a Claude Design delivery cut into what src/title_screen.c loads.
JADE = GFX / "jade"
HEADER = ROOT / "src" / "data" / "jade_title_screen.h"
GLOBE_PAL, STARS_PAL = 14, 15          # BG palette slots (the logo uses 0-13)
SPARKLE_LIFE = 240                     # frames a sparkle lives (Claude's pick; the notes give only the speed)


def rgb15(c):
    return (c[0] >> 3) | (c[1] >> 3) << 5 | (c[2] >> 3) << 10


def cut(img):
    """Unique 8x8 tiles (a flipped copy counts once) and the 30x20 tilemap entries. Tile 0 is blank."""
    px = img.load()
    blank = (0,) * 64
    uniq, index, entries = [blank], {blank: (0, 0, 0)}, []
    for ty in range(H // 8):
        for tx in range(W // 8):
            t = tuple(px[tx * 8 + x, ty * 8 + y] for y in range(8) for x in range(8))
            if t not in index:
                rows = [t[r * 8:r * 8 + 8] for r in range(8)]
                n = len(uniq)
                uniq.append(t)
                for hf in (0, 1):
                    for vf in (0, 1):
                        rr = rows[::-1] if vf else rows
                        f = tuple(v for r in rr for v in (r[::-1] if hf else r))
                        index.setdefault(f, (n, hf, vf))
            entries.append(index[t])
    return uniq, entries


def write_tiles(uniq, pal, path):
    rows = (len(uniq) + 15) // 16
    im = Image.new("P", (128, rows * 8))
    im.putpalette([v for c in pal for v in c[:3]])
    for i, t in enumerate(uniq):
        for k, v in enumerate(t):
            im.putpixel(((i % 16) * 8 + k % 8, (i // 16) * 8 + k // 8), v)
    im.save(path, bits=4)


def write_tilemap(entries, palnum, path):
    m = [palnum << 12] * (32 * 32)
    for i, (t, hf, vf) in enumerate(entries):
        m[(i // 30) * 32 + i % 30] = t | hf << 10 | vf << 11 | palnum << 12
    path.write_bytes(struct.pack("<1024H", *m))


def write_jasc(pal, path):
    pal = list(pal[:16]) + [(0, 0, 0)] * (16 - len(pal[:16]))
    path.write_text("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % tuple(c[:3]) for c in pal), newline="\n")


def png_pal(im):
    p = im.getpalette()
    return [tuple(p[i:i + 3]) for i in range(0, min(len(p), 48), 3)]


def need(pattern, text, what):
    m = re.search(pattern, text, re.S)
    if not m:
        raise SystemExit(f"notes.md: can't find {what} ({pattern})")
    return m


def read_delivery(folder):
    f = {n: folder / n for n in ("globe_layer.png", "stars_layer.png", "sparkle_8x8.png", "backdrop_1x160.png", "notes.md")}
    for n, path in f.items():
        if not path.exists():
            raise SystemExit(f"delivery has no {n}")
    globe, stars, spark = (Image.open(f[n]) for n in ("globe_layer.png", "stars_layer.png", "sparkle_8x8.png"))
    for n, im, size in (("globe", globe, (W, H)), ("stars", stars, (W, H)), ("sparkle", spark, (8, 8))):
        if im.mode != "P" or im.size != size:
            raise SystemExit(f"{n}: want an indexed {size} PNG, got {im.mode} {im.size}")
        if max(im.tobytes()) > 15:
            raise SystemExit(f"{n}: uses colour numbers above 15")
    back = Image.open(f["backdrop_1x160.png"]).convert("RGB")
    if back.size != (1, H):
        raise SystemExit(f"backdrop: want 1x160, got {back.size}")
    notes = f["notes.md"].read_text(encoding="utf-8")
    halo = need(r"write slots (\d+)-(\d+) with the next row every (\d+) frames", notes, "halo slots/period")
    steps = [[tuple(int(v) for v in c) for c in re.findall(r"\((\d+), (\d+), (\d+)\)", line)]
             for line in re.findall(r"step \d+:([^\n]*)", notes)]
    stars_m = need(r"rotate stars_layer slots (\d+)-(\d+) every (\d+) frames", notes, "star rotation")
    ring = need(r"- (\d+): ray_ring", notes, "ring slot")
    spk = need(r"Sparkles, top-left positions: ([^\n]*)", notes, "sparkle positions").group(1)
    rise = need(r"Rise (\d+) px/s", notes, "sparkle speed")
    pos = [(int(x), int(y)) for x, y in re.findall(r"\((\d+),\s*(\d+)\)", spk)]
    h0, h1, hp = (int(v) for v in halo.groups())
    if not steps or any(len(st) != h1 - h0 + 1 for st in steps):
        raise SystemExit("notes.md: halo steps don't match the slot range")
    return dict(globe=globe, stars=stars, spark=spark, back=[back.getpixel((0, y)) for y in range(H)],
                halo=(h0, h1, hp, steps), stars_cycle=tuple(int(v) for v in stars_m.groups()),
                ring=int(ring.group(1)), sparkles=pos, rise=int(rise.group(1)))


def cmd_apply(a):
    z = Path(a.zip)
    with tempfile.TemporaryDirectory() as tmp:
        with zipfile.ZipFile(z) as zf:
            for n in zf.namelist():
                if n.endswith("/") or ".." in n or n.startswith("/"):
                    continue
                if Path(n).suffix.lower() in (".png", ".pal", ".md"):
                    (Path(tmp) / Path(n).name).write_bytes(zf.read(n))
        d = read_delivery(Path(tmp))
        JADE.mkdir(parents=True, exist_ok=True)
        report = []
        for name, im, palnum in (("globe", d["globe"], GLOBE_PAL), ("stars", d["stars"], STARS_PAL)):
            uniq, entries = cut(im)
            pal = png_pal(im)
            write_tiles(uniq, pal, JADE / f"{name}.png")
            write_tilemap(entries, palnum, JADE / f"{name}.bin")
            write_jasc(pal, JADE / f"{name}.pal")
            report.append(f"{name}: {len(uniq)} tiles (with the blank tile 0), palette slot {palnum}")
        if len(cut(d["globe"])[0]) * 32 > 0x5000:
            raise SystemExit("globe: too many tiles for BG0 (char block 2 up to screen block 26)")
        if len(cut(d["stars"])[0]) * 32 > 0x1000:
            raise SystemExit("stars: too many tiles for BG1 (char block 3 up to screen block 26)")
        spal = png_pal(d["spark"])
        d["spark"].save(JADE / "sparkle.png", bits=4)
        write_jasc(spal, JADE / "sparkle.pal")
        h0, h1, hp, steps = d["halo"]
        # sparkles: say which rise over the globe or stars (their fade aims at the sky colour of their row)
        gpx = d["globe"].load()
        rise_px = d["rise"] * SPARKLE_LIFE // 60
        for (x, y) in d["sparkles"]:
            over = sum(1 for yy in range(max(0, y - rise_px), y + 8) for xx in range(x, x + 8)
                       if 0 <= xx < W and yy < H and gpx[xx, yy])
            if over:
                report.append(f"sparkle at ({x},{y}): its path crosses {over} globe pixels")
    s0, s1, sp = d["stars_cycle"]
    lines = [
        "// Generated by jade/tools/title_screen.py apply from Claude Design's delivery. Do not edit: re-run apply.",
        "// TS-b: Jade's title background (backdrop gradient, globe, stars, sparkles). Numbers are from its notes.md.",
        "#ifndef GUARD_DATA_JADE_TITLE_SCREEN_H",
        "#define GUARD_DATA_JADE_TITLE_SCREEN_H",
        "",
        f"#define JADE_TITLE_GLOBE_PAL       {GLOBE_PAL}",
        f"#define JADE_TITLE_STARS_PAL       {STARS_PAL}",
        f"#define JADE_TITLE_RING_SLOT       {d['ring']}   // globe palette colour the game's ring pulse writes",
        f"#define JADE_TITLE_HALO_FIRST      {h0}",
        f"#define JADE_TITLE_HALO_COUNT      {h1 - h0 + 1}",
        f"#define JADE_TITLE_HALO_PERIOD     {hp}  // frames per step",
        f"#define JADE_TITLE_HALO_STEPS      {len(steps)}",
        f"#define JADE_TITLE_STARS_FIRST     {s0}",
        f"#define JADE_TITLE_STARS_COUNT     {s1 - s0 + 1}",
        f"#define JADE_TITLE_STARS_PERIOD    {sp}  // frames per rotation step",
        f"#define JADE_TITLE_SPARKLES        {len(d['sparkles'])}",
        f"#define JADE_TITLE_SPARKLE_SPEED   {d['rise']}   // px per second, rising",
        f"#define JADE_TITLE_SPARKLE_LIFE    {SPARKLE_LIFE} // frames from respawn to faded out (Claude's pick)",
        "",
        "// One backdrop colour per screen row (the scanline effect writes BG colour 0 each HBlank).",
        "static const u16 sJadeTitleBackdrop[DISPLAY_HEIGHT] = {",
    ]
    for i in range(0, H, 8):
        lines.append("    " + ", ".join("0x%04X" % rgb15(c) for c in d["back"][i:i + 8]) + ",")
    lines += ["};", "", "// Halo pulse, inner to outer, one row per step (RGB15 as in the notes).",
              f"static const u16 sJadeTitleHaloSteps[JADE_TITLE_HALO_STEPS][JADE_TITLE_HALO_COUNT] = {{"]
    for st in steps:
        lines.append("    {" + ", ".join("RGB(%d, %d, %d)" % c for c in st) + "},")
    lines += ["};", "", "// Sparkle start points (top left); each rises from here and respawns here.",
              "static const u8 sJadeTitleSparklePos[JADE_TITLE_SPARKLES][2] = {"]
    lines += ["    {%d, %d}," % p for p in d["sparkles"]]
    lines += ["};", "", "#endif // GUARD_DATA_JADE_TITLE_SCREEN_H", ""]
    HEADER.write_text("\n".join(lines), newline="\n")
    for r in report:
        print(r)
    print(HEADER)


def compose_jade(frame=0):
    """A mock of Jade's title as the game draws it from graphics/title_screen/jade/ (one still frame)."""
    hdr = HEADER.read_text()
    back = [int(v, 16) for v in re.findall(r"0x([0-9A-F]{4})", hdr.split("sJadeTitleBackdrop")[1].split("};")[0])]
    b15 = lambda v: ((v & 31) * 255 // 31, (v >> 5 & 31) * 255 // 31, (v >> 10 & 31) * 255 // 31)
    pal = [(0, 0, 0)] * 256
    for slot, name in ((GLOBE_PAL, "globe"), (STARS_PAL, "stars")):
        for i, c in enumerate(jasc(JADE / f"{name}.pal")):
            pal[slot * 16 + i] = gba(c)
    globe = render_text_bg(JADE / "globe.png", JADE / "globe.bin", pal)
    stars = render_text_bg(JADE / "stars.png", JADE / "stars.bin", pal)
    fg = foreground(GFX)
    sp = Image.open(JADE / "sparkle.png")
    spal = [gba(c) for c in jasc(JADE / "sparkle.pal")]
    pos = [tuple(int(v) for v in m) for m in re.findall(r"\{(\d+), (\d+)\}", hdr.split("sJadeTitleSparklePos")[1])]
    spark = {}
    for (x, y) in pos:
        spark.update(sprite_pixels(sp, (0, 0, 8, 8), spal, (x, y)))
    img = Image.new("RGB", (W, H))
    o = img.load()
    for y in range(H):
        for x in range(W):
            c = b15(back[y])
            for layer in (stars, globe, spark, fg):
                if (x, y) in layer:
                    c = layer[(x, y)]
            o[x, y] = c
    return img


def cmd_mock(a):
    OUT.mkdir(parents=True, exist_ok=True)
    img = compose_jade()
    img.save(OUT / "jade_screen.png")
    scaled(img, 3).save(OUT / "jade_screen_x3.png")
    print(OUT / "jade_screen_x3.png")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("sheet")
    s.add_argument("--src")
    s.add_argument("--out")
    s.set_defaults(func=cmd_sheet)
    sub.add_parser("kit").set_defaults(func=cmd_kit)
    ap_ = sub.add_parser("apply")
    ap_.add_argument("zip")
    ap_.set_defaults(func=cmd_apply)
    sub.add_parser("mock").set_defaults(func=cmd_mock)
    a = ap.parse_args()
    a.func(a)


if __name__ == "__main__":
    main()
