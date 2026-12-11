// F4-07: bandingkan brute force DFS dengan Pareto Dijkstra di peta kecil.
// Memakai cek eksplisit (bukan assert) supaya hasil test tetap bermakna
// saat dibuild dengan NDEBUG/Release.
//
// Jalankan dari root proyek (CTest sudah mengatur working directory),
// karena test ini membaca maps/f4_0*.txt.

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "bruteforce.h"
#include "cost.h"
#include "generator.h"
#include "graph.h"
#include "pareto.h"
#include "types.h"

namespace {

int g_failures = 0;

void check(bool ok, const std::string& message) {
  if (!ok) {
    std::cerr << "[FAIL] " << message << "\n";
    ++g_failures;
  }
}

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

// Bandingkan kumpulan biaya, bukan urutan jalur. Dua jalur dengan biaya
// identik dianggap sama (hasil Pareto dan brute force sama-sama mendedupkan).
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

struct Case {
  const char* file;
  int startRow;
  int startCol;
  int goalRow;
  int goalCol;
  int expectedRoutes;
};

bool runCase(const Case& testCase, int maxPaths, std::string& error) {
  GridMap map;
  if (!loadMap(testCase.file, map)) {
    error = std::string("gagal memuat ") + testCase.file;
    return false;
  }

  Graph graph;
  buildGraph(map, graph);
  const int startId = cellToId(map, testCase.startRow, testCase.startCol);
  const int goalId = cellToId(map, testCase.goalRow, testCase.goalCol);
  if (startId < 0 || goalId < 0) {
    error = "titik awal/tujuan di luar peta";
    return false;
  }

  SearchStats stats;
  const std::vector<RouteResult> pareto =
      paretoDijkstra(graph, startId, goalId, stats);
  const BruteForceResult brute = bruteForcePareto(graph, startId, goalId,
                                                  maxPaths);

  if (brute.truncated) {
    error = "brute force terpotong (maxPaths=" +
            std::to_string(maxPaths) + ")";
    return false;
  }
  if (static_cast<int>(pareto.size()) != testCase.expectedRoutes) {
    error = "Pareto memiliki " + std::to_string(pareto.size()) +
            " rute, harapan " + std::to_string(testCase.expectedRoutes);
    return false;
  }
  if (static_cast<int>(brute.routes.size()) != testCase.expectedRoutes) {
    error = "brute force memiliki " + std::to_string(brute.routes.size()) +
            " rute, harapan " + std::to_string(testCase.expectedRoutes);
    return false;
  }
  if (!sameRouteSet(pareto, brute.routes)) {
    error = "kumpulan biaya Pareto dan brute force tidak cocok";
    return false;
  }

  return true;
}

GridMap makeMap(int width, std::vector<std::string> rows) {
  GridMap map;
  map.width = width;
  map.height = static_cast<int>(rows.size());
  map.cells = std::move(rows);
  return map;
}

}  // namespace

