#!/bin/bash
set -e
cd "$(dirname "$0")/.."
python3 Tools/cloth.py
/Applications/Blender.app/Contents/MacOS/Blender -b -t 4 --factory-startup --python-exit-code 1 -P Tools/shelter.py
Tools/ue.sh build
Tools/ue.sh import
