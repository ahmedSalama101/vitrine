<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.svg">
    <img src="assets/banner-light.svg" alt="VITRINE — 由代码渲染的几何" width="100%">
  </picture>
</p>

<p align="center"><sub>
<a href="README.md">English</a> · <a href="README.ar.md">العربية</a> · <a href="README.zh.md"><b>简体中文</b></a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a>
</sub></p>

# 🛠️ VITRINE：只用代码搭建的三维店铺

**VITRINE 把一段文字需求变成可运行的三维店铺，而每一个像素都出自 C++ 渲染器。整条流程里没有图像生成模型。**

你描述一件商品。代理会写出 `product.cpp`，用数学曲面描述物体：每个部件的形状、材质，以及它绕哪条轴转动。构建步骤编译这份源码，在你自己的机器上渲染目录图，并写出一个场景文件，让浏览器用 WebGL 2 实时绘制。拖动旋转，双指缩放，切换表面处理，打开盖子。

不从网络下载任何东西，不由模型生成任何图像，图片也不会离开你的机器。

- 可直接附加给代理的技能包：[`VITRINE-SKILL.zip`](VITRINE-SKILL.zip)。
- 同样的文件，便于阅读：[`vitrine/`](vitrine/)。
- 六个示例，见 [`examples/`](examples/)：冰淇淋店、作品集、建筑公司三个完整站点，另有一把自行组装的椅子、一支燃烧的蜡烛、一枚两种切工的戒指。

> **关于示例的说明。** 示例中的价格、购物袋和结账仅作演示，不会扣款也不会发货。所有产品图片（包括上方横幅）都由 `vitrine/engine/render.cpp` 在 `python build.py` 时渲染。

## 📑 目录

