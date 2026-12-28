<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: सिर्फ़ कोड से बनी इंटरैक्टिव 3D दुकानें" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md"><b>हिन्दी</b></a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# 🧊 Saql: सिर्फ़ कोड से बनी इंटरैक्टिव 3D दुकानें

**📺 YouTube पर एपिसोड: [Python Arabic चैनल पर देखिए](https://youtu.be/JKZITJka0wk)**

कभी ऐसी दुकान देखी है जहाँ चीज़ आपके सामने खुलती है, माउस से घूमती है और एक क्लिक पर रंग बदलती है? उन पेजों में कुछ भी किसी इमेज या वीडियो जनरेटर से नहीं बना। हर मॉडल <bdi>C++</bdi> में लिखा गया है, और ब्राउज़र उसे WebGL 2 से जीवंत दिखाता है।

यह रिपॉज़िटरी वही है जिसका वादा हमने एपिसोड में किया था:

- «Saql» स्किल पैकेज ठीक वैसा ही जैसा हमने एपिसोड में Codex के साथ जोड़ा था: [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip)।
- वही फ़ाइलें [`skill/`](skill/) फ़ोल्डर में खुली, ताकि इस्तेमाल से पहले पढ़ सकें।
- अपनी मशीन पर आज़माने के लिए एक छोटा उदाहरण: तीन सतहों से बना लैंप [`example/`](example/) फ़ोल्डर में।
- एपिसोड की पाँच दुकानों के लिंक, ताकि आप ख़ुद आज़मा सकें।

## 📑 विषय-सूची

1. [दुकानें ख़ुद आज़माइए](#stores)
2. [«Saql» क्या है?](#what)
3. [एपिसोड की तरह Codex में शुरू कीजिए](#codex)
4. [Hostinger Connector से अपनी दुकान Hostinger पर छापिए](#hostinger)
5. [वही स्किल एक मुफ़्त एजेंट के साथ: OpenCode](#opencode)
6. [छोटा उदाहरण अपनी मशीन पर आज़माइए](#example)
7. [शुरू करने से पहले](#notes)
8. [रिपॉज़िटरी की सामग्री](#files)
9. [अधिकार](#rights)
10. [इस काम को सहयोग दीजिए](#support)

<a name="stores"></a>
## 🛍️ 1. दुकानें ख़ुद आज़माइए

<p align="center"><img src="images/stores.jpg" alt="पाँच दुकानें" width="100%"></p>

| दुकान | इसमें क्या आज़माएँ | लिंक |
| --- | --- | --- |
| Luqayma | मिठाई खुलती है और भरावन खिंचता है; खींचकर घुमाइए और स्वाद बदलिए | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | जूता अपने हिस्सों में बिखरता है, और आप एक जूता निजीकृत करते हैं, दूसरा नहीं | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | स्पीकर के रंग बदलिए और परछाइयों व परावर्तनों को देखिए | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | कोड से बना ध्वनि अनुभव: आइसोलेशन चालू और बंद कीजिए | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | स्वाद चुनिए, बोतल हिलाइए ताकि दोनों परतें मिल जाएँ, फिर क्लिक कीजिए और वे अलग हो जाती हैं | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

सारी दुकानें एक पेज पर: [3d.pythonation.com](https://3d.pythonation.com)

और वह दुकान जो Codex ने एपिसोड में आपके सामने बनाई और फिर Hostinger से छापी: [abajoura.pythonation.com](https://abajoura.pythonation.com)

> ये प्रदर्शन दुकानें हैं: कीमतें और बैग सिर्फ़ दिखाने के लिए हैं, कोई असली भुगतान नहीं होता। «Mawj One» की आवाज़ एक अनुकरण है, स्पीकर के आइसोलेशन का असली परीक्षण नहीं।

<a name="what"></a>
## 🧠 2. «Saql» क्या है?

स्किल निर्देशों का एक समूह और एक छोटा इंजन है जिसे कोडिंग एजेंट (Codex, Claude Code या OpenCode) शुरू करने से पहले पढ़ता है। इसका पहला नियम सरल है: **किसी भी चरण में इमेज जनरेटर नहीं।** पेज की हर तस्वीर और हर मॉडल <bdi>C++</bdi> कोड से निकलता है।

<p align="center"><img src="images/how_it_works.jpg" alt="पेज कैसे बनता है" width="100%"></p>

1. एजेंट `product.cpp` लिखता है और उत्पाद को वहाँ गणितीय सतहों के रूप में बताता है: हर हिस्से का आकार, उसकी सामग्री और रंग, और वह अक्ष जिस पर वह चलता है।
2. वह `python build.py` चलाता है, जो कोड को कंपाइल और चलाता है, मेश जाँचता है, और `engine/render.cpp` के <bdi>C++</bdi> रेंडरर से स्थिर तस्वीरें बनाता है।
3. नतीजा मॉडल फ़ाइल `generated/scene.js` और पेज व रंग-विकल्पों के लिए PNG तस्वीरें हैं।
4. `engine/viewer.js` वही मॉडल ब्राउज़र में WebGL 2 से जीवंत दिखाता है: घुमाइए, खोलिए, रंग बदलिए।
5. `audit.py` साबित करता है कि साइट की हर तस्वीर बिल्ड से आई है, और `verify.py` पेज को डेस्कटॉप और मोबाइल चौड़ाई में खोलकर बैग तक का सफ़र चलता है।

<a name="codex"></a>
## 🚀 3. एपिसोड की तरह Codex में शुरू कीजिए

<p align="center"><img src="images/codex.jpg" alt="Codex में स्किल जोड़कर लैंप की दुकान माँगना" width="70%"></p>

1. इस रिपॉज़िटरी से [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip) डाउनलोड कीजिए।
2. [Codex](https://openai.com/codex/) में एक ख़ाली नया प्रोजेक्ट खोलिए।
3. फ़ाइल जोड़िए और अपना अनुरोध लिखिए, चाहे दो शब्द हों: «लैंप की दुकान»।
4. बिल्ड पूरा होने का इंतज़ार कीजिए, फिर लोकल प्रीव्यू खोलकर दुकान आज़माइए।

दूसरा तरीक़ा भी है: [`skill/`](skill/) फ़ोल्डर की सामग्री अपने प्रोजेक्ट की जड़ में कॉपी कीजिए। वहाँ Codex के लिए `AGENTS.md`, Claude Code के लिए `CLAUDE.md` और `GEMINI.md` मिलेंगे, सब `SKILL.md` की ओर इशारा करते हैं। `.agents/skills/saql` और `.claude/skills/saql` में स्किल की तैयार प्रति भी है।

**आपकी मशीन पर क्या चाहिए:** Python 3 और <bdi>C++17</bdi> कंपाइलर जैसे g++, clang++ या MSVC। कोई ख़ास कंपाइलर चुनने के लिए `CXX` वेरिएबल सेट कीजिए। कोई बाहरी लाइब्रेरी नहीं और कोई डाउनलोड नहीं। सिर्फ़ `verify.py` की स्वचालित जाँच को Playwright चाहिए।

**समय:** एपिसोड में Codex ने पहला पूरा संस्करण आने तक क़रीब आधा घंटा काम किया, इसलिए जल्दबाज़ी न कीजिए।

<a name="hostinger"></a>
## 🔌 4. Hostinger Connector से अपनी दुकान Hostinger पर छापिए

**🎁 Hostinger का नए साल का अभियान: [hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT), और अतिरिक्त छूट के लिए कोड `PYTHONARABIC10` इस्तेमाल कीजिए।**

<p align="center"><img src="images/connector.jpg" alt="Hostinger पैनल से कनेक्शन कमांड" width="100%"></p>

1. hPanel डैशबोर्ड से **Dev tools**, फिर **API**, फिर **Connect your tools** खोलिए।
2. अपना एजेंट चुनिए (एपिसोड में हमने Codex चुना), फिर **Manual setup**, और कनेक्शन कमांड कॉपी कीजिए। हमें यह कमांड दिखाया गया था:

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. कमांड चलाइए (एपिसोड में हमने इसे सीधे Codex की बातचीत में चिपकाया), फिर ब्राउज़र में Hostinger पेज से साइन-इन मंज़ूर कीजिए। कोई API कुंजी कॉपी करने की ज़रूरत नहीं।
4. जाँचिए कि कनेक्शन काम करता है: Codex से कहिए «मेरे खाते के डोमेन दिखाओ»।
5. छापने के लिए कहिए: «लैंप की दुकान मेरे डोमेन के सबडोमेन पर छापो»।
6. बाद में बदलने के लिए: Codex से बदलाव माँगिए और उसे देखिए, फिर कहिए «अपडेट साइट पर भेजो»।

<p align="center"><img src="images/before_after.jpg" alt="अपडेट से पहले और बाद" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. वही स्किल एक मुफ़्त एजेंट के साथ: OpenCode

<p align="center"><img src="images/opencode.jpg" alt="OpenCode की बनाई Dar Al-Bariwat" width="100%"></p>

एपिसोड के अंत में हमने वही पैकेज [OpenCode](https://opencode.ai) को एक मुफ़्त मॉडल (OpenCode Free सूची का DeepSeek V4.1 Flash) के साथ दिया, और उसने पूरी नई दुकान बनाई: «Dar Al-Bariwat»। तरीक़ा वही है: फ़ाइल जोड़िए और अनुरोध लिखिए।

> ⚠️ **चेतावनी:** यह स्किल बहुत सारे टोकन खा सकती है और रोज़ का मुफ़्त कोटा ख़त्म कर सकती है।

<a name="example"></a>
## 🧪 6. छोटा उदाहरण अपनी मशीन पर आज़माइए

<p align="center"><img src="images/example_lamp.jpg" alt="लैंप का उदाहरण" width="100%"></p>

[`example/`](example/) फ़ोल्डर में तीन सतहों (शेड, डंडा और आधार) से बना लैंप और जीवंत व्यूअर वाला पेज है: खींचकर घुमाइए, शेड का रंग चुनिए, फिर खोलिए। स्किल की फ़ाइलें और उदाहरण एक फ़ोल्डर में रखिए, फिर बिल्ड कीजिए और चलाइए:

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

फिर ब्राउज़र में `http://localhost:8000` खोलिए। Windows पर `skill` की सामग्री और `example` की फ़ाइलें अपनी पसंद से नए फ़ोल्डर में कॉपी कीजिए और आख़िरी दो कमांड चलाइए।

हमने यह उदाहरण Linux पर g++ और Python 3 के साथ आज़माया: बिल्ड `generated/hero.png` और दो रंगों के लिए दो तस्वीरें बनाता है, और पेज WebGL 2 पर चलता है।

<a name="notes"></a>
## ⚠️ 7. शुरू करने से पहले

- टोकन की खपत बड़ी है, ख़ासकर मुफ़्त मॉडल के साथ।
- बिल्ड में समय लग सकता है; एजेंट जो लिखे उसे अपनी मशीन पर चलाने से पहले पढ़िए।
- यहाँ की दुकानें प्रदर्शन हैं: कीमतें और बैग सिर्फ़ दिखाने के लिए हैं, कोई असली भुगतान नहीं होता।
- जीवंत दृश्य के लिए WebGL 2 वाला ब्राउज़र चाहिए। न हो तो रेंडर की गई तस्वीर अपनी जगह रहती है।

<a name="files"></a>
## 📁 8. रिपॉज़िटरी की सामग्री

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   वही पैकेज जो एपिसोड में जोड़ा था
├── skill/                          वही पैकेज, पढ़ने के लिए खुला
│   ├── SKILL.md                    स्किल के निर्देश
│   ├── README.md                   इंजन और जाँच की गाइड
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        बिल्ड और रेंडर
│   ├── audit.py · verify.py        एसेट और पेज की जाँच
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        Codex के लिए प्रति
│   └── .claude/skills/saql/        Claude Code के लिए प्रति
├── example/                        लैंप का उदाहरण
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. अधिकार

- एपिसोड Hostinger के सहयोग से है (एक सशुल्क साझेदारी)।
- Codex, OpenAI का उपकरण है और OpenCode एक ओपन सोर्स प्रोजेक्ट; दोनों की अपनी शर्तें हैं।
- इस रिपॉज़िटरी की फ़ाइलें MIT लाइसेंस के तहत हैं (देखिए [`LICENSE`](LICENSE))।

<a name="support"></a>
## 🤝 10. इस काम को सहयोग दीजिए

- अगर काम आया तो रिपॉज़िटरी को ⭐ दीजिए, और कोई ग़लती या सुधार हो तो Issue खोलिए।
- चैनल को [Patreon](https://www.patreon.com/pythonation) या [PayPal](https://www.paypal.me/pythonation) पर सहयोग दीजिए।
- हमें फ़ॉलो कीजिए: [YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

आप पहली दुकान कौन-सी बनाएँगे? एपिसोड की टिप्पणियों में बताइए।
