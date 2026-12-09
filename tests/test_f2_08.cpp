#include <cassert>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "cost.h"
#include "generator.h"
#include "graph.h"
#include "pareto.h"

static bool dekat(double a, double b) {
  return std::fabs(a - b) < EPSILON;
}

static bool samaCost(const CostVector& v, double d, double t, double e,
                     double c) {
  return dekat(v.distance, d) && dekat(v.time, t) && dekat(v.energy, e) &&
         dekat(v.cost, c);
}

// Jumlah ulang harga semua kotak yang dimasuki sepanjang jalur rute.
// Dipakai untuk memastikan totalCost memang hasil penjumlahan, bukan angka
// yang kebetulan cocok.
static CostVector rekonstruksiCost(const GridMap& map,
                                   const std::vector<int>& path) {
  CostVector total = zeroCost();
  for (size_t i = 1; i < path.size(); ++i) {
    int row = -1;
    int col = -1;
    idToCell(map, path[i], row, col);
    assert(row >= 0 && col >= 0);
    total = addCost(total, getStepCost(map.cells[row][col]));
  }
  return total;
}

// Cek satu rute: titik awal, titik tujuan, dan total biayanya.
static void cekRute(const GridMap& map, const Graph& graph,
                    const RouteResult& route, int startId, int goalId,
                    double d, double t, double e, double c) {
  assert(!route.path.empty());
  assert(route.path.front() == startId);
  assert(route.path.back() == goalId);
  assert(samaCost(route.totalCost, d, t, e, c));
  assert(samaCost(rekonstruksiCost(map, route.path), d, t, e, c));

  // Setiap langkah harus berupa edge yang benar-benar ada di graf.
  for (size_t i = 1; i < route.path.size(); ++i) {
    bool ketemu = false;
    for (const Edge& edge : graph.adjList[route.path[i - 1]]) {
      if (edge.to == route.path[i]) {
        ketemu = true;
        break;
      }
    }
    assert(ketemu);
  }
}

