#include <cassert>
#include <iostream>
#include "cost.h"

static CostVector cv(double d, double t, double e, double c) {
    return { d, t, e, c };
}

int main() {
    // ---- Kasus 1: A lebih baik di semua kriteria -> A mendominasi B ----
    const CostVector a = cv(1.0, 1.0, 1.0, 1.0);
    const CostVector b = cv(2.0, 2.0, 2.0, 2.0);
    assert(dominates(a, b));
    assert(!dominates(b, a));
    assert(weaklyDominates(a, b));
    assert(!weaklyDominates(b, a));

    // ---- Kasus 2: trade-off -> tidak saling mendominasi ----
    const CostVector murah = cv(1.0, 5.0, 1.0, 1.0);
    const CostVector cepat = cv(2.0, 2.0, 2.0, 2.0);
    assert(!dominates(murah, cepat));
    assert(!dominates(cepat, murah));
    assert(!weaklyDominates(murah, cepat));
    assert(!weaklyDominates(cepat, murah));

    // ---- Kasus 3: sama persis -> tidak ada yang mendominasi ----
    const CostVector sama1 = cv(3.0, 3.0, 3.0, 3.0);
    const CostVector sama2 = cv(3.0, 3.0, 3.0, 3.0);
    assert(!dominates(sama1, sama2));
    assert(weaklyDominates(sama1, sama2));

    // ---- Kasus 4: sama di semua kecuali satu lebih baik -> mendominasi ----
    assert(dominates(cv(1.0, 1.0, 1.0, 1.0), cv(1.0, 2.0, 1.0, 1.0)));
    assert(weaklyDominates(cv(1.0, 1.0, 1.0, 1.0), cv(1.0, 2.0, 1.0, 1.0)));

    // ---- Kasus 5: selisih di bawah EPSILON dianggap sama ----
    assert(!dominates(cv(1.0, 1.0, 1.0, 1.0), cv(1.0 + 5e-10, 1.0, 1.0, 1.0)));
    assert(weaklyDominates(cv(1.0, 1.0, 1.0, 1.0), cv(1.0 + 5e-10, 1.0, 1.0, 1.0)));

    // ---- Kasus 6: selisih di atas EPSILON tetap dianggap berbeda ----
    assert(dominates(cv(1.0, 1.0, 1.0, 1.0), cv(1.0 + 1e-6, 1.0, 1.0, 1.0)));
    assert(!dominates(cv(1.0 + 1e-6, 1.0, 1.0, 1.0), cv(1.0, 1.0, 1.0, 1.0)));

    std::cout << "Semua test F2-04 lolos\n";
    return 0;
}
