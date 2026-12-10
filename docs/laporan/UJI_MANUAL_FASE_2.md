# Uji Manual Akhir Fase 2 (F2-19)

_Dokumen ini mencatat pencarian di semua peta uji dan peta 100×100, input
salah, serta jumlah rute dan waktu proses tiap percobaan._

Tanggal: **11 Desember 2026** · mesin macOS · binary `./paretopath`

## 1. Persiapan

- `cmake -S . -B build && cmake --build build -j` → build tanpa warning.
- `ctest --test-dir build` → semua test lulus.
- Binary root disegarkan oleh build (lihat catatan F3-19).

## 2. Hasil Pencarian per Peta

| Peta | Awal → Tujuan | Rute | `paretoOnlyCount` | Status | Label dibuat | Dipangkas | Waktu (ms) | Terpotong |
|------|---------------|-----:|------------------:|--------|-------------:|----------:|-----------:|-----------|
| `tiny_10x10.txt` | (4,1) → (4,8) | 3 | 0 | `ok` | 40 | 38 | 0,087 | tidak |
| `uji_a_lurus_10x6.txt` | (2,1) → (2,8) | 1 | 0 | `ok` | 8 | 6 | 0,016 | tidak |
| `uji_b_dua_jalur_10x7.txt` | (1,1) → (5,8) | 2 | 0 | `ok` | 23 | 20 | 0,027 | tidak |
| `uji_c_terpisah_8x6.txt` | (1,1) → (1,6) | 0 | 0 | `no_route` | 8 | 13 | 0,017 | tidak |
| `map_12x6_valid.txt` | (2,1) → (2,10) | 7 | 5 | `ok` | 215 | 460 | 0,302 | tidak |
| `map_01.txt` | (18,0) → (18,2) | 1 | 0 | `ok` | 3 | 1 | 0,159 | tidak |
| `map_02.txt` | (50,15) → (50,85) | 3 | 1 | `ok` | 271 | 267 | 0,335 | tidak |

Catatan:

- `map_12x6_valid.txt` menghasilkan **7 rute** dan `paretoOnlyCount = 5`
  karena banyak koridor campuran; ini perilaku normal, bukan bug.
- Tidak ada percobaan yang menyentuh `MAX_LABELS` (4 juta label), sehingga
  `truncated` selalu `false`.
- Waktu proses paling lama 0,335 ms; tidak ada waktu yang tidak masuk akal.

## 3. Peta Rusak

| Peta | Pesan | Kode keluar |
|------|-------|-------------|
| `map_corrupt_bad_header.txt` | “Format header tidak valid…” | 1 |
| `map_corrupt_empty.txt` | “File kosong…” | 1 |
| `map_corrupt_few_rows.txt` | “Jumlah baris kurang…” | 1 |
| `map_corrupt_invalid_char.txt` | “Karakter tidak valid 'X'…” | 1 |
| `map_corrupt_invalid_dim.txt` | “Lebar atau tinggi tidak valid…” | 1 |
| `map_corrupt_row_len.txt` | “Panjang baris 2 tidak sama dengan lebar…” | 1 |

## 4. Input Salah (CLI)

| Input | Pesan | Kode keluar |
|-------|-------|-------------|
| `--start abc 1` | “Argumen --start harus diikuti dua bilangan bulat.” | 1 |
| `--start 99 99` | “Titik awal di luar peta.” | 1 |
| `--start 0 0` (rintangan) | “Titik awal adalah rintangan…” | 1 |
| Peta tidak ada | “[loadMap] Error: File tidak ditemukan…” | 1 |

Semua memberi pesan jelas, tanpa crash, dan tidak menulis file keluaran.

## 5. Temuan dan Bug

1. Tidak ada crash dan tidak ada angka yang tidak masuk akal.
2. `map_12x6_valid.txt` menunjukkan Pareto Dijkstra benar-benar menemukan
   banyak rute alternatif (7 rute, 5 di antaranya hanya ditemukan Pareto),
   memperkuat alasan algoritma ini dipakai.
3. Batas `MAX_LABELS` tidak tercapai pada peta mana pun; pencarian 100×100
   (`map_01`, `map_02`) selesai dengan cepat.

## 6. Kesimpulan

- Semua peta uji dan peta 100×100 berjalan tanpa crash.
- Jumlah rute dan waktu proses tercatat; tidak ada bug baru.
- Fase 2 dapat ditutup (setelah F2-17 ilustrasi diselesaikan).