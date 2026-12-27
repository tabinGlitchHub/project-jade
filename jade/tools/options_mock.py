"""Options menu mockups (goal 24): 240x160 screens in the game's fonts and the start menu's teal style, for the user
to approve before any code.

    py jade/tools/options_mock.py            -> out/options_mock/*.png
    py jade/tools/options_mock.py export     -> graphics/jade/options/*.png (the 16x16 tab icons)
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from PIL import Image, ImageDraw

from pixel_icon import *  # noqa: F401,F403
from startmenu_mock import JADE_THEMES, draw_text, key_icon, rounded, sheet, text_width

OUT = Path(__file__).resolve().parents[2] / "out" / "options_mock"
TH = JADE_THEMES["Teal jade (blue-green)"]
WHITE_ = (255, 255, 255)
ORANGE, CREAM, INK = (248, 160, 32), (255, 232, 160), (40, 40, 48)
GREY, GREY_SH = (128, 152, 152), (200, 224, 224)
VALUE, VALUE_SH = (200, 72, 16), (248, 208, 152)


# --- 16x16 tab icons ----------------------------------------------------------------------------------------

def _crop(i):
    return i.image().crop((0, 0, 16, 16))


def ic_game():
    i = Icon().shade(ell(1, 1, 14, 14), WHITE)
    i.shade(ell(1, 1, 14, 14) & rect(0, 0, 15, 7), RED).solid(rect(1, 7, 14, 8), OUTLINE)
    return _crop(i.solid(ell(5, 5, 10, 10), OUTLINE).solid(ell(6, 6, 9, 9), (255, 255, 255)))


def ic_battle():
    a = poly([(2, 1), (4, 1), (13, 10), (11, 12), (2, 3)])
    b = {(15 - x, y) for x, y in a}
    i = Icon().shade(a, STEEL).shade(b, WHITE)
    return _crop(i.shade(rect(2, 11, 4, 13) | rect(11, 11, 13, 13), BROWN))


def ic_controls():
    i = Icon().shade(rrect(1, 3, 14, 12, 3), SILVER)
    i.solid(rect(3, 7, 7, 8) | rect(5, 5, 5, 10) | rect(4, 5, 6, 10), (56, 64, 88))
    return _crop(i.solid(rect(9, 8, 10, 9), RED[1]).solid(rect(12, 6, 12, 7) | rect(11, 6, 12, 7), RED[1]))


def ic_display():
    i = Icon().shade(rrect(1, 2, 14, 11, 1), STEEL).shade(rect(3, 4, 12, 9), CYAN)
    return _crop(i.solid(rect(4, 5, 9, 5) | rect(4, 7, 7, 7), (255, 255, 255)).shade(rect(5, 12, 10, 13), STEEL))


def ic_sound():
    i = Icon().shade(ell(1, 9, 6, 13) | ell(8, 8, 13, 12) | rect(5, 2, 6, 11) | rect(12, 1, 13, 10)
                     | poly([(5, 2), (13, 1), (13, 4), (5, 5)]), YELLOW)
    return _crop(i)


def ic_run():
    i = Icon().shade(rect(3, 1, 4, 14), BROWN)
    return _crop(i.shade(poly([(5, 2), (13, 2), (11, 5), (13, 8), (5, 8)]), GREEN))


def lock(img, x, y):
    d = ImageDraw.Draw(img)
    d.rectangle((x + 1, y, x + 5, y + 4), outline=GREY)
    d.rectangle((x, y + 3, x + 6, y + 8), fill=GREY)
    d.rectangle((x + 3, y + 5, x + 3, y + 6), fill=TH["card"])


# --- the settings -------------------------------------------------------------------------------------------
# (label, choices, shown choice, two help lines for that choice); a choice list of ints is a volume bar.

ON_OFF, OFF_ON = ["ON", "OFF"], ["OFF", "ON"]
PAGES = [
    ("GAME", ic_game, [
        ("FOLLOWER", ON_OFF, 0, "Your first POKéMON walks behind you."),
        ("NICKNAMES", ["ASK", "SKIP"], 0, "Ask for a nickname after each catch.", "NUZLOCKE runs always ask."),
        ("REPEL", ["ASK", "AUTO"], 1, "When a REPEL runs out, the next one", "is used without asking."),
        ("EVOLVE NOTICE", ON_OFF, 0, "Show who can evolve after a battle."),
        ("AUTOSAVE", OFF_ON, 0, "Save only from the START menu."),
    ]),
    ("BATTLE", ic_battle, [
        ("ANIMATIONS", ["x1", "x2", "x4", "x8", "OFF"], 2, "Battle animations play four times", "as fast, without sound effects."),
        ("BATTLE STYLE", ["SHIFT", "SET"], 0, "Offer a switch when a foe faints."),
        ("BATTLE TEXT", ["NORMAL", "FAST"], 1, "Shorter waits after battle messages."),
        ("EFFECTIVENESS", ["OFF", "SEEN", "ALWAYS"], 1, "Show how well a move works on", "POKéMON you have seen before."),
        ("TYPE ICONS", ["OFF", "CAUGHT", "SEEN", "ALWAYS"], 0, "Never show a foe's types."),
        ("FOE HP", ["BAR", "PERCENT"], 0, "Show a foe's HP as a bar only."),
    ]),
    ("CONTROLS", ic_controls, [
        ("BUTTON MODE", ["NORMAL", "LR", "L=A"], 0, "The usual buttons."),
        ("AUTO RUN", OFF_ON, 1, "Run without holding B.", "Hold B to walk."),
        ("BIKE", ["MACH", "ACRO"], 1, "Ride the ACRO BIKE: hops and", "wheelies on narrow rails."),
        ("B IN BATTLE", ["NOTHING", "RUN"], 1, "B moves the cursor to RUN", "in wild battles."),
        ("R IN BATTLE", ["BALL", "OFF"], 0, "R throws the last used BALL."),
    ]),
    ("DISPLAY", ic_display, [
        ("TEXT SPEED", ["SLOW", "MID", "FAST", "INSTANT"], 2, "Messages print quickly."),
        ("AUTO TEXT", OFF_ON, 0, "Messages wait for a button."),
        ("FRAME", [f"TYPE {n}" for n in range(1, 21)], 4, "The border of windows and menus."),
        ("POKéMON SIZES", ON_OFF, 0, "Draw each POKéMON at its own size."),
        ("DAY TINT", ["FULL", "SOFT", "OFF"], 1, "Evenings and nights are tinted", "half as strongly."),
    ]),
    ("SOUND", ic_sound, [
        ("OUTPUT", ["MONO", "STEREO"], 1, "For headphones or two speakers."),
        ("MUSIC", 10, 7, "The volume of the music."),
        ("SOUND EFFECTS", 10, 10, "The volume of effects and cries."),
        ("LOW HP ALARM", ["ON", "ONCE", "OFF"], 1, "Beep a few times when HP is low,", "then stay quiet."),
    ]),
    ("RUN", ic_run, [
        ("DIFFICULTY", ["EASY", "NORMAL", "HARD", "RADICAL"], 2, "Set for this run. Press A to read", "what it changes."),
        ("NUZLOCKE", OFF_ON, 1, "Set for this run. Press A to read", "the rules."),
        ("DEXNAV", OFF_ON, 1, "Set for this run. Press A to read", "how to use it."),
        ("LEVEL CAP", OFF_ON, 1, "No EXP. past the next Leader's level.", "Always on in HARD and RADICAL."),
        ("PARTY EXP.", OFF_ON, 0, "Only POKéMON that battled, or hold", "an EXP. SHARE, get EXP. Points."),
        ("SLEEP CLAUSE", OFF_ON, 0, "Any number of POKéMON can sleep."),
        ("BATTLE ITEMS", ["ON", "OFF"], 1, "No BAG in TRAINER battles.", "Always off in HARD and RADICAL."),
        ("INVERSE TYPES", OFF_ON, 0, "The usual type chart."),
    ]),
]
ICON_IMG = {p[0]: p[1]() for p in PAGES}


PHASE = 0  # how far the stripes have slid, 0-11 px (animated())


def stripes():
    img = Image.new("RGB", (240, 160))
    for y in range(160):
        for x in range(240):
            img.putpixel((x, y), TH["stripes"][0 if ((x + y + PHASE) // 6) % 2 else 1])
    return img


def arrow(d, x, y, left, c):
    for k in range(4):
        cx = x + k if left else x + 3 - k
        d.line((cx, y - k, cx, y + k), fill=c)


def fit(s, w, fonts):
    for f in fonts:
        if text_width(s, f) <= w:
            return f
    raise SystemExit(f"too wide for {w}: {s!r}")


def row(img, x0, x1, y, r, on, locked, field_w):
    d = ImageDraw.Draw(img)
    label, choices, cur = r[:3]
    if on:
        rounded(d, (x0, y, x1, y + 15), 3, CREAM, ORANGE)
    lab_x, mid = x0 + 6, x1 - 8 - field_w // 2
    fonts = ("normal", "small", "narrow")
    f = fit(label, x1 - field_w - 14 - lab_x, fonts)
    grey = locked and not on
    draw_text(img, lab_x, y, label, f, GREY if grey else INK if on else TH["label"], GREY_SH if grey else (216, 200, 152) if on else TH["label_shadow"])
    if isinstance(choices, int):
        bx = mid - 5 * choices // 2
        for k in range(choices):
            h = 3 + k * 6 // (choices - 1)
            d.rectangle((bx + k * 5, y + 12 - h, bx + k * 5 + 3, y + 12), fill=(VALUE if on else TH["border"]) if k < cur else (176, 200, 200))
    else:
        v = choices[cur]
        fv = fit(v, field_w - 14, fonts)
        c, s = (GREY, GREY_SH) if grey else (VALUE, VALUE_SH) if on and not locked else (TH["border"], TH["label_shadow"])
        draw_text(img, mid - text_width(v, fv) // 2, y - (2 if on and not locked else 0), v, fv, c, s)
        if on and not locked and len(choices) <= 5:
            px = mid - (len(choices) * 6 - 2) // 2
            for k in range(len(choices)):
                d.rectangle((px + k * 6, y + 13, px + k * 6 + 3, y + 13), fill=VALUE if k == cur else (216, 184, 112))
    if locked:
        lock(img, x1 - 10, y + 3)
    elif on:
        arrow(d, mid - field_w // 2, y + 7, True, VALUE)
        arrow(d, mid + field_w // 2 - 4, y + 7, False, VALUE)


def help_box(img, r, y=122):
    d = ImageDraw.Draw(img)
    d.rectangle((0, y, 239, 159), fill=TH["bar"])
    d.line((0, y, 239, y), fill=TH["bar_line"])
    for k, line in enumerate(r[3:5]):
        line = line.replace("'", "’")
        draw_text(img, 10, y + 3 + k * 16, line, fit(line, 222, ("normal", "small")), WHITE_, TH["bar_shadow"])


def rows_panel(img, x0, x1, y0, rows, sel, locked, n, field_w):
    d = ImageDraw.Draw(img)
    rounded(d, (x0, y0, x1, y0 + n * 16 + 1), 4, TH["card"], TH["border"])
    scroll = max(0, min(sel - n + 2, len(rows) - n)) if len(rows) > n else 0
    more = len(rows) > n
    inner = x1 - (9 if more else 2)
    for k, r in enumerate(rows[scroll:scroll + n]):
        lk = r[0] in locked if isinstance(locked, set) else locked
        row(img, x0 + 2, inner, y0 + 1 + k * 16, r, scroll + k == sel, lk, field_w)
    if more:
        h = n * 16 - 6
        d.rectangle((x1 - 5, y0 + 4, x1 - 3, y0 + 4 + h), fill=TH["label_shadow"])
        a = y0 + 4 + h * scroll // len(rows)
        d.rectangle((x1 - 5, a, x1 - 3, a + h * n // len(rows)), fill=TH["border"])


def layout_a(page, sel):
    """Tabs along the top: L/R change page, the open tab spells its name."""
    img = stripes()
    d = ImageDraw.Draw(img)
    d.rectangle((0, 0, 239, 21), fill=TH["bar"])
    for key, x in (("L", 3), ("R", None)):
        k = key_icon(key)
        img.paste(k, (x if x is not None else 237 - k.width, 7), k)
    x = 21
    for i, (name, _, rows) in enumerate(PAGES):
        w = 91 if i == page else 21
        if i == page:
            rounded(d, (x, 2, x + w - 2, 26), 4, TH["card"], TH["border"])
            tw = text_width(name)
            tx = x + (w - 20 - tw) // 2
            img.paste(ICON_IMG[name], (tx, 4), ICON_IMG[name])
            draw_text(img, tx + 20, 4, name, "normal", INK, TH["label_shadow"])
        else:
            rounded(d, (x, 3, x + w - 2, 26), 4, TH["border"], TH["bar_line"])
            img.paste(ICON_IMG[name], (x + 2, 4), ICON_IMG[name])
        x += w
    d.rectangle((0, 22, 239, 26), fill=TH["stripes"][0])
    for y in range(22, 27):
        for xx in range(240):
            img.putpixel((xx, y), TH["stripes"][0 if ((xx + y + PHASE) // 6) % 2 else 1])
    d.line((0, 22, 239, 22), fill=TH["bar_line"])
    rows = PAGES[page][2]
    rows_panel(img, 4, 235, 24, rows, sel, PAGES[page][0] == "RUN", 6, 88)
    help_box(img, rows[sel])
    return img


def layout_b(page, sel):
    """Named list of pages on the left, that page's rows on the right."""
    img = stripes()
    d = ImageDraw.Draw(img)
    d.rectangle((0, 0, 71, 121), fill=TH["bar"])
    for i, (name, _, _) in enumerate(PAGES):
        y = 2 + i * 20
        if i == page:
            rounded(d, (2, y, 69, y + 18), 4, TH["card"], ORANGE if sel is None else TH["border"])
        img.paste(ICON_IMG[name], (5, y + 2), ICON_IMG[name])
        draw_text(img, 23, y + 1, name, fit(name, 45, ("small", "narrow")), INK if i == page else WHITE_, TH["label_shadow"] if i == page else TH["bar_shadow"])
    rows = PAGES[page][2]
    rows_panel(img, 74, 237, 12, rows, sel, PAGES[page][0] == "RUN", 6, 66)
    help_box(img, rows[sel])
    return img


