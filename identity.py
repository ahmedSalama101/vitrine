"""VITRINE identity: cinematic banner, tessellated monogram, isometric architecture,
and a pipeline that morphs one vessel from wireframe to shaded to exploded.

Language-neutral: the only text is the wordmark and the English tagline. Everything
else is shape and number. Light and dark variants share one palette.

Run: python identity.py <output-dir>
"""
import math
import sys
from pathlib import Path

OUT = Path(sys.argv[1] if len(sys.argv) > 1 else 'assets')

P = {
    'dark': dict(bg0='#05070A', bg1='#0D1218', bg2='#121A22', ink='#F4F1EA', muted='#8B97A3',
                 brass='#C8952B', brass_hi='#F3D493', brass_lo='#6E4A0F', rim='#FFE9BF',
                 grid='#F4F1EA', panel='#0A0F14', line='#2A3441'),
    'light': dict(bg0='#FBF9F4', bg1='#F1ECE1', bg2='#E7E0D1', ink='#11151A', muted='#6E7A86',
                  brass='#A9761B', brass_hi='#E4B95F', brass_lo='#6B4708', rim='#B98425',
                  grid='#11151A', panel='#FFFFFF', line='#D8D0C0'),
}

TAGLINE = '3D STOREFRONTS RENDERED FROM CODE'


# ---------------------------------------------------------------- geometry
def smoothstep(a, b, x):
    t = min(1.0, max(0.0, (x - a) / (b - a)))
    return t * t * (3 - 2 * t)


def radius(t):
    r = 0.29 + 0.31 * math.sin(math.pi * t ** 0.72)
    r -= 0.10 * smoothstep(0.55, 1.0, t)
    r += 0.01 * smoothstep(0.90, 1.0, t)
    return r


def height(t):
    return -0.95 + 1.78 * t


def profile(n=200, t0=0.0, t1=1.0):
    return [(radius(t0 + (t1 - t0) * i / n), height(t0 + (t1 - t0) * i / n)) for i in range(n + 1)]


def outline(cx, cy, scale, t0=0.0, t1=1.0, n=200):
    pts = profile(n, t0, t1)
    left = [('M' if i == 0 else 'L') + '%.2f,%.2f' % (cx - r * scale, cy - y * scale)
            for i, (r, y) in enumerate(pts)]
    right = ['L%.2f,%.2f' % (cx + r * scale, cy - y * scale) for r, y in reversed(pts)]
    return ' '.join(left + right)


def mirrored_outline(cx, cy, scale, t0=0.0, t1=1.0, n=200):
    pts = profile(n, t0, t1)
    return ' '.join(('M' if i == 0 else 'L') + '%.2f,%.2f' % (cx - r * scale, cy - y * scale)
                    for i, (r, y) in enumerate(pts))


# ---------------------------------------------------------------- wordmark
# A geometric display face drawn as polygons: no font is required to render it,
# so the wordmark looks identical on every machine and at every size.
GLYPHS = {
    'V': ['0,0 18,0 32,58 46,0 64,0 40,100 24,100'],
    'I': ['24,0 40,0 40,100 24,100'],
    'T': ['0,0 64,0 64,16 40,16 40,100 24,100 24,16 0,16'],
    'R': ['0,0 44,0 58,14 58,38 46,50 0,50 0,34 42,34 42,16 0,16',
          '30,50 48,50 66,100 48,100'],
    'N': ['0,0 16,0 48,70 48,0 64,0 64,100 48,100 16,30 16,100 0,100'],
    'E': ['0,0 56,0 56,16 16,16 16,42 44,42 44,58 16,58 16,84 56,84 56,100 0,100'],
}
ADVANCE = {'V': 84, 'I': 36, 'T': 84, 'R': 86, 'N': 84, 'E': 76}


def wordmark_paths(text, x, y, size, tracking=0.10):
    """Returns (list of polygon point strings, total width) for a text run."""
    scale = size / 100.0
    out, cursor = [], x
    for ch in text:
        for poly in GLYPHS[ch]:
            pts = []
            for pair in poly.split():
                px, py = pair.split(',')
                pts.append('%.2f,%.2f' % (cursor + float(px) * scale, y + float(py) * scale))
            out.append(' '.join(pts))
        cursor += (ADVANCE[ch] + size * tracking)
    return out, cursor - x - size * tracking


