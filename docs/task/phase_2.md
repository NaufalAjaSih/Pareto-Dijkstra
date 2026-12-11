# Fase 2: Mesin Rute

## Dokumen Panduan Tim - Pareto Dijkstra Multi-Criteria Routing

**Untuk siapa:** seluruh anggota tim.\
**Isi dokumen:** (1) apa yang dibangun di fase ini dan kenapa, (2) bekal konsep algoritma dengan bahasa sederhana, (3) spesifikasi yang harus diikuti, termasuk hasil yang harus keluar, (4) daftar tugas yang bisa dipilih sendiri, lengkap dengan kartu penjelasan tiap tugas.\
**Cara membaca:** baca bagian 1 sampai 4 dulu, **baru pilih tugas di bagian 5**. Dokumen _Panduan Awal untuk Pemula_ adalah bacaan pendamping.

---

## 1. Gambaran Besar Fase 2

Fase 1 menyiapkan "lantai": peta, tipe data, dan tampilan peta. **Fase 2 membangun otaknya**, yaitu bagian program yang benar-benar mencari rute.

Di akhir fase ini, program bisa:

1. Menerima peta, titik awal, dan titik tujuan.
2. Mengubah peta menjadi graf.
3. Mencari **beberapa rute Pareto-optimal** dengan algoritma Pareto Dijkstra.
4. Mencari rute pembanding dengan Dijkstra biasa (satu rute per kriteria).
5. Menampilkan semua rute beserta total jarak, waktu, energi, dan biaya **di terminal**.

Tampilan rute di web dan ekspor JSON dikerjakan di **Fase 3**.

### Prasyarat (cek dulu sebelum mulai)

- [x] Semua tugas Fase 1 selesai atau sengaja dibatalkan.
- [x] `loadMap`, `printMap`, `cellToId`, `idToCell`, `isWalkable`, dan `getStepCost` berjalan.
- [x] Peta uji `tiny_10x10.txt` bisa dimuat dan tampil benar.
- [x] Semua anggota sudah membaca Panduan Awal dan paham ide dominasi.

---

## 2. Peta Jalan Fase

| Fase  | Nama                         | Isi singkat                                                    | Hasil akhir                            | Status           |
| ----- | ---------------------------- | -------------------------------------------------------------- | -------------------------------------- | ---------------- |
| 1     | Fondasi dan Peta             | Tipe data, format peta, membaca dan menampilkan peta           | Peta tampil di terminal dan web        | Hampir selesai   |
| **2** | **Mesin Rute** (dokumen ini) | Graf dari peta, dominasi, Dijkstra pembanding, Pareto Dijkstra | Rute Pareto-optimal muncul di terminal | Sedang disiapkan |
| 3     | Hasil dan Tampilan           | Ekspor JSON, sorot rute di web, perbandingan di web            | Demo lengkap berjalan                  | Belum            |
| 4     | Pengujian dan Benchmark      | Brute force pada peta kecil, ukur waktu, uji manual            | Bukti algoritma benar dan cepat        | Belum            |
| 5     | Laporan dan Presentasi       | Menyempurnakan laporan, slide, latihan demo                    | Siap dipresentasikan                   | Belum            |

---

## 3. Bekal Konsep untuk Fase 2

Kalimat inti yang harus diingat semua orang:

> **Dijkstra biasa mencari satu jalan terbaik. Pareto Dijkstra mencari semua jalan yang masih layak dipilih.**

### 3.1 Peta menjadi graf

Setiap **kotak yang bisa dilewati** menjadi satu **simpul** (titik). Setiap pasangan kotak yang **bersebelahan** (atas, bawah, kiri, kanan) dihubungkan oleh satu **edge** (garis). Rintangan tidak punya simpul, jadi tidak bisa dilewati. Nomor simpul sama dengan id kotak: `baris * lebar + kolom`.

### 3.2 Harga langkah dijumlahkan, bukan dikali

Setiap edge membawa **empat angka**: harga masuk ke kotak tujuannya (jarak, waktu, energi, biaya). Total sebuah rute didapat dengan **menjumlahkan** harga semua kotak yang dimasuki. Titik awal tidak dihitung, titik tujuan dihitung.

Contoh: rute lewat 10 kotak tol dan 1 kotak jalan biasa memiliki biaya `10 × 1.500 + 800 = Rp15.800`. (Perkalian itu hanya jalan pintas manusia. Program menambah satu per satu.)

### 3.3 Dominasi: kapan sebuah rute dibuang

> **A mendominasi B** bila A **tidak lebih buruk** dari B di **semua** kriteria dan **lebih baik** di **minimal satu** kriteria. Rute yang didominasi dibuang.

