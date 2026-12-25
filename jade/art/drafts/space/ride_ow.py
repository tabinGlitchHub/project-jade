"""The ride as an overworld object (Theta chapter T5, A7: 64 tall in cutscenes, user 2026-12-25).

Reads ride_coiled_64.png (64x64, the coiled pose from ride_coiled.py; the flying ride_back_64.png was cut off halfway
at this size, user 2026-12-25) and writes:
  graphics/object_events/pics/pokemon_old/jade_rayquaza_ride.png   64x64, indexed, one frame
  graphics/object_events/palettes/jade_rayquaza_ride.pal           JASC, 16 colours (index 0 transparent)
From the repo root: py -I jade/art/drafts/space/ride_ow.py
"""
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[4]
SRC = Path(__file__).resolve().parent / "ride_coiled_64.png"
OUT_PIC = ROOT / "graphics/object_events/pics/pokemon_old/jade_rayquaza_ride.png"
OUT_PAL = ROOT / "graphics/object_events/palettes/jade_rayquaza_ride.pal"


def main():
    im = Image.open(SRC)
    assert im.mode == "P" and im.size == (64, 64), (im.mode, im.size)
    pal = im.getpalette()[:48]
    pic = Image.frombytes("P", im.size, im.tobytes())
    pic.putpalette(pal)
    pic.save(OUT_PIC)
    lines = ["JASC-PAL", "0100", "16"] + [f"{pal[i * 3]} {pal[i * 3 + 1]} {pal[i * 3 + 2]}" for i in range(16)]
    OUT_PAL.write_bytes(("\r\n".join(lines) + "\r\n").encode("ascii"))     # JASC files are CRLF, as vanilla's
    print(f"wrote {OUT_PIC.relative_to(ROOT)}, {OUT_PAL.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
