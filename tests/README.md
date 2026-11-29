# Test Fase 1

Semua test otomatis untuk Fase 1 dikumpulkan di folder ini dan dijalankan lewat
**CTest**. Setiap file `test_f1_XX.cpp` memetakan ke satu kartu tugas.

## Cara menjalankan semua test sekaligus

```bash
# Dari root proyek
./tests/run_all.sh
```

Atau manual:

```bash
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
```

Dengan CMake target praktis:

```bash
cmake --build build --target check
```

## Daftar test

| Test | Tugas | Cakupan |
|------|-------|---------|
| `test_f1_04` | F1-04 | `cellToId`, `idToCell`, `isWalkable` (peta 12×6 dari spec) |
| `test_f1_05` | F1-05 | `getStepCost` untuk semua jenis kotak + huruf tak dikenal |
| `test_loadmap` | F1-06 | `loadMap` valid (12×6, 100×100, 3 peta uji) dan semua kasus rusak |
| `test_f1_07` | F1-07 | `printMap` peta kecil (persis) & peta besar (bernomor) |
| `test_f1_08` | F1-08 | Integrasi menu `main.cpp` (muat, tampilkan, salah nama file, keluar) |
| `test_f1_09` | F1-09 | 3 peta uji: jalur lurus, dua jalur beda jenis, terputus rintangan |
| `test_f1_10` | F1-10 | Peta demo 100×100: ukuran, karakter valid, mayoritas rintangan |

## Catatan F1-08

`test_f1_08` menjalankan executable `pareto-dijkstra` dengan input terskrip.
Selama `src/main.cpp` masih berupa placeholder *Hello World*, test akan
mencetak `SKIP` dan dianggap lolos. Begitu menu F1-08 diimplementasikan,
test ini langsung memverifikasi perilaku menu.

## Catatan format peta F1-10

`maps/map_01.txt` disimpan sebagai grid mentah (tanpa header) karena dipakai
oleh web (`web/app.js`) dan `tools/view_map.py`. Untuk `loadMap` (format
Bagian 4.1 yang memerlukan baris `lebar tinggi`), dipakai
`maps/map_01_with_header.txt` yang berisi grid identik. `test_f1_10`
memastikan kedua file tetap sinkron.
