"""VITRINE asset audit — the automated half of the quality bar.

Fails the build when the shipped tree does not match what the C++ renderer produced,
when a render is not usable as product photography, or when the scene is over budget.
Prints a numeric report, not a pass/fail shrug.

    python vitrine.py audit
"""
import json, re, struct, sys, zlib
from pathlib import Path

from native import digest

root = Path(__file__).resolve().parent
folder = root / 'generated'
SKIP = {'.git', '.venv', 'node_modules', '__pycache__', 'tmp'}
IMAGE_EXT = {'.png', '.webp', '.jpg', '.jpeg', '.gif', '.avif', '.bmp', '.ico', '.tif', '.tiff',
             '.heic', '.svg', '.apng', '.jxl', '.webm', '.mp4', '.mov'}
TEXT_EXT = {'.html', '.htm', '.css', '.js', '.mjs', '.jsx', '.ts', '.tsx'}

# Thresholds. Tune them per project, never per run: a gate that moves is not a gate.
BUDGET = dict(
    max_triangles=2_000_000,
    max_asset_bytes=8 * 1024 * 1024,
    max_total_bytes=48 * 1024 * 1024,
    min_asset_bytes=4 * 1024,
    min_coverage=0.035,       # the subject must occupy enough of the frame
    max_coverage=0.94,        # and must not fill it edge to edge
    min_contrast=0.12,        # p95 - p5 luminance across the subject
    min_soft_edge=0.20,       # share of edge pixels that are antialiased
    max_build_seconds=300,
    max_render_seconds=120,
)


class Failure(SystemExit):
    pass


def check(ok, reason):
    if not ok:
        raise Failure('FAIL: ' + reason)


def read_png(data):
    """Minimal RGBA8 reader, plus the measurements the gates need.

    build.py writes filter type 0 only, so decoding is a straight copy.
    """
    check(data[:8] == b'\x89PNG\r\n\x1a\n', 'not a PNG')
    pos, idat, ihdr = 8, b'', None
    while pos < len(data):
        length = struct.unpack('>I', data[pos:pos + 4])[0]
        tag = data[pos + 4:pos + 8]
        body = data[pos + 8:pos + 8 + length]
        if tag == b'IHDR':
            ihdr = struct.unpack('>IIBBBBB', body)
        elif tag == b'IDAT':
            idat += body
        pos += 12 + length
    check(ihdr is not None and ihdr[2] == 8 and ihdr[3] == 6, 'PNG must be 8-bit RGBA')
    w, h = ihdr[0], ihdr[1]
    raw = zlib.decompress(idat)
    stride = w * 4
    check(len(raw) == (stride + 1) * h, 'PNG payload size mismatch')

    alpha = bytearray(w * h)
    lum = [0.0] * (w * h)
    for y in range(h):
        row = raw[y * (stride + 1):(y + 1) * (stride + 1)]
        check(row[0] == 0, 'unexpected PNG filter')
        base = 1
        for x in range(w):
            o = base + x * 4
            a = row[o + 3]
            alpha[y * w + x] = a
            if a:
                lum[y * w + x] = (0.2126 * row[o] + 0.7152 * row[o + 1] + 0.0722 * row[o + 2]) / 255.0

    opaque = sum(1 for a in alpha if a > 250)
    partial = sum(1 for a in alpha if 0 < a <= 250)
    border = 0
    for x in range(w):
        border += 1 if alpha[x] else 0
        border += 1 if alpha[(h - 1) * w + x] else 0
    for y in range(h):
        border += 1 if alpha[y * w] else 0
        border += 1 if alpha[y * w + w - 1] else 0

    # Edge pixels: a subject pixel next to background, or the reverse.
    soft = hard = 0
    for y in range(1, h - 1):
        for x in range(1, w - 1):
            a = alpha[y * w + x]
            n = alpha[y * w + x + 1]
            if (a > 0) != (n > 0):
                if 0 < a < 255 or 0 < n < 255:
                    soft += 1
                else:
                    hard += 1

    lit = sorted(v for v, a in zip(lum, alpha) if a > 0)
    if lit:
        p05 = lit[int(len(lit) * 0.05)]
        p95 = lit[int(len(lit) * 0.95)]
        mean = sum(lit) / len(lit)
    else:
        p05 = p95 = mean = 0.0

    return dict(size=[w, h], pixels=w * h, opaque=opaque, partial=partial, border=border,
                coverage=(opaque + partial) / (w * h),
                contrast=p95 - p05, mean=mean,
                soft_edge=soft / (soft + hard) if (soft + hard) else 0.0,
                edge_pixels=soft + hard)


