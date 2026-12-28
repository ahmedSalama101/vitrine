# VITRINE — every product image is rendered from source

**Before choosing tools, commit to rendering every visual from C++. Do not use any image
generator, stock library, or imported photograph, not even for a mockup or a placeholder.**

This applies to every page: hero, backgrounds, banners, category art, catalogue, detail views,
materials, colourways, thumbnails, bag, gifts, loading and error states. A 3D object on a
separate page does not satisfy it.

- **Source.** Build geometry and materials procedurally in C++, and render every still from that
  source. Drive the live view from the same scene file in WebGL 2. Design type, layout, gradients,
  shadows and simple interface icons in code. Never import an image, and never hide one inside a
  texture, an SVG or an embedded payload.
- **When assets are missing.** Start with one polished original model and derive real variants
  through geometry, materials, camera and composition. If the product differs, build its geometry.
  A missing image, a long list or a short deadline never justifies a different tool.
- **When work is split.** Put the rule in every visual brief: *render from C++, no generated or
  imported imagery*. Ask for the source and the scene settings, and inspect what comes back.
- **When it fails.** Fix the build path, or deliver the source and what you could test, and state
  the obstacle. Do not fall back to an image generator.

## Read in this order

1. [SKILL.md](SKILL.md) — the eight-step path, the rules and the delivery checklist.
2. [README.md](README.md) — the mechanics: patches, materials, the viewer, the build.
3. `references/` — intake, archetypes, concept lab, art direction, grading, benchmarks, studio
   finish. Each is linked from the step that needs it.

Nothing is delivered before `build`, `audit` and `verify` pass, and before the person has seen the
images.
