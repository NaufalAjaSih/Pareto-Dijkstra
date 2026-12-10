// F2-15: tes end-to-end Fase 2.
// Merangkai seluruh rantai: loadMap -> buildGraph -> paretoDijkstra ->
// buildRoute (di dalam paretoDijkstra) -> assignNicknames, lalu membandingkan
// angka dengan tabel Bagian 4.6 dan menelusuri kasus tepi Bagian 4.7.

#include <cassert>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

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

// Jumlah ulang harga semua kotak yang dimasuki sepanjang jalur.
static CostVector rekonstruksiCost(const GridMap& map,
                                   const std::vector<int>& path) {
    CostVector total = zeroCost();
    for (size_t i = 1; i < path.size(); ++i) {
        int row = -1;
        int col = -1;
        idToCell(map, path[i], row, col);
        assert(row >= 0 && col >= 0);
        total = addCost(total, getStepCost(map.cells[row][col]));
    }
    return total;
}

// Cek satu rute: ujung jalur, total biaya, hasil jumlah ulang, dan tiap edge.
static void cekRute(const GridMap& map, const Graph& graph,
                    const RouteResult& route, int startId, int goalId, double d,
                    double t, double e, double c) {
    assert(!route.path.empty());
    assert(route.path.front() == startId);
    assert(route.path.back() == goalId);
    assert(samaCost(route.totalCost, d, t, e, c));
    assert(samaCost(rekonstruksiCost(map, route.path), d, t, e, c));

    for (size_t i = 1; i < route.path.size(); ++i) {
        bool ketemu = false;
        for (const Edge& edge : graph.adjList[route.path[i - 1]]) {
            if (edge.to == route.path[i]) {
                ketemu = true;
                break;
            }
        }
        assert(ketemu);
    }
}

