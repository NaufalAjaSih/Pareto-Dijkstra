# PARETOPATH — Pareto Dijkstra Pathfinding

PARETOPATH adalah aplikasi pencarian rute multi-objektif untuk peta grid
perkotaan. Algoritma **Pareto-Dijkstra** menghasilkan himpunan rute yang saling
menjadi kompromi antara empat kriteria: jarak, waktu, energi, dan biaya.
Aplikasi menyediakan **CLI C++** untuk mencari dan mengekspor hasil, serta **web
interaktif** untuk memvisualisasikan peta, memilih titik, dan melihat perbandingan
rute.

> **Status:** aplikasi siap digunakan. Fase pengembangan fungsional dan pengujian
> utama sudah lengkap. Dokumen laporan/slide dan gladi bersih masih dapat
> diperbarui sesuai kebutuhan presentasi.
>
> **Terakhir diperbarui:** 12 Desember 2026

![Contoh tampilan PARETOPATH](/Users/m2/Documents/code/c++/pareto-dijkstra-ta/docs/images/map_readme.png)

*Contoh: jalur aktif berwarna biru, pin titik awal hijau, pin titik tujuan merah,
dan tooltip koordinat.*

---

## 1. Apa yang bisa dilakukan PARETOPATH?

- Membaca peta grid berisi 7 tipe kotak: rintangan, jalan biasa, tol, arteri,
  kampung, jalan tikus, dan tanjakan.
- Menghitung semua rute Pareto-optimal untuk empat kriteria biaya.
- Menampilkan julukan rute, jumlah langkah, dan ringkasan biaya.
- Membandingkan hasil Pareto dengan Dijkstra biasa untuk setiap kriteria.
- Menandai rute yang hanya ditemukan oleh Pareto (`paretoOnlyCount`).
- Mengekspor hasil ke JSON yang dapat dimuat ulang di web.
- Menampilkan peta 100×100 dengan lapisan, kemacetan statis, marka, zebra,
  rambu, lampu, grid, dan overlay warna jenis kotak.
- Memilih titik awal/tujuan di peta, menandainya dengan pin, dan menampilkan
  tooltip koordinat.
- Menyajikan daftar rute default untuk rute perbandingan, serta opsi lihat semua
  rute.
- Menjalankan benchmark 20×20, 50×50, dan 100×100.
- Menjalankan self-test dan seluruh test CTest.

**Yang belum/tidak ada:** tidak ada akun/login, database, peran pengguna,
pembayaran, MQTT, pelacakan GPS, atau lalu lintas real-time. Kemacetan pada
peta demo adalah data statis hasil generator. Web juga tidak menyimpan hasil
secara permanen.

---

## 2. Coba cepat (sekitar 5 menit)

### 2.1 Prasyarat

- CMake 3.15+ dan kompiler C++17 (GCC/Clang/MSVC).
- Python 3 untuk menjalankan server web dan auto-calculation (diuji 3.13.7).
- Browser modern yang mendukung Canvas 2D dan Pointer Events.
- Tidak diperlukan database, `.env`, npm, atau pip untuk menjalankan aplikasi.

### 2.2 Build

**macOS / Linux:**

```bash
git clone https://github.com/NaufalAjaSih/Pareto-Dijkstra.git
cd Pareto-Dijkstra
cmake -S . -B build
cmake --build build -j
```

**Windows (MSYS2/MinGW atau Visual Studio):**

```bat
cmake -S . -B build
cmake --build build --config Release
```

Binary diikuti lokasi yang sesuai: `build\pareto-dijkstra.exe` atau
`build\Release\pareto-dijkstra.exe`. Server web dapat memilih binari ini secara
otomatis.

### 2.3 Jalankan server web

```bash
python3 tools/serve_web.py --port 8000 --binary ./build/pareto-dijkstra
```

Pada Windows bila `python3` tidak ada:

```powershell
py -3 tools\serve_web.py --port 8000
```

Lalu buka **http://localhost:8000/**.

Server default hanya mendengarkan `127.0.0.1` (localhost). Gunakan `--port 8001`
bila port 8000 dipakai. Bila binary sudah terdeteksi, flag `--binary` bisa
dihilangkan.

