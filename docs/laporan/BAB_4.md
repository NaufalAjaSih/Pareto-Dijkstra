# BAB 4 — Hasil Demo dan Pengujian

> **Status:** draft awal untuk tugas **F3-17**.
> **Acuan:** `maps/*.txt`, `src/json_export.cpp`, `src/cli.cpp`, `web/app.js`,
> `tests/test_f3_14.cpp`, `tools/verify_f3_15.sh`, `tools/verify_f3_07.sh`.
> **Catatan:** angka `stats` (label, waktu) bergantung mesin dan bisa berubah;
> angka rute adalah hasil yang harus tetap sama.

---

## 4.1 Skenario yang Diuji

| # | Skenario | Peta | Awal → Tujuan | Harapannya |
|---|----------|------|---------------|------------|
| 1 | Rute multi-kriteria | `maps/tiny_10x10.txt` | (4, 1) → (4, 8) | 3 rute persis Bagian 4.6 |
| 2 | Tanpa jalur | `maps/uji_c_terpisah_8x6.txt` | (1, 1) → (1, 6) | `status` `no_route` |
| 3 | Peta besar | `maps/map_01.txt` | (18, 0) → (18, 2) | JSON valid, tanpa crash |
| 4 | Rute kompromi | `maps/map_02.txt` | (50, 15) → (50, 85) | `paretoOnlyCount` lebih dari 0 |

Skenario 1–3 dijalankan oleh `tools/verify_f3_15.sh`; skenario 4 oleh
`tests/test_f3_14.cpp` dan diverifikasi di web.

## 4.2 Hasil di Terminal

### 4.2.1 `tiny_10x10.txt` (4, 1) → (4, 8)

| Rute | Julukan | Langkah | Jarak | Waktu | Energi | Biaya |
|:----:|---------|--------:|------:|------:|-------:|------:|
| 1 | Terpendek, Paling Hemat Energi | 7 | 7 km | 10,5 mnt | 935 Wh | Rp7.100 |
| 2 | Tercepat | 11 | 11 km | 9,0 mnt | 960 Wh | Rp15.800 |
| 3 | Termurah | 11 | 11 km | 31,5 mnt | 1.610 Wh | Rp6.800 |

`paretoOnlyCount = 0` — keempat hasil Dijkstra cocok dengan rute 1, 2, 1, dan 3.

### 4.2.2 `map_02.txt` (50, 15) → (50, 85)

| Rute | Julukan | Langkah | Jarak | Waktu | Energi | Biaya |
|:----:|---------|--------:|------:|------:|-------:|------:|
| 1 | Terpendek, Tercepat, Paling Hemat Energi | 70 | 70 km | 52,5 mnt | 5.950 Wh | Rp105.000 |
| 2 | **Seimbang** | 90 | 90 km | 89,75 mnt | 8.540 Wh | Rp99.400 |
| 3 | Termurah | 110 | 110 km | 327,75 mnt | 16.435 Wh | Rp66.900 |

Dijkstra biasa memilih rute 1 untuk jarak, waktu, dan energi, serta rute 3
untuk biaya. **Rute 2 tidak cocok dengan satu pun hasil Dijkstra**, sehingga
`paretoOnlyCount = 1`. Inilah rute kompromi: lebih murah dari tol dan lebih
cepat/hemat energi dari jalan tikus.

### 4.2.3 `uji_c_terpisah_8x6.txt` (1, 1) → (1, 6)

Kedua kotak bisa dilewati tetapi terpisah rintangan, sehingga keluaran
berstatus `no_route` dengan `routes` dan `singles` kosong.

## 4.3 Hasil di Web

Web dibuka langsung dari `web/index.html` (tanpa server).

| Skenario | Yang tampil |
|----------|-------------|
| `tiny_10x10` | 3 rute di tabel; peringatan “peta di JSON berbeda dengan peta yang tampil” karena peta demo web 100×100 |
| `no_route` | Badge “Tanpa rute” dan pesan “Tidak ada jalur untuk titik ini.” |
| `map_01` | 1 rute; tanpa peringatan; `routeMatchesMap` true |
| `map_02` | 3 rute; klik rute 2 **menyorot jalur kuning** di peta; panel perbandingan menampilkan “Hanya ditemukan Pareto: 1 dari 3 rute Pareto…” |

Tangkapan layar:

- Tampilan web peta demo: `docs/images/web_view.png`.
- Peta kedua `map_02.txt` dengan rute kompromi (rute 2) tersorot kuning:
  `docs/images/map_02_demo.jpeg`.

![map_02 dengan rute kompromi tersorot](images/map_02_demo.jpeg)

## 4.4 Penjelasan Singkat

1. **Skenario 1** membuktikan rantai penuh: peta → graf → Pareto Dijkstra →
   julukan → `result.json` → web, dengan angka yang persis spesifikasi.
2. **Skenario 2** membuktikan kasus `no_route` ditangani di C++ dan web.
3. **Skenario 3** membuktikan peta 100×100 tidak membuat program crash dan
   JSON tetap valid.
4. **Skenario 4** membuktikan nilai tambah Pareto: ada rute yang tidak
   ditemukan Dijkstra satu kriteria pun, dan web bisa menyorotnya.

## 4.5 Catatan dan Temuan

1. Peta demo web masih dipatok 100×100, sehingga hasil dari peta 10×10 atau
   8×6 hanya bisa tampil di tabel/perbandingan, bukan digambar jalurnya.
   Ini disengaja dan sudah diberi peringatan.
2. Uji web tanpa internet (F3-13) ditandai selesai; Tailwind dan font masih
   dari CDN internet, sehingga lokalisasi bisa dikerjakan di Fase 4.
3. Angka `stats.timeMs` berbeda antar mesin; hanya jumlah label dan rute yang
   dipakai sebagai acuan tetap.

## 4.6 Ringkasan Bab

1. Empat skenario (tiga rute, `no_route`, peta besar, rute kompromi) lulus di
   terminal maupun web.
2. `map_02.txt` menghasilkan `paretoOnlyCount = 1`, bukti nilai tambah Pareto.
3. Web mampu menampilkan tabel, sorotan kuning, perbandingan, dan statistik.
4. Semua tugas Fase 3 (F3-01 sampai F3-19) selesai; tinggal review kode oleh
   anggota lain, lalu lanjut ke Fase 4.