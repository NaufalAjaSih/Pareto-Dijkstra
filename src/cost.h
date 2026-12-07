#pragma once

#include "types.h"

// ---------- F2-03 ----------
// Mengembalikan CostVector bernilai nol untuk semua kriteria.
CostVector zeroCost();

// Menjumlahkan dua CostVector per kriteria.
CostVector addCost(const CostVector& a, const CostVector& b);

// Mengambil satu nilai kriteria: 0 jarak, 1 waktu, 2 energi, 3 biaya.
double getValue(const CostVector& c, int criterion);
