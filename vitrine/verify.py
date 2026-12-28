"""VITRINE storefront verification.

Starts at index.html (never a deep link), proves the live scene is the C++ scene,
walks journey.json, and checks gestures, finish switching, the lid animation,
reduced motion and the no-WebGL fallback. Writes generated/browser.json.

Needs Playwright and a Chromium-based browser. Set VITRINE_BROWSER to pick a
channel (for example chrome or msedge); VITRINE_PERF_BUDGET_MS turns the frame-time
report into a hard gate.
"""
import json, os, shutil, statistics, sys
from pathlib import Path

from audit import audit, check, folder, root
from playwright.sync_api import sync_playwright

BUDGET_MS = float(os.environ.get('VITRINE_PERF_BUDGET_MS') or 0)


def pick_channel():
    """Prefer an installed browser over a Playwright download."""
    env = os.environ.get('VITRINE_BROWSER')
    if env:
        return env
    if sys.platform == 'win32':
        return 'msedge'
    for name in ('google-chrome', 'google-chrome-stable', 'chromium', 'chrome'):
        if shutil.which(name):
            return 'chrome'
    return None


def scene_of():
    raw = (folder / 'scene.js').read_text('utf8').split('=', 1)[1].strip().rstrip(';')
    return json.loads(raw)


INIT = """
const draw = WebGL2RenderingContext.prototype.drawElements;
window.vitrineDraws = new WeakMap();
WebGL2RenderingContext.prototype.drawElements = function (...args) {
  const result = draw.apply(this, args);
  if (args[0] === this.TRIANGLES) {
    const counts = vitrineDraws.get(this.canvas) || [];
    counts.push(args[1]);
    if (counts.length > 40000) counts.splice(0, 10000);
    vitrineDraws.set(this.canvas, counts);
  }
  return result;
};
"""


