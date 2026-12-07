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

// ---------- F2-04 ----------
bool weaklyDominates(const CostVector& a, const CostVector& b) {
    for (int i = 0; i < NUM_CRITERIA; ++i) {
        // Begitu a lebih buruk di satu kriteria, a tidak weakly-dominates b.
        if (getValue(a, i) > getValue(b, i) + EPSILON) {
            return false;
        }
    }
    return true;
}

bool dominates(const CostVector& a, const CostVector& b) {
    bool strictlyBetter = false;

    for (int i = 0; i < NUM_CRITERIA; ++i) {
        const double av = getValue(a, i);
        const double bv = getValue(b, i);

        // a lebih buruk di kriteria ini -> tidak mungkin mendominasi.
        if (av > bv + EPSILON) {
            return false;
        }
        // a lebih baik di kriteria ini -> catat sebagai bukti dominasi.
        if (av < bv - EPSILON) {
            strictlyBetter = true;
        }
    }

    // Harus tidak lebih buruk di semua kriteria DAN lebih baik di minimal satu.
    return strictlyBetter;
}
