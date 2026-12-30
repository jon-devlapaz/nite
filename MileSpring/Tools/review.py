"""Validate the two timed runs and make a portable first-look comparison."""
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
import sys,re
p=Path(__file__).resolve().parents[1]
rows=[]
for height,log in zip((900,1440),sys.argv[1:],strict=True):
    lines=Path(log).read_text(errors='replace').splitlines()
    checks=[l for l in lines if any(k in l for k in ('MILE loaded','MILE stage','MILE benchmark','Tracing Screenshot','Set CVar [[r.ScreenPercentage'))]
    assert len([l for l in checks if 'floor=1' in l])>=5
    assert not any('Failed to compile Material' in l or 'Fatal error:' in l for l in lines)
    n,f,t=re.search(r'MILE benchmark (\d+) frames ([.\d]+) fps p95 ([.\d]+) ms','\n'.join(checks)).groups()
    (p/'Verification'/f'{height}p.txt').write_text('\n'.join(checks)+'\n')
    rows.append(f'| {height}p | {n} | {f} | {t} ms |')
    for view in ['woods','road','evening','night','sign']:
        im=Image.open(p/'Shots'/('900p' if height==900 else '')/(view+'.png'))
        assert im.height==height and im.convert('L').getextrema()[1]>40
s=p/'README.md';s.write_text(s.read_text().split('| 900p |')[0].replace('<!-- results -->\n','')+'\n'.join(rows)+'\n')
im=Image.new('RGB',(2000,1270),'#111612');d=ImageDraw.Draw(im)
font=ImageFont.truetype('/System/Library/Fonts/Menlo.ttc',25)
for i,(name,cap) in enumerate([('MileZero','01   /   ORIGINAL'),('MileSpring','02   /   SPRING')]):
    x=18+i*994;d.text((x,24),cap,fill='#f5d585' if i else '#e2e6df',font=font)
    for j,v in enumerate(['woods','road']):
        view=Image.open(p.parent/name/'Shots'/(v+'.png')).convert('RGB')
        im.paste(view.resize((970,546),Image.Resampling.LANCZOS),(x,81+j*560))
d.text((18,1215),'N I T E     /     HOLLOW CREEK     +     MILE ZERO',font=font,fill='#b0b79e')
im.save(p/'Shots'/'Comparison.jpg',quality=94)
print(rows)
