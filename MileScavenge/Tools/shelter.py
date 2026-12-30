# Reuse export axes, measured terrain and the original envelope, not its opaque panes.
from pathlib import Path
src=Path(__file__).with_name('grove.py').read_text()
exec(src[:src.index('# Forked trees')]+src[src.index('def road('):src.index('for x in range(-116')])
exec(src[src.index('for j in range(-4, 5)'):src.index('export("Poles")')].replace('x = 24 * j','x = 24 * j + (7 if j==1 else 0)'))
export('Line')
exec(src[src.index('# Open porch'):src.index('for x in [-2.8')].replace('cabin(s * 2.42, -3.39, 1.71, 2.15, 0.07, 1.56, "Glass")','pass'))
w='Wood';i='Ivory';g='Gold';b='Rubber';s='Steel';r='Rust';t='Siding';k='Glass';a='Wire'
def B(x,y,z,l,d,h,m=w):cabin(x,y,z,l,d,h,m)
def T(u,v,h,m,h2=None):tube(p+V(u),p+V(v),h,h if h2 is None else h2,m,14,0,True)
for side in [-1,1]:
 B(side*4.29,0,.165,.062,6.62,.21);B(side*4.29,0,2.97,.1,6.62,.13)
 for y in (-3.29,3.29):B(side*2.59,y,.15,3.46,.06,.18)
 for x in [1.19,3.67]:
  for j in range(8):B(side*(x+(j*.032 if x<2 else -j*.032)),-3.19+.026*sin(j*2),1.66,.044,.055,2.04,'Drape')
 T((side*1.02,-3.18,2.69),(side*3.82,-3.18,2.69),.024,s)
 for y,width in [(-3.41,.55),(3.41,.73)]:
  B(side*(width+.044),y,1.27,.091,.27,2.42)
for y in (-3.26,3.26):B(-.62,y,2.52,3.15,.065,.074,s)
# interior walls with open passage into sleeping alcove
for y,d in [(-2.08,2.49),(1.96,2.75)]:
 B(1.54,y,1.55,.115,d,3,'Paper');B(1.46,y,.17,.06,d,.21);B(1.62,y,.17,.06,d,.21)
B(1.54,-.12,2.71,.16,1.47,.69)
for y in [-.84,.59]:B(1.54,y,1.24,.22,.08,2.39)
# floorboards and woven rugs
for j in range(34):B(0,-3.2+j*.194,.062,8.63,.191,.013,'Wood' if j%5 else 'Siding')
for x,y,l,d in [(-1.64,-.24,2.6,2.78),(2.95,-.55,1.83,1.4)]:
 B(x,y,.077,l,d,.015,'Rug')
 for sign in (-1,1):
  for off in [.08,.13]:
   B(x+sign*(l/2-off),y,.087,.024,d-.08,.006,g);B(x,y+sign*(d/2-off),.087,l-.08,.024,.006,g)
# bed
B(3.29,2.1,.35,1.78,2.26,.39);B(3.29,3.19,.74,1.89,.11,1.29);B(3.29,2.1,.66,1.73,2.14,.26,i)
for x in [2.87,3.7]:B(x,2.85,.82,.66,.42,.156,'Linen')
B(3.29,1.73,.809,1.81,1.49,.075,'Drape')
for j in range(5):B(3.29,1.18+j*.05,.851,1.82,.019,.008,i)
# kitchen counter and open shelves
B(-2.55,2.98,.455,3.29,.64,.76);B(-2.55,2.93,1.009,3.38,.77,.078,'Rock')
for x in (-4.14,-3.58,-2.98,-2.36,-1.79,-.99):B(x,2.95,.55,.04,.62,.88)
for x in (-3.86,-3.29,-2.67,-2.08,-1.39):B(x,2.64,.45,.51,.052,.67,t)
for z in (1.59,2.17):
 B(-2.94,3.105,z,2.51,.37,.061)
 for n in range(13):
  x=-4+n*.175;h=rand(.12,.33);T((x,3.08,z+.032),(x,3.08,z+h),.063,__import__("random").choice([i,k,r,'Drape','Rug']));T((x,3.08,z+h),(x,3.08,z+h+.026),.067,s)
