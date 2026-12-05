#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <vector>

// ============================================================
// CostVector: menyimpan 4 kriteria biaya satu langkah
// ============================================================
struct CostVector {
  double distance; // km
  double time;     // menit
  double energy;   // Wh
  double cost;     // Rupiah
};

// ============================================================
// GridMap: merepresentasikan peta sebagai grid
// ============================================================
struct GridMap {
  int width;                      // jumlah kolom
  int height;                     // jumlah baris
  std::vector<std::string> cells; // cells[baris][kolom] = huruf kotak
};

// ============================================================
// Karakter resmi jenis kotak (DIKUNCI - F1-03)
// # = Rintangan
// . = Jalan biasa
// T = Jalan tol
// A = Jalan arteri
// K = Jalan kampung
// S = Jalan tikus (sempit)
// U = Tanjakan
// ============================================================

// ============================================================
// Bobot final per jenis kotak (DIKUNCI oleh Lead - F1-03)
// ============================================================

// Jalan biasa (.)
const double COST_NORMAL_DISTANCE = 1.0;
const double COST_NORMAL_TIME = 1.5;
const double COST_NORMAL_ENERGY = 110.0;
const double COST_NORMAL_COST = 800.0;

// Jalan tol (T)
const double COST_TOLL_DISTANCE = 1.0;
const double COST_TOLL_TIME = 0.75;
const double COST_TOLL_ENERGY = 85.0;
const double COST_TOLL_COST = 1500.0;

// Jalan arteri (A)
const double COST_ARTERI_DISTANCE = 1.0;
const double COST_ARTERI_TIME = 1.0;
const double COST_ARTERI_ENERGY = 95.0;
const double COST_ARTERI_COST = 1100.0;

// Jalan kampung (K)
const double COST_KAMPUNG_DISTANCE = 1.0;
const double COST_KAMPUNG_TIME = 2.4;
const double COST_KAMPUNG_ENERGY = 130.0;
const double COST_KAMPUNG_COST = 700.0;

// Jalan tikus / sempit (S)
const double COST_TIKUS_DISTANCE = 1.0;
const double COST_TIKUS_TIME = 3.0;
const double COST_TIKUS_ENERGY = 150.0;
const double COST_TIKUS_COST = 600.0;

// Tanjakan (U)
const double COST_TANJAKAN_DISTANCE = 1.0;
const double COST_TANJAKAN_TIME = 2.0;
const double COST_TANJAKAN_ENERGY = 180.0;
const double COST_TANJAKAN_COST = 1000.0;

// ============================================================
// Konstanta Fase 2 (F2-01)
// ============================================================

// Indeks kriteria pada CostVector: 0 jarak, 1 waktu, 2 energi, 3 biaya.
const int NUM_CRITERIA = 4;

// Toleransi perbandingan angka desimal (mis. 1.0 + 2.0 == 3.0).
const double EPSILON = 1e-9;

// Pengaman memori: pencarian berhenti bila label melewati batas ini.
const long long MAX_LABELS = 4000000;

// ============================================================
// Edge: satu tetangga beserta harga masuk ke kotak tujuannya
// ============================================================
struct Edge {
  int to;             // id kotak tujuan
  CostVector weight;  // harga masuk ke kotak tujuan
};

// ============================================================
// Graph: peta yang sudah diubah menjadi adjacency list
// ============================================================
struct Graph {
  int numNodes;                           // jumlah simpul = lebar * tinggi
  std::vector<std::vector<Edge>> adjList; // adjList[id] = daftar tetangga
};

// ============================================================
// Label: satu catatan perjalanan sampai sebuah kotak
// ============================================================
struct Label {
  int nodeId;           // kotak pemilik label
  CostVector totalCost; // total empat angka sampai kotak ini
  int parentLabel;      // indeks label sebelumnya di pool, -1 untuk titik awal
  bool alive;           // false bila sudah dibuang karena kalah
};

// ============================================================
// RouteResult: satu rute lengkap yang siap ditampilkan
// ============================================================
struct RouteResult {
  std::vector<int> path; // urutan id kotak dari awal sampai tujuan
  CostVector totalCost;  // total empat angka sepanjang rute
  std::string nickname;  // contoh: Tercepat, Termurah
};

// ============================================================
// SearchStats: statistik dan status satu pencarian
// ============================================================
struct SearchStats {
  long long labelsCreated; // jumlah label yang pernah dibuat
  long long labelsPruned;  // jumlah label yang dibuang karena didominasi
  double timeMs;           // waktu pencarian dalam milidetik
  bool truncated;          // true bila berhenti karena melewati MAX_LABELS
};

#endif // TYPES_H
