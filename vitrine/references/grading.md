# Grading

A storefront is graded out of 100 before it is called delivered. Score it yourself, honestly, and
put the number and the breakdown in the delivery note. A score without a breakdown is a mood.

**Ship at 75 or above. Between 60 and 74, fix the two lowest categories and re-score. Below 60,
the concept is wrong: go back to [concept-lab.md](concept-lab.md).**

## Render quality — 30

| Points | Check |
| --- | --- |
| 8 | **Light.** One readable key, a fill that keeps the dark side alive, no clipped highlights, no crushed black that swallows the form |
| 8 | **Material.** Every material is identifiable by its highlight shape alone: continuous band on metal, broad sheen on fabric, tight break on glaze, grain visible at 390 px |
| 5 | **Contact.** The object sits on something. A shadow or occlusion under each part that touches the ground, softer as it spreads |
| 5 | **Composition.** Frame by mass, not bounding box. The one feature is the largest, best-lit thing in the frame |
| 4 | **Consistency.** Every variant shot from the same camera, exposure and light. A comparison that changes two variables scores 0 here |

## Geometry — 20

| Points | Check |
| --- | --- |
| 6 | **Surfaces.** No poles, no flipped winding, no non-finite vertex, no visible seam where two patches meet |
| 5 | **Pivots.** Each moving part turns where it attaches; no part floats during the reveal |
| 5 | **Silhouette.** Rounded in proportion to size; edges hold at 390 px; no interpenetration at any progress |
| 4 | **Scale.** The object's proportions agree with the copy, the dimensions and the price band |

## Interaction — 20

| Points | Check |
| --- | --- |
| 5 | **Turn.** Drag turns with inertia and settles; the object never spins past a plausible stop |
| 6 | **Reveal.** Driven from 0 to 1 and reversible from the current position; the object never vanishes and reappears |
| 4 | **Finishes.** One record drives render, interface colour, price and availability; no stale load |
| 5 | **Access.** Keyboard, focus ring, text alternative, reduced motion, no-WebGL fallback that leaves a usable page |

## Page craft — 15

| Points | Check |
| --- | --- |
| 5 | **Type.** Two sizes, one weight, a clear reading order; the product name is not interchangeable with another product's |
| 5 | **Layout.** Complete at 1440 px and at 390 px; the price and the primary action stay close to the thumb |
| 5 | **Copy.** In the visitor's language, concrete, no filler; the repository stays English |

## Evidence — 15

| Points | Check |
| --- | --- |
| 4 | **Manifest.** Every shipped image traces to `build.py` with a size and a hash |
| 4 | **Gates.** `build`, `audit` and `verify` pass, and their output is in the delivery |
| 3 | **Screenshots.** Taken from the running page at both sizes, including the reveal |
| 4 | **Limits.** What is simulated, what was not tested, what the measurement was taken on |

## How to score

1. Score each row from the evidence, not from memory: open the screenshots, read the gate output.
2. A row that cannot be checked scores 0. "Looks fine" is not a check.
3. Write the breakdown as five numbers and the two lowest rows named.
4. If a single row is 0 in Render or Geometry, cap the total at 70 regardless of the rest.

## Common score traps

- **Full marks for a pretty hero and nothing else.** Render quality without Evidence is a demo.
- **Interaction scored from the code.** Score it from a recording or a driven browser run.
- **Consistency scored across different cameras.** Same camera, or the row is 0.
- **Limits written as a boast.** "Tested on a software renderer" is a limit, not a feature.
