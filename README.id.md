<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: toko 3D interaktif yang dibangun murni dari kode" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md"><b>Bahasa Indonesia</b></a>
</sub></p>

# Vitrine: toko 3D interaktif, dibangun dari kode

Vitrine adalah skill untuk agen koding. Anda lampirkan, jelaskan toko dalam satu baris, lalu ia menulis produk sebagai geometri C++, merender gambarnya dengan mesin sendiri, dan memberi halaman tempat produk berputar, terbuka, dan berganti warna di WebGL 2.

## Isi

1. [Apa itu Vitrine](#what)
2. [Demo langsung](#demos)
3. [Instalasi](#install)
4. [Cara pakai](#use)
5. [Apa yang dibangun](#builds)
6. [Cara build bekerja](#how)
7. [Struktur proyek](#layout)
8. [Periksa hasilnya](#check)
9. [Bahasa](#languages)
10. [Lisensi](#license)

<a name="what"></a>
## 1. 1. Apa itu Vitrine

- **Geometri, bukan gambar.** Produknya adalah fungsi C++: titik, segitiga, material, cahaya. Build mengompilasinya dan merender gambarnya sendiri.
- **Satu perintah.** `python build.py` mengompilasi scene, merender setiap gambar yang dibutuhkan halaman, dan menulis JavaScript yang dijalankan browser.
- **Interaktif sejak awal.** Geometri yang sama digambar langsung di WebGL 2: seret untuk memutar, klik untuk membuka, ganti warna atau rasa.
- **Deterministik.** Sumber yang sama memberi hash build dan gambar yang sama, setiap kali, di mesin mana pun.
- **Tanpa layanan luar.** Tanpa akun, tanpa kunci API, tanpa font atau pustaka yang diunduh dari internet.

<a name="demos"></a>
## 2. 2. Demo langsung

Tiga toko yang dibangun dengan skill ini, berjalan dari repositori ini di GitHub Pages:

| Demo | Yang bisa Anda lakukan | Tautan |
| --- | --- | --- |
| Gelato | Tiga scoop terbentuk di depan Anda: seret untuk memutar cup, ganti rasa, tambah scoop | [ahmedsalama101.github.io/vitrine/gelato](https://ahmedsalama101.github.io/vitrine/gelato/) |
| Portofolio | Indeks studio tempat tiap proyek adalah objek yang bisa diputar dan dibuka | [ahmedsalama101.github.io/vitrine/portfolio](https://ahmedsalama101.github.io/vitrine/portfolio/) |
| Konstruksi | Rangka sebelum finishing: tekan bangun dan lantai terpasang satu per satu | [ahmedsalama101.github.io/vitrine/construction](https://ahmedsalama101.github.io/vitrine/construction/) |

Ketiganya dalam satu halaman: [ahmedsalama101.github.io/vitrine](https://ahmedsalama101.github.io/vitrine/)

<a name="install"></a>
## 3. 3. Instalasi

Anda perlu Python 3.10 atau lebih baru, kompiler C++ (`g++`, `clang++`, atau MSVC), dan browser dengan WebGL 2. Tidak ada lagi.

```bash
git clone https://github.com/ahmedSalama101/vitrine.git
cd vitrine
```

Atau unduh `VITRINE-CPP-ONLY-NO-IMAGEGEN.zip` dari repositori ini lalu ekstrak. Zip berisi folder skill apa adanya.

<a name="use"></a>
## 4. 4. Cara pakai

Lampirkan folder `skill/`, atau zip-nya, ke agen koding Anda, lalu jelaskan toko dalam satu baris.

**Codex** — lampirkan folder di proyek baru, lalu tulis:

```
متجر أباجورة
```

**Claude Code** — taruh `skill/` di proyek dan tulis baris yang sama.

**OpenCode** — skill sama, baris sama, model gratis.

Agen membaca skill, menulis `product.cpp`, menjalankan build, dan memberi halaman yang bisa Anda buka.

<a name="builds"></a>
## 5. 5. Apa yang dibangun

| Berkas | Isinya |
| --- | --- |
| `product.cpp` | Produk sebagai geometri: satu fungsi yang mengisi scene dengan bagian, material, dan cahaya |
| `views.json` | Kamera untuk setiap gambar yang dibutuhkan halaman |
| `build.py` | Build: mengompilasi C++, merender gambar, menulis scene untuk browser |
| `engine/` | Renderer C++ dan viewer JavaScript |
| `generated/` | Gambar, scene, dan laporan build yang ditulis build |

<a name="how"></a>
## 6. 6. Cara build bekerja

<p align="center"><img src="images/how_it_works.jpg" alt="Bagaimana halaman Vitrine dibangun" width="100%"></p>

1. **Prompt.** Anda menulis toko dalam satu baris, skill membaca folder dan memilih tata letak.
2. **`product.cpp`.** Produk ditulis sebagai geometri: lampu, cup, rangka, dari titik dan segitiga.
3. **`python build.py`.** Build mengompilasi C++, merender setiap gambar di halaman, dan menulis berkas scene.
4. **`viewer.js`.** Browser menggambar geometri yang sama di WebGL 2: seret untuk memutar, klik untuk membuka, pilih warna.

<a name="layout"></a>
## 7. 7. Struktur proyek

```
vitrine/
├─ skill/            skill yang Anda lampirkan ke agen
│  ├─ SKILL.md       alur yang diikuti agen
│  ├─ build.py       build
│  ├─ engine/        renderer dan viewer
│  ├─ references/    catatan art direction dan penilaian
│  └─ agents/        adaptor Codex, Claude Code, dan OpenCode
├─ example/          proyek terkecil: satu lampu, tiga gambar
├─ images/           gambar untuk README ini
└─ VITRINE-CPP-ONLY-NO-IMAGEGEN.zip   skill, siap dilampirkan
```

<a name="check"></a>
## 8. 8. Periksa hasilnya

```bash
cd example
python ../skill/build.py     # membangun scene dan gambar
python ../skill/audit.py     # memeriksa tiap gambar yang diminta halaman ada dan cocok dengan build
python ../skill/verify.py    # membuka halaman di browser dan memeriksa scene tergambar
```

`build.py` mencetak laporan build: hash, bagian, jumlah vertex dan segitiga, serta ukuran dan hash tiap gambar yang ditulis.

<a name="languages"></a>
## 9. 9. Bahasa

README ini ada dalam 14 bahasa: العربية, English, 简体中文, Español, Français, Deutsch, Português, Italiano, Русский, Türkçe, 日本語, 한국어, हिन्दी, Bahasa Indonesia. Bilah di atas tiap berkas untuk berpindah, dan semua versi memuat bagian yang sama.

Skill-nya menjawab dalam bahasa yang Anda pakai. Perintah, nama berkas, dan kode tetap seperti adanya.

<a name="license"></a>
## 10. 10. Lisensi

MIT. Lihat [LICENSE](LICENSE).