> Buka halaman melalui `http://localhost:8000/`, bukan `file://`, agar
> auto-calculation berjalan. Mode `file://` masih menampilkan peta dan dapat
> memuat `result.json`, tetapi pemanggilan API tidak berjalan.
>
> Jangan memakai `python3 -m http.server` sebagai pengganti server ini bila
> Anda membutuhkan auto-calculation; server itu hanya menyajikan file statis
> dan tidak memiliki endpoint `/api/calculate`.

### 2.4 Coba langsung di web

1. Pilih **Set Start**, lalu klik sel **(50, 20)** di peta.
2. Pilih **Set Goal**, lalu klik sel **(50, 22)**.
3. Biarkan web menghitung otomatis. Badge harus berubah menjadi **Siap**.
4. Buka panel **Rute**: muncul satu rute, empat pembanding Dijkstra, statistik
   label/waktu, dan catatan bahwa semua rute punya pasangan di Dijkstra.
5. Klik baris rute untuk melihat sorotan jalur biru.

Untuk melihat rute kompromi, gunakan `maps/map_02.txt`:

1. Buka panel **Legenda**, klik **Muat peta**, dan pilih `maps/map_02.txt`.
2. Jalankan CLI untuk membuat hasil (lihat 3.3):

   ```bash
   ./build/pareto-dijkstra --map maps/map_02.txt --start 50,15 --goal 50,85 \
     --out result_map02.json
   ```

3. Kembali ke web, klik **Muat result.json** di panel **Lapisan**, dan pilih
   `result_map02.json`.
4. Pilih **Rute 2 (Seimbang)** untuk melihat jalur kompromi. Panel perbandingan
   akan menunjukkan `Hanya ditemukan Pareto: 1 dari 3 rute Pareto`.

Contoh lain yang bisa dicoba:

| Peta | Awal → Tujuan | Hasil yang diharapkan |
|:-----|:-------------|:----------------------|
| `map_01.txt` | (50,20) → (50,22) | 1 rute, 4 single |
| `map_01.txt` | (62,70) → (28,31) | 25 rute; daftar default rute perbandingan 1 dan 25 |
| `map_02.txt` | (50,15) → (50,85) | 3 rute; 1 rute hanya Pareto |
| `uji_c_terpisah_8x6.txt` | (1,1) → (1,6) | `no_route` (cocok untuk CLI, bukan visualisasi web) |

Catatan: web hanya memvisualisasikan peta 100×100. Peta 8×6 seperti `uji_c`
dipakai untuk pengujian CLI/JSON, bukan untuk dimuat sebagai peta visual di web.

### 2.5 Tanpa server: pakai CLI saja

CLI tidak butuh server atau browser:

```bash
./build/pareto-dijkstra --map maps/map_01.txt --start 50,20 --goal 50,22 \
  --out result.json
```

Perintah ini menulis `result.json` dan mencetak ringkasan ke terminal. Bila
`--json` dipakai tanpa `--out`, JSON dicetak ke stdout dan ringkasan ke stderr.

---

## 3. Fitur dan cara pakai

### 3.1 Web: panel dan alur utama

Web adalah satu halaman dengan tiga drawer di kanan:

- **Rute** — daftar rute, perbandingan Dijkstra, statistik, dan trade-off.
- **Lapisan** — tampilan/penyembunyian lapisan peta, pemuatan peta 100×100, dan
  pemuatan `result.json`.
- **Legenda** — jenis kotak, jumlah sel, bobot, informasi peta, dan detail sel
  saat kursor menggaruk.

Alur umum:

1. Peta 100×100 dimuat otomatis (`maps/map_01.txt`).
2. Klik **Set Start**, lalu klik titik awal yang dapat dilewati.
3. Klik **Set Goal**, lalu klik titik tujuan.
4. Saat kedua titik terisi, web memanggil `/api/calculate` dan menampilkan hasil.
5. Buka **Rute** untuk melihat daftar. Default menampilkan rute yang terwakili
   hasil Dijkstra (maksimal empat rute); tekan **Lihat semua rute** bila perlu
   seluruh rute.
6. Klik satu rute untuk menyorot jalur di kanvas. Rute lain pada trade-off
   menampilkan kondisi redup.
7. Buka bagian **Perbandingan Rute** untuk melihat empat Dijkstra, statistik
   label/waktu, catatan rute terbaik, dan `paretoOnlyCount`.

Elemen penting:

