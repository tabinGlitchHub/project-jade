# Renders "JD <tag> <kind> <offset> <hex>" dumps from a headless mGBA log into PNGs (mode 0 only:
# text BGs + OBJs by priority, WIN0/WIN1/OBJ window, alpha blending (BLDCNT effect 1, semi-transparent OBJs);
# brightness effects are ignored; affine OBJs are drawn through their OAM matrix: scaled, rotated, double-size).
# usage: python render_shot.py <log> <outdir> [scale]
import sys, re, struct
from pathlib import Path
from PIL import Image

log, outdir = sys.argv[1], Path(sys.argv[2]); scale = int(sys.argv[3]) if len(sys.argv) > 3 else 3
outdir.mkdir(parents=True, exist_ok=True)
dumps = {}
for line in open(log, errors="replace"):
    m = re.search(r"JD (\S+) (\w) ([0-9a-f]{5}) ([0-9a-f]+)", line)
    if not m:
        continue
    tag, kind, off, hx = m.group(1), m.group(2), int(m.group(3), 16), m.group(4)
    hx = hx[:len(hx) // 2 * 2]  # a line cut short by other log output keeps its whole bytes
    d = dumps.setdefault(tag, {}).setdefault(kind, bytearray(0x18000 if kind == "V" else 0x400))
    d[off:off + len(hx) // 2] = bytes.fromhex(hx)

def c15(v):
    return ((v & 31) * 255 // 31, ((v >> 5) & 31) * 255 // 31, ((v >> 10) & 31) * 255 // 31)

OBJ_SIZES = {(0, 0): (8, 8), (0, 1): (16, 16), (0, 2): (32, 32), (0, 3): (64, 64),
             (1, 0): (16, 8), (1, 1): (32, 8), (1, 2): (32, 16), (1, 3): (64, 32),
             (2, 0): (8, 16), (2, 1): (8, 32), (2, 2): (16, 32), (2, 3): (32, 64)}

def c5(c):
    return tuple(v * 31 // 255 for v in c)


def c8(c):
    return tuple(v * 255 // 31 for v in c)


for tag, d in dumps.items():
    nregs = 22 if any(d["R"][32:44]) else 16
    regs = list(struct.unpack(f"<{nregs}H", bytes(d["R"][:nregs * 2]))) + [0] * (22 - nregs)
    pal = [c15(struct.unpack_from("<H", d["P"], i * 2)[0]) for i in range(512)]
    vram = d["V"]; oam = d["O"]
    dispcnt = regs[0]
    img = Image.new("RGB", (240, 160), pal[0])
    px = img.load()
    def bg_pixel_fn(bg):
        cnt = regs[1 + bg]; hofs = regs[5 + bg * 2] & 0x1FF; vofs = regs[6 + bg * 2] & 0x1FF
        cb = ((cnt >> 2) & 3) * 0x4000; sb = ((cnt >> 8) & 31) * 0x800; c256 = (cnt >> 7) & 1; size = cnt >> 14
        w = 512 if size in (1, 3) else 256; h = 512 if size in (2, 3) else 256
        def f(x, y):
            X = (x + hofs) % w; Y = (y + vofs) % h
            blk = (X // 256) + (Y // 256) * (2 if w == 512 else 1)
            e = struct.unpack_from("<H", vram, sb + blk * 0x800 + ((Y % 256) // 8 * 32 + (X % 256) // 8) * 2)[0]
            t = e & 0x3FF; tx = X % 8; ty = Y % 8
            if e & 0x400: tx = 7 - tx
            if e & 0x800: ty = 7 - ty
            if c256:
                a = cb + t * 64 + ty * 8 + tx
                ci = vram[a] if a < 0x10000 else 0
                return pal[ci] if ci else None
            a = cb + t * 32 + ty * 4 + tx // 2
            if a >= 0x10000:
                return None
            ci = (vram[a] >> (4 * (tx & 1))) & 15
            return pal[(e >> 12) * 16 + ci] if ci else None
        return f
    bgs = [bg for bg in range(4) if dispcnt & (0x100 << bg)]
    bgpix = {bg: bg_pixel_fn(bg) for bg in bgs}
    # OBJ layer: per pixel the front sprite pixel (lowest priority number, then lowest OAM index)
    oned = (dispcnt >> 6) & 1
    objcol = {}
    objwin = set()
    if dispcnt & 0x1000:
        for i in range(127, -1, -1):
            a0, a1, a2 = struct.unpack_from("<3H", oam, i * 8)
            affine = (a0 >> 8) & 1; dbl = (a0 >> 9) & 1
            if not affine and dbl:
                continue  # hidden
            shape = a0 >> 14; size = a1 >> 14
            if shape == 3:
                continue
            mode = (a0 >> 10) & 3
            w, h = OBJ_SIZES[(shape, size)]
            y = a0 & 255; x = a1 & 511
            if y >= 160: y -= 256
            if x >= 240: x -= 512
            hf = (a1 >> 12) & 1 if not affine else 0; vf = (a1 >> 13) & 1 if not affine else 0
            prio, tile, palb, c256 = (a2 >> 10) & 3, a2 & 0x3FF, a2 >> 12, (a0 >> 13) & 1
            # the box drawn on screen (double size: twice the sprite) and, for an affine sprite, its matrix
            bw, bh = (w * 2, h * 2) if affine and dbl else (w, h)
            if affine:
                m = (a1 >> 9) & 31
                pa, pb, pc, pd = (struct.unpack_from("<h", oam, (m * 4 + k) * 8 + 6)[0] for k in range(4))
            for yy in range(bh):
                for xx in range(bw):
                    sx, sy = x + xx, y + yy
                    if not (0 <= sx < 240 and 0 <= sy < 160):
                        continue
                    if affine:
                        dx, dy = xx - bw // 2, yy - bh // 2
                        tx = ((pa * dx + pb * dy) >> 8) + w // 2
                        ty = ((pc * dx + pd * dy) >> 8) + h // 2
                        if not (0 <= tx < w and 0 <= ty < h):
                            continue
                    else:
                        tx = w - 1 - xx if hf else xx; ty = h - 1 - yy if vf else yy
                    if c256:
                        tt = tile + (ty // 8) * ((w // 8) * 2 if oned else 32) + (tx // 8) * 2
                        a = 0x10000 + (tt & 0x3FF) * 32 + (ty % 8) * 8 + tx % 8
                        ci = vram[a] if a < 0x18000 else 0
                        col = pal[256 + ci] if ci else None
                    else:
                        tt = tile + (ty // 8) * ((w // 8) if oned else 32) + tx // 8
                        a = 0x10000 + (tt & 0x3FF) * 32 + (ty % 8) * 4 + (tx % 8) // 2
                        if a >= 0x18000:
                            continue
                        ci = (vram[a] >> (4 * (tx & 1))) & 15
                        col = pal[256 + palb * 16 + ci] if ci else None
                    if col is None:
                        continue
                    if mode == 2:
                        objwin.add((sx, sy))
                        continue
                    old = objcol.get((sx, sy))
                    if old is None or prio <= old[1]:
                        objcol[(sx, sy)] = (col, prio, mode == 1)
    win0, win1, wobj = (dispcnt >> 13) & 1, (dispcnt >> 14) & 1, (dispcnt >> 15) & 1
    def inside(hreg, vreg, x, y):
        l, r = hreg >> 8, hreg & 255; tp, bt = vreg >> 8, vreg & 255
        ix = (l <= x < r) if l <= r else (x >= l or x < r)
        iy = (tp <= y < bt) if tp <= bt else (y >= tp or y < bt)
        return ix and iy
    def window_flags(x, y):
        if not (win0 or win1 or wobj):
            return 0x3F
        if win0 and inside(regs[16], regs[18], x, y):
            return regs[20] & 0x3F
        if win1 and inside(regs[17], regs[19], x, y):
            return (regs[20] >> 8) & 0x3F
        if wobj and (x, y) in objwin:
            return (regs[21] >> 8) & 0x3F
        return regs[21] & 0x3F
    bldcnt, bldalpha = regs[13], regs[14]
    eff = (bldcnt >> 6) & 3
    eva, evb = min(16, bldalpha & 31), min(16, (bldalpha >> 8) & 31)
    for y in range(160):
        for x in range(240):
            flags = window_flags(x, y)
            layers = []  # (sort key, colour, target bit, semi-transparent obj)
            for bg in bgs:
                if flags & (1 << bg):
                    c = bgpix[bg](x, y)
                    if c is not None:
                        layers.append(((regs[1 + bg] & 3, 1, bg), c, 1 << bg, False))
            o = objcol.get((x, y))
            if o is not None and flags & 0x10:
                layers.append(((o[1], 0, 0), o[0], 0x10, o[2]))
            layers.sort(key=lambda l: l[0])
            layers.append(((9, 9, 9), pal[0], 0x20, False))
            top, below = layers[0], layers[1] if len(layers) > 1 else layers[0]
            col = top[1]
            if flags & 0x20 and (below[2] & (bldcnt >> 8)) and ((top[3]) or (eff == 1 and top[2] & bldcnt)):
                a, b = c5(top[1]), c5(below[1])
                col = c8(tuple(min(31, (a[k] * eva + b[k] * evb) // 16) for k in range(3)))
            px[x, y] = col
    img.resize((240 * scale, 160 * scale), Image.NEAREST).save(outdir / f"{tag}.png")
    print("wrote", outdir / f"{tag}.png")
