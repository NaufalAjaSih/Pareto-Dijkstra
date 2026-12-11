# Dokumentasi Peta Uji

Direktori ini berisi file-file peta teks untuk evaluasi dan demonstrasi algoritma **Pareto-Dijkstra**.

---

## `maps/tiny_10x10.txt` — Peta Uji Fase 2 (F2-02)

Peta kecil **10 × 10** untuk menguji pembacaan 7 jenis kotak dan algoritma Pareto-Dijkstra.

- Titik awal: **baris 4, kolom 1** (id 41)
- Titik tujuan: **baris 4, kolom 8** (id 48)
- Format: baris pertama `10 10`, lalu 10 baris berisi 10 karakter.

```text
10 10
##########
##########
#TTTTTTTT#
#T######T#
#AAUAUAU.#
#S######S#
#SSSSSSSS#
#S######K#
#KKKKKKKK#
##########
```

Target hasil sesuai dokumen Fase 2 Bagian 4.6:

| Rute | Julukan | Jarak | Waktu | Energi | Biaya |
|:----:|:--------|------:|------:|-------:|------:|
| 1 | Terpendek, Paling Hemat Energi | 7 km | 10,5 mnt | 935 Wh | Rp7.100 |
| 2 | Tercepat | 11 km | 9,0 mnt | 960 Wh | Rp15.800 |
| 3 | Termurah | 11 km | 31,5 mnt | 1.610 Wh | Rp6.800 |

Rute tambahan yang lebih panjang (15 langkah) tetap ada di peta, tetapi **didominasi** oleh rute 3 sehingga tidak boleh muncul di hasil akhir.

---

## `maps/map_01.txt` — Peta Demo 100 × 100 (F1-10)

Peta utama untuk demo Fase 1 yang berukuran **100 × 100** kotak (100 baris, masing-masing 100 karakter). Peta ini diterjemahkan langsung dari desain grid kota yang tampil di antarmuka web (`web/app.js` dengan seed `20261124`).

### Format File
- Format file mengikuti spesifikasi Bagian 4.1: baris pertama berisi header `100 100` (lebar tinggi), lalu diikuti grid.
- Tepat **100 baris grid**, tiap baris berisi **100 karakter** (total 10.000 sel).
- Baris mewakili sumbu `y` (baris 0 = paling utara / atas), kolom mewakili sumbu `x` (kolom 0 = paling barat / kiri).
- Menggunakan tujuh karakter resmi yang telah dikunci di `src/types.h`:
  - `#` : Rintangan (gedung, tanah, sungai, taman)
  - `.` : Jalan biasa
  - `T` : Jalan tol (ring road / arteri terluar)
  - `A` : Jalan arteri (jalur utama pusat kota)
  - `K` : Jalan kampung (zona perumahan)
  - `S` : Jalan tikus (gang sempit)
  - `U` : Tanjakan (jalan pintas berkontur)

### Komposisi Sel
Sesuai syarat F1-10 bahwa **sebagian besar kotak adalah rintangan**:

| Simbol | Jenis Kotak | Jumlah Sel | Persentase | Bobot Satuan (Jarak, Waktu, Energi, Biaya) |
|:------:|:------------|-----------:|-----------:|:------------------------------------------|
| `#` | Rintangan | 7.418 | 74,18% | — *(Tidak dapat dilalui)* |
| `S` | Jalan tikus | 983 | 9,83% | 1,0 km · 3,0 mnt · 150 Wh · Rp 600 |
| `A` | Jalan arteri | 579 | 5,79% | 1,0 km · 1,0 mnt · 95 Wh · Rp 1.100 |
| `.` | Jalan biasa | 409 | 4,09% | 1,0 km · 1,5 mnt · 110 Wh · Rp 800 |
| `T` | Jalan tol | 396 | 3,96% | 1,0 km · 0,75 mnt · 85 Wh · Rp 1.500 |
| `K` | Jalan kampung | 152 | 1,52% | 1,0 km · 2,4 mnt · 130 Wh · Rp 700 |
| `U` | Tanjakan | 63 | 0,63% | 1,0 km · 2,0 mnt · 180 Wh · Rp 1.000 |
| **Total** | | **10.000** | **100,00%** | |
| **Dapat Dilalui** | | **2.582** | **25,82%** | |

