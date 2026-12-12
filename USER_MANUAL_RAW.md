# USER_MANUAL_RAW — PARETOPATH

Dokumen ini disusun berdasarkan kode aktual di direktori proyek, bukan dari
asumsi. Dokumen ini adalah **raw/draft** untuk dipakai saat menyusun Buku Panduan
Pengguna final; verifikasi ulang bila fitur atau antarmuka berubah.

> **Catatan penting tentang bentuk proyek:** proyek ini adalah aplikasi **CLI C++
> + web statis interaktif**, bukan aplikasi web berbasis PHP/Node dengan database,
> login, atau role. Tidak ada `package.json`, `composer.json`, `.env.example`,
> `routes/`, controller, migration, atau seeder. Karena itu, bagian ini memakai
> struktur yang benar untuk proyek ini: mode interaktif CLI, mode baris perintah,
> satu halaman web SPA, dan satu endpoint HTTP.

---

## 1. Identitas & Ringkasan Aplikasi

### 1.1 Nama dan identitas

| Item | Keterangan |
|:-----|:-----------|
| Nama tampilan | **PARETOPATH** |
| Subjudul | Pareto Dijkstra · Grid 100×100 |
| Nama proyek CMake | `ParetoDijkstra` version `1.0` |
| Nama executable | `pareto-dijkstra` |
| Alias executable | `paretopath` (simbol symlink ke `pareto-dijkstra` di root) |
| Repositori | `NaufalAjaSih/Pareto-Dijkstra` |
| Versi kanonik JSON hasil | `1` (`"version": 1`) |
| Bahasa dokumentasi | Indonesia |
| Lisensi | Proprietary — All Rights Reserved; lihat `LICENSE`. Komponen pihak ketiga diatur oleh `THIRD_PARTY_NOTICES.md` |

### 1.2 Deskripsi tujuan

PARETOPATH mencari dan menyajikan **himpunan rute Pareto-optimal** pada peta
grid perkotaan. Alih-alih memilih satu rute terbaik dengan satu bobot, algoritma
menjaga semua rute yang tidak didominasi rute lain berdasarkan empat kriteria:

1. **Jarak** dalam kilometer (`km`).
2. **Waktu** dalam menit (`mnt`).
3. **Energi** dalam miliwatt-hour (`Wh`).
4. **Biaya** dalam Rupiah (`Rp`).

Setiap kotak peta punya bobot untuk empat kriteria tersebut. Rute adalah urutan
kotak yang dapat dilewati dari titik awal ke titik tujuan. Himpunan akhir hanya
berisi rute yang saling menguntungkan di antara kriteria: tidak ada rute yang
lebih baik atau sama di semua kriteria dan lebih baik di minimal satu kriteria.

Aplikasi memiliki dua cara utama menggunakan mesin yang sama:

- **CLI** untuk mencari rute, menampilkan tabel, membandingkan Dijkstra biasa,
  menulis JSON, menjalankan benchmark, dan menjalankan self-test.
- **Web** untuk memvisualisasikan peta, memilih titik awal/tujuan, melihat rute
  dan perbandingan secara interaktif, memuat `result.json` dari CLI, serta
  menghitung otomatis melalui server lokal.

### 1.3 Arsitektur singkat

```text
┌───────────────────────── Browser ─────────────────────────┐
│ HTML + CSS + vanilla JS                                   │
│ Canvas 2D: peta 100×100, lapisan, rute, pin, tooltip       │
│ Panel Rute / Lapisan / Legenda; validasi result.json       │
└──────────────────────────┬───────────────────────────────┘
                           │ GET /api/calculate?map=&start=&goal=
┌──────────────────────────▼───────────────────────────────┐
│ tools/serve_web.py (Python standard library)              │
│ - sajikan file statis folder web/                         │
│ - validasi query, allowlist peta, batas waktu             │
│ - jalankan binary C++ sebagai proses anak (tanpa shell)   │
└──────────────────────────┬───────────────────────────────┘
                           │ argv: --map --start --goal --json
┌──────────────────────────▼───────────────────────────────┐
│ pareto-dijkstra (C++17)                                   │
│ loadMap → buildGraph → paretoDijkstra → buildResultJson   │
│ (opsional: dijkstraSingle untuk perbandingan)             │
└──────────────────────────────────────────────────────────┘
```

Komponen:

1. **Mesin C++** (`src/`): pembaca peta, graf grid, pencarian Pareto, Dijkstra
   per kriteria, ekspor JSON, tabel perbandingan, benchmark, dan self-test.
2. **Server Python** (`tools/serve_web.py`): hanya menjawab permintaan statis dan
   meneruskan penghitungan ke binary C++. Server tidak menghitung rute sendiri.
3. **Web** (`web/`): satu halaman SPA. Peta dibuat oleh generator desain JavaScript
   dengan seed tetap, lalu dapat dimuat dari `maps/map_01.txt`. Rute diambil dari
   `result.json` (atau respons API), bukan dari data dummy.
4. **Peta data** (`maps/`): file teks `.txt` berisi header ukuran dan grid karakter.
5. **Alat dan test** (`tools/`, `tests/`): verifikasi server, peta uji, benchmark,
   dan CTest.

Alur data web utama:

```text
pilih Set Start/Goal → klik sel → GET /api/calculate
        → C++ mengembalikan JSON (ok/no_route/truncated)
        → web memvalidasi bentuk JSON
        → web menampilkan rute, perbandingan, statistik, dan sorotan jalur
```

Alternatif tanpa API: jalankan CLI dengan `--json` atau `--out`, lalu pilih file
hasil tersebut di web. Web tidak menyimpan hasil secara permanen.

### 1.4 Fungsi utama

- Membaca peta grid teks dengan 7 tipe kotak resmi.
- Membangun graf 4 arah (atas/bawah/kiri/kanan, tanpa diagonal).
- Menjalankan Pareto-Dijkstra dan memangkas label yang didominasi.
- Menjalankan Dijkstra biasa untuk masing-masing kriteria sebagai pembanding.
- Menampilkan detail setiap rute, julukan, jumlah langkah, dan empat biaya.
- Menandai rute yang hanya ditemukan Pareto (`paretoOnlyCount`).
- Menulis JSON hasil yang valid dan dapat dimuat ulang.
- Menampilkan peta 100×100 dengan lapisan, kemacetan statis, marka, zebra,
  rambu, lampu, grid, dan overlay warna jenis kotak.
- Memilih titik awal/tujuan di peta, menandainya dengan pin hijau/merah, dan
  menampilkan tooltip koordinat.
- Menyorot rute aktif dengan warna biru dan menampilkan bar trade-off waktu/biaya.
- Memuat dan memvalidasi `result.json`, termasuk peringatan bila peta berbeda.
- Menjalankan benchmark 20×20, 50×50, dan 100×100.
- Menjalankan self-test Fase 4 dan seluruh test CTest.

### 1.5 Yang tidak ada pada aplikasi ini

- Tidak ada database, tabel pengguna, sesi, login, logout, atau laman admin.
- Tidak ada role/peran, hak akses, atau sistem otorisasi.
- Tidak ada pembayaran, gateway payment, MQTT, halaman dashboard real-time,
  notifikasi push, atau integrasi perangkat keras.
- Tidak ada pelacakan lokasi hidup, GPS, atau permintaan rute dari perjalanan
  nyata. Kemacetan pada peta demo adalah data statis hasil generator.
- Tidak ada sinkronisasi antar perangkat atau penyimpanan akun.
- Tidak ada fitur edit peta dari web; peta dibaca dari file/generator.

### 1.6 Lisensi dan ketentuan penggunaan

Proyek ini **proprietary dan tutup** (All Rights Reserved), bukan lisensi
terbuka. Hak cipta atas perangkat lunak dan dokumentasi dipegang oleh
**Kelompok 5 TRSE 2026 OFF C**, dengan hak cipta tahun **2026**, sebagaimana
tercantum dalam `LICENSE`.

Perlindungan mencakup kode sumber orisinal, kompilasi struktur data, desain
antarmuka, dan dokumentasi buku panduan pengguna. Tanpa izin tertulis dari
Pemegang Hak Cipta, dilarang menyalin, memodifikasi, mendistribusikan,
menerbitkan ulang, atau menggunakan sebagian/seluruh isi untuk tujuan komersial
maupun non-komersial.

Ada pengecualian terbatas: izin khusus diberikan kepada dosen penguji, tim
penilai akademik, dan pemeriksa pendaftaran Hak Cipta (DJKI) semata-mata untuk
pengujian, evaluasi, dan verifikasi program. Pengecualian ini tidak mencakup
penggunaan komersial, redistribusi, penggunaan umum, atau penggunaan di luar
tujuan tersebut.

Perangkat lunak dan dokumentasi disediakan **apa adanya (AS IS)** tanpa jaminan
apa pun. Pemegang Hak Cipta tidak bertanggung jawab atas kerusakan, kehilangan
data, atau kerugian lain yang timbul dari penggunaan. Komponen pihak ketiga
(terutama nlohmann/json, Tailwind CSS, dan font Outfit) tunduk pada lisensi
masing-masing; lihat `THIRD_PARTY_NOTICES.md`. Licensi proyek tidak mengubah
lisensi pihak ketiga.

Licensi ini diatur oleh hukum Republik Indonesia. Untuk izin atau pertanyaan
lisensi, hubungi Pemegang Hak Cipta melalui kanal komunikasi resmi yang
ditunjuk. File ini adalah ringkasan bagi pengguna; teks mengikat ada di
`LICENSE`.

---

## 2. Tech Stack & System Requirements

### 2.1 Tech Stack

| Lapisan | Teknologi | Versi/keterangan | Peran |
|:--------|:----------|:------------------|:------|
| Mesin inti | C++17 | standar C++17 | algoritma graf, Pareto, Dijkstra, JSON |
| Build | CMake | minimal 3.15 (diuji 4.5.1) | konfigurasi, build, CTest |
| Kompiler | GCC/Clang | MSYS2 g++ 16.1.0, Apple clang 17.0.0 diuji | kompilasi |
| Server | Python 3 | standard library saja (diuji 3.13.7) | statis + API bridge |
| Web | HTML5, CSS3, JavaScript vanilla | modern browser dengan Canvas 2D | antarmuka peta dan panel |
| Grafis | Canvas 2D API | di browser | menggambar peta, lapisan, rute, pin |
| Styling | Tailwind CSS browser CDN | v4 via jsDelivr | utility class UI |
| Font | Google Fonts Outfit | CDN | tipografi |
| Format data | teks peta, JSON hasil, CSV benchmark | versi JSON 1 | input/output |
| Basis data | tidak ada | — | — |
| Layanan eksternal | tidak ada untuk runtime | — | — |

Tidak ada library pihak ketiga saat kompilasi C++. JSON hasil dibuat oleh
serializer internal (`src/json_export.cpp`), bukan library JSON. Server Python
hanya memakai `http.server`, `subprocess`, `json`, `pathlib`, dan modul standar
lainnya. Web tidak memakai framework frontend; JavaScript ditulis manual di
`web/app.js`.

### 2.2 Bahasa dan format data

**Peta teks (`maps/*.txt`)**

- Baris pertama: `<lebar> <tinggi>` (dua bilangan bulat positif), contoh
  `100 100`.
- Setelah itu tepat `tinggi` baris grid, masing-masing `lebar` karakter.
- Koordinat selalu **baris, kolom** (`row, col`), 0-based, dengan baris 0 di atas
  dan kolom 0 di kiri.
- Karakter resmi:

