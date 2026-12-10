# Fase 1: Fondasi dan Peta

## Dokumen Panduan Tim - Pareto Dijkstra Multi-Criteria Routing

**Untuk siapa:** seluruh anggota tim, termasuk yang belum pernah melihat ide proyek ini.\
**Isi dokumen:** (1) apa yang kita bangun di fase ini dan kenapa, (2) bekal konsep yang perlu dipahami, (3) spesifikasi yang harus diikuti, (4) daftar tugas yang bisa kalian pilih sendiri, lengkap dengan kartu penjelasan tiap tugas.\
**Cara membaca:** baca bagian 1 sampai 4 dulu, **baru pilih tugas di bagian 5**.

---

## 1. Gambaran Besar Proyek (Ringkas)

Kita membuat program yang mencari **beberapa rute terbaik** dari titik awal ke titik tujuan di sebuah peta, dengan mempertimbangkan **empat hal sekaligus**: jarak, waktu, energi, dan biaya. Rute terpendek belum tentu tercepat, dan yang tercepat belum tentu termurah. Karena itu program menampilkan beberapa pilihan rute yang masing-masing punya kelebihan, lalu pengguna memilih sendiri.

Algoritmanya bernama **Pareto Dijkstra**. Penjelasan lengkap dan contoh langkah demi langkahnya ada di dokumen **Panduan Awal untuk Pemula**. Untuk Fase 1, kalian **belum perlu menguasai algoritmanya**. Cukup tahu bahwa fase ini membangun "lantai" tempat algoritma nanti berdiri: peta dan tempat menyimpan datanya.

### Peta kita seperti apa?

- Peta berupa **kotak-kotak (grid) berukuran 100 x 100**.
- Kotak ada beberapa jenis: **rintangan** (tidak bisa dilewati) dan **jalan** dengan beberapa jenis (jalan biasa, tol, jalan kampung, tanjakan).
- **Peta sudah disediakan** dalam bentuk file teks, jalurnya sudah ditentukan. **Tidak ada pembangkit peta acak**, supaya logika program tetap sederhana dan hasilnya selalu bisa diulang.
- Pengguna memilih satu kotak sebagai titik awal dan satu kotak sebagai tujuan.

---

## 2. Peta Jalan Fase (Roadmap)

Proyek dibagi menjadi beberapa fase. **Setiap fase punya satu dokumen seperti ini.** Fase berikutnya baru dibuat setelah fase sebelumnya selesai, jadi kalian tidak perlu memikirkan semuanya sekarang.

| Fase  | Nama                               | Isi singkat                                                                     | Hasil akhir fase                      |
| ----- | ---------------------------------- | ------------------------------------------------------------------------------- | ------------------------------------- |
| **1** | **Fondasi dan Peta** (dokumen ini) | Tipe data, format file peta, membaca peta, menampilkan peta di terminal dan web | Peta tampil di terminal dan di web    |
| 2     | Mesin Rute                         | Mengubah peta menjadi graf, dominasi, Dijkstra pembanding, Pareto Dijkstra      | Program menemukan rute Pareto-optimal |
| 3     | Hasil dan Tampilan                 | Pilih titik awal dan tujuan, tabel rute, ekspor JSON, sorot rute di web         | Demo lengkap berjalan                 |
| 4     | Pengujian dan Benchmark            | Peta uji kecil, brute force, ukur waktu, uji manual                             | Bukti algoritma benar dan cepat       |
| 5     | Laporan dan Presentasi             | Menyempurnakan laporan, slide, latihan demo                                     | Siap dipresentasikan                  |

Catatan: penulisan laporan (Bab 1 dan 2) sudah bisa dimulai sejak Fase 1. Rencana ini bisa disesuaikan setelah Fase 1 selesai.

---

## 3. Bekal Konsep untuk Fase 1

Kalian hanya butuh lima ide sederhana.

### 3.1 Peta sebagai tabel kotak

Peta kita adalah tabel dengan **baris** dan **kolom**. Setiap kotak diwakili satu huruf. Satu kotak diberi alamat `(baris, kolom)`, dihitung mulai dari 0 di pojok kiri atas.

### 3.2 Setiap kotak punya nomor

Komputer lebih mudah memakai satu nomor daripada dua angka. Nomor kotak (kita sebut **id**) dihitung dengan rumus:

