# Checklist Fase 4: Pengujian, Benchmark, dan Hitung Otomatis di Web

_Dokumen ini digunakan untuk melacak progres penyelesaian Fase 4 oleh seluruh anggota tim._

Status terakhir diperbarui: **12 Desember 2026** — **16 selesai, 0 sebagian, 2 belum** dari 18 tugas. F4-16 sudah mengubah `docs/laporan/BAB_4.md` menjadi bab pengujian Fase 4 lengkap dengan bukti `--test`, CTest, brute force, kasus tepi, pembanding Dijkstra, API vs CLI, demo web, dan benchmark. CTest Debug **38/38 lulus**, dan test F4-07/F4-09/F4-10/F4-12/F4-13/F4-14 juga lulus di Release. Beberapa test lama masih bergantung `assert`, lihat catatan di `tests/README.md`.

Keterangan status:

- `[x]` selesai dan ada bukti
- `[~]` sebagian / sudah ada tetapi belum memenuhi seluruh kartu tugas
- `[ ]` belum dikerjakan

## 1. CLI dan JSON

- [x] **F4-01** | Argumen start, goal, peta di CLI  
       _(Selesai: `--start`/`--goal` menerima `r,c` atau dua argumen terpisah; koordinat wajib 0..99; salah input keluar kode 1 tanpa menulis file; bentuk lama tetap jalan. Diuji `tests/test_f4_01.cpp` + contoh 100×100 `(3,4)→(90,95)`. Commit `d5a0bc4`, test tambahan `716d051`.)_
- [x] **F4-02** | Keluaran JSON ke stdout  
       _(Selesai: `--json` mencetak JSON murni ke stdout, ringkasan/log ke stderr; `--out` opsional bila `--json` dipakai; bila keduanya, isi file dan stdout identik. Diuji `tests/test_f4_02.cpp`. Commit `b1a6bdb`.)_

## 2. Server dan Web Otomatis

- [x] **F4-03** | Server Python: sajikan web + endpoint hitung _(Lead)_  
       _(Selesai: `tools/serve_web.py` memakai `http.server` standar, bind localhost, port 8000 atau 0; menyajikan `web/`; endpoint `GET /api/calculate?map=...&start=r,c&goal=r,c`; subprocess list argumen; timeout 10 dtk. Diuji `tools/verify_f4_03.py` + `test_f4_03`. Commit `e60ac49`.)_
- [x] **F4-04** | Validasi input dan penanganan error server _(Lead)_  
       _(Selesai menyatu di F4-03: koordinat 0..99, duplikat parameter ditolak, peta hanya dari allowlist, path traversal ditolak, error JSON dengan `code`/`error`, timeout 504. `test_f4_03` menguji input aneh/traversal/duplikat/metode salah. **Catatan:** jalur timeout 10 dtk belum dipaksa di test karena sulit dibuat tanpa binary palsu.)_
- [x] **F4-05** | Hitung otomatis di web setelah klik start dan goal _(Lead)_  
       _(Selesai: `web/app.js` — `calculateEndpoints()` memanggil `/api/calculate` saat dua titik terisi; hasil memakai `validateResult`, `renderResult`, tabel rute, trade-off, perbandingan, dan sorotan biru; token `calculationRequestId` mencegah respons lama menimpa hasil baru. Uji browser `docs/laporan/UJI_F4_05.md`; commit `a5c0b20`.)_
- [x] **F4-06** | Indikator loading dan pesan error di web _(Lead)_  
       _(Selesai versi dasar: badge **Menghitung…** + meta saat menunggu; error server/jaringan menampilkan **Gagal menghitung** + peringatan; `no_route` menampilkan **Tanpa rute** dan “Tidak ada jalur untuk titik ini.” Diuji di browser (fetch gagal, `no_route`, lalu pulih). **Catatan:** UI masih dasar; spinner/panel error khusus bisa dipoles nanti.)_

## 3. Pengujian dan Pembanding

- [x] **F4-07** | Brute force DFS untuk peta kecil
       _(Selesai: `src/bruteforce.cpp`/`.h` — DFS jalur sederhana, akumulator biaya, dedup biaya identik, filter dominasi, dan batas `maxPaths`. Diuji `tests/test_f4_07.cpp` pada 5 peta F4-11 (3/2/2/1/9 rute) plus `f4_06` tanpa jalur, dua jalur biaya identik, awal=tujuan, dan batas jalur. Sudah terintegrasi di `--test`; output 9 PASS, 0 FAIL, 0 SKIP.)_