| Karakter | Nama | Jarak (km) | Waktu (mnt) | Energi (Wh) | Biaya (Rp) |
|:--------:|:-----|-----------:|------------:|------------:|-----------:|
| `#` | Rintangan | — | — | — | — |
| `.` | Jalan biasa | 1.0 | 1.5 | 110 | 800 |
| `T` | Jalan tol | 1.0 | 0.75 | 85 | 1500 |
| `A` | Jalan arteri | 1.0 | 1.0 | 95 | 1100 |
| `K` | Jalan kampung | 1.0 | 2.4 | 130 | 700 |
| `S` | Jalan tikus | 1.0 | 3.0 | 150 | 600 |
| `U` | Tanjakan | 1.0 | 2.0 | 180 | 1000 |

`#` tidak dapat dilewati. Karakter lain pada file peta (termasuk huruf kecil)
ditolak saat dimuat.

**JSON hasil (`result.json`)**

Struktur utama:

```json
{
  "version": 1,
  "status": "ok",
  "map": { "file": "maps/map_01.txt", "width": 100, "height": 100 },
  "start": { "row": 4, "col": 1 },
  "goal": { "row": 4, "col": 8 },
  "stats": {
    "labelsCreated": 40,
    "labelsPruned": 0,
    "timeMs": 0.146,
    "truncated": false
  },
  "routes": [
    {
      "index": 1,
      "nickname": "Terpendek, Tercepat",
      "total": { "distance": 7, "time": 10.5, "energy": 935, "cost": 7100 },
      "steps": 7,
      "path": [[4, 1], [4, 2], [4, 3]]
    }
  ],
  "singles": [
    {
      "criterion": "distance",
      "total": { "distance": 7, "time": 10.5, "energy": 935, "cost": 7100 },
      "matchesRoute": 1
    }
  ],
  "paretoOnlyCount": 0
}
```

Field penting:

- `status`: `ok`, `no_route`, atau `truncated`.
- `stats.truncated`: true bila pencarian berhenti di batas `MAX_LABELS` (4.000.000).
- `routes`: rute Pareto, urut stabil berdasarkan jarak, waktu, energi, biaya,
  lalu panjang jalur.
- `singles`: tepat empat hasil Dijkstra biasa (`distance`, `time`, `energy`,
  `cost`) bila ada rute; `matchesRoute` adalah nomor rute 1-based atau `null`.
- `paretoOnlyCount`: jumlah rute Pareto yang vektor biayanya tidak ada di
  `singles`.

**CSV benchmark**

Header: `peta,ukuran,start,goal,waktu_ms,label,rute_pareto,waktu_dijkstra_ms`.
Setiap baris berisi satu skenario dan rata-rata 5 pengulangan. Waktu Pareto hanya
mengukur `paretoDijkstra`; kolom Dijkstra adalah total empat kali Dijkstra biasa.

### 2.3 Kebutuhan sistem

**Untuk membangun**

| Kebutuhan | Minimum | Catatan |
|:----------|:--------|:--------|
| OS | Windows 10/11, macOS, atau Linux | CMake dan kompiler yang mendukung C++17 |
| CMake | 3.15 | diuji 4.5.1 |
| Kompiler C++17 | GCC/Clang/MSVC | MSYS2 g++ atau Visual Studio di Windows |
| Ruang disk | ±200–500 MB | termasuk `build/` dan binary |
| RAM | ±1 GB saat build | build 38 test; 100×100 tidak membutuhkan RISC/ GPU |

**Untuk menjalankan CLI**

- Binary `pareto-dijkstra` dan peta yang valid.
- Terminal. Tidak ada GUI, database, atau koneksi internet.
- Untuk peta 100×100, komputer biasa sudah cukup; build Debug akan lebih lambat
  daripada Release.

**Untuk menjalankan web**

| Kebutuhan | Rekomendasi / catatan |
|:----------|:----------------------|
| Browser | Chromium, Firefox, atau Safari versi yang cukup baru (Canvas 2D, Pointer Events, Clipboard API, optional chaining) |
| Resolusi | 1280×720 nyaman; ponsel 360×640 tetap berfungsi |
| Server lokal | `tools/serve_web.py` untuk auto-calculation; static server biasa hanya menampilkan halaman |
| Internet | diperlukan untuk CDN Tailwind dan font Google pada load pertama; aplikasi tetap dapat berjalan tanpa internet, tapi styling/font bisa terganggu |
| Penyimpanan | tidak ada akun; file peta/JSON dipilih lokal dan dibaca di browser |

Tidak ada spesifikasi hardware resmi. Tidak ada integrasi perangkat keras, GPU,
atau layar sentuh khusus. Sentuh didukung untuk zoom pinch dan klik, tetapi
navigasi peta utama adalah mouse/pointer.

**Catatan platform**

- Windows: gunakan `py -3` atau `python` bila `python3` tidak ada. Build Visual
  Studio memakai `--config Release`; binary biasanya
  `build/Release/pareto-dijkstra.exe`. Server mendeteksi `.exe` dan folder
  Release/Debug secara otomatis.
- macOS/Linux: perintah `python3` dan `cmake`/`make` umumnya sudah tersedia.
- Server default hanya membind `127.0.0.1` (`localhost`), sehingga tidak langsung
  terbuka ke jaringan.

---

## 3. Panduan Instalasi & Konfigurasi Awal

### 3.1 Prasyarat

1. Git (opsional bila mengunduh arsip).
2. CMake 3.15+ dan kompiler C++17.
3. Python 3 (untuk web/auto-calculation; diuji 3.13.7).
4. Browser modern (untuk web).
5. Peta dan file contoh sudah tersedia di repositori; tidak perlu instal data
   tambahan.

Tidak ada `.env`, variabel lingkungan wajib, migrasi database, atau seeder.

### 3.2 Mengklon proyek

```bash
git clone https://github.com/NaufalAjaSih/Pareto-Dijkstra.git
cd Pareto-Dijkstra
```

Bila tidak memakai Git, cukup ekstrak arsip dan masuk ke folder proyek.

### 3.3 Build binary C++

**macOS / Linux (build Debug default):**

```bash
cmake -S . -B build
cmake --build build -j
```

Setelah build selesai, CMake menyalin hasil ke root (nama target
`pareto-dijkstra`); lokasi pasti bergantung platform. Lokasi yang bisa dipakai:
`build/pareto-dijkstra` (macOS/Linux), root `pareto-dijkstra`, atau
`build/Release/pareto-dijkstra.exe` (Windows). Alias `./paretopath` menunjuk ke
`./pareto-dijkstra`.

**Windows MSYS2 / MinGW:**

```bash
cmake -S . -B build
cmake --build build -j
```

Binary umumnya `build/pareto-dijkstra.exe` atau salinan di root. Server otomatis
memilih `.exe` yang tersedia.

**Windows Visual Studio:**

```bash
cmake -S . -B build
cmake --build build --config Release
```

Binary hasil: `build/Release/pareto-dijkstra.exe`. Server mendeteksi path ini.

**Fallout kompiler langsung (jika CMake tidak dipakai):**

```bash
g++ -std=c++17 src/main.cpp src/graph.cpp src/generator.cpp src/cost.cpp \
  src/pareto.cpp src/dijkstra.cpp src/display.cpp src/json_export.cpp \
  src/compare.cpp src/cli.cpp src/bruteforce.cpp src/selftest.cpp \
  src/benchmark.cpp -Isrc -o pareto-dijkstra
```

Ganti `g++` dengan `clang++` bila diperlukan. Perintah CMake lebih direkomendasikan
karena juga menyusun target test.

### 3.4 Menjalankan server web

```bash
python3 tools/serve_web.py --port 8000 --binary ./build/pareto-dijkstra
```

Pada Windows bila `python3` tidak tersedia:

```powershell
py -3 tools\serve_web.py --port 8000
```

Bila binary terdeteksi otomatis, `--binary` boleh dihilangkan. Server memilih:

- akar `pareto-dijkstra` atau `pareto-dijkstra.exe`;
- `build/pareto-dijkstra` atau `build/Release/pareto-dijkstra.exe`;
- folder Debug/Release sesuai platform.

Bila binary belum ada, server berhenti dengan pesan untuk build dulu atau pakai
`--binary <path>`.

Parameter server:

| Parameter | Default | Fungsi |
|:----------|:--------|:-------|
| `--host` | `127.0.0.1` | hanya `127.0.0.1` atau `localhost` yang diterima |
| `--port` | `8000` | port umum; `0` memilih port bebas (nomor dicetak ke stderr) |
| `--binary` | auto | path binary C++ |
| `--timeout` | `10.0` | batas waktu proses C++ dalam detik; harus > 0 |

Server mencetak URL, binary, dan folder web ke stderr. Berhenti dengan `Ctrl+C`.

**Perintah statis saja:** `cd web && python3 -m http.server 8000` bisa menampilkan
halaman dan peta, tetapi **tidak** menjalankan `/api/calculate`. Auto-calculation
akan gagal. Gunakan `tools/serve_web.py` untuk fitur otomatis.

`web/maps` adalah symlink ke `../maps`, sehingga `/maps/map_01.txt` dapat diakses
oleh browser saat server menyajikan folder `web/`.

### 3.5 Buka aplikasi dan quick start web

1. Jalankan server seperti pada 3.4.
2. Buka `http://localhost:8000/`.
3. Tunggu peta 100×100 dimuat. Panel **Rute** biasanya terbuka otomatis di
   lebar > 900 px; di ponsel panel tetap tertutup sampai dipilih.
4. Klik **Set Start**, lalu klik kotak jalan yang diinginkan.
5. Klik **Set Goal**, lalu klik kotak tujuan.
6. Setelah dua titik terisi, web otomatis memanggil server dan menampilkan hasil.
7. Buka panel **Rute** untuk melihat daftar; gunakan **Lihat semua rute** bila
   perlu seluruh rute.
8. Buka panel **Perbandingan Rute** (bagian bawah panel Rute) untuk melihat
   Dijkstra, trade-off, statistik, dan catatan Pareto.

Jika tidak ingin memakai server: jalankan CLI dengan `--json` atau `--out`, lalu
klik **Muat result.json** di panel **Lapisan**. Mode `file://` bisa menampilkan
peta dan memuat JSON, tetapi auto-calculation tidak berjalan.

### 3.6 Quick start CLI

**Mode interaktif:**

```bash
./build/pareto-dijkstra
```

Lalu:

1. Pilih `1`, masukkan nama file peta, mis. `maps/tiny_10x10.txt`.
2. Pilih `4` (cari rute), masukkan baris/kolom awal dan tujuan, mis. `4`, `1`,
   `4`, `8`.
3. Tunjukkan hasil dan tabel perbandingan.
4. Pilih `0` untuk keluar.

**Mode baris perintah:**

```bash
# Tulis JSON ke file
./build/pareto-dijkstra --map maps/tiny_10x10.txt --start 4,1 --goal 4,8 --out result.json

# Cetak JSON ke stdout (ringkasan ke stderr)
./build/pareto-dijkstra --map maps/tiny_10x10.txt --start 4,1 --goal 4,8 --json

# Tabel Dijkstra vs Pareto
./build/pareto-dijkstra --compare --map maps/map_02.txt --start 50,15 --goal 50,85

# Benchmark (menulis benchmark.csv)
./build/pareto-dijkstra --bench

# Self-test Fase 4
./build/pareto-dijkstra --test
```

Koordinat dapat juga ditulis sebagai dua argumen terpisah:
`--start 4 1 --goal 4 8`.

### 3.7 Konfigurasi awal

