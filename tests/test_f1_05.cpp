#include <cassert>
#include <iostream>
#include "graph.h"

static bool sama(const CostVector& v, double d, double t, double e, double c) {
    return v.distance == d && v.time == t && v.energy == e && v.cost == c;
}

int main() {
    // ---- semua jenis kotak yang bisa dilewati ----
    assert(sama(getStepCost('.'), 1.0, 1.5,  110.0,  800.0));
    assert(sama(getStepCost('T'), 1.0, 0.75,  85.0, 1500.0)); // contoh spec
    assert(sama(getStepCost('A'), 1.0, 1.0,   95.0, 1100.0));
    assert(sama(getStepCost('K'), 1.0, 2.4,  130.0,  700.0)); // contoh spec
    assert(sama(getStepCost('S'), 1.0, 3.0,  150.0,  600.0));
    assert(sama(getStepCost('U'), 1.0, 2.0,  180.0, 1000.0));

    // ---- rintangan dan huruf tak dikenal: sesuai spec, kembalikan semua nol ----
    assert(sama(getStepCost('#'), 0.0, 0.0, 0.0, 0.0));
    assert(sama(getStepCost('X'), 0.0, 0.0, 0.0, 0.0));
    assert(sama(getStepCost(' '), 0.0, 0.0, 0.0, 0.0));

    std::cout << "Semua test F1-05 lolos\n";
    return 0;
}
