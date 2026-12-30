"""Build original textures and transient-preserving mono cues. Run from project root."""
from pathlib import Path
import numpy as np, subprocess, csv, hashlib
from scipy import signal
from scipy.io import wavfile
S=48000
rng=np.random.default_rng(90)
rows=[]
def noise(n,lo,hi):
 y=signal.sosfilt(signal.butter(2,[lo,hi],btype='band',fs=S,output='sos'),rng.normal(size=n));return y/np.std(y)
def emit(name,y,origin='Original synthesis',author='NITE',license='Original'):
 y=y-np.mean(y,axis=0);y=y*.69/np.max(np.abs(y));assert np.isfinite(y).all()
 p=Path('SourceArt',name+'.wav');wavfile.write(p,S,(32767*y).astype('<i2'))
 rows.append([name,origin,author,license,round(len(y)/S,3),round(20*np.log10(np.std(y)),1),hashlib.sha256(p.read_bytes()).hexdigest()])
for folder in ('grass','wood','gravel','boots','door'):
 door=folder=='door'
 for i,p in enumerate(sorted(Path('Foley',folder).glob('*.flac' if door else '*.ogg'))):
  y=np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-i',str(p),'-ac','1','-ar',str(S),'-f','f32le','-']),dtype='<f4')
  y=signal.sosfilt(signal.butter(2,48,fs=S,btype='highpass',output='sos'),y)
  idx=np.flatnonzero(abs(y)>.02*max(abs(y)));y=y[max(0,idx[0]-500):idx[-1]+1600];y[:50]*=np.linspace(0,1,50);y[-390:]*=np.linspace(1,0,390)
  emit('F'+folder+str(i),y,str(p),'Iwan Gabovitch' if door else 'congusbongus + '+('Ali_6868' if folder=='gravel' else 'swuing'),'CC0' if door else 'CC BY 3.0')
# Circular crossfade: the first frame follows the final one, even for independent channels.
def air(room):
 n=(16 if room else 32)*S;t=np.arange(n)/S
 y=noise(n,90,430) if room else noise(n,130,730)
 def side():
  breeze=(.55+.22*np.sin(t*.62)+.14*np.cos(t*1.59)+.08*np.sin(t*4.57))
  return (.65*y+.25*noise(n,160,480)+.05*noise(n,950,3800))*(1 if room else breeze)+(.24*np.sin(t*377) if room else .24*noise(n,890,4800)*breeze**2)
 x=np.stack([side(),side()],axis=1);a=np.linspace(0,np.pi/2,S)[:,None];x[S:2*S]=x[-S:]*np.cos(a)+x[S:2*S]*np.sin(a);return x[S:-S]
emit('Canopy',air(False));emit('RoomTone',air(True))
for i in range(5):
 t=np.arange(11520)/S;env=np.sin(t*np.pi/.24)**2
 emit('Fabric'+str(i),env*(noise(len(t),440,1400)+.38*noise(len(t),1800,7200))*(.6+.2*np.cos(70*t+i)+.15*np.sin(187*t)))
 y=noise(len(t),300,1300)*env*.045
 for delay in (0.012,.033+i*.004,.085+i*.01):
  x=np.maximum(t-delay,0);y+=np.where(t>delay,np.exp(-x*115)*(noise(len(t),550,7000)+np.sin(x*(4100+i*300))),0)
 emit('Branch'+str(i),y)
for j in range(2):
 t=np.arange(22100)/S;u=t/t[-1];env=np.sin(np.pi*u)**1.3;tooth=np.maximum(0,np.sin(2*np.pi*(22*u+15*u**2)))**5
 y=(.3+tooth)*noise(len(t),800,5800)+.72*noise(len(t),270,660);emit('Zip'+str(j),env*(y if j else y[::-1]))
# Split real birds at quiet gaps. Soften close, bright calls for a distant canopy.
birds=np.frombuffer(subprocess.check_output('ffmpeg -v error -i Foley/birds.ogg -ac 1 -ar 48000 -f f32le -'.split()),dtype='<f4')
for i,(start,end) in enumerate([(0,4.85),(4.87,7.63),(7.64,10.92),(10.93,14.2),(14.42,17.69),(18.75,20.9),(21.25,22.3),(24.42,28.19),(28.28,30.4)]):
 y=signal.sosfilt(signal.butter(2,[540,5950],btype='band',fs=S,output='sos'),birds[int(start*S):int(end*S)])
 y[:6000]*=np.linspace(0,1,6000);y[-8200:]*=np.linspace(1,0,8200)
 emit('WildBird'+str(i),y,'Foley/birds.ogg','isaiah658','CC0')
with open('Foley/registry.csv' ,'w') as f:
 w=csv.writer(f);w.writerow(['cue','source','credit','license','seconds','rms_dbfs','sha256']);w.writerows(rows)
print(len(rows),'48k assets');print([(r[0],r[4],r[5]) for r in rows[:46]])
