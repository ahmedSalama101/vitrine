# Prompt intake

Read the request before you read a single line of C++. This file turns a sentence in any
language into a brief you can build against.

## 1. Two rules that never bend

- **The language of the request is the language of the reply.** Answer in the language the person
  wrote in: Egyptian Arabic, Gulf Arabic, Levantine, Chinese, Japanese, Korean, Hindi, Turkish,
  Indonesian, Spanish, French, German, Portuguese, Russian, or a mix inside one sentence.
- **English is the language of the repository.** Every file, identifier, comment, commit message
  and document is English, whatever the conversation uses.

## 2. Read intent, not vocabulary

Local terms are product intent, not words to translate literally.

| The person wrote | It is not | It is |
| --- | --- | --- |
| «عايز متجر يفتح» | a door | an opening reveal |
| «حاجة تتبهرج» | jewellery | ornament, a surface detail worth showing |
| «سايت شيك» | a cheque | a premium, quiet composition |
| «المنتج يبان غالي» | an expensive price | narrow key, low fill, a strong specular break |
| "make it look handmade" | a craft marketplace | asymmetry, uneven depth, a softer roughness |
| "商品页要能旋转" | a video | a live WebGL turn driven by the same scene file |

When a term could change the product, ask one short question in the person's language. When it
cannot, decide and say what you decided.

## 3. Classify the request

- **Analysis only.** They asked what is wrong, or what to change. Answer with the diagnosis and
  the options. Do not rebuild the store.
- **One surface.** A single page, banner, hero or product shot. Build that, and the source behind it.
- **A store.** Several pages, a catalogue, a bag. Name every place that needs a visual before you
  start, and say where each image comes from.
- **A skill or a process.** They want the method, not the artefact. Answer with the method.

A "store" never implies a photo shoot. A "hero image" never implies a photograph.

## 4. Fill these six slots

Write them down before modelling. Missing slots are the reason a build drifts.

1. **Product** — what the object is, its material, its one feature worth revealing.
2. **Type** — which archetype in [site-archetypes.md](site-archetypes.md).
3. **Audience and price band** — decides density, type size, motion length.
4. **Language and direction** — reply language, page language, `dir="rtl"` when it applies.
5. **Reveal** — what the visitor sees complete, then what happens, so they can decide something.
6. **Constraints** — existing pages to keep, prices, bag behaviour, deadline, hardware.

Slots 1, 4 and 5 are load-bearing. If one is unknown and cannot be inferred from the request or
the existing project, ask one question that covers all three at once.

## 5. The one-sentence brief

> The visitor sees ___ complete, then ___ happens, so they can decide ___.

If you cannot fill all three blanks from the request, you have a concept problem, not a modelling
problem. Take it to [concept-lab.md](concept-lab.md).

## 6. Reply shape

Short and concrete, in the person's language:

- what you built, in one line;
- what to try first, in one line;
- what is still open or simulated, in one line;
- the evidence: build output, screenshots, the manifest.

No progress narration. No apology. No menu of options you did not evaluate.
