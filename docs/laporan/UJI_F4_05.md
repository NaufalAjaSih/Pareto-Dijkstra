# Uji Manual F4-05 — Hitung Otomatis di Web

## Lingkungan

- Server: `python3 tools/serve_web.py --port 8000 --binary ./build/pareto-dijkstra`
- Browser: Chromium, viewport 1000×700
- Peta: `maps/map_01.txt` (otomatis dimuat saat halaman dibuka)
- Backend: binary C++ melalui `GET /api/calculate` dan opsi `--json`

## Skenario dan hasil

### 1. Hitung otomatis setelah start dan goal terisi

1. Buka `http://localhost:8000/`.
2. Klik **Set Start**, lalu klik sel **(50, 20)** di peta.
3. Klik **Set Goal**, lalu klik sel **(50, 22)**.

Hasil yang teramati:

- Badge hasil: **Siap** (`data-kind="ok"`).
- Meta hasil: `api/calculate · status ok`, peta `maps/map_01.txt` (100×100),
  awal `(50, 20)` → tujuan `(50, 22)`, **1 rute**, 4 pembanding,
  hanya Pareto: 0, 7 label dibuat.
- Tabel rute: 1 baris **Rute 1**, 2 langkah, jarak 2, waktu 6 mnt,
  energi 300, biaya Rp1.200.
- Rute aktif tersorot kuning melalui `drawRouteHighlight()`; rute 1 adalah
  satu-satunya rute, sehingga tidak ada pilihan sorotan lain.
- Tanpa peringatan.

Alur yang dipakai: klik titik memanggil `calculateEndpoints()`, yang mengirim
GET ke `/api/calculate` dengan `map`, `start`, dan `goal` dalam format
`baris,kolom`. Respon divalidasi oleh `validateResult()` dan
`compareResultWithMap()` yang sama dengan pemuatan `result.json`, lalu
ditampilkan oleh `renderResult()`, `renderRouteTable()`, `renderTradeoff()`,
dan `renderComparison()`.

### 2. Mengganti titik menghasilkan hasil baru

Masih dengan goal `(50, 22)`, klik **Set Start** lalu sel **(50, 15)**.

Hasil yang teramati:

- Badge hasil: **Siap**.
- Meta: awal `(50, 15)` → tujuan `(50, 22)`.
- Tabel rute: 1 rute, **7 langkah**, jarak 7, waktu 21 mnt, energi 1.050,
  biaya Rp4.200; 32 label dibuat.
- Konfirmasi: hasil berubah tanpa menyentuh terminal atau CLI.

### 3. Server tidak terjangkau

Uji pengaman dengan mengubah `window.fetch` di browser agar selalu gagal,
 lalu mengubah start ke `(50, 10)` dan goal `(50, 22)`.

Hasil yang teramati:

- Badge hasil: **Gagal menghitung**.
- Meta: `api/calculate · Gagal menghitung`.
- Peringatan: “Tidak dapat terhubung ke server. Pastikan
  `tools/serve_web.py` berjalan. (Failed to fetch)”.
- Tabel rute dibersihkan (0 baris), sehingga hasil lama tidak tersisa.

Setelah `fetch` dipulihkan, start diubah ke `(50, 20)` dan goal `(50, 22)`:
badge kembali **Siap**, 1 rute, 2 langkah. Pemulihan berjalan normal.

## Catatan

- F4-05 memakai token `calculationRequestId` agar respons dari permintaan
  lama tidak menimpa hasil baru bila pengguna mengganti titik dengan cepat.
- Status keadaan saat menunggu masih sederhana: badge **Menghitung…** dan
  meta `api/calculate · Menghitung rute Pareto di server C++…`.
- F4-06 akan memperkaya indikator loading dan pesan error, termasuk kasus
  `no_route`, `truncated`, peta tidak diizinkan, dan server benar-benar
  mati (bukan sekadar fetch gagal).
- Mode `file://` akan menampilkan pesan untuk menjalankan `tools/serve_web.py`
  dan membuka `http://localhost:8000`, karena `file://` tidak bisa memanggil
  endpoint API.