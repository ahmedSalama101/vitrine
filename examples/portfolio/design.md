# Index · a design practice portfolio

**Type** portfolio (no commerce) · **Prompt language** Arabic · **Repo language** English
**Build** `619a31b6e75e7050` · 41,616 triangles · 6 patches + 6 closing caps · 5 renders
**Gates** build PASS · audit PASS · verify PASS · 78.0 ms/frame at 1440, 68.2 ms at 390 (software GL)

## 1. Intake
A designer wants a portfolio that does not look like a template: quiet, editorial, no
price, no cart, one memorable image. Constraint from the user: the hero must represent
the work abstractly rather than illustrate a project.

## 2. Concepts written before any code
1. **"Sheet"** — one white plane folded twice, a shadow reading as a second object.
   Killed: folds read as paper craft, a known look.
2. **"Grid"** — a wall of thin frames with the work inside them. Killed: it needs
   pictures inside the frames, which the brief forbids.
3. **"Index"** — four plates and one sphere. Closed, they are one sculpture; opened,
   each plate becomes a project in the index. Kept: it survives having no images in it,
   because the object *is* the index.

## 3. Uniqueness gate
Against the shop example (gelato): different silhouette (stacked flat plates vs cup and
cones), different palette (ink / bone / terracotta vs cream / pistachio), different
camera (top-down three-quarter vs eye level). Against the construction example
(sections): that one is a vertical frame with hard right angles; this is horizontal,
round-edged, and short. No shared camera, no shared silhouette, no shared accent.

## 4. Art direction
| Element | Decision |
| --- | --- |
| Ground | paper `#F7F6F3`, no gradient, no vignette |
| Structure | ink `#2C2C31` plates, bone `#E7E2D8` middle plate |
| Accent | one terracotta sphere `#B4462F`, gloss 0.30, the only saturated thing |
| Camera | 1.75 units, yaw 0.42, pitch 0.26, square hero |
| Type | grotesque, wide-tracked small caps for labels, one large statement |
| Motion | plates separate on progress 0→1, one easing, no bounce |

## 5. Self-grade — 79/100
| Part | Score | Why |
| --- | --- | --- |
| Concept | 17/20 | The object carries the index; the idea is legible without a caption |
| Art direction | 16/20 | Palette is disciplined; the leaf and cube read as filler at small sizes |
| Composition | 17/20 | Hero holds; the index rows are ordinary |
| Interaction | 15/20 | Rows drive progress, keyboard space works; no per-project state |
| Craft and gates | 14/20 | All gates pass; live canvas still darker than the still (see limits) |

Ship threshold is 75. It ships at 79.

## 6. Stated limits
- **Viewer/renderer parity.** The WebGL viewer and the C++ renderer do not share one
  studio yet: the live canvas reads darker and less saturated than `assets/portfolio.png`
  of the same geometry. Measured on the bone plate: still `#EDECEC`, canvas `#B7B4B2`
  before the engine calibration in this repo, `#D8D5D0` after. Named, not hidden.
- The leaf and cube are set dressing; the composition works without them.
- Project copy is invented for the demo; the geometry is real.
