#include <cassert>
#include <iostream>
#include "graph.h"

int main() {
    // Peta 12 x 6 dari Bagian 4.1 spec Fase 1.
    GridMap map;
    map.width = 12;
    map.height = 6;
    map.cells = {
        "############",
        "#..TTTTTT..#",
        "#.##....##.#",
        "#K#......#.#",
        "#KKKKKKKU..#",
        "############",
    };

    // ---- cellToId ----
    assert(cellToId(map, 0, 0) == 0);
    assert(cellToId(map, 1, 3) == 15);   // contoh spec
    assert(cellToId(map, 4, 8) == 56);
    assert(cellToId(map, 5, 11) == 71);
    assert(cellToId(map, -1, 0) == -1);
    assert(cellToId(map, 0, -1) == -1);
    assert(cellToId(map, 0, 12) == -1);
    assert(cellToId(map, 6, 0) == -1);

    // ---- idToCell ----
    int r, c;
    idToCell(map, 0, r, c);
    assert(r == 0 && c == 0);
    idToCell(map, 15, r, c);             // contoh spec
    assert(r == 1 && c == 3);
    idToCell(map, 56, r, c);
    assert(r == 4 && c == 8);
    idToCell(map, 71, r, c);
    assert(r == 5 && c == 11);
    idToCell(map, 72, r, c);             // di luar peta
    assert(r == -1 && c == -1);
    idToCell(map, -1, r, c);
    assert(r == -1 && c == -1);

    // ---- bolak-balik untuk semua sel ----
    for (int id = 0; id < map.width * map.height; ++id) {
        idToCell(map, id, r, c);
        assert(cellToId(map, r, c) == id);
    }

    // ---- isWalkable ----
    assert(!isWalkable(map, 0, 0));      // contoh spec: rintangan
    assert(isWalkable(map, 1, 1));       // contoh spec: jalan
    assert(!isWalkable(map, -1, 5));     // contoh spec: di luar peta
    assert(isWalkable(map, 1, 3));       // 'T'
    assert(isWalkable(map, 3, 1));       // 'K'
    assert(isWalkable(map, 4, 8));       // 'U'
    assert(!isWalkable(map, 2, 2));      // '#'
    assert(!isWalkable(map, 0, 12));     // kolom terlalu besar
    assert(!isWalkable(map, 6, 0));      // baris terlalu besar

    std::cout << "Semua test F1-04 lolos\n";
    return 0;
}
