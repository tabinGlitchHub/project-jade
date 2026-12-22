import numpy as np, sys
from PIL import Image, ImageDraw
BG=(115,197,164)
PAL={
 'teal_girl_ai':[BG,(0,0,0),(49,110,103),(86,160,139),(149,214,180),(190,214,225),
   (45,71,143),(65,117,191),(83,158,221),(97,106,146),(234,240,243),(176,187,212),
   (254,207,167),(226,149,117),(123,64,64)],
 'black_hair_ai':[BG,(0,0,0),(35,35,42),(60,60,67),(48,39,41),(88,73,70),(113,100,91),
   (225,176,138),(123,62,63),(187,57,62),(238,225,196),(185,172,142)],
 'drake_orange_ai':[BG,(0,0,0),(32,24,24),(56,48,48),(32,32,40),(48,48,64),(248,192,136),
   (216,144,112),(120,64,64),(192,40,48),(96,24,40),(248,248,248),(184,192,200)],
}
def quant(name):
    g=np.load(f'jade/art/drafts/ow_sprites/src/{name}_grid.npy')
    P=np.array(PAL[name],float)
    idx=((g[:,:,None]-P[None,None])**2).sum(-1).argmin(-1)
    return idx
def render(idx,pal,path,S=12):
    h,w=idx.shape
    rgb=np.array(pal,np.uint8)[idx]
    im=Image.fromarray(rgb).resize((w*S,h*S),Image.NEAREST); d=ImageDraw.Draw(im)
    for x in range(w+1): d.line([(x*S,0),(x*S,h*S)],fill=(255,255,255) if x%16==0 else ((90,90,90) if x%4==0 else (150,150,150)),width=1 if x%16 else 3)
    for y in range(h+1): d.line([(0,y*S),(w*S,y*S)],fill=(255,255,255) if y%32==0 else ((90,90,90) if y%4==0 else (150,150,150)),width=1 if y%32 else 3)
    im.save(path)
if __name__=='__main__':
    for n in PAL:
        idx=quant(n); np.save(f'jade/art/drafts/ow_sprites/work/{n}_idx.npy',idx)
        for r in range(3):
            render(idx[r*32:(r+1)*32],PAL[n],f'jade/art/drafts/ow_sprites/work/{n}_row{r}.png')
        print(n, np.bincount(idx.ravel(),minlength=len(PAL[n])))
