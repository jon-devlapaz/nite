from PIL import Image, ImageDraw
import numpy as np, random as r
from math import sin,cos,pi
from pathlib import Path
r.seed(63)
root=Path(__file__).resolve().parents[1]/'SourceArt'
for name,shades in [('Straw',[(79,110,39),(172,169,74)]),('Sword',[(58,109,39),(156,176,66)]),('Petal',[(229,213,154),(215,194,243)])]:
 a=np.zeros((128,128,3))
 for j in range(128):
  for i in range(128):
   a[j,i]=np.array(shades[0])*(1-i/127)+np.array(shades[1])*i/127
   a[j,i]*=1 if name=='Petal' else (.32+.78*(1-j/128)**.74)
 Image.fromarray(np.clip(a,0,255).astype('uint8')).save(root/(name+'.jpg'),quality=98)
for pine in (False,True):
 im=Image.new('RGBA',(1024,1024),(81,107,46,0));d=ImageDraw.Draw(im)
 def sprig(x,y,ang,length,tier):
  count=10 if tier else 17 if pine else 6
  for i in range(count):
   a=x;y0=y; x+=cos(ang)*length/count;y+=sin(ang)*length/count
   ang+=r.uniform(-.09,.09);d.line((a,y0,x,y),(89,78,43,255),1+tier*3)
   if i==0:continue
   for k in [-1,1]:
    b=ang+k*r.uniform(.47,1.19)
    if tier:
     if tier==2 and i%2:continue
     sprig(x,y,b,length*(.45-.25*i/count)*r.uniform(.81,1.27),tier-1)
    else:
     L=r.uniform(15,39) if pine else r.uniform(26,56);w=L*(.069 if pine else .35);tone=r.uniform(.62,1.34)
     v=[int(q*tone) for q in ((76,112,60) if pine else (113,149,58))]
     tip=(x+L*cos(b),y+L*sin(b))
     for side in [-1,1]:
      d.polygon([(x,y),(x+.44*L*cos(b)-side*w*sin(b),y+.44*L*sin(b)+side*w*cos(b)),tip],tuple(int(q*(.81 if side<0 else 1)) for q in v)+(255,))
 for ang in [-1.9,-1.31] if pine else [-1.72,-1.38]:sprig(512,1024,ang,735,2)
 im.save(root/('Needles.png' if pine else 'Birch.png'))
