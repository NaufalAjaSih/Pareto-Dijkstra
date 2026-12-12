# BAB 4 — Pengujian

Bab ini menjelaskan pengujian sistem Pareto Dijkstra dari level unit sampai
demo web. Pengujian tidak hanya memeriksa apakah program berjalan, tetapi juga
apakah hasil Pareto **sama dengan brute force** pada peta kecil, apakah
**Dijkstra biasa benar-benar terwakili** di himpunan Pareto, apakah **kasus tepi**
ditangani dengan aman, dan seberapa besar **biaya komputasi** algoritma ini
dibanding Dijkstra satu kriteria.

Seluruh angka pada bab ini berasal dari eksekusi nyata di mesin pengembang,
bukan perkiraan. Perintah dan berkas bukti dicantumkan agar hasilnya dapat
diulang.

> **Catatan pembacaan:** jumlah rute dan jumlah label bersifat deterministik
> sehingga harus sama di mesin mana pun. Waktu (`timeMs`) bergantung pada
> perangkat, build, dan beban sistem, sehingga hanya dipakai untuk melihat
> tren, bukan sebagai nilai mutlak.

---

## 4.1 Tujuan Pengujian

| # | Tujuan | Bukti utama |
|---|--------|-------------|
| 1 | Memastikan fungsi dominasi Pareto benar, termasuk batas `EPSILON`. | F4-08, `src/selftest.cpp` |
| 2 | Memastikan hasil Pareto Dijkstra sama dengan enumerasi brute force pada peta kecil. | F4-07, `tests/test_f4_07.cpp` |
| 3 | Memastikan kasus tepi tidak membuat program crash atau memberi hasil menyesatkan. | F4-09, `tests/test_f4_09.cpp` |
| 4 | Memastikan rute terbaik tiap kriteria dari Dijkstra biasa terwakili di Pareto. | F4-10, `tests/test_f4_10.cpp`, `--compare` |
| 5 | Memastikan CLI, JSON, server, dan web memberi hasil yang konsisten. | F4-01, F4-02, F4-03, F4-14 |
| 6 | Mengukur waktu dan jumlah label untuk melihat biaya algoritma multi-kriteria. | F4-12, F4-15, `benchmark.csv` |
| 7 | Menyediakan bukti yang dapat diulang untuk sidang/demo. | `--test`, CTest, skrip verifikasi |

---

## 4.2 Lingkungan dan Alat Uji

### 4.2.1 Lingkungan pengujian fungsional

| Komponen | Nilai |
|----------|-------|
| Sistem operasi | macOS 26.5.2 (arm64) |
| Kompiler | Apple clang 17.0.0 |
| CMake | 4.5.1 |
| Python | 3.13.7 |
| Build | CMake **Debug** (`-g`, tanpa optimasi) |
| Browser | Chromium (lewat server lokal) |
| Peta uji | `maps/f4_01`–`f4_06`, `f4_bench_20x20`, `f4_bench_50x50`, `tiny_10x10`, `map_01`, `map_02`, `uji_c_terpisah_8x6` |

### 4.2.2 Lingkungan pengukuran benchmark

| Komponen | Nilai |
|----------|-------|
| Sistem operasi | Windows |
| Kompiler | g++ 16.1.0 (MSYS2) |
| Build | CMake **Debug** (tanpa optimasi) |
| Tanggal pengukuran | 11 Desember 2026 |
| Sumber angka | `benchmark.csv` dari `pareto-dijkstra --bench` |

Benchmark sengaja dijalankan pada build Debug agar angka yang dilaporkan
konsisten dengan build yang dipakai saat demo. Build Release akan lebih cepat,
tetapi perbandingan antar-ukuran peta tetap menunjukkan tren yang sama.

### 4.2.3 Perintah pengujian

```bash
# Build dan seluruh test otomatis
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure

# Mode self-test Fase 4 (tanpa file peta eksternal)
./build/pareto-dijkstra --test

# Verifikasi server, peta uji, dan kesamaan API vs CLI
python3 tools/verify_f4_03.py
./tools/verify_f4_11.sh
python3 tools/verify_f4_14.py

# Benchmark
./build/pareto-dijkstra --bench benchmark.csv
```

---

## 4.3 Peta dan Skenario Uji

### 4.3.1 Peta kecil untuk verifikasi brute force

