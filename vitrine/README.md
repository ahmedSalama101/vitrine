# VITRINE engine guide

How the pieces fit, so you can wire a product and ship it without guessing.

Read [SKILL.md](SKILL.md) first: it holds the rules. This file holds the mechanics.

## 1. The shape of a project

```
project/
├── product.cpp        your surfaces
├── views.json         the shots you want, and their camera
├── journey.json       the path verify.py walks
├── index.html         your storefront
├── engine/            vitrine.hpp · render.cpp · viewer.js
├── build.py           vitrine.py build
├── audit.py           vitrine.py audit
├── verify.py          vitrine.py verify
└── generated/         scene.js · build.json · manifest.json · *.png
```

`generated/` is output. Delete it and rebuild; never edit it by hand.

## 2. Describing a surface

Include the header and write one function. A patch is `P(u, v)` over `[0,1]²`, with the normal
computed from the parameter derivatives.

```cpp
#include "engine/vitrine.hpp"
using vitrine::V;

void product(vitrine::Scene& s) {
  s.patch("body", 128, 96, 0xC08A2E, 0.30, 0.92,
          V{0,0,0}, V{0,0,0}, V{1,0,0}, 0,
          [](double u, double v) {
            double a = u * vitrine::tau;
            double r = 0.29 + 0.31 * sin(vitrine::pi * pow(v, 0.72));
            return V{r * cos(a), -0.95 + 1.78 * v, -r * sin(a)};
          });
}
```

| Argument | Meaning |
| --- | --- |
| `id` | Unique name, letters, digits, `-` and `_`. No `probe_` prefix. |
| `nu`, `nv` | Segments along each parameter. Choose by curvature, not by habit. |
| `color` | sRGB `0xRRGGBB`. Interpreted as linear inside the renderer. |
| `rough`, `metal` | `0..1`. Roughness widens the highlight; metalness tints the reflection. |
| `pivot` | The point the part turns around, in object space. |
| `travel` | Offset added at full progress, in object space. |
| `axis`, `angle` | Rotation axis and the angle reached at full progress, in radians. |
| `P(u, v)` | Returns a point. Y is up; the camera looks down `-Z` from `+Z`. |

Rules that keep the build green:

- **No collapsed poles.** If the radius reaches zero at a sample, the derivative vanishes and the
  normal is undefined. Start the patch at a small radius and hide the opening under a cap.
- **Unit normals.** The build rejects normals that are not unit length within tolerance.
- **Unique ids.** Duplicates stop the build.
- **Reverse a parameter, not a normal.** To flip a surface, evaluate `u` as `-u` or `1-u`.
- **Keep it off the camera.** A vertex at or behind the camera plane stops the build and asks for a
  larger distance.

## 3. Choosing the shots

`views.json` is data. Every key is a PNG in `generated/`.

```json
{
  "hero":      {"size": [1200, 1200], "distance": 4.3, "yaw": 0.38, "pitch": 0.10, "samples": 2},
  "brass":     {"size": [720, 720],   "distance": 4.4, "yaw": 0.30, "pitch": 0.08, "samples": 2},
  "verdigris": {"size": [720, 720],   "distance": 4.4, "yaw": 0.30, "colors": {"body": "#3E7F6E"}},
  "open":      {"size": [720, 720],   "distance": 4.4, "progress": 1}
}
```

| Key | Meaning |
| --- | --- |
| `size` | Output pixels, 64–3072 per side. `samples` multiplies the internal resolution. |
| `yaw`, `pitch`, `distance` | Camera orbit and distance, in the same units as the geometry. |
| `exposure` | Tone-map exposure, default `1.0`. |
| `samples` | Supersampling factor, `1`–`3`. `2` is the working default. |
| `colors` | Per-part sRGB override, `{"body": "#3E7F6E"}`. |
| `parts` | Per-part progress override, `{"lid": 1}`. |
| `progress` | Progress for every part that has travel or rotation. |
| `omit` | Parts hidden in this view, `["lid"]`. |

