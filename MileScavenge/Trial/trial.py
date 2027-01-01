#!/usr/bin/env python3
"""Nite's shared speed test. See Trial/README.md."""
import argparse
import hashlib
import json
import math
import os
import platform
import re
import shutil
import signal
import statistics
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
PROJECT = HERE.parent
LIMITS = dict(avg_fps=60.0, p95_ms=16.7, low1_fps=45.0, memory_over_mb=2048, load_over_s=10.0, scale_pct=67.0)
QUIET_CPU = 300  # percent of one core, summed over every program
SEALED = ['Plugins/NiteTrial/NiteTrial.uplugin', 'Plugins/NiteTrial/Source', 'Trial/trial.py', 'Trial/author.py', 'Trial/routes']


def seal():
    """One checksum for every file that decides a result."""
    files = []
    for name in SEALED:
        p = PROJECT / name
        files += sorted(q for q in p.rglob('*') if q.is_file() and q.name != '.DS_Store') if p.is_dir() else [p]
    h = hashlib.sha256()
    for f in files:
        h.update(str(f.relative_to(PROJECT)).encode() + b'\0' + hashlib.sha256(f.read_bytes()).digest())
    return h.hexdigest()


def stats(ms):
    """Average FPS, 95th percentile frame time, and FPS over the slowest 1% of frames."""
    s = sorted(ms)
    if len(s) < 100:
        raise SystemExit(f'Only {len(s)} frames were measured; the run is not valid.')
    worst = s[-math.ceil(len(s) / 100):]
    return dict(frames=len(s), avg_fps=1000 * len(s) / sum(s), p95_ms=s[math.ceil(.95 * len(s)) - 1],
                low1_fps=1000 * len(worst) / sum(worst))


def capped(ms):
    """True when most frames sit within 2% of a common display refresh interval."""
    return any(sum(abs(x - 1000 / hz) < 20 / hz for x in ms) > .8 * len(ms) for hz in (60, 120))


def shell(*cmd):
    return subprocess.run(cmd, capture_output=True, text=True).stdout.strip()


def power():
    """Problems that would distort a measurement on a Mac."""
    if platform.system() != 'Darwin':
        return ['this is not a Mac']
    bad = []
    if 'AC Power' not in shell('pmset', '-g', 'batt'):
        bad.append('the Mac is on battery')
    if re.search(r'^\s*(lowpowermode|powermode)\s+1\b', shell('pmset', '-g'), re.M):
        bad.append('Low Power Mode is on')
    if shell('pgrep', '-f', 'UnrealEditor.app/Contents/MacOS/UnrealEditor'):
        bad.append('another Unreal process is running')
    return bad


def hands_off():
    """Seconds since anyone last touched the keyboard, mouse or trackpad."""
    found = re.search(r'"HIDIdleTime" = (\d+)', shell('ioreg', '-r', '-d', '1', '-c', 'IOHIDSystem'))
    return int(found[1]) / 1e9 if found else 0


def other_cpu():
    """Total CPU use of everything running, in percent of one core."""
    return sum(float(v.replace(',', '.')) for v in shell('ps', '-A', '-o', '%cpu=').split())


def settle(limit=1800):
    """Waits until the Mac has been untouched for a minute and is nearly idle."""
    began = time.time()
    while time.time() - began < limit:
        if hands_off() >= 60 and other_cpu() < QUIET_CPU:
            return
        time.sleep(5)
    raise SystemExit(f'The Mac never became quiet: untouched for {hands_off():.0f} s, other programs at {other_cpu():.0f}% CPU.')


