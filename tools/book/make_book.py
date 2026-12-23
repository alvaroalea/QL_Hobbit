#!/usr/bin/python3
# -*- coding: utf-8 -*-
"""Genera los dos PDF del libro (A4) con ImageMagick y Chrome sin ventana.
  make_book.py [es] [en]   ->  extended/libro/*.pdf
Entradas: extended/acuarela, extended/gimp (PNG). Intermedios: tmp/libro/book."""
import html, os, subprocess, sys, glob
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
from content import *
W = ROOT + '/tmp/libro/book'; OUT = ROOT + '/extended/libro'
ACU, GIMP = ROOT + '/extended/acuarela/', ROOT + '/extended/gimp/'
PAPER = '#fcfaf4'; NIGHT = '#0d121c'; SKY = '#0c1220'
STATS = {'es': '', 'en': ''}
if os.path.exists(HERE + '/stats.py'): from stats import STATS
def sh(*a): subprocess.run([str(x) for x in a], check=True)
def src(n): return glob.glob(ACU + n + '_*.jpeg')[0]
def new(o, *deps): return not os.path.exists(o) or os.path.getmtime(o) < max(map(os.path.getmtime, deps))
SHARP = ['-filter', 'Lanczos']
# recorte previo x,y,w,h de las láminas D (sin los bordes de papel)
DCROP = {'08': (14, 12, 1316, 732), '11': (62, 66, 1220, 622), '16': (14, 12, 1316, 732), '20': (14, 12, 1316, 732)}