```
id = baris * lebar + kolom
```

Contoh pada peta selebar 12 kotak: kotak di baris 1, kolom 3 punya id `1 * 12 + 3 = 15`. Sebaliknya, dari id bisa dihitung baris dan kolom: `baris = id / lebar` dan `kolom = id % lebar` (pembagian bulat dan sisa bagi).

### 3.3 Setiap langkah punya "harga"

Berpindah ke satu kotak jalan memakan **empat hal**: jarak, waktu, energi, dan biaya. Besarnya bergantung pada jenis kotak yang dimasuki. Empat angka itu kita simpan bersama dalam satu wadah bernama `CostVector`.

### 3.4 Struct sebagai wadah data

Di proyek ini kita **tidak memakai class**. Kita memakai `struct` hanya sebagai **kotak penyimpan beberapa data**, dan semua pekerjaan dilakukan oleh **fungsi biasa** yang menerima struct itu. Contoh:

```cpp
struct CostVector {
    double distance;
    double time;
    double energy;
    double cost;
};
```

### 3.5 Membaca file teks

Peta disimpan sebagai file teks. Program membacanya baris demi baris memakai `ifstream` dan `getline`. Ini hanya butuh pemahaman fungsi dan perulangan.

---

## 4. Spesifikasi Fase 1

### 4.1 Format file peta

Baris pertama berisi **lebar** dan **tinggi**, dipisah spasi. Baris-baris berikutnya adalah isi peta, satu baris per baris peta, satu huruf per kotak.

Contoh peta kecil (12 kotak lebar, 6 kotak tinggi):

```
12 6
############
#..TTTTTT..#
#.##....##.#
#K#......#.#
#KKKKKKKU..#
############
```

**Arti huruf:**

| Huruf | Jenis kotak   | Jarak | Waktu      | Energi | Biaya   | Karakter                            |
| ----- | ------------- | ----- | ---------- | ------ | ------- | ----------------------------------- |
| `#`   | Rintangan     | -     | -          | -      | -       | tidak bisa dilewati                 |
| `.`   | Jalan biasa   | 1 km  | 1,5 menit  | 110 Wh | Rp800   | seimbang                            |
| `T`   | Jalan tol     | 1 km  | 0,75 menit | 85 Wh  | Rp1.500 | cepat dan hemat energi, tapi mahal  |
| `K`   | Jalan kampung | 1 km  | 2,4 menit  | 130 Wh | Rp700   | murah, tapi lambat dan boros energi |
| `U`   | Tanjakan      | 1 km  | 2 menit    | 180 Wh | Rp1.000 | boros energi                        |

**Aturan:**

- Satu kotak sama dengan 1 km. Peta 100 x 100 berarti area sekitar 100 km x 100 km.
- Biaya satu langkah ditentukan oleh **jenis kotak yang dimasuki**.
- Bergerak hanya 4 arah (atas, bawah, kiri, kanan). Tidak ada gerakan diagonal.
- Angka bobot di tabel adalah **asumsi tim** (dibuat agar ada tawar-menawar antar kriteria). Harus disebut sebagai asumsi di laporan. Angka final dikunci oleh Lead di tugas F1-03.
- Titik awal dan tujuan **tidak ditulis di file peta**. Pengguna memilihnya saat program berjalan (dikerjakan di Fase 3).

### 4.2 Struktur data Fase 1

```cpp
struct CostVector {
    double distance;   // km
    double time;       // menit
    double energy;     // Wh
    double cost;       // Rupiah
};

struct GridMap {
    int width;                 // lebar (jumlah kolom)
    int height;                // tinggi (jumlah baris)
    vector<string> cells;      // cells[baris][kolom] adalah huruf kotaknya
};
```

### 4.3 Fungsi yang harus ada di Fase 1

```cpp
bool loadMap(const string& filename, GridMap& map);       // baca file peta; false bila gagal
int  cellToId(const GridMap& map, int row, int col);      // (baris,kolom) menjadi id
void idToCell(const GridMap& map, int id, int& row, int& col);  // id menjadi (baris,kolom)
bool isWalkable(const GridMap& map, int row, int col);    // false bila rintangan atau di luar peta
CostVector getStepCost(char cellType);                    // harga satu langkah ke jenis kotak itu
void printMap(const GridMap& map);                        // cetak peta di terminal
```

