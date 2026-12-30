"""Put pictures on one labelled sheet that reads well on a phone held upright.

  phone_sheet.py OUT.png a.png b.png ... [--labels "Before" "After"] [--cols 1|2] [--width 1080]

Small pictures (pixel art, GBA screens) grow in whole steps so they stay sharp; large ones shrink smoothly.
"""
import argparse
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

BG, INK, GAP = (24, 26, 30), (236, 238, 242), 24


def fit(im, width):
    if im.width <= width:
        k = width // im.width
        return im.resize((im.width * k, im.height * k), Image.NEAREST)
    return im.resize((width, max(1, round(im.height * width / im.width))), Image.LANCZOS)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out")
    ap.add_argument("images", nargs="+")
    ap.add_argument("--labels", nargs="+", help="one per picture (default: file names)")
    ap.add_argument("--cols", type=int, choices=(1, 2), help="default: 1 for up to 3 pictures, else 2")
    ap.add_argument("--width", type=int, default=1080)
    a = ap.parse_args()
    labels = a.labels or [Path(p).stem.replace("_", " ") for p in a.images]
    if len(labels) != len(a.images):
        ap.error(f"{len(a.images)} pictures but {len(labels)} labels")
    if Path(a.out).resolve() in [Path(p).resolve() for p in a.images]:
        ap.error("OUT is also one of the pictures")

    cols = a.cols or (1 if len(a.images) <= 3 else 2)
    cell = (a.width - GAP * (cols + 1)) // cols
    size = 36 if cols == 1 else 28
    font = ImageFont.load_default(size)
    bar = size + 16
    cells = [(fit(Image.open(p).convert("RGBA"), cell), t) for p, t in zip(a.images, labels)]
    rows = [cells[i:i + cols] for i in range(0, len(cells), cols)]
    sheet = Image.new("RGB", (a.width, GAP + sum(bar + max(im.height for im, _ in r) + GAP for r in rows)), BG)
    draw = ImageDraw.Draw(sheet)
    y = GAP
    for row in rows:
        for c, (im, text) in enumerate(row):
            x = GAP + c * (cell + GAP)
            while draw.textlength(text, font=font) > cell and len(text) > 2:
                text = text[:-2].rstrip("…") + "…"
            draw.text((x, y), text, font=font, fill=INK)
            sheet.paste(im, (x + (cell - im.width) // 2, y + bar), im)
        y += bar + max(im.height for im, _ in row) + GAP
    sheet.save(a.out)
    print(f"{a.out}: {sheet.width}x{sheet.height}, {len(cells)} pictures")


if __name__ == "__main__":
    main()