int main() {
    // ============================================================
    // 1. Bagian 4.6: tiny_10x10 dari (4,1) ke (4,8)
    // ============================================================
    GridMap tiny;
    assert(loadMap("maps/tiny_10x10.txt", tiny));

    Graph graphTiny;
    buildGraph(tiny, graphTiny);

    const int startId = cellToId(tiny, 4, 1); // 41
    const int goalId = cellToId(tiny, 4, 8);  // 48
    assert(startId == 41);
    assert(goalId == 48);

    SearchStats stats;
    std::vector<RouteResult> routes =
        paretoDijkstra(graphTiny, startId, goalId, stats);
    assert(routes.size() == 3);
    assignNicknames(routes);

    // Julukan persis sesuai tabel Bagian 4.6.
    assert(routes[0].nickname == "Terpendek, Paling Hemat Energi");
    assert(routes[1].nickname == "Tercepat");
    assert(routes[2].nickname == "Termurah");

    // Empat angka tiap rute persis sesuai tabel.
    cekRute(tiny, graphTiny, routes[0], startId, goalId, 7.0, 10.5, 935.0,
            7100.0);
    cekRute(tiny, graphTiny, routes[1], startId, goalId, 11.0, 9.0, 960.0,
            15800.0);
    cekRute(tiny, graphTiny, routes[2], startId, goalId, 11.0, 31.5, 1610.0,
            6800.0);

    // Rute 15 km / Rp10.200 tidak boleh muncul (didominasi rute 3).
    for (const RouteResult& route : routes) {
        assert(!dekat(route.totalCost.distance, 15.0));
        assert(!dekat(route.totalCost.cost, 10200.0));
    }

    // Statistik wajar dan pencarian tidak terpotong.
    assert(!stats.truncated);
    assert(stats.labelsCreated > 0);
    assert(stats.labelsPruned > 0);
    assert(stats.timeMs >= 0.0);

    // Pembanding Dijkstra biasa: tiap kriteria menemukan salah satu rute.
    std::vector<RouteResult> singles;
    for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
        const RouteResult single =
            dijkstraSingle(graphTiny, startId, goalId, criterion);
        assert(!single.path.empty());
        singles.push_back(single);
    }
    // Ketiga rute Pareto adalah yang terbaik di salah satu kriteria.
    assert(countParetoOnlyRoutes(routes, singles) == 0);

    // ============================================================
    // 2. Kasus tepi Bagian 4.7: awal sama dengan tujuan
    // ============================================================
    SearchStats statsSama;
    std::vector<RouteResult> sama =
        paretoDijkstra(graphTiny, startId, startId, statsSama);
    assert(sama.size() == 1);
    assert(sama[0].path.size() == 1);
    assert(sama[0].path[0] == startId);
    assert(samaCost(sama[0].totalCost, 0.0, 0.0, 0.0, 0.0));

    // ============================================================
    // 3. Kasus tepi: titik awal/tujuan rintangan atau di luar peta
    // ============================================================
    SearchStats statsSalah;
    assert(paretoDijkstra(graphTiny, 0, goalId, statsSalah).empty()); // '#' 
    assert(paretoDijkstra(graphTiny, startId, 0, statsSalah).empty()); // '#'
    assert(paretoDijkstra(graphTiny, -1, goalId, statsSalah).empty());
    assert(paretoDijkstra(graphTiny, startId, graphTiny.numNodes, statsSalah)
               .empty());

    Graph graphKosong;
    graphKosong.numNodes = 0;
    assert(paretoDijkstra(graphKosong, 0, 0, statsSalah).empty());

    // ============================================================
    // 4. Peta uji Fase 1: jalur lurus hanya punya satu rute
    // ============================================================
    GridMap lurus;
    assert(loadMap("maps/uji_a_lurus_10x6.txt", lurus));
    Graph graphLurus;
    buildGraph(lurus, graphLurus);

    const int lurusStart = cellToId(lurus, 2, 1);
    const int lurusGoal = cellToId(lurus, 2, 8);
    SearchStats statsLurus;
    std::vector<RouteResult> ruteLurus =
        paretoDijkstra(graphLurus, lurusStart, lurusGoal, statsLurus);
    assert(ruteLurus.size() == 1);
    // 7 kotak jalan biasa dimasuki.
    cekRute(lurus, graphLurus, ruteLurus[0], lurusStart, lurusGoal, 7.0, 10.5,
            770.0, 5600.0);

    // ============================================================
    // 5. Peta uji Fase 1: dua jalur beda jenis (Tol vs Kampung)
    // ============================================================
    GridMap dua;
    assert(loadMap("maps/uji_b_dua_jalur_10x7.txt", dua));
    Graph graphDua;
    buildGraph(dua, graphDua);

    const int duaStart = cellToId(dua, 1, 1);
    const int duaGoal = cellToId(dua, 5, 8);
    SearchStats statsDua;
    std::vector<RouteResult> ruteDua =
        paretoDijkstra(graphDua, duaStart, duaGoal, statsDua);

    // Jalur atas (tol) vs jalur bawah (kampung) tidak saling mendominasi:
    // tol lebih cepat & hemat energi, kampung lebih murah.
    assert(ruteDua.size() == 2);
    // Jalur atas: 6 tol + 5 jalan biasa = 11 langkah.
    cekRute(dua, graphDua, ruteDua[0], duaStart, duaGoal, 11.0, 12.0, 1060.0,
            13000.0);
    // Jalur bawah: 4 jalan biasa + 6 kampung + 1 jalan biasa = 11 langkah.
    cekRute(dua, graphDua, ruteDua[1], duaStart, duaGoal, 11.0, 21.9, 1330.0,
            8200.0);

    // ============================================================
    // 6. Peta uji Fase 1: dua area terpisah rintangan -> tidak ada rute
    // ============================================================
    GridMap terpisah;
    assert(loadMap("maps/uji_c_terpisah_8x6.txt", terpisah));
    Graph graphTerpisah;
    buildGraph(terpisah, graphTerpisah);

    SearchStats statsTerpisah;
    std::vector<RouteResult> tidakAda = paretoDijkstra(
        graphTerpisah, cellToId(terpisah, 1, 1), cellToId(terpisah, 1, 6),
        statsTerpisah);
    assert(tidakAda.empty());
    assert(!statsTerpisah.truncated);

    // ============================================================
    // Catatan: jalur MAX_LABELS (truncated = true) tidak diuji di sini karena
    // batasnya 4.000.000 label dan tidak praktis dibuat di tes unit. Jalan
    // kode tersebut ditandai di pareto.cpp dan diperiksa saat uji 100x100.
    // ============================================================

    std::cout << "Semua test F2-15 lolos\n";
    return 0;
}