Semua fungsi adalah **fungsi biasa** (bukan method). Pemakaian `vector` dan `string` bawaan C++ diperbolehkan.

### 4.4 Struktur folder

```
project/
  CMakeLists.txt
  README.md
  src/
    types.h
    map.cpp          (loadMap, cellToId, idToCell, isWalkable, getStepCost)
    display.cpp      (printMap)
    main.cpp         (menu)
  maps/
    tiny_12x6.txt
    ... (peta uji kecil dan peta 100x100)
  web/
    index.html
    style.css
```

### 4.5 Aturan kode (berlaku di semua fase)

- Bahasa C++17, dikompilasi dengan `g++ -std=c++17 -Wall -Wextra`, **tanpa warning**.
- **Tanpa `class`**, dan tidak ada fungsi di dalam `struct`.
- Setiap fungsi punya komentar satu atau dua baris tentang tujuannya.
- Setiap tugas ditinjau (dibaca) oleh minimal satu anggota lain sebelum dianggap selesai.

---

## 5. Tugas Fase 1 (Silakan Pilih Sendiri)

### 5.1 Cara memilih

1. **Ikuti sesi pengantar bersama dulu** (sekitar 1 jam): Lead menjelaskan gambaran besar dan mengerjakan contoh kecil di papan tulis.
2. Baca semua kartu tugas di Bagian 6.
3. Tulis nama di kolom **Diambil oleh**. Satu tugas satu penanggung jawab. Boleh menambah pendamping.
4. Usahakan setiap orang mengambil **minimal satu tugas kode** dan **satu tugas non-kode**, dengan total jam yang mendekati seimbang.
5. Tugas 🔴 (bila ada) wajib dipandu Lead. Tugas 🟢 cocok untuk yang baru belajar fungsi. Tugas 🟡 untuk yang sudah nyaman dengan `vector` dan struct.
6. Macet lebih dari 1 hari? Tulis di grup. Meminta bantuan itu normal.

### 5.2 Daftar tugas

Kolom **Butuh dulu** berarti tugas itu baru bisa dimulai setelah tugas yang disebut selesai.

| ID    | Tugas                                                            | Level | Hasil                          | Butuh dulu   | Jam | Diambil oleh | Status |
| ----- | ---------------------------------------------------------------- | ----- | ------------------------------ | ------------ | --- | ------------ | ------ |
| F1-01 | Siapkan repositori Git dan struktur folder                       | 🟢    | Repo + folder sesuai 4.4       | -            | 2   |              | ☐      |
| F1-02 | Buat `CMakeLists.txt` dan catat perintah cadangan `g++`          | 🟡    | Proyek bisa dibuild 1 perintah | F1-01        | 2   |              | ☐      |
| F1-03 | Tulis `types.h` final dan kunci angka bobot jenis kotak          | 🟡    | `types.h`                      | -            | 2   | Lead         | ☐      |
| F1-04 | Fungsi `cellToId`, `idToCell`, `isWalkable`                      | 🟢    | 3 fungsi + uji                 | F1-03        | 2   |              | ☐      |
| F1-05 | Fungsi `getStepCost`                                             | 🟢    | 1 fungsi + uji                 | F1-03        | 1   |              | ☐      |
| F1-06 | Fungsi `loadMap` (baca dan validasi file peta)                   | 🟡    | `loadMap`                      | F1-03        | 4   |              | ☐      |
| F1-07 | Fungsi `printMap`                                                | 🟢    | Peta tercetak di terminal      | F1-03        | 2   |              | ☐      |
| F1-08 | `main.cpp`: menu awal (muat peta, tampilkan peta, keluar)        | 🟢    | Menu berjalan                  | F1-06, F1-07 | 3   |              | ☐      |
| F1-09 | Gambar 3 peta uji kecil (file teks)                              | 🟢    | 3 file di `maps/`              | F1-03        | 2   |              | ☐      |
| F1-10 | Siapkan peta 100 x 100 pertama (jalur sudah ditentukan)          | 🟡    | `maps/map_01.txt`              | F1-03        | 4   | Lead         | ☐      |
| F1-11 | Web: kerangka `index.html` + Tailwind CDN + `style.css` cadangan | 🟢    | Halaman dasar                  | F1-01        | 3   |              | ☐      |
| F1-12 | Web: pilih file peta lalu tampilkan sebagai grid berwarna        | 🟡    | Peta tampil di web             | F1-11        | 5   |              | ☐      |
| F1-13 | Web: legenda warna dan info peta (ukuran, jumlah kotak jalan)    | 🟢    | Legenda + info                 | F1-12        | 2   |              | ☐      |
| F1-14 | Laporan: draft Bab 1 Pendahuluan                                 | 🟢    | Bab 1 draft                    | -            | 4   |              | ☑      |
| F1-15 | Laporan: draft Bab 2 bagian graf dan representasi grid           | 🟡    | Bab 2 bagian awal              | Panduan Awal | 4   |              | ☑      |
| F1-16 | Uji manual akhir fase dan catat bug                              | 🟢    | Daftar hasil uji               | F1-08, F1-12 | 2   |              | ☑      |