B(-1.54,2.89,1.052,.81,.47,.018,s);B(-1.54,2.89,1.064,.72,.4,.013,k)
T((-1.53,3.17,1.04),(-1.53,3.17,1.37),.024,s);T((-1.53,3.17,1.37),(-1.53,2.94,1.37),.023,s)
# radio console
B(-3.98,-.86,.58,.66,1.79,1.02);B(-3.97,-.86,1.12,.74,1.87,.08)
B(-3.91,-.87,1.375,.39,.83,.44,r);B(-3.699,-.87,1.38,.045,.77,.355,k)
for j in range(11):B(-3.671,-1.2+j*.034,1.38,.019,.017,.32,g)
B(-3.668,-.67,1.46,.025,.31,.077,i)
for y in [-.76,-.59]:T((-3.67,y,1.305),(-3.61,y,1.305),.057,s)
T((-4,-.53,1.58),(-4.1,-.26,2.32),.009,s)
# reading chair and journal
B(-2.91,-2.3,.4,1.16,.89,.59,'Drape');B(-2.91,-2.69,.84,1.17,.22,.97,'Drape')
for x in [-3.42,-2.4]:B(x,-2.28,.66,.18,.89,.52,'Rug')
B(-2.91,-2.18,.721,.41,.32,.043,i)
# fuse panel and pendant
B(.984,-3.22,1.58,.395,.19,.57,s);B(.984,-3.113,1.58,.33,.032,.5,b)
for z in [1.46,1.57,1.68]:B(.984,-3.07,z,.21,.066,.042,g)
T((.98,-3.23,1.86),(.98,-3.23,3),.016,k)
T((-1,.12,2.59),(-1,.12,3.06),.018,b);T((-1,.12,2.49),(-1,.12,2.63),.27,'Drape',.071)
# desk with medicine drawer, stacked books
B(3.22,-2.92,.48,1.54,.68,.8);B(3.22,-2.92,1.04,1.62,.79,.09)
for j in range(5):B(3.68,-2.9,1.12+j*.067,.34,.42,.064,[r,k,i][j%3])
export('Lodge')
# moving pieces, origin at centre in scene
p=V((0,0,0))
for idx,width in enumerate([1.1,1.46]):
 B(0,0,0,width,.073,2.38,'Drape')
 for side in [-1,1]:
  for z in [-.6,.49]:
   B(0,.043*side,z,width-.19,.019,.95,w);B(0,.056*side,z,width-.27,.012,.86,'Drape')
  T((width*.34,0,-.12),(width*.34,.132*side,-.12),.046,g)
  B(width*.34,.078*side,-.21,.049,.055,.25,g)
 export('Slide'+str(idx))
B(0,0,0,.93,.062,.246);B(0,-.046,0,.31,.066,.036,g);B(0,.228,-.11,.88,.49,.037)
for x in [-.43,.43]:B(x,.22,-.03,.041,.49,.16)
B(0,.46,-.03,.89,.038,.16);export('Tray')
# gloved hand, stitched jacket and flashlight, local +X is forward
T((-.255,-.119,-.194),(-.061,-.018,-.068),.084,'Drape',.054)
for j in range(7):T((-.105+j*.007,-.044+j*.003,-.093+j*.004),(-.099+j*.007,-.041+j*.003,-.089+j*.004),.061,'Rubber')
T((-.091,-.026,-.082),(-.012,-.018,-.018),.052,'Glove',.043)
for j in range(4):
 x=-.064+j*.022;T((x,-.031,-.041),(x,.028,-.03),.013,'Glove');T((x,.028,-.03),(x,.032,.012),.012,'Glove')
T((-.062,-.041,-.029),(.011,-.03,.018),.019,'Glove',.014)
T((-.122,0,0),(.094,0,0),.029,b);T((.078,0,0),(.112,0,0),.032,s,.047);T((.112,0,0),(.155,0,0),.047,b)
for x in [-.119,-.111,.024,.032,.04,.048,.056,.064,.127,.149]:T((x,0,0),(x+.004,0,0),.048 if x>.1 else .031,g if x in [.024,.149] else s)
T((.003,0,.027),(.003,0,.034),.012,r);export('TorchGrip')
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Shelter.blend'))
original=height
def height(x,y):
 h=original(x,y);factor=blend((max(abs(x-23)-5.2,abs(y-16)-4.23)-.75)/2.5)
 return h*factor+min(h,.755)*(1-factor)
exec(src[src.index('for x in range(-116'):src.index('export("Ground")')]);export('Grade')
