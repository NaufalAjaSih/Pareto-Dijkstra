# BAB 2 (Lanjutan) — Landasan Teori: Dijkstra, Dominasi Pareto, dan Antrean Prioritas

> **Status:** draft untuk tugas **F2-18**.
> **Posisi:** melanjutkan Bab 2 bagian awal (graf dan representasi grid) yang disusun dari `docs/RINGKASAN_FASE_1.md`.
> **Acuan implementasi:** `src/graph.cpp`, `src/cost.cpp`, `src/dijkstra.cpp`, `src/pareto.cpp`, `src/types.h`.

---

## 2.5 Masalah Lintasan Terpendek

Diberikan graf berarah berbobot \(G = (V, E)\) dengan fungsi bobot
\(w : E \to \mathbb{R}_{\ge 0}\). Untuk pasangan simpul \(s\) (awal) dan
\(t\) (tujuan), sebuah lintasan

\[
P = (v_0, v_1, \dots, v_k), \qquad v_0 = s,\ v_k = t
\]

memiliki biaya total

\[
C(P) = \sum_{i=1}^{k} w(v_{i-1}, v_i).
\]

Masalah lintasan terpendek adalah mencari \(P\) yang meminimumkan \(C(P)\).
Pada proyek ini, bobot bukan satu bilangan, melainkan **vektor empat
kriteria**:

\[
w(e) = \big(w_{\text{jarak}},\ w_{\text{waktu}},\ w_{\text{energi}},\ w_{\text{biaya}}\big) \in \mathbb{R}_{\ge 0}^4.
\]

Karena itu, "terpendek" tidak lagi tunggal: bisa ada beberapa lintasan yang
sama-sama layak dipilih bergantung pada prioritas pengguna. Bagian 2.8
menjelaskan cara membandingkan lintasan semacam ini.

---

## 2.6 Algoritma Dijkstra

### 2.6.1 Gagasan dasar

Dijkstra bekerja dengan strategi **label-setting**: setiap simpul menyimpan
perkiraan jarak terbaik dari titik awal, lalu simpul dengan perkiraan terkecil
diproses lebih dulu. Ketika sebuah simpul diambil dari antrean prioritas,
nilainya sudah final — tidak akan ada jalur lain yang lebih murah, asalkan
semua bobot tidak negatif.

Sifat penting yang dipakai:

1. **Bobot tidak negatif.** Menambah satu langkah tidak pernah mengurangi
   biaya total.
2. **Substruktur optimal.** Bagian awal dari lintasan terpendek juga merupakan
   lintasan terpendek menuju simpul antara.

### 2.6.2 Pseudocode

```
DIJKSTRA-SATU-KRITERIA(G, s, t, k):
  untuk setiap simpul v:
      dist[v] = ∞
      parent[v] = -1
      final[v] = false
  dist[s] = 0
  pq = antrean prioritas berisi (0, s)

  selama pq tidak kosong:
      (d, u) = pq.ambil-terkecil()
      jika final[u]: lanjut
      final[u] = true
      jika u == t: berhenti

      untuk setiap edge (u -> v) dengan bobot w:
          kandidat = dist[u] + w[k]
          jika kandidat < dist[v]:
              dist[v] = kandidat
              parent[v] = u
              pq.masukkan(kandidat, v)

  jika t tidak pernah final: tidak ada rute
  selain itu: bangun jalur dengan menelusuri parent dari t ke s
```

Pada implementasi `dijkstraSingle` (`src/dijkstra.cpp`), nilai yang
dioptimasi hanyalah satu kriteria:

```cpp
const double weight = getValue(edge.weight, criterion);
const double candidate = best[u] + weight;
```

Meskipun begitu, jalur terpilih tetap menyimpan **total keempat kriteria**
melalui `addCost`, sehingga hasilnya bisa ditampilkan lengkap dan dibandingkan
dengan rute Pareto.

### 2.6.3 Kompleksitas

