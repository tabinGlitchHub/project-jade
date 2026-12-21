"""Upscaled overworld-sprite reference sheet for image-generation prompts.

Source strip (game order, 16x32 frames): face down, face up, face left,
walk down 1, walk down 2, walk up 1, walk up 2, walk left 1, walk left 2.
Output: 3x3 grid, one direction per row: [stand, step A, step B].
"""
import sys
from PIL import Image, ImageDraw

src = sys.argv[1] if len(sys.argv) > 1 else "graphics/object_events/pics/people/brendan/walking.png"
out = sys.argv[2] if len(sys.argv) > 2 else "jade/art/reference/overworld_reference_8x.png"
S, FW, FH = 8, 16, 32

strip = Image.open(src)
bg = strip.getpalette()[0:3]                      # palette index 0 = transparent colour
strip = strip.convert("RGB")
frame = lambda i: strip.crop((i * FW, 0, (i + 1) * FW, FH))
rows = [[0, 3, 4], [1, 5, 6], [2, 7, 8]]          # down, up, left

sheet = Image.new("RGB", (3 * FW, 3 * FH), tuple(bg))
for r, idx in enumerate(rows):
    for c, i in enumerate(idx):
        sheet.paste(frame(i), (c * FW, r * FH))
sheet = sheet.resize((sheet.width * S, sheet.height * S), Image.NEAREST)

d = ImageDraw.Draw(sheet)
for c in range(1, 3):
    d.line([(c * FW * S, 0), (c * FW * S, sheet.height)], fill=(60, 60, 60), width=2)
for r in range(1, 3):
    d.line([(0, r * FH * S), (sheet.width, r * FH * S)], fill=(60, 60, 60), width=2)
sheet.save(out)
print(out, sheet.size, "bg", bg)
