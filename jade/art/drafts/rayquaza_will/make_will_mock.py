"""Mock-ups for Zorua meeting 7 (G10-i): the fake Rayquaza's green tint and its green "Will" outline.

Draws the vanilla overworld Rayquaza (rayquaza_cutscene.png, NPC palette 3) on Sky Pillar's summit floor:
row 1 the tint pulse (palette blended toward green), rows 2-4 three outline styles. Rayquaza never uses palette
indices 1, 7 and 14, so a copy of the palette can hold the outline colours. Output: will_mock.png (4x).

    py jade/art/drafts/rayquaza_will/make_will_mock.py BACKGROUND.png
BACKGROUND is a 2x render of SKY_PILLAR_TOP (32 px a metatile), e.g. from jade/tools/mapview.py.
"""
import sys
from pathlib import Path
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[4]
HERE = Path(__file__).resolve().parent
PIC = ROOT / "graphics/object_events/pics/pokemon_old/rayquaza_cutscene.png"
PAL = ROOT / "graphics/object_events/palettes/npc_3.pal"
GREEN = (96, 255, 96)
OUTLINES = {
    "lime 1px": [(168, 255, 96)],
    "bright 1px": [(64, 248, 64)],
    "glow 2px": [(200, 255, 144), (72, 200, 72)],  # inner, outer
}
FRAMES = (3, 4, 0)  # upright, fly up, coiled (sAnimTable_Rayquaza)
SCALE = 4


def read_pal(path):
    vals = path.read_text().split()[3:]
    return [tuple(int(v) for v in vals[i * 3:i * 3 + 3]) for i in range(16)]


def frame(pic, i):
    return pic.crop((i * 64, 0, i * 64 + 64, 64))


def render(idx_img, pal):
    out = Image.new("RGBA", idx_img.size, (0, 0, 0, 0))
    px, opx = idx_img.load(), out.load()
    for y in range(idx_img.height):
        for x in range(idx_img.width):
            c = px[x, y]
            if c:
                opx[x, y] = pal[c] + (255,)
    return out


def blend(pal, t):
    return [tuple(round(a + (b - a) * t) for a, b in zip(c, GREEN)) for c in pal]


def outline(idx_img, rings):
    """Indices 1 (first ring) and 7 (second ring) around the opaque pixels, 4-neighbour."""
    img = idx_img.copy()
    for ring, index in zip(range(rings), (1, 7)):
        src = img.copy()
        s, d = src.load(), img.load()
        for y in range(img.height):
            for x in range(img.width):
                if s[x, y]:
                    continue
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    nx, ny = x + dx, y + dy
                    if 0 <= nx < img.width and 0 <= ny < img.height and s[nx, ny]:
                        d[x, y] = index
                        break
    return img


def main():
    bg_src = Image.open(sys.argv[1]).convert("RGBA")
    # Summit floor, metatiles 11-16 x 4-8, at 1x.
    floor = bg_src.crop((11 * 32, 4 * 32, 16 * 32, 8 * 32)).resize((80, 64), Image.NEAREST)
    pic = Image.open(PIC)
    base = read_pal(PAL)
    rows = [("tint pulse: 0%, 35%, 70% toward green", [(frame(pic, 3), base),
                                                       (frame(pic, 3), blend(base, 0.35)),
                                                       (frame(pic, 3), blend(base, 0.70))])]
    for name, cols in OUTLINES.items():
        pal = list(base)
        pal[1] = cols[0]
        if len(cols) > 1:
            pal[7] = cols[1]
        rows.append((f"outline, {name}", [(outline(frame(pic, f), len(cols)), pal) for f in FRAMES]))
    cell_w, cell_h, label_h = 80, 64, 10
    sheet = Image.new("RGBA", (cell_w * 3, (cell_h + label_h) * len(rows)), (40, 40, 48, 255))
    draw = ImageDraw.Draw(sheet)
    for r, (label, cells) in enumerate(rows):
        y0 = r * (cell_h + label_h)
        draw.text((2, y0), label, fill=(255, 255, 255, 255))
        for c, (img, pal) in enumerate(cells):
            tile = floor.copy()
            tile.alpha_composite(render(img, pal), (8, 0))
            sheet.paste(tile, (c * cell_w, y0 + label_h))
    sheet = sheet.resize((sheet.width * SCALE, sheet.height * SCALE), Image.NEAREST)
    out = HERE / "will_mock.png"
    sheet.save(out)
    print(out)


if __name__ == "__main__":
    main()
