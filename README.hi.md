<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.svg">
    <img src="assets/banner-light.svg" alt="VITRINE — कोड से बनी ज्यामिति" width="100%">
  </picture>
</p>

<p align="center"><sub>
<a href="README.md">English</a> · <a href="README.ar.md">العربية</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md"><b>हिन्दी</b></a>
</sub></p>

# 🛠️ VITRINE: सिर्फ़ कोड से बनी 3D दुकान

**VITRINE लिखे हुए विवरण को एक चलती-फिरती 3D स्टोरफ़्रंट में बदल देता है, और उसका हर पिक्सेल C++ में लिखे रेंडरर से निकलता है। इमेज जनरेटर किसी भी चरण में शामिल नहीं होता।**

आप उत्पाद बताते हैं। एजेंट `product.cpp` लिखता है, जहाँ आकृति गणितीय सतहों के रूप में लिखी जाती है: हर हिस्से का आकार, उसकी सामग्री, और वह अक्ष जिस पर वह घूमता है। बिल्ड चरण उस स्रोत को कंपाइल करता है, कैटलॉग की तस्वीरें आपकी मशीन पर रेंडर करता है, और एक सीन फ़ाइल लिखता है जिसे ब्राउज़र WebGL 2 में जीवंत दिखाता है। खींचकर घुमाइए, दो उँगलियों से ज़ूम कीजिए, फ़िनिश बदलिए, ढक्कन खोलिए।

कुछ भी नेटवर्क से नहीं आता, कुछ भी मॉडल नहीं बनाता, और तस्वीरें आपकी मशीन से बाहर नहीं जातीं।

- एजेंट के साथ जोड़ने के लिए तैयार स्किल पैकेज: [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip)।
- वही फ़ाइलें पढ़ने के लिए: [`vitrine/`](vitrine/)।
- [`examples/`](examples/) में छह उदाहरण: पूरे साइट के रूप में आइसक्रीम की दुकान, पोर्टफ़ोलियो और निर्माण कंपनी, साथ में खुद जुड़ने वाली कुर्सी, पिघलकर ख़त्म होती मोमबत्ती और दो कट वाली अंगूठी।

> **डेमो के बारे में साफ़ बात।** उदाहरणों में कीमतें, बैग और चेकआउट सिर्फ़ दिखावे के लिए हैं; कोई पैसा नहीं कटता और कुछ भेजा नहीं जाता। ऊपर के बैनर सहित हर उत्पाद तस्वीर `python build.py` के दौरान `vitrine/engine/render.cpp` से रेंडर होती है।

## 📑 विषय-सूची

