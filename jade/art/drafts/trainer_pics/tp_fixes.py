# Hand fixes for tp_fix.py: {name: {row: 64-char string}}, '?' keeps the pixel.
# put(rows, y, x0, s) writes s at column x0 of row y; everything else in the
# row is kept ('?').
FIX = {}
# {name: [(y0, y1, x0, x1, {from: to})]}: colour swaps on the sampled image, before cleanup
REMAP = {}

def put(rows, y, x0, s, clear=None):
    """Write s at (x0, y). clear=(a, b) first blanks columns a..b-1 of that row."""
    r = list(rows.get(y, '?' * 64))
    if clear:
        for x in range(*clear):
            r[x] = '.'
    for i, ch in enumerate(s):
        if ch != '?':
            r[x0 + i] = ch
    rows[y] = ''.join(r)

# ======================= Drake (Orange Islands) =======================
D = FIX['drake_orange'] = {}
# Head redrawn on the AI's layout (face cols 27-34, rows 9-18): spiky hair
# with a 1px tip on each spike and highlights on the left, the bang dipping
# at col 30, angry brows over Gen 3 eyes (white outside, pupil inside, as
# Brawly's), nose pixel, toothy grin, ear inside the hair on the right.
HEAD = {
    2:  '..........K...........',
    3:  '.....K...KdK...K......',
    4:  '.....KK.KdhdK.KdK.....',
    5:  '....KdhKdhLhdKKdK.K...',
    6:  '...KdhLhdhLhhddhdKdK..',
    7:  '..KddhLhddhhdhLhdddK..',
    8:  '...KdhhhddhhhddhhdK...',
    9:  '...KddSdhdSSddhddK....',
    10: '....KsSSdSSSsdhddK....',
    11: '....KoKSSSSKsdhdK.....',
    12: '.....oSKSSKSsdoK......',
    13: '.....oWKSSKWsdsK......',
    14: '.....oSSSSSsssoK......',
    15: '.....oSsSSSssodK......',
    16: '.....oSoWWosodK.......',
    17: '....KqoSSSSsodRK......',
}
for y, s in HEAD.items():
    assert len(s) == 22, (y, len(s))
    put(D, y, 22, s, clear=(16, 50))

# the trousers sample closer to the hair tones: give them the trouser ramp
REMAP['drake_orange'] = [(36, 64, 22, 50, {'h': 'm', 'L': 'l'})]

# arms: the AI drew black + brown (a double outline); keep one, the brown becomes skin shade
REMAP['drake_orange'] += [(19, 36, 17, 25, {'o': 's'}), (19, 34, 38, 48, {'o': 's'})]

def seg(y, parts, clear=(14, 50)):
    """Row y = blank over clear, then each (col, text) written in place."""
    put(D, y, 0, '', clear=clear)
    for x0, s in parts:
        put(D, y, x0, s)

def leg(a, b):
    """Trouser leg interior from col a to b inclusive, lit from the left."""
    w = b - a + 1
    return 'K' + ('l' + 'm' * (w - 2) + 'd' if w > 2 else 'm' * w) + 'K'

# shirt hem, then a 2-row belt with a buckle (the AI's 3-row black band merged with the outline)
put(D, 33, 26, 'dddddddd')
put(D, 34, 26, 'KKKgGKKK')
put(D, 35, 26, 'KKKGWKKK')
# lower body redrawn: left glove hanging (cols 18-22), right glove on the hip,
# trousers in a wide stance, boots with a highlight, soles on rows 59/60
seg(36, [(18, 'KGWWGK'), (24, 'lmmmmmmdmmm'), (35, 'KGWWgK')])
seg(37, [(18, 'KWWWGK'), (24, 'lmmmmmddmmmm'), (36, 'KWGK')])
seg(38, [(17, 'KGWWWgK'), (24, 'lmmmmmdKdmmmmmdK')])
seg(39, [(17, 'KGWWGgK'), (24, 'lmmmmmdKdmmmmmdK')])
seg(40, [(18, 'KgGGgK'), (24, 'lmmmmmdKdmmmmmdK')])
seg(41, [(19, 'KKKKK'), (24, 'lmmmmmdKdmmmmmdK')])
seg(42, [(23, 'K' + 'lmmmmmdKdmmmmmdK')])
seg(43, [(23, 'K' + 'lmmmmmdKdmmmmmmdK')])
seg(44, [(23, 'K' + 'lmmmmmdKKdmmmmmdK')])
LEGS = {  # row: (left leg a, b), (right leg a, b)
    45: ((24, 30), (34, 39)), 46: ((24, 30), (34, 40)), 47: ((24, 29), (34, 40)),
    48: ((23, 29), (34, 40)), 49: ((23, 29), (34, 41)), 50: ((23, 29), (35, 41)),
    51: ((23, 28), (35, 41)), 52: ((23, 28), (35, 41)), 53: ((23, 28), (36, 41)),
    54: ((23, 28), (36, 41)),
}
for y, ((a, b), (c, e)) in LEGS.items():
    seg(y, [(a - 1, leg(a, b)), (c - 1, leg(c, e))])
# boots: black, lit edge in trouser mid, one shine pixel; the left boot points left
seg(55, [(21, 'KKKKKKKKK'), (35, 'KKKKKKKK')])
seg(56, [(20, 'KmdddddddK'), (35, 'KmddddddK')])
seg(57, [(19, 'KmlddddddK'), (35, 'KmlddddddK')])
seg(58, [(19, 'KmmddddddK'), (35, 'KmmdddddK')])
seg(59, [(19, 'KKKKKKKKKK'), (35, 'KmdddddK')])
seg(60, [(35, 'KKKKKKKK')])
seg(61, [])

# shirt: the AI's grey-brown highlights sample as hair; make them shirt grey
REMAP['drake_orange'] += [(22, 33, 26, 34, {'h': 'm', 'L': 'm'})]
# vest panels lit from the left: the first red pixel of each row in a panel turns light red
HIGHLIGHT = {'drake_orange': [(19, 36, 23, 29, 'r', 'R'), (19, 36, 33, 39, 'r', 'R')]}
put(D, 18, 37, 'qKKK')            # shoulder top: the stray hair pixel was outline
put(D, 19, 25, 'q')
put(D, 19, 29, 'qssss')           # neck
put(D, 20, 29, 'sSSs')            # tank-top V
put(D, 21, 29, 'SSSs')
put(D, 22, 28, 'ddSSd')
put(D, 23, 28, 'mdddd')
put(D, 24, 28, 'mdddd')
put(D, 25, 28, 'mdddd')
# Poke Ball logo, 3x3 on the shirt (cols 29-31)
put(D, 26, 28, 'mRRrd')
put(D, 27, 27, 'KmKWKd')
put(D, 28, 27, 'KmWWGd')
for y in range(29, 33):
    put(D, y, 28, 'mdddd')
put(D, 32, 18, '.KsSS')           # left arm: smooth the 1px bump
# bent right arm: the background seen between arm and body becomes a shadow gap
put(D, 28, 39, 'KK')
put(D, 29, 38, 'KKK')
put(D, 30, 38, 'KKK')
put(D, 31, 39, 'KK')
put(D, 32, 39, 'KK')
put(D, 33, 41, 'G')

# knee folds (shadow creases) so the trousers aren't flat tubes
put(D, 47, 27, 'dd')
put(D, 48, 26, 'd')
put(D, 47, 37, 'd')
put(D, 48, 37, 'dd')
put(D, 49, 38, 'd')
seg(57, [(19, 'KmlddddddK'), (35, 'KmldddddK')])   # right toe no longer pokes out
