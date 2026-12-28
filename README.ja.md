<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: コードだけで作るインタラクティブな 3D ストア" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md"><b>日本語</b></a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# Vitrine: コードから作るインタラクティブな 3D ストア

Vitrine はコーディングエージェント向けのスキルです。添付してストアを一行で伝えると、商品を C++ のジオメトリとして書き、自前のエンジンで画像をレンダリングし、WebGL 2 で商品が回り、開き、色が変わるページを渡します。

## 目次

1. [Vitrine とは](#what)
2. [ライブデモ](#demos)
3. [インストール](#install)
4. [使い方](#use)
5. [何を作るか](#builds)
6. [ビルドの流れ](#how)
7. [プロジェクト構成](#layout)
8. [出力を確認する](#check)
9. [言語](#languages)
10. [ライセンス](#license)

<a name="what"></a>
## 1. 1. Vitrine とは

- **画像ではなくジオメトリ。** 商品は C++ の関数です。点、三角形、マテリアル、ライト。ビルドがそれをコンパイルし、画像を自分でレンダリングします。
- **コマンドは一つ。** `python build.py` がシーンをコンパイルし、ページに必要な画像をすべてレンダリングし、ブラウザで動く JavaScript を書き出します。
- **最初からインタラクティブ。** 同じジオメトリが WebGL 2 でライブに描画されます。ドラッグで回転、クリックで開く、色やフレーバーを切り替え。
- **決定論的。** 同じソースからは、どのマシンでも毎回同じビルドハッシュと同じ画像が出ます。
- **外部サービス不要。** アカウントも API キーも、ネットから読み込むフォントやライブラリもありません。

<a name="demos"></a>
## 2. 2. ライブデモ

このスキルで作った三つのストアが、このリポジトリから GitHub Pages で動いています。

| デモ | できること | リンク |
| --- | --- | --- |
| ジェラート | 三つのスクープが目の前で組み上がります。ドラッグでカップを回し、フレーバーを変え、スクープを追加 | [ahmedsalama101.github.io/vitrine/gelato](https://ahmedsalama101.github.io/vitrine/gelato/) |
| ポートフォリオ | 各プロジェクトが回して開ける物体になっているスタジオの索引 | [ahmedsalama101.github.io/vitrine/portfolio](https://ahmedsalama101.github.io/vitrine/portfolio/) |
| 建設 | 仕上げの前の躯体。建設を押すと階が一つずつ収まります | [ahmedsalama101.github.io/vitrine/construction](https://ahmedsalama101.github.io/vitrine/construction/) |

三つとも一つのページに： [ahmedsalama101.github.io/vitrine](https://ahmedsalama101.github.io/vitrine/)

<a name="install"></a>
## 3. 3. インストール

Python 3.10 以降、C++ コンパイラ（`g++`、`clang++`、MSVC のいずれか）、WebGL 2 対応のブラウザが必要です。それ以外は要りません。

```bash
git clone https://github.com/ahmedSalama101/vitrine.git
cd vitrine
```

または、このリポジトリから `VITRINE-CPP-ONLY-NO-IMAGEGEN.zip` をダウンロードして展開してください。スキルのフォルダがそのまま入っています。

<a name="use"></a>
## 4. 4. 使い方

`skill/` フォルダ、または zip をコーディングエージェントに添付し、ストアを一行で伝えます。

**Codex** — 新しいプロジェクトでフォルダを添付し、こう書きます：

```
متجر أباجورة
```

**Claude Code** — `skill/` をプロジェクトに置き、同じ一行を書きます。

**OpenCode** — 同じスキル、同じ一行、無料モデルで。

エージェントがスキルを読み、`product.cpp` を書き、ビルドを実行し、開けるページを渡します。

<a name="builds"></a>
## 5. 5. 何を作るか

| ファイル | 内容 |
| --- | --- |
| `product.cpp` | 商品をジオメトリとして。部品、マテリアル、ライトでシーンを埋める一つの関数 |
| `views.json` | ページが必要とする各画像のカメラ |
| `build.py` | ビルド。C++ をコンパイルし、画像をレンダリングし、ブラウザ用のシーンを書き出す |
| `engine/` | C++ のレンダラーと JavaScript のビューア |
| `generated/` | ビルドが書き出す画像、シーン、ビルドレポート |

<a name="how"></a>
## 6. 6. ビルドの流れ

<p align="center"><img src="images/how_it_works.jpg" alt="Vitrine のページがどう作られるか" width="100%"></p>

1. **プロンプト。** ストアを一行で書くと、スキルがフォルダを読み、レイアウトを選びます。
2. **`product.cpp`。** 商品はジオメトリとして書かれます。ランプ、カップ、フレームを点と三角形で。
3. **`python build.py`。** ビルドが C++ をコンパイルし、ページの全画像をレンダリングし、シーンファイルを書き出します。
4. **`viewer.js`。** ブラウザが同じジオメトリを WebGL 2 で描きます。ドラッグで回転、クリックで開く、色を選ぶ。

<a name="layout"></a>
## 7. 7. プロジェクト構成

```
vitrine/
├─ skill/            エージェントに添付するスキル
│  ├─ SKILL.md       エージェントが従う手順
│  ├─ build.py       ビルド
│  ├─ engine/        レンダラーとビューア
│  ├─ references/    アートディレクションと採点のメモ
│  └─ agents/        Codex、Claude Code、OpenCode のアダプター
├─ example/          最小のプロジェクト：ランプ一つ、画像三枚
├─ images/           この README で使う画像
└─ VITRINE-CPP-ONLY-NO-IMAGEGEN.zip   スキル。そのまま添付できます
```

<a name="check"></a>
## 8. 8. 出力を確認する

```bash
cd example
python ../skill/build.py     # シーンと画像をビルドします
python ../skill/audit.py     # ページが要求する各画像が存在し、ビルドと一致するか確認します
python ../skill/verify.py    # ブラウザでページを開き、シーンが描かれるか確認します
```

`build.py` はビルドレポートを出力します。ハッシュ、部品、頂点と三角形の数、書き出した各画像のサイズとハッシュ。

<a name="languages"></a>
## 9. 9. 言語

この README は 14 言語あります：العربية、English、简体中文、Español、Français、Deutsch、Português、Italiano、Русский、Türkçe、日本語、한국어、हिन्दी、Bahasa Indonesia。各ファイル上部のバーで切り替えられ、どの版も同じ章を扱っています。

スキル自体は、書いた言語で答えます。コマンド、ファイル名、コードはそのままです。

<a name="license"></a>
## 10. 10. ライセンス

MIT。[LICENSE](LICENSE) を参照してください。
