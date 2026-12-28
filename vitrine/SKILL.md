---
name: vitrine
description: >-
  Build a 3D product storefront whose imagery is rendered from C++ geometry, with no image
  generation at any stage. Use when a request involves a product page, storefront, catalogue,
  hero image, product photography, 3D configurator, WebGL viewer, or any commerce surface that
  must be produced from code: model the object as parametric surfaces, render it with the native
  renderer, verify the build, and ship a live scene with touch, keyboard and finish switching.
---

# VITRINE — a 3D storefront built from code alone

**Before choosing tools, commit to rendering every visual from source. Do not use any image
generator, stock library, or imported photograph, not even for a mockup or a placeholder.**

Every surface in the store is evaluated in C++ and rendered by `engine/render.cpp`; the same
geometry is drawn live in WebGL 2 by `engine/viewer.js`. A visual that cannot be re-rendered from
source at another angle is not part of the deliverable.

## Prompt intake (any language)

The request may arrive in any language, including dialects, code-switching, and local technical
slang. Two rules, both mandatory:

- **The language of the request is the language of the reply.** Answer the person in the language
  they wrote in, including Egyptian Arabic, Gulf Arabic, Chinese, Japanese, Hindi, Russian,
  Spanish, Turkish, Indonesian, or a mix.
- **English is the language of the repository.** Every file, identifier, comment, commit message,
  document, and README is written in English, whatever language the conversation uses.

Read local terms as product intent, not as words to translate literally. "عايز متجر يفتح" is a
request for an opening reveal, not for a door; "حاجة تتبهرج" is a request for ornament, not for
jewellery. If a term could change the product, ask one short question in the user's language.

| Prompt | What it asks for | What you build |
| --- | --- | --- |
| «عايز متجر لمزهرية نحاسية تفتح غطاها» | A lidded vessel whose lid lifts on interaction | One revolved surface plus a lid patch with travel on Y, and an open control |
| «محتاج براند بتاع عطور، سايت شيك» | A perfume storefront with a premium feel | A flacon patch set, a glass material, a dark stage, three finishes |
| "a storefront for a coffee grinder, warm" | A grinder, warm palette | Body, hopper and crank as patches; a crank angle tied to a slider |
| «الموقع بطيء ومش عاجبني» | Performance and feel | Measure frame time, cut triangle count, drop the shadow resolution only while moving |
| "quiero que el frasco gire y cambie de color" | Rotation plus finish switching | Inertia rotation, `setColors`, and one swatch per finish |
| "商品页要能旋转，颜色能换" | Rotation and finish switching | The same interaction contract, with the page copy in the user's language |
| «خلي المنتج يبان غالي» | A premium read | Narrow key light, low fill, a strong specular break, no flat ambient |
| "make it look handmade" | Irregularity, warmth | Slight asymmetry in the profile, uneven flute depth, a softer roughness |

Whatever the language, the reply is short and concrete: what was built, what to try, and what is
still open. The repository stays English.

## Non-negotiables

1. **No image generation, no imported imagery.** Not for the hero, the catalogue, the thumbnails,
   the backgrounds, the bag, or the empty states. Not for a placeholder while you plan.
2. **No embedded images.** No base64 payloads, no data URIs, no `<picture>` tricks to smuggle a
   bitmap into the page. Icons may be inline SVG paths; product imagery may not.
3. **Every shipped image comes from the build.** `audit.py` compares the tree against the manifest
   and fails on anything it cannot trace to `build.py`.
4. **Nothing ships on a failed check.** If `build`, `audit` or `verify` fails, fix the source. Never
   weaken or delete a check to get a pass.
5. **Read the source you run.** `build.py` compiles and executes C++ on the user's machine.

## Working sequence

1. **Read the request.** If it asks for analysis, give analysis only. If it asks for a store,
   list every place that needs a visual and name the source of each before you start. A "store"
   never implies a photo shoot.
2. **Model the first product.** Write `product.cpp`, define its views in `views.json`, run
   `python vitrine.py build`, and prove the hero and one variant render before expanding.
3. **Make the scene live on first paint.** The canvas is visible immediately, the still renders
   carry the catalogue, and every finish change updates from one record. Never replace the
   first-screen check with a deep link or a screenshot of another page.
4. **Test to the end.** Walk the catalogue, the detail and the bag; trace every image back to its
   inputs. A compiled C++ file or a single WebGL frame is not evidence.
5. **Deliver with evidence.** Source, build command, asset manifest, the verification output, and
   screenshots taken from the running page. State any exception plainly.

## Decide what is worth revealing

- Read the product, its identity, its options and the scope. When editing an existing store, keep
  the pages, prices, bag behaviour and the parts the user liked. If only the product changes,
  change what follows from it: materials, views, copy, data.
- Complete this sentence before modelling: *"The visitor sees ___ complete, then ___ happens, so
  they can decide ___."* Pick one detail that changes the decision. It may be an opening, a turn,
  a comparison, or a mark the use leaves behind. Do not invent a mechanism, and state the limits
  of the simulation.
- In a large catalogue, keep the scene specific to the selected product and the search fast. If
  the request is only a concept, deliver a concept.

## Build the composition

- For a new project compare two layouts without colour first. Choose the one that makes the shape,
  the motion and the next step obvious on a phone and on a desktop. If the logo and the product
  could be swapped into another project without the design changing, the composition is generic.
