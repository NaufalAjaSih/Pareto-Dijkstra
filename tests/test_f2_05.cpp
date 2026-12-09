#include <cassert>
#include <cmath>
#include <iostream>
#include <string>

#include "generator.h"
#include "graph.h"

static bool dekat(double a, double b) {
    return std::fabs(a - b) < EPSILON;
}

static bool samaCost(const CostVector& v, double d, double t, double e, double c) {
    return dekat(v.distance, d) && dekat(v.time, t) &&
           dekat(v.energy, e) && dekat(v.cost, c);
}

// Cari edge from -> to; nullptr bila tidak ada.
static const Edge* findEdge(const Graph& graph, int from, int to) {
    for (const Edge& edge : graph.adjList[from]) {
        if (edge.to == to) {
            return &edge;
        }
    }
    return nullptr;
}

static bool punyaTetangga(const Graph& graph, int from, int to) {
    return findEdge(graph, from, to) != nullptr;
}

int main() {
    // ---- Peta uji resmi F2-05 ----
    GridMap map;
    assert(loadMap("maps/tiny_10x10.txt", map));

    Graph graph;
    buildGraph(map, graph);

    // ---- Ukuran graf ----
    assert(graph.numNodes == 100);
    assert(graph.adjList.size() == 100);

    // ---- Jumlah kotak walkable dan total edge berarah ----
    int walkable = 0;
    long long totalEdges = 0;
    for (int row = 0; row < map.height; ++row) {
        for (int col = 0; col < map.width; ++col) {
            if (map.cells[row][col] != '#') {
                ++walkable;
                const int id = cellToId(map, row, col);
                totalEdges += static_cast<long long>(graph.adjList[id].size());
            }
        }
    }
    assert(walkable == 38);
    assert(totalEdges == 80);

    // ---- Kotak id 41 (baris 4, kolom 1) punya tepat 3 tetangga ----
    // id 31 = 'T' (atas), id 42 = 'A' (kanan), id 51 = 'S' (bawah).
    assert(graph.adjList[41].size() == 3);
    assert(punyaTetangga(graph, 41, 31));
    assert(punyaTetangga(graph, 41, 42));
    assert(punyaTetangga(graph, 41, 51));

    // ---- Bobot edge = harga kotak TUJUAN ----
    const Edge* ke31 = findEdge(graph, 41, 31);
    assert(ke31 != nullptr);
    assert(samaCost(ke31->weight, 1.0, 0.75, 85.0, 1500.0)); // tol

    const Edge* ke42 = findEdge(graph, 41, 42);
    assert(ke42 != nullptr);
    assert(samaCost(ke42->weight, 1.0, 1.0, 95.0, 1100.0)); // arteri

    const Edge* ke51 = findEdge(graph, 41, 51);
    assert(ke51 != nullptr);
    assert(samaCost(ke51->weight, 1.0, 3.0, 150.0, 600.0)); // jalan tikus

    // Arah balik 31 -> 41 memakai harga kotak 41 ('A'), bukan 'T'.
    const Edge* balik = findEdge(graph, 31, 41);
    assert(balik != nullptr);
    assert(samaCost(balik->weight, 1.0, 1.0, 95.0, 1100.0));

    // ---- Rintangan tidak punya simpul/edge ----
    assert(graph.adjList[0].empty()); // id 0 = '#' (baris 0, kolom 0)

    // ---- Tidak ada edge diagonal ----
    // id 42 (baris 4, kolom 2) dan id 51 (baris 5, kolom 1) bersebelahan
    // secara diagonal dan sama-sama walkable, jadi tidak boleh terhubung.
    assert(!punyaTetangga(graph, 42, 51));
    assert(!punyaTetangga(graph, 51, 42));

    // ---- Peta tidak valid menghasilkan graf kosong ----
    GridMap kosong;
    kosong.width = 0;
    kosong.height = 0;
    Graph graphKosong;
    buildGraph(kosong, graphKosong);
    assert(graphKosong.numNodes == 0);
    assert(graphKosong.adjList.empty());

    std::cout << "Semua test F2-05 lolos\n";
    return 0;
}
