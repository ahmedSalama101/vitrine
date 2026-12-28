<p align="center">
  <img src="images/banner.jpg" alt="Vitrine：只用代码搭建的交互式 3D 商店" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md"><b>简体中文</b></a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# Vitrine：交互式 3D 商店，全部由代码搭建

Vitrine 是给编程智能体用的技能。附上它，用一句话描述商店，它就把产品写成 C++ 几何体，用自己的引擎渲染图片，交付一个能在 WebGL 2 里旋转、打开、换色的页面。

## 目录

1. [Vitrine 是什么](#what)
2. [在线示例](#demos)
3. [安装](#install)
4. [使用](#use)
5. [它构建什么](#builds)
6. [构建怎么跑](#how)
7. [项目结构](#layout)
8. [检查输出](#check)
9. [语言](#languages)
10. [许可证](#license)

<a name="what"></a>
## 1. 1. Vitrine 是什么

- **几何体，不是图片。** 产品是一个 C++ 函数：点、三角形、材质、灯光。构建负责编译并渲染图片。
- **一条命令。** `python build.py` 编译场景、渲染页面需要的每张图，并写出浏览器运行的脚本。
- **天生可交互。** 同一份几何体在 WebGL 2 里实时绘制：拖动旋转、点击打开、换颜色或换口味。
- **确定性。** 同一份源码在每台机器上给出同样的构建指纹和同样的图片。
- **不依赖外部服务。** 没有账号、没有 API 密钥，也不从网上加载字体或库。

<a name="demos"></a>
## 2. 2. 在线示例

用这个技能搭的三个商店，直接从本仓库在 GitHub Pages 上运行：

| 示例 | 你能做什么 | 链接 |
| --- | --- | --- |
| 冰淇淋 | 三球在你眼前搭起来：拖动旋转杯子，切换口味，再加一球 | [ahmedsalama101.github.io/vitrine/gelato](https://ahmedsalama101.github.io/vitrine/gelato/) |
| 作品集 | 工作室索引，每个项目都是可以旋转和打开的物体 | [ahmedsalama101.github.io/vitrine/portfolio](https://ahmedsalama101.github.io/vitrine/portfolio/) |
| 建筑 | 饰面之前的结构：按下建造，楼层一层层落下 | [ahmedsalama101.github.io/vitrine/construction](https://ahmedsalama101.github.io/vitrine/construction/) |

三个都在一个页面里： [ahmedsalama101.github.io/vitrine](https://ahmedsalama101.github.io/vitrine/)

<a name="install"></a>
## 3. 3. 安装

需要 Python 3.10 或更新版本、一个 C++ 编译器（`g++`、`clang++` 或 MSVC），以及支持 WebGL 2 的浏览器。别的都不需要。

```bash
git clone https://github.com/ahmedSalama101/vitrine.git
cd vitrine
```

或者从本仓库下载 `VITRINE-CPP-ONLY-NO-IMAGEGEN.zip` 解压。压缩包里就是技能目录本身。

<a name="use"></a>
## 4. 4. 使用

把 `skill/` 目录或压缩包附给你的编程智能体，然后用一句话描述商店。

**Codex** — 在新项目里附上目录，然后写：

```
متجر أباجورة
```

**Claude Code** — 把 `skill/` 放进项目，写同一句话。

**OpenCode** — 同样的技能，同一句话，免费模型。

智能体读技能、写 `product.cpp`、跑构建，交给你一个能打开的页面。

<a name="builds"></a>
## 5. 5. 它构建什么

| 文件 | 是什么 |
| --- | --- |
| `product.cpp` | 产品作为几何体：一个函数把部件、材质和灯光填进场景 |
| `views.json` | 页面需要的每张图的相机 |
| `build.py` | 构建：编译 C++、渲染图片、写出给浏览器的场景 |
| `engine/` | C++ 渲染器和 JavaScript 查看器 |
| `generated/` | 构建写出的图片、场景和构建报告 |

<a name="how"></a>
## 6. 6. 构建怎么跑

<p align="center"><img src="images/how_it_works.jpg" alt="Vitrine 页面是怎么搭起来的" width="100%"></p>

1. **提示。** 用一句话写商店，技能读目录并选出布局。
2. **`product.cpp`。** 产品写成几何体：一盏灯、一个杯子、一副框架，由点和三角形组成。
3. **`python build.py`。** 构建编译 C++、渲染页面用到的每张图、写出场景文件。
4. **`viewer.js`。** 浏览器用 WebGL 2 绘制同一份几何体：拖动旋转、点击打开、选择颜色。

<a name="layout"></a>
## 7. 7. 项目结构

```
vitrine/
├─ skill/            你附给智能体的技能
│  ├─ SKILL.md       智能体遵循的流程
│  ├─ build.py       构建
│  ├─ engine/        渲染器和查看器
│  ├─ references/    美术方向与评分笔记
│  └─ agents/        Codex、Claude Code、OpenCode 适配
├─ example/          最小项目：一盏灯、三张图
├─ images/           本 README 用到的图片
└─ VITRINE-CPP-ONLY-NO-IMAGEGEN.zip   技能，可直接附上
```

<a name="check"></a>
## 8. 8. 检查输出

```bash
cd example
python ../skill/build.py     # 构建场景和图片
python ../skill/audit.py     # 检查页面要的每张图都存在并与构建一致
python ../skill/verify.py    # 在浏览器打开页面并检查场景确实画出来
```

`build.py` 会打印构建报告：指纹、部件、顶点和三角形数量，以及它写出的每张图的尺寸和指纹。

<a name="languages"></a>
## 9. 9. 语言

本 README 有 14 种语言：العربية、English、简体中文、Español、Français、Deutsch、Português、Italiano、Русский、Türkçe、日本語、한국어、हिन्दी、Bahasa Indonesia。每个文件顶部的语言条用来切换，所有版本覆盖同样的章节。

技能本身用你写给它的语言回答。命令、文件名和代码保持不变。

<a name="license"></a>
## 10. 10. 许可证

MIT。见 [LICENSE](LICENSE)。
