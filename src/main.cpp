#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

#include "cli.h"
#include "benchmark.h"
#include "compare.h"
#include "dijkstra.h"
#include "display.h"
#include "generator.h"
#include "graph.h"
#include "json_export.h"
#include "pareto.h"
#include "selftest.h"
#include "types.h"

// Menampilkan daftar menu di terminal.
void printMenu() {
  std::cout << "\n=== Pareto Dijkstra ===\n";
  std::cout << "1. Muat peta\n";
  std::cout << "2. Tampilkan peta\n";
  std::cout << "3. Info graf\n";
  std::cout << "4. Cari rute\n";
  std::cout << "5. Cari rute dan ekspor JSON\n";
  std::cout << "0. Keluar\n";
  std::cout << "Pilihan: ";
}

// Baca satu bilangan bulat. Mengembalikan false bila input bukan angka
// (pesan kesalahan dicetak) atau bila input berakhir (EOF).
static bool readInt(const char* prompt, int& value) {
  std::cout << prompt;
  if (!(std::cin >> value)) {
    if (!std::cin.eof()) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Input harus berupa angka.\n";
    }
    return false;
  }
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  return true;
}

// Memeriksa apakah titik awal dan tujuan berada di dalam peta dan bukan rintangan.
static bool validateEndpoints(const GridMap& map, int startRow, int startCol,
                              int goalRow, int goalCol, std::ostream& err) {
  const bool startInside = startRow >= 0 && startRow < map.height &&
                           startCol >= 0 && startCol < map.width;
  if (!startInside) {
    err << "Titik awal di luar peta.\n";
    return false;
  }
  if (!isWalkable(map, startRow, startCol)) {
    err << "Titik awal adalah rintangan ('#'), tidak bisa dilewati.\n";
    return false;
  }

  const bool goalInside = goalRow >= 0 && goalRow < map.height &&
                          goalCol >= 0 && goalCol < map.width;
  if (!goalInside) {
    err << "Titik tujuan di luar peta.\n";
    return false;
  }
  if (!isWalkable(map, goalRow, goalCol)) {
    err << "Titik tujuan adalah rintangan ('#'), tidak bisa dilewati.\n";
    return false;
  }

  return true;
}

// Menjalankan mode perintah tanpa menu: validasi peta & titik, cari rute,
// ekspor result.json, lalu cetak ringkasan. Mengembalikan exit code (0 atau 1).
static int runCliMode(int argc, char* argv[]) {
  std::string mapFile;
  std::string outFile;
  bool json = false;
  int sRow = -1;
  int sCol = -1;
  int gRow = -1;
  int gCol = -1;

  if (!parseArgs(argc, argv, mapFile, sRow, sCol, gRow, gCol, outFile,
                 json)) {
    std::cerr << "Pemakaian: " << argv[0]
          << " --map <file> --start <baris,kolom> --goal <baris,kolom>"
             " [--out <file>] [--json]\n"
          << "        (--start/--goal juga bisa dua argumen terpisah: baris kolom)\n"
          << "        Tanpa --out, gunakan --json agar JSON keluar ke stdout.\n"
          << "        --compare: tampilkan tabel Dijkstra vs Pareto "
             "(--compare --map <file> --start <r,c> --goal <r,c>)\n";
    return 1;
  }

  GridMap map;
  if (!loadMap(mapFile, map)) {
    std::cerr << "Gagal memuat peta: " << mapFile << "\n";
    return 1;
  }

  if (!validateEndpoints(map, sRow, sCol, gRow, gCol, std::cerr)) {
    return 1;
  }

  Graph graph;
  buildGraph(map, graph);

  const int startId = cellToId(map, sRow, sCol);
  const int goalId = cellToId(map, gRow, gCol);

  SearchStats stats = {0, 0, 0.0, false};
  std::vector<RouteResult> routes =
      paretoDijkstra(graph, startId, goalId, stats);
  assignNicknames(routes);

  std::vector<RouteResult> singles;
  if (!routes.empty()) {
    singles.reserve(NUM_CRITERIA);
    for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
      singles.push_back(dijkstraSingle(graph, startId, goalId, criterion));
    }
  }

  const std::string jsonText =
      buildResultJson(map, mapFile, startId, goalId, routes, singles, stats);
  if (!outFile.empty() && !writeJsonString(outFile, jsonText)) {
    std::cerr << "Gagal menulis file hasil: " << outFile << "\n";
    return 1;
  }

  const int paretoOnly = countParetoOnlyRoutes(routes, singles);
  const std::string destination = outFile.empty() ? "stdout" : outFile;
  if (json) {
    std::cout << jsonText;
    std::cerr << "Peta " << mapFile << " (" << map.width << "x" << map.height
              << "), (" << sRow << "," << sCol << ") -> (" << gRow << ","
              << gCol << "): " << routes.size() << " rute, hanya Pareto: "
              << paretoOnly << ", " << stats.labelsCreated << " label, "
              << stats.timeMs << " ms -> " << destination << "\n";
  } else {
    std::cout << "Peta " << mapFile << " (" << map.width << "x" << map.height
              << "), (" << sRow << "," << sCol << ") -> (" << gRow << ","
              << gCol << "): " << routes.size() << " rute, hanya Pareto: "
              << paretoOnly << ", " << stats.labelsCreated << " label, "
              << stats.timeMs << " ms -> " << outFile << "\n";
  }
  return 0;
}

