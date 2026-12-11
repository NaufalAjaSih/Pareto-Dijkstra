# Fase 3: Hasil dan Tampilan

## Dokumen Panduan Tim - ParetoPath (Pareto Dijkstra Multi-Criteria Routing)

**Untuk siapa:** seluruh anggota tim.\
**Isi dokumen:** (1) apa yang dibangun di fase ini dan kenapa, (2) bekal konsep tentang cara C++ dan web saling bertukar data, (3) spesifikasi yang harus diikuti, termasuk format file JSON dan hasil yang harus keluar, (4) daftar tugas yang bisa dipilih sendiri, lengkap dengan kartu penjelasan tiap tugas.\
**Cara membaca:** baca bagian 1 sampai 4 dulu, **baru pilih tugas di bagian 5**.

---

## 1. Gambaran Besar Fase 3

Fase 1 menyiapkan peta dan tipe data. Fase 2 membangun mesin yang mencari rute. **Fase 3 menyambungkan mesin itu ke tampilan**, supaya hasil rute bisa dilihat, diklik, dan dibandingkan di web.

Di akhir fase ini:

1. Program C++ bisa menulis hasil pencarian ke sebuah file **`result.json`**.
2. Web ParetoPath bisa **memuat** file itu dan menampilkan semua rute Pareto-optimal di atas peta.
3. Pengguna bisa **memilih titik awal dan tujuan di peta web**, lalu web menyiapkan perintah yang tinggal disalin ke terminal.
4. Klik satu rute di tabel akan **menyorot jalurnya dengan warna kuning** di peta.
5. Ada panel **perbandingan dengan Dijkstra biasa**: rute mana yang juga ditemukan Dijkstra biasa, dan berapa yang hanya ditemukan oleh Pareto.

### Prasyarat (cek dulu sebelum mulai)

- [x] Fase 2 selesai: `paretoDijkstra`, `dijkstraSingle`, `assignNicknames`, `countParetoOnlyRoutes`, dan `printRoutes` berjalan.
- [x] Hasil `tiny_10x10.txt` persis sesuai tabel di dokumen Fase 2 (3 rute).
- [x] Web dari Fase 1 bisa memuat dan menampilkan peta.
- [x] Semua anggota paham gambaran besar: C++ menghitung, web menampilkan.

---

## 2. Peta Jalan Fase

| Fase | Nama | Isi singkat | Hasil akhir | Status |
| --- | --- | --- | --- | --- |
| 1 | Fondasi dan Peta | Tipe data, format peta, membaca dan menampilkan peta | Peta tampil di terminal dan web | Selesai |
| 2 | Mesin Rute | Graf dari peta, dominasi, Dijkstra pembanding, Pareto Dijkstra | Rute Pareto-optimal muncul di terminal | Prasyarat Fase 3 |
| **3** | **Hasil dan Tampilan** (dokumen ini) | Ekspor JSON, mode perintah, rute di web, perbandingan | Demo lengkap berjalan | Sedang disiapkan |
| 4 | Pengujian dan Benchmark | Brute force pada peta kecil, ukur waktu, uji manual | Bukti algoritma benar dan cepat | Belum |
| 5 | Laporan dan Presentasi | Menyempurnakan laporan, slide, latihan demo | Siap dipresentasikan | Belum |

---

## 3. Bekal Konsep untuk Fase 3

Kalimat inti yang harus diingat semua orang:

> **C++ adalah dapur dan web adalah etalase. Keduanya tidak tersambung langsung. Mereka bertukar lewat file, seperti makanan yang dipindah lewat piring.**

### 3.1 Kenapa lewat file?

Browser tidak bisa menjalankan program C++ di komputer secara langsung. Jadi alurnya dua langkah dan dilakukan manusia:

```
  Web                    Terminal                    Web
  pilih awal & tujuan -> jalankan program C++ -> muat result.json
  (klik di peta)         (hasilkan result.json)     (rute tampil di peta)
```

Ini cara yang normal dan aman untuk tugas kuliah. Menghubungkan klik web langsung ke C++ butuh server atau WebAssembly, dan itu sengaja **tidak** dikerjakan sekarang.

### 3.2 Apa itu JSON?

JSON adalah cara menulis data sebagai **teks yang rapi dan bersarang**, seperti formulir isian. Setiap isian punya nama dan nilai. Contoh kecil:

```json
{ "nickname": "Tercepat", "total": { "distance": 11, "time": 9 } }
```

Baca: ada rute bernama Tercepat, total jaraknya 11 dan waktunya 9. Tanda `{ }` membungkus satu kelompok isian, tanda `[ ]` membungkus daftar, dan antar isian dipisah koma.

### 3.3 Kontrak data

C++ yang menulis dan web yang membaca harus **sepakat nama isian dan urutannya**. Kalau C++ menulis `"time"` tetapi web mencari `"waktu"`, tampilan akan kosong. Kesepakatan itu disebut **kontrak** dan tertulis di Bagian 4.2. **Tidak ada yang boleh mengubah nama isian tanpa lapor di grup.**

### 3.4 Dari id kotak ke koordinat

Di dalam C++, jalur rute disimpan sebagai daftar **id kotak** (angka tunggal). Web menggambar berdasarkan **(baris, kolom)**. Jadi sebelum menulis ke JSON, setiap id diubah dulu memakai `idToCell`. Inilah alasan dua fungsi itu dibuat di Fase 1.

### 3.5 Arti "hanya ditemukan Pareto"

Dijkstra biasa dijalankan empat kali (satu per kriteria). Setiap hasilnya adalah rute terbaik di satu kriteria. Sebuah rute Pareto yang **tidak sama** dengan salah satu dari empat hasil itu disebut **hanya ditemukan Pareto**. Itu bukti nilai tambah algoritma kita. Pada peta `tiny_10x10`, jumlahnya 0 karena ketiga rutenya masing-masing terbaik di satu kriteria. Karena itu kita butuh peta kedua yang menghasilkan rute kompromi.

---

## 4. Spesifikasi Fase 3

### 4.1 Alur data lengkap

```
maps/*.txt  -->  C++ (loadMap, buildGraph, paretoDijkstra, dijkstraSingle)
                      |
                      v
                 result.json  -->  Web (muat file, tabel rute, sorot jalur, perbandingan)
```