Tidak ada file `.env` atau variabel lingkungan wajib. Hal yang dapat diatur:

- **Port dan host** lewat flag server (`--port`, `--host`).
- **Binary** lewat flag `--binary` atau deteksi otomatis.
- **Batas waktu C++** lewat `--timeout`.
- **Peta yang boleh dipakai API** hanya daftar `ALLOWED_MAPS` di
  `tools/serve_web.py`. Menambah peta baru untuk API berarti menambah nama di
  daftar itu.
- **File keluaran CLI** ditentukan `--out`; benchmark menulis `benchmark.csv`
  oleh default.
- **Cache aset web** memakai versi `?v=20261212-9` di `web/index.html`. Saat
  mengembalikan kode, naikkan versi ini agar browser tidak memakai file lama.

Peta yang diizinkan server (nama file, tanpa path):

`tiny_10x10.txt`, `map_01.txt`, `map_02.txt`, `map_12x6_valid.txt`,
`uji_a_lurus_10x6.txt`, `uji_b_dua_jalur_10x7.txt`, `uji_c_terpisah_8x6.txt`,
`f4_01_rintangan_8x8.txt`, `f4_02_tol_8x8.txt`, `f4_03_sempit_7x7.txt`,
`f4_04_buntu_8x6.txt`, `f4_05_koridor_8x8.txt`, `f4_06_no_jalur_8x8.txt`,
`f4_bench_20x20.txt`, `f4_bench_50x50.txt`.

Peta lain (termasuk file corrupt di `maps/`) sengaja tidak diizinkan API.

### 3.8 Akun default, kredensial, seeder, dan lisensi

**Tidak ada akun default, kredensial dummy, login, register, atau seeder pengguna.**
Aplikasi tidak punya sistem autentikasi. Tidak ada file yang berisi password.

File contoh `examples/result_tiny.json` dan `examples/result_noroute.json` adalah
data hasil contoh, bukan akun. `result.json` di root juga contoh hasil. Keduanya
bisa dipakai untuk menguji pemuatan JSON di web, tetapi tidak memberi akses
khusus.

Proyek ini juga tidak memiliki lisensi terbuka. Hak cipta dan pembatasan
penggunaan diatur oleh `LICENSE` (proprietary, All Rights Reserved, Copyright
© 2026 Kelompok 5 TRSE 2026 OFF C), dengan pengecualian terbatas untuk dosen
penguji, tim penilai akademik, dan pemeriksa pendaftaran Hak Cipta (DJKI)
semata-mata untuk pengujian, evaluasi, dan verifikasi program. Komponen pihak
ketiga tunduk pada lisensinya masing-masing lihat `THIRD_PARTY_NOTICES.md`.
Lisensi bukan akun; tidak ada kredensial yang bisa dipakai untuk membuka hak
penggunaan tambahan.

### 3.9 Memeriksa instalasi

```bash
# Build
cmake -S . -B build
cmake --build build -j

# Self-test inti Fase 4
./build/pareto-dijkstra --test

# Seluruh test CTest
ctest --test-dir build --output-on-failure

# Verifikasi server dan endpoint
python3 tools/verify_f4_03.py ./build/pareto-dijkstra

# Verifikasi delapan peta F4-11
./tools/verify_f4_11.sh

# Bandingkan API dan CLI untuk lima pasangan titik
python3 tools/verify_f4_14.py ./build/pareto-dijkstra
```

Kondisi yang diharapkan: `--test` menampilkan **9 PASS, 0 FAIL, 0 SKIP** dan keluar
kode 0; CTest Debug lulus **38/38**; skrip verifikasi menyebut `SELESAI` dan keluar
kode 0. Angka waktu bisa berbeda antar mesin.

### 3.10 Langkah pertama dalam 10 menit

1. Build dan jalankan server (3.3–3.4).
2. Buka `http://localhost:8000/`.
3. Pilih dua titik di peta demo; biarkan web menghitung otomatis.
4. Buka panel **Rute**, perhatikan badge `x dari N`, klik satu rute, dan lihat
   jalur berwarna biru.
5. Buka bagian **Perbandingan Rute**; lihat empat Dijkstra, label, waktu, dan
   catatan `Hanya ditemukan Pareto`.
6. Jalankan CLI `--test` di terminal sebagai bukti kesehatan build.
7. Buka `maps/map_02.txt` lewat **Muat peta** di panel Legenda, lalu muat hasil
   CLI untuk `(50,15) → (50,85)` untuk melihat rute kompromi.

---

## 4. Daftar Role & Hak Akses Pengguna

### 4.1 Tidak ada role atau autentikasi

Aplikasi ini **tidak memiliki sistem pengguna, login, role, izin, sesi, atau audit
log**. Semua pengunjung web dan semua pengguna CLI yang dapat menjalankan binary
mendapatkan perilaku yang sama. Tidak ada akun admin, editor, atau pengguna
biasa.

Karena itu, jawaban untuk “daftar role” adalah: **tidak ada role aplikasi**.

### 4.2 Matriks akses praktis

| Pengguna | Kapasitas | Batasan |
|:---------|:----------|:--------|
| Pengunjung web | Membuka halaman, memindahkan/pemindaian peta, mengubah lapisan, memilih titik, memuat file `result.json`/peta lokal, membaca hasil | Tidak bisa menulis file server, tidak bisa menjalankan proses C++ langsung, tidak bisa mengubah daftar peta yang diizinkan, tidak punya akun |
| Pengguna CLI | Menjalankan binary, membaca/menulis file sesuai hak OS, menjalankan benchmark dan test | Tidak punya hak lebih dari akun OS yang menjalankan proses; path keluaran harus dapat ditulis |
| Pengembang/devops | Build, test, menjalankan server, mengubah kode/konfigurasi | Bukan role runtime; semua keputusan keamanan di environment deployment |

Akses ke file di sisi browser hanya atas file yang pengguna pilih sendiri
(FileReader). Web tidak mengakses sistem file lain.

### 4.3 Keamanan dan batasan

- Server default membind `127.0.0.1`; `--host` hanya menerima `127.0.0.1` atau
  `localhost`. Jadi server tidak langsung bisa diakses dari internet.
- API tidak meminta autentikasi. Jika dipublikasikan, tambahkan proxy/auth/rate
  limit di lapisan deployment; ini bukan fitur aplikasi.
- `resolve_map()` mengambil nama file saja (`Path(raw).name`) dan memeriksa daftar
  allowlist, sehingga path traversal seperti `../../etc/passwd` ditolak.
- Server menjalankan binary C++ dengan daftar argumen, tanpa shell, dan punya
  batas waktu.
- Web memvalidasi struktur JSON sebelum menampilkan rute. Validasi ini melindungi
  tampilan, bukan menggantikan validasi server/CLI.
- Web tidak menulis file dan tidak menyimpan hasil/peta/tema secara permanen.
  Terminal dan CLI dapat menulis file sesuai permintaan (`--out`, benchmark CSV).
- CDN Tailwind/Google Fonts memerlukan koneksi internet pada first load; ini
  dependency eksternal visual, bukan API runtime.
- Tidak ada TLS/Nginx/auth built-in. Untuk deployment publik, amankan di lapisan
  belakang.

---

## 5. Inventaris Halaman, Menu & Alur Fitur Lengkap

### 5.1 Peta navigasi dan entri aplikasi

**Web:** satu halaman (`/`), tanpa halaman tambahan dan tanpa parameter route.
Panel adalah drawer di kanan, bukan URL. Refresh halaman memulai ulang ke peta
otomatis dan mengosongkan hasil/pilih titik.

| Jalur / entri | Jenis | Isi |
|:-------------|:------|:----|
| `/` | halaman SPA | peta, panel Rute/Lapisan/Legenda, tombol tema |
| `/app.js` | statis | logika peta, validasi JSON, API, UI |
| `/map.css` | statis | gaya, tema, responsif |
| `/maps/map_01.txt` | statis | peta default (via `web/maps` symlink) |
| `/api/calculate` | HTTP GET | hitung rute melalui binary C++ |
| `/api/...` lain | error JSON | 404/405 |

**CLI:** entri adalah executable `pareto-dijkstra` (atau `paretopath`).

| Perintah | Perilaku |
|:---------|:---------|
| tanpa argumen | menu interaktif |
| `--map ... --start ... --goal ... [--out ...] [--json]` | cari rute dan tulis/cetak JSON |
| `--compare --map ... --start ... --goal ...` | tampilkan tabel Dijkstra vs Pareto |
| `--bench [file.csv]` | jalankan benchmark dan tulis CSV |
| `--test` | jalankan self-test Fase 4 |
| argumen lain | pesan penggunaan, exit code 1 |

**API:** `GET /api/calculate?map=...&start=...&goal=...`. Lihat 5.5.

### 5.2 Peta alur fitur web

```text
Buka halaman
   → peta otomatis dimuat (fallback generator bila gagal)
   → pilih Rute / Lapisan / Legenda
   → (opsional) atur lapisan, tema, zoom/pan
   → pilih Set Start → klik titik
   → pilih Set Goal → klik titik
   → hitung otomatis / atau Muat result.json
   → periksa rute, perbandingan, statistik, trade-off
   → klik rute untuk menyorot; kosongkan/ubah titik bila perlu
```

### 5.3 Modul Web

#### 5.3.1 Layar utama, peta, dan navigasi peta

**Fungsi:** menampilkan peta 100×100 fiktif dengan kota, sungai, taman, gedung,
jalan, kemacetan statis, marka, zebra, rambu, lampu, grid, dan info skala. Menyediakan
kontrol panel, tema, zoom, pan, dan penanda titik.

**Yang tampil:**

- HUD kiri atas: nama PARETOPATH, badge `100×100`, judul peta/otomatis.
- Kanvas peta penuh layar.
- Kompas dan skala (`100 m` pada view default; label mengikuti skala).
- Top bar kanan atas: **Rute**, **Lapisan**, **Legenda**, **Tema**.
- Panel Rute/Lapisan/Legenda sebagai drawer; hanya satu terbuka pada satu waktu.
- Di desktop lebar > 900 px, panel Rute terbuka otomatis. Di ponsel, panel
  tertutup sampai tombol ditekan; saat panel terbuka, HUD disembunyikan pada
  lebar ≤ 700 px.
- Pin titik awal (hijau) dan tujuan (merah) hanya muncul bila keduanya terisi.
- Tooltip pin menampilkan `Titik Awal (row, col)` / `Titik Tujuan (row, col)`;
  posisi di atas pin, atau di bawah bila terlalu dekat tepi atas.

**Alur penggunaan:**

1. Buka halaman. Peta dimuat otomatis dari `maps/map_01.txt`. Bila fetch gagal
   atau halaman dibuka sebagai `file://`, web memakai generator bawaan dengan seed
   sama; label sumber tetap `maps/map_01.txt`.
2. Gunakan tombol panel untuk membuka/menutup Rute, Lapisan, atau Legenda.
   `Esc` menutup panel aktif. Klik tombol yang sama lagi untuk menutup.
3. Gulir mouse untuk zoom (1×–8×), drag untuk memindahkan, double-click untuk
   zoom 1.8×, atau tekan **Pusatkan** pada panel Rute/Legenda.
4. Arahkan kursor ke sel untuk melihat detail sel (bagian 5.3.5). Klik sel untuk
   memilih sel; bila sedang memilih titik, klik akan menetapkan titik.
5. Gunakan tombol tema untuk berpindah terang/gelap. Perubahan tidak disimpan
   setelah refresh.
