<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.svg">
    <img src="assets/banner-light.svg" alt="VITRINE — コードで描くジオメトリ" width="100%">
  </picture>
</p>

<p align="center"><sub>
<a href="README.md">English</a> · <a href="README.ar.md">العربية</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md"><b>日本語</b></a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a>
</sub></p>

# 🛠️ VITRINE：コードだけで組み上がる 3D ストア

**VITRINE は、書かれた説明を動く 3D ストアフロントに変えます。そして、そのすべてのピクセルは C++ で書かれたレンダラーから出てきます。画像生成モデルは、どの段階でも通りません。**

あなたは製品を言葉で説明します。エージェントは `product.cpp` を書き、その中で形状を数学的な曲面として記述します。各部分の形、素材、回転軸まで。ビルドの工程がそのソースをコンパイルし、カタログ画像をあなたのマシンでレンダリングし、ブラウザで WebGL 2 として表示するシーンファイルを書き出します。ドラッグで回し、ピンチで拡大し、仕上げを切り替え、蓋を開けます。

ネットワークから読み込むものはなく、モデルが生成するものもなく、画像はマシンの外に出ません。

- エージェントに添付できるスキルパッケージ：[`VITRINE-SKILL.zip`](VITRINE-SKILL.zip)。
- 中身をそのまま読むなら：[`vitrine/`](vitrine/)。
- 動く例が 6 つ、[`examples/`](examples/) にあります：アイスクリーム店、ポートフォリオ、建設会社の 3 つが完全なサイトとして、加えて自己組み立てする椅子、燃え尽きるキャンドル、2 通りのカットの指輪。

> **デモについて正直に。** 例に含まれる価格、バッグ、チェックアウトは説明用で、請求も発送もされません。上のバナーを含むすべての製品画像は、`python build.py` の実行中に `vitrine/engine/render.cpp` がレンダリングしたものです。

## 📑 目次