Peta-peta ini dibuat khusus agar jumlah rute Pareto-nya dapat dihitung ulang
dengan enumerasi seluruh jalur. Karakter mengikuti `src/types.h`: `#` rintangan,
`.` jalan biasa, `T` tol, `K` kampung, `S` sedang, `A` aspal/alternatif, dan `U`
jalan khusus pada peta campuran.

| Peta | Ukuran | Karakteristik | Awal → Tujuan | Rute Pareto |
|:-----|:------:|:--------------|:-------------:|------------:|
| `f4_01_rintangan_8x8.txt` | 8×8 | Banyak rintangan, dua koridor berliku | (1,1) → (6,6) | 3 |
| `f4_02_tol_8x8.txt` | 8×8 | Banyak tol; jalur tol vs jalur kampung murah | (1,1) → (6,6) | 2 |
| `f4_03_sempit_7x7.txt` | 7×7 | Jalan sempit satu sel; serpentin vs lurus | (1,1) → (5,5) | 2 |
| `f4_04_buntu_8x6.txt` | 8×6 | Jalan utama dengan cul-de-sac | (1,1) → (5,4) | 1 |
| `f4_05_koridor_8x8.txt` | 8×8 | Tiga koridor dengan banyak kompromi | (1,1) → (6,6) | 9 |
| `f4_06_no_jalur_8x8.txt` | 8×8 | Dua area sengaja dipisahkan rintangan | (1,1) → (6,6) | 0 |

Peta `f4_06` dipakai untuk memastikan status `no_route` muncul di inti
algoritma, bukan hanya di lapisan CLI.

### 4.3.2 Peta pendukung

| Peta | Ukuran | Dipakai untuk |
|:-----|:------:|:--------------|
| `tiny_10x10.txt` | 10×10 | Angka acuan tiga rute (sama dengan Bab 3) |
| `map_01.txt` | 100×100 | Peta demo web dan benchmark 100×100 |
| `map_02.txt` | 100×100 | Rute kompromi (`paretoOnlyCount > 0`) |
| `uji_c_terpisah_8x6.txt` | 8×6 | Status `no_route` end-to-end |
| `f4_bench_20x20.txt` | 20×20 | Benchmark skala kecil |
| `f4_bench_50x50.txt` | 50×50 | Benchmark skala menengah |

### 4.3.3 Skenario utama

| # | Skenario | Peta | Awal → Tujuan | Yang diperiksa |
|---|----------|------|:-------------:|----------------|
| 1 | Rute multi-kriteria | `tiny_10x10` | (4,1) → (4,8) | 3 rute, `paretoOnlyCount = 0` |
| 2 | Rute kompromi | `map_02` | (50,15) → (50,85) | 3 rute, `paretoOnlyCount = 1` |
| 3 | Peta besar | `map_01` | (62,70) → (28,31) | 25 rute, JSON valid, web menyorot jalur |
| 4 | Tanpa jalur | `uji_c_terpisah_8x6` | (1,1) → (1,6) | `status = no_route`, `routes = []` |
| 5 | Peta campuran | 3×3 `.UU/.#U/...` | (0,0) → (2,2) | Dijkstra jarak tidak ada di Pareto |
| 6 | Awal = tujuan | 3×3 terbuka | (1,1) → (1,1) | 1 rute, biaya nol |
| 7 | Rute identik | 3×3 `.../.#./...` | (0,0) → (2,2) | Dua jalur berbiaya sama menjadi 1 rute |

---

## 4.4 Hasil Tes Otomatis

### 4.4.1 Ringkasan CTest

Seluruh test Fase 1–4 dijalankan lewat CTest pada build Debug:

| Keterangan | Hasil |
|------------|-------|
| Jumlah test | 38 |
| Lulus | 38 |
| Gagal | 0 |
| Persentase | 100% |
| Total waktu | 5,43 detik (eksekusi terakhir; waktu dapat bervariasi antar-mesin) |

Test Fase 4 yang tercakup: `test_f4_01`, `test_f4_02`, `test_f4_07`, `test_f4_09`,
`test_f4_10`, `test_f4_12`, `test_f4_13`, dan `test_f4_14`. Beberapa test lama
masih memakai `assert`, sehingga pada build Release pemeriksaan tersebut bisa
hilang; test Fase 4 yang baru memakai pengecekan eksplisit agar tetap berjalan
di Debug maupun Release (`tests/README.md`).

### 4.4.2 Mode `--test`