| Kasus (jarak, waktu, energi, biaya) | Hasil                                                                                         |
| ----------------------------------- | --------------------------------------------------------------------------------------------- |
| A = (1,1,1,1) dan B = (2,2,2,2)     | A mendominasi B, B dibuang                                                                    |
| A = (1,5,1,1) dan B = (2,2,2,2)     | Tidak saling mendominasi (A lebih cepat tidak, tetapi B lebih cepat), **dua-duanya disimpan** |
| A = (3,3,3,3) dan B = (3,3,3,3)     | Sama persis, tidak ada yang lebih baik, simpan **satu** saja                                  |

### 3.4 Label: catatan di setiap kotak

Sebuah kotak boleh menyimpan **banyak catatan**. Satu catatan disebut **label**, isinya: total empat angka untuk sampai ke kotak itu lewat satu cara, dan penunjuk ke label sebelumnya (supaya jalur bisa dirunut mundur).

### 3.5 Antrean prioritas: selalu kerjakan yang terkecil dulu

Label yang menunggu diproses diurutkan dari yang **terkecil**: bandingkan jarak dulu, kalau sama lihat waktu, lalu energi, lalu biaya. Tujuannya agar label yang sudah diproses tidak akan pernah dikalahkan oleh label yang datang belakangan, sehingga hasilnya benar. Analogi: antrean rumah sakit, yang paling gawat dilayani duluan.

### 3.6 Cara kerja Pareto Dijkstra

1. Mulai di titik awal dengan label `(0, 0, 0, 0)`.
2. Ambil label **terkecil** dari antrean.
3. Lihat **empat tetangga**. Lewati rintangan dan yang di luar peta.
4. Untuk tiap tetangga buat label baru: **total sekarang + harga kotak tetangga**.
5. **Periksa dominasi** terhadap label yang sudah ada di kotak itu:
   - kalah atau sama, **buang label baru**;
   - label lama yang kalah dari label baru, **buang label lama**;
   - sama-sama punya kelebihan, **simpan dua-duanya** dan masukkan label baru ke antrean.
6. Ulangi dari langkah 2 sampai antrean kosong. Label yang bertahan di titik tujuan adalah **rute Pareto-optimal**.

### 3.7 Dua kesalahpahaman yang sering muncul

- **"Berhenti saat pertama sampai tujuan."** Salah. Rute pertama yang sampai belum tentu yang tercepat atau termurah. Program harus terus berjalan sampai antrean kosong.
- **"Cari semua rute dulu, baru saring."** Salah. Penyaringan terjadi **sambil menjelajah**. Cara "cari semua dulu" disebut brute force dan jumlahnya meledak di peta besar. Brute force hanya dipakai di Fase 4 untuk **menguji** hasil di peta kecil.

### 3.8 Kenapa membuang di tengah jalan itu aman

Sisa perjalanan dari sebuah kotak sama untuk semua label di kotak itu, dan setiap langkah hanya **menambah** angka, tidak pernah mengurangi. Jadi label yang sudah kalah di sebuah kotak akan tetap kalah sampai tujuan. Karena itu **semua harga langkah harus tidak negatif**.

---

## 4. Spesifikasi Fase 2

### 4.1 Tabel harga langkah (final, menggantikan tabel di dokumen Fase 1)

Peta kini memakai **7 jenis kotak**, sama dengan legenda di web.

| Huruf | Jenis         | Jarak               | Waktu    | Energi | Biaya   |
| ----- | ------------- | ------------------- | -------- | ------ | ------- |
| `#`   | Rintangan     | tidak bisa dilewati |          |        |         |
| `.`   | Jalan biasa   | 1 km                | 1,5 mnt  | 110 Wh | Rp800   |
| `T`   | Jalan tol     | 1 km                | 0,75 mnt | 85 Wh  | Rp1.500 |
| `A`   | Jalan arteri  | 1 km                | 1 mnt    | 95 Wh  | Rp1.100 |
| `K`   | Jalan kampung | 1 km                | 2,4 mnt  | 130 Wh | Rp700   |
| `S`   | Jalan tikus   | 1 km                | 3 mnt    | 150 Wh | Rp600   |
| `U`   | Tanjakan      | 1 km                | 2 mnt    | 180 Wh | Rp1.000 |

Bobot sebuah edge = harga jenis kotak **yang dimasuki** (kotak tujuan edge). Bergerak 4 arah saja. Semua bobot **tidak negatif**.

### 4.2 Struktur data tambahan di `types.h`

