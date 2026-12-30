#!/bin/bash
cd "$(dirname "$0")/.."
exec Tools/ue.sh -game -windowed -ForceRes -ResX=1600 -ResY=900 -unattended -shelter -lodgecheck -stdout -FullStdOutLogOutput -NoScreenMessages
