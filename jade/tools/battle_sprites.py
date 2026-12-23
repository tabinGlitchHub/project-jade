"""Battle sprite editor backend (G6-f): touch up a Pokémon's front, back and party icon pixels with its own palette.

Served by the Surf mount editor (`py jade/tools/jade.py surfedit`, page /battle). Edits are written straight into the
PNGs under graphics/ (the build converts them), keeping each PNG's own palette and 4-bit depth, so a sprite only ever
uses the 16 colours the game gives it: the species' normal.pal (shiny.pal for shinies) for front and back, the shared
icon palette (graphics/pokemon/icon_palettes/palN.pal) for the icon. "Revert" restores the vanilla picture from the
expansion tag. Add a species to SPRITES to edit it.
"""

from __future__ import annotations

import io
import subprocess
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
VANILLA_TAG = "expansion/1.18.0"
ICON_PALS = "graphics/pokemon/icon_palettes/pal{}.pal"

# part -> (file name, frame width, frame height). Front pics hold two animation frames stacked (64x128), icons too.
PARTS = {
    "front": ("anim_front.png", 64, 64),
    "back": ("back.png", 64, 64),
    "icon": ("icon.png", 32, 32),
}

# key -> where its PNGs live, which palettes the game draws them with, and the vanilla picture each starts from.
SPRITES: dict[str, dict] = {
    "SPECIES_DEOXYS_THETA": {
        "label": "Theta Deoxys", "note": "Theta Forme's own files (started as a copy of Normal Forme).",
        "dir": "graphics/pokemon/deoxys/theta", "vanilla_dir": "graphics/pokemon/deoxys",
        "pal": "graphics/pokemon/deoxys/normal.pal", "shiny": "graphics/pokemon/deoxys/shiny.pal", "icon_pal": 0,
    },
    "SPECIES_DEOXYS_ATTACK": {
        "label": "Deoxys Attack", "note": "Only Theta Deoxys shifts into this forme in Jade.",
        "dir": "graphics/pokemon/deoxys/attack", "vanilla_dir": "graphics/pokemon/deoxys/attack",
        "pal": "graphics/pokemon/deoxys/attack/normal.pal", "shiny": "graphics/pokemon/deoxys/attack/shiny.pal", "icon_pal": 0,
    },
    "SPECIES_DEOXYS_DEFENSE": {
        "label": "Deoxys Defense", "note": "Only Theta Deoxys shifts into this forme in Jade.",
        "dir": "graphics/pokemon/deoxys/defense", "vanilla_dir": "graphics/pokemon/deoxys/defense",
        "pal": "graphics/pokemon/deoxys/defense/normal.pal", "shiny": "graphics/pokemon/deoxys/defense/shiny.pal", "icon_pal": 0,
    },
    "SPECIES_DEOXYS_SPEED": {
        "label": "Deoxys Speed", "note": "Only Theta Deoxys shifts into this forme in Jade.",
        "dir": "graphics/pokemon/deoxys/speed", "vanilla_dir": "graphics/pokemon/deoxys/speed",
        "pal": "graphics/pokemon/deoxys/speed/normal.pal", "shiny": "graphics/pokemon/deoxys/speed/shiny.pal", "icon_pal": 0,
    },
    "SPECIES_DEOXYS_NORMAL": {
        "label": "Deoxys (Normal, reference)", "note": "Vanilla Deoxys, the one players catch. Shown for reference; edits change it too.",
        "dir": "graphics/pokemon/deoxys", "vanilla_dir": "graphics/pokemon/deoxys",
        "pal": "graphics/pokemon/deoxys/normal.pal", "shiny": "graphics/pokemon/deoxys/shiny.pal", "icon_pal": 0,
    },
}


def read_jasc(rel: str) -> list[list[int]]:
    lines = (ROOT / rel).read_text(encoding="utf-8").split()
    # JASC-PAL, 0100, 16, then r g b triples
    vals = [int(v) for v in lines[3:3 + 48]]
    return [vals[i * 3:i * 3 + 3] for i in range(16)]


