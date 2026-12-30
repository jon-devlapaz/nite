# Background Blender build. Coordinates in metres: along road +X, east +Y.
import bpy, random as r, math as m, os
from math import sin, cos, sqrt, pi, exp
from mathutils import Vector as V
from pathlib import Path

assert bpy.app.background
root = Path(__file__).resolve().parents[1] / "SourceArt"
bpy.ops.wm.read_factory_settings(use_empty=True)
r.seed(318)
rand = r.uniform
R = r.random
Z = V((0, 0, 1))
X = V((1, 0, 0))
Y = V((0, 1, 0))
# Author in a right-handed space. Flipping lateral component at export accounts for Unreal handedness.
vs = []
fs = []
ms = []
uvs = []


def face(pts, k, uv=None):
    n = len(vs)
    vs.extend(pts)
    fs.append(list(range(n, len(vs))))
    ms.append(k)
    uvs.extend(uv if uv != None else [(0, 0), (1, 0), (1, 1), (0, 1)])


def export(n):
    mesh = bpy.data.meshes.new(n)
    mesh.from_pydata(vs, [], fs)
    mesh.update()
    ob = bpy.data.objects.new(n, mesh)
    bpy.context.collection.objects.link(ob)
    keys = list(dict.fromkeys(ms))
    for k in keys:
        key = "Slot_" + k
        mesh.materials.append(
            bpy.data.materials.get(key) or bpy.data.materials.new(key)
        )
    for p, k in zip(mesh.polygons, ms):
        p.material_index = keys.index(k)
    uv = mesh.uv_layers.new(name="UVMap")
    uv.data.foreach_set("uv", [a for pair in uvs for a in pair])
    bpy.ops.object.select_all(action="DESELECT")
    ob.select_set(True)
    bpy.context.view_layer.objects.active = ob
    bpy.ops.export_scene.fbx(
        filepath=str(root / (n + ".fbx")),
        use_selection=True,
        bake_anim=False,
        add_leaf_bones=False,
    )
    vs.clear()
    fs.clear()
    ms.clear()
    uvs.clear()


def box(p, size, k, a=0):
    i = V((cos(a), sin(a), 0)) * size[0] * 0.5
    j = V((-sin(a), cos(a), 0)) * size[1] * 0.5
    t = Z * size[2] * 0.5
    for u, v, w in [(i, j, t), (j, t, i), (t, i, j)]:
        for s in [-1, 1]:
            x = u * s
            c = V(p) + w * s
            face([c - x - v, c + x - v, c + x + v, c - x + v], k)


def tube(p, q, a, b, k, n=7, h=0, cap=False):
    p, q = V(p), V(q)
    l = (q - p).length
    d = (q - p).normalized()
    u = d.orthogonal().normalized()
    v = d.cross(u)
    ring = [u * cos(i * 2 * pi / n) + v * sin(i * 2 * pi / n) for i in range(n + 1)]
    for i in range(n):
        x, y = ring[i : i + 2]
        face(
            [p + x * a, p + y * a, q + y * b, q + x * b],
            k,
            [
                (i / n, h / 3),
                ((i + 1) / n, h / 3),
                ((i + 1) / n, (h + l) / 3),
                (i / n, (h + l) / 3),
            ],
        )
        if cap:
            for c, e, f in [(q, x * b, y * b), (p, y * a, x * a)]:
                face([c, c + e, c + f], k, [(0, 0), (1, 0), (0, 1)])


def card(p, q, w, k, b=0.5):
    t = (q - p).normalized()
    u = t.orthogonal().normalized()
    v = t.cross(u)
    s = (u * cos(b) + v * sin(b)) * w * 0.5
    face([p - s, p + s, q + s, q - s], k)


def radial(a):
    return X * cos(a) + Y * sin(a)