def audit(verbose=True):
    build_path = folder / 'build.json'
    manifest_path = folder / 'manifest.json'
    check(build_path.exists() and manifest_path.exists(), 'run python vitrine.py build first')
    report = json.loads(build_path.read_text('utf8'))
    manifest = json.loads(manifest_path.read_text('utf8'))

    check(manifest.get('build') == report.get('build'), 'manifest build id does not match build.json')
    assets = {a['file']: a for a in manifest['assets']}
    check('hero.png' in assets and len(assets) > 1, 'missing native hero or catalog render')
    check(set(assets) == set(report['assets']), 'manifest and build.json list different assets')
    check(set(report['parts']) <= {p['id'] for p in json.loads((folder / 'scene.js').read_text('utf8')
                                                              .split('=', 1)[1].strip().rstrip(';'))['parts']},
          'a declared part is missing from the scene')

    rows = []
    for name, info in sorted(assets.items()):
        path = folder / name
        check(path.is_file(), 'missing render ' + name)
        data = path.read_bytes()
        check(digest(data) == info['sha256'], 'render changed after build: ' + name)
        check(len(data) == info['bytes'], 'size differs from manifest: ' + name)
        check(len(data) >= BUDGET['min_asset_bytes'], 'render is too small to be real: ' + name)
        check(len(data) <= BUDGET['max_asset_bytes'], 'asset over budget: ' + name)
        png = read_png(data)
        check(png['size'] == info['size'], 'render size differs from view: ' + name)
        check(png['opaque'] + png['partial'] > BUDGET['min_coverage'] * png['pixels'],
              'render is blank or nearly empty: %s (%.1f%% covered)' % (name, png['coverage'] * 100))
        check(png['coverage'] <= BUDGET['max_coverage'],
              'subject fills the frame and is likely cropped: ' + name)
        check(png['border'] == 0, 'subject touches the image edge and is cut off: ' + name)
        check(png['contrast'] >= BUDGET['min_contrast'],
              'flat lighting: %s contrast %.3f below %.2f' % (name, png['contrast'], BUDGET['min_contrast']))
        check(png['soft_edge'] >= BUDGET['min_soft_edge'],
              'hard aliased edges: %s soft edge %.2f below %.2f'
              % (name, png['soft_edge'], BUDGET['min_soft_edge']))
        if name == 'hero.png':
            check(png['opaque'] < 0.98 * png['pixels'], 'hero has no transparent background')
        rows.append(dict(file=name, bytes=len(data), size='%dx%d' % tuple(png['size']),
                         coverage=png['coverage'], contrast=png['contrast'],
                         soft_edge=png['soft_edge']))

    total = sum(a['bytes'] for a in assets.values())
    check(total <= BUDGET['max_total_bytes'], 'asset set over budget')
    check(report['triangles'] <= BUDGET['max_triangles'], 'triangle count over budget')
    check(report['timings']['total'] <= BUDGET['max_build_seconds'], 'build over the time budget')
    check(report['timings']['render'] <= BUDGET['max_render_seconds'], 'rendering over the time budget')

    for rel, sha in report['sources'].items():
        path = root / rel
        check(path.is_file() and digest(path.read_bytes()) == sha, 'missing or stale source: ' + rel)

    allowed = {'generated/' + n: info['sha256'] for n, info in assets.items()}
    html_files = []
    for path in root.rglob('*'):
        rel = path.relative_to(root).as_posix()
        if any(part in SKIP for part in path.relative_to(root).parts):
            continue
        check(not path.is_symlink(), 'link outside the site manifest: ' + rel)
        if not path.is_file():
            continue
        ext = path.suffix.lower()
        if ext in IMAGE_EXT:
            check(rel in allowed, 'untracked image or video: ' + rel)
        if ext in TEXT_EXT:
            if rel != 'generated/scene.js':
                html_files.append(path)
            source = path.read_text('utf8', errors='replace')
            check(not re.search(r'data\s*:\s*(?:image|video)/|<image\b|<video\b|<picture\b[^>]*src=', source, re.I),
                  'embedded image or video: ' + rel)
            for url in re.findall(r'url\(\s*["\x27]?([^"()\s\x27]+)', source, re.I):
                if url.startswith('#') or re.search(r'\.(?:woff2?|ttf|otf)(?:\?|$)', url, re.I):
                    continue
                check((path.parent / url).resolve() in {(root / x).resolve() for x in allowed},
                      'untracked CSS url: ' + url)

    for path in html_files:
        for tag in re.findall(r'<img\b[^>]*>', path.read_text('utf8', errors='replace'), re.I):
            src = re.search(r'\ssrc\s*=\s*["\']([^"\']+)', tag)
            view = re.search(r'data-vitrine-view\s*=\s*["\']([^"\']+)', tag)
            if not src or src.group(1).startswith('data:'):
                continue
            target = (path.parent / src.group(1)).resolve()
            check(str(target.relative_to(root)).replace('\\', '/') in allowed,
                  'image not produced by build.py: ' + src.group(1))
            if view:
                check(view.group(1) + '.png' == Path(src.group(1)).name, 'view name does not match file')

    if verbose:
        print('asset audit OK · build %s · %d renders · %d triangles · %.1f kB'
              % (report['build'], len(assets), report['triangles'], total / 1024))
        print('  %-14s %7s %9s %8s %8s %7s' % ('render', 'kB', 'size', 'cover', 'contrast', 'soft'))
        for r in rows:
            print('  %-14s %7.1f %9s %7.1f%% %8.3f %6.2f'
                  % (r['file'], r['bytes'] / 1024, r['size'], r['coverage'] * 100, r['contrast'], r['soft_edge']))
        print('  build %.2fs (compile %.2fs, render %.2fs)'
              % (report['timings']['total'], report['timings']['compile'], report['timings']['render']))

    return dict(build=report['build'], assets=len(assets), bytes=total, triangles=report['triangles'],
                timings=report['timings'], rows=rows, files=sorted(assets))


if __name__ == '__main__':
    audit()
