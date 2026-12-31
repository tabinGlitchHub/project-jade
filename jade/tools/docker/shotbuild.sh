#!/bin/bash
# in Docker: patched copy of the synced tree for a shot, built to /out/shot-<name>.gba
set -e
MODE=$1; STEPS=$2; NAME=$3
rm -rf /build/shot && cp -a /build/p /build/shot && cd /build/shot
python3 /src/jade/tools/shot/patch_shot.py /build/shot "$MODE" "$STEPS"
make -j"$(nproc)" DINFO=1 > /dev/null
cp pokeemerald.gba /out/shot-$NAME.gba
arm-none-eabi-nm -n --defined-only pokeemerald.elf > /out/shot-$NAME.nm  # for prof_report.py
