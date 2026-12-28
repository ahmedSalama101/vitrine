# Scoop & Co — design record

Written before the geometry, kept with the build. The path this file records is the one in
`SKILL.md`.

## 0. Intake

- **Product:** gelato, sold in a cup, three flavours on the counter.
- **Type:** storefront — [site-archetypes.md](../../vitrine/references/site-archetypes.md) #2,
  multi-finish catalogue with one hero.
- **Audience and price band:** walk-in, Alexandria, EGP 70–95 a cup. Warm, not luxury.
- **Language:** English page, English repository.
- **Reveal:** the visitor sees a finished cup, then the third scoop rises into the cup as the
  count goes from two to three; a flavour switch repaints the cream, the sauce and the band.
- **Constraints:** cups only, no cones; three branches; nothing charged.

**Brief:** *The visitor sees a finished cup, then the third scoop rises into place, so they can
decide how many scoops and which flavour before ordering at the counter.*

## 1. Concept — three, then two killed

```
A  COUNT      the cup builds up: 2 → 3 scoops, the third rises from inside the cup
B  POUR       sauce is poured over the top scoop and runs down one side
C  LAYERS     the cup is shown cut away, flavour layers visible
```

- **B died:** a pour is a transition, not a decision. It fills time and changes nothing.
- **C died:** the cutaway needs a second model of the same cup, and it answers a question
  nobody at a counter asks.
- **A survived:** the count is the decision, and the cup is the thing that changes.

### Uniqueness gate

1. **Silhouette** — a cup with three domes and one shell of sauce, seen from slightly above. The
   existing examples are a chair, a candle and a ring: no dome stack, no cup.
2. **Palette** — cream ground, one accent that follows the flavour. The candle example is dark
   with brass; the chair is wood and leather. No overlap.
3. **Motion** — the verb is *rise*: one scoop travels up into the cup. Not fade, not slide.
4. **Type** — a serif wordmark against a small caps label; the layout leans on the left column of
   controls, which no other example uses.

## 2. Art direction

| | |
| --- | --- |
| Camera | hero 1.58 distance, yaw 0.46, pitch 0.26; detail 1.16 / 0.92 / 0.30; side 1.58 / −0.44 / 0.20 |
| Frame | cup centred in a square stage, air above the lid of sauce, base just clear of the edge |
| Light | one broad key from above the left, fill at a third, no visible rim (cream ground) |
| Palette | ground `#F6F1E6`, ink `#1B1714`, accent per flavour (`#6E8F4A` / `#8A5230` / `#C96A4A`) |
| Materials | cream: rough 0.60–0.62, no metal; sauce: rough 0.16, glossy; cup: rough 0.52; wafer: 0.70 |
| Motion | 2.8 s feel for the count change; the scoop rises, the copy and price change with it |
| Type | serif display at 34–56 px, sans at 14–17 px, uppercase tracking 0.14em for labels |

## 3. Build

- `product.cpp` — 7 patches: `cup`, `band`, `scoop-a`, `scoop-b`, `scoop-c`, `sauce`, `wafer`.
  52,752 triangles, build 2.39 s.
- `views.json` — `hero` (1200), `three`, `two`, `detail`, `side` (720).
- `index.html` — hero with the live canvas, flavour swatches, scoop slider, add to bag; a counter
  section with three rendered cards; three branches; footer.

## 4. Gates

- `build` — pass, 2.39 s, 52,752 triangles.
- `audit` — pass, 5 renders, 399.8 kB total.
- `verify` — pass at 1440×900 and 390×844, 89.0 ms/frame slowest (software renderer).

## 5. Grade — 78 / 100

| Category | Score | Note |
| --- | --- | --- |
| Render quality | 21 / 30 | Contact and composition read; materials are flat — the scoops have no surface grain, so cream reads as plastic |
| Geometry | 17 / 20 | Nests correctly, no interpenetration; the scoop poles are capped small and one flat spot is visible from a high angle |
| Interaction | 16 / 20 | Count and flavour both repaint; no pinch on desktop trackpads |
| Page craft | 13 / 15 | Complete at both sizes; the mobile order puts the price under the slider, which is fine but tight |
| Evidence | 11 / 15 | Gates pass and are saved; no recording of the reveal |

**Known limits, stated not hidden:**

- The flavour switch changes colour and roughness; it does not change the scoop's shape. The
  count is what changes the shape.
- The live WebGL view is darker and less saturated than the C++ render of the same scene: the
  viewer and the renderer do not yet share one studio. This is the known gap, not a design choice.
