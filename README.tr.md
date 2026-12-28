<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.svg">
    <img src="assets/banner-light.svg" alt="VITRINE — koddan işlenen geometri" width="100%">
  </picture>
</p>

<p align="center"><sub>
<a href="README.md">English</a> · <a href="README.ar.md">العربية</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md"><b>Türkçe</b></a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a>
</sub></p>

# 🛠️ VITRINE: yalnızca koddan kurulan 3D vitrin

**VITRINE yazılı bir tarifi çalışan bir 3D vitrine çevirir ve her pikseli C++ ile yazılmış bir işleyiciden çıkar. Görsel üretici hiçbir aşamada işin içine girmez.**

Ürünü tarif edersiniz. Ajan `product.cpp` dosyasını yazar; gövde orada matematiksel yüzeyler olarak anlatılır: her parçanın biçimi, malzemesi, hangi eksende döndüğü. Derleme adımı bu kaynağı derler, katalog görsellerini sizin makinenizde işler ve tarayıcının WebGL 2 ile canlı gösterdiği sahne dosyasını yazar. Sürükleyip döndürün, iki parmakla yakınlaştırın, kaplamayı değiştirin, kapağı açın.

Ağdan hiçbir şey indirilmez, hiçbir şeyi model üretmez ve görseller makinenizden çıkmaz.

- Bir ajana eklemeye hazır beceri paketi: [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip).
- Aynı dosyalar okumak için: [`vitrine/`](vitrine/).
- [`examples/`](examples/) içinde altı örnek: tam sayfa olarak bir dondurma dükkânı, bir portfolyo ve bir inşaat firması; ayrıca kendi kendine kurulan bir sandalye, yanıp biten bir mum ve iki kesimde bir yüzük.

> **Demolar hakkında dürüst not.** Örneklerdeki fiyatlar, sepet ve ödeme gösterim amaçlıdır; hiçbir tutar çekilmez, hiçbir şey gönderilmez. Yukarıdaki afiş dahil her ürün görseli `python build.py` sırasında `vitrine/engine/render.cpp` tarafından işlenir.

## 📑 İçindekiler