def _paths(key: str, part: str) -> tuple[Path, str]:
    s = SPRITES[key]
    name = PARTS[part][0]
    return ROOT / s["dir"] / name, f"{s['vanilla_dir']}/{name}"


def _vanilla_bytes(rel: str) -> bytes:
    r = subprocess.run(["git", "show", f"{VANILLA_TAG}:{rel}"], cwd=str(ROOT), capture_output=True)
    if r.returncode != 0:
        raise RuntimeError(f"can't read {rel} at {VANILLA_TAG}: {r.stderr.decode(errors='replace').strip()}")
    return r.stdout


def _frames(im: Image.Image, w: int, h: int) -> list[list[int]]:
    if im.mode != "P":
        raise ValueError("not an indexed PNG")
    px = im.tobytes()
    out = []
    for f in range(im.height // h):
        out.append([px[(f * h + y) * im.width + x] for y in range(h) for x in range(w)])
    return out


def ensure_files():
    """Create a sprite's own files from its vanilla picture when they don't exist yet (Theta's first run)."""
    for key in SPRITES:
        for part in PARTS:
            path, vrel = _paths(key, part)
            if not path.exists():
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(_vanilla_bytes(vrel))


def listing() -> list[dict]:
    out = []
    for key, s in SPRITES.items():
        parts = {}
        for part in PARTS:
            path, vrel = _paths(key, part)
            try:
                changed = path.read_bytes() != _vanilla_bytes(vrel) and \
                    sprite(key, part)["frames"] != sprite(key, part, vanilla=True)["frames"]
            except (OSError, RuntimeError, ValueError):
                changed = False
            parts[part] = {"changed": changed, "file": str(path.relative_to(ROOT)).replace("\\", "/")}
        out.append({"key": key, "label": s["label"], "note": s["note"], "parts": parts})
    return out


def sprite(key: str, part: str, vanilla: bool = False) -> dict:
    s = SPRITES[key]
    _, w, h = PARTS[part]
    path, vrel = _paths(key, part)
    im = Image.open(io.BytesIO(_vanilla_bytes(vrel))) if vanilla else Image.open(path)
    if part == "icon":
        pal = shiny = read_jasc(ICON_PALS.format(s["icon_pal"]))
    else:
        pal, shiny = read_jasc(s["pal"]), read_jasc(s["shiny"])
    return {"key": key, "part": part, "w": w, "h": h, "frames": _frames(im, w, h), "palette": pal, "shiny": shiny,
            "file": str(path.relative_to(ROOT)).replace("\\", "/")}


def save(key: str, part: str, frames: list[list[int]]) -> str:
    """Write the edited frames into the PNG, keeping its palette and 4-bit depth."""
    _, w, h = PARTS[part]
    path, _ = _paths(key, part)
    im = Image.open(path)
    if len(frames) != im.height // h or im.width != w:
        raise ValueError("frame count or size doesn't match the PNG")
    data = bytearray()
    for fr in frames:
        if len(fr) != w * h or any((not isinstance(v, int)) or v < 0 or v > 15 for v in fr):
            raise ValueError("a frame has the wrong size or a colour outside 0-15")
        data += bytes(fr)
    out = Image.frombytes("P", (w, h * len(frames)), bytes(data))
    out.putpalette(im.getpalette()[:48])
    extra = {"transparency": im.info["transparency"]} if "transparency" in im.info else {}
    out.save(path, bits=4, optimize=False, **extra)
    return str(path.relative_to(ROOT)).replace("\\", "/")


def revert(key: str, part: str) -> str:
    path, vrel = _paths(key, part)
    path.write_bytes(_vanilla_bytes(vrel))
    return str(path.relative_to(ROOT)).replace("\\", "/")
