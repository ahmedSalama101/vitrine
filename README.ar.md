<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.svg">
    <img src="assets/banner-light.svg" alt="VITRINE — هندسة تُصيَّر بالكود" width="100%">
  </picture>
</p>

<p align="center"><sub>
<a href="README.md">English</a> · <a href="README.ar.md"><b>العربية</b></a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a>
</sub></p>

# 🛠️ VITRINE: متجر ثلاثي الأبعاد مبني من الكود وحده

**«تيسيرا» تأخذ وصفًا مكتوبًا وتحوّله إلى متجر ثلاثي الأبعاد يعمل، وكل بكسل فيه يخرج من مصيّر مكتوب بلغة C++. لا مولّد صور يلمس المسار في أي مرحلة.**

أنت تصف منتجًا. يكتب الوكيل الملف `product.cpp` واصفًا الجسم بأسطح رياضية: شكل كل جزء، وخامته، والمحور الذي يدور حوله. خطوة بناء تترجم هذا المصدر، وتصيّر صور الكتالوج على جهازك، وتكتب ملف مشهد يعرضه المتصفح حيًّا بتقنية WebGL 2. اسحب لتدوير الجسم، وقرّب بإصبعين، وبدّل الخامة، وافتح الغطاء.

لا شيء يُحمَّل من الشبكة، ولا شيء يُولّده نموذج، والصور لا تترك جهازك.

- حزمة السكيل جاهزة للإرفاق بوكيل: [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip).
- الملفات نفسها للقراءة: [`vitrine/`](vitrine/).
- ستة أمثلة جاهزة في [`examples/`](examples/): متجر آيس كريم، وبورتفوليو، وشركة مقاولات كمواقع كاملة، وكرسي يجمّع نفسه، وشمعة تحترق، وخاتم مقطوع بطريقتين.

> **ملاحظة صريحة عن المثال.** الأسعار والسلة والدفع في المثال للعرض فقط؛ لا يُخصم ولا يُشحن شيء. كل صور المنتجات، ومنها البانر أعلاه، يصيّرها `vitrine/engine/render.cpp` أثناء `python build.py`.

## 📑 المحتويات