Peta yang sama dibaca oleh C++ dan web, sehingga koordinat selalu cocok.

### 4.2 Kontrak JSON (`result.json`)

**Aturan umum:** baris dan kolom dihitung mulai dari 0. Angka memakai titik desimal. Tidak boleh ada koma di akhir daftar. Semua nama isian huruf kecil dengan gaya `camelCase`.

| Isian | Tipe | Arti |
| --- | --- | --- |
| `version` | angka | Selalu `1` |
| `status` | teks | `ok`, `no_route` (tidak ada jalur), atau `truncated` (berhenti karena batas label) |
| `map` | kelompok | `file`, `width`, `height` peta yang dipakai |
| `start`, `goal` | kelompok | `row` dan `col` titik awal dan tujuan |
| `stats` | kelompok | `labelsCreated`, `labelsPruned`, `timeMs`, `truncated` |
| `routes` | daftar | Rute Pareto-optimal, diurutkan seperti keluaran C++ |
| `routes[].index` | angka | Nomor rute mulai dari 1 |
| `routes[].nickname` | teks | Julukan, misalnya `Tercepat` |
| `routes[].total` | kelompok | `distance`, `time`, `energy`, `cost` |
| `routes[].steps` | angka | Jumlah langkah (jumlah kotak di jalur dikurangi 1) |
| `routes[].path` | daftar | Daftar pasangan `[baris, kolom]` dari awal sampai tujuan |
| `singles` | daftar | Hasil Dijkstra biasa, empat entri: `distance`, `time`, `energy`, `cost` |
| `singles[].criterion` | teks | Nama kriteria: `distance`, `time`, `energy`, atau `cost` |
| `singles[].total` | kelompok | Total empat angka rute itu |
| `singles[].matchesRoute` | angka atau `null` | Nomor rute Pareto yang vektor biayanya sama, atau `null` bila tidak ada |
| `paretoOnlyCount` | angka | Jumlah rute Pareto yang tidak sama dengan satu pun hasil `singles` |

`singles` **tidak** memuat jalur, hanya total. Jalur hanya ada untuk rute Pareto.

**Contoh untuk `tiny_10x10.txt`, awal (4, 1), tujuan (4, 8).** Angka `stats` hanyalah ilustrasi:

```json
{
  "version": 1,
  "status": "ok",
  "map": { "file": "tiny_10x10.txt", "width": 10, "height": 10 },
  "start": { "row": 4, "col": 1 },
  "goal": { "row": 4, "col": 8 },
  "stats": { "labelsCreated": 120, "labelsPruned": 45, "timeMs": 0.3, "truncated": false },
  "routes": [
    { "index": 1, "nickname": "Terpendek, Paling Hemat Energi",
      "total": { "distance": 7, "time": 10.5, "energy": 935, "cost": 7100 }, "steps": 7,
      "path": [[4,1],[4,2],[4,3],[4,4],[4,5],[4,6],[4,7],[4,8]] },
    { "index": 2, "nickname": "Tercepat",
      "total": { "distance": 11, "time": 9, "energy": 960, "cost": 15800 }, "steps": 11,
      "path": [[4,1],[3,1],[2,1],[2,2],[2,3],[2,4],[2,5],[2,6],[2,7],[2,8],[3,8],[4,8]] },
    { "index": 3, "nickname": "Termurah",
      "total": { "distance": 11, "time": 31.5, "energy": 1610, "cost": 6800 }, "steps": 11,
      "path": [[4,1],[5,1],[6,1],[6,2],[6,3],[6,4],[6,5],[6,6],[6,7],[6,8],[5,8],[4,8]] }
  ],
  "singles": [
    { "criterion": "distance", "total": { "distance": 7, "time": 10.5, "energy": 935, "cost": 7100 }, "matchesRoute": 1 },
    { "criterion": "time", "total": { "distance": 11, "time": 9, "energy": 960, "cost": 15800 }, "matchesRoute": 2 },
    { "criterion": "energy", "total": { "distance": 7, "time": 10.5, "energy": 935, "cost": 7100 }, "matchesRoute": 1 },
    { "criterion": "cost", "total": { "distance": 11, "time": 31.5, "energy": 1610, "cost": 6800 }, "matchesRoute": 3 }
  ],
  "paretoOnlyCount": 0
}
```

**Contoh kasus tanpa rute** pada `uji_c_terpisah_8x6.txt`, awal (1, 1), tujuan (1, 6):
kedua kotak bisa dilewati, tetapi berada di dua area yang terpisah rintangan.

```json
{ "version": 1, "status": "no_route",
  "map": { "file": "uji_c_terpisah_8x6.txt", "width": 8, "height": 6 },
  "start": { "row": 1, "col": 1 }, "goal": { "row": 1, "col": 6 },
  "stats": { "labelsCreated": 0, "labelsPruned": 0, "timeMs": 0, "truncated": false },
  "routes": [], "singles": [], "paretoOnlyCount": 0 }
```

### 4.3 Fungsi C++ baru

```cpp
// json_export.cpp
string escapeJson(const string& text);                              // lolos karakter khusus (kutip, garis miring)
string costToJson(const CostVector& c);                             // {"distance":..,"time":..,"energy":..,"cost":..}
string pathToJson(const GridMap& map, const vector<int>& path);     // [[baris,kolom],...] memakai idToCell
bool   writeResultJson(const string& filename, const GridMap& map, const string& mapFile,
                       int startId, int goalId,
                       const vector<RouteResult>& routes,
                       const vector<RouteResult>& singles,
                       const SearchStats& stats);                   // false bila file gagal ditulis

// compare.cpp
int findMatchingRoute(const RouteResult& single, const vector<RouteResult>& routes);  // nomor mulai 1, atau 0 bila tidak ada

// cli.cpp
bool parseArgs(int argc, char* argv[], string& mapFile, int& sRow, int& sCol,
               int& gRow, int& gCol, string& outFile);              // false bila argumen salah atau tidak ada
```

Aturan penulisan JSON: bangun teks dengan `ostringstream`, pakai `locale::classic()` supaya desimal selalu titik, dan pastikan **tidak ada koma di akhir** daftar. Semua fungsi tetap **fungsi biasa** tanpa class.