# Forked trees, with fewer overlapping planes than the original crowns.
for t in range(10):
    fir=t%2
    H=rand(12,23) if t<8 else rand(7,11)
    A=H*rand(.012,.024)
    k='Fir' if fir else 'Trunk'
    drift=radial(rand(0,6))*rand(.4,2.8)
    def stem(f):return Z*H*f+drift*(f**1.42)+radial(f*8+t)*f*.45
    for i in range(6):
        e=radial(i*2.4+rand(-.4,.4));p=e*A*.47+Z*A*rand(.85,1.58);q=e*A*1.75+Z*.025
        tube(p,q,A*.52,A*.32,k,5);tube(q,e*A*3.6-Z*.29,A*.32,.02,k,4)
    prev=-.02
    for f in [.035,.13,.27,.42,.6,.74,.87,1.0]:
        radius=lambda g:A*(1.04-g)*(1.6 if g<0 else 1.0)
        tube(stem(max(0,prev))+Z*min(0,prev)*H,stem(f)+Z*.053,radius(prev)*1.03,radius(f)*1.09,k,11 if f<.45 else 7,prev*H)
        prev=f
    for j in range(30 if fir else 20):
        a=j*2.399+rand(-.55,.55);e=radial(a);cross=radial(a+pi/2)
        f=.12+.85*(j+R())/(30 if fir else 20);p=stem(f)
        dead=f<(.31 if fir else .43) and R()<.83
        L=(.5+3.8*(1-f) if fir else 1.1+2.45*sin(f*pi))*rand(.64,1.14)*min(1,H/12)
        if dead:
            tube(p,p+(e-Z*rand(.06,.41))*rand(.35,1.65),.062,.018,k,4,cap=True);continue
        q=p+(e+Z*rand(-.31 if fir else .09,.11 if fir else .74))*L*.54
        u=q+(e+Z*rand(.02,.32 if fir else 1.4))*L*.46+cross*rand(-.53,.53)
        tube(p,q,L*.029+.022,L*.022,k,5);tube(q,u,L*.023,.01,k,4)
        for b in range(3 if fir else 4):
            y=p.lerp(q,.73) if not b else q.lerp(u,b*.237)
            g=y+(e*rand(.25,.52)+cross*(-1)**b*rand(.13,.46)+Z*rand(-.18 if fir else .18,.1 if fir else .74))*L
            tube(y,g,.035,.005,k,3)
            for ang in [rand(-.45,.24),rand(1.13,2.22)]:
                card(y-(g-y)*.19,g+(g-y).normalized()*(.79 if fir else 1.05),rand(1.08,1.88) if fir else rand(1.35,2.35),'Needles' if fir else 'Birch',ang)
    export('CrownWild'+str(t))

# Root-darkened, two-sided ribbons. UV height also controls wind strength.
def strap(p,m,t,w,b,k,shade):
    face([p-w,p+w,m+b,m-b],k,[(shade,0),(shade+.03,0),(shade+.03,.54),(shade,.54)])
    face([m-b,m+b,t],k,[(shade,.54),(shade+.03,.54),(shade,1)])
for i in range(4):
    for j in range(64):
        a=rand(0,2*pi);e=radial(a);p=e*sqrt(R())*.37-Z*.107
        d=(e*rand(.04,.24)+X*.092);h=rand(.21,.54)*(1+.13*i)
        w=radial(a+rand(.8,2.35))*rand(.005,.012)
        strap(p,p+Z*h*.63+d*.23,p+Z*h+d,w,w*.54,'Straw',rand(.03,.94))
    export('Meadow'+str(i))
for j in range(9):
    a=j*2.4;e=radial(a);v=radial(a+pi/2);s=rand(.46,.94);h=rand(.39,.77);c=rand(.02,.93)
    def rib(f):return e*s*f**1.42+Z*(h*sin(f*2.41)-.045)
    for i in range(5):
        p=rib(i/5);q=rib((i+1)/5);w=v*.007
        face([p-w,p+w,q+w,q-w],'Sword',[(c,0),(c,0),(c,.8),(c,.8)])
    for i in range(13):
        f=.16+i*.064
        for sign in (-1,1):
            p=rib(f);l=s*.20*(sin(f*pi)**.64);q=rib(f+.057)+v*sign*l+Z*.03
            w=(rib(f+.018)-p)*.94
            strap(p,p.lerp(q,.42)+Z*.019,q,w,w*.84,'Sword',c)
