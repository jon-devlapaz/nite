#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
export DEVELOPER_DIR=/Applications/Xcode.app/Contents/Developer
ue='/Users/Shared/Epic Games/UE_5.9/Engine'
case "$1" in
 build) exec bash "$ue/Build/BatchFiles/Mac/Build.sh" MileZeroEditor Mac Development -Project="$PWD/MileZero.uproject" -WaitMutex -NoHotReload -MaxParallelActions=6 ;;
 import|importbirds) exec "$ue/Binaries/Mac/UnrealEditor-Cmd" "$PWD/MileZero.uproject" -run=pythonscript -script="$PWD/Tools/$1.py" -AllowCommandletRendering -unattended -nosplash -nosound -stdout -FullStdOutLogOutput -NoP4 ;;
 *) exec "$ue/Binaries/Mac/UnrealEditor.app/Contents/MacOS/UnrealEditor" "$PWD/MileZero.uproject" "$@" -NoP4 -nosplash ;;
esac
