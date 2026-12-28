<p align="center">
  <img src="images/banner.jpg" alt="Vitrine : des boutiques 3D interactives faites uniquement de code" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md"><b>Français</b></a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# 🧊 Saql : des boutiques 3D interactives… uniquement avec du code

**📺 L'épisode sur YouTube : [regardez-le sur la chaîne Python Arabic](https://youtu.be/JKZITJka0wk)**

Vous avez déjà vu une boutique où l'objet s'ouvre devant vous, tourne à la souris et change de couleur d'un clic ? Rien dans ces pages n'a été dessiné par un générateur d'images ou de vidéos. Chaque modèle est écrit en <bdi>C++</bdi>, et le navigateur l'affiche en direct avec WebGL 2.

Ce dépôt est ce que nous avons promis dans l'épisode :

- Le paquet de la compétence « Saql » exactement tel que nous l'avons joint à Codex dans l'épisode : [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip).
- Les mêmes fichiers, ouverts dans le dossier [`skill/`](skill/) pour que vous les lisiez avant de les utiliser.
- Un petit exemple prêt à essayer sur votre machine : une lampe faite de trois surfaces dans le dossier [`example/`](example/).
- Les liens des cinq boutiques de l'épisode pour les essayer vous-même.

## 📑 Sommaire

