<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.svg">
    <img src="assets/banner-light.svg" alt="VITRINE — geometria renderizzata dal codice" width="100%">
  </picture>
</p>

<p align="center"><sub>
<a href="README.md">English</a> · <a href="README.ar.md">العربية</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md"><b>Italiano</b></a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a>
</sub></p>

# 🛠️ VITRINE: una vetrina 3D costruita solo con il codice

**VITRINE prende una descrizione scritta e la trasforma in una vetrina 3D funzionante, dove ogni pixel esce da un renderer scritto in C++. Nessun generatore di immagini tocca mai il percorso.**

Descrivi un prodotto. L'agente scrive `product.cpp`, dove il corpo è descritto come superfici matematiche: la forma di ogni parte, il materiale, l'asse attorno a cui ruota. La build compila quel sorgente, renderizza le immagini di catalogo sulla tua macchina e scrive un file di scena che il browser mostra dal vivo in WebGL 2. Trascina per ruotare, pizzica per ingrandire, cambia finitura, apri il coperchio.

Niente viene scaricato dalla rete, niente è generato da un modello, e le immagini non lasciano la tua macchina.

- Il pacchetto della skill, pronto da allegare a un agente: [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip).
- Gli stessi file da leggere: [`vitrine/`](vitrine/).
- Sei esempi in [`examples/`](examples/): un negozio di gelato, un portfolio e un'impresa di costruzioni come siti completi, più una sedia che si monta da sola, una candela che si consuma e un anello tagliato in due modi.

> **Nota onesta sulle demo.** Prezzi, carrello e checkout negli esempi sono illustrativi; non viene addebitato né spedito nulla. Ogni immagine di prodotto, compreso il banner qui sopra, è renderizzata da `vitrine/engine/render.cpp` durante `python build.py`.

## 📑 Indice