STEPS = ["DIFFICULTY", "NUZLOCKE", "LEVELING", "BATTLE RULES", "READY?"]
RUN = {r[0]: r for r in PAGES[-1][2]}
TIERS = [("EASY", "Weaker trainers: lower levels and", "no IVs. All else as in NORMAL."),
         ("NORMAL", "The original game: vanilla", "trainers, no level caps."),
         ("HARD", "Tougher, smarter trainers. Level", "caps, SET style, no bag vs. trainers."),
         ("RADICAL", "HARD rules, even stronger trainers", "and lower level caps. Unfair!")]


def setting(name, cur, *text):
    return (name, RUN[name][1], cur, *text)


def step_screen(step, help_lines, hints):
    """Header with the step's name and progress, help box, key hints."""
    img = stripes()
    d = ImageDraw.Draw(img)
    d.rectangle((0, 0, 239, 21), fill=TH["bar"])
    d.line((0, 22, 239, 22), fill=TH["bar_line"])
    img.paste(ICON_IMG["RUN"], (6, 3), ICON_IMG["RUN"])
    draw_text(img, 26, 3, STEPS[step], "normal", WHITE_, TH["bar_shadow"])
    for k in range(len(STEPS)):
        x = 172 + k * 13
        rounded(d, (x, 8, x + 9, 13), 2, ORANGE if k == step else TH["card"] if k < step else TH["border"])
    d.rectangle((0, 108, 239, 159), fill=TH["bar"])
    d.line((0, 108, 239, 108), fill=TH["bar_line"])
    for k, line in enumerate(help_lines):
        line = line.replace("'", "’")
        draw_text(img, 10, 110 + k * 16, line, fit(line, 222, ("normal", "small")), WHITE_, TH["bar_shadow"])
    x = 10
    for key, label in hints:
        k = key_icon(key)
        img.paste(k, (x, 147), k)
        x = draw_text(img, x + k.width + 3, 144, label, "small", TH["card"], TH["bar_shadow"]) + 10
    return img, d


