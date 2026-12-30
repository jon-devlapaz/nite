from PIL import Image, ImageDraw, ImageFont, ImageChops
import numpy as np, random as r, math as m, os, wave

os.chdir("SourceArt")
r.seed(802)
np.random.seed(18)


def photo(f):
    return Image.open("../../art/" + f + ".jpg").convert("RGB")


for k, n in zip(
    "Trunk Fir Loam Turf Rock Wood Siding Roof Rust Road".split(),
    "bark_brown_01 pine_bark forest_ground_05 grass_ground lichen_rock weathered_brown_planks weathered_plank_siding roof_slates_02 rusty_painted_metal worn_asphalt".split(),
):
    im = photo(n)
    if k == "Road":
        im = im.resize((1024, 1024))
        a = np.array(im, dtype=float)
        a *= 0.66
        mask = Image.new("L", im.size)
        d = ImageDraw.Draw(mask)
        for j in range(14):
            x = r.randrange(1024)
            y = r.randrange(950)
            w = r.uniform(1, 5)
            dx = r.uniform(-14, 14)
            for i in range(30):
                u, v = x + dx + r.gauss(0, 10), y + r.uniform(-2, 17)
                d.line((x, y, u, v), 255, max(1, int(w)))
                x, y = u, v
                w *= 0.94
        a *= 1 - 0.003 * np.asarray(mask)[:, :, None]
        g = np.asarray(photo("forest_ground_05").resize(im.size))
        noise = (
            np.asarray(
                Image.fromarray(
                    np.random.randint(256, size=(90, 100), dtype="uint8")
                ).resize(im.size)
            )
            / 255
        )
        X, Y = np.meshgrid(np.arange(1024), np.arange(1024))
        edge = np.clip((abs(X - 512) - 440 + noise * 52) / 50, 0, 1)[:, :, None]
        a = a * (1 - edge) + g * edge
        a[
            ((abs(abs(X - 512) - 16) < 6) | (abs(abs(X - 512) - 431) < 5))
            & (noise > 0.24)
            & (np.random.rand(1024, 1024) > 0.16)
        ] += [98, 77, 32]
        im = Image.fromarray(np.clip(a, 0, 255).astype("uint8"))
    im.save(k + ".jpg", quality=94)
im = Image.new("RGB", (1024, 512), (27, 58, 54))
d = ImageDraw.Draw(im)
d.rounded_rectangle((15, 15, 1008, 496), 24, outline="#dad4ab", width=9)
for text, y, s in [
    ("W E L C O M E   T O", 96, 44),
    ("Hollow Creek", 228, 137),
    ("E S T.   1 8 8 4     /     M I L E   0", 394, 38),
]:
    d.text(
        (512, y),
        text,
        font=ImageFont.truetype("/System/Library/Fonts/Supplemental/Georgia.ttf", s),
        fill="#fcf2ce",
        anchor="mm",
    )
ImageChops.multiply(
    im,
    photo("rusty_painted_metal")
    .resize(im.size)
    .convert("L")
    .point(lambda v: min(255, v + 102))
    .convert("RGB"),
).save("Welcome.jpg", quality=97)
from math import sin, cos, pi

