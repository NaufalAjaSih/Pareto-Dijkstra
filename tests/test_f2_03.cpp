#include <cassert>
#include <cmath>
#include <iostream>
#include "cost.h"

static bool dekat(double a, double b) {
    return std::fabs(a - b) < EPSILON;
}

static bool sama(const CostVector& v, double d, double t, double e, double c) {
    return dekat(v.distance, d) && dekat(v.time, t) &&
           dekat(v.energy, e) && dekat(v.cost, c);
}

int main() {
    // ---- zeroCost: semua kriteria nol ----
    assert(sama(zeroCost(), 0.0, 0.0, 0.0, 0.0));

    // ---- addCost: contoh dari spec F2-03 ----
    const CostVector tol  = { 1.0, 0.75, 85.0, 1500.0 };
    const CostVector arteri = { 1.0, 1.0, 95.0, 1100.0 };
    assert(sama(addCost(tol, arteri), 2.0, 1.75, 180.0, 2600.0));

    // Menambah dengan nol tidak mengubah nilai.
    assert(sama(addCost(arteri, zeroCost()), 1.0, 1.0, 95.0, 1100.0));
    assert(sama(addCost(zeroCost(), arteri), 1.0, 1.0, 95.0, 1100.0));

    // ---- getValue: urutan kriteria 0 jarak, 1 waktu, 2 energi, 3 biaya ----
    const CostVector contoh = { 2.0, 3.5, 150.0, 800.0 };
    assert(dekat(getValue(contoh, 0), 2.0));
    assert(dekat(getValue(contoh, 1), 3.5));
    assert(dekat(getValue(contoh, 2), 150.0));
    assert(dekat(getValue(contoh, 3), 800.0));

    std::cout << "Semua test F2-03 lolos\n";
    return 0;
}