6. Untuk melihat hasil, ikuti 5.3.6 atau 5.3.7.

**Input:** tidak ada untuk menampilkan peta. Opsional: file peta 100×100 dan
file `result.json`.

**Hasil:** peta ter-render; panel dan zoom berubah; tooltip pin muncul saat
kursor diarahkan ke pin dan hilang saat kursor menjauh, saat peta digeser/di-zoom,
saat hasil dimuat ulang, atau saat pin tidak lagi di area tampilan.

**Catatan teknis:**

- Zoom tetap 1×–8×; pan dibatasi agar peta tidak berubah terlalu jauh.
- Pin berukuran tetap di layar, tidak mengecil/membesar saat zoom.
- Bila titik di luar area tampilan, pin tidak digambar agar tidak menempel di
  tepi palsu.
- Peta kustom 100×100 yang dimuat dari file ditampilkan sederhana (warna sel +
  grid), tanpa furniture kota; layer jalan/kemacetan/furniture tidak diterapkan.
- Tailwind/font dari CDN; bila offline, tampilan bisa kurang rapi tetapi logika
  tetap berjalan bila JS/CSS lokal dimuat.

`[SCREENSHOT: layar utama peta 100×100 dengan jalur biru, pin hijau/merah, tooltip
titik tujuan, panel Rute terbuka, top bar Rute/Lapisan/Legenda/Tema]`
`[SCREENSHOT: panel Lapisan dengan delapan toggle dan status 7/8 Aktif]`
`[SCREENSHOT: panel Legenda dengan tujuh jenis kotak, jumlah sel, bobot, dan info peta]`

---

#### 5.3.2 Panel Rute dan daftar rute

**Fungsi:** menampilkan hasil pencarian, memilih rute aktif, dan menyorot jalur di
kanvas. Default menampilkan rute yang terwakili hasil Dijkstra, bukan semua rute.

**Anatomi panel:**

- Judul **Pareto Dijkstra**, ringkasan titik (`(r,c) → (r,c)`), dan label statis
  “Optimasi waktu dan biaya”. Label ini tidak menyimpan pengaturan bobot; tidak
  ada kontrol bobot/objektif di aplikasi.
- Kartu **Daftar Rute** dengan judul dinamis dan badge jumlah.
- Daftar rute sebagai tombol; setiap baris berisi nomor rute, tag kriteria, jumlah
  langkah, julukan, dan empat metrik (Jarak, Waktu, Energi, Biaya).
- Footer tombol **Lihat semua rute** / **Tampilkan rute perbandingan** /
  **Tampilkan rute terpilih**.
- Kartu **Perbandingan Rute** berisi Dijkstra, statistik, catatan, dan trade-off
  (lihat 5.3.3).

**Aturan daftar default:**

1. Kumpulan rute perbandingan = rute unik yang nomornya muncul di
   `singles[].matchesRoute` (maksimal empat, karena ada empat kriteria).
2. Jika ada rute perbandingan, tampilkan hanya rute itu; judul **Rute Perbandingan**
   dan badge `x dari total`.
3. Jika tidak ada rute perbandingan tetapi ada rute, tampilkan rute pertama; judul
   **Rute Terpilih**.
4. Bila tombol “Lihat semua rute” ditekan, tampilkan semua rute; judul **Semua Rute**
   dan badge `N Rute` (bila status truncated, badge menambahkan “· terpotong”).
5. Bila status `no_route`, daftar berisi pesan “Tidak ada jalur…”, badge **Tanpa
   rute**, dan tidak ada baris rute.
6. Bila status `truncated`, badge menyebut “terpotong” dan catatan bahwa rute
   mungkin belum lengkap.
7. Bila `result.json` punya peta berbeda dari peta yang tampil, daftar tetap
   menampilkan rute, tetapi jalur tidak digambar dan peringatan peta muncul.

**Alur penggunaan:**

1. Muat hasil (otomatis atau **Muat result.json**). Daftar diperbarui.
2. Perhatikan badge jumlah. Jika ingin semua rute, tekan footer.
3. Klik baris rute. Rute aktif berubah, jalur di kanvas berwarna biru dengan
   casing putih, baris trade-off aktif, dan label grafik berubah.
4. Tekan footer lagi untuk kembali ke daftar perbandingan/terpilih.
5. Klik rute lain untuk membandingkan sorotan. Data tidak berubah; hanya sorotan
   dan label grafik yang berubah.

**Input:** tidak ada di tingkat baris. Pemilihan dilakukan dengan klik.

**Hasil:** sorotan jalur biru, status `aria-pressed`, penandaan baris lain yang
redup, dan label aktif. Jika peta tidak cocok, tidak ada jalur yang digambar.

`[SCREENSHOT: daftar default “Rute Perbandingan” dengan 2 dari 25, tag kriteria,
dan badge jumlah]`
`[SCREENSHOT: panel setelah “Lihat semua rute” dengan judul “Semua Rute”]`
`[SCREENSHOT: satu rute aktif dengan jalur biru dan baris trade-off yang menonjol]`
`[SCREENSHOT: state “Tanpa rute” dan state “Terpotong” beserta catatannya]`

---

#### 5.3.3 Perbandingan Dijkstra, statistik, dan trade-off

**Fungsi:** menampilkan empat hasil Dijkstra biasa, jumlah rute Pareto yang hanya
ditemukan Pareto, statistik label/waktu/status, catatan rute terbaik semua
kriteria, dan grafik perbandingan waktu/biaya.

**Isi:**

- Badge `n Pembanding` (jumlah `singles`; biasanya 4).
- Daftar setiap single: nama kriteria, total empat metrik, dan `Rute N` atau
  **Tidak ada pasangan** bila `matchesRoute` null.
- Catatan **overall**:
  - “Rute N terbaik di semua kriteria.” bila ada rute yang meraih minimum keempat;
  - “Tidak ada rute yang terbaik di semua kriteria sekaligus; ‘overall’ butuh
    definisi bobot prioritas.” bila tidak ada.
- Statistik: label dibuat, label dipangkas, waktu (`ms`), status **Lengkap**/
  **Terpotong**.
- Catatan Pareto: **“Hanya ditemukan Pareto: X dari N rute Pareto tidak ada
  pasangannya di hasil Dijkstra.”** atau pesan bahwa semua rute punya pasangan.
- **Trade-off:** satu baris per rute (menampilkan semua rute, bukan hanya daftar
  yang terlihat), dengan dua bar: waktu (warna sesuai koleksi rute) dan biaya
  (abu-abu). Panjang bar relatif terhadap nilai maksimum di antara semua rute;
  minimal 2% agar terlihat. Label kanan `Waktu`/`Biaya`, dan keterangan
  “Lebih pendek = hemat”.
- Rute aktif menonjol; bar lain pada trade-off redup.

**Alur penggunaan:**

1. Lihat bagian bawah panel Rute setelah hasil dimuat.
2. Bandingkan nilai single dengan rute di daftar; `Rute N` menunjukkan rute Pareto
   dengan biaya empat kriteria sama.
3. Baca statistik dan catatan Pareto.
4. Amati grafik trade-off; klik baris rute di daftar untuk melihat sorotan.

**Input:** tidak ada.

**Hasil:** tabel single, statistik, catatan, dan grafik diperbarui sesuai JSON.
Perubahan sorotan tidak mengubah nilai.

`[SCREENSHOT: daftar empat single dengan “Rute N”/“Tidak ada pasangan”, statistik,
catatan Pareto, dan grafik trade-off]`
`[SCREENSHOT: state no_route (tidak ada single/statistik rute) dan truncated]`

---

#### 5.3.4 Panel Lapisan, peta kustom, dan informasi grid

**Fungsi:** mengaktifkan/menonaktifkan lapisan peta, memuat peta 100×100 lain,
dan menampilkan informasi grid.

**Delapan lapisan (default tujuh aktif; “Warna jenis kotak” nonaktif):**

| Tombol | Meta | Default |
|:-------|:-----|:--------:|
| Jalan | Arteri · kolektor · tikus | Aktif |
| Kemacetan | Kepadatan lalu lintas | Aktif |
| Marka jalan | Garis tengah jalan | Aktif |
| Zebra cross | Zebra penyeberangan | Aktif |
| Rambu 30 | Batas zona perumahan | Aktif |
| Lampu lalu lintas | Simpang arteri | Aktif |
| Grid 10×10 | Bantu baca 10 sel | Aktif |
| Warna jenis kotak | Visualisasi `types.h` (T, A, K, S, U, .) | Nonaktif |

Klik tombol mengubah status, badge **Aktif/Nonaktif**, hitung `x/8 Aktif`, dan
me-render ulang. Pengaturan tidak disimpan setelah refresh. Untuk peta kustom,
beberapa lapisan kota (jalan, kemacetan, marka, zebra, rambu, lampu) tidak
digenerate; yang terlihat adalah warna sel dan grid.

Kartu **Informasi Grid** mengatakan setiap sel = 10 meter, area kota 1.000 m ×
1.000 m, dan optimasi multi-objektif.

**Muat peta:**

1. Buka panel **Legenda**, klik **Muat peta**, pilih file `.txt`.
2. Browser membaca file. Web hanya menerima peta **100×100**; header
   `100 100` boleh ada atau tidak, tetapi harus ada tepat 100 baris 100 karakter
   dengan karakter resmi.
3. Bila valid, peta menggantikan peta otomatis, badge/info diperbarui, status
   **“Koridor peta kedua”** muncul untuk peta kustom, dan hasil/pilih titik
   lama dikosongkan.
4. Bila tidak valid, pesan error muncul di baris `Peta aktif: ...` dan peta lama
   tetap.

Pesan umum gagal: `Gagal memuat peta: <alasan>` (kosong, tinggi/lebar salah,
karakter tidak dikenal, dsb.), `File peta tidak dapat dibaca oleh browser.`

**Input:** path file lokal; tanpa input lain.

**Hasil:** paya baru ter-render (kustom sederhana) dan info grid diperbarui; hasil
lama hilang dari panel.

`[SCREENSHOT: panel Lapisan dengan toggle beberapa lapisan nonaktif]`
`[SCREENSHOT: hasil memuat peta 100×100 kustom tampil sebagai warna sel + grid]`
`[SCREENSHOT: pesan error saat memuat peta bukan 100×100]`

---

#### 5.3.5 Legenda, bobot, informasi peta, dan detail sel

**Fungsi:** menjelaskan tipe kotak, jumlah sel, bobot, informasi peta, dan detail
saat kursor menyentuh/mengklik sel.

**Legenda jenis kotak:**

- Tujuh tipe selalu ditampilkan (`#`, `.`, T, A, K, S, U) dengan swatch warna,
  nama, bobot satu sel, dan jumlah sel pada peta yang tampil.
- Badge `7 Jenis` bila ketujuh ada (generator memastikan semua tipe hadir; peta
  kustom juga menampilkan tipe yang ada).
- Bobot ditampilkan sebagai `1.0 km · 1.5 mnt · 110 Wh · Rp800`; `#` menunjukkan
  “Tidak dapat dilalui”.

**Informasi Peta:**

- Ukuran grid `100 × 100`, jumlah sel dapat dilalui, jumlah rintangan.
- Peta otomatis: rata-rata kemacetan dan seed.
- Peta kustom: mode “Koridor peta kedua” (tanpa rata-rata macet/seed).
- Sumber file.
- Catatan: tujuh tipe `types.h` dan bobot multiobjektif.

**Detail Sel:**