int main() {
  // ============================================================
  // 1. Kasus resmi Bagian 4.6: tiny_10x10 dari (4,1) ke (4,8)
  // ============================================================
  GridMap map;
  assert(loadMap("maps/tiny_10x10.txt", map));

  Graph graph;
  buildGraph(map, graph);

  const int startId = cellToId(map, 4, 1); // id 41
  const int goalId = cellToId(map, 4, 8);  // id 48
  assert(startId == 41);
  assert(goalId == 48);

  SearchStats stats;
  std::vector<RouteResult> routes = paretoDijkstra(graph, startId, goalId, stats);

  // Tepat 3 rute Pareto-optimal, sudah terurut dari jarak terkecil.
  assert(routes.size() == 3);

  // Rute 1: jalur tengah (arteri + tanjakan).
  cekRute(map, graph, routes[0], startId, goalId, 7.0, 10.5, 935.0, 7100.0);
  // Rute 2: jalur atas (tol).
  cekRute(map, graph, routes[1], startId, goalId, 11.0, 9.0, 960.0, 15800.0);
  // Rute 3: jalur bawah (jalan tikus).
  cekRute(map, graph, routes[2], startId, goalId, 11.0, 31.5, 1610.0, 6800.0);

  // Rute "jalan tikus lalu memutar lewat jalan kampung"
  // (15 km, 37,5 mnt, 2.010 Wh, Rp10.200) tidak boleh muncul karena didominasi.
  for (const RouteResult& route : routes) {
    assert(!dekat(route.totalCost.distance, 15.0));
    assert(!dekat(route.totalCost.cost, 10200.0));
  }

  // Tidak ada rute yang didominasi rute lain (sifat Pareto-optimal).
  for (size_t i = 0; i < routes.size(); ++i) {
    for (size_t j = 0; j < routes.size(); ++j) {
      if (i == j) {
        continue;
      }
      assert(!dominates(routes[i].totalCost, routes[j].totalCost));
    }
  }

  // Statistik pencarian masuk akal dan pencarian tidak terpotong.
  assert(!stats.truncated);
  assert(stats.labelsCreated > 0);
  assert(stats.labelsPruned > 0);
  assert(stats.labelsCreated > stats.labelsPruned);
  assert(stats.timeMs >= 0.0);

  // ============================================================
  // 2. Awal sama dengan tujuan: satu rute berisi satu kotak, biaya nol
  // ============================================================
  SearchStats statsSame;
  std::vector<RouteResult> sama =
      paretoDijkstra(graph, startId, startId, statsSame);
  assert(sama.size() == 1);
  assert(sama[0].path.size() == 1);
  assert(sama[0].path[0] == startId);
  assert(samaCost(sama[0].totalCost, 0.0, 0.0, 0.0, 0.0));

  // ============================================================
  // 3. Tidak ada jalur: dua sisi terpisah rintangan
  // ============================================================
  GridMap terpisah;
  assert(loadMap("maps/uji_c_terpisah_8x6.txt", terpisah));
  Graph graphTerpisah;
  buildGraph(terpisah, graphTerpisah);

  SearchStats statsTerpisah;
  std::vector<RouteResult> tidakAda =
      paretoDijkstra(graphTerpisah, cellToId(terpisah, 1, 1),
                     cellToId(terpisah, 1, 6), statsTerpisah);
  assert(tidakAda.empty());
  assert(statsTerpisah.labelsCreated > 0); // sudah mencoba menjelajah
  assert(!statsTerpisah.truncated);

  // ============================================================
  // 4. Id di luar graf: ditolak tanpa crash
  // ============================================================
  SearchStats statsSalah;
  assert(paretoDijkstra(graph, -1, goalId, statsSalah).empty());
  assert(statsSalah.labelsCreated == 0);

  assert(paretoDijkstra(graph, startId, graph.numNodes, statsSalah).empty());
  assert(statsSalah.labelsCreated == 0);

  // Rintangan tidak punya edge sama sekali: sebagai titik awal tidak bisa
  // menjelajah, sebagai tujuan tidak ada edge yang menuju ke sana. Pemeriksaan
  // "kotak rintangan" yang memberi pesan ke pengguna dilakukan menu (F2-12)
  // memakai GridMap + isWalkable; di sini cukup hasilnya kosong, tidak crash.
  assert(paretoDijkstra(graph, 0, goalId, statsSalah).empty());
  assert(paretoDijkstra(graph, startId, 0, statsSalah).empty());

  // Graf kosong juga aman.
  Graph graphKosong;
  graphKosong.numNodes = 0;
  assert(paretoDijkstra(graphKosong, 0, 0, statsSalah).empty());

  // ============================================================
  // 5. Peta jalur lurus: hanya ada satu rute (tidak ada pilihan)
  // ============================================================
  GridMap lurus;
  lurus.width = 5;
  lurus.height = 1;
  lurus.cells = {"AAAAA"};
  Graph graphLurus;
  buildGraph(lurus, graphLurus);

  SearchStats statsLurus;
  std::vector<RouteResult> satuRute =
      paretoDijkstra(graphLurus, cellToId(lurus, 0, 0), cellToId(lurus, 0, 4),
                     statsLurus);
  assert(satuRute.size() == 1);
  assert(satuRute[0].path.size() == 5);
  // 4 kotak arteri dimasuki: 4 km, 4 menit, 380 Wh, Rp4.400.
  assert(samaCost(satuRute[0].totalCost, 4.0, 4.0, 380.0, 4400.0));

  // ============================================================
  // 6. Dua jalur: satu murah-lambat, satu mahal-cepat -> dua-duanya Pareto
  // ============================================================
  // Baris 0 = tol (mahal, cepat), baris 1 = jalan tikus (murah, lambat).
  GridMap dua;
  dua.width = 4;
  dua.height = 2;
  dua.cells = {"TTTT", "SSSS"};
  Graph graphDua;
  buildGraph(dua, graphDua);

  const int duaStart = cellToId(dua, 0, 0);
  const int duaGoal = cellToId(dua, 1, 3);

  SearchStats statsDua;
  std::vector<RouteResult> duaRute =
      paretoDijkstra(graphDua, duaStart, duaGoal, statsDua);

  // Turun di kolom 0, 1, 2, atau 3 menghasilkan 4 rute; semuanya 4 km tetapi
  // saling tidak mendominasi (makin banyak tol = makin cepat & mahal).
  assert(duaRute.size() == 4);

  // Paling cepat: 3 kotak tol + 1 kotak tikus.
  cekRute(dua, graphDua, duaRute[0], duaStart, duaGoal, 4.0, 5.25, 405.0,
          5100.0);
  // Paling murah: 4 kotak tikus.
  cekRute(dua, graphDua, duaRute[3], duaStart, duaGoal, 4.0, 12.0, 600.0,
          2400.0);

  // Tetap memenuhi sifat Pareto-optimal.
  for (size_t i = 0; i < duaRute.size(); ++i) {
    for (size_t j = 0; j < duaRute.size(); ++j) {
      if (i != j) {
        assert(!dominates(duaRute[i].totalCost, duaRute[j].totalCost));
      }
    }
  }

  std::cout << "Semua test F2-08 lolos\n";
  return 0;
}
