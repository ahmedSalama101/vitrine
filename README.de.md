<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.svg">
    <img src="assets/banner-light.svg" alt="VITRINE — aus Code gerenderte Geometrie" width="100%">
  </picture>
</p>

<p align="center"><sub>
<a href="README.md">English</a> · <a href="README.ar.md">العربية</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md"><b>Deutsch</b></a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a>
</sub></p>

# 🛠️ VITRINE: ein 3D-Shop, allein aus Code gebaut

**VITRINE macht aus einer geschriebenen Vorgabe einen laufenden 3D-Shop, und jedes Pixel kommt aus einem Renderer in C++. Kein Bildgenerator berührt die Kette.**

Du beschreibst ein Produkt. Der Agent schreibt `product.cpp` und beschreibt das Objekt als mathematische Flächen: die Form jedes Teils, sein Material, die Achse, um die es sich dreht. Ein Build-Schritt kompiliert diesen Quelltext, rendert die Katalogbilder auf deinem Rechner und schreibt eine Szenendatei, die der Browser live mit WebGL 2 zeichnet. Ziehen dreht, zwei Finger zoomen, Finish wechseln, Deckel öffnen.

Nichts wird heruntergeladen, nichts von einem Modell erzeugt, und die Bilder verlassen deinen Rechner nicht.

- Das Skill-Paket, bereit zum Anhängen an einen Agenten: [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip).
- Dieselben Dateien, lesbar: [`vitrine/`](vitrine/).
- Sechs Beispiele in [`examples/`](examples/): ein Eis-Shop, ein Portfolio und eine Baufirma als vollständige Seiten, dazu ein Stuhl, der sich zusammensetzt, eine Kerze, die abbrennt, und ein Ring mit zwei Schliffen.

> **Ehrlicher Hinweis zur Demo.** Preise, Warenkorb und Bezahlung im Beispiel sind illustrativ; es wird nichts berechnet oder versendet. Alle Produktbilder, auch der Banner oben, rendert `vitrine/engine/render.cpp` während `python build.py`.

## 📑 Inhalt

