---
name: vitrine
description: >-
  Build a 3D product storefront whose every image is rendered from C++ geometry, with no image
  generation and no imported photography at any stage. Use when a request asks for a product page,
  storefront, catalogue, hero image, product shot, 3D configurator, WebGL viewer, launch microsite
  or any commerce surface that must be produced from code: model the object as parametric
  surfaces, render it with the native renderer, verify the build in a real browser, and ship a live
  scene with turn, keyboard, reveal and finish switching. Do not use it for analysis-only requests,
  for a single flat graphic, or when the person explicitly wants photography, illustration or a
  page builder.
---

# VITRINE — a storefront built from code alone

**Before choosing tools, commit to rendering every visual from source. No image generator, no
stock library, no imported photograph, not even for a mockup or a placeholder.**

Every surface in the store is evaluated in C++ and rendered by `engine/render.cpp`; the same
geometry is drawn live in WebGL 2 by `engine/viewer.js`. A visual that cannot be re-rendered from
source at another angle is not part of the deliverable.

## When this fires, and when it does not

| Use it when | Do not use it when |
| --- | --- |
| The request names a product, a store, a catalogue or a product image | The request is analysis only: they asked what is wrong, not for a rebuild |
| The deliverable is a page whose imagery must exist and be reproducible | They asked for a single flat graphic, a logo or a diagram |
| The person wants to see the object turn, open, separate or change finish | They explicitly want photography, illustration, or a hosted page builder |
| An existing VITRINE project needs a new product, page or finish | The task is copywriting, pricing or checkout integration with no visual |

If the request is a store but the person only wants the idea, deliver the concept from
[references/concept-lab.md](references/concept-lab.md) and stop.

## The path

Eight steps, in order. Each one has an input, a file it writes, and a check that ends it. Do not
start a step before the previous one has its check.

### 0. Intake

Read the request in whatever language it arrives, fill the six slots, and write the one-sentence
brief. Full method: [references/prompt-intake.md](references/prompt-intake.md).

- **Writes:** the six slots and the brief, in your notes or the reply.
- **Ends when:** you can say what the object is, who it is for, which language the page is in, and
  what the visitor decides. One open question at most, asked in the person's language.
- **Reply language follows the request. The repository is always English.**

### 1. Site type

Pick one archetype: single hero, multi-finish catalogue, configurator, collection grid, detail and
exploded view, comparison, editorial lookbook, gift and bundle, launch microsite, specification
sheet. Each implies a page count, a render count and the gate that matters most:
[references/site-archetypes.md](references/site-archetypes.md).

- **Writes:** the archetype, the render list, the gate you will watch closest.
- **Ends when:** the render list is under twelve images for a first build. Above that, cut the
  archetype down before modelling anything.

### 2. Concept

Three concepts, kill two, run the uniqueness gate on the survivor: silhouette, palette, motion,
type. Then three thumbnails at 320×200 and pick the one that reads at 390 px:
[references/concept-lab.md](references/concept-lab.md).

- **Writes:** the surviving concept in four lines, and one line per killed concept.
- **Ends when:** you can state the one feature the store exists to show, without looking.

### 3. Art direction

Turn the concept into numbers the build obeys: camera per view, frame and air, key direction and
fill ratio, three colours with jobs, one sentence per material, motion verb and duration, two type
sizes. Read [references/art-direction.md](references/art-direction.md) before modelling and again
before the finish pass.

- **Writes:** `views.json` (camera and shots) and the palette used in `index.html`.
- **Ends when:** every number exists. A missing number will be invented during the build, and the
  invented one will be average.

### 4. Scene build

Write `product.cpp` (surfaces), `views.json` (shots) and `index.html` (the page). Mechanics, the
patch contract, materials and the viewer API: [README.md](README.md).

```cpp
// one patch = one surface; normal from the parameter derivatives
s.patch("body", 96, 48, 0xB08D57, 0.28, 0.9, pivot, travel, axis, angle, bodyPt);
```

