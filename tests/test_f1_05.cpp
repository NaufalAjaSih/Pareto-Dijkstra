#include <cassert>
#include <iostream>
#include "graph.h"

static bool sama(const CostVector& v, double d, double t, double e, double c) {
    return v.distance == d && v.time == t && v.energy == e && v.cost == c;
}

int main() {
    CostVector v;

    // ---- versi karakter: semua jenis kotak ----
    assert(getStepCost('.', v) && sama(v, 1.0, 1.5, 110.0,  800.0));
    assert(getStepCost('T', v) && sama(v, 1.0, 0.75, 85.0, 1500.0));
    assert(getStepCost('A', v) && sama(v, 1.0, 1.0,  95.0, 1100.0));
    assert(getStepCost('K', v) && sama(v, 1.0, 2.4, 130.0,  700.0));
    assert(getStepCost('S', v) && sama(v, 1.0, 3.0, 150.0,  600.0));
    assert(getStepCost('U', v) && sama(v, 1.0, 2.0, 180.0, 1000.0));

    // ---- rintangan dan karakter tidak dikenal: false, out tidak berubah ----
    CostVector awal = { 9.0, 9.0, 9.0, 9.0 };
    v = awal;
    assert(!getStepCost('#', v));
    assert(sama(v, 9.0, 9.0, 9.0, 9.0));
    assert(!getStepCost('X', v));
    assert(!getStepCost(' ', v));
    assert(sama(v, 9.0, 9.0, 9.0, 9.0));

    // ---- versi peta ----
    GridMap map;
    map.width = 5;
    map.height = 3;
    map.cells = { "..T#K",
                  "A.S.U",
                  "#...." };

    assert(getStepCost(map, 0, 0, v) && sama(v, 1.0, 1.5, 110.0,  800.0)); // .
    assert(getStepCost(map, 0, 2, v) && sama(v, 1.0, 0.75, 85.0, 1500.0)); // T
    assert(getStepCost(map, 1, 0, v) && sama(v, 1.0, 1.0,  95.0, 1100.0)); // A
    assert(getStepCost(map, 0, 4, v) && sama(v, 1.0, 2.4, 130.0,  700.0)); // K
    assert(getStepCost(map, 1, 2, v) && sama(v, 1.0, 3.0, 150.0,  600.0)); // S
    assert(getStepCost(map, 1, 4, v) && sama(v, 1.0, 2.0, 180.0, 1000.0)); // U

    v = awal;
    assert(!getStepCost(map, 0, 3, v));   // rintangan
    assert(!getStepCost(map, -1, 0, v));  // di luar peta
    assert(!getStepCost(map, 0, 5, v));
    assert(!getStepCost(map, 3, 0, v));
    assert(sama(v, 9.0, 9.0, 9.0, 9.0));  // out tetap utuh

    std::cout << "Semua test F1-05 lolos\n";
    return 0;
}