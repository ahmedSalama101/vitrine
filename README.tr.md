<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: yalnızca koddan yapılmış etkileşimli 3D mağazalar" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md"><b>Türkçe</b></a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# Vitrine: koddan yapılan etkileşimli 3D mağazalar

Vitrine, kod ajanları için bir beceridir. Eklersiniz, mağazayı tek satırda anlatırsınız; ürünü C++ geometrisi olarak yazar, görselleri kendi motoruyla üretir ve ürünün WebGL 2 içinde döndüğü, açıldığı ve renk değiştirdiği bir sayfa verir.

## İçindekiler

1. [Vitrine nedir](#what)
2. [Kurulum](#install)
3. [Nasıl kullanılır](#use)
4. [Neyi inşa eder](#builds)
5. [Derleme nasıl çalışır](#how)
6. [Proje yapısı](#layout)
7. [Sonucu denetle](#check)
8. [Diller](#languages)
9. [Lisans](#license)

<a name="what"></a>
## 1. 1. Vitrine nedir

- **Görsel değil, geometri.** Ürün bir C++ fonksiyonudur: noktalar, üçgenler, malzemeler, ışıklar. Derleme onu derler ve görselleri kendisi üretir.
- **Tek komut.** `python build.py` sahneyi derler, sayfanın istediği her görseli üretir ve tarayıcıda çalışan JavaScript'i yazar.
- **Baştan etkileşimli.** Aynı geometri WebGL 2 içinde canlı çizilir: sürükleyip döndürün, tıklayıp açın, renk veya aroma değiştirin.
- **Belirlenimci.** Aynı kaynak her makinede aynı derleme özetini ve aynı görselleri verir.
- **Dış servis yok.** Hesap yok, API anahtarı yok, internetten indirilen yazı tipi veya kitaplık yok.

<a name="install"></a>
## 2. 3. Kurulum

Python 3.10 veya üstü, bir C++ derleyicisi (`g++`, `clang++` veya MSVC) ve WebGL 2 destekleyen bir tarayıcı gerekiyor. Başka bir şey gerekmiyor.

```bash
git clone https://github.com/ahmedSalama101/vitrine.git
cd vitrine
```

Ya da bu depodan `VITRINE-CPP-ONLY-NO-IMAGEGEN.zip` dosyasını indirip açın. Arşivde beceri klasörü olduğu gibi durur.

<a name="use"></a>
## 3. 4. Nasıl kullanılır

`skill/` klasörünü ya da arşivi kod ajanınıza ekleyin, sonra mağazayı tek satırda anlatın.

**Codex** — klasörü yeni bir projede ekleyin, sonra yazın:

```
متجر أباجورة
```

**Claude Code** — `skill/` klasörünü projeye koyun ve aynı satırı yazın.

**OpenCode** — aynı beceri, aynı satır, ücretsiz model.

Ajan beceriyi okur, `product.cpp` yazar, derlemeyi çalıştırır ve size açabileceğiniz bir sayfa verir.

<a name="builds"></a>
## 4. 5. Neyi inşa eder

| Dosya | Nedir |
| --- | --- |
| `product.cpp` | Ürün geometri olarak: sahneyi parçalar, malzemeler ve ışıklarla dolduran tek fonksiyon |
| `views.json` | Sayfanın istediği her görselin kamerası |
| `build.py` | Derleme: C++ derlenir, görseller üretilir, tarayıcı için sahne yazılır |
| `engine/` | C++ ile render motoru ve JavaScript ile görüntüleyici |
| `generated/` | Derlemenin yazdığı görseller, sahne ve derleme raporu |

<a name="how"></a>
## 5. 6. Derleme nasıl çalışır

<p align="center"><img src="images/how_it_works.jpg" alt="Bir Vitrine sayfası nasıl kurulur" width="100%"></p>

1. **İstem.** Mağazayı tek satırda yazarsınız, beceri klasörü okur ve yerleşimi seçer.
2. **`product.cpp`.** Ürün geometri olarak yazılır: bir lamba, bir bardak, bir karkas; noktalardan ve üçgenlerden.
3. **`python build.py`.** Derleme C++ derler, sayfadaki her görseli üretir ve sahne dosyasını yazar.
4. **`viewer.js`.** Tarayıcı aynı geometriyi WebGL 2 içinde çizer: sürükleyip döndürün, tıklayıp açın, renk seçin.

<a name="layout"></a>
## 6. 7. Proje yapısı

```
vitrine/
├─ skill/            ajanınıza eklediğiniz beceri
│  ├─ SKILL.md       ajanın izlediği akış
│  ├─ build.py       derleme
│  ├─ engine/        motor ve görüntüleyici
│  ├─ references/    sanat yönetimi ve puanlama notları
│  └─ agents/        Codex, Claude Code ve OpenCode bağlayıcıları
├─ example/          en küçük proje: bir lamba, üç görsel
├─ images/           bu README'nin görselleri
└─ VITRINE-CPP-ONLY-NO-IMAGEGEN.zip   beceri, eklemeye hazır
```

<a name="check"></a>
## 7. 8. Sonucu denetle

```bash
cd example
python ../skill/build.py     # sahneyi ve görselleri üretir
python ../skill/audit.py     # sayfanın istediği her görselin var olduğunu ve derlemeyle eşleştiğini denetler
python ../skill/verify.py    # sayfayı tarayıcıda açar ve sahnenin çizildiğini denetler
```

`build.py` bir derleme raporu basar: özet, parçalar, köşe ve üçgen sayısı, yazdığı her görselin boyutu ve özeti.

<a name="languages"></a>
## 8. 9. Diller

Bu README 14 dilde var: العربية, English, 简体中文, Español, Français, Deutsch, Português, Italiano, Русский, Türkçe, 日本語, 한국어, हिन्दी, Bahasa Indonesia. Her dosyanın başındaki şerit diller arasında geçiş yapar ve tüm sürümler aynı bölümleri kapsar.

Beceri, ona hangi dilde yazarsanız o dilde yanıt verir. Komutlar, dosya adları ve kod olduğu gibi kalır.

<a name="license"></a>
## 9. 10. Lisans

MIT. [LICENSE](LICENSE) dosyasına bakın.
