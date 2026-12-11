#include "benchmark.h"

#include <chrono>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "dijkstra.h"
#include "generator.h"
#include "graph.h"
#include "pareto.h"
#include "types.h"

namespace {

// Satu skenario benchmark. Hanya wadah data, tanpa fungsi di dalam struct.
struct BenchScenario {
  const char* file;  // path peta
  const char* size;  // label ukuran, misalnya "20x20"
  int startRow;
  int startCol;
  int goalRow;
  int goalCol;
};

// Skenario mengikuti peta yang disiapkan F4-11 dan contoh demo 100x100.
const BenchScenario SCENARIOS[] = {
    {"maps/f4_bench_20x20.txt", "20x20", 1, 1, 18, 18},
    {"maps/f4_bench_50x50.txt", "50x50", 1, 1, 48, 48},
    {"maps/map_01.txt", "100x100", 0, 1, 99, 86},
};

// Jumlah pengulangan tiap skenario sesuai spesifikasi F4-12.
const int REPEATS = 5;

// Titik harus berada di dalam peta dan bukan rintangan.
bool endpointValid(const GridMap& map, int row, int col) {
  return isWalkable(map, row, col);
}

// Menjalankan satu skenario dan menulis satu baris CSV. Mengembalikan false
// bila peta gagal dimuat atau titiknya tidak valid.
bool benchmarkOne(const BenchScenario& scenario, std::ostream& csv) {
  GridMap map;
  if (!loadMap(scenario.file, map)) {
    std::cerr << "Benchmark gagal memuat peta: " << scenario.file << "\n";
    return false;
  }
  if (!endpointValid(map, scenario.startRow, scenario.startCol) ||
      !endpointValid(map, scenario.goalRow, scenario.goalCol)) {
    std::cerr << "Benchmark: titik awal/tujuan bukan jalan di " << scenario.file
              << "\n";
    return false;
  }

  Graph graph;
  buildGraph(map, graph);

  const int startId = cellToId(map, scenario.startRow, scenario.startCol);
  const int goalId = cellToId(map, scenario.goalRow, scenario.goalCol);

  double totalParetoMs = 0.0;
  double totalDijkstraMs = 0.0;
  long long labels = 0;
  int paretoRoutes = 0;
  bool truncated = false;

  for (int repeat = 0; repeat < REPEATS; ++repeat) {
    SearchStats stats;
    const std::chrono::steady_clock::time_point beginPareto =
        std::chrono::steady_clock::now();
    const std::vector<RouteResult> routes =
        paretoDijkstra(graph, startId, goalId, stats);
    const std::chrono::steady_clock::time_point endPareto =
        std::chrono::steady_clock::now();

    totalParetoMs +=
        std::chrono::duration<double, std::milli>(endPareto - beginPareto)
            .count();
    labels = stats.labelsCreated;
    paretoRoutes = static_cast<int>(routes.size());
    truncated = stats.truncated;

    // Pembanding: total waktu empat kali Dijkstra biasa pada kasus yang sama.
    const std::chrono::steady_clock::time_point beginDijkstra =
        std::chrono::steady_clock::now();
    for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
      dijkstraSingle(graph, startId, goalId, criterion);
    }
    const std::chrono::steady_clock::time_point endDijkstra =
        std::chrono::steady_clock::now();
    totalDijkstraMs +=
        std::chrono::duration<double, std::milli>(endDijkstra - beginDijkstra)
            .count();
  }

  const double averageParetoMs = totalParetoMs / REPEATS;
  const double averageDijkstraMs = totalDijkstraMs / REPEATS;

  std::ostringstream startText;
  startText << scenario.startRow << "," << scenario.startCol;
  std::ostringstream goalText;
  goalText << scenario.goalRow << "," << scenario.goalCol;

  csv << scenario.file << "," << scenario.size << ",\"" << startText.str()
      << "\",\"" << goalText.str() << "\"," << std::fixed
      << std::setprecision(3) << averageParetoMs << "," << labels << ","
      << paretoRoutes << "," << averageDijkstraMs << "\n";

  std::cout << std::left << std::setw(28) << scenario.file << std::setw(9)
            << scenario.size << std::right << std::setw(11) << std::fixed
            << std::setprecision(3) << averageParetoMs << std::setw(9)
            << labels << std::setw(7) << paretoRoutes << std::setw(14)
            << averageDijkstraMs << "\n";

  if (truncated) {
    std::cout << "  [PERINGATAN] Pencarian terpotong karena MAX_LABELS.\n";
  }

  return true;
}

}  // namespace

// ---------- F4-12 ----------
bool runBenchmark(const std::string& outputFile) {
  std::ofstream csv(outputFile);
  if (!csv.is_open()) {
    std::cerr << "Gagal membuka file CSV: " << outputFile << "\n";
    return false;
  }

  csv << "peta,ukuran,start,goal,waktu_ms,label,rute_pareto,"
         "waktu_dijkstra_ms\n";

  std::cout << "=== Benchmark Fase 4 ===\n";
  std::cout << "Tiap skenario dijalankan " << REPEATS
            << " kali; waktu adalah rata-rata.\n";
  std::cout << std::left << std::setw(28) << "Peta" << std::setw(9) << "Ukuran"
            << std::right << std::setw(11) << "Waktu(ms)" << std::setw(9)
            << "Label" << std::setw(7) << "Rute" << std::setw(14)
            << "Dijkstra(ms)" << "\n";

  const int scenarioCount =
      static_cast<int>(sizeof(SCENARIOS) / sizeof(SCENARIOS[0]));
  for (int i = 0; i < scenarioCount; ++i) {
    if (!benchmarkOne(SCENARIOS[i], csv)) {
      csv.close();
      std::remove(outputFile.c_str());
      return false;
    }
  }

  csv.close();
  std::cout << "\nCSV ditulis ke " << outputFile << "\n";
  return true;
}
