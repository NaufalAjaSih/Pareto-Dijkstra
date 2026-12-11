#include "selftest.h"

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "bruteforce.h"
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

  // Tujuan terisolasi oleh rintangan di semua empat arah.
  {
    const GridMap map = makeMap(
        7, {"#######", "#.....#", "#.###.#", "#.#.#.#", "#.###.#",
            "#.....#", "#######"});
    Graph graph;
    buildGraph(map, graph);
    const int startId = cellToId(map, 1, 1);
    const int goalId = cellToId(map, 3, 3);
    SearchStats stats;
    const std::vector<RouteResult> routes =
        paretoDijkstra(graph, startId, goalId, stats);
    record(tally, routes.empty() && !stats.truncated,
           "F4-09 tujuan terkurung rintangan");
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

// ---------- F4-07: brute force DFS ----------
bool sameCost(const CostVector& a, const CostVector& b) {
  for (int i = 0; i < NUM_CRITERIA; ++i) {
    const double av = getValue(a, i);
    const double bv = getValue(b, i);
    if (av > bv + EPSILON || bv > av + EPSILON) {
      return false;
    }
  }
  return true;
}

bool sameRouteSet(const std::vector<RouteResult>& a,
                  const std::vector<RouteResult>& b) {
  if (a.size() != b.size()) {
    return false;
  }
  std::vector<char> used(b.size(), 0);
  for (const RouteResult& ra : a) {
    bool found = false;
    for (std::size_t i = 0; i < b.size(); ++i) {
      if (!used[i] && sameCost(ra.totalCost, b[i].totalCost)) {
        used[i] = 1;
        found = true;
        break;
      }
    }
    if (!found) {
      return false;
    }
  }
  return true;
}

void testBruteForce(Tally& tally) {
  bool ok = true;

  // Peta f4_01 (8x8) disisipkan agar --test tidak bergantung pada file.
  // Hasil Pareto yang diharapkan: 3 rute.
  const GridMap map = makeMap(8, {"########", "#AAAA###", "#K##A###",
                                 "#K##A###", "#K##KKS#", "#SSSSSS",
                                 "######S#", "########"});
  Graph graph;
  buildGraph(map, graph);
  const int startId = cellToId(map, 1, 1);
  const int goalId = cellToId(map, 6, 6);

  SearchStats stats;
  const std::vector<RouteResult> pareto =
      paretoDijkstra(graph, startId, goalId, stats);
  const BruteForceResult brute =
      bruteForcePareto(graph, startId, goalId, 200000);

  ok = !brute.truncated && pareto.size() == 3 && brute.routes.size() == 3 &&
       sameRouteSet(pareto, brute.routes);

  // Dua jalur biaya identik harus dihitung satu rute.
  {
    const GridMap duplicate = makeMap(3, {"...", ".#.", "..."});
    Graph duplicateGraph;
    buildGraph(duplicate, duplicateGraph);
    const int dupStart = cellToId(duplicate, 0, 0);
    const int dupGoal = cellToId(duplicate, 2, 2);

    SearchStats dupStats;
    const std::vector<RouteResult> dupPareto =
        paretoDijkstra(duplicateGraph, dupStart, dupGoal, dupStats);
    const BruteForceResult dupBrute =
        bruteForcePareto(duplicateGraph, dupStart, dupGoal, 200000);

    ok = ok && dupPareto.size() == 1 && dupBrute.routes.size() == 1 &&
         sameRouteSet(dupPareto, dupBrute.routes);
  }

  // Awal sama dengan tujuan: satu rute nol.
  {
    const GridMap same = makeMap(3, {"...", "...", "..."});
    Graph sameGraph;
    buildGraph(same, sameGraph);
    const int sameId = cellToId(same, 1, 1);

    SearchStats sameStats;
    const std::vector<RouteResult> samePareto =
        paretoDijkstra(sameGraph, sameId, sameId, sameStats);
    const BruteForceResult bruteSame =
        bruteForcePareto(sameGraph, sameId, sameId, 200000);

    ok = ok && samePareto.size() == 1 && bruteSame.routes.size() == 1 &&
         samePareto.front().path.size() == 1 &&
         bruteSame.routes.front().path.size() == 1 &&
         isZeroCost(samePareto.front().totalCost) &&
         isZeroCost(bruteSame.routes.front().totalCost);
  }

  // Tidak ada jalur.
  {
    const GridMap none = makeMap(5, {"..#..", "..#..", "..#.."});
    Graph noneGraph;
    buildGraph(none, noneGraph);
    const int noneStart = cellToId(none, 0, 0);
    const int noneGoal = cellToId(none, 0, 4);

    SearchStats noneStats;
    const std::vector<RouteResult> nonePareto =
        paretoDijkstra(noneGraph, noneStart, noneGoal, noneStats);
    const BruteForceResult bruteNone =
        bruteForcePareto(noneGraph, noneStart, noneGoal, 200000);

    ok = ok && nonePareto.empty() && bruteNone.routes.empty() &&
         !bruteNone.truncated;
  }

  // Batas jalur: peta 3x3 terbuka punya banyak jalur, jadi maxPaths=1
  // pasti terpakai dan harus menandai hasil terpotong.
  {
    const GridMap limitMap = makeMap(3, {"...", "...", "..."});
    Graph limitGraph;
    buildGraph(limitMap, limitGraph);
    const int limitStart = cellToId(limitMap, 0, 0);
    const int limitGoal = cellToId(limitMap, 2, 2);

    const BruteForceResult limited =
        bruteForcePareto(limitGraph, limitStart, limitGoal, 1);
    ok = ok && limited.truncated && !limited.routes.empty();
  }

  record(tally, ok, "F4-07 brute force cocok dengan Pareto + kasus tepi");
}

}  // namespace

// ---------- F4-13 ----------
int runSelfTests() {
  Tally tally = {0, 0, 0};

  std::cout << "=== Self Test Fase 4 ===\n";
  testDominance(tally);
  testEdgeCases(tally);
  testDijkstraComparison(tally);
  testBruteForce(tally);

  std::cout << "\nRingkasan: " << tally.pass << " PASS, " << tally.fail
            << " FAIL, " << tally.skip << " SKIP\n";
  return tally.fail == 0 ? 0 : 1;
}
