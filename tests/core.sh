#!/bin/sh
# Transcript tests of the portable core (src/core) on the PC: the scripts
# of tests/scripts, with the bugs fixed (the original bugs read all over the 64K, which the core no longer has), against
# the expected transcripts of the clean edition. Usage: tests/core.sh TAPE.tzx
# Needs tmp/pc/hobbit-core (make pc).
R=$(cd "$(dirname "$0")/.." && pwd)
mkdir -p "$R/tmp/pc/bd"
ln -sfn ../hobbit-core "$R/tmp/pc/bd/hobbit-clean"
sh "$R/tools/ql/build_pc.sh" || exit 1
python3 "$R/tools/ql/layout.py" data "$1" "$R/tmp/pc/hobbit_dat" || exit 1
export HOBBIT_DAT="$R/tmp/pc/hobbit_dat"
HOBBIT_RNG=clean HOBBIT_MODES="${HOBBIT_MODES:-fixed}" BUILD_DIR="$R/tmp/pc/bd" exec sh "$R/tests/run.sh" "$1"
