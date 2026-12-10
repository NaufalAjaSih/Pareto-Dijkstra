# BAB 1 — Pendahuluan

> **Status:** draft untuk tugas **F1-14**.
> **Acuan:** `docs/RINGKASAN_FASE_1.md`, `docs/task/phase_1.md`, `docs/task/phase_2.md`.
> **Nama sistem:** PARETOPATH — pencarian rute kota multi-kriteria berbasis
> Pareto Dijkstra.

---

## 1.1 Latar Belakang

Pemilihan rute perjalanan di dalam kota bukan masalah sederhana. Pengendara
tidak hanya mempertimbangkan jarak, tetapi juga waktu tempuh, konsumsi
energi, dan biaya perjalanan. Keempat pertimbangan tersebut sering saling
bertentangan. Jalan tol, misalnya, lebih cepat dan lebih hemat energi, tetapi
biayanya jauh lebih mahal. Sebaliknya, jalan kampung atau jalan tikus lebih
murah, tetapi lebih lambat dan lebih boros energi karena sering berhenti dan
menempuh jarak yang lebih panjang.

Misalkan sebuah perjalanan memiliki dua alternatif:

| Alternatif | Jarak | Waktu | Energi | Biaya |
|---|---:|---:|---:|---:|
| Lewat tol | 11 km | 9,0 menit | 960 Wh | Rp15.800 |
| Lewat jalan tikus | 11 km | 31,5 menit | 1.610 Wh | Rp6.800 |

Tidak ada satu jawaban tunggal yang benar untuk semua pengendara. Pengendara
yang dikejar waktu akan memilih tol, sedangkan pengendara yang menekan biaya
akan memilih jalan tikus. Kedua rute sama-sama layak dan tidak dapat
dikatakan salah.

Algoritma Dijkstra klasik dirancang untuk satu kriteria: satu angka yang
dijumlahkan sepanjang jalur. Jika empat kriteria digabung menjadi satu angka
dengan bobot buatan, hasilnya sangat bergantung pada bobot tersebut dan
alternatif penting bisa hilang. Pendekatan yang lebih jujur adalah
mempertahankan keempat kriteria secara terpisah dan mencari **semua rute yang
tidak didominasi** rute lain. Kumpulan rute semacam ini disebut **Pareto
frontier**, dan algoritma yang menghasilkannya disebut **Pareto Dijkstra**.

Proyek PARETOPATH membangun perangkat lunak yang:

1. membaca peta kota berbentuk grid dari file teks;
2. mengubah peta menjadi graf berbobot empat dimensi;
3. mencari himpunan rute Pareto-optimal dengan Pareto Dijkstra;
4. membandingkannya dengan Dijkstra biasa per kriteria; dan
5. menampilkan hasilnya di terminal serta memvisualisasikan peta di web.

Pekerjaan dibagi menjadi beberapa fase. **Fase 1** membangun fondasi: tipe
data, format peta, pembacaan dan validasi peta, representasi graf, menu awal,
serta visualisasi web. **Fase 2** membangun mesin rute: dominasi Pareto,
Dijkstra pembanding, Pareto Dijkstra, dan tampilan hasil di terminal. Laporan
ini mencakup kedua fase tersebut, dengan penekanan pada fondasi dan
rancangan algoritma.

---

## 1.2 Rumusan Masalah

Berdasarkan latar belakang di atas, rumusan masalah penelitian adalah:

1. Bagaimana merepresentasikan peta kota berbentuk grid sebagai graf berbobot
   yang memiliki empat kriteria biaya (jarak, waktu, energi, dan biaya
   rupiah)?
2. Bagaimana menemukan himpunan rute yang tidak didominasi (Pareto-optimal)
   secara efisien tanpa mencoba semua kemungkinan lintasan?
3. Bagaimana memvalidasi peta masukan, menampilkan peta, dan menyajikan hasil
   pencarian rute agar mudah diperiksa pengguna?

---

## 1.3 Tujuan

### 1.3.1 Tujuan umum

Membangun perangkat lunak pencarian rute kota multi-kriteria berbasis
Pareto Dijkstra yang dapat dijalankan di terminal dan divisualisasikan di
web.

### 1.3.2 Tujuan khusus

1. Menyusun model data dan format peta grid yang konsisten untuk seluruh
   komponen program (C++, Python, dan web).
2. Mengimplementasikan pembacaan peta beserta validasi format dan karakter.
3. Mengimplementasikan konversi peta menjadi graf adjacency list dengan bobot
   empat kriteria.
4. Mengimplementasikan operasi biaya dan relasi dominasi Pareto.
5. Mengimplementasikan Dijkstra satu kriteria sebagai pembanding dan Pareto
   Dijkstra sebagai algoritma utama.
6. Menyediakan menu terminal untuk memuat peta, menampilkan peta, memeriksa
   graf, dan menjalankan pencarian rute.
7. Menguji seluruh fungsi dengan test otomatis dan memverifikasi hasil pada
   peta uji yang telah ditentukan.

