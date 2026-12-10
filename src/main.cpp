#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

#include "dijkstra.h"
#include "display.h"
#include "generator.h"
#include "graph.h"
#include "pareto.h"
#include "types.h"

// Menampilkan daftar menu di terminal.
void printMenu() {
  std::cout << "\n=== Pareto Dijkstra ===\n";
  std::cout << "1. Muat peta\n";
  std::cout << "2. Tampilkan peta\n";
  std::cout << "3. Info graf\n";
  std::cout << "4. Cari rute\n";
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

int main() {
  GridMap map;
  bool mapLoaded = false;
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

      // Validasi titik awal.
      const bool startInside = startRow >= 0 && startRow < map.height &&
                               startCol >= 0 && startCol < map.width;
      if (!startInside) {
        std::cout << "Titik awal di luar peta.\n";
        break;
      }
      if (!isWalkable(map, startRow, startCol)) {
        std::cout << "Titik awal adalah rintangan ('#'), tidak bisa dilewati.\n";
        break;
      }

      // Validasi titik tujuan.
      const bool goalInside = goalRow >= 0 && goalRow < map.height &&
                              goalCol >= 0 && goalCol < map.width;
      if (!goalInside) {
        std::cout << "Titik tujuan di luar peta.\n";
        break;
      }
      if (!isWalkable(map, goalRow, goalCol)) {
        std::cout << "Titik tujuan adalah rintangan ('#'), tidak bisa dilewati.\n";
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

      // Pembanding: Dijkstra biasa untuk tiap kriteria.
      static const char* CRITERIA_NAMES[NUM_CRITERIA] = {"Jarak", "Waktu",
                                                         "Energi", "Biaya"};
      std::cout << "\n=== Perbandingan Dijkstra Biasa ===\n";
      for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
        const RouteResult single =
            dijkstraSingle(graph, startId, goalId, criterion);
        std::cout << "  " << std::left << std::setw(7)
                  << CRITERIA_NAMES[criterion] << std::right << " : ";
        if (single.path.empty()) {
          std::cout << "tidak ada rute\n";
          continue;
        }
        std::cout << (single.path.size() - 1) << " langkah, "
                  << single.totalCost.distance << " km, "
                  << single.totalCost.time << " mnt, "
                  << single.totalCost.energy << " Wh, Rp"
                  << single.totalCost.cost << "\n";
      }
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