def halves(s):  # rehace solo si cambia la lámina; borra tmp/libro/book para forzar
    n, l = s['img'], s['layout']; f = src(n); o = f'{W}/{n}_{l}'
    if not new(o + '_r.jpg', f): return
    a = ['magick', f]
    if l == 'A':
        # papel de la acuarela -> papel del libro (multiplicar)
        a += ['-level', '0,95%', *SHARP, '-resize', '2688x1512!', '-unsharp', '0x1.2+0.7+0.01', '(', '-size', '2688x1512', 'xc:' + PAPER, ')', '-compose', 'multiply', '-composite']
        w, h = 2688, 1512
    elif l == 'F':
        a += ['-crop', '1058x748+%d+4' % {'19': 170}.get(n, 143), '+repage', *SHARP, '-resize', '2540x1796!', '-unsharp', '0x1.4+0.8+0.01']
        w, h = 2540, 1796
    else:
        x, y, cw, ch = DCROP[n]; w = 2688; h = round(w * ch / cw)
        a += ['-crop', f'{cw}x{ch}+{x}+{y}', '+repage', *SHARP, '-resize', f'{w}x{h}!', '-unsharp', '0x1.2+0.7+0.01']
    sh(*a, '-quality', '97', o + '_full.png')
    for side, x in (('l', 0), ('r', w // 2)):
        sh('magick', o + '_full.png', '-crop', f'{w//2}x{h}+{x}+0', '+repage', '-quality', '90', f'{o}_{side}.jpg')

def assets():
    os.makedirs(W, exist_ok=True); os.makedirs(OUT, exist_ok=True)
    for s in S:
        halves(s); n = s['img']
        q = f'{W}/{n}_ql.png'
        g = glob.glob(GIMP + n + '_*.png')[0]
        if new(q, g): sh('magick', g, '-filter', 'point', '-resize', '400%', q)
        m = f'{W}/{n}_m.jpg'
        if new(m, src(n)): sh('magick', src(n), '-gravity', MED.get(n, 'center'), '-crop', '640x640+0+0', '+repage', '-resize', '420x420', '-quality', '88', m)
    c = W + '/cover.jpg'; f = ACU + '00_pantalla_de_carga.jpeg'
    if new(c, f):
        # quita «v1.2» y el papel de alrededor; el cielo se prolonga hacia arriba y hacia abajo
        sh('magick', f, '(', '+clone', '-crop', '80x44+170+40', '+repage', '-alpha', 'set', '-virtual-pixel', 'transparent', '-channel', 'A', '-blur', '0x4', '-level', '50%,100%', '+channel', ')', '-geometry', '+40+38', '-composite',
           '-crop', '1078x836+38+26', '+repage', *SHARP, '-resize', '2156x', '-unsharp', '0x1.2+0.7+0.01', '-geometry', '+0+0', '(', '-size', '2156x1672', 'xc:' + SKY, ')', '+swap', '(', '-size', '2156x90', 'gradient:black-white', '-size', '2156x1582', 'xc:white', '-append', ')', '-composite', '-quality', '92', c)
    h = W + '/hoja.jpg'
    if new(h, ACU + 'hoja.jpeg'): sh('magick', ACU + 'hoja.jpeg', '-quality', '93', h)
    z = W + '/00_ql.png'
    if new(z, GIMP + '00_pantalla_de_carga.png'): sh('magick', GIMP + '00_pantalla_de_carga.png', '-filter', 'point', '-resize', '1024x768!', z)
    k = W + '/chest.jpg'
    if new(k, src('01')): sh('magick', src('01'), '-crop', '540x764+170+0', '+repage', *SHARP, '-resize', '1620x', '-unsharp', '0x1.6+0.8+0.01', '-quality', '92', k)
MED = {'01': 'center', '03': 'center', '04': 'center', '08': 'center', '22': 'center', '07': 'west', '21': 'east', '16': 'east', '20': 'east', '15': 'east', '19': 'center'}

# iconos oficiales de Creative Commons (mirrors.creativecommons.org/presskit/icons)
CC = '<span class="cc">' + ''.join(f'<img src="cc_{i}.svg">' for i in ('cc', 'by', 'nc', 'nd')) + '</span>'

def cmd(c, cls=''):
    c = html.escape(c, quote=False).replace(' · ', '<i>·</i>')
    return f'<code class="{cls}">{c}</code>'
LEAF = '<svg class="leaf" viewBox="0 0 24 24"><path d="M3 21C4 10 10 4 21 3c0 11-6 17-15 16M3 21C7 15 11 11 16 8" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"/></svg>'

def stars():
    import random
    r = random.Random(82); o = '<svg class="stars" viewBox="0 0 210 297">'
    for i in range(95):
        y = r.uniform(3, 76) if i < 68 else r.uniform(243, 292)
        o += f'<circle cx="{r.uniform(3,207):.1f}" cy="{y:.1f}" r="{r.choice([.16,.2,.26,.36]):.2f}" fill="#f4ead0" opacity="{r.uniform(.35,.95):.2f}"/>'
    return o + '</svg>'

class Book:
    def __init__(s, lang): s.l = lang; s.u = UI[lang]; s.p = []
    def t(s, es, en): return es if s.l == 'es' else en
    def page(s, body, cls='', style='', folio=True):
        n = len(s.p) + 1; side = 'recto' if n % 2 else 'verso'
        f = f'<div class="folio">{n}</div>' if folio else ''
        s.p.append(f'<section class="page {side} {cls}" style="{style}">{body}{f}</section>')
    def steps(s, sc):
        o = []
        for c, es, en in sc['steps']:
            d = s.t(es, en)
            if c == SAVE: o.append(f'<li class="save">{cmd("SAVE")}<span>{LEAF}{d or s.u["save"] + "."}</span></li>')
            else: o.append(f'<li>{cmd(c)}<span>{d}</span></li>')
        return '<ol class="steps">' + ''.join(o) + '</ol>'
    def head(s, i, sc):
        return f'<header><span class="num">{i}</span><h2>{s.t(sc["es"], sc["en"])[0]}</h2></header>'
    def scr(s, sc): return f'<p class="onscreen"><b>{s.u["screen"]}</b> <span class="scr">{sc["screen"]}</span></p>'
    def scene(s, i, sc):
        n, l = sc['img'], sc['layout']; ac = f'--ac:{sc["accent"]}'; txt = s.t(sc['es'], sc['en'])[1]
        im = lambda side: f'<img class="art" src="{n}_{l}_{side}.jpg">'
        if l == 'A':
            s.page(im('l') + f'<div class="band">{s.head(i, sc)}<p class="body">{txt}</p></div>', 'A', ac)
            s.page(im('r') + f'<div class="band">{s.scr(sc)}{s.steps(sc)}</div>', 'A', ac)
            return
        cap = f'<div class="cap"><span class="num">{i}</span>{s.t(sc["es"], sc["en"])[0]}</div>'
        s.page(im('l') + (cap if l == 'D' else ''), l, ac, folio=False); s.page(im('r'), l, ac, folio=False)
        s.page(f'{s.head(i, sc)}{s.scr(sc)}<div class="body long">{"".join("<p>%s</p>" % x for x in txt.split("<br><br>"))}</div>'
               f'<figure class="ql"><img src="{n}_ql.png"><figcaption>{s.u["ql"]}</figcaption></figure>', 'T', ac)
        tip = f'<aside><b>{s.u["tip"]}</b>{s.t(*sc["tip"])}</aside>' if sc['tip'] else ''
        k = 'dense' if len(sc['steps']) > 12 else ''
        s.page(f'<div class="col {k}"><h3>{s.u["steps"]}</h3>{s.steps(sc)}</div>{tip}', 'T', ac)
    def map(s):
        # 23 paradas en un camino que serpentea por las dos páginas (mm sobre 420x297)
        P = [(26,252),(58,232),(92,250),(70,196),(32,184),(30,138),(68,122),(106,140),(140,120),(152,164),(186,184),(150,216),(184,246),
             (238,250),(276,234),(314,250),(352,232),(388,206),(352,180),(388,150),(352,116),(312,140),(268,120)]
        P = [(x, round((y - 116) * 1.16 + 98)) for x, y in P]
        d = f'M{P[0][0]} {P[0][1]}'
        for k in range(len(P) - 1):
            p0, p1, p2, p3 = P[max(k-1, 0)], P[k], P[k+1], P[min(k+2, len(P)-1)]
            d += ' C%.1f %.1f %.1f %.1f %d %d' % (p1[0]+(p2[0]-p0[0])/6, p1[1]+(p2[1]-p0[1])/6, p2[0]-(p3[0]-p1[0])/6, p2[1]-(p3[1]-p1[1])/6, *p2)
        back = 'M268 103 C230 58 120 50 60 74 S5 160 13 238'
        def svg(off):
            o = f'<svg class="map" viewBox="{off} 0 210 297">'
            o += f'<path d="{back}" class="back"/><path d="{d}" class="road"/>'
            for i, ((x, y), sc) in enumerate(zip(P, S), 1):
                if not off - 25 < x < off + 235: continue
                o += (f'<clipPath id="c{off}_{i}"><circle cx="{x}" cy="{y}" r="12.5"/></clipPath><circle cx="{x}" cy="{y}" r="14" fill="{PAPER}"/>'
                      f'<image href="{sc["img"]}_m.jpg" x="{x-12.5}" y="{y-12.5}" width="25" height="25" clip-path="url(#c{off}_{i})"/>'
                      f'<circle cx="{x}" cy="{y}" r="12.5" class="ring"/><circle cx="{x-9.5}" cy="{y-9.5}" r="4.1" fill="#8f2a1c"/><text x="{x-9.5}" y="{y-8}" class="mn">{i}</text>')
                name = s.t(sc['es'], sc['en'])[0]; w = name.split(); 
                if len(name) > 17:
                    b = min(range(1, len(w)), key=lambda k: abs(len(' '.join(w[:k])) - len(' '.join(w[k:])))); L = [' '.join(w[:b]), ' '.join(w[b:])]
                else: L = [name]
                for j, q in enumerate(L): o += f'<text x="{x}" y="{y+17.2+j*4.1}" class="ml">{q}</text>'
            if off == 0: o += f'<text x="118" y="51" class="bk" transform="rotate(-3 118 51)">{s.t("el regreso, con el tesoro", "the way back, with the treasure")}</text>'
            return o + '</svg>'
        s.page(svg(0) + f'<div class="maphead"><h2>{s.t("El viaje", "The journey")}</h2><p>{s.t("Veintitrés paradas, en el orden en que las encontrarás. No es un mapa a escala, sino un hilo del que tirar.", "Twenty-three stops, in the order you will meet them. It is not a map to scale, but a thread to pull on.")}</p></div>', 'M')
        s.page(svg(210), 'M')
    def build(s):
        l, u = s.l, s.u; blank = lambda: s.page('', 'blank', folio=False)
        s.page(f'<img class="cv" src="cover.jpg">{stars()}<div class="pre">{u["pre"]}</div><div class="sub">{u["sub"]}</div>', 'cover', folio=False)
        blank()
        c = COPY[l]
        s.page(f'<div class="tp"><div class="t1">{u["pre"]}</div><div class="t2">The Hobbit</div><div class="t3">{u["sub"]}</div></div>'
               f'<div class="imprint"><table>{"".join(f"<tr><td>{a}</td><td>{b.replace(chr(37)+'CC'+chr(37), CC)}</td></tr>" for a, b in c["rows"])}</table><p>{c["c"]}{c["rights"]}</p><p>{c["disc"]}</p></div>', 'title', folio=False)
        blank()
        h, ps = INTRO[l]
        s.page(f'<div class="prose"><h1>{h}</h1>{"".join(f"<p>{x}</p>" for x in ps)}</div>', 'P')
        h, lead, rows = HOWTO[l]
        s.page(f'<div class="prose"><h1>{h}</h1><p class="lead">{lead}</p><dl>{"".join(f"<dt>{cmd(a)}</dt><dd>{b}</dd>" for a, b in rows)}</dl></div>', 'P')
        h, rows, h2, p2 = RULES[l]
        s.page(f'<div class="prose"><h1>{h}</h1><div class="rules">{"".join(f"<p><b>{a}</b> {b}</p>" for a, b in rows)}</div><h3>{h2}</h3><p>{p2}</p></div>', 'P')
        s.map()
        for i, sc in enumerate(S, 1): s.scene(i, sc)
        h, p, st, end, fin = EPILOGUE[l]
        s.page('<img class="full" src="chest.jpg">', 'E', folio=False)
        s.page(f'<div class="ep"><h1>{h}</h1><p>{p}</p><ol class="steps">{"".join(f"<li>{cmd(a)}<span>{b}</span></li>" for a, b in st)}</ol><p>{end}</p><p class="fin">{fin}</p></div>', 'P', '--ac:#2f6b3c')
        h, p = SHEET[l]
        def rows(rr): return '<table class="sheet">' + ''.join(f'<tr><td class="n">{i}</td><td><b>{s.t(S[i-1]["es"], S[i-1]["en"])[0]}</b>{" ".join(cmd(x.strip()) for x in cs.split(","))}</td></tr>' for i, cs in rr) + '</table>'
        s.page(f'<h1>{h}</h1><p class="lead">{p}</p>{rows(SHEET_ROWS[:11])}', 'S'); s.page(rows(SHEET_ROWS[11:]), 'S')
        h, p = GALLERY[l]
        g = lambda a: '<div class="gal">' + ''.join(f'<figure><img src="{x["img"]}_ql.png"><figcaption>{S.index(x)+1}</figcaption></figure>' for x in a) + '</div>'
        s.page(f'<h1>{h}</h1><p class="lead">{p}</p><img class="load" src="00_ql.png">{g(S[:9])}', 'G'); s.page(g(S[9:]), 'G')
        h, r = TROUBLE[l]
        s.page(f'<div class="prose"><h1>{h}</h1><div class="qa">{"".join(f"<p><b>{a}</b>{b}</p>" for a, b in r)}</div></div>', 'P')
        h, r = CREDITS[l]
        s.page(f'<div class="cred"><h3>{h}</h3>{"".join(f"<p>{x}</p>" for x in r).replace("%STATS%", STATS[l])}</div>', 'P', folio=False)
        s.page('<img class="hoja" src="hoja.jpg">', 'back', folio=False)
        return (f'<!DOCTYPE html><html lang="{l}"><head><meta charset="utf-8"><title>{u["title"]}</title><link rel="stylesheet" href="book.css"></head><body>' + ''.join(s.p) + '</body></html>')

def main():
    assets(); sh('cp', HERE + '/book.css', W + '/book.css')
    for i in ('cc', 'by', 'nc', 'nd'): sh('cp', f'{HERE}/cc/{i}.svg', f'{W}/cc_{i}.svg')
    for l in sys.argv[1:] or ['es', 'en']:
        b = Book(l); f = f'{W}/{l}.html'; open(f, 'w').write(b.build())
        out = f'{OUT}/{UI[l]["title"].replace(" ", "_")}.pdf'
        sh('google-chrome', '--headless', '--disable-gpu', '--no-pdf-header-footer', f'--user-data-dir={W}/chrome', f'--print-to-pdf={out}', 'file://' + f)
        print(out, len(b.p), 'páginas')
main()