1. [Okumadan önce görün](#see)
2. [VITRINE nedir](#what)
3. [Sahne nasıl görsele dönüşür](#stack)
4. [Motor ne yapar](#engine)
5. [Beş adımda başlayın](#start)
6. [Paketin içinde ne var](#package)
7. [Kendi ürününüzü bağlayın](#wire)
8. [Yayından önce denetleyin](#check)
9. [Başlamadan önce](#notes)
10. [Her dilde çalışır](#languages)
11. [Depo içeriği](#files)
12. [Emeği geçenler ve haklar](#rights)

<a name="see"></a>
## 🖼️ 1. Okumadan önce görün

Bu depoda üç tam site var: bir mağaza, bir portfolyo ve bir şirket sayfası. Her biri Linux'ta `g++` ile derlendi, denetlendi ve 1440 px ile 390 px'te baştan sona yürütüldü. Aşağıdaki görseller o çalıştırmalardan, maket değil.

### Becerinin kendisiyle kurulmuş üç tam site

Her biri yolu sonuna kadar yürüdü: site tipi, yazılı konsept, sanat yönetimi, kurulum, `build` / `audit` / `verify`, ardından puanlanmış bir eleştiri. Aşağıdakilerin hiçbiri elle çizilmedi, bir model tarafından da üretilmedi: her görsel, o örneğin `product.cpp` dosyasındaki C++ geometrisinin işlenmiş hâli.

| Tip | Fikir | Ne hareket eder | Dosyalar |
| --- | --- | --- | --- |
| **Mağaza**<br><sub>Gelato</sub> | Gözünüzün önünde kurulan bir bardak. Seçtiğiniz aroma topun hem rengini **hem biçimini** değiştirir; top sayısı gerçekten üçüncü bir topu, kendi eğimiyle ekler. | Aroma düğmeleri, top kaydırıcısı, sepete ekle | [`examples/gelato`](examples/gelato) · <img src="assets/gelato.png" width="220" alt="Dondurma mağazası"> |
| **Portfolyo**<br><sub>Index</sub> | Dört plaka ve bir küre: kapalıyken tek bir heykel, açıkken her plaka dizindeki bir proje olur. Sessiz ve editoryal; fiyat yok, sepet yok. | Döndürmek için sürükleyin, boşluk dizini açar, satırlar ayrılmayı sürer | [`examples/portfolio`](examples/portfolio) · <img src="assets/portfolio.png" width="220" alt="Portfolyo sitesi"> |
| **Şirket**<br><sub>Sections</sub> | Şantiyenin kurduğu sırayla gelen betonarme bir iskelet: altı kat döşeme zeminde üst üste, dört kolon ayakta, boyalı çekirdek yerinde. Kur düğmesine basın, katlar sırayla yükselir. | İskeleti kur, sürükleyip döndür, kat sayacı | [`examples/sections`](examples/sections) · <img src="assets/sections.png" width="220" alt="İnşaat firması sitesi"> |

Her örnek klasöründe `product.cpp` (geometri), `views.json` (kameralar), `journey.json` (doğrulayıcının yürüdüğü yol) ve `design.md` (yazılı konsept, elenen alternatifler, benzersizlik kapısı ve puan) bulunur. Dört dosyayı bu paketin bir kopyasına alın ve aynı sayıları görmek için `python3 build.py && python3 audit.py && python3 verify.py` çalıştırın.

| Örnek | Üçgen | Derleme | En yavaş kare (1440) | Puan |
| --- | --- | --- | --- | --- |
| Gelato | 52.752 | 2,30 sn | 89,7 ms | 78 / 100 |
| Portfolio | 41.616 | 3,41 sn | 78,0 ms | 79 / 100 |
| Sections | 79.904 | 2,72 sn | 193,0 ms | 82 / 100 |

<sub>Yazılım GL, tek makine. Gerçek bir GPU çok daha hızlıdır; bunlar ölçülmüş sayılar, tahmin değil.</sub>

<p align="center">
  <img src="assets/example-desktop.png" alt="Örnek mağaza 1440 px" width="100%">
  <img src="assets/example-mobile.png" alt="Örnek mağaza 390 px" width="42%">
</p>

<p align="center"><sub>Önceki örnekler olduğu gibi kalıyor: on altı parçalı bir sandalye olan <b>Cartesian</b>, mumu tek bir öteleme ile azalan <b>Ember No. 3</b> ve aynı kaynaktan iki kesim çıkan <b>Lattice</b>. Her parça kendi yürüyüşünü ve eksenini taşır; tek bir ilerleme değeri yığını ek yerlerine kadar götürür.</sub></p>

<a name="what"></a>
## 🧠 2. VITRINE nedir

Beceri, bir ajanın işe başlamadan önce okuduğu talimatlar bütünüdür. VITRINE'ın ilk talimatı serttir: **ürün görselleri üretilmez, işlenir.** Her yüzey, her parlama, her gölge kaynak kod olarak okuyabildiğiniz geometriden hesaplanır.

Bu, ajanın belirsiz bir tarifle ne yaptığını değiştirir. Bir lambanın fotoğrafına uzanamaz; abajurun koni, gövdenin silindir, tabanın kâse olduğuna ve ziyaretçi açtığında abajurun Y ekseninde yükseldiğine karar vermek zorundadır. Tasarım o kararlardır.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/pipeline-dark.svg">
    <img src="assets/pipeline-light.svg" alt="Beş aşama: tarif, ürün kaynağı, derleme, görseller, vitrin" width="100%">
  </picture>
</p>

| Aşama | Sonrasında ne var |
| --- | --- |
| Tarif | Bir ürün kararı: biçim, kaplama ve gösterilmeye değer tek ayrıntı |
| `product.cpp` | Malzeme, hareket ve dönme noktası taşıyan parametrik yüzeyler |
| `python build.py` | Derlenmiş, doğrulanmış, özetlenmiş ve PNG'ye işlenmiş ağ |
| `generated/` | Tarayıcı için `scene.js` ve her görünüm için bir PNG |
| Vitrin | Canlı sahne, kaplama değişimi, sepet, klavye ve dokunma |

<a name="stack"></a>
## ⚙️ 3. Sahne nasıl görsele dönüşür

İşleyici bağımlılığı olmayan tek bir C++17 dosyasıdır. Ağı standart girdiden alır, standart çıktıya RGBA örnekleri verir; Python yalnızca bu baytları kayıpsız bir PNG kabına sarar.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/render-stack-dark.svg">
    <img src="assets/render-stack-light.svg" alt="İşleme yığını: ağ, gölge haritası, stüdyo ışığı, ton eğrisi, çözümleme" width="100%">
  </picture>
</p>

| Adım | Ne yapar |
| --- | --- |
| Ağ | Her yamayı değerlendirir, normalleri yüzey türevlerinden hesaplar |
| Gölge haritası | Ana ışıktan 2048² derinlik geçişi, 4×4 PCF, normal ofsetli sapma |
| Işık | GGX parlaklık, kosinüs ağırlıklı ışınım, ön süzülmüş ortam sondası |
| Ton | Filmik eğri ve sRGB aktarımı, bantlanmayı kesen sıralı dithered |
| Çözümleme | Aşırı örneklenmiş kapsama, sayfa için düz alfa çıkışı |

> **Bu neden önemli.** Üretilmiş bir görsel ikna edici görünüp yine de yanlış olabilir: ürün geometri olarak var olmayabilir, ışık hiçbir yerden gelmiyor olabilir ve hiçbir şey başka açıdan yeniden işlenemez. Burada açı, kaplama ve animasyon girdidir. Bir satırı değiştirin, katalog yeniden kurulur.

<a name="engine"></a>
## 🎛️ 4. Motor ne yapar

**İşleme.** Yumuşak kenarlı gölge haritası, metal ve cam için yordamsal stüdyo ortamı, enerji koruyan BRDF, filmik ton eşleme, aşırı örneklenmiş kenarlar ve sabit tohum: aynı kaynak her zaman aynı baytları verir.

**Görüntüleyici.** Tek parmak nesneyi eylemsizlikle döndürür, iki parmak yakınlaştırır, tekerlek yaklaşır, ok tuşları döndürür, boşluk açar ve kapatır, `R` sıfırlar. Kaplama düğmeleri `setColors` çağırır ve her değişiklik, görsellerin çıktığı aynı sahne dosyasından yeniden çizilir.

**Derleme.** Ürünü ve işleyiciyi paralel derler, her yamayı doğrular (tekil kimlikler, birim normaller, sonlu köşeler, geçerli indeksler), görünümleri eşzamanlı işler ve her varlığın boyutu ile SHA-256 özetini bir bildirime yazar.

**Denetim.** `audit.py` bir dosya eksikse, eskimişse, boşsa, bozuksa, izlenmiyorsa ya da bütçeyi aşıyorsa düşer. `verify.py` gerçek bir tarayıcı sürer: ilk görünüm alanı, C++ sahnesiyle çizim çağrısı eşliği, nesneyi mutlaka hareket ettirmesi gereken bir sürükleme, kaplama değişimi, kapak animasyonu, azaltılmış hareket ve WebGL'siz yedek.

<a name="start"></a>
## 🚀 5. Beş adımda başlayın

1. Bu depodan [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip) dosyasını indirin.
2. Kod ajanınızda boş bir proje açın ([Codex](https://openai.com/codex/), Claude Code, OpenCode — dosya okuyup komut çalıştıran herhangi bir ajan).
3. Zip'i ekleyin ve ürünü bir iki satırda anlatın: *"kapaklı pirinç bir kap"*.
4. Kurmasını bekleyin, sonra yerel önizlemeyi açıp nesneyi deneyin.
5. Tek bir değişiklik isteyin — bir kaplama, bir kamera açısı, daha yavaş bir açılış — ve kataloğun yeniden kurulmasını izleyin.

Aynı işi elle, depodan:

```bash
git clone https://github.com/USER/VITRINE.git
cd VITRINE
mkdir shop && cp -r vitrine/. shop/ && cp examples/cartesian/* shop/
cd shop
python vitrine.py build    # compile, validate, render
python vitrine.py audit    # prove the files on disk came from the build
python vitrine.py serve    # http://localhost:8000
```

Sonra `http://localhost:8000` adresini açın. Windows'ta `vitrine/` ve `examples/cartesian/` içeriğini yeni bir klasöre kopyalayıp son iki komutu çalıştırın.

**Gereken:** Python 3 ve bir C++17 derleyicisi (`g++`, `clang++` veya MSVC; seçmek için `CXX`). Kütüphane yok, indirme yok, ağ yok. `python vitrine.py verify` ayrıca Playwright ve Chromium tabanlı bir tarayıcı ister.

> **Süre.** Sandalye örneği bir dizüstünde yaklaşık iki saniyede kurulur ve 72.288 üçgenden altı görünümlü bir katalog işler. Bir tariften ilk tam vitrin, ajanda saniyeler değil onlarca dakika sürer: çoğu derleme değil, tasarım kararlarıdır.

<a name="package"></a>
## 🧩 6. Paketin içinde ne var

| Yol | Görev |
| --- | --- |
| [`vitrine/SKILL.md`](vitrine/SKILL.md) | Becerinin kendisi: tetikleyiciler, kurallar, iş akışı, kalite kapıları |
| [`vitrine/README.md`](vitrine/README.md) | Motor rehberi: yamalar, görünümler, derleme ve denetim komutları |
| [`vitrine/AGENTS.md`](vitrine/AGENTS.md) · [`CLAUDE.md`](vitrine/CLAUDE.md) · [`GEMINI.md`](vitrine/GEMINI.md) | Her ajan için bağdaştırıcılar, hepsi `SKILL.md` dosyasını gösterir |
| [`vitrine/engine/`](vitrine/engine/) | `vitrine.hpp`, `render.cpp`, `viewer.js` |
| [`vitrine/build.py`](vitrine/build.py) · [`audit.py`](vitrine/audit.py) · [`verify.py`](vitrine/verify.py) | Derleme, varlık denetimi, tarayıcı kontrolü |
| [`vitrine/references/studio-finish.md`](vitrine/references/studio-finish.md) | Işık, malzeme ve kaplama kontrol listesi |
| [`vitrine/.agents/skills/`](vitrine/.agents/skills/) · [`vitrine/.claude/skills/`](vitrine/.claude/skills/) | Codex ve Claude Code için hazır kopyalar |

<a name="wire"></a>
## 🔌 7. Kendi ürününüzü bağlayın

Bir ürün tek bir fonksiyondur. Başlığı ekleyin, yüzeyleri anlatın, derleyin.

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

Görünümler kod değil, veridir:

```json
{
  "hero": {"size": [1200, 1200], "distance": 4.3, "yaw": 0.38, "pitch": 0.10, "samples": 2},
  "verdigris": {"size": [720, 720], "distance": 4.4, "yaw": 0.30,
                "colors": {"body": "#3E7F6E", "lid": "#3E7F6E"}}
}
```

Sayfa sizin: görüntüleyici yalnızca çizer.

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
## 🧪 8. Yayından önce denetleyin

| Komut | Neyi reddeder |
| --- | --- |
| `vitrine build` | Eksik kaynağı, geçersiz yamayı, bozuk normali, boş ağı |
| `vitrine audit` | Eskimiş ya da eksik görseli, boş görseli, derlemenin hiç üretmediği görseli, gömülü görseli, bütçeyi aşan dosyayı |
| `vitrine verify` | İlk görünüm alanında olmayan tuvali, C++ sahnesiyle uyuşmayan çizim çağrılarını, nesneyi hareket ettirmeyen sürüklemeyi, bozuk kaplama değişimini, eksik yedeği |

`journey.json` bir ziyaretçinin yolunu anlatır; denetim onu izler ve yol boyunca her görselin derlemeden geldiğini kanıtlar.

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

> **Bir denetim düşerse derleme bitmemiştir.** Kaynağı düzeltin, denetimi değil. Yeşil olsun diye denetim silmek, becerinin kesin olarak yasakladığı tek şeydir.

<a name="notes"></a>
## ⚠️ 9. Başlamadan önce

- Token kullanımı gerçektir: tam bir vitrin, ajanla uzun bir konuşmadır.
- Ajanın yazdığını çalıştırmadan önce okuyun. `build.py` makinenizde C++ derler ve çalıştırır.
- Örnek mağaza bir gösterimdir: fiyatlar, sepet ve ödeme örnektir.
- Canlı görünüm WebGL 2 ister. Olmadığında sayfa işlenmiş PNG'ye düşer; işleme bu yüzden asla isteğe bağlı değildir.
- Yazılım işleme (başsız tarayıcı, sanal makine) ölçüm gereği yavaştır: kare süresi raporu o makinenin ne yaptığını söyler, dizüstünüzün ne kadar hızlı olacağını değil.

<a name="languages"></a>
## 🌍 10. Her dilde çalışır

Beceriyi her dilde, lehçeler ve karışık teknik argo dahil tarif edebilirsiniz. Ajan sizin dilinizde yanıtlar; her dosyayı, tanımlayıcıyı, yorumu ve belgeyi İngilizce yazar ve yerel terimleri birebir değil, doğru ürün kararına çevirir. Bu README on üç dilde çıkar; ikisi çelişirse İngilizce baskı geçerlidir.

<a name="files"></a>
## 📁 11. Depo içeriği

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
## 🧾 12. Emeği geçenler ve haklar

- Bu proje, **Python Arabic** tarafından yazılan **Saql** becerisinin bir çatalıdır — [github.com/Pythonation/saql-3d-stores](https://github.com/Pythonation/saql-3d-stores) — ve MIT lisansını [`LICENSE`](LICENSE) dosyasında değiştirmeden korur.
- Özgün yazarın [3d.pythonation.com](https://3d.pythonation.com) adresinde yayımladığı beş demo mağaza onun işidir. Görselleri ve bağlantıları ona atıflı kalır ve burada değiştirilmez.
- [`assets/`](assets/) içindeki şemalar ve işaretler bu depo tarafından üretilen düz SVG dosyalarıdır. Afiş ve ürün ekran görüntüleri [`examples/`](examples/) içindeki ürünlerin `vitrine/engine/render.cpp` ile üretilmiş işlemeleridir.
- **MIT Lisansı** ile yayımlanmıştır. Bkz. [`LICENSE`](LICENSE).

---

**Hepsinin üstünde tek kural:** bir görsel kaynaktan başka bir açıyla yeniden işlenemiyorsa, o mağazada yeri yoktur.
