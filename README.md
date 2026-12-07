# PARETOPATH — Pareto-Dijkstra Pathfinding

Proyek Tugas Akhir Algoritma: Pencarian rute multi-objektif berbasis graf grid perkotaan menggunakan pendekatan **Pareto-Dijkstra** untuk menghasilkan himpunan rute optimal (*Pareto frontier*) dengan trade-off kriteria yang bertentangan.

> **Catatan:** Dokumen ini merupakan README sementara (Fase 1) dan akan terus diperbarui seiring berjalannya pengembangan algoritma inti dan mesin rute.

---

## Pratinjau Tampilan Web

![Pratinjau Antarmuka Web ParetoPath](docs/images/web_view.png)

*Antarmuka visualisasi berbasis Web Canvas (Grid 100×100) menampilkan jaringan jalan, koridor tol, arteri, jalan kampung, kemacetan, rambu lalu lintas, marka jalan, serta panel perbandingan trade-off rute Pareto.*

---

## 4 Kriteria Optimasi (Multi-Objective)

Algoritma mencari jalur terbaik yang tidak didominasi (*non-dominated paths*) berdasarkan 4 kriteria biaya:
1. **Jarak** ($km$) — Panjang fisik rute
2. **Waktu** ($menit$) — Durasi perjalanan berdasarkan batas kecepatan dan kemacetan
3. **Energi** ($Wh$) — Konsumsi daya kendaraan listrik / bahan bakar
4. **Biaya** ($Rupiah$) — Tarif tol, konsumsi operasional, dan kelas jalan

---

## Jenis Kotak & Bobot (`src/types.h`)

Sesuai spesifikasi proyek, peta dibagi menjadi 7 tipe kotak resmi dengan bobot per langkah:

| Simbol | Jenis Kotak | Jarak ($km$) | Waktu ($mnt$) | Energi ($Wh$) | Biaya ($Rp$) | Keterangan |
|:------:|:------------|:------------:|:-------------:|:-------------:|:------------:|:-----------|
| `#` | **Rintangan** | — | — | — | — | Bangunan, air, tanah, taman *(tidak dapat dilalui)* |
| `.` | **Jalan biasa** | 1.0 | 1.5 | 110.0 | 800.0 | Kolektor sekunder / komersial |
| `T` | **Jalan tol** | 1.0 | 0.75 | 85.0 | 1500.0 | Arteri terluar / ring road *(tercepat & termahal)* |
| `A` | **Jalan arteri** | 1.0 | 1.0 | 95.0 | 1100.0 | Jalur utama kota *(opsi seimbang)* |
| `K` | **Jalan kampung**| 1.0 | 2.4 | 130.0 | 700.0 | Jalan lingkungan perumahan *(murah, lambat)* |
| `S` | **Jalan tikus** | 1.0 | 3.0 | 150.0 | 600.0 | Gang sempit perkotaan *(termurah, terlama)* |
| `U` | **Tanjakan** | 1.0 | 2.0 | 180.0 | 1000.0 | Jalan pintas bergradien tinggi *(boros energi)* |

---

## Peta Demo 100×100 (`maps/map_01.txt`)

Peta utama demo berukuran **100 × 100 sel** (total 10.000 sel) yang diterjemahkan langsung dari desain grid perkotaan pada web view:
- **7.418 sel rintangan (74,18%)**
- **2.582 sel jalan (25,82%)** membentuk jaringan terhubung dengan variasi rute:
  - Tol melingkar di batas luar kota
  - Arteri bersilangan di pusat kota
  - Kampung di area pemukiman barat
  - Gang tikus menghubungkan blok-blok padat
  - Tanjakan sebagai rute pintas di kawasan industri

---

## Struktur Proyek

