<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: interactive 3D stores built from code alone" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md"><b>English</b></a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# 🧊 Saql: interactive 3D stores… from code alone

**📺 The episode on YouTube: [watch it on the Python Arabic channel](https://youtu.be/JKZITJka0wk)**

Have you seen a store where the piece opens in front of you, turns with the mouse, and changes colour on a click? Nothing in those pages was drawn by an image or video generator. Every model is written in <bdi>C++</bdi>, and the browser shows it live through WebGL 2.

This repository is what we promised in the episode:

- The "Saql" skill package exactly as we attached it to Codex in the episode: [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip).
- The same files, open in the [`skill/`](skill/) folder, so you can read them before you use them.
- A small example ready to run on your machine: a lamp made of three surfaces, in the [`example/`](example/) folder.
- Links to the five stores from the episode, so you can try them yourself.

## 📑 Contents

1. [Try the stores yourself](#stores)
2. [What is "Saql"?](#what)
3. [Start in Codex as in the episode](#codex)
4. [Publish your store on Hostinger through Hostinger Connector](#hostinger)
5. [The same skill with a free agent: OpenCode](#opencode)
6. [Try the small example on your machine](#example)
7. [Before you begin](#notes)
8. [Repository contents](#files)
9. [Rights](#rights)
10. [Support the work](#support)

<a name="stores"></a>
## 🛍️ 1. Try the stores yourself

<p align="center"><img src="images/stores.jpg" alt="The five stores" width="100%"></p>

| Store | What you try in it | Link |
| --- | --- | --- |
| Luqayma | The sweet opens and the filling stretches; drag to turn it and switch flavours | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | The shoe comes apart into its parts, and you customise one shoe but not the other | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | Switch the speaker colours and watch the reflections and shadows | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | A sound experience generated from code: turn the isolation on and off | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | Pick the flavour, shake the bottle so the two layers mix, then click and they separate | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

All the stores on one page: [3d.pythonation.com](https://3d.pythonation.com)

And the store Codex built in front of you in the episode, then published through Hostinger: [abajoura.pythonation.com](https://abajoura.pythonation.com)

> These are demo stores: prices and the cart are for display only, and no real payment happens. The "Mawj One" sound is a simulation, not a real test of the speaker's isolation.

<a name="what"></a>
## 🧠 2. What is "Saql"?

A skill is a set of instructions and a small engine that a coding agent (Codex, Claude Code or OpenCode) reads before it starts. Its first rule is simple: **no image generator at any stage.** Every picture and every model on the page comes out of <bdi>C++</bdi> code.

<p align="center"><img src="images/how_it_works.jpg" alt="How the page is built" width="100%"></p>

1. The agent writes `product.cpp` and describes the product there as mathematical surfaces: the shape of each part, its material and colour, and the axis it moves around.
2. It runs `python build.py`, which compiles and runs the code, validates the mesh, and renders the still images with the <bdi>C++</bdi> renderer in `engine/render.cpp`.
3. The output is the model file `generated/scene.js` and PNG images for the page and the colour options.
4. `engine/viewer.js` shows that same model live in the browser through WebGL 2: turn it, open it, switch colours.
5. `audit.py` proves that every image on the site came out of the build, and `verify.py` opens the page at desktop and mobile widths and walks the journey through to the cart.

<a name="codex"></a>
## 🚀 3. Start in Codex as in the episode

<p align="center"><img src="images/codex.jpg" alt="Attaching the skill in Codex and asking for a lamp store" width="70%"></p>

1. Download [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip) from this repository.
2. Open a new empty project in [Codex](https://openai.com/codex/).
3. Attach the file and write your request, even if it is two words: "a lamp store".
4. Wait for the build to finish, then open the local preview and try the store.

There is a second way: copy the contents of the [`skill/`](skill/) folder into the root of your project. You will find `AGENTS.md` for Codex, `CLAUDE.md` for Claude Code and `GEMINI.md`, all of them pointing at `SKILL.md`. It also holds a ready copy of the skill in `.agents/skills/saql` and `.claude/skills/saql`.

**What you need on your machine:** Python 3 and a <bdi>C++17</bdi> compiler such as g++, clang++ or MSVC. To point at a specific compiler, set the `CXX` variable. No external libraries and no downloads. The automated check in `verify.py` alone needs Playwright.

**Time:** in the episode Codex worked for about half an hour before the first complete version came out, so do not rush it.

<a name="hostinger"></a>
## 🔌 4. Publish your store on Hostinger through Hostinger Connector

**🎁 Hostinger's New Year campaign: [hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT), and use the code `PYTHONARABIC10` for an extra discount.**

<p align="center"><img src="images/connector.jpg" alt="The connection command from the Hostinger panel" width="100%"></p>

1. From the hPanel dashboard open **Dev tools**, then **API**, then **Connect your tools**.
2. Pick your agent (in the episode we picked Codex), then **Manual setup**, and copy the connection command. This is the command it showed us:

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. Run the command (in the episode we pasted it into the Codex conversation itself), then approve the sign-in from the Hostinger page in the browser. You do not need to copy any API key.
4. Make sure the connection works: ask Codex to "show the domains in my account".
5. Ask for the deploy: "publish the lamp store on a subdomain of my domain".
6. To change it later: ask Codex for the change and review it, then tell it to "push the update to the site".

<p align="center"><img src="images/before_after.jpg" alt="Before and after the update" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. The same skill with a free agent: OpenCode

<p align="center"><img src="images/opencode.jpg" alt="Dar Al-Bariwat, built by OpenCode" width="100%"></p>

At the end of the episode we gave the same package to [OpenCode](https://opencode.ai) with a free model (DeepSeek V4.1 Flash from the OpenCode Free list), and it built a whole new store: "Dar Al-Bariwat". The method is the same: attach the file and write your request.

> ⚠️ **Warning:** this skill can consume a large number of tokens, and it may use up the free daily quota.

<a name="example"></a>
## 🧪 6. Try the small example on your machine

<p align="center"><img src="images/example_lamp.jpg" alt="The lamp example" width="100%"></p>

In the [`example/`](example/) folder there is a lamp made of three surfaces (a shade, a stem and a base), and a page with a live viewer: drag to turn it, pick the shade colour, then open it. Put the skill files and the example in one folder, then build and run:

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

Then open `http://localhost:8000` in the browser. On Windows, copy the contents of `skill` and the files of `example` into a new folder however you prefer, and run the last two commands.

We tested this example on Linux with g++ and Python 3: the build produces `generated/hero.png` and two images for the two colours, and the page runs on WebGL 2.

<a name="notes"></a>
## ⚠️ 7. Before you begin

- Token use is heavy, especially with free models.
- The build can take a while, and review what the agent writes before you run it on your machine.
- The stores here are demos: prices and the cart are for display only, and no real payment happens.
- The live view needs a browser that supports WebGL 2. If it is not available, the rendered image stays in its place.

<a name="files"></a>
## 📁 8. Repository contents

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   the package exactly as we attached it in the episode
├── skill/                          the same package, open to read
│   ├── SKILL.md                    the skill instructions
│   ├── README.md                   the engine and verification guide
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        build and render
│   ├── audit.py · verify.py        asset and page checks
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        copy for Codex
│   └── .claude/skills/saql/        copy for Claude Code
├── example/                        the lamp example
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. Rights

- The episode is sponsored by Hostinger (a paid partnership).
- Codex is a tool from OpenAI, and OpenCode is an open source project; each has its own terms.
- The files in this repository are under the MIT licence (see [`LICENSE`](LICENSE)).

<a name="support"></a>
## 🤝 10. Support the work

- Star the repository if it helped you, and open an Issue if you find a bug or have an improvement.
- Support the channel on [Patreon](https://www.patreon.com/pythonation) or [PayPal](https://www.paypal.me/pythonation).
- Follow us: [YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

Which store will you build first? Tell us in the episode comments.
