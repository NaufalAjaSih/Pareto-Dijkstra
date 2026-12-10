# Checklist Fase 2: Mesin Rute

_Dokumen ini digunakan untuk melacak progres penyelesaian Fase 2 oleh seluruh anggota tim._

Status terakhir diperbarui: **10 Desember 2026** — build bersih (tanpa warning), **20/20 test lulus** (7 test Fase 1 + 13 test Fase 2).

## 1. Fondasi Data & Peta

- [x] **F2-01** | Lengkapi `types.h` (Edge, Graph, Label, RouteResult, SearchStats, konstanta) _(Level: 🟡 | Est: 2 jam | Butuh: - | PIC: Lead)_  
       _(Sudah selesai: `src/types.h` berisi `NUM_CRITERIA`, `EPSILON`, `MAX_LABELS`, serta struct `Edge`, `Graph`, `Label`, `RouteResult`, `SearchStats` sesuai Bagian 4.2)_
- [x] **F2-02** | Perbarui `getStepCost` dan validasi `loadMap` untuk 7 jenis kotak _(Level: 🟢 | Est: 2 jam | Butuh: - | PIC: Vindra Deny Adiswara)_  
       _(Sudah selesai: `getStepCost` menangani `. T A K S U`; `loadMap` menerima `# . T K U A S`; peta `maps/tiny_10x10.txt` termuat tanpa error; diuji di `tests/test_f2_02.cpp` — bobot `A` = 1/1/95/1100 dan `S` = 1/3/150/600)_

## 2. Operasi Biaya & Dominasi

- [x] **F2-03** | Fungsi `zeroCost`, `addCost`, `getValue` _(Level: 🟢 | Est: 2 jam | Butuh: F2-01 | PIC: Vindra Deny Adiswara)_  
       _(Sudah selesai: `src/cost.cpp` — `addCost` menjumlahkan per kriteria, `getValue` memetakan 0 jarak / 1 waktu / 2 energi / 3 biaya (di luar 0..3 = 0); diuji di `tests/test_f2_03.cpp`)_
- [x] **F2-04** | Fungsi `dominates` dan `weaklyDominates` _(Level: 🟡 | Est: 3 jam | Butuh: F2-01 | PIC: Vindra Deny Adiswara)_  
       _(Sudah selesai: `src/cost.cpp` — perbandingan memakai toleransi `EPSILON`; `dominates` butuh tidak lebih buruk di semua kriteria + lebih baik di minimal satu, `weaklyDominates` cukup tidak lebih buruk; seluruh kasus tabel Bagian 3.3 diuji di `tests/test_f2_04.cpp`)_

## 3. Graf

- [x] **F2-05** | `buildGraph`: ubah `GridMap` menjadi `Graph` _(Level: 🟡 | Est: 4 jam | Butuh: F2-01, F2-02)_  
       _(Sudah selesai: `src/graph.cpp` — `numNodes = lebar × tinggi`, `adjList.resize`, tiap kotak jalan memeriksa 4 tetangga (tanpa diagonal), bobot edge = `getStepCost` kotak tujuan; kotak rintangan kosong; diuji di `tests/test_f2_05.cpp` — 38 kotak jalan, 80 edge, id 41 bertetangga 31 `T` / 42 `A` / 51 `S`)_
- [x] **F2-06** | Fungsi cek graf: jumlah simpul jalan, jumlah edge, tetangga satu kotak _(Level: 🟢 | Est: 2 jam | Butuh: F2-05)_  
       _(Sudah selesai: `printGraphInfo` di `src/graph.cpp` + menu "3. Info graf" di `src/main.cpp` — menampilkan ringkasan graf dan detail tetangga satu id; rintangan dan id di luar rentang diberi pesan jelas; diuji di `tests/test_f2_06.cpp`)_

## 4. Algoritma Pencarian

- [x] **F2-07** | `dijkstraSingle`: Dijkstra biasa untuk satu kriteria _(Level: 🟡 | Est: 5 jam | Butuh: F2-03, F2-05)_  
       _(Sudah selesai: `src/dijkstra.cpp` — Dijkstra standar dengan `priority_queue` (kunci `getValue(weight, criterion)`), `totalCost` menjumlahkan 4 kriteria, rekonstruksi lewat `parent`; diuji di `tests/test_f2_07.cpp` — jarak 7 km/10,5 mnt/935 Wh/Rp7.100, waktu 11/9,0/960/15.800, energi sama dengan rute jarak, biaya 11/31,5/1.610/6.800, plus awal=tujuan, tanpa jalur, dan input invalid)_