export('Bracken')
for j in range(7):
    a=j*2.4;e=radial(a);p=-Z*.046;q=e*rand(.19,.56)+Z*rand(.5,1.47)
    tube(p,q,.014,.004,'Trunk',3)
    for i in range(8):
        f=.18+i*.101;u=p.lerp(q,f);v=radial(i*2.4+a);w=radial(i*2.4+a+pi/2)*.054
        tip=u+v*rand(.14,.29)+Z*rand(-.03,.16)
        strap(u,u.lerp(tip,.48)+Z*.024,tip,w*.08,w,'Sword',rand(.02,.94))
export('Hazel')
for j in range(8):
    p=radial(j*2.4)*rand(.02,.33)-Z*.04;q=p+Z*rand(.36,.69)+X*.08
    w=radial(j)*.005;face([p-w,p+w,q+w,q-w],'Sword')
    for i in range(6):
        a=i*pi/3;v=radial(a);w=radial(a+pi/2)*.012
        face([q,q+v*.031+w+Z*.019,q+v*.047+Z*.017,q+v*.031-w+Z*.019],'Petal')
export('Flowers')
for i in range(8):
    a = i * pi / 4
    b = a + pi / 4
    for j in range(4):

        def point(f, t):
            return radial(f) * sin(t * pi / 4) * (0.86 + 0.13 * sin(3 * f + t)) + Z * (
                cos(t * pi / 4) * 0.64
            )

        face(
            [point(a, j), point(a, j + 1), point(b, j + 1), point(b, j)],
            "Rock",
            [
                (i / 4, j * 0.28),
                (i / 4, (j + 1) * 0.28),
                ((i + 1) / 4, (j + 1) * 0.28),
                ((i + 1) / 4, j * 0.28),
            ],
        )
export("Stone")
# measured asymmetric marker for checking axis conversion
box((6, 2, 1), (1, 1, 2), "Wood")
export("AxisCheck")


def road(x):
    return 5 * sin(x / 17) + 1.4 * sin(x / 9)


def creek(x):
    return -34 + 3 * sin(x * 0.134)


def trail(y):
    return -27 - 4 * sin(y / 5) + y * 0.22


def blend(x):
    return min(1, max(0, x))


def height(x, y):
    gap = abs(y - road(x))
    b = abs(y - creek(x))
    g = blend((gap - 4) / 8)
    v = 0.41 * sin(x * 0.11) + 0.14 * sin(x * 0.33)
    h = (
        1.1 * sin(y * 0.26 + x * 0.13)
        + 0.47 * cos(y * 0.43 - x * 0.16)
        + 0.18 * sin(x * 0.84 + y * 0.53)
        + 0.19 * cos(x * 0.52 - y * 0.79)
        + 0.13 * sin(x * 1.4) * cos(y * 0.8)
        + 0.039 * gap
    )
    if abs(x - 23) < 14 and abs(y - 16) < 15:
        h = h * blend((max(abs(x - 23), abs(y - 16)) - 7) / 6) + 0.8 * (
            1 - blend((max(abs(x - 23), abs(y - 16)) - 7) / 6)
        )
    return (
        (v + g * h) * blend((b - 2) / 9)
        - 1.38 * blend((4 - b) * 0.32)
        - 0.65 * blend((2.3 - b) * 1.2)
        + max(0, (max(abs(x), abs(y)) - 88) * 0.48)
    )


def ground(x, y):
    return V((x, y, height(x, y)))


for x in range(-116, 116):
    for j in range(-116, 116):
        p = [
            ground(u, road(u) + v)
            for u, v in [(x, j), (x + 1, j), (x + 1, j + 1), (x, j + 1)]
        ]
        xx, yy, _ = p[0]
        k = (
            "Loam"
            if abs(j + 0.5) < 5.2
            or (yy < 0 and abs(xx - trail(yy)) < 1.1)
            or abs(yy - creek(x)) < 3
            or sin(0.21 * xx) * sin(yy * 0.38) + rand(-0.3, 0.3) > 0.42
            else "Turf"
        )
        face(p, k, [(v.x / 3.4, v.y / 3.4) for v in p])
