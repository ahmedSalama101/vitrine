<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: negozi 3D interattivi fatti solo di codice" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md"><b>Italiano</b></a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# Vitrine: negozi 3D interattivi, fatti di codice

Vitrine è una skill per agenti di codice. La alleghi, descrivi il negozio in una riga, e scrive il prodotto come geometria in C++, rende le immagini con il suo motore e ti consegna una pagina in cui il prodotto gira, si apre e cambia colore in WebGL 2.

## Indice

1. [Che cos'è Vitrine](#what)
2. [Demo dal vivo](#demos)
3. [Installazione](#install)
4. [Come si usa](#use)
5. [Che cosa costruisce](#builds)
6. [Come funziona la build](#how)
7. [Struttura del progetto](#layout)
8. [Controlla il risultato](#check)
9. [Lingue](#languages)
10. [Licenza](#license)

<a name="what"></a>
## 1. 1. Che cos'è Vitrine

- **Geometria, non immagini.** Il prodotto è una funzione C++: punti, triangoli, materiali, luci. La build la compila e rende le immagini da sé.
- **Un comando.** `python build.py` compila la scena, rende ogni immagine che serve alla pagina e scrive il JavaScript che gira nel browser.
- **Interattiva fin da subito.** La stessa geometria è disegnata dal vivo in WebGL 2: trascina per girare, clicca per aprire, cambia un colore o un gusto.
- **Deterministica.** Lo stesso sorgente dà lo stesso hash di build e le stesse immagini, ogni volta, su ogni macchina.
- **Senza servizi esterni.** Niente account, niente chiavi API, niente font o librerie scaricate da internet.

<a name="demos"></a>
## 2. 2. Demo dal vivo

Tre negozi costruiti con questa skill, serviti da questo repository su GitHub Pages:

| Demo | Che cosa puoi fare | Link |
| --- | --- | --- |
| Gelateria | Tre palline si compongono davanti a te: trascina per girare la coppetta, cambia gusto, aggiungi una pallina | [ahmedsalama101.github.io/vitrine/gelato](https://ahmedsalama101.github.io/vitrine/gelato/) |
| Portfolio | Un indice di studio dove ogni progetto è un oggetto che giri e apri | [ahmedsalama101.github.io/vitrine/portfolio](https://ahmedsalama101.github.io/vitrine/portfolio/) |
| Costruzioni | La struttura prima delle finiture: premi costruisci e i piani arrivano uno alla volta | [ahmedsalama101.github.io/vitrine/construction](https://ahmedsalama101.github.io/vitrine/construction/) |

Tutti e tre in una pagina: [ahmedsalama101.github.io/vitrine](https://ahmedsalama101.github.io/vitrine/)

<a name="install"></a>
## 3. 3. Installazione

Serve Python 3.10 o superiore, un compilatore C++ (`g++`, `clang++` o MSVC) e un browser con WebGL 2. Nient'altro.

```bash
git clone https://github.com/ahmedSalama101/vitrine.git
cd vitrine
```

Oppure scarica `VITRINE-CPP-ONLY-NO-IMAGEGEN.zip` da questo repository e scompattalo. Lo zip contiene la cartella della skill così com'è.

<a name="use"></a>
## 4. 4. Come si usa

Allega la cartella `skill/`, o lo zip, al tuo agente di codice, poi descrivi il negozio in una riga.

**Codex** — allega la cartella in un nuovo progetto, poi scrivi:

```
متجر أباجورة
```

**Claude Code** — metti `skill/` nel progetto e scrivi la stessa riga.

**OpenCode** — stessa skill, stessa riga, modello gratuito.

L'agente legge la skill, scrive `product.cpp`, lancia la build e ti dà una pagina da aprire.

<a name="builds"></a>
## 5. 5. Che cosa costruisce

| File | Che cos'è |
| --- | --- |
| `product.cpp` | Il prodotto come geometria: una funzione che riempie la scena di parti, materiali e luci |
| `views.json` | La camera di ogni immagine che serve alla pagina |
| `build.py` | La build: compila il C++, rende le immagini e scrive la scena per il browser |
| `engine/` | Il motore di rendering in C++ e il viewer in JavaScript |
| `generated/` | Le immagini, la scena e il report scritti dalla build |

<a name="how"></a>
## 6. 6. Come funziona la build

<p align="center"><img src="images/how_it_works.jpg" alt="Come nasce una pagina Vitrine" width="100%"></p>

1. **Prompt.** Scrivi il negozio in una riga, la skill legge la cartella e sceglie il layout.
2. **`product.cpp`.** Il prodotto si scrive come geometria: una lampada, una coppetta, un telaio, fatti di punti e triangoli.
3. **`python build.py`.** La build compila il C++, rende ogni immagine della pagina e scrive il file della scena.
4. **`viewer.js`.** Il browser disegna la stessa geometria in WebGL 2: trascina per girare, clicca per aprire, scegli un colore.

<a name="layout"></a>
## 7. 7. Struttura del progetto

```
vitrine/
├─ skill/            la skill che alleghi al tuo agente
│  ├─ SKILL.md       il flusso che segue l'agente
│  ├─ build.py       la build
│  ├─ engine/        motore e viewer
│  ├─ references/    note di direzione artistica e valutazione
│  └─ agents/        adattatori per Codex, Claude Code e OpenCode
├─ example/          il progetto più piccolo: una lampada, tre immagini
├─ images/           le immagini di questo README
└─ VITRINE-CPP-ONLY-NO-IMAGEGEN.zip   la skill, pronta da allegare
```

<a name="check"></a>
## 8. 8. Controlla il risultato

```bash
cd example
python ../skill/build.py     # costruisce la scena e le immagini
python ../skill/audit.py     # controlla che ogni immagine chiesta dalla pagina esista e corrisponda alla build
python ../skill/verify.py    # apre la pagina nel browser e controlla che la scena si disegni
```

`build.py` stampa un report: l'hash, le parti, il numero di vertici e triangoli, e dimensione e hash di ogni immagine scritta.

<a name="languages"></a>
## 9. 9. Lingue

Questo README esiste in 14 lingue: العربية, English, 简体中文, Español, Français, Deutsch, Português, Italiano, Русский, Türkçe, 日本語, 한국어, हिन्दी, Bahasa Indonesia. La barra in alto di ogni file serve a cambiare, e tutte le versioni coprono le stesse sezioni.

La skill risponde nella lingua in cui le scrivi. Comandi, nomi dei file e codice restano come sono.

<a name="license"></a>
## 10. 10. Licenza

MIT. Vedi [LICENSE](LICENSE).