Dengan antrean prioritas berbasis *binary heap*:

- Waktu: \(O((|V| + |E|)\log |V|)\), atau lebih tepatnya
  \(O((|E| + |V|)\log |V|)\).
- Ruang: \(O(|V|)\) untuk `dist`, `parent`, dan `final`.

Untuk grid \(W \times H\), jumlah simpul maksimum adalah \(W \cdot H\) dan
jumlah sisi maksimum sekitar \(2WH\) karena setiap kotak hanya terhubung ke
empat tetangga (tanpa diagonal).

---

## 2.7 Antrean Prioritas

### 2.7.1 Peran dalam Dijkstra

Antrean prioritas memastikan simpul dengan perkiraan biaya terkecil selalu
diproses lebih dulu. Tanpa antrean ini, Dijkstra kehilangan jaminan bahwa
nilai yang sudah diambil bersifat final.

Operasi utama dan biayanya pada *binary heap*:

| Operasi | Biaya |
|---|---|
| `push` (masukkan) | \(O(\log n)\) |
| `pop` (ambil terkecil) | \(O(\log n)\) |
| `top` (lihat terkecil) | \(O(1)\) |
| `empty` | \(O(1)\) |

### 2.7.2 Antrean pada Pareto Dijkstra

Pareto Dijkstra mengantrekan **label**, bukan simpul. Setiap label memiliki
total empat kriteria. Karena aturan proyek melarang `class` dan fungsi di
dalam `struct`, urutan tidak dibuat dengan *functor*, melainkan dengan
`std::array<double, 4>` yang sudah dibandingkan secara **leksikografis** oleh
C++:

```cpp
using QueueItem = std::pair<std::array<double, 4>, int>;
std::priority_queue<QueueItem, std::vector<QueueItem>,
                    std::greater<QueueItem>> pq;
```

Arti leksikografis: bandingkan jarak lebih dulu; bila sama, bandingkan waktu;
lalu energi; lalu biaya. Dengan begitu, label dengan jarak terkecil keluar
lebih dulu, dan bila jaraknya seri, label yang lebih cepat yang didahulukan.

Kunci urutan dibuat oleh fungsi bantu:

```cpp
static std::array<double, 4> toArray(const CostVector& c) {
    return {c.distance, c.time, c.energy, c.cost};
}
```

---

## 2.8 Optimasi Multi-Kriteria dan Dominasi Pareto

### 2.8.1 Mengapa satu solusi tidak cukup

Misalkan dua rute memiliki total:

| Rute | Jarak | Waktu | Energi | Biaya |
|---|---:|---:|---:|---:|
| A (tol) | 11 km | 9,0 mnt | 960 Wh | Rp15.800 |
| B (tikus) | 11 km | 31,5 mnt | 1.610 Wh | Rp6.800 |

Rute A lebih cepat dan lebih hemat energi, tetapi lebih mahal. Rute B lebih
murah, tetapi lebih lambat dan lebih boros energi. Tidak ada dasar tunggal
untuk mengatakan salah satunya "terbaik" tanpa mengetahui preferensi
pengguna. Keduanya layak dipertahankan.

### 2.8.2 Definisi dominasi

Untuk dua vektor biaya \(a, b \in \mathbb{R}^4\):

**Definisi 1 (Dominasi kuat).** \(a\) **mendominasi** \(b\), ditulis
\(a \prec b\), jika

\[
\forall k \in \{1,2,3,4\}: a_k \le b_k
\quad \text{dan} \quad
\exists k \in \{1,2,3,4\}: a_k < b_k.
\]

Artinya: \(a\) tidak lebih buruk di semua kriteria dan lebih baik di minimal
satu kriteria.

**Definisi 2 (Dominasi lemah).** \(a\) **mendominasi lemah** \(b\), ditulis
\(a \preceq b\), jika

\[
\forall k \in \{1,2,3,4\}: a_k \le b_k.
\]

