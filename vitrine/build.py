"""VITRINE build: C++17 scene -> validated mesh -> native PNG renders -> manifest.

No downloads, no external libraries, no installation. The same source tree always
produces the same bytes: sorted keys, fixed zlib level, no timestamps.
"""
import hashlib, json, math, os, re, shutil, subprocess, sys, tempfile, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

root = Path(__file__).resolve().parent
sys.path.insert(0, str(root))
from native import digest, render, render_one  # noqa: E402

if sys.byteorder != 'little':
    raise SystemExit('Little-endian build machine required')
if sys.argv[1:]:
    raise SystemExit('Usage: python build.py')

source = root / 'product.cpp'
out = root / 'generated'
out.mkdir(exist_ok=True)
for old in ['build.json', 'manifest.json', 'browser.json', 'PASS.json'] + [p.name for p in out.glob('*.png')]:
    (out / old).unlink(missing_ok=True)
if not source.exists():
    raise SystemExit('Create product.cpp for the requested object first. Read SKILL.md.')

cxx = os.getenv('CXX') or next((shutil.which(k) for k in ['c++', 'g++', 'clang++', 'cl', 'zig']
                                if shutil.which(k)), None)
if not cxx:
    raise SystemExit('C++17 compiler unavailable. Set CXX to the executable path. No build claimed.')


def compile_cpp(src, d):
    exe = Path(d) / (Path(src).stem + ('.exe' if os.name == 'nt' else ''))
    compiler = Path(cxx).stem.lower()
    if compiler == 'cl':
        args = ['/nologo', '/std:c++17', '/EHsc', '/I' + str(root), str(src), '/Fe:' + str(exe)]
    else:
        args = (['c++'] if compiler == 'zig' else []) + ['-std=c++17', '-O2', '-I', str(root), str(src), '-o', str(exe)]
    subprocess.run([cxx, *args], cwd=d, check=True, stdout=subprocess.DEVNULL)
    return exe


def require(value, msg):
    if not value:
        raise SystemExit(msg)


def encode(x):
    return json.dumps(x, allow_nan=False, separators=(',', ':'), sort_keys=True)


t0 = time.time()
with tempfile.TemporaryDirectory(dir=root) as d:
    with ThreadPoolExecutor(2) as pool:
        f_product = pool.submit(compile_cpp, source, d)
        f_render = pool.submit(compile_cpp, root / 'engine/render.cpp', d)
        product_exe, render_exe = f_product.result(), f_render.result()
    t_compile = time.time() - t0
    data = json.loads(subprocess.check_output([str(product_exe)], cwd=d))

    ids = set()
    triangles = vertices = 0
    for part in data['parts']:
        name = part['id']
        require(re.fullmatch('[a-zA-Z0-9_-]+', name) and name not in ids, 'Invalid or duplicate part id')
        require(not name.startswith('probe_'), 'Calibration geometry cannot be delivered')
        ids.add(name)
        v = part['vertices']
        i = part['indices']
        require(v and len(v) % 6 == 0 and all(map(math.isfinite, v)), 'Invalid vertex data')
        require(i and len(i) % 3 == 0 and min(i) >= 0 and max(i) < len(v) // 6, 'Invalid triangles')
        require(0 <= part['color'] <= 0xffffff and all(0 <= part[k] <= 1 for k in ('rough', 'metal')),
                'Invalid material')
        require(all(abs(sum(x * x for x in v[j:j + 3]) - 1) < .002 for j in range(3, len(v), 6)),
                'Normals must be unit vectors')
        vertices += len(v) // 6
        triangles += len(i) // 3
    require(ids and triangles, 'Empty mesh')

    data['build'] = hashlib.sha256(encode(data).encode()).hexdigest()[:16]

    views = render(root, render_exe, data, out)
    t_render = time.time()
    with ThreadPoolExecutor(max_workers=min(4, len(views))) as pool:
        futures = [pool.submit(render_one, render_exe, root, data, name, cfg, out)
                   for name, cfg in views.items()]
        results = dict(f.result() for f in futures)
    t_render = time.time() - t_render

(out / 'scene.js').write_text('window.VITRINE_SCENE=' + encode(data) + ';\n', encoding='utf8')

assets = {r['file']: {k: v for k, v in r.items() if k != 'file'}
          for r in sorted(results.values(), key=lambda r: r['file'])}
sources = {k: digest((root / k).read_bytes()) for k in
           ['product.cpp', 'views.json', 'engine/vitrine.hpp', 'engine/render.cpp', 'engine/viewer.js',
            'native.py', 'build.py', 'generated/scene.js']}
total_seconds = time.time() - t0
report = dict(input=source.name, compiler=Path(cxx).name, build=data['build'], parts=sorted(ids),
              vertices=vertices, triangles=triangles, assets=assets, sources=sources,
              timings=dict(compile=round(t_compile, 3), render=round(t_render, 3),
                           total=round(total_seconds, 3)))
(out / 'build.json').write_text(json.dumps(report, indent=2, sort_keys=True), encoding='utf8')

manifest = dict(name='vitrine-assets', build=data['build'], generated_by='build.py',
                assets=[dict(file=n, **a) for n, a in sorted(assets.items())],
                totals=dict(assets=len(assets), bytes=sum(a['bytes'] for a in assets.values())))
(out / 'manifest.json').write_text(json.dumps(manifest, indent=2, sort_keys=True), encoding='utf8')

print(json.dumps({k: report[k] for k in ('input', 'compiler', 'build', 'parts', 'vertices',
                                         'triangles', 'timings')}, separators=(',', ':')))
print('assets: ' + ', '.join('%s %dB' % (n, a['bytes']) for n, a in sorted(assets.items())))