- Derive the layout from the object and its use: a tall title beside a slender body, controls near
  the point of action, space where parts separate. Place navigation where the visitor needs to
  switch something, and keep the bag count visible.
- Set the reading order with size, weight and space. For right-to-left languages set `dir="rtl"`
  and check line balance and numerals. On a phone, reorder the scene and its controls around the
  thumb, keeping the price and the primary action close.
- Name the product and the selected option, write a short sensory line, and let the swatch colour
  tie the interface to the finish with a clear selected state and readable contrast. Leave room for
  the motion path and delete ornament that competes with it.
- Bind every option to one record: identity, renders, materials, interface colour, price,
  availability, details. Switch them together without a layout jump and ignore stale loads. For
  partial customisation, hold the other parts fixed so the comparison stays fair.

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
  it from the current position so the product returns complete without vanishing. When switching a
  finish, replay only what shows the difference, and keep the comparison angle where it helps.
- For free interaction, tie the response to gesture direction, speed and elapsed time. Let the
  motion carry after release and settle according to its material. Provide a clear reset. If an
  action cannot behave plausibly, show a re-try instead.
- Keep flexible parts connected, joints within range, and surfaces intact from the side and back.
  In a comparison, change one variable and hold the reference. Play sound only on an explicit act.

## Scene engineering

Unify scale, axes and pivots. Check surface orientation, edges and perspective while turning.
Precompute static occlusion where it helps and leave changing relationships to live lighting.
Implement one surface from source to screen before generalising.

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

## Finish pass

Run a studio pass before delivery. In an existing project keep a reference shot and hold identity,
behaviour and price unless asked to change them. See [references/studio-finish.md](references/studio-finish.md).

1. **Fix the comparison shots.** Capture the start, mid-motion and result with the same camera,
   option, size and timing before and after. Include one side angle.
2. **Shape first.** Check the silhouette with a neutral material before colouring it. Round edges
   in proportion to size, fix interpenetration and gaps at joints, and pin details to the surface.
3. **Light the volume.** Start with one broad key from above the side, add a weaker fill that
   reveals the dark side, then a rim that separates the edges from the background. Keep the
   highlight off the most important surface detail, and protect it from clipping.
4. **Distinguish materials.** Define colour, roughness, highlight shape, detail scale and response
   to motion per material. A turned metal shows a continuous band; fabric shows a broad soft sheen.
5. **Anchor the weight.** Show contact shading under added parts and inside the box. Keep fine
   static shading separate from the changing shadow when parts separate.
6. **Unify the images.** Produce the state images, thumbnails and alternatives from the same
   finished scene. Check edges and transparency after compression.
7. **Keep it smooth.** Measure frame time while interacting. Cut the most expensive stage first,
   and restore quality when the scene is still, without a jump in size or a flicker in the sheen.

## Make the bag a continuation of the product

- Give the main pages shareable titles that support back and forward. Show short details in place
  rather than in a chain of modals.
- On add, update the count immediately and announce the result in one short line with a link to
  the bag. Keep the selection when the visitor returns.
- Give the bag a job specific to the product: arrange a box, review an engraving, compare saved
  setups. Show the chosen version, quantities and total clearly, and offer edit, remove, drag
  alternatives and a review before confirmation.
- One data record drives the preview, the counter and the total. Give each option combination its
  own identifier. Respect the existing checkout path and label any simulated payment.

## Build and verification gates

```bash
python vitrine.py build     # compile, validate, render, write the manifest
python vitrine.py audit     # prove the tree matches the build
python vitrine.py verify    # drive a real browser through journey.json
python vitrine.py serve     # preview at http://localhost:8000
```

| Gate | It refuses |
| --- | --- |
| `build` | A missing source, a duplicate or invalid id, a non-unit normal, a non-finite vertex, bad indices, an empty mesh |
| `audit` | A stale or missing render, a blank image, no antialiased edge, an untracked image or video, embedded image data, a file over budget, a build over the time budget |
| `verify` | A canvas outside the first viewport, draw calls that disagree with the C++ scene, an invisible canvas, a drag that does not turn the object, a broken finish switch, a lid that does not repaint, a missing no-WebGL fallback |

`journey.json` is the path a visitor takes. Declare the views each stage must show; the checker
follows the path and proves every image came from the build.

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

Set `VITRINE_PERF_BUDGET_MS` to turn the frame-time report into a hard gate on hardware you
control. On a software renderer the number describes the machine, not the design; report it as
measured and say so.

## Quality gates before you call it done

- Every visible image traces to `build.py`; the manifest lists it with a size and a hash.
- The live scene is on screen at first paint, at 1440 px and at 390 px, and the drag, pinch,
  keyboard and finish controls all work.
- Reduced motion and the no-WebGL fallback both leave a complete, usable page.
- The bag, the count and the total agree with the selection, and the checkout is labelled if it is
  a demonstration.
- Copy is in the visitor's language; the repository is in English.
- The build is deterministic: running it twice produces identical bytes.
- `build`, `audit` and `verify` pass, and their output is part of the delivery.

## Failure modes to name, not hide

- A surface that will not render: report the patch and the failing invariant, do not swap in a
  picture.
- A missing compiler: report the environment and the exact command, do not fake a render.
- A slow scene: report the measurement and the budget you targeted.
- A design the user has not seen: send the screenshots before calling the store shipped.