for kind in ["Leaf", "Blade", "Frond", "Bloom"]:
    im = Image.new("RGBA", (1024, 1024), (54, 68, 28, 0))
    d = ImageDraw.Draw(im)

    def pt(x, y, a, l):
        return x + cos(a) * l, y + sin(a) * l

    def leaf(x, y, a, l, w, c):
        b = r.uniform(-0.22, 0.22)
        v = [
            pt(*pt(x, y, a, t * l), a + pi / 2, l * b * t * t)
            for t in np.linspace(0, 1, 9)
        ]
        for side in [-1, 1]:
            col = tuple(int(j * (1 if side == 1 else 0.78)) for j in c)
            d.polygon(
                v
                + [
                    pt(
                        *v[i],
                        a + pi / 2,
                        side * w * sin(i * pi / 8) ** 0.78 * r.uniform(0.83, 1.1)
                    )
                    for i in reversed(range(9))
                ],
                col,
            )
        d.line(v, tuple(int(j * 1.19) for j in c), max(1, int(w / 11)))

    def green(q):
        return tuple(int(i * q) for i in (118, 145, 58))

    if kind == "Leaf":

        def twig(x, y, a, l, n):
            for i in range(5):
                u, v = pt(x, y, a, l * 0.19)
                d.line((x, y, u, v), (78, 65, 35), 1 + n * 4)
                x, y = u, v
                a += r.uniform(-0.25, 0.25)
                b = a + (-1) ** i * r.uniform(0.36, 1.05)
                if n:
                    twig(x, y, b, l * 0.49, n - 1)
                else:
                    for e in (-0.8, 0.6):
                        leaf(
                            x,
                            y,
                            b + e,
                            r.uniform(48, 108),
                            r.uniform(15, 32),
                            green(r.uniform(0.52, 1.22)),
                        )

        for a in [-2.08, -1.5, -1.05]:
            twig(512, 1024, a, 490, 2)
    elif kind == "Frond":
        d.line((512, 1024, 512, 20), (161, 175, 81), 8)
        for i in range(36):
            for k in [-1, 1]:
                leaf(
                    512,
                    920 - 25 * i,
                    -pi / 2 + k * (1.15 - i * 0.019),
                    325 * sin(0.44 + i * 0.074) ** 0.74,
                    20,
                    green(r.uniform(0.72, 1.19)),
                )
    else:
        for i in range(108 if kind == "Blade" else 13):
            x = r.randint(100, 924)
            a = -pi / 2 + (x - 512) * 0.0008 + r.gauss(0, 0.1)
            l = r.uniform(330, 990)
            leaf(
                x,
                1040,
                a,
                l,
                r.uniform(5, 16) if kind == "Blade" else 3,
                green(r.uniform(0.72, 1.4)),
            )
            if kind == "Bloom":
                u, v = pt(x, 1040, a, l)
                d.line((x, 1040, u, v), (99, 126, 58), 4)
                for j in range(7):
                    leaf(u, v, j * 0.897, 32, 11, (208, 198, 168))
                d.ellipse((u - 10, v - 10, u + 10, v + 10), (244, 164, 29))
    a = np.array(im)
    a[:, :, :3] = (
        a[:, :, :3]
        * np.linspace(1, 0.38 if kind != "Leaf" else 0.84, 1024)[:, None, None]
    ).astype("uint8")
    Image.fromarray(a).save(kind + ".png")
# Original stereo filtered wind and bird calls
sr = 24000
t = np.arange(sr * 24) / sr
for name in ["Day", "Night", "Brook", "Step", "Click"]:
    z = t if name in ["Day", "Night", "Brook"] else t[:5800]
    a = []
    for i in range(2):
        y = np.random.randn(len(z))
        roll = lambda n: np.convolve(y, np.ones(n) / n, "same")
        s = (roll(45) - roll(420) + 0.13 * roll(4)) * (
            0.6 + 0.25 * np.sin(z * 1.57 + i * 0.2) + 0.1 * np.cos(z * 2.62)
        )
        if name == "Brook":
            s = roll(4) * 0.54 + roll(40)
        if name == "Step":
            s = (
                (roll(60) * 3 + roll(5) * 0.5)
                * np.exp(-z * 16)
                * np.minimum(1, z * 120)
            )
        if name == "Click":
            s = (
                np.sin(z * 5100) * np.exp(-z * 140)
                + y * np.exp(-abs(z - 0.055) * 220) * 0.36
            )
        if name in ["Day", "Night"]:
            for j in range(26):
                u = z - (j // 5 * 5.02 + 0.8 + j % 5 * 0.172)
                s += (
                    np.exp(-((u / 0.047) ** 2))
                    * np.sin(6.283 * (u * (1830 + (j % 4) * 181) + u * u * 3100))
                    * 0.13
                    if name == "Day"
                    else 0.064 * np.sin(z * 26700) * np.exp(-((u / 0.031) ** 2))
                )
        a.append(s)
    with wave.open(name + ".wav", "wb") as f:
        f.setparams((2, 2, sr, 0, "NONE", ""))
        f.writeframes((np.clip(np.array(a).T, -1, 1) * 30000).astype("<i2").tobytes())