1. [読む前に見る](#see)
2. [VITRINE とは](#what)
3. [シーンが画像になるまで](#stack)
4. [エンジンがやること](#engine)
5. [5 ステップで始める](#start)
6. [パッケージの中身](#package)
7. [自分の製品をつなぐ](#wire)
8. [出す前に検査する](#check)
9. [始める前に](#notes)
10. [どの言語でも動く](#languages)
11. [リポジトリの中身](#files)
12. [クレジットと権利](#rights)

<a name="see"></a>
## 🖼️ 1. 読む前に見る

このリポジトリには完全なサイトが 3 つ入っています：店舗、ポートフォリオ、会社サイト。どれも Linux 上で `g++` でビルドされ、監査を通り、1440 px と 390 px で最後まで検証されています。下の画像はその実行結果で、モックアップではありません。

### スキル自身で作った 3 つの完全なサイト

どれも道のりを最後まで通りました：サイトの種類、書かれたコンセプト、アートディレクション、ビルド、`build` / `audit` / `verify`、そして採点つきの批評。下の画像は手で描いたものでもモデルが生成したものでもありません。すべて、その例の `product.cpp` にある C++ ジオメトリのレンダーです。

| 種類 | アイデア | 動くもの | ファイル |
| --- | --- | --- | --- |
| **店舗**<br><sub>Gelato</sub> | 目の前で組み上がるカップ。選んだフレーバーはスクープの色**と形**を変え、スクープ数を増やすと本当に 3 つ目が、独自の傾きで加わります。 | フレーバーのボタン、スクープのスライダー、バッグに入れる | [`examples/gelato`](examples/gelato) · <img src="assets/gelato.png" width="220" alt="アイスクリーム店"> |
| **ポートフォリオ**<br><sub>Index</sub> | 4 枚の板と 1 つの球。閉じればひとつの彫刻、開けば各板が索引のプロジェクトになります。静かで編集的な佇まい、価格もカートもなし。 | ドラッグで回転、スペースで索引を開く、行が分離を進める | [`examples/portfolio`](examples/portfolio) · <img src="assets/portfolio.png" width="220" alt="ポートフォリオサイト"> |
| **会社**<br><sub>Sections</sub> | 現場と同じ順番で立ち上がるコンクリートの架構。6 つの床が土間に積まれ、4 本の柱が立ち、塗装したコアが据わっています。ビルドを押すと床が順に上がります。 | 架構を建てる、ドラッグで回転、階数カウンター | [`examples/sections`](examples/sections) · <img src="assets/sections.png" width="220" alt="建設会社のサイト"> |

各例のフォルダには `product.cpp`（ジオメトリ）、`views.json`（カメラ）、`journey.json`（検証がたどる道）、`design.md`（書かれたコンセプト、捨てた代替案、独自性のゲート、採点）が入っています。この 4 ファイルをパッケージの複製にコピーし、`python3 build.py && python3 audit.py && python3 verify.py` を実行すれば同じ数値が再現できます。

| 例 | 三角形 | ビルド | 最も遅いフレーム（1440） | 自己採点 |
| --- | --- | --- | --- | --- |
| Gelato | 52,752 | 2.30 秒 | 89.7 ms | 78 / 100 |
| Portfolio | 41,616 | 3.41 秒 | 78.0 ms | 79 / 100 |
| Sections | 79,904 | 2.72 秒 | 193.0 ms | 82 / 100 |

<sub>ソフトウェア GL、1 台のマシンでの計測。実際の GPU はずっと速い。これは推定ではなく実測値です。</sub>

<p align="center">
  <img src="assets/example-desktop.png" alt="例の店舗 1440 px" width="100%">
  <img src="assets/example-mobile.png" alt="例の店舗 390 px" width="42%">
</p>

<p align="center"><sub>以前の例はそのまま残しています：16 の部品からなる椅子 <b>Cartesian</b>、1 回の平行移動で蝋が減る <b>Ember No. 3</b>、同じソースから 2 通りのカットを出す <b>Lattice</b>。どの部品も自分の移動量と軸を持ち、ひとつの進捗値が積み上げを継ぎ目まで運びます。</sub></p>

<a name="what"></a>
## 🧠 2. VITRINE とは

スキルとは、エージェントが作業前に読む指示の束です。VITRINE の最初の指示は厳しいものです：**製品画像は生成せず、レンダリングする。** 面も、ハイライトも、影も、ソースコードとして読めるジオメトリから計算されます。

これは、曖昧な依頼に対するエージェントの振る舞いを変えます。ランプの写真に手を伸ばすことはできません。傘は円錐、ステムは円柱、ベースは椀、そして訪問者が開くと傘が Y 軸に沿って上がる、と決めなければならない。その決定こそがデザインです。

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/pipeline-dark.svg">
    <img src="assets/pipeline-light.svg" alt="5 段階：ブリーフ、製品ソース、ビルド、レンダー、ストアフロント" width="100%">
  </picture>
</p>

| 段階 | その後に存在するもの |
| --- | --- |
| ブリーフ | 製品の決定：形、仕上げ、見せる価値のある 1 つのディテール |
| `product.cpp` | 素材・動き・支点のデータを持つパラメトリック曲面 |
| `python build.py` | コンパイルされ、検証され、ハッシュ化され、PNG に描かれたメッシュ |
| `generated/` | ブラウザ用の `scene.js` と、ビューごとの PNG |
| ストアフロント | ライブシーン、仕上げの切り替え、バッグ、キーボードとタッチ |

<a name="stack"></a>
## ⚙️ 3. シーンが画像になるまで

レンダラーは依存のない 1 つの C++17 ファイルです。標準入力でメッシュを受け取り、標準出力に RGBA のサンプルを返します。Python はそのバイト列を可逆に PNG コンテナへ包むだけです。

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/render-stack-dark.svg">
    <img src="assets/render-stack-light.svg" alt="レンダースタック：メッシュ、影マップ、スタジオ光、トーンカーブ、解決" width="100%">
  </picture>
</p>

| 工程 | やっていること |
| --- | --- |
| メッシュ | 各パッチを評価し、曲面の微分から法線を計算 |
| 影マップ | キーライトからの 2048² 深度パス、4×4 PCF、法線オフセットのバイアス |
| 光 | GGX スペキュラ、余弦重み付き照度、プリフィルタした環境プローブ |
| トーン | フィルミック曲線と sRGB 変換、バンディングを止める順序ディザ |
| 解決 | スーパーサンプリングした被覆率、ページ用のストレートアルファ出力 |

> **なぜこれが重要か。** 生成画像は説得力があっても間違っていられます。製品がジオメトリとして存在しないかもしれず、光はどこからも来ていないかもしれず、別の角度で描き直せません。ここでは角度も仕上げもアニメーションも入力です。1 行変えればカタログが作り直されます。

<a name="engine"></a>
## 🎛️ 4. エンジンがやること

**レンダー。** 柔らかい縁の影マップ、金属とガラスのための手続き的スタジオ環境、エネルギー保存の BRDF、フィルミックなトーンマッピング、スーパーサンプリングした縁、そして固定シード。同じソースは常に同じバイトを生みます。

**ビューア。** 指 1 本で慣性つきの回転、2 本でピンチズーム、ホイールでズーム、矢印キーで回転、スペースで開閉、`R` でリセット。仕上げボタンは `setColors` を呼び、どの変更もレンダーと同じシーンファイルから描き直します。

**ビルド。** 製品とレンダラーを並列にコンパイルし、各パッチを検証し（一意な id、単位法線、有限の頂点、妥当なインデックス）、ビューを並行してレンダリングし、すべてのアセットのサイズと SHA-256 をマニフェストに書きます。

**検査。** `audit.py` はファイルの欠落、古さ、空白、不正な形式、未追跡、予算超過で失敗します。`verify.py` は実際のブラウザを動かします：最初のビューポート、C++ シーンとの描画呼び出しの一致、オブジェクトが動くはずのドラッグ、仕上げの切り替え、蓋のアニメーション、動きの低減、WebGL なしのフォールバック。

<a name="start"></a>
## 🚀 5. 5 ステップで始める

1. このリポジトリから [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip) をダウンロードします。
2. コーディングエージェントで空のプロジェクトを開きます（[Codex](https://openai.com/codex/)、Claude Code、OpenCode — ファイルを読みコマンドを実行できるエージェントなら何でも）。
3. zip を添付し、製品を 1、2 行で説明します：*「蓋つきの真鍮の器」*。
4. ビルドさせ、ローカルプレビューでオブジェクトを触ります。
5. 変更を 1 つ頼みます — 仕上げ、カメラ角度、ゆっくりした開き方 — そしてカタログが作り直されるのを見ます。

リポジトリから手で同じことをする場合：

```bash
git clone https://github.com/USER/VITRINE.git
cd VITRINE
mkdir shop && cp -r vitrine/. shop/ && cp examples/cartesian/* shop/
cd shop
python vitrine.py build    # compile, validate, render
python vitrine.py audit    # prove the files on disk came from the build
python vitrine.py serve    # http://localhost:8000
```

そのあと `http://localhost:8000` を開きます。Windows では `vitrine/` と `examples/cartesian/` の中身を新しいフォルダにコピーし、最後の 2 つのコマンドを実行します。

**必要なもの：** Python 3 と C++17 コンパイラ（`g++`、`clang++`、MSVC。`CXX` で選べます）。ライブラリもダウンロードもネットワークも不要です。`python vitrine.py verify` だけは追加で Playwright と Chromium 系ブラウザが必要です。

> **時間。** 椅子の例はノート PC で約 2 秒でビルドし、72,288 三角形から 6 ビューのカタログをレンダリングします。依頼から最初の完全なストアフロントまでは、エージェントで数十秒ではなく数十分かかります。ほとんどはコンパイルではなくデザインの決定です。

<a name="package"></a>
## 🧩 6. パッケージの中身

| パス | 役割 |
| --- | --- |
| [`vitrine/SKILL.md`](vitrine/SKILL.md) | スキル本体：トリガー、ルール、ワークフロー、品質ゲート |
| [`vitrine/README.md`](vitrine/README.md) | エンジンガイド：パッチ、ビュー、ビルドと検査のコマンド |
| [`vitrine/AGENTS.md`](vitrine/AGENTS.md) · [`CLAUDE.md`](vitrine/CLAUDE.md) · [`GEMINI.md`](vitrine/GEMINI.md) | 各エージェント向けのアダプタ。すべて `SKILL.md` を指します |
| [`vitrine/engine/`](vitrine/engine/) | `vitrine.hpp`、`render.cpp`、`viewer.js` |
| [`vitrine/build.py`](vitrine/build.py) · [`audit.py`](vitrine/audit.py) · [`verify.py`](vitrine/verify.py) | ビルド、アセット監査、ブラウザ検査 |
| [`vitrine/references/studio-finish.md`](vitrine/references/studio-finish.md) | 照明、素材、仕上げのチェックリスト |
| [`vitrine/.agents/skills/`](vitrine/.agents/skills/) · [`vitrine/.claude/skills/`](vitrine/.claude/skills/) | Codex と Claude Code 用のドロップイン |

<a name="wire"></a>
## 🔌 7. 自分の製品をつなぐ

製品は 1 つの関数です。ヘッダを読み込み、曲面を記述し、ビルドします。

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

ビューはコードではなくデータです：

```json
{
  "hero": {"size": [1200, 1200], "distance": 4.3, "yaw": 0.38, "pitch": 0.10, "samples": 2},
  "verdigris": {"size": [720, 720], "distance": 4.4, "yaw": 0.30,
                "colors": {"body": "#3E7F6E", "lid": "#3E7F6E"}}
}
```

ページはあなたのものです。ビューアは描くだけです。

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
## 🧪 8. 出す前に検査する

| コマンド | 拒否するもの |
| --- | --- |
| `vitrine build` | ソースの欠落、不正なパッチ、壊れた法線、空のメッシュ |
| `vitrine audit` | 古い、または欠けたレンダー、空白の画像、ビルドが作っていない画像、埋め込まれた画像、予算超過のファイル |
| `vitrine verify` | 最初のビューポートにないキャンバス、C++ シーンと食い違う描画呼び出し、オブジェクトが動かないドラッグ、壊れた仕上げ切り替え、欠けたフォールバック |

`journey.json` は訪問者がたどる道を書き、チェッカーはそれを辿って、途中のすべての画像がビルドから来たことを証明します。

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

> **検査が失敗したら、ビルドは終わっていません。** 直すのは検査ではなくソースです。緑にするために検査を消すことは、このスキルが明確に禁じている唯一のことです。

<a name="notes"></a>
## ⚠️ 9. 始める前に

- トークン消費は現実です：完全なストアフロントはエージェントとの長い対話になります。
- 実行する前に、エージェントが書いたものを確認してください。`build.py` はあなたのマシンで C++ をコンパイルして実行します。
- 例のストアはデモです：価格、バッグ、チェックアウトは説明用です。
- ライブ表示には WebGL 2 が必要です。なければレンダリング済みの PNG に切り替わります。だからレンダーは決して任意ではありません。
- ソフトウェアレンダリング（ヘッドレスブラウザ、仮想マシン）は計測上わざと遅くなります。フレームタイムの報告はそのマシンが何をしたかを示すもので、あなたのノート PC の速さではありません。

<a name="languages"></a>
## 🌍 10. どの言語でも動く

スキルにはどの言語でも、方言や混ざった技術スラングでも依頼できます。エージェントはあなたの言語で答え、ファイル、識別子、コメント、ドキュメントはすべて英語で書き、土地の言葉を逐語訳ではなく正しい製品判断に翻訳します。この README は 13 言語で提供されます。食い違ったときは英語版が基準です。

<a name="files"></a>
## 📁 11. リポジトリの中身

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
## 🧾 12. クレジットと権利

- このプロジェクトは **Python Arabic** による **Saql** スキルのフォークです — [github.com/Pythonation/saql-3d-stores](https://github.com/Pythonation/saql-3d-stores) — そして MIT ライセンスを [`LICENSE`](LICENSE) で変更せずに保っています。
- 原作者が [3d.pythonation.com](https://3d.pythonation.com) で公開している 5 つのデモストアは彼の成果です。その画像とリンクは彼の帰属のまま残し、ここでは変更しません。
- [`assets/`](assets/) の図とマークは、このリポジトリが生成する素の SVG です。バナーと製品スクリーンショットは [`examples/`](examples/) の製品のレンダーで、`vitrine/engine/render.cpp` が生成します。
- **MIT ライセンス**で公開されています。[`LICENSE`](LICENSE) を参照してください。

---

**すべてのルールの上に 1 つ：** その画像がソースから別の角度で描き直せないなら、その店に置くべきではありません。