Mode `--test` mengumpulkan pemeriksaan inti Fase 4 dalam satu perintah. Keluaran
nyata dari `./build/pareto-dijkstra --test`:

```text
=== Self Test Fase 4 ===
[PASS] F4-08 dominasi dasar (6 kasus)
[PASS] F4-08 batas EPSILON (4 kasus)
[PASS] F4-09 awal sama dengan tujuan
[PASS] F4-09 titik rintangan / luar peta
[PASS] F4-09 tidak ada jalur
[PASS] F4-09 tujuan terkurung rintangan
[PASS] F4-09 dua rute bernilai identik
[PASS] F4-10 rute Dijkstra terwakili di himpunan Pareto
[PASS] F4-07 brute force cocok dengan Pareto + kasus tepi

Ringkasan: 9 PASS, 0 FAIL, 0 SKIP
```

Exit code `0` menandakan seluruh pemeriksaan lulus. Mode ini sengaja tidak
membaca file peta eksternal agar bisa dijalankan kapan saja, termasuk saat
gladi bersih.

### 4.4.3 Pengujian fungsi dominasi (F4-08)

Fungsi `dominates` dan `weaklyDominates` diuji dengan dua kelompok kasus:

| Kelompok | Kasus | Harapan | Hasil |
|----------|-------|---------|:-----:|
| Dominasi dasar | Vektor (1,1,1,1) vs (2,2,2,2) | Vektor pertama mendominasi | PASS |
| Dominasi dasar | Kebalikannya | Tidak mendominasi | PASS |
| Dominasi dasar | (1,2,3,4) vs (4,3,2,1) | Saling trade-off, tidak mendominasi | PASS |
| Dominasi dasar | Dua vektor identik | Tidak mendominasi ketat | PASS |
| Dominasi dasar | Vektor identik dengan `weaklyDominates` | Dianggap weakly dominate | PASS |
| Dominasi dasar | (1,2,1,1) vs (1,1,1,1) | Tidak weakly dominate karena ada kriteria lebih buruk | PASS |
| Batas `EPSILON` | Selisih 5×10⁻¹⁰ | Dianggap sama; tidak mendominasi ketat | PASS |
| Batas `EPSILON` | Selisih 5×10⁻¹⁰ dengan `weaklyDominates` | Dianggap weakly dominate | PASS |
| Batas `EPSILON` | Selisih 1×10⁻⁸ | Dianggap berbeda; mendominasi | PASS |
| Batas `EPSILON` | Kebalikan selisih 1×10⁻⁸ | Tidak weakly dominate | PASS |

Hasil ini penting karena seluruh pemangkasan label bergantung pada kedua fungsi
tersebut. Kesalahan kecil di perbandingan `EPSILON` dapat membuat rute yang
seharusnya dominan tetap tersimpan, atau sebaliknya rute sah terbuang.

### 4.4.4 Pengujian kasus tepi (F4-09)

`tests/test_f4_09.cpp` menguji 14 pemeriksaan eksplisit. Semua lulus:

| # | Kasus | Masukan | Harapan | Hasil |
|---|-------|---------|---------|:-----:|
| 1 | Awal sama dengan tujuan | 3×3 terbuka, (1,1) → (1,1) | 1 rute berisi satu titik, biaya nol | PASS |
| 2 | Peta satu kotak | 1×1, (0,0) → (0,0) | 1 rute, biaya nol | PASS |
| 3 | Tujuan terkurung | Labirin 7×7, (1,1) → (3,3) | 0 rute | PASS |
| 4 | Awal terkurung | Labirin 7×7, (3,3) → (1,1) | 0 rute | PASS |
| 5 | Tujuan di rintangan | 5×5, tujuan (2,2) = `#` | 0 rute | PASS |
| 6 | Awal di rintangan | 5×5, awal (2,2) = `#` | 0 rute | PASS |
| 7 | Tujuan di luar peta (kiri) | kolom −1 | 0 rute | PASS |
| 8 | Tujuan di luar peta (kanan) | kolom 5 pada peta lebar 5 | 0 rute | PASS |
| 9 | Tujuan di luar peta (bawah) | baris 5 pada peta tinggi 5 | 0 rute | PASS |
| 10 | Tujuan di luar peta (atas) | baris −1 | 0 rute | PASS |
| 11 | Awal di luar peta | baris −1 | 0 rute | PASS |
| 12 | Dua area terpisah | 5×3 dengan kolom rintangan | 0 rute | PASS |
| 13 | Dua jalur biaya identik | 3×3 `.../.#./...` | 1 rute setelah deduplikasi | PASS |
| 14 | CLI `no_route` | Tujuan terkurung, `--json` | `status = no_route`, `routes = []`, `paretoOnlyCount = 0`, exit 0 | PASS |

