#!/bin/bash
cd "$(dirname "$0")/.."
/Applications/Blender.app/Contents/MacOS/Blender -b -t 4 --factory-startup --python-exit-code 1 -P Tools/grove.py && Tools/ue.sh import
