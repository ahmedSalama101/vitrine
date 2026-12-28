<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: lojas 3D interativas feitas só de código" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md"><b>Português</b></a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# Vitrine: lojas 3D interativas, feitas de código

Vitrine é uma skill para agentes de código. Você anexa, descreve a loja em uma linha, e ela escreve o produto como geometria em C++, renderiza as imagens com o próprio motor e entrega uma página em que o produto gira, abre e muda de cor em WebGL 2.

## Conteúdo

1. [O que é o Vitrine](#what)
2. [Demos ao vivo](#demos)
3. [Instalação](#install)
4. [Como usar](#use)
5. [O que ele constrói](#builds)
6. [Como a build funciona](#how)
7. [Estrutura do projeto](#layout)
8. [Confira o resultado](#check)
9. [Idiomas](#languages)
10. [Licença](#license)

<a name="what"></a>
## 1. 1. O que é o Vitrine

- **Geometria, não imagens.** O produto é uma função em C++: pontos, triângulos, materiais e luzes. A build compila e renderiza as imagens.
- **Um comando.** `python build.py` compila a cena, renderiza cada imagem que a página precisa e escreve o JavaScript que roda no navegador.
- **Interativa por padrão.** A mesma geometria é desenhada ao vivo em WebGL 2: arraste para girar, clique para abrir, troque uma cor ou um sabor.
- **Determinística.** O mesmo código dá o mesmo hash de build e as mesmas imagens, sempre, em qualquer máquina.
- **Sem serviços externos.** Sem contas, sem chaves de API, sem fontes ou bibliotecas baixadas da internet.

<a name="demos"></a>
## 2. 2. Demos ao vivo

Três lojas feitas com esta skill, rodando deste repositório no GitHub Pages:

| Demo | O que você pode fazer | Link |
| --- | --- | --- |
| Sorveteria | Três bolas se montam à sua frente: arraste para girar o copo, troque o sabor, adicione uma bola | [ahmedsalama101.github.io/vitrine/gelato](https://ahmedsalama101.github.io/vitrine/gelato/) |
| Portfólio | Um índice de estúdio em que cada projeto é um objeto que você gira e abre | [ahmedsalama101.github.io/vitrine/portfolio](https://ahmedsalama101.github.io/vitrine/portfolio/) |
| Construção | A estrutura antes do acabamento: aperte construir e os andares chegam um a um | [ahmedsalama101.github.io/vitrine/construction](https://ahmedsalama101.github.io/vitrine/construction/) |

As três em uma página: [ahmedsalama101.github.io/vitrine](https://ahmedsalama101.github.io/vitrine/)

<a name="install"></a>
## 3. 3. Instalação

Você precisa de Python 3.10 ou mais novo, um compilador C++ (`g++`, `clang++` ou MSVC) e um navegador com WebGL 2. Nada além disso.

```bash
git clone https://github.com/ahmedSalama101/vitrine.git
cd vitrine
```

Ou baixe `VITRINE-CPP-ONLY-NO-IMAGEGEN.zip` deste repositório e descompacte. O zip traz a pasta da skill como ela é.

<a name="use"></a>
## 4. 4. Como usar

Anexe a pasta `skill/`, ou o zip, ao seu agente de código e descreva a loja em uma linha.

**Codex** — anexe a pasta em um projeto novo e escreva:

```
متجر أباجورة
```

**Claude Code** — coloque `skill/` no projeto e escreva a mesma linha.

**OpenCode** — mesma skill, mesma linha, modelo gratuito.

O agente lê a skill, escreve `product.cpp`, roda a build e entrega uma página para abrir.

<a name="builds"></a>
## 5. 5. O que ele constrói

| Arquivo | O que é |
| --- | --- |
| `product.cpp` | O produto como geometria: uma função que enche a cena de peças, materiais e luzes |
| `views.json` | A câmera de cada imagem que a página precisa |
| `build.py` | A build: compila o C++, renderiza as imagens e escreve a cena para o navegador |
| `engine/` | O motor de render em C++ e o visualizador em JavaScript |
| `generated/` | As imagens, a cena e o relatório que a build escreve |

<a name="how"></a>
## 6. 6. Como a build funciona

<p align="center"><img src="images/how_it_works.jpg" alt="Como uma página Vitrine é construída" width="100%"></p>

1. **Prompt.** Você escreve a loja em uma linha, a skill lê a pasta e escolhe o layout.
2. **`product.cpp`.** O produto é escrito como geometria: um abajur, um copo, uma estrutura, feita de pontos e triângulos.
3. **`python build.py`.** A build compila o C++, renderiza cada imagem da página e escreve o arquivo da cena.
4. **`viewer.js`.** O navegador desenha a mesma geometria em WebGL 2: arraste para girar, clique para abrir, escolha uma cor.

<a name="layout"></a>
## 7. 7. Estrutura do projeto

```
vitrine/
├─ skill/            a skill que você anexa ao agente
│  ├─ SKILL.md       o fluxo que o agente segue
│  ├─ build.py       a build
│  ├─ engine/        motor e visualizador
│  ├─ references/    notas de direção de arte e avaliação
│  └─ agents/        adaptadores para Codex, Claude Code e OpenCode
├─ example/          o menor projeto: um abajur, três imagens
├─ images/           as imagens deste README
└─ VITRINE-CPP-ONLY-NO-IMAGEGEN.zip   a skill, pronta para anexar
```

<a name="check"></a>
## 8. 8. Confira o resultado

```bash
cd example
python ../skill/build.py     # constrói a cena e as imagens
python ../skill/audit.py     # confere se cada imagem pedida pela página existe e bate com a build
python ../skill/verify.py    # abre a página no navegador e confere se a cena é desenhada
```

`build.py` imprime um relatório: o hash, as peças, o número de vértices e triângulos, e o tamanho e o hash de cada imagem escrita.

<a name="languages"></a>
## 9. 9. Idiomas

Este README existe em 14 idiomas: العربية, English, 简体中文, Español, Français, Deutsch, Português, Italiano, Русский, Türkçe, 日本語, 한국어, हिन्दी, Bahasa Indonesia. A barra no topo de cada arquivo alterna entre eles, e todas as versões cobrem as mesmas seções.

A skill responde no idioma em que você escreve para ela. Comandos, nomes de arquivo e código continuam como estão.

<a name="license"></a>
## 10. 10. Licença

MIT. Veja [LICENSE](LICENSE).