### Koridor & Trade-off Multiobjektif
Jalur tidak dibuat acak, melainkan membentuk koridor-koridor penghubung dengan karakteristik biaya yang bertolak belakang:
1. **Koridor Jalan Tol (`T`)**: Melingkari batas terluar kota (`x = 7`, `x = 86`, `y = 7`, `y = 82`). Koridor ini memiliki waktu tempuh tercepat (0,75 mnt/sel) dan konsumsi energi terendah (85 Wh/sel), tetapi dengan biaya tol tertinggi (Rp 1.500/sel).
2. **Koridor Arteri Pusat (`A`)**: Membelah kota secara horizontal (`y = 28, 43, 65`) dan vertikal (`x = 29, 50, 70`). Menawarkan kecepatan tinggi dan biaya seimbang (1,0 mnt / Rp 1.100).
3. **Koridor Jalan Kampung (`K`)**: Menghubungkan blok perumahan di barat dan tengah. Biaya lebih hemat (Rp 700/sel) namun lebih lambat (2,4 mnt/sel).
4. **Koridor Jalan Tikus (`S`)**: Jaringan gang perkotaan yang padat. Biaya paling murah di antara semua jalan (Rp 600/sel), namun memakan waktu paling lama (3,0 mnt/sel) dan energi tinggi (150 Wh/sel).
5. **Jalan Pintas Tanjakan (`U`)**: Jalan menanjak di sektor industri tenggara sebagai jalan pintas berenergi tinggi (180 Wh/sel).

---

## `maps/map_02.txt` — Peta Kedua untuk Rute Kompromi (F3-14)

Peta **100 × 100** yang dirancang khusus untuk memunculkan **rute kompromi**: rute Pareto yang tidak menjadi yang terbaik di satu kriteria pun, sehingga tidak ditemukan oleh Dijkstra biasa.

- Titik awal: **baris 50, kolom 15** (id 5015)
- Titik tujuan: **baris 50, kolom 85** (id 5085)
- Tiga koridor terpisah yang hanya bertemu di titik awal dan tujuan:
  1. **Tol (`T`)** — lurus di baris 50. Paling pendek, tercepat, dan paling hemat energi, tetapi paling mahal.
  2. **Arteri (`A`)** — memutar lewat baris 40. Biaya lebih murah daripada tol, waktu dan energi lebih baik daripada jalan tikus.
  3. **Jalan tikus (`S`)** — memutar lewat baris 70. Paling murah, tetapi paling lambat dan paling boros energi.
- Komposisi sel: `#` 9.731 · `T` 71 · `A` 89 · `S` 109 (269 sel dapat dilalui).

Hasil program untuk awal (50, 15) → tujuan (50, 85):

| Rute | Julukan | Langkah | Jarak | Waktu | Energi | Biaya |
|:----:|:--------|--------:|------:|------:|-------:|------:|
| 1 | Terpendek, Tercepat, Paling Hemat Energi | 70 | 70 km | 52,5 mnt | 5.950 Wh | Rp105.000 |
| 2 | Seimbang | 90 | 90 km | 89,75 mnt | 8.540 Wh | Rp99.400 |
| 3 | Termurah | 110 | 110 km | 327,75 mnt | 16.435 Wh | Rp66.900 |

Dijkstra biasa memilih rute 1 untuk jarak, waktu, dan energi, lalu rute 3 untuk biaya. **Rute 2 tidak cocok dengan satu pun hasil Dijkstra**, sehingga `paretoOnlyCount` bernilai **1**. Inilah rute kompromi yang ingin ditunjukkan di web.

### Menjalankan di Terminal

```bash
./build/pareto-dijkstra --map maps/map_02.txt --start 50 15 --goal 50 85 --out result.json
```

### Menampilkan di Web

1. Buka `web/index.html`, buka panel **Legenda**, lalu klik **Muat peta** dan pilih `maps/map_02.txt`.
2. Jalankan perintah terminal di atas untuk menghasilkan `result.json`.
3. Di panel **Lapisan**, klik **Muat result.json** dan pilih file hasilnya.
4. Peta akan menampilkan tiga koridor. Klik rute **2 (Seimbang)** untuk menyorot jalur arteri; panel perbandingan menampilkan **“Hanya ditemukan Pareto: 1 dari 3 rute Pareto…”**.

---

## Peta uji Fase 4 (F4-11)

Delapan peta baru untuk pengujian dan benchmark. Peta kecil 6×6–8×8 dipakai untuk brute force, kasus tepi, dan pembandingan Dijkstra; peta 20×20 dan 50×50 dipakai untuk benchmark skala. Koordinat selalu **baris, kolom** dan mulai dari 0. Semua peta punya border `#`, dan titik start/goal berada di sel jalan.