- **Writes:** `product.cpp`, `views.json`, `journey.json`, `index.html`.
- **Ends when:** the hero and one variant render, and the canvas draws the same scene the renderer
  does. One surface proven end to end beats ten half-wired ones.

### 5. Build

```bash
python vitrine.py build     # compile, validate, render, write the manifest
```

- **Writes:** `generated/` — `scene.js`, `build.json`, `manifest.json`, the PNGs.
- **Ends when:** the build exits 0, twice, with identical bytes. `generated/` is output: never edit
  it by hand.

### 6. Gates

```bash
python vitrine.py audit     # prove the tree matches the build
python vitrine.py verify    # drive a real browser through journey.json
python vitrine.py serve     # preview at http://localhost:8000
```

| Gate | It refuses |
| --- | --- |
| `build` | A missing source, a duplicate or invalid id, a non-unit normal, a non-finite vertex, bad indices, an empty mesh |
| `audit` | A stale or missing render, a blank image, no antialiased edge, an untracked image or video, embedded image data, a file over budget, a build over the time budget |
| `verify` | A canvas outside the first viewport, draw calls that disagree with the C++ scene, an invisible canvas, a drag that does not turn the object, a broken finish switch, a lid that does not repaint, a missing no-WebGL fallback |

`journey.json` is the path a visitor takes. Declare the views each stage must show:

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

- **Ends when:** all three pass. A failing gate is fixed in the source. **Never weaken, skip or
  delete a check to get a pass.** The numbers behind them are in
  [references/benchmarks.md](references/benchmarks.md).

### 7. Critique loop

Score the build out of 100 against [references/grading.md](references/grading.md), then fix the two
lowest categories and re-score. Use [references/studio-finish.md](references/studio-finish.md) for
the order of the finish work: shape in grey, then light, then material, then contact, then the
small size.

- **Writes:** the score with its five-part breakdown, and the two rows you fixed.
- **Ends when:** the score is 75 or above. Below 60, return to step 2: the concept is wrong, and
  polishing the render will not save it.

### 8. Delivery

Run the checklist below. Send the evidence before calling the store shipped, and before any push
to a shared repository: the person sees the images first.

## Non-negotiables

1. **No image generation, no imported imagery.** Not for the hero, the catalogue, the thumbnails,
   the backgrounds, the bag, or the empty states. Not for a placeholder while you plan.
2. **No embedded images.** No base64 payloads, no data URIs, no `<picture>` tricks to smuggle a
   bitmap into the page. Icons may be inline SVG paths; product imagery may not.
3. **Every shipped image comes from the build.** `audit.py` compares the tree against the manifest
   and fails on anything it cannot trace to `build.py`.
4. **Nothing ships on a failed check.** Fix the source. Never weaken a check to get a pass.
5. **Read the source you run.** `build.py` compiles and executes C++ on the person's machine.

## Decide what is worth revealing

- Read the product, its identity, its options and the scope. When editing an existing store, keep
  the pages, prices, bag behaviour and the parts the person liked. If only the product changes,
  change what follows from it: materials, views, copy, data.
- Pick one detail that changes the decision. It may be an opening, a turn, a comparison, or a mark
  the use leaves behind. Do not invent a mechanism, and state the limits of the simulation.
- In a large catalogue, keep the scene specific to the selected product and the search fast.

## Build the composition

- Compare two layouts without colour first. Choose the one that makes the shape, the motion and
  the next step obvious on a phone and on a desktop.
- Derive the layout from the object and its use: a tall title beside a slender body, controls near
  the point of action, space where parts separate.
- Set the reading order with size, weight and space. For right-to-left languages set `dir="rtl"`
  and check line balance and numerals.
- Bind every option to one record: identity, renders, materials, interface colour, price,
  availability, details. Switch them together without a layout jump and ignore stale loads.

## Design motion you can control

Start with the product complete, then reveal its feature automatically or on the visitor's action.
This is one example of an open-and-reveal over 2.8 seconds; tune the rhythm to weight and purpose.

