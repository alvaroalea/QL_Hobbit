#!/bin/sh
# Compila las variantes interactivas del motor (hobbit-i, hobbit-refi) que usa
# player.py. No toca ref/: parte de una copia modificada de ref/script.c.
set -e
cd "$(dirname "$0")/../.."
B=tmp/libro/b; mkdir -p $B tmp/libro/i
python3 - <<'P'
s = open('ref/script.c').read()
a = '    return;\n  }\n  spec_stop(s);\n}'
assert a in s
s = s.replace(a, '''    return;
  }
  {
    static char l[1024], out[1024];
    flush_input_line();
    printf("\\n@@%02X\\n", s->mem[0xC12B]);
    fflush(stdout);
    if (fgets(l, sizeof l, stdin)) {
      l[strcspn(l, "\\r\\n")] = 0;
      if (expand_keys(l, out, sizeof out) == 0) { spec_type(s, out); spec_type(s, "\\n"); return; }
    }
  }
  spec_stop(s);
}''')
s = s.replace('#include "script.h"', '#include "../../../ref/script.h"')
s = s.replace('static void annotate(Spec', 'static int expand_keys(const char *in, char *out, size_t size);\nstatic void annotate(Spec', 1)
open('tmp/libro/i/script.c', 'w').write(s)
P
for t in clean ref; do
  o=i; [ $t = ref ] && o=refi
  make -n -B BUILD=$B CFLAGS="-O2 -w -std=gnu11" $B/hobbit-$t | grep '^cc' |
    sed "s#ref/script.c#tmp/libro/i/script.c#; s#-o $B/hobbit-$t#-o $B/hobbit-$o#" | sh
done
ls -l $B/hobbit-i $B/hobbit-refi
