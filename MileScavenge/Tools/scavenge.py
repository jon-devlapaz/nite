from pathlib import Path
exec(Path(__file__).with_name('shelter.py').read_text().split('exec(src[src.index(\'for j in range(-4')[0])
p=V((0,0,0))
def B(x,y,z,l,d,h,k='Wood',a=0):box(p+V((x,y,z)),(l,d,h),k,a)
def T(x,y,z,h,rad,k,top=None):tube(p+V((x,y,z)),p+V((x,y,z+h)),rad,rad if top is None else top,k,18,0,True)
s='Steel';g='Gold';w='Ivory';b='Rubber';u='Glow';c='Drape';r='Rug'
for n,col in enumerate([r,c,b,w]):
 rad=[.059,.046,.036,.047][n];h=[.146,.19,.128,.113][n]
 T(0,0,0,h,rad,col);T(0,0,.003,.009,rad+.003,s);T(0,0,h-.012,.012,rad+.003,s)
 if n==1:T(0,0,h,.038,rad,c,.022);T(0,0,h+.038,.03,.023,w)
 if n==2:T(0,0,.082,.05,rad+.001,g);T(0,0,h,.013,.012,s)
 if n==3:
  T(0,0,h,.022,rad,r)
  for l,m in [(.066,.021),(.021,.066)]:B(0,0,h+.025,l,m,.006,w)
 if n<2:T(0,0,.04,.054,rad+.002,w)
 export('Supply'+str(n))
for j in range(3):B(0,0,.023+j*.046,.41,.118,.044,'Wood',.13*j)
for x in [-.129,.129]:B(x,0,.072,.025,.194,.148,c)
export('Supply4')
B(0,0,.037,.16,.112,.074,r);B(0,0,.078,.153,.106,.009,g)
for j in [-1,0,1]:B(j*.035,0,.086,.007,.074,.005,s);B(j*.035,.037,.087,.021,.008,.007,s)
export('Supply5')
for j in range(3):T(0,0,j*.028,.027,.091,'Glove');T(0,0,j*.028+.019,.005,.093,g)
T(0,0,.084,.001,.051,b);export('Supply6')
T(0,0,0,.054,.071,b);T(0,0,.054,.003,.043,w);T(0,0,.057,.001,.032,c);export('Supply7')
T(0,0,0,.091,.042,'Rust',.056);T(0,0,.091,.056,.056,g,.002);T(0,0,.058,.015,.053,u);export('Supply8')
T(0,0,0,.046,.028,s);T(0,0,.046,.036,.026,u,.056);T(0,0,.082,.046,.056,u,.061);T(0,0,.128,.029,.061,u,.04);T(0,0,.157,.012,.04,u,.006)
for j in range(4):T(0,0,j*.01,.005,.03,g)
export('Supply9')
T(0,0,0,.142,.027,w)
for z in [0,.11]:T(0,0,z,.033,.03,g)
T(0,0,.065,.01,.028,u);export('Supply10')
B(0,0,.008,.186,.133,.016,w)
for j in range(4):B(0,.042-j*.025,.017,.116,.005,.002,b)
export('Supply11')
# Trail camp, two caches, faded canvas tent opening east
p=V((-31,-19,0))
for x,y,h in [(0,0,1.03),(-1.8,-2.35,1.67)]:
 for j in range(5):B(x,y+(j-2)*.155,h-.04,2.63,.15,.08)
 for k in [-1,1]:
  for m in [-1,1]:B(x+k*1.11,y+m*.29,h-.96,.094,.094,1.78)
  B(x+k*1.11,y,h-.132,.098,.83,.117,c)
for sign in [-1,1]:
 rootp=p+V((-3.99,.4,1.96));A=rootp+V((.04,sign*1.45,-1.95));D=V((2.52,0,-.2));
 for rev in [1,-1]:face([rootp,A,A+D,rootp+D][::rev],r)
 tube(rootp+D,A+D,.042,.042,'Wood',7)
 for j in range(3):B(-2.86,.42,.41+j*.15,1.7,.64,.135,c)
B(-3.99,.4,.94,.07,1.45,1.57,c)
for j in [-1,1]:T(j*1.17,0,.98,.34,.025,b);T(j*1.17,0,1.21,.186,.065,u);T(j*1.17,0,1.395,.049,.093,c)
export('PineCamp');bpy.ops.wm.save_as_mainfile(filepath=str(root/'Scavenger.blend'))