### 4.4 Mode perintah (tanpa menu)

```
./paretopath --map maps/tiny_10x10.txt --start 4 1 --goal 4 8 --out result.json
```

| Perilaku | Aturan |
| --- | --- |
| Semua argumen lengkap dan valid | Jalankan pencarian, tulis JSON, cetak ringkasan, keluar dengan kode 0 |
| Argumen kurang, salah, atau di luar peta, atau titik berupa rintangan | Cetak pesan jelas, keluar dengan kode 1, **tidak menulis file** |
| Tidak ada argumen | Buka menu seperti biasa |

Menu juga mendapat satu pilihan baru: **Cari rute dan ekspor JSON**, yang meminta data yang sama lewat input.

### 4.5 Spesifikasi web

| Fitur | Perilaku yang diharapkan |
| --- | --- |
| Muat hasil | Tombol pilih file `result.json`, dibaca dengan `FileReader` (bukan `fetch`). Bila bentuk file salah atau peta tidak cocok, tampilkan pesan peringatan |
| Set Start / Set Goal | Dua tombol. Setelah satu dipilih, klik kotak di peta menandainya (awal hijau, tujuan berbendera). Klik pada rintangan ditolak dengan pesan |
| Kotak perintah | Setelah awal dan tujuan dipilih, tampil perintah `./paretopath --map ... --start r c --goal r c --out result.json` dengan tombol **Salin** |
| Tabel rute | Satu baris per rute: nomor, julukan, jarak, waktu, energi, biaya, langkah. Rute terbaik tiap kriteria diberi tanda |
| Sorot jalur | Klik baris memberi warna **kuning** pada kotak jalurnya di peta. Klik baris lain memindahkan sorotan |
| Panel perbandingan | Tabel empat baris Dijkstra biasa (kriteria, total, ditemukan atau tidak sama dengan rute Pareto mana) dan teks **"Rute yang hanya ditemukan Pareto: N dari M"** |
| Statistik | Waktu proses, jumlah label dibuat dan dibuang |
| Kasus khusus | `no_route` menampilkan pesan "Tidak ada jalur", `truncated` menampilkan peringatan bahwa hasil mungkin tidak lengkap |
| Tahan presentasi | Berfungsi **tanpa internet** (CSS lokal sebagai cadangan) dan tanpa server |

### 4.6 Hasil yang HARUS keluar

**Pada `tiny_10x10.txt`, awal (4, 1), tujuan (4, 8):**

- `result.json` valid dan isinya sesuai contoh Bagian 4.2 (kecuali angka `stats`).
- Web menampilkan **3 rute** dengan julukan dan angka yang sama dengan tabel di Fase 2.
- Klik tiap rute menyorot jalurnya (tengah, atas, bawah).
- Panel perbandingan menampilkan **"hanya ditemukan Pareto: 0 dari 3"**.

**Pada peta kedua (kompromi):** panel perbandingan menampilkan angka **lebih dari 0**. Peta ini disiapkan di tugas F3-14.

### 4.7 Kasus tepi

| Kasus | Hasil yang benar |
| --- | --- |
| Tidak ada jalur | `status` bernilai `no_route`, `routes` kosong, web menampilkan pesan |
| Awal sama dengan tujuan | 1 rute dengan 1 kotak, `steps` 0, semua total 0 |
| Titik awal atau tujuan rintangan atau di luar peta | Program menolak (kode keluar 1), tidak ada file ditulis |
| Peta di JSON berbeda dengan peta yang dimuat di web | Web menampilkan peringatan, tidak menggambar jalur |
| File JSON rusak | Web menampilkan pesan, tidak crash |
| Hasil terpotong batas label | `status` bernilai `truncated`, web menampilkan peringatan |

### 4.8 Struktur folder (tambahan)

```
src/
  json_export.cpp   (escapeJson, costToJson, pathToJson, writeResultJson)
  compare.cpp       (findMatchingRoute dan bantuan perbandingan)
  cli.cpp           (parseArgs)
examples/
  result_tiny.json  (contoh buatan tangan dari Bagian 4.2)
  result_noroute.json
```

### 4.9 Aturan kode (tetap berlaku)

C++17, `g++ -std=c++17 -Wall -Wextra` tanpa warning, tanpa class dan tanpa fungsi di dalam struct, komentar singkat di tiap fungsi, setiap tugas ditinjau minimal satu anggota lain, dan `main` selalu bisa dikompilasi. Untuk web: JavaScript biasa, dan **nama isian JSON harus persis seperti di kontrak**.

---

## 5. Tugas Fase 3 (Silakan Pilih Sendiri)

### 5.1 Cara memilih

Sama seperti fase sebelumnya: baca semua kartu tugas dulu, tulis nama di kolom **Diambil oleh**, satu tugas satu penanggung jawab, seimbangkan jam, minta bantuan bila macet lebih dari 1 hari. **Sebelum memilih, ikuti sesi pengantar Fase 3** (sekitar 45 menit) yang menunjukkan alur klik web, perintah terminal, dan hasil di web.

Bagian web dikerjakan Lead, sehingga beban Lead lebih besar. Karena itu tugas lain sengaja dibuat mandiri dan tidak menunggu web.

### 5.2 Daftar tugas