# ---------------------------------------------------------------- pieces
def defs(mode, uid=''):
    p = P[mode]
    return f'''<defs>
<linearGradient id="bg{uid}" x1="0" y1="0" x2="0.7" y2="1">
  <stop offset="0" stop-color="{p['bg0']}"/><stop offset="0.55" stop-color="{p['bg1']}"/><stop offset="1" stop-color="{p['bg2']}"/>
</linearGradient>
<radialGradient id="glow{uid}" cx="0.26" cy="0.18" r="0.75">
  <stop offset="0" stop-color="{p['brass_hi']}" stop-opacity="0.20"/><stop offset="1" stop-color="{p['brass_hi']}" stop-opacity="0"/>
</radialGradient>
<linearGradient id="brass{uid}" x1="0.15" y1="0" x2="0.9" y2="1">
  <stop offset="0" stop-color="{p['brass_hi']}"/><stop offset="0.32" stop-color="{p['brass']}"/>
  <stop offset="0.72" stop-color="{p['brass_lo']}"/><stop offset="1" stop-color="{p['brass']}"/>
</linearGradient>
<linearGradient id="rim{uid}" x1="0" y1="0" x2="1" y2="0">
  <stop offset="0" stop-color="{p['rim']}" stop-opacity="0"/><stop offset="0.55" stop-color="{p['rim']}" stop-opacity="0.95"/>
  <stop offset="1" stop-color="{p['rim']}" stop-opacity="0"/>
</linearGradient>
<linearGradient id="fade{uid}" x1="0" y1="0" x2="0" y2="1">
  <stop offset="0" stop-color="#fff" stop-opacity="0.55"/><stop offset="0.45" stop-color="#fff" stop-opacity="0.10"/>
  <stop offset="1" stop-color="#fff" stop-opacity="0"/>
</linearGradient>
<mask id="reflect{uid}"><rect x="0" y="0" width="2000" height="2000" fill="url(#fade{uid})"/></mask>
<radialGradient id="floor{uid}" cx="0.5" cy="0.5" r="0.5">
  <stop offset="0" stop-color="#000" stop-opacity="0.55"/><stop offset="1" stop-color="#000" stop-opacity="0"/>
</radialGradient>
</defs>'''


def grid(w, h, step, color, opacity):
    out = [f'<g stroke="{color}" stroke-opacity="{opacity}" stroke-width="1">']
    for x in range(step, w, step):
        out.append(f'<path d="M{x},0 V{h}"/>')
    for y in range(step, h, step):
        out.append(f'<path d="M0,{y} H{w}"/>')
    out.append('</g>')
    return ''.join(out)


def vessel(cx, cy, scale, mode, uid='', wire=False, detail=True):
    """The vessel as a filled vector illustration: gradient body, rim light, flutes."""
    p = P[mode]
    body = outline(cx, cy, scale)
    s = []
    if not wire:
        s.append(f'<ellipse cx="{cx}" cy="{cy + 1.02 * scale}" rx="{0.62 * scale}" ry="{0.10 * scale}" fill="url(#floor{uid})"/>')
        s.append(f'<g mask="url(#reflect{uid})" opacity="0.35">')
        s.append(f'<g transform="translate(0,{2 * (cy + 0.95 * scale)}) scale(1,-1)">')
        s.append(f'<path d="{body} Z" fill="url(#brass{uid})"/>')
        s.append('</g></g>')
        s.append(f'<path d="{body} Z" fill="url(#brass{uid})"/>')
        if detail:
            s.append(f'<g fill="none" stroke="{p["brass_hi"]}" stroke-opacity="0.28" stroke-width="{max(1.0, scale * 0.008)}">')
            for k in (0.30, 0.52, 0.72, 0.88):
                s.append(f'<path d="{mirrored_outline(cx, cy, scale * k)}"/>')
            s.append('</g>')
        # key light from upper left: a soft inner highlight
        s.append(f'<path d="{body} Z" fill="none" stroke="{p["brass_hi"]}" stroke-opacity="0.55" '
                 f'stroke-width="{max(1.2, scale * 0.012)}" stroke-dasharray="{scale * 0.9} {scale * 0.5}" '
                 f'stroke-dashoffset="{scale * 0.35}"/>')
        # rim light on the right edge
        s.append(f'<path d="{outline(cx, cy, scale)}" fill="none" stroke="url(#rim{uid})" '
                 f'stroke-width="{max(1.4, scale * 0.014)}" stroke-linecap="round"/>')
    else:
        s.append(f'<g fill="none" stroke="{p["brass"]}" stroke-opacity="0.85" stroke-width="{max(0.9, scale * 0.006)}">')
        s.append(f'<path d="{body} Z"/>')
        for k in (0.28, 0.46, 0.62, 0.78, 0.92):
            s.append(f'<path d="{mirrored_outline(cx, cy, scale * k)}"/>')
        # horizontal mesh lines
        for i in range(1, 12):
            t = i / 12
            y = cy - height(t) * scale
            r = radius(t) * scale
            s.append(f'<path d="M{cx - r:.1f},{y:.1f} A {r:.1f} {r * 0.16:.1f} 0 0 0 {cx + r:.1f},{y:.1f}" stroke-opacity="0.35"/>')
        s.append('</g>')
    return ''.join(s)


