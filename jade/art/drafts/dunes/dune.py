"""sand dunes in the General palette's four sand tones: a tile's picture depends only on its 3x3 neighbours, for up to two heights"""
import numpy as np
B,C,D,E=11,12,13,14
RIP=np.array([[int(c,16) for c in r] for r in '''cccccccccccccccc
cccccccccccccccc
cbcbcbcbcccccccc
bcbcbcbcbcbcbcbc
cccccccccbcbcbcb
cccccccccccccccc
cccccccccccccccc
cccccccccccccccc
cccccccccccccccc
cccccccccccccccc
cccccccccbcbcbcb
bcbcbcbcbcbcbcbc
cbcbcbcbcccccccc
cccccccccccccccc
cccccccccccccccc
cccccccccccccccc'''.split()])
def blur(a,s):
    r=int(3*s); k=np.exp(-np.arange(-r,r+1)**2/2/s/s); k/=k.sum()
    p=np.pad(a.astype(float),r,mode='edge'); p=np.apply_along_axis(lambda v:np.convolve(v,k,'valid'),0,p); return np.apply_along_axis(lambda v:np.convolve(v,k,'valid'),1,p)
def shape(n):
    return blur(np.kron(np.array(n).reshape(3,3),np.ones((16,16))),4.2)>.5
def layer(o,n):
    """paint one height over the 16x16 picture o"""
    if not any(n): return o
    m=shape(n); Y,X=np.mgrid[0:48,0:48]
    def dist(dy,dx,k):
        d=np.full(m.shape,99); 
        for i in range(k,0,-1):
            q=np.pad(m,k,mode='edge')[k+dy*i:k+dy*i+48,k+dx*i:k+dx*i+48]; d[~q]=i
        return d
    dS,dN,dW,dE=dist(1,0,15),dist(-1,0,6),dist(0,-1,8),dist(0,1,8); out=np.full(m.shape,-1)
    out[m]=np.tile(RIP,(3,3))[m]
    ph=(X+Y)%8; w=np.array([0,0,1,1,1,0,0,0,0,1,1,1,1,0,0,0])[X%16]                                   # slip lines and a crest that waves a little
    side=m&(dE<=4); out[side]=D; out[m&(dE==1)]=E; out[m&(dE==5)&(Y%2==0)]=D
    lit=m&(dW<=3)&(dS>11); out[lit]=B; out[m&(dW==1)]=D; out[m&(dN==1)]=D; out[m&(dN==2)]=B
    f=m&(dS<=10+w); out[f]=D; out[f&(ph<2)&(dS>3)]=C; out[f&(dS<=3)]=E; out[f&(dS==4)&((X+Y)%2==0)]=E; out[f&(dE<=3)]=E
    out[m&(dS>10+w)&(dS<=12+w)&(dN>2)]=B
    up=np.pad(m,4,mode='edge'); sh=~m&(up[2:50,4:52]|up[3:51,4:52]); out[sh&((X+Y)%2==0)|(~m&up[3:51,4:52])]=D     # soft shadow at the foot
    out=out[16:32,16:32]; o=o.copy(); o[out>=0]=out[out>=0]; return o
def tile(base,n1,n2=None):
    o=layer(base,n1); return layer(o,n2) if n2 is not None else o
