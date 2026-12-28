<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: interaktive 3D-Shops, allein aus Code gebaut" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md"><b>Deutsch</b></a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# Vitrine: interaktive 3D-Shops, gebaut aus Code

Vitrine ist ein Skill für Coding-Agenten. Du hängst ihn an, beschreibst den Shop in einer Zeile, und er schreibt das Produkt als Geometrie in C++, rendert die Bilder mit seiner eigenen Engine und liefert eine Seite, auf der sich das Produkt in WebGL 2 dreht, öffnet und die Farbe wechselt.

## Inhalt

1. [Was Vitrine ist](#what)
2. [Live-Demos](#demos)
3. [Installation](#install)
4. [Benutzung](#use)
5. [Was er baut](#builds)
6. [Wie der Build läuft](#how)
7. [Projektaufbau](#layout)
8. [Ergebnis prüfen](#check)
9. [Sprachen](#languages)
10. [Lizenz](#license)

<a name="what"></a>
## 1. 1. Was Vitrine ist

- **Geometrie, keine Bilder.** Das Produkt ist eine C++-Funktion: Punkte, Dreiecke, Materialien, Lichter. Der Build kompiliert sie und rendert die Bilder selbst.
- **Ein Befehl.** `python build.py` kompiliert die Szene, rendert jedes Bild, das die Seite braucht, und schreibt das JavaScript für den Browser.
- **Interaktiv von Anfang an.** Dieselbe Geometrie wird live in WebGL 2 gezeichnet: ziehen zum Drehen, klicken zum Öffnen, Farbe oder Sorte wechseln.
- **Deterministisch.** Dieselbe Quelle ergibt denselben Build-Hash und dieselben Bilder, jedes Mal, auf jeder Maschine.
- **Ohne externe Dienste.** Keine Konten, keine API-Schlüssel, keine Schriften oder Bibliotheken aus dem Netz.

<a name="demos"></a>
## 2. 2. Live-Demos

Drei Shops, mit diesem Skill gebaut, laufen aus diesem Repository auf GitHub Pages:

| Demo | Was du machen kannst | Link |
| --- | --- | --- |
| Eis | Drei Kugeln entstehen vor dir: ziehen zum Drehen des Bechers, Sorte wechseln, eine Kugel dazu | [ahmedsalama101.github.io/vitrine/gelato](https://ahmedsalama101.github.io/vitrine/gelato/) |
| Portfolio | Ein Studio-Index, in dem jedes Projekt ein Objekt ist, das du drehst und öffnest | [ahmedsalama101.github.io/vitrine/portfolio](https://ahmedsalama101.github.io/vitrine/portfolio/) |
| Bau | Das Tragwerk vor dem Ausbau: Bauen drücken, und die Geschosse landen nacheinander | [ahmedsalama101.github.io/vitrine/construction](https://ahmedsalama101.github.io/vitrine/construction/) |

Alle drei auf einer Seite: [ahmedsalama101.github.io/vitrine](https://ahmedsalama101.github.io/vitrine/)

<a name="install"></a>
## 3. 3. Installation

Du brauchst Python 3.10 oder neuer, einen C++-Compiler (`g++`, `clang++` oder MSVC) und einen Browser mit WebGL 2. Sonst nichts.

```bash
git clone https://github.com/ahmedSalama101/vitrine.git
cd vitrine
```

Oder lade `VITRINE-CPP-ONLY-NO-IMAGEGEN.zip` aus diesem Repository und entpacke es. Das Zip enthält den Skill-Ordner unverändert.

<a name="use"></a>
## 4. 4. Benutzung

Hänge den Ordner `skill/` oder das Zip an deinen Coding-Agenten und beschreibe den Shop in einer Zeile.

**Codex** — hänge den Ordner in einem neuen Projekt an und schreibe:

```
متجر أباجورة
```

**Claude Code** — lege `skill/` ins Projekt und schreibe dieselbe Zeile.

**OpenCode** — derselbe Skill, dieselbe Zeile, kostenloses Modell.

Der Agent liest den Skill, schreibt `product.cpp`, startet den Build und gibt dir eine Seite, die du öffnen kannst.

<a name="builds"></a>
## 5. 5. Was er baut

| Datei | Was sie ist |
| --- | --- |
| `product.cpp` | Das Produkt als Geometrie: eine Funktion, die die Szene mit Teilen, Materialien und Lichtern füllt |
| `views.json` | Die Kamera für jedes Bild, das die Seite braucht |
| `build.py` | Der Build: kompiliert das C++, rendert die Bilder und schreibt die Szene für den Browser |
| `engine/` | Der Renderer in C++ und der Viewer in JavaScript |
| `generated/` | Die Bilder, die Szene und der Build-Bericht |

<a name="how"></a>
## 6. 6. Wie der Build läuft

<p align="center"><img src="images/how_it_works.jpg" alt="Wie eine Vitrine-Seite gebaut wird" width="100%"></p>

1. **Prompt.** Du schreibst den Shop in einer Zeile, der Skill liest den Ordner und wählt das Layout.
2. **`product.cpp`.** Das Produkt wird als Geometrie geschrieben: eine Lampe, ein Becher, ein Rahmen, aus Punkten und Dreiecken.
3. **`python build.py`.** Der Build kompiliert das C++, rendert jedes Bild der Seite und schreibt die Szenendatei.
4. **`viewer.js`.** Der Browser zeichnet dieselbe Geometrie in WebGL 2: ziehen zum Drehen, klicken zum Öffnen, Farbe wählen.

<a name="layout"></a>
## 7. 7. Projektaufbau

```
vitrine/
├─ skill/            der Skill, den du an deinen Agenten hängst
│  ├─ SKILL.md       der Ablauf, dem der Agent folgt
│  ├─ build.py       der Build
│  ├─ engine/        Renderer und Viewer
│  ├─ references/    Notizen zu Art Direction und Bewertung
│  └─ agents/        Adapter für Codex, Claude Code und OpenCode
├─ example/          das kleinste Projekt: eine Lampe, drei Bilder
├─ images/           die Bilder für dieses README
└─ VITRINE-CPP-ONLY-NO-IMAGEGEN.zip   der Skill, fertig zum Anhängen
```

<a name="check"></a>
## 8. 8. Ergebnis prüfen

```bash
cd example
python ../skill/build.py     # baut die Szene und die Bilder
python ../skill/audit.py     # prüft, ob jedes Bild der Seite existiert und zum Build passt
python ../skill/verify.py    # öffnet die Seite im Browser und prüft, ob die Szene gezeichnet wird
```

`build.py` gibt einen Build-Bericht aus: Hash, Teile, Anzahl der Vertices und Dreiecke sowie Größe und Hash jedes geschriebenen Bildes.

<a name="languages"></a>
## 9. 9. Sprachen

Dieses README gibt es in 14 Sprachen: العربية, English, 简体中文, Español, Français, Deutsch, Português, Italiano, Русский, Türkçe, 日本語, 한국어, हिन्दी, Bahasa Indonesia. Die Leiste oben in jeder Datei schaltet um, und alle Fassungen decken dieselben Abschnitte ab.

Der Skill antwortet in der Sprache, in der du ihn ansprichst. Befehle, Dateinamen und Code bleiben wie sie sind.

<a name="license"></a>
## 10. 10. Lizenz

MIT. Siehe [LICENSE](LICENSE).
