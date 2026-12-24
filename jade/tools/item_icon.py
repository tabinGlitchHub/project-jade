"""Item icons in the Emerald style (24x24, one 16-colour palette, index 0 transparent, 1-pixel dark outline).

Every item Project Jade adds gets its own icon: never ship one borrowing another item's picture. Two ways in:

  adapt   later-game art (a bag sprite from a newer game, any size) -> downscaled, outline redrawn, colours fitted
          py jade/tools/item_icon.py adapt <source.png> <file_name> [--fit 22] [--colors 15] [--saturation 1.15]
  draw    a new icon from a recipe in jade/tools/item_icon_recipes.py (shapes + ramps, the start-menu icon engine)
          py jade/tools/item_icon.py draw <recipe_name>

Both write graphics/items/icons/<file_name>.png and graphics/items/icon_palettes/<file_name>.pal, and a preview
(source | icon at 8x on the bag's background and on black, next to two vanilla icons for scale) to
out/item_icons/<file_name>.png. Then:

  wire    py jade/tools/item_icon.py wire ITEM_EON_FLUTE eon_flute
          declares gItemIcon_EonFlute / gItemIconPalette_EonFlute (src/data/graphics/items.h, include/graphics.h)
          and points the item's iconPic/iconPalette at them (src/data/items.h).
  audit   py jade/tools/item_icon.py audit
          lists items whose icon belongs to another item, outside the families that share a picture on purpose
          (potions, vitamins, mints, plates, gems, ... recoloured by their own palettes).

Where to find later-game art: the PokeAPI sprite repository serves newer games' bag sprites as plain files,
https://raw.githubusercontent.com/PokeAPI/sprites/master/sprites/items/<item-name>.png (e.g. eon-flute.png).
Those are often old marble-style sprites (Gen 4); Serebii's item dex has the ORAS-era bag sprites,
https://www.serebii.net/itemdex/sprites/<itemname>.png (40x40), and larger clean art at .../sprites/pgl/<itemname>.png
(80x80, thick outlines: adapt peels them off), which adapts best (the Red/Blue Orbs: --colors 12).
Download into a new empty folder in the scratchpad, never into the repo. Compare a few sources/--colors before picking.
"""
import argparse
import re
import sys
from pathlib import Path

from PIL import Image, ImageEnhance

sys.path.insert(0, str(Path(__file__).resolve().parent))
from pixel_icon import gba, ward_reduce  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
ICONS = ROOT / "graphics" / "items" / "icons"
PALS = ROOT / "graphics" / "items" / "icon_palettes"
PREVIEW = ROOT / "out" / "item_icons"
BAG_BG = (232, 232, 216)

# Icon families that share one picture on purpose (each item recolours it with its own palette).
SHARED_FAMILIES = {
    "QuestionMark", "Potion", "LargePotion", "Powder", "StatusHeal", "Ether", "DittoPowder", "Vitamin", "EVFeather",
    "Mint", "Flute", "Repel", "Lure", "BattleStatItem", "BottleCap", "Sand", "StarPiece", "Shard", "Bone", "RelicCoin",
    "Mulch", "Apricorn", "Nectar", "Plate", "Drive", "TypeGem", "Scarf", "TerrainSeed", "InBattleHerb", "EnigmaBerry",
    "NecrozmaFuser", "Gem", "TeraShard", "Mochi", "AuxBottle",
}


# --- writing ------------------------------------------------------------------------------------------------

def write_icon(name, img, source=None):
    """img: 24x24 RGBA with at most 15 opaque colours (already GBA-rounded)."""
    colours = []
    for y in range(24):
        for x in range(24):
            p = img.getpixel((x, y))
            if p[3] >= 128 and p[:3] not in colours:
                colours.append(p[:3])
    if len(colours) > 15:
        sys.exit(f"{name}: {len(colours)} colours, at most 15")
    colours.sort(key=lambda c: sum(c))  # dark to light, like most vanilla palettes
    pal = [(255, 0, 128)] + colours + [(0, 0, 0)] * (15 - len(colours))
    out = Image.new("P", (24, 24), 0)
    out.putpalette([v for c in pal for v in c])
    for y in range(24):
        for x in range(24):
            p = img.getpixel((x, y))
            if p[3] >= 128:
                out.putpixel((x, y), 1 + colours.index(p[:3]))
    out.save(ICONS / f"{name}.png", transparency=0)
    with open(PALS / f"{name}.pal", "w", newline="\n") as f:
        f.write("JASC-PAL\n0100\n16\n" + "".join(f"{r} {g} {b}\n" for r, g, b in pal))
    preview(name, source)
    print(f"wrote {ICONS / (name + '.png')} and {PALS / (name + '.pal')} ({len(colours)} colours)")


