"""La ruta del libro, jugada por un autómata que sigue sus mismas instrucciones
(incluidos los «repite hasta que…» y los consejos). Uso:
  walk.py s A B      juega las semillas A..B-1 y cuenta las victorias
  walk.py t SEMILLA  imprime la transcripción de una partida
  HOBBIT_ARGS="--original-bugs" pasa opciones al motor."""
import os, re, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from player import Game
class Fail(Exception): pass
def c(o): return re.sub(r'\s+', ' ', o).strip()
class Bot(Game):
    def __init__(s, seed):
        super().__init__(seed, os.environ.get('HOBBIT_ARGS', '').split())
        s.log, s.part = [('', s.last)], ''; s.notes = collections.Counter(); s.won = False
    def do(s, cmd):
        try: o = super().do(cmd)
        except EOFError as e: o = str(e); s.last = o; s.log.append((cmd, o)); s.eof = 1; s.check(cmd, o); raise Fail('eof ' + c(o)[-200:])
        s.log.append((cmd, o)); s.check(cmd, o); return o
    def check(s, cmd, o):
        if 'HERO of' in o: s.won = True; raise StopIteration
        if 'MASTERED' in o and cmd != 'SCORE': raise Fail(f'DEAD at {cmd}: ' + c(o)[-260:])
    def u(s, cmd, rx, n=30):
        for i in range(n):
            if re.search(rx, s.do(cmd)): return s.last
        raise Fail(f'{cmd} !~ {rx}: ' + c(s.last)[-200:])
    def go(s, d, loc, n=1):
        for i in range(n):
            s.do(d)
            if s.loc == loc: return
        raise Fail(f'{d} -> {s.loc:x} not {loc:x}: ' + c(s.last)[-200:])
    def has(s, x): return x in s.do('INVENTORY').split('carrying', 1)[-1].split('\ngandalf')[0]

def keepmap(g):
    """Si Gandalf te quita el mapa, espera a su lado hasta que lo devuelva."""
    for i in range(12):
        if g.has('map'): return True
        o = g.do('LOOK')
        if re.search('^a curious map', o, re.M) and not re.search('gandalf is carrying', o): g.do('TAKE MAP'); continue
        if 'gandalf' not in o: return False
        g.do('WAIT')
    return False

def shire(g):
    g.u('OPEN DOOR', '.'); g.go('EAST', 4, 4)
    keepmap(g)
    g.go('EAST', 5); g.go('NORTH', 6)
    g.u('WAIT', 'day dawns', 60)
    g.go('SOUTH', 5); g.u('TAKE LARGE KEY', 'you take', 4)
    keepmap(g)
    g.go('NORTH', 6)
    for i in range(6):
        g.do('UNLOCK DOOR'); g.do('OPEN DOOR'); g.do('NORTH')
        if g.loc == 7: break
    g.do('TAKE SWORD'); g.do('TAKE ROPE')
    for i in range(6):
        if g.do('SOUTH') and g.loc == 6: break
        g.do('OPEN DOOR')
    g.go('SOUTH', 5); keepmap(g); g.go('SE', 9)
    keepmap(g)
    for i in range(12):
        if re.search(r'elrond\s+says "\s*go', g.do('SAY TO ELROND "READ MAP"')): break
        if 'elrond examines' not in g.last and i % 3 == 2: keepmap(g)
    else: g.notes['nomap'] += 1

def mountains(g):
    g.go('EAST', 0xa); g.go('EAST', 0xb); g.do('NORTH')
    if g.loc != 0xd: 
        for i in range(60):
            g.do('WAIT')
            if g.loc == 0xd: break
        else: raise Fail('no capture')

def dungeon_out(g):
    for i in range(80):
        o = g.do('LOOK' if i == 0 else 'WAIT')
        if g.loc != 0xd: return
        if re.search('thorin (appears|enters)|^thorin', o, re.M): break
    else: raise Fail('thorin never comes')
    g.do('SAY TO THORIN "OPEN WINDOW"')
    for i in range(30):
        o = g.do('SAY TO THORIN "CARRY ME"')
        if re.search(r'carr\S*ies you', o) or 'cannot carry' in o: break
        if 'do not see' in o: g.do('WAIT')
    else: raise Fail('not carried ' + c(g.last))
    for i in range(30):
        g.do('SAY TO THORIN "WEST"')
        if g.loc != 0xd or 'captures you' in g.last: return
        if i % 4 == 3: g.do('SAY TO THORIN "OPEN WINDOW"')
    raise Fail('west ' + c(g.last))

def digkey(g):
    g.u('DIG SAND', 'trap door', 4)
    g.u('BREAK TRAP DOOR', 'broken', 60)

