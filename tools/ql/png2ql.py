#!/usr/bin/env python3
"""The PNGs of extended/gimp as raw QL mode 8 screen data.
  tools/ql/png2ql.py IN_DIR OUT_DIR

00_... (256x256) gives OUT_DIR/00 of 32768 bytes; 01_... to 23_... (256x128)
give OUT_DIR/01 .. 23 of 16384 bytes, the top half of the screen. 128 bytes
a line; each pair of bytes holds 4 pixels, the leftmost in the high bits:
  even byte: G F G F G F G F   (green; F, flash, is left 0)
  odd byte:  R B R B R B R B   (red, blue)
Colours must be the QL's eight. Needs Pillow."""
import re
import sys
from pathlib import Path

from PIL import Image


def pack(path, height):
    with Image.open(path) as im:
        im = im.convert('RGB')
    if im.size != (256, height):
        raise SystemExit('%s: %dx%d, wanted 256x%d' % (path, *im.size, height))
    px = im.load()
    out = bytearray()
    for y in range(height):
        for x in range(0, 256, 4):
            green = redblue = 0
            for k in range(4):
                p = px[x + k, y]
                if any(v not in (0, 255) for v in p):
                    raise SystemExit('%s: (%d,%d) is %s, not a QL colour' % (path, x + k, y, p))
                r, g, b = (v & 1 for v in p)
                green = green << 2 | g << 1
                redblue = redblue << 2 | r << 1 | b
            out += bytes((green, redblue))
    return bytes(out)


def main(src, dst):
    dst = Path(dst)
    dst.mkdir(parents=True, exist_ok=True)
    found = {}
    for f in sorted(Path(src).glob('*.png')):
        n = re.match(r'(\d\d)_', f.name)
        if n and int(n.group(1)) <= 23:
            found[n.group(1)] = f
    missing = ['%02d' % i for i in range(24) if '%02d' % i not in found]
    if missing:
        raise SystemExit('%s: no picture %s' % (src, ' '.join(missing)))
    for n, f in found.items():
        (dst / n).write_bytes(pack(f, 256 if n == '00' else 128))


if __name__ == '__main__':
    main(*sys.argv[1:])
