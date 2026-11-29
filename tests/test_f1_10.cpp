// F1-10: verifikasi peta demo 100x100.
// - maps/map_01.txt adalah grid mentah (tanpa header) yang dipakai web & view_map.py.
// - maps/map_01_with_header.txt adalah grid yang sama + header "100 100" agar bisa
//   dimuat oleh loadMap (format Bagian 4.1).

#include <cassert>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "generator.h"

static std::vector<std::string> readRawLines(const std::string& path) {
    std::ifstream f(path);
    assert(f.is_open());
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        lines.push_back(line);
    }
    return lines;
}

int main() {
    // 1. Grid mentah: 100 baris x 100 karakter, semua karakter valid.
    const std::vector<std::string> raw = readRawLines("maps/map_01.txt");
    assert(raw.size() == 100);

    long obstacle = 0;
    long road = 0;
    for (const std::string& row : raw) {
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

    // 2. Versi ber-header harus berisi grid yang identik.
    std::vector<std::string> withHeader = readRawLines("maps/map_01_with_header.txt");
    assert(!withHeader.empty());
    assert(withHeader[0] == "100 100");
    withHeader.erase(withHeader.begin());
    assert(withHeader == raw);

    // 3. loadMap memuat peta 100x100 dengan benar.
    GridMap m;
    assert(loadMap("maps/map_01_with_header.txt", m));
    assert(m.width == 100 && m.height == 100);
    assert(static_cast<int>(m.cells.size()) == 100);

    std::cout << "=== Semua test F1-10 lolos (" << road << " jalan, "
              << obstacle << " rintangan) ===\n";
    return 0;
}
