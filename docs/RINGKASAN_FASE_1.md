# Ringkasan Pekerjaan Fase 1 — PARETOPATH

> **Untuk:** tim penyusun laporan **F1-14 (Bab 1 Pendahuluan)** dan **F1-15 (Bab 2 — Graf & Representasi Grid)**.
> **Sifat:** dokumen ringkasan teknis internal. Semua isi di bawah sudah diimplementasikan dan diuji di repo.
> **Repo:** `https://github.com/NaufalAjaSih/Pareto-Dijkstra` · **Bahasa:** C++17 (+ JavaScript/Python untuk tool pendukung)

---

## 1. Ringkasan Eksekutif

Fase 1 membangun **fondasi dan peta** untuk proyek pencarian rute multi-objektif berbasis **Pareto-Dijkstra**. Hasil akhir fase ini adalah:

- Program C++ yang bisa **memuat, memvalidasi, dan menampilkan** peta grid dari file teks.
- **Model data** dan **representasi graf grid** yang menjadi dasar Fase 2 (mesin rute).
- **Peta demo 100×100** dengan koridor jalan yang dirancang untuk memunculkan *trade-off* antar kriteria.
- **Aplikasi web** visualisasi peta interaktif (warna, lapisan, legenda, detail sel).
- **7 rangkaian test otomatis Fase 1** yang semuanya lolos (total **20 test** bersama Fase 2).

Inti konsep: setiap kotak peta adalah **simpul graf**, kotak bertetangga (4 arah) dihubungkan **sisi**, dan setiap sisi memiliki **vektor biaya 4 dimensi** (jarak, waktu, energi, biaya). Inilah yang nanti dioptimasi secara Pareto di Fase 2.

---

## 2. Status Tugas Fase 1

| ID | Tugas | Status |
|----|-------|--------|
| F1-01 | Repositori Git & struktur folder | ✅ |
| F1-02 | `CMakeLists.txt` + perintah cadangan `g++` | ✅ |
| F1-03 | `types.h` final + kunci bobot | ✅ |
| F1-04 | `cellToId`, `idToCell`, `isWalkable` | ✅ |
| F1-05 | `getStepCost` | ✅ |
| F1-06 | `loadMap` (baca + validasi) | ✅ |
| F1-07 | `printMap` | ✅ |
| F1-08 | Menu awal `main.cpp` | ✅ |
| F1-09 | 3 peta uji kecil | ✅ |
| F1-10 | Peta demo 100×100 | ✅ |
| F1-11 | Kerangka web + CSS cadangan | ✅ |
| F1-12 | Web: tampilkan grid berwarna | ✅ (lihat catatan §12) |
| F1-13 | Web: legenda + info peta | ✅ |
| F1-14 | Laporan Bab 1 | ✅ `docs/laporan/BAB_1_PENDAHULUAN.md` |
| F1-15 | Laporan Bab 2 (graf & grid) | ✅ `docs/laporan/BAB_2_GRAF_DAN_GRID.md` (+ lanjutan) |
| F1-16 | Uji manual akhir fase | ✅ `docs/laporan/UJI_MANUAL_FASE_1.md` |

---

## 3. Struktur Folder

```text
pareto-dijkstra-ta/
├── CMakeLists.txt
├── README.md
├── docs/
│   ├── CHECKLIST_FASE_1.md
│   ├── RINGKASAN_FASE_1.md      ← dokumen ini
│   └── task/{phase_1.md, phase_2.md}
├── maps/                        ← semua file peta .txt (format Bagian 4.1)
├── src/
│   ├── types.h                  ← CostVector, GridMap, konstanta bobot
│   ├── graph.h / graph.cpp      ← F1-04, F1-05
│   ├── generator.h / generator.cpp ← F1-06 (loadMap), F1-07 (printMap)
│   ├── main.cpp                 ← F1-08 (menu)
│   └── pareto.h / pareto.cpp    ← Fase 2 (sudah diimplementasikan)
├── tests/                       ← 7 test Fase 1 + 13 test Fase 2 (total 20)
├── tools/
│   ├── view_map.py              ← pratinjau peta berwarna di terminal
│   └── export_map.js            ← regenerasi map_01.txt dari generator web
└── web/                         ← visualisasi peta (HTML/JS/CSS)
```

---

## 4. Model Data (`src/types.h`) — bahan Bab 2