- Jalur aktif berwarna **biru** (`#2563eb`) dengan casing putih agar kontras.
- Titik awal = pin hijau, titik tujuan = pin merah.
- Tooltip pin menampilkan `Titik Awal (row, col)` / `Tujuan (row, col)`.
- Zoom 1×–8×, drag untuk memindahkan, double-click untuk zoom, dan tombol
  **Pusatkan**.
- Tombol tema berubah antara terang dan gelap; pengaturan tidak disimpan setelah
  refresh.
- `Esc` menutup panel aktif.

Jika hasil JSON berasal dari peta berbeda dari peta yang tampil, web akan
menampilkan peringatan dan tidak menggambar jalur. Pastikan peta dan `result.json`
memakai peta yang sama.

### 3.2 Memuat `result.json` di web

1. Buka panel **Lapisan**.
2. Klik **Muat result.json**, lalu pilih file JSON hasil CLI.
3. Web memvalidasi struktur JSON. Bila valid dan peta cocok, titik awal/tujuan
   dan rute akan ditampilkan.
4. Bila ada peringatan (mis. peta berbeda), data tetap ditampilkan dengan badge
   “Dimuat, cek peringatan”.

File contoh tersedia di `examples/result_tiny.json` dan
`examples/result_noroute.json`. `result.json` di root juga contoh hasil.

### 3.3 CLI: menu interaktif

Jalankan:

```bash
./build/pareto-dijkstra
```

Menu:

```text
1. Muat peta
2. Tampilkan peta
3. Info graf
4. Cari rute
5. Cari rute dan ekspor JSON
0. Keluar
```

Contoh alur:

1. Pilih `1`, masukkan `maps/tiny_10x10.txt`.
2. Pilih `4`, masukkan baris/kolom awal `4`, `1` dan tujuan `4`, `8`.
3. Tampilkan detail rute, tabel ringkas, statistik, dan tabel Dijkstra vs Pareto.
4. Pilih `0` untuk keluar.

Menu `5` meminta titik dan nama file JSON (kosong = `result.json`).

### 3.4 CLI: mode baris perintah

| Mode | Contoh |
|:-----|:-------|
| Cari rute + tulis JSON | `./build/pareto-dijkstra --map maps/tiny_10x10.txt --start 4,1 --goal 4,8 --out result.json` |
| JSON ke stdout | `./build/pareto-dijkstra --map maps/tiny_10x10.txt --start 4,1 --goal 4,8 --json` |
| File dan stdout sekaligus | tambahkan `--json` bersama `--out` |
| Tabel Dijkstra vs Pareto | `./build/pareto-dijkstra --compare --map maps/map_02.txt --start 50,15 --goal 50,85` |
| Benchmark | `./build/pareto-dijkstra --bench` (menulis `benchmark.csv`) |
| Self-test | `./build/pareto-dijkstra --test` |

Koordinat dapat ditulis `r,c` atau dua argumen terpisah (`--start 4 1`), dengan
baris lalu kolom, 0-based, dan batas 0–99.

Catatan:

- `--help` tidak dikenali; perintah yang salah akan menampilkan pemakaian dan
  keluar dengan kode 1.
- `--compare` hanya menampilkan tabel, tidak menulis JSON.
- `--bench` menjalankan tiga skenario lima kali dan menulis CSV. Bila salah satu
  skenario gagal, CSV dibuang dan keluar kode 1.
- `--test` menjalankan self-test inti Fase 4 dan keluar 0 bila semua lulus.

---

## 4. Format peta dan JSON

### 4.1 Peta teks

Format CLI:

```text
100 100
##########################################################
...grid 100 baris...
```

- Baris pertama: `<lebar> <tinggi>`.
- Setelah itu tepat `tinggi` baris, masing-masing `lebar` karakter.
- Koordinat `baris,kolom`, 0-based; baris 0 di atas, kolom 0 di kiri.
- Karakter: `#` rintangan, `.` jalan biasa, `T` tol, `A` arteri, `K` kampung,
  `S` jalan tikus, `U` tanjakan.

Bobot satu sel:

| Karakter | Jarak (km) | Waktu (mnt) | Energi (Wh) | Biaya (Rp) |
|:--------:|-----------:|------------:|------------:|-----------:|
| `.` | 1.0 | 1.5 | 110 | 800 |
| `T` | 1.0 | 0.75 | 85 | 1500 |
| `A` | 1.0 | 1.0 | 95 | 1100 |
| `K` | 1.0 | 2.4 | 130 | 700 |
| `S` | 1.0 | 3.0 | 150 | 600 |
| `U` | 1.0 | 2.0 | 180 | 1000 |
| `#` | — | — | — | — |

