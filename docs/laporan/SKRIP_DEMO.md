# Skrip Demo Fase 3

_Dokumen ini berisi urutan klik, perintah, dan kalimat pembawa untuk demo
Fase 3, plus rencana cadangan bila terminal atau web bermasalah._

**Durasi:** sekitar 10 menit.
**Alat:** satu laptop, browser (Chromium/Firefox/Safari), terminal.

---

## 1. Persiapan (sebelum demo)

- [ ] Build berhasil: `cmake -S . -B build && cmake --build build -j`.
- [ ] Test lulus: `ctest --test-dir build` (28/28).
- [ ] `web/index.html` bisa dibuka langsung dari berkas (tanpa server).
- [ ] File cadangan siap:
  - `examples/result_tiny.json` (3 rute tiny)
  - `examples/result_noroute.json` (tanpa rute)
  - `docs/images/web_view.png` dan `docs/images/map_02_demo.jpeg`
- [ ] Perintah web memakai nama `./paretopath`. Bila binary bernama lain,
      jalankan dengan nama yang sama argumennya atau buat tautan:
      `ln -s build/pareto-dijkstra paretopath`.

## 2. Alur Demo

### Bagian A — Alur dasar di peta demo (±3 menit)

1. Buka `web/index.html`. Tunjukkan peta kota 100×100.
   > “Ini web ParetoPath. C++ yang menghitung rute, web menampilkan hasilnya.”
2. Buka panel **Lapisan**, klik **Set Start**, lalu klik satu kotak di peta.
3. Klik **Set Goal**, lalu klik kotak tujuan.
4. Tunjukkan kotak perintah + tombol **Salin**. Klik **Salin**.
   > “Web memberi perintah siap salin; perhitungan ada di C++.”
5. Buka terminal, tempel perintah, jalankan. Tunjukkan ringkasan
   (“N rute, hanya Pareto: …, label, waktu”).
6. Kembali ke web, klik **Muat result.json**, pilih file hasilnya.
7. Klik baris rute → tunjukkan **sorotan kuning** di jalur.
8. Tunjukkan **panel perbandingan dan statistik**.
   > “Panel ini menunjukkan mana yang juga ditemukan Dijkstra biasa.”

### Bagian B — Tiga rute pada peta kecil (±3 menit)

1. Di terminal, jalankan menu:
   ```bash
   ./build/pareto-dijkstra
   ```
2. Pilih `1`, masukkan `maps/tiny_10x10.txt`.
3. Pilih `4`, masukkan awal `4 1` dan tujuan `4 8`.
4. Tunjukkan tabel 3 rute + julukan + perbandingan Dijkstra di terminal.
   > “Pada peta ini keempat hasil Dijkstra cocok dengan rute Pareto,
   > jadi tidak ada rute yang hanya ditemukan Pareto.”
5. (Opsional) Muat `examples/result_tiny.json` di web untuk menampilkan
   tabel 3 rute; jelaskan peringatan peta karena peta demo 100×100.

### Bagian C — Rute kompromi di `map_02.txt` (±3 menit)

1. Di terminal:
   ```bash
   ./build/pareto-dijkstra --map maps/map_02.txt --start 50 15 --goal 50 85 --out result_map02.json
   ```
   Tunjukkan ringkasan “3 rute, hanya Pareto: 1”.
2. Di web, buka panel **Legenda**, klik **Muat peta**, pilih
   `maps/map_02.txt`. Tunjukkan tiga koridor.
3. Klik **Muat result.json**, pilih `result_map02.json`.
4. Klik baris **Rute 2 (Seimbang)** → tunjukkan sorotan kuning.
5. Tunjukkan panel perbandingan:
   > “Hanya ditemukan Pareto: 1 dari 3 rute Pareto… Rute 2 lebih murah dari
   > tol dan lebih cepat/hemat energi dari jalan tikus. Inilah nilai tambah
   > Pareto Dijkstra.”

### Bagian D — Kasus tepi (±1 menit)

1. Muat `examples/result_noroute.json` → tunjukkan pesan “Tidak ada jalur
   untuk titik ini.”
2. Muat file JSON yang sengaja dirusak → tunjukkan badge “Gagal dibaca”.
   > “Web tidak crash; ia memberi pesan yang jelas.”

## 3. Penutup

- Ulangi inti: C++ menghitung, web menampilkan, `result.json` perantaranya.
- Sebutkan `paretoOnlyCount` sebagai bukti nilai tambah Pareto.
- Buka pertanyaan.

## 4. Rencana Cadangan

| Masalah | Cadangan |
|---|---|
| Web tidak terbuka / error JS | Tunjukkan tangkapan layar `docs/images/web_view.png` dan `docs/images/map_02_demo.jpeg`, lalu teruskan ke terminal. |
| Terminal bermasalah / binary hilang | Jalankan `tools/verify_f3_15.sh` (menjalankan tiga skenario dan mencetak hasil), atau pakai file cadangan `examples/*.json`. |
| Peta hasil klik tidak cocok | Gunakan peta demo `map_01.txt` dengan titik (18, 0) → (18, 2) yang sudah teruji. |
| Internet terputus | Semua sudah lokal; satu-satunya yang ikut terganggu adalah CDN Tailwind/font (F3-13 ditandai selesai; lokalkan di Fase 4 bila perlu). |
| Waktu molor | Bagian B langkah 5 dan Bagian D boleh dilewati; Bagian C adalah inti. |

## 5. Perintah Siap Pakai

```bash
# tiny (3 rute)
./build/pareto-dijkstra --map maps/tiny_10x10.txt --start 4 1 --goal 4 8 --out result_tiny.json

# peta demo (1 rute)
./build/pareto-dijkstra --map maps/map_01.txt --start 18 0 --goal 18 2 --out result.json

# peta kompromi (3 rute, paretoOnlyCount 1)
./build/pareto-dijkstra --map maps/map_02.txt --start 50 15 --goal 50 85 --out result_map02.json

# tanpa rute
./build/pareto-dijkstra --map maps/uji_c_terpisah_8x6.txt --start 1 1 --goal 1 6 --out result_noroute.json
```