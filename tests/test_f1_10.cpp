// F1-10: verifikasi peta demo 100x100.
// maps/map_01.txt memakai format Bagian 4.1: header "100 100" lalu grid 100x100.

#include <cassert>
#include <iostream>
#include <string>
#include "generator.h"

int main() {
    // 1. loadMap memuat peta demo dengan ukuran yang benar.
    GridMap m;
    assert(loadMap("maps/map_01.txt", m));
    assert(m.width == 100 && m.height == 100);
    assert(static_cast<int>(m.cells.size()) == 100);

    // 2. Semua sel memakai karakter valid; sebagian besar adalah rintangan.
    long obstacle = 0;
    long road = 0;
    for (const std::string& row : m.cells) {
        assert(row.size() == 100);
        for (char c : row) {
            assert(c == '#' || c == '.' || c == 'T' || c == 'K' ||
                   c == 'U' || c == 'A' || c == 'S');
            if (c == '#') {
                ++obstacle;
            } else {
                ++road;
            }
        }
    }
    assert(obstacle + road == 10000);
    assert(obstacle > road); // sebagian besar kotak adalah rintangan

    std::cout << "=== Semua test F1-10 lolos (" << road << " jalan, "
              << obstacle << " rintangan) ===\n";
    return 0;
}
