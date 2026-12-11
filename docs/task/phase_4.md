# PARETOPATH - Dokumen Fase 4

**Pengujian, Benchmark, dan Hitung Otomatis di Web**

Tugas Besar Algoritma dan Pemrograman (C++) - Sistem Rute Optimal Pareto Dijkstra

---

## 1. Gambaran Fase 4

Fase 1 sampai 3 sudah membangun semuanya: struktur data, mesin rute Pareto Dijkstra, ekspor `result.json`, dan tampilan web PARETOPATH. Fase 4 punya dua tujuan:

1. **Membuktikan mesin kita benar dan layak.** Hasil Pareto Dijkstra dicek dengan brute force, dibandingkan dengan Dijkstra biasa, dan diukur kecepatannya.
2. **Membuat web terasa hidup.** Setelah klik titik awal dan titik tujuan, hasil langsung muncul di web tanpa mengetik apa pun di terminal.

Aturan utama yang tidak berubah: **semua perhitungan rute tetap dilakukan oleh C++.** Web hanya meminta dan menampilkan.

### Hasil akhir Fase 4

- Klik Set Start lalu Set Goal di web, tabel rute, jalur kuning, dan panel perbandingan terisi otomatis.
- Satu perintah menjalankan semua tes dan menampilkan PASS atau FAIL.
- Tabel benchmark siap ditempel ke laporan dan slide.
- Bab Pengujian di laporan dan slide pengujian di PPT.

---

## 2. Konsep yang Perlu Dipahami Tim

### 2.1 Mengapa perlu diuji?

Algoritma yang "kelihatannya jalan" belum tentu benar. Pareto Dijkstra menyimpan banyak label per simpul dan membuang label yang didominasi. Kesalahan kecil di aturan dominasi bisa membuat rute yang seharusnya ada hilang, atau rute yang seharusnya dibuang ikut tampil. Kita butuh pembanding yang pasti benar.

### 2.2 Brute force sebagai pembanding

Brute force DFS mencoba **semua jalur** dari awal ke tujuan, menghitung 4 kriteria tiap jalur, lalu menyaring yang tidak didominasi. Cara ini lambat sekali di peta besar, jadi hanya dipakai di **graf atau peta kecil**. Kalau hasilnya sama dengan Pareto Dijkstra di banyak peta kecil, kita punya bukti kuat bahwa mesin kita benar.

### 2.3 Dijkstra biasa sebagai pembanding

Dijkstra biasa hanya mengoptimalkan **satu kriteria** dalam satu kali jalan. Jalankan 4 kali (jarak, waktu, energi, biaya) untuk mendapat 4 rute terbaik per kriteria. Setiap rute terbaik itu harus **muncul atau terwakili** di himpunan Pareto. Pembanding ini juga menjawab pertanyaan dosen: "Kenapa tidak pakai Dijkstra biasa saja?"

### 2.4 Benchmark

Benchmark mengukur seberapa besar biaya komputasinya: waktu eksekusi, jumlah label yang dibuat, dan jumlah rute Pareto yang tersisa. Ukur di beberapa ukuran peta, lalu ulangi beberapa kali dan ambil rata-ratanya.

### 2.5 Jembatan C++ ke web

Browser tidak bisa menjalankan program C++ langsung. Solusinya server kecil Python di laptop sendiri:

1. Web mengirim titik awal dan titik tujuan ke server.
2. Server menjalankan binary C++ dengan argumen itu.
3. C++ menulis hasil dalam JSON.
4. Server mengembalikan JSON ke web, lalu web menampilkannya.

Server **tidak menghitung apa pun**. Ia hanya jembatan. Demo dilakukan di depan kelas pada laptop sendiri, jadi cukup berjalan di `localhost`.

---

## 3. Spesifikasi

### 3.1 Spesifikasi CLI C++ (tambahan)

Nama file dan flag di bawah ini adalah usulan. Sesuaikan dengan nama yang sudah ada di repo.