- [x] **F2-08** | `paretoDijkstra`: algoritma inti _(Level: 🔴 | Est: 10 jam | Butuh: F2-03, F2-04, F2-05 | PIC: Lead)_  
       _(Sudah selesai: `src/pareto.cpp` — antrean `priority_queue<pair<array<double,4>,int>, ..., greater<>>` sesuai Bagian 4.4 (fungsi bantu `toArray`), label disimpan di satu `pool` + `labelsAt[node]`, dua penolakan di `insertLabel` (didominasi label di kotak yang sama, dan didominasi label yang sudah sampai tujuan), penanda `alive` untuk label yang kalah, pemakaian `MAX_LABELS` → `truncated`, lalu label hidup di tujuan dibangun jadi rute via `buildRoute` dan diurutkan leksikografis; diuji di `tests/test_f2_08.cpp` — `tiny_10x10.txt` menghasilkan tepat 3 rute (7/10,5/935/7.100 · 11/9,0/960/15.800 · 11/31,5/1.610/6.800), rute 15 km/Rp10.200 tidak muncul, plus kasus tepi awal=tujuan, tidak ada jalur, id di luar graf, peta lurus, dan dua jalur tol vs tikus)_  
       _(Catatan: pemeriksaan "kotak rintangan atau di luar peta" yang menampilkan pesan tetap menjadi tugas menu F2-12, karena `paretoDijkstra` hanya menerima `Graph`)_
- [x] **F2-09** | `buildRoute`: rekonstruksi jalur dari label _(Level: 🟡 | Est: 3 jam | Butuh: F2-01 | PIC: Lead)_  
       _(Sudah selesai: `src/pareto.cpp` — menelusuri `parentLabel` mundur sampai -1 lalu membalik urutan node; menangani indeks invalid, rantai melingkar, dan parent rusak (path kosong); diuji di `tests/test_f2_09.cpp`)_

## 5. Hasil & Tampilan Terminal

- [x] **F2-10** | `assignNicknames`: julukan otomatis rute _(Level: 🟡 | Est: 3 jam | Butuh: F2-03)_  
       _(Sudah selesai: `src/pareto.cpp` — julukan diberikan per kriteria ("Terpendek", "Tercepat", "Paling Hemat Energi", "Termurah") lalu digabung dengan koma sesuai urutan kriteria; nilai yang sama dalam toleransi `EPSILON` membuat semua pemiliknya mendapat julukan; rute yang tidak unggul di mana pun diberi "Seimbang"; julukan lama dibersihkan dulu sehingga aman dipanggil berulang; diuji di `tests/test_f2_10.cpp` — `tiny_10x10.txt` menghasilkan "Terpendek, Paling Hemat Energi" / "Tercepat" / "Termurah", plus kasus rute kompromi, rute tunggal, nilai seri, panggilan berulang, dan daftar kosong)_
- [x] **F2-11** | `countParetoOnlyRoutes`: hitung rute yang tidak ditemukan Dijkstra biasa _(Level: 🟡 | Est: 3 jam | Butuh: F2-03)_  
       _(Sudah selesai: `src/pareto.cpp` — tiap rute Pareto dibandingkan vektor biaya 4 kriteria dengan semua hasil `dijkstraSingle` memakai toleransi `EPSILON`; rute tanpa pasangan dihitung. Diuji di `tests/test_f2_11.cpp` — 0 pada `tiny_10x10.txt`, rute kompromi dihitung 1, batas toleransi, biaya sama dengan jalur berbeda, dan kasus daftar kosong)_
- [x] **F2-12** | Menu: input titik awal dan tujuan (baris, kolom) dengan validasi, lalu jalankan pencarian _(Level: 🟢 | Est: 3 jam | Butuh: F2-05)_  
       _(Sudah selesai: menu "4. Cari rute" di `src/main.cpp` — meminta baris/kolom awal dan tujuan, menolak input bukan angka, di luar peta, atau rintangan dengan pesan; lalu menjalankan `paretoDijkstra`, `assignNicknames`, `printRoutes`, menampilkan statistik dan pembanding `dijkstraSingle` tiap kriteria; diuji di `tests/test_f2_12.cpp`)_
- [x] **F2-13** | `printRoutes`: tabel rute di terminal _(Level: 🟢 | Est: 3 jam | Butuh: F2-01)_  
       _(Sudah selesai: `src/display.cpp` — detail tiap rute (nomor, julukan, jumlah langkah, 4 total biaya, awal/tujuan, jalur) + tabel ringkas; jalur panjang diringkas dan daftar kosong diberi pesan; diuji di `tests/test_f2_13.cpp`)_

## 6. Pengujian

- [x] **F2-14** | `tests.cpp`: tes mini untuk fungsi hitung, dominasi, dan graf _(Level: 🟡 | Est: 4 jam | Butuh: F2-03, F2-04)_  
       _(Sudah selesai: tes dipisah per tugas dan dijalankan lewat CTest — `test_f2_02` s.d. `test_f2_13`, termasuk tes graf `test_f2_05`/`test_f2_06`, hitung & dominasi `test_f2_03`/`test_f2_04`, serta tes fungsi turunan. Semua lulus.)_
