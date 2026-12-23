#!/bin/sh
# tmp/pc/hobbit-core: src/core on the reference test machine (its keyboard,
# typist and tape; vid.c draws into memory). For the transcript tests.
set -e
R=$(cd "$(dirname "$0")/../.." && pwd); cd "$R"; O=tmp/pc/obj; mkdir -p $O; find $O -name '*.o' -delete
python3 -I tools/ql/layout.py header
for f in src/core/*.c src/ql/vid.c; do gcc -O1 -g -std=c89 -pedantic -DPLAT_PC -DSEED_STATS -Isrc/core -Isrc/ql -c $f -o $O/core_$(basename ${f%.c}).o 2>&1 | grep -vE 'flexible|^ |In file|In function' || true; done
for f in src/pc/plat_pc.c src/pc/run_pc.c ref/script.c ref/spectrum.c third_party/z80/z80.c common/tzx.c; do gcc -O1 -g -std=c11 -D_DEFAULT_SOURCE -DPLAT_PC -include $R/src/core/types.h -c $f -o $O/$(basename ${f%.c}).o; done
gcc -o tmp/pc/hobbit-core $O/*.o
