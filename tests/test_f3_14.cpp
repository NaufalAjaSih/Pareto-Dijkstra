// F3-14: verifikasi peta kedua (rute kompromi).
// Rantai penuh: loadMap -> buildGraph -> paretoDijkstra -> assignNicknames,
// lalu Dijkstra biasa untuk memastikan rute 2 hanya ditemukan Pareto.

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

#include "compare.h"
#include "cost.h"
#include "dijkstra.h"
#include "generator.h"
#include "graph.h"
#include "pareto.h"

static bool dekat(double a, double b) {
    return std::fabs(a - b) < EPSILON;
}

static bool samaCost(const CostVector& v, double d, double t, double e,
                     double c) {
    return dekat(v.distance, d) && dekat(v.time, t) && dekat(v.energy, e) &&
           dekat(v.cost, c);
}

int main() {
    GridMap map;
    assert(loadMap("maps/map_02.txt", map));
    assert(map.width == 100);
    assert(map.height == 100);

    Graph graph;
    buildGraph(map, graph);

    const int startId = cellToId(map, 50, 15);
    const int goalId = cellToId(map, 50, 85);

    SearchStats stats = {0, 0, 0.0, false};
    std::vector<RouteResult> routes =
        paretoDijkstra(graph, startId, goalId, stats);
    assignNicknames(routes);

    // Tiga koridor: tol, arteri (kompromi), dan jalan tikus.
    assert(routes.size() == 3);
    assert(samaCost(routes[0].totalCost, 70.0, 52.5, 5950.0, 105000.0));
    assert(samaCost(routes[1].totalCost, 90.0, 89.75, 8540.0, 99400.0));
    assert(samaCost(routes[2].totalCost, 110.0, 327.75, 16435.0, 66900.0));
    assert(routes[0].nickname == "Terpendek, Tercepat, Paling Hemat Energi");
    assert(routes[1].nickname == "Seimbang");
    assert(routes[2].nickname == "Termurah");

    std::vector<RouteResult> singles;
    for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
        singles.push_back(dijkstraSingle(graph, startId, goalId, criterion));
    }

    // Jarak, waktu, dan energi sama-sama memilih rute tol; biaya memilih rute tikus.
    assert(findMatchingRoute(singles[0], routes) == 1);
    assert(findMatchingRoute(singles[1], routes) == 1);
    assert(findMatchingRoute(singles[2], routes) == 1);
    assert(findMatchingRoute(singles[3], routes) == 3);

    // Rute 2 tidak cocok dengan satu pun hasil Dijkstra.
    assert(countParetoOnlyRoutes(routes, singles) == 1);

    for (const RouteResult& route : routes) {
        assert(!route.path.empty());
        assert(route.path.front() == startId);
        assert(route.path.back() == goalId);
    }

    std::cout << "Semua test F3-14 lolos\n";
    return 0;
}
