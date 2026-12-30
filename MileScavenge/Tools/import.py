import unreal as u
from pathlib import Path

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())) / "SourceArt"
base = "/Game/Mile/"
lib = u.EditorAssetLibrary
tools = u.AssetToolsHelpers.get_asset_tools()
me = u.MaterialEditingLibrary
lib.make_directory(base)


def load(n):
    return lib.load_asset(base + n)


def save(o):
    lib.save_loaded_asset(o, False)


def batch(files):
    tasks = []
    for f in files:
        if lib.does_asset_exist(base + f.stem):
            continue
        q = u.AssetImportTask()
        q.filename = str(f)
        q.destination_path = base.rstrip("/")
        q.automated = True
        q.save = True
        tasks.append(q)
    if tasks:
        tools.import_asset_tasks(tasks)


batch([f for f in root.iterdir() if f.suffix in (".jpg", ".png", ".wav")])
for f in root.glob("*.wav"):
    s = load(f.stem)
    s.set_editor_property("looping", f.stem in ("Day", "Night", "Brook", "Canopy", "RoomTone"))
    save(s)
def node(k, x=-450, y=0, **kw):
    o = me.create_material_expression(
        mat, getattr(u, "MaterialExpression" + k), x, y
    )
    for key, val in kw.items():
        o.set_editor_property(key, val)
    return o

def link(a, b, s="", out=""):
    assert me.connect_material_expressions(a, out, b, s)

def prop(a, b, out=""):
    assert me.connect_material_property(a, out, getattr(mp, "MP_" + b))

created = set()
for f in (
    list(root.glob("*.jpg"))
    + list(root.glob("*.png"))
    + ["Glass", "Rubber", "Lake", "Ivory", "Steel", "Gold", "Glow", "Wire"]
):
    n = f if isinstance(f, str) else f.stem
    if n.endswith(("_N","_R")): continue
    if lib.does_asset_exist(base + "M_" + n):
        continue
    created.add(n)
    mat = tools.create_asset(
        "M_" + n, base.rstrip("/"), u.Material, u.MaterialFactoryNew()
    )
    mp = u.MaterialProperty

    if isinstance(f, str):
        col = dict(
            Glass=(0.014, 0.028, 0.037),
            Rubber=(0.017, 0.013, 0.011),
            Lake=(0.026, 0.063, 0.055),
            Ivory=(0.63, 0.55, 0.37),
            Steel=(0.24, 0.24, 0.23),
            Wire=(0.009, 0.007, 0.006),
            Gold=(0.68, 0.29, 0.032),
            Glow=(3.0, 1.21, 0.34),
        )[n]
        c = node("Constant3Vector", constant=u.LinearColor(*col, 1))
        if n == "Glow":
            prop(c, "EMISSIVE_COLOR")
    else:
        c = node("TextureSample", texture=load(n))
        if f.suffix == ".png" or n in ["Sword","Straw","Petal"]:
            mat.set_editor_property("two_sided", True)
            if f.suffix=='.png':
                mat.set_editor_property('blend_mode',u.BlendMode.BLEND_MASKED)
                prop(c,'OPACITY_MASK','A')
                mat.set_editor_property('opacity_mask_clip_value',.36)
            fill=node('Multiply',-310,-340,const_b=.002 if n=="Straw" else .001)
            link(c,fill,'A');prop(fill,'EMISSIVE_COLOR')
            w = node("SimpleGrassWind") if False else node("Time", -990, 520)
            pos = node("WorldPosition", -1200, 740)
            dot = node("DotProduct", -940, 700)
            link(pos, dot, "A")
            link(
                node(
                    "Constant3Vector",
                    -1200,
                    960,
                    constant=u.LinearColor(0.00074, 0.00043, 0, 1),
                ),
                dot,
                "B",
            )
            add = node("Add", -700, 540)
            link(w, add, "A")
            link(dot, add, "B")
            sn = node("Sine", -510, 520, period=3.75)
            link(add, sn)
            mul = node("Multiply", -280, 540)
            link(sn, mul, "A")
            link(
                node(
                    "Constant3Vector",
                    -480,
                    740,
                    constant=u.LinearColor(3.7 if f.suffix==".png" else .84, 0.7, 0, 1),
                ),
                mul,
                "B",
            )
            prop(mul, "WORLD_POSITION_OFFSET")
    prop(c, "BASE_COLOR")
    prop(
        node(
            "Constant", -220, 300, r=0.12 if n in ("Glass", "Lake", "Steel") else 0.84
        ),
        "ROUGHNESS",
    )
    mat.set_editor_property('used_with_instanced_static_meshes', True)
    mat.set_editor_property('used_with_nanite',True)
    save(mat)
    u.log("MADE " + n)
batch(sorted(root.glob("*.fbx")))
for f in root.glob("*.fbx"):
    s = load(f.stem)
    b = s.get_bounds()
    names = [str(m.material_slot_name) for m in s.static_materials]
    u.log(
        "MILE_MESH "
        + f.stem
        + " "
        + str(b.origin)
        + " "
        + str(b.box_extent)
        + " "
        + str(names)
    )
    for i, n in enumerate(names):
        mat = load("M_" + n.removeprefix("Slot_"))
        assert mat, n
        s.set_material(i, mat)
    if f.stem in ["PineCamp", "Grade", "Lodge", "Line", "Ground", "Asphalt", "Cabin", "Wagon", "Sign", "Timber", "Poles"]:
        s.get_editor_property("body_setup").set_editor_property(
            "collision_trace_flag", u.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE
        )
    save(s)
u.log("MILE_IMPORT_DONE")
for path in lib.list_assets("/Game/Mile"):
    if "/M_" not in path:
        continue
    mat = lib.load_asset(path)
    if mat.get_name()[2:] in "Leaf Bloom Blade Frond Rock Trunk Fir".split():
        mat.set_editor_property("used_with_instanced_static_meshes", True)
    mat.set_editor_property("used_with_nanite", True)
    save(mat)
u.log("MILE FLAGS SET")
for f in root.glob('*_N.jpg'):
    n=f.stem[:-2]
    if n not in created:continue
    mat=load('M_'+n);mp=u.MaterialProperty
    norm=load(n+'_N');rough=load(n+'_R')
    norm.set_editor_property('compression_settings',u.TextureCompressionSettings.TC_NORMALMAP)
    norm.set_editor_property('srgb',False);save(norm)
    rough.set_editor_property('srgb',False);save(rough)
    prop(node('TextureSample',-520,640,texture=norm,sampler_type=u.MaterialSamplerType.SAMPLERTYPE_NORMAL),'NORMAL')
    prop(node('TextureSample',-520,390,texture=rough,sampler_type=u.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR),'ROUGHNESS','R')
    save(mat);u.log('SURFACE '+n)
u.log('SPRING_READY')
