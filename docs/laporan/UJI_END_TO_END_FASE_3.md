# Uji End-to-End Fase 3 (F3-15)

_Dokumen ini mencatat tiga skenario yang dijalankan dari terminal sampai dimuat
di web, sesuai kartu F3-15._

Tanggal: **11 Desember 2026** · mesin macOS · Chromium (OpenCode in-app browser)

## Cara menjalankan

```bash
./tests/run_all.sh          # atau cmake --build build --target check
tools/verify_f3_15.sh       # hanya skenario CLI F3-15
```

Keluaran `result.json` dari skrip berada di `.cache/f3_15/`.

## Hasil CLI

| # | Skenario | Perintah | Harapan | Hasil |
|---|----------|----------|---------|-------|
| 1 | `tiny_10x10.txt` | `--map maps/tiny_10x10.txt --start 4 1 --goal 4 8` | 3 rute persis Bagian 4.6 | **Lolos**: rute 1/2/3, julukan dan angka persis, `paretoOnlyCount` 0 |
| 2 | `uji_c_terpisah_8x6.txt` | `--map maps/uji_c_terpisah_8x6.txt --start 1 1 --goal 1 6` | `no_route` | **Lolos**: `status` `no_route`, `routes` dan `singles` kosong |
| 3 | `map_01.txt` | `--map maps/map_01.txt --start 18 0 --goal 18 2` | peta 100×100, tanpa crash | **Lolos**: 1 rute, JSON valid, `truncated` false |

## Hasil di Web

Web dibuka langsung dari `web/index.html` (tanpa server). Peta demo yang tampil
otomatis adalah `maps/map_01.txt` 100×100.

| # | File dimuat | Badge | Peringatan | Isi panel |
|---|-------------|-------|------------|-----------|
| 1 | `.cache/f3_15/tiny.json` | Dimuat, cek peringatan | Ukuran/file peta berbeda (10×10 vs 100×100) | 3 rute tampil benar: angka, julukan, dan 4 baris Dijkstra; jalur tidak digambar karena peta demo bukan peta tiny |
| 2 | `.cache/f3_15/noroute.json` | Tanpa rute, cek peringatan | Ukuran/file peta berbeda (8×6 vs 100×100) | “Tidak ada jalur untuk titik ini.” dan “Tidak ada data Dijkstra untuk titik ini.” |
| 3 | `.cache/f3_15/map_01.json` | Siap | Tidak ada | 1 rute tampil benar, `routeMatchesMap` true, rute bisa disorot |

## Catatan

1. Peringatan peta pada skenario 1 dan 2 adalah perilaku yang diharapkan
   (F3-08/Bagian 4.7): peta demo web masih 100×100, sehingga hasil dari peta
   10×10 dan 8×6 tidak bisa mencocokkan jalur. Tabel rute dan panel perbandingan
   tetap terbaca benar.
2. Skenario 3 memakai peta 100×100 yang sama dengan peta demo, sehingga tidak ada
   peringatan dan rute dapat disorot kuning.
3. Skrip `tools/verify_f3_15.sh` juga terdaftar di CTest (`test_f3_15`), jadi
   ketiga skenario CLI ikut dijalankan saat `ctest` atau `--target check`.

**Kesimpulan:** rantai penuh `maps/*.txt` → `pareto-dijkstra` → `result.json` →
web bekerja pada ketiga skenario yang diminta.