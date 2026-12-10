# Ilustrasi Penelusuran Label (F2-17)

_Lima gambar urut yang menunjukkan cara Pareto Dijkstra bekerja di peta kecil.
Setiap gambar bisa dijelaskan tanpa teks panjang._

**Peta ilustrasi:** 5×5 dengan satu rintangan di tengah; titik awal **(1, 1)**
dan tujuan **(3, 3)**. Dua rute mengelilingi rintangan dipakai pada panel hasil.

Gambar dibuat oleh `tools/make_label_illustrations.py` dan tersimpan di
`docs/images/`. Untuk membuat ulang:

```bash
python3 tools/make_label_illustrations.py
```

---

## 1. Label awal

![Label awal](../images/label_01_awal.svg)

Label awal ditempatkan di titik start dengan biaya `(0, 0, 0, 0)` — jarak,
waktu, energi, dan biaya semuanya nol.

## 2. Label menyebar

![Label menyebar](../images/label_02_menyebarkan.svg)

Setiap tetangga yang bisa dilewati mendapat label baru. Antrean prioritas
memproses label dengan biaya terkecil lebih dulu.

## 3. Label kalah dibuang

![Label kalah dibuang](../images/label_03_kalah.svg)

Bila sebuah label sampai di kotak yang sama tetapi kalah di **semua** kriteria
(didominasi), label itu dibuang. Hanya label yang tidak didominasi yang
diteruskan.

## 4. Tujuan tercapai

![Tujuan tercapai](../images/label_04_tujuan.svg)

Label yang sampai di tujuan dikumpulkan. Bisa ada lebih dari satu label di
tujuan; semuanya disimpan sebagai kandidat rute.

## 5. Hasil akhir

![Hasil akhir](../images/label_05_hasil.svg)

Rute direkonstruksi dari label-label tujuan. Dua rute mengelilingi rintangan
(hijau dan oranye). Bila satu rute lebih baik dari rute lain di semua kriteria,
rute yang kalah dibuang (pruning), sehingga yang tersisa hanya rute Pareto.

---

## Catatan

- Ilustrasi memakai peta sederhana agar mekanismenya jelas; peta nyata
  (`tiny_10x10.txt`, `map_01.txt`) memakai prinsip yang sama.
- Untuk laporan/slide, gambar bisa diekspor ke PNG dari SVG.