export("Ground")
for x in range(-114, 114):
    for l, h in [(-3.74, -3.32), (-3.32, 0), (0, 3.32), (3.32, 3.74)]:
        pairs = [(x, l), (x + 1, l), (x + 1, h), (x, h)]
        face(
            [
                ground(t, road(t) + y) + Z * (0.054 if abs(y) < 3.4 else -0.012)
                for t, y in pairs
            ],
            "Road",
            [(0.5 + y / 7.48, t / 7.48) for t, y in pairs],
        )
    face(
        [
            V((t, creek(t) + y, -1.44))
            for t, y in [(x, -3), (x + 1, -3), (x + 1, 3), (x, 3)]
        ],
        "Lake",
    )
export("Asphalt")
# Enamel welcome board over split posts
p = ground(-43, road(-43) - 5.15)
for s in [-1, 1]:
    box(p + Y * s * 1.06 + Z, (0.17, 0.17, 2.95), "Wood")
    for h in [1.22, 2.36]:
        tube(
            p + Y * s * 1.06 + Z * h - X * 0.11,
            p + Y * s * 1.06 + Z * h - X * 0.18,
            0.027,
            0.027,
            "Steel",
            8,
            0,
            True,
        )
box(p + Z * 1.8 - X * 0.091, (0.09, 2.95, 1.53), "Wood")
box(p + Z * 2.59 - X * 0.08, (0.28, 3.11, 0.085), "Rust")
c = p + Z * 1.8 - X * 0.146
face(
    [
        c + Y * 1.426 - Z * 0.713,
        c - Y * 1.426 - Z * 0.713,
        c - Y * 1.426 + Z * 0.713,
        c + Y * 1.426 + Z * 0.713,
    ],
    "Welcome",
)
export("Sign")
for j in range(-4, 5):
    x = 24 * j
    y = road(x) + 5.42
    p = ground(x, y)
    t = p + Z * 8
    tube(p - Z * 0.56, t, 0.154, 0.107, "Wood", 10, 0, True)
    box(t - Z * 0.43, (0.14, 2.26, 0.14), "Wood")
    for h in [-0.91, 0.04, 0.91]:
        a = t + Y * h - Z * 0.29
        tube(a - Z * 0.11, a + Z * 0.09, 0.071, 0.061, "Glass")
        if j > -4:
            for i in range(15):
                point = lambda k: (
                    prev.lerp(t, k / 15) + Y * h - Z * (0.201 + sin(pi * k / 15) * 1.03)
                )
                tube(point(i), point(i + 1), 0.016, 0.016, "Wire", 4)
    prev = t
export("Poles")
p = ground(-4, road(-4) - 4.6) + Z * 0.47
q = ground(-0.7, road(-0.7) + 1) + Z * 0.35
tube(p, q, 0.43, 0.32, "Trunk", 16, 0, True)
for i in range(9):
    y = q.lerp(p, R())
    tube(y, y + V((rand(-1.7, 2), rand(-1, 1), rand(0.3, 1.2))), 0.083, 0.034, "Trunk")
for j in range(12):
    tube(q, q + radial(j * 2.4) * R() * 0.26 + Y * R() * 0.49, 0.082, 0.012, "Wood")
export("Timber")
# 1970s estate; unitized parts and splayed pillars
p = ground(-36, road(-36) + 3.05)
a = -0.23
U = radial(a)
W = radial(a + pi / 2)


def car(x, y, z):
    return p + x * U + y * W + z * Z


def part(x, y, z, l, w, h, k):
    box(car(x, y, z), (l, w, h), k, a)