// ---------- F4-10 ----------
// Mode satu-perintah untuk tabel pembanding Dijkstra vs Pareto.
// Pemakaian:
//   pareto-dijkstra --compare --map <file> --start <r,c> --goal <r,c>
static int runComparisonMode(int argc, char* argv[]) {
  std::string mapFile;
  int sRow = -1;
  int sCol = -1;
  int gRow = -1;
  int gCol = -1;
  bool hasMap = false;
  bool hasStart = false;
  bool hasGoal = false;

  for (int i = 1; i < argc; ++i) {
    const std::string flag = argv[i] ? argv[i] : "";
    if (flag == "--compare") {
      continue;  // flag mode, bukan argumen peta
    } else if (flag == "--map") {
      if (hasMap || i + 1 >= argc || !argv[i + 1] || argv[i + 1][0] == '\0') {
        std::cerr << "Argumen --map tidak valid atau duplikat.\n";
        return 1;
      }
      mapFile = argv[++i];
      hasMap = true;
    } else if (flag == "--start") {
      if (hasStart || !readPointArg(argc, argv, i, sRow, sCol)) {
        return 1;
      }
      hasStart = true;
    } else if (flag == "--goal") {
      if (hasGoal || !readPointArg(argc, argv, i, gRow, gCol)) {
        return 1;
      }
      hasGoal = true;
    } else {
      std::cerr << "Argumen tidak dikenal untuk --compare: " << flag << "\n";
      return 1;
    }
  }

  if (!hasMap || !hasStart || !hasGoal) {
    std::cerr << "Pemakaian --compare: " << argv[0]
              << " --compare --map <file> --start <r,c> --goal <r,c>\n";
    return 1;
  }
  if (sRow < 0 || sRow > 99 || sCol < 0 || sCol > 99 ||
      gRow < 0 || gRow > 99 || gCol < 0 || gCol > 99) {
    std::cerr << "Koordinat titik harus berada pada rentang 0..99.\n";
    return 1;
  }

  GridMap map;
  if (!loadMap(mapFile, map)) {
    std::cerr << "Gagal memuat peta: " << mapFile << "\n";
    return 1;
  }
  if (!validateEndpoints(map, sRow, sCol, gRow, gCol, std::cerr)) {
    return 1;
  }

  Graph graph;
  buildGraph(map, graph);
  const int startId = cellToId(map, sRow, sCol);
  const int goalId = cellToId(map, gRow, gCol);

  SearchStats stats;
  const std::vector<RouteResult> routes =
      paretoDijkstra(graph, startId, goalId, stats);

  std::vector<RouteResult> singles;
  if (!routes.empty()) {
    singles.reserve(NUM_CRITERIA);
    for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
      singles.push_back(dijkstraSingle(graph, startId, goalId, criterion));
    }
  }

  printComparisonTable(buildComparisonRows(routes, singles), std::cout);
  return 0;
}

