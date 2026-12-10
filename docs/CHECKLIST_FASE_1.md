# Checklist Fase 1: Fondasi dan Peta

_Dokumen ini digunakan untuk melacak progres penyelesaian Fase 1 oleh seluruh anggota tim._

## 1. Setup & Fondasi

- [x] **F1-03** | Tulis `types.h` final dan kunci angka bobot jenis kotak _(Level: 🟡 | Est: 2 jam | PIC: Lead)_  
       _(Sudah selesai: `types.h` dengan konstanta COST_NORMAL, COST_TOLL, COST_ARTERI, COST_KAMPUNG, COST_TIKUS, COST_TANJAKAN sudah di-commit)_
- [x] **F1-01** | Siapkan repositori Git dan struktur folder _(Level: 🟢 | Est: 2 jam | Butuh: -)_
- [x] **F1-02** | Buat `CMakeLists.txt` dan catat perintah cadangan `g++` di README _(Level: 🟡 | Est: 2 jam | Butuh: F1-01)_

## 2. Logika & Fungsi Inti C++

- [x] **F1-04** | Fungsi `cellToId`, `idToCell`, `isWalkable` _(Level: 🟢 | Est: 2 jam | Butuh: F1-03)_  
       _(Sudah selesai: `src/graph.cpp` sesuai spec — `cellToId` = `baris*lebar+kolom` (-1 bila di luar), `idToCell` bertipe `void` (isi -1 bila id invalid), `isWalkable` false bila di luar peta atau `#`; diuji dengan peta 12×6 Bagian 4.1)_
- [x] **F1-05** | Fungsi `getStepCost` _(Level: 🟢 | Est: 1 jam | Butuh: F1-03)_  
       _(Sudah selesai: `CostVector getStepCost(char)` sesuai spec, `switch-case` untuk `# . T A K S U`; rintangan/huruf tak dikenal mengembalikan semua nol; menangani 'A' dan 'S')_
