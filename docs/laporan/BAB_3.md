# BAB 3 — Rancangan Algoritma Pareto Dijkstra

> **Status:** draft untuk tugas **F2-16** dan **F3-16** (bagian komunikasi).
> **Acuan implementasi:** `src/pareto.cpp`, `src/dijkstra.cpp`, `src/cost.cpp`, `src/graph.cpp`, `src/display.cpp`, `src/main.cpp`, `src/json_export.cpp`, `src/compare.cpp`, `src/cli.cpp`, `web/app.js`.
> **Spesifikasi resmi:** `docs/task/phase_2.md` Bagian 4 dan `docs/task/phase_3.md` Bagian 4.
> **Catatan:** diagram pada bab ini ditulis dengan Mermaid agar mudah
> dirawat; diagram dapat diekspor menjadi PNG/SVG saat laporan final disusun.

---

## 3.1 Gambaran Arsitektur Perangkat Lunak

Program dipisahkan menjadi modul-modul kecil dengan satu tanggung jawab.
Semua fungsi berupa fungsi bebas; tidak ada `class` dan tidak ada fungsi di
dalam `struct`, sesuai aturan proyek.

| Modul | Berkas | Tanggung jawab |
|---|---|---|
| Tipe data | `src/types.h` | `CostVector`, `GridMap`, `Edge`, `Graph`, `Label`, `RouteResult`, `SearchStats`, konstanta |
| Peta | `src/generator.cpp` | `loadMap`, `printMap` |
| Graf | `src/graph.cpp` | konversi id, `isWalkable`, `getStepCost`, `buildGraph`, `printGraphInfo` |
| Operasi biaya | `src/cost.cpp` | `zeroCost`, `addCost`, `getValue`, `dominates`, `weaklyDominates` |
| Dijkstra pembanding | `src/dijkstra.cpp` | `dijkstraSingle` per kriteria |
| Pareto Dijkstra | `src/pareto.cpp` | `paretoDijkstra`, `buildRoute`, `assignNicknames`, `countParetoOnlyRoutes` |
| Tampilan | `src/display.cpp` | `printRoutes` |
| Kendali program | `src/main.cpp` | menu, validasi input, pemanggilan seluruh modul |

Alur data dari input sampai keluaran:

```mermaid
flowchart LR
    A[File peta .txt] --> B[loadMap]
    B --> C[GridMap]
    C --> D[buildGraph]
    D --> E[Graph]
    E --> F[paretoDijkstra]
    E --> G[dijkstraSingle]
    F --> H[buildRoute]
    H --> I[assignNicknames]
    I --> J[printRoutes]
    G --> K[Perbandingan]
    J --> L[Terminal]
    K --> L
```

Titik awal dan tujuan diminta oleh menu dalam bentuk `(baris, kolom)`, lalu
diubah menjadi id dengan `cellToId`. Sebelum pencarian, menu memeriksa bahwa
kedua kotak berada di dalam peta dan bukan rintangan `#`.

---

## 3.2 Struktur Data Algoritma

### 3.2.1 `CostVector` dan `Edge`

`CostVector` menyimpan empat kriteria dalam satu nilai:

```cpp
struct CostVector {
    double distance; // km
    double time;     // menit
    double energy;   // Wh
    double cost;     // Rupiah
};
```

`Edge` menyimpan tetangga dan harga masuk ke kotak tujuan:

```cpp
struct Edge {
    int to;             // id kotak tujuan
    CostVector weight;  // harga masuk ke kotak tujuan
};
```

Karena bobot ditentukan oleh **kotak tujuan**, graf secara umum berarah
secara bobot: \(w(u \to v) = \text{cost}(v)\) dan
\(w(v \to u) = \text{cost}(u)\).

### 3.2.2 `Graph`

```cpp
struct Graph {
    int numNodes;
    std::vector<std::vector<Edge>> adjList;
};
```

`adjList[id]` berisi semua tetangga yang bisa dilewati dari simpul `id`.
Rintangan tidak memiliki edge.

### 3.2.3 `Label` dan `pool`

```cpp
struct Label {
    int nodeId;
    CostVector totalCost;
    int parentLabel;
    bool alive;
};
```