```cpp
const int    NUM_CRITERIA = 4;        // 0 jarak, 1 waktu, 2 energi, 3 biaya
const double EPSILON      = 1e-9;     // toleransi perbandingan angka desimal
const long long MAX_LABELS = 4000000; // pengaman memori

struct Edge {
    int to;                // id kotak tujuan
    CostVector weight;     // harga masuk ke kotak tujuan
};

struct Graph {
    int numNodes;                      // = lebar * tinggi
    vector<vector<Edge>> adjList;      // adjList[id] = daftar tetangga
};

struct Label {
    int nodeId;            // kotak pemilik label
    CostVector totalCost;  // total empat angka sampai kotak ini
    int parentLabel;       // indeks label sebelumnya di daftar label, -1 untuk titik awal
    bool alive;            // false bila sudah dibuang karena kalah
};

struct RouteResult {
    vector<int> path;      // urutan id kotak dari awal sampai tujuan
    CostVector totalCost;
    string nickname;       // contoh: Tercepat, Termurah
};

struct SearchStats {
    long long labelsCreated;
    long long labelsPruned;
    double timeMs;
    bool truncated;        // true bila berhenti karena melewati MAX_LABELS
};
```

Semua `Label` disimpan dalam **satu daftar besar** (`vector<Label> pool`). `parentLabel` adalah indeks di daftar itu, bukan indeks per kotak.

### 4.3 Fungsi yang harus ada

```cpp
// cost.cpp
CostVector zeroCost();
CostVector addCost(const CostVector& a, const CostVector& b);
double     getValue(const CostVector& c, int criterion);   // 0..3
bool       dominates(const CostVector& a, const CostVector& b);
bool       weaklyDominates(const CostVector& a, const CostVector& b);  // a tidak lebih buruk di semua kriteria

// graph.cpp
void buildGraph(const GridMap& map, Graph& graph);

// dijkstra.cpp
RouteResult dijkstraSingle(const Graph& g, int startId, int goalId, int criterion);

// pareto.cpp
vector<RouteResult> paretoDijkstra(const Graph& g, int startId, int goalId, SearchStats& stats);
RouteResult buildRoute(const vector<Label>& pool, int labelIndex);
void assignNicknames(vector<RouteResult>& routes);
int  countParetoOnlyRoutes(const vector<RouteResult>& pareto, const vector<RouteResult>& singles);

// display.cpp
void printRoutes(const GridMap& map, const vector<RouteResult>& routes);
```

Semua adalah **fungsi biasa**. Jalur kosong (`path` kosong) berarti tidak ada rute.

### 4.4 Antrean prioritas tanpa class

Aturan proyek melarang `class` dan fungsi di dalam `struct`, sedangkan antrean prioritas dengan urutan sendiri biasanya butuh _functor_. Cara yang kita pakai: simpan **kunci urutan sebagai `array<double,4>`**, karena `array` otomatis dibandingkan secara leksikografis oleh C++.

```cpp
#include <array>
#include <queue>
#include <functional>

using QueueItem = pair<array<double,4>, int>;   // (kunci urutan, indeks label)
priority_queue<QueueItem, vector<QueueItem>, greater<QueueItem>> pq;   // terkecil keluar duluan
```

Buat satu fungsi bantu `array<double,4> toArray(const CostVector& c)` untuk mengubah `CostVector` menjadi kunci.

### 4.5 Pseudocode Pareto Dijkstra

```
paretoDijkstra(graph, start, goal):
  pool = daftar label kosong
  labelsAt[node] = daftar indeks label milik tiap kotak
  pq = antrean prioritas (terkecil dulu)
  coba-sisipkan(start, biaya nol, induk -1)

  selama pq tidak kosong dan label belum melewati MAX_LABELS:
      ambil label L dari pq
      jika L sudah tidak hidup: lanjut
      jika L ada di goal: lanjut      // tidak perlu diperluas dari tujuan
      untuk setiap edge (L.node -> v, bobot w):
          coba-sisipkan(v, L.total + w, indeks L)

  kumpulkan semua label hidup di goal -> bangun rute -> urutkan

coba-sisipkan(v, c, induk):
  jika ada label hidup di v yang tidak lebih buruk dari c: tolak
  jika v bukan goal dan ada label hidup di goal yang tidak lebih buruk dari c: tolak
  tandai mati semua label di v yang didominasi c
  buat label baru (v, c, induk), masukkan ke pool, labelsAt[v], dan pq
```

Penjelasan dua penolakan: yang pertama membuang label yang kalah atau sama dengan label yang sudah ada di kotak itu. Yang kedua membuang label yang sudah kalah dari rute yang sudah sampai tujuan, karena memperluasnya hanya akan menambah biaya (pruning).

### 4.6 Hasil yang HARUS keluar pada `tiny_10x10.txt`