| Perintah | Fungsi |
| --- | --- |
| `pareto-dijkstra --peta <file> --start <x,y> --goal <x,y> --json` | Hitung rute, cetak JSON ke stdout |
| `pareto-dijkstra --peta <file> --start <x,y> --goal <x,y> --out result.json` | Hitung rute, tulis ke file |
| `pareto-dijkstra --test` | Jalankan semua tes, cetak PASS atau FAIL |
| `pareto-dijkstra --bench` | Jalankan benchmark, tulis `benchmark.csv` |

Aturan kode tetap: C++17, **prosedural**, tanpa class, struct hanya wadah data.

### 3.2 Spesifikasi server (`tools/serve_web.py`)

| Hal | Ketentuan |
| --- | --- |
| Cara jalan | `python3 tools/serve_web.py` |
| Alamat | `localhost` saja, port bebas (misalnya 8000) |
| Menyajikan | File web PARETOPATH (HTML, JS, CSS) |
| Endpoint hitung | Menerima peta, start, goal, mengembalikan JSON hasil |
| Validasi | Start dan goal wajib angka bulat 0 sampai 99, peta hanya dari daftar nama yang diizinkan |
| Keamanan | Jangan menyusun perintah shell dari teks mentah. Panggil binary dengan daftar argumen |
| Error | Jika binary gagal atau tidak ada jalur, kembalikan pesan JSON yang jelas |

### 3.3 Spesifikasi web (`app.js`)

- Setelah Set Start dan Set Goal terisi, web otomatis memanggil endpoint hitung.
- Selama menunggu, tampilkan penanda loading.
- Jika berhasil: isi tabel rute, sorot jalur kuning, isi panel perbandingan dan statistik.
- Jika gagal (server mati, tidak ada jalur): tampilkan pesan yang jelas, bukan layar kosong.
- Kotak perintah lama boleh tetap ada sebagai pelengkap.

### 3.4 Spesifikasi pengujian

| Jenis tes | Isi |
| --- | --- |
| Tes dominasi | Kasus kecil: A mendominasi B, B mendominasi A, saling tidak mendominasi, nilai sama persis |
| Tes kasus tepi | Awal sama dengan tujuan, tujuan terkurung rintangan, tidak ada jalur, dua rute bernilai identik |
| Tes brute force | Pareto Dijkstra sama dengan brute force di peta kecil (minimal 5 peta berbeda) |
| Tes Dijkstra biasa | Rute terbaik tiap kriteria terwakili di himpunan Pareto |
| Tes server | Hasil via server sama dengan menjalankan CLI langsung (minimal 5 pasangan titik) |

### 3.5 Spesifikasi benchmark

| Hal | Ketentuan |
| --- | --- |
| Ukuran peta | 20x20, 50x50, 100x100 (potongan dari peta yang ada atau peta kecil buatan) |
| Yang diukur | Waktu (ms), jumlah label dibuat, jumlah rute Pareto akhir |
| Pengulangan | Tiap skenario dijalankan 5 kali, ambil rata-rata |
| Keluaran | `benchmark.csv` dengan kolom: peta, ukuran, start, goal, waktu\_ms, label, rute\_pareto |
| Pembanding | Waktu Dijkstra biasa untuk kasus yang sama |

---

## 4. Daftar Tugas (Pilih Sendiri)

Cara kerjanya sama seperti fase sebelumnya: baca daftar, pilih tugas yang cocok dengan kemampuanmu, tulis namamu di kolom Pemilik. Tugas bertanda **Lead** hanya dikerjakan Naufal.