- Saat kursor bergerak atau klik, panel menampilkan koordinat `(x, y)` di badge,
  jenis kotak, lalu:
  - peta otomatis: kelas jalan (Arteri/Kolektor/Jalan tikus) dan tingkat
    kemacetan untuk sel jalan; area Air/Taman/Bangunan untuk non-jalan; zona;
  - peta kustom: “Koridor: Peta kedua” untuk sel jalan;
  - bobot empat kriteria;
  - keterangan dapat dilalui/rintangan.
- Jika kursor keluar dari peta, detail kembali ke sel terakhir yang dipilih
  lewat klik; bila belum ada klik, kembali ke pesan “Arahkan kursor…”.

**Alur:** arahkan kursor atau klik sel; baca kartu Detail Sel. Tidak ada tombol
simpan.

**Input:** koordinat ditentukan oleh posisi pointer/klik.

**Hasil:** detail terupdate; titik yang dipilih juga terlihat sebagai sorotan sel.
Bila sedang memilih titik, klik sel menetapkan titik sesuai mode (bukan sekadar
detail).

`[SCREENSHOT: legenda tujuh tipe dengan jumlah dan bobot]`
`[SCREENSHOT: kartu Informasi Peta untuk peta otomatis dan peta kustom]`
`[SCREENSHOT: detail sel jalan dengan kelas, kemacetan, zona, dan bobot]`
`[SCREENSHOT: detail sel rintangan/air/taman]`

---

#### 5.3.6 Pilih titik awal dan tujuan, perintah, dan hitung otomatis

**Fungsi:** menetapkan titik awal/tujuan dengan klik peta, menandainya pin,
menampilkan koordinat, membuat perintah CLI siap salin, dan memicu perhitungan
otomatis di server bila kedua titik terisi.

**Kontrol:**

- **Set Start** dan **Set Goal** (`aria-pressed` menunjukkan mode memilih).
- Badge endpoint: **Belum dipilih**, **Sebagian**, atau **Lengkap**.
- Label Awal/Tujuan `(row, col)`.
- Pesan bantu: mode memilih, kedua titik siap, atau perlu titik lain.
- Kotak perintah dan tombol **Salin** hanya muncul bila kedua titik terisi.

**Alur:**

1. Klik **Set Start** (atau **Set Goal**). Kursor peta berubah menjadi mode
   memilih titik.
2. Klik sel jalan yang valid. Bila sel rintangan atau klik di luar area peta,
   muncul pesan error dan mode tidak berubah sampai dikendalikan.
3. Ulangi untuk titik tujuan. Bila keduanya terisi, badge **Lengkap** dan
   perhitungan otomatis dimulai.
4. Perintah yang ditampilkan (relatif root proyek) adalah:

```text
./paretopath --map maps/<nama_peta> --start <baris> <kolom> --goal <baris> <kolom> --out result.json
```

Catatan: koordinat dalam perintah ditulis terpisah (baris lalu kolom), bukan
`r,c`. Nama peta diasumsikan berada di `maps/`.
5. Klik **Salin** untuk menyalin perintah. Tombol berubah **Tersalin**; bila
   gagal, **Gagal**, lalu kembali setelah ±1,6 detik. Clipboard API dipakai bila
   tersedia, dengan fallback `textarea`/`execCommand`.

**Validasi titik:**

- Koordinat harus di dalam peta dan bukan `#`. Peta web 100×100, sehingga 0..99;
  bila klik di luar kanvas, sistem tidak bisa menetapkan titik.
- Awal = tujuan masih valid dan menghasilkan satu rute biaya nol di mesin; web
  akan menampilkan hasil sesuai API/JSON.
- Bila server menolak peta kustom (bukan di allowlist), muncul pesan error dari
  server dan badge **Gagal menghitung**; peta tetap tampil.

**Hasil:** badge hasil berubah **Menghitung…** lalu **Siap**, **Tanpa rute**, atau
**Terpotong**; rute/perbandingan/statistik diperbarui; jalur aktif disorot biru.

`[SCREENSHOT: mode Set Start dengan hint dan kursör picking]`
`[SCREENSHOT: dua pin hijau/merah dengan tooltip koordinat]`
`[SCREENSHOT: kotak perintah CLI dan tombol Salin]`
`[SCREENSHOT: badge “Menghitung…” dan hasil “Siap”]`
`[SCREENSHOT: pesan error saat memilih sel rintangan atau klik di luar peta]`

---

#### 5.3.7 Memuat `result.json`, validasi, dan state hasil

**Fungsi:** membaca file JSON hasil CLI/API, memvalidasi struktur dan konsistensi,
menampilkan ringkasan, rute, perbandingan, statistik, dan state hasil.

**Alur:**

1. Buka panel **Lapisan**, klik **Muat result.json**, pilih file `.json`.
2. Browser membaca file (FileReader). Bila JSON rusak, badge **Gagal dibaca** dan
   pesan kesalahan parse.
3. Web memvalidasi root dan field. Bila ada error struktural, badge **Tidak valid**,
   ringkasan berisi headline “valid JSON, tetapi tidak sesuai kontrak (N masalah)”,
   dan daftar rute kosong.
4. Bila hanya ada peringatan, badge bisa **Dimuat, cek peringatan**; data tetap
   ditampilkan.
5. Bila valid dan peta cocok, web men-set titik awal/tujuan dari JSON dan
   memperbarui label/perintah. Bila peta tidak cocok, titik tidak di-set dan jalur
   tidak digambar; peringatan peta tetap muncul.
6. Daftar rute, perbandingan, statistik, dan trade-off dirender.

**Aturan validasi ringkas (detail di 6.3):**

- Root harus objek; `version` harus 1; `status` harus `ok`/`no_route`/`truncated`.
- `map` objek dengan `file` teks, `width`/`height` integer > 0.
- `start`/`goal` objek `row`/`col` integer ≥ 0.
- `stats` objek dengan `labelsCreated`/`labelsPruned` integer ≥ 0, `timeMs`
  angka ≥ 0, `truncated` boolean.
- `routes` daftar; tiap rute objek dengan `index` integer ≥ 1, `nickname` teks,
  `total` empat angka ≥ 0, `steps` integer ≥ 0, `path` daftar `[row, col]` tidak
  kosong.
- `singles` daftar; setiap item `criterion` satu dari empat, `total` valid, dan
  `matchesRoute` null atau nomor rute ≥ 1.
- `paretoOnlyCount` integer ≥ 0.
- `no_route` sebaiknya `routes`/`singles` kosong; `ok` sebaiknya ada rute dan
  empat single; `truncated` seharusnya `stats.truncated` true. Ketidakkonsistenan
  ini dijadikan **peringatan**, bukan error, kecuali field wajib tidak valid.
- `paretoOnlyCount` dihitung ulang dan dibandingkan; selisih menjadi peringatan.
- Peta di JSON berbeda ukuran/nama dari peta yang tampil → peringatan, jalur tidak
  digambar.

**State badge:** **Siap**, **Tanpa rute**, **Terpotong**, **Dimuat, cek
peringatan**, **Tidak valid**, **Gagal dibaca**, **Membaca…**, **Belum dimuat**.

**Input:** file JSON lokal. Tidak ada input teks lain.

**Hasil:** panel berisi ringkasan (file, status, peta, titik, jumlah rute/single,
hanya Pareto, label, waktu), daftar rute, single, statistik, catatan, dan trade-off.
Jalannya digambar bila peta cocok.

`[SCREENSHOT: hasil “Siap” dengan ringkasan dan daftar rute]`
`[SCREENSHOT: state “Tanpa rute”]`
`[SCREENSHOT: state “Terpotong” beserta catatan]`
`[SCREENSHOT: peringatan “Peta di JSON berbeda dengan peta yang tampil” dan jalur
tidak digambar]`
`[SCREENSHOT: daftar error validasi “Tidak valid”]`
`[SCREENSHOT: pesan “Gagal dibaca” untuk JSON rusak]`

---

#### 5.3.8 Hitung otomatis, status permintaan, dan batasan

**Fungsi:** memanggil `/api/calculate` saat kedua titik terisi, memindahkan status
ke **Menghitung…**, dan menampilkan hasil atau error.

**Alur:**

1. `calculateEndpoints()` membangun query:
   `map=maps/<nama file>`, `start=<baris>,<kolom>`, `goal=<baris>,<kolom>`.
2. Token permintaan mencegah respons lama menimpa respons baru bila pengguna
   mengganti titik cepat.
3. Badge **Menghitung…** dan meta “Menghitung rute Pareto di server C++…”.
4. Bila sukses, respons JSON divalidasi dan ditampilkan seperti 5.3.7.
5. Bila HTTP error, pesan `payload.error` atau “Server menolak permintaan (HTTP
   N)” ditampilkan.
6. Bila jaringan/server gagal, pesan “Tidak dapat terhubung ke server…” atau,
   untuk `file://`, instruksi menjalankan server.
7. Respons `no_route`/`truncated` adalah hasil valid, bukan error HTTP; badge
   sesuai status.

**Batasan penting:**

- Auto-calculation hanya untuk peta yang diizinkan server. Peta kustom 100×100
  yang tidak ada di `ALLOWED_MAPS` akan ditolak `400 map_not_allowed`, meskipun
  peta bisa ditampilkan. Gunakan hasil CLI/JSON untuk peta kustom, atau tambahkan
  nama peta ke allowlist (pengembang).
- Konsekuensi peta kustom: perintah yang disalin mengasumsikan file ada di
  `maps/`; bila file di lokasi lain, perintah perlu disesuaikan.
- Batas waktu server default 10 detik; bila terlampau, respons `504 timeout`.
- Server hanya localhost; akses jaringannya perlu konfigurasi deployment.
- Web tidak menyiapkan ulang rute sendiri; semua hasil dari C++.

`[SCREENSHOT: alur “Menghitung…” → “Siap”]`
`[SCREENSHOT: pesan error server/ jaringan]`

---

#### 5.3.9 Tema, responsivitas, dan keyboard/aksesibilitas

**Tema:**

- Ikon bulan/ikon matahari di top bar mengganti palet peta dan panel.
- Transisi view dipakai bila browser mendukung `startViewTransition`.
- Tema aktif hanya untuk sesi; tidak disimpan di localStorage/sessionStorage/cookie.
- Tema gelap memperbarui legenda, info peta, dan tampilan kanvas.

**Responsif:**

- ≤ 700 px: HUD disembunyikan saat panel aktif; HUD peta bergeser.
- ≤ 480 px: top bar memenuhi lebar; panel drawer memenuhi lebar dengan margin 12 px;
  badge grid di HUD disembunyikan.
- Panel bisa di-scroll; hanya satu panel aktif.

**Keyboard/aksesibilitas:**

- `Esc` menutup panel aktif.
- Tombol punya `aria-label`, `aria-pressed`, dan `aria-expanded` pada kontrol
  relevan; tooltip punya `role="tooltip"` dan `aria-label`.
- Kanvas utama dikendalikan pointer (mouse/touch), bukan penuh navigasi
  keyboard. Pengguna yang hanya memakai keyboard perlu memakai CLI atau alternatif
  untuk memilih titik/rute.

`[SCREENSHOT: tema terang dan gelap]`
`[SCREENSHOT: tampilan ponsel dengan panel overlay dan top bar lebar]`
`[SCREENSHOT: panel terbuka pada ponsel dengan HUD disembunyikan]`

---

### 5.4 Modul CLI

#### 5.4.1 Menu interaktif

**Fungsi:** menu teks untuk memuat peta, menampilkan peta, info graf, mencari rute,
menulis JSON, dan keluar.

Menu:

