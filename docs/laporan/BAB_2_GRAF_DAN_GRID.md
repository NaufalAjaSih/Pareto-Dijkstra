# BAB 2 — Landasan Teori: Graf dan Representasi Grid

> **Status:** draft untuk tugas **F1-15** (bagian awal Bab 2).
> **Kelanjutan:** Bagian 2.5 dan seterusnya ada di
> `docs/laporan/BAB_2_LANJUTAN.md` (tugas F2-18).
> **Acuan implementasi:** `src/types.h`, `src/graph.cpp`, `src/generator.cpp`,
> `src/generator.h`.

---

## 2.1 Definisi Graf

Sebuah **graf** dinyatakan sebagai pasangan

\[
G = (V, E),
\]

dengan \(V\) himpunan simpul (*vertex*) dan \(E\) himpunan sisi (*edge*).
Pada graf berarah, sisi ditulis sebagai pasangan terurut \((u, v)\) yang
berarti perpindahan dari \(u\) ke \(v\). Jika setiap sisi memiliki bobot,
graf disebut **graf berbobot**.

Sebuah **lintasan** dari \(s\) ke \(t\) adalah barisan simpul

\[
P = (v_0, v_1, \dots, v_k), \qquad v_0 = s,\ v_k = t,
\]

dengan setiap \((v_{i-1}, v_i) \in E\). Panjang lintasan adalah banyaknya
sisi yang dilalui, sedangkan **biaya lintasan** adalah jumlah bobot
sisi-sisinya:

\[
C(P) = \sum_{i=1}^{k} w(v_{i-1}, v_i).
\]

Pada proyek ini, bobot bukan bilangan tunggal, melainkan vektor empat
kriteria:

\[
w(e) = \big(w_{\text{jarak}},\ w_{\text{waktu}},\ w_{\text{energi}},\ w_{\text{biaya}}\big).
\]

Konsekuensinya, perbandingan dua lintasan tidak selalu menghasilkan satu
pemenang. Pembahasan perbandingan tersebut dimulai pada Bagian 2.8.

---

## 2.2 Representasi Grid sebagai Graf

### 2.2.1 Simpul dan sisi

Peta kota direpresentasikan sebagai grid berukuran \(W \times H\). Setiap
kotak yang **bisa dilewati** menjadi satu simpul. Dua kotak yang bersebelahan
secara horizontal atau vertikal dihubungkan oleh satu sisi. Kotak rintangan
(`#`) tidak menjadi simpul sehingga tidak dapat dilewati.

Aturan representasi:

1. **Gerak empat arah** — atas, bawah, kiri, kanan.
2. **Tanpa diagonal** — kotak yang hanya bersentuhan di sudut tidak
   dihubungkan.
3. **Simpul hanya untuk kotak jalan** — rintangan tidak punya simpul maupun
   sisi.
4. **Bobot sisi ditentukan kotak tujuan** — dijelaskan pada Bagian 2.4.

### 2.2.2 Pemetaan indeks

Setiap kotak diberi id unik:

\[
\text{id} = \text{baris} \times W + \text{kolom}.
\]

Kebalikannya:

\[
\text{baris} = \left\lfloor \frac{\text{id}}{W} \right\rfloor,
\qquad
\text{kolom} = \text{id} \bmod W.
\]

Contoh pada peta \(12 \times 6\): kotak \((1, 3)\) memiliki id
\(1 \cdot 12 + 3 = 15\). Pemetaan ini memungkinkan graf disimpan sebagai
`std::vector` berindeks id tanpa struktur tambahan.

### 2.2.3 Contoh peta

Peta uji \(12 \times 6\) berikut dipakai pada spesifikasi:

```text
12 6
############
#..TTTTTT..#
#.##....##.#
#K#......#.#
#KKKKKKKU..#
############
```

Kotak `#` adalah rintangan; `.`, `T`, `K`, dan `U` adalah kotak yang bisa
dilewati. Setiap kotak jalan memiliki paling banyak empat tetangga.

### 2.2.4 Ukuran graf

Untuk grid \(W \times H\):

- Jumlah simpul maksimum: \(|V| \le W \cdot H\).
- Jumlah sisi tak berarah maksimum: \(|E| \le 2WH\), karena setiap kotak
  memiliki paling banyak empat tetangga dan setiap pasangan dihitung satu
  kali.
- Jika sisi berarah dihitung dua arah, jumlah entri adjacency list maksimum
  adalah \(4WH\).

Pada peta 100×100, terdapat 10.000 kotak, tetapi hanya **2.582 kotak**
(25,82%) yang bisa dilewati. Sisanya, 7.418 kotak (74,18%), adalah rintangan.

---

## 2.3 Model Data dan Format Peta

### 2.3.1 Struktur `GridMap`

Peta disimpan dalam struktur sederhana:

```cpp
struct GridMap {
    int width;                      // jumlah kolom
    int height;                     // jumlah baris
    std::vector<std::string> cells; // cells[baris][kolom] = huruf kotak
};
```

Setiap karakter mewakili satu jenis kotak. Baris disimpan sebagai `string`
agar mudah dibaca, diperiksa panjangnya, dan dicetak kembali.

### 2.3.2 Format file peta

Seluruh peta memakai satu format teks:

```text
<lebar> <tinggi>
<baris ke-1, sepanjang lebar>
<baris ke-2, sepanjang lebar>
...
<baris ke-tinggi, sepanjang lebar>
```

Baris pertama berisi dua bilangan bulat: lebar lalu tinggi. Setelah itu
terdapat tepat `tinggi` baris, masing-masing sepanjang `lebar` karakter.

### 2.3.3 Tujuh jenis kotak dan bobotnya

Bobot setiap jenis kotak dikunci pada tugas F1-03. Satu kotak setara 1 km.

