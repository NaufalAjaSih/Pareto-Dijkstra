#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

#include "cost.h"
#include "dijkstra.h"
#include "generator.h"
#include "graph.h"

static bool dekat(double a, double b) {
  return std::fabs(a - b) < EPSILON;
}

static bool samaCost(const CostVector& v, double d, double t, double e,
                     double c) {
  return dekat(v.distance, d) && dekat(v.time, t) && dekat(v.energy, e) &&
         dekat(v.cost, c);
}

// Jumlah ulang harga semua kotak yang dimasuki sepanjang jalur.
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

// Setiap langkah harus benar-benar edge yang ada di graf.
static void cekJalurValid(const Graph& graph, const RouteResult& route,
                          int startId, int goalId) {
  assert(!route.path.empty());
  assert(route.path.front() == startId);
  assert(route.path.back() == goalId);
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
  // 1. tiny_10x10: tiap kriteria menghasilkan rute pembanding yang benar
  // ============================================================
  GridMap map;
  assert(loadMap("maps/tiny_10x10.txt", map));

  Graph graph;
  buildGraph(map, graph);

  const int startId = cellToId(map, 4, 1); // 41
  const int goalId = cellToId(map, 4, 8);  // 48
  assert(startId == 41);
  assert(goalId == 48);

  // Kriteria 0 (jarak) -> rute tengah, sama dengan rute Pareto 1.
  RouteResult jarak = dijkstraSingle(graph, startId, goalId, 0);
  cekJalurValid(graph, jarak, startId, goalId);
  assert(samaCost(jarak.totalCost, 7.0, 10.5, 935.0, 7100.0));
  assert(samaCost(rekonstruksiCost(map, jarak.path), 7.0, 10.5, 935.0, 7100.0));

  // Kriteria 1 (waktu) -> rute tol, sama dengan rute Pareto 2.
  RouteResult waktu = dijkstraSingle(graph, startId, goalId, 1);
  cekJalurValid(graph, waktu, startId, goalId);
  assert(samaCost(waktu.totalCost, 11.0, 9.0, 960.0, 15800.0));
  assert(samaCost(rekonstruksiCost(map, waktu.path), 11.0, 9.0, 960.0, 15800.0));

  // Kriteria 2 (energi) -> rute tengah, sama dengan rute Pareto 1.
  RouteResult energi = dijkstraSingle(graph, startId, goalId, 2);
  cekJalurValid(graph, energi, startId, goalId);
  assert(samaCost(energi.totalCost, 7.0, 10.5, 935.0, 7100.0));

  // Kriteria 3 (biaya) -> rute jalan tikus, sama dengan rute Pareto 3.
  RouteResult biaya = dijkstraSingle(graph, startId, goalId, 3);
  cekJalurValid(graph, biaya, startId, goalId);
  assert(samaCost(biaya.totalCost, 11.0, 31.5, 1610.0, 6800.0));
  assert(samaCost(rekonstruksiCost(map, biaya.path), 11.0, 31.5, 1610.0,
                  6800.0));

  // ============================================================
  // 2. Awal sama dengan tujuan: satu kotak, biaya nol
  // ============================================================
  RouteResult sama = dijkstraSingle(graph, startId, startId, 0);
  assert(sama.path.size() == 1);
  assert(sama.path[0] == startId);
  assert(samaCost(sama.totalCost, 0.0, 0.0, 0.0, 0.0));

  // ============================================================
  // 3. Tidak ada jalur: dua area terpisah rintangan
  // ============================================================
  GridMap terpisah;
  assert(loadMap("maps/uji_c_terpisah_8x6.txt", terpisah));
  Graph graphTerpisah;
  buildGraph(terpisah, graphTerpisah);

  RouteResult tidakAda = dijkstraSingle(
      graphTerpisah, cellToId(terpisah, 1, 1), cellToId(terpisah, 1, 6), 0);
  assert(tidakAda.path.empty());
  assert(samaCost(tidakAda.totalCost, 0.0, 0.0, 0.0, 0.0));

  // ============================================================
  // 4. Input tidak valid: kriteria atau id di luar rentang
  // ============================================================
  assert(dijkstraSingle(graph, startId, goalId, -1).path.empty());
  assert(dijkstraSingle(graph, startId, goalId, NUM_CRITERIA).path.empty());
  assert(dijkstraSingle(graph, -1, goalId, 0).path.empty());
  assert(dijkstraSingle(graph, startId, graph.numNodes, 0).path.empty());

  Graph graphKosong;
  graphKosong.numNodes = 0;
  assert(dijkstraSingle(graphKosong, 0, 0, 0).path.empty());

  // ============================================================
  // 5. Peta jalur lurus: hanya ada satu jalur
  // ============================================================
  GridMap lurus;
  lurus.width = 5;
  lurus.height = 1;
  lurus.cells = {"AAAAA"};
  Graph graphLurus;
  buildGraph(lurus, graphLurus);

  RouteResult satu =
      dijkstraSingle(graphLurus, cellToId(lurus, 0, 0), cellToId(lurus, 0, 4), 0);
  assert(satu.path.size() == 5);
  assert(samaCost(satu.totalCost, 4.0, 4.0, 380.0, 4400.0));

  std::cout << "Semua test F2-07 lolos\n";
  return 0;
}