```text
=== Pareto Dijkstra ===
1. Muat peta
2. Tampilkan peta
3. Info graf
4. Cari rute
5. Cari rute dan ekspor JSON
0. Keluar
Pilihan:
```

**Alur per pilihan:**

1. **1 Muat peta** — meminta nama file. Bila berhasil: “Peta berhasil dimuat.”
   Bila gagal: “Peta gagal dimuat.” Peta lama tetap terpakai bila ada. Bila
   berhasil, peta dan nama file diperbarui.
2. **2 Tampilkan peta** — bila belum dimuat: “Peta belum dimuat. Pilih menu 1
   dulu.” Bila dimuat, mencetak peta. Peta ≤ 40×40 dicetak persis; peta lebih
   besar diberi nomor baris dan digit kolom terakhir.
3. **3 Info graf** — meminta **Id kotak** (bila baris/kolom; id =
   `baris * lebar + kolom`). Mencetak jumlah simpul jalan, jumlah edge, detail
   kotak (id, baris, kolom, jenis), tetangga beserta bobot masuk, atau pesan
   rintangan/id tidak valid. Bila belum ada peta: pesan “Peta belum dimuat…”.
4. **4 Cari rute** — meminta baris/kolom awal dan tujuan, memvalidasi, mencari
   Pareto, menampilkan detail tiap rute, tabel ringkas, statistik label/waktu,
   peringatan `MAX_LABELS` bila terpotong, dan tabel Dijkstra vs Pareto.
5. **5 Cari rute dan ekspor JSON** — meminta titik, memvalidasi, meminta nama file
   (kosong = `result.json`), menulis JSON, dan mencetak ringkasan. Bila gagal
   menulis: “Gagal menulis file: <nama>”.
6. **0 Keluar** — “Sampai jumpa.” dan program selesai.

**Aturan input:**

- Pilihan menu harus angka; input non-angka menampilkan “Input harus berupa
  angka.” dan mengulang menu. EOF mengakhiri program.
- Bila input bukan angka pada prompt titik, muncul “Input harus berupa angka.”
  dan kembali ke menu; bila input berakhir (EOF), program berakhir.
- Koordinat validasi: di dalam peta, bukan rintangan. Pesan:
  “Titik awal di luar peta.”, “Titik awal adalah rintangan ('#'), tidak bisa
  dilewati.”, analog untuk tujuan.
- Bila peta belum dimuat, menu 2–5 menampilkan pesan “Peta belum dimuat. Pilih
  menu 1 dulu.”
- Pilihan lain: “Pilihan tidak dikenal.”

**Hasil:** keluaran terminal berisi teks yang menjelaskan peta, rute, julukan,
biaya, jalur (id atau rangkuman untuk jalur > 20 titik), statistik, dan tabel
perbandingan.

`[SCREENSHOT: menu interaktif setelah memuat peta]`
`[SCREENSHOT: detail rute dan tabel ringkas]`
`[SCREENSHOT: tabel “Perbandingan Dijkstra Biasa vs Pareto”]`
`[SCREENSHOT: pesan “Peta belum dimuat” dan “Input harus berupa angka”]`

---

#### 5.4.2 Mode baris perintah

| Mode | Sintaks | Keluaran utama | Exit |
|:-----|:-------|:--------------|:-----|
| Cari rute + JSON | `--map <file> --start <r,c> --goal <r,c> [--out <file>] [--json]` | ringkasan; JSON ke file dan/atau stdout | 0 sukses, 1 error |
| Perbandingan | `--compare --map <file> --start <r,c> --goal <r,c>` | tabel 4 kriteria + catatan | 0 sukses/tanpa jalur, 1 error |
| Benchmark | `--bench [file.csv]` | tabel skenario dan CSV | 0 sukses, 1 error |
| Self-test | `--test` | baris PASS/FAIL dan ringkasan | 0 lolos, 1 ada fail/argumen salah |
| Menu | tanpa argumen | menu interaktif | 0 normal; error input tidak berhenti dengan kode 1, EOF keluar 0 |

Catatan exit: kegagalan penggunaan/argumen, muat peta, validasi titik, menulis
file, atau benchmark menghasilkan kode 1. `no_route` pada mode pencarian tetap
exit 0 bila pemrosesan selesai. Mode `--compare` tanpa jalur juga exit 0.

**Contoh:**

```bash
# 1) Tulis JSON, tanpa --json: JSON ke file, ringkasan ke stdout
./build/pareto-dijkstra --map maps/tiny_10x10.txt --start 4,1 --goal 4,8 \
  --out result.json

# 2) JSON ke stdout, ringkasan ke stderr
./build/pareto-dijkstra --map maps/tiny_10x10.txt --start 4,1 --goal 4,8 --json

# 3) File dan stdout sekaligus
./build/pareto-dijkstra --map maps/map_02.txt --start 50,15 --goal 50,85 \
  --out result_map02.json --json

# 4) Tabel perbandingan
./build/pareto-dijkstra --compare --map maps/map_02.txt --start 50,15 --goal 50,85

# 5) Benchmark ke file khusus
./build/pareto-dijkstra --bench bench_custom.csv

# 6) Self-test
./build/pareto-dijkstra --test
```

**Pesan/behaviour kunci:**

- `--help` **tidak dikenali**: “Argumen tidak dikenal: --help” plus pemakaian,
  exit 1.
- `--compare` tidak menerima `--json`/`--out`; argumen tambahan lain ditolak.
- `--bench` dengan lebih dari satu argumen tambahan menampilkan pemakaian dan exit
  1; bila salah satu skenario gagal, CSV dibuang dan exit 1.
- `--test` dengan argumen tambahan menampilkan pemakaian dan exit 1.
- Koordinat harus 0..99 (batas global, bukan hanya ukuran peta).
- Tanpa `--out` dan tanpa `--json`, mode pencarian ditolak:
  “Argumen kurang. Wajib sertakan --out atau --json.”
- Tanpa `--map/--start/--goal`, ditolak dengan pesan argumen kurang dan pemakaian.
- `--out` dan `--json` bisa dipakai bersama; JSON tetap ke stdout.

`[SCREENSHOT: terminal mode baris perintah dengan tabel perbandingan]`
`[SCREENSHOT: keluaran --json dan ringkasan di stderr]`
`[SCREENSHOT: keluaran --bench dan isi benchmark.csv]`
`[SCREENSHOT: keluaran --test 9 PASS]`

---

### 5.5 API HTTP `/api/calculate`

**Metode:** `GET`. `POST`/metode lain pada `/api/calculate` → `405
method_not_allowed`. Path `/api/...` lain → `404 not_found`.

**Parameter:**

| Parameter | Wajib | Format | Catatan |
|:---------|:-----:|:-------|:--------|
| `map` | ya | nama file di `maps/`, boleh tanpa `.txt` dan/atau dengan awalan `maps/` | harus di allowlist |
| `start` | ya | `baris,kolom` integer 0..99 | duplikat parameter ditolak |
| `goal` | ya | `baris,kolom` integer 0..99 | duplikat parameter ditolak |

Parameter ekstra diabaikan. Duplikat `map`/`start`/`goal` → `400 invalid_input`.
`map` tidak diizinkan → `400 map_not_allowed`; file allowlist yang hilang →
`404 map_not_found`.

**Contoh:**

```bash
curl "http://localhost:8000/api/calculate?map=tiny_10x10.txt&start=4,1&goal=4,8"
curl "http://localhost:8000/api/calculate?map=map_01&start=18,0&goal=18,2"
curl "http://localhost:8000/api/calculate?map=maps/map_02.txt&start=50,15&goal=50,85"
```

**Respons sukses:** JSON hasil C++ apa adanya dengan HTTP 200, termasuk
`status` `ok`, `no_route`, atau `truncated`. Header `Cache-Control: no-store`.

**Respons error:**

```json
{"status":"error","code":"invalid_input","error":"Parameter 'start' harus berisi angka bulat."}
```

| HTTP | code | Penyebab | Tindakan |
|:----:|:-----|:--------|:---------|
| 400 | `invalid_input` | parameter hilang/duplikat, format bukan `r,c`, bukan integer, di luar 0..99 | perbaiki query |
| 400 | `map_not_allowed` | peta tidak ada di allowlist / path traversal | gunakan peta daftar atau tambah allowlist |
| 404 | `map_not_found` | nama di allowlist tetapi file tidak ada | periksa `maps/` |
| 404 | `not_found` | path `/api/...` lain | gunakan `/api/calculate` |
| 405 | `method_not_allowed` | POST/other method untuk API | pakai GET |
| 500 | `binary_error` | binary tidak dapat dijalankan | periksa path/izin/executable |
| 500 | `binary_failed` | binary keluar kode non-nol | periksa log/stderr binary |
| 500 | `invalid_json` | output binary bukan JSON valid atau status tidak valid | build/cek binary |
| 504 | `timeout` | melewati `--timeout` | naikkan `--timeout` atau pakai peta/koordinat lebih ringan |

**Autentikasi:** tidak ada. Server default hanya localhost. API tidak menyimpan
hasil. Response error memastikan input/path traversal tidak bocor.

`[SCREENSHOT: respons JSON sukses di browser/devtools untuk /api/calculate]`
`[SCREENSHOT: respons error 400/404/405 dengan field status/code/error]`

---

### 5.6 Alat pendukung dan pengujian

| Alat | Perintah | Fungsi |
|:-----|:---------|:-------|
| `tools/view_map.py` | `python3 tools/view_map.py` | pratinjau ANSI peta, statistik, distribusi tipe; `--full`, `--crop --x --y --w --h`, `--stats-only` |
| `tools/export_map.js` | `node tools/export_map.js` | mengekspor generator web ke `maps/map_01.txt`; butuh Node; menulis ulang file target |
| `tools/verify_f4_03.py` | `python3 tools/verify_f4_03.py [binary]` | server statis/API, alias, no_route, input salah, traversal, duplikat, metode/path |
| `tools/verify_f4_11.sh` | `./tools/verify_f4_11.sh [out_dir] [binary]` | delapan peta validitas, rute, JSON, potongan benchmark |
| `tools/verify_f4_14.py` | `python3 tools/verify_f4_14.py [binary]` | API vs CLI lima pasangan, semua field kecuali `timeMs` |
| `tests/run_all.sh` | `./tests/run_all.sh` | configure, build, ctest |
| CTest | `ctest --test-dir build --output-on-failure` | 38 test |
| `--test` | `./build/pareto-dijkstra --test` | self-test inti Fase 4 |
| `--bench` | `./build/pareto-dijkstra --bench [file.csv]` | benchmark 3 skenario × 5 repeat |
| `tools/make_label_illustrations.py` | sesuai usage di tool | membuat ilustrasi label untuk dokumen (bukan aplikasi) |

Catatan: test CTest menjalankan beberapa skrip verifikasi dan executable test.
Test F4-07/09/10/12/13 memakai pengecekan eksplisit; test lama masih bisa memakai
`assert`, sehingga build Release perlu diperiksa hati-hati (lihat `tests/README.md`).

---

## 6. Validasi, Pesan Error & Troubleshooting

### 6.1 Validasi peta

**CLI (`loadMap`)** — header wajib `<lebar> <tinggi>`, lalu tepat `tinggi` baris;
baris harus panjang `lebar`; karakter hanya `# . T K U A S`; ukuran > 0. File
kosong/tidak ditemukan/header salah/row tidak lengkap ditolak. Baris ekstra setelah
`tinggi` baris tidak diperiksa sebagai bagian peta. Peta boleh berukuran lain
dari 100×100.

