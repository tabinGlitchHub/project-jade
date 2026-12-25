"""Battle info menu redesign mockups (the L-button "Battle Status" screen): 240x160 screens in the game's own
fonts and palette, for the user to approve before any code.

    py jade/tools/battleinfo_mock.py      -> out/battleinfo_mock/*.png (+ sheet.png at 2x)

Overview: a field bar on top (weather, terrain, rooms, anything that hits every Pokemon), bigger cards that hold
condition icons (screens, hazards, the Pokemon's own states) and a panel on the right that follows the cursor
(ability, item, stat stages as multipliers). Detail: the existing page, tidied. Foes show ??? until an ability or
item is revealed; a consumed item is struck through. Icons: jade/tools/battleinfo_icons.py (the game's own battle
animation sprites with a dark stroke, no tile behind them).

Every text, icon, pip row and bar is registered with its pixel bounds; a screen whose elements overlap fails.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from PIL import Image, ImageDraw

from startmenu_mock import FONTS, _widths, draw_text, text_width, key_icon  # the game's fonts

FONTS["narrower"] = (Image.open(Path(__file__).resolve().parents[2] / "graphics/fonts/latin_small_narrower.png"),
                     _widths("gFontSmallNarrowerLatinGlyphWidths[]"))


def fit(s, width, fonts=("small", "narrow", "narrower")):
    """The widest font that fits, as GetFontIdToFit does in game; the last one if none does."""
    for f in fonts:
        if text_width(s, f) <= width:
            return f
    return fonts[-1]
from battleinfo_icons import icons as load_icons

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "out" / "battleinfo_mock"
ICONS = {k: v[0] for k, v in load_icons().items()}

# battle_status_menu.pal
BG = (161, 183, 138)
INK = (74, 74, 98)
BLUE_D, BLUE, BLUE_L = (41, 123, 180), (57, 148, 222), (131, 197, 222)
ORNG_D, ORNG, ORNG_L = (164, 74, 0), (197, 106, 16), (239, 165, 132)
GRAYBLUE, GRAYORNG = (108, 140, 161), (150, 120, 104)
WHITE, SHADOW, DARK = (255, 255, 255), (99, 99, 99), (56, 56, 56)
CREAM, CREAM_D = (255, 255, 222), (214, 214, 190)
LABEL = (214, 214, 206)
UP, DOWN = (173, 239, 255), (255, 190, 180)


# --- element registry: every drawn thing records its pixel bounds ---------------------------------------------

class Screen:
    def __init__(self, name):
        self.name = name
        self.img = Image.new("RGBA", (240, 160), BG + (255,))
        self.d = ImageDraw.Draw(self.img)
        self.elems = []

    def _reg(self, bbox, what):
        if bbox:
            self.elems.append((bbox, what))

    def blit(self, im, xy, what):
        bb = im.getbbox()
        if bb:
            self._reg((bb[0] + xy[0], bb[1] + xy[1], bb[2] + xy[0], bb[3] + xy[1]), what)
        self.img.alpha_composite(im, xy)

    def text(self, x, y, s, font="small", fg=WHITE, shadow=SHADOW, strike=False):
        layer = Image.new("RGBA", self.img.size, (0, 0, 0, 0))
        x1 = draw_text(layer, x, y, s.replace("'", "’"), font, fg, shadow)
        if strike:
            bb = layer.getbbox()
            mid = (bb[1] + bb[3]) // 2
            ImageDraw.Draw(layer).line((bb[0] - 1, mid, bb[2], mid), fill=(232, 48, 48))
        self._reg(layer.getbbox(), f"text {s!r}")
        self.img.alpha_composite(layer)
        return x1

    def rect(self, box, what):
        self._reg((box[0], box[1], box[2] + 1, box[3] + 1), what)

    def check(self):
        bad = []
        for i, (a, wa) in enumerate(self.elems):
            for b, wb in self.elems[i + 1:]:
                if a[0] < b[2] and b[0] < a[2] and a[1] < b[3] and b[1] < a[3]:
                    bad.append(f"{wa} x {wb}")
        if bad:
            raise SystemExit(f"{self.name}: overlapping elements:\n  " + "\n  ".join(bad))


def box(d, x0, y0, x1, y1, fill, rim, r=3):
    d.rounded_rectangle((x0, y0, x1, y1), radius=r, fill=rim, outline=INK)
    d.rounded_rectangle((x0 + 2, y0 + 2, x1 - 2, y1 - 2), radius=max(r - 1, 1), fill=fill)


def png(path, frame=None, clear=(0,)):
    im = Image.open(ROOT / path)
    rgba = im.convert("RGBA")
    if im.mode == "P":
        px, src = rgba.load(), im.load()
        for y in range(im.height):
            for x in range(im.width):
                if src[x, y] in clear:
                    px[x, y] = (0, 0, 0, 0)
    return rgba.crop(frame) if frame else rgba


def mon_icon(species):
    return png(f"graphics/pokemon/{species}/icon.png", (0, 0, 32, 32))


def chip(i):
    """One status chip from status.png; its cream surround (index 2, also the letters' colour) is cleared by a
    flood fill from the edges so the letters stay."""
    im = Image.open(ROOT / "graphics/battle_interface/status.png").crop((0, i * 8, 24, i * 8 + 8))
    rgba = im.convert("RGBA")
    src, px = im.load(), rgba.load()
    todo = [(x, y) for x in range(24) for y in (0, 7)] + [(x, y) for y in range(8) for x in (0, 23)]
    seen = set()
    while todo:
        x, y = todo.pop()
        if (x, y) in seen or not (0 <= x < 24 and 0 <= y < 8) or src[x, y] not in (0, 2):
            continue
        seen.add((x, y))
        px[x, y] = (0, 0, 0, 0)
        todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    return rgba


STATUS = {k: chip(i)
          for i, k in enumerate(["PSN", "PAR", "SLP", "FRZ", "BRN", "FRB"])}


def type_icon(t):
    return png(f"graphics/types/{t}.png")


def hp_bar(s, x, y, w, frac):
    d = s.d
    d.rectangle((x, y, x + w - 1, y + 4), fill=INK)
    d.rectangle((x + 1, y + 1, x + w - 2, y + 3), fill=(80, 80, 88))
    col = ((88, 208, 128), (40, 160, 72)) if frac > .5 else ((248, 224, 56), (200, 168, 8)) if frac > .2 else ((248, 88, 56), (168, 56, 32))
    fill = max(1, round((w - 2) * frac))
    d.rectangle((x + 1, y + 1, x + fill, y + 3), fill=col[0])
    d.line((x + 1, y + 3, x + fill, y + 3), fill=col[1])
    s.rect((x, y, x + w - 1, y + 4), "hp bar")


PIP_STEP, PIPS_W = 5, 29


def pips(s, x, y, stage):
    """Six pips like the detail page's: blue up arrows for raises, red down arrows for drops."""
    d = s.d
    for i in range(6):
        cx = x + i * PIP_STEP
        if stage > i:
            d.polygon([(cx, y + 4), (cx + 2, y + 1), (cx + 4, y + 4)], fill=(56, 168, 248), outline=(24, 88, 168))
        elif stage < -i:
            d.polygon([(cx, y + 1), (cx + 2, y + 4), (cx + 4, y + 1)], fill=(248, 80, 64), outline=(160, 32, 32))
        else:
            d.point((cx + 2, y + 3), fill=(200, 208, 216))
    s.rect((x, y + 1, x + PIPS_W - 1, y + 4), "pips")


def mult(stage, accuracy=False):
    """The stat multiplier a stage gives: 2/2 base for stats, 3/3 for accuracy and evasion."""
    b = 3 if accuracy else 2
    num, den = (b + stage, b) if stage >= 0 else (b, b - stage)
    v = num / den
    return "×" + (str(int(v)) if v == int(v) else f"{v:.2f}".rstrip("0"))


# --- battle state for the mock (matches the capture: out/shots/battle_info_current) ---------------------------

STATS = ["Attack", "Defense", "Sp. Atk", "Sp. Def", "Speed", "Accuracy", "Evasion"]
SHORT_STATS = ["Atk", "Def", "SpA", "SpD", "Spe", "Acc", "Eva"]
FIELD = [("rain", "Rain", 6), ("electric", "Electric Terrain", 4), ("trickroom", "Trick Room", 2),
         ("gravity", "Gravity", 4)]
FOE_SIDE = ["auroraveil", "toxicspikes1", "stickyweb"]
MY_SIDE = ["reflect", "lightscreen", "tailwind", "safeguard", "stealthrock", "spikes2"]

MONS = {
    "foeL": dict(species="blissey", name="Blissey", g="f", lv=50, hp=(80, 325), status="PSN", side="foe",
                 conds=FOE_SIDE, stages=[0] * 7, ability=None, item=("Leftovers", "known"), types=["fairy"]),
    "foeR": dict(species="blissey", name="Blissey", g="f", lv=50, hp=(162, 325), status="PAR", side="foe",
                 conds=FOE_SIDE + ["confusion", "infatuation"], stages=[0, 0, 0, -6, 0, 0, 0],
                 ability="Natural Cure", item=("Sitrus Berry", "used"), types=["fairy"]),
    "me": dict(species="deoxys", name="Deoxys", g=None, lv=50, hp=(112, 187), status=None, side="me",
               conds=MY_SIDE + ["taunt", "confusion", "leechseed", "perish"], stages=[2, -3, 6, 0, -1, 1, -2],
               ability="Cosmic Reversion", item=("Cosmic Rune", "mine"), types=["psychic"]),
    "meR": dict(species="smeargle", name="Smeargle", g="m", lv=50, hp=(37, 147), status="BRN", side="me",
                conds=MY_SIDE, stages=[0, 4, 0, 0, 0, 0, 0], ability="Own Tempo", item=(None, "mine"),
                types=["normal"]),
}


# --- overview ----------------------------------------------------------------------------------------------

BAR_H = 18
CARD_W, CARD_H = 77, 70
ROW_Y = {"foe": BAR_H, "me": BAR_H + CARD_H + 1}
CARD_X = [1, 79]
PANEL_X = 157
ICON = 14


def field_bar(s, entries):
    s.d.rectangle((0, 0, 239, BAR_H - 1), fill=INK)
    if not entries:
        s.text(6, 1, "No field effects", "small", (200, 200, 210), (40, 40, 56))
        return
    with_names = sum(ICON + 2 + text_width(n, "narrow") + 3 + text_width(str(t), "small") + 7
                     for _, n, t in entries) <= 236
    x = 3
    for k, name, turns in entries:
        s.blit(ICONS[k], (x, 2), k)
        x += ICON + 2
        if with_names:
            x = s.text(x, 1, name, "narrow", WHITE, (40, 40, 56)) + 3
        x = s.text(x, 1, str(turns), "small", (248, 216, 112), (40, 40, 56)) + 7


def card(s, x, y, m, active):
    foe = m["side"] == "foe"
    fill = (ORNG_L if active else ORNG) if foe else (BLUE_L if active else BLUE)
    rim = ORNG_D if foe else BLUE_D
    box(s.d, x, y, x + CARD_W - 1, y + CARD_H - 1, fill, (255, 115, 49) if active else rim)
    sh = rim
    lv = f"Lv{m['lv']}"
    lvw = text_width(lv, "narrow")
    nf = fit(m["name"], CARD_W - 10 - 7 - lvw)
    nx = s.text(x + 4, y + 1, m["name"], nf, WHITE, sh)
    if m["g"]:
        s.text(nx, y + 1, "♂" if m["g"] == "m" else "♀", "small",
               (66, 206, 255) if m["g"] == "m" else (255, 156, 148), sh)
    s.text(x + CARD_W - 5 - lvw, y + 1, lv, "narrow", WHITE, sh)
    s.blit(mon_icon(m["species"]), (x + 2, y + 7), "mon icon")
    hp, mx = m["hp"]
    hp_bar(s, x + 36, y + 16, CARD_W - 40, hp / mx)
    hptxt = f"{hp}/{mx}" if not foe else f"{round(100 * hp / mx)}%"
    s.text(x + CARD_W - 4 - text_width(hptxt, "narrow"), y + 18, hptxt, "narrow", WHITE, sh)
    if m["status"]:
        s.blit(STATUS[m["status"]], (x + 36, y + 30), "status")
    # condition icons, 5 a row, 2 rows; turns are on the detail page
    for i, c in enumerate(m["conds"][:10]):
        s.blit(ICONS[c], (x + 3 + (i % 5) * ICON, y + 40 + (i // 5) * ICON), c)


def panel(s, m, owner):
    foe = m["side"] == "foe"
    box(s.d, PANEL_X, BAR_H, 239, 158, GRAYORNG if foe else GRAYBLUE, ORNG_D if foe else BLUE_D)
    x0, right = PANEL_X + 5, 235
    y = BAR_H + 2
    s.text(x0, y, owner, "narrow", (236, 236, 236), SHADOW)
    y += 11
    for label in ("Ability", "Item"):
        s.text(x0, y, label, "narrow", LABEL, SHADOW)
        y += 9
        if label == "Ability":
            v, struck = m["ability"] or "???", False
        else:
            name, state = m["item"]
            v, struck = ("None", False) if name is None else ("???", False) if state == "hidden" else (name, state == "used")
        s.text(x0 + 1, y, v, fit(v, right - x0 - 1), strike=struck)
        y += 12
    s.d.line((x0, y, right - 1, y), fill=(200, 200, 200) if not foe else (230, 200, 180))
    y += 3
    lab_w = max(text_width(t, "narrow") for t in SHORT_STATS)
    px = x0 + lab_w + 3
    for i, (t, st) in enumerate(zip(SHORT_STATS, m["stages"])):
        s.text(x0, y, t, "narrow", WHITE if st else LABEL, SHADOW)
        pips(s, px, y + 4, st)
        if st:
            v = mult(st, i >= 5)
            s.text(right - text_width(v, "narrow"), y, v, "narrow", UP if st > 0 else DOWN, SHADOW)
        y += 9
    hy = 144
    ax = x0
    s.blit(key_icon("A"), (ax, hy + 4), "key A")
    ax = s.text(ax + 9, hy, "Details", "narrow", WHITE, SHADOW) + 5
    s.blit(key_icon("B"), (ax, hy + 4), "key B")
    s.text(ax + 9, hy, "Back", "narrow", WHITE, SHADOW)


def overview(name, focus, singles=False, field=FIELD):
    s = Screen(name)
    field_bar(s, field)
    slots = {"foe": ["foeR"], "me": ["me"]} if singles else {"foe": ["foeL", "foeR"], "me": ["me", "meR"]}
    for side, keys in slots.items():
        for i, k in enumerate(keys):
            x = (PANEL_X - CARD_W) // 2 if singles else CARD_X[i]
            card(s, x, ROW_Y[side], MONS[k], k == focus)
    m = MONS[focus]
    panel(s, m, {"foe": "Wild Pokémon", "me": "JADE's Pokémon"}[m["side"]])
    s.check()
    return s.img


# --- detail ------------------------------------------------------------------------------------------------

EFFECT_ROWS = {
    "me": [("This Pokémon", None), ("taunt", "Taunted", "2 left"), ("confusion", "Confused", "1-4"),
           ("leechseed", "Leech Seeded", ""), ("perish", "Perish Song", "2 left"), ("crit", "Focus Energy", ""),
           ("Your side", None), ("reflect", "Reflect", "7 left"), ("lightscreen", "Light Screen", "3 left"),
           ("tailwind", "Tailwind", "2 left"), ("safeguard", "Safeguard", "5 left"), ("stealthrock", "Stealth Rock", ""),
           ("spikes2", "Spikes", "2 layers"),
           ("Field", None), ("rain", "Rain", "6 left"), ("electric", "Electric Terrain", "4 left")],
    "foe": [("This Pokémon", None), ("confusion", "Confused", "1-4"), ("infatuation", "Infatuation", ""),
            ("Foe's side", None), ("auroraveil", "Aurora Veil", "4 left"), ("toxicspikes1", "Toxic Spikes", "1 layer"),
            ("stickyweb", "Sticky Web", ""), ("Field", None), ("rain", "Rain", "6 left"),
            ("electric", "Electric Terrain", "4 left"), ("trickroom", "Trick Room", "2 left")],
}
DESCS = {"taunt": "The Pokémon can use only attacking moves.",
         "infatuation": "The Pokémon has a 50% chance of being unable to move while the one that infatuated it is on the field.",
         "confusion": "For 1-4 turns, the Pokémon has a 1-in-3 chance of hurting itself."}
ROW_H, ROWS = 14, 7


def detail(name, key, sel=1, scroll=0):
    s = Screen(name)
    m = MONS[key]
    foe = m["side"] == "foe"
    fill, rim = (ORNG, ORNG_D) if foe else (BLUE, BLUE_D)
    sh = rim
    # header: name, level, types, status, HP
    box(s.d, 1, 1, 118, 50, fill, rim)
    nx = s.text(6, 2, m["name"], "normal", WHITE, sh)
    if m["g"]:
        s.text(nx + 1, 2, "♂" if m["g"] == "m" else "♀", "normal",
               (66, 206, 255) if m["g"] == "m" else (255, 156, 148), sh)
    lv = f"Lv{m['lv']}"
    s.text(114 - text_width(lv, "small"), 3, lv, "small", WHITE, sh)
    s.blit(mon_icon(m["species"]), (3, 16), "mon icon")
    for i, t in enumerate(m["types"]):
        s.blit(type_icon(t), (38 + i * 34, 18), f"type {t}")
    if m["status"]:
        s.blit(STATUS[m["status"]], (38 + 34 * len(m["types"]), 22), "status")
    hp, mx = m["hp"]
    s.text(38, 33, "HP", "narrow", (248, 224, 112), sh)
    hptxt = f"{hp}/{mx}" if not foe else f"{round(100 * hp / mx)}%"
    tx = 114 - text_width(hptxt, "narrow")
    hp_bar(s, 50, 38, tx - 52, hp / mx)
    s.text(tx, 33, hptxt, "narrow", WHITE, sh)
    # ability + item
    box(s.d, 1, 52, 118, 79, GRAYORNG if foe else GRAYBLUE, rim)
    s.text(6, 53, "Ability", "narrow", LABEL, SHADOW)
    a = m["ability"] or "???"
    s.text(40, 53, a, fit(a, 74))
    s.text(6, 64, "Item", "narrow", LABEL, SHADOW)
    iname, state = m["item"]
    v = "None" if iname is None else "???" if state == "hidden" else iname
    s.text(40, 64, v, fit(v, 74), strike=state == "used")
    # stats: label, pips, multiplier
    box(s.d, 1, 81, 118, 158, fill, rim)
    s.blit(key_icon("L"), (6, 85), "key L")
    s.blit(key_icon("R"), (99, 85), "key R")
    s.text(34, 81, "Stat changes", "narrow", WHITE, sh)
    lab_w = max(text_width(t, "narrow") for t in STATS)
    px = 6 + lab_w + 4
    y = 94
    for i, (t, st) in enumerate(zip(STATS, m["stages"])):
        s.text(6, y, t, "narrow", WHITE if st else (220, 228, 236), sh)
        pips(s, px, y + 4, st)
        if st:
            v = mult(st, i >= 5)
            s.text(114 - text_width(v, "narrow"), y, v, "narrow", UP if st > 0 else DOWN, sh)
        y += 9
    # effects list: icon, name, turns
    box(s.d, 120, 1, 238, 104, GRAYORNG if foe else GRAYBLUE, rim)
    rows = EFFECT_ROWS[m["side"]]
    y = 4
    for i, r in enumerate(rows[scroll:scroll + ROWS]):
        idx = scroll + i
        if r[1] is None:
            s.d.rectangle((124, y + 3, 231, y + 11), fill=rim)
            s.text(127, y + 1, r[0], "narrow", (255, 240, 200), SHADOW)
        else:
            k, nm, t = r
            if idx == sel:
                s.d.rounded_rectangle((123, y, 231, y + ROW_H - 1), radius=2, fill=(152, 180, 200), outline=WHITE)
            s.blit(ICONS[k], (124, y), k)
            tw = text_width(t, "narrow") + 3 if t else 0
            s.text(140, y, nm, fit(nm, 229 - tw - 140))
            if t:
                s.text(230 - text_width(t, "narrow"), y, t, "narrow", (248, 224, 112), SHADOW)
        y += ROW_H
    total = len(rows)
    s.d.rectangle((234, 4, 235, 100), fill=(140, 160, 176))
    h = max(8, 96 * ROWS // total)
    top = 4 + (96 - h) * scroll // max(1, total - ROWS)
    s.d.rectangle((234, top, 235, top + h), fill=WHITE)
    s.rect((234, 4, 235, 100), "scrollbar")
    # description
    box(s.d, 120, 106, 238, 158, CREAM, rim)
    desc = DESCS.get(rows[sel][0], "")
    for font, step, most in (("small", 11, 4), ("narrow", 9, 5)):  # long texts drop to the narrow font
        words, line, lines = desc.split(), "", []
        for w in words:
            t = (line + " " + w).strip()
            if text_width(t, font) > 110:
                lines.append(line)
                line = w
            else:
                line = t
        lines.append(line)
        if len(lines) <= most:
            break
    for i, ln in enumerate(lines[:most]):
        s.text(125, 107 + i * step, ln, font, DARK, CREAM_D)
    s.check()
    return s.img


def sheet(images, captions, scale=2, cols=2):
    w, h = 240 * scale, 160 * scale
    cap = 22
    rows = (len(images) + cols - 1) // cols
    out = Image.new("RGB", (cols * (w + 8) + 8, rows * (h + cap + 8) + 8), (24, 26, 32))
    d = ImageDraw.Draw(out)
    for i, (im, c) in enumerate(zip(images, captions)):
        x, y = 8 + (i % cols) * (w + 8), 8 + (i // cols) * (h + cap + 8)
        d.text((x, y + 4), c, fill=(230, 230, 235))
        out.paste(im.convert("RGB").resize((w, h), Image.NEAREST), (x, y + cap))
    return out


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    shots = [
        (overview("1", "me"), "1. Overview, cursor on your Deoxys: right panel = its ability, item, stat multipliers"),
        (overview("2", "foeR"), "2. Cursor on a foe: revealed ability shown, the eaten Sitrus Berry struck through"),
        (overview("3", "foeL"), "3. The other foe: ability not revealed yet = ???, Leftovers seen"),
        (overview("4", "me", singles=True, field=[("sun", "Sun", 3)]), "4. A single battle: field bar with names when they fit"),
        (detail("5", "me", sel=1), "5. Detail (A): effects grouped This Pokemon / Your side / Field"),
        (detail("6", "foeR", sel=2), "6. Detail of a foe: ??? until revealed, item struck through when used"),
    ]
    for i, (im, _) in enumerate(shots, 1):
        im.convert("RGB").save(OUT / f"{i}.png")
    sheet([x[0] for x in shots], [x[1] for x in shots]).save(OUT / "sheet.png")
    print("wrote", OUT / "sheet.png")


if __name__ == "__main__":
    main()
