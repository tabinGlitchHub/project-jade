"""Walking frames for overworld people that only have standing frames (Project Jade, goal 11).

Vanilla Emerald draws some people with 3 standing frames only (down, up, left: a 48x32 sheet), so they slide
when a script walks them (a promoted Elite Four member walking to the Hall of Fame, say). This builds the 6
walking frames the way the hand-drawn ones (Wallace's) are made:
- down/up: the body one pixel lower, one foot lifted (the other foot on the next step);
- left: the body one pixel lower and a stride, as in Wallace's side frames: the near leg is the whole standing
  leg shape moved forward (or back) from the hip down, drawn over the far leg, which is the other half of the
  standing legs moved the other way and drawn darker. The legs overlap down to the ankles and only the soles
  stand apart. The two steps swap which leg is near.

    py jade/tools/walk_frames.py              # preview: out/jade_walk_preview.png and a GIF per sprite
    py jade/tools/walk_frames.py --write      # replace the pngs with 144x32 sheets (frames 1-3 unchanged)

After --write, switch their pic tables in src/data/object_events/object_event_pic_tables.h to
overworld_ascending_frames(gObjectEventPic_<Name>, 2, 4) (the --write run prints the table names).
A png already 144 wide is skipped.
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
PEOPLE = ROOT / "graphics/object_events/pics/people"

# (pic table, png) for every Emerald person with standing frames only. Left out: the Sudowoodo tree (not a
# person) and the FRLG-only people (Brock, Bruno...), which this Emerald build never shows.
SPRITES = [
    ("sPicTable_Sidney", "elite_four/sidney.png"),
    ("sPicTable_Phoebe", "elite_four/phoebe.png"),
    ("sPicTable_Glacia", "elite_four/glacia.png"),
    ("sPicTable_Drake", "elite_four/drake.png"),
    ("sPicTable_Roxanne", "gym_leaders/roxanne.png"),
    ("sPicTable_Brawly", "gym_leaders/brawly.png"),
    ("sPicTable_Wattson", "gym_leaders/wattson.png"),
    ("sPicTable_Flannery", "gym_leaders/flannery.png"),
    ("sPicTable_Winona", "gym_leaders/winona.png"),
    ("sPicTable_Tate", "gym_leaders/tate.png"),
    ("sPicTable_Liza", "gym_leaders/liza.png"),
    ("sPicTable_Cook", "cook.png"),
    ("sPicTable_OldMan", "old_man.png"),
    ("sPicTable_GameboyKid", "gameboy_kid.png"),
    ("sPicTable_MysteryEventDeliveryman", "mystery_event_deliveryman.png"),
    ("sPicTable_UnionRoomAttendant", "union_room_attendant.png"),
]
LEFT, RIGHT = list(range(0, 8)), list(range(8, 16))
LEG_ROWS = 4             # rows from the hip to the sole that move in a stride
NEAR_STRIDE = [0, 1, 1, 2]   # sideways offset of each near-leg row, hip first
FAR_STRIDE = [0, 1, 2, 2]    # the same for the far leg, which reaches a little further


def down1(f):
    g = np.zeros_like(f)
    g[1:] = f[:-1]
    return g


def bottom(f):
    return [r for r in range(32) if f[r].any()][-1]


def lift(f, cols, b, n=3):
    """Lift the feet in these columns one pixel: the last n leg rows take the row below."""
    g = f.copy()
    for r in range(b - n, b):
        g[r, cols] = f[r + 1, cols]
    g[b, cols] = 0
    return g


def darker_map(palette):
    """For each palette index, the index of the colour closest to it at 70% brightness (index 0 stays)."""
    cols = np.array(palette[:48], dtype=float).reshape(16, 3)
    out = list(range(16))
    for i in range(1, 16):
        target = cols[i] * 0.7
        dist = ((cols[1:] - target) ** 2).sum(1)
        out[i] = 1 + int(np.argmin(dist))
    return out


def shear(legs, sign, offsets):
    """The leg block with each row moved sideways: row k by sign * offsets[k]."""
    g = np.zeros_like(legs)
    for k in range(legs.shape[0]):
        dx = sign * offsets[k]
        for c in range(16):
            if legs[k, c] and 0 <= c + dx < 16:
                g[k, c + dx] = legs[k, c]
    return g


def outline_index(f, palette):
    """The sprite's outline colour: the darkest index on the silhouette's edge."""
    cols = np.array(palette[:48], dtype=float).reshape(16, 3)
    edge_ids = set()
    for r in range(32):
        for c in range(16):
            if f[r, c] and any(not (0 <= r + dr < 32 and 0 <= c + dc < 16) or not f[r + dr, c + dc]
                               for dr, dc in ((-1, 0), (1, 0), (0, -1), (0, 1))):
                edge_ids.add(int(f[r, c]))
    return min(edge_ids, key=lambda i: cols[i].sum())


def split_legs(legs, outline):
    """The standing legs (both drawn as one in a side view) cut down the middle into a front and a back half,
    each closed with the outline colour on the cut side. The far leg of a stride is one of them."""
    # cut through the middle of the feet, so each leg keeps a sole
    feet = [c for c in range(16) if legs[-2:, c].any()]
    mid = (feet[0] + feet[-1]) // 2
    front, back = np.zeros_like(legs), np.zeros_like(legs)
    front[:, :mid + 1] = legs[:, :mid + 1]
    back[:, mid + 1:] = legs[:, mid + 1:]
    for k in range(legs.shape[0]):
        f_cols = [c for c in range(16) if front[k, c]]
        b_cols = [c for c in range(16) if back[k, c]]
        if f_cols:
            front[k, f_cols[-1]] = outline
        if b_cols:
            back[k, b_cols[0]] = outline
    return front, back


def stride(s, b, near_forward, dark, outline):
    """Side frame (facing left) mid-step. The near leg is the whole standing leg shape sheared forward (or back)
    from the hip; the far leg is the other half of the standing legs sheared the other way and darkened, and the
    near leg is drawn over it, so they overlap and only the soles stand apart (no split down the middle)."""
    top = b - LEG_ROWS + 1
    legs = s[top:b + 1].copy()
    g = s.copy()
    g[top:b + 1] = 0
    front, back = split_legs(legs, outline)
    if near_forward:
        near, far = shear(legs, -1, NEAR_STRIDE), shear(back, +1, FAR_STRIDE)
    else:
        near, far = shear(legs, +1, NEAR_STRIDE), shear(front, -1, FAR_STRIDE)
    far = np.vectorize(lambda v: dark[v] if v and v != outline else v)(far).astype(s.dtype)
    block = g[top:b + 1]
    block[far != 0] = far[far != 0]
    block[near != 0] = near[near != 0]
    g[top:b + 1] = block
    return g


def build(png):
    im = Image.open(PEOPLE / png)
    if im.width != 48:
        return None
    a = np.array(im)
    fr = [a[:, i * 16:(i + 1) * 16] for i in range(3)]
    for f in fr:
        assert not f[31].any(), f"{png}: the bottom row is used, no room for the bob"
    d, u, s = (down1(x) for x in fr)
    bd, bu, bs = bottom(d), bottom(u), bottom(s)
    dark = darker_map(im.getpalette())
    outline = outline_index(fr[2], im.getpalette())
    frames = [fr[0], fr[1], fr[2],
              lift(d, RIGHT, bd), lift(d, LEFT, bd),
              lift(u, LEFT, bu), lift(u, RIGHT, bu),
              stride(s, bs, False, dark, outline), stride(s, bs, True, dark, outline)]
    out = Image.fromarray(np.concatenate(frames, axis=1), "P")
    out.putpalette(im.getpalette())
    out.info["transparency"] = 0
    return out


# ---------------------------------------------------------------- previews
BG = (120, 200, 160)
CYCLES = {"down": [3, 0, 4, 0], "up": [5, 1, 6, 1], "left": [7, 2, 8, 2], "right": [7, 2, 8, 2]}


def frames_of(sheet):
    rgba = sheet.convert("RGBA")
    return [rgba.crop((i * 16, 0, i * 16 + 16, 32)) for i in range(9)]


def gif(name, sheet, path, scale=4):
    """The walk cycle in all four directions, side by side, at normal walking speed (8 frames a step)."""
    fr = frames_of(sheet)
    cell = 16 * scale + 24
    w, h = 4 * cell + 24, 32 * scale + 40
    out = []
    for t in range(8):
        img = Image.new("RGB", (w, h), BG)
        d = ImageDraw.Draw(img)
        for k, dname in enumerate(CYCLES):
            f = fr[CYCLES[dname][t % 4]]
            if dname == "right":
                f = f.transpose(Image.FLIP_LEFT_RIGHT)
            f = f.resize((16 * scale, 32 * scale), Image.NEAREST)
            img.paste(f, (24 + k * cell, 16), f)
        d.text((4, 2), name, fill=(0, 0, 0))
        out.append(img)
    out[0].save(path, save_all=True, append_images=out[1:], duration=133, loop=0)


def main():
    write = "--write" in sys.argv
    built = []
    for table, png in SPRITES:
        sheet = build(png)
        if sheet is None:
            print(f"skip {png}: already has walking frames")
            continue
        built.append((table, png, sheet))
    if write:
        for table, png, sheet in built:
            sheet.save(PEOPLE / png, transparency=0)
            print(f"wrote {png}; set {table} to overworld_ascending_frames")
        return
    # one sheet with every sprite's 9 frames, plus a GIF each (Wallace's hand-drawn walk for comparison)
    scale = 4
    rows = len(built)
    sheet_img = Image.new("RGB", (144 * scale + 160, rows * (32 * scale + 8) + 8), (248, 248, 240))
    d = ImageDraw.Draw(sheet_img)
    for i, (table, png, sheet) in enumerate(built):
        y = 8 + i * (32 * scale + 8)
        c = sheet.convert("RGBA").resize((144 * scale, 32 * scale), Image.NEAREST)
        sheet_img.paste(c, (150, y), c)
        d.text((6, y + 50), Path(png).stem, fill=(0, 0, 0))
        gif(Path(png).stem, sheet, ROOT / f"out/jade_walk_{Path(png).stem}.gif")
    sheet_img.save(ROOT / "out/jade_walk_preview.png")
    gif("wallace (hand-drawn)", Image.open(PEOPLE / "wallace.png"), ROOT / "out/jade_walk_wallace.gif")
    print(f"preview: out/jade_walk_preview.png and out/jade_walk_<name>.gif for {len(built)} sprites")


if __name__ == "__main__":
    main()
