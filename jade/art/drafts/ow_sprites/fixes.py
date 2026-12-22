# Hand corrections, one 16-char row string per (sheet row, column) frame.
# Sheet rows: 0 = facing down, 1 = facing up, 2 = facing left.
# Columns: 0 = stand, 1 = walk A, 2 = walk B. Walk rows < SPLIT are copied
# from the stand frame shifted down 1px (as vanilla Gen 3 sprites do), so a
# walk frame only lists its legs.
import sys
sys.path.insert(0, 'jade/art/drafts/ow_sprites')
from quant import PAL

LET = {
    'teal_girl_ai': '.KdmlhNBbgWwSsr',
    'black_hair_ai': '.KhHcCxSsRWwz',
    'drake_orange_ai': '.KhHpPSsoRrWGLQ',
}
PAL_FINAL = {
    'teal_girl_ai': PAL['teal_girl_ai'],
    # hair lifted off the black outline so the spikes read; z = new mid skin shadow
    # s (skin outline) toned from red to brown so the profile chin stops reading as a smear
    'black_hair_ai': [PAL['black_hair_ai'][0], (16, 16, 24), (48, 48, 64), (80, 80, 96)]
                     + PAL['black_hair_ai'][4:8] + [(104, 56, 48)] + PAL['black_hair_ai'][9:]
                     + [(200, 128, 104)],
}
SPLIT = 29
SHIFT_LEFT = {}
# back view of the cloak was a lighter brown than the front: swap mid/light brown
SWAP = {'black_hair_ai': {(1, 0): ((23, 29), 'x', 'C')}}
# Drake (Orange Islands): hair lifted off the outline with a highlight (L),
# trousers/shirt kept dark slate, red vest two tones, white gloves.
PAL_FINAL['drake_orange_ai'] = [PAL['drake_orange_ai'][0], (16, 16, 24), (40, 32, 40), (72, 60, 64),
    (40, 40, 56), (72, 72, 88), (248, 192, 136), (216, 144, 104), (128, 64, 56),
    (200, 48, 48), (128, 32, 40), (248, 248, 248), (176, 184, 200), (112, 96, 96),
    (112, 112, 136)]   # Q = trouser highlight, so the legs read against the boots
FIX = {'teal_girl_ai': {}, 'black_hair_ai': {}, 'drake_orange_ai': {}}

# ======================= teal girl =======================
T = FIX['teal_girl_ai']
# Lisia. Facing down: ears symmetric, loose strands and body hole removed,
# collar/bow centred, crop-top midriff kept, both legs skin with mirrored shoes.
T[(0, 0)] = {
    17: '..KllllmSSsNmK..',
    18: '.rSlmdsSSsdmlSr.',
    19: '.rSldWKSSKWdlSr.',
    20: '..rlmSdSSdSmlr..',
    21: '..dlmsSSSSsmld..',
    22: '..dldrsSSsrdld..',
    23: '..KsSWgKKgWSsK..',
    24: '.KWWSNBNNBNSWWK.',
    25: '.rSwNBBbbBBNwSr.',
    26: '..KwBbNSSNbBwK..',
    27: '...KWNWWWWNWK...',
    28: '....KSSKKSSK....',
    29: '....KbBKKBbK....',
    30: '.....KK..KK.....',
}
T[(0, 1)] = {29: '....KSSKKBbK....', 30: '....KbBK.KK.....', 31: '.....KK.........'}
T[(0, 2)] = {29: '....KbBKKSSK....', 30: '.....KK.KBbK....', 31: '.........KK.....'}
# facing up: stray lock removed, midriff at the same height as the front
T[(1, 0)] = {
    20: '..rmdmmmmmmmmr..',
    21: '...rmdmmmmdmr...',
    22: '...gwWNNNNWwg...',
    23: '..KsSwWwwWwSsK..',
    24: '.KWWsNBbbBNsWWK.',
    25: '.rSwNgwWWwgNwSr.',
    26: '..KwBbNssNbBwK..',
    27: '...KWNWWWWNWK...',
    28: '....KssKKssK....',
    29: '....KbBKKBbK....',
    30: '.....KK..KK.....',
}
T[(1, 1)] = {29: '....KssKKBbK....', 30: '....KbBK.KK.....', 31: '.....KK.........'}
T[(1, 2)] = {29: '....KbBKKssK....', 30: '.....KK.KBbK....', 31: '.........KK.....'}
# facing left: eye white moved in front of the pupil, ponytail hole filled,
# skirt outlined, legs skin like the other views.
T[(2, 0)] = {
    18: '..rmWKdmldmmmKmd',
    19: '..rSSdSmldmmmKmd',
    20: '..rSSSSmlSsmKmd.',
    21: '...rsssmlSsK.d..',
    25: '....KsgWWgNNK...',
    26: '...KWBNSsNbWK...',
    28: '.....KSSsK......',
}
# Side steps: hem flares 1px; the front leg is planted at full standing height
# (a row of leg, shoe, sole) and the back foot is lifted 1px. The legs overlap
# as one block (near leg light, far leg shaded), only the feet split.
# A = near leg in front, B = far leg in front.
T[(2, 1)] = {28: '...KwWWrrWWwK...', 29: '..KSSSsssBBK....',
             30: '..KbbBK..KKK....', 31: '...KKK..........'}
