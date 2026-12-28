# Sections · a construction company

**Type** company site (not commerce) · **Prompt language** Arabic · **Repo language** English
**Build** `0ca827cd7ade9295` · 79,904 triangles · 34 patches · 5 renders
**Gates** build PASS · audit PASS · verify PASS · 193.0 ms/frame at 1440, 154.2 ms at 390 (software GL)

## 1. Intake
A concrete frame contractor. The user's ask: the hero must be a structure assembling
floor by floor. Tone: industrial, concrete and steel, serious. No stock photography,
no smiling workers, no crane silhouette cliché.

## 2. Concepts written before any code
1. **"Crane"** — a tower crane lowering a slab into place. Killed: the crane is the
   subject, the building is not, and the silhouette is a stock image.
2. **"Blueprint"** — a wireframe building drawing itself. Killed: it is an effect, and
   nothing in it is a material.
3. **"Sections"** — six cast floors stacked on the pad, four columns already standing,
   the painted core in place. Press build and each floor rises to its level in order.
   Kept: the method is the animation, and every surface is a real material.

## 3. Uniqueness gate
Silhouette: vertical, hard right angles, 6.3:1 tall — nothing like the shop's cup or the
portfolio's stacked plates. Palette: concrete `#B6B0A6`, steel `#3D4247`, one safety
`#C08A1C` core. Camera: eye level at 3.2 units, 0.17 pitch, wider than both others.
No shared accent colour, no shared silhouette, no shared camera.

## 4. Art direction
| Element | Decision |
| --- | --- |
| Ground | site pad `#8E8A82`, thin, wider than the frame |
| Structure | cast concrete decks, steel columns and edge beams |
| Accent | the stair core, painted safety yellow — the only painted thing |
| Camera | 3.2 units, yaw 0.62, pitch 0.17 |
| Type | condensed caps headline, mono labels, hard 1px rules |
| Motion | floors rise from the pad, staggered by storey, one easing curve |

## 5. Self-grade — 82/100
| Part | Score | Why |
| --- | --- | --- |
| Concept | 18/20 | The build order is the structure; nothing decorative is needed |
| Art direction | 17/20 | Concrete and steel hold; the yellow core earns its place |
| Composition | 17/20 | Full page holds together; the numbers band is plain |
| Interaction | 16/20 | One control, honest state label, drag to turn |
| Craft and gates | 14/20 | Gates pass; heaviest scene of the three at 193 ms/frame, and the live canvas is still darker than the still |

Ship threshold is 75. It ships at 82.

## 6. Stated limits
- 193 ms/frame at 1440 in software GL; a real GPU is far faster, but the number here is
  the measured one.
- The live canvas reads darker than `assets/sections.png` of the same geometry — the
  same viewer/renderer parity gap the portfolio states.
- Company name, projects and numbers are invented for the demo.