---

## 1.4 Batasan Masalah

Agar ruang lingkup terukur, penelitian ini dibatasi sebagai berikut.

1. **Peta statis berbentuk grid.** Peta dibaca dari file teks dan tidak
   berubah selama program berjalan.
2. **Gerak empat arah.** Perpindahan hanya ke atas, bawah, kiri, dan kanan;
   tidak ada gerak diagonal.
3. **Satu kotak setara 1 km.** Jarak setiap langkah adalah 1 km.
4. **Tujuh jenis kotak.** Rintangan (`#`), jalan biasa (`.`), jalan tol (`T`),
   jalan arteri (`A`), jalan kampung (`K`), jalan tikus (`S`), dan tanjakan
   (`U`).
5. **Bobot merupakan asumsi tim.** Angka waktu, energi, dan biaya dirancang
   agar terjadi *trade-off* antar kriteria, lalu dikunci pada F1-03. Angka
   tersebut bukan data lalu lintas nyata.
6. **Kemacetan dan lampu merah belum dihitung.** Keduanya baru menjadi
   lapisan visual di web dan tidak memengaruhi biaya rute pada fase ini.
7. **Aturan kode:** C++17, build tanpa warning dengan `-Wall -Wextra`, tanpa
   `class`, dan tanpa fungsi di dalam `struct`.
8. **Keluaran fase ini:** terminal dan visualisasi web. Ekspor JSON dan
   penyorotan rute di web direncanakan pada fase berikutnya.

---

## 1.5 Manfaat

### 1.5.1 Manfaat teoretis

- Memberikan contoh penerapan graf berbobot multi-dimensi pada masalah rute
  kota.
- Menjelaskan hubungan antara Dijkstra klasik, dominasi Pareto, dan
  Pareto Dijkstra secara bertahap.
- Menjadi bahan pembelajaran tentang optimasi multi-kriteria dan penyaringan
  kandidat solusi.

### 1.5.2 Manfaat praktis

- Menjadi alat bantu analisis untuk membandingkan alternatif rute berdasarkan
  empat pertimbangan sekaligus.
- Menunjukkan bahwa solusi "terbaik" bergantung pada preferensi, sehingga
  pengambil keputusan dapat memilih rute secara lebih sadar.
- Menjadi kerangka perangkat lunak yang dapat diperluas dengan data nyata,
  kemacetan, atau kriteria tambahan.

---

## 1.6 Metodologi

Penelitian dilakukan melalui tahapan berikut.

1. **Studi spesifikasi dan literatur.** Membaca spesifikasi proyek, algoritma
   Dijkstra, konsep dominasi Pareto, dan antrean prioritas.
2. **Perancangan model data dan format peta.** Menetapkan struktur
   `CostVector`, `GridMap`, `Graph`, `Label`, serta format file peta
   `lebar tinggi` diikuti baris grid.
3. **Implementasi fondasi (Fase 1).** Membaca dan memvalidasi peta,
   mengonversi indeks, menghitung biaya langkah, membuat menu awal, dan
   menyiapkan peta uji.
4. **Implementasi mesin rute (Fase 2).** Membangun graf, operasi biaya,
   dominasi, Dijkstra pembanding, Pareto Dijkstra, rekonstruksi rute,
   julukan, dan tampilan terminal.
5. **Pengujian otomatis.** Setiap fungsi diuji dengan CTest; hasil
   `tiny_10x10.txt` dibandingkan dengan tabel yang telah ditetapkan.
6. **Visualisasi web.** Peta 100×100 ditampilkan sebagai grid berwarna dengan
   legenda, lapisan, dan detail sel.
7. **Evaluasi dan dokumentasi.** Menjalankan uji manual, mencatat temuan, dan
   menyusun laporan.

---

## 1.7 Sistematika Penulisan

Laporan disusun sebagai berikut.

- **Bab 1 Pendahuluan** — latar belakang, rumusan masalah, tujuan, batasan,
  manfaat, metodologi, dan sistematika.
- **Bab 2 Landasan Teori** — definisi graf, representasi grid, model data dan
  bobot, dilanjutkan dengan Dijkstra, antrean prioritas, dominasi Pareto, dan
  kompleksitas.
- **Bab 3 Rancangan dan Implementasi** — arsitektur perangkat lunak, struktur
  data, pseudocode, flowchart, rekonstruksi rute, dan pemetaan ke kode C++.
- **Bab 4 Pengujian dan Pembahasan** — test otomatis, uji peta, perbandingan
  hasil, dan pembahasan.
- **Bab 5 Kesimpulan dan Saran** — kesimpulan, keterbatasan, dan arah
  pengembangan.

---

## Daftar Rujukan

- Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009).
  *Introduction to Algorithms* (3rd ed.). MIT Press.
- Dijkstra, E. W. (1959). A note on two problems in connexion with graphs.
  *Numerische Mathematik, 1*, 269–271.
- Ehrgott, M. (2005). *Multicriteria Optimization* (2nd ed.). Springer.