| ID | Tugas | Level | Perkiraan | Pemilik |
| --- | --- | --- | --- | --- |
| F4-01 | Argumen start, goal, peta di CLI | Sedang | 1 sesi |  |
| F4-02 | Keluaran JSON ke stdout | Mudah | 1 sesi |  |
| F4-03 | Server Python (sajikan web + endpoint hitung) | Sedang | 1-2 sesi | Lead |
| F4-04 | Validasi input dan penanganan error server | Mudah | 1 sesi | Lead |
| F4-05 | Hitung otomatis di web setelah klik start dan goal | Sedang | 1-2 sesi | Lead |
| F4-06 | Indikator loading dan pesan error di web | Mudah | 1 sesi | Lead |
| F4-07 | Brute force DFS untuk peta kecil | Susah | 2 sesi |  |
| F4-08 | Tes fungsi dominasi | Mudah | 1 sesi |  |
| F4-09 | Tes kasus tepi | Sedang | 1 sesi |  |
| F4-10 | Pembanding Dijkstra biasa per kriteria | Sedang | 1-2 sesi |  |
| F4-11 | Peta kecil untuk pengujian (5 peta + 3 ukuran benchmark) | Mudah | 1 sesi |  |
| F4-12 | Benchmark runner dan keluaran CSV | Sedang | 1-2 sesi |  |
| F4-13 | Mode `--test` (semua tes sekali jalan, PASS atau FAIL) | Sedang | 1 sesi |  |
| F4-14 | Tes server sama dengan CLI | Mudah | 1 sesi |  |
| F4-15 | Tabel dan grafik hasil benchmark untuk laporan | Mudah | 1 sesi |  |
| F4-16 | Bab Pengujian di laporan | Sedang | 1-2 sesi |  |
| F4-17 | Slide Pengujian, Perbandingan, Kesimpulan di Canva | Sedang | 1-2 sesi | Lead |
| F4-18 | Gladi bersih demo end-to-end | Mudah | 1 sesi | Semua |

### Paket siap pakai (untuk yang bingung memilih)

- **Paket Penguji** (cocok untuk yang ingin belajar logika): F4-08, F4-09, F4-13
- **Paket Pembanding** (cocok untuk yang nyaman dengan graf): F4-07, F4-10
- **Paket Data dan Laporan** (cocok untuk yang suka merapikan): F4-11, F4-12, F4-15, F4-16
- **Paket Dasar CLI** (paling ringan): F4-01, F4-02, F4-14

Saran: anggota yang paling pemula mengambil Paket Dasar CLI atau Paket Penguji dulu, lalu tambah tugas lain kalau sudah lancar.

---

## 5. Kartu Tugas

### F4-01 - Argumen start, goal, peta di CLI

- **Tujuan:** Program bisa dijalankan dengan titik awal dan tujuan dari argumen, tanpa input interaktif.
- **Yang dikerjakan:** Baca `argc` dan `argv`, ubah teks `x,y` menjadi dua angka, validasi rentang 0 sampai 99, lalu teruskan ke fungsi hitung yang sudah ada.
- **Catatan:** Cukup fungsi biasa, tanpa class. Jika argumen salah, cetak pesan singkat dan keluar dengan kode bukan nol.
- **Selesai jika:** `--start 3,4 --goal 90,95` menghasilkan rute, dan `--start 100,0` menampilkan pesan error.

### F4-02 - Keluaran JSON ke stdout

- **Tujuan:** Server nanti membaca hasil langsung dari keluaran program.
- **Yang dikerjakan:** Tambah opsi `--json` yang mencetak isi yang sama dengan `result.json` ke stdout. Pesan lain (log, peringatan) harus ke stderr supaya JSON tetap bersih.
- **Selesai jika:** Hasil `--json` dapat dibaca oleh parser JSON tanpa error, dan isinya sama dengan file `result.json`.

### F4-03 - Server Python (Lead)

- **Tujuan:** Satu perintah menjalankan web dan jembatan ke C++.
- **Yang dikerjakan:** Pakai pustaka standar Python (`http.server`) supaya tidak perlu instal apa pun. Sajikan folder web, sediakan satu endpoint hitung, panggil binary dengan `subprocess` memakai daftar argumen.
- **Selesai jika:** `python3 tools/serve_web.py` lalu membuka `http://localhost:8000` menampilkan PARETOPATH, dan endpoint mengembalikan JSON.

### F4-04 - Validasi input dan error server (Lead)

- **Yang dikerjakan:** Tolak koordinat bukan angka atau di luar 0 sampai 99, tolak nama peta di luar daftar, beri batas waktu eksekusi binary, kembalikan pesan JSON berstatus jelas.
- **Selesai jika:** Input aneh tidak membuat server mati dan tidak ada teks mentah yang masuk ke perintah.

### F4-05 - Hitung otomatis di web (Lead)

