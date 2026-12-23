#!/usr/bin/env python3
"""Test cases for the decompressor: 1200 made up (fixed seed) and the 24
pictures. tests/unpack_cases.py OUTFILE: records of
[raw length u32][block length u32][raw][block], big-endian."""
import random
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools/ql'))
import lz4pack  # noqa: E402


def made_up(rng, n):
    """Data with runs of literals and copies of every length and distance."""
    out = bytearray()
    while len(out) < n:
        kind = rng.random()
        if kind < 0.35 or not out:
            out += bytes(rng.randrange(256) for _ in range(rng.choice((1, 3, 14, 15, 16, 17, 33, 270, 300))))
        else:
            off = min(len(out), rng.choice((1, 2, 3, 4, 7, 128, 255, 256, 257, 700)))
            for _ in range(rng.choice((4, 5, 15, 16, 18, 19, 20, 21, 35, 36, 274, 600))):
                out.append(out[-off])
    return bytes(out[:n])


def main(out):
    rng = random.Random(1)
    cases = [made_up(rng, n) for n in range(1, 41)]
    cases += [bytes(n) for n in (16, 17, 31, 32, 33, 4096)]
    cases += [made_up(rng, rng.choice((rng.randrange(1, 80), rng.randrange(80, 700)))) for _ in range(1150)]
    cases += [made_up(rng, 32768), bytes(32768), bytes(rng.randrange(256) for _ in range(16384))]
    records = [(c, lz4pack.pack(c)) for c in cases]
    records += [((ROOT / 'build/ql/raw' / ('%02d' % i)).read_bytes(),
                 (ROOT / 'build/ql/packed' / ('hobbit_p%02d' % i)).read_bytes()) for i in range(24)]
    for raw, block in records:
        assert lz4pack.unpack(block, len(raw)) == raw
    Path(out).write_bytes(b''.join(struct.pack('>II', len(r), len(b)) + r + b for r, b in records))
    print(len(records), 'cases')


if __name__ == '__main__':
    main(sys.argv[1])
