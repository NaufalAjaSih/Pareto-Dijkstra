// F4-09: tes kasus tepi.
// Skenario: awal=tujuan, tujuan/awal terkurung rintangan, titik di rintangan
// atau di luar peta, dua jalur biaya identik, dan dua area terpisah.
// Tes ini memakai cek eksplisit (bukan assert) agar tetap bermakna di Release.
//
// Jalankan dari root proyek (CTest sudah mengatur working directory).
// Argumen: executable pareto-dijkstra (untuk uji CLI no_route di akhir).

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "bruteforce.h"
#include "cost.h"
#include "graph.h"
#include "pareto.h"
#include "types.h"

#if defined(__unix__) || defined(__APPLE__)
#include <sys/wait.h>
#include <unistd.h>
#define PARETO_POSIX 1
#define POPEN popen
#define PCLOSE pclose
#define PARETO_GETPID getpid
#else
#include <process.h>
#define PARETO_POSIX 0
#define POPEN _popen
#define PCLOSE _pclose
#define PARETO_GETPID _getpid
#endif

namespace {

int g_failures = 0;

bool check(bool ok, const std::string& message) {
  if (!ok) {
    std::cerr << "[FAIL] " << message << "\n";
    ++g_failures;
  }
  return ok;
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

GridMap makeMap(int width, std::vector<std::string> rows) {
  GridMap map;
  map.width = width;
  map.height = static_cast<int>(rows.size());
  map.cells = std::move(rows);
  return map;
}

CostVector reconstructCost(const GridMap& map, const std::vector<int>& path) {
  CostVector total = zeroCost();
  for (std::size_t i = 1; i < path.size(); ++i) {
    int row = -1;
    int col = -1;
    idToCell(map, path[i], row, col);
    if (row < 0 || col < 0) {
      return { -1.0, -1.0, -1.0, -1.0 };
    }
    total = addCost(total, getStepCost(map.cells[row][col]));
  }
  return total;
}

bool validRoute(const GridMap& map, const RouteResult& route, int startId,
                int goalId) {
  if (route.path.empty()) {
    return false;
  }
  if (route.path.front() != startId || route.path.back() != goalId) {
    return false;
  }

  const std::size_t nodeCount =
      static_cast<std::size_t>(map.width) * static_cast<std::size_t>(map.height);
  std::vector<char> seen(nodeCount, 0);
  for (int id : route.path) {
    if (id < 0 || id >= map.width * map.height) {
      return false;
    }
    if (seen[id]) {
      return false;  // jalur sederhana
    }
    seen[id] = 1;
  }

  for (std::size_t i = 1; i < route.path.size(); ++i) {
    int row1 = -1;
    int col1 = -1;
    int row2 = -1;
    int col2 = -1;
    idToCell(map, route.path[i - 1], row1, col1);
    idToCell(map, route.path[i], row2, col2);
    if (std::abs(row1 - row2) + std::abs(col1 - col2) != 1) {
      return false;  // tidak boleh ada lompatan
    }
  }

  return sameCost(route.totalCost, reconstructCost(map, route.path));
}

void checkCase(const char* name, const GridMap& map, int startRow, int startCol,
               int goalRow, int goalCol, int expectedRoutes) {
  Graph graph;
  buildGraph(map, graph);
  const int startId = cellToId(map, startRow, startCol);
  const int goalId = cellToId(map, goalRow, goalCol);

  const std::string context = std::string(name) + " [" +
                              std::to_string(startRow) + "," +
                              std::to_string(startCol) + " -> " +
                              std::to_string(goalRow) + "," +
                              std::to_string(goalCol) + "]";

  bool ok = true;

  if (startId < 0 || goalId < 0) {
    SearchStats stats;
    const std::vector<RouteResult> pareto =
        paretoDijkstra(graph, startId, goalId, stats);
    const BruteForceResult brute =
        bruteForcePareto(graph, startId, goalId, 200000);
    ok = check(pareto.empty() && brute.routes.empty() && !brute.truncated,
               context + ": titik invalid seharusnya tidak ada jalur") && ok;
    if (ok) {
      std::cout << "[PASS] " << name << "\n";
    }
    return;
  }

  SearchStats stats;
  const std::vector<RouteResult> pareto =
      paretoDijkstra(graph, startId, goalId, stats);
  const BruteForceResult brute =
      bruteForcePareto(graph, startId, goalId, 200000);

  ok = check(!stats.truncated, context + ": Pareto terpotong") && ok;
  ok = check(!brute.truncated, context + ": brute force terpotong") && ok;
  ok = check(static_cast<int>(pareto.size()) == expectedRoutes,
             context + ": jumlah rute Pareto " +
                 std::to_string(pareto.size()) + ", harapan " +
                 std::to_string(expectedRoutes)) &&
             ok;
  ok = check(static_cast<int>(brute.routes.size()) == expectedRoutes,
             context + ": jumlah rute brute force " +
                 std::to_string(brute.routes.size()) + ", harapan " +
                 std::to_string(expectedRoutes)) &&
             ok;

  if (expectedRoutes == 0) {
    ok = check(pareto.empty() && brute.routes.empty(),
               context + ": seharusnya tidak ada jalur") &&
             ok;
  } else {
    ok = check(sameRouteSet(pareto, brute.routes),
               context + ": kumpulan biaya Pareto dan brute force tidak cocok") &&
             ok;

    bool paretoValid = true;
    for (const RouteResult& route : pareto) {
      if (!validRoute(map, route, startId, goalId)) {
        paretoValid = false;
        break;
      }
    }
    ok = check(paretoValid, context + ": ada rute Pareto tidak valid/biaya tidak cocok") &&
             ok;

    bool bruteValid = true;
    for (const RouteResult& route : brute.routes) {
      if (!validRoute(map, route, startId, goalId)) {
        bruteValid = false;
        break;
      }
    }
    ok = check(bruteValid, context + ": ada rute brute force tidak valid/biaya tidak cocok") &&
             ok;
  }

  if (ok) {
    std::cout << "[PASS] " << name << "\n";
  }
}

// Jalankan program dan tangkap stdout. Return exit code.
int runCapture(const std::string& command, std::string& output) {
  FILE* pipe = POPEN(command.c_str(), "r");
  if (!pipe) {
    return -1;
  }
  char buffer[512];
  while (std::fgets(buffer, sizeof(buffer), pipe)) {
    output += buffer;
  }
  const int status = PCLOSE(pipe);
#if PARETO_POSIX
  if (status != -1 && WIFEXITED(status)) {
    return WEXITSTATUS(status);
  }
  return -1;
#else
  return status;
#endif
}

void checkCliNoRoute(const std::string& exe) {
  const std::string mapPath =
      "test_f4_09_noroute_" +
      std::to_string(static_cast<long long>(PARETO_GETPID())) + ".txt";

  {
    std::ofstream out(mapPath);
    out << "7 7\n"
        << "#######\n"
        << "#.....#\n"
        << "#.###.#\n"
        << "#.#.#.#\n"
        << "#.###.#\n"
        << "#.....#\n"
        << "#######\n";
    if (!out) {
      check(false, "CLI: gagal menulis file peta sementara");
      return;
    }
  }

  std::string output;
  const int exitCode = runCapture("\"" + exe + "\" --map " + mapPath +
                                     " --start 1 1 --goal 3 3 --json",
                                 output);
  const bool ok = check(exitCode == 0,
                        "CLI no_route exit code " + std::to_string(exitCode)) &&
                  check(output.find("\"no_route\"") != std::string::npos,
                        "CLI no_route status tidak terdeteksi") &&
                  check(output.find("\"routes\": []") != std::string::npos,
                        "CLI no_route blok routes tidak kosong") &&
                  check(output.find("\"paretoOnlyCount\": 0") != std::string::npos,
                        "CLI no_route paretoOnlyCount bukan 0");
  std::remove(mapPath.c_str());
  if (ok) {
    std::cout << "[PASS] CLI no_route tujuan terkurung\n";
  }
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Pemakaian: test_f4_09 <executable>\n";
    return 1;
  }
  const std::string exe = argv[1];

  // 1. Awal sama dengan tujuan.
  checkCase("awal sama dengan tujuan", makeMap(3, {"...", "...", "..."}),
            1, 1, 1, 1, 1);
  checkCase("satu kotak, awal=tujuan", makeMap(1, {"."}), 0, 0, 0, 0, 1);

  // 2. Tujuan/awal terisolasi oleh rintangan (tidak ada jalur).
  const GridMap isolated = makeMap(
      7, {"#######", "#.....#", "#.###.#", "#.#.#.#", "#.###.#",
          "#.....#", "#######"});
  checkCase("tujuan terkurung rintangan", isolated, 1, 1, 3, 3, 0);
  checkCase("awal terkurung rintangan", isolated, 3, 3, 1, 1, 0);

  // 3. Titik di atas rintangan atau di luar peta.
  const GridMap obstacles = makeMap(5, {"#####", "#...#", "#.#.#",
                                       "#...#", "#####"});
  checkCase("tujuan di atas rintangan", obstacles, 1, 1, 2, 2, 0);
  checkCase("awal di atas rintangan", obstacles, 2, 2, 1, 1, 0);
  checkCase("goal di luar peta (kiri)", obstacles, 1, 1, 0, -1, 0);
  checkCase("goal di luar peta (kanan)", obstacles, 1, 1, 0, 5, 0);
  checkCase("goal di luar peta (bawah)", obstacles, 1, 1, 5, 0, 0);
  checkCase("goal di luar peta (atas)", obstacles, 1, 1, -1, 0, 0);
  checkCase("awal di luar peta", obstacles, -1, 0, 1, 1, 0);

  // 4. Dua area terpisah.
  checkCase("dua area terpisah", makeMap(5, {"..#..", "..#..", "..#.."}),
            0, 0, 0, 4, 0);

  // 5. Dua jalur biaya identik: hasilnya satu rute, biaya 4 langkah normal.
  const GridMap duplicate = makeMap(3, {"...", ".#.", "..."});
  checkCase("dua jalur biaya identik", duplicate, 0, 0, 2, 2, 1);

  {
    Graph graph;
    buildGraph(duplicate, graph);
    const int startId = cellToId(duplicate, 0, 0);
    const int goalId = cellToId(duplicate, 2, 2);
    SearchStats stats;
    const std::vector<RouteResult> routes =
        paretoDijkstra(graph, startId, goalId, stats);
    bool ok = routes.size() == 1;
    if (ok) {
      const RouteResult& route = routes.front();
      ok = route.path.size() == 5 &&
           sameCost(route.totalCost, CostVector{4.0, 6.0, 440.0, 3200.0});
    }
    check(ok, "biaya identik: rute harus 4 langkah normal (4, 6, 440, 3200)");
  }

  // 6. End-to-end: CLI menghasilkan JSON no_route untuk tujuan terkurung.
  checkCliNoRoute(exe);

  if (g_failures != 0) {
    std::cerr << g_failures << " pemeriksaan gagal\n";
    return 1;
  }

  std::cout << "Semua test F4-09 lolos\n";
  return 0;
}