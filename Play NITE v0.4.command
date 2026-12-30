#!/bin/bash
set -eu
cd "$(dirname "$0")"
set -o pipefail
if [[ ! -f .releases/v04/MileScavenge/MileZero.uproject ]]; then
  mkdir -p .releases
  tmp=$(mktemp -d .releases/v04.XXXXXX)
  git archive nite-v0.4 MileScavenge | tar -xf - -C "$tmp"
  mv "$tmp" .releases/v04
fi
cd .releases/v04/MileScavenge
if [[ ! -f Binaries/Mac/UnrealEditor.modules ]]; then Tools/ue.sh build; fi
case ${1:-} in
  1440p) size=(-ResX=2560 -ResY=1440 -ForceRes); shift ;;
  *) size=(-ResX=1600 -ResY=900) ;;
esac
exec Tools/ue.sh -game -windowed "${size[@]}" -NoScreenMessages -shelter "$@"
