# Art direction

The file that decides whether a render is good. Read it before modelling, again before the finish
pass, and once more before you call the store done.

A render passes when a buyer would believe the object exists, and a designer could re-shoot it from
another angle. Anything short of that is a model, not a product.

## 1. Set the shot before you touch the material

- **One feature first.** Name the thing the buyer must notice: the fluting, the lip, the liquid
  line, the hinge. Everything else serves it.
- **Fix the frame.** Camera distance, yaw, pitch, background and the moment of the animation stay
  constant across every variant, so a comparison means something. Store those values in
  `views.json`, not in your head.
- **Frame by mass, not by bounding box.** Leave less air above than below on a tall object, and
  keep the base just clear of the lower edge. A product that floats in the middle of the canvas
  reads as a sketch.
- **Keep one reference set.** Full state, start of separation, widest extension, final pose, plus
  one side angle. Re-shoot the same four after every material change.
- **Check the small size.** A render is usually seen at 390 px wide in a card. If the silhouette and
  the material break disappear there, the shot is wrong, not the screen.

## 2. Separate light from colour

Colour tells you what the object is made of; light tells you what shape it is. Mixing them is the
most common reason a render looks like plastic.

- Work in linear space, convert once at the end. Never brighten a colour to fake light.
- One broad key from above and to the side, a fill at roughly a third of the key, and a rim only
  when the object merges into the background. If the rim is visible as a line, it is too strong.
- Keep the highlight off the most important surface detail. Move the light, not the detail.
- Protect the extremes: no channel at 255 for more than a few pixels, no black area that swallows
  the form. The filmic curve should be doing the compression, not your colour choice.
- Metal needs something to reflect. A metal with a flat environment reads as grey paint: give the
  studio a bright key lobe, a soft fill and a darker floor.
- Glass needs contrast behind it, not brightness. A bright backdrop erases the edges.
- Judge on a neutral grey card first, then on the real background.

## 3. Materials

| Material | What must be visible | Defect that means stop |
| --- | --- | --- |
| Turned or brushed metal | A continuous reflection band that follows the curvature, a clear direction of turning, grooves that read in the silhouette | Flat white spot, grey paint look, grooves visible only as colour stripes |
| Polished metal | Sharp environment shapes, a crisp horizon line, edges that stay crisp while rotating | Blurred reflection everywhere, or a mirror with no environment to show |
| Glass and bottles | Thickness at the lip, a reflection that shifts with angle, a readable label, the far wall visible through the near one | Edges vanishing at some angles, liquid tinted by the backdrop, no refraction at all |
| Liquid in a vessel | Level surface, lag behind the vessel, wave that damps, constant volume, a meniscus at the wall | Liquid turning as a solid block, wall penetration, volume changing with motion |
| Fabric and leather | Broad sheen, grain or fibre at the right scale, folds that begin where it is pulled | Drawn folds that slide, uniform noise, a wet-looking surface |
| Paper and board | Edge thickness, a soft contact shadow under the object, slight surface irregularity | A box that reads as a flat card, parts floating without contact |
| Food, baked or fried | Uneven browning, pores of varying depth, a matte-to-glossy gradient where fat settles | Uniform random noise, burnt edges on every face, plastic saturation |
| Sauce and cream | A continuous sheen that follows the curve, a softer edge for cream, a neck that narrows before a drop | Conical drops, detached threads, one viscosity for every component |

Roughness and metalness are the material; colour is the alloy or the paint. Change colour for a
variant, change roughness for a different finish, and never both when you are trying to prove a
comparison.

## 4. Motion

Motion must mean something. A rotation that reveals nothing is decoration, and decoration is what
makes a store feel cheap.

- **One meaningful move per view.** An opening that shows the inside, a separation that shows the
  parts, a pour that shows the level. If the visitor cannot name what they learned, cut the move.
- **Timing.** Entry 400–700 ms, a reveal 700–900 ms, a finish change 180–260 ms. Longer than a
  second feels slow on a phone; shorter than 150 ms reads as a jump cut.
- **Easing.** Enter with a decelerating curve, leave with an accelerating one, and never animate
  two properties with the same curve when one of them is a camera move.
- **Inertia.** After a drag, decay the velocity to about 3% within a second, and stop completely.
  Cap the angular speed so a flick cannot spin the object past recognition.
- **Reversal.** Reversing mid-animation must start from the current value, not from the end. The
  object never snaps back to a keyframe.
- **Reduced motion.** With `prefers-reduced-motion`, land on the final state with no automatic
  movement and keep every state reachable.
- **Idle.** Stop the loop when nothing moves. A permanent `requestAnimationFrame` on a still scene
  is a battery bug, not polish.

## 5. Frame budget

Measure, do not guess. `view.bench(n)` forces the GPU to finish and returns the average frame time.

| Target | Budget per frame | Where it goes |
| --- | --- | --- |
| 60 fps desktop | 16.7 ms | 12 ms draw, 4 ms everything else |
| 30 fps low-end mobile | 33.3 ms | 24 ms draw, 9 ms everything else |
| Interaction ceiling | 50 ms | Beyond this the gesture feels detached from the object |

- Budget the scene, not the machine: under 200 k triangles for a product page, under 60 draw calls,
  one shadow pass, shadow map 1024² while moving and 2048² at rest.
- Resolution is the cheapest lever: drop the device pixel ratio to 1.5 during motion and restore it
  at rest, without changing layout size.
- If it is still slow, measure geometry, shading, shadow and fill separately, then fix the largest.
  Never claim smoothness from a simulated viewport; say what you measured and where.

## 6. The page around the render

The render is half the product. The page carries the other half.

- One type scale, three sizes at most, and a clear step between the product name, the price and the
  supporting copy. If everything is 16 px, nothing is important.
- Space is the design. A premium page has fewer elements and more room around them than a cheap one.
- The primary action is the only filled button on the screen. Everything else is quiet.
- The swatch is a colour chip with a readable selected state, not a word. Keep the label beside it.
- Copy is specific: what the object is, what it is made of, what the interaction reveals. No
  adjectives that could describe any product.
- The hero render is the strongest image in the set: the best angle, the highest sample count, the
  largest size. Never let a thumbnail be sharper than the hero.

## 7. Acceptance before delivery

Ship only when every line is true.

- [ ] The silhouette reads at 390 px, and the material reads at 1440 px.
- [ ] Every view in `views.json` uses the same camera family and the same background.
- [ ] No channel clipping, no crushed shadow, no flat grey metal, no glass without contrast.
- [ ] One meaningful motion per view, reversible, with reduced-motion handled.
- [ ] The live view and the rendered PNG agree on colour and light within a visible tolerance.
- [ ] Frame time measured and reported; the slowest device named.
- [ ] The page has one filled action, one type scale, and space around the product.
- [ ] Every image traces to `build.py`; `audit` and `verify` pass.
- [ ] Screenshots of the running page are part of the delivery.

## 8. Anti-patterns

- A turntable spin with no purpose, on a loop, forever.
- Three renders of the same angle in different colours, called a catalogue.
- A metal object lit by a single directional light with no environment.
- A white background with a white product and a shadow added to fake contact.
- Motion longer than a second on a phone, or a camera move that outruns the object.
- A "premium" page built from a gradient, a serif font and a lot of uppercase.
- A screenshot of a mockup presented as the build.
