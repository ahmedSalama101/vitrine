<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: متاجر تفاعلية ثلاثية الأبعاد بالكود وحده" width="100%">
</p>

<p align="center"><sub>
<a href="README.md"><b>العربية</b></a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# Vitrine: متاجر تفاعلية ثلاثية الأبعاد، بالكود وحده

Vitrine مهارة لوكلاء البرمجة. ترفقها، وتكتب طلبك في سطر واحد، فتكتب لك المنتج هندسةً بلغة C++، وتصيّر الصور بمحرّكها الخاص، وتسلّمك صفحة يدور فيها المنتج ويتفتح ويتغيّر لونه في WebGL 2.

لا مولّد صور، لا صورة جاهزة، لا برنامج تصميم ثلاثي الأبعاد. كل بكسل في هذه الصفحات خرج من كود في هذا المستودع.

## المحتويات

1. [ما هي Vitrine](#what)
2. [أمثلة حية](#demos)
3. [التنصيب](#install)
4. [طريقة الاستخدام](#use)
5. [ماذا تبني](#builds)
6. [كيف يعمل البناء](#how)
7. [مكوّنات المشروع](#layout)
8. [تحقّق من الناتج](#check)
9. [اللغات](#languages)
10. [الترخيص](#license)

<a name="what"></a>
## ١. ما هي Vitrine

- **هندسة، لا صور.** المنتج دالة بلغة C++: نقاط ومثلثات وخامات وإضاءة. البناء يترجمها ويصيّر الصور بنفسه.
- **أمر واحد.** `python build.py` يترجم المشهد، ويصيّر كل صورة تحتاجها الصفحة، ويكتب ملف الجافاسكربت الذي يشغّله المتصفح.
- **تفاعلية في الأساس.** نفس الهندسة تُرسم حيًّا في WebGL 2: اسحب لتدويرها، اضغط لتفتحها، بدّل لونًا أو نكهة.
- **حتمية.** نفس المصدر يعطي نفس بصمة البناء ونفس الصور، في كل مرة وعلى كل جهاز.
- **بلا خدمات خارجية.** لا حسابات، لا مفاتيح API، ولا خطوط أو مكتبات تُحمَّل من الإنترنت.

<a name="demos"></a>
## ٢. أمثلة حية

ثلاثة متاجر مبنية بهذه المهارة، تعمل من هذا المستودع على GitHub Pages:

| المثال | ماذا تجرّب فيه؟ | الرابط |
| --- | --- | --- |
| جيلاتو | ثلاث كرات تتبني قدامك: اسحب لتدوير الكوب، بدّل النكهة، زوّد كرة | [ahmedsalama101.github.io/vitrine/gelato](https://ahmedsalama101.github.io/vitrine/gelato/) |
| بورتفوليو | فهرس استوديو، وكل مشروع فيه مجسّم تقدر تدوّره وتفتحه | [ahmedsalama101.github.io/vitrine/portfolio](https://ahmedsalama101.github.io/vitrine/portfolio/) |
| إنشاءات | الهيكل قبل التشطيبات: اضغط زر البناء والأدوار بتنزل دور ورا دور | [ahmedsalama101.github.io/vitrine/construction](https://ahmedsalama101.github.io/vitrine/construction/) |

التلاتة في صفحة واحدة: [ahmedsalama101.github.io/vitrine](https://ahmedsalama101.github.io/vitrine/)

<a name="install"></a>
## ٣. التنصيب

تحتاج Python 3.10 أو أحدث، ومترجم C++ (`g++` أو `clang++` أو MSVC)، ومتصفحًا يدعم WebGL 2. لا شيء غير ذلك.

```bash
git clone https://github.com/ahmedSalama101/vitrine.git
cd vitrine
```

أو نزّل `VITRINE-CPP-ONLY-NO-IMAGEGEN.zip` من هذا المستودع وفكّ ضغطه. الملف يحتوي مجلد المهارة كما هو.

<a name="use"></a>
## ٤. طريقة الاستخدام

أرفق مجلد `skill/` أو ملف الـzip إلى وكيل البرمجة عندك، ثم اكتب طلبك في سطر واحد.

**Codex** — أرفق المجلد في مشروع جديد، ثم اكتب:

```
متجر أباجورة
```

**Claude Code** — ضع `skill/` داخل المشروع واكتب نفس السطر.

**OpenCode** — نفس المهارة ونفس السطر، بموديل مجاني.

الوكيل يقرأ المهارة، ويكتب `product.cpp`، ويشغّل البناء، ويعطيك صفحة تفتحها.

<a name="builds"></a>
## ٥. ماذا تبني

| الملف | ما هو |
| --- | --- |
| `product.cpp` | المنتج هندسةً: دالة واحدة تملأ المشهد بالأجزاء والخامات والإضاءة |
| `views.json` | الكاميرا لكل صورة تحتاجها الصفحة |
| `build.py` | البناء: يترجم C++، ويصيّر الصور، ويكتب المشهد للمتصفح |
| `engine/` | المصيّر بلغة C++ والعارض بالجافاسكربت |
| `generated/` | الصور والمشهد وتقرير البناء الذي يكتبه البناء |

<a name="how"></a>
## ٦. كيف يعمل البناء

<p align="center"><img src="images/how_it_works.jpg" alt="كيف تُبنى صفحة Vitrine" width="100%"></p>

1. **الطلب.** تكتب المتجر في سطر واحد، والمهارة تقرأ المجلد وتختار التخطيط.
2. **`product.cpp`.** المنتج يُكتب هندسةً: أباجورة أو كوب أو هيكل، من نقاط ومثلثات.
3. **`python build.py`.** البناء يترجم C++، ويصيّر كل صورة في الصفحة، ويكتب ملف المشهد.
4. **`viewer.js`.** المتصفح يرسم نفس الهندسة في WebGL 2: اسحب لتدويرها، اضغط لتفتحها، اختر لونًا.

<a name="layout"></a>
## ٧. مكوّنات المشروع

```
vitrine/
├─ skill/            المهارة التي ترفقها للوكيل
│  ├─ SKILL.md       الخطوات التي يتبعها الوكيل
│  ├─ build.py       البناء
│  ├─ engine/        المصيّر والعارض
│  ├─ references/    ملاحظات الإخراج الفني والتقييم
│  └─ agents/        وصلات Codex وClaude Code وOpenCode
├─ example/          أصغر مشروع: أباجورة واحدة وثلاث صور
├─ images/           الصور التي يستخدمها هذا الملف
└─ VITRINE-CPP-ONLY-NO-IMAGEGEN.zip   المهارة جاهزة للإرفاق
```

<a name="check"></a>
## ٨. تحقّق من الناتج

```bash
cd example
python ../skill/build.py     # بناء المشهد والصور
python ../skill/audit.py     # التأكد أن كل صورة تطلبها الصفحة موجودة ومطابقة للبناء
python ../skill/verify.py    # فتح الصفحة في متصفح والتأكد أن المشهد يُرسم
```

`build.py` يطبع تقرير البناء: البصمة، والأجزاء، وعدد النقاط والمثلثات، وحجم وبصمة كل صورة كتبها.

<a name="languages"></a>
## ٩. اللغات

هذا الملف موجود بـ14 لغة: العربية، English، 简体中文، Español، Français، Deutsch، Português، Italiano، Русский، Türkçe، 日本語، 한국어، हिन्दी، Bahasa Indonesia. الشريط في أعلى كل ملف ينقلك بينها، وكل نسخة تغطي نفس الأقسام.

المهارة نفسها ترد باللغة التي تكتب بها إليها. الأوامر وأسماء الملفات والكود تبقى كما هي.

<a name="license"></a>
## ١٠. الترخيص

MIT. راجع [LICENSE](LICENSE).