```cpp
struct CostVector {
    double distance;   // km
    double time;       // menit
    double energy;     // Wh
    double cost;       // Rupiah
};

struct GridMap {
    int width;                         // jumlah kolom
    int height;                        // jumlah baris
    std::vector<std::string> cells;    // cells[baris][kolom] = huruf kotak
};
```

- Satu kotak = **1 km**.
- `GridMap.cells[r][c]` menyimpan karakter jenis kotak.
- Semua fungsi berupa **fungsi biasa** (bukan method/class), sesuai aturan Fase 1.

---

## 5. Bobot 7 Jenis Kotak (F1-03, DIKUNCI)

| Simbol | Jenis Kotak | Jarak (km) | Waktu (menit) | Energi (Wh) | Biaya (Rp) | Karakter |
|:------:|:------------|:----------:|:-------------:|:-----------:|:----------:|:---------|
| `#` | Rintangan | — | — | — | — | tidak bisa dilewati |
| `.` | Jalan biasa | 1.0 | 1.5 | 110 | 800 | seimbang |
| `T` | Jalan tol | 1.0 | 0.75 | 85 | 1500 | cepat & hemat energi, mahal |
| `A` | Jalan arteri | 1.0 | 1.0 | 95 | 1100 | seimbang |
| `K` | Jalan kampung | 1.0 | 2.4 | 130 | 700 | murah, lambat, boros energi |
| `S` | Jalan tikus | 1.0 | 3.0 | 150 | 600 | termurah, terlama |
| `U` | Tanjakan | 1.0 | 2.0 | 180 | 1000 | boros energi |

> Catatan untuk laporan: angka ini adalah **asumsi tim** yang dirancang agar terjadi *trade-off* antar kriteria (sebagaimana disyaratkan spec), lalu dikunci di F1-03. Sebutkan ini di Bab 2.

---

## 6. Representasi Grid sebagai Graf (bahan utama F1-15)

**Definisi graf** \(G = (V, E)\):

- **Simpul \(V\)**: setiap kotak peta yang **bisa dilewati** (bukan `#`).
- **Sisi \(E\)**: pasangan kotak bertetangga **4 arah** (atas, bawah, kiri, kanan). **Tidak ada diagonal.**
- **Bobot sisi**: `CostVector` dari **kotak yang dimasuki**.

### Pemetaan indeks (F1-04)

```cpp
id = baris * lebar + kolom;
baris = id / lebar;
kolom = id % lebar;
```

Contoh (peta 12×6): `cellToId(map, 1, 3) = 1*12 + 3 = 15`, dan `idToCell(map, 15)` → `(1, 3)`.

### Bobot sisi (F1-05)

Fungsi:

```cpp
CostVector getStepCost(char cellType);
```

mengembalikan vektor biaya sesuai tabel §5. Untuk `#` atau karakter tak dikenal, dikembalikan **semua nol** (sesuai spec).

**Poin penting untuk Bab 2:** karena biaya ditentukan oleh **kotak tujuan**, graf secara umum **berarah**:
\[
w(u \to v) = \text{cost}(v), \qquad w(v \to u) = \text{cost}(u)
\]
Jika jenis kotak \(u\) dan \(v\) berbeda, kedua arah bisa berbeda bobot. Dalam praktiknya untuk pencarian rute, sisi hanya dibuat untuk pasangan yang sama-sama bisa dilewati.

### Biaya lintasan

Untuk lintasan \(P = (v_0, v_1, \dots, v_k)\), biaya total adalah penjumlahan komponen:
\[
C(P) = \sum_{i=1}^{k} w(v_{i-1} \to v_i) \;\in\; \mathbb{R}^4
\]
yaitu `(Σjarak, Σwaktu, Σenergi, Σbiaya)`.

### Dominasi Pareto (jembatan ke Fase 2)

Lintasan \(A\) **mendominasi** \(B\) jika:
\[
A \preceq B \iff \forall k \in \{1..4\}: A_k \le B_k \;\wedge\; \exists k: A_k < B_k
\]
Himpunan lintasan yang tidak didominasi = **Pareto frontier**. (Algoritmanya sendiri dikerjakan di Fase 2 dan sudah diimplementasikan di `src/pareto.cpp`.)

---

## 7. Fungsi Inti (F1-04 … F1-07)

### 7.1 `graph.h` — F1-04

