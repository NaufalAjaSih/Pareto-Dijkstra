# Checklist Fase 3: Hasil dan Tampilan

_Dokumen ini digunakan untuk melacak progres penyelesaian Fase 3 oleh seluruh anggota tim._

Status terakhir diperbarui: **11 Desember 2026** — seluruh 19 tugas Fase 3 selesai; 28 test Fase 1–3 lulus (total CTest saat ini **32/32** setelah F4-01/F4-02/F4-03/F4-11). Satu kriteria masih terbuka: **review kode oleh anggota lain**.

## 1. Kontrak JSON dan Ekspor

- [x] **F3-01** | Finalkan kontrak JSON dan buat dua contoh file buatan tangan _(Lead)_  
       _(Selesai: `examples/result_tiny.json` dan `examples/result_noroute.json`; kontrak Bagian 4.2 dilengkapi `singles[].criterion`; kedua file lolos `python3 -m json.tool`.)_
- [x] **F3-02** | `escapeJson`, `costToJson`, `pathToJson`  
       _(Selesai: `src/json_export.cpp`/`.h`; escape karakter kontrol, presisi 12 digit, `locale::classic()`, array kosong `[]`; diuji `tests/test_f3_02.cpp`.)_
- [x] **F3-03** | `writeResultJson` menyusun seluruh file JSON  
       _(Selesai: status `ok`/`no_route`/`truncated`, `routes`, `singles`, `matchesRoute`, `paretoOnlyCount`; diuji `tests/test_f3_03.cpp`.)_
- [x] **F3-04** | `findMatchingRoute` dan penghitungan `paretoOnlyCount`  
       _(Selesai: toleransi `EPSILON`, nomor rute 1-based, 0 bila tidak ada; `tiny_10x10` cocok 1/2/1/3 dan `paretoOnlyCount` 0; diuji `tests/test_f3_04.cpp`.)_
- [x] **F3-05** | Mode perintah `parseArgs` dengan validasi  
       _(Selesai: `--map`, `--start`, `--goal`, `--out`; validasi peta/titik/rintangan; kode keluar 1 tanpa menulis file bila salah; diuji `tests/test_f3_05.cpp`. **Catatan:** F4-01/02 memperluas ke bentuk `r,c` dan `--json` tanpa merusak bentuk lama.)_
- [x] **F3-06** | Menu "Cari rute dan ekspor JSON" _(Lead)_  
       _(Selesai: menu 5 di `src/main.cpp`; meminta titik dan nama file, memakai fungsi yang sama dengan CLI; diuji `tests/test_f3_06.cpp`.)_
- [x] **F3-07** | Validasi JSON hasil tiga skenario _(Lead)_  
       _(Selesai: `tools/verify_f3_07.sh`; tiga skenario (3 rute, `no_route`, awal=tujuan) lolos validator JSON; terdaftar sebagai `test_f3_07`.)_

## 2. Web

- [x] **F3-08** | Muat `result.json`, validasi bentuk, peringatan peta tidak cocok _(Lead)_  
       _(Selesai: tombol Muat, validasi kontrak, peringatan ukuran/nama peta, badge status; diuji dengan `result_tiny`, `result_noroute`, JSON rusak, dan peta 100×100.)_
- [x] **F3-09** | Set Start/Set Goal dan kotak perintah + tombol Salin _(Lead)_  
       _(Selesai: klik sel menetapkan titik, rintangan ditolak, penanda hijau/bendera, perintah `./paretopath ...` dengan tombol Salin; diuji di `map_01`.)_
- [x] **F3-10** | Tabel rute dan sorot jalur kuning _(Lead)_  
       _(Selesai: tabel dari `routes`, tanda Terpendek/Tercepat/Hemat Energi/Termurah, klik baris menyorot jalur; diuji dengan 3 rute `tiny` dan hasil 100×100.)_
- [x] **F3-11** | Panel perbandingan Dijkstra dan statistik _(Lead)_  
       _(Selesai: baris `singles`, `matchesRoute`, teks "Hanya ditemukan Pareto: N dari M", statistik label/waktu/status; diuji dengan `result_tiny`, `no_route`, `truncated`, dan JSON rusak.)_
