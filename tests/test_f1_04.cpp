#include <cassert>
#include <iostream>
#include "graph.h"

int main() {
    GridMap map;
    map.width = 5;
    map.height = 3;
    map.cells = { "..T#K",
                  "A.S.U",
                  "#...." };

    // ---- cellToId ----
    assert(cellToId(map, 0, 0) == 0);
    assert(cellToId(map, 1, 2) == 7);
    assert(cellToId(map, 2, 4) == 14);
    assert(cellToId(map, -1, 0) == -1);
    assert(cellToId(map, 0, -1) == -1);
    assert(cellToId(map, 0, 5) == -1);
    assert(cellToId(map, 3, 0) == -1);

    // ---- idToCell ----
    int r, c;
    assert(idToCell(map, 0, r, c) && r == 0 && c == 0);
    assert(idToCell(map, 7, r, c) && r == 1 && c == 2);
    assert(idToCell(map, 14, r, c) && r == 2 && c == 4);
    assert(!idToCell(map, 15, r, c) && r == -1 && c == -1);
    assert(!idToCell(map, -1, r, c) && r == -1 && c == -1);

    // ---- bolak-balik untuk semua sel ----
    for (int id = 0; id < map.width * map.height; ++id) {
        assert(idToCell(map, id, r, c));
        assert(cellToId(map, r, c) == id);
    }

    // ---- isWalkable ----
    assert(isWalkable(map, 0, 0));
    assert(isWalkable(map, 0, 2));
    assert(isWalkable(map, 0, 4));
    assert(isWalkable(map, 1, 0));
    assert(isWalkable(map, 1, 2));
    assert(isWalkable(map, 1, 4));
    assert(!isWalkable(map, 0, 3));
    assert(!isWalkable(map, 2, 0));
    assert(!isWalkable(map, -1, 0));
    assert(!isWalkable(map, 0, 5));
    assert(!isWalkable(map, 3, 0));

    std::cout << "Semua test F1-04 lolos\n";
    return 0;
}