TO_RING = ['SW', 'DOWN', 'NORTH', 'SE', 'EAST', 'TAKE RING', 'WEAR RING']
RING_OUT = ['NORTH', 'SE', 'WEST', 'WEAR RING', 'NORTH', 'DOWN', 'SOUTH', 'WEAR RING', 'WEST', 'EAST', 'UP']
CELL_OUT = ['SW', 'DOWN', 'WEAR RING', 'WEST', 'EAST', 'UP']
def caves(g):
    have = False
    for t in range(40):
        if g.loc == 0xd: g.notes['goblin'] += 1; dungeon_out(g)
        if g.loc == 0xd: continue
        r = CELL_OUT if have else TO_RING + RING_OUT
        for x in r:
            l0 = g.loc; o = g.do(x)
            if g.loc in (0xd, 0x14): break
            if x == 'TAKE RING':
                have = 'you take' in o or g.has('ring')
                if g.loc == 0xd: break
                if not have:
                    for k in range(12):   # Gollum lo tiene: mátalo
                        g.do('KILL GOLLUM WITH SWORD')
                        if 'ring' in g.do('TAKE RING') and 'you take' in g.last: have = True; break
                        if g.loc == 0xd: break
                    if not have and g.loc != 0xd: raise Fail('gollum keeps ring')
                    if g.loc == 0xd: break
            elif x != 'WEAR RING' and g.loc == l0:
                if x == 'UP':
                    for k in range(6):
                        g.do('OPEN DOOR'); g.do('UP')
                        if g.loc != l0: break
                    if g.loc in (0xd, 0x14): break
                raise Fail('stuck ' + x + ' ' + c(g.last))
        if g.loc == 0x14: return
    raise Fail('40 captures')

def mirkwood(g):
    while g.loc not in (0x1e, 0x1f):
        if g.loc == 0xd: g.notes['back'] += 1; caves(g)
        elif g.loc != 0x14: raise Fail(f'mirkwood: lost at {g.loc:x}')
        mirkwood1(g)

def mirkwood1(g):
    try:
        g.go('EAST', 0x15); g.go('EAST', 0x16)
        for x in ['OPEN CURTAIN', 'OPEN CUPBOARD', 'TAKE FOOD', 'EAT FOOD']: g.do(x)
        g.go('NORTH', 0x31); g.go('EAST', 0x18); g.go('EAST', 0x19); g.go('EAST', 0x42)
        g.do('LOOK ACROSS RIVER')
        g.u('THROW ROPE ACROSS RIVER', r'in the boat\.(?!\s*but)', 40)
        g.u('PULL ROPE', 'glides', 1); g.go('CLIMB INTO BOAT', 0x43); g.do('CLIMB OUT')
        g.go('EAST', 0x32); g.u('BREAK WEB', 'broken', 40); g.go('NE', 0x1a)
        g.u('BREAK WEB', 'broken', 40); g.go('NORTH', 0x1c)
        for i in range(12):
            g.do('WEAR RING'); g.do('EXAMINE DOOR')
            for k in range(6):
                if 'door opens' in g.do('WAIT'): g.do('NE'); break
            if g.loc != 0x1c: break
        else: raise Fail('magic door')
    except Fail:
        if g.loc == 0x1f and 'DEAD' not in str(sys.exc_info()[1]): g.notes['elf'] += 1; return
        if g.loc == 0xd: return
        raise

def warg(g):
    """Un huargo vivo delante: mátalo antes de que te mate."""
    for i in range(6):
        if not re.search('vicious warg (enters|appears|runs|attacks)|^the vicious warg\\.', g.last, re.M): return
        if 'captures the vicious warg' in g.last: return
        g.do('KILL WARG WITH SWORD'); g.notes['warg'] += 1
        if 'dead' in g.last or 'cleave' in g.last: return
        if 'do not see' in g.last: return

def halls(g):
    """Grandes salones -> (mazmorra) -> bodega -> barril -> Lago Largo."""
    warg(g)
    if g.loc == 0x1e:
        for i in range(25):
            if g.loc == 0x1e: warg(g)
            g.do('WEAR RING' if i % 4 == 0 else 'WAIT')
            if 'opens the red door' in g.last: g.do('EAST')
            if g.loc == 0x1f: break
        else:
            g.notes['no_red_door'] += 1; g.do('WEAR RING'); g.go('SOUTH', 0x20)
    t = 0
    while t < 250:
        t += 1
        if g.loc == 0x1f:
            if 'unlocks the red door' not in g.last: warg(g)
            g.do('WAIT')
            if 'unlocks the red door' in g.last:
                g.do('WEAR RING'); g.do('SW')
                if g.loc == 0x1f: g.do('SW')
        elif g.loc == 0x20:
            if 'throws the barrel' in g.last:
                g.do('JUMP ONTO BARREL')
            elif t > 60 and 'butler' not in g.do('LOOK'):
                g.notes['own_barrel'] += 1
                g.do('OPEN TRAP DOOR'); g.do('TAKE BARREL'); g.do('THROW BARREL THROUGH TRAP DOOR'); g.do('JUMP ONTO BARREL')
            else: g.do('WEAR RING' if t % 3 == 0 else 'WAIT')
        elif g.loc == 0x22: return
        elif g.loc == 0x1e: g.do('WEAR RING'); g.do('SOUTH')
        else: raise Fail(f'halls: lost at {g.loc:x}')
    raise Fail('halls: 250 turns, ' + hex(g.loc))

