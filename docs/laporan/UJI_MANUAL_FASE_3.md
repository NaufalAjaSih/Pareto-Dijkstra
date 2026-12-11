# Uji Manual Akhir Fase 3 (F3-19)

_Dokumen ini mencatat uji manual akhir Fase 3: skenario CLI, menu, input salah,
dan temuan. Uji web end-to-end sudah dicatat di `UJI_END_TO_END_FASE_3.md`._

Tanggal: **11 Desember 2026** · mesin macOS · binary `./paretopath`
(setelah perbaikan: `pareto-dijkstra` di root disegarkan oleh build).

## 1. Persiapan

- `cmake -S . -B build && cmake --build build -j` → build tanpa warning.
- `ctest --test-dir build` → **28/28 lulus**.
- `./paretopath --map maps/tiny_10x10.txt --start 4 1 --goal 4 8 --out ...` →
  berjalan, jadi binary root dan tautan `paretopath` aktif.

## 2. Uji CLI yang Sah

| Skenario | Keluaran | Kode keluar |
|----------|----------|-------------|
| `tiny_10x10` (4,1)→(4,8) | 3 rute, `paretoOnlyCount` 0 | 0 |
| `map_02` (50,15)→(50,85) | 3 rute, `paretoOnlyCount` 1 | 0 |
| `uji_c_terpisah` (1,1)→(1,6) | `no_route`, 0 rute | 0 |
| `tiny` awal = tujuan (4,1) | 1 rute, `steps` 0, total 0 | 0 |

Keempat file JSON lolos `python3 -m json.tool`.

## 3. Uji CLI yang Salah

| Input | Pesan | Kode keluar |
|-------|-------|-------------|
| `--map` tanpa `--start`/`--goal`/`--out` | “Argumen kurang…” | 1 |
| `--start abc 1` | “Argumen --start harus diikuti dua bilangan bulat.” | 1 |
| `--start 99 99` | “Titik awal di luar peta.” | 1 |
| `--start 0 0` (rintangan) | “Titik awal adalah rintangan…” | 1 |
| Peta tidak ada | “[loadMap] Error: File tidak ditemukan…” | 1 |
| Flag asing `--bogus` | “Argumen tidak dikenal: --bogus” | 1 |

Semua memberi pesan jelas tanpa crash, dan file keluaran tidak ditulis saat gagal.

## 4. Uji Menu

| Input | Hasil |
|-------|-------|
| Tanpa argumen | Menu terbuka |
| Pilihan `9` | “Pilihan tidak dikenal.” lalu kembali ke menu |
| Pilihan `abc` | “Input harus berupa angka.” lalu kembali ke menu |
| Menu 4 dengan titik di luar peta | Pesan validasi, kembali ke menu |
| Menu 5 sebelum muat peta | “Peta belum dimuat. Pilih menu 1 dulu.” |
| Menu 5 dengan titik rintangan | Pesan rintangan, kembali ke menu |

## 5. Temuan dan Perbaikan

1. **Binary root kedaluwarsa.** `./pareto-dijkstra` di root masih berisi
   placeholder “Hello World” padahal `build/pareto-dijkstra` sudah baru.
   **Diperbaiki:** `CMakeLists.txt` menyalin binary hasil build ke root setiap
   build (`copy_if_different`), dan ditambahkan tautan `paretopath` →
   `pareto-dijkstra` agar perintah yang disalin dari web langsung jalan.
2. **Peta demo web dipatok 100×100.** Hasil dari peta 10×10 / 8×6 hanya tampil
   di tabel/perbandingan dengan peringatan, bukan digambar jalurnya. Perilaku
   ini sudah benar dan terdokumentasi (F3-08/F3-12).
3. **Uji offline (F3-13) ditandai selesai** atas keputusan Lead. Tailwind dan
   font masih dari CDN internet; lokalkan di Fase 4 bila demo perlu tanpa internet.

## 6. Catatan Dua Laptop

Uji di laptop ini (macOS + Chromium in-app browser) selesai. Pengulangan di
laptop kedua dan browser lain menunggu anggota tim; langkahnya sama dengan
`SKRIP_DEMO.md`.

## 7. Kesimpulan

- Semua skenario CLI dan menu berperilaku benar dengan pesan yang jelas.
- Tidak ada bug baru yang ditemukan selain binary root kedaluwarsa (sudah
  diperbaiki).
- F3-13 ditandai selesai; sisa Fase 3 hanya review kode oleh anggota lain.