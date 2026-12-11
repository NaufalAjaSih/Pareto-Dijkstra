// F4-10: tabel pembanding Dijkstra biasa vs Pareto per kriteria.
// Memeriksa buildComparisonRows/printComparisonTable pada:
// - peta mixed dengan rute Dijkstra jarak yang tidak ada di Pareto
//   (nilai kriteria tetap sama, status "tidak cocok");
// - peta semua single Dijkstra terwakili di Pareto (semua "cocok");
// - peta tanpa jalur (pesan "Tidak ada jalur").
// Tes juga menjalankan mode CLI --compare. Memakai cek eksplisit, bukan assert,
// supaya tetap bermakna di build Release.
//
// Jalankan dari root proyek (CTest sudah mengatur working directory).
// Argumen: executable pareto-dijkstra untuk uji CLI --compare.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "compare.h"
#include "cost.h"
#include "dijkstra.h"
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

GridMap makeMap(int width, std::vector<std::string> rows) {
  GridMap map;
  map.width = width;
  map.height = static_cast<int>(rows.size());
  map.cells = std::move(rows);
  return map;
}

double bestParetoValue(const std::vector<RouteResult>& routes, int criterion) {
  double best = std::numeric_limits<double>::infinity();
  for (const RouteResult& route : routes) {
    best = std::min(best, getValue(route.totalCost, criterion));
  }
  return best;
}

void checkCase(const char* name, const GridMap& map, int startRow, int startCol,
               int goalRow, int goalCol, bool expectJarakTidakCocok,
               bool expectSemuaCocok) {
  Graph graph;
  buildGraph(map, graph);
  const int startId = cellToId(map, startRow, startCol);
  const int goalId = cellToId(map, goalRow, goalCol);

  SearchStats stats;
  const std::vector<RouteResult> pareto =
      paretoDijkstra(graph, startId, goalId, stats);

  std::vector<RouteResult> singles;
  if (!pareto.empty()) {
    singles.reserve(NUM_CRITERIA);
    for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
      singles.push_back(dijkstraSingle(graph, startId, goalId, criterion));
    }
  }

  const std::vector<ComparisonRow> rows =
      buildComparisonRows(pareto, singles);
  std::ostringstream output;
  printComparisonTable(rows, output);
  const std::string text = output.str();

  bool ok = true;

  if (pareto.empty()) {
    ok = check(rows.empty(), std::string(name) + ": rows harus kosong") && ok;
    ok = check(text.find("Tidak ada jalur") != std::string::npos,
               std::string(name) + ": output harus berisi 'Tidak ada jalur'") &&
             ok;
  } else {
    ok = check(rows.size() == NUM_CRITERIA,
               std::string(name) + ": rows harus 4, mendapat " +
                   std::to_string(rows.size())) &&
             ok;
    ok = check(singles.size() == NUM_CRITERIA,
               std::string(name) + ": singles harus 4, mendapat " +
                   std::to_string(singles.size())) &&
             ok;

    for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
      const double dijkstraValue = getValue(singles[criterion].totalCost,
                                            criterion);
      const double paretoBest = bestParetoValue(pareto, criterion);
      ok = check(std::fabs(rows[criterion].dijkstraValue - dijkstraValue) <=
                     EPSILON,
                 std::string(name) + " kriteria " +
                     std::to_string(criterion) +
                     ": nilai Dijkstra tidak sesuai") && ok;
      ok = check(std::fabs(rows[criterion].paretoBestValue - paretoBest) <=
                     EPSILON,
                 std::string(name) + " kriteria " +
                     std::to_string(criterion) +
                     ": nilai Pareto terbaik tidak sesuai") &&
             ok;
      ok = check(rows[criterion].matches ==
                         (findMatchingRoute(singles[criterion], pareto) != 0),
                 std::string(name) + " kriteria " +
                     std::to_string(criterion) + ": status cocok tidak sesuai") &&
             ok;
    }

    if (expectJarakTidakCocok) {
      ok = check(!rows[0].matches,
                 std::string(name) + ": Jarak harus tidak cocok") && ok;
      ok = check(std::fabs(rows[0].dijkstraValue -
                          rows[0].paretoBestValue) <= EPSILON,
                 std::string(name) +
                     ": nilai Jarak seharusnya tetap sama, tetapi rute "
                     "Dijkstra tidak ada di Pareto") &&
             ok;
      ok = check(text.find("tidak cocok") != std::string::npos,
                 std::string(name) + ": output harus menampilkan 'tidak cocok'") &&
             ok;
    }

    if (expectSemuaCocok) {
      bool allMatch = true;
      for (const ComparisonRow& row : rows) {
        allMatch = allMatch && row.matches;
      }
      ok = check(allMatch, std::string(name) + ": semua single harus 'cocok'") &&
             ok;
      ok = check(text.find("Kriteria") != std::string::npos &&
                         text.find("Status") != std::string::npos,
                 std::string(name) + ": output tabel harus punya header") &&
             ok;
    }
  }

  if (ok) {
    std::cout << "[PASS] " << name << "\n";
  }
}