def bard(g):
    g.go('EAST', 0x23)
    if 'bard' not in g.do('LOOK'): raise Fail('no bard ' + c(g.last))
    for d, l in [('WEST', 0x22), ('NORTH', 0x24), ('UP', 0x25), ('NORTH', 0x26)]:
        g.u(f'SAY TO BARD "{d}"', 'bard goes|do not see', 40)
        g.go(d, l)

def dragon(g):
    g.go('NORTH', 0x27); g.go('NORTH', 0x29)
    for i in range(20):
        o = g.last
        if 'dragon' in o:
            if re.search('dragon is dead', g.do('SAY TO BARD "SHOOT DRAGON"')): break
        else: g.do('WAIT' if i else 'LOOK')
    else: raise Fail('dragon alive ' + c(g.last))
    g.u('TAKE TREASURE', 'you take', 3)
    g.go('EAST', 0x2b); g.go('EAST', 0x29)

def home(g):
    def leg(route):
        for d, l in route:
            g.do(d)
            if g.loc == 0x1f: raise Fail('elf on return ' + d)
            if g.loc != l: raise Fail(f'home {d} {g.loc:x}: ' + c(g.last)[-200:])
    V = os.environ.get('VAR', 'd')
    leg([('SOUTH', 0x27), ('SOUTH', 0x26), ('SOUTH', 0x25), ('DOWN', 0x24), ('SOUTH', 0x22)])
    if V in 'dn':
        if V == 'd': g.do('WEAR RING')
        leg([('SOUTH', 0x2d), ('SOUTH', 8)])
        if V == 'd': g.do('WEAR RING')
        leg([('WEST', 3), ('WEST', 2)])
        eyes = g.last.count('staring')
        for k in range(8):
            if eyes >= 3: break
            g.do('TAKE OFF RING' if V == 'd' and k == 1 else 'WAIT'); eyes += g.last.count('staring')
        leg([('WEST', 0x2e)])
    else: leg({'a': [('WEAR RING', 0x22), ('SOUTH', 0x2d), ('SOUTH', 8), ('WEAR RING', 8), ('WEST', 3), ('WEST', 2), ('WAIT', 2), ('WAIT', 2), ('WEST', 0x2e)],
         'b': [('SOUTH', 0x2d), ('SOUTH', 8), ('WEAR RING', 8), ('WEST', 3), ('WEST', 2), ('WAIT', 2), ('WAIT', 2), ('WEST', 0x2e)],
         'c': [('WEAR RING', 0x22), ('SOUTH', 0x2d), ('SOUTH', 8), ('WEST', 3), ('WEST', 2), ('WAIT', 2), ('WAIT', 2), ('WEST', 0x2e)]}[V])
    leg([('NORTH', 0x18), ('WEST', 0x16), ('NORTH', 0x31), ('SW', 0xa), ('WEST', 9), ('WEST', 5), ('SW', 4)])
    g.do('SCORE')
    for i in range(6):
        g.do('OPEN DOOR'); g.do('WEST')
        if g.loc == 1: break
    g.do('OPEN CHEST')
    for i in range(3): g.do('PUT TREASURE IN CHEST')
    raise Fail('not won ' + c(g.last))

PARTS = [shire, mountains, caves, mirkwood, halls, bard, dragon, home]
def play(seed, parts=PARTS):
    g = Bot(seed); why = ''
    try:
        for p in parts: g.part = p.__name__; p(g)
    except StopIteration: pass
    except Fail as e: why = str(e)
    try: g.close()
    except Exception: pass
    return g, why
if __name__ == '__main__':
    if sys.argv[1] == 's':
        from concurrent.futures import ThreadPoolExecutor
        a, b = int(sys.argv[2]), int(sys.argv[3]); won = 0; parts = collections.Counter()
        with ThreadPoolExecutor(os.cpu_count()) as ex:
            for s, (g, why) in zip(range(a, b), ex.map(play, range(a, b))):
                won += g.won; parts[g.part if not g.won else 'WON'] += 1
                print(s, 'WON' if g.won else 'lost ' + g.part, len(g.cmds), dict(g.notes), why[:300], flush=True)
        print(won, '/', b - a, dict(parts))
    else:
        g, why = play(int(sys.argv[2]))
        for k, o in g.log: print('>', k, '|', c(o.replace(k, '', 1)))
        print(why)
