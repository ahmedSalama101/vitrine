# Site archetypes

Ten shapes a VITRINE storefront takes. Pick one before modelling: the archetype decides the page
count, the number of renders, the interaction and the gates that matter.

Read the request against this list. If two fit, pick the one that makes the reveal do more work,
and say why in one line.

## 1. Single hero

One product, one page, one reveal. The whole page exists to make one object believable.

- Renders: hero at 1440 and 390, one side angle, the reveal at three moments.
- Interaction: turn, open or separate, one finish.
- Gates that matter: canvas in the first viewport, no-WebGL fallback, frame budget.
- Fails when: the page needs scroll to earn its length and has nothing to say after the hero.

## 2. Multi-finish catalogue

One object, three to six finishes, one record per finish.

- Renders: one per finish from the same camera, plus a shared side angle.
- Interaction: swatch switching with no layout jump; the count and the price follow.
- Gates that matter: every finish renders, no stale load, contrast on every swatch.
- Fails when: the finishes differ only in hue, or the camera moves between them.

## 3. Configurator

The visitor assembles a variant: size, material, engraving, module.

- Renders: the base, each option, and one combined state per axis.
- Interaction: one record drives preview, counter and total; each combination has its own id.
- Gates that matter: option combinations resolve, no impossible state, the total matches.
- Fails when: options change the model but not the copy, or the camera jumps per option.

## 4. Collection grid

Six to twelve products, one scene, one consistent frame.

- Renders: one per product at card size and one at detail size.
- Interaction: the scene stays specific to the selected product; search stays fast.
- Gates that matter: every card image traces to the build, cards survive at 390 px.
- Fails when: the grid is a wall of identical objects with different names.

## 5. Detail and exploded view

The object comes apart to explain how it is made or how it works.

- Renders: complete, start of separation, widest extension, final pose.
- Interaction: progress from 0 to 1 and back from the current position.
- Gates that matter: no interpenetration at any progress, joints stay connected.
- Fails when: parts fly without a pivot that matches where they attach.

## 6. Comparison

Two or three variants held in one frame so the difference is the content.

- Renders: the reference and each alternative from the same camera, same light, same size.
- Interaction: switch one variable, hold the rest.
- Gates that matter: identical camera and exposure across the set.
- Fails when: the comparison changes more than the variable it claims to isolate.

## 7. Editorial lookbook

The store reads like a magazine page: type, sequence, one product at a time.

- Renders: wide and tall crops of the same scene, three to five moments.
- Interaction: scroll drives the sequence; the canvas does not steal the scroll.
- Gates that matter: reading order at both sizes, type contrast on every background.
- Fails when: the layout is generic enough to hold any product.

## 8. Gift and bundle

Several objects, one box, one price.

- Renders: the set, each item, the packed state.
- Interaction: add or remove items, the box and the total follow.
- Gates that matter: every combination has a render or a stated limit.
- Fails when: items are listed but never shown together.

## 9. Launch microsite

One object, one idea, a short page with a countdown or a story.

- Renders: hero, two editorial moments, one detail.
- Interaction: a single strong motion, then rest.
- Gates that matter: the motion is reversible and reduced-motion safe.
- Fails when: the story needs copy to explain a picture that does not carry it.

## 10. Specification sheet

Trade buyer, dimensions, tolerances, finishes, quantities.

- Renders: orthographic front, side and top, plus one material close-up.
- Interaction: minimal; a finish switch and a dimension overlay.
- Gates that matter: numbers agree with the model, orthographic views are truly orthographic.
- Fails when: the drawing disagrees with the render.

## Choosing in one line

State the archetype, the number of renders it needs, and the gate you will watch closest. If the
count of renders is above twelve for a first build, cut the archetype down before modelling.
