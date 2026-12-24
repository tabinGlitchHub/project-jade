"""Start-menu grid mockups (goal 21, G21-c): draws the menu icons in Gen 3 item-icon style and renders
240x160 screens in the game's own fonts over a real field capture, for the user to approve before any code.

    py jade/tools/startmenu_mock.py            -> out/startmenu/*.png
    py jade/tools/startmenu_mock.py export     -> graphics/jade/start_menu/*.png + src/data/jade_start_menu_icons.h

The icons drawn here (24x24, 15 colours + transparent each) become the real graphics if a layout is approved.
POKéMON and DEXNAV reuse the expansion's Poké Ball and Poké Radar item icons.
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "out" / "startmenu"
FIELD = ROOT / "out" / "shots" / "start_menu" / "f00_field.png"

from pixel_icon import *  # noqa: F401,F403 (the shared icon engine: shapes, Icon, ramps, gba, ward_reduce)


def icon_pokedex():
    i = Icon().shade(rrect(5, 1, 18, 22, 2), RED)
    i.solid(rect(6, 9, 17, 9), RED[0])
    i.shade(ell(6, 2, 12, 8), WHITE).shade(ell(7, 3, 11, 7), BLUE).solid({(8, 4)}, (255, 255, 255))
    i.solid(rect(14, 3, 15, 4), (248, 208, 48)).solid(rect(16, 3, 17, 4), (96, 208, 96))
    i.solid(rrect(7, 12, 16, 19, 1), (64, 64, 72)).shade(rect(8, 13, 15, 18), SCREEN)
    return i.image()


def icon_pokenav():
    i = Icon().shade(rrect(3, 3, 20, 20, 4), SILVER)
    i.solid(rrect(6, 6, 14, 15, 1), (40, 56, 72)).shade(rect(7, 7, 13, 14), CYAN).solid({(8, 8), (9, 8), (8, 9)}, (255, 255, 255))
    i.shade(ell(15, 9, 19, 13), RED)
    i.solid(rect(7, 17, 9, 18), (64, 72, 96)).solid(rect(11, 17, 13, 18), (64, 72, 96))
    return i.image()


def icon_player():
    i = Icon().shade(rrect(1, 4, 22, 19, 2), WHITE)
    i.solid(rect(2, 5, 21, 8), (72, 136, 216)).solid(rect(2, 5, 21, 5), (136, 184, 248))
    i.solid(rect(14, 10, 20, 17), (184, 216, 248))
    i.solid(rect(15, 15, 19, 17), (72, 120, 200)).solid(ell(15, 10, 19, 14), (248, 200, 152))
    i.solid(rect(15, 10, 19, 11), (224, 56, 56))
    for y, w in ((11, 8), (14, 8), (17, 6)):
        i.solid(rect(4, y, 3 + w, y), (144, 152, 168))
    return i.image()


def icon_save():
    i = Icon().shade(rrect(7, 3, 19, 21, 1), WHITE)
    i.shade(rrect(5, 2, 18, 20, 1), BLUE).solid(rect(5, 2, 6, 20), BLUE[0])
    i.solid(rect(9, 6, 16, 9), (248, 240, 200)).solid(rect(10, 7, 15, 7), (160, 152, 128))
    i.shade(ell(10, 12, 15, 17), WHITE).solid(rect(10, 14, 15, 14), (224, 56, 56)).solid(rect(10, 12, 15, 13) & ell(10, 12, 15, 17), (224, 56, 56))
    i.solid(rect(14, 20, 15, 22), (224, 56, 56))
    return i.image()


def icon_option():
    """A uniform 8-tooth gear: drawn at 16x with straight-sided teeth every 45 degrees and reduced by pixel
    coverage, so all teeth come out symmetric (user, 2026-12-24: no pointy pixels)."""
    import math
    ss, body_r, hole_r, half_w, outer_r = 16, 7.6, 2.9, 1.9, 10.8
    axes = [(math.cos(k * math.pi / 4), math.sin(k * math.pi / 4)) for k in range(8)]
    mask = set()
    for y in range(24):
        for x in range(24):
            hit = 0
            for sy in range(ss):
                for sx in range(ss):
                    px, py = x + (sx + 0.5) / ss - 12.0, y + (sy + 0.5) / ss - 12.0
                    r = math.hypot(px, py)
                    if r <= hole_r:
                        continue
                    if r <= body_r or (r <= outer_r and any(
                            px * ax + py * ay > 0 and abs(py * ax - px * ay) <= half_w for ax, ay in axes)):
                        hit += 1
            if hit * 2 >= ss * ss:
                mask.add((x, y))
    return Icon().shade(mask, STEEL).image()


def icon_exit():
    i = Icon().shade(rect(3, 2, 12, 21), BROWN)
    i.solid(rect(5, 4, 10, 9), BROWN[0]).solid(rect(5, 12, 10, 19), BROWN[0])
    i.solid(rect(6, 5, 10, 9), BROWN[1]).solid(rect(6, 13, 10, 19), BROWN[1])
    i.solid(rect(9, 11, 10, 11), (248, 208, 48))
    i.shade(rect(12, 10, 17, 13) | poly([(17, 5), (22, 11.5), (17, 18)]), GREEN)
    return i.image()


def icon_retire():
    i = Icon().shade(rect(4, 3, 5, 22), BROWN).shade(ell(3, 1, 6, 4), YELLOW)
    i.shade(poly([(6, 4), (11, 3), (16, 5), (21, 4), (21, 13), (16, 14), (11, 12), (6, 13)]), WHITE)
    return i.image()


def icon_rest():
    i = Icon().shade(ell(2, 3, 18, 19) - ell(8, 0, 23, 15), YELLOW)
    z = ["####", "..#.", ".#..", "####"]
    i.solid(pattern(14, 15, z), (136, 184, 248)).solid(pattern(19, 8, ["###", ".#.", "###"]) - {(18, 9)}, (136, 184, 248))
    return i.image()


def icon_debug():
    i = Icon()
    legs = rect(3, 10, 5, 10) | rect(2, 14, 5, 14) | rect(3, 18, 5, 18) | rect(18, 10, 20, 10) | rect(18, 14, 21, 14) | rect(18, 18, 20, 18)
    legs |= {(9, 2), (8, 1), (14, 2), (15, 1)}
    i.shade(ell(6, 7, 17, 21), GREEN).solid(rect(11, 9, 12, 21) & ell(6, 7, 17, 21), GREEN[0])
    i.shade(ell(8, 3, 15, 9), ((48, 56, 64), (88, 96, 112), (144, 152, 168)))
    i.solid({(8, 13), (9, 13), (15, 15), (14, 15), (9, 17)}, GREEN[2])
    i.solid(legs, OUTLINE, post=True)
    return i.image()


def icon_bag(ramp, flap, emblem=None):
    i = Icon()
    i.shade(ell(8, 1, 15, 8) - ell(10, 3, 13, 8), ((64, 64, 72), (104, 104, 112), (152, 152, 160)))
    i.shade(rrect(4, 5, 19, 22, 4), ramp).shade(rrect(4, 5, 19, 12, 3), flap)
    i.shade(rrect(7, 15, 16, 20, 1), flap)
    i.solid(rect(11, 11, 12, 13), (248, 208, 48))
    if emblem:
        i.solid(poly([(11.5, 6), (15, 11), (8, 11)]) - rect(11, 11, 12, 13), emblem)
    return i.image()


def item_icon(name):
    im = Image.open(ROOT / "graphics" / "items" / "icons" / f"{name}.png")
    pal_bg = im.getpixel((0, 0)) if im.mode == "P" else None
    rgba = im.convert("RGBA")
    if im.mode == "P":
        for y in range(24):
            for x in range(24):
                if im.getpixel((x, y)) == 0:
                    rgba.putpixel((x, y), (0, 0, 0, 0))
    return rgba


ICONS = {
    "POKEDEX": icon_pokedex,
    "DEXNAV": lambda: item_icon("poke_radar"),
    "POKEMON": lambda: item_icon("poke_ball"),
    "BAG": lambda: icon_bag(((40, 120, 72), (80, 176, 96), (152, 224, 144)), ((32, 96, 56), (56, 144, 80), (112, 200, 120))),
    "PYRAMID_BAG": lambda: icon_bag(TAN, ((144, 88, 40), (200, 136, 72), (232, 184, 120)), (120, 72, 184)),
    "POKENAV": icon_pokenav,
    "PLAYER": icon_player,
    "SAVE": icon_save,
    "OPTION": icon_option,
    "EXIT": icon_exit,
    "RETIRE": icon_retire,
    "REST": icon_rest,
    "DEBUG": icon_debug,
}

# --- text in the game's fonts ------------------------------------------------------------------------------

_CHARMAP = {}
for line in (ROOT / "charmap.txt").read_text(encoding="utf-8").splitlines():
    m = re.match(r"^'(.)'\s*=\s*([0-9A-F]{2})\s*$", line)
    if m and m.group(1) not in _CHARMAP:
        _CHARMAP[m.group(1)] = int(m.group(2), 16)


def _widths(name):
    src = (ROOT / "src" / "fonts.c").read_text(encoding="utf-8")
    body = src[src.index(name):]
    body = body[body.index("{") + 1: body.index("}")]
    return [int(v) for v in re.findall(r"\d+", body)]


FONTS = {
    "normal": (Image.open(ROOT / "graphics/fonts/latin_normal.png"), _widths("gFontNormalLatinGlyphWidths[]")),
    "small": (Image.open(ROOT / "graphics/fonts/latin_small.png"), _widths("gFontSmallLatinGlyphWidths[]")),
    "narrow": (Image.open(ROOT / "graphics/fonts/latin_small_narrow.png"), _widths("gFontSmallNarrowLatinGlyphWidths[]")),
}


def text_width(s, font="normal"):
    _, w = FONTS[font]
    return sum(w[_CHARMAP[c]] for c in s)


def draw_text(img, x, y, s, font="normal", fg=(56, 56, 56), shadow=(216, 216, 216)):
    sheet, widths = FONTS[font]
    for c in s:
        g = _CHARMAP[c]
        gx, gy = (g % 16) * 16, (g // 16) * 16
        for yy in range(16):
            for xx in range(widths[g]):
                v = sheet.getpixel((gx + xx, gy + yy))
                if v == 1:
                    img.putpixel((x + xx, y + yy), fg)
                elif v == 2 and shadow:
                    img.putpixel((x + xx, y + yy), shadow)
        x += widths[g]
    return x


KEYPAD = Image.open(ROOT / "graphics/fonts/keypad_icons.png").convert("RGBA")
KEYS = {"A": (0, 8), "B": (8, 16), "L": (16, 32), "R": (32, 48), "START": (48, 72), "SELECT": (72, 96)}


def key_icon(name):
    x0, x1 = KEYS[name]
    im = KEYPAD.crop((x0, 0, x1, 16))
    bg = KEYPAD.getpixel((0, 15))
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            if px[x, y][:3] == bg[:3]:
                px[x, y] = (0, 0, 0, 0)
    return im.crop(im.getbbox())


# --- screens -----------------------------------------------------------------------------------------------

def rounded(d, box, r, fill, outline=None, width=1):
    d.rounded_rectangle(box, radius=r, fill=fill, outline=outline, width=width)


ENTRY_LABEL = {
    "POKEDEX": "POKéDEX", "DEXNAV": "DEXNAV", "POKEMON": "POKéMON", "BAG": "BAG", "POKENAV": "POKéNAV",
    "PLAYER": "JADE", "SAVE": "SAVE", "OPTION": "OPTION", "EXIT": "EXIT", "RETIRE": "RETIRE", "REST": "REST",
    "PYRAMID_BAG": "BAG", "DEBUG": "DEBUG",
}


def field():
    im = Image.open(FIELD).convert("RGB")
    return im.resize((240, 160), Image.NEAREST) if im.size != (240, 160) else im


BLUE_THEME = dict(stripes=((56, 120, 184), (64, 128, 192)), bar=(32, 64, 112), bar_line=(24, 48, 88),
                  bar_shadow=(96, 112, 136), card=(216, 232, 248), border=(40, 80, 136), label=(56, 72, 104),
                  label_shadow=(200, 208, 224))

# Jade variants (G21-c, user 2026-12-24: "show me color variants in jade color instead of blue").
JADE_THEMES = {
    "Jade": dict(stripes=((0, 152, 104), (8, 160, 112)), bar=(0, 88, 64), bar_line=(0, 64, 48), bar_shadow=(64, 120, 96),
                 card=(216, 240, 224), border=(16, 104, 72), label=(32, 88, 64), label_shadow=(192, 224, 200)),
    "Imperial jade (deep)": dict(stripes=((0, 112, 72), (0, 120, 80)), bar=(0, 56, 40), bar_line=(0, 40, 32),
                 bar_shadow=(48, 96, 72), card=(208, 232, 216), border=(0, 80, 56), label=(24, 72, 48), label_shadow=(184, 216, 192)),
    "Celadon jade (pale)": dict(stripes=((128, 200, 160), (136, 208, 168)), bar=(40, 112, 80), bar_line=(24, 88, 64),
                 bar_shadow=(88, 152, 120), card=(240, 248, 240), border=(56, 128, 96), label=(40, 96, 72), label_shadow=(208, 232, 216)),
    "Teal jade (blue-green)": dict(stripes=((16, 136, 128), (24, 144, 136)), bar=(8, 72, 72), bar_line=(0, 56, 56),
                 bar_shadow=(64, 112, 112), card=(216, 240, 240), border=(16, 96, 96), label=(24, 80, 80), label_shadow=(192, 224, 224)),
}


def screen_grid(entries, sel, hints, top_right=None, title="JADE", theme=None):
    th = theme or BLUE_THEME
    """Layout B, Sword/Shield-like: full screen, 5 x 2 tiles, icon with its label under it."""
    img = Image.new("RGB", (240, 160))
    d = ImageDraw.Draw(img)
    for y in range(160):
        for x in range(240):
            stripe = ((x + y) // 6) % 2
            img.putpixel((x, y), th["stripes"][0] if stripe else th["stripes"][1])
    d.rectangle((0, 0, 239, 15), fill=th["bar"])
    d.rectangle((0, 16, 239, 16), fill=th["bar_line"])
    draw_text(img, 6, 0, title, "normal", (255, 255, 255), th["bar_shadow"])
    if top_right:
        w = text_width(top_right)
        draw_text(img, 234 - w, 0, top_right, "normal", (255, 255, 255), th["bar_shadow"])
    cols, cw, ch, gap = 5, 40, 50, 4
    rows = (len(entries) + cols - 1) // cols
    total_h = rows * ch + (rows - 1) * 6
    y0 = 20 + (118 - total_h) // 2
    for i, e in enumerate(entries):
        r, c = divmod(i, cols)
        n_in_row = min(cols, len(entries) - r * cols)
        x0 = (240 - (n_in_row * cw + (n_in_row - 1) * gap)) // 2 + c * (cw + gap)
        y = y0 + r * (ch + 6)
        on = i == sel
        rounded(d, (x0, y, x0 + cw - 1, y + ch - 1), 5, (248, 248, 248) if on else th["card"],
                (248, 160, 32) if on else th["border"], 2 if on else 1)
        if on:
            rounded(d, (x0 + 3, y + 3, x0 + cw - 4, y + 32), 4, (255, 232, 160))
        ic = ICONS[e]()
        img.paste(ic, (x0 + (cw - 24) // 2, y + 6 - (2 if on else 0)), ic)
        label = ENTRY_LABEL[e]
        font = "small" if text_width(label, "small") <= cw - 2 else "narrow"
        draw_text(img, x0 + (cw - text_width(label, font)) // 2, y + 33, label, font,
                  (40, 40, 48) if on else th["label"], th["label_shadow"] if not on else (216, 216, 216))
    d.rectangle((0, 144, 239, 159), fill=th["bar"])
    d.rectangle((0, 143, 239, 143), fill=th["bar_line"])
    x = 6
    for key, label in hints:
        k = key_icon(key)
        img.paste(k, (x, 147), k)
        x += k.width + 3
        x = draw_text(img, x, 144, label, "small", (255, 255, 255), th["bar_shadow"]) + 8
    img.info["stripes"] = th["stripes"]
    return img


def screen_panel(entries, sel, hints):
    """Layout A, compact: a 3 x 3 panel on the right in the game's white window style; the field stays visible."""
    img = field()
    d = ImageDraw.Draw(img)
    cols, cw, ch = 3, 37, 36
    rows = (len(entries) + cols - 1) // cols
    w, h = cols * cw + 8, rows * ch + 8
    x0, y0 = 236 - w, 4
    rounded(d, (x0, y0, x0 + w - 1, y0 + h - 1), 4, (255, 255, 255), (96, 104, 120), 2)
    for i, e in enumerate(entries):
        r, c = divmod(i, cols)
        cx, cy = x0 + 4 + c * cw, y0 + 4 + r * ch
        on = i == sel
        if on:
            rounded(d, (cx, cy, cx + cw - 1, cy + ch - 1), 3, (200, 224, 248), (72, 136, 216), 1)
        ic = ICONS[e]()
        img.paste(ic, (cx + (cw - 24) // 2, cy + 2), ic)
        label = ENTRY_LABEL[e]
        font = "small" if text_width(label, "small") <= cw - 2 else "narrow"
        draw_text(img, cx + (cw - text_width(label, font)) // 2, cy + 23, label, font, (56, 56, 56), (216, 216, 216))
    hy = y0 + h + 3
    rounded(d, (x0, hy, x0 + w - 1, hy + 15), 4, (255, 255, 255), (96, 104, 120), 2)
    x = x0 + 6
    for key, label in hints:
        k = key_icon(key)
        img.paste(k, (x, hy + 3), k)
        x += k.width + 2
        x = draw_text(img, x, hy, label, "small") + 6
    return img


STRIPES = ((56, 120, 184), (64, 128, 192))


def see_through(img, eva, stripes=STRIPES):
    """GBA alpha blend of the striped background (1st target, EVA/16) over the field (2nd target, (16-EVA)/16).
    On hardware the cards, bars and icons sit in a window with colour effects off, so only the stripes blend."""
    f = field()
    out = img.copy()
    px, fp = out.load(), f.load()
    for y in range(160):
        for x in range(240):
            c = px[x, y]
            if c in stripes:
                b = fp[x, y]
                px[x, y] = tuple(min(248, ((c[k] >> 3) * eva + (b[k] >> 3) * (16 - eva)) // 16 << 3) for k in range(3))
    return out


def screen_panel_stripes(entries, sel, hints):
    """Layout A with B's look: a striped 3 x 3 panel on the right, each entry a small card."""
    img = field()
    d = ImageDraw.Draw(img)
    cols, cw, ch, gap = 3, 36, 36, 2
    rows = (len(entries) + cols - 1) // cols
    w, h = cols * cw + (cols - 1) * gap + 8, rows * ch + (rows - 1) * gap + 8
    x0, y0 = 236 - w, 4
    for y in range(y0, y0 + h):
        for x in range(x0, x0 + w):
            img.putpixel((x, y), STRIPES[((x + y) // 6) % 2])
    d.rectangle((x0, y0, x0 + w - 1, y0 + h - 1), outline=(32, 64, 112))
    for i, e in enumerate(entries):
        r, c = divmod(i, cols)
        cx, cy = x0 + 4 + c * (cw + gap), y0 + 4 + r * (ch + gap)
        on = i == sel
        rounded(d, (cx, cy, cx + cw - 1, cy + ch - 1), 4, (248, 248, 248) if on else (216, 232, 248),
                (248, 160, 32) if on else (40, 80, 136), 2 if on else 1)
        if on:
            rounded(d, (cx + 3, cy + 3, cx + cw - 4, cy + 22), 3, (255, 232, 160))
        ic = ICONS[e]()
        img.paste(ic, (cx + (cw - 24) // 2, cy + 1), ic)
        label = ENTRY_LABEL[e]
        font = "small" if text_width(label, "small") <= cw - 4 else "narrow"
        draw_text(img, cx + (cw - text_width(label, font)) // 2, cy + 22, label, font,
                  (40, 40, 48) if on else (56, 72, 104), (200, 208, 224) if not on else (216, 216, 216))
    hy = y0 + h + 3
    d.rectangle((x0, hy, x0 + w - 1, hy + 15), fill=(32, 64, 112))
    x = x0 + 6
    for key, label in hints:
        k = key_icon(key)
        img.paste(k, (x, hy + 3), k)
        x += k.width + 2
        x = draw_text(img, x, hy, label, "small", (255, 255, 255), (96, 112, 136)) + 6
    return img


def sheet(images, captions, scale=2, cols=2):
    pad, cap_h = 10, 18
    w, h = 240 * scale, 160 * scale
    rows = (len(images) + cols - 1) // cols
    out = Image.new("RGB", (cols * (w + pad) + pad, rows * (h + cap_h + pad) + pad), (30, 30, 36))
    d = ImageDraw.Draw(out)
    for i, (im, cap) in enumerate(zip(images, captions)):
        r, c = divmod(i, cols)
        x, y = pad + c * (w + pad), pad + r * (h + cap_h + pad)
        d.text((x, y), cap, fill=(230, 230, 230))
        out.paste(im.resize((w, h), Image.NEAREST), (x, y + cap_h))
    return out


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    names = list(ICONS)
    icons = Image.new("RGBA", (len(names) * 28 + 4, 28), (232, 232, 240, 255))
    for i, n in enumerate(names):
        ic = ICONS[n]()
        icons.paste(ic, (4 + i * 28, 2), ic)
    icons.resize((icons.width * 4, icons.height * 4), Image.NEAREST).save(OUT / "icons.png")

    normal = ["POKEDEX", "DEXNAV", "POKEMON", "BAG", "POKENAV", "PLAYER", "SAVE", "OPTION", "EXIT"]
    hints = [("L", "DEXNAV"), ("R", "SAVE"), ("B", "CLOSE")]
    b = screen_grid(normal, 2, hints, "¥3000")
    a = screen_panel(normal, 2, [("L", "DEXNAV"), ("R", "SAVE")])
    b.save(OUT / "b_normal.png")
    a.save(OUT / "a_normal.png")
    sheet([b, a], ["Layout B: full screen, 5 x 2 (Sword/Shield-like)", "Layout A: compact 3 x 3 panel, field visible"],
          scale=2).save(OUT / "layouts.png")

    a2 = screen_panel_stripes(normal, 2, [("L", "DEXNAV"), ("R", "SAVE")])
    sheet([see_through(b, 8), see_through(b, 5), see_through(a2, 10), see_through(a2, 7)],
          ["B, stripes 50% (EVA 8/16)", "B, stripes 31% (EVA 5/16)",
           "A with stripes, 62% (EVA 10/16)", "A with stripes, 44% (EVA 7/16)"], scale=2).save(OUT / "see_through.png")

    jade = [see_through(screen_grid(normal, 2, hints, "¥3000", theme=th), 5, th["stripes"])
            for th in JADE_THEMES.values()]
    sheet(jade, [n + ", stripes 31%" for n in JADE_THEMES], scale=2).save(OUT / "jade_colours.png")

    variants = [
        (screen_grid(["RETIRE", "POKEDEX", "POKEMON", "BAG", "PLAYER", "SAVE", "OPTION", "EXIT"], 0,
                     [("R", "SAVE"), ("B", "CLOSE")], "SAFARI BALLS 30"), "Safari Zone (no DexNav entry, so no L)"),
        (screen_grid(["POKEMON", "BAG", "POKENAV", "PLAYER", "OPTION", "EXIT"], 3, [("B", "CLOSE")]),
         "Link / Union Room (no save, no DexNav)"),
        (screen_grid(["POKEMON", "PYRAMID_BAG", "PLAYER", "REST", "RETIRE", "OPTION", "EXIT"], 1,
                     [("R", "REST"), ("B", "CLOSE")], "FLOOR 3"), "Battle Pyramid"),
        (screen_grid(["POKEDEX", "POKEMON", "PLAYER", "OPTION", "EXIT"], 0, [("B", "CLOSE")]), "Battle Pike"),
        (screen_grid(["DEBUG"] + normal[:-1] + ["EXIT"], 0, hints, "¥3000"), "Debug build (10 entries)"),
        (screen_grid(["POKEMON", "BAG", "PLAYER", "SAVE", "OPTION", "EXIT"], 0,
                     [("R", "SAVE"), ("B", "CLOSE")], "¥3000"), "Early game (no Pokedex, DexNav or PokeNav yet)"),
    ]
    sheet([v[0] for v in variants], [v[1] for v in variants], scale=2).save(OUT / "variants.png")
    print("wrote", OUT)




# --- export: the real graphics for src/jade_start_menu.c (teal jade, user 2026-12-24) --------------------

GFX = ROOT / "graphics" / "jade" / "start_menu"
TEAL = JADE_THEMES["Teal jade (blue-green)"]

# BG palette 13 (index 0 unused; 1-3 are where the keypad icons draw: white, dark, light).
CHROME = [(0, 0, 0), (248, 248, 248), (40, 64, 64), (200, 216, 216),
          TEAL["stripes"][0], TEAL["stripes"][1], TEAL["bar"], TEAL["bar_line"], TEAL["bar_shadow"],
          TEAL["card"], TEAL["border"], TEAL["label"], TEAL["label_shadow"],
          (248, 160, 32), (248, 232, 160), (40, 40, 48)]
C_STRIPE_A, C_STRIPE_B, C_BAR, C_LINE = 4, 5, 6, 7
C_FILL, C_BORDER, C_SEL_BORDER, C_CREAM, C_WHITE = 9, 10, 13, 14, 1
CARD_W, CARD_H = 40, 48
ICON_ORDER = ["POKEDEX", "DEXNAV", "POKEMON", "BAG", "PYRAMID_BAG", "POKENAV", "PLAYER", "SAVE", "OPTION", "EXIT",
              "RETIRE", "REST", "DEBUG"]


def stripe_index(x, y):
    return C_STRIPE_A if ((x + y) // 6) % 2 else C_STRIPE_B


def card_art(selected):
    """40x48 palette indices; 0 = outside the rounded card (stripes show there)."""
    m = Image.new("L", (CARD_W, CARD_H), 0)
    d = ImageDraw.Draw(m)
    if selected:
        d.rounded_rectangle((0, 0, CARD_W - 1, CARD_H - 1), radius=5, fill=C_SEL_BORDER)
        d.rounded_rectangle((2, 2, CARD_W - 3, CARD_H - 3), radius=3, fill=C_WHITE)
        d.rounded_rectangle((3, 3, CARD_W - 4, 31), radius=3, fill=C_CREAM)
        d.rectangle((3, 28, CARD_W - 4, 31), fill=C_CREAM)
    else:
        d.rounded_rectangle((0, 0, CARD_W - 1, CARD_H - 1), radius=5, fill=C_BORDER)
        d.rounded_rectangle((1, 1, CARD_W - 2, CARD_H - 2), radius=4, fill=C_FILL)
    return [[m.getpixel((x, y)) for x in range(CARD_W)] for y in range(CARD_H)]


def tile_from(art, x0, y0, phase_xy=None):
    """8x8 tile cut from a card art; outside pixels take the stripe colour of a tile whose (col+row) gives phase_xy."""
    t = []
    for y in range(8):
        row = []
        for x in range(8):
            v = art[y0 + y][x0 + x] if art else 0
            if v == 0:
                ox = phase_xy * 8 if phase_xy is not None else 0
                v = stripe_index(ox + x, y)
            row.append(v)
        t.append(row)
    return t


def fit_icon_palettes():
    """Two shared palettes (indices 3..15) for all icons; 0 = transparent, 1 = card fill, 2 = cream."""
    imgs = {n: ICONS[n]() for n in ICON_ORDER}
    cols = {}
    for n, im in imgs.items():
        cnt = {}
        for y in range(24):
            for x in range(24):
                p = im.getpixel((x, y))
                if p[3] >= 128:
                    c = gba(p)
                    cnt[c] = cnt.get(c, 0) + 1
        cols[n] = cnt
    names = ICON_ORDER
    cands = []
    for mask in range(1 << (len(names) - 1)):
        groups = ([], [])
        for i, n in enumerate(names):
            groups[(mask >> i) & 1 if i < len(names) - 1 else 0].append(n)
        if not groups[1]:
            continue
        sizes = [len(set().union(*[cols[n] for n in g])) for g in groups]
        cands.append((sum(max(0, s - 13) for s in sizes), groups))
    cands.sort(key=lambda c: c[0])
    lo = cands[0][0]
    best = None
    for over, groups in cands:
        if over > lo + 4:
            break
        res = []
        total = 0.0
        for g in groups:
            weight = {}
            for n in g:
                for c, k in cols[n].items():
                    weight[c] = weight.get(c, 0) + k
            pal, cost = ward_reduce(weight, 13)
            res.append(pal)
            total += cost
        if best is None or total < best[0]:
            best = (total, groups, res)
    return imgs, best[1], best[2]


def export():
    GFX.mkdir(parents=True, exist_ok=True)
    norm, sel = card_art(False), card_art(True)
    # chrome tiles: 3 stripe phases, 3 bar tiles, then per style TL x3, T, TR x3, L, R
    tiles = [tile_from(None, 0, 0, p) for p in (0, 1, 2)]
    bar = [[C_BAR] * 8 for _ in range(8)]
    tiles += [bar, [[C_BAR] * 8 for _ in range(7)] + [[C_LINE] * 8], [[C_LINE] * 8] + [[C_BAR] * 8 for _ in range(7)]]
    for art in (norm, sel):
        tiles += [tile_from(art, 0, 0, p) for p in (0, 1, 2)]
        tiles += [tile_from(art, 8, 0)]
        tiles += [tile_from(art, 32, 0, p) for p in (0, 1, 2)]
        tiles += [tile_from(art, 0, 8), tile_from(art, 32, 8)]
    per_row = 8
    rows = []
    for r in range((len(tiles) + per_row - 1) // per_row):
        for y in range(8):
            line = []
            for c in range(per_row):
                i = r * per_row + c
                line += tiles[i][y] if i < len(tiles) else [0] * 8
            rows.append(line)
    save_indexed(GFX / "chrome.png", rows, CHROME)
    # label area (card rows 32..47), normal then selected; 0 = outside
    save_indexed(GFX / "card_label.png", [r[:] for r in norm[32:48]] + [r[:] for r in sel[32:48]], CHROME)
    # OBJ-window mask: the card's shape in a 64x64 sheet
    mask = [[(1 if y < CARD_H and x < CARD_W and norm[y][x] else 0) for x in range(64)] for y in range(64)]
    save_indexed(GFX / "card_mask.png", mask, [(0, 0, 0), (255, 255, 255)])
    # icons in two fitted palettes
    imgs, groups, pals = fit_icon_palettes()
    table = {}
    for gi, (g, pal) in enumerate(zip(groups, pals)):
        full = [(0, 0, 0), gba(TEAL["card"]), (248, 232, 160)] + pal
        strip = []
        for fi, n in enumerate(g):
            table[n] = (gi, fi)
            for y in range(24):
                line = []
                for x in range(24):
                    p = imgs[n].getpixel((x, y))
                    if p[3] < 128:
                        line.append(0)
                    else:
                        c = gba(p)
                        line.append(3 + min(range(len(pal)), key=lambda k: sum((pal[k][j] - c[j]) ** 2 for j in range(3))))
                strip.append(line)
        save_indexed(GFX / f"icons_{'ab'[gi]}.png", strip, full)
    hdr = ["// Generated by jade/tools/startmenu_mock.py (export). Icon strip and frame per JADE_SM_ICON_*.",
           "static const u8 sJadeSmIconStrip[JADE_SM_ICON_COUNT][2] = {"]
    for n in ICON_ORDER:
        hdr.append(f"    [JADE_SM_ICON_{n}] = {{{table[n][0]}, {table[n][1]}}},")
    hdr.append("};")
    (ROOT / "src" / "data" / "jade_start_menu_icons.h").write_text("\n".join(hdr) + "\n", encoding="utf-8", newline="\n")
    # preview of the fitted icons
    prev = Image.new("RGB", (len(ICON_ORDER) * 28 + 4, 28), gba(TEAL["card"]))
    for i, n in enumerate(ICON_ORDER):
        gi, fi = table[n]
        strip = Image.open(GFX / f"icons_{'ab'[gi]}.png").convert("RGBA").crop((0, fi * 24, 24, fi * 24 + 24))
        src = Image.open(GFX / f"icons_{'ab'[gi]}.png").crop((0, fi * 24, 24, fi * 24 + 24))
        for y in range(24):
            for x in range(24):
                if src.getpixel((x, y)):
                    prev.putpixel((4 + i * 28 + x, 2 + y), strip.getpixel((x, y))[:3])
    prev.resize((prev.width * 4, prev.height * 4), Image.NEAREST).save(OUT / "icons_fitted.png")
    print("exported", GFX, [len(p) for p in pals], [len(g) for g in groups])


if __name__ == "__main__":
    import sys
    export() if "export" in sys.argv[1:] else main()
