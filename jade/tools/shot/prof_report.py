# Project Jade: turns the "prof" step's samples (JS <pc> lines between JPROF/JPROFEND in a shot log) into the functions
# that took the time, per label. usage: python3 prof_report.py <shot.log or extracted lines> <shot-NAME.nm> [top N]
import bisect, collections, re, sys
log, nm = sys.argv[1], sys.argv[2]
top = int(sys.argv[3]) if len(sys.argv) > 3 else 25
BYLABEL = '--each' not in sys.argv  # hitch samples: all frames of a label together, or each hitch frame apart
addrs, names = [], []
for line in open(nm, errors="replace"):
    p = line.split()
    if len(p) == 3 and p[1] in "tTwW" and not p[2].startswith("$"):
        addrs.append(int(p[0], 16)); names.append(p[2])
def func(pc):
    i = bisect.bisect_right(addrs, pc & ~1) - 1
    return names[i] if i >= 0 else hex(pc)
LEAVES = {"BlitBitmapRect4Bit", "FillBitmapRect4Bit", "WriteSequenceToBgTilemapBuffer", "CopyTileMapEntry", "FillWindowPixelRect", "DrawBar", "Fill.isra.0", "memcpy", "memset", "CpuSet", "CpuFastSet", "LZ77UnCompVram", "LZ77UnCompWram", "Div", "Mod", "Random", "Random32"}
runs = collections.OrderedDict(); cur = None
for line in open(log, errors="replace"):
    m = re.search(r"\b(JPROF|JPROFEND|JS) (\S+)(?: (\S+))?", line)
    if not m: continue
    if m.group(1) == "JPROF": cur = runs.setdefault(m.group(2).split("@")[0] if BYLABEL else m.group(2), collections.Counter())
    elif m.group(1) == "JPROFEND": cur = None
    elif cur is not None:
        pc, lr = int(m.group(2), 16), int(m.group(3) or "0", 16)
        f = "BIOS" if pc < 0x4000 else func(pc)
        if pc < 0x4000 or f in LEAVES or f.startswith("__"):
            f += " <- " + func(lr)  # a BIOS call or a leaf: who called it
        cur[f] += 1
for label, c in runs.items():
    n = sum(c.values())
    print(f"== {label}: {n} samples ")
    for f, k in c.most_common(top):
        print(f"  {k:5d} {100 * k / n:5.1f}%  {f}")
