<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: interaktive 3D-Shops, allein aus Code gebaut" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md"><b>Deutsch</b></a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# 🧊 Saql: interaktive 3D-Shops… allein aus Code

**📺 Die Folge auf YouTube: [auf dem Kanal Python Arabic ansehen](https://youtu.be/JKZITJka0wk)**

Schon einmal einen Shop gesehen, in dem sich das Stück vor dir öffnet, sich mit der Maus dreht und sich per Klick verfärbt? Nichts auf diesen Seiten wurde von einem Bild- oder Videogenerator gezeichnet. Jedes Modell ist in <bdi>C++</bdi> geschrieben, und der Browser zeigt es live über WebGL 2.

Dieses Repository ist das, was wir in der Folge versprochen haben:

- Das Skill-Paket „Saql“, genau so, wie wir es in der Folge an Codex angehängt haben: [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip).
- Dieselben Dateien, offen im Ordner [`skill/`](skill/), damit du sie lesen kannst, bevor du sie benutzt.
- Ein kleines Beispiel, bereit für deinen Rechner: eine Lampe aus drei Flächen im Ordner [`example/`](example/).
- Die Links zu den fünf Shops aus der Folge, damit du sie selbst ausprobieren kannst.

## 📑 Inhalt

1. [Probiere die Shops selbst aus](#stores)
2. [Was ist „Saql“?](#what)
3. [In Codex starten wie in der Folge](#codex)
4. [Deinen Shop über Hostinger Connector auf Hostinger veröffentlichen](#hostinger)
5. [Derselbe Skill mit einem kostenlosen Agenten: OpenCode](#opencode)
6. [Das kleine Beispiel auf deinem Rechner ausprobieren](#example)
7. [Bevor du beginnst](#notes)
8. [Inhalt des Repositories](#files)
9. [Rechte](#rights)
10. [Die Arbeit unterstützen](#support)

<a name="stores"></a>
## 🛍️ 1. Probiere die Shops selbst aus

<p align="center"><img src="images/stores.jpg" alt="Die fünf Shops" width="100%"></p>

| Shop | Was du dort ausprobierst | Link |
| --- | --- | --- |
| Luqayma | Die Süßigkeit öffnet sich und die Füllung zieht sich; ziehe zum Drehen und wechsle die Sorten | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | Der Schuh zerfällt in seine Teile, und du gestaltest einen Schuh, aber nicht den anderen | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | Wechsle die Farben des Lautsprechers und achte auf Reflexe und Schatten | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | Ein aus Code erzeugtes Klangerlebnis: schalte die Isolation ein und aus | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | Wähle die Sorte, schüttle die Flasche, bis sich die zwei Schichten mischen, und klicke dann, damit sie sich trennen | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

Alle Shops auf einer Seite: [3d.pythonation.com](https://3d.pythonation.com)

Und der Shop, den Codex in der Folge vor dir gebaut und dann über Hostinger veröffentlicht hat: [abajoura.pythonation.com](https://abajoura.pythonation.com)

> Das sind Demo-Shops: Preise und Warenkorb dienen nur der Anzeige, es findet keine echte Zahlung statt. Der Klang von „Mawj One“ ist eine Simulation, kein echter Test der Lautsprecherisolation.

<a name="what"></a>
## 🧠 2. Was ist „Saql“?

Ein Skill ist eine Sammlung von Anweisungen und eine kleine Engine, die ein Coding-Agent (Codex, Claude Code oder OpenCode) vor dem Start liest. Seine erste Regel ist einfach: **kein Bildgenerator in keiner Phase.** Jedes Bild und jedes Modell auf der Seite kommt aus <bdi>C++</bdi>-Code.

<p align="center"><img src="images/how_it_works.jpg" alt="Wie die Seite entsteht" width="100%"></p>

1. Der Agent schreibt `product.cpp` und beschreibt dort das Produkt als mathematische Flächen: die Form jedes Teils, sein Material und seine Farbe und die Achse, um die es sich bewegt.
2. Er führt `python build.py` aus, das den Code kompiliert und startet, das Mesh prüft und dann die Standbilder mit dem <bdi>C++</bdi>-Renderer in `engine/render.cpp` rendert.
3. Das Ergebnis sind die Modelldatei `generated/scene.js` und PNG-Bilder für die Seite und die Farbvarianten.
4. `engine/viewer.js` zeigt dasselbe Modell live im Browser über WebGL 2: drehen, öffnen, Farben wechseln.
5. `audit.py` belegt, dass jedes Bild der Seite aus dem Build stammt, und `verify.py` öffnet die Seite in Desktop- und Mobilbreite und geht den Weg bis zum Warenkorb.

<a name="codex"></a>
## 🚀 3. In Codex starten wie in der Folge

<p align="center"><img src="images/codex.jpg" alt="Den Skill in Codex anhängen und einen Lampenshop verlangen" width="70%"></p>

1. Lade [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip) aus diesem Repository herunter.
2. Öffne ein neues, leeres Projekt in [Codex](https://openai.com/codex/).
3. Hänge die Datei an und schreibe deine Anfrage, auch wenn sie nur zwei Wörter hat: „Lampenshop“.
4. Warte, bis der Build fertig ist, öffne dann die lokale Vorschau und probiere den Shop aus.

Es gibt einen zweiten Weg: Kopiere den Inhalt des Ordners [`skill/`](skill/) in das Wurzelverzeichnis deines Projekts. Dort findest du `AGENTS.md` für Codex, `CLAUDE.md` für Claude Code und `GEMINI.md`, alle verweisen auf `SKILL.md`. Außerdem liegt eine fertige Kopie des Skills in `.agents/skills/saql` und `.claude/skills/saql`.

**Was du auf deinem Rechner brauchst:** Python 3 und einen <bdi>C++17</bdi>-Compiler wie g++, clang++ oder MSVC. Um einen bestimmten Compiler zu wählen, setze die Variable `CXX`. Keine externen Bibliotheken und keine Downloads. Nur die automatische Prüfung in `verify.py` braucht Playwright.

**Zeit:** In der Folge arbeitete Codex etwa eine halbe Stunde, bis die erste vollständige Version fertig war, also habe keine Eile.

<a name="hostinger"></a>
## 🔌 4. Deinen Shop über Hostinger Connector auf Hostinger veröffentlichen

**🎁 Hostingers Neujahrsaktion: [hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT), und mit dem Code `PYTHONARABIC10` gibt es einen zusätzlichen Rabatt.**

<p align="center"><img src="images/connector.jpg" alt="Der Verbindungsbefehl aus dem Hostinger-Panel" width="100%"></p>

1. Öffne im hPanel-Dashboard **Dev tools**, dann **API**, dann **Connect your tools**.
2. Wähle deinen Agenten (in der Folge haben wir Codex gewählt), dann **Manual setup**, und kopiere den Verbindungsbefehl. Das ist der Befehl, der uns angezeigt wurde:

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. Führe den Befehl aus (in der Folge haben wir ihn direkt in die Codex-Unterhaltung eingefügt) und bestätige dann die Anmeldung auf der Hostinger-Seite im Browser. Du musst keinen API-Schlüssel kopieren.
4. Prüfe, ob die Verbindung funktioniert: Bitte Codex, „die Domains in meinem Konto anzuzeigen“.
5. Bitte um die Veröffentlichung: „veröffentliche den Lampenshop auf einer Subdomain meiner Domain“.
6. Für spätere Änderungen: Bitte Codex um die Änderung, prüfe sie, und sage dann „schiebe das Update auf die Seite“.

<p align="center"><img src="images/before_after.jpg" alt="Vor und nach dem Update" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. Derselbe Skill mit einem kostenlosen Agenten: OpenCode

<p align="center"><img src="images/opencode.jpg" alt="Dar Al-Bariwat von OpenCode" width="100%"></p>

Am Ende der Folge gaben wir dasselbe Paket an [OpenCode](https://opencode.ai) mit einem kostenlosen Modell (DeepSeek V4.1 Flash aus der OpenCode-Free-Liste), und es baute einen ganz neuen Shop: „Dar Al-Bariwat“. Die Methode ist dieselbe: Datei anhängen und die Anfrage schreiben.

> ⚠️ **Hinweis:** Dieser Skill kann sehr viele Tokens verbrauchen und das kostenlose Tageskontingent aufbrauchen.

<a name="example"></a>
## 🧪 6. Das kleine Beispiel auf deinem Rechner ausprobieren

<p align="center"><img src="images/example_lamp.jpg" alt="Das Lampenbeispiel" width="100%"></p>

Im Ordner [`example/`](example/) liegt eine Lampe aus drei Flächen (Schirm, Stab und Fuß) und eine Seite mit einem Live-Viewer: ziehen zum Drehen, Schirmfarbe wählen, dann öffnen. Lege die Skill-Dateien und das Beispiel in einen Ordner, dann bauen und starten:

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

Öffne dann `http://localhost:8000` im Browser. Unter Windows kopierst du den Inhalt von `skill` und die Dateien von `example` wie es dir lieber ist in einen neuen Ordner und führst die letzten beiden Befehle aus.

Wir haben dieses Beispiel unter Linux mit g++ und Python 3 getestet: Der Build erzeugt `generated/hero.png` und zwei Bilder für die zwei Farben, und die Seite läuft mit WebGL 2.

<a name="notes"></a>
## ⚠️ 7. Bevor du beginnst

- Der Tokenverbrauch ist hoch, besonders mit kostenlosen Modellen.
- Der Build kann dauern; lies, was der Agent schreibt, bevor du es auf deinem Rechner ausführst.
- Die Shops hier sind Demos: Preise und Warenkorb dienen nur der Anzeige, es findet keine echte Zahlung statt.
- Die Live-Ansicht braucht einen Browser mit WebGL 2. Ist das nicht verfügbar, bleibt das gerenderte Bild an seiner Stelle.

<a name="files"></a>
## 📁 8. Inhalt des Repositories

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   das Paket, genau wie in der Folge angehängt
├── skill/                          dasselbe Paket, offen zum Lesen
│   ├── SKILL.md                    die Skill-Anweisungen
│   ├── README.md                   der Leitfaden zu Engine und Prüfung
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        Bauen und Rendern
│   ├── audit.py · verify.py        Prüfungen von Assets und Seite
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        Kopie für Codex
│   └── .claude/skills/saql/        Kopie für Claude Code
├── example/                        das Lampenbeispiel
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. Rechte

- Die Folge wird von Hostinger gesponsert (eine bezahlte Partnerschaft).
- Codex ist ein Werkzeug von OpenAI, OpenCode ein Open-Source-Projekt; jedes hat seine eigenen Bedingungen.
- Die Dateien dieses Repositories stehen unter der MIT-Lizenz (siehe [`LICENSE`](LICENSE)).

<a name="support"></a>
## 🤝 10. Die Arbeit unterstützen

- Gib dem Repository einen ⭐, wenn es dir geholfen hat, und öffne ein Issue, wenn du einen Fehler findest oder eine Verbesserung hast.
- Unterstütze den Kanal auf [Patreon](https://www.patreon.com/pythonation) oder [PayPal](https://www.paypal.me/pythonation).
- Folge uns: [YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

Welchen Shop baust du zuerst? Schreib es uns in die Kommentare der Folge.