**Tugas yang bisa langsung dimulai hari pertama:** F1-01, F1-03 (Lead), F1-14.

---

## 6. Kartu Tugas (Penjelasan Tiap Tugas)

### F1-01. Repositori Git dan struktur folder 🟢

**Tujuan:** semua anggota punya tempat kerja bersama yang rapi.\
**Langkah:** buat repo (GitHub), buat folder seperti Bagian 4.4, tambahkan `.gitignore` (abaikan file hasil kompilasi), tulis aturan sederhana: setiap orang bekerja di _branch_ sendiri.\
**Selesai bila:** semua anggota berhasil mengunduh (clone) repo dan melihat folder yang sama.

### F1-02. CMake dan perintah cadangan g++ 🟡

**Tujuan:** proyek bisa dibuild dengan perintah yang sama di semua laptop.\
**Langkah:** tulis `CMakeLists.txt` dengan standar C++17 dan semua file `.cpp` di `src/`. Catat juga perintah cadangan di README: `g++ -std=c++17 -Wall -Wextra src/*.cpp -o pareto`.\
**Selesai bila:** minimal dua anggota berhasil build di laptop masing-masing.

### F1-03. `types.h` dan angka bobot (Lead) 🟡

**Tujuan:** semua orang memakai definisi data yang sama.\
**Isi:** `CostVector`, `GridMap` (Bagian 4.2), dan konstanta bobot tiap jenis kotak (Bagian 4.1).\
**Selesai bila:** file di-commit dan diumumkan di grup. Tugas lain bergantung pada ini, jadi targetnya 1 sampai 2 hari pertama.

### F1-04. `cellToId`, `idToCell`, `isWalkable` 🟢

**Tujuan:** konversi alamat kotak dan pengecekan kotak bisa dilewati.\
**Aturan:** `cellToId` memakai `baris * lebar + kolom`. `isWalkable` bernilai `false` bila di luar peta (baris atau kolom negatif atau terlalu besar) **atau** hurufnya `#`.\
**Contoh uji (peta 12 x 6 di Bagian 4.1):**

- `cellToId(map, 1, 3)` menghasilkan `15`.
- `idToCell(map, 15, r, c)` mengisi `r = 1`, `c = 3`.
- `isWalkable(map, 0, 0)` menghasilkan `false` (rintangan).
- `isWalkable(map, 1, 1)` menghasilkan `true`.
- `isWalkable(map, -1, 5)` menghasilkan `false` (di luar peta).

**Petunjuk:** urutkan pengecekan, batas dulu baru huruf, supaya tidak mengakses data di luar batas.

### F1-05. `getStepCost` 🟢

**Tujuan:** menerjemahkan huruf kotak menjadi empat angka harga langkah.\
**Contoh uji:** `getStepCost('T')` menghasilkan jarak 1, waktu 0,75, energi 85, biaya 1500. `getStepCost('K')` menghasilkan 1, 2,4, 130, 700.\
**Petunjuk:** gunakan `switch-case`. Untuk huruf tak dikenal, kembalikan semua nol dan beri komentar.

### F1-06. `loadMap` 🟡

**Tujuan:** membaca file peta ke struct `GridMap`.\
**Langkah:** buka file dengan `ifstream`; baca lebar dan tinggi; baca tepat `tinggi` baris; simpan ke `map.cells`.\
**Validasi yang wajib:** file tidak ada, angka lebar atau tinggi tidak valid, jumlah baris kurang, panjang baris tidak sama dengan lebar, ada huruf selain `# . T K U`. Untuk semua kasus itu fungsi mengembalikan `false` dan mencetak pesan jelas.\
**Selesai bila:** peta 12 x 6 termuat, dan 4 file rusak buatan sendiri ditolak dengan pesan yang tepat.

