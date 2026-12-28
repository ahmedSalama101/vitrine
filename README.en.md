<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: interactive 3D stores built from code alone" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md"><b>English</b></a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# Vitrine: interactive 3D stores, built from code

Vitrine is a skill for coding agents. You attach it, describe a store in one line, and it writes the product as geometry in C++, renders the images with its own engine, and gives you a page where the product turns, opens and changes colour in WebGL 2.

No image generator, no stock photo, no 3D editor. Every pixel comes from code in this repository.

## Contents

1. [What Vitrine is](#what)
2. [Live demos](#demos)
3. [Install](#install)
4. [Use it](#use)
5. [What it builds](#builds)
6. [How the build works](#how)
7. [Project layout](#layout)
8. [Check the output](#check)
9. [Languages](#languages)
10. [License](#license)

<a name="what"></a>
## 1. What Vitrine is

- **Geometry, not pictures.** The product is a C++ function: points, triangles, materials, lights. The build compiles it and renders the images itself.
- **One command.** `python build.py` compiles the scene, renders every image the page needs, and writes the JavaScript the browser runs.
- **Interactive by default.** The same geometry is drawn live in WebGL 2: drag to turn, click to open, switch a colour or a flavour.
- **Deterministic.** The same source gives the same build hash and the same images, every time, on every machine.
- **Free of external services.** No accounts, no API keys, no fonts or libraries fetched from the internet.

<a name="demos"></a>
## 2. Live demos

Three stores built with this skill, running from this repository on GitHub Pages:

| Demo | What you can do | Link |
| --- | --- | --- |
| Gelato | Three scoops build in front of you: drag to turn the cup, switch the flavour, add a scoop | [ahmedsalama101.github.io/vitrine/gelato](https://ahmedsalama101.github.io/vitrine/gelato/) |
| Portfolio | A studio index where every project is an object you turn and open | [ahmedsalama101.github.io/vitrine/portfolio](https://ahmedsalama101.github.io/vitrine/portfolio/) |
| Construction | The frame before the finishes: press build and the floors land one at a time | [ahmedsalama101.github.io/vitrine/construction](https://ahmedsalama101.github.io/vitrine/construction/) |

All three in one page: [ahmedsalama101.github.io/vitrine](https://ahmedsalama101.github.io/vitrine/)

<a name="install"></a>
## 3. Install

You need Python 3.10 or newer, a C++ compiler (`g++`, `clang++` or MSVC), and a browser with WebGL 2. Nothing else.

```bash
git clone https://github.com/ahmedSalama101/vitrine.git
cd vitrine
```

Or download `VITRINE-CPP-ONLY-NO-IMAGEGEN.zip` from this repository and unpack it. The zip holds the skill folder as it is.

<a name="use"></a>
## 4. Use it

Attach the `skill/` folder, or the zip, to your coding agent, then describe the store in one line.

**Codex** — attach the folder in a new project, then:

```
متجر أباجورة
```

**Claude Code** — put `skill/` in the project and say the same thing.

**OpenCode** — same skill, same line, free model.

The agent reads the skill, writes `product.cpp`, runs the build, and gives you a page you can open.

<a name="builds"></a>
## 5. What it builds

| File | What it is |
| --- | --- |
| `product.cpp` | The product as geometry: one function that fills the scene with parts, materials and lights |
| `views.json` | The camera for each image the page needs |
| `build.py` | The build: compiles the C++, renders the images, writes the scene for the browser |
| `engine/` | The renderer in C++ and the viewer in JavaScript |
| `generated/` | The images, the scene and the build report the build writes |

<a name="how"></a>
## 6. How the build works

<p align="center"><img src="images/how_it_works.jpg" alt="How a Vitrine page is built" width="100%"></p>

1. **Prompt.** You write the store in one line, the skill reads the folder and picks the layout.
2. **`product.cpp`.** The product is written as geometry: a lamp, a cup, a frame, made of points and triangles.
3. **`python build.py`.** The build compiles the C++, renders every image the page uses, and writes the scene file.
4. **`viewer.js`.** The browser draws the same geometry in WebGL 2: drag to turn, click to open, pick a colour.

<a name="layout"></a>
## 7. Project layout

```
vitrine/
├─ skill/            the skill you attach to your agent
│  ├─ SKILL.md       the workflow the agent follows
│  ├─ build.py       the build
│  ├─ engine/        the renderer and the viewer
│  ├─ references/    art direction and grading notes
│  └─ agents/        adapters for Codex, Claude Code and OpenCode
├─ example/          the smallest project: one lamp, three images
├─ images/           the images this README uses
└─ VITRINE-CPP-ONLY-NO-IMAGEGEN.zip   the skill, ready to attach
```

<a name="check"></a>
## 8. Check the output

```bash
cd example
python ../skill/build.py     # build the scene and the images
python ../skill/audit.py     # check every image the page asks for exists and matches the build
python ../skill/verify.py    # open the page in a browser and check the scene draws
```

`build.py` prints a build report: the hash, the parts, the vertex and triangle counts, and the size and hash of every image it wrote.

<a name="languages"></a>
## 9. Languages

This README exists in 14 languages: العربية, English, 简体中文, Español, Français, Deutsch, Português, Italiano, Русский, Türkçe, 日本語, 한국어, हिन्दी, Bahasa Indonesia. The bar at the top of every file switches between them, and every version covers the same sections.

The skill itself answers in the language you write to it in. Commands, file names and code stay as they are.

<a name="license"></a>
## 10. License

MIT. See [LICENSE](LICENSE).
