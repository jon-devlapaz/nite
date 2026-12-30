#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
mkdir -p Saved/Checks
run(){ ../'Play NITE.command' "$@" -unattended -stdout -NoVSync >"Saved/Checks/$1.log" 2>&1; }
run 1440p -miletest
grep -E 'MILE benchmark|Tracing Screenshot' Saved/Checks/1440p.log |tail -2 >Verification/current.txt
run -trailcheck
python3 Tools/checktrail.py Saved/Checks/-trailcheck.log
grep -E 'TRAIL |PICK |SHELTER used' Saved/Checks/-trailcheck.log >Verification/trail.txt
run -lodgecheck -ForceRes
python3 Tools/checkvisit.py Saved/Checks/-lodgecheck.log
