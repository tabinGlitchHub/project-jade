#!/bin/bash
# Project Jade on a Mac without the ARM toolchain (2026-12-31): build, test and capture with Docker + the Mac's own mGBA test
# runner. The Linux build copy lives in the Docker volume `jade-build` (like WSL's /root/jade-build on the Windows PC).
#
#   jade/tools/docker/jade-docker.sh image              # once: the toolchain image (Ubuntu 24.04 + gcc-arm-none-eabi)
#   jade/tools/docker/jade-docker.sh build [make args]  # incremental build -> out/project-jade.gba/.elf/.map
#   jade/tools/docker/jade-docker.sh check [-j N]       # full test suite (test ROM built in Docker, run natively)
#   jade/tools/docker/jade-docker.sh shot BOOT STEPS    # as `jade.py shot`: out/shots/<steps name>/*.png
#   jade/tools/docker/jade-docker.sh dump               # as `jade.py dump`: jade/data/gamedata.json from the built ELF
#
# Needs Docker Desktop running. `check` and `shot` build small host tools into out/docker/ (hydra, patchelf) and a Python
# venv with Pillow for render_shot.py. The objcopy here is a stand-in for hydra (ELF -> GBA binary, ROM segments only).
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"; ROOT="$(cd "$HERE/../../.." && pwd)"; WORK="$ROOT/out/docker"
mkdir -p "$ROOT/out" "$WORK"
run() { docker run --rm -v "$ROOT":/src:ro -v "$ROOT/out":/out -v jade-build:/build -v "$HERE":/tools:ro \
        -e BID="$(git -C "$ROOT" rev-parse --short HEAD)" jade-build "$@"; }
case "$1" in
image) docker build -t jade-build "$HERE" && docker volume create jade-build ;;
build) shift; run /tools/build.sh "$@" ;;
check)
    shift; JOBS=8; [ "$1" = "-j" ] && JOBS=$2
    run /tools/buildtest.sh
    [ -x "$WORK/hydra" ] || cc -O2 -o "$WORK/hydra" "$ROOT/tools/mgba-rom-test-hydra/main.c"
    mkdir -p "$WORK/run/tools/patchelf"
    [ -x "$WORK/run/tools/patchelf/patchelf" ] || cc -O2 -o "$WORK/run/tools/patchelf/patchelf" "$ROOT/tools/patchelf/patchelf.c"
    cp "$ROOT/out/pokeemerald-test-headless.elf" "$WORK/headless.elf"
    cd "$WORK/run" && MAKEFLAGS="-j$JOBS" "$WORK/hydra" "$ROOT/tools/mgba/mgba-rom-test-mac" "$HERE/objcopy" "$WORK/headless.elf" ;;
shot)
    BOOT=$2; STEPS=$3; NAME=$(basename "$STEPS" .txt)
    MODE=$(python3 -c "import re;t=open('$ROOT/jade/tools/jade.py').read();print(eval(re.search(r'BOOT_MODES = (\{.*?\})',t,re.S).group(1))['$BOOT'])")
    run /tools/build.sh > "$WORK/shot-sync.log" 2>&1
    run /tools/shotbuild.sh "$MODE" "/src/$STEPS" "$NAME"
    OUT="$ROOT/out/shots/$NAME"; mkdir -p "$OUT"
    (cd "$WORK" && timeout 600 "$ROOT/tools/mgba/mgba-rom-test-mac" -S 3 -R r0 -l 127 "$ROOT/out/shot-$NAME.gba" > "$OUT/shot.log" 2>&1) || true
    grep -a JSHOT "$OUT/shot.log" | tail -1
    [ -x "$WORK/venv/bin/python" ] || { python3 -m venv "$WORK/venv" && "$WORK/venv/bin/pip" install -q pillow; }
    "$WORK/venv/bin/python" "$ROOT/jade/tools/shot/render_shot.py" "$OUT/shot.log" "$OUT" 2 ;;
dump) mkdir -p "$ROOT/jade/data"; docker run --rm -v "$ROOT":/src:ro -v "$ROOT/out":/out -v "$ROOT/jade/data":/data \
        -v jade-build:/build -v "$HERE":/tools:ro jade-build /tools/dump.sh ;;
*) sed -n 2,14p "$0"; exit 1 ;;
esac