| File | Ukuran | Start → Goal | Karakter | Rute Pareto | Hanya Pareto | Label |
| :--- | :---: | :--- | :--- | ---: | ---: | ---: |
| `f4_01_rintangan_8x8.txt` | 8×8 | (1,1) → (6,6) | Banyak rintangan; dua koridor berliku + jalur campur | 3 | 1 | 33 |
| `f4_02_tol_8x8.txt` | 8×8 | (1,1) → (6,6) | Banyak tol; L tol vs L murah | 2 | 0 | 21 |
| `f4_03_sempit_7x7.txt` | 7×7 | (1,1) → (5,5) | Jalan sempit 1 sel; serpenting vs lurus | 2 | 0 | 17 |
| `f4_04_buntu_8x6.txt` | 8×6 | (1,1) → (5,4) | Buntu; jalan utama + cul-de-sac | 1 | 0 | 11 |
| `f4_05_koridor_8x8.txt` | 8×8 | (1,1) → (6,6) | Tiga koridor; banyak rute Pareto | 9 | 7 | 68 |
| `f4_06_no_jalur_8x8.txt` | 8×8 | (1,1) → (6,6) | Sengaja terpisah rintangan (`no_route`) | 0 | 0 | 12 |
| `f4_bench_20x20.txt` | 20×20 | (1,1) → (18,18) | Benchmark; potongan `map_01` (42,0% jalan) | 8 | 5 | 369 |
| `f4_bench_50x50.txt` | 50×50 | (1,1) → (48,48) | Benchmark; potongan `map_01` (31,9% jalan) | 64 | 62 | 14.358 |

Jumlah rute dan label stabil untuk peta ini; waktu bisa berbeda antar mesin. `f4_06` sengaja tidak punya jalur: start dan goal berada di dua komponen yang dipisahkan rintangan, sehingga hasil yang benar adalah `status: no_route`, `routes` dan `singles` kosong.

### Asal peta benchmark

Keduanya adalah potongan persis dari `maps/map_01.txt` (bukan peta buatan), sehingga komposisi jalan dan rintangan tetap seperti peta demo:

- `f4_bench_20x20.txt`: baris 17–36 dan kolom 41–60 dari `map_01.txt` (offset 0-based `(17,41)`), 168 sel jalan (42,0%).
- `f4_bench_50x50.txt`: baris 6–55 dan kolom 37–86 dari `map_01.txt` (offset `(6,37)`), 798 sel jalan (31,9%).

### Pemeriksaan

Script berikut menjalankan CLI untuk kedelapan peta, memvalidasi JSON, memeriksa kesatuan jalur (start → goal, tanpa lompatan), `steps`, `distance`, `paretoOnlyCount`, serta memastikan peta benchmark benar-benar potongan `map_01`:

```bash
tools/verify_f4_11.sh
# atau, jika binary tidak di ./build/pareto-dijkstra:
BIN=./build/pareto-dijkstra tools/verify_f4_11.sh .cache/f4_11
```

Hasil yang diharapkan: `SELESAI: 8 peta F4-11 valid dan siap dipakai untuk tes.`
Di CTest, skrip ini terdaftar sebagai `test_f4_11` (setelah build, `ctest` menampilkan 29/29 lulus).

Peta ini dipakai oleh tugas Fase 4 berikutnya: `f4_01`–`f4_05` untuk brute force dan pembanding Dijkstra (F4-07/F4-10), `f4_04` dan `f4_06` untuk kasus tepi (F4-09), dan dua peta benchmark untuk F4-12.

---

## Cara Menampilkan dan Menggunakan

### 1. Menampilkan di Terminal
Gunakan tool visualisasi ANSI di terminal:
```bash
# Pratinjau potongan 60x30 dan tabel statistik
python3 tools/view_map.py

# Cetak seluruh grid 100x100 di terminal
python3 tools/view_map.py --full

# Cetak potongan koordinat tertentu (misal x=0..40, y=0..25)
python3 tools/view_map.py --crop --x 0 --y 0 --w 40 --h 25

# Hanya tampilkan statistik dan distribusi jenis kotak
python3 tools/view_map.py --stats-only
```

### 2. Menampilkan di Web
Buka `web/index.html` langsung di browser, atau jalankan server lokal:
```bash
cd web && python3 -m http.server 8000
```
- Peta otomatis menampilkan visual kota hasil terjemahan dengan sungai, taman, gedung, rambu, marka, dan kemacetan.
- Buka panel **Lapisan** lalu nyalakan layer **Warna jenis kotak** untuk melihat overlay warna jenis kotak types.h langsung di grid.
- Arahkan kursor ke sel mana pun untuk melihat koordinat, jenis kotak, dan 4 bobotnya di kartu **Detail Sel**.

### 3. Regenerasi / Ekspor Ulang
Jika sewaktu-waktu konfigurasi desain kota diperbarui di `web/app.js`:
```bash
node tools/export_map.js
```
Skrip ini akan mengekstrak state sel dari generator dan menulis ulang `maps/map_01.txt`.
