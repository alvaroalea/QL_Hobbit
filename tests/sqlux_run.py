#!/usr/bin/env python3
"""Run a disk image in sQLux, type at it and take screen shots.

  tests/sqlux_run.py OUTDIR IMAGE.img|.mdv|.win|DIR [--ram KB] [--speed S] STEP...

A directory is copied to OUTDIR/mdv1 and used as mdv1_ (no size limit); an
empty OUTDIR/mdv2 is mdv2_. Unlike an .mdv image, these can be written.

Steps: wait:SECONDS  shot:NAME  prof:start  prof:NAME  type:TEXT  key:SDLNAME  mem:NAME (RAM dump)

It drives sQLux through the socket of the sQLux MCP tool (a sQLux built
with that interface: SQLUX_MCP_DIR, default ~/src/sQLux-mcp) with its own
configuration: Minerva, --ram KB of RAM (default 128), real speed."""
import base64
import importlib.util
import os
import shutil
import sys
import time

MCP = os.environ.get('SQLUX_MCP_DIR', os.path.expanduser('~/src/sQLux-mcp'))
NAMES = {' ': 'Space', '.': 'Period', ',': 'Comma', "'": "Quote", '-': 'Minus'}


def main(argv):
    ram, speed = 128, '1.0'
    out, image = os.path.abspath(argv[0]), os.path.abspath(argv[1])
    steps = argv[2:]
    while steps and steps[0].startswith('--'):
        if steps[0] == '--ram':
            ram = int(steps[1])
        elif steps[0] == '--speed':
            speed = steps[1]
        steps = steps[2:]
    extra = os.environ.get('SQLUX_EXTRA', '')
    os.makedirs(out, exist_ok=True)
    if os.path.isdir(image):
        drive = 'mdv1'
        mdv1, mdv2 = os.path.join(out, 'mdv1'), os.path.join(out, 'mdv2')
        shutil.copytree(image, mdv1, dirs_exist_ok=True)
        os.makedirs(mdv2, exist_ok=True)
        device = ('DEVICE = mdv1,%s/,clean,qdos-like\n'
                  'DEVICE = mdv2,%s/,clean,qdos-like' % (mdv1, mdv2))
    else:
        kind = image.rsplit('.', 1)[1]
        drive = {'img': 'flp1', 'mdv': 'mdv1', 'win': 'win1'}[kind]
        disk = os.path.join(out, 'disk.' + kind)
        shutil.copy(image, disk)  # the run may write (saved games)
        device = {'img': 'DEVICE = flp1,%s,qdos-native', 'win': 'DEVICE = WIN1,%s,qdos-native',
                  'mdv': 'MDV1 = %s'}[kind] % disk
    ini = os.path.join(out, 'sqlux.ini')
    open(ini, 'w').write('''SYSROM = MIN198.rom
ROMDIR = %s/build/roms
IPC_ROM = Hermes2_20_rom
RAMTOP = %d
SPEED = %s
FAST_STARTUP = 1
SKIP_BOOT = 1
BOOT_DEVICE = %s
%s
%s
''' % (MCP, ram + 128, speed, drive, device, extra))
    os.environ.setdefault('SDL_VIDEODRIVER', 'dummy')
    os.environ.setdefault('SDL_AUDIODRIVER', 'dummy')
    spec = importlib.util.spec_from_file_location('sqlux_mcp', MCP + '/tools/sqlux-mcp.py')
    mcp = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mcp)
    log = os.open(os.path.join(out, 'sqlux.log'), os.O_WRONLY | os.O_CREAT | os.O_TRUNC)
    real = os.dup(2)
    os.dup2(log, 2)
    emu = mcp.Emulator([MCP + '/build/sqlux', '-f', ini], out)
    os.dup2(real, 2)

    def call(name, args):
        r = mcp.call_tool(emu, name, args)
        if r.get('isError'):
            raise SystemExit('%s: %s' % (name, r['content']))
        return r['content']

    def press(key, mods=()):
        call('press_key', {'key': key, 'modifiers': list(mods), 'hold_ms': 60})
        time.sleep(0.12)

    try:
        for step in steps:
            what, _, arg = step.partition(':')
            if what == 'wait':
                time.sleep(float(arg))
            elif what == 'shot':
                img = [c for c in call('capture_screen', {}) if c.get('type') == 'image'][0]
                open(os.path.join(out, arg + '.png'), 'wb').write(base64.b64decode(img['data']))
            elif what == 'type':
                for ch in arg:
                    if ch == '"':
                        press('Quote', ['shift'])
                    else:
                        press(NAMES.get(ch, ch.upper()))
                press('Return')
            elif what == 'key':
                press(arg)
            elif what == 'mem':
                import json
                r = json.loads(call('read_memory', {'address': '0x20000', 'length': 32768})[0]['text'])
                open(os.path.join(out, arg + '.scr'), 'wb').write(base64.b64decode(r['data']))
            elif what == 'dump':  # dump:ADDR (hex): 64K of memory
                import json
                r = json.loads(call('read_memory', {'address': '0x' + arg, 'length': 65536})[0]['text'])
                open(os.path.join(out, arg + '.bin'), 'wb').write(base64.b64decode(r['data']))
            elif what == 'prof':  # prof:start, then prof:NAME
                if arg == 'start':
                    call('profile_start', {})
                else:
                    r = call('profile_dump', {'top': 4096})[0]['text']
                    open(os.path.join(out, arg + '.json'), 'w').write(r)
            else:
                raise SystemExit('unknown step ' + step)
    finally:
        emu.close()


if __name__ == '__main__':
    main(sys.argv[1:])
