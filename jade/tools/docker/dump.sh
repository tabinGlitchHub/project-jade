#!/bin/bash
# jade.py dump inside Docker (2027-01-01): gamedata.json from the last build's ELF, as cmd_dump does in WSL.
set -e
ELF=/build/p/pokeemerald.elf
SIZES=$(arm-none-eabi-nm -S "$ELF" | python3 -c "
import sys
want = ('gSpeciesInfo', 'gMovesInfo', 'gAbilitiesInfo', 'gItemsInfo', 'gTypesInfo')
s = {p[3]: int(p[1], 16) for p in (l.split() for l in sys.stdin) if len(p) == 4 and p[3] in want}
missing = [w for w in want if w not in s]
sys.exit('symbols not found (build first): %s' % missing) if missing else print(repr(s))")
gdb-multiarch -nx -batch -ex 'set pagination off' \
    -ex "python OUT='/tmp/gamedata.json'; CHARMAP='/build/p/charmap.txt'; SIZES=$SIZES" \
    -x /src/jade/tools/gdb_dump_gamedata.py "$ELF"
cp /tmp/gamedata.json /data/gamedata.json
echo "wrote jade/data/gamedata.json"
