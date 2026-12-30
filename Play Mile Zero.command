#!/bin/bash
set -eu
cd "$(dirname "$0")/MileZero"
if [[ ! -f Binaries/Mac/UnrealEditor.modules ]]; then Tools/ue.sh build; fi
exec Tools/ue.sh -game -windowed -ResX=1600 -ResY=900 -NoScreenMessages "$@"
