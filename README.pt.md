<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.png">
    <img src="assets/banner-light.png" alt="VITRINE — geometria renderizada por código" width="100%">
  </picture>
</p>

<p align="center"><sub>
<a href="README.md">English</a> · <a href="README.ar.md">العربية</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md"><b>Português</b></a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a>
</sub></p>

# 🛠️ VITRINE: uma vitrine 3D feita só de código

**VITRINE transforma um briefing escrito em uma vitrine 3D funcional em que cada pixel sai de um renderizador em C++. Nenhum gerador de imagens participa do processo.**

Você descreve um produto. O agente escreve `product.cpp`, descrevendo o objeto como superfícies matemáticas: a forma de cada peça, o material, o eixo em torno do qual ela gira. A etapa de build compila esse código, renderiza as imagens do catálogo na sua máquina e escreve um arquivo de cena que o navegador desenha ao vivo em WebGL 2. Arraste para girar o objeto, faça pinça para dar zoom, troque o acabamento, abra a tampa.

Nada é baixado, nada é gerado por um modelo, e as imagens nunca saem da sua máquina.

- O pacote da habilidade, pronto para anexar a um agente: [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip).
- Os mesmos arquivos, para leitura: [`vitrine/`](vitrine/).
- Seis exemplos em [`examples/`](examples/): uma sorveteria, um portfólio e uma construtora como sites completos, além de uma cadeira que se monta sozinha, uma vela que se consome e um anel cortado de duas maneiras.

> **Nota honesta sobre as demos.** Preços, sacola e checkout nos exemplos são ilustrativos; nada é cobrado nem enviado. Toda imagem de produto, inclusive o banner acima, é renderizada por `vitrine/engine/render.cpp` durante `python build.py`.

## 📑 Conteúdo

