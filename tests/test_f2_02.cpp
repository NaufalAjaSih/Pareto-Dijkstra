#include <cassert>
#include <iostream>
#include "generator.h"
#include "graph.h"

static bool sama(const CostVector& v, double d, double t, double e, double c) {
    return v.distance == d && v.time == t && v.energy == e && v.cost == c;
}

int main() {
    // ---- F2-02: dua jenis kotak baru harus punya bobot sesuai tabel ----
    assert(sama(getStepCost('A'), 1.0, 1.0, 95.0, 1100.0));
    assert(sama(getStepCost('S'), 1.0, 3.0, 150.0, 600.0));

    // ---- loadMap harus menerima peta yang memakai ketujuh jenis kotak ----
    GridMap map;
    assert(loadMap("maps/map_12x6_valid.txt", map));
    assert(map.width == 12);
    assert(map.height == 6);

    // ---- syarat F2-02: tiny_10x10.txt harus termuat tanpa error ----
    GridMap tiny;
    assert(loadMap("maps/tiny_10x10.txt", tiny));
    assert(tiny.width == 10);
    assert(tiny.height == 10);

    bool adaArteri = false;
    bool adaTikus = false;
    for (const std::string& baris : tiny.cells) {
        for (char c : baris) {
            if (c == 'A') adaArteri = true;
            if (c == 'S') adaTikus = true;
        }
    }
    assert(adaArteri);
    assert(adaTikus);

    std::cout << "Semua test F2-02 lolos\n";
    return 0;
}
