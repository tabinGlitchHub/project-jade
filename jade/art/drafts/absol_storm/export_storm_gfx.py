"""QUEST_ABSOL_OMEN (G19-e): the approved storm drafts in this folder -> sprite sheets the game INCGFXes
(src/jade_absol_storm.c). Usage: py export_storm_gfx.py   (from the repo root)
- graphics/jade/absol_storm/bolt.png   32x288: strike, flash, fade; each 32x96 frame cut into 3 pieces of 32x32, top first
- graphics/jade/absol_storm/impact.png 32x64: the ground flash's 2 frames
- graphics/jade/absol_storm/scorch.png 16x32: the scorch over plain grass, fresh then cooled, colour 0 where the grass
  shows; its palette is Route 120's BG palette 2 (General 02.pal), so the scorch keeps the drafts' colours."""
from pathlib import Path
from PIL import Image
import importlib.util, sys

HERE = Path(__file__).resolve().parent
OUT = Path("graphics/jade/absol_storm"); OUT.mkdir(parents=True, exist_ok=True)

bolt = Image.open(HERE / "lightning_bolt_32x96_3frames.png")
sheet = Image.new("P", (32, 288)); sheet.putpalette(bolt.getpalette())
for f in range(3):
    for p in range(3):
        sheet.paste(bolt.crop((32 * f, 32 * p, 32 * f + 32, 32 * p + 32)), (0, 32 * (f * 3 + p)))
sheet.save(OUT / "bolt.png")

imp = Image.open(HERE / "lightning_impact_32x32_2frames.png")
isheet = Image.new("P", (32, 64)); isheet.putpalette(imp.getpalette())
for f in range(2):
    isheet.paste(imp.crop((32 * f, 0, 32 * f + 32, 32)), (0, 32 * f))
isheet.save(OUT / "impact.png")

# The scorch's pattern and colour codes, as in make_storm_art.py (read from its source: importing it writes files).
src = (HERE / "make_storm_art.py").read_text()
ns = {}
exec(src[src.index("SCORCH = ["):src.index("def scorch_metatile")], ns)
SCORCH, CODE = ns["SCORCH"], ns["CODE"]
pal = []
for line in Path("data/tilesets/primary/general/palettes/02.pal").read_text().split("\n")[3:19]:
    pal += [int(v) for v in line.split()]
sc = Image.new("P", (16, 32)); sc.putpalette(pal + [0] * (768 - len(pal)))
px = sc.load()
for cooled in (0, 1):
    for y, row in enumerate(SCORCH):
        for x, ch in enumerate(row):
            if ch in CODE:
                c = CODE[ch]
                if cooled and ch in "er":
                    c = 6 if ch == "e" else 8
                px[x, 16 * cooled + y] = c
sc.save(OUT / "scorch.png")
print("wrote", *sorted(p.name for p in OUT.glob("*.png")))