int main(int argc, char* argv[]) {
  // ---------- F4-13 ----------
  // Mode self-test: satu perintah menjalankan pemeriksaan internal.
  if (argc >= 2 && std::string(argv[1]) == "--test") {
    if (argc != 2) {
      std::cerr << "Pemakaian: " << argv[0] << " --test\n";
      return 1;
    }
    return runSelfTests();
  }

  // ---------- F4-12 ----------
  // Mode benchmark: hasil ditulis ke benchmark.csv (atau file yang diberikan).
  if (argc >= 2 && std::string(argv[1]) == "--bench") {
    if (argc > 3) {
      std::cerr << "Pemakaian: " << argv[0] << " --bench [file.csv]\n";
      return 1;
    }
    const std::string outputFile = (argc == 3) ? argv[2] : "benchmark.csv";
    return runBenchmark(outputFile) ? 0 : 1;
  }

  // ---------- F4-10 ----------
  // Mode tabel pembanding Dijkstra vs Pareto.
  bool compareMode = false;
  for (int i = 1; i < argc; ++i) {
    if (argv[i] && std::string(argv[i]) == "--compare") {
      compareMode = true;
      break;
    }
  }
  if (compareMode) {
    return runComparisonMode(argc, argv);
  }

  if (argc > 1) {
    return runCliMode(argc, argv);
  }

  GridMap map;
  bool mapLoaded = false;
  std::string mapFile;
  int choice = -1;

  while (choice != 0) {
    printMenu();

    // Bila input bukan angka, bersihkan error lalu ulangi menu.
    if (!(std::cin >> choice)) {
      if (std::cin.eof()) {
        break; // input berakhir, hentikan program
      }
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Input harus berupa angka.\n";
      choice = -1;
      continue;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    switch (choice) {
    case 1: {
      std::string filename;
      std::cout << "Nama file peta: ";
      std::getline(std::cin, filename);

      // Muat ke variabel sementara agar peta lama tidak rusak bila gagal.
      GridMap temp;
      if (loadMap(filename, temp)) {
        map = temp;
        mapLoaded = true;
        mapFile = filename;
        std::cout << "Peta berhasil dimuat.\n";
      } else {
        std::cout << "Peta gagal dimuat.\n";
      }
      break;
    }
    case 2:
      if (!mapLoaded) {
        std::cout << "Peta belum dimuat. Pilih menu 1 dulu.\n";
      } else {
        printMap(map);
      }
      break;
    case 3: {
      if (!mapLoaded) {
        std::cout << "Peta belum dimuat. Pilih menu 1 dulu.\n";
        break;
      }

      Graph graph;
      buildGraph(map, graph);

      int id = -1;
      if (!readInt("Id kotak: ", id)) {
        if (std::cin.eof()) {
          choice = 0;
        }
        break;
      }
      printGraphInfo(map, graph, id);
      break;
    }
    case 4: {
      if (!mapLoaded) {
        std::cout << "Peta belum dimuat. Pilih menu 1 dulu.\n";
        break;
      }

      // Minta titik awal dan tujuan sebagai (baris, kolom).
      int startRow = -1;
      int startCol = -1;
      int goalRow = -1;
      int goalCol = -1;
      if (!readInt("Baris awal: ", startRow) ||
          !readInt("Kolom awal: ", startCol) ||
          !readInt("Baris tujuan: ", goalRow) ||
          !readInt("Kolom tujuan: ", goalCol)) {
        if (std::cin.eof()) {
          choice = 0;
        }
        break;
      }

      // Validasi titik awal dan tujuan.
      if (!validateEndpoints(map, startRow, startCol, goalRow, goalCol,
                             std::cout)) {
        break;
      }

      Graph graph;
      buildGraph(map, graph);

      const int startId = cellToId(map, startRow, startCol);
      const int goalId = cellToId(map, goalRow, goalCol);

      // Jalankan pencarian Pareto lalu tampilkan hasil lengkap.
      SearchStats stats;
      std::vector<RouteResult> routes =
          paretoDijkstra(graph, startId, goalId, stats);
      assignNicknames(routes);
      printRoutes(map, routes);

      std::cout << "\nStatistik: " << stats.labelsCreated << " label dibuat, "
                << stats.labelsPruned << " label dipangkas, " << stats.timeMs
                << " ms.\n";
      if (stats.truncated) {
        std::cout << "Peringatan: pencarian dihentikan karena melewati "
                     "MAX_LABELS.\n";
      }

      // Pembanding: Dijkstra biasa untuk tiap kriteria, cetak tabel.
      std::vector<RouteResult> singles;
      if (!routes.empty()) {
        singles.reserve(NUM_CRITERIA);
        for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
          singles.push_back(dijkstraSingle(graph, startId, goalId, criterion));
        }
      }
      printComparisonTable(buildComparisonRows(routes, singles), std::cout);
      break;
    }
    case 5: {
      if (!mapLoaded) {
        std::cout << "Peta belum dimuat. Pilih menu 1 dulu.\n";
        break;
      }

      // Minta titik awal dan tujuan sebagai (baris, kolom).
      int startRow = -1;
      int startCol = -1;
      int goalRow = -1;
      int goalCol = -1;
      if (!readInt("Baris awal: ", startRow) ||
          !readInt("Kolom awal: ", startCol) ||
          !readInt("Baris tujuan: ", goalRow) ||
          !readInt("Kolom tujuan: ", goalCol)) {
        if (std::cin.eof()) {
          choice = 0;
        }
        break;
      }

      if (!validateEndpoints(map, startRow, startCol, goalRow, goalCol,
                             std::cout)) {
        break;
      }

      // Nama file keluaran; kosong berarti result.json.
      std::string outFile;
      std::cout << "Nama file JSON [result.json]: ";
      std::getline(std::cin, outFile);
      if (outFile.empty()) {
        outFile = "result.json";
      }

      Graph graph;
      buildGraph(map, graph);

      const int startId = cellToId(map, startRow, startCol);
      const int goalId = cellToId(map, goalRow, goalCol);

      SearchStats stats;
      std::vector<RouteResult> routes =
          paretoDijkstra(graph, startId, goalId, stats);
      assignNicknames(routes);

      std::vector<RouteResult> singles;
      if (!routes.empty()) {
        singles.reserve(NUM_CRITERIA);
        for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
          singles.push_back(dijkstraSingle(graph, startId, goalId, criterion));
        }
      }

      if (!writeResultJson(outFile, map, mapFile, startId, goalId, routes,
                           singles, stats)) {
        std::cout << "Gagal menulis file: " << outFile << "\n";
        break;
      }

      const int paretoOnly = countParetoOnlyRoutes(routes, singles);
      std::cout << "JSON tertulis ke " << outFile << ": " << routes.size()
                << " rute, hanya Pareto: " << paretoOnly << ", "
                << stats.labelsCreated << " label, " << stats.timeMs
                << " ms.\n";
      break;
    }
    case 0:
      std::cout << "Sampai jumpa.\n";
      break;
    default:
      std::cout << "Pilihan tidak dikenal.\n";
    }
  }
  return 0;
}