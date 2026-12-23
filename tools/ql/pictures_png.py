#!/usr/bin/env python3
"""Every picture of the game as a PNG, plus the loading screen and a sheet
with all of them.  tools/ql/pictures_png.py TZX OUTDIR

Run tests/pictures.sh and `make images` first: it uses their outputs."""
import os
import struct
import sys
import zlib

import layout
import scr2png

W, H, SCALE = 256, 128, 2


def write_png(path, width, height, rows):
    def chunk(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d))
    raw = b''.join(b'\0' + r for r in rows)
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' +
                           chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 2, 0, 0, 0)) +
                           chunk(b'IDAT', zlib.compress(raw)) + chunk(b'IEND', b''))


def rows_of(pic):
    for y in range(H):
        row = b''.join(bytes(scr2png.PALETTE[c]) * SCALE for c in pic[y * W:(y + 1) * W])
        for _ in range(SCALE):
            yield row


def location_name(m, loc):
    at = (m[0xB9E0 + 2 * loc] | m[0xB9E0 + 2 * loc + 1] << 8) + 2
    words = []
    for i in range(0, 6, 2):
        n = (m[at + i + 1] & 0x0F) << 8 | m[at + i]
        if n:
            p, word = 0x6000 + n, ''
            while True:
                word += chr((m[p] & 0x1F) + 0x60)
                if m[p] & 0x80:
                    break
                p += 1
            words.append(word)
    return '_'.join(words[1:] + words[:1])  # the noun goes last


def main(tzx, out):
    m = layout.memory(tzx)
    pics = open(os.path.join(layout.ROOT, 'tmp/pc/pictures/ref.bin'), 'rb').read()
    os.makedirs(out, exist_ok=True)
    table = []
    at = 0xCC00
    while m[at] != 0xFF:
        table.append((m[at], m[at + 1] | m[at + 2] << 8, ''))
        at += 3
    table.append((5, 0xE142, '_dia'))
    names = []
    for i, (loc, data, extra) in enumerate(table):
        name = '%02d_loc%02d_%04X_%s%s.png' % (i + 1, loc, data, location_name(m, loc), extra)
        write_png(os.path.join(out, name), W * SCALE, H * SCALE, rows_of(pics[i * W * H:(i + 1) * W * H]))
        names.append(name)
        print(name)
    # the sheet: four across, in the same order, at half that size
    across, gap = 4, 4
    down = (len(table) + across - 1) // across
    sw, sh = across * (W + gap) + gap, down * (H + gap) + gap
    sheet = bytearray([128]) * (sw * sh * 3)
    for i in range(len(table)):
        x0, y0 = gap + i % across * (W + gap), gap + i // across * (H + gap)
        for y in range(H):
            row = b''.join(bytes(scr2png.PALETTE[c]) for c in pics[i * W * H + y * W:i * W * H + (y + 1) * W])
            o = ((y0 + y) * sw + x0) * 3
            sheet[o:o + W * 3] = row
    write_png(os.path.join(out, 'hoja.png'), sw, sh, (bytes(sheet[y * sw * 3:(y + 1) * sw * 3]) for y in range(sh)))
    scr = os.path.join(layout.ROOT, 'build/ql/hobbit_scr')
    scr2png.png(os.path.join(out, '00_pantalla_de_carga.png'), open(scr, 'rb').read())


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