def launch(mode, out, route=None, extra=(), timeout=900):
    out.mkdir(parents=True, exist_ok=True)
    (out / 'raw.json').unlink(missing_ok=True)
    cmd = ['bash', str(PROJECT / 'Tools/ue.sh'), '-game', '-windowed', '-ResX=2560', '-ResY=1440', '-ForceRes', '-NoVSync',
           '-NoScreenMessages', '-stdout', '-FullStdOutLogOutput', f'-NiteTrial={mode}', f'-TrialOut={out}', *extra]
    if route:
        cmd.append(f'-TrialRoute={Path(route).resolve()}')
    if mode != 'record':
        cmd += ['-unattended', '-ExecCmds=t.MaxFPS 0,t.IdleWhenNotForeground 0']
    if shutil.which('caffeinate'):
        cmd = ['caffeinate', '-di', *cmd]
    began = time.time()
    with open(out / 'game.log', 'w') as log:
        game = subprocess.Popen(cmd, stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
        try:
            code = game.wait(timeout=None if mode == 'record' else timeout)
        except (subprocess.TimeoutExpired, KeyboardInterrupt):
            os.killpg(game.pid, signal.SIGTERM)
            raise SystemExit(f'The game did not finish. See {out / "game.log"}')
    text = (out / 'game.log').read_text(errors='replace')
    fatal = re.search(r'.*(Fatal error:|Failed to compile Material|TRIAL missing|TRIAL cannot|TRIAL loading passed).*', text)
    if fatal or not (out / 'raw.json').exists():
        raise SystemExit(f'Run failed (exit {code}): {fatal[0].strip() if fatal else "no result written"}. See {out / "game.log"}')
    raw = json.loads((out / 'raw.json').read_text())
    if mode != 'record' and not raw.get('complete'):
        raise SystemExit(f'Run was incomplete. See {out / "game.log"}')
    raw['load_s'] = raw.get('ready_unix', 0) - began
    return raw


def problems(raw):
    bad = []
    if (raw['width'], raw['height']) != (2560, 1440):
        bad.append(f"output was {raw['width']}x{raw['height']}, not 2560x1440")
    if raw['wrong_size_frames']:
        bad.append(f"the window was the wrong size for {raw['wrong_size_frames']:.0f} frames")
    if raw['disturbed_frames']:
        bad.append(f"something moved the camera on {raw['disturbed_frames']:.0f} frames")
    if raw['frames_while_compiling']:
        bad.append(f"{raw['frames_while_compiling']:.0f} frames overlapped shader or asset compiling")
    if raw['legs'] and platform.system() == 'Darwin' and (not raw.get('display_sync_checks') or raw.get('display_sync_still_on')):
        bad.append('display sync could not be confirmed off')
    if raw['vsync']:
        bad.append('VSync was on')
    for l in raw['legs']:
        if capped(l['frame_ms']):
            bad.append(f"{l['name']}: frame rate looks locked to the display, so the real speed is unknown")
    return bad


def measure(a):
    bad = power()
    if bad and not a.practice:
        raise SystemExit('Not measuring: ' + '; '.join(bad) + '. Use --practice for a trial that does not count.')
    out = Path(a.out).resolve()
    before = seal()
    print('Warm-up launch, not counted', flush=True)
    launch('perf', out / 'warmup', a.route)
    runs, discarded = [], []
    while len(runs) < a.runs:
        i = len(runs)
        time.sleep(a.rest)
        if not a.practice:
            settle()
        cpu, began = other_cpu(), time.time()
        raw = launch('perf', out / f'run{i + 1}', a.route)
        if not a.practice and hands_off() < time.time() - began:
            # Only using the Mac voids a run. A slow run is never repeated.
            discarded.append(dict(run=i + 1, reason='the Mac was used during the run'))
            print(f'Run {i + 1} discarded: the Mac was used. Repeating it.', flush=True)
            if len(discarded) > 3:
                raise SystemExit('Too many runs were interrupted. Leave the Mac alone and start again.')
            continue
        r = dict(load_s=raw['load_s'], peak_memory_mb=raw['peak_memory_mb'], scale_pct=raw['screen_percentage_min'],
                 dynamic_resolution=raw['dynamic_resolution'], secondary_percentage=raw['secondary_percentage'], cpu_before_pct=cpu,
                 problems=problems(raw), legs={l['name']: stats(l['frame_ms']) | dict(gpu_p95_ms=stats(l['gpu_work_ms'])['p95_ms']) for l in raw['legs']})
        runs.append(r)
        print(f'Run {i + 1}', json.dumps(r), flush=True)
    med = lambda f: statistics.median(f(r) for r in runs)
    result = dict(label=a.label, practice=bool(bad), machine_problems=bad, seal=before,
                  route_sha256=hashlib.sha256(Path(a.route).read_bytes()).hexdigest(),
                  commit=shell('git', '-C', str(PROJECT), 'rev-parse', 'HEAD'),
                  uncommitted=bool(shell('git', '-C', str(PROJECT), 'status', '--porcelain', '--untracked-files=no')),
                  machine=dict(chip=shell('sysctl', '-n', 'machdep.cpu.brand_string'), memory_bytes=shell('sysctl', '-n', 'hw.memsize'),
                               macos=platform.mac_ver()[0]),
                  median=dict(load_s=med(lambda r: r['load_s']), peak_memory_mb=med(lambda r: r['peak_memory_mb']),
                              scale_pct=min(r['scale_pct'] for r in runs),
                              legs={n: {k: med(lambda r: r['legs'][n][k]) for k in ('avg_fps', 'p95_ms', 'low1_fps', 'gpu_p95_ms')} for n in runs[0]['legs']}),
                  runs=runs, discarded=discarded)
    if seal() != before:
        raise SystemExit('The test files changed during the run.')
    (out / 'result.json').write_text(json.dumps(result, indent=1) + '\n')
    show(result)


def show(r):
    m = r['median']
    print(f"\n{r['label']}{'  (PRACTICE, does not count)' if r['practice'] else ''}")
    for n, l in m['legs'].items():
        print(f"  {n:12} {l['avg_fps']:6.1f} FPS   p95 {l['p95_ms']:5.2f} ms   1% low {l['low1_fps']:5.1f} FPS   graphics p95 {l['gpu_p95_ms']:5.2f} ms")
    print(f"  load {m['load_s']:.1f} s   peak memory {m['peak_memory_mb']:.0f} MB   internal scale {m['scale_pct']:.0f}%")
    for p in sorted({p for x in r['runs'] for p in x['problems']}):
        print('  WARNING:', p)


def check(entry, base):
    """Every reason the entry fails. An empty list is a pass."""
    m, b, L, bad = entry['median'], base['median'], LIMITS, []
    for key in ('seal', 'route_sha256', 'machine'):
        if entry[key] != base[key]:
            bad.append(f'not comparable: {key} differs from the baseline')
    if entry['practice'] or base['practice']:
        bad.append('not comparable: a practice result was used')
    bad += sorted({p for r in entry['runs'] + base['runs'] for p in r['problems']})
    for n, l in m['legs'].items():
        if l['avg_fps'] < L['avg_fps']:
            bad.append(f"{n}: average {l['avg_fps']:.1f} FPS is below {L['avg_fps']:.0f}")
        if l['p95_ms'] > L['p95_ms']:
            bad.append(f"{n}: p95 {l['p95_ms']:.2f} ms is above {L['p95_ms']}")
        if l['low1_fps'] < L['low1_fps']:
            bad.append(f"{n}: 1% low {l['low1_fps']:.1f} FPS is below {L['low1_fps']:.0f}")
    if m['peak_memory_mb'] > b['peak_memory_mb'] + L['memory_over_mb']:
        bad.append(f"peak memory is {m['peak_memory_mb'] - b['peak_memory_mb']:.0f} MB above the original")
    if m['load_s'] > b['load_s'] + L['load_over_s']:
        bad.append(f"load time is {m['load_s'] - b['load_s']:.1f} s above the original")
    if m['scale_pct'] < L['scale_pct']:
        bad.append(f"internal scale {m['scale_pct']:.0f}% is below {L['scale_pct']:.0f}%")
    if any(r['dynamic_resolution'] > 0 for r in entry['runs']):
        bad.append('dynamic resolution is on, so the internal scale cannot be confirmed')
    return bad


def pictures(a):
    out = Path(a.out).resolve()
    step = ['-UseFixedTimeStep', '-FPS=60']
    if a.command == 'stills':
        raw = launch('stills', out, a.route, step)
        want = len(json.loads(Path(a.route).read_text())['views'])
        got = sorted(out.glob('still_*.png'))
    else:
        for old in out.glob('frame_*.png'):
            old.unlink()
        raw = launch('video', out, a.route, step, 3600)
        want = None
        got = sorted(out.glob('frame_*.png'))
        subprocess.run(['ffmpeg', '-y', '-loglevel', 'error', '-framerate', '30', '-i', str(out / 'frame_%05d.png'), '-c:v', 'libx264',
                        '-crf', '14', '-pix_fmt', 'yuv420p', str(out / 'walk.mp4')], check=True)
    if not got or want and len(got) != want:
        raise SystemExit(f'Expected {want or "some"} images and found {len(got)}.')
    bad = problems(raw)
    if bad:
        raise SystemExit('These images are not usable: ' + '; '.join(bad))
    print(f'{len(got)} images in {out}')


def record(a):
    print('Walk the route, then press Esc and Q. Your last 2 seconds are dropped.')
    raw = launch('record', Path(a.out).resolve().parent / 'recording')
    keys = raw['keys']
    start = next((i for i, k in enumerate(keys) if math.dist(k[1:3], keys[0][1:3]) > 20), None)
    if start is None:
        raise SystemExit('No walking was recorded.')
    keys = [k for k in keys[max(0, start - 5):] if k[0] < keys[-1][0] - 2]
    if len(keys) < 50:
        raise SystemExit('The walk was under 5 seconds. Record a longer one.')
    t0 = keys[0][0]
    keys = [[round(k[0] - t0, 3), *(round(v, 3) for v in k[1:])] for k in keys]
    legs = [dict(name=f'secret_{n}', hour=h, lamp=l, keys=keys) for n, h, l in (('day', 10, False), ('night', 22, True))]
    Path(a.out).write_text(json.dumps(dict(legs=legs, views=[])) + '\n')
    print(f'Saved a {keys[-1][0]:.0f}-second route to {a.out}. Keep this file off the Mac.')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    s = p.add_subparsers(dest='command', required=True)
    m = s.add_parser('measure', help='time a route')
    m.add_argument('--label', default='entry')
    m.add_argument('--runs', type=int, default=3)
    m.add_argument('--rest', type=int, default=60, help='idle seconds before each run')
    m.add_argument('--practice', action='store_true', help='measure even if the Mac is not ready; the result does not count')
    for name in ('stills', 'video'):
        s.add_parser(name, help=f'capture matching {name}')
    for q in s.choices.values():
        q.add_argument('--route', default=str(HERE / 'routes/camp.json'))
        q.add_argument('--out', required=True)
    c = s.add_parser('check', help='compare a result with the baseline')
    c.add_argument('entry')
    c.add_argument('baseline')
    r = s.add_parser('record', help='walk a route yourself and save it')
    r.add_argument('--out', required=True)
    s.add_parser('seal', help='print the checksum of the test files')
    a = p.parse_args()
    if a.command == 'seal':
        print(seal())
    elif a.command == 'check':
        bad = check(*(json.loads(Path(f).read_text()) for f in (a.entry, a.baseline)))
        print('FAIL\n- ' + '\n- '.join(bad) if bad else 'PASS')
        sys.exit(bool(bad))
    else:
        dict(measure=measure, stills=pictures, video=pictures, record=record)[a.command](a)


if __name__ == '__main__':
    main()