1. [Veja antes de ler](#see)
2. [O que é o VITRINE](#what)
3. [Como uma cena vira imagem](#stack)
4. [O que o motor faz](#engine)
5. [Comece em cinco passos](#start)
6. [O que vem no pacote](#package)
7. [Ligue seu próprio produto](#wire)
8. [Confira antes de publicar](#check)
9. [Antes de começar](#notes)
10. [Funciona em qualquer idioma](#languages)
11. [Conteúdo do repositório](#files)
12. [Créditos e direitos](#rights)

<a name="see"></a>
## 🖼️ 1. Veja antes de ler

Três sites completos vêm neste repositório: uma loja, um portfólio e uma página de empresa. Cada um foi construído no Linux com `g++`, auditado e percorrido de ponta a ponta em 1440 px e 390 px. As imagens abaixo são dessas execuções, não são maquetes.

### Três sites completos, construídos com a skill

Cada um passou pelo caminho inteiro: tipo de site, conceito escrito, direção de arte, construção, `build` / `audit` / `verify` e uma crítica com nota. Nada aqui foi desenhado à mão nem gerado por um modelo: cada imagem é um render de geometria C++ no `product.cpp` daquele exemplo.

| Tipo | A ideia | O que se move | Arquivos |
| --- | --- | --- | --- |
| **Loja**<br><sub>Gelato</sub> | Um copo que se constrói à sua frente. O sabor escolhido muda a cor **e a forma** da bola; o número de bolas acrescenta uma terceira real, com a inclinação dela. | Botões de sabor, controle de bolas, adicionar à sacola | [`examples/gelato`](examples/gelato) · <img src="assets/gelato.png" width="220" alt="Loja de sorvetes"> |
| **Portfólio**<br><sub>Index</sub> | Quatro placas e uma esfera: fechadas são uma escultura, abertas cada placa é um projeto do índice. Silencioso e editorial, sem preços e sem carrinho. | Arraste para girar, espaço abre o índice, as linhas conduzem a separação | [`examples/portfolio`](examples/portfolio) · <img src="assets/portfolio.png" width="220" alt="Página de portfólio"> |
| **Empresa**<br><sub>Sections</sub> | Uma estrutura de concreto que chega como chega no canteiro: seis lajes empilhadas sobre o radier, quatro pilares em pé, o núcleo pintado no lugar. Toque em construir e cada laje sobe na ordem. | Construir a estrutura, arrastar para girar, contador de pavimentos | [`examples/sections`](examples/sections) · <img src="assets/sections.png" width="220" alt="Página da construtora"> |

Cada pasta de exemplo traz `product.cpp` (a geometria), `views.json` (as câmeras), `journey.json` (o percurso que o verificador faz) e `design.md` (o conceito escrito, as alternativas descartadas, a porta de unicidade e a nota). Copie os quatro arquivos para uma cópia deste pacote e rode `python3 build.py && python3 audit.py && python3 verify.py` para reproduzir os números.

| Exemplo | Triângulos | Construção | Quadro mais lento (1440) | Nota |
| --- | --- | --- | --- | --- |
| Gelato | 52.752 | 2,30 s | 89,7 ms | 78 / 100 |
| Portfolio | 41.616 | 3,41 s | 78,0 ms | 79 / 100 |
| Sections | 79.904 | 2,72 s | 193,0 ms | 82 / 100 |

<sub>GL por software, numa máquina. Uma GPU real é bem mais rápida; estes são números medidos, não estimativas.</sub>

<p align="center">
  <img src="assets/example-desktop.png" alt="Loja de exemplo em 1440 px" width="100%">
  <img src="assets/example-mobile.png" alt="Loja de exemplo em 390 px" width="42%">
</p>

<p align="center"><sub>Os exemplos anteriores ficam como estão: <b>Cartesian</b>, uma cadeira de dezesseis peças, <b>Ember No. 3</b>, uma vela cuja cera se consome numa única translação, e <b>Lattice</b>, um anel cortado de duas maneiras a partir da mesma fonte. Cada peça carrega seu próprio deslocamento e eixo, então um único valor de progresso leva a pilha até os encaixes.</sub></p>

<a name="what"></a>
## 🧠 2. O que é o VITRINE

Uma habilidade é um conjunto de instruções que um agente lê antes de começar. A primeira instrução do VITRINE é dura: **a imagem do produto não é gerada, é renderizada.** Cada superfície, cada brilho, cada sombra é calculada a partir de geometria que você pode ler como código.

Isso muda o que o agente faz com um briefing vago. Ele não pode pegar a foto de um abajur; precisa decidir que a cúpula é um cone, o haste é um cilindro, a base é uma bacia, e que a cúpula sobe pelo eixo Y quando o visitante a abre. Essas decisões são o projeto.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/pipeline-dark.svg">
    <img src="assets/pipeline-light.svg" alt="Cinco etapas: briefing, código do produto, build, renders, vitrine" width="100%">
  </picture>
</p>

| Etapa | O que existe depois dela |
| --- | --- |
| Briefing | Uma decisão de produto: forma, acabamento e o detalhe que vale revelar |
| `product.cpp` | Superfícies paramétricas com material, movimento e pivô |
| `python build.py` | Malha compilada, validada, com hash e renderizada em PNG |
| `generated/` | `scene.js` para o navegador, mais um PNG por vista |
| Vitrine | Cena ao vivo, troca de acabamento, sacola, teclado e toque |

<a name="stack"></a>
## ⚙️ 3. Como uma cena vira imagem

O renderizador é um único arquivo C++17 sem dependências. Ele recebe a malha na entrada padrão e devolve amostras RGBA na saída padrão; o Python só embrulha esses bytes num PNG, sem perdas.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/render-stack-dark.svg">
    <img src="assets/render-stack-light.svg" alt="Pilha de renderização: malha, mapa de sombra, luz de estúdio, curva de tom, resolução" width="100%">
  </picture>
</p>

| Etapa | O que ela faz |
| --- | --- |
| Malha | Avalia cada patch e calcula as normais pelas derivadas da superfície |
| Mapa de sombra | Passe de profundidade 2048² a partir da luz principal, PCF 4×4, viés por deslocamento de normal |
| Luz | Especular GGX, irradiância ponderada por cosseno, sonda de ambiente pré-filtrada |
| Tom | Curva fílmica e transferência sRGB, dither ordenado para evitar banding |
| Resolução | Cobertura com supersampling, saída alfa reta para a página |

> **Por que isso importa.** Uma imagem gerada pode parecer convincente e ainda assim estar errada: o produto pode não existir como geometria, a luz pode vir de lugar nenhum, e nada pode ser renderizado de outro ângulo. Aqui o ângulo, o acabamento e a animação são entradas. Mude uma linha e o catálogo se refaz.

<a name="engine"></a>
## 🎛️ 4. O que o motor faz

**Renderizar.** Mapa de sombra com bordas suaves, ambiente de estúdio procedural para metal e vidro, BRDF que conserva energia, mapeamento de tom fílmico, bordas com supersampling e semente fixa, então o mesmo código sempre produz os mesmos bytes.

**Visualizar.** Um dedo gira o objeto com inércia, dois dedos dão zoom, a roda do mouse dá zoom, as setas giram, espaço abre e fecha, `R` reinicia. Os botões de acabamento chamam `setColors`, e cada mudança repinta a partir do mesmo arquivo de cena que gerou os renders.

**Construir.** Compila o produto e o renderizador em paralelo, valida cada patch (ids únicos, normais unitárias, vértices finitos, índices válidos), renderiza as vistas em paralelo e escreve um manifesto com tamanhos e SHA-256 de cada asset.

**Conferir.** `audit.py` falha quando um arquivo falta, está velho, em branco, malformado, fora do manifesto ou acima do orçamento. `verify.py` conduz um navegador real: primeira dobra, paridade de draw calls com a cena em C++, um arrasto que precisa mover o objeto, troca de acabamento, animação da tampa, movimento reduzido e o fallback sem WebGL.

<a name="start"></a>
## 🚀 5. Comece em cinco passos

1. Baixe [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip) deste repositório.
2. Abra um projeto vazio no seu agente de código ([Codex](https://openai.com/codex/), Claude Code, OpenCode — qualquer agente que leia arquivos e rode comandos).
3. Anexe o zip e descreva o produto em uma ou duas linhas: *"uma garrafa de latão com tampa"*.
4. Deixe construir, depois abra a prévia local e experimente o objeto.
5. Peça uma mudança — um acabamento, um ângulo de câmera, uma revelação mais lenta — e veja o catálogo se refazer.

O mesmo caminho à mão, a partir do repositório:

```bash
git clone https://github.com/USER/VITRINE.git
cd VITRINE
mkdir shop && cp -r vitrine/. shop/ && cp examples/cartesian/* shop/
cd shop
python vitrine.py build    # compila, valida, renderiza
python vitrine.py audit    # prova que os arquivos em disco vieram do build
python vitrine.py serve    # http://localhost:8000
```

Depois abra `http://localhost:8000`. No Windows, copie o conteúdo de `vitrine/` e `examples/cartesian/` para uma pasta nova e rode os dois últimos comandos.

**O que você precisa:** Python 3 e um compilador C++17 (`g++`, `clang++` ou MSVC; defina `CXX` para escolher). Nenhuma biblioteca, nenhum download, nenhuma rede. `python vitrine.py verify` precisa ainda de Playwright e de um navegador baseado em Chromium.

> **Tempo.** A cadeira de exemplo é construída em cerca de dois segundos num laptop e renderiza um catálogo de seis vistas a partir de 72.288 triângulos. Uma primeira vitrine completa a partir de um briefing leva dezenas de minutos de um agente, não segundos — a maior parte são as decisões de projeto, não a compilação.

<a name="package"></a>
## 🧩 6. O que vem no pacote

| Caminho | Papel |
| --- | --- |
| [`vitrine/SKILL.md`](vitrine/SKILL.md) | A habilidade em si: gatilhos, regras, fluxo, portões de qualidade |
| [`vitrine/README.md`](vitrine/README.md) | Guia do motor: patches, vistas, comandos de build e de conferência |
| [`vitrine/AGENTS.md`](vitrine/AGENTS.md) · [`CLAUDE.md`](vitrine/CLAUDE.md) · [`GEMINI.md`](vitrine/GEMINI.md) | Adaptadores por agente, todos apontando para `SKILL.md` |
| [`vitrine/engine/`](vitrine/engine/) | `vitrine.hpp`, `render.cpp`, `viewer.js` |
| [`vitrine/build.py`](vitrine/build.py) · [`audit.py`](vitrine/audit.py) · [`verify.py`](vitrine/verify.py) | Build, auditoria de assets, checagem no navegador |
| [`vitrine/references/studio-finish.md`](vitrine/references/studio-finish.md) | Lista de luz, materiais e acabamentos |
| [`vitrine/.agents/skills/`](vitrine/.agents/skills/) · [`vitrine/.claude/skills/`](vitrine/.claude/skills/) | Cópias prontas para Codex e Claude Code |

<a name="wire"></a>
## 🔌 7. Ligue seu próprio produto

Um produto é uma função. Inclua o cabeçalho, descreva as superfícies, construa.

```cpp
#include "engine/vitrine.hpp"
using vitrine::V;

void product(vitrine::Scene& s) {
  s.patch("body", 128, 96, 0xC08A2E, 0.30, 0.92,   // id, segmentos, sRGB, rugosidade, metalicidade
          V{0,0,0}, V{0,0,0}, V{1,0,0}, 0,          // pivô, deslocamento, eixo, ângulo
          [](double u, double v) {                  // P(u,v) -> um ponto na superfície
            double a = u * vitrine::tau, r = 0.29 + 0.31 * sin(vitrine::pi * pow(v, 0.72));
            return V{r * cos(a), -0.95 + 1.78 * v, -r * sin(a)};
          });
}
```

As vistas são dados, não código:

```json
{
  "hero": {"size": [1200, 1200], "distance": 4.3, "yaw": 0.38, "pitch": 0.10, "samples": 2},
  "verdigris": {"size": [720, 720], "distance": 4.4, "yaw": 0.30,
                "colors": {"body": "#3E7F6E", "lid": "#3E7F6E"}}
}
```

E a página é sua: o visualizador só desenha.

```html
<canvas id="vessel" style="width:100%;height:58vh"></canvas>
<script src="generated/scene.js"></script>
<script src="engine/viewer.js"></script>
<script>
  const view = vitrine(document.querySelector('#vessel'));
  view.setColors({body: '#3E7F6E'});   // um acabamento
  view.open();                          // a revelação, suave, sem salto
</script>
```

<a name="check"></a>
## 🧪 8. Confira antes de publicar

| Comando | O que ele recusa |
| --- | --- |
| `vitrine build` | Código ausente, patch inválido, normal errada, malha vazia |
| `vitrine audit` | Render velho ou ausente, imagem em branco, imagem que o build nunca produziu, imagem embutida, arquivo acima do orçamento |
| `vitrine verify` | Tela fora da primeira dobra, draw calls que discordam da cena em C++, um arrasto que não move o objeto, troca de acabamento quebrada, fallback ausente |

`journey.json` descreve o caminho que um visitante percorre; o verificador o segue e prova que cada imagem no caminho veio do build.

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

> **Se uma checagem falha, o build não terminou.** Conserte o código, não a checagem. Apagar uma checagem para ficar verde é a única coisa que a habilidade proíbe de forma absoluta.

<a name="notes"></a>
## ⚠️ 9. Antes de começar

- Uso de tokens é real: uma vitrine completa é uma conversa longa com um agente.
- Revise o que o agente escreve antes de rodar. `build.py` compila e executa C++ na sua máquina.
- A loja de exemplo é uma demonstração: preços, sacola e checkout são ilustrativos.
- A vista ao vivo precisa de WebGL 2. Sem ele a página cai para o PNG renderizado, e é por isso que o render nunca é opcional.
- Renderização por software (um navegador headless, uma máquina virtual) é lenta por motivo de medição: o relatório de frame time diz o que a máquina fez, não o que o seu laptop fará.

<a name="languages"></a>
## 🌍 10. Funciona em qualquer idioma

Você pode briefar a habilidade em qualquer idioma, incluindo dialetos e gíria técnica misturada. O agente responde no seu idioma, escreve todo arquivo, identificador, comentário e documento em inglês, e traduz termos locais em decisão de produto em vez de tradução literal. Este README sai em treze idiomas; a edição em inglês é a referência se duas discordarem.

<a name="files"></a>
## 📁 11. Conteúdo do repositório

```
VITRINE/
├── VITRINE-SKILL.zip            o pacote, pronto para anexar a um agente
├── vitrine/                     os mesmos arquivos, para leitura
│   ├── SKILL.md               a habilidade: gatilhos, regras, fluxo, portões
│   ├── README.md              guia do motor
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── agents/openai.yaml
│   ├── vitrine.py · build.py · audit.py · verify.py · native.py
│   ├── engine/                vitrine.hpp · render.cpp · viewer.js
│   ├── references/            studio-finish.md
│   ├── .agents/skills/        cópia para Codex
│   └── .claude/skills/        cópia para Claude Code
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
├── assets/                    banner, diagramas do processo, capturas do build
└── LICENSE
```

<a name="rights"></a>
## 🧾 12. Créditos e direitos

- Este projeto é um fork da habilidade **Saql** de **Python Arabic** — [github.com/Pythonation/saql-3d-stores](https://github.com/Pythonation/saql-3d-stores) — e mantém sua licença MIT inalterada em [`LICENSE`](LICENSE).
- As cinco lojas de demonstração publicadas pelo autor original em [3d.pythonation.com](https://3d.pythonation.com) são trabalho dele. Suas imagens e links continuam atribuídos a ele e não são modificados aqui.
- Os diagramas e marcas em [`assets/`](assets/) são SVG gerados por este repositório. O banner e as capturas de produto são renderizações dos produtos em [`examples/`](examples/), produzidas por `vitrine/engine/render.cpp`.
- Publicado sob a **licença MIT**. Veja [`LICENSE`](LICENSE).

---

**Uma regra, acima de todas as outras:** se a imagem não pode ser renderizada de novo a partir do código em outro ângulo, ela não pertence à loja.
