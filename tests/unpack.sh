#!/bin/sh
# The decompressor's test: on the PC (the C), then in sQLux (asm and C).
# tests/unpack.sh [UNPACK_A.s]; needs build/ql/raw and packed (make images).
# The screen of the QL run is left in tmp/unpack/run/result.png.
set -e
R=$(cd "$(dirname "$0")/.." && pwd)
W=$R/tmp/unpack
ASM=${1:-$R/src/ql/unpack_a.s}
mkdir -p "$W"
cd "$W"
rm -f "$W/unpack_test" "$W/unpack_a.o" "$W/cases.win" "$W/pc"
[ "$W/cases" -nt "$R/build/ql/packed/hobbit_p23" ] ||
  python3 -I "$R/tests/unpack_cases.py" "$W/cases"
gcc -std=c89 -pedantic -O2 -DPLAT_PC -o "$W/pc" "$R/tests/unpack_test.c" "$R/src/ql/unpack.c"
"$W/pc"
cp "$ASM" "$W/unpack_a.s"
cp "$R/tests/unpack_test.c" "$R/src/ql/unpack.c" "$R/src/ql/unpack.h" "$W/"
sed -i 's#"../src/ql/unpack.h"#"unpack.h"#' unpack_test.c
qcc -c unpack_a.s -o unpack_a.o
test -f unpack_a.o
qcc -O -I. unpack_test.c unpack.c unpack_a.o -o unpack_test
test -f unpack_test
printf '100 EXEC_W "win1_unpack_test"\n' > boot
printf 'wr boot\nwr unpack_test\nwr cases\nls\nquit\n' | qxltool -w "$W/cases.win" 4 UNPACK > qxl.log 2>&1
"$R/tests/sqlux_run.py" "$W/run" "$W/cases.win" --ram 640 wait:${WAIT:-150} shot:result
