"""Layout check: does every tile of a map fit its neighbours the way the original game's maps do?

    layout_check.py MAP_X [MAP_Y ...]     check maps of the project
    layout_check.py --drafts FILE.json    check drafts (mapedit format: map, w, h, blocks)
    layout_check.py --changed             every map whose blocks differ from the original game's
    options: --png DIR  a picture of each map with the odd places boxed;  --suggest  what the game puts there

It learns from the untouched maps of the upstream tag (read with git, nothing is stored) which metatiles stand side by side, one
above the other, and in 2x2 blocks. A pair or block that the original maps never use is reported:
  pair    two tiles that never touch in that direction (a cut-off edge, a missing rim)
  corner  a 2x2 block with a shore, cliff, ledge or path edge that never occurs (a straight piece used on a corner)
Odd is not always wrong (some good combinations just never came up), so look at the picture. Run it on EVERY map that is drawn.
Unseen pairs whose touching pixels are plain grass on both sides are left out: nothing can be cut off there.
"""
import argparse, io, json, subprocess, sys, tarfile
from collections import Counter, defaultdict
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).parent))
TAG = "expansion/1.18.0"
# Ground without edges, all alike for the 2x2 check: grass, flowers, tall grass, long grass.
PLAIN = {1, 4, 13, 21}
# Tree crowns, trunks and the grass their tops reach into. They follow a 2x2 grid of their own, so only the pair check looks at them.
TREES = {14, 15, 22, 23, 29, 30, 31, 37, 38, 39, 198, 199, 206, 403, 454, 455, 462, 463, 468, 469, 470, 471, 476, 477, 484, 485,
         486, 487, 498, 499}


# Pieces that only differ by a treetop reaching into them, and left/right twins: a mirrored combination is as good as the original.
SAME = {488: 2, 489: 2, 624: 480, 632: 480, 625: 481, 633: 481, 626: 482, 634: 482, 594: 297, 595: 297}
RIMS = {2, 211, 212}  # grass with the edge of a bank or cliff along its top
TWIN = {}
for _a, _b in ((176, 178), (184, 186), (192, 194), (211, 212), (462, 463), (488, 489), (464, 466), (472, 474), (480, 482), (280, 282),
               (288, 290), (296, 298), (259, 261), (267, 269), (275, 277), (283, 285), (291, 293), (299, 301), (317, 318), (325, 326),
               (213, 214), (400, 402), (408, 410), (468, 469), (470, 471), (476, 477), (484, 485), (486, 487), (454, 455)):
    TWIN[_a], TWIN[_b] = _b, _a


def same(se):
    """SAME for a secondary tileset. A number from 512 on is another tile in each of them: 625 is a path under a treetop in Petalburg's,
    bare red rock in Lavaridge's."""
    own = {"gTileset_Petalburg": range(512, 1024), "gTileset_Mauville": (594, 595)}.get(se, ())
    return {k: v for k, v in SAME.items() if k < 512 or k in own}


# Lavaridge's red rock: what stands on bare rock (625: grass, ash, trees) or reaches into a cliff face from below.
ON = {"gTileset_Lavaridge": {**{i: 625 for i in (518, 519, 694, 695, 702, 704, 705, 706, 707, 712, 713, 714, 715, 720, 721, 726, 727, 728, 729,
                                             734, 735, 738, 739)}, 687: 628, 722: 628, 723: 628, 794: 628, 795: 628, 732: 633, 733: 633}}
GROUND = {"gTileset_Lavaridge": (1, 625)}


def collapse(a, se):
    """For the 2x2 check: plain ground and trees are 1, other things keep their id."""
    b = a.copy()
    b[np.isin(b, list(PLAIN | TREES))] = 1
    for k, v in {**same(se), **ON.get(se, {})}.items():
        b[b == k] = v
    return b


def twin(ids, how):
    """The mirror image, or None if a piece has no known twin."""
    if any(i not in TWIN and i not in PLAIN | {2, 224, 226, 161, 177, 297, 289, 281, 465, 473, 481, 260, 268, 276, 368, 284, 292, 300, 135} for i in ids):
        return None
    t = [TWIN.get(i, i) for i in ids]
    return (t[1], t[0]) if how == "h" else tuple(t) if how == "v" else (t[1], t[0], t[3], t[2])


GRASS_OF = {13: 1, 21: 1, 454: 462, 455: 463}  # tall grass stands on plain grass: its neighbours see the same ground


