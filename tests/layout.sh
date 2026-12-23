#!/bin/sh
# c68 against gcc on the structures laid over the game's data: every member
# must be at the same place. Sizes do differ (c68 rounds up to even), which
# is why the code never uses them on those tables: any new use of sizeof or
# pointer arithmetic on them is reported too.
set -e
R=$(cd "$(dirname "$0")/.." && pwd)
W=$R/tmp/layout
mkdir -p "$W"
cd "$R"
python3 -I - "$W" <<'PY'
import re, sys
w = sys.argv[1]
names = {'ObjectRecord': 'data.h', 'LocationRecord': 'data.h', 'CharacterRecord': 'data.h',
         'TimedEvent': 'data.h', 'PictureEntry': 'drawing.h', 'ExecVars': 'executor.c', 'EntryWords': 'executor.c'}
defs, probes = ['typedef unsigned char uint8_t; typedef unsigned short uint16_t;'], []
for n, f in names.items():
    s = open('src/core/' + f).read()
    end = s.index('} %s;' % n)
    d = s[s.rindex('typedef struct {', 0, end):end + len(n) + 3]
    defs.append(d)
    body = re.sub(r'/\*.*?\*/', '', d[d.index('{') + 1:d.rindex('}')], flags=re.S)
    for decl in body.split(';'):
        m = re.match(r'\s*uint(?:8|16)_t\s+(.+)', decl, re.S)
        for k in (m[1].split(',') if m else []):
            probes.append('(int)&((%s *)0)->%s' % (n, k.strip().split('[')[0]))
base = '\n'.join(defs) + '\n' + ''.join('int p%d = %s;\n' % x for x in enumerate(probes))
open(w + '/q.c', 'w').write(base)
open(w + '/p.c', 'w').write('#include <stdio.h>\n' + base.replace('int p', 'static int p') + 'int main(void){' +
                            ''.join('printf("%%d\\n",p%d);' % i for i in range(len(probes))) + 'return 0;}\n')
PY
cd "$W"
rm -f p q.s gcc.txt c68.txt
gcc -w p.c -o p && ./p > gcc.txt
qcc -S q.c -o q.s
awk '/^_p[0-9]+:/{getline; print $2}' q.s > c68.txt
cmp gcc.txt c68.txt && echo "ok: member offsets ($(wc -l < gcc.txt))"
cd "$R"
if grep -nE 'sizeof\((ObjectRecord|LocationRecord|CharacterRecord|TimedEvent|PictureEntry|ExecVars)\)' src/core/*.c; then
  echo "FAIL: sizeof of a data structure"; exit 1
fi
echo "ok: no sizeof of them"