1. [先看效果](#see)
2. [VITRINE 是什么](#what)
3. [场景如何变成图片](#stack)
4. [引擎做了什么](#engine)
5. [五步开始](#start)
6. [包里有什么](#package)
7. [接入你自己的商品](#wire)
8. [交付前检查](#check)
9. [开始之前](#notes)
10. [支持任何语言](#languages)
11. [仓库内容](#files)
12. [版权与致谢](#rights)

<a name="see"></a>
## 🖼️ 1. 先看，再读

本仓库自带三个完整站点：一个商店、一个作品集、一个公司页。每一个都在 Linux 上用 `g++` 构建、通过审计，并在 1440 px 和 390 px 下走完整条验证流程。下面的图片就是那几次运行的结果，不是示意图。

### 用这套技能做出来的三个完整站点

每个站点都走完了整条路：站点类型、写成文字的概念、艺术方向、构建、`build` / `audit` / `verify`，然后是一次带评分的批评。下面没有任何东西是手绘的或由模型生成的：每一张图都是该示例 `product.cpp` 里 C++ 几何的渲染。

| 类型 | 想法 | 动起来的部分 | 文件 |
| --- | --- | --- | --- |
| **商店**<br><sub>Gelato</sub> | 一个在你眼前搭起来的杯子。你选的口味会改变球体的颜色**和形状**；球数会真的加上第三颗，并带自己的倾角。 | 口味按钮、球数滑块、加入购物袋 | [`examples/gelato`](examples/gelato) · <img src="assets/gelato.png" width="220" alt="冰淇淋店"> |
| **作品集**<br><sub>Index</sub> | 四块板加一个球：合起来是一件雕塑，打开后每块板就是索引里的一个项目。安静、编辑式，没有价格也没有购物车。 | 拖动旋转，空格打开索引，列表行驱动分离 | [`examples/portfolio`](examples/portfolio) · <img src="assets/portfolio.png" width="220" alt="作品集页面"> |
| **公司**<br><sub>Sections</sub> | 一副混凝土框架，按工地的顺序到场：六层楼板堆在基座上，四根柱已立起，涂装的核筒就位。按一下构建，每层依次升起。 | 构建框架、拖动旋转、楼层计数 | [`examples/sections`](examples/sections) · <img src="assets/sections.png" width="220" alt="建筑公司页面"> |

每个示例目录里有 `product.cpp`（几何）、`views.json`（相机）、`journey.json`（验证器走的路径）和 `design.md`（写下的概念、被否掉的方案、独特性闸门和评分）。把四个文件复制到本包的一份拷贝里，运行 `python3 build.py && python3 audit.py && python3 verify.py` 就能复现下面的数字。

| 示例 | 三角形 | 构建 | 最慢一帧（1440） | 自评 |
| --- | --- | --- | --- | --- |
| Gelato | 52,752 | 2.30 秒 | 89.7 毫秒 | 78 / 100 |
| Portfolio | 41,616 | 3.41 秒 | 78.0 毫秒 | 79 / 100 |
| Sections | 79,904 | 2.72 秒 | 193.0 毫秒 | 82 / 100 |

<sub>单机软件 GL。真实 GPU 快得多；这些是实测数字，不是估算。</sub>

<p align="center">
  <img src="assets/example-desktop.png" alt="示例商店 1440 px" width="100%">
  <img src="assets/example-mobile.png" alt="示例商店 390 px" width="42%">
</p>

<p align="center"><sub>早先的例子保持原样：<b>Cartesian</b> 一把十六个零件的椅子，<b>Ember No. 3</b> 一支蜡体靠一次平移就烧下去的蜡烛，<b>Lattice</b> 一枚从同一份源码切出两种切工的戒指。每个零件都带自己的行程和轴，所以一个进度值就能把一堆散件推进榫口。</sub></p>

<a name="what"></a>
## 🧠 2. VITRINE 是什么

技能就是代理动手前先读的一份指令。VITRINE 的第一条是硬规定：**商品图像不是生成出来的，而是渲染出来的。** 每个曲面、每道高光、每片阴影都由你能读到的几何计算而来。

这会改变代理面对模糊需求时的行为。它没法随手抓一张台灯照片，而必须决定灯罩是圆锥、灯杆是圆柱、底座是碗形，以及访客打开时灯罩沿 Y 轴上升。这些决定本身就是设计。

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/pipeline-dark.svg">
    <img src="assets/pipeline-light.svg" alt="五个阶段：需求、商品源码、构建、渲染、店铺" width="100%">
  </picture>
</p>

| 阶段 | 之后存在的东西 |
| --- | --- |
| 需求 | 一个商品决定：形状、表面处理，以及唯一值得揭示的细节 |
| `product.cpp` | 参数化曲面，带材质、运动和支点数据 |
| `python build.py` | 编译并校验过的网格，带哈希，渲染为 PNG |
| `generated/` | 给浏览器的 `scene.js`，以及每个视角一张 PNG |
| 店铺 | 实时场景、切换表面、购物袋、触控与键盘操作 |

<a name="stack"></a>
## ⚙️ 3. 场景如何变成图片

渲染器是一个无依赖的 C++17 文件：从标准输入读取网格，向标准输出写回 RGBA 采样；Python 只把这些字节无损封装进 PNG 容器。

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/render-stack-dark.svg">
    <img src="assets/render-stack-light.svg" alt="渲染阶段：网格、阴影贴图、影棚光照、色调曲线、合成" width="100%">
  </picture>
</p>

| 步骤 | 做什么 |
| --- | --- |
| 网格 | 求值每个曲面，用曲面导数计算法线 |
| 阴影贴图 | 主光方向的 2048² 深度图，4×4 PCF，按法线偏移 |
| 光照 | GGX 高光、余弦加权辐照度、预滤波环境探针 |
| 色调 | 电影感曲线与 sRGB 传输，有序抖动消除色带 |
| 合成 | 超采样覆盖率，输出直通 alpha 供页面使用 |

> **为什么重要。** 生成的图片可能看起来可信却是错的：商品也许并不存在于几何中，光也许来自虚空，而且无法从另一个角度重渲染。在这里，角度、表面处理和动画都是输入。改一行代码，目录图就重建。

<a name="engine"></a>
## 🎛️ 4. 引擎做了什么

**渲染。** 带柔边的阴影贴图、给金属与玻璃的程序化影棚环境、能量守恒的 BRDF、电影感色调映射、超采样边缘，以及固定种子：同一份源码永远产出同样的字节。

**查看器。** 单指带惯性旋转，双指捏合缩放，滚轮缩放，方向键旋转，空格开合，`R` 复位。表面按钮调用 `setColors`，每次变化都从渲染所用的同一个场景文件重绘。

**构建。** 并行编译商品与渲染器，校验每个曲面（唯一 id、单位法线、有限顶点、合法索引），并行渲染各视角，并写出带体积与 SHA-256 的清单。

**检查。** `audit.py` 在文件缺失、过期、空白、损坏、未登记或超预算时失败。`verify.py` 驱动真实浏览器：首屏位置、绘制调用与 C++ 场景一致、拖动必须转动、切换表面、开盖动画、减弱动效，以及无 WebGL 时的回退。

<a name="start"></a>
## 🚀 5. 五步开始

1. 从本仓库下载 [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip)。
2. 在你的编码代理里打开一个空项目（[Codex](https://openai.com/codex/)、Claude Code、OpenCode，任何能读文件并执行命令的代理）。
3. 附上压缩包，用一两句话描述商品：*“带盖黄铜花瓶”*。
4. 等它构建完成，打开本地预览，试一试物体。
5. 提一个改动——一种表面、一个相机角度、更慢的揭示——看目录图重建。

也可以手动从仓库开始：

```bash
git clone https://github.com/USER/VITRINE.git
cd VITRINE
mkdir shop && cp -r vitrine/. shop/ && cp examples/cartesian/* shop/
cd shop
python vitrine.py build    # compile, validate, render
python vitrine.py audit    # prove the files on disk came from the build
python vitrine.py serve    # http://localhost:8000
```

然后打开 `http://localhost:8000`。在 Windows 上，把 `vitrine/` 与 `examples/cartesian/` 的内容复制到新文件夹，再运行最后两条命令。

**你需要：** Python 3 与 C++17 编译器（`g++`、`clang++` 或 MSVC；用 `CXX` 选择）。没有第三方库、没有下载、不联网。`python vitrine.py verify` 另需 Playwright 与基于 Chromium 的浏览器。

> **时间。** 示例在笔记本上约两秒构建完成，把 33,792 个三角形渲染成四张图。而从需求做出第一个完整店铺需要代理几十分钟，绝大部分时间花在设计决定，不在编译。

<a name="package"></a>
## 🧩 6. 包里有什么

| 路径 | 作用 |
| --- | --- |
| [`vitrine/SKILL.md`](vitrine/SKILL.md) | 技能本体：触发条件、规则、流程、质量关卡 |
| [`vitrine/README.md`](vitrine/README.md) | 引擎指南：曲面、视角、构建与检查命令 |
| [`vitrine/AGENTS.md`](vitrine/AGENTS.md) · [`CLAUDE.md`](vitrine/CLAUDE.md) · [`GEMINI.md`](vitrine/GEMINI.md) | 各代理适配文件，都指向 `SKILL.md` |
| [`vitrine/engine/`](vitrine/engine/) | `vitrine.hpp`、`render.cpp`、`viewer.js` |
| [`vitrine/build.py`](vitrine/build.py) · [`audit.py`](vitrine/audit.py) · [`verify.py`](vitrine/verify.py) | 构建、资源审计、浏览器检查 |
| [`vitrine/references/studio-finish.md`](vitrine/references/studio-finish.md) | 光照、材质与收尾清单 |
| [`vitrine/.agents/skills/`](vitrine/.agents/skills/) · [`vitrine/.claude/skills/`](vitrine/.claude/skills/) | 给 Codex 与 Claude Code 的即插即用副本 |

<a name="wire"></a>
## 🔌 7. 接入你自己的商品

一件商品就是一个函数。引入头文件，描述曲面，构建。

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

视角是数据，不是代码：

```json
{
  "hero": {"size": [1200, 1200], "distance": 4.3, "yaw": 0.38, "pitch": 0.10, "samples": 2},
  "verdigris": {"size": [720, 720], "distance": 4.4, "yaw": 0.30,
                "colors": {"body": "#3E7F6E", "lid": "#3E7F6E"}}
}
```

页面属于你：查看器只负责绘制。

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
## 🧪 8. 交付前检查

| 命令 | 它会拒绝什么 |
| --- | --- |
| `vitrine build` | 缺失源码、无效曲面、非单位法线、空网格 |
| `vitrine audit` | 过期或缺失的渲染、空白图、不是构建产物的图、内嵌图片、超预算文件 |
| `vitrine verify` | 不在首屏的画布、与 C++ 场景不符的绘制调用、拖动不转、切换失效、缺少回退 |

`journey.json` 描述访客走的路径；检查器沿路径走一遍，并证明途中每张图都出自构建。

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

> **检查失败就是没做完。** 改源码，不要改检查。为了让结果变绿而删除检查，是这套技能唯一明令禁止的事。

<a name="notes"></a>
## ⚠️ 9. 开始之前

- Token 消耗是真实的：一个完整店铺是一次很长的对话。
- 运行前先看代理写了什么。`build.py` 会在你的机器上编译并执行 C++。
- 示例店铺是演示：价格、购物袋、结账都只作说明。
- 实时视图需要 WebGL 2；没有时页面回退到渲染好的 PNG，所以渲染从来不是可选项。
- 软件渲染（无头浏览器、虚拟机）本来就慢：帧时报告说明的是这台机器做了什么，而不是你的笔记本会怎样。

<a name="languages"></a>
## 🌍 10. 支持任何语言

你可以用任何语言提出需求，包括方言和中英混用的技术说法。代理用你的语言回答，而仓库里的每个文件、标识符、注释和文档都用英文，并把本地说法转成正确的商品决定，而不是逐字翻译。这份 README 有十三种语言；若出现不一致，以英文版为准。

<a name="files"></a>
## 📁 11. 仓库内容

```
VITRINE/
├── VITRINE-SKILL.zip          可直接附加给代理的技能包
├── vitrine/                   同样的文件，便于阅读
│   ├── SKILL.md               技能：触发条件、规则、流程、关卡
│   ├── README.md              引擎指南
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── agents/openai.yaml
│   ├── vitrine.py · build.py · audit.py · verify.py · native.py
│   ├── engine/                vitrine.hpp · render.cpp · viewer.js
│   ├── references/            studio-finish.md
│   ├── .agents/skills/        给 Codex 的副本
│   └── .claude/skills/        给 Claude Code 的副本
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
├── assets/                    品牌 SVG 与构建截图
└── LICENSE
```

<a name="rights"></a>
## 🧾 12. 版权与致谢

- 本项目是 **Python Arabic** 的 **Saql** 技能的分支 — [github.com/Pythonation/saql-3d-stores](https://github.com/Pythonation/saql-3d-stores) — 并原样保留其 MIT 许可证，见 [`LICENSE`](LICENSE)。
- 原作者在 [3d.pythonation.com](https://3d.pythonation.com) 发布的五个演示店铺是他的作品。其图片与链接保持署名，此处不作修改。
- [`assets/`](assets/) 中的图表与标记由本仓库以纯 SVG 生成。横幅与产品截图是 [`examples/`](examples/) 的渲染结果，由 `vitrine/engine/render.cpp` 产出。
- 以 **MIT 许可证**发布。见 [`LICENSE`](LICENSE)。

---

**凌驾一切的一条规则：** 如果一张图无法从源码在另一个角度重新渲染出来，它就不属于这家店。
