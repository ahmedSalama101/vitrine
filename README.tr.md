<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: yalnızca koddan yapılmış etkileşimli 3D mağazalar" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md"><b>Türkçe</b></a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# 🧊 Saql: etkileşimli 3D mağazalar… yalnızca koddan

**📺 YouTube'daki bölüm: [Python Arabic kanalında izleyin](https://youtu.be/JKZITJka0wk)**

Ürünün önünüzde açıldığı, fareyle döndüğü ve bir tıkla renk değiştirdiği bir mağaza gördünüz mü? O sayfalarda hiçbir şey görsel ya da video üreticisiyle çizilmedi. Her model <bdi>C++</bdi> ile yazıldı ve tarayıcı onu WebGL 2 ile canlı gösteriyor.

Bu depo, bölümde söz verdiğimiz şey:

- «Saql» beceri paketi, bölümde Codex'e eklediğimiz hâliyle: [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip).
- Aynı dosyalar, kullanmadan önce okumanız için [`skill/`](skill/) klasöründe açık.
- Makinenizde denemeye hazır küçük bir örnek: [`example/`](example/) klasöründe üç yüzeyden bir lamba.
- Bölümdeki beş mağazanın bağlantıları, kendiniz deneyin diye.

## 📑 İçindekiler

1. [Mağazaları kendiniz deneyin](#stores)
2. [«Saql» nedir?](#what)
3. [Bölümdeki gibi Codex'te başlayın](#codex)
4. [Mağazanızı Hostinger Connector ile Hostinger'da yayınlayın](#hostinger)
5. [Aynı beceri, ücretsiz bir ajanla: OpenCode](#opencode)
6. [Küçük örneği makinenizde deneyin](#example)
7. [Başlamadan önce](#notes)
8. [Depo içeriği](#files)
9. [Haklar](#rights)
10. [Bu işi destekleyin](#support)

<a name="stores"></a>
## 🛍️ 1. Mağazaları kendiniz deneyin

<p align="center"><img src="images/stores.jpg" alt="Beş mağaza" width="100%"></p>

| Mağaza | İçinde ne denersiniz | Bağlantı |
| --- | --- | --- |
| Luqayma | Şekerleme açılır ve iç dolgu uzar; sürükleyerek döndürün ve aromaları değiştirin | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | Ayakkabı parçalarına ayrılır ve bir ayakkabıyı özelleştirirsiniz, diğerini değil | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | Hoparlörün renklerini değiştirin, yansımalara ve gölgelere dikkat edin | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | Koddan üretilmiş bir ses deneyimi: yalıtımı açın ve kapatın | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | Aromayı seçin, iki katman karışsın diye şişeyi sallayın, sonra tıklayın ve ayrılsınlar | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

Bütün mağazalar tek sayfada: [3d.pythonation.com](https://3d.pythonation.com)

Bir de bölümde Codex'in gözünüzün önünde yaptığı ve sonra Hostinger ile yayınladığı mağaza: [abajoura.pythonation.com](https://abajoura.pythonation.com)

> Bunlar tanıtım mağazaları: fiyatlar ve sepet yalnızca gösterim içindir, gerçek ödeme yoktur. «Mawj One» sesi bir simülasyondur, hoparlör yalıtımının gerçek testi değildir.

<a name="what"></a>
## 🧠 2. «Saql» nedir?

Beceri, bir kodlama ajanının (Codex, Claude Code veya OpenCode) başlamadan önce okuduğu talimatlar ve küçük bir motordur. İlk kuralı basit: **hiçbir aşamada görsel üretici yok.** Sayfadaki her görsel ve her model <bdi>C++</bdi> kodundan çıkar.

<p align="center"><img src="images/how_it_works.jpg" alt="Sayfa nasıl kurulur" width="100%"></p>

1. Ajan `product.cpp` dosyasını yazar ve ürünü orada matematiksel yüzeyler olarak anlatır: her parçanın biçimi, malzemesi ve rengi, ve hangi eksende hareket ettiği.
2. `python build.py` komutunu çalıştırır; bu komut kodu derleyip çalıştırır, ağı doğrular ve sabit görselleri `engine/render.cpp` içindeki <bdi>C++</bdi> işleyiciyle üretir.
3. Çıktı, model dosyası `generated/scene.js` ve sayfa ile renk seçenekleri için PNG görsellerdir.
4. `engine/viewer.js` aynı modeli tarayıcıda WebGL 2 ile canlı gösterir: döndür, aç, renk değiştir.
5. `audit.py` sitedeki her görselin derlemeden çıktığını kanıtlar, `verify.py` sayfayı masaüstü ve mobil genişlikte açar ve yolu sepete kadar yürür.

<a name="codex"></a>
## 🚀 3. Bölümdeki gibi Codex'te başlayın

<p align="center"><img src="images/codex.jpg" alt="Beceriyi Codex'e ekleyip lamba mağazası istemek" width="70%"></p>

1. Bu depodan [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip) dosyasını indirin.
2. [Codex](https://openai.com/codex/) içinde yeni ve boş bir proje açın.
3. Dosyayı ekleyin ve isteğinizi yazın, iki kelime olsa bile: «lamba mağazası».
4. Derleme bitene kadar bekleyin, sonra yerel önizlemeyi açıp mağazayı deneyin.

İkinci bir yol var: [`skill/`](skill/) klasörünün içeriğini projenizin köküne kopyalayın. İçinde Codex için `AGENTS.md`, Claude Code için `CLAUDE.md` ve `GEMINI.md` bulacaksınız; hepsi `SKILL.md` dosyasını gösterir. Ayrıca `.agents/skills/saql` ve `.claude/skills/saql` içinde hazır bir beceri kopyası var.

**Makinenizde gerekenler:** Python 3 ve g++, clang++ veya MSVC gibi bir <bdi>C++17</bdi> derleyicisi. Belirli bir derleyiciyi göstermek için `CXX` değişkenini ayarlayın. Dış kütüphane yok, indirme yok. Yalnızca `verify.py` içindeki otomatik kontrol Playwright ister.

**Süre:** bölümde Codex ilk tam sürüm çıkana kadar yaklaşık yarım saat çalıştı, o yüzden acele etmeyin.

<a name="hostinger"></a>
## 🔌 4. Mağazanızı Hostinger Connector ile Hostinger'da yayınlayın

**🎁 Hostinger'ın yılbaşı kampanyası: [hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT), ve ek indirim için `PYTHONARABIC10` kodunu kullanın.**

<p align="center"><img src="images/connector.jpg" alt="Hostinger panelinden bağlantı komutu" width="100%"></p>

1. hPanel panelinden **Dev tools**, sonra **API**, sonra **Connect your tools** bölümünü açın.
2. Ajanınızı seçin (bölümde Codex'i seçtik), sonra **Manual setup**, ve bağlantı komutunu kopyalayın. Bize gösterilen komut şuydu:

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. Komutu çalıştırın (bölümde doğrudan Codex sohbetine yapıştırdık), sonra tarayıcıda Hostinger sayfasından girişi onaylayın. Herhangi bir API anahtarı kopyalamanız gerekmez.
4. Bağlantının çalıştığından emin olun: Codex'ten «hesabımdaki alan adlarını göster» isteyin.
5. Yayını isteyin: «lamba mağazasını alan adımın bir alt alan adında yayınla».
6. Sonradan değiştirmek için: değişikliği Codex'ten isteyin ve gözden geçirin, sonra «güncellemeyi siteye gönder» deyin.

<p align="center"><img src="images/before_after.jpg" alt="Güncellemeden önce ve sonra" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. Aynı beceri, ücretsiz bir ajanla: OpenCode

<p align="center"><img src="images/opencode.jpg" alt="OpenCode'un yaptığı Dar Al-Bariwat" width="100%"></p>

Bölümün sonunda aynı paketi [OpenCode](https://opencode.ai) ile ücretsiz bir modele (OpenCode Free listesinden DeepSeek V4.1 Flash) verdik ve baştan yeni bir mağaza kurdu: «Dar Al-Bariwat». Yöntem aynı: dosyayı ekleyin ve isteğinizi yazın.

> ⚠️ **Uyarı:** bu beceri çok fazla token tüketebilir ve günlük ücretsiz kotayı bitirebilir.

<a name="example"></a>
## 🧪 6. Küçük örneği makinenizde deneyin

<p align="center"><img src="images/example_lamp.jpg" alt="Lamba örneği" width="100%"></p>

[`example/`](example/) klasöründe üç yüzeyden bir lamba (başlık, gövde ve taban) ve canlı görüntüleyicisi olan bir sayfa var: döndürmek için sürükleyin, başlık rengini seçin, sonra açın. Beceri dosyaları ile örneği tek klasörde toplayın, sonra derleyip çalıştırın:

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

Sonra tarayıcıda `http://localhost:8000` adresini açın. Windows'ta `skill` içeriğini ve `example` dosyalarını istediğiniz gibi yeni bir klasöre kopyalayıp son iki komutu çalıştırın.

Bu örneği Linux'ta g++ ve Python 3 ile denedik: derleme `generated/hero.png` ve iki renk için iki görsel üretiyor, sayfa WebGL 2 ile çalışıyor.

<a name="notes"></a>
## ⚠️ 7. Başlamadan önce

- Token tüketimi yüksek, özellikle ücretsiz modellerde.
- Derleme uzun sürebilir; ajanın yazdıklarını makinenizde çalıştırmadan önce gözden geçirin.
- Buradaki mağazalar tanıtım amaçlı: fiyatlar ve sepet yalnızca gösterim içindir, gerçek ödeme yoktur.
- Canlı görünüm WebGL 2 destekleyen bir tarayıcı ister. Yoksa işlenmiş görsel yerinde kalır.

<a name="files"></a>
## 📁 8. Depo içeriği

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   paket, bölümde eklediğimiz hâliyle
├── skill/                          aynı paket, okumaya açık
│   ├── SKILL.md                    beceri talimatları
│   ├── README.md                   motor ve doğrulama rehberi
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        derleme ve işleme
│   ├── audit.py · verify.py        varlık ve sayfa kontrolleri
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        Codex için kopya
│   └── .claude/skills/saql/        Claude Code için kopya
├── example/                        lamba örneği
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. Haklar

- Bölüm Hostinger sponsorluğundadır (ücretli bir iş birliği).
- Codex bir OpenAI aracıdır, OpenCode açık kaynak bir projedir; her birinin kendi koşulları vardır.
- Bu depodaki dosyalar MIT lisansı altındadır (bkz. [`LICENSE`](LICENSE)).

<a name="support"></a>
## 🤝 10. Bu işi destekleyin

- İşinize yaradıysa depoya ⭐ verin; bir hata bulursanız ya da iyileştirme öneriniz varsa Issue açın.
- Kanalı [Patreon](https://www.patreon.com/pythonation) veya [PayPal](https://www.paypal.me/pythonation) üzerinden destekleyin.
- Bizi izleyin: [YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

İlk hangi mağazayı kuracaksınız? Bölümün yorumlarında yazın.
