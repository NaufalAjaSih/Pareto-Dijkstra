#include "selftest.h"

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "compare.h"
#include "cost.h"
#include "dijkstra.h"
#include "graph.h"
#include "pareto.h"
#include "types.h"

namespace {

// Penghitung hasil pemeriksaan. Hanya wadah data, tanpa fungsi di dalam struct.
struct Tally {
  int pass;
  int fail;
  int skip;
};

// Membuat GridMap dari daftar baris agar self-test tidak bergantung pada file.
GridMap makeMap(int width, const std::vector<std::string>& rows) {
  GridMap map;
  map.width = width;
  map.height = static_cast<int>(rows.size());
  map.cells = rows;
  return map;
}

// Mencatat satu pemeriksaan dan mencetak hasilnya.
void record(Tally& tally, bool ok, const std::string& name) {
  if (ok) {
    ++tally.pass;
    std::cout << "[PASS] " << name << "\n";
  } else {
    ++tally.fail;
    std::cout << "[FAIL] " << name << "\n";
  }
}

// Mencocokkan satu angka desimal dengan toleransi EPSILON.
bool almostEqual(double a, double b) {
  return std::fabs(a - b) <= EPSILON;
}

// Semua komponen CostVector bernilai nol.
bool isZeroCost(const CostVector& c) {
  return almostEqual(c.distance, 0.0) && almostEqual(c.time, 0.0) &&
         almostEqual(c.energy, 0.0) && almostEqual(c.cost, 0.0);
}

// ---------- F4-08: fungsi dominasi ----------
void testDominance(Tally& tally) {
  const bool dasar =
      dominates({1.0, 1.0, 1.0, 1.0}, {2.0, 2.0, 2.0, 2.0}) &&
      !dominates({2.0, 2.0, 2.0, 2.0}, {1.0, 1.0, 1.0, 1.0}) &&
      !dominates({1.0, 2.0, 3.0, 4.0}, {4.0, 3.0, 2.0, 1.0}) &&
      !dominates({1.0, 1.0, 1.0, 1.0}, {1.0, 1.0, 1.0, 1.0}) &&
      weaklyDominates({1.0, 1.0, 1.0, 1.0}, {1.0, 1.0, 1.0, 1.0}) &&
      !weaklyDominates({1.0, 2.0, 1.0, 1.0}, {1.0, 1.0, 1.0, 1.0});
  record(tally, dasar, "F4-08 dominasi dasar (6 kasus)");

  // Selisih di bawah EPSILON dianggap sama; di atas EPSILON dianggap berbeda.
  const bool batas =
      !dominates({1.0, 1.0, 1.0, 1.0}, {1.0 + 5e-10, 1.0, 1.0, 1.0}) &&
      weaklyDominates({1.0, 1.0, 1.0, 1.0},
                      {1.0 + 5e-10, 1.0, 1.0, 1.0}) &&
      dominates({1.0, 1.0, 1.0, 1.0}, {1.0 + 1e-8, 1.0, 1.0, 1.0}) &&
      !weaklyDominates({1.0 + 1e-8, 1.0, 1.0, 1.0},
                       {1.0, 1.0, 1.0, 1.0});
  record(tally, batas, "F4-08 batas EPSILON (4 kasus)");
}

// ---------- F4-09: kasus tepi ----------
void testEdgeCases(Tally& tally) {
  // Awal sama dengan tujuan: satu rute satu kotak dengan biaya nol.
  {
    const GridMap map = makeMap(3, {"...", "...", "..."});
    Graph graph;
    buildGraph(map, graph);
    const int id = cellToId(map, 1, 1);
    SearchStats stats;
    const std::vector<RouteResult> routes = paretoDijkstra(graph, id, id, stats);
    const bool ok = routes.size() == 1 && routes[0].path.size() == 1 &&
                    routes[0].path[0] == id && isZeroCost(routes[0].totalCost);
    record(tally, ok, "F4-09 awal sama dengan tujuan");
  }

  // Titik rintangan dan di luar peta tidak boleh dianggap bisa dilewati.
  {
    const GridMap map = makeMap(3, {"...", "###", "..."});
    const bool ok = !isWalkable(map, 1, 1) && !isWalkable(map, -1, 0) &&
                    !isWalkable(map, 3, 0) && !isWalkable(map, 0, -1) &&
                    isWalkable(map, 0, 0);
    record(tally, ok, "F4-09 titik rintangan / luar peta");
  }

  // Dua komponen terpisah: tujuan tidak bisa dicapai.
  {
    const GridMap map = makeMap(5, {"..#..", "..#..", "..#.."});
    Graph graph;
    buildGraph(map, graph);
    const int startId = cellToId(map, 0, 0);
    const int goalId = cellToId(map, 0, 4);
    SearchStats stats;
    const std::vector<RouteResult> routes =
        paretoDijkstra(graph, startId, goalId, stats);
    record(tally, routes.empty(), "F4-09 tidak ada jalur");
  }

  // Dua jalur dengan biaya sama persis harus menyisakan satu rute Pareto.
  {
    const GridMap map = makeMap(3, {"...", ".#.", "..."});
    Graph graph;
    buildGraph(map, graph);
    const int startId = cellToId(map, 0, 0);
    const int goalId = cellToId(map, 2, 2);
    SearchStats stats;
    const std::vector<RouteResult> routes =
        paretoDijkstra(graph, startId, goalId, stats);
    record(tally, routes.size() == 1, "F4-09 dua rute bernilai identik");
  }
}

// ---------- F4-10: pembanding Dijkstra biasa ----------
void testDijkstraComparison(Tally& tally) {
  // Peta tiny_10x10 ditanam di kode agar --test tidak butuh file peta.
  const GridMap map =
      makeMap(10, {"##########", "##########", "#TTTTTTTT#", "#T######T#",
                   "#AAUAUAU.#", "#S######S#", "#SSSSSSSS#", "#S######K#",
                   "#KKKKKKKK#", "##########"});
  Graph graph;
  buildGraph(map, graph);

  const int startId = cellToId(map, 4, 1);
  const int goalId = cellToId(map, 4, 8);

  SearchStats stats;
  const std::vector<RouteResult> routes =
      paretoDijkstra(graph, startId, goalId, stats);

  bool semuaTerwakili = routes.size() == 3;
  std::vector<RouteResult> singles;
  singles.reserve(NUM_CRITERIA);
  for (int criterion = 0; criterion < NUM_CRITERIA && semuaTerwakili;
       ++criterion) {
    const RouteResult single =
        dijkstraSingle(graph, startId, goalId, criterion);
    if (single.path.empty() || findMatchingRoute(single, routes) == 0) {
      semuaTerwakili = false;
    } else {
      singles.push_back(single);
    }
  }

  // Ketiga rute tiny juga terbaik di salah satu kriteria, jadi tidak ada rute
  // Pareto yang hanya ditemukan algoritma Pareto.
  if (semuaTerwakili) {
    semuaTerwakili = countParetoOnlyRoutes(routes, singles) == 0;
  }

  record(tally, semuaTerwakili,
         "F4-10 rute Dijkstra terwakili di himpunan Pareto");
}

}  // namespace

// ---------- F4-13 ----------
int runSelfTests() {
  Tally tally = {0, 0, 0};

  std::cout << "=== Self Test Fase 4 ===\n";
  testDominance(tally);
  testEdgeCases(tally);
  testDijkstraComparison(tally);

  // F4-07 belum diimplementasikan; jangan dianggap gagal.
  std::cout << "[SKIP] F4-07 brute force (belum diimplementasikan)\n";
  ++tally.skip;

  std::cout << "\nRingkasan: " << tally.pass << " PASS, " << tally.fail
            << " FAIL, " << tally.skip << " SKIP\n";
  return tally.fail == 0 ? 0 : 1;
}