Titik awal baris 4 kolom 1 (id 41), tujuan baris 4 kolom 8 (id 48). Urutan rute dari yang terkecil (jarak, lalu waktu, dan seterusnya):

| Rute | Julukan                        | Lewat                            | Jarak | Waktu    | Energi   | Biaya    |
| ---- | ------------------------------ | -------------------------------- | ----- | -------- | -------- | -------- |
| 1    | Terpendek, Paling Hemat Energi | Jalur tengah (arteri + tanjakan) | 7 km  | 10,5 mnt | 935 Wh   | Rp7.100  |
| 2    | Tercepat                       | Jalur atas (tol)                 | 11 km | 9,0 mnt  | 960 Wh   | Rp15.800 |
| 3    | Termurah                       | Jalur bawah (jalan tikus)        | 11 km | 31,5 mnt | 1.610 Wh | Rp6.800  |

- **Tepat 3 rute.** Rute lewat jalan tikus lalu memutar lewat jalan kampung (15 km, 37,5 mnt, 2.010 Wh, Rp10.200) **tidak boleh muncul**, karena didominasi rute 3.
- Hasil `dijkstraSingle` pada peta yang sama: jarak menghasilkan rute 1, waktu rute 2, energi rute 1, biaya rute 3.
- Pada peta ini `countParetoOnlyRoutes` bernilai **0**, karena ketiga rute adalah yang terbaik di salah satu kriteria. Rute "kompromi" yang tidak ditemukan Dijkstra biasa butuh peta lain yang akan disiapkan Lead.

### 4.7 Kasus tepi yang harus ditangani

| Kasus                                                     | Hasil yang benar                             |
| --------------------------------------------------------- | -------------------------------------------- |
| Awal sama dengan tujuan                                   | 1 rute berisi 1 kotak, semua biaya 0         |
| Tidak ada jalur (terpisah rintangan)                      | Daftar rute kosong dan pesan jelas           |
| Titik awal atau tujuan berupa rintangan atau di luar peta | Ditolak dengan pesan, program tidak crash    |
| Pencarian melewati `MAX_LABELS`                           | Berhenti, `truncated = true`, ada peringatan |

### 4.8 Struktur folder (tambahan)

```
src/
  cost.cpp        (fungsi CostVector dan dominasi)
  graph.cpp       (buildGraph)
  dijkstra.cpp    (dijkstraSingle)
  pareto.cpp      (paretoDijkstra, buildRoute, assignNicknames, countParetoOnlyRoutes)
  tests.cpp       (tes mini dan tes end-to-end)
```

### 4.9 Aturan kode (tetap berlaku)

C++17, `g++ -std=c++17 -Wall -Wextra` tanpa warning, **tanpa class dan tanpa fungsi di dalam struct**, komentar singkat di tiap fungsi, setiap tugas ditinjau minimal satu anggota lain, `main` selalu bisa dikompilasi.

---

## 5. Tugas Fase 2 (Silakan Pilih Sendiri)

### 5.1 Cara memilih

Sama seperti Fase 1: baca semua kartu tugas dulu, tulis nama di kolom **Diambil oleh**, satu tugas satu penanggung jawab, seimbangkan jam, dan minta bantuan bila macet lebih dari 1 hari. Tugas 🔴 dipandu Lead. **Sebelum memilih, ikuti sesi pengantar Fase 2** (sekitar 1 jam) yang menelusuri Pareto Dijkstra di peta 10x10.

### 5.2 Daftar tugas

