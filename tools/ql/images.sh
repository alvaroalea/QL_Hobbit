#!/bin/sh
# The disk images: build/ql/hobbit.mdv (microdrive), hobbit.img (720 KB
# floppy, qltools) and hobbit.win (QXL.WIN, qxltool), each with a boot
# program. Run by `make images`.
set -e
R=$(cd "$(dirname "$0")/../.." && pwd)
B=$R/build/ql

# The extended game and its pictures go on the floppy and the hard disk
# (they do not fit on a cartridge), if `make extended` has made them.
X=
if [ -f "$B/hobbit_x" ] && [ -f "$B/packed/.done" ]; then
  X="hobbit_x $(cd "$B/packed" && echo hobbit_p??)"
fi

boot() { # drive; with a second argument, the choice of game
  printf '100 D$="%s_"\n110 MODE 8\n' "$1"
  if [ -n "$2" ]; then
    printf '%s\n' '120 CLS : PRINT "THE HOBBIT"' '130 PRINT \ "1 Original" \ "2 Extended"' \
      '140 k$=INKEY$(-1)' '150 IF k$="2" : EXEC_W D$ & "hobbit_x" : STOP'
  fi
  printf '%s\n' '160 LBYTES D$ & "hobbit_scr",131072' '170 EXEC_W D$ & "hobbit"'
}

stage() { # drive: a directory with the files of that drive's image
  S=$B/stage_$1
  mkdir -p "$S"
  cp "$B/hobbit" "$B/hobbit_dat" "$B/hobbit_scr" "$S/"
  boot "$1" $2 > "$S/boot"
}
extended() { # the stage directory of the last drive
  for f in $X; do
    if [ "$f" = hobbit_x ]; then cp "$B/$f" "$S/"; else cp "$B/packed/$f" "$S/"; fi
  done
}

# Floppy
stage flp1 ${X:+x}
extended
rm -f "$B/hobbit.img"
truncate -s 737280 "$B/hobbit.img"
( cd "$B/stage_flp1" && qltools "$B/hobbit.img" -fdd HOBBIT > /dev/null &&
  qltools "$B/hobbit.img" -W boot hobbit hobbit_dat hobbit_scr $X > /dev/null )
qltools "$B/hobbit.img" -s

# Microdrive
stage mdv1
rm -f "$B/hobbit.mdv"
( cd "$B/stage_mdv1" && mdvtool create name HOBBIT import boot import hobbit_scr import hobbit import hobbit_dat write "$B/hobbit.mdv" ) > "$B/mdv.log" 2>&1
mdvtool "$B/hobbit.mdv" dir

# QXL.WIN hard disk
stage win1 ${X:+x}
extended
rm -f "$B/hobbit.win"
( cd "$B/stage_win1" && { for f in boot hobbit hobbit_dat hobbit_scr $X; do echo "wr $f"; done; printf 'ls\nquit\n'; } | qxltool -w "$B/hobbit.win" 4 HOBBIT ) > "$B/win.log" 2>&1
tail -n 8 "$B/win.log"
ls -l "$B/hobbit.mdv" "$B/hobbit.img" "$B/hobbit.win"