- [x] **F2-15** | Tes end-to-end pada `tiny_10x10.txt` sesuai tabel Bagian 4.6 _(Level: 🟡 | Est: 4 jam | Butuh: F2-08, F2-09 | PIC: Lead)_  
       _(Sudah selesai: `tests/test_f2_15.cpp` — rantai penuh `loadMap` → `buildGraph` → `paretoDijkstra` → `assignNicknames`; 3 rute dan empat angkanya persis Bagian 4.6, julukan persis, rute 15 km tidak muncul, `countParetoOnlyRoutes` = 0, plus awal=tujuan, rintangan/luar peta, tanpa jalur (`uji_c`), jalur lurus (`uji_a`), dan dua jalur tol vs kampung (`uji_b`). Catatan: jalur `MAX_LABELS` (4 juta label) tidak dibuat di tes unit; diperiksa saat uji 100×100 / F2-19.)_

## 7. Dokumentasi & Laporan

- [x] **F2-16** | Laporan Bab 3: pseudocode dan flowchart Pareto Dijkstra _(Level: 🟡 | Est: 6 jam | Butuh: -)_  
       _(Sudah selesai: `docs/laporan/BAB_3.md` — arsitektur modul, struktur data (Graph/Edge/Label/pool/priority queue), pseudocode `PARETO-DIJKSTRA` dan `COBA-SISIPKAN`, dua flowchart Mermaid (prosedur utama & penyisipan label), rekonstruksi rute, pengurutan/julukan, kasus tepi, pemetaan pseudocode ke C++, dan contoh hasil `tiny_10x10.txt`)_
- [x] **F2-17** | Ilustrasi penelusuran label langkah demi langkah di peta kecil _(Level: 🟢 | Est: 4 jam | Butuh: -)_  
       _(Target: minimal 5 gambar urut yang bisa dijelaskan tanpa teks panjang)_  
       _(Sudah selesai: lima SVG di `docs/images/label_01_awal.svg` … `label_05_hasil.svg` (label awal, menyebar, kalah dibuang, tujuan tercapai, hasil akhir) dengan penjelasan di `docs/laporan/ILUSTRASI_PENELUSURAN.md`; dibuat oleh `tools/make_label_illustrations.py`.)_
- [x] **F2-18** | Laporan Bab 2 lanjutan: Dijkstra, dominasi, Pareto, antrean prioritas _(Level: 🟡 | Est: 5 jam | Butuh: Panduan Awal)_  
       _(Sudah selesai: `docs/laporan/BAB_2_LANJUTAN.md` — masalah lintasan terpendek, Dijkstra (gagasan, pseudocode, kompleksitas), antrean prioritas & kunci `array<double,4>`, definisi dominasi kuat/lemah, Pareto frontier, toleransi `EPSILON`, perbandingan Dijkstra vs Pareto Dijkstra, serta batas memori `MAX_LABELS`)_

## 8. Pengujian & Penutupan Fase

- [x] **F2-19** | Uji manual akhir fase dan catat bug _(Level: 🟢 | Est: 2 jam | Butuh: F2-12, F2-13)_  
       _(Cek: semua peta uji + peta 100×100, input salah, jumlah rute dan waktu proses tiap percobaan)_  
       _(Sudah selesai: `docs/laporan/UJI_MANUAL_FASE_2.md` — pencarian di `tiny_10x10`, `uji_a`, `uji_b`, `uji_c`, `map_12x6_valid`, `map_01`, dan `map_02` tanpa crash; `map_12x6_valid` menghasilkan 7 rute (`paretoOnlyCount` 5) dan `map_02` 3 rute (`paretoOnlyCount` 1); `truncated` selalu false; peta rusak dan input salah memberi pesan jelas. Tidak ada bug baru.)_

---

### Kriteria Selesai Fase 2 (Definition of Done)

- [x] Semua tugas F2-01 sampai F2-19 berstatus `[x]` atau dibatalkan dengan alasan.
- [x] Hasil `tiny_10x10.txt` persis sesuai Bagian 4.6 (tepat 3 rute, angka dan julukan benar).
- [x] Semua tes mini dan tes end-to-end lulus.
- [x] Tidak ada warning, tidak ada `class`, dan tidak ada fungsi di dalam `struct`.
- [ ] Semua fungsi ditinjau minimal satu anggota lain, dan penulisnya bisa menjelaskan tiap barisnya.
- [x] Pencarian di peta 100×100 selesai tanpa crash (bila terpotong `MAX_LABELS`, dicatat sebagai temuan). _(Tidak ada percobaan yang menyentuh `MAX_LABELS`; `truncated` selalu false.)_
- [x] Draft Bab 2 dan Bab 3 sudah ada.

> **Catatan untuk Lead:** setelah semua checklist di atas terpenuhi, lanjutkan ke **Fase 3: Hasil dan Tampilan** (ekspor JSON, sorot rute di web, perbandingan di web).