```cpp
int  cellToId(const GridMap& map, int row, int col);   // -1 jika di luar peta
void idToCell(const GridMap& map, int id, int& row, int& col); // row=col=-1 jika invalid
bool isWalkable(const GridMap& map, int row, int col); // false jika luar peta atau '#'
```

- `cellToId` memakai `row * width + col`.
- `isWalkable` mengecek **batas dulu**, baru karakter, agar tidak mengakses memori di luar grid.

### 7.2 `graph.h` — F1-05

```cpp
CostVector getStepCost(char cellType);
```

- `switch-case` untuk `# . T A K S U`.
- `#`/tak dikenal → `{0,0,0,0}` + komentar.

### 7.3 `generator.h` — F1-06 `loadMap`

```cpp
bool loadMap(const std::string& filename, GridMap& map);
```

**Format file (Bagian 4.1):**
```
<lebar> <tinggi>
<baris grid 1, sepanjang lebar>
...
<baris grid ke-tinggi>
```

**Validasi wajib (semua → `false` + pesan ke `stderr`):**
1. File tidak ada.
2. File kosong.
3. Header bukan dua angka.
4. Lebar/tinggi ≤ 0.
5. Jumlah baris kurang dari `tinggi`.
6. Panjang baris ≠ `lebar`.
7. Ada karakter selain `# . T K U A S`.

### 7.4 `generator.h` — F1-07 `printMap`

```cpp
void printMap(const GridMap& map, std::ostream& os = std::cout);
```

- **Peta kecil** (≤ 40×40): dicetak **persis** seperti isi file (tanpa nomor).
- **Peta besar** (mis. 100×100): diberi **nomor kolom** di atas dan **nomor baris** di kiri.
- Peta kosong → `(peta kosong)`.

---

## 8. Menu Aplikasi (F1-08, `src/main.cpp`)

```
=== Pareto Dijkstra ===
1. Muat peta
2. Tampilkan peta
0. Keluar
Pilihan:
```

Perilaku yang sudah diuji:
- `1` → minta nama file → `loadMap`. **Dimuat ke `GridMap temp` dulu**, baru dipindah bila sukses → peta lama tidak rusak bila gagal.
- `2` → `printMap`, atau pesan *"Peta belum dimuat. Pilih menu 1 dulu."* bila belum ada peta.
- `0` → keluar.
- Input **bukan angka** → *"Input harus berupa angka."* lalu kembali ke menu.
- **EOF** → keluar dengan aman (tidak crash).

---

## 9. File Peta

### 9.1 Format

Semua peta memakai header `lebar tinggi` (Bagian 4.1). Contoh 12×6:

```
12 6
############
#..TTTTTT..#
#.##....##.#
#K#......#.#
#KKKKKKKU..#
############
```

### 9.2 Peta uji kecil (F1-09)

| File | Ukuran | Tujuan |
|------|--------|--------|
| `maps/uji_a_lurus_10x6.txt` | 10×6 | Satu jalur lurus |
| `maps/uji_b_dua_jalur_10x7.txt` | 10×7 | Dua jalur beda jenis (Tol `T` vs Kampung `K`) |
| `maps/uji_c_terpisah_8x6.txt` | 8×6 | Dua area dipisah rintangan (tidak ada jalur) |

### 9.3 Peta demo 100×100 (F1-10)

`maps/map_01.txt` — 100×100 (10.000 sel), diturunkan dari desain generator web (seed `20261124`).

| Simbol | Jenis | Jumlah | Persentase |
|:------:|-------|-------:|-----------:|
| `#` | Rintangan | 7.418 | 74,18% |
| `S` | Jalan tikus | 983 | 9,83% |
| `A` | Jalan arteri | 579 | 5,79% |
| `.` | Jalan biasa | 409 | 4,09% |
| `T` | Jalan tol | 396 | 3,96% |
| `K` | Jalan kampung | 152 | 1,52% |
| `U` | Tanjakan | 63 | 0,63% |
| **Total** | | **10.000** | **100%** |
| **Bisa dilewati** | | **2.582** | **25,82%** |

**Desain koridor (untuk *trade-off*):**
- **Tol `T`**: melingkar di batas luar → tercepat & paling hemat energi, tetapi termahal.
- **Arteri `A`**: membelah pusat kota (horizontal & vertikal) → seimbang.
- **Kampung `K`**: blok perumahan → murah tapi lambat.
- **Tikus `S`**: gang padat → termurah, terlama, energi tinggi.
- **Tanjakan `U`**: sektor industri tenggara → jalan pintas boros energi.