def layers(cx, cy, scale, mode, uid='', gap=0.26):
    """Isometric exploded stack: five turned bands, each with an elliptical top."""
    p = P[mode]
    bands = [(0.00, 0.10), (0.10, 0.62), (0.62, 0.78), (0.78, 0.90), (0.90, 1.00)]
    s = []
    for i, (t0, t1) in enumerate(bands):
        dy = (len(bands) - 1 - i) * gap * scale * 1.35
        y0 = cy - height(t1) * scale - dy
        y1 = cy - height(t0) * scale - dy
        s.append(f'<g transform="translate(0,{-dy * 0.0:.2f})">')
        s.append(f'<path d="{outline(cx, cy, scale, t0, t1)} Z" fill="url(#brass{uid})" opacity="{0.95 - i * 0.04:.2f}" '
                 f'transform="translate(0,{dy:.2f})"/>')
        rx = radius(t1) * scale
        ry = rx * 0.20
        s.append(f'<ellipse cx="{cx}" cy="{y0:.2f}" rx="{rx:.2f}" ry="{ry:.2f}" fill="{p["brass_hi"]}" '
                 f'fill-opacity="0.35" stroke="{p["brass_hi"]}" stroke-opacity="0.55" stroke-width="1"/>')
        s.append('</g>')
        if i < len(bands) - 1:
            s.append(f'<path d="M{cx},{y1 + 6:.2f} V{y1 - gap * scale * 1.35 + 4:.2f}" stroke="{p["muted"]}" '
                     f'stroke-opacity="0.45" stroke-width="1" stroke-dasharray="3 4"/>')
        s.append(f'<text x="{cx + 1.05 * scale:.1f}" y="{(y0 + y1) / 2:.1f}" font-family="ui-monospace,SFMono-Regular,Menlo,monospace" '
                 f'font-size="{max(10, scale * 0.085):.1f}" fill="{p["muted"]}" fill-opacity="0.9">0{i + 1}</text>')
    return ''.join(s)


def banner(mode):
    p = P[mode]
    w, h = 1600, 460
    s = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" width="{w}" height="{h}" role="img" aria-label="VITRINE">',
         defs(mode)]
    s.append(f'<rect width="{w}" height="{h}" fill="url(#bg)"/>')
    s.append(f'<rect width="{w}" height="{h}" fill="url(#glow)"/>')
    s.append(grid(w, h, 32, p['grid'], 0.035))
    # vessel, right of centre
    s.append(vessel(1120, 250, 196, mode))
    # wordmark + tagline, left
    polys, width = wordmark_paths('VITRINE', 96, 150, 132, tracking=0.09)
    for poly in polys:
        s.append(f'<polygon points="{poly}" fill="{p["ink"]}"/>')
    s.append(f'<rect x="98" y="196" width="86" height="4" fill="{p["brass"]}"/>')
    s.append(f'<text x="98" y="252" font-family="ui-monospace,SFMono-Regular,Menlo,Consolas,monospace" '
             f'font-size="19" letter-spacing="5.2" fill="{p["muted"]}">{TAGLINE}</text>')
    # hairline rule and registration marks
    s.append(f'<path d="M96,{h - 84} H1504" stroke="{p["line"]}" stroke-opacity="0.9" stroke-width="1"/>')
    s.append(f'<g stroke="{p["muted"]}" stroke-opacity="0.6" stroke-width="1.2" fill="none">')
    for x, y, dx, dy in [(40, 40, 1, 1), (w - 40, 40, -1, 1), (40, h - 40, 1, -1), (w - 40, h - 40, -1, -1)]:
        s.append(f'<path d="M{x},{y + dy * 16} L{x},{y} L{x + dx * 16},{y}"/>')
    s.append('</g>')
    s.append('</svg>')
    return '\n'.join(s)