### F1-07. `printMap` 🟢

**Tujuan:** menampilkan peta di terminal untuk mengecek bahwa file terbaca benar.\
**Langkah:** cetak setiap baris `map.cells`. Untuk peta 100 x 100, tambahkan nomor kolom di atas dan nomor baris di kiri (atau cetak sebagian saja).\
**Selesai bila:** peta 12 x 6 tercetak sama persis seperti file aslinya.

### F1-08. Menu awal di `main.cpp` 🟢

**Tujuan:** kerangka menu yang nanti diisi fitur lain.\
**Menu:** 1. Muat peta (tanya nama file), 2. Tampilkan peta, 0. Keluar. Gunakan `switch-case` dan perulangan. Bila peta belum dimuat, menu 2 harus memberi pesan, bukan error.\
**Selesai bila:** bisa dijalankan berulang kali tanpa crash, termasuk saat salah mengetik nama file.

### F1-09. Tiga peta uji kecil 🟢

**Tujuan:** bahan uji untuk fase ini dan fase berikutnya.\
**Buat tiga file** (ukuran 6 x 6 sampai 10 x 10) dengan format Bagian 4.1: (a) peta dengan satu jalur lurus, (b) peta dengan dua jalur berbeda jenis (misalnya satu tol dan satu kampung), (c) peta yang sengaja **tidak punya jalur** antara dua area (dipisah rintangan).\
**Selesai bila:** ketiganya bisa dimuat tanpa error oleh `loadMap`, dan satu orang lain sudah memeriksanya.

### F1-10. Peta 100 x 100 pertama (Lead) 🟡

**Tujuan:** peta utama untuk demo.\
**Ketentuan:** jalur sudah dirancang (bukan acak), sebagian besar kotak adalah rintangan, ada beberapa koridor jalan dengan jenis berbeda yang menghubungkan area yang sama, sehingga muncul pilihan rute yang bertentangan (misalnya tol yang mahal tapi cepat, jalan kampung murah tapi lambat, tanjakan sebagai jalan pintas).\
**Selesai bila:** file `maps/map_01.txt` ada dan tampil benar di terminal dan web.

### F1-11. Kerangka web 🟢

**Tujuan:** halaman dasar tempat peta nanti ditampilkan.\
**Langkah:** `index.html` dengan judul, area peta kosong, dan area tabel hasil kosong. Muat Tailwind lewat CDN. Buat `style.css` lokal berisi gaya minimal sebagai **cadangan** bila tidak ada internet saat presentasi.\
**Selesai bila:** halaman terbuka di browser dan tampilannya rapi tanpa internet (dengan CSS cadangan).

### F1-12. Menampilkan peta di web 🟡

**Tujuan:** peta 100 x 100 tampil sebagai kotak-kotak berwarna.\
**Langkah:** sediakan tombol pilih file (`<input type="file">`), baca isi teksnya dengan `FileReader`, pecah per baris, lalu buat satu `div` per kotak di dalam wadah `display: grid` dengan `gap: 0`. Warna tiap huruf: rintangan gelap, jalan biasa abu-abu muda, tol biru, kampung cokelat, tanjakan oranye.\
**Catatan penting:** gunakan pilih file, **bukan** `fetch` file lokal, karena browser memblokir `fetch` untuk file yang dibuka langsung dari komputer.\
**Selesai bila:** peta 12 x 6 dan peta 100 x 100 tampil dengan benar.

### F1-13. Legenda dan info peta 🟢

**Tujuan:** pengguna paham arti warna dan ukuran peta.\
**Isi:** legenda warna dengan nama jenis kotak, serta teks info seperti "Ukuran: 100 x 100, kotak jalan: 2.340".\
**Selesai bila:** angka info cocok dengan hitungan manual pada peta kecil.

### F1-14. Laporan Bab 1 🟢

**Tujuan:** draft Pendahuluan (latar belakang, rumusan masalah, tujuan, batasan, manfaat).\
**Bahan:** dokumen Panduan Awal dan Bagian 1 dokumen ini. Tulis dengan kata-kata sendiri.\
**Selesai bila:** draft 2 sampai 3 halaman dibaca dan dikomentari oleh Lead.

