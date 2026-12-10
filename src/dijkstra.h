#pragma once

#include "types.h"

// ---------- F2-07 ----------
// Dijkstra biasa untuk SATU kriteria sebagai pembanding rute Pareto.
// criterion: 0 jarak, 1 waktu, 2 energi, 3 biaya (di luar itu = tidak ada rute).
// Mengembalikan satu RouteResult; path kosong berarti tidak ada rute.
// totalCost tetap berisi penjumlahan keempat kriteria sepanjang jalur terpilih.
RouteResult dijkstraSingle(const Graph& g, int startId, int goalId,
                           int criterion);