Web hanya menerima peta 100×100; header `100 100` boleh ada atau tidak. CLI
memerlukan header dan dapat membaca peta berukuran lain.

### 4.2 JSON hasil

Struktur utama:

Ilustrasi ringkas (satu single ditampilkan; file lengkap memiliki empat single):

```json
{
  "version": 1,
  "status": "ok",
  "map": { "file": "tiny_10x10.txt", "width": 10, "height": 10 },
  "start": { "row": 4, "col": 1 },
  "goal": { "row": 4, "col": 8 },
  "stats": {
    "labelsCreated": 120,
    "labelsPruned": 45,
    "timeMs": 0.3,
    "truncated": false
  },
  "routes": [
    {
      "index": 1,
      "nickname": "Terpendek, Paling Hemat Energi",
      "total": { "distance": 7, "time": 10.5, "energy": 935, "cost": 7100 },
      "steps": 7,
      "path": [[4, 1], [4, 2], [4, 3], [4, 4], [4, 5], [4, 6], [4, 7], [4, 8]]
    }
  ],
  "singles": [
    { "criterion": "distance", "total": { "distance": 7, "time": 10.5, "energy": 935, "cost": 7100 }, "matchesRoute": 1 }
  ],
  "paretoOnlyCount": 0
}
```

`status` bisa `ok`, `no_route`, atau `truncated`. `matchesRoute` adalah nomor
rute 1-based atau `null`. Panduan lengkap validasi JSON ada di
`USER_MANUAL_RAW.md` bagian 6.

### 4.3 Peta yang tersedia

| Peta | Ukuran | Keterangan |
|:-----|:------:|:-----------|
| `map_01.txt` | 100×100 | peta demo utama |
| `map_02.txt` | 100×100 | peta rute kompromi |
| `tiny_10x10.txt` | 10×10 | peta uji 3 rute |
| `uji_a_lurus_10x6.txt` | 10×6 | jalur lurus |
| `uji_b_dua_jalur_10x7.txt` | 10×7 | dua jalur beda jenis |
| `uji_c_terpisah_8x6.txt` | 8×6 | tanpa jalur |
| `f4_01`–`f4_06` | 7×7–8×8 | peta uji F4 |
| `f4_bench_20x20.txt` | 20×20 | benchmark |
| `f4_bench_50x50.txt` | 50×50 | benchmark |

Detail peta dan hasil contoh ada di `maps/README.md`.

---

## 5. Pengujian dan benchmark

### 5.1 Jalankan test

```bash
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
```

Kondisi yang diharapkan: **38/38 test lulus** pada build Debug. Self-test inti:

```bash
./build/pareto-dijkstra --test
```

Mengharapkan **9 PASS, 0 FAIL, 0 SKIP**.

Skrip verifikasi tambahan:

```bash
python3 tools/verify_f4_03.py ./build/pareto-dijkstra
./tools/verify_f4_11.sh
python3 tools/verify_f4_14.py ./build/pareto-dijkstra
```

Test F4-07/09/10/12/13 memakai pengecekan eksplisit; test lama masih bisa memakai
`assert`, sehingga untuk validasi full suite gunakan build Debug. Lihat
`tests/README.md`.

### 5.2 Ringkasan benchmark

Data dari `benchmark.csv` (build Debug Windows, 11 Desember 2026):

| Peta | Ukuran | Waktu Pareto | Label | Rute Pareto | Dijkstra 4 kriteria |
|:-----|:------:|------------:|------:|------------:|--------------------:|
| `f4_bench_20x20.txt` | 20×20 | 0,283 ms | 369 | 8 | 0,203 ms |
| `f4_bench_50x50.txt` | 50×50 | 28,234 ms | 14.358 | 64 | 1,246 ms |
| `map_01.txt` | 100×100 | 683,474 ms | 132.379 | 273 | 5,021 ms |

Waktu bergantung mesin dan build; jumlah rute/label deterministik. Analisis
lengkap ada di `docs/laporan/BENCHMARK_F4.md`.

---

## 6. Struktur proyek

