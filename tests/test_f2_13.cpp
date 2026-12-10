#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "display.h"
#include "generator.h"
#include "graph.h"
#include "pareto.h"

static int countSubstring(const std::string& text, const std::string& needle) {
    int count = 0;
    std::string::size_type pos = 0;
    while ((pos = text.find(needle, pos)) != std::string::npos) {
        ++count;
        pos += needle.size();
    }
    return count;
}

int main() {
    // ---- Siapkan 3 rute resmi dari tiny_10x10.txt ----
    GridMap map;
    assert(loadMap("maps/tiny_10x10.txt", map));

    Graph graph;
    buildGraph(map, graph);

    SearchStats stats;
    std::vector<RouteResult> routes =
        paretoDijkstra(graph, cellToId(map, 4, 1), cellToId(map, 4, 8), stats);
    assert(routes.size() == 3);
    assignNicknames(routes);

    std::ostringstream out;
    printRoutes(map, routes, out);
    const std::string text = out.str();

    // ---- Detail ketiga rute ----
    assert(countSubstring(text, " dari 3\n") == 3);
    assert(text.find("Rute 1 dari 3") != std::string::npos);
    assert(text.find("Rute 2 dari 3") != std::string::npos);
    assert(text.find("Rute 3 dari 3") != std::string::npos);

    assert(text.find("Terpendek, Paling Hemat Energi") != std::string::npos);
    assert(text.find("Tercepat") != std::string::npos);
    assert(text.find("Termurah") != std::string::npos);

    assert(text.find("Langkah : 7") != std::string::npos);
    assert(text.find("Langkah : 11") != std::string::npos);

    assert(text.find("Jarak   : 7 km") != std::string::npos);
    assert(text.find("Waktu   : 10.5 menit") != std::string::npos);
    assert(text.find("Energi  : 935 Wh") != std::string::npos);
    assert(text.find("Biaya   : Rp7100") != std::string::npos);
    assert(text.find("Biaya   : Rp15800") != std::string::npos);
    assert(text.find("Biaya   : Rp6800") != std::string::npos);

    // Titik awal dan tujuan dalam (baris, kolom).
    assert(text.find("Awal    : (4, 1)") != std::string::npos);
    assert(text.find("Tujuan  : (4, 8)") != std::string::npos);

    // Jalur id ikut ditampilkan.
    assert(text.find("Jalur   : 41 -> ") != std::string::npos);
    assert(text.find(" -> 48") != std::string::npos);

    // ---- Tabel ringkas ----
    assert(text.find("=== Ringkasan Rute ===") != std::string::npos);
    assert(text.find("Julukan") != std::string::npos);
    assert(text.find("Langkah") != std::string::npos);
    assert(text.find("Jarak(km)") != std::string::npos);
    assert(text.find("Waktu(mnt)") != std::string::npos);
    assert(text.find("Energi(Wh)") != std::string::npos);
    assert(text.find("Biaya(Rp)") != std::string::npos);

    // ---- Daftar rute kosong: pesan jelas, tidak crash ----
    std::ostringstream outKosong;
    printRoutes(map, {}, outKosong);
    assert(outKosong.str().find("Tidak ada rute untuk ditampilkan") !=
           std::string::npos);

    // ---- Jalur panjang diringkas ----
    RouteResult panjang;
    panjang.nickname = "Uji";
    panjang.totalCost = {30.0, 45.0, 3300.0, 24000.0};
    for (int id = 0; id < 30; ++id) {
        panjang.path.push_back(id);
    }
    std::ostringstream outPanjang;
    printRoutes(map, {panjang}, outPanjang);
    assert(outPanjang.str().find(" -> ... -> ") != std::string::npos);

    // ---- Rute dengan jalur kosong tidak membuat crash ----
    RouteResult kosong;
    kosong.nickname = "Kosong";
    std::ostringstream outRuteKosong;
    printRoutes(map, {kosong}, outRuteKosong);
    assert(outRuteKosong.str().find("(kosong)") != std::string::npos);
    assert(outRuteKosong.str().find("Awal    :") == std::string::npos);

    std::cout << "Semua test F2-13 lolos\n";
    return 0;
}
