#!/bin/bash
set -eu
cd "$(dirname "$0")/MileScavenge"
if [[ ! -f Binaries/Mac/UnrealEditor.modules ]]; then Tools/ue.sh build; fi
case ${1:-} in
  1440p) size=(-ResX=2560 -ResY=1440 -ForceRes); shift ;;
  *) size=(-ResX=1600 -ResY=900) ;;
esac
exec Tools/ue.sh -game -windowed "${size[@]}" -NoScreenMessages -shelter "$@"
