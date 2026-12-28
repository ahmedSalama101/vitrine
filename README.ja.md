<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: コードだけで作るインタラクティブな 3D ストア" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md"><b>日本語</b></a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# 🧊 Saql: コードだけで作るインタラクティブな 3D ストア

**📺 YouTube のエピソード：[Python Arabic チャンネルで見る](https://youtu.be/JKZITJka0wk)**

商品が目の前で開き、マウスで回り、クリックで色が変わるストアを見たことがありますか。あのページのどこにも、画像や動画の生成 AI は使われていません。すべてのモデルは <bdi>C++</bdi> で書かれ、ブラウザが WebGL 2 でライブ表示します。

このリポジトリは、エピソードで約束したものです：

- エピソードで Codex に添付したそのままの「Saql」スキルパッケージ：[`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip)。
- 同じファイルを [`skill/`](skill/) フォルダに開いてあります。使う前に読めます。
- 自分のマシンで試せる小さな例：3 つの曲面でできたランプが [`example/`](example/) フォルダにあります。
- エピソードの 5 つのストアへのリンク。自分で試せます。

## 📑 目次

1. [ストアを自分で試す](#stores)
2. [「Saql」とは](#what)
3. [エピソードと同じく Codex で始める](#codex)
4. [Hostinger Connector で Hostinger に公開する](#hostinger)
5. [同じスキルを無料のエージェントで：OpenCode](#opencode)
6. [小さな例を自分のマシンで試す](#example)
7. [始める前に](#notes)
8. [リポジトリの中身](#files)
9. [権利](#rights)
10. [この活動を支援する](#support)

<a name="stores"></a>
## 🛍️ 1. ストアを自分で試す

<p align="center"><img src="images/stores.jpg" alt="5 つのストア" width="100%"></p>

| ストア | 試せること | リンク |
| --- | --- | --- |
| Luqayma | お菓子が開いて中身が伸びる。ドラッグで回し、フレーバーを切り替える | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | 靴がパーツに分解され、片方の靴だけをカスタマイズできる | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | スピーカーの色を変えて、反射と影を観察する | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | コードで生成された音の体験。遮音をオン・オフする | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | フレーバーを選び、瓶を振って二層を混ぜ、クリックすると分かれる | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

すべてのストアは 1 ページに：[3d.pythonation.com](https://3d.pythonation.com)

そしてエピソードで Codex が目の前で作り、Hostinger で公開したストア：[abajoura.pythonation.com](https://abajoura.pythonation.com)

> これらはデモ用のストアです。価格とカートは表示のみで、実際の支払いはありません。「Mawj One」の音はシミュレーションで、スピーカーの遮音の実際のテストではありません。

<a name="what"></a>
## 🧠 2. 「Saql」とは

スキルとは、コーディングエージェント（Codex、Claude Code、OpenCode）が始める前に読む指示と小さなエンジンのことです。最初のルールは単純です：**どの段階でも画像生成は使わない。** ページのすべての画像とすべてのモデルは <bdi>C++</bdi> のコードから出てきます。

<p align="center"><img src="images/how_it_works.jpg" alt="ページがどう作られるか" width="100%"></p>

1. エージェントが `product.cpp` を書き、製品を数学的な曲面として記述します。各部分の形、素材と色、そして動く軸です。
2. `python build.py` を実行します。コードをコンパイルして走らせ、メッシュを検証し、`engine/render.cpp` の <bdi>C++</bdi> レンダラーで静止画を描きます。
3. 出力はモデルファイル `generated/scene.js` と、ページ用・配色用の PNG 画像です。
4. `engine/viewer.js` が同じモデルをブラウザで WebGL 2 によりライブ表示します。回す、開く、色を変える。
5. `audit.py` はサイトのすべての画像がビルドから出たことを証明し、`verify.py` はデスクトップ幅とモバイル幅でページを開き、カートまでの流れを歩きます。

<a name="codex"></a>
## 🚀 3. エピソードと同じく Codex で始める

<p align="center"><img src="images/codex.jpg" alt="Codex にスキルを添付してランプのストアを頼む" width="70%"></p>

1. このリポジトリから [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip) をダウンロードします。
2. [Codex](https://openai.com/codex/) で空の新規プロジェクトを開きます。
3. ファイルを添付し、二言でもいいので依頼を書きます：「ランプのストア」。
4. ビルドが終わるのを待ち、ローカルプレビューを開いてストアを試します。

もうひとつの方法： [`skill/`](skill/) フォルダの中身をプロジェクトのルートにコピーします。Codex 用の `AGENTS.md`、Claude Code 用の `CLAUDE.md`、`GEMINI.md` があり、どれも `SKILL.md` を指しています。`.agents/skills/saql` と `.claude/skills/saql` にスキルの複製も入っています。

**マシンに必要なもの：** Python 3 と <bdi>C++17</bdi> コンパイラ（g++、clang++、MSVC など）。特定のコンパイラを指定するには `CXX` 変数を設定します。外部ライブラリもダウンロードも不要です。`verify.py` の自動チェックだけは Playwright が必要です。

**時間：** エピソードでは Codex が最初の完全版を出すまでに 30 分ほど働きました。急がないでください。

<a name="hostinger"></a>
## 🔌 4. Hostinger Connector で Hostinger に公開する

**🎁 Hostinger の新年キャンペーン：[hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT)、コード `PYTHONARABIC10` でさらに割引。**

<p align="center"><img src="images/connector.jpg" alt="Hostinger パネルの接続コマンド" width="100%"></p>

1. hPanel から **Dev tools**、次に **API**、次に **Connect your tools** を開きます。
2. エージェントを選び（エピソードでは Codex を選びました）、**Manual setup**、そして接続コマンドをコピーします。表示されたコマンドはこれです：

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. コマンドを実行し（エピソードでは Codex の会話にそのまま貼りました）、ブラウザで Hostinger のページからサインインを承認します。API キーをコピーする必要はありません。
4. 接続を確認します：Codex に「アカウントのドメインを見せて」と頼みます。
5. 公開を頼みます：「ランプのストアを私のドメインのサブドメインに公開して」。
6. 後で変更するとき：Codex に変更を頼んで確認し、「更新をサイトに送って」と言います。

<p align="center"><img src="images/before_after.jpg" alt="更新の前と後" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. 同じスキルを無料のエージェントで：OpenCode

<p align="center"><img src="images/opencode.jpg" alt="OpenCode が作った Dar Al-Bariwat" width="100%"></p>

エピソードの最後に、同じパッケージを無料モデル（OpenCode Free のリストにある DeepSeek V4.1 Flash）と一緒に [OpenCode](https://opencode.ai) に渡すと、まったく新しいストア「Dar Al-Bariwat」を作りました。方法は同じです：ファイルを添付して依頼を書くだけ。

> ⚠️ **注意：** このスキルは大量のトークンを消費することがあり、無料の1日枠を使い切る可能性があります。

<a name="example"></a>
## 🧪 6. 小さな例を自分のマシンで試す

<p align="center"><img src="images/example_lamp.jpg" alt="ランプの例" width="100%"></p>

[`example/`](example/) フォルダには 3 つの曲面（シェード、ステム、ベース）でできたランプと、ライブビューア付きのページがあります。ドラッグで回し、シェードの色を選び、開きます。スキルのファイルと例を 1 つのフォルダにまとめ、ビルドして実行します：

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

そしてブラウザで `http://localhost:8000` を開きます。Windows では `skill` の中身と `example` のファイルを好きな方法で新しいフォルダにコピーし、最後の 2 つのコマンドを実行します。

この例は Linux の g++ と Python 3 で試しました：ビルドは `generated/hero.png` と 2 色分の画像を生成し、ページは WebGL 2 で動きます。

<a name="notes"></a>
## ⚠️ 7. 始める前に

- トークン消費は大きめです。とくに無料モデルでは。
- ビルドに時間がかかることがあります。エージェントが書いたものを、自分のマシンで実行する前に確認してください。
- ここにあるストアはデモです：価格とカートは表示のみで、実際の支払いはありません。
- ライブ表示には WebGL 2 対応ブラウザが必要です。使えない場合は、レンダリング済みの画像がそのまま残ります。

<a name="files"></a>
## 📁 8. リポジトリの中身

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   エピソードで添付したそのままのパッケージ
├── skill/                          同じパッケージを読める形で
│   ├── SKILL.md                    スキルの指示
│   ├── README.md                   エンジンと検証のガイド
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        ビルドとレンダリング
│   ├── audit.py · verify.py        アセットとページの検査
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        Codex 用の複製
│   └── .claude/skills/saql/        Claude Code 用の複製
├── example/                        ランプの例
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. 権利

- このエピソードは Hostinger の提供です（有償の提携）。
- Codex は OpenAI のツール、OpenCode はオープンソースプロジェクトで、それぞれの規約があります。
- このリポジトリのファイルは MIT ライセンスです（[`LICENSE`](LICENSE) を参照）。

<a name="support"></a>
## 🤝 10. この活動を支援する

- 役に立ったらリポジトリに ⭐ を、誤りや改善点があれば Issue を開いてください。
- [Patreon](https://www.patreon.com/pythonation) か [PayPal](https://www.paypal.me/pythonation) でチャンネルを支援できます。
- フォロー：[YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

最初に作るストアはどれですか。エピソードのコメントで教えてください。
