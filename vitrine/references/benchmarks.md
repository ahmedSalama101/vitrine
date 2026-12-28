# Benchmarks

The numbers a VITRINE build is measured against. They are deliberately concrete: a bar you cannot
check is a slogan.

Measure on the machine you control, and say which machine in the delivery note. A number from a
software renderer describes the machine, not the design.

## Renders

| Measure | Bar | Why |
| --- | --- | --- |
| Hero render, 1200×1200, 2×2 samples | ≤ 8 s | A build that takes minutes stops being iterable |
| Catalogue render, 600×600 | ≤ 2 s | Six to twelve of these run in one build |
| Total build, first project | ≤ 90 s | Longer, and the person stops waiting for it |
| One PNG at 1200×1200 | ≤ 600 KB | Above this, the page waits on images, not on the scene |
| One card image at 600×600 | ≤ 180 KB | Twelve cards must fit a phone connection |
| Triangle count, one product | 20k–120k | Below reads faceted, above costs build time for nothing |

Determinism is a bar too: the same source builds byte-identical output twice. If it does not, the
render has a time or hash dependency and cannot be audited.

## The live scene

| Measure | Bar | Why |
| --- | --- | --- |
| First frame | canvas visible at first paint | The still renders carry the catalogue; the scene carries the product |
| Frame time, 1440 px, mid-range laptop | ≤ 22 ms (45 fps) | Below that, drag feels detached from the finger |
| Frame time while dragging | ≤ 33 ms (30 fps) | Quality may drop while moving, never the size or the sheen |
| Draw calls | equal to the patch count in the C++ scene | A mismatch means the viewer and the renderer disagree |
| Time to interactive | ≤ 2.5 s on a warm cache | A store that stalls loses the reveal |

## Page

| Measure | Bar |
| --- | --- |
| Text contrast | ≥ 4.5:1 for body, ≥ 3:1 for large type |
| Swatch contrast against the page | ≥ 3:1, plus a visible selected state that is not colour alone |
| Tap targets | ≥ 44 px on a phone |
| Horizontal scroll at 390 px | none |
| Layout shift when a finish loads | 0 px |

## What the bars are for

- **A bar is a floor, not a target.** Passing every number with a flat, generic store is still a
  fail on Render quality and Composition.
- **Report the number you got.** "≈ 6 s" is a measurement. "Fast" is not.
- **Report the miss.** If the hero takes 14 s because the machine is a software renderer, say the
  number and the machine. An honest miss costs nothing; a hidden one costs the next build.

## Reference points

These are the shapes of good results, not screenshots to copy:

- a brass vessel whose highlight runs unbroken from the lip to the base, with one darker side that
  still reads;
- a leather seat where the pebble grain is visible at 600 px and disappears at 390 px, leaving a
  clean sheen;
- a ring whose band reflects a bright key lobe and a darker floor, so the metal reads as metal
  rather than grey paint;
- a reveal that finishes in under three seconds and can be reversed from wherever it is.
