"""Check actual runtime events, provenance, recording format, levels and coverage."""
import sys, re, csv, hashlib
from pathlib import Path
import numpy as np
from scipy.io import wavfile
log=Path(sys.argv[1]).read_text(errors='replace')
assert 'GROVE loaded 65 variations; loops 11111' in log
assert 'GROVE seal=1.00' in log
for event in ['Fdoor','Knuckles','Branch']:
    assert 'GROVE spatial '+event in log, event
steps=re.findall(r'GROVE step (F\w+)',log)
assert all(a!=b for a,b in zip(steps,steps[1:]))
assert {s.rstrip('0123456789') for s in steps}=={'Fboots','Fwood','Fgrass','Fgravel'}
rows=list(csv.DictReader(open('Foley/registry.csv')))
assert len(rows)==69
for row in rows:
    key=row['cue'];f=Path('SourceArt',key+'.wav')
    assert hashlib.sha256(f.read_bytes()).hexdigest()==row['sha256'],key
    assert Path('Content/Mile',key+'.uasset').is_file(),key
rate,y=wavfile.read('Verification/Listen.wav');assert rate==48000 and y.shape[1]==2 and 17<len(y)/rate<21
x=y.astype(float)/32768
peak=abs(x).max(); assert .01<peak<.995 and np.std(x[:,0]-x[:,1])>1e-5
msg=f'{len(rows)} cues verified. {len(steps)} steps, 4 surfaces, no consecutive repeats. {len(y)/rate:.2f}s stereo {rate} Hz; peak {20*np.log10(peak):.2f} dBFS; RMS {20*np.log10(np.std(x)):.2f} dBFS.'
Path('Verification/audio.txt').write_text(msg+'\n'+'\n'.join(l for l in log.splitlines() if 'GROVE ' in l)+'\n');print(msg)