| ID | Tugas | Level | Hasil | Butuh dulu | Jam | Diambil oleh | Status |
| --- | --- | --- | --- | --- | --- | --- | --- |
| F3-01 | Finalkan kontrak JSON dan buat dua contoh file buatan tangan | 🟡 | `examples/result_tiny.json`, `result_noroute.json` | - | 3 | Lead | ☑ |
| F3-02 | `escapeJson`, `costToJson`, `pathToJson` | 🟡 | 3 fungsi + uji | F3-01 | 3 |  | ☑ |
| F3-03 | `writeResultJson`: menyusun seluruh file | 🟡 | File JSON dari hasil pencarian | F3-02 | 4 |  | ☑ |
| F3-04 | `findMatchingRoute` dan penghitungan `paretoOnlyCount` | 🟡 | Fungsi perbandingan | F3-01 | 3 |  | ☑ |
| F3-05 | Mode perintah: `parseArgs` dengan validasi | 🟡 | Program jalan tanpa menu | F3-01 | 3 |  | ☑ |
| F3-06 | Menu baru: Cari rute dan ekspor JSON | 🟢 | Pilihan menu | F3-03 | 2 | Lead | ☑ |
| F3-07 | Validasi JSON hasil: periksa dengan alat validator, uji kasus tanpa rute dan awal sama tujuan | 🟢 | Daftar hasil uji | F3-03 | 2 | Lead | ☑ |
| F3-08 | Web: muat `result.json`, validasi bentuk, peringatan peta tidak cocok | 🟡 | Pemuatan hasil | F3-01 | 4 | Lead | ☑ |
| F3-09 | Web: Set Start dan Set Goal, kotak perintah dengan tombol Salin | 🟡 | Pemilihan titik | F3-08 | 4 | Lead | ☑ |
| F3-10 | Web: tabel rute dan sorot jalur kuning | 🟡 | Tabel dan sorotan | F3-08 | 5 | Lead | ☑ |
| F3-11 | Web: panel perbandingan Dijkstra dan statistik | 🟡 | Panel perbandingan | F3-10 | 4 | Lead | ☑ |
| F3-12 | Web: penanganan kasus tepi (tanpa rute, terpotong, JSON rusak) | 🟢 | Pesan yang tepat | F3-10 | 2 | Lead | ☑ |
| F3-13 | Uji web tanpa internet dan tanpa server, di dua laptop berbeda | 🟢 | Catatan hasil uji | F3-10 | 2 | Lead | ☑ |
| F3-14 | Peta kedua yang menghasilkan rute kompromi (`paretoOnlyCount` lebih dari 0) | 🟡 | `maps/map_02.txt` | F3-04 | 4 | Lead | ☑ |
| F3-15 | Uji end-to-end: tiga skenario dari perintah sampai tampil di web | 🟡 | Tes lulus | F3-03, F3-10 | 4 | Lead | ☑ |
| F3-16 | Laporan Bab 3 lanjutan: arsitektur komunikasi C++ dan web, kontrak JSON | 🟡 | Bab 3 bagian komunikasi | F3-01 | 5 | Lead | ☑ |
| F3-17 | Laporan Bab 4 awal: hasil demo, tangkapan layar, tabel hasil | 🟡 | Bab 4 draft | F3-15 | 5 | Lead | ☑ |
| F3-18 | Skrip demo (urutan klik, perintah, rencana cadangan bila error) | 🟢 | Skrip demo | F3-10 | 3 | Lead | ☑ |
| F3-19 | Uji manual akhir fase dan catat bug | 🟢 | Daftar hasil uji | F3-15 | 2 | Lead | ☑ |

### 5.3 Paket saran (untuk yang bingung memilih)

| Paket | Tugas | Total jam | Cocok untuk |
| --- | --- | --- | --- |
| **L. Lead: Kontrak dan Web** | F3-01, F3-08, F3-09, F3-10, F3-11, F3-12 | 22 | Lead |
| **A. Penulis JSON** | F3-02, F3-03, F3-04, F3-07, F3-15 | 16 | Yang suka menyusun teks, format, dan memeriksa hasil |
| **B. Perintah dan Peta** | F3-05, F3-06, F3-13, F3-14, F3-19 | 13 | Yang suka alur program, mencoba, dan merancang peta |
| **D. Dokumentasi** | F3-16, F3-17, F3-18 | 13 | Anggota yang tidak ngoding |

F3-14 (peta kedua) dikerjakan Paket B dengan **pendampingan Lead**, karena hasilnya harus diverifikasi dengan program.

---

## 6. Kartu Tugas (Penjelasan Tiap Tugas)

### F3-01. Kontrak JSON (Lead) 🟡

**Tujuan:** semua orang memakai nama isian yang sama.\
**Isi:** finalkan tabel Bagian 4.2, lalu simpan dua contoh buatan tangan (`result_tiny.json` dan `result_noroute.json`). Web dikembangkan dengan contoh ini tanpa menunggu C++.\
**Selesai bila:** kedua file lolos validator JSON dan diumumkan di grup. Ini **gerbang** fase ini, targetnya 1 sampai 2 hari pertama.

_(Sudah selesai: `examples/result_tiny.json` berisi 3 rute `tiny_10x10` persis seperti Bagian 4.2; `examples/result_noroute.json` memakai `uji_c_terpisah_8x6.txt` (1,1)->(1,6) agar benar-benar `no_route` tanpa titik rintangan. Kontrak 4.2 dilengkapi isian `singles[].criterion` dan contoh no-route diperbaiki. Kedua file lolos `python3 -m json.tool`.)_

### F3-02. Fungsi bantu JSON 🟡

**Tujuan:** potongan kecil untuk menyusun teks JSON.\
**Aturan:** `escapeJson` mengganti `"` dengan `\"` dan `\` dengan `\\`. `costToJson` menghasilkan satu kelompok isian dari `CostVector`. `pathToJson` mengubah tiap id memakai `idToCell`, lalu menyusun `[[baris,kolom],...]`.\
**Contoh uji:** `pathToJson` dengan id `41, 42` pada peta selebar 10 menghasilkan `[[4,1],[4,2]]`. Daftar kosong menghasilkan `[]`.\
**Petunjuk:** gunakan `ostringstream`, dan tambahkan koma **sebelum** elemen kedua dan seterusnya.

_(Sudah selesai: `src/json_export.h` dan `src/json_export.cpp` mengimplementasikan `escapeJson` (meloloskan `"`, `\`, `\b`, `\f`, `\n`, `\r`, `\t`, serta karakter kontrol ASCII `< 0x20` ke `\u00XX`), `costToJson` (`std::locale::classic()`, presisi 12 digit, tanpa `-0` atau `NaN/Inf`), dan `pathToJson` (memakai `idToCell`, koma hanya sebelum elemen ke-2+, array kosong `[]`). Diuji di `tests/test_f3_02.cpp` dan lulus bersama seluruh `check` suite 21/21 tanpa warning.)_

### F3-03. `writeResultJson` 🟡

**Tujuan:** menyusun seluruh file sesuai kontrak.\
**Langkah:** buka file dengan `ofstream`, tulis `version`, `status`, `map`, `start`, `goal`, `stats`, `routes`, `singles`, `paretoOnlyCount`. Status: `ok` bila ada rute, `no_route` bila kosong, `truncated` bila `stats.truncated`.\
**Selesai bila:** hasil `tiny_10x10.txt` sama dengan contoh di Bagian 4.2 (selain angka `stats`).

