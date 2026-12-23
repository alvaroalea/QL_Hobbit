#!/bin/sh
# The disk images: build/ql/hobbit.mdv (microdrive), hobbit.img (720 KB
# floppy, qltools) and hobbit.win (QXL.WIN, qxltool), each with a boot
# program. Run by `make images`.
set -e
R=$(cd "$(dirname "$0")/../.." && pwd)
B=$R/build/ql

boot() { # drive
  printf '100 D$="%s_"\n110 MODE 8\n120 LBYTES D$ & "hobbit_scr",131072\n130 EXEC_W D$ & "hobbit"\n' "$1"
}

stage() { # drive: a directory with the files of that drive's image
  S=$B/stage_$1
  mkdir -p "$S"
  cp "$B/hobbit" "$B/hobbit_dat" "$B/hobbit_scr" "$S/"
  boot "$1" > "$S/boot"
}

# Floppy
stage flp1
rm -f "$B/hobbit.img"
truncate -s 737280 "$B/hobbit.img"
( cd "$B/stage_flp1" && qltools "$B/hobbit.img" -fdd HOBBIT > /dev/null &&
  qltools "$B/hobbit.img" -W boot hobbit hobbit_dat hobbit_scr > /dev/null )
qltools "$B/hobbit.img" -s

# Microdrive
stage mdv1
rm -f "$B/hobbit.mdv"
( cd "$B/stage_mdv1" && mdvtool create name HOBBIT import boot import hobbit_scr import hobbit import hobbit_dat write "$B/hobbit.mdv" ) > "$B/mdv.log" 2>&1
mdvtool "$B/hobbit.mdv" dir

# QXL.WIN hard disk
stage win1
rm -f "$B/hobbit.win"
( cd "$B/stage_win1" && printf 'wr boot\nwr hobbit\nwr hobbit_dat\nwr hobbit_scr\nls\nquit\n' | qxltool -w "$B/hobbit.win" 4 HOBBIT ) > "$B/win.log" 2>&1
tail -n 8 "$B/win.log"
ls -l "$B/hobbit.mdv" "$B/hobbit.img" "$B/hobbit.win"
