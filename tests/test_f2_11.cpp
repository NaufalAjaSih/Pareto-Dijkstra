#include <cassert>
#include <iostream>
#include <vector>

#include "cost.h"
#include "dijkstra.h"
#include "generator.h"
#include "graph.h"
#include "pareto.h"

static RouteResult buatRute(double d, double t, double e, double c) {
    RouteResult route;
    route.totalCost = {d, t, e, c};
    route.path = {0, 1}; // isi jalur tidak memengaruhi perbandingan biaya
    return route;
}

int main() {
    // ============================================================
    // 1. tiny_10x10: ketiga rute Pareto adalah yang terbaik di salah satu
    //    kriteria, jadi semuanya ditemukan Dijkstra biasa -> 0.
    // ============================================================
    GridMap map;
    assert(loadMap("maps/tiny_10x10.txt", map));

    Graph graph;
    buildGraph(map, graph);

    const int startId = cellToId(map, 4, 1);
    const int goalId = cellToId(map, 4, 8);

    SearchStats stats;
    std::vector<RouteResult> pareto =
        paretoDijkstra(graph, startId, goalId, stats);
    assert(pareto.size() == 3);

    std::vector<RouteResult> singles;
    for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
        RouteResult single = dijkstraSingle(graph, startId, goalId, criterion);
        assert(!single.path.empty());
        singles.push_back(single);
    }
    assert(singles.size() == 4);
    assert(countParetoOnlyRoutes(pareto, singles) == 0);

    // ============================================================
    // 2. Rute kompromi yang tidak ditemukan Dijkstra biasa dihitung 1
    // ============================================================
    const std::vector<RouteResult> kompromi = {
        buatRute(7.0, 10.5, 935.0, 7100.0), // sama dengan salah satu single
        buatRute(8.0, 11.0, 1000.0, 9000.0) // tidak sama dengan mana pun
    };
    const std::vector<RouteResult> duaSingle = {
        buatRute(7.0, 10.5, 935.0, 7100.0),
        buatRute(11.0, 9.0, 960.0, 15800.0)
    };
    assert(countParetoOnlyRoutes(kompromi, duaSingle) == 1);

    // ============================================================
    // 3. Perbandingan memakai toleransi EPSILON
    // ============================================================
    const std::vector<RouteResult> hampirSama = {
        buatRute(1.0, 1.0, 1.0, 1.0)
    };
    const std::vector<RouteResult> singleHampirSama = {
        buatRute(1.0 + 5e-10, 1.0 - 5e-10, 1.0, 1.0)
    };
    assert(countParetoOnlyRoutes(hampirSama, singleHampirSama) == 0);

    // Beda 1e-8 sudah melebihi EPSILON -> dianggap rute berbeda.
    const std::vector<RouteResult> bedaKecil = {
        buatRute(1.0 + 1e-8, 1.0, 1.0, 1.0)
    };
    assert(countParetoOnlyRoutes(bedaKecil, singleHampirSama) == 1);

    // ============================================================
    // 4. Biaya sama tetapi jalur/julukan berbeda tetap dianggap sama
    // ============================================================
    RouteResult jalurLain = buatRute(2.0, 3.0, 4.0, 5.0);
    jalurLain.path = {9, 8, 7};
    jalurLain.nickname = "Termurah";
    const std::vector<RouteResult> singleSama = {
        buatRute(2.0, 3.0, 4.0, 5.0)
    };
    assert(countParetoOnlyRoutes({jalurLain}, singleSama) == 0);

    // ============================================================
    // 5. Kasus kosong
    // ============================================================
    const std::vector<RouteResult> duaPareto = {
        buatRute(1.0, 2.0, 3.0, 4.0),
        buatRute(5.0, 6.0, 7.0, 8.0)
    };
    // Tidak ada pembanding -> semua rute Pareto dihitung.
    assert(countParetoOnlyRoutes(duaPareto, {}) == 2);
    // Tidak ada rute Pareto -> 0.
    assert(countParetoOnlyRoutes({}, duaSingle) == 0);
    assert(countParetoOnlyRoutes({}, {}) == 0);

    // ============================================================
    // 6. Semua rute Pareto punya pasangan -> 0
    // ============================================================
    const std::vector<RouteResult> semuaCocok = {
        buatRute(1.0, 1.0, 1.0, 1.0),
        buatRute(2.0, 2.0, 2.0, 2.0)
    };
    const std::vector<RouteResult> pembanding = {
        buatRute(1.0, 1.0, 1.0, 1.0),
        buatRute(2.0, 2.0, 2.0, 2.0),
        buatRute(3.0, 3.0, 3.0, 3.0)
    };
    assert(countParetoOnlyRoutes(semuaCocok, pembanding) == 0);

    std::cout << "Semua test F2-11 lolos\n";
    return 0;
}