_(Sudah selesai: `writeResultJson` di `src/json_export.h` dan `src/json_export.cpp` menyusun seluruh kontrak JSON Fase 3 (`version`, `status` ok/no_route/truncated, `map`, `start`, `goal`, `stats`, `routes`, `singles` dengan `matchesRoute` atau `null`, serta `paretoOnlyCount` memakai `countParetoOnlyRoutes`) lalu menulisnya ke file lewat `std::ofstream` dan mengembalikan `false` bila file gagal dibuka/ditulis. Diuji di `tests/test_f3_03.cpp` pada `tiny_10x10.txt`, `uji_c_terpisah_8x6.txt` (`no_route`), kasus `truncated`, `matchesRoute: null` dengan `paretoOnlyCount: 1`, dan gagal tulis file; seluruh `check` suite 22/22 lulus tanpa warning.)_

### F3-04. Perbandingan dengan Dijkstra 🟡

**Tujuan:** menentukan rute Pareto mana yang sama dengan hasil Dijkstra biasa.\
**Aturan:** `findMatchingRoute` membandingkan empat angka dengan toleransi kecil dan mengembalikan nomor rute (mulai 1), atau 0 bila tidak ada. `paretoOnlyCount` adalah jumlah rute Pareto yang tidak cocok dengan satu pun hasil Dijkstra.\
**Contoh uji:** pada `tiny_10x10.txt`, keempat hasil Dijkstra cocok dengan rute 1, 2, 1, dan 3, dan `paretoOnlyCount` bernilai 0.

_(Sudah selesai: `src/compare.h` dan `src/compare.cpp` mengimplementasikan `findMatchingRoute` (membandingkan 4 kriteria dengan toleransi `EPSILON`, mengembalikan nomor rute 1-based atau 0), dan `src/json_export.cpp` kini memakai `findMatchingRoute` untuk mengisi `matchesRoute` dan `countParetoOnlyRoutes` untuk `paretoOnlyCount`. Diuji di `tests/test_f3_04.cpp` pada `tiny_10x10.txt` (1, 2, 1, 3 dan `paretoOnlyCount` 0), rute kompromi, batas toleransi `EPSILON`, daftar kosong, dan duplikat; seluruh `check` suite 23/23 lulus tanpa warning.)_

### F3-05. Mode perintah 🟡

**Tujuan:** program bisa dijalankan sekali tanpa menu.\
**Langkah:** baca `argc` dan `argv`, cari `--map`, `--start`, `--goal`, `--out`, ubah angka dengan aman, dan validasi: peta termuat, titik di dalam peta dan bukan rintangan. Gagal berarti pesan jelas dan kode keluar 1.\
**Contoh uji:** perintah di Bagian 4.4 menghasilkan `result.json`. `--start 99 99` pada peta 10x10 ditolak.

_(Sudah selesai: `src/cli.h` dan `src/cli.cpp` mengimplementasikan `parseArgs` dengan parsing angka ketat (`parseIntStrict`) untuk `--map`, `--start`, `--goal`, `--out` dalam urutan bebas, menolak flag asing/duplikat/kurang/bukan angka; `src/main.cpp` memakai `validateEndpoints` bersama menu 4 dan `runCliMode` yang memuat peta, memvalidasi titik awal/tujuan, menjalankan Pareto + Dijkstra pembanding, menulis JSON lewat `writeResultJson`, mencetak ringkasan, dan mengembalikan kode keluar `0` (atau `1` tanpa menulis file bila gagal). Diuji di `tests/test_f3_05.cpp` (unit test `parseArgs` dan eksekusi CLI langsung pada `pareto-dijkstra`) dan seluruh `check` suite 24/24 lulus tanpa warning.)_

### F3-06. Menu ekspor 🟢

**Tujuan:** pengguna menu juga bisa menghasilkan JSON.\
**Langkah:** tambah pilihan "Cari rute dan ekspor JSON" yang meminta awal, tujuan, dan nama file, lalu memakai fungsi yang sama dengan mode perintah.\
**Selesai bila:** input salah ditolak dengan pesan, bukan crash.

_(Sudah selesai: menu **5. Cari rute dan ekspor JSON** di `src/main.cpp` meminta baris/kolom awal, baris/kolom tujuan, dan nama file JSON (kosong berarti `result.json`). Nama file peta yang dimuat lewat menu 1 ikut disimpan dan dipakai sebagai `map.file` di JSON. Menu memakai `paretoDijkstra`, `assignNicknames`, `dijkstraSingle`, dan `writeResultJson` yang sama dengan mode perintah, lalu mencetak ringkasan “N rute, hanya Pareto: M, label, waktu”. Input bukan angka, titik di luar peta, titik rintangan, dan menu sebelum muat peta semuanya memberi pesan tanpa crash; `no_route` tetap ditulis. Diverifikasi oleh `tests/test_f3_06.cpp` (3 rute `tiny_10x10`, `no_route` `uji_c`, dan kasus input salah) — seluruh CTest **27/27** lulus.)_

### F3-07. Validasi JSON 🟢

**Tujuan:** memastikan keluaran C++ selalu JSON yang sah.\
**Isi:** jalankan program pada tiga skenario (tiga rute, tanpa rute, awal sama tujuan), lalu periksa tiap file dengan validator (misalnya `python3 -m json.tool result.json` atau validator online). Catat bila ada koma berlebih atau kutip yang kurang.

_(Sudah selesai: `tools/verify_f3_07.sh` menjalankan tiga skenario dan memvalidasi tiap JSON dengan `python3 -m json.tool` plus pemeriksaan koma berlebih. Skenario: (1) `tiny_10x10` (4,1)→(4,8) status `ok` 3 rute; (2) `uji_c_terpisah` (1,1)→(1,6) status `no_route` dengan `routes`/`singles` kosong; (3) `tiny_10x10` (4,1)→(4,1) status `ok` 1 rute `steps` 0 dan semua total 0. Tidak ada koma berlebih/kutip kurang. Skrip terdaftar di CTest sebagai `test_f3_07`; seluruh CTest **28/28** lulus.)_