part(0, 0, 0.61, 4.84, 1.92, 0.54, "Rust")
part(-1.72, 0, 0.899, 1.38, 1.87, 0.083, "Rust")
part(0.56, 0, 1.49, 3.21, 1.73, 0.085, "Rust")
part(0.61, 0, 1.115, 3.12, 1.71, 0.47, "Rubber")
for s in [-1, 1]:
    part(2.43 * s, 0, 0.42, 0.15, 1.984, 0.131, "Steel")
    part(0, s * 0.963, 0.73, 4.76, 0.022, 0.038, "Ivory")
    part(0, s * 0.962, 0.33, 4.71, 0.04, 0.082, "Rubber")
    part(0.49, s * 0.68, 1.629, 2.81, 0.05, 0.054, "Steel")
    for x in [-1.57, 1.56]:
        for offset, depth, rad, k in [
            (0.761, 1.02, 0.362, "Rubber"),
            (1.02, 1.04, 0.232, "Steel"),
            (1.04, 1.05, 0.131, "Rust"),
        ]:
            tube(
                car(x, s * offset, 0.328),
                car(x, s * depth, 0.328),
                rad,
                rad,
                k,
                24,
                0,
                True,
            )
        part(x, s * 0.68, 1.574, 0.046, 0.091, 0.14, "Steel")
    for x in [-0.37, 0.82]:
        part(x + 0.28, s * 0.991, 0.833, 0.204, 0.047, 0.033, "Steel")
    for x, dx in [(-1.28, 0.38), (0.08, 0), (1.275, 0), (2.26, -0.14)]:
        tube(
            car(x, 0.931 * s, 0.87),
            car(x + dx, 0.823 * s, 1.498),
            0.052,
            0.044,
            "Rust",
            7,
        )
        part(x, s * 0.97, 0.62, 0.016, 0.013, 0.547, "Wire")
    part(-1.03, s * 1.048, 1.01, 0.144, 0.22, 0.116, "Rubber")
    part(-2.43, 0.711 * s, 0.699, 0.07, 0.394, 0.204, "Ivory")
    part(-2.47, 0.71 * s, 0.568, 0.042, 0.33, 0.064, "Gold")
    part(2.43, 0.74 * s, 0.67, 0.082, 0.311, 0.18, "Rust")

    def pane(pts):
        v = [car(*t) for t in pts]
        face(v, "Glass")
        face(v[::-1], "Glass")

    pane(
        [
            (-1.27, s * 0.916, 0.89),
            (2.25, s * 0.916, 0.89),
            (2.13, s * 0.823, 1.46),
            (-0.9, s * 0.823, 1.46),
        ]
    )
for x, h in [(-1.28, -0.89), (2.26, 2.13)]:
    pane([(x, -0.931, 0.879), (x, 0.931, 0.879), (h, 0.83, 1.461), (h, -0.83, 1.461)])
part(-2.433, 0, 0.684, 0.025, 0.988, 0.259, "Wire")
for j in range(6):
    part(-2.454, 0, 0.591 + 0.04 * j, 0.021, 0.996, 0.011, "Steel")
part(-2.528, 0, 0.405, 0.022, 0.412, 0.153, "Ivory")
export("Wagon")
# Open porch, traversable front and side exits
p = ground(23, 16)


def cabin(x, y, z, w, d, h, k):
    box(p + V((x, y, z)), (w, d, h), k)


cabin(0, -0.63, -0.49, 9, 8.26, 1.09, "Wood")
cabin(0, 0, 3.18, 9.25, 7.25, 0.27, "Wood")
for s in [-1, 1]:
    cabin(4.41 * s, 0, 1.52, 0.17, 7, 3.15, "Siding")
    cabin(0, 3.41 * s, 2.75, 9, 0.18, 0.62, "Siding")
    cabin(2.64 * s, 3.41, 1.27, 3.82, 0.18, 2.49, "Siding")
    for x in [0.97, 3.98]:
        cabin(s * x, -3.41, 1.25, 0.84 if x < 2 else 1.08, 0.2, 2.51, "Siding")
    cabin(s * 2.42, -3.41, 0.47, 2.19, 0.2, 0.99, "Siding")
    cabin(s * 2.42, -3.39, 1.71, 2.15, 0.07, 1.56, "Glass")
    for i in [1.36, 2.41, 3.47]:
        cabin(i * s, -3.54, 1.69, 0.093, 0.112, 1.61, "Ivory")
    for i in [0.95, 1.67, 2.43]:
        cabin(s * 2.42, -3.56, i, 2.25, 0.17, 0.088, "Ivory")
    for i in [1.36, 4.26]:
        cabin(i * s, -4.5, 1.42, 0.153, 0.153, 2.82, "Wood")
    for j in range(11):
        cabin(s * (1.38 + j * 0.28), -4.5, 0.51, 0.065, 0.082, 0.92, "Ivory")
    cabin(2.81 * s, -4.5, 1, 3, 0.14, 0.13, "Wood")
    cabin(0.886 * s, -3.684, 2, 0.143, 0.215, 0.257, "Glow")
    tube(
        p + Y * 3.35 + X * s * 4.5 + Z * 3.21,
        p + Y * 3.35 + Z * 5.48,
        0.138,
        0.138,
        "Ivory",
    )
    face(
        [
            p + X * s * 4.5 + Y * 3.5 + Z * 3.2,
            p + X * s * 4.5 - Y * 3.5 + Z * 3.2,
            p + X * s * 4.5 + Z * 5.52,
        ],
        "Siding",
        [(0, 0), (1, 0), (0.5, 1)],
    )