Pemeriksaan tambahan memastikan rute pada kasus 13 benar-benar berbiaya
(4 km, 6 menit, 440 Wh, Rp3.200) dan terdiri dari 5 titik. Artinya deduplikasi
tidak membuang jalur yang sah, hanya menggabungkan jalur dengan vektor biaya
yang sama.

### 4.4.5 Brute force versus Pareto Dijkstra (F4-07)

Kebenaran algoritma utama diuji dengan membandingkan **kumpulan vektor biaya**
hasil Pareto Dijkstra dan hasil enumerasi seluruh jalur (DFS). Perbandingan
memakai vektor biaya, bukan urutan jalur, karena dua jalur berbeda bisa memiliki
biaya identik dan keduanya sah.

| Peta | Awal → Tujuan | Rute Pareto | Rute brute force | Kumpulan biaya | Hasil |
|:-----|:-------------:|------------:|-----------------:|:--------------:|:-----:|
| `f4_01_rintangan_8x8` | (1,1) → (6,6) | 3 | 3 | Sama | PASS |
| `f4_02_tol_8x8` | (1,1) → (6,6) | 2 | 2 | Sama | PASS |
| `f4_03_sempit_7x7` | (1,1) → (5,5) | 2 | 2 | Sama | PASS |
| `f4_04_buntu_8x6` | (1,1) → (5,4) | 1 | 1 | Sama | PASS |
| `f4_05_koridor_8x8` | (1,1) → (6,6) | 9 | 9 | Sama | PASS |
| `f4_06_no_jalur_8x8` | (1,1) → (6,6) | 0 | 0 | Sama (kosong) | PASS |
| 3×3 `.../.#./...` | (0,0) → (2,2) | 1 | 1 | Sama | PASS |
| 3×3 terbuka | (1,1) → (1,1) | 1 | 1 | Sama, biaya nol | PASS |
| 5×3 terpisah | (0,0) → (0,4) | 0 | 0 | Sama (kosong) | PASS |

Keluaran nyata `./build/test_f4_07`:

```text
[PASS] maps/f4_01_rintangan_8x8.txt (3 rute)
[PASS] maps/f4_02_tol_8x8.txt (2 rute)
[PASS] maps/f4_03_sempit_7x7.txt (2 rute)
[PASS] maps/f4_04_buntu_8x6.txt (1 rute)
[PASS] maps/f4_05_koridor_8x8.txt (9 rute)
[PASS] maps/f4_06_no_jalur_8x8.txt (0 rute)
Semua test F4-07 lolos
```

Test ini juga memeriksa batas `maxPaths` pada brute force: `maxPaths = 1` harus
menandai hasil terpotong tetapi tetap menyimpan jalur pertama, sedangkan
`maxPaths = 0` harus kosong dan terpotong. Keduanya lulus. Dengan demikian,
kesamaan hasil bukan karena brute force diam-diam berhenti lebih awal.

### 4.4.6 Perbandingan Dijkstra biasa versus Pareto (F4-10)

Pengujian ini menjawab pertanyaan: **apakah rute terbaik tiap kriteria dari
Dijkstra biasa selalu ada di himpunan Pareto?** Jawabannya ya, dan bila status
menunjukkan `tidak cocok`, artinya nilai kriteria kebetulan sama tetapi jalur
utamanya berbeda atau didominasi.

#### Peta campuran 3×3

Peta `.UU/.#U/...` dari (0,0) ke (2,2) memberi keluaran nyata:

```text
=== Perbandingan Dijkstra Biasa vs Pareto ===
Kriteria            Terbaik Dijkstra          Terbaik Pareto  Status
------------------------------------------------------------------------------
Jarak                        4.00 km                 4.00 km  tidak cocok
Waktu                       6.00 mnt                6.00 mnt  cocok
Energi                     440.00 Wh               440.00 Wh  cocok
Biaya                    3200.00 Rp              3200.00 Rp  cocok
```

