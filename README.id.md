<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: toko 3D interaktif yang dibangun murni dari kode" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md"><b>Bahasa Indonesia</b></a>
</sub></p>

# 🧊 Saql: toko 3D interaktif… dari kode saja

**📺 Episode di YouTube: [tonton di kanal Python Arabic](https://youtu.be/JKZITJka0wk)**

Pernah melihat toko yang produknya terbuka di depan Anda, berputar dengan mouse, dan berubah warna dengan satu klik? Tidak ada satu pun bagian halaman itu yang digambar oleh generator gambar atau video. Setiap model ditulis dengan <bdi>C++</bdi>, lalu browser menampilkannya hidup lewat WebGL 2.

Repositori ini adalah yang kami janjikan di episode:

- Paket skill "Saql" persis seperti yang kami lampirkan ke Codex di episode: [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip).
- Berkas yang sama, terbuka di folder [`skill/`](skill/) supaya Anda baca sebelum memakainya.
- Contoh kecil siap dicoba di komputer Anda: lampu dari tiga permukaan di folder [`example/`](example/).
- Tautan kelima toko dari episode untuk Anda coba sendiri.

## 📑 Daftar isi

1. [Coba tokonya sendiri](#stores)
2. [Apa itu "Saql"?](#what)
3. [Mulai di Codex seperti di episode](#codex)
4. [Terbitkan toko Anda di Hostinger lewat Hostinger Connector](#hostinger)
5. [Skill yang sama dengan agen gratis: OpenCode](#opencode)
6. [Coba contoh kecilnya di komputer Anda](#example)
7. [Sebelum mulai](#notes)
8. [Isi repositori](#files)
9. [Hak](#rights)
10. [Dukung karya ini](#support)

<a name="stores"></a>
## 🛍️ 1. Coba tokonya sendiri

<p align="center"><img src="images/stores.jpg" alt="Kelima toko" width="100%"></p>

| Toko | Apa yang Anda coba | Tautan |
| --- | --- | --- |
| Luqayma | Permennya terbuka dan isiannya memanjang; seret untuk memutar dan ganti rasa | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | Sepatu terurai jadi bagian-bagiannya, dan Anda menyesuaikan satu sepatu saja | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | Ganti warna speaker dan perhatikan pantulan serta bayangannya | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | Pengalaman suara yang dihasilkan dari kode: nyalakan dan matikan isolasinya | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | Pilih rasa, kocok botolnya sampai dua lapisan bercampur, lalu klik dan keduanya terpisah | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

Semua toko dalam satu halaman: [3d.pythonation.com](https://3d.pythonation.com)

Dan toko yang dibangun Codex di depan Anda dalam episode lalu diterbitkan lewat Hostinger: [abajoura.pythonation.com](https://abajoura.pythonation.com)

> Ini toko demo: harga dan keranjang hanya untuk tampilan, dan tidak ada pembayaran sungguhan. Suara "Mawj One" adalah simulasi, bukan uji nyata isolasi speaker.

<a name="what"></a>
## 🧠 2. Apa itu "Saql"?

Skill adalah berkas instruksi dan mesin kecil yang dibaca agen coding (Codex, Claude Code, atau OpenCode) sebelum mulai. Aturan pertamanya sederhana: **tidak ada generator gambar di tahap mana pun.** Setiap gambar dan setiap model di halaman keluar dari kode <bdi>C++</bdi>.

<p align="center"><img src="images/how_it_works.jpg" alt="Bagaimana halaman dibangun" width="100%"></p>

1. Agen menulis `product.cpp` dan menjelaskan produk di sana sebagai permukaan matematis: bentuk tiap bagian, material dan warnanya, dan sumbu geraknya.
2. Agen menjalankan `python build.py`, yang mengompilasi dan menjalankan kode, memeriksa mesh, lalu merender gambar diam dengan renderer <bdi>C++</bdi> di `engine/render.cpp`.
3. Hasilnya berkas model `generated/scene.js` dan gambar PNG untuk halaman serta pilihan warna.
4. `engine/viewer.js` menampilkan model yang sama secara hidup di browser lewat WebGL 2: putar, buka, ganti warna.
5. `audit.py` membuktikan setiap gambar di situs berasal dari build, dan `verify.py` membuka halaman pada lebar desktop dan ponsel lalu menjalani perjalanan sampai ke keranjang.

<a name="codex"></a>
## 🚀 3. Mulai di Codex seperti di episode

<p align="center"><img src="images/codex.jpg" alt="Melampirkan skill di Codex dan meminta toko lampu" width="70%"></p>

1. Unduh [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip) dari repositori ini.
2. Buka proyek kosong baru di [Codex](https://openai.com/codex/).
3. Lampirkan berkasnya dan tulis permintaan Anda, walau hanya dua kata: "toko lampu".
4. Tunggu build selesai, lalu buka pratinjau lokal dan coba tokonya.

Ada cara kedua: salin isi folder [`skill/`](skill/) ke akar proyek Anda. Di dalamnya ada `AGENTS.md` untuk Codex, `CLAUDE.md` untuk Claude Code, dan `GEMINI.md`, semuanya menunjuk ke `SKILL.md`. Ada juga salinan skill siap pakai di `.agents/skills/saql` dan `.claude/skills/saql`.

**Yang Anda butuhkan di komputer:** Python 3 dan kompiler <bdi>C++17</bdi> seperti g++, clang++ atau MSVC. Untuk menunjuk kompiler tertentu, setel variabel `CXX`. Tanpa pustaka eksternal dan tanpa unduhan. Hanya pemeriksaan otomatis di `verify.py` yang memerlukan Playwright.

**Waktu:** di episode Codex bekerja sekitar setengah jam sampai versi lengkap pertama keluar, jadi jangan terburu-buru.

<a name="hostinger"></a>
## 🔌 4. Terbitkan toko Anda di Hostinger lewat Hostinger Connector

**🎁 Kampanye Tahun Baru Hostinger: [hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT), dan pakai kode `PYTHONARABIC10` untuk diskon tambahan.**

<p align="center"><img src="images/connector.jpg" alt="Perintah penghubung dari panel Hostinger" width="100%"></p>

1. Dari dasbor hPanel buka **Dev tools**, lalu **API**, lalu **Connect your tools**.
2. Pilih agen Anda (di episode kami memilih Codex), lalu **Manual setup**, dan salin perintah penghubungnya. Inilah perintah yang ditampilkan kepada kami:

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. Jalankan perintahnya (di episode kami menempelkannya langsung di percakapan Codex), lalu setujui masuk dari halaman Hostinger di browser. Anda tidak perlu menyalin kunci API apa pun.
4. Pastikan koneksinya bekerja: minta Codex "tampilkan domain di akun saya".
5. Minta penerbitan: "terbitkan toko lampu di subdomain domain saya".
6. Untuk mengubah nanti: minta perubahannya ke Codex dan tinjau, lalu suruh "dorong pembaruannya ke situs".

<p align="center"><img src="images/before_after.jpg" alt="Sebelum dan sesudah pembaruan" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. Skill yang sama dengan agen gratis: OpenCode

<p align="center"><img src="images/opencode.jpg" alt="Dar Al-Bariwat dari OpenCode" width="100%"></p>

Di akhir episode kami berikan paket yang sama ke [OpenCode](https://opencode.ai) dengan model gratis (DeepSeek V4.1 Flash dari daftar OpenCode Free), dan ia membangun toko baru sepenuhnya: "Dar Al-Bariwat". Caranya sama: lampirkan berkasnya dan tulis permintaan Anda.

> ⚠️ **Peringatan:** skill ini bisa memakai token dalam jumlah besar, dan bisa menghabiskan kuota gratis harian.

<a name="example"></a>
## 🧪 6. Coba contoh kecilnya di komputer Anda

<p align="center"><img src="images/example_lamp.jpg" alt="Contoh lampu" width="100%"></p>

Di folder [`example/`](example/) ada lampu dari tiga permukaan (kap, tiang, dan alas), plus halaman dengan penampil hidup: seret untuk memutar, pilih warna kap, lalu buka. Satukan berkas skill dan contohnya dalam satu folder, lalu build dan jalankan:

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

Lalu buka `http://localhost:8000` di browser. Di Windows, salin isi `skill` dan berkas `example` ke folder baru dengan cara Anda sendiri, lalu jalankan dua perintah terakhir.

Kami menguji contoh ini di Linux dengan g++ dan Python 3: build menghasilkan `generated/hero.png` dan dua gambar untuk dua warna, dan halamannya berjalan di WebGL 2.

<a name="notes"></a>
## ⚠️ 7. Sebelum mulai

- Pemakaian token besar, terutama dengan model gratis.
- Build bisa lama, dan tinjau apa yang ditulis agen sebelum menjalankannya di komputer Anda.
- Toko di sini adalah demo: harga dan keranjang hanya untuk tampilan, dan tidak ada pembayaran sungguhan.
- Tampilan hidup butuh browser yang mendukung WebGL 2. Bila tidak ada, gambar hasil render tetap di tempatnya.

<a name="files"></a>
## 📁 8. Isi repositori

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   paket persis seperti yang kami lampirkan di episode
├── skill/                          paket yang sama, terbuka untuk dibaca
│   ├── SKILL.md                    instruksi skill
│   ├── README.md                   panduan mesin dan verifikasi
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        build dan render
│   ├── audit.py · verify.py        pemeriksaan aset dan halaman
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        salinan untuk Codex
│   └── .claude/skills/saql/        salinan untuk Claude Code
├── example/                        contoh lampu
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. Hak

- Episode ini disponsori Hostinger (kemitraan berbayar).
- Codex adalah alat dari OpenAI, dan OpenCode proyek sumber terbuka; masing-masing punya ketentuannya sendiri.
- Berkas di repositori ini berlisensi MIT (lihat [`LICENSE`](LICENSE)).

<a name="support"></a>
## 🤝 10. Dukung karya ini

- Beri ⭐ pada repositori jika bermanfaat, dan buka Issue jika menemukan kesalahan atau punya perbaikan.
- Dukung kanalnya di [Patreon](https://www.patreon.com/pythonation) atau [PayPal](https://www.paypal.me/pythonation).
- Ikuti kami: [YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

Toko apa yang akan Anda bangun pertama? Tulis di komentar episode.