def step_difficulty(cur):
    img, d = step_screen(0, TIERS[cur][1:], [("A", "NEXT"), ("START", "SKIP TO THE END")])
    rounded(d, (50, 30, 189, 101), 4, TH["card"], TH["border"])
    for k, t in enumerate(TIERS):
        y = 34 + k * 16
        if k == cur:
            rounded(d, (52, y, 187, y + 15), 3, CREAM, ORANGE)
        draw_text(img, 120 - text_width(t[0]) // 2, y, t[0], "normal", INK if k == cur else TH["label"], (216, 200, 152) if k == cur else TH["label_shadow"])
    return img


def step_rows(step, rows, sel, locked=()):
    img, d = step_screen(step, rows[sel][3:5], [("A", "NEXT"), ("B", "BACK"), ("START", "SKIP TO THE END")])
    top = 64 - len(rows) * 10
    for k, r in enumerate(rows):
        y = top + k * 21
        if k != sel:
            rounded(d, (12, y, 227, y + 15), 3, TH["card"], TH["border"])
        row(img, 12, 227, y, r, k == sel, r[0] in locked, 88)
    return img


def step_summary(values):
    img, d = step_screen(4, ("Begin with these settings? They", "can't be changed during the run."), [("A", "START THE GAME"), ("B", "BACK")])
    rounded(d, (4, 30, 235, 99), 4, TH["card"], TH["border"])
    d.line((119, 34, 119, 95), fill=TH["label_shadow"])
    for k, (name, v) in enumerate(values):
        x, y = 10 + 116 * (k // 4), 33 + 16 * (k % 4)
        draw_text(img, x, y, name, "small", TH["label"], TH["label_shadow"])
        draw_text(img, x + 104 - text_width(v, "small"), y, v, "small", VALUE, VALUE_SH)
    return img


def new_game():
    hard = {"LEVEL CAP", "BATTLE ITEMS"}
    return [
        step_difficulty(2),
        step_rows(1, [setting("NUZLOCKE", 0, "Play without NUZLOCKE rules.")], 0),
        step_rows(1, [setting("NUZLOCKE", 1, "Fainted POKéMON are lost, one catch", "per area. A whiteout ends the run."),
                      setting("DEXNAV", 1, "", "")], 0),
        step_rows(2, [setting("LEVEL CAP", 1, "", ""), setting("PARTY EXP.", 1, "The whole party gets EXP. Points", "from every battle.")], 1, hard),
        step_rows(3, [setting("BATTLE ITEMS", 1, "", ""), setting("SLEEP CLAUSE", 1, "Only one POKéMON on each side can", "be put to sleep at a time."),
                      setting("INVERSE TYPES", 0, "", "")], 1, hard),
        step_summary([("DIFFICULTY", "HARD"), ("NUZLOCKE", "ON"), ("DEXNAV", "ON"), ("LEVEL CAP", "ON"),
                      ("PARTY EXP.", "ON"), ("BATTLE ITEMS", "OFF"), ("SLEEP CLAUSE", "ON"), ("INVERSE TYPES", "OFF")]),
    ]


def animated(path, ms=200):
    """The stripes sliding 1 px every 12 game frames (200 ms); 12 px is one full period, so the loop is seamless."""
    global PHASE
    frames = []
    for PHASE in range(12):
        a, b = layout_a(3, 4), step_rows(3, [setting("BATTLE ITEMS", 1, "", ""),
                                             setting("SLEEP CLAUSE", 1, "Only one POKéMON on each side can", "be put to sleep at a time."),
                                             setting("INVERSE TYPES", 0, "", "")], 1, {"LEVEL CAP", "BATTLE ITEMS"})
        frames.append(sheet([a, b], ["Options", "New game settings"]))
    PHASE = 0
    pal = frames[0].quantize(64, dither=Image.Dither.NONE)
    frames = [f.quantize(palette=pal, dither=Image.Dither.NONE) for f in frames]
    frames[0].save(path, save_all=True, append_images=frames[1:], duration=ms, loop=0)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    a = [layout_a(0, 2), layout_a(1, 0), layout_a(2, 1), layout_a(3, 4), layout_a(4, 1), layout_a(5, 3)]
    caps = [f"A - {p[0]}" for p in PAGES]
    b = [layout_b(1, 0), layout_b(2, 1), layout_b(4, 1), layout_b(5, 3)]
    sheet(a, caps).save(OUT / "layout_a.png")
    sheet(b, ["B - BATTLE", "B - CONTROLS", "B - SOUND", "B - RUN"]).save(OUT / "layout_b.png")
    sheet(new_game(), ["1 Difficulty", "2 Nuzlocke off: one question", "2 Nuzlocke on: DexNav appears", "3 Leveling (Hard locks the cap)",
          "4 Battle rules", "5 Check and start"]).save(OUT / "new_game.png")
    animated(OUT / "stripes.gif")


def export():
    """Each tab icon is a 16x16 sprite with its own palette (index 0 = transparent)."""
    gfx = OUT.parents[1] / "graphics" / "jade" / "options"
    gfx.mkdir(parents=True, exist_ok=True)
    for name, im in ICON_IMG.items():
        px = [[im.getpixel((x, y)) for x in range(16)] for y in range(16)]
        cols = sorted({gba(p) for r in px for p in r if p[3] >= 128})
        if len(cols) > 15:
            raise SystemExit(f"{name}: {len(cols)} colours")
        rows = [[1 + cols.index(gba(p)) if p[3] >= 128 else 0 for p in r] for r in px]
        save_indexed(gfx / f"{name.lower()}.png", rows, [(0, 0, 0)] + cols)
        print(name, len(cols), "colours")


if __name__ == "__main__":
    export() if "export" in sys.argv[1:] else main()