### 9.4 File rusak untuk pengujian validasi

| File | Kasus |
|------|-------|
| `maps/map_corrupt_empty.txt` | File kosong |
| `maps/map_corrupt_bad_header.txt` | Header bukan angka |
| `maps/map_corrupt_invalid_dim.txt` | Lebar/tinggi ≤ 0 |
| `maps/map_corrupt_few_rows.txt` | Jumlah baris kurang |
| `maps/map_corrupt_row_len.txt` | Panjang baris ≠ lebar |
| `maps/map_corrupt_invalid_char.txt` | Karakter tidak valid (`X`) |

---

## 10. Pengujian Otomatis

Cara menjalankan **semua test sekaligus**:

```bash
./tests/run_all.sh
# atau
cmake --build build --target check
# atau
ctest --test-dir build --output-on-failure
```

| Test | Tugas | Cakupan |
|------|-------|---------|
| `test_f1_04` | F1-04 | `cellToId`, `idToCell`, `isWalkable` (peta 12×6 spec) |
| `test_f1_05` | F1-05 | `getStepCost` semua jenis + huruf tak dikenal |
| `test_loadmap` | F1-06 | 5 peta valid + 7 kasus rusak |
| `test_f1_07` | F1-07 | `printMap` kecil (persis) & besar (bernomor) |
| `test_f1_08` | F1-08 | Integrasi menu (muat, tampil, file salah, input salah) |
| `test_f1_09` | F1-09 | 3 peta uji (lurus, dua jenis, terputus) |
| `test_f1_10` | F1-10 | Peta 100×100: ukuran, karakter valid, mayoritas rintangan |

Hasil terakhir: **7/7 test Fase 1 lolos** (total **20/20** bersama Fase 2). Build memakai `-Wall -Wextra` tanpa warning, default **Debug** agar `assert` aktif.

---

## 11. Build & Menjalankan

```bash
# Build
cmake -S . -B build
cmake --build build -j

# Program utama (menu interaktif)
./build/pareto-dijkstra

# Perintah cadangan (tanpa CMake)
g++ -std=c++17 -Wall -Wextra src/*.cpp -Isrc -o pareto-dijkstra
```

---

## 12. Aplikasi Web (F1-11 … F1-13)

Menjalankan:
```bash
cd web
python3 -m http.server 8000
# buka http://localhost:8000
```

Fitur:
- Kanvas **grid 100×100 berwarna** (dirender dari generator desain seed `20261124`).
- **Zoom & pan**, toggle **tema terang/gelap**.
- Panel **Lapisan**: jalan, kemacetan, marka, zebra cross, rambu, lampu, dan **warna jenis kotak**.
- Panel **Legenda**: 7 jenis kotak + warna.
- Panel **Detail Sel**: koordinat, jenis kotak, dan **4 bobot** (jarak/waktu/energi/biaya).
- Panel **Info Peta**: ukuran & jumlah kotak jalan.

Catatan akurat untuk laporan:
- `web/maps` adalah **symlink** ke `../maps`, sehingga verifikasi `fetch("maps/map_01.txt")` bekerja saat di-serve dari folder `web/`.
- **F1-12** saat ini menampilkan peta dari **generator bawaan** (bukan tombol `<input type="file">`). Bila laporan menyebut "pilih file", sebutkan bahwa visualisasi menggunakan generator desain yang identik dengan `map_01.txt`, dan *file picker* manual belum diimplementasikan. (Jujur di laporan lebih aman.)

---

## 13. Tool Pendukung

- **`tools/view_map.py`** — pratinjau peta berwarna di terminal:
  ```bash
  python3 tools/view_map.py              # statistik + crop 60×30
  python3 tools/view_map.py --full       # seluruh 100×100
  python3 tools/view_map.py --crop --x 0 --y 0 --w 40 --h 25
  python3 tools/view_map.py --stats-only
  ```
- **`tools/export_map.js`** — regenerasi `maps/map_01.txt` (dengan header) dari `web/app.js`.

---

## 14. Keputusan Desain Penting (bisa disebut di laporan)