T[(2, 2)] = {28: '...KwWWrrWWwK...', 29: '..KsssSSSbBK....',
             30: '..KBBBK..KKK....', 31: '...KKK..........'}

# ======================= black hair =======================
B = FIX['black_hair_ai']
# Zinnia. Facing down: blush blobs and the dark-red jaw band replaced by real
# face shading, crop-top midriff kept, hands mirrored, cloak hem symmetric.
B[(0, 0)] = {
    21: '...KhzSSSSzhK...',
    22: '...cKwsSSswKc...',
    25: '.sSSKhhhhWRKSSs.',
    26: '..ccxHSSSSHxcc..',
    28: '.cCcKWSKKSWKcCc.',
    29: '.cc.KCHKKHCK.cc.',
}
B[(0, 1)] = {29: '.cCcKWSKKHCKcCc.', 30: '.cc.KCHK.KK..cc.', 31: '.....KK.........'}
B[(0, 2)] = {29: '.cCcKCHKKSWKcCc.', 30: '.cc..KK.KHCK.cc.', 31: '.........KK.....'}
# facing up: hair tie red, legs and shoes match the front
B[(1, 0)] = {
    13: '..KHhHHRhHhK....',
    28: '..cCKwzKKzwKCc..',
    29: '..c.KCHKKHCK.c..',
}
B[(1, 1)] = {29: '..cCKwzKKHCKCc..', 30: '..c.KCHK.KK..c..', 31: '.....KK.........'}
B[(1, 2)] = {29: '..cCKCHKKzwKCc..', 30: '..c..KK.KHCK.c..', 31: '.........KK.....'}
# facing left: eye looked backwards (white behind pupil) -> fixed; cloak
# tip that used the hair colour -> brown.
B[(2, 0)] = {
    19: '..hhWcSh' + 'Hhhh' + 'K...',
    20: '...sSKShhShhK...',
    28: '......KWwK.c.c..',
}
# side steps: same structure as Lisia's, under the cloak, in her leg wraps
# (the front leg starts a row higher, at the cloak's front edge, so it slopes)
B[(2, 1)] = {28: '....KWCxsscCcxc.', 29: '..KWWWwwwCCK.c..',
             30: '..KCHHK..KKK....', 31: '...KKK..........'}
B[(2, 2)] = {28: '....KwCxsscCcxc.', 29: '..KwwwWWWCHK.c..',
             30: '..KCCCK..KKK....', 31: '...KKK..........'}

