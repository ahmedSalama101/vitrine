<p align="center">
  <img src="images/banner.jpg" alt="Vitrine : des boutiques 3D interactives faites uniquement de code" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md"><b>Français</b></a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# Vitrine : des boutiques 3D interactives, faites de code

Vitrine est une compétence pour agents de code. Vous l'attachez, vous décrivez la boutique en une ligne : elle écrit le produit en géométrie C++, rend les images avec son propre moteur et vous livre une page où le produit tourne, s'ouvre et change de couleur en WebGL 2.

## Sommaire

1. [Qu'est-ce que Vitrine](#what)
2. [Démos en ligne](#demos)
3. [Installation](#install)
4. [Utilisation](#use)
5. [Ce qu'elle construit](#builds)
6. [Comment se passe la compilation](#how)
7. [Structure du projet](#layout)
8. [Vérifier le résultat](#check)
9. [Langues](#languages)
10. [Licence](#license)

<a name="what"></a>
## 1. 1. Qu'est-ce que Vitrine

- **De la géométrie, pas des images.** Le produit est une fonction C++ : des points, des triangles, des matières, des lumières. La compilation le compile et rend les images elle-même.
- **Une commande.** `python build.py` compile la scène, rend chaque image dont la page a besoin et écrit le JavaScript que le navigateur exécute.
- **Interactive par défaut.** La même géométrie est dessinée en direct en WebGL 2 : faites glisser pour tourner, cliquez pour ouvrir, changez une couleur ou un parfum.
- **Déterministe.** La même source donne la même empreinte de compilation et les mêmes images, à chaque fois, sur chaque machine.
- **Sans services externes.** Pas de compte, pas de clé d'API, pas de police ni de bibliothèque téléchargée d'internet.

<a name="demos"></a>
## 2. 2. Démos en ligne

Trois boutiques construites avec cette compétence, servies depuis ce dépôt sur GitHub Pages :

| Démo | Ce que vous pouvez faire | Lien |
| --- | --- | --- |
| Glacier | Trois boules se montent devant vous : faites glisser pour tourner le pot, changez le parfum, ajoutez une boule | [ahmedsalama101.github.io/vitrine/gelato](https://ahmedsalama101.github.io/vitrine/gelato/) |
| Portfolio | Un index de studio où chaque projet est un objet que vous tournez et ouvrez | [ahmedsalama101.github.io/vitrine/portfolio](https://ahmedsalama101.github.io/vitrine/portfolio/) |
| Construction | La structure avant les finitions : lancez la construction et les étages arrivent un par un | [ahmedsalama101.github.io/vitrine/construction](https://ahmedsalama101.github.io/vitrine/construction/) |

Les trois sur une seule page : [ahmedsalama101.github.io/vitrine](https://ahmedsalama101.github.io/vitrine/)

<a name="install"></a>
## 3. 3. Installation

Il faut Python 3.10 ou plus, un compilateur C++ (`g++`, `clang++` ou MSVC) et un navigateur avec WebGL 2. Rien d'autre.

```bash
git clone https://github.com/ahmedSalama101/vitrine.git
cd vitrine
```

Ou téléchargez `VITRINE-CPP-ONLY-NO-IMAGEGEN.zip` depuis ce dépôt et décompressez-le. L'archive contient le dossier de la compétence tel quel.

<a name="use"></a>
## 4. 4. Utilisation

Attachez le dossier `skill/`, ou l'archive, à votre agent de code, puis décrivez la boutique en une ligne.

**Codex** — attachez le dossier dans un nouveau projet, puis écrivez :

```
متجر أباجورة
```

**Claude Code** — placez `skill/` dans le projet et écrivez la même ligne.

**OpenCode** — même compétence, même ligne, modèle gratuit.

L'agent lit la compétence, écrit `product.cpp`, lance la compilation et vous donne une page à ouvrir.

<a name="builds"></a>
## 5. 5. Ce qu'elle construit

| Fichier | Ce que c'est |
| --- | --- |
| `product.cpp` | Le produit en géométrie : une fonction qui remplit la scène de pièces, de matières et de lumières |
| `views.json` | La caméra de chaque image dont la page a besoin |
| `build.py` | La compilation : compile le C++, rend les images et écrit la scène pour le navigateur |
| `engine/` | Le moteur de rendu en C++ et la visionneuse en JavaScript |
| `generated/` | Les images, la scène et le rapport écrits par la compilation |

<a name="how"></a>
## 6. 6. Comment se passe la compilation

<p align="center"><img src="images/how_it_works.jpg" alt="Comment une page Vitrine est construite" width="100%"></p>

1. **Prompt.** Vous écrivez la boutique en une ligne, la compétence lit le dossier et choisit la maquette.
2. **`product.cpp`.** Le produit s'écrit en géométrie : une lampe, un pot, une structure, faite de points et de triangles.
3. **`python build.py`.** La compilation compile le C++, rend chaque image de la page et écrit le fichier de scène.
4. **`viewer.js`.** Le navigateur dessine la même géométrie en WebGL 2 : faites glisser pour tourner, cliquez pour ouvrir, choisissez une couleur.

<a name="layout"></a>
## 7. 7. Structure du projet

```
vitrine/
├─ skill/            la compétence que vous attachez à votre agent
│  ├─ SKILL.md       le déroulé que suit l'agent
│  ├─ build.py       la compilation
│  ├─ engine/        le moteur et la visionneuse
│  ├─ references/    notes de direction artistique et de notation
│  └─ agents/        adaptateurs Codex, Claude Code et OpenCode
├─ example/          le plus petit projet : une lampe, trois images
├─ images/           les images de ce README
└─ VITRINE-CPP-ONLY-NO-IMAGEGEN.zip   la compétence, prête à attacher
```

<a name="check"></a>
## 8. 8. Vérifier le résultat

```bash
cd example
python ../skill/build.py     # compile la scène et les images
python ../skill/audit.py     # vérifie que chaque image demandée par la page existe et correspond à la compilation
python ../skill/verify.py    # ouvre la page dans un navigateur et vérifie que la scène se dessine
```

`build.py` affiche un rapport : l'empreinte, les pièces, le nombre de sommets et de triangles, et la taille et l'empreinte de chaque image écrite.

<a name="languages"></a>
## 9. 9. Langues

Ce README existe en 14 langues : العربية, English, 简体中文, Español, Français, Deutsch, Português, Italiano, Русский, Türkçe, 日本語, 한국어, हिन्दी, Bahasa Indonesia. La barre en haut de chaque fichier permet de changer, et toutes les versions couvrent les mêmes sections.

La compétence répond dans la langue dans laquelle vous lui écrivez. Les commandes, les noms de fichiers et le code restent tels quels.

<a name="license"></a>
## 10. 10. Licence

MIT. Voir [LICENSE](LICENSE).