1. **Satu sumber format peta (Bagian 4.1)** — semua peta, termasuk `map_01.txt`, memakai header `lebar tinggi`. Semua pembaca (C++, Python, web, JS exporter) disesuaikan. Ini menghilangkan konflik format lama.
2. **`getStepCost` mengembalikan nol** untuk `#`/tak dikenal (sesuai spec), bukan error.
3. **Menu memuat ke variabel sementara** → kegagalan muat tidak merusak peta yang sudah ada.
4. **`printMap` adaptif**: peta kecil dicetak apa adanya, peta besar diberi nomor agar terbaca.
5. **Tanpa `class`, tanpa method di dalam `struct`** — semua fungsi bebas, sesuai aturan kode §4.5.
6. **`.cache/` (clangd) diabaikan** lewat `.gitignore`.

---

## 15. Batasan & Yang Belum Dikerjakan

- **Fase 2 (Pareto-Dijkstra)** belum: `src/pareto.h`/`pareto.cpp` masih `TODO` (dominasi Pareto, algoritma, integrasi rute).
- **F1-14 / F1-15**: laporan — ✅ `BAB_1_PENDAHULUAN.md`, `BAB_2_GRAF_DAN_GRID.md`, `BAB_2_LANJUTAN.md`.
- **F1-16**: uji manual akhir — ✅ `UJI_MANUAL_FASE_1.md`.
- Web belum punya *file picker* manual (lihat §12).
- Belum ada test otomatis untuk web (JS).
- Titik awal/tujuan belum dipilih lewat program (direncanakan Fase 3 sesuai spec).

---

## 16. Bahan Menulis Bab 1 (Pendahuluan) — saran poin

- **Latar belakang:** kebutuhan rute kota yang tidak cukup dioptimasi satu kriteria; trade-off nyata antara jarak, waktu, energi, dan biaya (mis. tol cepat-mahal vs kampung murah-lambat).
- **Rumusan masalah:** bagaimana merepresentasikan peta kota sebagai graf berbobot 4 dimensi, dan bagaimana menemukan himpunan rute tidak didominasi (Pareto).
- **Tujuan:** membangun fondasi data/peta (Fase 1) dan mesin rute Pareto-Dijkstra (Fase 2).
- **Batasan:** grid statis, gerak 4 arah tanpa diagonal, 7 jenis kotak dengan bobot asumsi tim, satu kotak = 1 km.
- **Manfaat:** alat bantu analisis rute multi-kriteria; media pembelajaran algoritma multi-objektif.
- **Metodologi ringkas:** studi spesifikasi → desain struktur data & format peta → implementasi fungsi inti → pengujian otomatis → visualisasi web → (lanjut) mesin rute.

---

## 17. Bahan Menulis Bab 2 (Graf & Representasi Grid) — saran poin

- **Definisi graf** \(G=(V,E)\), simpul, sisi, bobot (lihat §6).
- **Grid sebagai graf:** kotak = simpul, tetangga 4 arah = sisi; pemetaan indeks `id = r·W + c`.
- **Vektor biaya** \(\mathbb{R}^4\) dan penjumlahan komponen untuk biaya lintasan.
- **Sifat graf:** berarah secara umum karena bobot sisi = biaya kotak tujuan; tanpa diagonal.
- **Multi-objektif:** definisi dominasi Pareto dan *Pareto frontier* (jembatan ke Fase 2).
- **Kompleksitas:** jumlah simpul \(|V| \le W\cdot H\); jumlah sisi \(|E| \le 2|V|\) (4 tetangga, dihitung sekali per pasangan); dasar Dijkstra \(O(|E| + |V|\log|V|)\) untuk satu kriteria; Pareto-Dijkstra memperluas dengan himpunan label.
- **Contoh konkret:** gunakan peta 12×6 dari §9.1 untuk ilustrasi simpul/sisi dan satu perhitungan bobot.

---

## 18. Referensi Cepat

| Kebutuhan | File |
|-----------|------|
| Struktur data & bobot | `src/types.h` |
| Konversi & walkability | `src/graph.h`, `src/graph.cpp` |
| Load/print peta | `src/generator.h`, `src/generator.cpp` |
| Menu | `src/main.cpp` |
| Spec resmi | `docs/task/phase_1.md`, `docs/task/phase_2.md` |
| Checklist progres | `docs/CHECKLIST_FASE_1.md` |
| Peta & statistik | `maps/README.md`, `maps/map_01.txt` |
| Test | `tests/README.md`, `tests/run_all.sh` |
| Web | `web/index.html`, `web/app.js`, `web/map.css` |

---

_Dokumen ini dibuat sebagai bahan serah-terima untuk penyusun laporan F1-14 dan F1-15. Belum di-commit._
