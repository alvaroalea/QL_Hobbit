#!/usr/bin/env python3
"""Cycles per function from a profile taken with tests/sqlux_run.py.

  tests/profile.py PROFILE.json MEMORY.bin MEMORY_ADDR(hex) [LINK_MAP]

MEMORY is a dump (step dump:ADDR) holding the running program, used to
find where it was loaded; the map is build/ql/map.MAP (qcc ... -ms)."""
import json
import re
import sys


def main():
    prof = json.load(open(sys.argv[1]))
    mem = open(sys.argv[2], 'rb').read()
    at = int(sys.argv[3], 16)
    code = open('build/ql/hobbit', 'rb').read()
    funcs = []
    for line in open(sys.argv[4] if len(sys.argv) > 4 else 'build/ql/hobbit.MAP'):
        m = re.match(r'(\S+)\s+([0-9A-F]{8})\*?\s+TEXT', line)
        if m:
            funcs.append((int(m[2], 16), m[1]))
    funcs.sort()
    # static functions are not in the map: give the module too, from the
    # module sizes in link order
    mods, pos, seen, bymod = [], 0, set(), {}
    for line in open(sys.argv[4] if len(sys.argv) > 4 else 'build/ql/hobbit.MAP'):
        m = re.match(r'(\S+?)\s*:\s+TEXT=([0-9A-F]+)', line)
        if m and m[1] not in seen:
            seen.add(m[1])
            mods.append((pos, m[1]))
            pos += int(m[2], 16)
    # a run of the code with nothing to relocate, searched for in the dump
    base = None
    for start, _ in funcs:
        probe = code[start + 4:start + 28]
        if len(probe) == 24 and mem.count(probe) == 1:
            base = at + mem.find(probe) - (start + 4)
            break
    if base is None:
        sys.exit('program not found in the dump')
    total = prof['elapsed_cycles']
    sums = {}
    for e in prof['entries']:
        off = e['address'] - base
        name = 'ROM' if e['address'] < 0x10000 else '?'
        if 0 <= off < len(code):
            for start, n in funcs:
                if start > off:
                    break
                name = n
        sums[name] = sums.get(name, 0) + e['cycles']
        mod = 'ROM' if e['address'] < 0x10000 else '?'
        if 0 <= off < len(code):
            for start, n in mods:
                if start > off:
                    break
                mod = n
        bymod[mod] = bymod.get(mod, 0) + e['cycles']
    for name, c in sorted(bymod.items(), key=lambda x: -x[1])[:8]:
        print('module %5.1f%% %s' % (100.0 * c / total, name))
    print('loaded at %05X; %d cycles (%.1f s at 7.5 MHz)' % (base, total, total / 7.5e6))
    for name, c in sorted(sums.items(), key=lambda x: -x[1])[:20]:
        print('%5.1f%% %s' % (100.0 * c / total, name))


main()