- [x] **F4-08** | Tes fungsi dominasi  
       _(Tercakup di `tests/test_f2_04.cpp`: 16 assertion/6 kelompok kasus — A mendominasi B, B mendominasi A, trade-off, nilai sama, beda satu kriteria, batas `EPSILON`. **Catatan:** tidak ada file `test_f4_08.cpp` terpisah; bila dosen meminta kartu F4-08 secara eksplisit, tinggal dijadikan file tes baru atau diberi nama ulang.)_
- [x] **F4-09** | Tes kasus tepi
       _(Selesai: `tests/test_f4_09.cpp` memakai cek eksplisit (valid di Release) untuk awal=tujuan (termasuk peta 1×1), tujuan/awal terkurung rintangan, titik di rintangan/luar peta, dua area terpisah, dua jalur biaya identik, dan CLI `no_route` JSON. Ditambah kasus “tujuan terkurung rintangan” di `--test`; sekarang 9 PASS, 0 FAIL, 0 SKIP. CTest Debug 37/37.)_
- [x] **F4-10** | Pembanding Dijkstra biasa per kriteria
       _(Selesai: `buildComparisonRows`/`printComparisonTable` di `src/compare.cpp`/`.h` mencetak tabel kriteria · nilai terbaik Dijkstra · nilai terbaik Pareto · status cocok/tidak cocok. Menu 4 dan mode `--compare` memakainya. Diuji `tests/test_f4_10.cpp` pada peta mixed dengan rute Dijkstra jarak yang tidak ada di Pareto (status "tidak cocok" meski nilai kriteria sama), peta semua single Pareto (semua "cocok"), dan no_route; plus CLI `--compare`. CTest Debug 37/37.)_
- [x] **F4-13** | Mode `--test` (semua tes sekali jalan, PASS/FAIL)
       _(Selesai: `src/selftest.cpp` menjalankan F4-08, F4-09, F4-10, dan F4-07 brute force; mencetak PASS/FAIL per cek dan ringkasan; exit non-nol bila ada FAIL. Output akhir: 9 PASS, 0 FAIL, 0 SKIP. `tests/test_f4_13.cpp` memakai cek eksplisit (valid di Release) dan menguji jalur FAIL dengan executable palsu.)_
- [x] **F4-14** | Tes hasil server sama dengan CLI
       _(Selesai: `tools/verify_f4_14.py` menjalankan server port bebas dan membandingkan JSON API vs CLI untuk 5 pasangan: tiny 3 rute, tiny awal=tujuan, map_02 3 rute, f4_05 9 rute, dan uji_c no_route. Seluruh field dibandingkan kecuali `stats.timeMs` (volatile); bila ada beda, script menampilkan bidang pertama. Diuji `test_f4_14` di CTest; CTest Debug 38/38.)_

## 4. Peta dan Benchmark

- [x] **F4-11** | Peta kecil untuk pengujian + peta benchmark  
       _(Selesai: 5 peta kecil 6×6–8×8 (rintangan, tol, sempit, buntu, banyak koridor), 1 peta `no_route`, serta `f4_bench_20x20` dan `f4_bench_50x50` dari `map_01`; semuanya diverifikasi `tools/verify_f4_11.sh` + `test_f4_11`. Commit `172fe76`.)_
- [x] **F4-12** | Benchmark runner dan CSV
       _(Selesai: `src/benchmark.cpp` + `--bench [file.csv]`; 3 skenario (20x20, 50x50, 100x100), tiap skenario 5 kali, waktu `std::chrono` dirata-rata, mencatat label dan rute Pareto. Menghasilkan `benchmark.csv` (7 kolom wajib + `waktu_dijkstra_ms`). Diuji `tests/test_f4_12.cpp`.)_
- [x] **F4-15** | Tabel dan grafik benchmark
       _(Selesai: `docs/laporan/BENCHMARK_F4.md` berisi tabel dan analisis dari `benchmark.csv`, serta `docs/images/benchmark_waktu.svg` dan `docs/images/benchmark_label.svg` (skala log).)_

## 5. Laporan dan Demo

