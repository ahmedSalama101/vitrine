<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.svg">
    <img src="assets/banner-light.svg" alt="VITRINE — une géométrie rendue par le code" width="100%">
  </picture>
</p>

<p align="center"><sub>
<a href="README.md">English</a> · <a href="README.ar.md">العربية</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md"><b>Français</b></a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a>
</sub></p>

# 🛠️ VITRINE : une boutique 3D construite uniquement avec du code

**VITRINE transforme une demande écrite en boutique 3D fonctionnelle, et chaque pixel sort d'un moteur de rendu écrit en C++. Aucun générateur d'images n'intervient dans la chaîne.**

Vous décrivez un produit. L'agent écrit `product.cpp`, qui décrit l'objet en surfaces mathématiques : la forme de chaque pièce, sa matière, l'axe autour duquel elle tourne. Une étape de compilation compile ce source, rend les images du catalogue sur votre machine et écrit un fichier de scène que le navigateur dessine en direct avec WebGL 2. Faites glisser pour tourner, pincez pour zoomer, changez la finition, ouvrez le couvercle.

Rien n'est téléchargé, rien n'est produit par un modèle, et les images ne quittent pas votre machine.

- Le paquet de la compétence, prêt à joindre à un agent : [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip).
- Les mêmes fichiers, lisibles : [`vitrine/`](vitrine/).
- Six exemples dans [`examples/`](examples/) : une boutique de glaces, un portfolio et une entreprise de construction comme sites complets, plus une chaise qui s'assemble, une bougie qui se consume et une bague taillée de deux façons.

> **Note honnête sur la démo.** Les prix, le panier et le paiement de l'exemple sont illustratifs ; rien n'est facturé ni expédié. Toutes les images produit, bannière comprise, sont rendues par `vitrine/engine/render.cpp` pendant `python build.py`.

## 📑 Sommaire

