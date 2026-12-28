<p align="center">
  <img src="images/banner.jpg" alt="Vitrine：只用代码搭建的交互式 3D 商店" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md"><b>简体中文</b></a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# 🧊 Saql：交互式 3D 商店……只用代码

**📺 YouTube 上的这期节目：[在 Python Arabic 频道观看](https://youtu.be/JKZITJka0wk)**

你见过这样的商店吗：商品在眼前打开，用鼠标转动，点一下就换颜色？那些页面里没有任何一笔是图像或视频生成器画的。每个模型都用 <bdi>C++</bdi> 写成，浏览器用 WebGL 2 把它实时显示出来。

这个仓库就是我们在节目里承诺的东西：

- 与节目中附给 Codex 完全相同的「Saql」技能包：[`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip)。
- 同样的文件在 [`skill/`](skill/) 目录里敞开，用之前可以先读。
- 一个可以在你自己机器上跑的小例子：三张曲面做的台灯，在 [`example/`](example/) 目录里。
- 节目中五个商店的链接，你可以自己试。

## 📑 目录

1. [自己试试这些商店](#stores)
2. [「Saql」是什么？](#what)
3. [像节目里那样在 Codex 里开始](#codex)
4. [通过 Hostinger Connector 把商店发布到 Hostinger](#hostinger)
5. [同一个技能，免费的代理：OpenCode](#opencode)
6. [在你自己的机器上试这个小例子](#example)
7. [开始之前](#notes)
8. [仓库内容](#files)
9. [权利](#rights)
10. [支持这份内容](#support)

<a name="stores"></a>
## 🛍️ 1. 自己试试这些商店

<p align="center"><img src="images/stores.jpg" alt="五个商店" width="100%"></p>

| 商店 | 在里面试什么 | 链接 |
| --- | --- | --- |
| Luqayma | 糖果打开、夹心拉长；拖动转动它并切换口味 | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | 鞋子拆解成各个部件，并且只定制一只鞋 | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | 切换音箱的颜色，注意反射和阴影 | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | 由代码生成的声音体验：打开和关闭隔音 | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | 选口味，摇瓶让两层混合，再点一下它们分开 | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

所有商店在同一页：[3d.pythonation.com](https://3d.pythonation.com)

还有节目里 Codex 当着你的面建好、再通过 Hostinger 发布的那个商店：[abajoura.pythonation.com](https://abajoura.pythonation.com)

> 这些是演示商店：价格和购物车只作展示，没有真实支付。「Mawj One」的声音是模拟，不是对音箱隔音的真实测试。

<a name="what"></a>
## 🧠 2. 「Saql」是什么？

技能是一份指令加一个小引擎，编程代理（Codex、Claude Code 或 OpenCode）在开始前读它。它的第一条规则很简单：**任何阶段都没有图像生成器。** 页面上的每张图和每个模型都出自 <bdi>C++</bdi> 代码。

<p align="center"><img src="images/how_it_works.jpg" alt="页面是如何搭建的" width="100%"></p>

1. 代理写 `product.cpp`，在其中用数学曲面描述产品：每个部件的形状、材质和颜色，以及它绕着移动的轴。
2. 运行 `python build.py`，它编译并运行代码、校验网格，然后用 `engine/render.cpp` 里的 <bdi>C++</bdi> 渲染器渲染静态图。
3. 输出是模型文件 `generated/scene.js`，以及给页面和配色用的 PNG 图。
4. `engine/viewer.js` 用 WebGL 2 在浏览器里实时显示同一个模型：转动、打开、换色。
5. `audit.py` 证明站点上的每张图都出自这次构建；`verify.py` 按桌面和手机两种宽度打开页面，并走完整条路径直到购物车。

<a name="codex"></a>
## 🚀 3. 像节目里那样在 Codex 里开始

<p align="center"><img src="images/codex.jpg" alt="在 Codex 里附上技能并要一个台灯商店" width="70%"></p>

1. 从这个仓库下载 [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip)。
2. 在 [Codex](https://openai.com/codex/) 里打开一个空的新项目。
3. 附上文件并写下你的要求，哪怕只有两个词：「台灯商店」。
4. 等构建结束，然后打开本地预览，试试这个商店。

还有第二种方式：把 [`skill/`](skill/) 目录的内容复制到你项目的根目录。里面有给 Codex 的 `AGENTS.md`、给 Claude Code 的 `CLAUDE.md` 和 `GEMINI.md`，全都指向 `SKILL.md`。里面还有现成的技能副本：`.agents/skills/saql` 和 `.claude/skills/saql`。

**你机器上需要的：** Python 3 和一个 <bdi>C++17</bdi> 编译器，比如 g++、clang++ 或 MSVC。要指定编译器路径就用 `CXX` 变量。没有外部库，也不需要下载。只有 `verify.py` 里的自动检查需要 Playwright。

**时间：** 节目里 Codex 工作了大约半小时才出第一个完整版本，所以别急。

<a name="hostinger"></a>
## 🔌 4. 通过 Hostinger Connector 把商店发布到 Hostinger

**🎁 Hostinger 新年活动：[hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT)，用优惠码 `PYTHONARABIC10` 还能再减。**

<p align="center"><img src="images/connector.jpg" alt="Hostinger 面板里的连接命令" width="100%"></p>

1. 从 hPanel 面板打开 **Dev tools**，再打开 **API**，然后 **Connect your tools**。
2. 选择你的代理（节目里我们选了 Codex），然后 **Manual setup**，复制连接命令。这就是它给我们显示的命令：

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. 运行这条命令（节目里我们直接粘到 Codex 的对话里），然后在浏览器里从 Hostinger 页面同意登录。你不需要复制任何 API 密钥。
4. 确认连接可用：让 Codex「显示我账户里的域名」。
5. 要求发布：「把台灯商店发布到我域名的子域名上」。
6. 以后要改：让 Codex 改并审查，然后说「把更新推到网站」。

<p align="center"><img src="images/before_after.jpg" alt="更新前后" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. 同一个技能，免费的代理：OpenCode

<p align="center"><img src="images/opencode.jpg" alt="OpenCode 建的 Dar Al-Bariwat" width="100%"></p>

节目最后我们把同一个包给了 [OpenCode](https://opencode.ai)，配一个免费模型（OpenCode Free 列表里的 DeepSeek V4.1 Flash），它建了一个全新的商店：「Dar Al-Bariwat」。方法一样：附上文件，写下你的要求。

> ⚠️ **提醒：** 这个技能可能消耗大量 token，也可能用完每天的免费额度。

<a name="example"></a>
## 🧪 6. 在你自己的机器上试这个小例子

<p align="center"><img src="images/example_lamp.jpg" alt="台灯例子" width="100%"></p>

[`example/`](example/) 目录里有一盏三张曲面做的台灯（灯罩、灯杆、底座），还有一个带实时查看器的页面：拖动转动，选灯罩颜色，然后打开它。把技能文件和例子放进同一个文件夹，然后构建并运行：

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

然后在浏览器里打开 `http://localhost:8000`。在 Windows 上，按你喜欢的方式把 `skill` 的内容和 `example` 的文件复制到新文件夹，再运行最后两条命令。

我们在 Linux 上用 g++ 和 Python 3 试过这个例子：构建产出 `generated/hero.png` 和两张配色图，页面在 WebGL 2 上正常工作。

<a name="notes"></a>
## ⚠️ 7. 开始之前

- token 消耗很大，尤其是用免费模型时。
- 构建可能很久，运行前先看看代理写了什么。
- 这里的商店是演示：价格和购物车只作展示，没有真实支付。
- 实时显示需要支持 WebGL 2 的浏览器。如果不支持，渲染好的图片会留在原位。

<a name="files"></a>
## 📁 8. 仓库内容

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   与节目中附件完全相同的包
├── skill/                          同样的包，敞开可读
│   ├── SKILL.md                    技能指令
│   ├── README.md                   引擎与验证指南
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        构建与渲染
│   ├── audit.py · verify.py        资源与页面检查
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        给 Codex 的副本
│   └── .claude/skills/saql/        给 Claude Code 的副本
├── example/                        台灯例子
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. 权利

- 这期节目由 Hostinger 赞助（付费合作）。
- Codex 是 OpenAI 的工具，OpenCode 是开源项目，各有各的条款。
- 本仓库的文件采用 MIT 许可（见 [`LICENSE`](LICENSE)）。

<a name="support"></a>
## 🤝 10. 支持这份内容

- 如果对你有用，给仓库一个 ⭐；发现错误或有改进，开一个 Issue。
- 在 [Patreon](https://www.patreon.com/pythonation) 或 [PayPal](https://www.paypal.me/pythonation) 支持频道。
- 关注我们：[YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

你会先建哪个商店？在节目评论里告诉我们。