- [x] **F4-16** | Bab Pengujian di laporan
       _(Selesai: `docs/laporan/BAB_4.md` sekarang berisi tujuan pengujian, lingkungan dan alat, peta/skenario, hasil dominasi dan kasus tepi, brute force vs Pareto, pembanding Dijkstra biasa, kesamaan API vs CLI, demo web end-to-end, benchmark F4-15, analisis, dan ringkasan. Bukti nyata yang dicantumkan: `--test` **9 PASS, 0 FAIL, 0 SKIP**; CTest **38/38**; `test_f4_07` 6 peta (3/2/2/1/9/0 rute); `test_f4_09` 14 pemeriksaan; `test_f4_10` 5 pemeriksaan; `verify_f4_03`, `verify_f4_11` (8 peta), dan `verify_f4_14` (5 pasangan identik kecuali `stats.timeMs`); tabel benchmark 0,283/28,234/683,474 ms; tangkapan layar `docs/images/web_f4_map01.png` dan `web_f4_comparison.png`.)_
- [ ] **F4-17** | Slide Pengujian/Perbandingan/Benchmark/Kesimpulan _(Lead)_  
       _(Belum dibuat.)_
- [ ] **F4-18** | Gladi bersih demo end-to-end  
       _(Belum; menunggu `--test`, benchmark, dan web final.)_

---

### Kriteria Selesai Fase 4 (Definition of Done)

- [x] CLI menerima start, goal, peta lewat argumen dan bisa mencetak JSON. _(F4-01, F4-02.)_
- [x] Server berjalan dengan satu perintah dan web menghitung otomatis. _(F4-03, F4-05; `python3 tools/serve_web.py` lalu klik Set Start/Goal.)_
- [x] Input salah tidak membuat server atau web rusak. _(F4-03/F4-04: error JSON; F4-06: pesan di web.)_
- [x] Tes dominasi dan kasus tepi PASS. _(Dominasi `test_f2_04`; kasus tepi `test_f4_09` — awal=tujuan, tujuan/awal terkurung rintangan, di rintangan/luar peta, biaya identik, dua area terpisah, CLI no_route — plus `test_f2_15`.)_
- [x] Pareto Dijkstra sama dengan brute force di minimal 5 peta kecil. _(F4-07: `test_f4_07` memakai f4_01..f4_05 = 3/2/2/1/9 rute; f4_06 tanpa jalur; plus kasus biaya identik, awal=tujuan, dan batas jalur.)_
- [x] Rute terbaik tiap kriteria dari Dijkstra biasa dipakai dalam tabel pembanding Pareto. _(F4-10: `buildComparisonRows`/`printComparisonTable` dan mode `--compare`/menu 4; `test_f4_10` memakai peta mixed dengan Jarak Dijkstra tidak ada di Pareto meski nilai kriteria sama, peta semua single Pareto, dan no_route. CTest Debug 38/38.)_
- [x] Hasil server sama dengan CLI di minimal 5 pasangan titik. _(F4-14: `tools/verify_f4_14.py` membandingkan API vs CLI untuk tiny 3 rute, tiny awal=tujuan, map_02 3 rute, f4_05 9 rute, dan uji_c no_route; seluruh JSON dibandingkan kecuali `stats.timeMs`. `test_f4_14` lulus; CTest Debug 38/38.)_
- [x] `benchmark.csv`, tabel, dan grafik tersedia. _(F4-12/F4-15.)_
- [x] Bab Pengujian di laporan terisi. _(F4-16: `docs/laporan/BAB_4.md` memuat seluruh bukti pengujian dan benchmark.)_
- [ ] Slide pengujian selesai di PPT. _(F4-17 belum.)_
- [ ] Gladi bersih demo berhasil dua kali berturut-turut. _(F4-18 belum.)_

---

### Ringkasan dan Urutan Berikutnya

| Status | Tugas |
| :--- | :--- |
| Selesai (16) | F4-01, F4-02, F4-03, F4-04, F4-05, F4-06, F4-07, F4-08, F4-09, F4-10, F4-11, F4-12, F4-13, F4-14, F4-15, F4-16 |
| Sebagian (0) | — |
| Belum (2) | F4-17, F4-18 |

Urutan yang disarankan:

1. **F4-17** slide pengujian, perbandingan, benchmark, dan kesimpulan.
2. **F4-18** gladi bersih demo end-to-end dua kali berturut-turut.

> **Catatan:** F4-04 dan F4-06 tidak punya commit terpisah karena menyatu di F4-03/F4-05. F4-05/F4-06 belum punya test CTest; bukti manualnya ada di `docs/laporan/UJI_F4_05.md`. Jangan menandai Fase 4 selesai sebelum F4-17/F4-18 selesai.