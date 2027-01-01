#!/usr/bin/env python3
"""Compares ways of timing the same run: python3 Trial/diagnose.py Saved/Trial/original/run*/raw.json

A lag near -0.5 means neighbouring values cancel out: timing jitter, not real slow frames."""
import json
import statistics
import sys

for name in sys.argv[1:]:
    print(name)
    for leg in json.load(open(name))['legs']:
        for key in ('frame_ms', 'render_frame_ms', 'gpu_work_ms', 'game_work_ms', 'render_work_ms'):
            x = leg.get(key) or []
            if len(x) < 100:
                print(f'  {leg["name"]:11} {key:16} {len(x)} values')
                continue
            m = statistics.fmean(x)
            var = sum((v - m) ** 2 for v in x) or 1e-9
            lag = sum((a - m) * (b - m) for a, b in zip(x, x[1:])) / var
            s = sorted(x)
            worst = s[-max(1, len(s) // 100):]
            print(f'  {leg["name"]:11} {key:16} n {len(x)}  mean {m:6.2f}  median {s[len(s) // 2]:6.2f}  p95 {s[int(.95 * len(s))]:6.2f}'
                  f'  worst 1% {statistics.fmean(worst):6.2f}  lag {lag:+.2f}')
