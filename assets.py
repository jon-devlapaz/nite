import subprocess,concurrent.futures,json
from PIL import Image
names='bark_brown_01 pine_bark forest_ground_05 worn_asphalt weathered_plank_siding roof_slates_02 decrepit_wallpaper wood_floor_worn rusty_painted_metal lichen_rock weathered_brown_planks grass_ground'.split()
def get(n):
 f='art/'+n+'.jpg'; u=f'https://dl.polyhaven.org/file/ph-assets/Textures/jpg/1k/{n}/{n}_diff_1k.jpg';subprocess.run(['curl','-Ls',u,'-o',f]);
 try: im=Image.open(f);im.thumbnail((1024,1024));im.convert('RGB').save(f,quality=89);print(n,im.resize((1,1)).getpixel((0,0)))
 except: print('failed',n)
with concurrent.futures.ThreadPoolExecutor(8) as e:list(e.map(get,names))