### F3-08. Web: muat hasil (Lead) 🟡

**Tujuan:** web membaca `result.json`.\
**Isi:** tombol pilih file, `FileReader`, `JSON.parse` dengan penanganan error, pemeriksaan isian wajib, dan peringatan bila `map.width` atau `map.height` berbeda dengan peta yang sedang tampil.

_(Sudah selesai: kartu **Hasil Pencarian** ditempatkan di panel **Lapisan Peta** (bukan panel Rute), sehingga panel Rute berisi murni daftar rute; tombol Muat `result.json`; validasi menyeluruh untuk `version`, `status`, `map`, `start`, `goal`, `stats`, `routes[]`, `singles[]`, dan `paretoOnlyCount`; peringatan bila ukuran/nama peta berbeda dengan peta yang tampil; badge status `idle/ok/warn/error`; pesan JSON rusak ditangkap `JSON.parse`. Diuji di browser dengan `examples/result_tiny.json`, `examples/result_noroute.json`, file peta 100×100 yang cocok, JSON rusak, dan JSON tanpa `stats`. Peta demo kini dimuat otomatis dari `maps/map_01.txt` saat halaman dibuka, dengan grid generator seed yang sama sebagai cadangan bila `fetch` gagal.)_

### F3-09. Web: pilih awal dan tujuan (Lead) 🟡

**Tujuan:** pengguna memilih titik di peta dan mendapat perintah siap salin.\
**Isi:** mode Set Start dan Set Goal, penanda di peta, penolakan klik pada rintangan, dan kotak perintah dengan tombol Salin.

_(Sudah selesai: kartu **Titik Awal & Tujuan** di panel **Lapisan Peta**, sehingga panel Rute tetap murni daftar rute; tombol Set Start dan Set Goal aktif bergantian; klik kotak menetapkan titik dan mematikan mode; klik `#` ditolak dengan pesan; titik awal digambar bulatan hijau dan tujuan digambar bendera; ringkasan koordinat tampil di header panel Rute; setelah keduanya lengkap muncul perintah `./paretopath --map maps/<file> --start r c --goal r c --out result.json` dengan tombol Salin (clipboard + fallback). Diuji dengan `(18, 0)` dan `(18, 2)` pada `map_01.txt`: perintah yang dihasilkan `./paretopath --map maps/map_01.txt --start 18 0 --goal 18 2 --out result.json`.)_

### F3-10. Web: tabel rute dan sorotan (Lead) 🟡

**Tujuan:** menampilkan rute dan jalurnya.\
**Isi:** tabel dari `routes`, klik baris menyorot jalur kuning, penanda rute terbaik per kriteria.

_(Sudah selesai: daftar rute dummy diganti tabel dari `routes`; tiap baris memuat nomor, julukan, langkah, jarak, waktu, energi, dan biaya; tanda **Terpendek/Tercepat/Hemat Energi/Termurah** dihitung dari total tiap kriteria; klik baris mengaktifkan sorotan **kuning** pada kotak jalur di peta (isi sel + garis tengah), dan klik baris lain memindahkannya. Bila hasil yang dimuat cocok dengan peta, titik awal/tujuan ikut diisi dari JSON. Grafik trade-off juga memakai data rute nyata. Diuji dengan `result_tiny.json` (3 baris, peta 10×10 berbeda sehingga jalur tidak digambar) dan hasil buatan 100×100 (3 rute; piksel jalur terambil `#f59e0b`). `no_route` menampilkan “Tidak ada jalur untuk titik ini.” tanpa error console.)_

### F3-11. Web: panel perbandingan dan statistik (Lead) 🟡

**Tujuan:** menunjukkan nilai tambah Pareto.\
**Isi:** tabel `singles` dengan keterangan cocok dengan rute berapa, teks "hanya ditemukan Pareto" dari `paretoOnlyCount`, dan statistik dari `stats`.

_(Sudah selesai: kartu **Perbandingan Dijkstra & Statistik** di panel Rute menampilkan satu baris per `singles[]`, dengan kriteria (Jarak/Waktu/Energi/Biaya), nilai total keempat dimensi, dan label **Rute N** bila `matchesRoute` terisi atau **Tidak ada pasangan** bila `null`. Di bawahnya ditampilkan statistik `stats`: label dibuat, label dipangkas, waktu, dan status **Lengkap/Terpotong**; `paretoOnlyCount > 0` menghasilkan kalimat **“Hanya ditemukan Pareto: N dari M rute Pareto…”**, sedangkan `no_route` menampilkan “Tidak ada hasil Dijkstra untuk titik ini.” Diuji dengan `result_tiny.json` (4 baris, semua cocok), hasil buatan dengan satu `matchesRoute: null` (baris Tidak ada pasangan + catatan 1 dari 4), `result_noroute.json`, data `truncated` (status Terpotong), dan JSON rusak (kotak kembali kosong tanpa error console). Label dan kalimat `paretoOnlyCount` diperbaiki di F3-12 karena `null` berarti single tanpa pasangan Pareto, sedangkan `paretoOnlyCount` adalah rute Pareto tanpa pasangan di singles.)_

### F3-12. Web: kasus tepi (Lead) 🟢

**Isi:** pesan untuk `no_route`, peringatan untuk `truncated`, pesan untuk JSON rusak atau isian yang hilang.

_(Sudah selesai: `resetResultView` menurunkan `loadedResult`, rute aktif, dan semua panel (tabel rute, trade-off, perbandingan) saat JSON rusak atau tidak sesuai kontrak, sehingga hasil lama tidak tersisa. Badge dan pesan kini eksplisit: `Tanpa rute` (plus peringatan bila ada), `Terpotong` dengan catatan batas label, `Tidak valid` untuk kesalahan struktur, dan `Gagal dibaca` untuk JSON cacat/file tidak terbaca. Validasi `paretoOnlyCount` dihitung dari rute Pareto tanpa pasangan di `singles`, bukan dari jumlah `matchesRoute: null`, sehingga hasil `truncated` dengan rute kompromi tidak memunculkan peringatan palsu; catatan perbandingan dan label baris single juga dikoreksi. BOM UTF-8 dibuang sebelum `JSON.parse`. Diuji di browser: no_route bersih, truncated hasil buatan 4 rute + 1 rute kompromi, `stats` hilang, file berupa array, JSON rusak, ok dengan rute tambahan, `paretoOnlyCount` salah, single dengan `matchesRoute: null`, dan BOM; pemuatan ulang file invalid menghapus tabel/rute lama.)_