```text
├── CMakeLists.txt         # Konfigurasi build C++ (CMake)
├── README.md              # Dokumentasi utama proyek
├── docs/
│   ├── CHECKLIST_FASE_1.md# Pelacakan progres tugas tim Fase 1
│   └── images/            # Screenshot antarmuka web
├── maps/
│   ├── README.md          # Dokumentasi spesifikasi peta
│   ├── tiny_10x10.txt     # Peta uji kecil Fase 2 (3 rute target)
│   └── map_01.txt         # Peta demo 100x100 format teks
├── src/
│   ├── types.h            # Definisi struktur data (CostVector, GridMap) & bobot
│   ├── main.cpp           # Program utama CLI
│   ├── graph.h / .cpp     # Representasi graf grid (Fase 1)
│   ├── generator.h / .cpp # Pembangkit / loader peta
│   ├── cost.h / .cpp      # Operasi CostVector & dominasi (Fase 2)
│   └── pareto.h / .cpp    # Algoritma Pareto-Dijkstra (Fase 2)
├── tools/
│   ├── view_map.py        # Visualisasi peta ANSI di terminal
│   └── export_map.js      # Generator ekspor dari web ke map_01.txt
└── web/
    ├── index.html         # Shell antarmuka visualisasi
    ├── app.js             # Engine kanvas peta, tema, & lapisan
    └── map.css            # Styling antarmuka
```

---

## Panduan Menjalankan

### 1. Visualisasi Web
Buka antarmuka interaktif:
```bash
# Jalankan web server lokal sederhana
cd web && python3 -m http.server 8000
```
Buka browser di `http://localhost:8000`. Fitur antarmuka meliputi:
- **Zoom & Pan**: Scroll mouse untuk perbesar/perkecil, drag untuk geser peta.
- **Panel Lapisan**: Nyalakan/matikan jalan, kemacetan, marka, zebra cross, rambu, grid, serta **Warna jenis kotak** (`types.h`).
- **Detail Sel**: Arahkan kursor atau klik sel mana pun untuk melihat koordinat, jenis kotak, dan 4 bobotnya.
- **Tema**: Toggle mode Terang / Gelap.

### 2. Pratinjau Peta di Terminal
```bash
# Pratinjau default (tabel statistik + potongan grid 60x30)
python3 tools/view_map.py

# Tampilkan seluruh grid 100x100
python3 tools/view_map.py --full

# Potong koordinat tertentu (misal x=0..40, y=0..25)
python3 tools/view_map.py --crop --x 0 --y 0 --w 40 --h 25
```

### 3. Ekspor Ulang Peta
Jika desain grid pada `web/app.js` diperbarui, jalankan:
```bash
node tools/export_map.js
```

### 4. Build Proyek C++
```bash
mkdir -p build && cd build
cmake ..
make
```
Perintah cadangan langsung via `g++`:
```bash
g++ -std=c++17 src/main.cpp -Isrc -o pareto-dijkstra
```

---

## Status Pengembangan

- **Fase 1: Fondasi dan Peta** *(Sedang berjalan)*:
  - [x] Struktur proyek, Git, CMake, dan dokumen checklist.
  - [x] Definisi `types.h` final dan penguncian bobot 7 jenis kotak.
  - [x] Frontend visualisasi peta interaktif 100×100.
  - [x] Peta utama demo `maps/map_01.txt` (100×100) dan tool terminal.
  - [ ] Implementasi fungsi `loadMap`, `printMap`, `cellToId`, `getStepCost` di C++.
- **Fase 2: Mesin Rute (Pareto-Dijkstra)** *(Sedang berjalan)*:
  - [x] **F2-02**: `getStepCost` dan `loadMap` mendukung 7 jenis kotak (`# . T A K S U`), serta `maps/tiny_10x10.txt` berhasil dimuat.
  - [x] **F2-03**: `zeroCost`, `addCost`, `getValue` di `src/cost.cpp`.
  - [x] **F2-04**: `dominates` dan `weaklyDominates` di `src/cost.cpp`.
  - [ ] `buildGraph`, `dijkstraSingle`, dan algoritma Pareto-Dijkstra.
  - [ ] Integrasi rute optimal ke visualisasi web.
