"""Zorua meeting 7 (G10-i): the powered-up fake Rayquaza, OBJ_EVENT_GFX_JADE_RAYQUAZA_WILL.

The vanilla overworld Rayquaza (all 5 frames of rayquaza_cutscene.png) with the user's pick from will_mock.png,
"glow 2px": a pale inner ring (palette index 1) and a darker green outer ring (index 7). Rayquaza never uses those
indices, so its palette is NPC palette 3 with them recoloured. Writes:
    graphics/object_events/pics/pokemon_old/jade_rayquaza_will.png
    graphics/object_events/palettes/jade_rayquaza_will.pal
Run from anywhere: py jade/art/drafts/rayquaza_will/make_will.py
"""
from pathlib import Path
from PIL import Image

from make_will_mock import OUTLINES, PAL, PIC, ROOT, outline, read_pal

OUT_PIC = ROOT / "graphics/object_events/pics/pokemon_old/jade_rayquaza_will.png"
OUT_PAL = ROOT / "graphics/object_events/palettes/jade_rayquaza_will.pal"


def main():
    inner, outer = OUTLINES["glow 2px"]
    pal = read_pal(PAL)
    pal[1], pal[7] = inner, outer
    src = Image.open(PIC)
    out = Image.new("P", src.size, 0)
    for f in range(src.width // 64):
        out.paste(outline(src.crop((f * 64, 0, f * 64 + 64, 64)), 2), (f * 64, 0))
    out.putpalette([v for c in pal for v in c])
    out.save(OUT_PIC, transparency=0)
    with open(OUT_PAL, "w", newline="\r\n") as f:  # JASC like the vanilla .pal files
        f.write("JASC-PAL\n0100\n16\n" + "".join(f"{r} {g} {b}\n" for r, g, b in pal))
    print(OUT_PIC)
    print(OUT_PAL)


if __name__ == "__main__":
    main()