Baris **Jarak** bertanda `tidak cocok` walaupun angkanya sama. Ini bukan bug:
Dijkstra jarak memilih jalur lewat `U` yang lebih pendek, sedangkan jalur itu
didominasi pada kriteria lain sehingga tidak masuk himpunan Pareto. Nilai
minimum jarak tetap 4 km karena ada rute Pareto lain dengan jarak yang sama.
Status ini justru menunjukkan bahwa tabel pembanding membaca **jalur**, bukan
hanya angka minimum.

#### Peta `map_02.txt` (50,15) → (50,85)

```text
Kriteria            Terbaik Dijkstra          Terbaik Pareto  Status
------------------------------------------------------------------------------
Jarak                       70.00 km                70.00 km  cocok
Waktu                      52.50 mnt               52.50 mnt  cocok
Energi                    5950.00 Wh              5950.00 Wh  cocok
Biaya                    66900.00 Rp             66900.00 Rp  cocok
```

Keempat hasil Dijkstra terwakili di Pareto. Rute kompromi tetap ada sebagai
rute tambahan, sehingga `paretoOnlyCount = 1`.

#### Peta `map_01.txt` (62,70) → (28,31)

```text
Kriteria            Terbaik Dijkstra          Terbaik Pareto  Status
------------------------------------------------------------------------------
Jarak                       73.00 km                73.00 km  cocok
Waktu                       73.00 mnt               73.00 mnt  cocok
Energi                    6935.00 Wh              6935.00 Wh  cocok
Biaya                    52600.00 Rp             52600.00 Rp  cocok
```

Keluaran `./build/test_f4_10`:

```text
[PASS] tabel mixed: Jarak tidak cocok, nilai kriteria sama
[PASS] tabel semua single Pareto: semua cocok
[PASS] tabel no_route
[PASS] CLI --compare peta mixed
[PASS] CLI --compare no_route
Semua test F4-10 lolos
```

Peta tanpa jalur juga diuji: mode `--compare` harus menampilkan pesan
“Tidak ada jalur” dan tetap keluar dengan kode 0, bukan crash.

---

## 4.5 Pengujian CLI, JSON, Server, dan Web

### 4.5.1 Argumen CLI dan keluaran JSON (F4-01, F4-02)

| Yang diuji | Perilaku yang diharapkan | Hasil |
|------------|--------------------------|:-----:|
| `--start`/`--goal` bentuk `r,c` | Diterima | PASS |
| `--start`/`--goal` dua argumen terpisah | Diterima | PASS |
| Koordinat di luar 0..99 | Ditolak, exit code 1, tidak menulis file | PASS |
| Format koordinat salah | Ditolak dengan pesan jelas | PASS |
| Argumen kurang/duplikat/tidak dikenal | Ditolak | PASS |
| `--json` | JSON murni ke stdout, log ke stderr | PASS |
| `--json` + `--out` | Isi file dan stdout identik | PASS |

Keluaran `./build/test_f4_01 ./build/pareto-dijkstra` dan
`./build/test_f4_02 ./build/pareto-dijkstra` sama-sama berakhir dengan
“Semua test F4-01 lolos” dan “Semua test F4-02 lolos”.

### 4.5.2 Server dan API (F4-03, F4-04)

Server dijalankan dengan satu perintah:

```bash
python3 tools/serve_web.py --port 8000 --binary ./build/pareto-dijkstra
```

`tools/verify_f4_03.py` memeriksa penyajian halaman web dan endpoint
`GET /api/calculate`, termasuk input salah. Hasil:

```text
SELESAI: server F4-03 dan endpoint /api/calculate lolos.
```

Server memilih binari yang sesuai (`build/pareto-dijkstra` atau
`build/Release/pareto-dijkstra.exe` di Windows), sehingga perintah yang sama
dapat dipakai di kedua sistem.

### 4.5.3 Kesamaan hasil API dan CLI (F4-14)

`tools/verify_f4_14.py` membandingkan JSON dari API dengan JSON dari CLI untuk
lima pasangan titik. Seluruh isi JSON dibandingkan, kecuali `stats.timeMs` yang
memang berbeda karena waktu eksekusi tidak deterministik.

| Skenario | Status | Rute | Singles | Hanya Pareto | Hasil |
|----------|:------:|-----:|--------:|-------------:|:-----:|
| `tiny_10x10` 3 rute | ok | 3 | 4 | 0 | Identik |
| `tiny_10x10` awal = tujuan | ok | 1 | 4 | 0 | Identik |
| `map_02` 3 rute | ok | 3 | 4 | 1 | Identik |
| `f4_05` 9 rute | ok | 9 | 4 | 7 | Identik |
| `uji_c` tanpa jalur | no_route | 0 | 0 | 0 | Identik |

