"""Writes the public routes. Heights come from the terrain formula in Tools/grove.py."""
import json
import math
from math import cos, sin
from pathlib import Path

HERE = Path(__file__).resolve().parent


def road(x):
    return 5 * sin(x / 17) + 1.4 * sin(x / 9)


def height(x, y):
    """Terrain height in metres, in Blender axes (Unreal Y is negated)."""
    clamp = lambda v: min(1, max(0, v))
    b = abs(y - (-34 + 3 * sin(x * 0.134)))
    gap = abs(y - road(x))
    h = (1.1 * sin(y * .26 + x * .13) + .47 * cos(y * .43 - x * .16) + .18 * sin(x * .84 + y * .53)
         + .19 * cos(x * .52 - y * .79) + .13 * sin(x * 1.4) * cos(y * .8) + .039 * gap)
    if abs(x - 23) < 14 and abs(y - 16) < 15:
        k = clamp((max(abs(x - 23), abs(y - 16)) - 7) / 6)
        h = h * k + .8 * (1 - k)
    v = .41 * sin(x * .11) + .14 * sin(x * .33)
    return ((v + clamp((gap - 4) / 8) * h) * clamp((b - 2) / 9) - 1.38 * clamp((4 - b) * .32)
            - .65 * clamp((2.3 - b) * 1.2) + max(0, (max(abs(x), abs(y)) - 88) * .48))


def stand(x, y):
    """Height of the player's centre when standing at an Unreal position."""
    return 100 * height(x / 100, -y / 100) + 90


def spline(a, b, c, d, t):
    return .5 * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (3 * b - a - 3 * c + d) * t ** 3)


def leg(name, hour, lamp, points, step=.1):
    """points: (seconds, x, y, yaw, pitch); yaw must be unwrapped."""
    keys = []
    for i in range(len(points) - 1):
        p = [points[max(0, i - 1)], points[i], points[i + 1], points[min(len(points) - 1, i + 2)]]
        n = round((p[2][0] - p[1][0]) / step)
        for j in range(n + (i == len(points) - 2)):
            x, y, yaw, pitch = (spline(*(q[k] for q in p), j / n) for k in range(1, 5))
            keys.append([round(v, 3) for v in (p[1][0] + j * step, x, y, stand(x, y), yaw, pitch)])
    return dict(name=name, hour=hour, lamp=lamp, keys=keys)


def view(name, hour, lamp, x, y, yaw, pitch):
    return dict(name=name, hour=hour, lamp=lamp, keys=[[0, x, y, round(stand(x, y), 3), yaw, pitch]])


CAMP = [(0, -2650, 850, 112, -4), (3, -2790, 1200, 112, -5), (6, -2910, 1500, 118, -8), (9, -3050, 1745, 100, -16),
        (11, -2925, 1790, 130, -16), (13, -2885, 1985, 175, -14), (15.5, -3080, 2018, 155, -10),
        (18, -3120, 2018, 210, -12), (20, -3120, 2018, 300, -4)]
ROAD = [(t, -5400 + 340 * t, -100 * road((-5400 + 340 * t) / 100), 8, -4) for t in range(0, 13, 2)]
CABIN = [(0, 2190, -273, -81, -4), (4, 2230, -560, -86, -3), (8, 2290, -900, -90, -3)]
VIEWS = [view('approach', 10, False, -2920, 1480, 122, -6), view('table', 10, False, -3080, 1770, 97, -22),
         view('tent', 10, False, -3110, 1815, 140, -6), view('night', 22, True, -2990, 1660, 135, -8)]

if __name__ == '__main__':
    camp = [leg('camp_day', 10, False, CAMP), leg('camp_night', 22, True, CAMP)]
    extra = [leg('road_day', 10, False, ROAD), leg('cabin_dusk', 17, False, CABIN)]
    for name, legs in (('camp', camp), ('game', camp + extra)):
        (HERE / 'routes' / f'{name}.json').write_text(json.dumps(dict(legs=legs, views=VIEWS)) + '\n')
        print(name, [(l['name'], l['keys'][-1][0]) for l in legs])
