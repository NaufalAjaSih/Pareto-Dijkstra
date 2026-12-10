# Uji Manual Akhir Fase 1

> **Tugas:** F1-16 — uji manual akhir fase dan catat bug.
> **Tanggal:** 10 Desember 2026.
> **Lingkungan:** macOS (Apple Silicon), CMake, `g++` (Apple Clang), C++17.
> **Status repository saat uji:** seluruh Fase 1 dan Fase 2 sudah terimplementasi;
> hasil otomatis **20/20 test lulus**.

---

## 1. Build

| Cara build | Perintah | Hasil |
|---|---|---|
| CMake | `cmake -S . -B build && cmake --build build -j` | Berhasil, tanpa warning |
| Cadangan `g++` | `g++ -std=c++17 -Wall -Wextra src/*.cpp -o pareto` | Berhasil, tanpa warning |

Tidak ada `class` dan tidak ada fungsi di dalam `struct`; seluruh fungsi
merupakan fungsi bebas.

---

## 2. Memuat Peta di Terminal

Perintah yang dipakai (contoh):

```text
1            # muat peta
<nama file>
3            # info graf
-1           # id di luar peta, untuk melihat ringkasan saja
0            # keluar
```

| Peta | Ukuran | Simpul jalan | Edge | Hasil |
|---|---:|---:|---:|---|
| `maps/tiny_10x10.txt` | 10×10 | 38 | 80 | Berhasil dimuat |
| `maps/uji_a_lurus_10x6.txt` | 10×6 | 8 | 14 | Berhasil dimuat |
| `maps/uji_b_dua_jalur_10x7.txt` | 10×7 | 22 | 44 | Berhasil dimuat |
| `maps/uji_c_terpisah_8x6.txt` | 8×6 | 20 | 54 | Berhasil dimuat |
| `maps/map_12x6_valid.txt` | 12×6 | 40 | 132 | Berhasil dimuat |
| `maps/map_01.txt` | 100×100 | 2.582 | 5.502 | Berhasil dimuat |

Angka `map_01.txt` sesuai ringkasan Fase 1: 2.582 kotak jalan (25,82%) dan
7.418 rintangan (74,18%).

---

## 3. File Rusak dan File Tidak Ada

Setiap berkas dicoba lewat menu **1. Muat peta**. Program menolak dengan pesan
yang menyebut penyebabnya dan tidak crash.

| Berkas | Pesan yang muncul |
|---|---|
| `map_corrupt_bad_header.txt` | `Format header tidak valid (harus: lebar tinggi)` |
| `map_corrupt_empty.txt` | `File kosong` |
| `map_corrupt_few_rows.txt` | `Jumlah baris kurang (3 < 5)` |
| `map_corrupt_invalid_char.txt` | `Karakter tidak valid 'X' di baris 2, kolom 3` |
| `map_corrupt_invalid_dim.txt` | `Lebar atau tinggi tidak valid (<= 0): 0x5` |
| `map_corrupt_row_len.txt` | `Panjang baris 2 tidak sama dengan lebar (6 != 5)` |
| `maps/tidak_ada.txt` | `File tidak ditemukan` |

Setelah pesan, program kembali ke menu utama. Tidak ada kegagalan (crash)
pada seluruh kasus.

---

## 4. Perbandingan `printMap` dengan Isi Berkas

Peta `maps/map_12x6_valid.txt`:

```text
12 6
############
#.T.A.K.S.U#
#..........#
#TTTTTTTTTT#
#AAAAAAAAAA#
############
```

Keluaran menu **2. Tampilkan peta**:

```text
############
#.T.A.K.S.U#
#..........#
#TTTTTTTTTT#
#AAAAAAAAAA#
############
```

Seluruh baris grid sama persis dengan isi berkas. Header `12 6` tidak ikut
dicetak, sesuai rancangan `printMap` (header hanya metadata).

---

## 5. Tampilan Web

Web diuji dengan dua cara.

### 5.1 Lewat server HTTP (cara yang disarankan)

```bash
cd web
python3 -m http.server 8765
# buka http://localhost:8765/index.html
```

Hasil:

- Halaman berjudul **PARETOPATH — Pareto Dijkstra · Grid 100×100**.
- Kanvas tergambar (ukuran 960×1382, piksel tidak kosong).
- Legenda menampilkan 7 jenis kotak, termasuk **7.418 rintangan**, sesuai
  `maps/map_01.txt`.
- Tidak ada pesan error di konsol browser.
- Panel Rute, Lapisan, dan Legenda tampil lengkap.

### 5.2 Langsung lewat `file://`

Saat `index.html` dibuka langsung sebagai berkas lokal, browser memblokir
`fetch("maps/map_01.txt")` karena aturan keamanan `file://`. Halaman **tetap
tampil** karena memakai generator internal dengan seed yang sama, tetapi label
sumber tidak berubah menjadi “terverifikasi”.

**Catatan (bukan bug kode):** untuk memverifikasi `maps/map_01.txt` di web,
buka lewat server HTTP seperti pada 5.1. Perilaku ini sudah ditangani oleh
blok `try/catch` di `web/app.js`, sehingga tidak ada crash atau halaman kosong.

---

## 6. Temuan dan Tindak Lanjut

| No | Temuan | Tingkat | Tindakan |
|---:|---|---|---|
| 1 | `fetch` peta gagal saat web dibuka lewat `file://` | Catatan | Buka lewat HTTP; sudah ada fallback generator |
| 2 | Tidak ada bug yang menyebabkan crash atau hasil salah | — | Tidak ada tindakan |

Tidak ada bug penting yang tertunda. Seluruh berkas uji dan peta resmi dapat
dimuat, dan keluaran terminal cocok dengan tampilan web.

---

## 7. Kesimpulan

Fondasi Fase 1 dinyatakan **lulus uji manual**:

- semua peta resmi dapat dimuat di terminal;
- seluruh berkas rusak ditolak dengan pesan yang jelas;
- `printMap` menampilkan grid sesuai isi berkas;
- web menampilkan peta 100×100 lengkap dengan legenda dan tanpa error konsol
  saat dijalankan lewat HTTP;
- build CMake maupun `g++ -Wall -Wextra` bersih tanpa warning.
