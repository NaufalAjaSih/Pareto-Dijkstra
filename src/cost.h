#pragma once

#include "types.h"

// ---------- F2-03 ----------
// Mengembalikan CostVector bernilai nol untuk semua kriteria.
CostVector zeroCost();

// Menjumlahkan dua CostVector per kriteria.
CostVector addCost(const CostVector& a, const CostVector& b);

// Mengambil satu nilai kriteria: 0 jarak, 1 waktu, 2 energi, 3 biaya.
double getValue(const CostVector& c, int criterion);

// ---------- F2-04 ----------
// true bila a tidak lebih buruk di semua kriteria dan lebih baik di minimal satu.
bool dominates(const CostVector& a, const CostVector& b);

// true bila a tidak lebih buruk di semua kriteria (sama persis juga true).
bool weaklyDominates(const CostVector& a, const CostVector& b);