**Web (`parseMapText`)** — menerima file 100×100 saja; header boleh ada/tidak;
harus ada 100 baris dan 100 karakter per baris; karakter resmi; BOM dibuang.
File lain ditolak. Peta kustom tidak menjalankan generator kota; hanya warna sel
+ grid.

| Kondisi | Pesan/cakupan | Tindakan |
|:-------|:--------------|:---------|
| File tidak ditemukan | CLI: `[loadMap] Error: File tidak ditemukan: ...` | periksa path |
| File kosong | `[loadMap] Error: File kosong: ...` | isi header+grid |
| Header bukan dua angka | `[loadMap] Error: Format header tidak valid (harus: lebar tinggi)` | perbaiki first line |
| Ukuran <= 0 | `[loadMap] Error: Lebar atau tinggi tidak valid (<= 0)` | gunakan positif |
| Panjang baris salah | `[loadMap] Error: Panjang baris N tidak sama dengan lebar (x != y)` | perbaiki baris |
| Karakter invalid | `[loadMap] Error: Karakter tidak valid 'X' di baris R, kolom C (hanya # . T K U A S)` | ganti ke simbol resmi |
| Baris kurang | `[loadMap] Error: Jumlah baris kurang (x < y)` | tambah baris |
| Web bukan 100×100 | `Tinggi peta X, seharusnya 100.` / `Lebar peta harus 100 kolom.` / `Header peta ... seharusnya 100×100.` / `Karakter peta tidak dikenal: X` | pakai peta 100×100 |
| Web file kosong | `File peta kosong.` | isi file |

### 6.2 Validasi argumen CLI

| Masalah | Pesan (ringkas) | Exit |
|:-------|:----------------|:----:|
| Argumen tidak dikenal | `Argumen tidak dikenal: <flag>` | 1 |
| `--map`/`--out` tidak valid/duplikat | `Argumen --map/--out tidak valid atau duplikat.` | 1 |
| `--json` tidak valid/duplikat | `Argumen --json tidak valid atau duplikat.` | 1 |
| `--start`/`--goal` duplikat | `Argumen --start/--goal duplikat.` | 1 |
| Titik tidak lengkap | `Argumen titik tidak lengkap; gunakan baris,kolom atau dua bilangan bulat.` | 1 |
| Format titik salah | `Koordinat titik harus berbentuk baris,kolom (misalnya 4,1).` / `Argumen titik harus berbentuk baris,kolom atau dua bilangan bulat.` | 1 |
| Argumen kurang mode normal | `Argumen kurang. Wajib sertakan --map, --start, dan --goal.` (+ `--out` atau `--json`) | 1 |
| Tanpa `--out`/`--json` | `Argumen kurang. Wajib sertakan --out atau --json.` | 1 |
| Tanpa `--out` mode lama | `Argumen kurang. Wajib sertakan --map, --start, --goal, dan --out.` | 1 |
| Koordinat di luar 0..99 | `Koordinat titik harus berada pada rentang 0..99.` | 1 |
| `--compare` argumen tak dikenal | `Argumen tidak dikenal untuk --compare: <flag>` | 1 |
| `--compare` kurang map/start/goal | `Pemakaian --compare: ...` | 1 |
| `--bench` argumen berlebih | `Pemakaian: ... --bench [file.csv]` | 1 |
| `--test` argumen berlebih | `Pemakaian: ... --test` | 1 |
| `--help` | `Argumen tidak dikenal: --help` + pemakaian | 1 |

### 6.3 Validasi `result.json` di web

Web memakai validator kustom. **Error** menahan tampilan (badge Tidak valid);
**peringatan** tetap menampilkan data (badge cek peringatan) kecuali data pokok
salah.

| Area | Aturan | Konsekuensi |
|:-----|:-------|:------------|
| Root | objek JSON | error “Isi file harus berupa objek JSON.” |
| `version` | === 1 | error |
| `status` | `ok`/`no_route`/`truncated` | error |
| `map` | objek; `file` teks non-kosong; `width`/`height` integer > 0 | error |
| `start`/`goal` | objek `row`/`col` integer ≥ 0 | error |
| `stats` | objek; `labelsCreated`/`labelsPruned` integer ≥ 0; `timeMs` angka ≥ 0; `truncated` boolean | error |
| `routes` | daftar; tiap rute `index` integer ≥ 1, `nickname` teks, `total` empat angka ≥ 0, `steps` integer ≥ 0, `path` daftar `[row,col]` tidak kosong | error |
| `singles` | daftar; `criterion` valid, `total` valid, `matchesRoute` null atau rute ≥ 1 dan ≤ jumlah rute | error |
| `paretoOnlyCount` | integer ≥ 0 | error |
| `index` tidak sesuai urutan | sebaiknya `index+1` | peringatan |
| `steps` ≠ panjang path−1 | sebaiknya sama | peringatan |
| Path di luar peta | sebaiknya di dalam | peringatan |
| Path tidak mulai/berakhir di start/goal | sebaiknya cocok | peringatan |
| `status no_route` dengan rute | sebaiknya kosong | peringatan |
| `status ok` tanpa rute | sebaiknya `no_route` | peringatan |
| `truncated` vs `stats.truncated` | seharusnya konsisten | peringatan |
| `ok` dengan jumlah single ≠ 4 | sebaiknya 4 | peringatan |
| `no_route` dengan single ≠ 0 | sebaiknya kosong | peringatan |
| `paretoOnlyCount` ≠ hasil hitung ulang | seharusnya sama | peringatan |
| Peta berbeda ukuran/nama | peringatan; jalur tidak digambar | peringatan |

Pesan error/peringatan penting: field wajib “wajib berupa…”, “harus…”, “tidak
boleh kosong”, “melebihi jumlah rute”, “tidak sama dengan jumlah langkah”,
“tidak sama dengan jumlah rute Pareto yang tidak ada pasangannya”, dll. Web
menampilkan semuanya dengan bullet di kotak peringatan; tidak ada rollback file.

### 6.4 Pesan server/API dan penyebab

| Pesan/kode | Penyebab | Cara mengatasi |
|:----------|:---------|:---------------|
| `Parameter '...' wajib diisi.` | query kurang | sertakan map/start/goal |
| `Parameter '...' hanya boleh muncul satu kali.` | duplikat | hapus duplikat |
| `Parameter '...' harus berbentuk baris,kolom (contoh 4,1).` | format salah | pakai `r,c` |
| `Parameter '...' harus berisi angka bulat.` | bukan integer | perbaiki |
| `Koordinat '...' harus berada pada rentang 0..99.` | di luar batas | pakai 0..99 |
| `Peta tidak diizinkan. Gunakan salah satu peta dari daftar yang tersedia.` | peta di luar allowlist/path traversal | gunakan peta daftar |
| `File peta tidak ditemukan: <name>` | allowlist tetapi file hilang | periksa `maps/` |
| `Respons binary bukan JSON valid.` / `bukan hasil pencarian yang valid.` | binary/build bermasalah | build ulang, cek binary |
| `Binary gagal dengan kode N. ...` | binary error | cek stderr/log |
| `Binary tidak dapat dijalankan: ...` | izin/path | periksa `--binary`/executable |
| `Waktu eksekusi binary habis.` | melewati `--timeout` | naikkan batas waktu |
| `Gunakan GET untuk /api/calculate.` | POST/metode lain | pakai GET |
| `Endpoint API tidak ditemukan.` | path `/api/...` lain | gunakan `/api/calculate` |

### 6.5 Pesan CLI/web yang sering muncul

**CLI:**

- `Peta gagal dimuat.` / `[loadMap] Error: ...`
- `Peta belum dimuat. Pilih menu 1 dulu.`
- `Input harus berupa angka.`
- `Pilihan tidak dikenal.`
- `Titik awal di luar peta.` / `Titik tujuan di luar peta.`
- `Titik awal adalah rintangan ('#'), tidak bisa dilewati.` / analog tujuan.
- `Gagal menulis file hasil: <file>` / `Gagal menulis file: <file>`
- `Tidak ada rute untuk ditampilkan.`
- `Tidak ada jalur: belum ada rute Pareto untuk dibandingkan.`
- `Peringatan: pencarian dihentikan karena melewati MAX_LABELS.`
- `JSON tertulis ke <file>: ...` / ringkasan mode command.

**Web:**

- `Gagal memuat peta: <alasan>` / `File peta tidak dapat dibaca oleh browser.`
- `Peta di JSON berbeda dengan peta yang tampil; jalur tidak digambar.`
- `Nama file peta di JSON (...) berbeda dengan peta yang tampil (...).`
- `Peta di JSON ... berbeda dengan peta yang tampil ... Jalur tidak dapat dicocokkan.`
- `Hasil terpotong batas label; rute mungkin belum lengkap.`
- `Tidak ada jalur untuk titik ini.` / `... pada hasil yang dimuat.`
- `JSON tidak valid: <parse error>`
- `Isi file harus berupa objek JSON.` dll. (validator)
- `Server menolak permintaan (HTTP N).` / pesan `payload.error`
- `Tidak dapat terhubung ke server. Pastikan tools/serve_web.py berjalan. (...)`
- `Mode file:// tidak dapat memanggil server. Jalankan ...`
- `Respons server bukan hasil pencarian yang valid.`
- `Klik di dalam area peta untuk memilih titik.`
- `Kotak (row, col) adalah rintangan. Pilih kotak lain.`
- `Tersalin` / `Gagal` (kopi perintah)
- `Gagal membaca` / `Tidak valid` / `Dimuat, cek peringatan` (badge)

### 6.6 Arti status hasil

| Status | Arti | Tampilan |
|:-------|:-----|:---------|
| `ok` | ada ≥1 rute Pareto | rute, single, statistik; jalur bisa digambar bila peta cocok |
| `no_route` | tidak ada jalur dari awal ke tujuan | daftar “Tidak ada jalur”, badge Tanpa rute; `singles` kosong, tetapi statistik label/waktu/status tetap ditampilkan |
| `truncated` | pencarian berhenti di `MAX_LABELS` (4.000.000) | badge Terpotong, catatan rute mungkin tidak lengkap; jalur tetap ditampilkan bila ada |

`no_route` berbeda dari error validasi: itu hasil sah. Error JSON/struktur atau
error server/API membuat data tidak dipakai.

### 6.7 Troubleshooting

