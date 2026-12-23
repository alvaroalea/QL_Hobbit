#!/usr/bin/env python3
"""Compress the raw pictures: one LZ4 block each, for src/ql/unpack_a.s.
  tools/ql/lz4pack.py RAW_DIR OUT_DIR      RAW_DIR/NN -> OUT_DIR/hobbit_pNN

Optimal parse (smallest output). The blocks follow LZ4's end rules (the
last 5 bytes are literals, no match starts in the last 12): the decoder
relies on the block ending with literals. Every file is unpacked again here
and compared."""
import sys
from pathlib import Path


def pack(data):
    n = len(data)
    longest = [(0, 0)] * n
    chain = {}
    for i in range(n - 12):
        key = data[i:i + 4]
        best, off = 0, 0
        for j in reversed(chain.get(key, ())):
            if i - j > 65535:
                break
            if best and data[j + best] != data[i + best]:
                continue
            length = 4
            while i + length < n - 5 and data[j + length] == data[i + length]:
                length += 1
            if length > best:
                best, off = length, i - j
                if i + best >= n - 5:
                    break
        longest[i] = best, off
        chain.setdefault(key, []).append(i)

    def extra(v):  # the length bytes after a nibble of 15
        return 0 if v < 15 else (v - 15) // 255 + 1

    # cost[i]: bytes for data[i:]; run[i]: literals at i before the next match
    cost, run, take = [0] * (n + 1), [0] * (n + 1), [0] * (n + 1)
    match_cost = [None] * (n + 1)
    for i in range(n, -1, -1):
        best, off = longest[i] if i < n else (0, 0)
        if best >= 4:
            lengths = set(range(4, min(best, 40) + 1)) | {best}
            match_cost[i] = min((3 + extra(l - 4) + cost[i + l], l) for l in lengths)
        # a sequence starting at i: some literals, then a match or the end
        choice = None
        if match_cost[i]:
            choice = match_cost[i][0], 0, match_cost[i][1]
        if i < n:
            # one more literal in front of the sequence at i + 1
            v = cost[i + 1] + 1 + extra(run[i + 1] + 1) - extra(run[i + 1])
            if choice is None or v < choice[0]:
                choice = v, run[i + 1] + 1, take[i + 1]
        else:
            choice = 1, 0, 0
        cost[i], run[i], take[i] = choice

    out = bytearray()

    def lengths_of(v):
        if v >= 15:
            v -= 15
            while v >= 255:
                out.append(255)
                v -= 255
            out.append(v)

    i = 0
    while True:
        lit, length = run[i], take[i]
        out.append(min(lit, 15) << 4 | (min(length - 4, 15) if length else 0))
        lengths_of(lit)
        out += data[i:i + lit]
        i += lit
        if not length:
            return bytes(out)
        off = longest[i][1]
        out += bytes((off & 255, off >> 8))
        lengths_of(length - 4)
        i += length


def unpack(block, size):
    out, i = bytearray(), 0

    def more(v):
        nonlocal i
        if v == 15:
            while True:
                v += block[i]
                i += 1
                if block[i - 1] != 255:
                    break
        return v

    while True:
        token = block[i]
        i += 1
        n = more(token >> 4)
        out += block[i:i + n]
        i += n
        if len(out) >= size:
            assert len(out) == size and i == len(block)
            return bytes(out)
        off = block[i] | block[i + 1] << 8
        i += 2
        assert 0 < off <= len(out)
        for _ in range(more(token & 15) + 4):
            out.append(out[-off])


def main(src, dst):
    dst = Path(dst)
    dst.mkdir(parents=True, exist_ok=True)
    raw_total = packed_total = 0
    for f in sorted(Path(src).iterdir()):
        data = f.read_bytes()
        block = pack(data)
        assert unpack(block, len(data)) == data
        (dst / ('hobbit_p' + f.name)).write_bytes(block)
        raw_total += len(data)
        packed_total += len(block)
        print('%s %6d -> %6d' % (f.name, len(data), len(block)))
    print('total %d -> %d (%d%%)' % (raw_total, packed_total, 100 * packed_total // raw_total))


if __name__ == '__main__':
    main(*sys.argv[1:])
