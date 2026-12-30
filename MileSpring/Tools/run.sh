#!/bin/bash
cd "$(dirname "$0")/.."
exec Tools/ue.sh -game -windowed -ForceRes -ResX="${1:-1600}" -ResY="${2:-900}" -unattended -miletest -stdout -FullStdOutLogOutput -NoScreenMessages