1. [Essayez les boutiques vous-même](#stores)
2. [Qu'est-ce que « Saql » ?](#what)
3. [Commencer dans Codex comme dans l'épisode](#codex)
4. [Publier votre boutique sur Hostinger via Hostinger Connector](#hostinger)
5. [La même compétence avec un agent gratuit : OpenCode](#opencode)
6. [Essayer le petit exemple sur votre machine](#example)
7. [Avant de commencer](#notes)
8. [Contenu du dépôt](#files)
9. [Droits](#rights)
10. [Soutenir le contenu](#support)

<a name="stores"></a>
## 🛍️ 1. Essayez les boutiques vous-même

<p align="center"><img src="images/stores.jpg" alt="Les cinq boutiques" width="100%"></p>

| Boutique | Ce que vous y essayez | Lien |
| --- | --- | --- |
| Luqayma | La friandise s'ouvre et la garniture s'étire ; faites glisser pour la tourner et changez de parfum | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | La chaussure se décompose en ses pièces, et vous personnalisez une chaussure mais pas l'autre | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | Changez les couleurs de l'enceinte et observez les reflets et les ombres | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | Une expérience sonore générée par le code : activez et coupez l'isolation | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | Choisissez le parfum, secouez la fiole pour mélanger les deux couches, puis cliquez et elles se séparent | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

Toutes les boutiques sur une seule page : [3d.pythonation.com](https://3d.pythonation.com)

Et la boutique que Codex a construite devant vous dans l'épisode, puis publiée via Hostinger : [abajoura.pythonation.com](https://abajoura.pythonation.com)

> Ce sont des boutiques de démonstration : les prix et le panier sont là pour l'affichage seulement, et aucun paiement réel n'a lieu. Le son de « Mawj One » est une simulation, pas un test réel de l'isolation de l'enceinte.

<a name="what"></a>
## 🧠 2. Qu'est-ce que « Saql » ?

Une compétence est un ensemble d'instructions et un petit moteur qu'un agent de code (Codex, Claude Code ou OpenCode) lit avant de commencer. Sa première règle est simple : **aucun générateur d'images à aucune étape.** Chaque image et chaque modèle de la page sortent de code <bdi>C++</bdi>.

<p align="center"><img src="images/how_it_works.jpg" alt="Comment la page est construite" width="100%"></p>

1. L'agent écrit `product.cpp` et y décrit le produit comme des surfaces mathématiques : la forme de chaque pièce, son matériau et sa couleur, et l'axe autour duquel elle se déplace.
2. Il exécute `python build.py`, qui compile et exécute le code, valide le maillage, puis rend les images fixes avec le moteur <bdi>C++</bdi> de `engine/render.cpp`.
3. Le résultat est le fichier de modèles `generated/scene.js` et des images PNG pour la page et les options de couleur.
4. `engine/viewer.js` affiche ce même modèle en direct dans le navigateur avec WebGL 2 : tourner, ouvrir, changer les couleurs.
5. `audit.py` prouve que chaque image du site vient de la compilation, et `verify.py` ouvre la page en largeur bureau et mobile et parcourt le chemin jusqu'au panier.

<a name="codex"></a>
## 🚀 3. Commencer dans Codex comme dans l'épisode

<p align="center"><img src="images/codex.jpg" alt="Joindre la compétence dans Codex et demander une boutique de lampes" width="70%"></p>

1. Téléchargez [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip) depuis ce dépôt.
2. Ouvrez un nouveau projet vide dans [Codex](https://openai.com/codex/).
3. Joignez le fichier et écrivez votre demande, même en deux mots : « boutique de lampes ».
4. Attendez la fin de la compilation, puis ouvrez l'aperçu local et essayez la boutique.

Il existe une seconde méthode : copiez le contenu du dossier [`skill/`](skill/) à la racine de votre projet. Vous y trouverez `AGENTS.md` pour Codex, `CLAUDE.md` pour Claude Code et `GEMINI.md`, tous pointant vers `SKILL.md`. Il contient aussi une copie prête de la compétence dans `.agents/skills/saql` et `.claude/skills/saql`.

**Ce qu'il vous faut sur votre machine :** Python 3 et un compilateur <bdi>C++17</bdi> comme g++, clang++ ou MSVC. Pour désigner un compilateur précis, utilisez la variable `CXX`. Aucune bibliothèque externe et aucun téléchargement. Seule la vérification automatique de `verify.py` a besoin de Playwright.

**Temps :** dans l'épisode, Codex a travaillé environ une demi-heure avant la première version complète, donc ne vous pressez pas.

<a name="hostinger"></a>
## 🔌 4. Publier votre boutique sur Hostinger via Hostinger Connector

**🎁 Campagne du Nouvel An de Hostinger : [hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT), et utilisez le code `PYTHONARABIC10` pour une remise supplémentaire.**

<p align="center"><img src="images/connector.jpg" alt="La commande de connexion depuis le panneau Hostinger" width="100%"></p>

1. Depuis le tableau de bord hPanel, ouvrez **Dev tools**, puis **API**, puis **Connect your tools**.
2. Choisissez votre agent (dans l'épisode nous avons choisi Codex), puis **Manual setup**, et copiez la commande de connexion. Voici la commande qui nous a été affichée :

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. Exécutez la commande (dans l'épisode nous l'avons collée dans la conversation Codex elle-même), puis approuvez la connexion depuis la page Hostinger dans le navigateur. Vous n'avez aucune clé API à copier.
4. Vérifiez que la connexion fonctionne : demandez à Codex « affiche les domaines de mon compte ».
5. Demandez la publication : « publie la boutique de lampes sur un sous-domaine de mon domaine ».
6. Pour modifier plus tard : demandez le changement à Codex et relisez-le, puis dites-lui « pousse la mise à jour vers le site ».

<p align="center"><img src="images/before_after.jpg" alt="Avant et après la mise à jour" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. La même compétence avec un agent gratuit : OpenCode

<p align="center"><img src="images/opencode.jpg" alt="Dar Al-Bariwat par OpenCode" width="100%"></p>

À la fin de l'épisode, nous avons donné le même paquet à [OpenCode](https://opencode.ai) avec un modèle gratuit (DeepSeek V4.1 Flash de la liste OpenCode Free), et il a construit une boutique entièrement nouvelle : « Dar Al-Bariwat ». La méthode est la même : joignez le fichier et écrivez votre demande.

> ⚠️ **Attention :** cette compétence peut consommer beaucoup de tokens et épuiser le quota gratuit quotidien.

<a name="example"></a>
## 🧪 6. Essayer le petit exemple sur votre machine

<p align="center"><img src="images/example_lamp.jpg" alt="L'exemple de la lampe" width="100%"></p>

Dans le dossier [`example/`](example/) se trouve une lampe faite de trois surfaces (un abat-jour, un pied et une base), et une page avec une visionneuse en direct : faites glisser pour tourner, choisissez la couleur de l'abat-jour, puis ouvrez-la. Réunissez les fichiers de la compétence et l'exemple dans un même dossier, puis compilez et lancez :

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

Ouvrez ensuite `http://localhost:8000` dans le navigateur. Sous Windows, copiez le contenu de `skill` et les fichiers de `example` dans un nouveau dossier comme vous préférez, puis lancez les deux dernières commandes.

Nous avons testé cet exemple sous Linux avec g++ et Python 3 : la compilation produit `generated/hero.png` et deux images pour les deux couleurs, et la page fonctionne en WebGL 2.

<a name="notes"></a>
## ⚠️ 7. Avant de commencer

- La consommation de tokens est élevée, surtout avec des modèles gratuits.
- La compilation peut être longue, et relisez ce que l'agent écrit avant de l'exécuter sur votre machine.
- Les boutiques ici sont des démonstrations : les prix et le panier sont là pour l'affichage seulement, et aucun paiement réel n'a lieu.
- L'affichage en direct nécessite un navigateur compatible WebGL 2. S'il n'est pas disponible, l'image rendue reste à sa place.

<a name="files"></a>
## 📁 8. Contenu du dépôt

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   le paquet tel que nous l'avons joint dans l'épisode
├── skill/                          le même paquet, ouvert à la lecture
│   ├── SKILL.md                    les instructions de la compétence
│   ├── README.md                   le guide du moteur et de la vérification
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        compilation et rendu
│   ├── audit.py · verify.py        contrôles des ressources et de la page
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        copie pour Codex
│   └── .claude/skills/saql/        copie pour Claude Code
├── example/                        l'exemple de la lampe
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. Droits

- L'épisode est sponsorisé par Hostinger (partenariat rémunéré).
- Codex est un outil d'OpenAI et OpenCode un projet open source ; chacun a ses propres conditions.
- Les fichiers de ce dépôt sont sous licence MIT (voir [`LICENSE`](LICENSE)).

<a name="support"></a>
## 🤝 10. Soutenir le contenu

- Mettez une ⭐ au dépôt s'il vous a aidé, et ouvrez une Issue si vous trouvez une erreur ou avez une amélioration.
- Soutenez la chaîne sur [Patreon](https://www.patreon.com/pythonation) ou [PayPal](https://www.paypal.me/pythonation).
- Suivez-nous : [YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

Quelle boutique allez-vous construire en premier ? Dites-le nous dans les commentaires de l'épisode.