Seluruh label disimpan dalam satu `std::vector<Label> pool`. Indeks di `pool`
bersifat global; `parentLabel` menunjuk indeks label sebelumnya, bukan indeks
per simpul. Untuk mempercepat pencarian label per simpul dipakai:

```cpp
std::vector<std::vector<int>> labelsAt; // labelsAt[node] = indeks label
```

### 3.2.4 Antrean prioritas

```cpp
using QueueItem = std::pair<std::array<double, 4>, int>;
std::priority_queue<QueueItem, std::vector<QueueItem>,
                    std::greater<QueueItem>> pq;
```

Kunci urutan adalah `array<double,4>` yang dibandingkan secara
leksikografis: jarak, lalu waktu, energi, dan biaya. Nilai kedua adalah
indeks label di `pool`.

---

## 3.3 Rancangan Algoritma

### 3.3.1 Prosedur utama

```
PARETO-DIJKSTRA(G, s, t):
  pool  = []
  labelsAt[v] = [] untuk semua v
  pq    = antrean prioritas kosong
  stats = {created: 0, pruned: 0, time: 0, truncated: false}

  jika s atau t di luar graf: kembalikan daftar kosong
  coba-sisipkan(s, (0,0,0,0), -1)

  selama pq tidak kosong:
      L = pq.ambil-terkecil()
      jika L tidak hidup: lanjut
      jika L.node == t: lanjut

      untuk setiap edge (L.node -> v, w):
          coba-sisipkan(v, L.total + w, indeks L)

  hasil = []
  untuk setiap label hidup di labelsAt[t]:
      rute = BANGUN-RUTE(pool, label)
      jika rute tidak kosong: tambahkan ke hasil

  urutkan hasil secara leksikografis
  kembalikan hasil
```

### 3.3.2 Prosedur penyisipan label

```
COBA-SISIPKAN(v, c, induk):
  jika |pool| >= MAX_LABELS:
      truncated = true
      tolak

  untuk setiap label hidup L di labelsAt[v]:
      jika DOMINASI-LEMAH(L.total, c):
          pruned++
          tolak

  jika v != t:
      untuk setiap label hidup L di labelsAt[t]:
          jika DOMINASI-LEMAH(L.total, c):
              pruned++
              tolak

  untuk setiap label hidup L di labelsAt[v]:
      jika DOMINASI-KUAT(c, L.total):
          L.alive = false
          pruned++

  buat label baru (v, c, induk, hidup)
  pool.tambahkan(label)
  labelsAt[v].tambahkan(indeks label)
  pq.masukkan((c, indeks label))
  created++
```

### 3.3.3 Penjelasan aturan

| Aturan | Tujuan |
|---|---|
| Tolak bila label lama mendominasi lemah label baru | Membuang label yang kalah atau sama |
| Tolak bila label tujuan mendominasi lemah label baru | Menghentikan perluasan yang pasti kalah |
| Matikan label lama yang didominasi kuat label baru | Mempertahankan hanya label non-dominan |
| Label mati dilewati saat diambil dari antrean | Menghindari pemrosesan ganda |
| Label di tujuan tidak diperluas | Tujuan adalah akhir perjalanan |

---

## 3.4 Flowchart

### 3.4.1 Flowchart prosedur utama

```mermaid
flowchart TD
    A([Mulai]) --> B[Inisialisasi pool, labelsAt, pq]
    B --> C[Validasi id awal dan tujuan]
    C --> D[Insert label awal nol]
    D --> E{pq kosong?}
    E -- Ya --> K[Kumpulkan label hidup di tujuan]
    E -- Tidak --> F[Ambil label terkecil L]
    F --> G{L masih hidup?}
    G -- Tidak --> E
    G -- Ya --> H{L di tujuan?}
    H -- Ya --> E
    H -- Tidak --> I[Untuk tiap edge L.node ke v]
    I --> J[Insert label baru ke v]
    J --> M{truncated?}
    M -- Ya --> K
    M -- Tidak --> E
    K --> N[Bangun rute dengan parentLabel]
    N --> O[Urutkan hasil secara leksikografis]
    O --> P([Selesai])
```

### 3.4.2 Flowchart prosedur penyisipan