Ringkasan skrip: **5 pasangan API vs CLI identik (kecuali `stats.timeMs`)**.
Ini membuktikan web tidak menghitung ulang dengan logika berbeda; web hanya
menampilkan hasil binari C++ yang sama.

### 4.5.4 Validasi peta uji (F4-11)

`tools/verify_f4_11.sh` memeriksa bahwa delapan peta uji dapat dimuat dan
memberi hasil yang diharapkan:

| Peta | Status | Rute | Hanya Pareto | Label |
|:-----|:------:|-----:|-------------:|------:|
| `f4_01_rintangan_8x8` | ok | 3 | 1 | 33 |
| `f4_02_tol_8x8` | ok | 2 | 0 | 21 |
| `f4_03_sempit_7x7` | ok | 2 | 0 | 17 |
| `f4_04_buntu_8x6` | ok | 1 | 0 | 11 |
| `f4_05_koridor_8x8` | ok | 9 | 7 | 68 |
| `f4_06_no_jalur_8x8` | no_route | 0 | 0 | 12 |
| `f4_bench_20x20` | ok | 8 | 5 | 369 |
| `f4_bench_50x50` | ok | 64 | 62 | 14.358 |

### 4.5.5 Demo web end-to-end (F4-05, F4-06, lanjutan Fase 3)

Web memuat `maps/map_01.txt` otomatis, lalu pengguna memilih titik awal dan
tujuan. Setelah keduanya terisi, web memanggil `/api/calculate` dan menampilkan
badge status, tabel rute, perbandingan Dijkstra, serta statistik pencarian.

Skenario yang diuji pada tampilan final:

| Skenario | Hasil yang teramati |
|----------|---------------------|
| (62,70) → (28,31) | 25 rute Pareto; daftar default “Rute Perbandingan” berisi rute 1 dan 25 (“2 dari 25”); jalur biru; pin hijau/merah; tooltip benar |
| (43,60) → (65,34) | 8 rute Pareto; daftar default berisi rute 1, 4, dan 8 (“3 dari 8”) |
| (50,20) → (50,22) | 1 rute, 4 pembanding, 7 label, tanpa peringatan (bukti F4-05) |
| Peta `map_02` | 3 rute; rute kompromi dapat dipilih dan disorot biru |
| Peta `uji_c` | Badge “Tanpa rute” dan pesan “Tidak ada jalur untuk titik ini.” |
| Klik “Semua Rute” | Daftar diperluas ke seluruh rute Pareto, lalu kembali ke rute perbandingan saat ditutup |

Perubahan tampilan yang ikut diverifikasi:

- Jalur aktif berwarna **biru** (`#2563eb`) dengan garis putih tipis agar tetap
  kontras di jalan terang maupun tema gelap. Sorotan sel jalur juga biru muda.
- Titik awal berupa **ikon peta (pin) hijau**, titik tujuan **pin merah**,
  keduanya berukuran tetap di layar dan memiliki lubang putih di tengah.
- **Tooltip** muncul saat kursor diarahkan ke pin, berisi label dan koordinat,
  misalnya `Titik Awal (62, 70)` dan `Titik Tujuan (28, 31)`. Tooltip pindah ke
  bawah pin bila terlalu dekat tepi atas, dan hilang saat kursor menjauh, peta
  digeser, atau hasil baru dimuat.
- Tema terang dan gelap sama-sama diperiksa; tidak ada error di konsol browser.
- Cache aset dinaikkan (`?v=20261212-9`) agar perubahan langsung terlihat.

Tangkapan layar:

![Peta dengan jalur biru, pin hijau/merah, dan tooltip titik tujuan](../images/web_f4_map01.png)

**Gambar 4.1** — Jalur biru, pin titik awal/tujuan, dan tooltip pada `map_01`.

![Panel rute perbandingan dan tabel Dijkstra versus Pareto](../images/web_f4_comparison.png)

**Gambar 4.2** — Panel “Rute Perbandingan” di atas tabel pembanding Dijkstra.

