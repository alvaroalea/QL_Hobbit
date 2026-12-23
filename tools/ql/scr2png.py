#!/usr/bin/env python3
"""A QL mode 8 screen (32 KB) as a PNG, 2x.  scr2png.py IN.scr OUT.png"""
import struct, sys, zlib

PALETTE = [(0, 0, 0), (0, 0, 255), (255, 0, 0), (255, 0, 255),
           (0, 255, 0), (0, 255, 255), (255, 255, 0), (255, 255, 255)]


def pixels(scr):
    for y in range(256):
        row = []
        for x in range(0, 128, 2):
            g, rb = scr[y * 128 + x], scr[y * 128 + x + 1]
            for k in range(4):
                s = 2 * (3 - k)
                row.append((g >> (s + 1) & 1) << 2 | (rb >> (s + 1) & 1) << 1 | (rb >> s & 1))
        yield row


def png(path, scr, scale=2):
    raw = bytearray()
    for row in pixels(scr):
        line = b''.join(bytes(PALETTE[c]) * scale for c in row)
        for _ in range(scale):
            raw += b'\0' + line

    def chunk(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d))
    size = 256 * scale
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', size, size, 8, 2, 0, 0, 0)) +
                           chunk(b'IDAT', zlib.compress(bytes(raw))) + chunk(b'IEND', b''))


if __name__ == '__main__':
    png(sys.argv[2], open(sys.argv[1], 'rb').read())
