"""G13-o: the Sky Trainers' rides on the soaring map: each trainer stands on their ace (user, 2027-01-01: "add the trainer's
ace flying pokemon under them"; "put them in sprite editor the same way you did for surf sprites so I can manually correct
them, use the same z axis rule as surf sprites, trainer is above pokemon on z axis in side and back/up facing sprites, and
below in front/down facing").

The aces are every stage the Sky Trainers' aces reach at the Badges' levels (src/data/jade_sky_trainers.h, the last slot;
levels in src/jade_sky_trainers.c). Each gets eight 32x32 frames in its own overworld palette: down, up, left, right, each
with the wings up and down (the overworld sheet's frames; right is left flipped unless the sheet has its own). The trainer
(Emerald's Cooltrainer overworld sprites MAN_3 / WOMAN_5, recoloured below to the battle sprites) stands at an offset per
direction: drawn behind the ace facing down, in front of it otherwise.

Hand edits come from `jade.py surfedit`'s /sky page, saved in jade/input/sky_edits.json:
  {SPECIES_X: {"rider": {dir: [dx, dy]}, "pixels": {frame: [[x, y, palette index], ...]}}}
dir is S N W E; frame is S0 S1 N0 N1 W0 W1 E0 E1; (dx, dy) is the trainer's 16x32 frame's top left in the ace's 32x32 frame.

`py jade/tools/sky_mounts.py --apply` writes graphics/jade_soar/sky_mounts/<species>.png and src/data/jade_sky_mounts.h.
"""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import surf_mounts as sm  # noqa: E402  (overworld sheets and palettes)

ROOT = sm.ROOT
EDITS = ROOT / "jade" / "input" / "sky_edits.json"
TRAINERS_H = ROOT / "src" / "data" / "jade_sky_trainers.h"
GAME_GFX = ROOT / "graphics" / "jade_soar" / "sky_mounts"
GAME_HEADER = ROOT / "src" / "data" / "jade_sky_mounts.h"
ACE_LEVELS = [32, 36, 40, 45, 60]           # src/jade_sky_trainers.c sAceLevels
DIRS = ["S", "N", "W", "E"]
FRAMES = [d + p for d in DIRS for p in "01"]
DEFAULT_RIDER = [8, -19]                    # centred, standing on the back: the trainer's middle 19 px above the ace's
RIDER_GFX = {False: ROOT / "graphics/object_events/pics/people/man_3.png", True: ROOT / "graphics/object_events/pics/people/woman_5.png"}

# The Cooltrainers' shared palette (npc_2) recoloured to the Sky Trainers' battle sprites: 1-4 skin and 15 black stay;
# the red outfit (8-10) takes each one's blues. Male: sandy hair (5-7), navy outlines (13), a pale blue chest (14).
# Female: light blue shoes (5-7), her brown hair (11-13) and white (14) as they were. GBA colours (0-31).
RIDER_PAL = {
    False: [(14, 24, 20), (31, 26, 22), (31, 24, 18), (27, 18, 14), (15, 8, 8), (29, 24, 17), (25, 18, 11), (16, 10, 5),
            (12, 20, 29), (5, 11, 22), (2, 5, 13), (19, 12, 9), (13, 6, 6), (2, 3, 7), (22, 25, 30), (0, 0, 0)],
    True: [(14, 24, 20), (31, 26, 22), (31, 24, 18), (27, 18, 14), (15, 8, 8), (28, 29, 31), (18, 24, 29), (7, 12, 19),
           (22, 28, 31), (13, 22, 29), (5, 12, 22), (19, 12, 9), (13, 6, 6), (6, 0, 3), (31, 31, 31), (0, 0, 0)],
}


def trainers() -> list[dict]:
    """Each Sky Trainer: name, female, and its ace's line [(species, level it's reached), ...]."""
    text = TRAINERS_H.read_text(encoding="utf-8")
    out = []
    for m in re.finditer(r"\{TRAINER_JADE_SKY_(\w+), (TRUE|FALSE),.*?\{\n(.*?)\n    \}\},", text, re.S):
        lines = [l.strip() for l in m.group(3).split("\n") if l.strip().startswith("LINE")]
        ace = lines[-1]
        a = re.match(r"LINE(\d)\((.*)\)", ace)
        args = [x.strip() for x in a.group(2).split(",")]
        n = int(a.group(1))
        line = [("SPECIES_" + args[0], 0)]
        if n >= 2:
            line.append(("SPECIES_" + args[2], int(args[1])))
        if n >= 3:
            line.append(("SPECIES_" + args[4], int(args[3])))
        out.append({"name": m.group(1), "female": m.group(2) == "TRUE", "line": line})
    return out


def aces() -> dict[str, dict]:
    """SPECIES_X -> {"trainer": name, "female": bool}: every stage an ace is at some Badge count."""
    out = {}
    for t in trainers():
        for level in ACE_LEVELS:
            sp = [s for s, at in t["line"] if level >= at][-1]
            out.setdefault(sp, {"trainer": t["name"], "female": t["female"]})
    return out


def load_edits() -> dict:
    return json.loads(EDITS.read_text(encoding="utf-8")) if EDITS.exists() else {}