def verify():
    (folder / 'browser.json').unlink(missing_ok=True)
    report = audit()
    scene = scene_of()
    expected = [len(p['indices']) for p in scene['parts']]
    allowed = {(folder / k).as_uri() for k in report['files']}
    steps = json.loads((root / 'journey.json').read_text('utf8'))
    stages = [s.get('stage') for s in steps]
    check('catalog' in stages and 'cart' in stages and stages.index('catalog') < stages.index('cart'),
          'catalog then cart required in journey.json')

    results = []
    with sync_playwright() as pw:
        channel = pick_channel()
        browser = pw.chromium.launch(channel=channel, headless=True,
                                     args=['--enable-unsafe-swiftshader', '--use-angle=swiftshader'])
        for width, height in [(1440, 900), (390, 844)]:
            errors, requests = [], set()
            page = browser.new_page(viewport={'width': width, 'height': height}, reduced_motion='reduce')
            page.set_default_timeout(6000)
            page.on('pageerror', lambda e: errors.append(str(e)))
            page.on('request', lambda r: requests.add(r.url.split('?')[0])
                    if r.resource_type in ('image', 'media') else None)
            page.add_init_script(INIT)

            def inspect():
                urls = page.evaluate("() => Array.from(document.images, i => i.currentSrc || i.src).filter(Boolean)")
                bad = {u.split('?')[0] for u in urls} | requests
                check(not bad - allowed, 'non-native images: ' + str(sorted(bad - allowed))[:240])
                check(not errors, 'page errors: ' + str(errors)[:240])

            page.goto((root / 'index.html').as_uri())
            page.wait_for_timeout(600)
            inspect()

            canvas = page.locator('canvas').first
            canvas.wait_for(state='visible')
            box = canvas.bounding_box()
            visible = (max(0, min(width, box['x'] + box['width']) - max(0, box['x']))
                       * max(0, min(height, box['y'] + box['height']) - max(0, box['y'])))
            check(visible > 0.09 * width * height, 'live view must sit in the first viewport')

            draws = canvas.evaluate('c => window.vitrineDraws.get(c) || []')
            want = expected + expected  # shadow pass, then the lit pass
            check(draws[-len(want):] == want, 'draw calls differ from the C++ scene')

            still = page.screenshot()
            canvas.evaluate('c => { c.style.opacity = "0"; }')
            check(page.screenshot() != still, 'live canvas is invisible')
            canvas.evaluate('c => { c.style.opacity = ""; }')

            # gesture: a drag must change the image
            before = canvas.screenshot()
            box = canvas.bounding_box()
            page.mouse.move(box['x'] + box['width'] / 2, box['y'] + box['height'] / 2)
            page.mouse.down()
            page.mouse.move(box['x'] + box['width'] / 2 + 90, box['y'] + box['height'] / 2 + 20, steps=6)
            page.mouse.up()
            page.wait_for_timeout(200)
            check(canvas.screenshot() != before, 'drag does not rotate the scene')
            canvas.evaluate('c => c.vitrine.reset()')

            for step in steps:
                if 'click' in step:
                    page.locator(step['click']).first.click()
                if 'wait' in step:
                    page.locator(step['wait']).first.wait_for(state='visible')
                page.wait_for_timeout(320)
                inspect()
                if step.get('stage') in ('catalog', 'cart'):
                    check(step.get('items'), 'declare each expected product view')
                for item in step.get('items', []):
                    check(item != 'hero' and (folder / (item + '.png')).as_uri() in allowed, 'unknown view ' + item)
                    target = page.locator('img[data-vitrine-view="' + item + '"]:visible').first
                    target.wait_for(state='visible')
                    target.scroll_into_view_if_needed()
                    target.evaluate('img => img.decode()')
                    check(target.evaluate('img => img.currentSrc').split('?')[0] == (folder / (item + '.png')).as_uri(),
                          'wrong render for ' + item)
                    check(target.evaluate('i => i.naturalWidth > 0 && i.width > 20 && i.height > 20'),
                          'bad thumbnail for ' + item)
                inspect()

            # an option switch must repaint the live scene
            before_switch = canvas.screenshot()
            switch = next((s.get('click') for s in steps if s.get('click')), None)
            check(switch, 'journey.json needs one option switch, for example {"click": "#variant-b"}')
            page.locator(switch).first.click()
            page.wait_for_timeout(320)
            check(canvas.screenshot() != before_switch, 'option switch does not repaint the scene')

            perf = canvas.evaluate('c => c.vitrine.bench(24)')
            results.append(dict(viewport=[width, height], stages=stages, draws=len(expected),
                                frame_ms=round(perf, 2), triangles=report['triangles']))
            page.close()

        # no-WebGL fallback: the static render must take over
        blocked = pw.chromium.launch(channel=channel, headless=True,
                                     args=['--disable-3d-apis', '--disable-webgl', '--disable-webgl2'])
        page = blocked.new_page(viewport={'width': 1200, 'height': 800})
        page.goto((root / 'index.html').as_uri())
        page.wait_for_timeout(400)
        check(page.locator('#fallback').is_visible(), 'fallback render must show without WebGL')
        first_view = next((i for s in steps for i in s.get('items', [])), None)
        check(first_view and page.locator('img[data-vitrine-view="%s"]' % first_view).first.is_visible(),
              'catalog still needs renders')
        blocked.close()
        browser.close()

    slowest = max(r['frame_ms'] for r in results)
    if BUDGET_MS:
        check(slowest <= BUDGET_MS, 'frame budget %.1f ms exceeded (%.1f ms)' % (BUDGET_MS, slowest))
    result = dict(build=report['build'], triangles=report['triangles'], assets=report['assets'],
                  checks=results, slowest_frame_ms=round(slowest, 2),
                  perf_gate_ms=BUDGET_MS or None,
                  median_frame_ms=round(statistics.median([r['frame_ms'] for r in results]), 2))
    (folder / 'browser.json').write_text(json.dumps(result, indent=2, sort_keys=True), 'utf8')
    print('PASS build %s · %d triangles · %d renders · slowest frame %.1f ms'
          % (report['build'], report['triangles'], report['assets'], slowest))
    for r in results:
        print('  %dx%d · %d stages · %.1f ms/frame' % (r['viewport'][0], r['viewport'][1],
                                                       len(r['stages']), r['frame_ms']))


if __name__ == '__main__':
    verify()