| ID    | Tugas                                                                                     | Level | Hasil                          | Butuh dulu          | Jam | Diambil oleh | Status |
| ----- | ----------------------------------------------------------------------------------------- | ----- | ------------------------------ | ------------------- | --- | ------------ | ------ |
| F2-01 | Lengkapi `types.h` (Edge, Graph, Label, RouteResult, SearchStats, konstanta)              | 🟡    | `types.h` Fase 2               | -                   | 2   | Lead         | ☑      |
| F2-02 | Perbarui `getStepCost` dan validasi `loadMap` untuk 7 jenis kotak                         | 🟢    | 7 jenis kotak terbaca          | -                   | 2   | Vindra       | ☑      |
| F2-03 | Fungsi `zeroCost`, `addCost`, `getValue`                                                  | 🟢    | 3 fungsi + uji                 | F2-01               | 2   | Vindra       | ☑      |
| F2-04 | Fungsi `dominates` dan `weaklyDominates`                                                  | 🟡    | 2 fungsi + uji                 | F2-01               | 3   | Vindra       | ☑      |
| F2-05 | `buildGraph`: ubah `GridMap` menjadi `Graph`                                              | 🟡    | Graf adjacency list            | F2-01, F2-02        | 4   |              | ☑      |
| F2-06 | Fungsi cek graf: jumlah simpul jalan, jumlah edge, tetangga satu kotak                    | 🟢    | `printGraphInfo`               | F2-05               | 2   |              | ☑      |
| F2-07 | `dijkstraSingle`: Dijkstra biasa untuk satu kriteria                                      | 🟡    | Rute pembanding                | F2-03, F2-05        | 5   |              | ☑      |
| F2-08 | `paretoDijkstra`: algoritma inti                                                          | 🔴    | Himpunan rute Pareto           | F2-03, F2-04, F2-05 | 10  | Lead         | ☑      |
| F2-09 | `buildRoute`: rekonstruksi jalur dari label                                               | 🟡    | Rute dari label                | F2-01               | 3   | Lead         | ☑      |
| F2-10 | `assignNicknames`: julukan otomatis rute                                                  | 🟡    | Julukan tiap rute              | F2-03               | 3   |              | ☑      |
| F2-11 | `countParetoOnlyRoutes`: hitung rute yang tidak ditemukan Dijkstra biasa                  | 🟡    | Fungsi perbandingan            | F2-03               | 3   |              | ☑      |
| F2-12 | Menu: input titik awal dan tujuan (baris, kolom) dengan validasi, lalu jalankan pencarian | 🟢    | Menu pencarian                 | F2-05               | 3   |              | ☑      |
| F2-13 | `printRoutes`: tabel rute di terminal                                                     | 🟢    | Tampilan hasil                 | F2-01               | 3   |              | ☑      |
| F2-14 | `tests.cpp`: tes mini untuk fungsi hitung, dominasi, dan graf                             | 🟡    | Tes hijau atau merah           | F2-03, F2-04        | 4   |              | ☑      |
| F2-15 | Tes end-to-end pada `tiny_10x10.txt` sesuai tabel Bagian 4.6                              | 🟡    | Tes lulus                      | F2-08, F2-09        | 4   | Lead         | ☑      |
| F2-16 | Laporan Bab 3: pseudocode dan flowchart Pareto Dijkstra                                   | 🟡    | Bab 3 bagian algoritma         | -                   | 6   |              | ☑      |
| F2-17 | Ilustrasi penelusuran label langkah demi langkah di peta kecil                            | 🟢    | Gambar untuk laporan dan slide | -                   | 4   |              | ☑      |
| F2-18 | Laporan Bab 2 lanjutan: Dijkstra, dominasi, Pareto, antrean prioritas                     | 🟡    | Bab 2 lengkap                  | Panduan Awal        | 5   |              | ☑      |
| F2-19 | Uji manual akhir fase dan catat bug                                                       | 🟢    | Daftar hasil uji               | F2-12, F2-13        | 2   |              | ☑      |

### 5.3 Paket saran (untuk yang bingung memilih)

Beban sudah diseimbangkan. Boleh bertukar tugas asal diumumkan di grup.

| Paket                       | Tugas                                    | Total jam | Cocok untuk                                               |
| --------------------------- | ---------------------------------------- | --------- | --------------------------------------------------------- |
| **L. Lead: Inti Algoritma** | F2-01, F2-08, F2-09, F2-15               | 19        | Lead                                                      |
| **A. Hitung dan Tes**       | F2-02, F2-03, F2-04, F2-10, F2-11, F2-14 | 17        | Yang suka logika, angka, dan membuktikan benar atau salah |
| **B. Graf dan Program**     | F2-05, F2-06, F2-07, F2-12, F2-13        | 17        | Yang suka menyusun alur, graf, dan tampilan hasil         |
| **D. Dokumentasi**          | F2-16, F2-17, F2-18, F2-19               | 17        | Anggota yang tidak ngoding                                |

---

## 6. Kartu Tugas (Penjelasan Tiap Tugas)

### F2-01. `types.h` Fase 2 (Lead) 🟡

**Tujuan:** semua orang memakai definisi data yang sama.\
**Isi:** struktur dan konstanta di Bagian 4.2.\
**Selesai bila:** di-commit dan diumumkan. Ini **gerbang** tugas lain, jadi targetnya 1 sampai 2 hari pertama.

### F2-02. Tujuh jenis kotak 🟢

**Tujuan:** program membaca dan memahami peta yang sama dengan web.\
**Langkah:** tambahkan `A` dan `S` di `getStepCost` dan di daftar huruf yang sah pada `loadMap`, lalu cocokkan semua angka dengan tabel Bagian 4.1.\
**Contoh uji:** `getStepCost('A')` menghasilkan 1, 1, 95, 1100. `getStepCost('S')` menghasilkan 1, 3, 150, 600. Peta `tiny_10x10.txt` harus termuat tanpa error.

