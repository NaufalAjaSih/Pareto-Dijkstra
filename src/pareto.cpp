#include "pareto.h"

#include <algorithm>

// Mengubah satu label menjadi rute lengkap dengan menelusuri parentLabel
// mundur sampai label awal (-1), lalu membalik urutan node-nya.
RouteResult buildRoute(const std::vector<Label>& pool, int labelIndex) {
  RouteResult route;
  route.totalCost = CostVector{0.0, 0.0, 0.0, 0.0}; // jalur kosong = biaya nol

  // Indeks label tidak valid: anggap tidak ada rute.
  if (labelIndex < 0 || labelIndex >= static_cast<int>(pool.size())) {
    return route;
  }

  int current = labelIndex;
  bool reachedStart = false;

  // Batas langkah = ukuran pool, supaya rantai induk yang melingkar berhenti.
  for (int step = 0; step < static_cast<int>(pool.size()); ++step) {
    if (current < 0 || current >= static_cast<int>(pool.size())) {
      break; // parentLabel menunjuk label yang tidak ada
    }
    route.path.push_back(pool[current].nodeId);
    if (pool[current].parentLabel == -1) {
      reachedStart = true;
      break;
    }
    current = pool[current].parentLabel;
  }

  // Rantai tidak sampai titik awal (melingkar/rusak): jangan kembalikan
  // jalur setengah jadi.
  if (!reachedStart) {
    route.path.clear();
    return route;
  }

  std::reverse(route.path.begin(), route.path.end());
  route.totalCost = pool[labelIndex].totalCost;
  return route;
}
