# Studio finish

A checklist for making a rendered product look made rather than modelled. Use it when setting up
a scene or diagnosing why a shot feels wrong.

## Work from a fixed frame

Decide which feature the buyer must notice first. Fix the variant, lens, distance, background and
motion timing. Keep reference images of the complete state, the start of separation, the widest
extension and the final pose. Test a different background brightness before changing a material
colour. Change one variable per attempt and compare at the size the image is actually shown.

## Order of work

1. **Read the shape in grey.** Move one broad source across the edges. If the highlight breaks at an
   unintended seam, check surface orientation and whether vertices meet. Put each part's pivot at
   the point where it really attaches.
2. **Separate light from colour.** Work in linear space, keep colour images separate from roughness
   and direction maps, and convert once on the way to the screen. Watch for lost detail in the red
   channel of saturated products.
3. **Start with one broad key from above the side.** Aim its reflection away from the type and the
   most important detail. Raise the fill until the dark side reads while the volume still holds.
   Use a limited rim only when the product merges with the background. Check the shot from both
   sides so the edge never reads as a drawn white line.
4. **Decide contact.** Distinguish the parts that move from the areas that stay occluded. Precompute
   fine ambient occlusion where it helps; use a moving shadow for changing relationships. Do not pin
   a lid's shadow inside a box if the lid will lift. Adjust shadow-map offset gradually to avoid
   acne or a shadow that detaches from the object.
5. **Add fine detail last**, after volume and light are right. Separate broad colour variation from
   small relief and manufacturing marks. Tie them to the object's scale, and watch for shimmer when
   the image is scaled down. Filter or reduce detail that falls below a pixel.
6. **Take the catalogue shots after the final change** to geometry and materials. Use one angle and
   one size for every variant. Check the edges on a dark and a light background, then rebuild the
   standalone variant and the source bundle if they are part of the delivery.

## Material differences

| Material | What should be visible | Defect worth fixing |
| --- | --- | --- |
| Polished or brushed metal | Environment gradient along the edges, a clear turning direction | A flat white spot, or metal that looks painted grey |
| Glass and bottles | Reflection that changes with angle, thickness at the lip, a readable label | Edges that vanish while turning, or a background that tints the liquid |
| Liquid in a vessel | Lags the vessel, returns to level as the wave damps, holds its volume | Liquid turning as a solid block, wall penetration, colour changing in one step |
| Fabric and leather | Broad sheen, grain or fibre at the right scale, folds that start where it is pulled | Drawn folds that slide, or a surface that looks wet |
| Paper and boxes | Paper thickness under the object, an edge shadow | A box that reads as a flat layer, or parts that float |
| Baked or fried food | Quiet variation in browning, pores of uneven depth | Uniform random noise, or every edge burnt |
| Sauce and cream | Continuous sheen following the curve, a softer cream edge, a neck that narrows before the drop | Conical drops, separate threads, one viscosity for every component |

## During motion

- Pin the ends of flexible parts in each part's local coordinates. Recompute contact positions every
  frame and keep a thread's cross-section perpendicular to its path where it bends. Check the base
  from the side so no end reads flat.
- Separate body motion from material response. In a blend, move the colour boundary with the flow,
  then soften the differences. Test a light gesture, a fast one and a sudden stop. Watch the trail
  from start to rest at two different frame rates.
- Test reversing direction before the motion completes, switching quickly between two options, and
  leaving the pointer during a drag. The scene must settle on the visitor's last choice.
- Move the light with the pointer within a limited range. Keep the light cue independent of the
  visitor's manual rotation. Show the same still state under reduced motion and allow opening and
  closing immediately.

## Measuring cost

Compare frame time during interaction before and after the finish pass on the same machine. Watch
the slowest frames at a switch and at the first appearance of a material, not only the average. At
60 fps the frame budget is about 16.7 ms; at 30 fps about 33.3 ms. Pick a target that suits the
device, test the weakest device you have, and say plainly when the test used a simulated phone
viewport.

If drawing is slow, measure geometry, shading, shadow and screen resolution first, then fix the
most expensive stage. Shadow sample count or render resolution can drop during motion and return at
rest. Keep layout dimensions fixed. Stop the loop when the scene is still, and never let a late
asset load delay the first interaction.

## Delivery standard

Compare the original and the result at the same moment and the same size. Accept the change when
the intended detail is clearer, the product identity is preserved, the type, price and button stay
legible, and the interaction stays smooth without disappearing or overlapping. Record what was
tested and what could not be, and never claim real-device performance from a simulated viewport.