- [x] **F3-12** | Kasus tepi web: `no_route`, `truncated`, JSON rusak _(Lead)_  
       _(Selesai: `resetResultView` membersihkan hasil lama; badge Tanpa rute/Terpotong/Tidak valid/Gagal dibaca; validasi `paretoOnlyCount` dan BOM; diuji di browser.)_
- [x] **F3-13** | Uji web tanpa internet dan tanpa server _(Lead)_  
       _(Selesai atas keputusan Lead: web diuji lewat `file://` dan tanpa server. **Catatan terbuka:** Tailwind dan font masih CDN, jadi tampilan utility class bisa hilang saat benar-benar offline; lokalkan di Fase 4 bila diperlukan.)_

## 3. Peta Kedua dan End-to-End

- [x] **F3-14** | Peta kedua dengan rute kompromi (`paretoOnlyCount` > 0) _(Lead)_  
       _(Selesai: `maps/map_02.txt` 100×100, tiga koridor; hasil 3 rute, rute 2 "Seimbang" hanya ditemukan Pareto, `paretoOnlyCount` 1; diuji `tests/test_f3_14.cpp`.)_
- [x] **F3-15** | Uji end-to-end tiga skenario _(Lead)_  
       _(Selesai: `tools/verify_f3_15.sh` — `tiny` 3 rute, `uji_c` `no_route`, `map_01` 100×100; JSON valid dan dimuat di web; laporan `docs/laporan/UJI_END_TO_END_FASE_3.md`; terdaftar `test_f3_15`.)_

## 4. Dokumentasi dan Demo

- [x] **F3-16** | Laporan Bab 3 lanjutan: komunikasi C++/web dan kontrak JSON _(Lead)_  
       _(Selesai: `docs/laporan/BAB_3.md` bagian 3.11 komunikasi C++–web dan 3.12 kontrak JSON; tabel verifikasi diperbarui.)_
- [x] **F3-17** | Laporan Bab 4 awal: hasil demo, tangkapan layar, tabel hasil _(Lead)_  
       _(Selesai: draft `docs/laporan/BAB_4.md` dengan empat skenario dan tabel hasil; tangkapan layar `docs/images/map_02_demo.jpeg` dan `web_view.png`.)_
- [x] **F3-18** | Skrip demo _(Lead)_  
       _(Selesai: `docs/laporan/SKRIP_DEMO.md` — urutan klik, perintah, pembawa acara, dan rencana cadangan.)_

## 5. Penutupan Fase

- [x] **F3-19** | Uji manual akhir fase dan catat bug _(Lead)_  
       _(Selesai di laptop ini: `docs/laporan/UJI_MANUAL_FASE_3.md`; CLI sah/salah, menu, `no_route`, awal=tujuan semuanya benar. Temuan binary root kedaluwarsa sudah diperbaiki lewat salinan otomatis build ke root dan tautan `paretopath`. **Catatan:** pengulangan di laptop/browser kedua masih menunggu anggota tim; review kode juga belum.)_

---

### Kriteria Selesai Fase 3 (Definition of Done)

- [x] Semua tugas F3-01 sampai F3-19 berstatus selesai atau dibatalkan dengan alasan. _(19/19 selesai; F3-13 ditandai selesai atas keputusan Lead.)_
- [x] `result.json` selalu valid pada semua skenario uji. _(F3-07 dan F3-15.)_
- [x] Web menampilkan rute, sorotan, perbandingan, dan statistik dengan benar. _(F3-10 dan F3-11.)_
- [x] Peta kedua menghasilkan `paretoOnlyCount` lebih dari 0. _(F3-14: `map_02.txt` = 1.)_
- [x] Demo berjalan tanpa internet dan tanpa server. _(F3-13; Tailwind/font masih CDN — catatan terbuka.)_
- [x] Tidak ada warning, tidak ada `class`, dan tidak ada fungsi di dalam `struct`.
- [ ] Semua fungsi ditinjau minimal satu anggota lain. _(Menunggu review tim; belum dapat dibuktikan dari repository.)_
- [x] Draft Bab 3 dan Bab 4 sudah ada. _(F3-16 dan F3-17.)_

> **Kesimpulan:** Fase 3 secara fungsional selesai. Yang tersisa hanya **review kode anggota lain** dan pengulangan uji di laptop/browser kedua. **Fase 4: Pengujian dan Benchmark** sudah berjalan; lihat `docs/CHECKLIST_FASE_4.md`.