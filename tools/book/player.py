"""Juega a The Hobbit con el motor sin pantalla, orden a orden.

Necesita la variante interactiva de hobbit-clean (la compila
tools/book/build_player.sh en tmp/libro/b): tras cada orden escribe
"@@LL" (LL = localización del jugador) y espera la siguiente por stdin."""
import os, re, select, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
BIN = os.environ.get('HOBBIT_BIN', ROOT + '/tmp/libro/b/hobbit-i')
TAPE = os.environ.get('HOBBIT_TAPE', ROOT + '/reference/The Hobbit v1.2.tzx')
EMPTY = ROOT + '/tmp/libro/empty.txt'

class Game:
    def __init__(s, seed, extra=()):
        s.seed, s.cmds, s.full, s.buf = seed, [], '', b''
        open(EMPTY, 'a').close()
        s.p = subprocess.Popen([BIN, '--seed', str(seed), '--text-only', *extra, TAPE, EMPTY],
                               stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                               cwd=ROOT + '/tmp/libro')
        s.last = s._read()
    def _read(s):
        out = []
        while True:
            if not s.buf and not select.select([s.p.stdout], [], [], 20)[0]:
                s.p.kill(); raise EOFError('HANG ' + ''.join(out)[-3000:])
            while b'\n' not in s.buf:
                d = os.read(s.p.stdout.fileno(), 65536)
                if not d: break
                s.buf += d
                if len(out) > 400: s.p.kill(); raise EOFError('LOOP ' + ''.join(out)[-3000:])
            l, _, s.buf = s.buf.partition(b'\n')
            l = l.decode('latin1') + ('\n' if _ else '')
            if not l: raise EOFError(''.join(out))
            if l.startswith('@@'):
                s.loc = int(l[2:4], 16); break
            out.append(l)
        t = re.sub(r'^> ?\n', '', ''.join(out), flags=re.M).strip('\n') + '\n'
        s.full += t
        return t
    def do(s, cmd):
        s.cmds.append(cmd)
        s.p.stdin.write(cmd.encode() + b'\n'); s.p.stdin.flush()
        s.last = s._read()
        return s.last
    def close(s):
        s.p.stdin.close(); s.p.stdout.close(); s.p.wait()