- **Yang dikerjakan:** Di `app.js`, saat start dan goal sama-sama terisi, panggil endpoint, lalu pakai fungsi tampilan yang sudah ada (tabel rute, jalur kuning, panel perbandingan) dengan data baru.
- **Selesai jika:** Klik Set Start, klik Set Goal, hasil muncul sendiri. Ganti titik, hasil ikut berubah.

### F4-06 - Loading dan error di web (Lead)

- **Selesai jika:** Ada penanda saat menunggu, dan pesan jelas muncul ketika server mati atau tidak ada jalur.

### F4-07 - Brute force DFS

- **Tujuan:** Pembanding yang pasti benar.
- **Yang dikerjakan:** DFS dari awal ke tujuan yang menelusuri semua jalur sederhana (tidak mengunjungi simpul yang sama dua kali dalam satu jalur), menghitung total 4 kriteria, menyimpan semua hasil, lalu menyaring yang tidak didominasi.
- **Catatan:** Hanya untuk peta kecil (misalnya 6x6 sampai 8x8). Beri batas jumlah jalur agar tidak macet.
- **Selesai jika:** Pada 1 peta kecil, keluaran brute force dan Pareto Dijkstra bisa dibandingkan berdampingan.

### F4-08 - Tes fungsi dominasi

- **Yang dikerjakan:** Buat fungsi tes yang memanggil fungsi dominasi dengan pasangan nilai buatan, lalu cek jawabannya.
- **Kasus wajib:** A lebih baik di semua kriteria, A lebih baik di sebagian saja, semua nilai sama, beda hanya di satu kriteria.
- **Selesai jika:** Minimal 8 kasus berjalan dan semuanya PASS.

### F4-09 - Tes kasus tepi

- **Kasus wajib:** Awal sama dengan tujuan, tujuan terkurung rintangan, titik di atas rintangan, dua rute bernilai identik.
- **Selesai jika:** Program tidak crash di semua kasus, dan keluarannya masuk akal (misalnya pesan "tidak ada jalur").

### F4-10 - Pembanding Dijkstra biasa

- **Yang dikerjakan:** Jalankan Dijkstra satu kriteria untuk jarak, waktu, energi, dan biaya. Lalu cek: apakah rute terbaik tiap kriteria ada di himpunan Pareto, atau punya nilai yang sama dengan salah satunya?
- **Selesai jika:** Ada fungsi yang mencetak tabel: kriteria, nilai terbaik Dijkstra, nilai terbaik di himpunan Pareto, status cocok atau tidak.

### F4-11 - Peta kecil untuk pengujian

- **Yang dikerjakan:** Buat 5 peta kecil (6x6 sampai 8x8) dengan variasi: banyak rintangan, banyak tol, jalan sempit, buntu. Siapkan juga peta 20x20 dan 50x50 untuk benchmark (boleh potongan dari peta 100x100).
- **Selesai jika:** Semua peta bisa dibaca program dan punya jalur dari awal ke tujuan, kecuali satu peta sengaja tanpa jalur.

### F4-12 - Benchmark runner dan CSV

- **Yang dikerjakan:** Fungsi yang menjalankan tiap skenario 5 kali, mengukur waktu dengan `std::chrono`, mencatat jumlah label dan rute Pareto, lalu menulis `benchmark.csv`.
- **Selesai jika:** `--bench` menghasilkan CSV dengan seluruh kolom yang ditentukan.

### F4-13 - Mode `--test`

- **Yang dikerjakan:** Satu fungsi yang memanggil semua tes (F4-08, F4-09, brute force, Dijkstra biasa), mencetak PASS atau FAIL per tes, dan ringkasan di akhir. Kode keluar bukan nol jika ada yang FAIL.
- **Selesai jika:** `--test` menampilkan daftar tes dengan hasil jelas.

### F4-14 - Tes server sama dengan CLI

- **Yang dikerjakan:** Skrip kecil yang untuk 5 pasangan titik memanggil server dan CLI, lalu membandingkan JSON-nya.
- **Selesai jika:** Semua pasangan menghasilkan JSON yang sama.

### F4-15 - Tabel dan grafik benchmark