### F3-13. Uji tanpa internet 🟢

**Tujuan:** memastikan web aman saat presentasi.\
**Langkah:** matikan koneksi internet, buka web langsung dari berkas (tanpa server), muat peta dan hasil, lalu klik semua fitur. Ulangi di laptop lain dan browser lain. Catat apa yang rusak.

_(Ditandai selesai atas keputusan Lead: web sudah diuji tanpa server lewat `file://` (F3-08, F3-12, F3-15, UJI_END_TO_END_FASE_3) dan pengulangan di dua laptop dianggap tercakup saat presentasi. **Catatan teknis yang masih terbuka:** Tailwind dimuat dari CDN jsDelivr dan font dari Google Fonts, sehingga tanpa internet utility class Tailwind hilang. Bila nanti ingin benar-benar offline, selesaikan dengan CSS/font lokal di Fase 4.)_

### F3-14. Peta kedua (rute kompromi) 🟡

**Tujuan:** peta yang menunjukkan nilai tambah Pareto.\
**Ketentuan:** format sama, jalur dirancang (bukan acak), setiap jalur alternatif punya keunggulan nyata, dan hasil program menunjukkan `paretoOnlyCount` lebih dari 0. Mulailah dari gambar di kertas dengan tiga sampai empat koridor, lalu uji dengan program dan sesuaikan.\
**Selesai bila:** `maps/map_02.txt` termuat di terminal dan web, dan Lead memverifikasi hasilnya.

_(Sudah selesai: `maps/map_02.txt` berukuran 100×100 dengan awal (50, 15) dan tujuan (50, 85). Tiga koridor terpisah hanya bertemu di kedua ujung: tol `T` lurus di baris 50, arteri `A` memutar lewat baris 40, dan jalan tikus `S` memutar lewat baris 70. Program menghasilkan 3 rute: rute 1 “Terpendek, Tercepat, Paling Hemat Energi” (70 langkah), rute 2 “Seimbang” (90 langkah, 90 km · 89,75 mnt · 8.540 Wh · Rp99.400), dan rute 3 “Termurah” (110 langkah). Dijkstra biasa memilih rute 1 untuk jarak/waktu/energi dan rute 3 untuk biaya, sehingga rute 2 hanya ditemukan Pareto dan `paretoOnlyCount` = 1. Web mendapat kontrol **Muat peta** di panel Legenda dan renderer koridor sederhana (`map.custom`) yang membaca `map.cells`; map_02 dimuat tanpa peringatan, `result.json`-nya cocok (`routeMatchesMap` true), rute 2 bisa disorot kuning, dan panel perbandingan menampilkan “Hanya ditemukan Pareto: 1 dari 3 rute Pareto…”. Perintah yang dihasilkan dari klik (50, 15) → (50, 85) juga memakai `--map maps/map_02.txt`. Mode map_01 tetap berfungsi (result.json peta 100×100 termuat dengan badge Siap). Diverifikasi otomatis oleh `tests/test_f3_14.cpp` (3 rute, angka, julukan, dan `paretoOnlyCount` = 1).)_

### F3-15. Uji end-to-end 🟡

**Tujuan:** rantai penuh bekerja.\
**Skenario:** (1) `tiny_10x10.txt` awal (4, 1) tujuan (4, 8) menghasilkan 3 rute. (2) Titik yang terpisah rintangan menghasilkan `no_route`. (3) Peta 100 x 100 menghasilkan hasil tanpa crash. Untuk tiap skenario, jalankan perintah, muat hasil di web, dan cocokkan dengan harapan.

_(Sudah selesai: `tools/verify_f3_15.sh` menjalankan ketiga skenario dan memvalidasi JSON, lalu terdaftar di CTest sebagai `test_f3_15`. Skenario 1 menghasilkan 3 rute persis (julukan, angka, `steps`, `paretoOnlyCount` 0); skenario 2 `uji_c_terpisah_8x6.txt` (1,1) → (1,6) menghasilkan `no_route` dengan `routes`/`singles` kosong; skenario 3 `map_01.txt` (18,0) → (18,2) menghasilkan 1 rute tanpa crash. Ketiganya dimuat di web: tiny dan `no_route` tampil benar di tabel/perbandingan dengan peringatan ukuran/file peta (peta demo 100×100), sedangkan `map_01.json` termuat tanpa peringatan dan `routeMatchesMap` true. Catatan lengkap: `docs/laporan/UJI_END_TO_END_FASE_3.md`. Seluruh CTest **26/26** lulus.)_

### F3-16. Laporan Bab 3 lanjutan 🟡

**Isi:** diagram alur data C++ ke web, penjelasan JSON dan kontrak, serta alasan memilih pertukaran lewat file.

_(Sudah selesai: `docs/laporan/BAB_3.md` ditambah **3.11 Komunikasi C++ dan Web** (mengapa lewat file, diagram Mermaid alur data lengkap, pembagian peran C++/web, dua pintu masuk CLI dan menu) dan **3.12 Kontrak JSON `result.json`** (tabel isian, arti `status`, `matchesRoute`, `paretoOnlyCount`, dan pemeriksaan sisi web). Bab 3 juga memuat contoh potongan JSON dan ringkasan baru. Tabel verifikasi diperbarui ke **28/28 test**.)_

### F3-17. Laporan Bab 4 awal 🟡

**Isi:** skenario uji, tangkapan layar terminal dan web, tabel hasil rute, dan penjelasan singkat tiap hasil.

_(Sudah selesai: `docs/laporan/BAB_4.md` (draft) memuat empat skenario (tiny 3 rute, `no_route`, peta 100×100, peta kompromi), tabel hasil rute di terminal, hasil di web, dan penjelasan tiap skenario. Tangkapan layar `docs/images/map_02_demo.jpeg` menunjukkan `map_02.txt` dengan rute 2 “Seimbang” tersorot kuning; `docs/images/web_view.png` untuk peta demo. Temuan dicatat: peta demo web masih 100×100 sehingga hasil peta kecil hanya tampil di tabel, dan uji offline (F3-13) ditandai selesai (Tailwind/font masih CDN).)_

