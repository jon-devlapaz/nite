from pathlib import Path
import sys,re
from PIL import Image,ImageDraw,ImageFont
root=Path(__file__).resolve().parents[1];log=Path(sys.argv[1]).read_text(errors='replace');path=root/'Shots'
lines=[s for s in log.splitlines() if any(k in s for k in ('VISIT ','SHELTER used','Tracing Screenshot','MILE loaded'))]
(root/'Verification'/'visit.txt').write_text('\n'.join(lines)+'\n');print('\n'.join(lines))
assert not re.search(r'Fatal error:|Failed to compile Material|Ensure condition failed',log)
assert re.findall(r'SHELTER used=(\d+)',log)==list('00243516')
assert 'blocked-close open=2' in log
assert float(re.search(r'VISIT entered .*?Y=(-?[.\d]+)',log)[1])<-1295
assert float(re.search(r'VISIT exit .*?Y=(-?[.\d]+)',log)[1])<-2000
im=Image.new('RGB',(1630,1510),'#101412');d=ImageDraw.Draw(im);font=ImageFont.truetype('/System/Library/Fonts/Menlo.ttc',23)
d.text((20,20),'N I T E     /     03     +     THE LAST BROADCAST                                      HOLLOW CREEK',fill='#efcb83',font=font)
for j,name in enumerate(['porch','room','search','bed','radio','warm']):
 view=Image.open(path/(name+'.png')).convert('RGB');assert view.width==1600
 im.paste(view.resize((800,450),Image.Resampling.LANCZOS),(10+810*(j%2),68+480*(j//2)))
im.save(path/'Overview.jpg',quality=95)