Demo Fase 3 tetap berlaku sebagai bukti rantai penuh. Pada `tiny_10x10`
(4,1) → (4,8), web menampilkan tiga rute dengan angka yang sama seperti Bab 3:
rute 1 (7 km, 10,5 menit, 935 Wh, Rp7.100), rute 2 (11 km, 9,0 menit, 960 Wh,
Rp15.800), dan rute 3 (11 km, 31,5 menit, 1.610 Wh, Rp6.800). Pada `map_02`,
rute kompromi tetap menjadi bukti nilai tambah Pareto karena tidak ditemukan
oleh Dijkstra satu kriteria pun.

---

## 4.6 Hasil Benchmark (F4-12, F4-15)

### 4.6.1 Metode

- Setiap skenario dijalankan **5 kali**, lalu waktunya dirata-ratakan.
- Waktu Pareto hanya mengukur pemanggilan `paretoDijkstra`; pembangunan graf
  tidak dihitung.
- Kolom pembanding adalah total waktu **empat kali Dijkstra biasa** (jarak,
  waktu, energi, biaya) pada titik yang sama.
- Jumlah label dan rute berasal dari pencarian yang sama dan bersifat
  deterministik.
- Waktu bergantung pada mesin; yang perlu sama antar-mesin adalah jumlah rute
  dan label.

### 4.6.2 Tabel hasil

| Peta | Ukuran | Awal → Tujuan | Waktu Pareto (ms) | Label | Rute Pareto | Waktu Dijkstra 4 kriteria (ms) |
|:-----|:------:|:-------------:|------------------:|------:|------------:|-------------------------------:|
| `f4_bench_20x20.txt` | 20×20 | (1,1) → (18,18) | 0,283 | 369 | 8 | 0,203 |
| `f4_bench_50x50.txt` | 50×50 | (1,1) → (48,48) | 28,234 | 14.358 | 64 | 1,246 |
| `map_01.txt` | 100×100 | (0,1) → (99,86) | 683,474 | 132.379 | 273 | 5,021 |

### 4.6.3 Grafik

![Waktu Pareto Dijkstra vs ukuran peta](../images/benchmark_waktu.svg)

**Gambar 4.3** — Waktu Pareto Dijkstra terhadap ukuran peta (skala logaritmik).

![Jumlah label vs ukuran peta](../images/benchmark_label.svg)

**Gambar 4.4** — Jumlah label yang dibuat terhadap ukuran peta (skala logaritmik).

### 4.6.4 Analisis benchmark

1. **Waktu tumbuh jauh lebih cepat daripada jumlah sel.** Dari 20×20 ke 50×50,
   waktu naik sekitar **100×** (0,283 ms → 28,234 ms). Dari 50×50 ke 100×100,
   waktu naik sekitar **24×** (28,234 ms → 683,474 ms). Pertambahan sel hanya
   6,25× dan 4×, sehingga lonjakan waktu tidak dapat dijelaskan oleh ukuran peta
   saja.
2. **Jumlah label adalah biaya utama.** Label naik 369 → 14.358 → 132.379.
   Setiap label harus disimpan, dibandingkan dengan label lain di simpul yang
   sama, dan diperiksa dominasinya. Inilah konsekuensi wajar dari pencarian
   multi-kriteria.
3. **Rute akhir jauh lebih sedikit daripada label.** Hasil akhirnya 8 → 64 → 273
   rute. Sebagian besar label yang dibuat akhirnya dipangkas karena didominasi,
   sehingga jumlah rute tidak meledak secepat jumlah label.
4. **Dijkstra biasa jauh lebih murah.** Empat kali Dijkstra pada peta 100×100
   hanya sekitar 5,0 ms, sedangkan Pareto sekitar 683,5 ms (sekitar 136× lebih
   lambat). Perbandingan ini adil untuk melihat harga fitur: Dijkstra biasa hanya
   mencari satu rute per kriteria, sedangkan Pareto mencari seluruh rute yang
   masih layak dipilih.
5. **Tidak terpotong `MAX_LABELS`.** Pencarian 100×100 menghasilkan 132.379
   label, masih jauh di bawah batas 4.000.000 (`src/types.h`), sehingga hasil
   benchmark lengkap dan tidak berstatus `truncated`.
6. **Nilai tambah Pareto terlihat dari `paretoOnlyCount`.** Pada `f4_05` ada 7
   rute yang tidak ditemukan Dijkstra satu kriteria pun, dan pada
   `f4_bench_50x50` ada 62 rute. Artinya biaya komputasi tambahan memang dipakai
   untuk menghasilkan pilihan yang tidak bisa diberikan Dijkstra biasa.