def pairs(a, se):
    a = a.copy()
    for k, v in {**GRASS_OF, **ON.get(se, {})}.items():
        a[a == k] = v
    H, W = a.shape
    for y in range(H):
        for x in range(W):
            if x + 1 < W:
                yield "h", int(a[y, x]), int(a[y, x + 1]), x, y
            if y + 1 < H:
                yield "v", int(a[y, x]), int(a[y + 1, x]), x, y


def blocks2(a, se):
    b = collapse(a, se)
    H, W = b.shape
    for y in range(H - 1):
        for x in range(W - 1):
            yield (int(b[y, x]), int(b[y, x + 1]), int(b[y + 1, x]), int(b[y + 1, x + 1])), x, y


class Learnt:
    def __init__(self):
        raw = subprocess.run(["git", "-C", str(ROOT), "archive", TAG, "data/layouts"], capture_output=True, check=True).stdout
        t = tarfile.open(fileobj=io.BytesIO(raw))
        files = {m.name: m for m in t.getmembers() if m.isfile()}
        read = lambda n: t.extractfile(files[n]).read()
        self.sides = {}
        self.maps, self.pair, self.block = {}, defaultdict(Counter), defaultdict(Counter)
        for l in json.loads(read("data/layouts/layouts.json"))["layouts"]:
            if not l.get("blockdata_filepath") or l["blockdata_filepath"] not in files:
                continue
            W, H = l["width"], l["height"]
            v = np.frombuffer(read(l["blockdata_filepath"]), "<u2")
            if len(v) < W * H:
                continue
            a = (v[:W * H].reshape(H, W) & 1023).astype(int)
            self.maps[l["id"]] = a
            pr, se = l["primary_tileset"], l["secondary_tileset"]
            for d, p, q, _, _ in pairs(a, se):
                self.pair[self.key(pr, se, (p, q))][(d, p, q)] += 1
            for k, _, _ in blocks2(a, se):
                self.block[self.key(pr, se, k)][k] += 1

    def plain_sides(self, pr, se):
        """For each metatile, which of its four sides show nothing but grass (g) or bare rock (r)."""
        if (pr, se) not in self.sides:
            import mapedit as me
            from PIL import Image
            at = np.array(Image.open(io.BytesIO(me.pair_data(pr, se)[0])).convert("RGB")).astype(int)
            t = lambda i: at[i // 16 * 16:i // 16 * 16 + 16, i % 16 * 16:i % 16 * 16 + 16] if i // 16 * 16 < at.shape[0] else None
            ok = [{tuple(c) for c in t(i).reshape(-1, 3)} for i in GROUND.get(se, (1,))]
            f = lambda line: next((n for n, k in enumerate(ok, 1) if sum(tuple(c) in k for c in line) >= 14), 0)
            self.sides[(pr, se)] = {i: dict(l=f(b[:, 0]), r=f(b[:, 15]), t=f(b[0]), b=f(b[15])) for i in range(1024) if (b := t(i)) is not None}
        return self.sides[(pr, se)]

    @staticmethod
    def key(pr, se, ids):
        """Tiles under 512 come from the primary tileset and are shared by every map that uses it."""
        return (pr, se) if any(i >= 512 for i in ids) else (pr, "")

    def seen_pair(self, pr, se, d, p, q):
        if d == "v" and p in RIMS:  # below its rim this is plain grass
            return self.seen_pair(pr, se, d, 1, q) or bool(self.pair[self.key(pr, se, (p, q))][(d, p, q)])
        m = twin((p, q), d)
        return bool(self.pair[self.key(pr, se, (p, q))][(d, p, q)] or (m and self.pair[self.key(pr, se, m)][(d, *m)]))

    def seen_block(self, pr, se, k):
        if not set(k) - {1}:
            return True
        m = twin(k, "")
        if self.block[self.key(pr, se, k)][k] or (m and self.block[self.key(pr, se, m)][m]):
            return True
        return bool(set(k[:2]) & RIMS) and self.seen_block(pr, se, tuple(1 if i in RIMS else i for i in k[:2]) + k[2:])

    def check(self, a, pr, se):
        out, seen = [], set()
        side = self.plain_sides(pr, se)
        for d, p, q, x, y in pairs(a, se):
            if 0 != side[p]["r" if d == "h" else "b"] == side[q]["l" if d == "h" else "t"]:
                continue
            if not self.seen_pair(pr, se, d, p, q):
                out.append(("pair", x, y, (p, q), d))
                seen |= {(x, y), (x + 1, y) if d == "h" else (x, y + 1)}
        for k, x, y in blocks2(a, se):
            if not self.seen_block(pr, se, k):
                if not {(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)} & seen:
                    out.append(("corner", x, y, k, ""))
        return out

    def better(self, a, pr, se, x, y):
        """What the game's maps put at x,y between the same four neighbours."""
        n = Counter()
        H, W = a.shape
        cand = {q for t in ((pr, ""), (pr, se)) for (d, p, q) in self.pair[t]}
        for c in cand:
            s = 1
            for d, dx, dy, first in (("h", -1, 0, 1), ("h", 1, 0, 0), ("v", 0, -1, 1), ("v", 0, 1, 0)):
                X, Y = x + dx, y + dy
                if 0 <= X < W and 0 <= Y < H:
                    o = int(a[Y, X])
                    t = (o, c) if first else (c, o)
                    s *= self.pair[self.key(pr, se, t)][(d, *t)]
            if s:
                b = a.copy()
                b[y, x] = c
                odd = sum(1 for k, X, Y in blocks2(b[max(0, y - 1):y + 2, max(0, x - 1):x + 2], se)
                          if set(k) - {1} and not self.block[self.key(pr, se, k)][k])
                n[c] = s if not odd else 0
        return [c for c, v in n.most_common(4) if v]


def picture(m_like, a, found, path, z=2):
    import mapedit as me, mapview as mv
    from PIL import Image, ImageDraw
    lay = mv.layouts()[mv.map_json(m_like)["layout"]]
    at = Image.open(io.BytesIO(me.pair_data(lay["primary_tileset"], lay["secondary_tileset"])[0])).convert("RGB")
    H, W = a.shape
    im = Image.new("RGB", (W * 16, H * 16))
    for y in range(H):
        for x in range(W):
            t = int(a[y, x])
            im.paste(at.crop((t % 16 * 16, t // 16 * 16, t % 16 * 16 + 16, t // 16 * 16 + 16)), (x * 16, y * 16))
    im = im.resize((im.width * z, im.height * z), 0)
    d = ImageDraw.Draw(im)
    s = 16 * z
    for kind, x, y, _, way in found:
        w, h = (2, 2) if kind == "corner" else (2, 1) if way == "h" else (1, 2)
        d.rectangle([x * s, y * s, (x + w) * s - 1, (y + h) * s - 1], outline=(255, 0, 0) if kind == "pair" else (255, 0, 255), width=2)
    im.save(path)


def main():
    import mapview as mv
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("maps", nargs="*")
    ap.add_argument("--drafts", nargs="*", default=[])
    ap.add_argument("--changed", action="store_true")
    ap.add_argument("--png")
    ap.add_argument("--suggest", action="store_true")
    o = ap.parse_args()
    L = Learnt()
    todo = []
    for m in o.maps:
        l = mv.Layout(m)
        todo.append((m, m, (np.array([int(v) for v in l.blocks]) & 1023).reshape(l.height, l.width)))
    for f in o.drafts:
        d = json.load(open(f, encoding="utf8"))
        like = (d.get("new") or {}).get("like") or d["map"]
        todo.append((Path(f).stem, like, (np.array(d["blocks"]) & 1023).reshape(d["h"], d["w"])))
    if o.changed:
        for m in mv.map_folders():
            j = mv.map_json(m)
            if j["layout"] not in mv.layouts():
                continue
            lay = mv.layouts()[j["layout"]]
            v = np.fromfile(ROOT / lay["blockdata_filepath"], "<u2")
            a = (v[:lay["width"] * lay["height"]] & 1023).reshape(lay["height"], lay["width"]).astype(int)
            old = L.maps.get(j["layout"])
            if old is None or old.shape != a.shape or (old != a).any():
                todo.append((m, m, a))
    bad = 0
    for name, like, a in todo:
        lay = mv.layouts()[mv.map_json(like)["layout"]]
        found = L.check(a, lay["primary_tileset"], lay["secondary_tileset"])
        bad += len(found)
        print(f"{name}: {a.shape[1]}x{a.shape[0]}, {len(found)} odd places")
        for kind, x, y, ids, way in found:
            s = ""
            if o.suggest:
                cells = [(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)] if kind == "corner" else [(x, y), (x + 1, y) if way == "h" else (x, y + 1)]
                s = "  fits: " + ", ".join(f"({X},{Y}) {b}" for X, Y in cells if (b := L.better(a, lay["primary_tileset"], lay["secondary_tileset"], X, Y)))
            print(f"  {kind:6} at {x},{y}{' ' + {'h': 'side by side', 'v': 'above/below'}[way] if way else ''}: {ids}{s}")
        if o.png:
            Path(o.png).mkdir(parents=True, exist_ok=True)
            picture(like, a, found, Path(o.png) / f"{name}.png")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