def base_frames(species: str):
    """The eight frames (palette indices, 32x32 each) before hand edits, and the palette (16 RGB)."""
    e = sm.species_sprites()[species]
    assert e["size"] == 32, species
    _, idx, colors = sm.load_frames(e["png"], e["pal"], 32)
    n = len(idx)
    own_e = n >= 8
    out = {}
    for d, first in (("S", 0), ("N", 2), ("W", 4), ("E", 6 if own_e else 4)):
        for p in (0, 1):
            f = idx[min(first + p, n - 1)].copy()
            if d == "E" and not own_e:
                f = f.transpose(Image.FLIP_LEFT_RIGHT)
            out[d + str(p)] = list(f.tobytes())
    return out, [tuple(c) for c in colors[:16]]


def frames(species: str, edits: dict | None = None):
    """The eight frames with the hand edits drawn in."""
    base, colors = base_frames(species)
    edits = (edits if edits is not None else load_edits()).get(species, {})
    for key, pixels in edits.get("pixels", {}).items():
        if key in base:
            for x, y, i in pixels:
                if 0 <= x < 32 and 0 <= y < 32 and 0 <= i < 16:
                    base[key][y * 32 + x] = i
    return base, colors


def rider(species: str, edits: dict | None = None) -> dict:
    e = (edits if edits is not None else load_edits()).get(species, {}).get("rider", {})
    return {d: list(e.get(d, DEFAULT_RIDER)) for d in DIRS}


def rider_frames(female: bool) -> dict:
    """The trainer's three 16x32 frames (down, up, left) as palette indices, and the recoloured palette (8-bit RGB)."""
    im = Image.open(RIDER_GFX[female])
    px = im.tobytes()
    fr = [[px[y * im.width + f * 16 + x] for y in range(32) for x in range(16)] for f in range(3)]
    return {"frames": fr, "palette": [[c * 8 + c // 4 for c in col] for col in RIDER_PAL[female]]}


def apply_to_game() -> list[str]:
    log = []
    GAME_GFX.mkdir(parents=True, exist_ok=True)
    edits = load_edits()
    table = aces()
    keep = set()
    entries = []
    for sp in sorted(table):
        key = sp.removeprefix("SPECIES_").lower()
        fr, colors = frames(sp, edits)
        im = Image.new("P", (32 * 8, 32), 0)
        im.putpalette([v for c in colors for v in c] + [0] * 3 * (256 - len(colors)))
        for i, k in enumerate(FRAMES):
            tile = Image.new("P", (32, 32), 0)
            tile.putdata(fr[k])
            im.paste(tile, (i * 32, 0))
        path = GAME_GFX / f"{key}.png"
        old = path.read_bytes() if path.exists() else None
        im.save(path)
        if path.read_bytes() != old:
            log.append(f"graphics/jade_soar/sky_mounts/{key}.png")
        keep.add(path.name)
        r = rider(sp, edits)
        entries.append((sp, key, r))
    for old in GAME_GFX.glob("*.png"):
        if old.name not in keep:
            old.unlink()
            log.append(f"removed {old.name}")

    name = lambda key: "".join(w.capitalize() for w in key.split("_"))
    lines = ["// Project Jade (G13-o): the Sky Trainers' rides on the soaring map. Written by `py jade/tools/sky_mounts.py --apply`",
             "// from jade/input/sky_edits.json (`jade.py surfedit`, the /sky page). Do not edit by hand.",
             "// Each ace: eight 32x32 frames (down, up, left, right; wings up, wings down) in its own overworld palette, and where",
             "// the trainer's 16x32 frame stands in the ace's frame per direction (behind it facing down, in front otherwise).", ""]
    for sp, key, r in entries:
        lines.append(f'static const u32 sSkyMountGfx_{name(key)}[] = INCGFX_U32("graphics/jade_soar/sky_mounts/{key}.png", ".4bpp", "-mwidth 4 -mheight 4");')
        lines.append(f'static const u16 sSkyMountPal_{name(key)}[] = INCGFX_U16("graphics/jade_soar/sky_mounts/{key}.png", ".gbapal");')
    lines += ["", "static const struct JadeSkyMount sJadeSkyMounts[] =", "{"]
    for sp, key, r in entries:
        dx = ", ".join(str(r[d][0]) for d in DIRS)
        dy = ", ".join(str(r[d][1]) for d in DIRS)
        lines.append(f"    {{{sp}, sSkyMountGfx_{name(key)}, sSkyMountPal_{name(key)}, {{{dx}}}, {{{dy}}}}},")
    lines += ["};", ""]
    for female in (False, True):
        cols = ", ".join(f"RGB({c[0]}, {c[1]}, {c[2]})" for c in RIDER_PAL[female])
        lines.append(f"static const u16 sSkyTrainerPal{'F' if female else 'M'}[16] = {{{cols}}};")
    text = "\n".join(lines) + "\n"
    old = GAME_HEADER.read_text(encoding="utf-8") if GAME_HEADER.exists() else ""
    if text != old:
        GAME_HEADER.write_text(text, encoding="utf-8", newline="\n")
        log.append("src/data/jade_sky_mounts.h")
    return log


def main():
    if "--apply" in sys.argv:
        log = apply_to_game()
        print("\n".join(log) if log else "nothing changed")
    else:
        for sp, a in sorted(aces().items()):
            print(sp, a)


if __name__ == "__main__":
    main()
