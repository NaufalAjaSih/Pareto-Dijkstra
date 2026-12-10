#pragma once

#include <vector>

#include "types.h"

// ---------- F3-04 ----------
// Cari nomor rute Pareto (mulai dari 1) yang keempat kriteria biayanya sama
// dengan single dalam toleransi EPSILON. Mengembalikan 0 bila tidak ada yang cocok.
int findMatchingRoute(const RouteResult& single,
                      const std::vector<RouteResult>& routes);