int main() {
  const Case cases[] = {
      {"maps/f4_01_rintangan_8x8.txt", 1, 1, 6, 6, 3},
      {"maps/f4_02_tol_8x8.txt", 1, 1, 6, 6, 2},
      {"maps/f4_03_sempit_7x7.txt", 1, 1, 5, 5, 2},
      {"maps/f4_04_buntu_8x6.txt", 1, 1, 5, 4, 1},
      {"maps/f4_05_koridor_8x8.txt", 1, 1, 6, 6, 9},
      {"maps/f4_06_no_jalur_8x8.txt", 1, 1, 6, 6, 0},
  };

  for (const Case& testCase : cases) {
    std::string error;
    if (runCase(testCase, 200000, error)) {
      std::cout << "[PASS] " << testCase.file << " ("
                << testCase.expectedRoutes << " rute)\n";
    } else {
      check(false, std::string(testCase.file) + ": " + error);
    }
  }

  // Kasus tambahan: dua jalur biaya identik harus dihitung satu rute.
  {
    const GridMap duplicate = makeMap(3, {"...", ".#.", "..."});
    Graph graph;
    buildGraph(duplicate, graph);
    const int startId = cellToId(duplicate, 0, 0);
    const int goalId = cellToId(duplicate, 2, 2);

    SearchStats stats;
    const std::vector<RouteResult> pareto =
        paretoDijkstra(graph, startId, goalId, stats);
    const BruteForceResult brute =
        bruteForcePareto(graph, startId, goalId, 200000);

    check(pareto.size() == 1, "duplikasi biaya: Pareto harus 1 rute");
    check(brute.routes.size() == 1,
          "duplikasi biaya: brute force harus 1 rute setelah dedup");
    check(sameRouteSet(pareto, brute.routes),
          "duplikasi biaya: kumpulan biaya tidak cocok");
  }

  // Kasus tepi: awal sama dengan tujuan.
  {
    const GridMap same = makeMap(3, {"...", "...", "..."});
    Graph graph;
    buildGraph(same, graph);
    const int id = cellToId(same, 1, 1);

    SearchStats stats;
    const std::vector<RouteResult> pareto =
        paretoDijkstra(graph, id, id, stats);
    const BruteForceResult brute =
        bruteForcePareto(graph, id, id, 200000);

    check(pareto.size() == 1 && brute.routes.size() == 1,
          "awal=tujuan: keduanya harus 1 rute");
    check(!pareto.empty() && !brute.routes.empty() &&
              pareto[0].path.size() == 1 && brute.routes[0].path.size() == 1,
          "awal=tujuan: rute harus hanya berisi titik awal");
    check(!pareto.empty() && !brute.routes.empty() &&
              sameCost(pareto[0].totalCost, brute.routes[0].totalCost) &&
              pareto[0].totalCost.distance == 0.0 &&
              pareto[0].totalCost.time == 0.0 &&
              pareto[0].totalCost.energy == 0.0 &&
              pareto[0].totalCost.cost == 0.0,
          "awal=tujuan: biaya harus nol");
  }

  // Kasus tepi: tidak ada jalur (sudah f4_06, tetapi ini peta kecil eksplisit).
  {
    const GridMap none = makeMap(5, {"..#..", "..#..", "..#.."});
    Graph graph;
    buildGraph(none, graph);
    const int startId = cellToId(none, 0, 0);
    const int goalId = cellToId(none, 0, 4);

    SearchStats stats;
    const std::vector<RouteResult> pareto =
        paretoDijkstra(graph, startId, goalId, stats);
    const BruteForceResult brute =
        bruteForcePareto(graph, startId, goalId, 200000);

    check(pareto.empty(), "tidak ada jalur: Pareto harus kosong");
    check(brute.routes.empty() && !brute.truncated,
          "tidak ada jalur: brute force harus kosong dan tidak terpotong");
  }

  // Batas jalur: maxPaths kecil harus menandai hasil terpotong.
  {
    // Peta 3x3 terbuka punya banyak jalur, jadi maxPaths=1 pasti terpakai.
    const GridMap limitMap = makeMap(3, {"...", "...", "..."});
    Graph limitGraph;
    buildGraph(limitMap, limitGraph);
    const int startId = cellToId(limitMap, 0, 0);
    const int goalId = cellToId(limitMap, 2, 2);

    const BruteForceResult limited =
        bruteForcePareto(limitGraph, startId, goalId, 1);
    check(limited.truncated,
          "batas jalur: maxPaths=1 harus menandai terpotong");
    check(!limited.routes.empty(),
          "batas jalur: tetap harus ada jalur pertama");

    const BruteForceResult zero =
        bruteForcePareto(limitGraph, startId, goalId, 0);
    check(zero.truncated && zero.routes.empty(),
          "batas jalur: maxPaths=0 harus kosong dan terpotong");
  }

  if (g_failures != 0) {
    std::cerr << g_failures << " pemeriksaan gagal\n";
    return 1;
  }

  std::cout << "Semua test F4-07 lolos\n";
  return 0;
}