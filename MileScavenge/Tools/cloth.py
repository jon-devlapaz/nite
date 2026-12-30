from pathlib import Path
from PIL import Image
import numpy as np,wave
root=Path(__file__).resolve().parents[1]/'SourceArt'
r=np.random.default_rng(10); y,x=np.indices((512,512))
for name,color in dict(Drape=[54,73,69],Rug=[118,53,32],Paper=[164,146,104],Linen=[207,196,158],Glove=[99,63,41]).items():
 v=1+r.normal(0,.074,x.shape)+.055*np.cos(x*1.57)+.058*np.sin(y*1.57)
 if name=='Paper':v-=.23*((x%32<4)|((x+y)%64<3))
 if name=='Rug':v+=.46*((abs(x%64-32)+abs(y%64-32))%32<5)
 if name=='Drape':v-=.24*((x%123<8)|(y%123<8))
 Image.fromarray(np.clip(v[:,:,None]*color,0,255).astype('uint8')).save(root/(name+'.jpg'),quality=97)
for key,d in [('Knuckles',2.5),('Scrape',.55),('Signal',3.4),('Boards',.33)]:
 t=np.arange(int(24000*d))/24000;u=r.normal(size=len(t));f=lambda h:np.sin(6.283185*h*t)
 def hit(delay):
  a=np.maximum(0,t-delay);return (a>0)*np.exp(-22*a)*(np.sin(a*755)+.6*np.sin(a*1259)+.36*np.sin(a*2430)+.3*u)
 sound={'Knuckles':hit(.1)+hit(.42)+hit(1.34),'Boards':hit(.02)+.11*u*np.exp(-10*t),'Scrape':.5*hit(.43)+np.sin(np.pi*t/d)*(.2*u+.21*f(269+5*f(7))),'Signal':.24*u+np.maximum(f(3),0)*f(708)*.27+.17*f(120+f(6))}[key]
 with wave.open(str(root/(key+'.wav')),'wb') as w:
  w.setparams((1,2,24000,0,'NONE',''));w.writeframes((np.clip(sound,-2,2)*14500).astype('<i2').tobytes())
