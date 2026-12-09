#include <iostream>
#include <limits>
#include <string>

#include "generator.h"
#include "graph.h"
#include "types.h"

// Menampilkan daftar menu di terminal.
void printMenu() {
  std::cout << "\n=== Pareto Dijkstra ===\n";
  std::cout << "1. Muat peta\n";
  std::cout << "2. Tampilkan peta\n";
  std::cout << "3. Info graf\n";
  std::cout << "0. Keluar\n";
  std::cout << "Pilihan: ";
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
      std::cout << "Id kotak: ";
      if (!(std::cin >> id)) {
        if (std::cin.eof()) {
          choice = 0;
          break;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Input harus berupa angka.\n";
        break;
      }
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      printGraphInfo(map, graph, id);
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