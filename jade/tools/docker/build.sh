#!/bin/bash
# Sync the Mac tree (/src, read-only) into the Linux volume (/build/p) and make there.
set -e
mkdir -p /build/p
cd /src
git ls-files -co --exclude-standard -z > /tmp/files
rsync -a --from0 --files-from=/tmp/files /src/ /build/p/
cd /build/p && touch .histignore
line="#define JADE_BUILD_ID \"${BID:-dev}\""
grep -qxF "$line" include/jade_build_id.h 2>/dev/null || echo "$line" > include/jade_build_id.h
make -j"$(nproc)" DINFO=1 "$@"
if [ -d /out ]; then cp pokeemerald.gba /out/project-jade.gba; cp pokeemerald.elf /out/project-jade.elf; cp pokeemerald.map /out/project-jade.map 2>/dev/null || true; fi