### F2-03. `zeroCost`, `addCost`, `getValue` 🟢

**Tujuan:** operasi dasar pada empat angka.\
**Aturan:** `addCost` menjumlahkan keempat angka satu per satu. `getValue(c, 0)` mengembalikan jarak, 1 waktu, 2 energi, 3 biaya.\
**Contoh uji:** `addCost((1,0.75,85,1500), (1,1,95,1100))` menghasilkan `(2,1.75,180,2600)`.

### F2-04. `dominates` dan `weaklyDominates` 🟡

**Tujuan:** jantung penyaringan rute.\
**Aturan:** `dominates(a,b)` benar bila a tidak lebih buruk di semua kriteria **dan** lebih baik di minimal satu. `weaklyDominates(a,b)` benar bila a tidak lebih buruk di semua kriteria (sama persis juga benar). Bandingkan dengan toleransi `EPSILON`.\
**Contoh uji:** lihat tabel Bagian 3.3. Tambahkan juga kasus a = b: `dominates` salah, `weaklyDominates` benar.\
**Petunjuk:** begitu menemukan satu kriteria di mana a lebih buruk, langsung kembalikan `false`.

### F2-05. `buildGraph` 🟡

**Tujuan:** mengubah peta kotak menjadi adjacency list.\
**Langkah:** ubah ukuran `adjList` menjadi lebar × tinggi. Untuk setiap kotak yang bisa dilewati, periksa empat tetangga. Bila tetangga bisa dilewati, tambahkan `Edge` dengan `to = id tetangga` dan `weight = getStepCost(huruf tetangga)`.\
**Contoh uji:** pada `tiny_10x10.txt`, kotak id 41 (baris 4, kolom 1) punya 3 tetangga: id 31 (`T`), id 42 (`A`), id 51 (`S`). Kotak rintangan punya 0 tetangga.

### F2-06. Cek graf 🟢

**Tujuan:** alat bantu untuk memastikan `buildGraph` benar.\
**Isi:** cetak jumlah kotak yang bisa dilewati, jumlah total edge, dan daftar tetangga satu kotak yang diminta pengguna (id, jenis, harga).\
**Contoh uji:** `tiny_10x10.txt` memiliki 38 kotak yang bisa dilewati.

### F2-07. `dijkstraSingle` 🟡

**Tujuan:** pembanding klasik (satu kriteria).\
**Langkah:** Dijkstra standar dengan `priority_queue`, hanya menjumlahkan satu kriteria (`getValue(weight, criterion)`). Catat kotak asal tiap kotak untuk menelusuri jalur. Hasilnya satu `RouteResult` dengan total keempat angkanya.\
**Contoh uji:** pada `tiny_10x10.txt`, kriteria jarak menghasilkan rute 7 km, waktu menghasilkan rute 9,0 menit, biaya menghasilkan Rp6.800.

### F2-08. `paretoDijkstra` (Lead) 🔴

**Tujuan:** algoritma inti.\
**Panduan:** ikuti pseudocode Bagian 4.5 dan aturan antrean Bagian 4.4. Dikerjakan Lead, tetapi **anggota lain dipersilakan duduk mendampingi** sesi pengerjaannya.\
**Selesai bila:** hasil `tiny_10x10.txt` persis seperti Bagian 4.6 dan semua kasus tepi Bagian 4.7 benar.

### F2-09. `buildRoute` 🟡

**Tujuan:** mengubah satu label menjadi rute lengkap.\
**Langkah:** mulai dari label tujuan, ikuti `parentLabel` mundur sampai `-1`, kumpulkan `nodeId`, lalu balik urutannya.\
**Contoh uji:** label buatan tangan dengan rantai induk A, B, C menghasilkan jalur `[A, B, C]`.

### F2-10. `assignNicknames` 🟡

**Tujuan:** memberi julukan otomatis.\
**Aturan:** rute dengan nilai terkecil di jarak diberi "Terpendek", waktu "Tercepat", energi "Paling Hemat Energi", biaya "Termurah". Satu rute boleh punya beberapa julukan (gabungkan dengan koma). Rute yang tidak terbaik di mana pun diberi "Seimbang".\
**Contoh uji:** hasil `tiny_10x10.txt` memberi rute 1 "Terpendek, Paling Hemat Energi", rute 2 "Tercepat", rute 3 "Termurah".

### F2-11. `countParetoOnlyRoutes` 🟡

**Tujuan:** menghitung berapa rute Pareto yang **tidak** ditemukan oleh Dijkstra biasa (nilai tambah Pareto).\
**Aturan:** sebuah rute Pareto dihitung bila vektor biayanya tidak sama dengan satupun hasil `dijkstraSingle`. Bandingkan dengan toleransi kecil.\
**Contoh uji:** pada `tiny_10x10.txt` hasilnya 0.

