#!/bin/bash
# Sync, then build the headless test ELF (make check without running it); copy it to /out.
set -e
cd /src
git ls-files -co --exclude-standard -z > /tmp/files
rsync -a --from0 --files-from=/tmp/files /src/ /build/p/
cd /build/p && touch .histignore
make -j"$(nproc)" check ROMTESTHYDRA=true "$@"
cp pokeemerald-test-headless.elf /out/pokeemerald-test-headless.elf
