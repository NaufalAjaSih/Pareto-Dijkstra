#include <cassert>
#include <iostream>
#include <vector>

#include "pareto.h"

// Membuat label dengan node, biaya, dan induk tertentu.
Label makeLabel(int nodeId, double distance, int parentLabel) {
  Label label;
  label.nodeId = nodeId;
  label.totalCost = CostVector{distance, distance * 1.5, distance * 110.0,
                               distance * 800.0};
  label.parentLabel = parentLabel;
  label.alive = true;
  return label;
}

int main() {
  // ---- Contoh kartu F2-09: rantai induk A, B, C -> jalur [A, B, C] ----
  std::vector<Label> pool;
  pool.push_back(makeLabel(10, 0.0, -1)); // label awal A (node 10)
  pool.push_back(makeLabel(11, 1.0, 0));  // label B (node 11)
  pool.push_back(makeLabel(12, 2.0, 1));  // label tujuan C (node 12)

  RouteResult route = buildRoute(pool, 2);
  assert(route.path.size() == 3);
  assert(route.path[0] == 10);
  assert(route.path[1] == 11);
  assert(route.path[2] == 12);
  // Total biaya diambil dari label tujuan, bukan dijumlah ulang.
  assert(route.totalCost.distance == pool[2].totalCost.distance);
  assert(route.totalCost.time == pool[2].totalCost.time);
  assert(route.totalCost.energy == pool[2].totalCost.energy);
  assert(route.totalCost.cost == pool[2].totalCost.cost);

  // ---- Rute satu label: awal sama dengan tujuan ----
  RouteResult single = buildRoute(pool, 0);
  assert(single.path.size() == 1);
  assert(single.path[0] == 10);
  assert(single.totalCost.distance == 0.0);

  // ---- Indeks label tidak valid ----
  RouteResult invalidNeg = buildRoute(pool, -1);
  assert(invalidNeg.path.empty());
  assert(invalidNeg.totalCost.distance == 0.0);

  RouteResult invalidBig = buildRoute(pool, 3);
  assert(invalidBig.path.empty());
  assert(invalidBig.totalCost.distance == 0.0);

  RouteResult emptyPool = buildRoute(std::vector<Label>(), 0);
  assert(emptyPool.path.empty());

  // ---- Rantai induk melingkar: harus berhenti, bukan hang ----
  std::vector<Label> cycle;
  cycle.push_back(makeLabel(20, 0.0, 1));
  cycle.push_back(makeLabel(21, 0.0, 0));
  RouteResult cyclic = buildRoute(cycle, 0);
  assert(cyclic.path.empty());

  // ---- Parent menunjuk label di luar pool: jalur tidak lengkap, tolak ----
  std::vector<Label> broken;
  broken.push_back(makeLabel(30, 0.0, -1));
  broken.push_back(makeLabel(31, 0.0, 5));
  RouteResult brokenRoute = buildRoute(broken, 1);
  assert(brokenRoute.path.empty());

  std::cout << "Semua test F2-09 lolos\n";
  return 0;
}