### F2-12. Menu pencarian 🟢

**Tujuan:** menjalankan pencarian dari terminal.\
**Langkah:** tambah menu "Cari rute" yang meminta baris dan kolom awal dan tujuan, memeriksa validitas (di dalam peta dan bukan rintangan), mengubahnya menjadi id, lalu memanggil `paretoDijkstra`, `dijkstraSingle`, dan `printRoutes`.\
**Selesai bila:** input salah (huruf, angka di luar peta, rintangan) ditolak dengan pesan, bukan crash.

### F2-13. `printRoutes` 🟢

**Tujuan:** menampilkan hasil dengan rapi.\
**Isi:** untuk tiap rute: nomor, julukan, jumlah langkah, total empat angka, dan titik awal serta tujuan dalam (baris, kolom). Jalur lengkap boleh diringkas bila panjang. Tampilkan juga tabel ringkas semua rute.\
**Selesai bila:** keluaran `tiny_10x10.txt` terbaca jelas.

### F2-14. Tes mini 🟡

**Tujuan:** setiap orang tahu sendiri kapan fungsinya benar.\
**Langkah:** di `tests.cpp`, tulis fungsi tes yang memanggil fungsi dengan masukan dari contoh uji di kartu F2-03, F2-04, dan F2-05, lalu mencetak LULUS atau GAGAL beserta nilai yang diharapkan. Tambahkan perintah untuk menjalankan semua tes.\
**Selesai bila:** semua tes lulus dan satu tes sengaja dirusak memperlihatkan GAGAL.

### F2-15. Tes end-to-end (Lead) 🟡

**Tujuan:** memastikan seluruh rantai bekerja.\
**Isi:** jalankan pencarian pada `tiny_10x10.txt` dan bandingkan jumlah rute dan empat angka tiap rute dengan tabel Bagian 4.6. Tambahkan tes kasus tepi (Bagian 4.7) memakai peta uji Fase 1 (jalur lurus, dua jalur, tidak terhubung).

### F2-16. Laporan Bab 3 🟡

**Tujuan:** menjelaskan rancangan algoritma.\
**Isi:** arsitektur singkat, struktur data, pseudocode (Bagian 4.5) dengan kata-kata sendiri, dan flowchart.\
**Selesai bila:** draft dibaca Lead dan istilahnya konsisten dengan dokumen ini.

### F2-17. Ilustrasi penelusuran 🟢

**Tujuan:** membantu orang awam melihat algoritma bekerja.\
**Isi:** gambar beberapa langkah di peta kecil: label menyebar, satu label dibuang karena kalah, dan hasil akhir. Boleh digambar tangan, slide, atau di aplikasi gambar.\
**Selesai bila:** minimal 5 gambar urut yang bisa dijelaskan tanpa teks panjang.

_(Sudah selesai: lima SVG berurutan di `docs/images/` (`label_01_awal.svg` sampai `label_05_hasil.svg`) yang menunjukkan label awal, penyebaran, label kalah dibuang, tujuan tercapai, dan hasil akhir (dua rute). Penjelasan tiap gambar ada di `docs/laporan/ILUSTRASI_PENELUSURAN.md`; gambar dibuat oleh `tools/make_label_illustrations.py` sehingga bisa dibuat ulang.)_

### F2-18. Laporan Bab 2 lanjutan 🟡

**Tujuan:** landasan teori yang lengkap.\
**Isi:** Dijkstra, antrean prioritas, dominasi dan Pareto-optimal, label, dan kompleksitas secara garis besar (pada kasus terburuk jumlah label dapat sangat besar).

### F2-19. Uji manual akhir fase 🟢

**Tujuan:** menemukan bug sebelum Fase 3.\
**Isi:** jalankan pencarian di semua peta uji dan peta 100 x 100, coba input salah, catat hasil yang aneh (waktu sangat lama, rute tidak masuk akal, crash), dan catat jumlah rute serta waktu proses tiap percobaan.

_(Sudah selesai: `docs/laporan/UJI_MANUAL_FASE_2.md` mencatat tujuh peta uji/100×100 (jumlah rute, `paretoOnlyCount`, label, waktu), enam peta rusak, dan input CLI salah. Tidak ada crash, `truncated` selalu false, dan tidak ada bug baru. `map_12x6_valid` menghasilkan 7 rute (`paretoOnlyCount` 5) sebagai bukti nilai tambah Pareto.)_

---

## 7. Urutan Pengerjaan