| Simbol | Jenis | Jarak (km) | Waktu (menit) | Energi (Wh) | Biaya (Rp) | Sifat |
|:---:|---|---:|---:|---:|---:|---|
| `#` | Rintangan | — | — | — | — | tidak bisa dilewati |
| `.` | Jalan biasa | 1,0 | 1,5 | 110 | 800 | seimbang |
| `T` | Jalan tol | 1,0 | 0,75 | 85 | 1.500 | cepat & hemat energi, mahal |
| `A` | Jalan arteri | 1,0 | 1,0 | 95 | 1.100 | seimbang |
| `K` | Jalan kampung | 1,0 | 2,4 | 130 | 700 | murah, lambat |
| `S` | Jalan tikus | 1,0 | 3,0 | 150 | 600 | termurah, terlama |
| `U` | Tanjakan | 1,0 | 2,0 | 180 | 1.000 | boros energi |

Angka-angka tersebut merupakan **asumsi tim** yang dirancang agar muncul
*trade-off* nyata antar kriteria. Misalnya, tol unggul di waktu dan energi
tetapi mahal, sedangkan jalan tikus unggul di biaya tetapi lambat dan boros
energi.

### 2.3.4 Validasi peta

Fungsi `loadMap` menolak file yang tidak valid dan mengembalikan `false`
disertai pesan ke `stderr`. Kasus yang diperiksa:

1. file tidak dapat dibuka;
2. file kosong;
3. header bukan dua bilangan bulat;
4. lebar atau tinggi kurang dari atau sama dengan nol;
5. jumlah baris kurang dari `tinggi`;
6. panjang baris tidak sama dengan `lebar`;
7. terdapat karakter selain `# . T K U A S`.

Validasi dilakukan sebelum peta dipakai agar kesalahan format tidak
menyebabkan akses memori di luar batas atau hasil pencarian yang keliru.

### 2.3.5 Peta uji

Selain peta demo 100×100 (`maps/map_01.txt`), tersedia peta uji kecil:

| Berkas | Ukuran | Tujuan |
|---|---|---|
| `maps/uji_a_lurus_10x6.txt` | 10×6 | satu jalur lurus |
| `maps/uji_b_dua_jalur_10x7.txt` | 10×7 | dua jalur beda jenis (tol vs kampung) |
| `maps/uji_c_terpisah_8x6.txt` | 8×6 | dua area terpisah rintangan |
| `maps/tiny_10x10.txt` | 10×10 | acuan hasil rute pada Bagian 4.6 |

Tersedia pula beberapa file rusak untuk menguji validasi, misalnya header
bukan angka, dimensi tidak valid, jumlah baris kurang, panjang baris tidak
sama, dan karakter tidak dikenal.

---

## 2.4 Bobot Sisi, Arah Graf, dan Biaya Lintasan

### 2.4.1 Bobot ditentukan kotak tujuan

Saat berpindah dari kotak \(u\) ke kotak \(v\), biaya langkah adalah biaya
jenis kotak \(v\):

\[
w(u \to v) = \text{cost}(v).
\]

Kotak awal tidak dihitung; kotak tujuan dihitung. Aturan ini dipilih agar
total biaya sebuah rute sama dengan jumlah biaya semua kotak yang dimasuki.

Contoh: bergerak dari jalan biasa (`.`) ke jalan tol (`T`) lalu ke jalan
arteri (`A`) menghasilkan total:

\[
(1, 1{,}5, 110, 800) + (1, 0{,}75, 85, 1{.}500) + (1, 1, 95, 1{.}100)
= (3,\ 3{,}25,\ 290,\ 3{.}400).
\]

### 2.4.2 Graf berarah secara bobot

Karena bobot ditentukan oleh kotak tujuan, secara umum

\[
w(u \to v) = \text{cost}(v) \neq \text{cost}(u) = w(v \to u).
\]

Jadi graf diperlakukan sebagai **graf berarah berbobot**, meskipun hubungan
tetangganya sendiri simetris. Pada implementasi, setiap kotak jalan
memeriksa empat tetangganya dan menambahkan edge ke setiap tetangga yang
bisa dilewati. Bobot edge diambil dari jenis kotak tetangga tersebut.

### 2.4.3 Biaya lintasan

Untuk lintasan \(P = (v_0, v_1, \dots, v_k)\), total biaya adalah

\[
C(P) = \sum_{i=1}^{k} w(v_{i-1} \to v_i) \in \mathbb{R}_{\ge 0}^4.
\]

Semua komponen bobot tidak negatif. Sifat ini penting untuk algoritma
Dijkstra dan untuk keamanan penyaringan label pada Pareto Dijkstra: label
yang sudah kalah tidak akan berbalik menang setelah ditambah biaya
perjalanan berikutnya.

### 2.4.4 Menuju pembahasan berikutnya

Sampai di sini telah dijelaskan bagaimana peta menjadi graf berbobot empat
dimensi. Pertanyaan berikutnya adalah bagaimana membandingkan dua lintasan
yang sama-sama layak, bagaimana Dijkstra bekerja, dan bagaimana Pareto
Dijkstra menyaring kandidat. Pembahasan tersebut dilanjutkan pada
`docs/laporan/BAB_2_LANJUTAN.md`, mulai dari masalah lintasan terpendek
(Bagian 2.5) sampai kompleksitas dan batas memori (Bagian 2.10).

---

## Daftar Rujukan

- Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009).
  *Introduction to Algorithms* (3rd ed.). MIT Press.
- Dijkstra, E. W. (1959). A note on two problems in connexion with graphs.
  *Numerische Mathematik, 1*, 269–271.
- Ehrgott, M. (2005). *Multicriteria Optimization* (2nd ed.). Springer.