| Progress | What the visitor sees |
| --- | --- |
| 0–32% | The product enters and settles long enough to read its shape |
| 32–70% | Parts move around their own axes and the feature turns toward the camera |
| 45–90% | Secondary details follow with a short delay suited to their material |
| 90–100% | The product rests, and the most important detail stays inspectable |

- For a defined reveal, separate entry from opening. Drive the opening from `0` to `1` and reverse
  it from the current position so the product returns complete without vanishing.
- For free interaction, tie the response to gesture direction, speed and elapsed time. Let the
  motion carry after release and settle according to its material. Provide a clear reset.
- Keep flexible parts connected, joints within range, and surfaces intact from the side and back.

## Scene engineering

Unify scale, axes and pivots. Check surface orientation, edges and perspective while turning.
Precompute static occlusion where it helps and leave changing relationships to live lighting.

- One `patch` is one surface. Give each a unique id, choose segment counts by curvature, and put
  the pivot where the part really attaches.
- Normals come from the parameter derivatives. Reverse a parameter to flip the winding, never by
  negating a normal afterwards.
- Start patches off exact poles: a surface of revolution whose radius reaches zero at a sample
  produces a zero normal and stops the build. Hide the small opening under a cap instead.
- Keep the material honest: roughness and metalness describe the finish, colour describes the
  alloy or the paint. A metal with no environment to reflect reads as grey plastic.

## Interaction contract

- One finger turns with inertia, two fingers pinch to zoom, the wheel zooms, arrow keys turn,
  `+`/`-` zoom, space opens and closes, `R` resets. The canvas keeps a visible focus ring and a
  text alternative.
- `prefers-reduced-motion` starts on a still frame and lets every state change happen without an
  automatic animation.
- Without WebGL 2 the page shows the rendered hero, and the catalogue still works. This is why the
  render is never optional.
- Keep scrolling free on touch: the canvas takes the gesture, the page keeps the scroll outside it.

## Make the bag a continuation of the product

- Give the main pages shareable titles that support back and forward. Show short details in place
  rather than in a chain of modals.
- On add, update the count immediately and announce the result in one short line with a link to
  the bag. Keep the selection when the visitor returns.
- Give the bag a job specific to the product: arrange a box, review an engraving, compare saved
  setups. Show the chosen version, quantities and total clearly.
- One data record drives the preview, the counter and the total. Give each option combination its
  own identifier. Respect the existing checkout path and label any simulated payment.

## Delivery checklist

Nothing is delivered until every line is true and the evidence exists.

- [ ] `build`, `audit` and `verify` pass, and their output is saved with the delivery.
- [ ] The build is deterministic: run twice, identical bytes.
- [ ] Every shipped image traces to `build.py`, listed in `manifest.json` with a size and a hash.
- [ ] Screenshots from the running page at 1440 px and at 390 px, including the reveal.
- [ ] The canvas is in the first viewport at both sizes, and the drag, pinch, keyboard and finish
      controls all work.
- [ ] Reduced motion and the no-WebGL fallback both leave a complete, usable page.
- [ ] The bag, the count and the total agree with the selection; a simulated checkout is labelled.
- [ ] Copy is in the visitor's language; the repository is in English.
- [ ] The score from [references/grading.md](references/grading.md) is 75 or above, with its
      five-part breakdown and the two lowest rows named.
- [ ] The limits are stated: what is simulated, what was not tested, which machine the
      measurements came from.
- [ ] The person has seen the images before anything was pushed to a shared repository.

## Failure modes to name, not hide

- A surface that will not render: report the patch and the failing invariant, do not swap in a
  picture.
- A missing compiler: report the environment and the exact command, do not fake a render.
- A slow scene: report the measurement and the budget you targeted.
- A design the person has not seen: send the screenshots before calling the store shipped.
- A gate that will not pass: report which check, on what, and what you tried. Do not lower it.