`hero` is required, and at least one variant.

## 4. What the build produces

| File | Content |
| --- | --- |
| `generated/scene.js` | `window.VITRINE_SCENE` — the mesh the viewer draws |
| `generated/<view>.png` | Straight-alpha sRGB renders from `engine/render.cpp` |
| `generated/build.json` | Build id, parts, vertices, triangles, sources, timings |
| `generated/manifest.json` | Every asset with byte size, SHA-256 and dimensions |

The build is deterministic: same source, same bytes. Keys are sorted, the PNG writer uses a fixed
filter and zlib level, and nothing embeds a timestamp.

## 5. Wiring the page

```html
<canvas id="vessel" style="width:100%;height:58vh"></canvas>
<script src="generated/scene.js"></script>
<script src="engine/viewer.js"></script>
<script>
  const view = vitrine(document.querySelector('#vessel'), window.VITRINE_SCENE, {distance: 3.7});
  view.setColors({body: '#3E7F6E'});   // a finish
  view.setMaterials({body: {rough: 0.5, metal: 0.7}});
  view.open();                          // eased reveal
  view.toggle();                        // open or close
  view.reset();                         // back to the opening camera
  view.draw({yaw: 0.6, pitch: 0.1, distance: 4});  // one explicit frame
  view.bench(24);                       // average frame time in ms, forces the GPU to finish
</script>
```

The viewer owns drawing and gestures; the page owns layout, copy and state. Images carry
`data-vitrine-view="<view>"` so `verify.py` can prove the thumbnail matches the render.

## 6. The checks

```bash
python vitrine.py build
python vitrine.py audit
python vitrine.py verify
python vitrine.py serve
```

- `audit.py` reads the manifest and re-hashes the tree. It fails on a stale render, a blank image,
  a render with no antialiased edge, an untracked image or video, embedded image data, a symlink, an
  asset over 8 MB, a set over 48 MB, more than 2 M triangles, or a build over 300 s.
- `verify.py` starts at `index.html` with no deep link, checks the canvas sits in the first
  viewport at 1440×900 and 390×844, compares draw calls with the C++ scene, hides the canvas to
  prove it was painting, drags to prove the gesture turns the object, switches a finish, opens the
  lid, walks `journey.json`, and finally relaunches with WebGL disabled to prove the fallback.
- `VITRINE_PERF_BUDGET_MS=33` turns the frame-time report into a hard gate. Leave it unset on a
  software renderer; the number then describes the machine, not the design.

## 7. Environment

| Variable | Effect |
| --- | --- |
| `CXX` | Compiler path, e.g. `CXX=clang++`. Defaults to the first of `c++`, `g++`, `clang++`, `cl`, `zig`. |
| `VITRINE_BROWSER` | Playwright channel, e.g. `chrome` or `msedge`. Detected automatically when omitted. |
| `VITRINE_PERF_BUDGET_MS` | Optional hard frame-time gate for `verify.py`. |

Requirements: Python 3, a C++17 compiler on a little-endian machine, and for `verify.py` Playwright
plus a Chromium-based browser.

## 8. When something fails

| Symptom | Cause | Fix |
| --- | --- | --- |
| `Zero axis or degenerate patch` | A pole, or a zero-length axis | Start the patch off the pole; pass a real axis |
| `Normals must be unit vectors` | A degenerate derivative | Check the surface near the edge or a collapsed segment |
| `Increase camera distance` | A vertex at the camera plane | Raise `distance` in the view |
| `render changed after build` | A file edited after building | Rebuild; never hand-edit `generated/` |
| `render is blank` | Everything culled or behind the camera | Check winding, distance and `omit` |
| `draw calls differ from the C++ scene` | The page drew a different scene | Load `generated/scene.js`, not an older copy |
| `drag does not rotate the scene` | Controls disabled or a handler swallowing events | Check `controls`, and that nothing calls `preventDefault` first |
