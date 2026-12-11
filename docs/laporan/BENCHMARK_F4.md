# Benchmark Fase 4 (F4-12/F4-15)

**Tanggal pengukuran:** 11 Desember 2026
**Mesin:** Windows, g++ 16.1.0 (MSYS2), build bawaan CMake (**Debug**, tanpa optimasi)
**Peta:** `f4_bench_20x20.txt`, `f4_bench_50x50.txt`, `map_01.txt`
**Sumber angka:** `benchmark.csv` yang dihasilkan oleh `pareto-dijkstra --bench`

---

## 1. Metode

- Setiap skenario dijalankan **5 kali**, lalu waktu dirata-ratakan.
- Waktu Pareto hanya mengukur pemanggilan `paretoDijkstra`; pembangunan graf tidak
  ikut dihitung.
- Kolom pembanding adalah total waktu **4 kali Dijkstra biasa** (jarak, waktu,
  energi, biaya) pada titik yang sama.
- Jumlah label dan jumlah rute berasal dari pencarian yang sama; nilainya stabil
  karena algoritmanya deterministik.
- Waktu bergantung pada mesin, jadi angka absolut tidak perlu sama di laptop lain.
  Yang perlu sama adalah jumlah rute dan label.

---

## 2. Tabel hasil

| Peta | Ukuran | Start → Goal | Waktu Pareto (ms) | Label | Rute Pareto | Waktu Dijkstra 4 kriteria (ms) |
|:-----|:------:|:------------:|------------------:|------:|------------:|-------------------------------:|
| `f4_bench_20x20.txt` | 20×20 | (1,1) → (18,18) | 0,283 | 369 | 8 | 0,203 |
| `f4_bench_50x50.txt` | 50×50 | (1,1) → (48,48) | 28,234 | 14.358 | 64 | 1,246 |
| `map_01.txt` | 100×100 | (0,1) → (99,86) | 683,474 | 132.379 | 273 | 5,021 |

### Grafik waktu

![Waktu Pareto Dijkstra vs ukuran peta](../images/benchmark_waktu.svg)

### Grafik jumlah label

![Jumlah label vs ukuran peta](../images/benchmark_label.svg)

---

## 3. Analisis singkat

1. **Waktu tumbuh cepat.** Dari 20×20 ke 50×50, waktu naik sekitar **100×**
   (0,283 ms → 28,234 ms). Dari 50×50 ke 100×100, waktu naik sekitar **24×**
   (28,234 ms → 683,474 ms). Peningkatan ini jauh lebih besar daripada
   pertambahan jumlah sel, karena Pareto Dijkstra menyimpan banyak label per
   simpul.
2. **Jumlah label juga meledak.** Label naik dari 369 → 14.358 → 132.379.
   Inilah biaya utama algoritma multi-kriteria: semakin banyak kompromi yang
   layak, semakin banyak label yang harus disimpan dan diperiksa.
3. **Rute Pareto bertambah, tetapi tidak sebanyak label.** Hasil akhirnya
   8 → 64 → 273 rute. Sebagian besar label yang dibuat akhirnya dipangkas
   karena didominasi.
4. **Dijkstra biasa jauh lebih cepat.** Empat kali Dijkstra pada 100×100 hanya
   sekitar 5,0 ms, sedangkan Pareto sekitar 683,5 ms. Ini wajar: Dijkstra biasa
   hanya mencari satu rute per kriteria, sedangkan Pareto mencari semua rute
   yang masih layak dipilih.
5. **Tidak terpotong `MAX_LABELS`.** Pencarian 100×100 menghasilkan 132.379 label,
   masih jauh di bawah batas 4.000.000, sehingga hasilnya lengkap.

## 4. Keterbatasan

- Angka waktu di atas berasal dari build **Debug tanpa optimasi**. Build Release
  (`-O2`) akan lebih cepat, tetapi perbandingan antar-ukuran peta tetap sama.
- Hanya tiga ukuran peta dan satu pasangan titik per peta yang diukur. Hasil bisa
  berbeda untuk pasangan titik lain, terutama jika jalurnya lebih bercabang.
- Waktu diukur di satu mesin; angka absolut tidak dapat dibandingkan langsung
  dengan mesin lain.

---

## 5. Cara memperbarui

```bash
pareto-dijkstra --bench benchmark.csv
```

Setelah CSV diperbarui, perbarui tabel dan grafik di dokumen ini dengan angka
baru. Grafik memakai skala logaritmik karena rentang waktunya sangat lebar.
