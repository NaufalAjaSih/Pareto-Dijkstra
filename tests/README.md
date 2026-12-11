# Test Fase 1, Fase 2, Fase 3, dan Fase 4

Semua test otomatis untuk Fase 1, Fase 2, Fase 3, dan Fase 4 dikumpulkan di
folder ini dan dijalankan lewat **CTest**. Setiap file `test_fX_XX.cpp` memetakan
ke satu kartu tugas.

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
| `test_f2_05` | F2-05 | `buildGraph`: jumlah simpul/edge, tetangga id 41, bobot dari kotak tujuan, tanpa diagonal |
| `test_f2_06` | F2-06 | `printGraphInfo`: ringkasan graf, detail tetangga id 41, rintangan, id invalid |
| `test_f2_07` | F2-07 | `dijkstraSingle`: rute per kriteria pada `tiny_10x10`, awal=tujuan, tanpa jalur, input invalid |
| `test_f2_08` | F2-08 | `paretoDijkstra`: 3 rute `tiny_10x10`, pruning rute terdominasi, kasus tepi |
| `test_f2_09` | F2-09 | `buildRoute`: rantai induk, rute satu label, indeks invalid, data melingkar/rusak |
| `test_f2_10` | F2-10 | `assignNicknames`: julukan `tiny_10x10`, "Seimbang", nilai seri, panggilan berulang |
| `test_f2_11` | F2-11 | `countParetoOnlyRoutes`: 0 pada `tiny_10x10`, rute kompromi, toleransi `EPSILON`, kasus kosong |
| `test_f2_12` | F2-12 | Integrasi menu cari rute: validasi input, 3 rute `tiny_10x10`, tanpa jalur, awal=tujuan |
| `test_f2_13` | F2-13 | `printRoutes`: detail 3 rute, tabel ringkas, daftar kosong, jalur panjang diringkas |
| `test_f2_15` | F2-15 | End-to-end: tabel Bagian 4.6 persis, julukan, peta uji Fase 1, kasus tepi Bagian 4.7 |
| `test_f3_02` | F3-02 | `escapeJson`, `costToJson`, `pathToJson` |
| `test_f3_03` | F3-03 | `writeResultJson`: status `ok`/`no_route`/`truncated`, `matchesRoute`, `paretoOnlyCount` |
| `test_f3_04` | F3-04 | `findMatchingRoute` dan `countParetoOnlyRoutes` pada `tiny_10x10` dan rute kompromi |
| `test_f3_05` | F3-05 | `parseArgs` dan eksekusi mode perintah CLI |
| `test_f3_06` | F3-06 | Menu "Cari rute dan ekspor JSON": 3 rute, `no_route`, input salah |
| `test_f3_07` | F3-07 | Validasi JSON: 3 rute, tanpa rute, awal = tujuan, tanpa koma berlebih |
| `test_f3_14` | F3-14 | Peta kedua: 3 rute, rute 2 "Seimbang", `paretoOnlyCount` 1 |
| `test_f3_15` | F3-15 | End-to-end CLI: tiny 3 rute, `no_route`, peta 100×100 tanpa crash |
| `test_f4_01` | F4-01 | `parseArgs` format `r,c`/dua argumen, validasi 0..99, eksekusi CLI (comma, bentuk lama, input salah) |
| `test_f4_02` | F4-02 | `--json`: stdout murni JSON, `--out` identik, ringkasan di stderr, `no_route`, input salah |
| `test_f4_03` | F4-03 | Server lokal: beranda/statik, `/api/calculate` sama dengan CLI, alias map, `no_route`, input salah, traversal, duplikat, metode/route salah |
| `test_f4_07` | F4-07 | Brute force DFS vs Pareto di 5 peta F4-11 (3/2/2/1/9 rute), `f4_06` tanpa jalur, biaya identik, awal=tujuan, dan batas jalur |
| `test_f4_09` | F4-09 | Kasus tepi: awal=tujuan, tujuan/awal terkurung rintangan, di rintangan/luar peta, biaya identik, dua area terpisah, dan CLI `no_route` |
| `test_f4_10` | F4-10 | Tabel Dijkstra vs Pareto: status cocok/tidak cocok, nilai kriteria, peta mixed (Jarak tidak cocok meski nilai sama), semua single Pareto, no_route, dan mode CLI `--compare` |
| `test_f4_12` | F4-12 | `--bench` dan CSV: header, 3 skenario, 8 kolom, nilai valid, nama CSV unik per proses |
| `test_f4_13` | F4-13 | `--test` PASS/FAIL, argumen tambahan, jalur FAIL dengan executable palsu, bebas `SKIP` |
| `test_f4_14` | F4-14 | Bandingkan JSON API server vs CLI untuk 5 pasangan (3 rute, awal=tujuan, map_02, 9 rute, no_route); semua field kecuali `stats.timeMs` |
| `test_f4_11` | F4-11 | Delapan peta Fase 4: ukuran, jalur, JSON, `paretoOnlyCount`, potongan benchmark dari map_01 |

## Catatan F1-08

`test_f1_08` menjalankan executable `pareto-dijkstra` dengan input terskrip.
Selama `src/main.cpp` masih berupa placeholder *Hello World*, test akan
mencetak `SKIP` dan dianggap lolos. Begitu menu F1-08 diimplementasikan,
test ini langsung memverifikasi perilaku menu.

## Catatan format peta F1-10

`maps/map_01.txt` memakai format Bagian 4.1: baris pertama berisi header
`100 100`, lalu grid 100x100. `loadMap`, `tools/view_map.py`, dan verifikasi
web (`web/app.js`) sudah mendukung header ini. `test_f1_10` memuat file
tersebut secara langsung dan memeriksa ukuran serta komposisi selnya.

## Catatan F4-05

Hitung otomatis di web belum punya test CTest; verifikasi manual dengan browser
dan server lokal ada di `docs/laporan/UJI_F4_05.md`.

## Catatan build test

Test F4-07/F4-09/F4-10/F4-12/F4-13 memakai cek eksplisit, bukan `assert`, sehingga tetap
bermakna saat dibuild Release (`NDEBUG`). Beberapa test lama masih memakai
`assert`; di Release, cek berbasis assert bisa mati sehingga test bisa lulus
palsu, gagal, atau crash. Untuk validasi full suite, pakai build Debug:

```bash
cmake -S . -B build-debug
cmake --build build-debug -j4
ctest --test-dir build-debug --output-on-failure
```

Build Release tetap dipakai untuk aplikasi/binari. Kalau ingin full suite juga
di Release, test lama perlu diganti jadi cek eksplisit juga; itu pekerjaan
terpisah dari F4-07/F4-12/F4-13.