1. [شاهد قبل أن تقرأ](#see)
2. [ما هي VITRINE](#what)
3. [كيف يصبح المشهد صورة](#stack)
4. [ما يفعله المحرّك](#engine)
5. [ابدأ في خمس خطوات](#start)
6. [ماذا داخل الحزمة](#package)
7. [اربط منتجك](#wire)
8. [افحص قبل التسليم](#check)
9. [قبل أن تبدأ](#notes)
10. [يعمل بأي لغة](#languages)
11. [محتوى المستودع](#files)
12. [الحقوق](#rights)

<a name="see"></a>
## 🖼️ 1. شاهد قبل أن تقرأ

ثلاثة مواقع كاملة تُشحن مع هذا المستودع: متجر، وبورتفوليو، وموقع شركة. كل واحد منها بُني على لينكس بـ`g++`، وعبر `audit` ثم `verify` بعرض 1440 بكسل و390 بكسل. الصور أدناه من تلك التشغيلات نفسها، لا رسوم توضيحية.

### ثلاثة مواقع كاملة، مبنية بالسكيل نفسها

كل موقع مرّ بالمسار كاملًا: نوع الموقع، ثم مفهوم مكتوب، ثم اتجاه فني، ثم بناء، ثم `build` / `audit` / `verify`، ثم نقد مُدرَّج. لا شيء أدناه مرسوم بيد ولا مولَّد بنموذج: كل صورة رندر لهندسة C++ داخل ملف `product.cpp` الخاص بالمثال.

| النوع | الفكرة | ما الذي يتحرك | الملفات |
| --- | --- | --- | --- |
| **متجر**<br><sub>Gelato</sub> | كوب واحد يُبنى أمامك. النكهة التي تختارها تغيّر لون السكوب **وشكله**؛ وعدد السكوبات يضيف سكوبًا ثالثًا حقيقيًا بميله الخاص. | أزرار النكهات، سلايدر عدد السكوبات، الإضافة إلى السلة | [`examples/gelato`](examples/gelato) · <img src="assets/gelato.png" width="220" alt="متجر الآيس كريم"> |
| **بورتفوليو**<br><sub>Index</sub> | أربعة ألواح وكرة واحدة: مقفولة تصبح منحوتة واحدة، ومفتوحة يصبح كل لوح مشروعًا في الفهرس. هادئ وتحريري، بلا أسعار وبلا سلة. | اسحب للتدوير، مسافة لفتح الفهرس، والصفوف تحرّك التفكيك | [`examples/portfolio`](examples/portfolio) · <img src="assets/portfolio.png" width="220" alt="موقع البورتفوليو"> |
| **شركة**<br><sub>Sections</sub> | هيكل خرساني يصل بالطريقة التي تبني بها المواقع فعلًا: ستة أدوار مرصوصة على الأرض، وأربعة أعمدة قائمة، والكور المدهون في مكانه. اضغط زر البناء فيصعد كل دور بالترتيب. | بناء الهيكل، سحب للتدوير، عدّاد الأدوار | [`examples/sections`](examples/sections) · <img src="assets/sections.png" width="220" alt="موقع شركة المقاولات"> |

كل مجلد مثال يحتوي `product.cpp` (الهندسة)، و`views.json` (الكاميرات)، و`journey.json` (المسار الذي يمشيه المدقّق)، و`design.md` (المفهوم المكتوب، والبدائل التي قُتلت، وبوابة التفرّد، والدرجة). انسخ الملفات الأربعة إلى نسخة من هذه الحزمة وشغّل `python3 build.py && python3 audit.py && python3 verify.py` لتحصل على الأرقام نفسها.

| المثال | المثلثات | البناء | أبطأ إطار (1440) | الدرجة |
| --- | --- | --- | --- | --- |
| Gelato | 52,752 | 2.30 ث | 89.7 مللي ث | 78 / 100 |
| Portfolio | 41,616 | 3.41 ث | 78.0 مللي ث | 79 / 100 |
| Sections | 79,904 | 2.72 ث | 193.0 مللي ث | 82 / 100 |

<sub>WebGL برمجي، على جهاز واحد. كرت شاشة حقيقي أسرع بكثير؛ هذه أرقام مقاسة، لا تقديرات.</sub>

<p align="center">
  <img src="assets/example-desktop.png" alt="متجر المثال بعرض 1440 بكسل" width="100%">
  <img src="assets/example-mobile.png" alt="متجر المثال بعرض 390 بكسل" width="42%">
</p>

<p align="center"><sub>الأمثلة القديمة باقية كما هي: <b>Cartesian</b> كرسي من ستة عشر جزءًا، و<b>Ember No. 3</b> شمعة يحترق شمعها بترجمة واحدة، و<b>Lattice</b> خاتم مقطوع بطريقتين من المصدر نفسه. كل جزء فيه يحمل حركته ومحوره، فقيمة تقدّم واحدة تنقل المشهد من ركام مفكوك إلى وصلات مركّبة.</sub></p>

<a name="what"></a>
## 🧠 2. ما هي VITRINE

السكيل ملف تعليمات يقرأه الوكيل قبل أن يبدأ. وأول تعليمات VITRINE قاعدة صارمة: **صور المنتج لا تُولَّد، بل تُصيَّر.** كل سطح وكل لمعة وكل ظل يُحسب من هندسة يمكنك قراءتها كودًا.

وهذا يغيّر ما يفعله الوكيل مع طلب غامض. لا يستطيع أن يجلب صورة أباجورة، بل عليه أن يقرر أن الغطاء مخروط، والساق أسطوانة، والقاعدة طاسة، وأن الغطاء يرتفع على المحور Y عندما يفتح الزائر. هذه القرارات هي التصميم.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/pipeline-dark.svg">
    <img src="assets/pipeline-light.svg" alt="خمس مراحل: الطلب، مصدر المنتج، البناء، الصور، المتجر" width="100%">
  </picture>
</p>

| المرحلة | ما يوجد بعدها |
| --- | --- |
| الطلب | قرار منتج: الشكل، والخامة، والتفصيلة الواحدة التي تستحق الكشف |
| `product.cpp` | أسطح بارامترية مع خامة وحركة ونقطة ارتكاز |
| `python build.py` | شبكة مترجمة ومتحقَّق منها ومبصومة، ثم صور PNG |
| `generated/` | ملف `scene.js` للمتصفح، وصورة PNG لكل زاوية |
| المتجر | مشهد حي، وتبديل خامات، وسلة، وتحكم باللمس ولوحة المفاتيح |

<a name="stack"></a>
## ⚙️ 3. كيف يصبح المشهد صورة

المصيّر ملف C++17 واحد بلا أي اعتماديات. يستقبل الشبكة على المدخل القياسي ويعيد عيّنات RGBA على المخرج؛ وبايثون يغلّف هذه البايتات في ملف PNG دون أي فقد.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/render-stack-dark.svg">
    <img src="assets/render-stack-light.svg" alt="مراحل التصيير: شبكة، خريطة ظل، إضاءة استوديو، منحنى لوني، تجميع" width="100%">
  </picture>
</p>

| الخطوة | ما تفعله |
| --- | --- |
| الشبكة | تقييم كل سطح وحساب المتجهات العمودية من مشتقات السطح |
| خريطة الظل | تمريرة عمق 2048² من الضوء الرئيسي مع تنعيم 4×4 وإزاحة قائمة على العمود |
| الإضاءة | انعكاس GGX، وإشعاع موزون بجيب التمام، ومسح بيئي مُسبق التنعيم |
| اللون | منحنى سينمائي وتحويل sRGB مع تشتيت مرتّب لمنع التدرّج الشريطي |
| التجميع | تغطية بعينات مضاعفة، وإخراج ألفا مستقيم للصفحة |

> **لماذا يهم هذا.** الصورة المولّدة قد تبدو مقنعة وهي خاطئة: المنتج قد لا يوجد كهندسة، والضوء قد يأتي من لا مكان، ولا شيء يمكن إعادة تصييره من زاوية أخرى. هنا الزاوية والخامة والحركة مدخلات. تغيّر سطرًا واحدًا فيُعاد بناء الكتالوج.

<a name="engine"></a>
## 🎛️ 4. ما يفعله المحرّك

**التصيير.** خريطة ظل بحواف ناعمة، وبيئة استوديو إجرائية للمعادن والزجاج، ودالة انعكاس تحفظ الطاقة، وتحويل لوني سينمائي، وحواف بعينات مضاعفة، وبذرة ثابتة تجعل المصدر نفسه ينتج البايتات نفسها.

**العارض.** إصبع واحد يدوّر الجسم مع قصور حركي، وإصبعان تقرّبان، وعجلة الفأرة تقرّب، والأسهم تدوّر، والمسافة تفتح وتغلق، و`R` تعيد الضبط. أزرار الخامات تنادي `setColors`، وكل تغيير يُعيد الرسم من ملف المشهد نفسه الذي خرجت منه الصور.

**البناء.** يترجم المنتج والمصيّر بالتوازي، ويتحقق من كل سطح (معرّفات فريدة، متجهات عمودية بطول واحد، رؤوس منتهية، فهارس صحيحة)، ويصيّر الزوايا معًا، ويكتب بيانًا فيه الأحجام وبصمة SHA-256 لكل أصل.

**الفحص.** `audit.py` يفشل عند ملف ناقص أو قديم أو فارغ أو تالف أو غير متتبَّع أو متجاوز للميزانية. و`verify.py` يقود متصفحًا حقيقيًا: أول شاشة، وتطابق نداءات الرسم مع مشهد C++، وسحب يجب أن يحرّك الجسم، وتبديل خامة، وحركة الغطاء، وتقليل الحركة، والبديل عند غياب WebGL.

<a name="start"></a>
## 🚀 5. ابدأ في خمس خطوات

1. حمّل [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip) من هذا المستودع.
2. افتح مشروعًا فارغًا في وكيل البرمجة الذي تستخدمه ([Codex](https://openai.com/codex/) أو Claude Code أو OpenCode — أي وكيل يقرأ الملفات وينفّذ الأوامر).
3. أرفق الملف واكتب وصف المنتج في سطر أو سطرين: «مزهرية نحاسية بغطاء».
4. انتظر البناء، ثم افتح المعاينة المحلية وجرّب الجسم.
5. اطلب تغييرًا واحدًا — خامة، أو زاوية كاميرا، أو كشفًا أبطأ — وشاهد الكتالوج يُعاد بناؤه.

والطريقة نفسها يدويًا من المستودع:

```bash
git clone https://github.com/USER/VITRINE.git
cd VITRINE
mkdir shop && cp -r vitrine/. shop/ && cp examples/cartesian/* shop/
cd shop
python vitrine.py build    # compile, validate, render
python vitrine.py audit    # prove the files on disk came from the build
python vitrine.py serve    # http://localhost:8000
```

ثم افتح `http://localhost:8000`. على ويندوز انسخ محتوى `vitrine/` و`examples/cartesian/` إلى مجلد جديد وشغّل الأمرين الأخيرين.

**ما تحتاجه:** بايثون 3 ومترجم C++17 (`g++` أو `clang++` أو MSVC، ويمكن اختيار المترجم بالمتغير `CXX`). لا مكتبات، ولا تحميلات، ولا شبكة. و`python vitrine.py verify` يحتاج إضافةً Playwright ومتصفحًا مبنيًا على Chromium.

> **الوقت.** المثال يُبنى في نحو ثانيتين على حاسوب محمول، ويصيّر 33,792 مثلثًا إلى أربع صور. أما أول متجر كامل من طلب مكتوب فيستغرق من الوكيل عشرات الدقائق لا ثوانٍ، ومعظمها قرارات تصميم لا ترجمة كود.

<a name="package"></a>
## 🧩 6. ماذا داخل الحزمة

| المسار | الدور |
| --- | --- |
| [`vitrine/SKILL.md`](vitrine/SKILL.md) | السكيل نفسه: المحفّزات، والقواعد، وسياق العمل، وبوابات الجودة |
| [`vitrine/README.md`](vitrine/README.md) | دليل المحرّك: الأسطح، والزوايا، وأوامر البناء والفحص |
| [`vitrine/AGENTS.md`](vitrine/AGENTS.md) · [`CLAUDE.md`](vitrine/CLAUDE.md) · [`GEMINI.md`](vitrine/GEMINI.md) | محوّلات لكل وكيل، وكلها تشير إلى `SKILL.md` |
| [`vitrine/engine/`](vitrine/engine/) | `vitrine.hpp` و`render.cpp` و`viewer.js` |
| [`vitrine/build.py`](vitrine/build.py) · [`audit.py`](vitrine/audit.py) · [`verify.py`](vitrine/verify.py) | البناء، وفحص الأصول، وفحص المتصفح |
| [`vitrine/references/studio-finish.md`](vitrine/references/studio-finish.md) | قائمة الإضاءة والخامات ولمسة التشطيب |
| [`vitrine/.agents/skills/`](vitrine/.agents/skills/) · [`vitrine/.claude/skills/`](vitrine/.claude/skills/) | نسخ جاهزة لـ Codex وClaude Code |

<a name="wire"></a>
## 🔌 7. اربط منتجك

المنتج دالة واحدة. ضمّن الترويسة، وصف الأسطح، وابنِ.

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

والزوايا بيانات لا كودًا:

```json
{
  "hero": {"size": [1200, 1200], "distance": 4.3, "yaw": 0.38, "pitch": 0.10, "samples": 2},
  "verdigris": {"size": [720, 720], "distance": 4.4, "yaw": 0.30,
                "colors": {"body": "#3E7F6E", "lid": "#3E7F6E"}}
}
```

والصفحة صفحتك: العارض يرسم فقط.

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
## 🧪 8. افحص قبل التسليم

| الأمر | ما يرفضه |
| --- | --- |
| `vitrine build` | مصدرًا ناقصًا، أو سطحًا غير صالح، أو متجهًا عموديًا خاطئًا، أو شبكة فارغة |
| `vitrine audit` | صورة قديمة أو ناقصة، أو صورة فارغة، أو صورة لم ينتجها البناء، أو صورة مضمّنة، أو ملفًا فوق الميزانية |
| `vitrine verify` | لوحة خارج أول شاشة، أو نداءات رسم تخالف مشهد C++، أو سحبًا لا يحرّك الجسم، أو تبديل خامة معطوبًا، أو بديلًا غائبًا |

الملف `journey.json` يصف المسار الذي يسلكه الزائر؛ والمدقّق يمشي عليه ويثبت أن كل صورة في الطريق خرجت من البناء.

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

> **إذا فشل فحص، فالبناء لم ينتهِ.** أصلح المصدر لا الفحص. وحذف فحص للحصول على نتيجة خضراء هو الشيء الوحيد الذي يمنعه السكيل منعًا صريحًا.

<a name="notes"></a>
## ⚠️ 9. قبل أن تبدأ

- استهلاك التوكنز حقيقي: المتجر الكامل محادثة طويلة مع وكيل.
- راجع ما يكتبه الوكيل قبل تشغيله. `build.py` يترجم C++ ويشغّله على جهازك.
- متجر المثال عرض توضيحي: الأسعار والسلة والدفع للعرض فقط.
- المشهد الحي يحتاج WebGL 2. وبدونه تعرض الصفحة صورة PNG المصيّرة، ولهذا لا تكون الصورة اختيارية أبدًا.
- التصيير البرمجي (متصفح بلا كرت رسوميات، أو آلة افتراضية) بطيء بطبيعته: تقرير زمن الإطار يقول ما فعلته الآلة، لا ما سيفعله حاسوبك.

<a name="languages"></a>
## 🌍 10. يعمل بأي لغة

يمكنك أن تطلب من السكيل بأي لغة، بما فيها العاميات والمصطلحات المحلية المخلوطة بالإنجليزية. يجيبك الوكيل بلغتك، ويكتب كل ملف ومعرّف وتعليق ومستند داخل المستودع بالإنجليزية، ويحوّل المصطلح المحلي إلى قرار منتج صحيح لا إلى ترجمة حرفية. وهذا الـREADME يصدر بثلاث عشرة لغة؛ والنسخة الإنجليزية هي المرجع عند أي اختلاف.

<a name="files"></a>
## 📁 11. محتوى المستودع

```
VITRINE/
├── VITRINE-SKILL.zip          الحزمة جاهزة للإرفاق بوكيل
├── vitrine/                   الملفات نفسها للقراءة
│   ├── SKILL.md               السكيل: المحفّزات، القواعد، سياق العمل، البوابات
│   ├── README.md              دليل المحرّك
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── agents/openai.yaml
│   ├── vitrine.py · build.py · audit.py · verify.py · native.py
│   ├── engine/                vitrine.hpp · render.cpp · viewer.js
│   ├── references/            studio-finish.md
│   ├── .agents/skills/        نسخة لـ Codex
│   └── .claude/skills/        نسخة لـ Claude Code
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
├── assets/                    هوية SVG وصور من البناء
└── LICENSE
```

<a name="rights"></a>
## 🧾 12. الحقوق

- هذا المشروع فورك لسكيل **صَقْل** من **Python Arabic** — [github.com/Pythonation/saql-3d-stores](https://github.com/Pythonation/saql-3d-stores) — ويحتفظ بترخيصه MIT كما هو في [`LICENSE`](LICENSE).
- المتاجر الخمسة التجريبية التي نشرها المؤلف الأصلي على [3d.pythonation.com](https://3d.pythonation.com) من عمله. صورها وروابطها تبقى منسوبة إليه ولا تُعدَّل هنا.
- المخططات والعلامات في [`assets/`](assets/) ملفات SVG مولّدة داخل هذا المستودع. البانر ولقطات المنتجات رندرات لمنتجات [`examples/`](examples/) أنتجها `vitrine/engine/render.cpp`.
- يصدر تحت **ترخيص MIT**. انظر [`LICENSE`](LICENSE).

---

**قاعدة واحدة فوق كل القواعد:** إذا لم تكن الصورة قابلة لإعادة التصيير من المصدر من زاوية أخرى، فهي لا تنتمي إلى المتجر.