1. [Erst sehen, dann lesen](#see)
2. [Was VITRINE ist](#what)
3. [Wie aus einer Szene ein Bild wird](#stack)
4. [Was der Motor leistet](#engine)
5. [In fünf Schritten starten](#start)
6. [Was im Paket steckt](#package)
7. [Eigenes Produkt anbinden](#wire)
8. [Vor der Auslieferung prüfen](#check)
9. [Bevor du beginnst](#notes)
10. [Funktioniert in jeder Sprache](#languages)
11. [Inhalt des Repositorys](#files)
12. [Danksagung und Rechte](#rights)

<a name="see"></a>
## 🖼️ 1. Erst sehen, dann lesen

Drei vollständige Seiten liegen in diesem Repository: ein Shop, ein Portfolio und eine Firmenseite. Jede wurde unter Linux mit `g++` gebaut, geprüft und bei 1440 px und 390 px Ende zu Ende durchlaufen. Die Bilder unten stammen aus diesen Läufen, nicht aus Entwürfen.

### Drei vollständige Seiten, mit dem Skill gebaut

Jede Seite lief durch den ganzen Weg: Seitentyp, geschriebenes Konzept, Art Direction, Bau, `build` / `audit` / `verify`, dann eine benotete Kritik. Nichts davon ist von Hand gezeichnet oder von einem Modell erzeugt: jedes Bild ist ein Render der C++-Geometrie in der `product.cpp` des jeweiligen Beispiels.

| Typ | Die Idee | Was sich bewegt | Dateien |
| --- | --- | --- | --- |
| **Shop**<br><sub>Gelato</sub> | Ein Becher, der vor dir entsteht. Die gewählte Sorte ändert Farbe **und** Form der Kugel; die Anzahl fügt eine echte dritte Kugel mit eigener Neigung hinzu. | Sortenfelder, Kugel-Regler, Warenkorb | [`examples/gelato`](examples/gelato) · <img src="assets/gelato.png" width="220" alt="Eis-Shop"> |
| **Portfolio**<br><sub>Index</sub> | Vier Platten und eine Kugel: geschlossen eine Skulptur, geöffnet wird jede Platte ein Projekt im Index. Ruhig und redaktionell, ohne Preise, ohne Warenkorb. | Ziehen zum Drehen, Leertaste öffnet den Index, die Zeilen treiben die Trennung | [`examples/portfolio`](examples/portfolio) · <img src="assets/portfolio.png" width="220" alt="Portfolio-Seite"> |
| **Firma**<br><sub>Sections</sub> | Ein Betonskelett, das so ankommt, wie eine Baustelle es baut: sechs Decken auf dem Fundament gestapelt, vier Stützen stehen, der gestrichene Kern sitzt. Ein Klick, und jede Decke steigt der Reihe nach auf. | Skelett bauen, ziehen zum Drehen, Etagenzähler | [`examples/sections`](examples/sections) · <img src="assets/sections.png" width="220" alt="Baufirmen-Seite"> |

Jeder Beispielordner enthält `product.cpp` (die Geometrie), `views.json` (die Kameras), `journey.json` (den Weg, den die Prüfung geht) und `design.md` (das geschriebene Konzept, die verworfenen Alternativen, das Einzigartigkeits-Gate und die Benotung). Kopiere die vier Dateien in eine Arbeitskopie dieses Pakets und führe `python3 build.py && python3 audit.py && python3 verify.py` aus, um dieselben Zahlen zu erhalten.

| Beispiel | Dreiecke | Bau | Langsamstes Bild (1440) | Benotung |
| --- | --- | --- | --- | --- |
| Gelato | 52.752 | 2,30 s | 89,7 ms | 78 / 100 |
| Portfolio | 41.616 | 3,41 s | 78,0 ms | 79 / 100 |
| Sections | 79.904 | 2,72 s | 193,0 ms | 82 / 100 |

<sub>Software-GL auf einer Maschine. Eine echte GPU ist deutlich schneller; das sind gemessene Zahlen, keine Schätzungen.</sub>

<p align="center">
  <img src="assets/example-desktop.png" alt="Beispiel-Shop bei 1440 px" width="100%">
  <img src="assets/example-mobile.png" alt="Beispiel-Shop bei 390 px" width="42%">
</p>

<p align="center"><sub>Die früheren Beispiele bleiben, wie sie sind: <b>Cartesian</b>, ein Stuhl aus sechzehn Teilen, <b>Ember No. 3</b>, eine Kerze, deren Wachs sich in einer einzigen Verschiebung verbraucht, und <b>Lattice</b>, ein Ring in zwei Schliffen aus derselben Quelle. Jedes Teil trägt seine eigene Bewegung und Achse, sodass ein Fortschrittswert den Stapel in seine Fugen führt.</sub></p>

<a name="what"></a>
## 🧠 2. Was VITRINE ist

Ein Skill ist eine Anleitung, die der Agent vor dem Start liest. VITRINEs erste Regel ist hart: **Produktbilder werden nicht erzeugt, sie werden gerendert.** Jede Fläche, jeder Glanzpunkt, jeder Schatten entsteht aus Geometrie, die du als Code lesen kannst.

Das ändert, was der Agent mit einer vagen Vorgabe tut. Er kann kein Lampenfoto greifen; er muss entscheiden, dass der Schirm ein Kegel, der Schaft ein Zylinder und der Fuß eine Schale ist, und dass der Schirm beim Öffnen entlang der Y-Achse steigt. Diese Entscheidungen sind das Design.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/pipeline-dark.svg">
    <img src="assets/pipeline-light.svg" alt="Fünf Stufen: Vorgabe, Produktquelle, Build, Renderings, Shop" width="100%">
  </picture>
</p>

| Stufe | Was danach existiert |
| --- | --- |
| Vorgabe | Eine Produktentscheidung: Form, Finish und das eine Detail, das sich zu zeigen lohnt |
| `product.cpp` | Parametrische Flächen mit Material, Bewegung und Drehpunkt |
| `python build.py` | Kompiliertes, geprüftes, gehashtes Netz, gerendert zu PNG |
| `generated/` | `scene.js` für den Browser und ein PNG je Ansicht |
| Shop | Live-Szene, Finish-Wechsel, Warenkorb, Tastatur und Gesten |

<a name="stack"></a>
## ⚙️ 3. Wie aus einer Szene ein Bild wird

Der Renderer ist eine einzige C++17-Datei ohne Abhängigkeiten. Er liest das Netz von der Standardeingabe und schreibt RGBA-Werte auf die Standardausgabe; Python packt diese Bytes nur verlustfrei in einen PNG-Container.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/render-stack-dark.svg">
    <img src="assets/render-stack-light.svg" alt="Renderstufen: Netz, Schattenkarte, Studiolicht, Tonkurve, Auflösung" width="100%">
  </picture>
</p>

| Schritt | Aufgabe |
| --- | --- |
| Netz | Wertet jede Fläche aus, Normalen aus den Ableitungen |
| Schatten | 2048²-Tiefenkarte aus dem Hauptlicht, 4×4-PCF, Normalen-Offset |
| Licht | GGX-Spekular, kosinusgewichtete Bestrahlung, vorgefilterte Umgebungssonde |
| Ton | Filmische Kurve und sRGB-Übertragung, geordnetes Dithering gegen Streifen |
| Auflösung | Überabgetastete Abdeckung, gerades Alpha für die Seite |

> **Warum das zählt.** Ein erzeugtes Bild kann überzeugen und trotzdem falsch sein: Das Produkt existiert vielleicht nicht als Geometrie, das Licht kommt von nirgendwo, und aus einem anderen Winkel lässt sich nichts nachrendern. Hier sind Winkel, Finish und Animation Eingaben. Eine Zeile ändern, und der Katalog baut sich neu.

<a name="engine"></a>
## 🎛️ 4. Was der Motor leistet

**Rendern.** Schattenkarte mit weichen Kanten, prozedurale Studioumgebung für Metall und Glas, energieerhaltende BRDF, filmisches Tonemapping, überabgetastete Kanten und ein fester Seed: gleiche Quelle, gleiche Bytes.

**Viewer.** Ein Finger dreht mit Nachlauf, zwei Finger zoomen, das Rad zoomt, Pfeiltasten drehen, Leertaste öffnet und schließt, `R` setzt zurück. Finish-Tasten rufen `setColors`; jede Änderung zeichnet aus derselben Szenendatei neu, aus der die Renderings stammen.

**Build.** Kompiliert Produkt und Renderer parallel, prüft jede Fläche (eindeutige IDs, Einheitsnormalen, endliche Werte, gültige Indizes), rendert die Ansichten parallel und schreibt ein Manifest mit Größen und SHA-256.

**Prüfen.** `audit.py` scheitert bei fehlender, veralteter, leerer, defekter, nicht deklarierter oder zu großer Datei. `verify.py` steuert einen echten Browser: erster Bildschirm, Zeichenaufrufe gleich der C++-Szene, ein Ziehen, das drehen muss, Finish-Wechsel, Deckelanimation, reduzierte Bewegung und der Rückfall ohne WebGL.

<a name="start"></a>
## 🚀 5. In fünf Schritten starten

1. Lade [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip) aus diesem Repository.
2. Öffne ein leeres Projekt in deinem Coding-Agenten ([Codex](https://openai.com/codex/), Claude Code, OpenCode; jeder Agent, der Dateien liest und Befehle ausführt).
3. Hänge das Zip an und beschreibe das Produkt in ein, zwei Zeilen: „ein Messinggefäß mit Deckel“.
4. Lass bauen, öffne die lokale Vorschau und probiere das Objekt.
5. Verlange eine Änderung — ein Finish, ein Winkel, eine langsamere Enthüllung — und sieh zu, wie der Katalog neu entsteht.

Dasselbe von Hand, aus dem Repository:

```bash
git clone https://github.com/USER/VITRINE.git
cd VITRINE
mkdir shop && cp -r vitrine/. shop/ && cp examples/cartesian/* shop/
cd shop
python vitrine.py build    # compile, validate, render
python vitrine.py audit    # prove the files on disk came from the build
python vitrine.py serve    # http://localhost:8000
```

Dann `http://localhost:8000` öffnen. Unter Windows den Inhalt von `vitrine/` und `examples/cartesian/` in einen neuen Ordner kopieren und die letzten beiden Befehle ausführen.

**Was du brauchst:** Python 3 und einen C++17-Compiler (`g++`, `clang++` oder MSVC; Auswahl über `CXX`). Keine Bibliotheken, keine Downloads, kein Netz. `python vitrine.py verify` braucht zusätzlich Playwright und einen Chromium-Browser.

> **Zeit.** Das Beispiel baut in etwa zwei Sekunden auf einem Laptop und rendert 33.792 Dreiecke in vier Bilder. Ein erster vollständiger Shop aus einer Vorgabe dauert beim Agenten eher Dutzende Minuten — überwiegend Designentscheidungen, nicht Kompilieren.

<a name="package"></a>
## 🧩 6. Was im Paket steckt

| Pfad | Aufgabe |
| --- | --- |
| [`vitrine/SKILL.md`](vitrine/SKILL.md) | Der Skill: Auslöser, Regeln, Ablauf, Qualitätsschwellen |
| [`vitrine/README.md`](vitrine/README.md) | Motorhandbuch: Flächen, Ansichten, Befehle |
| [`vitrine/AGENTS.md`](vitrine/AGENTS.md) · [`CLAUDE.md`](vitrine/CLAUDE.md) · [`GEMINI.md`](vitrine/GEMINI.md) | Adapter je Agent, alle zeigen auf `SKILL.md` |
| [`vitrine/engine/`](vitrine/engine/) | `vitrine.hpp`, `render.cpp`, `viewer.js` |
| [`vitrine/build.py`](vitrine/build.py) · [`audit.py`](vitrine/audit.py) · [`verify.py`](vitrine/verify.py) | Build, Asset-Audit, Browser-Prüfung |
| [`vitrine/references/studio-finish.md`](vitrine/references/studio-finish.md) | Licht-, Material- und Finish-Checkliste |
| [`vitrine/.agents/skills/`](vitrine/.agents/skills/) · [`vitrine/.claude/skills/`](vitrine/.claude/skills/) | Fertige Kopien für Codex und Claude Code |

<a name="wire"></a>
## 🔌 7. Eigenes Produkt anbinden

Ein Produkt ist eine Funktion. Header einbinden, Flächen beschreiben, bauen.

```cpp
#include "engine/vitrine.hpp"
using vitrine::V;

void product(vitrine::Scene& s) {
  s.patch("body", 128, 96, 0xC08A2E, 0.30, 0.92,   // id, segments, sRGB, roughness, metalness
          V{0,0,0}, V{0,0,0}, V{1,0,0}, 0,          // pivot, travel, axis, angle
          [](double u, double v) {                  // P(u,v) -> a point on the surface
            double a = u * vitrine::tau, r = 0.29 + 0.31 * sin(vitrine::pi * pow(v, 0.72));
            return V{r * cos(a), -0.95 + 1.78 * v, -r * sin(a)};
          });
}
```

Ansichten sind Daten, kein Code:

```json
{
  "hero": {"size": [1200, 1200], "distance": 4.3, "yaw": 0.38, "pitch": 0.10, "samples": 2},
  "verdigris": {"size": [720, 720], "distance": 4.4, "yaw": 0.30,
                "colors": {"body": "#3E7F6E", "lid": "#3E7F6E"}}
}
```

Und die Seite gehört dir: der Viewer zeichnet nur.

```html
<canvas id="vessel" style="width:100%;height:58vh"></canvas>
<script src="generated/scene.js"></script>
<script src="engine/viewer.js"></script>
<script>
  const view = vitrine(document.querySelector('#vessel'));
  view.setColors({body: '#3E7F6E'});   // a finish
  view.open();                          // the reveal, eased, no jump
</script>
```

<a name="check"></a>
## 🧪 8. Vor der Auslieferung prüfen

| Befehl | Was er ablehnt |
| --- | --- |
| `vitrine build` | Fehlende Quelle, ungültige Fläche, keine Einheitsnormale, leeres Netz |
| `vitrine audit` | Veraltetes oder fehlendes Rendering, leeres Bild, Bild nicht aus dem Build, eingebettetes Bild, Datei über Budget |
| `vitrine verify` | Canvas außerhalb des ersten Bildschirms, Zeichenaufrufe ungleich der C++-Szene, Ziehen ohne Drehung, defekter Finish-Wechsel, fehlender Rückfall |

`journey.json` beschreibt den Weg des Besuchers; die Prüfung folgt ihm und belegt, dass jedes Bild aus dem Build stammt.

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

> **Scheitert eine Prüfung, ist der Build nicht fertig.** Repariere die Quelle, nicht die Prüfung. Eine Prüfung zu löschen, um grün zu werden, ist das Einzige, was der Skill ausdrücklich verbietet.

<a name="notes"></a>
## ⚠️ 9. Bevor du beginnst

- Der Tokenverbrauch ist real: ein vollständiger Shop ist ein langes Gespräch mit einem Agenten.
- Lies, was der Agent schreibt, bevor du es ausführst. `build.py` kompiliert und startet C++ auf deinem Rechner.
- Der Beispiel-Shop ist eine Demonstration: Preise, Warenkorb und Bezahlung sind illustrativ.
- Die Live-Ansicht braucht WebGL 2. Ohne es zeigt die Seite das gerenderte PNG — deshalb ist das Rendering nie optional.
- Software-Rendering (Browser ohne GPU, virtuelle Maschine) ist naturgemäß langsam: Der Bildzeit-Bericht beschreibt diese Maschine, nicht deinen Laptop.

<a name="languages"></a>
## 🌍 10. Funktioniert in jeder Sprache

Du kannst den Skill in jeder Sprache beauftragen, auch in Dialekten und gemischtem Fachjargon. Der Agent antwortet in deiner Sprache, schreibt aber jede Datei, jeden Bezeichner, Kommentar und jedes Dokument im Repository auf Englisch und übersetzt den lokalen Begriff in die richtige Produktentscheidung statt wörtlich. Dieses README erscheint in dreizehn Sprachen; bei Abweichungen gilt die englische Ausgabe.

<a name="files"></a>
## 📁 11. Inhalt des Repositorys

```
VITRINE/
├── VITRINE-SKILL.zip          das Paket, bereit zum Anhängen an einen Agenten
├── vitrine/                   dieselben Dateien, lesbar
│   ├── SKILL.md               der Skill: Auslöser, Regeln, Ablauf, Schwellen
│   ├── README.md              Motorhandbuch
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── agents/openai.yaml
│   ├── vitrine.py · build.py · audit.py · verify.py · native.py
│   ├── engine/                vitrine.hpp · render.cpp · viewer.js
│   ├── references/            studio-finish.md
│   ├── .agents/skills/        Kopie für Codex
│   └── .claude/skills/        Kopie für Claude Code
├── examples/                  six worked sites and products
│   ├── gelato/                a storefront that builds a cup
│   ├── portfolio/             four plates and one sphere
│   ├── sections/              a concrete frame, floor by floor
│   ├── cartesian/             a chair that assembles itself
│   ├── ember/                 a candle that burns down
│   └── lattice/               a ring cut two ways
│       ├── product.cpp        parametric surfaces, materials, motion
│       ├── views.json         hero and the catalogue views
│       ├── index.html         the storefront
│       ├── journey.json       the path verify.py walks
│       └── design.md          concept, alternatives, gate, grade
├── assets/                    Identität als SVG und Build-Screenshots
└── LICENSE
```

<a name="rights"></a>
## 🧾 12. Danksagung und Rechte

- Dieses Projekt ist ein Fork des **Saql**-Skills von **Python Arabic** — [github.com/Pythonation/saql-3d-stores](https://github.com/Pythonation/saql-3d-stores) — und behält seine MIT-Lizenz unverändert in [`LICENSE`](LICENSE).
- Die fünf Demo-Shops, die der ursprüngliche Autor auf [3d.pythonation.com](https://3d.pythonation.com) veröffentlicht hat, sind seine Arbeit. Ihre Bilder und Links bleiben ihm zugeordnet und werden hier nicht verändert.
- Die Diagramme und Marken in [`assets/`](assets/) sind reines SVG aus diesem Repository. Banner und Screenshots sind Renderings der Produkte aus [`examples/`](examples/), erzeugt von `vitrine/engine/render.cpp`.
- Veröffentlicht unter der **MIT-Lizenz**. Siehe [`LICENSE`](LICENSE).

---

**Eine Regel über allen anderen:** Lässt sich das Bild nicht aus dem Quelltext unter einem anderen Winkel neu rendern, gehört es nicht in den Shop.
