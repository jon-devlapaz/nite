from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import subprocess
from PIL import Image
root=Path(__file__).resolve().parents[1]/'SourceArt'
surfaces=dict(zip('Trunk Fir Turf Loam Road Rock Wood Siding'.split(),'bark_brown_01 pine_bark grass_ground forest_ground_05 worn_asphalt lichen_rock weathered_brown_planks weathered_plank_siding'.split()))
def fetch(pair):
 k,s=pair; slug=surfaces[k];url=f'https://dl.polyhaven.org/file/ph-assets/Textures/jpg/1k/{slug}/{slug}_{s}_1k.jpg'; dst=root/(k+('_N' if s=='nor_dx' else '_R')+'.jpg');
 if not dst.exists():
  data=subprocess.run(['curl','-fsSL','--retry','1','--max-time','18',url],capture_output=True)
  if data.returncode:print('missing',url,flush=True);return
  dst.write_bytes(data.stdout)
 print(dst.name,Image.open(dst).size,flush=True)
with ThreadPoolExecutor(5) as pool:list(pool.map(fetch,[(k,s) for k in surfaces for s in ('nor_dx','rough')]))
