# Concept lab

The step between reading the request and writing `product.cpp`. Its job is to kill the generic
idea before it costs a build.

A storefront is generic when its layout, its palette and its motion could carry a different
product without anyone noticing. That is the failure this file exists to prevent.

## 1. Write the brief as one sentence

> The visitor sees ___ complete, then ___ happens, so they can decide ___.

Write three versions. Not three layouts: three different **decisions the visitor makes**. If all
three end in "so they can decide to buy it", you have one concept and two restatements.

## 2. Draft three concepts, then kill two

Each concept is four lines:

```
NAME        two words, no adjectives
OBJECT      what the visitor sees first, and at what size
REVEAL      what moves, what stays still, how long
DECISION    what the visitor can now decide that they could not before
```

Kill a concept when any of these is true:

- the reveal could be replaced by a caption without losing anything;
- the object would look the same in any other store of the same category;
- the concept needs a second product to make sense, and the request named one;
- the motion exists to fill time rather than to show a property of the object;
- you cannot name the one feature it is built to show.

Keep the survivor. Write down why the other two died, in one line each. That line is what stops
you from drifting back to them mid-build.

## 3. The uniqueness gate

Run all four checks before modelling. Each is a yes or no.

1. **Silhouette.** Draw the outline of the composition from memory, in one colour. Could a
   competitor's store produce the same outline? If yes, change the composition, not the colour.
2. **Palette.** Name the three colours and where each one sits. If the palette would work for a
   different category unchanged, it is a template palette.
3. **Motion.** Describe the reveal in one verb. If the verb is "fade", "slide" or "appear", it is
   a transition, not a reveal.
4. **Type.** The wordmark and the product name must not be interchangeable with another product's.
   If swapping the words leaves the layout untouched, the layout is not doing work.

Two noes is a concept problem. Three is a rebuild of the idea, not of the code.

## 4. Turn the survivor into art direction

The art direction is the set of numbers the build will obey. Write it into
[art-direction.md](art-direction.md) terms, and keep it short enough to check:

- camera: distance, yaw, pitch, lens feel, per view;
- frame: what sits at the centre, what is cropped, how much air above and below;
- light: key direction and size, fill ratio, whether a rim exists at all;
- palette: three colours with their jobs, plus the background;
- material: one sentence per material, describing the highlight shape, not the colour;
- motion: the verb, the duration, what stays still;
- type: two sizes, one weight, the case, the tracking.

If a number is missing, the build will invent one, and the invented one will be average.

## 5. Sketch before you model

Three thumbnails, 320×200, in flat grey and one accent. No text, no detail, no shading.

- one with the object centred and large;
- one with the object off-centre and the type carrying the left;
- one with the object cropped, entering the frame.

Pick the one that makes the reveal obvious at 390 px. If none does, the reveal is too small a
part of the composition: change the reveal or change the crop, not the palette.

## 6. Hand-off into the build

Before the first line of `product.cpp`, you should be able to answer these without looking:

- the one feature the store exists to show;
- the camera numbers for the hero and for one side angle;
- the verb of the reveal and its duration;
- the three colours and their jobs;
- the archetype in [site-archetypes.md](site-archetypes.md) and the render count it implies.

If any answer is missing, stay here. Modelling a concept you cannot state is the most expensive
way to discover it was generic.