1. [Voir avant de lire](#see)
2. [Ce qu'est VITRINE](#what)
3. [Comment une scène devient une image](#stack)
4. [Ce que fait le moteur](#engine)
5. [Démarrer en cinq étapes](#start)
6. [Ce que contient le paquet](#package)
7. [Brancher votre produit](#wire)
8. [Vérifier avant de livrer](#check)
9. [Avant de commencer](#notes)
10. [Fonctionne dans toutes les langues](#languages)
11. [Contenu du dépôt](#files)
12. [Crédits et droits](#rights)

<a name="see"></a>
## 🖼️ 1. À voir avant de lire

Trois sites complets sont livrés dans ce dépôt : une boutique, un portfolio et une page d'entreprise. Chacun a été construit sous Linux avec `g++`, audité et parcouru de bout en bout en 1440 px et en 390 px. Les images ci-dessous viennent de ces exécutions, pas de maquettes.

### Trois sites complets, construits avec le skill

Chacun a suivi le chemin entier : type de site, concept écrit, direction artistique, construction, `build` / `audit` / `verify`, puis une critique notée. Rien de ce qui suit n'est dessiné à la main ni généré par un modèle : chaque image est un rendu de géométrie C++ dans le `product.cpp` de l'exemple.

| Type | L'idée | Ce qui bouge | Fichiers |
| --- | --- | --- | --- |
| **Boutique**<br><sub>Gelato</sub> | Un pot qui se construit devant vous. Le parfum choisi change la couleur **et la forme** de la boule ; le nombre de boules ajoute une vraie troisième boule, avec son inclinaison. | Pastilles de parfum, curseur de boules, panier | [`examples/gelato`](examples/gelato) · <img src="assets/gelato.png" width="220" alt="Boutique de glaces"> |
| **Portfolio**<br><sub>Index</sub> | Quatre plateaux et une sphère : fermés, une seule sculpture ; ouverts, chaque plateau devient un projet de l'index. Calme et éditorial, sans prix ni panier. | Glisser pour tourner, espace ouvre l'index, les lignes mènent la séparation | [`examples/portfolio`](examples/portfolio) · <img src="assets/portfolio.png" width="220" alt="Page de portfolio"> |
| **Entreprise**<br><sub>Sections</sub> | Une ossature béton qui arrive comme sur un chantier : six planchers empilés sur le radier, quatre poteaux debout, le noyau peint en place. Appuyez sur construire et chaque plancher monte dans l'ordre. | Construire l'ossature, glisser pour tourner, compteur de niveaux | [`examples/sections`](examples/sections) · <img src="assets/sections.png" width="220" alt="Page de l'entreprise de construction"> |

Chaque dossier d'exemple contient `product.cpp` (la géométrie), `views.json` (les caméras), `journey.json` (le parcours du vérificateur) et `design.md` (le concept écrit, les alternatives écartées, la porte d'unicité et la note). Copiez les quatre fichiers dans une copie de ce paquet et lancez `python3 build.py && python3 audit.py && python3 verify.py` pour retrouver les mêmes chiffres.

| Exemple | Triangles | Construction | Image la plus lente (1440) | Note |
| --- | --- | --- | --- | --- |
| Gelato | 52 752 | 2,30 s | 89,7 ms | 78 / 100 |
| Portfolio | 41 616 | 3,41 s | 78,0 ms | 79 / 100 |
| Sections | 79 904 | 2,72 s | 193,0 ms | 82 / 100 |

<sub>GL logiciel, sur une machine. Une vraie GPU est bien plus rapide ; ce sont des chiffres mesurés, pas des estimations.</sub>

<p align="center">
  <img src="assets/example-desktop.png" alt="Boutique d'exemple en 1440 px" width="100%">
  <img src="assets/example-mobile.png" alt="Boutique d'exemple en 390 px" width="42%">
</p>

<p align="center"><sub>Les exemples précédents restent tels quels : <b>Cartesian</b>, une chaise en seize pièces, <b>Ember No. 3</b>, une bougie dont la cire se consume par une seule translation, et <b>Lattice</b>, une bague taillée de deux façons depuis la même source. Chaque pièce porte son propre déplacement et son axe, si bien qu'une seule valeur de progression mène le tas jusqu'à ses assemblages.</sub></p>

<a name="what"></a>
## 🧠 2. Ce qu'est VITRINE

Une compétence est un ensemble d'instructions que l'agent lit avant de commencer. La première de VITRINE est catégorique : **l'image du produit n'est pas générée, elle est rendue.** Chaque surface, chaque reflet, chaque ombre est calculé à partir d'une géométrie que vous pouvez lire comme du code.

Cela change ce que fait l'agent face à une demande floue. Il ne peut pas prendre une photo de lampe : il doit décider que l'abat-jour est un cône, le fût un cylindre, le pied une coupe, et que l'abat-jour monte sur l'axe Y quand le visiteur ouvre. Ces décisions sont le design.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/pipeline-dark.svg">
    <img src="assets/pipeline-light.svg" alt="Cinq étapes : demande, source du produit, compilation, rendus, boutique" width="100%">
  </picture>
</p>

| Étape | Ce qui existe ensuite |
| --- | --- |
| Demande | Une décision produit : forme, finition et le seul détail qui mérite d'être révélé |
| `product.cpp` | Surfaces paramétriques avec matière, mouvement et point de pivot |
| `python build.py` | Maillage compilé, validé, haché, rendu en PNG |
| `generated/` | `scene.js` pour le navigateur et un PNG par vue |
| Boutique | Scène en direct, changement de finition, panier, clavier et gestes |

<a name="stack"></a>
## ⚙️ 3. Comment une scène devient une image

Le moteur de rendu est un seul fichier C++17 sans dépendance. Il lit le maillage sur l'entrée standard et renvoie des échantillons RGBA sur la sortie ; Python ne fait qu'emballer ces octets dans un PNG, sans perte.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/render-stack-dark.svg">
    <img src="assets/render-stack-light.svg" alt="Étapes du rendu : maillage, carte d'ombre, lumière de studio, courbe tonale, composition" width="100%">
  </picture>
</p>

| Étape | Rôle |
| --- | --- |
| Maillage | Évalue chaque surface et calcule les normales à partir des dérivées |
| Ombres | Carte de profondeur 2048² depuis la lumière principale, PCF 4×4, biais par normale |
| Lumière | Spéculaire GGX, irradiance pondérée par le cosinus, sonde d'environnement préfiltrée |
| Ton | Courbe filmique et transfert sRGB, tramage ordonné contre le banding |
| Composition | Couverture suréchantillonnée et alpha direct pour la page |

> **Pourquoi c'est important.** Une image générée peut sembler convaincante et être fausse : le produit n'existe peut-être pas en géométrie, la lumière vient de nulle part, et rien ne permet de la refaire sous un autre angle. Ici, l'angle, la finition et l'animation sont des entrées. Changez une ligne et le catalogue se reconstruit.

<a name="engine"></a>
## 🎛️ 4. Ce que fait le moteur

**Rendu.** Carte d'ombre à bords doux, environnement de studio procédural pour métal et verre, BRDF conservant l'énergie, mappage tonal filmique, bords suréchantillonnés et graine fixe : la même source produit toujours les mêmes octets.

**Visionneuse.** Un doigt tourne avec inertie, deux doigts zooment, la molette zoome, les flèches tournent, l'espace ouvre et ferme, `R` réinitialise. Les boutons de finition appellent `setColors`, et chaque changement redessine depuis le fichier de scène d'où sortent les rendus.

**Compilation.** Compile le produit et le moteur en parallèle, valide chaque surface (identifiants uniques, normales unitaires, sommets finis, indices valides), rend les vues en parallèle et écrit un manifeste avec tailles et SHA-256.

**Vérification.** `audit.py` échoue sur un fichier absent, périmé, vide, mal formé, non déclaré ou hors budget. `verify.py` pilote un vrai navigateur : première fenêtre, appels de dessin identiques à la scène C++, glissement qui doit tourner, changement de finition, animation du couvercle, mouvement réduit et repli sans WebGL.

<a name="start"></a>
## 🚀 5. Démarrer en cinq étapes

1. Téléchargez [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip) depuis ce dépôt.
2. Ouvrez un projet vide dans votre agent de code ([Codex](https://openai.com/codex/), Claude Code, OpenCode ; tout agent qui lit des fichiers et exécute des commandes).
3. Joignez l'archive et décrivez le produit en une ou deux lignes : « un vase en laiton avec couvercle ».
4. Laissez compiler, puis ouvrez l'aperçu local et essayez l'objet.
5. Demandez un changement — une finition, un angle, une révélation plus lente — et regardez le catalogue se reconstruire.

La même chose à la main, depuis le dépôt :

```bash
git clone https://github.com/USER/VITRINE.git
cd VITRINE
mkdir shop && cp -r vitrine/. shop/ && cp examples/cartesian/* shop/
cd shop
python vitrine.py build    # compile, validate, render
python vitrine.py audit    # prove the files on disk came from the build
python vitrine.py serve    # http://localhost:8000
```

Puis ouvrez `http://localhost:8000`. Sous Windows, copiez le contenu de `vitrine/` et `examples/cartesian/` dans un nouveau dossier et lancez les deux dernières commandes.

**Ce qu'il faut :** Python 3 et un compilateur C++17 (`g++`, `clang++` ou MSVC ; choisissez avec `CXX`). Aucune bibliothèque, aucun téléchargement, aucun réseau. `python vitrine.py verify` demande en plus Playwright et un navigateur basé sur Chromium.

> **Temps.** L'exemple se compile en deux secondes environ sur un portable et rend 33 792 triangles en quatre images. Une première boutique complète à partir d'une demande prend des dizaines de minutes, surtout en décisions de design, pas en compilation.

<a name="package"></a>
## 🧩 6. Ce que contient le paquet

| Chemin | Rôle |
| --- | --- |
| [`vitrine/SKILL.md`](vitrine/SKILL.md) | La compétence : déclencheurs, règles, flux, seuils de qualité |
| [`vitrine/README.md`](vitrine/README.md) | Guide du moteur : surfaces, vues, commandes |
| [`vitrine/AGENTS.md`](vitrine/AGENTS.md) · [`CLAUDE.md`](vitrine/CLAUDE.md) · [`GEMINI.md`](vitrine/GEMINI.md) | Adaptateurs par agent, tous pointant vers `SKILL.md` |
| [`vitrine/engine/`](vitrine/engine/) | `vitrine.hpp`, `render.cpp`, `viewer.js` |
| [`vitrine/build.py`](vitrine/build.py) · [`audit.py`](vitrine/audit.py) · [`verify.py`](vitrine/verify.py) | Compilation, audit des ressources, vérification navigateur |
| [`vitrine/references/studio-finish.md`](vitrine/references/studio-finish.md) | Liste lumière, matières et finition |
| [`vitrine/.agents/skills/`](vitrine/.agents/skills/) · [`vitrine/.claude/skills/`](vitrine/.claude/skills/) | Copies prêtes pour Codex et Claude Code |

<a name="wire"></a>
## 🔌 7. Brancher votre produit

Un produit, c'est une fonction. Incluez l'en-tête, décrivez les surfaces, compilez.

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

Les vues sont des données, pas du code :

```json
{
  "hero": {"size": [1200, 1200], "distance": 4.3, "yaw": 0.38, "pitch": 0.10, "samples": 2},
  "verdigris": {"size": [720, 720], "distance": 4.4, "yaw": 0.30,
                "colors": {"body": "#3E7F6E", "lid": "#3E7F6E"}}
}
```

Et la page vous appartient : la visionneuse ne fait que dessiner.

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
## 🧪 8. Vérifier avant de livrer

| Commande | Ce qu'elle refuse |
| --- | --- |
| `vitrine build` | Source absente, surface invalide, normale non unitaire, maillage vide |
| `vitrine audit` | Rendu périmé ou absent, image vide, image que la compilation n'a pas produite, image intégrée, fichier hors budget |
| `vitrine verify` | Canvas hors de la première fenêtre, dessins différents de la scène C++, glissement qui ne tourne pas, changement de finition cassé, repli absent |

`journey.json` décrit le parcours du visiteur ; le vérificateur le suit et prouve que chaque image vient de la compilation.

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

> **Si une vérification échoue, la compilation n'est pas finie.** Corrigez le source, pas la vérification. Supprimer une vérification pour passer au vert est la seule chose que la compétence interdit sans nuance.

<a name="notes"></a>
## ⚠️ 9. Avant de commencer

- La consommation de tokens est réelle : une boutique complète est une longue conversation avec un agent.
- Relisez ce que l'agent écrit avant de l'exécuter. `build.py` compile et exécute du C++ sur votre machine.
- La boutique d'exemple est une démonstration : prix, panier et paiement sont illustratifs.
- La vue en direct exige WebGL 2. Sans lui, la page affiche le PNG rendu ; c'est pourquoi le rendu n'est jamais optionnel.
- Le rendu logiciel (navigateur sans GPU, machine virtuelle) est lent par nature : le temps par image décrit cette machine, pas votre portable.

<a name="languages"></a>
## 🌍 10. Fonctionne dans toutes les langues

Vous pouvez solliciter la compétence dans n'importe quelle langue, dialectes et jargon mélangé compris. L'agent répond dans votre langue, écrit en anglais chaque fichier, identifiant, commentaire et document du dépôt, et traduit le terme local en décision produit correcte plutôt qu'en traduction littérale. Ce README paraît en treize langues ; l'édition anglaise fait référence en cas de divergence.

<a name="files"></a>
## 📁 11. Contenu du dépôt

```
VITRINE/
├── VITRINE-SKILL.zip          le paquet prêt à joindre à un agent
├── vitrine/                   les mêmes fichiers, lisibles
│   ├── SKILL.md               la compétence : déclencheurs, règles, flux, seuils
│   ├── README.md              guide du moteur
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── agents/openai.yaml
│   ├── vitrine.py · build.py · audit.py · verify.py · native.py
│   ├── engine/                vitrine.hpp · render.cpp · viewer.js
│   ├── references/            studio-finish.md
│   ├── .agents/skills/        copie pour Codex
│   └── .claude/skills/        copie pour Claude Code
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
├── assets/                    identité SVG et captures du build
└── LICENSE
```

<a name="rights"></a>
## 🧾 12. Crédits et droits

- Ce projet est un fork de la compétence **Saql** de **Python Arabic** — [github.com/Pythonation/saql-3d-stores](https://github.com/Pythonation/saql-3d-stores) — et conserve sa licence MIT inchangée dans [`LICENSE`](LICENSE).
- Les cinq boutiques de démonstration publiées par l'auteur original sur [3d.pythonation.com](https://3d.pythonation.com) sont son travail. Leurs images et liens restent attribués à lui et ne sont pas modifiés ici.
- Les schémas et les marques de [`assets/`](assets/) sont des SVG générés dans ce dépôt. La bannière et les captures sont des rendus des produits de [`examples/`](examples/), produits par `vitrine/engine/render.cpp`.
- Publié sous **licence MIT**. Voir [`LICENSE`](LICENSE).

---

**Une règle au-dessus de toutes :** si l'image ne peut pas être rendue à nouveau depuis le source sous un autre angle, elle n'a pas sa place dans la boutique.