1. [Guardalo prima di leggerlo](#see)
2. [Cos'è VITRINE](#what)
3. [Come una scena diventa immagine](#stack)
4. [Cosa fa il motore](#engine)
5. [Partire in cinque passi](#start)
6. [Cosa c'è nel pacchetto](#package)
7. [Collegare il tuo prodotto](#wire)
8. [Controlla prima di pubblicare](#check)
9. [Prima di iniziare](#notes)
10. [Funziona in qualsiasi lingua](#languages)
11. [Contenuto del repository](#files)
12. [Crediti e diritti](#rights)

<a name="see"></a>
## 🖼️ 1. Guardalo prima di leggerlo

In questo repository ci sono tre siti completi: un negozio, un portfolio e una pagina aziendale. Ognuno è stato costruito su Linux con `g++`, verificato e percorso da capo a fondo a 1440 px e 390 px. Le immagini qui sotto sono quelle esecuzioni, non dei mockup.

### Tre siti completi, costruiti con la skill

Ognuno ha seguito il percorso intero: tipo di sito, concetto scritto, direzione artistica, costruzione, `build` / `audit` / `verify`, poi una critica con voto. Nulla di quanto segue è disegnato a mano o generato da un modello: ogni immagine è un render di geometria C++ nel `product.cpp` di quell'esempio.

| Tipo | L'idea | Cosa si muove | File |
| --- | --- | --- | --- |
| **Negozio**<br><sub>Gelato</sub> | Una coppetta che si costruisce davanti a te. Il gusto scelto cambia il colore **e la forma** della pallina; il numero di palline aggiunge davvero una terza, con la sua inclinazione. | Pulsanti dei gusti, cursore delle palline, aggiungi al carrello | [`examples/gelato`](examples/gelato) · <img src="assets/gelato.png" width="220" alt="Negozio di gelato"> |
| **Portfolio**<br><sub>Index</sub> | Quattro lastre e una sfera: chiuse sono una scultura sola, aperte ogni lastra diventa un progetto dell'indice. Silenzioso ed editoriale, senza prezzi e senza carrello. | Trascina per ruotare, spazio apre l'indice, le righe guidano la separazione | [`examples/portfolio`](examples/portfolio) · <img src="assets/portfolio.png" width="220" alt="Sito portfolio"> |
| **Impresa**<br><sub>Sections</sub> | Un telaio in cemento che arriva come arriva in cantiere: sei solai impilati sul magrone, quattro pilastri in piedi, il nucleo verniciato al suo posto. Premi costruisci e ogni solaio sale in ordine. | Costruisci il telaio, trascina per ruotare, contatore dei piani | [`examples/sections`](examples/sections) · <img src="assets/sections.png" width="220" alt="Sito dell'impresa di costruzioni"> |

Ogni cartella di esempio contiene `product.cpp` (la geometria), `views.json` (le camere), `journey.json` (il percorso che fa il verificatore) e `design.md` (il concetto scritto, le alternative scartate, il cancello di unicità e il voto). Copia i quattro file in una copia di questo pacchetto ed esegui `python3 build.py && python3 audit.py && python3 verify.py` per riprodurre gli stessi numeri.

| Esempio | Triangoli | Build | Fotogramma più lento (1440) | Voto |
| --- | --- | --- | --- | --- |
| Gelato | 52.752 | 2,30 s | 89,7 ms | 78 / 100 |
| Portfolio | 41.616 | 3,41 s | 78,0 ms | 79 / 100 |
| Sections | 79.904 | 2,72 s | 193,0 ms | 82 / 100 |

<sub>GL software, su una macchina. Una GPU vera è molto più veloce; questi sono numeri misurati, non stime.</sub>

<p align="center">
  <img src="assets/example-desktop.png" alt="Negozio di esempio a 1440 px" width="100%">
  <img src="assets/example-mobile.png" alt="Negozio di esempio a 390 px" width="42%">
</p>

<p align="center"><sub>Gli esempi precedenti restano come sono: <b>Cartesian</b>, una sedia di sedici pezzi, <b>Ember No. 3</b>, una candela la cui cera si consuma con una sola traslazione, e <b>Lattice</b>, un anello tagliato in due modi dalla stessa sorgente. Ogni pezzo porta con sé il proprio spostamento e il proprio asse, così un solo valore di avanzamento porta il mucchio fino ai suoi incastri.</sub></p>

<a name="what"></a>
## 🧠 2. Cos'è VITRINE

Una skill è un insieme di istruzioni che un agente legge prima di iniziare. La prima istruzione di VITRINE è dura: **le immagini del prodotto non si generano, si renderizzano.** Ogni superficie, ogni riflesso, ogni ombra è calcolata da geometria che puoi leggere come codice sorgente.

Questo cambia quello che l'agente fa con una richiesta vaga. Non può prendere la foto di una lampada: deve decidere che il paralume è un cono, l'asta un cilindro, la base una coppa, e che il paralume sale lungo l'asse Y quando il visitatore apre. Quelle decisioni sono il progetto.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/pipeline-dark.svg">
    <img src="assets/pipeline-light.svg" alt="Cinque fasi: brief, sorgente del prodotto, build, render, vetrina" width="100%">
  </picture>
</p>

| Fase | Cosa esiste dopo |
| --- | --- |
| Brief | Una decisione di prodotto: forma, finitura e l'unico dettaglio che vale la pena mostrare |
| `product.cpp` | Superfici parametriche con materiale, movimento e perno |
| `python build.py` | Mesh compilata, validata, con hash, renderizzata in PNG |
| `generated/` | `scene.js` per il browser, più un PNG per ogni vista |
| Vetrina | Scena dal vivo, cambio finitura, carrello, tastiera e touch |

<a name="stack"></a>
## ⚙️ 3. Come una scena diventa immagine

Il renderer è un singolo file C++17 senza dipendenze. Riceve la mesh sullo standard input e restituisce campioni RGBA sullo standard output; Python avvolge quei byte in un contenitore PNG, senza perdita.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/render-stack-dark.svg">
    <img src="assets/render-stack-light.svg" alt="Catena di render: mesh, mappa d'ombra, luce da studio, curva di tono, risoluzione" width="100%">
  </picture>
</p>

| Passo | Cosa fa |
| --- | --- |
| Mesh | Valuta ogni patch, calcola le normali dalle derivate della superficie |
| Mappa d'ombra | Passata di profondità 2048² dalla luce chiave, PCF 4×4, bias con offset di normale |
| Luce | Speculare GGX, irradianza pesata sul coseno, sonda d'ambiente prefiltrata |
| Tono | Curva filmica e trasferimento sRGB, dither ordinato per fermare il banding |
| Risoluzione | Copertura sovracampionata, output ad alpha diretto per la pagina |

> **Perché conta.** Un'immagine generata può sembrare convincente ed essere sbagliata: il prodotto può non esistere come geometria, la luce può venire dal nulla, e nulla può essere ri-renderizzato da un'altra angolazione. Qui l'angolazione, la finitura e l'animazione sono input. Cambi una riga e il catalogo si ricostruisce.

<a name="engine"></a>
## 🎛️ 4. Cosa fa il motore

**Render.** Mappa d'ombra con bordi morbidi, ambiente da studio procedurale per metallo e vetro, BRDF a conservazione di energia, tone mapping filmico, bordi sovracampionati e un seme fisso, così la stessa sorgente produce sempre gli stessi byte.

**Viewer.** Un dito ruota l'oggetto con inerzia, due dita fanno pinch zoom, la rotella ingrandisce, le frecce ruotano, lo spazio apre e chiude, `R` riporta tutto. I pulsanti di finitura chiamano `setColors`, e ogni cambiamento ridipinge dallo stesso file di scena da cui sono nati i render.

**Build.** Compila prodotto e renderer in parallelo, valida ogni patch (id unici, normali unitarie, vertici finiti, indici validi), renderizza le viste in concorrenza e scrive un manifest con dimensioni e SHA-256 di ogni asset.

**Controllo.** `audit.py` fallisce se un file manca, è vecchio, vuoto, malformato, non tracciato o fuori budget. `verify.py` guida un browser vero: primo viewport, parità di draw call con la scena C++, un trascinamento che deve muovere l'oggetto, il cambio finitura, l'animazione del coperchio, il movimento ridotto e il fallback senza WebGL.

<a name="start"></a>
## 🚀 5. Partire in cinque passi

1. Scarica [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip) da questo repository.
2. Apri un progetto vuoto nel tuo agente di codice ([Codex](https://openai.com/codex/), Claude Code, OpenCode — qualsiasi agente che legga file ed esegua comandi).
3. Allega lo zip e descrivi il prodotto in una o due righe: *"un vaso in ottone con coperchio"*.
4. Lascia che costruisca, poi apri l'anteprima locale e prova l'oggetto.
5. Chiedi una modifica — una finitura, un'angolazione, una rivelazione più lenta — e guarda il catalogo ricostruirsi.

La stessa cosa a mano, dal repository:

```bash
git clone https://github.com/USER/VITRINE.git
cd VITRINE
mkdir shop && cp -r vitrine/. shop/ && cp examples/cartesian/* shop/
cd shop
python vitrine.py build    # compile, validate, render
python vitrine.py audit    # prove the files on disk came from the build
python vitrine.py serve    # http://localhost:8000
```

Poi apri `http://localhost:8000`. Su Windows copia il contenuto di `vitrine/` e `examples/cartesian/` in una cartella nuova ed esegui gli ultimi due comandi.

**Cosa serve:** Python 3 e un compilatore C++17 (`g++`, `clang++` o MSVC; imposta `CXX` per sceglierne uno). Nessuna libreria, nessun download, nessuna rete. `python vitrine.py verify` richiede in più Playwright e un browser basato su Chromium.

> **Tempo.** L'esempio della sedia si costruisce in circa due secondi su un portatile e renderizza un catalogo di sei viste da 72.288 triangoli. Una prima vetrina completa partendo da un brief richiede all'agente decine di minuti, non secondi: la maggior parte sono decisioni di progetto, non compilazione.

<a name="package"></a>
## 🧩 6. Cosa c'è nel pacchetto

| Percorso | Ruolo |
| --- | --- |
| [`vitrine/SKILL.md`](vitrine/SKILL.md) | La skill stessa: trigger, regole, flusso di lavoro, cancelli di qualità |
| [`vitrine/README.md`](vitrine/README.md) | Guida al motore: patch, viste, comandi di build e controllo |
| [`vitrine/AGENTS.md`](vitrine/AGENTS.md) · [`CLAUDE.md`](vitrine/CLAUDE.md) · [`GEMINI.md`](vitrine/GEMINI.md) | Adattatori per ogni agente, tutti puntati a `SKILL.md` |
| [`vitrine/engine/`](vitrine/engine/) | `vitrine.hpp`, `render.cpp`, `viewer.js` |
| [`vitrine/build.py`](vitrine/build.py) · [`audit.py`](vitrine/audit.py) · [`verify.py`](vitrine/verify.py) | Build, audit degli asset, controllo nel browser |
| [`vitrine/references/studio-finish.md`](vitrine/references/studio-finish.md) | Checklist di luci, materiali e finiture |
| [`vitrine/.agents/skills/`](vitrine/.agents/skills/) · [`vitrine/.claude/skills/`](vitrine/.claude/skills/) | Copie pronte per Codex e Claude Code |

<a name="wire"></a>
## 🔌 7. Collegare il tuo prodotto

Un prodotto è una funzione. Includi l'header, descrivi le superfici, costruisci.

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

Le viste sono dati, non codice:

```json
{
  "hero": {"size": [1200, 1200], "distance": 4.3, "yaw": 0.38, "pitch": 0.10, "samples": 2},
  "verdigris": {"size": [720, 720], "distance": 4.4, "yaw": 0.30,
                "colors": {"body": "#3E7F6E", "lid": "#3E7F6E"}}
}
```

E la pagina è tua: il viewer disegna soltanto.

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
## 🧪 8. Controlla prima di pubblicare

| Comando | Cosa rifiuta |
| --- | --- |
| `vitrine build` | Una sorgente mancante, una patch non valida, una normale sbagliata, una mesh vuota |
| `vitrine audit` | Un render vecchio o mancante, un'immagine vuota, un'immagine che la build non ha mai prodotto, un'immagine incorporata, un file fuori budget |
| `vitrine verify` | Una canvas fuori dal primo viewport, draw call che non tornano con la scena C++, un trascinamento che non muove l'oggetto, un cambio finitura rotto, un fallback assente |

`journey.json` descrive il percorso di un visitatore; il controllo lo segue e prova che ogni immagine lungo la strada viene dalla build.

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

> **Se un controllo fallisce, la build non è finita.** Correggi la sorgente, non il controllo. Cancellare un controllo per ottenere il verde è l'unica cosa che la skill vieta del tutto.

<a name="notes"></a>
## ⚠️ 9. Prima di iniziare

- Il consumo di token è reale: una vetrina completa è una conversazione lunga con un agente.
- Rileggi quello che l'agente scrive prima di eseguirlo. `build.py` compila ed esegue C++ sulla tua macchina.
- Il negozio di esempio è una dimostrazione: prezzi, carrello e checkout sono illustrativi.
- La vista dal vivo richiede WebGL 2. Senza, la pagina ripiega sul PNG renderizzato: per questo il render non è mai opzionale.
- Il rendering software (browser headless, macchina virtuale) è lento per scelta di misura: il rapporto sui tempi dice cosa ha fatto quella macchina, non quanto sarà veloce il tuo portatile.

<a name="languages"></a>
## 🌍 10. Funziona in qualsiasi lingua

Puoi dare il brief alla skill in qualsiasi lingua, anche dialetti e gergo tecnico misto. L'agente risponde nella tua lingua, scrive ogni file, identificatore, commento e documento in inglese, e traduce i termini locali nella decisione di prodotto giusta invece che alla lettera. Questo README esce in tredici lingue; se due versioni non concordano, vale l'edizione inglese.

<a name="files"></a>
## 📁 11. Contenuto del repository

```
VITRINE/
├── VITRINE-SKILL.zip            the package, ready to attach to an agent
├── vitrine/                     the same files, readable
│   ├── SKILL.md               the skill: triggers, rules, workflow, gates
│   ├── README.md              engine guide
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── agents/openai.yaml
│   ├── vitrine.py · build.py · audit.py · verify.py · native.py
│   ├── engine/                vitrine.hpp · render.cpp · viewer.js
│   ├── references/            studio-finish.md
│   ├── .agents/skills/        drop-in for Codex
│   └── .claude/skills/        drop-in for Claude Code
├── examples/                  worked sites and products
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
├── assets/                    banner, pipeline diagrams, build screenshots
└── LICENSE
```

<a name="rights"></a>
## 🧾 12. Crediti e diritti

- Questo progetto è un fork della skill **Saql** di **Python Arabic** — [github.com/Pythonation/saql-3d-stores](https://github.com/Pythonation/saql-3d-stores) — e ne mantiene la licenza MIT invariata in [`LICENSE`](LICENSE).
- I cinque negozi demo pubblicati dall'autore originale su [3d.pythonation.com](https://3d.pythonation.com) sono suoi. Le loro immagini e i loro link restano attribuiti a lui e non sono modificati qui.
- I diagrammi e i marchi in [`assets/`](assets/) sono SVG puri, generati da questo repository. Il banner e le schermate di prodotto sono render dei prodotti in [`examples/`](examples/), prodotti da `vitrine/engine/render.cpp`.
- Rilasciato con **licenza MIT**. Vedi [`LICENSE`](LICENSE).

---

**Una regola, sopra tutte le altre:** se l'immagine non può essere ri-renderizzata dalla sorgente da un'altra angolazione, non appartiene al negozio.