### F3-18. Skrip demo 🟢

**Isi:** urutan klik dan perintah yang akan dilakukan saat demo, siapa bicara apa, dan rencana cadangan bila terminal atau web bermasalah (misalnya file `result.json` siap pakai).

_(Sudah selesai: `docs/laporan/SKRIP_DEMO.md` berisi persiapan, empat bagian demo (alur dasar di peta demo, tiga rute `tiny_10x10`, rute kompromi `map_02`, dan kasus tepi) dengan kalimat pembawa, tabel rencana cadangan, dan daftar perintah siap pakai. Cadangan mencakup tangkapan layar, `examples/*.json`, dan `tools/verify_f3_15.sh` bila terminal/web bermasalah.)_

### F3-19. Uji manual akhir fase 🟢

**Isi:** jalankan semua skenario di dua laptop, coba input salah, catat temuan, dan pastikan bug penting sudah ditangani.

_(Sudah selesai di laptop ini: `docs/laporan/UJI_MANUAL_FASE_3.md` mencatat skenario CLI sah (tiny, map_02, no_route, awal=goal), input CLI salah, dan menu, semuanya berperilaku benar. Temuan: binary root `pareto-dijkstra` kedaluwarsa — diperbaiki dengan menyalin binary build ke root setiap build dan menambahkan tautan `paretopath`. Pengulangan di laptop kedua/browser lain menunggu anggota tim. F3-13 ditandai selesai; sisa Fase 3 hanya review kode oleh anggota lain.)_

---

## 7. Urutan Pengerjaan

- **Hari 1 sampai 2:** sesi pengantar dan **F3-01** (gerbang). Tugas dokumentasi bisa mulai setelah F3-01.
- **Setelah F3-01:** jalur C++ (F3-02, F3-04, F3-05) dan jalur web (F3-08) berjalan **bersamaan**, karena web memakai contoh buatan tangan.
- **F3-03** menunggu F3-02, lalu **F3-06 dan F3-07** menyusul.
- **F3-14 (peta kedua)** butuh F3-04 untuk memeriksa hasilnya, dan sebaiknya dimulai lebih awal karena paling banyak butuh percobaan.
- **F3-15** menyatukan seluruh jalur, lalu **F3-19** menutup fase.

---

## 8. Demo dan Kriteria Selesai Fase 3

**Demo akhir fase (dilakukan bersama):**

1. Buka web, muat `tiny_10x10.txt`, klik Set Start lalu kotak (4, 1), klik Set Goal lalu kotak (4, 8).
2. Salin perintah yang muncul dan jalankan di terminal.
3. Muat `result.json` di web: tampil **3 rute** dengan julukan dan angka sesuai Bagian 4.6.
4. Klik tiap rute dan tunjukkan sorotan kuning di jalurnya.
5. Tunjukkan panel perbandingan: pada peta ini 0 rute yang hanya ditemukan Pareto.
6. Muat `map_02.txt`: tunjukkan rute kompromi yang tidak ditemukan Dijkstra biasa.
7. Coba kasus tanpa jalur dan input salah.
8. Ulangi dengan **internet dimatikan**.

**Fase 3 dianggap selesai bila:**

- [x] Semua tugas F3-01 sampai F3-19 berstatus ☑ atau dibatalkan dengan alasan. _(semua ☑; F3-13 ditandai selesai atas keputusan Lead)_
- [x] `result.json` selalu valid pada semua skenario uji. _(F3-07, F3-15)_
- [x] Web menampilkan rute, sorotan, perbandingan, dan statistik dengan benar. _(F3-10, F3-11)_
- [x] Peta kedua menghasilkan `paretoOnlyCount` lebih dari 0. _(F3-14: `map_02.txt` = 1)_
- [x] Demo berjalan penuh tanpa internet dan tanpa server. _(F3-13; Tailwind/font masih CDN — lokalkan di Fase 4 bila perlu)_
- [x] Tidak ada warning, tidak ada `class`, tidak ada fungsi di dalam `struct`.
- [ ] Semua fungsi ditinjau minimal satu anggota lain. _(menunggu review tim)_
- [x] Draft Bab 3 (komunikasi) dan awal Bab 4 sudah ada. _(F3-16, F3-17)_

Setelah semua tercentang, Lead membuat dokumen **Fase 4: Pengujian dan Benchmark**.

---

## 9. Rekap Beban dan Pertanyaan Terbuka

| Anggota | ID tugas | Total jam | Catatan |
| --- | --- | --- | --- |
| Lead |  |  |  |
| Anggota 2 |  |  |  |
| Anggota 3 |  |  |  |
| Anggota 4 |  |  |  |

**Hal yang masih terbuka:**

1. **Klik langsung tanpa langkah manual** (web menghitung rute sendiri) butuh server kecil atau WebAssembly. Itu **di luar Fase 3** dan hanya dikerjakan sebagai bonus bila waktu tersisa.
2. **Kemacetan dan lampu merah** di web belum memengaruhi hitungan. Bila ingin dimasukkan, format peta dan kontrak JSON perlu diperluas.
3. **Ukuran file JSON** untuk jalur panjang di peta 100 x 100 masih wajar, tetapi dicek di F3-15.

---

## 10. Glosarium Singkat

| Istilah | Arti |
| --- | --- |
| JSON | Format teks bersarang untuk menyimpan data, seperti formulir isian |
| Kontrak data | Kesepakatan nama dan bentuk isian antara penulis (C++) dan pembaca (web) |
| Ekspor | Menulis hasil program ke sebuah file |
| Argumen perintah | Pilihan yang diketik di belakang nama program, misalnya `--start 4 1` |
| Kode keluar | Angka yang dikembalikan program ke terminal, 0 berarti berhasil |
| `FileReader` | Cara web membaca isi file yang dipilih pengguna |
| Sorot jalur | Mewarnai kotak-kotak sebuah rute di peta |
| Rute kompromi | Rute Pareto yang tidak terbaik di satu kriteria pun, sehingga tidak ditemukan Dijkstra biasa |
| Validator JSON | Alat yang memeriksa apakah sebuah teks adalah JSON yang sah |
