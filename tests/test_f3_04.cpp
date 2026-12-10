#include <cassert>
#include <iostream>
#include <vector>

#include "compare.h"
#include "dijkstra.h"
#include "generator.h"
#include "graph.h"
#include "pareto.h"

static RouteResult buatRute(double d, double t, double e, double c) {
  RouteResult route;
  route.totalCost = {d, t, e, c};
  route.path = {0, 1};
  return route;
}

int main() {
  // 1. Contoh uji kartu F3-04: tiny_10x10.txt (4,1) -> (4,8)
  //    Keempat hasil Dijkstra cocok dengan rute 1, 2, 1, dan 3; paretoOnlyCount = 0.
  GridMap map;
  assert(loadMap("maps/tiny_10x10.txt", map));

  Graph graph;
  buildGraph(map, graph);

  const int startId = cellToId(map, 4, 1);
  const int goalId = cellToId(map, 4, 8);

  SearchStats stats = {0, 0, 0.0, false};
  std::vector<RouteResult> routes =
      paretoDijkstra(graph, startId, goalId, stats);
  assert(routes.size() == 3);

  std::vector<RouteResult> singles;
  for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
    RouteResult single = dijkstraSingle(graph, startId, goalId, criterion);
    assert(!single.path.empty());
    singles.push_back(single);
  }

  assert(findMatchingRoute(singles[0], routes) == 1); // distance
  assert(findMatchingRoute(singles[1], routes) == 2); // time
  assert(findMatchingRoute(singles[2], routes) == 1); // energy
  assert(findMatchingRoute(singles[3], routes) == 3); // cost
  assert(countParetoOnlyRoutes(routes, singles) == 0);

  // 2. Tidak cocok -> 0, dan rute kompromi terhitung pada paretoOnlyCount
  const RouteResult ruteKompromi = buatRute(8.5, 10.0, 950.0, 9500.0);
  const std::vector<RouteResult> denganKompromi = {
      routes[0], ruteKompromi, routes[1], routes[2]};
  assert(findMatchingRoute(singles[0], denganKompromi) == 1);
  assert(findMatchingRoute(singles[1], denganKompromi) == 3);
  assert(findMatchingRoute(singles[2], denganKompromi) == 1);
  assert(findMatchingRoute(singles[3], denganKompromi) == 4);
  assert(countParetoOnlyRoutes(denganKompromi, singles) == 1);

  const RouteResult tidakAda = buatRute(99.0, 99.0, 99.0, 99.0);
  assert(findMatchingRoute(tidakAda, routes) == 0);

  // 3. Toleransi EPSILON: selisih <= 1e-9 cocok, > 1e-9 tidak cocok
  const RouteResult hampirSama = buatRute(7.0 + 5e-10, 10.5 - 5e-10, 935.0, 7100.0);
  assert(findMatchingRoute(hampirSama, routes) == 1);

  const RouteResult bedaKecil = buatRute(7.0 + 1e-8, 10.5, 935.0, 7100.0);
  assert(findMatchingRoute(bedaKecil, routes) == 0);

  // 4. Daftar rute kosong -> 0
  assert(findMatchingRoute(singles[0], {}) == 0);

  // 5. Duplikat biaya pada routes -> mengembalikan nomor rute pertama (1)
  const std::vector<RouteResult> duplikat = {
      buatRute(1.0, 2.0, 3.0, 4.0),
      buatRute(1.0, 2.0, 3.0, 4.0),
  };
  assert(findMatchingRoute(buatRute(1.0, 2.0, 3.0, 4.0), duplikat) == 1);

  std::cout << "Semua test F3-04 lolos\n";
  return 0;
}