| Gejala | Kemungkinan penyebab | Solusi |
|:------|:--------------------|:-------|
| Web tidak terbuka | server belum jalan/port salah | jalankan `tools/serve_web.py --port 8000`, buka URL benar |
| Auto-calculation gagal “Tidak dapat terhubung” | server berhenti/port beda | jalankan server, periksa URL |
| Auto-calculation gagal di `file://` | browser membuka file langsung, tanpa HTTP server | jalankan server dan buka `http://localhost:8000` |
| `Peta tidak diizinkan` | peta kustom bukan daftar allowlist | pakai peta daftar, muat hasil JSON, atau tambah allowlist (pengembang) |
| `File peta tidak ditemukan` | nama/path salah atau file hilang | periksa `maps/` dan nama file |
| `Peta di JSON berbeda...` | result untuk peta lain (mis. 8×8) sementara web menampilkan 100×100 | muat peta yang cocok / hasil untuk peta yang sama |
| Jalankan tidak digambar | peta JSON ≠ peta tampil | perbarui peta/result; pastikan nama/ukuran sama |
| `Tidak valid` | field wajib salah/tipe salah | hasilkan ulang dengan CLI `--json`/`--out`, periksa JSON |
| `Gagal dibaca` | JSON parse rusak/BOM/korupsi | buka file, validasi JSON, hasilkan ulang |
| Daftar rute “Tanpa rute” | tidak ada jalur (memang atau parameter salah) | periksa titik dan peta; `no_route` sah |
| “Terpotong” | melewati `MAX_LABELS` | pakai peta/koridor lebih sederhana, percepat build Release, atau naikkan batas kode (perlu rebuild) |
| Rute muncul tapi angka beda dari CLI | peta/titik berbeda atau `timeMs` beda | bandingkan map/start/goal; `timeMs` memang bervariasi |
| Web lama setelah perubahan | cache browser | hard reload; naikkan versi `?v=` di `index.html` |
| Styling/font rusak | CDN/Google Fonts tidak terjangkau | internet atau self-host Tailwind/font; logika tetap |
| Server tidak menemukan binary | build belum/ path salah | build, atau `--binary <path>` |
| Windows binary tidak terdeteksi | build Debug/Release/.exe berbeda | build `--config Release`, pakai `--binary build/Release/pareto-dijkstra.exe` |
| Port 8000 dipakai | layanan lain | `--port 8001` (atau port bebas `0`) |
| `--help` gagal | opsi `--help` tidak dikenali | pakai pemakaian yang dicetak atau mode yang benar |
| Benchmark gagal dan CSV hilang | skenario gagal dimuat/titik bukan jalan | periksa peta/titik, lalu jalankan ulang |
| Test lama lulus palsu di Release | test memakai `assert` yang dibutakan NDEBUG | pakai build Debug untuk full suite; test F4 baru memakai cek eksplisit |
| Pin/tooltip tidak muncul | belum ada dua titik, kursor tidak di pin, atau pindah/zoom | isi keduanya, arahkan ke pin, hindari drag/zoom selama tooltip diinginkan |
| Klik di peta memilih titik bukan sel | klik di luar kanvas/panel | klik area kanvas peta |

### 6.8 Batasan dan catatan kinerja

- Web hanya menerima/memvisualisasikan peta 100×100; meskipun API dan CLI bisa
  memproses peta lain, tampilan peta kustom tetap 100×100 dan peta 8×8 tidak
  bisa dimuat sebagai peta visual.
- Koordinat CLI dibatasi 0..99, sehingga peta >100 tidak dapat dipakai dengan
  koordinat >99 walau `loadMap` mendukung ukuran lain.
- `MAX_LABELS = 4.000.000`; bila terlampaui, status `truncated` dan hasil tidak
  dijamin lengkap.
- Peta demo 100×100 punya ±2.582 sel jalan; waktu bergantung build dan mesin.
  Benchmark resmi memakai build Debug Windows dan angka di `benchmark.csv`.
- Server mengeksekusi binary per permintaan; ada proses per permintaan dan batas
  10 detik default. Bila banyak permintaan bersamaan, ThreadingHTTPServer
  menangani request concurrent tetapi sumber daya mesin tetap membatasi.
- Tidak ada caching hasil server; setiap hit membuat pencarian baru.
- Web tidak menyimpan state; refresh mereset peta/tema/titik/hasil.
- Perintah yang disalin mengasumsikan binary `paretopath` dan peta di `maps/`.
- Tailwind/font CDN bergantung internet; app.js/map.css lokal tetap.
- Lisensi proyek proprietary: lihat `LICENSE` dan `THIRD_PARTY_NOTICES.md`.
  Licensi pihak ketiga tidak diubah oleh `LICENSE`.
- `web/data/map.json` dan `web/data/.gitkeep` bukan bagian dari alur runtime
  saat ini; `web/data/map.json` tampaknya artefak data lama dan tidak dibaca
  oleh `app.js`.

---

## 7. Struktur Direktori Proyek

### 7.1 Tree utama

```text
pareto-dijkstra-ta/
├── CMakeLists.txt                 # build C++17, target, 38 test, target check
├── README.md                      # README proyek (belum sepenuhnya mutakhir)
├── LICENSE                        # hak cipta proprietary All Rights Reserved
├── THIRD_PARTY_NOTICES.md         # atribusi lisensi komponen pihak ketiga
├── USER_MANUAL_RAW.md             # draf Buku Panduan Pengguna
├── benchmark.csv                  # hasil benchmark F4-12/F4-15
├── pareto-dijkstra                # binary build (generated; ikut di-root)
├── paretopath -> pareto-dijkstra  # alias executable
├── result.json                    # contoh hasil CLI
├── .gitignore                     # build/, .cache/, data web, executable
├── .cache/                        # log/cache verifikasi (generated, di-ignore)
├── build/                         # output CMake (generated, di-ignore)
├── docs/
│   ├── CHECKLIST_FASE_1..4.md     # pelacakan tugas
│   ├── RINGKASAN_FASE_1.md
│   ├── images/                    # screenshot/SVG untuk laporan
│   ├── laporan/                   # Bab 1–4, benchmark, UJI, skrip demo
│   └── task/                      # definisi tugas per fase
├── examples/
│   ├── result_tiny.json           # contoh 3 rute
│   └── result_noroute.json        # contoh no_route
├── maps/
│   ├── README.md                  # dokumentasi peta & hasil contoh
│   ├── map_01.txt                 # peta demo 100×100
│   ├── map_02.txt                 # peta kompromi 100×100
│   ├── map_12x6_valid.txt         # peta valid 12×6
│   ├── tiny_10x10.txt             # peta uji 10×10
│   ├── uji_a_lurus_10x6.txt       # peta uji lurus
│   ├── uji_b_dua_jalur_10x7.txt   # peta uji dua jalur
│   ├── uji_c_terpisah_8x6.txt     # peta tanpa jalur
│   ├── f4_01..f4_06_*.txt         # peta uji F4-07/09/10/11
│   ├── f4_bench_20x20.txt         # benchmark 20×20 (potongan map_01)
│   ├── f4_bench_50x50.txt         # benchmark 50×50 (potongan map_01)
│   └── map_corrupt_*.txt          # peta rusak untuk pengujian validasi
├── src/
│   ├── main.cpp                   # menu, mode CLI, --compare/--bench/--test
│   ├── cli.cpp/.h                 # parse argumen titik/flag
│   ├── generator.cpp/.h           # loadMap, printMap
│   ├── graph.cpp/.h               # id, walkability, buildGraph, info graf
│   ├── cost.cpp/.h                # CostVector, add/get/dominasi/EPSILON
│   ├── pareto.cpp/.h              # Pareto-Dijkstra, julukan, paretoOnlyCount
│   ├── dijkstra.cpp/.h            # Dijkstra satu kriteria
│   ├── bruteforce.cpp/.h          # enumerasi DFS (uji)
│   ├── compare.cpp/.h             # tabel perbandingan
│   ├── json_export.cpp/.h         # JSON hasil dan penulisan file
│   ├── display.cpp/.h             # cetak peta/rute/info graf
│   ├── benchmark.cpp/.h           # --bench dan CSV
│   ├── selftest.cpp/.h            # --test
│   └── types.h                    # CostVector, GridMap, bobot, konstanta
├── web/
│   ├── index.html                 # SPA: HUD, kanvas, panel, top bar
│   ├── app.js                     # generator peta, render, UI, API, validasi
│   ├── map.css                    # gaya, tema, responsif
│   ├── maps -> ../maps            # symlink agar peta mudah diakses browser
│   └── data/
│       ├── .gitkeep
│       └── map.json               # data lama/arahan; tidak dipakai app.js
├── tools/
│   ├── serve_web.py               # server statis + API ke C++
│   ├── view_map.py                # pratinjau ANSI peta
│   ├── export_map.js              # ekspor generator ke maps/map_01.txt
│   ├── make_label_illustrations.py# ilustrasi label untuk dokumen
│   ├── verify_f3_07.sh, verify_f3_15.sh
│   └── verify_f4_03.py, verify_f4_11.sh, verify_f4_14.py
├── tests/
│   ├── README.md                  # daftar test, build Debug/Release
│   ├── run_all.sh                 # configure/build/ctest
│   ├── test_f1_* ... test_f4_*    # test unit/integrasi/e2e
│   └── test_f4_13_fake.cpp        # executable palsu untuk jalur FAIL
├── utils/
│   └── json.hpp                   # header utilitas JSON (tidak include oleh
│                                 # source utama saat ini)
└── .semutcode/                    # metadata internal alat kerja (bukan app)
```

Beberapa catatan tree:

- `build/` dan `.cache/` diabaikan Git; jangan dijadikan sumber rujukan.
- `pareto-dijkstra` di root adalah hasil build/ salinan CMake; nama executable
  asli target `pareto-dijkstra`. `paretopath` adalah symlink.
- `web/maps` symlink ke `../maps` memastikan `/maps/map_01.txt` dapat diakses.
- `web/data/map.json` tidak dibaca `app.js`; jangan dijadikan sumber data utama.
- `utils/json.hpp` tidak di-include oleh sumber utama saat ini; JSON hasil
  dibuat `json_export.cpp`.
- `.semutcode/` adalah metadata alat pengembangan, bukan bagian aplikasi.

### 7.2 Penjelasan singkat direktori/file kunci

- `src/`: mesin dan antarmuka CLI. `main.cpp` adalah entri; `cli.cpp` validasi
  argumen; `generator.cpp` peta; `graph.cpp` representasi; `cost.cpp` operasi
  dominasi; `pareto.cpp` algoritma dan julukan; `dijkstra.cpp` pembanding;
  `compare.cpp` tabel; `json_export.cpp` output; `display.cpp` teks;
  `benchmark.cpp` dan `selftest.cpp` mode khusus.
- `web/`: satu SPA. `index.html` struktur; `app.js` logika dan peta;
  `map.css` gaya/responsif/tema. Tidak ada file build frontend.
- `maps/`: data input. Peta 100×100 untuk demo/benchmark, peta kecil uji, dan
  file corrupt untuk pengujian peladen/validasi.
- `tools/`: bridge server dan alat verifikasi/visualisasi. `serve_web.py` adalah
  satu-satunya komponen runtime non-C++ selain browser.
- `tests/`: test CTest dan skrip. `run_all.sh` adalah pintas build+test.
- `examples/`: hasil JSON contoh untuk pemuatan web.
- `LICENSE`: pemberitahuan hak cipta dan pembatasan penggunaan proprietary.
- `THIRD_PARTY_NOTICES.md`: atribusi dan teks lisensi komponen pihak ketiga.
- `USER_MANUAL_RAW.md`: draf Buku Panduan Pengguna; bagian lisensinya merujuk
  ke `LICENSE`.
- `docs/`: dokumentasi/laporan, bukan runtime aplikasi.

### 7.3 Konvensi dan artefak

- Koordinat: `row, col`, 0-based; baris 0 di atas, kolom 0 di kiri.
- Peta: header `width height` untuk CLI/loadMap; web boleh tanpa header tetapi
  harus 100×100.
- JSON hasil: `version: 1`, `status` sah, rute 1-based, path `[row,col]`.
- Benchmark: CSV comma-separated, start/goal dikutip, 5 repeat, 3 skenario.
- Aset web memakai query version `?v=20261212-9`; naikkan saat mengubah CSS/JS.
- Proyek proprietary: `LICENSE` mengatur hak cipta dan pembatasan penggunaan;
  `THIRD_PARTY_NOTICES.md` mencantumkan lisensi komponen pihak ketiga.
- File build/eksekusi/cache di-ignore; rujuk kode dan data sumber, bukan binary.
- Server hanya localhost; `/api/calculate` hanya GET; peta harus di allowlist.