```mermaid
flowchart TD
    A([Insert v, c, induk]) --> B{pool >= MAX_LABELS?}
    B -- Ya --> X[truncated = true]
    X --> R[Ditolak]
    B -- Tidak --> C{Ada label hidup di v yang mendominasi lemah c?}
    C -- Ya --> R
    C -- Tidak --> D{v bukan tujuan dan ada label hidup di tujuan yang mendominasi lemah c?}
    D -- Ya --> R
    D -- Tidak --> E[Matikan label di v yang didominasi kuat c]
    E --> F[Simpan label baru di pool dan labelsAt]
    F --> G[Masukkan label baru ke pq]
    G --> H([Diterima])
```

### 3.4.3 Catatan flowchart

- Kedua penolakan berada **sebelum** label dibuat, sehingga `pool` tidak
  dipenuhi label yang pasti kalah.
- Pemeriksaan `truncated` dilakukan di dalam penyisipan dan diperiksa lagi
  di loop utama agar pencarian berhenti dengan rapi.
- Label yang sudah mati tetap berada di `pool` (tidak dihapus) agar indeks
  `parentLabel` tidak berubah. Label tersebut hanya dilewati.

---

## 3.5 Rekonstruksi Rute

Label hanya menyimpan penunjuk ke label sebelumnya. Rute lengkap dibangun
mundur dari label tujuan sampai label awal, lalu dibalik:

```
BANGUN-RUTE(pool, indeks):
  jika indeks tidak valid: kembalikan rute kosong
  jalur = []
  current = indeks
  selama current != -1 dan belum melewati batas:
      jalur.tambahkan(pool[current].nodeId)
      jika pool[current].parentLabel == -1: berhenti
      current = pool[current].parentLabel

  jika tidak sampai label awal: kembalikan rute kosong
  balik urutan jalur
  total = pool[indeks].totalCost
  kembalikan rute
```

Batas langkah dipakai untuk berjaga-jaga bila data parent rusak atau
melingkar. Rute dengan jalur kosong dianggap "tidak ada rute".

---

## 3.6 Pengurutan Hasil dan Pemberian Julukan

### 3.6.1 Pengurutan

Rute hasil diurutkan menaik secara leksikografis menurut empat kriteria:
jarak, waktu, energi, biaya. Jika keempatnya sama, rute dengan jalur lebih
pendek ditampilkan lebih dulu agar keluaran stabil.

### 3.6.2 Julukan

`assignNicknames` memberi julukan berdasarkan nilai terkecil tiap kriteria:

| Kriteria | Julukan |
|---|---|
| Jarak | Terpendek |
| Waktu | Tercepat |
| Energi | Paling Hemat Energi |
| Biaya | Termurah |

Satu rute bisa mendapat beberapa julukan (digabung dengan koma). Rute yang
tidak unggul di kriteria mana pun diberi julukan "Seimbang". Perbandingan
nilai memakai toleransi `EPSILON`.

Contoh hasil `tiny_10x10.txt`:

| Rute | Julukan |
|---|---|
| 1 | Terpendek, Paling Hemat Energi |
| 2 | Tercepat |
| 3 | Termurah |

---

## 3.7 Penanganan Kasus Tepi dan Batas Memori

| Kasus | Perilaku program |
|---|---|
| Awal sama dengan tujuan | Satu rute berisi satu kotak, semua biaya 0 |
| Tidak ada jalur | Daftar rute kosong; menu menampilkan pesan |
| Awal/tujuan rintangan | Ditolak oleh validasi menu sebelum pencarian |
| Awal/tujuan di luar peta | Ditolak oleh validasi menu |
| Id di luar graf | `paretoDijkstra` mengembalikan daftar kosong |
| Graf kosong | Daftar kosong, tidak crash |
| Label melewati `MAX_LABELS` | Berhenti, `truncated = true`, menu memberi peringatan |

`MAX_LABELS` bernilai 4.000.000. Batas ini tidak diuji dengan membuat empat
juta label di tes unit karena tidak praktis; jalur kodenya diperiksa pada
uji manual peta 100×100 (F2-19) dan dicatat bila terpotong.

---

## 3.8 Pemetaan Pseudocode ke Implementasi

