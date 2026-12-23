#!/bin/sh
# tests/core_ql.c on the PC (gcc) and in sQLux (the c68 objects of `make ql`),
# with every command of tests/scripts; the two logs must be the same.
# Needs build/ql (make ql). WAIT: seconds to give sQLux (default 300).
set -e
R=$(cd "$(dirname "$0")/.." && pwd)
W=$R/tmp/core_ql
CORE="actions characters drawing executor game handlers objects parser rng screen text"
rm -rf "$W/pc" "$W/ql" "$W/run"
mkdir -p "$W/pc" "$W/ql"
for f in "$R"/tests/scripts/*.txt; do grep -v '^#' "$f"; done > "$W/pc/script"
cp "$W/pc/script" "$W/ql/script"
cp "$R/build/ql/hobbit_dat" "$W/pc/"
cp "$R/build/ql/hobbit_dat" "$W/ql/"
for m in $CORE; do set -- "$@" "$R/src/core/$m.c"; done
gcc -std=gnu89 -O1 -DPLAT_PC -I"$R/src/core" -o "$W/pc/core_ql" "$R/tests/core_ql.c" "$@"
( cd "$W/pc" && ./core_ql )
cp "$R/tests/core_ql.c" "$W/ql/"
for m in $CORE; do cp "${OBJDIR:-$R/build/ql/obj}/$m.o" "$W/ql/"; done
( cd "$W/ql" && qcc -O -DPLAT_QL -I"$R/src/core" -c core_ql.c -o core_ql.o && test -f core_ql.o &&
  qcc core_ql.o $(for m in $CORE; do echo $m.o; done) -o core_test && test -f core_test )
mkdir -p "$W/disk"
cp "$W/ql/script" "$W/ql/hobbit_dat" "$W/ql/core_test" "$W/disk/"
printf '100 EXEC_W "mdv1_core_test"\n' > "$W/disk/boot"
"$R/tests/sqlux_run.py" "$W/run" "$W/disk" --ram 640 --speed 0 wait:${WAIT:-300}
tail -n 1 "$W/pc/out"
tail -n 1 "$W/run/mdv1/out"
cmp "$W/pc/out" "$W/run/mdv1/out" && echo "ok: the QL build plays as the gcc one ($(wc -c < "$W/pc/out") bytes of log)"
