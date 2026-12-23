#!/bin/sh
# Every picture: the QL drawing against the Spectrum one. Usage:
# tests/pictures.sh TAPE.tzx
set -e
R=$(cd "$(dirname "$0")/.." && pwd)
W=$R/tmp/pc/pictures
mkdir -p "$W"
cd "$R"
python3 -I tools/ql/layout.py header
python3 -I tools/ql/layout.py data "$1" "$W/hobbit_dat"
python3 -I -c 'import sys; sys.path.insert(0, "tools/ql"); import layout; open(sys.argv[2], "wb").write(layout.memory(sys.argv[1]))' "$1" "$W/mem.bin"
gcc -O2 -std=c11 -DREFERENCE -o "$W/ref" tests/pictures.c clean/drawing.c
gcc -O2 -std=c89 -DPLAT_PC -DSEED_STATS -Isrc/core -o "$W/ql" tests/pictures.c src/core/drawing.c src/ql/vid.c
"$W/ref" "$W/mem.bin" "$W/ref.bin"
"$W/ql" "$W/hobbit_dat" "$W/ql.bin"
cmp "$W/ref.bin" "$W/ql.bin" && echo "ok: the pictures are identical"