Dominasi lemah juga benar bila \(a = b\). Definisi ini dipakai untuk menolak
label yang sekadar sama atau kalah.

**Definisi 3 (Tidak saling mendominasi).** \(a\) dan \(b\) **tidak saling
mendominasi** bila masing-masing unggul di setidaknya satu kriteria. Keduanya
harus disimpan.

### 2.8.3 Contoh kasus

| Kasus | Hasil |
|---|---|
| \(A=(1,1,1,1)\), \(B=(2,2,2,2)\) | \(A\) mendominasi \(B\); \(B\) dibuang |
| \(A=(1,5,1,1)\), \(B=(2,2,2,2)\) | Tidak saling mendominasi; keduanya disimpan |
| \(A=(3,3,3,3)\), \(B=(3,3,3,3)\) | Sama persis; cukup simpan satu |
| \(A=(1,2,3,4)\), \(B=(1,2,3,4)\) | `dominates` salah, `weaklyDominates` benar |

### 2.8.4 Himpunan Pareto-optimal

Sebuah lintasan disebut **Pareto-optimal** bila tidak ada lintasan lain yang
mendominasinya. Kumpulan semua lintasan Pareto-optimal disebut **Pareto
frontier** atau himpunan solusi non-dominan.

Pada contoh `tiny_10x10.txt` dari titik \((4,1)\) ke \((4,8)\), Pareto
frontier berisi tepat tiga rute:

| Rute | Julukan | Jarak | Waktu | Energi | Biaya |
|---|---|---:|---:|---:|---:|
| 1 | Terpendek, Paling Hemat Energi | 7 km | 10,5 mnt | 935 Wh | Rp7.100 |
| 2 | Tercepat | 11 km | 9,0 mnt | 960 Wh | Rp15.800 |
| 3 | Termurah | 11 km | 31,5 mnt | 1.610 Wh | Rp6.800 |

Rute memutar 15 km / 37,5 mnt / 2.010 Wh / Rp10.200 **tidak muncul** karena
didominasi rute 3 (lebih jauh, lebih lambat, lebih boros, dan lebih mahal).

### 2.8.5 Toleransi bilangan desimal

Perhitungan memakai `double`, sehingga dua angka yang secara matematis sama
bisa berbeda sangat kecil. Proyek ini memakai:

```cpp
const double EPSILON = 1e-9;
```

Perbandingan dilakukan dengan toleransi tersebut, misalnya
`a > b + EPSILON` berarti "benar-benar lebih besar". Tanpa toleransi, label
yang seharusnya identik bisa dianggap berbeda dan jumlah label membengkak.

---

## 2.9 Dari Dijkstra ke Pareto Dijkstra

### 2.9.1 Label

Pada Dijkstra biasa, satu simpul menyimpan satu nilai terbaik. Pada Pareto
Dijkstra, satu simpul boleh menyimpan **banyak label**. Satu label berisi:

- `nodeId` — simpul pemilik label;
- `totalCost` — total empat kriteria dari titik awal;
- `parentLabel` — indeks label sebelumnya di `pool`;
- `alive` — status hidup/mati.

Semua label disimpan dalam satu `std::vector<Label> pool`. Untuk memudahkan
pencarian label per simpul, dipakai `labelsAt[node]` yang berisi indeks-indeks
label milik simpul tersebut.

### 2.9.2 Aturan penyaringan

Saat label baru \(c\) akan dimasukkan ke simpul \(v\):

1. Jika ada label hidup di \(v\) yang **mendominasi lemah** \(c\), tolak \(c\).
2. Jika \(v\) bukan tujuan dan ada label hidup di tujuan yang mendominasi
   lemah \(c\), tolak \(c\) (pruning terhadap rute yang sudah sampai).
3. Tandai mati semua label di \(v\) yang didominasi kuat oleh \(c\).
4. Simpan \(c\) sebagai label baru dan masukkan ke antrean prioritas.

