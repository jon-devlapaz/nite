#!/bin/bash
cd "$(dirname "$0")/.."
Tools/ue.sh build >/tmp/mb3 2>&1 && Tools/ue.sh -game -windowed -ResX=1600 -ResY=900 -unattended -miletest -nosound -stdout -FullStdOutLogOutput >/tmp/milerun 2>&1