- **Hari 1 sampai 2:** sesi pengantar, **F2-01** (gerbang) dan **F2-02**. Tugas dokumentasi (F2-16, F2-17, F2-18) bisa jalan sejak hari pertama.
- **Setelah F2-01:** F2-03, F2-04, dan F2-05 dikerjakan **bersamaan**. Ketiganya dibutuhkan oleh F2-08.
- **F2-08 (inti)** boleh dimulai Lead dengan fungsi sementara (stub) untuk bagian yang belum jadi, lalu disambungkan.
- **Setelah F2-03 dan F2-05:** F2-07, F2-10, F2-11, F2-12, dan F2-13 bisa berjalan.
- **F2-14 (tes mini)** dikerjakan beriringan dengan fungsi yang diuji.
- **F2-15** menutup pengerjaan inti, lalu **F2-19** menutup fase.

---

## 8. Demo dan Kriteria Selesai Fase 2

**Demo akhir fase (dilakukan bersama):**

1. Muat `tiny_10x10.txt`, pilih titik awal (4, 1) dan tujuan (4, 8).
2. Program menampilkan **tepat 3 rute** dengan angka dan julukan sesuai Bagian 4.6.
3. Tunjukkan bahwa rute "jalan kampung memutar" **tidak** muncul, dan jelaskan alasannya (didominasi rute termurah).
4. Tampilkan hasil Dijkstra biasa per kriteria dan bandingkan.
5. Jalankan di peta 100 x 100 dan tunjukkan jumlah rute serta waktu prosesnya.
6. Coba kasus tepi: titik awal rintangan, awal sama dengan tujuan, tidak ada jalur.

**Fase 2 dianggap selesai bila:**

- [x] Semua tugas F2-01 sampai F2-19 berstatus ☑ atau dibatalkan dengan alasan.
- [x] Hasil `tiny_10x10.txt` persis sesuai Bagian 4.6.
- [x] Semua tes mini dan tes end-to-end lulus.
- [x] Tidak ada warning, tidak ada `class`, tidak ada fungsi di dalam `struct`.
- [ ] Semua fungsi ditinjau minimal satu anggota lain, dan penulisnya bisa menjelaskan tiap barisnya. _(menunggu review tim)_
- [x] Pencarian di peta 100 x 100 selesai tanpa crash (bila terpotong `MAX_LABELS`, dicatat sebagai temuan). _(tidak ada yang menyentuh `MAX_LABELS`)_
- [x] Draft Bab 2 dan Bab 3 sudah ada.

Setelah semua tercentang, Lead membuat dokumen **Fase 3: Hasil dan Tampilan**.

---

## 9. Rekap Beban dan Pertanyaan Terbuka

| Anggota   | ID tugas | Total jam | Catatan |
| --------- | -------- | --------- | ------- |
| Lead      |          |           |         |
| Anggota 2 |          |           |         |
| Anggota 3 |          |           |         |
| Anggota 4 |          |           |         |

**Hal yang masih terbuka (dibahas di sesi pengantar):**

1. **Kemacetan dan lampu merah** di web **belum** memengaruhi perhitungan. Fase 2 hanya memakai 7 jenis kotak. Jika ingin dimasukkan, perlu perluasan format peta, dan itu dijadwalkan setelah inti berjalan.
2. **Peta untuk menunjukkan rute kompromi** yang tidak ditemukan Dijkstra biasa akan disiapkan Lead (dibutuhkan untuk demo dan laporan).
3. **Nilai `MAX_LABELS`** (4.000.000) akan dievaluasi setelah uji di peta 100 x 100.

---

## 10. Glosarium Singkat

| Istilah           | Arti                                                                                |
| ----------------- | ----------------------------------------------------------------------------------- |
| Simpul (node)     | Satu kotak yang bisa dilewati, diwakili id                                          |
| Edge              | Garis penghubung dua kotak bersebelahan, membawa harga langkah                      |
| Adjacency list    | Daftar tetangga untuk setiap simpul                                                 |
| Dominasi          | A tidak lebih buruk dari B di mana pun dan lebih baik di setidaknya satu hal        |
| Pareto-optimal    | Rute yang tidak didominasi rute lain                                                |
| Label             | Satu catatan: total empat angka untuk sampai ke sebuah kotak lewat satu cara        |
| Pool              | Daftar besar tempat semua label disimpan                                            |
| Antrean prioritas | Antrean yang selalu mengeluarkan yang terkecil lebih dulu                           |
| Pruning           | Membuang kandidat yang pasti sia-sia sebelum diteruskan                             |
| Brute force       | Mencoba semua kemungkinan, dipakai di Fase 4 untuk menguji hasil                    |
| Stub              | Fungsi sementara yang mengembalikan nilai dummy agar program tetap bisa dikompilasi |
