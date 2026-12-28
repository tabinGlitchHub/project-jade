"""The floating island over the bay west of Slateport (G25-k): makes data/tilesets/secondary/sky_isle/ and the map's blocks.

plan.json is the island as drawn with the General and Mossdeep tiles. Ground, cliffs, water and trees keep the game's own tiles, so
they follow the seasons and move by themselves. Only the sky, the clouds, the hanging rock and what stands before them is made here.

    python jade/art/drafts/sky_isle/make_isle.py OUT.json      # from the repo root; OUT.json gets w, h, blocks and border
"""
import json
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image

ROOT=Path(__file__).resolve().parents[4]; sys.path.insert(0,str(ROOT/'jade/tools'))
import mapview as mv

plan=json.loads((Path(__file__).parent/'plan.json').read_text(encoding='utf-8'))
M,BITS,L,river,U=(np.array([[int(v) for v in r.split()] for r in plan[k]]) for k in ('metatile','bits','level','river','rock'))
river,U,rim=river>0,U>0,plan['rim']; H,W=M.shape
SKY=np.array([115,189,247]); im=np.zeros((H*16,W*16,3),int)+SKY; MASK={}
# clouds, three flat tones as in the weather sprites
STAMP={}
def cloud(cx,cy,w):
    """one of a few cloud shapes, laid on the 8-pixel grid so that they share their tiles"""
    w=min((30,44,62,84),key=lambda v:abs(v-w)); cx,cy=(round(v/8)*8 for v in(cx,cy))
    if w not in STAMP:
        r=np.random.default_rng(w); puffs=[(100+dx*w,60-abs(np.cos(dx*1.5))*w*.16+r.uniform(-3,3),w*(.24-.12*abs(dx))+3) for dx in np.linspace(-1,1,7)]
        yg,xg=np.mgrid[0:80,0:200]; body=np.zeros(yg.shape,bool); lit=body.copy(); top=body.copy()
        for px,py,q in puffs:
            body|=(np.hypot((xg-px),(yg-py)*1.15)<q)&(yg<60+w*.08); lit|=np.hypot(xg-px+1.5,(yg-py)*1.15+3)<q*.86; top|=np.hypot(xg-px+3,(yg-py)*1.15+5)<q*.6
        STAMP[w]=body.astype(int)+(body&lit)+(body&top&lit)
    t=STAMP[w]; Y0,X0=cy-56,cx-96
    for v,c in((1,(181,214,247)),(2,(222,239,255)),(3,(255,255,255))):
        q,p=np.nonzero(t==v); q,p=q+Y0,p+X0; k=(q>=0)&(q<H*16)&(p>=0)&(p<W*16); im[q[k],p[k]]=c