for y in [-5.04, -4.69, 3.84, 4.23]:
    cabin(0, y, -0.17 if abs(y) > 4.9 or y == 4.23 else -0.08, 2, 0.48, 0.15, "Wood")
for s in [-1, 1]:
    for j in range(21):
        cabin(0, (0.103 + 0.201 * j) * s, 5.48 - j * 0.13, 9.68, 0.283, 0.145, "Roof")
cabin(0, -4.036, 2.77, 9.51, 2.05, 0.153, "Roof")
cabin(3.35, 1.7, 4.56, 0.81, 0.77, 2.26, "Rock")
cabin(3.35, 1.7, 5.71, 0.97, 0.87, 0.17, "Rust")
for x in [-2.8, 2.89]:
    cabin(x, 1, 0.79, 2, 1, 0.079, "Wood")
    for i in [-0.85, 0.85]:
        for j in [0.64, 1.36]:
            cabin(x + i, j, 0.42, 0.095, 0.095, 0.78, "Wood")
export("Cabin")
# Distribute instances in a fixed seed for matching geometry on clients.
with (root / "Grove.txt").open("w") as out:
    for n, N in [
        ("Crown", 1970),
        ("Stone", 4410),
        ("Briar", 3180),
        ("Fern", 7050),
        ("Daisy", 2700),
        ("Sedge", 147000),
    ]:
        for j in range(N):
            limit = 108 if n == "Crown" else 90
            x, y = rand(-limit, limit), rand(-limit, limit)
            gap = abs(y - road(x))
            b = abs(y - creek(x))
            c = abs(x - trail(y)) if y < 0 else 70
            if abs(x - 23) < 5.3 and abs(y - 16) < 5.6:
                continue
            if (
                gap
                < (5.9 if n == "Crown" else 4.35 if n == "Briar" else rand(3.12, 4.23))
                or c < (1.85 if n == "Crown" else rand(0.51, 1))
                or b < (0 if n == "Stone" else 2.42)
            ):
                continue
            if n == "Crown" and (
                abs(x - 23) < 8
                and abs(y - 16) < 10
                or -49 < x < -33
                and gap < 8
                or (x + 31) ** 2 + (y + 19) ** 2 < 36
            ):
                continue
            a = rand(0.62, 1.22)
            key = {"Briar":"Hazel","Fern":"Bracken","Sedge":"Meadow"+str(j%4),"Daisy":"Flowers"}.get(n,n)
            if n == "Crown":
                key += "Wild"+str(r.randrange(10))
                a *= 0.34 if R() < 0.17 else 1
            if n == "Stone":
                a = rand(0.13, 1.42) if b < 4 else 0.082 + R() ** 6 * 0.74
            if n == "Sedge":
                a *= 1.03 + .28 * sin(x*.81 + y*.32) + .20*cos(y*1.31-x*.7)
            if n=="Fern" and sin(x*.5)*cos(y*.6)<-.09:continue
            if n=="Briar" and abs(x+31)<5 and abs(y+19)<6:continue
            print(
                key,
                *[
                    round(v)
                    for v in (
                        x * 100,
                        -y * 100,
                        height(x, y) * 100,
                        rand(-180, 180),
                        a * 100,
                    )
                ],
                file=out
            )
bpy.ops.wm.save_as_mainfile(filepath=str(root / "Hollow.blend"))