def _load_vanilla(name):
    im = Image.open(ICONS / f"{name}.png")
    flat = im.getpalette()
    pal = [tuple(flat[3 * i:3 * i + 3]) for i in range(16)]
    pal_file = PALS / f"{name}.pal"
    if pal_file.exists():
        pal = [tuple(int(v) for v in line.split()) for line in pal_file.read_text().splitlines()[3:19]]
    rgba = Image.new("RGBA", im.size, (0, 0, 0, 0))
    for y in range(im.height):
        for x in range(im.width):
            i = im.getpixel((x, y))
            if i:
                rgba.putpixel((x, y), pal[i] + (255,))
    return rgba


def preview(name, source=None):
    PREVIEW.mkdir(parents=True, exist_ok=True)
    icon = _load_vanilla(name)
    tiles = []
    if source is not None:
        s = source.copy()
        s.thumbnail((48, 48), Image.NEAREST)
        tiles.append((s, BAG_BG))
    tiles += [(icon, BAG_BG), (icon, (24, 24, 32)), (_load_vanilla("poke_ball"), BAG_BG), (_load_vanilla("mach_bike"), BAG_BG)]
    w = sum(max(24, t.width) + 6 for t, _ in tiles) + 6
    sheet = Image.new("RGBA", (w, max(max(24, t.height) for t, _ in tiles) + 6), (60, 60, 70, 255))
    x = 6
    for t, bg in tiles:
        cell = Image.new("RGBA", (max(24, t.width), max(24, t.height)), bg + (255,))
        cell.alpha_composite(t, ((cell.width - t.width) // 2, (cell.height - t.height) // 2))
        sheet.alpha_composite(cell, (x, 3))
        x += cell.width + 6
    sheet.resize((sheet.width * 8, sheet.height * 8), Image.NEAREST).save(PREVIEW / f"{name}.png")


# --- adapt: later-game art -> Emerald --------------------------------------------------------------------------

def _neighbours4(x, y):
    return ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1))