def mark(mode):
    """Monogram V built from tessellated facets, each face its own shade."""
    p = P[mode]
    s = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 256 256" width="256" height="256" role="img" aria-label="VITRINE">',
         defs(mode)]
    # a V cut into facets: left arm, right arm, and the inner valley
    facets = [
        ('0,24 52,24 128,196 96,196', 0.95),
        ('52,24 96,24 128,196 96,196', 0.70),
        ('160,24 208,24 160,196 128,196', 0.55),
        ('208,24 208,24 160,196 128,196', 0.40),
        ('96,196 128,196 160,196 128,232', 0.85),
        ('0,24 96,196 52,196', 0.35),
    ]
    for pts, op in facets:
        s.append(f'<polygon points="{pts}" fill="{p["brass"]}" fill-opacity="{op}"/>')
    # facet edges: hairline strokes keep the low-poly read crisp
    s.append(f'<g stroke="{p["brass_hi"]}" stroke-opacity="0.55" stroke-width="1.6" fill="none">')
    for pts, _ in facets:
        s.append(f'<polygon points="{pts}"/>')
    s.append('</g>')
    s.append(f'<polygon points="0,24 52,24 96,196 52,196" fill="{p["brass_hi"]}" fill-opacity="0.18"/>')
    s.append('</svg>')
    return '\n'.join(s)


def architecture(mode):
    """Isometric exploded model: the five turned bands, pulled apart along one axis."""
    p = P[mode]
    w, h = 1200, 360
    s = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" width="{w}" height="{h}" role="img" aria-label="architecture">',
         defs(mode)]
    s.append(f'<rect width="{w}" height="{h}" fill="url(#bg)"/>')
    s.append(grid(w, h, 32, p['grid'], 0.03))
    s.append(layers(360, 320, 150, mode, gap=0.30))
    # right side: the same five numbers as a legend column, no words
    for i in range(5):
        y = 92 + i * 44
        s.append(f'<g><circle cx="760" cy="{y}" r="15" fill="none" stroke="{p["brass"]}" stroke-width="1.6" '
                 f'stroke-opacity="0.8"/>'
                 f'<text x="760" y="{y + 5}" text-anchor="middle" font-family="ui-monospace,SFMono-Regular,Menlo,monospace" '
                 f'font-size="13" fill="{p["muted"]}">0{i + 1}</text>'
                 f'<path d="M785,{y} H{930 - i * 26}" stroke="{p["brass"]}" stroke-opacity="0.45" stroke-width="1.4"/></g>')
    # a dimension line: one axis, measured
    s.append(f'<g stroke="{p["muted"]}" stroke-opacity="0.5" stroke-width="1.1">')
    s.append(f'<path d="M980,70 V310"/>')
    s.append(f'<path d="M973,78 L980,66 L987,78"/>')
    s.append(f'<path d="M973,302 L980,314 L987,302"/>')
    s.append('</g>')
    s.append('</svg>')
    return '\n'.join(s)


def pipeline(mode):
    """One vessel, three states: wireframe, shaded, exploded."""
    p = P[mode]
    w, h = 1200, 320
    s = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" width="{w}" height="{h}" role="img" aria-label="pipeline">',
         defs(mode)]
    s.append(f'<rect width="{w}" height="{h}" fill="url(#bg)"/>')
    s.append(grid(w, h, 32, p['grid'], 0.03))
    s.append(vessel(230, 190, 96, mode, uid='a', wire=True))
    s.append(vessel(600, 190, 96, mode, uid='b'))
    s.append(layers(980, 250, 74, mode, uid='c', gap=0.26))
    for x0, x1 in ((360, 440), (730, 810)):
        s.append(f'<path d="M{x0},{190} H{x1 - 14}" stroke="{p["brass"]}" stroke-opacity="0.6" stroke-width="1.6"/>')
        s.append(f'<path d="M{x1 - 20},{184} l8,6 l-8,6" fill="none" stroke="{p["brass"]}" stroke-opacity="0.8" stroke-width="1.6"/>')
    for x, n in ((230, '01'), (600, '02'), (980, '03')):
        s.append(f'<text x="{x}" y="{h - 34}" text-anchor="middle" font-family="ui-monospace,SFMono-Regular,Menlo,monospace" '
                 f'font-size="13" letter-spacing="3" fill="{p["muted"]}">{n}</text>')
    s.append('</svg>')
    return '\n'.join(s)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    files = {}
    for mode in ('dark', 'light'):
        files[f'banner-{mode}.svg'] = banner(mode)
        files[f'mark-{mode}.svg'] = mark(mode)
        files[f'render-stack-{mode}.svg'] = architecture(mode)
        files[f'pipeline-{mode}.svg'] = pipeline(mode)
    for name, content in files.items():
        (OUT / name).write_text(content, encoding='utf8')
        print('wrote', name, len(content))


if __name__ == '__main__':
    main()