- **Yang dikerjakan:** Dari `benchmark.csv`, buat tabel rapi (waktu per ukuran peta, label, rute Pareto) dan satu atau dua grafik sederhana (misalnya waktu terhadap ukuran peta).
- **Selesai jika:** Tabel dan grafik siap ditempel ke laporan dan slide.

### F4-16 - Bab Pengujian di laporan

- **Isi:** Tujuan pengujian, skenario dan peta uji, hasil tes dominasi dan kasus tepi, hasil perbandingan dengan brute force dan Dijkstra biasa, hasil benchmark, analisis singkat (apa artinya angka-angka itu).
- **Selesai jika:** Bab terisi dengan tabel dari F4-15 dan keluaran nyata dari `--test`.

### F4-17 - Slide pengujian (Lead)

- **Isi:** Slide Pengujian, Perbandingan Pareto vs Dijkstra biasa, Benchmark, dan Kesimpulan. Dikerjakan di Canva dengan template Abu-Abu Modern, dicek per slide sebelum disimpan.

### F4-18 - Gladi bersih demo

- **Yang dikerjakan:** Latihan demo dari nol di laptop yang akan dipakai: build binary, jalankan server, buka web, klik beberapa pasangan titik, tampilkan hasil `--test`.
- **Selesai jika:** Seluruh alur berjalan dua kali berturut-turut tanpa perbaikan di tengah.

---

## 6. Urutan Pengerjaan yang Disarankan

1. **Dasar dulu:** F4-01 dan F4-02 (CLI menerima argumen dan mencetak JSON). Tugas Lead F4-03 sampai F4-06 bisa berjalan paralel setelah ini.
2. **Bahan uji:** F4-11 (peta kecil) dikerjakan lebih awal karena dipakai banyak tugas lain.
3. **Pembanding dan tes:** F4-07, F4-08, F4-09, F4-10.
4. **Penggabung:** F4-13 (`--test`), F4-14 (server sama dengan CLI).
5. **Angka:** F4-12 lalu F4-15.
6. **Tulisan dan slide:** F4-16 dan F4-17 setelah angka tersedia.
7. **Penutup:** F4-18 (gladi bersih).

---

## 7. Demo dan Kriteria Selesai

### Demo Fase 4 (yang akan ditunjukkan)

1. Jalankan `pareto-dijkstra --test`: semua tes PASS.
2. Tunjukkan satu peta kecil: hasil brute force dan Pareto Dijkstra identik.
3. Jalankan `python3 tools/serve_web.py`, buka web.
4. Klik Set Start dan Set Goal: rute, jalur kuning, dan panel perbandingan muncul otomatis.
5. Ganti titik: hasil berubah tanpa menyentuh terminal.
6. Tampilkan tabel benchmark.

### Kriteria selesai

- [ ] CLI menerima start, goal, peta lewat argumen dan bisa mencetak JSON
- [ ] Server berjalan dengan satu perintah dan web menghitung otomatis
- [ ] Input salah tidak membuat server atau web rusak
- [ ] Tes dominasi dan kasus tepi PASS
- [ ] Pareto Dijkstra sama dengan brute force di minimal 5 peta kecil
- [ ] Rute terbaik tiap kriteria dari Dijkstra biasa terwakili di himpunan Pareto
- [ ] Hasil server sama dengan CLI di minimal 5 pasangan titik
- [ ] `benchmark.csv`, tabel, dan grafik tersedia
- [ ] Bab Pengujian di laporan terisi
- [ ] Slide pengujian selesai di PPT
- [ ] Gladi bersih demo berhasil dua kali berturut-turut

---

## 8. Catatan Penting

- **C++ tetap satu-satunya mesin hitung.** Jangan menyalin algoritma ke JavaScript atau Python.
- **Kode prosedural.** Tanpa class, struct hanya wadah data.
- **Server hanya untuk demo lokal,** jadi tidak perlu fitur tambahan seperti login atau penyimpanan data.
- **Brute force hanya untuk peta kecil.** Jangan dijalankan di peta 100x100.
- **Sebelum presentasi:** pastikan binary sudah dibuild di laptop demo dan Python 3 terpasang.
- **Kalau macet,** tulis di grup dan sebut ID tugasnya (misalnya "F4-07 macet di DFS"), supaya mudah dibantu.