### F1-15. Laporan Bab 2 (bagian awal) 🟡

**Tujuan:** landasan teori untuk graf dan cara peta grid dipandang sebagai graf.\
**Isi:** definisi graf, simpul, edge, bobot; kotak jalan sebagai simpul dan kotak bertetangga sebagai edge; vektor biaya.\
**Selesai bila:** draft dibaca anggota lain dan istilahnya konsisten dengan Panduan Awal.

### F1-16. Uji manual akhir fase 🟢

**Tujuan:** memastikan fondasi kokoh sebelum masuk Fase 2.\
**Cek:** muat setiap peta di terminal dan web; coba file yang tidak ada; coba file rusak; bandingkan hasil `printMap` dengan tampilan web. Catat setiap temuan di tabel (apa yang dilakukan, hasil yang diharapkan, hasil sebenarnya).\
**Selesai bila:** daftar temuan dibagikan dan bug penting sudah ditangani.

---

## 7. Urutan Pengerjaan

- **Hari 1 sampai 2:** sesi pengantar, F1-01, dan F1-03 (`types.h`). Semua tugas kode menunggu F1-03.
- **Setelah F1-03:** F1-04, F1-05, F1-06, F1-07, F1-09, dan F1-10 bisa dikerjakan **bersamaan** oleh orang yang berbeda.
- **Jalur web** (F1-11, F1-12, F1-13) tidak menunggu kode C++. Cukup butuh format peta di Bagian 4.1 dan peta uji.
- **Jalur laporan** (F1-14, F1-15) berjalan sendiri sejak hari pertama.
- **F1-08** menyatukan hasil F1-06 dan F1-07, lalu **F1-16** menutup fase.

---

## 8. Demo dan Kriteria Selesai Fase 1

**Demo akhir fase (dilakukan bersama):**

1. Jalankan program, pilih menu muat peta, ketik nama file peta 100 x 100.
2. Tampilkan peta di terminal.
3. Buka web lewat server HTTP, peta 100×100 tampil berwarna lengkap dengan legenda.
4. Coba file yang salah, program memberi pesan jelas dan tidak crash.

**Fase 1 dianggap selesai bila:**

- [x] Semua tugas F1-01 sampai F1-16 berstatus ☑ atau sengaja dibatalkan dengan alasan.
- [x] Program bisa dibuild dengan CMake dan dengan perintah cadangan `g++` tanpa warning.
- [x] Tidak ada `class` dan tidak ada fungsi di dalam `struct`.
- [ ] Semua fungsi sudah ditinjau minimal satu anggota lain.
- [x] Peta uji kecil dan peta 100 x 100 bisa dimuat dan ditampilkan benar di terminal dan web.
- [x] Draft Bab 1 dan awal Bab 2 sudah ada.

Setelah semua tercentang, Lead membuat dokumen **Fase 2: Mesin Rute**.

---

## 9. Rekap Beban dan Pertanyaan Terbuka

| Anggota   | ID tugas | Total jam | Catatan |
| --------- | -------- | --------- | ------- |
| Lead      |          |           |         |
| Anggota 2 |          |           |         |
| Anggota 3 |          |           |         |
| Anggota 4 |          |           |         |

**Hal yang akan dikunci di tugas F1-03 dan F1-10:** angka bobot final tiap jenis kotak, dan desain peta 100 x 100 pertama. Bila ada usulan perubahan angka, sampaikan di grup sebelum tugas kode dimulai.

---

## 10. Glosarium Singkat

| Istilah      | Arti                                           |
| ------------ | ---------------------------------------------- |
| Grid         | Tabel kotak-kotak tempat peta digambar         |
| Kotak (sel)  | Satu petak pada peta                           |
| id kotak     | Nomor unik kotak, `baris * lebar + kolom`      |
| Rintangan    | Kotak yang tidak bisa dilewati                 |
| Struct       | Wadah yang menyimpan beberapa data sekaligus   |
| CostVector   | Wadah empat angka: jarak, waktu, energi, biaya |
| Fungsi bebas | Fungsi biasa di luar struct, bukan method      |
| Branch       | Cabang kerja Git milik satu anggota            |