// Jalankan perintah, tangkap stdout, dan kembalikan exit code.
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

void writeMap(const std::string& path, const std::vector<std::string>& rows) {
  std::ofstream out(path);
  out << rows[0] << "\n";
  for (std::size_t i = 1; i < rows.size(); ++i) {
    out << rows[i] << "\n";
  }
}

void checkCliCompare(const std::string& exe) {
  const std::string pid = std::to_string(static_cast<long long>(PARETO_GETPID()));
  const std::string mixedPath = "test_f4_10_mixed_" + pid + ".txt";
  const std::string nonePath = "test_f4_10_none_" + pid + ".txt";

  // Peta mixed: rute jarak lewat 'U' dominan, rute Pareto lewat '.'.
  writeMap(mixedPath, {"3 3", ".UU", ".#U", "..."});
  std::string output;
  int exitCode = runCapture("\"" + exe + "\" --compare --map " + mixedPath +
                               " --start 0 0 --goal 2 2",
                           output);
  bool ok = check(exitCode == 0,
                  "CLI --compare mixed exit code " + std::to_string(exitCode)) &&
            check(output.find("Perbandingan Dijkstra Biasa vs Pareto") !=
                      std::string::npos,
                  "CLI --compare mixed: header tabel tidak ada") &&
            check(output.find("Jarak") != std::string::npos,
                  "CLI --compare mixed: baris Jarak tidak ada") &&
            check(output.find("tidak cocok") != std::string::npos,
                  "CLI --compare mixed: status tidak cocok tidak ada") &&
            check(output.find("4.00 km") != std::string::npos,
                  "CLI --compare mixed: nilai Jarak 4.00 km tidak ada");
  std::remove(mixedPath.c_str());
  if (ok) {
    std::cout << "[PASS] CLI --compare peta mixed\n";
  }

  // Peta tanpa jalur: mode --compare harus pesan dan exit 0.
  writeMap(nonePath, {"5 3", "..#..", "..#..", "..#.."});
  output.clear();
  exitCode = runCapture("\"" + exe + "\" --compare --map " + nonePath +
                           " --start 0 0 --goal 0 4",
                       output);
  ok = check(exitCode == 0,
             "CLI --compare no_route exit code " + std::to_string(exitCode)) &&
           check(output.find("Tidak ada jalur") != std::string::npos,
                 "CLI --compare no_route: pesan tidak ada jalur tidak ada");
  std::remove(nonePath.c_str());
  if (ok) {
    std::cout << "[PASS] CLI --compare no_route\n";
  }

  // Argumen wajib kurang harus ditolak (peta yang ada, tetapi --goal hilang).
  output.clear();
  exitCode =
      runCapture("\"" + exe +
                     "\" --compare --map maps/uji_c_terpisah_8x6.txt",
                 output);
  check(exitCode != 0, "--compare tanpa --goal tetap exit 0");
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Pemakaian: test_f4_10 <executable>\n";
    return 1;
  }
  const std::string exe = argv[1];

  // Mixed: rute Dijkstra jarak lewat 'U' dominan; rute Pareto lewat '.'.
  checkCase("tabel mixed: Jarak tidak cocok, nilai kriteria sama",
            makeMap(3, {".UU", ".#U", "..."}), 0, 0, 2, 2, true, false);

  // Semua single Dijkstra terwakili di Pareto (dua jalur sama biaya di-dedup).
  checkCase("tabel semua single Pareto: semua cocok",
            makeMap(3, {"...", ".#.", "..."}), 0, 0, 2, 2, false, true);

  // Tanpa jalur: tabel tidak dibuat, pesan jelas.
  checkCase("tabel no_route", makeMap(5, {"..#..", "..#..", "..#.."}), 0, 0, 0,
            4, false, false);

  checkCliCompare(exe);

  if (g_failures != 0) {
    std::cerr << g_failures << " pemeriksaan gagal\n";
    return 1;
  }

  std::cout << "Semua test F4-10 lolos\n";
  return 0;
}