def adapt(src_path, name, fit=22, ncolours=15, saturation=1.15, outline=None):
    src = Image.open(src_path).convert("RGBA")
    src = src.crop(src.getbbox())
    w, h = src.size
    opaque = {(x, y) for y in range(h) for x in range(w) if src.getpixel((x, y))[3] >= 128}

    # 1. The source's own outline (dark pixels on the silhouette's edge) is dropped: the icon gets a new one.
    def luma(c):
        return 0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2]
    # Large art has a thick (anti-aliased) outline, so peel rings off while the edge is still mostly dark.
    src_outline = None
    for _ in range(max(1, max(w, h) // 20)):
        edge = [p for p in opaque if any(q not in opaque for q in _neighbours4(*p))]
        dark = [p for p in edge if luma(src.getpixel(p)) < 80]
        if not edge or len(dark) < 0.6 * len(edge):
            break
        ring = min((src.getpixel(p)[:3] for p in dark), key=luma)
        src_outline = src_outline or ring
        for p in dark:
            src.putpixel(p, (0, 0, 0, 0))
            opaque.discard(p)
    src = src.crop(src.getbbox())

    # 2. Downscale (premultiplied box filter) so the body fits in fit x fit; never upscale.
    scale = min(1.0, fit / max(src.size))
    if scale < 1.0:
        size = (max(1, round(src.width * scale)), max(1, round(src.height * scale)))
        pm = Image.new("RGBA", src.size)
        for y in range(src.height):
            for x in range(src.width):
                r, g, b, a = src.getpixel((x, y))
                pm.putpixel((x, y), (r * a // 255, g * a // 255, b * a // 255, a))
        small = pm.resize(size, Image.BOX)
        body = Image.new("RGBA", size, (0, 0, 0, 0))
        for y in range(size[1]):
            for x in range(size[0]):
                r, g, b, a = small.getpixel((x, y))
                if a >= 128:
                    body.putpixel((x, y), (r * 255 // a, g * 255 // a, b * 255 // a, 255))
    else:
        body = src

    # 3. Gen 3 icons are a little more saturated than the newer games' bag sprites.
    if saturation != 1.0:
        alpha = body.getchannel("A")
        body = ImageEnhance.Color(body.convert("RGB")).enhance(saturation).convert("RGBA")
        body.putalpha(alpha)

    # 4. Lone pixels (no 4-neighbour) are noise at this size.
    pts = {(x, y) for y in range(body.height) for x in range(body.width) if body.getpixel((x, y))[3] >= 128}
    for p in list(pts):
        if not any(q in pts for q in _neighbours4(*p)):
            body.putpixel(p, (0, 0, 0, 0))
            pts.discard(p)

    # 5. Fit the colours: ncolours - 1 for the body, one for the outline.
    weight = {}
    for p in pts:
        c = gba(body.getpixel(p))
        weight[c] = weight.get(c, 0) + 1
    pal, _ = ward_reduce(weight, min(ncolours - 1, len(weight)))
    line = gba(outline) if outline else (gba(src_outline) if src_outline else (40, 40, 48))
    if not 32 <= luma(line) <= 72:  # vanilla outlines are a soft near-black, never pure black
        line = (40, 40, 48)

    # 6. Centre on 24x24 and draw the outline outside the silhouette.
    icon = Image.new("RGBA", (24, 24), (0, 0, 0, 0))
    ox, oy = (24 - body.width) // 2, (24 - body.height) // 2
    for (x, y) in pts:
        c = gba(body.getpixel((x, y)))
        best = min(pal, key=lambda q: sum((q[k] - c[k]) ** 2 for k in range(3)))
        icon.putpixel((x + ox, y + oy), best + (255,))
    filled = {(x + ox, y + oy) for (x, y) in pts}
    for y in range(24):
        for x in range(24):
            if (x, y) not in filled and any(q in filled for q in _neighbours4(x, y)):
                icon.putpixel((x, y), line + (255,))
    write_icon(name, icon, Image.open(src_path).convert("RGBA"))


# --- wire: hook an icon up to an item -------------------------------------------------------------------------

def camel(name):
    return "".join(part.capitalize() for part in name.split("_"))


def wire(item, name):
    sym = camel(name)
    gfx = ROOT / "src" / "data" / "graphics" / "items.h"
    t = gfx.read_text(encoding="utf-8")
    if f"gItemIcon_{sym}[]" not in t:
        t = t.rstrip("\n") + (f"\n\n// Project Jade: jade/tools/item_icon.py\n"
                              f"const u32 gItemIcon_{sym}[] = INCGFX_U32(\"graphics/items/icons/{name}.png\", \".4bpp.smol\");\n"
                              f"const u16 gItemIconPalette_{sym}[] = INCGFX_U16(\"graphics/items/icon_palettes/{name}.pal\", \".gbapal\");\n")
        gfx.write_text(t, encoding="utf-8", newline="\n")
    hdr = ROOT / "include" / "graphics.h"
    t = hdr.read_text(encoding="utf-8")
    if f"gItemIcon_{sym}[]" not in t:
        anchor = "extern const u16 gItemIconPalette_CondensedWill[];\n"
        assert anchor in t, "include/graphics.h: the Jade item icon block moved"
        t = t.replace(anchor, anchor + f"extern const u32 gItemIcon_{sym}[]; // Project Jade: jade/tools/item_icon.py\n"
                                       f"extern const u16 gItemIconPalette_{sym}[];\n")
        hdr.write_text(t, encoding="utf-8", newline="\n")
    items = ROOT / "src" / "data" / "items.h"
    t = items.read_text(encoding="utf-8")
    i = t.index(f"    [{item}] =")
    j = t.index("\n    },", i)
    block = t[i:j]
    block = re.sub(r"\.iconPic = \w+,", f".iconPic = gItemIcon_{sym},", block)
    block = re.sub(r"\.iconPalette = \w+,", f".iconPalette = gItemIconPalette_{sym},", block)
    items.write_text(t[:i] + block + t[j:], encoding="utf-8", newline="\n")
    print(f"{item} -> gItemIcon_{sym}")


def audit():
    t = (ROOT / "src" / "data" / "items.h").read_text(encoding="utf-8")
    blocks = re.split(r"\n    \[(ITEM_\w+)\] =", t)

    def norm(s):
        return re.sub(r"[^a-z0-9]", "", s.lower())
    found = 0
    for item, body in zip(blocks[1::2], blocks[2::2]):
        m = re.search(r"\.iconPic = gItemIcon_(\w+)", body)
        if m and norm(m.group(1)) != norm(item[5:]) and m.group(1) not in SHARED_FAMILIES:
            print(f"{item}: borrows gItemIcon_{m.group(1)}")
            found += 1
    print(f"{found} item(s) borrowing another item's icon")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    a = sub.add_parser("adapt")
    a.add_argument("source")
    a.add_argument("name")
    a.add_argument("--fit", type=int, default=22)
    a.add_argument("--colors", type=int, default=15)
    a.add_argument("--saturation", type=float, default=1.15)
    a.add_argument("--outline", help="outline colour r,g,b (default: the source's own, else near-black)")
    d = sub.add_parser("draw")
    d.add_argument("recipe")
    w = sub.add_parser("wire")
    w.add_argument("item")
    w.add_argument("name")
    sub.add_parser("audit")
    args = ap.parse_args()
    if args.cmd == "adapt":
        outline = tuple(int(v) for v in args.outline.split(",")) if args.outline else None
        adapt(args.source, args.name, args.fit, args.colors, args.saturation, outline)
    elif args.cmd == "draw":
        import item_icon_recipes
        recipe = getattr(item_icon_recipes, args.recipe, None)
        if recipe is None:
            sys.exit(f"no recipe {args.recipe} in jade/tools/item_icon_recipes.py")
        write_icon(args.recipe, recipe())
    elif args.cmd == "wire":
        wire(args.item, args.name)
    else:
        audit()


if __name__ == "__main__":
    main()
