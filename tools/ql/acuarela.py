#!/usr/bin/env python3
"""The repainted pictures to QL mode 8: a PNG and a GIMP file with one layer
per dithering method.  tools/ql/acuarela.py IN_DIR OUT_DIR [-m METHODS]
(as used: tools/ql/acuarela.py extended/acuarela extended/gimp)

The conversion (CIELAB dithering, XCF writer) is scripts/lab_rooms.py of the
QL_SCUMM project (QL_SCUMM_DIR, default ~/src/QL_SCUMM), used from there.
Here: saturation x2 before anything, and the game's sizes: 256x256 for
00_..., 256x128 for 01_... to 23_...; other files are ignored. The PNG is
the first layer. Needs Pillow and numpy."""
import argparse
import os
import re
import sys
from pathlib import Path

from PIL import Image, ImageEnhance

sys.dont_write_bytecode = True  # leave nothing in the other project
sys.path.insert(0, os.path.join(os.environ.get('QL_SCUMM_DIR', os.path.expanduser('~/src/QL_SCUMM')), 'scripts'))
import lab_rooms  # noqa: E402

SATURATION = 2.0
METHODS = 'ATK=75,ATK=100,ATK=50,ATK=25,FLOYD,FLOYD=50,ORD=4:50,ORD=2:50,NONE'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src', type=Path)
    ap.add_argument('out', type=Path)
    ap.add_argument('-m', '--methods', default=METHODS, help='layers, top first (%(default)s)')
    args = ap.parse_args()
    methods = lab_rooms.parse_methods(args.methods)
    args.out.mkdir(parents=True, exist_ok=True)
    for f in sorted(args.src.iterdir()):
        n = re.match(r'(\d\d)_', f.name)
        if not n or int(n.group(1)) > 23:
            continue
        width, height = 256, 256 if n.group(1) == '00' else 128
        with Image.open(f) as im:
            im = ImageEnhance.Color(im.convert('RGB')).enhance(SATURATION)
        layers = lab_rooms.convert(im, 'QL8', methods, 0.6, height / im.height, width / im.width)
        assert layers[0].size == (width, height)
        dst = args.out / f.stem
        layers[0].convert('RGB').save(dst.with_suffix('.png'))
        # never overwrite a .xcf: it may have been retouched
        xcf = dst.with_suffix('.xcf')
        if xcf.exists():
            print(f.stem, '(.xcf kept)')
            continue
        lab_rooms.write_xcf(xcf, [(m[0], img) for m, img in zip(methods, layers)], True)
        print(f.stem)


if __name__ == '__main__':
    main()
