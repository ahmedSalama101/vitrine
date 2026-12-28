<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: lojas 3D interativas feitas só de código" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md"><b>Português</b></a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# 🧊 Saql: lojas 3D interativas… só com código

**📺 O episódio no YouTube: [assista no canal Python Arabic](https://youtu.be/JKZITJka0wk)**

Já viu uma loja em que a peça se abre na sua frente, gira com o mouse e muda de cor com um clique? Nada nessas páginas foi desenhado por um gerador de imagens ou de vídeo. Cada modelo é escrito em <bdi>C++</bdi>, e o navegador o mostra ao vivo com WebGL 2.

Este repositório é o que prometemos no episódio:

- O pacote da skill "Saql" exatamente como o anexamos ao Codex no episódio: [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip).
- Os mesmos arquivos, abertos na pasta [`skill/`](skill/) para você ler antes de usar.
- Um exemplo pequeno pronto para rodar na sua máquina: um abajur de três superfícies na pasta [`example/`](example/).
- Os links das cinco lojas do episódio para você experimentar.

## 📑 Sumário

1. [Experimente as lojas você mesmo](#stores)
2. [O que é o "Saql"?](#what)
3. [Começar no Codex como no episódio](#codex)
4. [Publicar sua loja na Hostinger pelo Hostinger Connector](#hostinger)
5. [A mesma skill com um agente gratuito: OpenCode](#opencode)
6. [Testar o exemplo pequeno na sua máquina](#example)
7. [Antes de começar](#notes)
8. [Conteúdo do repositório](#files)
9. [Direitos](#rights)
10. [Apoie o conteúdo](#support)

<a name="stores"></a>
## 🛍️ 1. Experimente as lojas você mesmo

<p align="center"><img src="images/stores.jpg" alt="As cinco lojas" width="100%"></p>

| Loja | O que você testa nela | Link |
| --- | --- | --- |
| Luqayma | O doce se abre e o recheio estica; arraste para girar e troque os sabores | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | O tênis se desmonta em suas peças, e você personaliza um tênis e não o outro | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | Troque as cores da caixa de som e observe os reflexos e as sombras | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | Uma experiência de som gerada por código: ligue e desligue o isolamento | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | Escolha o sabor, agite o frasco para as duas camadas se misturarem e clique para elas se separarem | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

Todas as lojas em uma página: [3d.pythonation.com](https://3d.pythonation.com)

E a loja que o Codex construiu na sua frente no episódio e depois publicou pela Hostinger: [abajoura.pythonation.com](https://abajoura.pythonation.com)

> Estas são lojas de demonstração: preços e carrinho são só para exibição e não há pagamento real. O som do "Mawj One" é uma simulação, não um teste real do isolamento da caixa.

<a name="what"></a>
## 🧠 2. O que é o "Saql"?

Uma skill é um conjunto de instruções e um motor pequeno que um agente de código (Codex, Claude Code ou OpenCode) lê antes de começar. A primeira regra é simples: **nenhum gerador de imagens em nenhuma etapa.** Cada imagem e cada modelo da página sai de código <bdi>C++</bdi>.

<p align="center"><img src="images/how_it_works.jpg" alt="Como a página é construída" width="100%"></p>

1. O agente escreve `product.cpp` e descreve ali o produto como superfícies matemáticas: a forma de cada peça, seu material e sua cor, e o eixo em torno do qual ela se move.
2. Ele executa `python build.py`, que compila e roda o código, valida a malha e renderiza as imagens fixas com o renderizador <bdi>C++</bdi> em `engine/render.cpp`.
3. A saída é o arquivo de modelos `generated/scene.js` e imagens PNG para a página e as opções de cor.
4. `engine/viewer.js` mostra esse mesmo modelo ao vivo no navegador com WebGL 2: girar, abrir, trocar cores.
5. `audit.py` prova que cada imagem do site saiu da build, e `verify.py` abre a página nas larguras de desktop e de celular e percorre o caminho até o carrinho.

<a name="codex"></a>
## 🚀 3. Começar no Codex como no episódio

<p align="center"><img src="images/codex.jpg" alt="Anexar a skill no Codex e pedir uma loja de abajures" width="70%"></p>

1. Baixe [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip) deste repositório.
2. Abra um projeto novo e vazio no [Codex](https://openai.com/codex/).
3. Anexe o arquivo e escreva seu pedido, mesmo que sejam duas palavras: "loja de abajures".
4. Espere a build terminar, abra a prévia local e experimente a loja.

Há um segundo caminho: copie o conteúdo da pasta [`skill/`](skill/) para a raiz do seu projeto. Você vai encontrar `AGENTS.md` para o Codex, `CLAUDE.md` para o Claude Code e `GEMINI.md`, todos apontando para `SKILL.md`. Também há uma cópia pronta da skill em `.agents/skills/saql` e `.claude/skills/saql`.

**O que você precisa na sua máquina:** Python 3 e um compilador <bdi>C++17</bdi> como g++, clang++ ou MSVC. Para indicar um compilador específico, defina a variável `CXX`. Sem bibliotecas externas e sem downloads. Só a verificação automática em `verify.py` precisa do Playwright.

**Tempo:** no episódio o Codex trabalhou cerca de meia hora até sair a primeira versão completa, então não tenha pressa.

<a name="hostinger"></a>
## 🔌 4. Publicar sua loja na Hostinger pelo Hostinger Connector

**🎁 Campanha de Ano Novo da Hostinger: [hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT), e use o código `PYTHONARABIC10` para um desconto extra.**

<p align="center"><img src="images/connector.jpg" alt="O comando de conexão no painel da Hostinger" width="100%"></p>

1. No painel hPanel abra **Dev tools**, depois **API**, depois **Connect your tools**.
2. Escolha seu agente (no episódio escolhemos o Codex), depois **Manual setup**, e copie o comando de conexão. Este é o comando que ele nos mostrou:

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. Rode o comando (no episódio colamos na própria conversa do Codex), depois aprove o login na página da Hostinger no navegador. Você não precisa copiar nenhuma chave de API.
4. Confirme que a conexão funciona: peça ao Codex para "mostrar os domínios na minha conta".
5. Peça a publicação: "publique a loja de abajures em um subdomínio do meu domínio".
6. Para mudar depois: peça a alteração ao Codex e revise, e então diga "envie a atualização para o site".

<p align="center"><img src="images/before_after.jpg" alt="Antes e depois da atualização" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. A mesma skill com um agente gratuito: OpenCode

<p align="center"><img src="images/opencode.jpg" alt="Dar Al-Bariwat, do OpenCode" width="100%"></p>

No fim do episódio demos o mesmo pacote ao [OpenCode](https://opencode.ai) com um modelo gratuito (DeepSeek V4.1 Flash da lista OpenCode Free), e ele construiu uma loja nova inteira: "Dar Al-Bariwat". O método é o mesmo: anexe o arquivo e escreva seu pedido.

> ⚠️ **Aviso:** esta skill pode consumir muitos tokens e pode esgotar a cota gratuita diária.

<a name="example"></a>
## 🧪 6. Testar o exemplo pequeno na sua máquina

<p align="center"><img src="images/example_lamp.jpg" alt="O exemplo do abajur" width="100%"></p>

Na pasta [`example/`](example/) há um abajur de três superfícies (cúpula, haste e base) e uma página com um visualizador ao vivo: arraste para girar, escolha a cor da cúpula e abra. Junte os arquivos da skill e o exemplo numa pasta, depois construa e rode:

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

Depois abra `http://localhost:8000` no navegador. No Windows, copie o conteúdo de `skill` e os arquivos de `example` para uma pasta nova como preferir e rode os dois últimos comandos.

Testamos este exemplo no Linux com g++ e Python 3: a build produz `generated/hero.png` e duas imagens para as duas cores, e a página funciona com WebGL 2.

<a name="notes"></a>
## ⚠️ 7. Antes de começar

- O consumo de tokens é alto, principalmente com modelos gratuitos.
- A build pode demorar, e revise o que o agente escreve antes de rodar na sua máquina.
- As lojas aqui são demonstrações: preços e carrinho são só para exibição e não há pagamento real.
- A visualização ao vivo precisa de um navegador com WebGL 2. Se não houver, a imagem renderizada fica no lugar.

<a name="files"></a>
## 📁 8. Conteúdo do repositório

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   o pacote exatamente como anexamos no episódio
├── skill/                          o mesmo pacote, aberto para leitura
│   ├── SKILL.md                    as instruções da skill
│   ├── README.md                   o guia do motor e da verificação
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        build e renderização
│   ├── audit.py · verify.py        checagens de assets e da página
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        cópia para o Codex
│   └── .claude/skills/saql/        cópia para o Claude Code
├── example/                        o exemplo do abajur
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. Direitos

- O episódio é patrocinado pela Hostinger (uma parceria paga).
- O Codex é uma ferramenta da OpenAI e o OpenCode é um projeto de código aberto; cada um tem seus termos.
- Os arquivos deste repositório estão sob a licença MIT (veja [`LICENSE`](LICENSE)).

<a name="support"></a>
## 🤝 10. Apoie o conteúdo

- Dê uma ⭐ ao repositório se ele ajudou, e abra uma Issue se encontrar um erro ou tiver uma melhoria.
- Apoie o canal no [Patreon](https://www.patreon.com/pythonation) ou no [PayPal](https://www.paypal.me/pythonation).
- Siga a gente: [YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

Qual loja você vai construir primeiro? Conte nos comentários do episódio.
