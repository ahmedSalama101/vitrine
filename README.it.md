<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: negozi 3D interattivi fatti solo di codice" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md"><b>Italiano</b></a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# 🧊 Saql: negozi 3D interattivi… solo con il codice

**📺 L'episodio su YouTube: [guardalo sul canale Python Arabic](https://youtu.be/JKZITJka0wk)**

Hai mai visto un negozio in cui il pezzo si apre davanti a te, gira con il mouse e cambia colore con un clic? Nulla in quelle pagine è stato disegnato da un generatore di immagini o video. Ogni modello è scritto in <bdi>C++</bdi> e il browser lo mostra dal vivo con WebGL 2.

Questo repository è quello che abbiamo promesso nell'episodio:

- Il pacchetto della skill «Saql» esattamente come l'abbiamo allegato a Codex nell'episodio: [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip).
- Gli stessi file, aperti nella cartella [`skill/`](skill/) per leggerli prima di usarli.
- Un piccolo esempio pronto da provare sulla tua macchina: una lampada fatta di tre superfici nella cartella [`example/`](example/).
- I link dei cinque negozi dell'episodio per provarli tu stesso.

## 📑 Indice

1. [Prova i negozi tu stesso](#stores)
2. [Cos'è «Saql»?](#what)
3. [Iniziare in Codex come nell'episodio](#codex)
4. [Pubblicare il tuo negozio su Hostinger tramite Hostinger Connector](#hostinger)
5. [La stessa skill con un agente gratuito: OpenCode](#opencode)
6. [Provare il piccolo esempio sulla tua macchina](#example)
7. [Prima di iniziare](#notes)
8. [Contenuto del repository](#files)
9. [Diritti](#rights)
10. [Sostieni il contenuto](#support)

<a name="stores"></a>
## 🛍️ 1. Prova i negozi tu stesso

<p align="center"><img src="images/stores.jpg" alt="I cinque negozi" width="100%"></p>

| Negozio | Cosa provi | Link |
| --- | --- | --- |
| Luqayma | Il dolce si apre e il ripieno si allunga; trascina per ruotarlo e cambia gusto | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | La scarpa si scompone nelle sue parti e personalizzi una scarpa ma non l'altra | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | Cambia i colori del diffusore e osserva riflessi e ombre | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | Un'esperienza sonora generata dal codice: accendi e spegni l'isolamento | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | Scegli il gusto, scuoti la bottiglia perché i due strati si mescolino, poi clicca e si separano | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

Tutti i negozi in una pagina: [3d.pythonation.com](https://3d.pythonation.com)

E il negozio che Codex ha costruito davanti a te nell'episodio e poi pubblicato tramite Hostinger: [abajoura.pythonation.com](https://abajoura.pythonation.com)

> Questi sono negozi dimostrativi: prezzi e carrello servono solo alla visualizzazione e non c'è alcun pagamento reale. Il suono di «Mawj One» è una simulazione, non un test reale dell'isolamento del diffusore.

<a name="what"></a>
## 🧠 2. Cos'è «Saql»?

Una skill è un insieme di istruzioni e un piccolo motore che un agente di codice (Codex, Claude Code o OpenCode) legge prima di iniziare. La prima regola è semplice: **nessun generatore di immagini in nessuna fase.** Ogni immagine e ogni modello della pagina escono da codice <bdi>C++</bdi>.

<p align="center"><img src="images/how_it_works.jpg" alt="Come nasce la pagina" width="100%"></p>

1. L'agente scrive `product.cpp` e vi descrive il prodotto come superfici matematiche: la forma di ogni parte, il materiale e il colore, e l'asse attorno a cui si muove.
2. Esegue `python build.py`, che compila ed esegue il codice, valida la mesh e renderizza le immagini fisse con il renderer <bdi>C++</bdi> in `engine/render.cpp`.
3. Il risultato è il file dei modelli `generated/scene.js` e immagini PNG per la pagina e le varianti di colore.
4. `engine/viewer.js` mostra lo stesso modello dal vivo nel browser con WebGL 2: ruotare, aprire, cambiare colori.
5. `audit.py` dimostra che ogni immagine del sito viene dalla build, e `verify.py` apre la pagina alla larghezza desktop e mobile e percorre il cammino fino al carrello.

<a name="codex"></a>
## 🚀 3. Iniziare in Codex come nell'episodio

<p align="center"><img src="images/codex.jpg" alt="Allegare la skill in Codex e chiedere un negozio di lampade" width="70%"></p>

1. Scarica [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip) da questo repository.
2. Apri un progetto nuovo e vuoto in [Codex](https://openai.com/codex/).
3. Allega il file e scrivi la tua richiesta, anche se sono due parole: «negozio di lampade».
4. Aspetta che la build finisca, poi apri l'anteprima locale e prova il negozio.

C'è un secondo modo: copia il contenuto della cartella [`skill/`](skill/) nella radice del tuo progetto. Troverai `AGENTS.md` per Codex, `CLAUDE.md` per Claude Code e `GEMINI.md`, tutti puntati a `SKILL.md`. C'è anche una copia pronta della skill in `.agents/skills/saql` e `.claude/skills/saql`.

**Cosa serve sulla tua macchina:** Python 3 e un compilatore <bdi>C++17</bdi> come g++, clang++ o MSVC. Per indicare un compilatore preciso usa la variabile `CXX`. Nessuna libreria esterna e nessun download. Solo il controllo automatico in `verify.py` richiede Playwright.

**Tempo:** nell'episodio Codex ha lavorato circa mezz'ora prima che uscisse la prima versione completa, quindi non avere fretta.

<a name="hostinger"></a>
## 🔌 4. Pubblicare il tuo negozio su Hostinger tramite Hostinger Connector

**🎁 Campagna di Capodanno di Hostinger: [hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT), e usa il codice `PYTHONARABIC10` per uno sconto extra.**

<p align="center"><img src="images/connector.jpg" alt="Il comando di connessione dal pannello Hostinger" width="100%"></p>

1. Dal pannello hPanel apri **Dev tools**, poi **API**, poi **Connect your tools**.
2. Scegli il tuo agente (nell'episodio abbiamo scelto Codex), poi **Manual setup**, e copia il comando di connessione. Questo è il comando che ci ha mostrato:

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. Esegui il comando (nell'episodio l'abbiamo incollato nella conversazione di Codex stessa), poi approva l'accesso dalla pagina Hostinger nel browser. Non devi copiare nessuna chiave API.
4. Verifica che la connessione funzioni: chiedi a Codex «mostra i domini del mio account».
5. Chiedi la pubblicazione: «pubblica il negozio di lampade su un sottodominio del mio dominio».
6. Per modificare più tardi: chiedi la modifica a Codex e rileggila, poi digli «spingi l'aggiornamento sul sito».

<p align="center"><img src="images/before_after.jpg" alt="Prima e dopo l'aggiornamento" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. La stessa skill con un agente gratuito: OpenCode

<p align="center"><img src="images/opencode.jpg" alt="Dar Al-Bariwat di OpenCode" width="100%"></p>

Alla fine dell'episodio abbiamo dato lo stesso pacchetto a [OpenCode](https://opencode.ai) con un modello gratuito (DeepSeek V4.1 Flash dalla lista OpenCode Free), e ha costruito un negozio nuovo di zecca: «Dar Al-Bariwat». Il metodo è lo stesso: allega il file e scrivi la richiesta.

> ⚠️ **Attenzione:** questa skill può consumare molti token e può esaurire la quota gratuita giornaliera.

<a name="example"></a>
## 🧪 6. Provare il piccolo esempio sulla tua macchina

<p align="center"><img src="images/example_lamp.jpg" alt="L'esempio della lampada" width="100%"></p>

Nella cartella [`example/`](example/) c'è una lampada fatta di tre superfici (paralume, stelo e base) e una pagina con un visualizzatore dal vivo: trascina per ruotare, scegli il colore del paralume, poi aprila. Metti i file della skill e l'esempio in una cartella, poi compila ed esegui:

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

Poi apri `http://localhost:8000` nel browser. Su Windows copia il contenuto di `skill` e i file di `example` in una cartella nuova come preferisci ed esegui gli ultimi due comandi.

Abbiamo provato questo esempio su Linux con g++ e Python 3: la build produce `generated/hero.png` e due immagini per i due colori, e la pagina funziona con WebGL 2.

<a name="notes"></a>
## ⚠️ 7. Prima di iniziare

- Il consumo di token è alto, soprattutto con modelli gratuiti.
- La build può essere lunga, e rileggi quello che l'agente scrive prima di eseguirlo sulla tua macchina.
- I negozi qui sono dimostrazioni: prezzi e carrello servono solo alla visualizzazione e non c'è alcun pagamento reale.
- La vista dal vivo richiede un browser con WebGL 2. Se non c'è, l'immagine renderizzata resta al suo posto.

<a name="files"></a>
## 📁 8. Contenuto del repository

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   il pacchetto esattamente come l'abbiamo allegato nell'episodio
├── skill/                          lo stesso pacchetto, aperto da leggere
│   ├── SKILL.md                    le istruzioni della skill
│   ├── README.md                   la guida al motore e alla verifica
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        build e rendering
│   ├── audit.py · verify.py        controlli su asset e pagina
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        copia per Codex
│   └── .claude/skills/saql/        copia per Claude Code
├── example/                        l'esempio della lampada
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. Diritti

- L'episodio è sponsorizzato da Hostinger (una partnership pagata).
- Codex è uno strumento di OpenAI e OpenCode è un progetto open source; ognuno ha i suoi termini.
- I file di questo repository sono con licenza MIT (vedi [`LICENSE`](LICENSE)).

<a name="support"></a>
## 🤝 10. Sostieni il contenuto

- Metti una ⭐ al repository se ti è stato utile, e apri una Issue se trovi un errore o hai un miglioramento.
- Sostieni il canale su [Patreon](https://www.patreon.com/pythonation) o [PayPal](https://www.paypal.me/pythonation).
- Seguici: [YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

Quale negozio costruirai per primo? Raccontacelo nei commenti dell'episodio.
