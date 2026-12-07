#include "cost.h"

// ---------- F2-03 ----------
CostVector zeroCost() {
    return { 0.0, 0.0, 0.0, 0.0 };
}

CostVector addCost(const CostVector& a, const CostVector& b) {
    return {
        a.distance + b.distance,
        a.time     + b.time,
        a.energy   + b.energy,
        a.cost     + b.cost
    };
}

double getValue(const CostVector& c, int criterion) {
    switch (criterion) {
        case 0: return c.distance;
        case 1: return c.time;
        case 2: return c.energy;
        case 3: return c.cost;
        default:
            // Kriteria di luar 0..3 tidak punya nilai; kembalikan 0.
            return 0.0;
    }
}