- [x] **F1-06** | Fungsi `loadMap` (baca dan validasi file peta) _(Level: 🟡 | Est: 4 jam | Butuh: F1-03)_  
       _(Sudah selesai: `src/generator.cpp` loadMap dengan validasi lengkap — file tidak ada, header invalid, dimensi ≤0, baris kurang, panjang baris mismatch, karakter invalid (hanya # . T K U A S); 7 test case lolos: 2 valid + 5 file rusak ditolak dengan pesan jelas)_
- [x] **F1-07** | Fungsi `printMap` (cetak peta di terminal) _(Level: 🟢 | Est: 2 jam | Butuh: F1-03)_  
       _(Sudah selesai: `src/generator.cpp` — peta kecil (≤40×40) dicetak persis seperti isi file; peta besar (100×100) diberi nomor kolom di atas & nomor baris di kiri; diuji di `tests/test_f1_07.cpp`)_

## 3. Aplikasi Utama & Peta

- [x] **F1-08** | `main.cpp`: Menu awal (muat peta, tampilkan peta, keluar) _(Level: 🟢 | Est: 3 jam | Butuh: F1-06, F1-07)_  
       _(Sudah selesai: `src/main.cpp` menu 1/2/0 dengan `switch-case` + perulangan; menangani peta belum dimuat, nama file salah, dan input bukan angka; lolos `tests/test_f1_08.cpp`)_
- [x] **F1-09** | Gambar 3 peta uji kecil (file teks di folder `maps/`) _(Level: 🟢 | Est: 2 jam | Butuh: F1-03)_  
       _(Sudah selesai: `maps/uji_a_lurus_10x6.txt` (jalur lurus), `maps/uji_b_dua_jalur_10x7.txt` (Tol vs Kampung), `maps/uji_c_terpisah_8x6.txt` (terputus rintangan); ketiganya lolos `loadMap` dan diuji di `tests/test_f1_09.cpp`)_
- [x] **F1-10** | Siapkan peta 100 x 100 pertama (jalur sudah ditentukan) _(Level: 🟡 | Est: 4 jam | Butuh: F1-03 | PIC: Lead)_  
       _(Sudah selesai: `maps/map_01.txt` 100×100 hasil translasi peta web seed 20261124; 74,18% rintangan, koridor Tol/Arteri/Kampung/Tanjakan/Tikus, pratinjau terminal `tools/view_map.py` & web)_

## 4. Tampilan Web (Frontend)

- [x] **F1-11** | Web: Kerangka `index.html` + Tailwind CDN + `style.css` cadangan _(Level: 🟢 | Est: 3 jam | Butuh: F1-01)_  
       _(Sudah selesai: `web/index.html`, Tailwind Browser CDN v4, `web/map.css`, panel Rute/Lapisan/Legenda)_
- [x] **F1-12** | Web: Pilih file peta lalu tampilkan sebagai grid berwarna _(Level: 🟡 | Est: 5 jam | Butuh: F1-11)_  
       _(Sudah selesai: kanvas 100×100 dengan generator desain seed `20261124`, zoom/pan, tema terang/gelap)_
- [x] **F1-13** | Web: Legenda warna dan info peta (ukuran, jumlah kotak jalan) _(Level: 🟢 | Est: 2 jam | Butuh: F1-12)_  
       _(Sudah selesai: legenda 7 tipe `types.h`, info peta, detail sel, serta lapisan jalan/kemacetan/marka/zebra/rambu/lampu)_

## 5. Dokumentasi & Laporan

- [x] **F1-14** | Laporan: Draft Bab 1 Pendahuluan _(Level: 🟢 | Est: 4 jam | Butuh: -)_  
       _(Sudah selesai: `docs/laporan/BAB_1_PENDAHULUAN.md` — latar belakang, rumusan masalah, tujuan, batasan, manfaat, metodologi, dan sistematika penulisan)_
- [x] **F1-15** | Laporan: Draft Bab 2 (bagian graf dan representasi grid) _(Level: 🟡 | Est: 4 jam | Butuh: Panduan Awal)_  
       _(Sudah selesai: `docs/laporan/BAB_2_GRAF_DAN_GRID.md` — definisi graf, representasi grid, pemetaan indeks, model data & format peta, tujuh jenis kotak, validasi, serta bobot sisi dan biaya lintasan. Bagian 2.5+ dilanjutkan di `docs/laporan/BAB_2_LANJUTAN.md`)_

## 6. Pengujian & Penutupan Fase

- [x] **F1-16** | Uji manual akhir fase dan catat bug _(Level: 🟢 | Est: 2 jam | Butuh: F1-08, F1-12)_  
       _(Sudah selesai: `docs/laporan/UJI_MANUAL_FASE_1.md` — 6 peta resmi dimuat di terminal (termasuk `map_01.txt` 2.582 simpul/5.502 edge), 7 berkas rusak/tidak ada ditolak dengan pesan jelas, `printMap` cocok dengan isi berkas, web 100×100 tampil tanpa error lewat HTTP, dan build CMake + `g++ -Wall -Wextra` bersih. Tidak ada bug penting; satu catatan: `fetch` peta gagal bila web dibuka lewat `file://`, sudah ada fallback generator)_

---

### Kriteria Selesai Fase 1 (Definition of Done)

- [x] Semua tugas di atas berstatus `[x]` atau dibatalkan dengan alasan jelas.
- [x] Program bisa di-build dengan CMake dan perintah cadangan `g++` tanpa warning. _(Diverifikasi di `docs/laporan/UJI_MANUAL_FASE_1.md` §1)_
- [x] Tidak ada `class` dan tidak ada fungsi di dalam `struct`. _(Ditulis sebagai fungsi bebas di `src/*.h` dan `src/*.cpp`)_
- [ ] Semua fungsi sudah ditinjau (code review) minimal oleh satu anggota lain. _(Menunggu review anggota tim lain; belum dapat dibuktikan dari repository)_
- [x] Peta uji kecil dan peta 100x100 bisa dimuat dan ditampilkan dengan benar di terminal dan web. _(Terminal: semua peta; web: `map_01.txt` 100×100 tampil dengan legenda dan tanpa error konsol lewat HTTP)_
- [x] Draft Bab 1 dan awal Bab 2 sudah ada dan direview. _(Draft: `docs/laporan/BAB_1_PENDAHULUAN.md` dan `docs/laporan/BAB_2_GRAF_DAN_GRID.md`; bagian lanjutan di `BAB_2_LANJUTAN.md`)_

> **Catatan untuk Lead:** Setelah semua checklist di atas terpenuhi, tugas selanjutnya adalah membuat dokumen **Fase 2: Mesin Rute**.