Aturan 1 dan 3 adalah inti penyaringan Pareto. Aturan 2 adalah optimasi
tambahan: memperluas label yang sudah kalah dari rute tujuan tidak akan
pernah menghasilkan rute baru yang lebih baik, karena semua biaya hanya
bertambah.

### 2.9.3 Mengapa penyaringan aman

Misalkan label \(a\) mendominasi label \(b\) di simpul \(v\). Untuk
melanjutkan keduanya melalui lintasan sisa \(R\) yang sama, biaya akhir
menjadi \(a + C(R)\) dan \(b + C(R)\). Karena penjumlahan mempertahankan
urutan komponen dan semua bobot tidak negatif, \(a + C(R)\) tetap mendominasi
\(b + C(R)\). Jadi \(b\) boleh dibuang lebih awal tanpa memengaruhi hasil
akhir. Inilah alasan utama bobot negatif tidak diperbolehkan.

### 2.9.4 Perbedaan ringkas

| Aspek | Dijkstra biasa | Pareto Dijkstra |
|---|---|---|
| Nilai per simpul | satu jarak | banyak label |
| Kunci antrean | satu bilangan | vektor empat kriteria |
| Pembanding | `<` | dominasi Pareto |
| Hasil | satu rute | himpunan rute non-dominan |
| Kompleksitas | polinomial | dapat tumbuh sangat besar |

---

## 2.10 Kompleksitas dan Batas Memori

Misalkan \(L\) adalah jumlah label yang pernah dibuat, \(V\) jumlah simpul,
dan \(E\) jumlah sisi.

- Setiap label yang diproses memeriksa semua edge keluar simpulnya.
- Pencarian label pembanding di satu simpul memeriksa label hidup di simpul
  tersebut.
- Operasi antrean berbiaya \(O(\log L)\).

Secara garis besar, biaya waktu bergantung pada banyaknya label dan derajat
simpul. Pada kasus terburuk, jumlah lintasan Pareto-optimal dapat tumbuh
**eksponensial** terhadap panjang lintasan, sehingga Pareto Dijkstra tidak
memiliki batas polinomial yang sama dengan Dijkstra biasa. Karena itu:

- `MAX_LABELS = 4.000.000` dipakai sebagai pengaman memori;
- bila batas tercapai, pencarian berhenti dan `SearchStats.truncated`
  di-set `true`;
- hasil yang sudah ditemukan tetap dilaporkan, disertai peringatan.

Untuk peta uji 100×100, jumlah label yang benar-benar dibuat jauh lebih kecil
daripada batas tersebut. Angka pastinya dicatat pada tugas pengujian manual
(F2-19).

---

## 2.11 Ringkasan Bab

1. Dijkstra menyelesaikan lintasan terpendek satu kriteria dengan
   *label-setting* dan antrean prioritas.
2. Pada masalah empat kriteria, solusi terbaik tidak tunggal; digunakan
   konsep **dominasi Pareto** untuk menyaring solusi yang kalah.
3. Pareto Dijkstra menyimpan banyak label per simpul dan menyaring label
   yang didominasi sambil menjelajah.
4. Penyaringan aman karena semua bobot tidak negatif dan penjumlahan
   mempertahankan dominasi.
5. Toleransi `EPSILON` diperlukan untuk perbandingan bilangan desimal.
6. Biaya komputasi dapat tumbuh sangat besar; `MAX_LABELS` menjadi pengaman.

---

## Daftar Rujukan

- Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009).
  *Introduction to Algorithms* (3rd ed.). MIT Press.
- Dijkstra, E. W. (1959). A note on two problems in connexion with graphs.
  *Numerische Mathematik, 1*, 269–271.
- Ehrgott, M. (2005). *Multicriteria Optimization* (2nd ed.). Springer.
- Martins, E. Q. V. (1984). On a multicriteria shortest path problem.
  *European Journal of Operational Research, 16*(2), 236–245.
