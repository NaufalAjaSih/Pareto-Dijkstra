#pragma once

#include <iostream>
#include <vector>

#include "types.h"

// ---------- F3-04 ----------
// Cari nomor rute Pareto (mulai dari 1) yang keempat kriteria biayanya sama
// dengan single dalam toleransi EPSILON. Mengembalikan 0 bila tidak ada yang cocok.
int findMatchingRoute(const RouteResult& single,
                      const std::vector<RouteResult>& routes);

// ---------- F4-10 ----------
// Satu baris tabel pembanding Dijkstra vs Pareto untuk satu kriteria.
struct ComparisonRow {
  int criterion;             // 0 jarak, 1 waktu, 2 energi, 3 biaya
  const char* criterionName; // Nama kriteria untuk tampilan
  bool dijkstraFound;        // Dijkstra menemukan rute untuk kriteria ini
  double dijkstraValue;      // Nilai kriteria dari rute Dijkstra
  double paretoBestValue;    // Nilai kriteria terbaik di himpunan Pareto
  bool matches;              // Rute Dijkstra ada di Pareto (biaya 4 kriteria sama)
};

// Bangun baris tabel untuk semua kriteria. Nilai Pareto terbaik adalah minimum
// nilai kriteria di antara rute Pareto. Bila himpunan Pareto kosong, hasil
// kosong (pemanggil akan mencetak pesan "tidak ada jalur").
std::vector<ComparisonRow> buildComparisonRows(
    const std::vector<RouteResult>& pareto,
    const std::vector<RouteResult>& singles);

// Cetak tabel: kriteria, nilai terbaik Dijkstra, nilai terbaik Pareto, status
// cocok/tidak cocok. Status cocok memakai pencocokan biaya 4 kriteria
// (findMatchingRoute), bukan hanya nilai satu kriteria.
void printComparisonTable(const std::vector<ComparisonRow>& rows,
                         std::ostream& os = std::cout);