# ======================= Drake (Orange Islands) =======================
D = FIX['drake_orange_ai']
# Standing frames redrawn on the AI layout: silhouette outlined (skin edges
# brown), noise removed, symmetric gloves, hair highlight on the screen-left
# side in every view. Eyes are the AI's own (white outside, 1x2 pupil inside,
# brow above: the user likes how intense they look). Legs follow vanilla
# hiker.png: trouser legs, dark boots, soles. The watermark sat in the last
# walk frame's chest, which the build replaces with the standing torso.
_blank = '................'
D[(0, 0)] = dict(enumerate([_blank] * 11 + [
    '.......KK.......',   # 11
    '....K.KLHKK.....',
    '...KHKHLHHHKK...',
    '...KHLHHHHHHK...',
    '.KKHHhHHHHhHHKK.',
    '..KhhShHHhShhK..',   # 16
    '..KhsSShhSSshK..',
    '.oSKShSSSShSKSo.',
    '.oSoSWKSSKWSoSo.',
    '..ossSKSSKSsso..',
    '...osSSSSSSso...',   # 21
    '...KRosSSsoRK...',
    '..oSrRKssKRrSo..',
    '.KWSrRPssPRrSWK.',
    '.KWGrRPPPPRrGWK.',
    '..KKKrKGGKrKKK..',   # 26
    '...KpPPPPPPpK...',
    '...KpQPKKPQpK...',
    '...KhHhKKhHhK...',
    '....KKK..KKK....',
    _blank]))
D[(1, 0)] = dict(enumerate([_blank] * 11 + [
    '.......KK.......',   # 11
    '.....KKLHK.K....',
    '...KKHLHHHKHK...',
    '...KHLHHHHHHK...',
    '.KKHHHHHHHHHHKK.',
    '..KhHHHHHHHHhK..',   # 16
    '..KhhHHHHHHhhK..',
    '.oshhhHHHHhhhso.',
    '.oshhhhHHhhhhso.',
    '..oKhhhhhhhhKo..',
    '...oKhhhhhhKo...',   # 21
    '...KRRrrrrRRK...',
    '..oSrRRRRRRrSo..',
    '.KWSrRRRRRRrSWK.',
    '.KWGrRRRRRRrGWK.',
    '..KKKrRRRRrKKK..',   # 26
    '...KpPPPPPPpK...',
    '...KpQPKKPQpK...',
    '...KhHhKKhHhK...',
    '....KKK..KKK....',
    _blank]))
D[(2, 0)] = dict(enumerate([_blank] * 11 + [
    '.......KK.......',   # 11
    '....K.KLHKKK....',
    '...KHKHLHHHhKK..',
    '..KHLHHHHHHHK...',
    '..KHHHhHHHHHhK..',
    '..KHhSShHhHHhhK.',   # 16
    '..KhSSSShhhhhK..',
    '..oSSShShhhhhK..',
    '..oSSKWShhhhhK..',
    '..oSSKSsSshhK...',
    '...oSSSssSshK...',   # 21
    '....oooosKKK....',
    '.....KPrRRRrK...',
    '.....KPrSsRrK...',
    '.....KPrSsRrK...',
    '.....KKKWGrK....',   # 26
    '.....KPpWGK.....',
    '.....KPQPpK.....',
    '....KhhHhK......',
    '.....KKKK.......',
    _blank]))
# Front/back steps (hiker.png): the stepping leg keeps the full trouser width
# and angles in under the body; the other leg falls into shadow and shows only
# its boot tucked against the hem, so the legs overlap as one block.
for r in (0, 1):
    D[(r, 1)] = {28: '...KpQPPPpppK...', 29: '...KKpQPKhhK....',
                 30: '....KhHhK.......', 31: '.....KKK........'}
    D[(r, 2)] = {28: '...KpppPPPQpK...', 29: '....KhhKPQpKK...',
                 30: '.......KhHhK....', 31: '........KKK.....'}
# Side steps (hiker.png): a wide stride. The trousers stay one block down to
# the knees; only the boots split, the planted one a row lower than the lifted one.
# A: far leg forward (shaded, boot lifted), near leg back (lit, boot planted).
# B: near leg forward and planted, far leg back with its boot lifted.
D[(2, 1)] = {28: '...KppPpWGKQPK..', 29: '..KhhppKKPPQPK..',
             30: '..KKKK...KhHhK..', 31: '..........KKK...'}
D[(2, 2)] = {28: '...KPQPpWGKppK..', 29: '..KPQPPKKpphhK..',
             30: '..KhHhK...KKKK..', 31: '...KKK..........'}