```text
├── CMakeLists.txt
├── LICENSE
├── THIRD_PARTY_NOTICES.md
├── USER_MANUAL_RAW.md
├── README.md
├── benchmark.csv
├── pareto-dijkstra              # binary build
├── paretopath -> pareto-dijkstra
├── src/                         # mesin C++, CLI, JSON, benchmark, selftest
├── web/                         # SPA: index.html, app.js, map.css
│   └── maps -> ../maps          # symlink agar peta mudah diakses browser
├── maps/                        # peta input dan peta uji
├── tools/                       # server web, verifikasi, visualisasi peta
├── tests/                       # test CTest
├── examples/                    # contoh result.json
└── docs/                        # laporan, manual, tangkapan layar
```

- `web/` tidak memerlukan build frontend; file HTML/CSS/JS langsung digunakan.
- `tools/serve_web.py` adalah server statis + jembatan `/api/calculate` ke binary
  C++. Server tidak menghitung rute sendiri.
- `tools/export_map.js` hanya untuk mengekspor generator peta ke
  `maps/map_01.txt` dan memerlukan Node; tidak diperlukan untuk menjalankan
  aplikasi.

---

## 7. Troubleshooting singkat

| Masalah | Solusi |
|:--------|:-------|
| Web tidak terbuka | Pastikan server berjalan dan buka `http://localhost:8000/` |
| Auto-calculation tidak tersambung | Jalankan `tools/serve_web.py`; buka melalui HTTP, bukan `file://` |
| Port 8000 dipakai | Jalankan dengan `--port 8001` |
| Server tidak menemukan binary | Build dulu atau pakai `--binary <path>`; di Windows pakai `build/Release/pareto-dijkstra.exe` |
| `Peta tidak diizinkan` | Peta kustom tidak ada di allowlist server; gunakan peta daftar atau muat `result.json` |
| Peta JSON berbeda dengan peta tampil | Muat peta dan hasil yang sama; web hanya memvisualisasikan peta 100×100 |
| `Tidak valid` / `Gagal dibaca` | Periksa JSON; hasilkan ulang dengan CLI `--json`/`--out` |
| Daftar “Tanpa rute” | Tidak ada jalur; periksa titik/peta. `no_route` adalah hasil sah |
| “Terpotong” | Pencarian mencapai batas `MAX_LABELS`; gunakan peta/koridor lebih sederhana atau build Release |
| Web tampak lama | Hard reload; naikkan versi `?v=` di `web/index.html` bila sedang mengembangkan |

---

## 8. Dokumentasi

- `USER_MANUAL_RAW.md` — draf Buku Panduan Pengguna (instalasi, fitur, validasi,
  troubleshooting, struktur proyek).
- `docs/laporan/BAB_4.md` — bab pengujian Fase 4.
- `docs/laporan/BENCHMARK_F4.md` — metode dan analisis benchmark.
- `docs/laporan/UJI_F4_05.md` — bukti pengujian auto-calculation web.
- `maps/README.md` — dokumentasi peta dan hasil contoh.
- `tests/README.md` — daftar test dan catatan build Debug/Release.

`USER_MANUAL_RAW.md` masih berupa raw/draft; gunakan sebagai sumber utama saat
menyusun buku panduan final.

---

## 9. Lisensi

Proyek ini **proprietary dan tutup (All Rights Reserved)**, bukan lisensi terbuka.

Hak cipta © **2026 Kelompok 5 TRSE 2026 OFF C**. Perlindungan mencakup kode
sumber orisinal, kompilasi struktur data, desain antarmuka, dan dokumentasi
panduan pengguna. Tanpa izin tertulis, dilarang menyalin, memodifikasi,
mendistribusikan, menerbitkan ulang, atau menggunakan sebagian/seluruh isi untuk
tujuan komersial maupun non-komersial.

Pengecualian terbatas diberikan kepada dosen penguji, tim penilai akademik, dan
pemeriksa pendaftaran Hak Cipta (DJKI) semata-mata untuk pengujian, evaluasi,
dan verifikasi program. Perangkat lunak disediakan apa adanya (AS IS) tanpa
jaminan. Komponen pihak ketiga tunduk pada lisensinya masing-masing.

Lihat `LICENSE` untuk ketentuan penuh dan `THIRD_PARTY_NOTICES.md` untuk
atribusi lisensi nlohmann/json, Tailwind CSS, font Outfit, dan komponen lain.