---

## 4.7 Analisis Hasil Pengujian

### 4.7.1 Yang terbukti

1. **Kebenaran algoritma.** Pada enam peta kecil, kumpulan vektor biaya Pareto
   Dijkstra sama persis dengan brute force. Ini bukti terkuat bahwa pemangkasan
   dominasi tidak membuang rute sah dan tidak menyisakan rute terdominasi.
2. **Penanganan kasus tepi.** Awal sama dengan tujuan, titik di rintangan, titik
   di luar peta, area terpisah, dan rute berbiaya identik semuanya memberi hasil
   yang masuk akal tanpa crash.
3. **Konsistensi lintas antarmuka.** CLI, JSON, API server, dan web menghasilkan
   data yang sama. Perbedaan hanya pada `stats.timeMs`.
4. **Nilai tambah multi-kriteria.** Rute kompromi pada `map_02`, `f4_05`, dan
   `f4_bench_50x50` tidak ditemukan oleh Dijkstra satu kriteria, sehingga
   Pareto Dijkstra memberi pilihan yang lebih kaya.
5. **Keterbacaan hasil.** Web menampilkan rute perbandingan secara default,
   menyorot jalur biru, dan menandai titik awal/tujuan dengan pin yang jelas,
   sehingga hasil algoritma mudah dijelaskan saat demo.

### 4.7.2 Keterbatasan

1. **Waktu benchmark berasal dari build Debug.** Angka absolut akan turun pada
   build Release, tetapi tren pertumbuhan tetap sama.
2. **Satu pasangan titik per ukuran peta.** Jumlah rute dan label bisa berbeda
   untuk pasangan titik lain, terutama pada peta bercabang.
3. **Pengukuran di satu mesin.** Angka waktu tidak dapat dibandingkan langsung
   dengan perangkat lain.
4. **Web belum tercakup CTest.** Bukti web bersifat manual/otomatis lewat
   browser dan skrip verifikasi, bukan unit test C++.
5. **Beberapa test lama memakai `assert`.** Pada build Release pemeriksaan itu
   bisa hilang; test Fase 4 yang baru sudah memakai pengecekan eksplisit.
6. **Ketergantungan CDN.** Tailwind dan font masih dimuat dari internet,
   sehingga tampilan web memerlukan koneksi saat pertama dibuka.

### 4.7.3 Kesimpulan pengujian

Berdasarkan seluruh bukti di atas, sistem dinyatakan **lulus pengujian
fungsional dan pengujian kinerja dasar**. Algoritma menghasilkan himpunan rute
yang benar, kasus tepi ditangani dengan aman, seluruh antarmuka konsisten, dan
biaya komputasi tambahan sebanding dengan manfaat yang diberikan. Keterbatasan
yang tersisa bersifat lingkungan pengukuran dan cakupan pengujian, bukan
kesalahan logika algoritma.

---

## 4.8 Ringkasan Bab

1. **38 dari 38 test CTest lulus** (100%, 5,43 detik pada eksekusi terakhir),
   dan mode `--test` memberi **9 PASS, 0 FAIL, 0 SKIP**.
2. **Brute force dan Pareto Dijkstra menghasilkan kumpulan biaya yang sama**
   pada enam peta kecil, termasuk kasus tanpa jalur, biaya identik, dan
   awal = tujuan.
3. **Kasus tepi** (rintangan, luar peta, area terpisah, tujuan terkurung) lolos
   tanpa crash dan memberi status yang sesuai.
4. **Dijkstra biasa terwakili di Pareto** pada `map_02` dan `map_01`; peta
   campuran menunjukkan status `tidak cocok` yang benar karena jalur Dijkstra
   memang tidak ada di himpunan Pareto meskipun nilai kriterianya sama.
5. **API dan CLI identik** pada lima pasangan titik, kecuali `stats.timeMs`.
6. **Benchmark** menunjukkan pertumbuhan waktu dan label yang cepat
   (0,283 ms/369 label → 683,474 ms/132.379 label), sementara Dijkstra empat
   kriteria tetap jauh lebih murah (5,021 ms pada 100×100).
7. **Demo web** menampilkan rute perbandingan, jalur biru, pin hijau/merah, dan
   tooltip koordinat dengan benar pada tema terang maupun gelap.
