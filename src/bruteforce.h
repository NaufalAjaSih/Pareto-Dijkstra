#pragma once

#include <vector>

#include "types.h"

// ---------- F4-07 ----------
// Hasil brute force: rute Pareto yang tersisa, flag jalur terpotong batas,
// dan jumlah jalur lengkap yang ditemukan.
struct BruteForceResult {
  std::vector<RouteResult> routes;
  bool truncated;
  long long pathsFound;
};

// Brute force DFS untuk semua jalur sederhana startId -> goalId, lalu
// menyaring yang tidak dominan dan menggabungkan biaya identik. Digunakan
// hanya untuk peta kecil; maxPaths membatasi jumlah jalur lengkap agar
// eksekusi tidak tak batas.
BruteForceResult bruteForcePareto(const Graph& graph, int startId, int goalId,
                                 int maxPaths = 200000);