| Pseudocode | Implementasi C++ |
|---|---|
| `PARETO-DIJKSTRA` | `paretoDijkstra` di `src/pareto.cpp` |
| `COBA-SISIPKAN` | `insertLabel` (fungsi `static`) |
| `DOMINASI-KUAT` | `dominates` di `src/cost.cpp` |
| `DOMINASI-LEMAH` | `weaklyDominates` di `src/cost.cpp` |
| `BANGUN-RUTE` | `buildRoute` di `src/pareto.cpp` |
| Pemberian julukan | `assignNicknames` di `src/pareto.cpp` |
| Perbandingan dengan Dijkstra | `countParetoOnlyRoutes` di `src/pareto.cpp` |
| Dijkstra satu kriteria | `dijkstraSingle` di `src/dijkstra.cpp` |
| Tampilan rute | `printRoutes` di `src/display.cpp` |

---

## 3.9 Contoh Hasil pada Peta Uji

Peta `maps/tiny_10x10.txt`, awal \((4,1)\) dan tujuan \((4,8)\):

| Rute | Julukan | Langkah | Jarak | Waktu | Energi | Biaya |
|---|---|---:|---:|---:|---:|---:|
| 1 | Terpendek, Paling Hemat Energi | 7 | 7 km | 10,5 mnt | 935 Wh | Rp7.100 |
| 2 | Tercepat | 11 | 11 km | 9,0 mnt | 960 Wh | Rp15.800 |
| 3 | Termurah | 11 | 11 km | 31,5 mnt | 1.610 Wh | Rp6.800 |

Contoh keluaran statistik pada implementasi saat ini: sekitar 40 label
dibuat dan 38 label dipangkas. Angka ini dapat berubah bila implementasi
dioptimalkan, tetapi jumlah dan isi ketiga rute harus tetap sama.

Penelusuran label langkah demi langkah secara visual disiapkan terpisah pada
tugas **F2-17**.

---

## 3.10 Verifikasi Rancangan

Rancangan ini diverifikasi oleh test otomatis yang dijalankan lewat CTest:

| Test | Fokus |
|---|---|
| `test_f2_05` | `buildGraph` dan jumlah edge |
| `test_f2_07` | Dijkstra satu kriteria |
| `test_f2_08` | Pareto Dijkstra dan kasus tepi |
| `test_f2_09` | Rekonstruksi rute |
| `test_f2_10` | Julukan otomatis |
| `test_f2_11` | Rute yang hanya ditemukan Pareto |
| `test_f2_12` | Menu pencarian dan validasi input |
| `test_f2_13` | Tampilan rute di terminal |
| `test_f2_15` | End-to-end sesuai tabel Bagian 4.6 |
| `test_f3_03` | `writeResultJson` untuk `ok`, `no_route`, dan `truncated` |
| `test_f3_04` | `findMatchingRoute` dan `paretoOnlyCount` |
| `test_f3_06` | Menu “Cari rute dan ekspor JSON” |
| `test_f3_07` | Validasi JSON tiga skenario |
| `test_f3_14` | Peta kedua dengan rute kompromi |
| `test_f3_15` | End-to-end CLI sampai `result.json` |

Hasil terakhir: **28/28 test lulus**, build tanpa warning `-Wall -Wextra`.

---

## 3.11 Komunikasi C++ dan Web (F3-16)

### 3.11.1 Mengapa lewat file

Perhitungan Pareto Dijkstra ada di C++, sedangkan tampilan interaktif ada di
web yang ditulis dengan JavaScript biasa. Keduanya tidak dipanggil langsung:
hasil C++ disimpan ke `result.json`, lalu web membacanya.

Alasan memilih file sebagai perantara:

1. Web bisa dibuka langsung dari berkas (`file://`) atau server lokal tanpa
   program perantara lain; `FileReader` cukup untuk membaca `result.json`.
2. Berkas bisa diperiksa ulang dengan validator JSON dan dipakai kembali
   tanpa menjalankan pencarian lagi.
3. Kontrak isian menjadi jelas: C++ penulis, web pembaca.

### 3.11.2 Alur data lengkap

```mermaid
flowchart LR
    M[File peta maps/*.txt] --> A[loadMap + buildGraph]
    S[Pilih titik awal/tujuan] --> A
    A --> B[paretoDijkstra + assignNicknames]
    A --> C[dijkstraSingle per kriteria]
    B --> D[countParetoOnlyRoutes]
    B --> E[writeResultJson]
    C --> E
    D --> E
    E --> F[(result.json)]
    F --> G[FileReader + JSON.parse]
    G --> H[Tabel rute dan sorot jalur]
    G --> I[Panel perbandingan dan statistik]
```