1. [पढ़ने से पहले देखिए](#see)
2. [VITRINE क्या है](#what)
3. [सीन तस्वीर कैसे बनता है](#stack)
4. [इंजन क्या करता है](#engine)
5. [पाँच कदमों में शुरू कीजिए](#start)
6. [पैकेज में क्या है](#package)
7. [अपना उत्पाद जोड़िए](#wire)
8. [भेजने से पहले जाँचिए](#check)
9. [शुरू करने से पहले](#notes)
10. [हर भाषा में चलता है](#languages)
11. [रिपॉज़िटरी की सामग्री](#files)
12. [श्रेय और अधिकार](#rights)

<a name="see"></a>
## 🖼️ 1. पढ़ने से पहले देखिए

इस रिपॉज़िटरी में तीन पूरी साइटें हैं: एक दुकान, एक पोर्टफ़ोलियो और एक कंपनी का पेज। हर एक लिनक्स पर `g++` से बनी, ऑडिट से गुज़री और 1440 px तथा 390 px पर शुरू से आख़िर तक जाँची गई। नीचे की तस्वीरें वही रन हैं, मॉकअप नहीं।

### स्किल से ही बनी तीन पूरी साइटें

हर साइट पूरा रास्ता चली: साइट का प्रकार, लिखा हुआ कॉन्सेप्ट, आर्ट डायरेक्शन, निर्माण, `build` / `audit` / `verify`, और फिर अंकों वाली समीक्षा। नीचे कुछ भी हाथ से बना या मॉडल से बना नहीं है: हर तस्वीर उस उदाहरण के `product.cpp` में लिखी C++ ज्यामिति का रेंडर है।

| प्रकार | विचार | क्या हिलता है | फ़ाइलें |
| --- | --- | --- | --- |
| **दुकान**<br><sub>Gelato</sub> | आपके सामने बनता हुआ एक कप। चुना हुआ फ़्लेवर स्कूप का रंग **और आकार** बदलता है; स्कूप की संख्या सचमुच तीसरा स्कूप जोड़ती है, अपने झुकाव के साथ। | फ़्लेवर बटन, स्कूप स्लाइडर, बैग में डालें | [`examples/gelato`](examples/gelato) · <img src="assets/gelato.png" width="220" alt="आइसक्रीम की दुकान"> |
| **पोर्टफ़ोलियो**<br><sub>Index</sub> | चार पट्टियाँ और एक गोला: बंद हों तो एक मूर्ति, खुलें तो हर पट्टी सूची में एक प्रोजेक्ट। शांत और संपादकीय, न कीमत न कार्ट। | खींचकर घुमाइए, स्पेस से सूची खुलती है, पंक्तियाँ अलगाव चलाती हैं | [`examples/portfolio`](examples/portfolio) · <img src="assets/portfolio.png" width="220" alt="पोर्टफ़ोलियो साइट"> |
| **कंपनी**<br><sub>Sections</sub> | कंक्रीट का ढाँचा जो साइट पर बनने के क्रम में आता है: छह मंज़िलें ज़मीन पर रखी, चार कॉलम खड़े, रंगा हुआ कोर अपनी जगह। बिल्ड दबाइए और मंज़िलें क्रम से ऊपर उठती हैं। | ढाँचा बनाइए, खींचकर घुमाइए, मंज़िल गिनती | [`examples/sections`](examples/sections) · <img src="assets/sections.png" width="220" alt="निर्माण कंपनी की साइट"> |

हर उदाहरण फ़ोल्डर में `product.cpp` (ज्यामिति), `views.json` (कैमरे), `journey.json` (वह रास्ता जो जाँच चलती है) और `design.md` (लिखा हुआ कॉन्सेप्ट, छोड़े गए विकल्प, विशिष्टता का द्वार और अंक) हैं। ये चारों फ़ाइलें इस पैकेज की एक प्रति में डालिए और वही आँकड़े पाने के लिए `python3 build.py && python3 audit.py && python3 verify.py` चलाइए।

| उदाहरण | त्रिभुज | बिल्ड | सबसे धीमा फ़्रेम (1440) | अंक |
| --- | --- | --- | --- | --- |
| Gelato | 52,752 | 2.30 सेकंड | 89.7 ms | 78 / 100 |
| Portfolio | 41,616 | 3.41 सेकंड | 78.0 ms | 79 / 100 |
| Sections | 79,904 | 2.72 सेकंड | 193.0 ms | 82 / 100 |

<sub>सॉफ़्टवेयर GL, एक मशीन। असली GPU कहीं तेज़ है; ये मापे हुए आँकड़े हैं, अनुमान नहीं।</sub>

<p align="center">
  <img src="assets/example-desktop.png" alt="उदाहरण दुकान 1440 px" width="100%">
  <img src="assets/example-mobile.png" alt="उदाहरण दुकान 390 px" width="42%">
</p>

<p align="center"><sub>पुराने उदाहरण जैसे हैं वैसे रहते हैं: सोलह हिस्सों वाली कुर्सी <b>Cartesian</b>, एक ही खिसकाव में घटती मोम वाली <b>Ember No. 3</b>, और एक ही स्रोत से दो कट निकालने वाली <b>Lattice</b>। हर हिस्सा अपनी चाल और अपना अक्ष लिए चलता है, इसलिए एक ही प्रगति मान ढेर को उसके जोड़ों तक ले जाता है।</sub></p>

<a name="what"></a>
## 🧠 2. VITRINE क्या है

स्किल निर्देशों का वह समूह है जो एजेंट काम शुरू करने से पहले पढ़ता है। VITRINE का पहला निर्देश सख़्त है: **उत्पाद की तस्वीरें बनाई नहीं जातीं, रेंडर की जाती हैं।** हर सतह, हर चमक, हर परछाईं उस ज्यामिति से निकलती है जिसे आप स्रोत कोड की तरह पढ़ सकते हैं।

इससे बदलता है कि एजेंट किसी धुँधले ब्रीफ़ का क्या करता है। वह लैंप की तस्वीर नहीं उठा सकता; उसे तय करना पड़ता है कि शेड शंकु है, डंडा बेलन है, आधार कटोरा है, और जब आगंतुक खोलता है तो शेड Y अक्ष पर ऊपर उठता है। वही फ़ैसले डिज़ाइन हैं।

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/pipeline-dark.svg">
    <img src="assets/pipeline-light.svg" alt="पाँच चरण: ब्रीफ़, उत्पाद स्रोत, बिल्ड, रेंडर, स्टोरफ़्रंट" width="100%">
  </picture>
</p>

| चरण | इसके बाद क्या मौजूद है |
| --- | --- |
| ब्रीफ़ | उत्पाद का फ़ैसला: आकार, फ़िनिश और दिखाने लायक एक ही ब्यौरा |
| `product.cpp` | सामग्री, गति और घूर्णन-बिंदु वाली पैरामीट्रिक सतहें |
| `python build.py` | कंपाइल, सत्यापित, हैश की हुई और PNG में रेंडर हुई मेश |
| `generated/` | ब्राउज़र के लिए `scene.js` और हर व्यू के लिए एक PNG |
| स्टोरफ़्रंट | जीवंत सीन, फ़िनिश बदलना, बैग, कीबोर्ड और टच |

<a name="stack"></a>
## ⚙️ 3. सीन तस्वीर कैसे बनता है

रेंडरर बिना किसी निर्भरता वाली एक C++17 फ़ाइल है। यह मानक इनपुट पर मेश लेता है और मानक आउटपुट पर RGBA नमूने लौटाता है; पाइथन सिर्फ़ उन बाइट्स को बिना नुकसान PNG कंटेनर में लपेटता है।

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/render-stack-dark.svg">
    <img src="assets/render-stack-light.svg" alt="रेंडर स्टैक: मेश, शैडो मैप, स्टूडियो रोशनी, टोन कर्व, रिज़ॉल्व" width="100%">
  </picture>
</p>

| चरण | क्या करता है |
| --- | --- |
| मेश | हर पैच का मूल्यांकन, सतह के अवकलजों से नॉर्मल की गणना |
| शैडो मैप | मुख्य रोशनी से 2048² गहराई पास, 4×4 PCF, नॉर्मल-ऑफ़सेट बायस |
| रोशनी | GGX स्पेक्युलर, कोसाइन-भारित विकिरण, पहले से फ़िल्टर किया पर्यावरण प्रोब |
| टोन | फ़िल्मिक कर्व और sRGB ट्रांसफ़र, बैंडिंग रोकने के लिए क्रमबद्ध डिदर |
| रिज़ॉल्व | सुपरसैंपल किया कवरेज, पेज के लिए सीधा अल्फ़ा आउटपुट |

> **यह क्यों मायने रखता है।** बनी हुई तस्वीर विश्वसनीय दिखकर भी ग़लत हो सकती है: उत्पाद ज्यामिति के रूप में मौजूद ही न हो, रोशनी कहीं से न आ रही हो, और किसी दूसरे कोण से दोबारा रेंडर न हो सके। यहाँ कोण, फ़िनिश और एनिमेशन इनपुट हैं। एक पंक्ति बदलिए और कैटलॉग फिर बन जाता है।

<a name="engine"></a>
## 🎛️ 4. इंजन क्या करता है

**रेंडर।** नरम किनारों वाला शैडो मैप, धातु और काँच के लिए प्रक्रियात्मक स्टूडियो पर्यावरण, ऊर्जा बचाने वाला BRDF, फ़िल्मिक टोन मैपिंग, सुपरसैंपल किए किनारे, और स्थिर बीज: एक ही स्रोत हमेशा एक ही बाइट देता है।

**व्यूअर।** एक उँगली जड़त्व के साथ घुमाती है, दो उँगलियाँ ज़ूम करती हैं, पहिया ज़ूम करता है, तीर कुंजियाँ घुमाती हैं, स्पेस खोलता और बंद करता है, `R` रीसेट करता है। फ़िनिश बटन `setColors` बुलाते हैं, और हर बदलाव उसी सीन फ़ाइल से दोबारा चित्रित होता है जिससे रेंडर निकले थे।

**बिल्ड।** उत्पाद और रेंडरर को समानांतर कंपाइल करता है, हर पैच जाँचता है (अद्वितीय id, इकाई नॉर्मल, परिमित शीर्ष, वैध इंडेक्स), व्यू समवर्ती रेंडर करता है, और हर एसेट का आकार व SHA-256 मैनिफ़ेस्ट में लिखता है।

**जाँच।** `audit.py` तब विफल होता है जब कोई फ़ाइल गुम हो, पुरानी हो, ख़ाली हो, बिगड़ी हो, ट्रैक न हो रही हो या बजट से बड़ी हो। `verify.py` असली ब्राउज़र चलाता है: पहला व्यूपोर्ट, C++ सीन से ड्रॉ-कॉल का मेल, वह खींचाव जिसे वस्तु हिलानी ही है, फ़िनिश बदलना, ढक्कन का एनिमेशन, कम गति, और WebGL के बिना वाला विकल्प।

<a name="start"></a>
## 🚀 5. पाँच कदमों में शुरू कीजिए

1. इस रिपॉज़िटरी से [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip) डाउनलोड कीजिए।
2. अपने कोडिंग एजेंट में ख़ाली प्रोजेक्ट खोलिए ([Codex](https://openai.com/codex/), Claude Code, OpenCode — कोई भी एजेंट जो फ़ाइलें पढ़े और कमांड चलाए)।
3. zip जोड़िए और उत्पाद एक-दो पंक्तियों में बताइए: *"ढक्कन वाला पीतल का बर्तन"*।
4. उसे बनाने दीजिए, फिर लोकल प्रीव्यू खोलकर वस्तु को छूकर देखिए।
5. एक बदलाव माँगिए — कोई फ़िनिश, कोई कैमरा कोण, धीमा खुलना — और कैटलॉग को फिर बनते देखिए।

रिपॉज़िटरी से हाथ से वही काम:

```bash
git clone https://github.com/USER/VITRINE.git
cd VITRINE
mkdir shop && cp -r vitrine/. shop/ && cp examples/cartesian/* shop/
cd shop
python vitrine.py build    # compile, validate, render
python vitrine.py audit    # prove the files on disk came from the build
python vitrine.py serve    # http://localhost:8000
```

फिर `http://localhost:8000` खोलिए। विंडोज़ पर `vitrine/` और `examples/cartesian/` की सामग्री नए फ़ोल्डर में कॉपी कीजिए और आख़िरी दो कमांड चलाइए।

**क्या चाहिए:** पाइथन 3 और C++17 कंपाइलर (`g++`, `clang++` या MSVC; चुनने के लिए `CXX` सेट कीजिए)। कोई लाइब्रेरी नहीं, कोई डाउनलोड नहीं, कोई नेटवर्क नहीं। `python vitrine.py verify` को अलग से Playwright और Chromium आधारित ब्राउज़र चाहिए।

> **समय।** कुर्सी का उदाहरण लैपटॉप पर क़रीब दो सेकंड में बनता है और 72,288 त्रिभुजों से छह व्यू का कैटलॉग रेंडर करता है। ब्रीफ़ से पहला पूरा स्टोरफ़्रंट एजेंट के साथ सेकंडों में नहीं, दसियों मिनट में बनता है: ज़्यादातर कंपाइल नहीं, डिज़ाइन के फ़ैसले हैं।

<a name="package"></a>
## 🧩 6. पैकेज में क्या है

| पथ | भूमिका |
| --- | --- |
| [`vitrine/SKILL.md`](vitrine/SKILL.md) | स्किल ख़ुद: ट्रिगर, नियम, कार्यप्रवाह, गुणवत्ता के द्वार |
| [`vitrine/README.md`](vitrine/README.md) | इंजन गाइड: पैच, व्यू, बिल्ड और जाँच कमांड |
| [`vitrine/AGENTS.md`](vitrine/AGENTS.md) · [`CLAUDE.md`](vitrine/CLAUDE.md) · [`GEMINI.md`](vitrine/GEMINI.md) | हर एजेंट के लिए अडैप्टर, सब `SKILL.md` की ओर |
| [`vitrine/engine/`](vitrine/engine/) | `vitrine.hpp`, `render.cpp`, `viewer.js` |
| [`vitrine/build.py`](vitrine/build.py) · [`audit.py`](vitrine/audit.py) · [`verify.py`](vitrine/verify.py) | बिल्ड, एसेट ऑडिट, ब्राउज़र जाँच |
| [`vitrine/references/studio-finish.md`](vitrine/references/studio-finish.md) | रोशनी, सामग्री और फ़िनिश की सूची |
| [`vitrine/.agents/skills/`](vitrine/.agents/skills/) · [`vitrine/.claude/skills/`](vitrine/.claude/skills/) | Codex और Claude Code के लिए तैयार प्रतियाँ |

<a name="wire"></a>
## 🔌 7. अपना उत्पाद जोड़िए

उत्पाद एक फ़ंक्शन है। हेडर जोड़िए, सतहें लिखिए, बनाइए।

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

व्यू कोड नहीं, डेटा हैं:

```json
{
  "hero": {"size": [1200, 1200], "distance": 4.3, "yaw": 0.38, "pitch": 0.10, "samples": 2},
  "verdigris": {"size": [720, 720], "distance": 4.4, "yaw": 0.30,
                "colors": {"body": "#3E7F6E", "lid": "#3E7F6E"}}
}
```

और पेज आपका है: व्यूअर सिर्फ़ चित्रित करता है।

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
## 🧪 8. भेजने से पहले जाँचिए

| कमांड | क्या ठुकराता है |
| --- | --- |
| `vitrine build` | गुम स्रोत, अमान्य पैच, बिगड़ा नॉर्मल, ख़ाली मेश |
| `vitrine audit` | पुराना या गुम रेंडर, ख़ाली तस्वीर, वह तस्वीर जो बिल्ड ने कभी बनाई ही नहीं, अंदर डाली गई तस्वीर, बजट से बड़ी फ़ाइल |
| `vitrine verify` | पहले व्यूपोर्ट से बाहर का कैनवास, C++ सीन से मेल न खाते ड्रॉ कॉल, वस्तु को न हिलाने वाला खींचाव, टूटा फ़िनिश बदलाव, गुम विकल्प |

`journey.json` बताता है कि आगंतुक कौन-सा रास्ता चलता है; जाँच उसी पर चलती है और साबित करती है कि रास्ते की हर तस्वीर बिल्ड से आई है।

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

> **अगर जाँच विफल हो, तो बिल्ड पूरा नहीं हुआ।** स्रोत ठीक कीजिए, जाँच नहीं। हरा पाने के लिए जाँच मिटाना वह एक चीज़ है जिसे यह स्किल पूरी तरह मना करता है।

<a name="notes"></a>
## ⚠️ 9. शुरू करने से पहले

- टोकन का ख़र्च असली है: पूरा स्टोरफ़्रंट एजेंट के साथ एक लंबी बातचीत है।
- एजेंट जो लिखे उसे चलाने से पहले पढ़िए। `build.py` आपकी मशीन पर C++ कंपाइल और चलाता है।
- उदाहरण की दुकान प्रदर्शन है: कीमतें, बैग और चेकआउट दिखावे के लिए हैं।
- जीवंत दृश्य को WebGL 2 चाहिए। न हो तो पेज रेंडर की गई PNG पर चला जाता है, इसीलिए रेंडर कभी वैकल्पिक नहीं है।
- सॉफ़्टवेयर रेंडरिंग (हेडलेस ब्राउज़र, वर्चुअल मशीन) माप के लिए जान-बूझकर धीमी है: फ़्रेम-समय की रिपोर्ट बताती है उस मशीन ने क्या किया, यह नहीं कि आपका लैपटॉप कितना तेज़ होगा।

<a name="languages"></a>
## 🌍 10. हर भाषा में चलता है

स्किल को किसी भी भाषा में, बोलियों और मिली-जुली तकनीकी बोली सहित, ब्रीफ़ दे सकते हैं। एजेंट आपकी भाषा में जवाब देता है, हर फ़ाइल, पहचानकर्ता, टिप्पणी और दस्तावेज़ अंग्रेज़ी में लिखता है, और स्थानीय शब्दों को शब्दशः नहीं बल्कि सही उत्पाद-फ़ैसले में बदलता है। यह README तेरह भाषाओं में आता है; दो में टकराव हो तो अंग्रेज़ी संस्करण प्रमाण है।

<a name="files"></a>
## 📁 11. रिपॉज़िटरी की सामग्री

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
## 🧾 12. श्रेय और अधिकार

- यह प्रोजेक्ट **Python Arabic** की **Saql** स्किल का फ़ोर्क है — [github.com/Pythonation/saql-3d-stores](https://github.com/Pythonation/saql-3d-stores) — और उसका MIT लाइसेंस [`LICENSE`](LICENSE) में बिना बदले रखता है।
- मूल लेखक की [3d.pythonation.com](https://3d.pythonation.com) पर छपी पाँच डेमो दुकानें उनका काम हैं। उनकी तस्वीरें और लिंक उनके नाम के साथ रहते हैं और यहाँ बदले नहीं गए हैं।
- [`assets/`](assets/) के चित्र और चिह्न इस रिपॉज़िटरी से बने सादे SVG हैं। बैनर और उत्पाद स्क्रीनशॉट [`examples/`](examples/) के उत्पादों के रेंडर हैं, जो `vitrine/engine/render.cpp` बनाता है।
- **MIT लाइसेंस** के तहत जारी। देखिए [`LICENSE`](LICENSE)।

---

**सब नियमों के ऊपर एक:** अगर वह तस्वीर स्रोत से किसी दूसरे कोण पर दोबारा रेंडर नहीं हो सकती, तो उसका उस दुकान में कोई स्थान नहीं।