for c in plan['clouds']: cloud(*c)
for y in range(H):
    for x in range(W):
        if U[y,x]:
            up_=0
            while y-up_-1>=0 and U[y-up_-1,x]: up_+=1
            shade=min(up_//3,2); u=lambda a,b:(0<=y+a<H and 0<=x+b<W and (U[y+a,x+b] or L[y+a,x+b]>0))
            v=(x*5+y*3)%4; a=np.ones((16,16),bool); j=np.arange(16)
            pr=np.array([[2,1,1,2,3,3,2,1,0,1,2,2,3,2,1,1],[1,2,3,3,2,1,1,2,3,4,3,2,1,1,0,1],[0,1,1,2,2,3,2,2,1,1,2,3,3,2,1,0],[2,3,2,1,1,0,1,2,2,3,4,3,2,2,1,1]])[v]
            Yg,Xg=np.mgrid[0:16,0:16]
            if not u(0,-1): a&=Xg>=pr[:,None]
            if not u(0,1): a&=Xg<=15-pr[::-1][:,None]
            if not u(1,0):
                b=np.array([[3,4,6,7,6,4,3,2,2,4,7,9,8,6,4,3],[2,3,4,5,7,9,10,9,7,5,3,2,3,5,4,3],[4,6,8,7,5,3,2,3,5,8,10,8,6,4,3,2],[3,5,7,6,4,3,4,6,9,8,6,4,2,3,4,4]])[v]; a&=Yg<=15-b[None,:]+2
                if not u(0,-1): a&=(15-Xg)**1+0<=15-(Yg-4).clip(0)*.9
                if not u(0,1): a&=Xg<=15-(Yg-4).clip(0)*.9
            q=np.pad(a,1,constant_values=True); q[0]=True
            edge=a&~(q[1:-1,:-2]&q[1:-1,2:]&q[2:,1:-1]); MASK[y,x]=(a,edge,shade)

# ---------------------------------------------------------------- export: metatiles made of the general tileset's own tiles over sky
GEN=mv.Layout('MAP_MOSSDEEP_CITY'); face=GEN.metatile(169)[0][:4]
back=im.copy()
im[:]=SKY; wfx=[x for x in range(W) if river[rim,x]]; bottom=max(y for y in range(H) if U[y,wfx[0]-3:wfx[-1]+4].any())-3     # the cloud the waterfall ends in lies over it
mid=(wfx[0]+wfx[-1]+1)*8
for x,y,w in((mid+4,(bottom+5)*16+10,44),(mid+28,(bottom+5)*16+14,30),(mid-34,(bottom+5)*16+14,30)): cloud(x,y,w)
front=im.copy(); fm=(front!=SKY).any(-1)
SP=[(0,0,0),tuple(SKY),(181,214,247),(222,239,255),(255,255,255)]; P3=GEN.palette(3); P10=GEN.palette(10)
dim=lambda f:[tuple(int(v*f) for v in c) for c in P3]
pals={6:SP,7:dim(.82),8:dim(.66),10:P10}
order=[bytes(64)]; index={bytes(64):0}
def add(px):
    """tile number and flips of an 8x8 picture of palette numbers"""
    px=np.asarray(px,np.uint8)
    for f in range(4):
        q=px[::-1] if f&2 else px; q=q[:,::-1] if f&1 else q
        if q.tobytes() in index: return 512+index[q.tobytes()]|f<<10 if q.any() else 0
    index[px.tobytes()]=len(order); order.append(px.tobytes()); return 512+len(order)-1
def ent(px,pal):
    e=add(px); return e|pal<<12 if e else 0
quad=lambda a:[a[j//2*8:j//2*8+8,j%2*8:j%2*8+8] for j in range(4)]
def skyidx(pic,y,x):
    c=pic[y*16:y*16+16,x*16:x*16+16]; o=np.zeros((16,16),np.uint8)
    for i,p in enumerate(SP[1:],1): o[(c==p).all(-1)]=i
    return o
def rockidx(y,x):
    a,edge,shade=MASK[y,x]; t=np.zeros((16,16),np.uint8)
    for j,e in enumerate(face):
        q=np.array(GEN.tile(e&1023),np.uint8).reshape(8,8); q=q[:,::-1] if e>>10&1 else q; q=q[::-1] if e>>11&1 else q; t[j//2*8:j//2*8+8,j%2*8:j%2*8+8]=q
    t[edge]=8; t[~a]=0; return t,(3,7,8)[shade]
copied={}
def foot(e,rock):
    """a cliff foot without the foam line it has in water: over rock the line goes, over sky it becomes the rock's dark edge"""
    if not e&1023: return e
    q=np.array(GEN.tile(e&1023),np.uint8).reshape(8,8).copy()
    if e>>12!=3 or not (q==5).any(): return e
    q[q==5]=0 if rock else 8; f=add(q); return (f^(e&0xC00))|e&0xF000 if f else 0
def own(e):
    """a tile of Mossdeep's (the round trees) into this tileset"""
    if e&1023<512: return e
    q=np.array(GEN.tile(e&1023),np.uint8).reshape(8,8); f=add(q); return (f^(e&0xC00))|e&0xF000
mets=[]; key={}; out=np.zeros((H,W),int); WATER=range(0x1c6,0x1ce)
def met(e,attr,plain=None):
    if plain is not None: return plain
    k=(tuple(e),attr)
    if k not in key: key[k]=len(mets); mets.append(k)
    return 512+key[k]
solid=met([ent(q,6) for q in quad(np.ones((16,16),np.uint8))]+[0]*4,0x1000)
for y in range(H):
    for x in range(W):
        sky=[ent(q,6) for q in quad(skyidx(back,y,x))]; i=int(M[y,x]); below=y+1<H and U[y+1,x]
        if x in wfx and rim<y<=bottom+5:                                       # the waterfall, and the cloud over its end
            f=skyidx(front,y,x); f[~fm[y*16:y*16+16,x*16:x*16+16]]=0; out[y,x]=met(list(GEN.metatile(185)[0][:4])+[ent(q,6) for q in quad(f)],0x1000)|1<<10
        elif L[y,x]==0 and not U[y,x]:
            f=skyidx(front,y,x); v=fm[y*16:y*16+16,x*16:x*16+16]; b=skyidx(back,y,x); b[v]=f[v]; out[y,x]=met([ent(q,6) for q in quad(b)]+[0]*4,0x1000)|1<<10
        elif U[y,x] and L[y,x]==0:
            t,p=rockidx(y,x); f=skyidx(front,y,x); v=fm[y*16:y*16+16,x*16:x*16+16]; assert not v.any(),('cloud over rock',x,y)
            out[y,x]=met(sky+[ent(q,p) for q in quad(t)],0x1000)|1<<10
        elif river[y,x]:
            e,a=GEN.metatile(i)
            out[y,x]=met(e[:8],0x1000)|1<<10 if y==rim else i|4<<10   # the rim is closed: nobody rides over it
        else:
            if below and i==121: i=124
            e,a=GEN.metatile(i); col=int(BITS[y,x])
            n4=[(y+c,x+d) for c,d in((1,0),(0,-1),(0,1)) if 0<=y+c<H and 0<=x+d<W]
            near=[(y+c,x+d) for c in(-1,0,1) for d in(-1,0,1)]
            if e[0]&1023 in WATER:
                on_rock=any(U[q] for q in n4) and (below or not any(L[q]==0 and not U[q] for q in n4))
                out[y,x]=met((list(face) if on_rock else sky)+[foot(v,on_rock) for v in e[4:8]],0x1000)|(col|1)<<10
            elif i>=512: out[y,x]=met([own(v) for v in e[:8]],a)|col<<10
            else: out[y,x]=i|col<<10
assert len(order)<=512 and len(mets)<=512,(len(order),len(mets))
print('tiles',len(order),'metatiles',len(mets),'rim',rim,'rock to',bottom)
o=ROOT/'data/tilesets/secondary/sky_isle'; (o/'palettes').mkdir(parents=True,exist_ok=True); rows=-(-len(order)//16)
sh=Image.new('P',(128,rows*8)); sh.putpalette([v for c in (SP+[(0,0,0)]*16)[:16] for v in c]); a=np.zeros((rows*8,128),np.uint8)
for n,t in enumerate(order): a[n//16*8:n//16*8+8,n%16*8:n%16*8+8]=np.frombuffer(t,np.uint8).reshape(8,8)
sh.putdata(a.reshape(-1).tolist()); sh.save(o/'tiles.png',bits=4)
for n in range(16):
    p=(list(pals.get(n,[]))+[(0,0,0)]*16)[:16]; (o/f'palettes/{n:02}.pal').write_text('JASC-PAL\n0100\n16\n'+''.join('%d %d %d\n'%tuple(int(v) for v in c) for c in p),newline='\n')
(o/'metatiles.bin').write_bytes(b''.join(struct.pack('<8H',*[int(v) for v in e]) for e,a in mets)); (o/'metatile_attributes.bin').write_bytes(b''.join(struct.pack('<H',a) for e,a in mets))
json.dump(dict(w=W,h=H,blocks=[int(v) for v in out.reshape(-1)],border=int(solid|1<<10)),open(sys.argv[1],'w'))