Kedua pintu masuk C++ memakai fungsi yang sama:

- Mode perintah: `./paretopath --map ... --start r c --goal r c --out result.json`.
- Menu: pilihan `5. Cari rute dan ekspor JSON`.

### 3.11.3 Pembagian peran

| Bagian | Tugas |
|---|---|
| C++ | Membaca peta, membangun graf, mencari rute Pareto dan Dijkstra, memberi julukan, menghitung `paretoOnlyCount`, menulis `result.json` |
| Web | Membaca `result.json`, memeriksa bentuknya, menampilkan tabel rute, menyorot jalur, membandingkan dengan Dijkstra, dan menampilkan statistik |

Koordinat memakai `(baris, kolom)` yang sama dengan file peta, sehingga jalur
yang dihitung C++ bisa digambar tepat di atas web.

## 3.12 Kontrak JSON `result.json`

Semua nama isian huruf kecil gaya `camelCase`; baris dan kolom mulai dari 0;
angka memakai titik desimal.

| Isian | Tipe | Arti |
|---|---|---|
| `version` | angka | Selalu `1` |
| `status` | teks | `ok`, `no_route`, atau `truncated` |
| `map` | kelompok | `file`, `width`, `height` peta yang dipakai |
| `start`, `goal` | kelompok | `row` dan `col` titik awal dan tujuan |
| `stats` | kelompok | `labelsCreated`, `labelsPruned`, `timeMs`, `truncated` |
| `routes` | daftar | Rute Pareto-optimal: `index`, `nickname`, `total`, `steps`, `path` |
| `singles` | daftar | Empat hasil Dijkstra per kriteria dengan `matchesRoute` |
| `paretoOnlyCount` | angka | Jumlah rute Pareto tanpa pasangan di `singles` |

`routes[].path` berisi pasangan `[baris, kolom]` dari awal sampai tujuan;
`routes[].total` berisi `distance`, `time`, `energy`, dan `cost`.
`singles[].matchesRoute` berisi nomor rute Pareto yang vektor biayanya sama,
atau `null` bila tidak ada.

Web tidak mempercayai isi file: setiap isian wajib diperiksa, peta yang dimuat
web dibandingkan dengan peta di JSON, dan kasus `no_route`, `truncated`, serta
JSON rusak diberi pesan khusus (lihat `web/app.js`).

Contoh potongan `result.json` untuk `tiny_10x10.txt`:

```json
{
  "version": 1,
  "status": "ok",
  "map": { "file": "maps/tiny_10x10.txt", "width": 10, "height": 10 },
  "start": { "row": 4, "col": 1 },
  "goal": { "row": 4, "col": 8 },
  "stats": {
    "labelsCreated": 40,
    "labelsPruned": 38,
    "timeMs": 0.34,
    "truncated": false
  },
  "routes": [],
  "singles": [],
  "paretoOnlyCount": 0
}
```

## 3.13 Ringkasan Bab

1. Program dipisah menjadi modul tipe data, peta, graf, biaya, Dijkstra,
   Pareto Dijkstra, tampilan, dan menu.
2. Pareto Dijkstra menyimpan banyak label per simpul dan menyaring label
   yang didominasi saat penyisipan.
3. Antrean prioritas memakai `array<double,4>` agar urutan leksikografis
   didapat tanpa functor atau class.
4. Rute direkonstruksi dari rantai `parentLabel`; julukan dan pengurutan
   dilakukan setelah semua label tujuan terkumpul.
5. Kasus tepi dan batas memori ditangani tanpa crash.
6. Seluruh rancangan dibuktikan oleh test otomatis dan hasil `tiny_10x10.txt`
   yang persis sesuai spesifikasi.
7. Komunikasi C++ dan web memakai `result.json`: C++ menghitung dan menulis,
   web membaca dengan `FileReader` lalu menampilkan hasil.
8. Kontrak JSON menyepakati nama isian antara penulis (C++) dan pembaca (web),
   sehingga pesan kasus tepi dan validasi di web bisa konsisten.
