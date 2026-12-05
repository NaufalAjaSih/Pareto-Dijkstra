#pragma once

#include <vector>

#include "types.h"

// ---------- F2-09 ----------
// Bangun rute lengkap dari satu label: mulai dari label tujuan, ikuti
// parentLabel mundur sampai -1, kumpulkan nodeId, lalu balik urutannya.
// Mengembalikan rute dengan path kosong bila labelIndex tidak valid atau
// rantai induknya rusak/melingkar.
RouteResult buildRoute(const std::vector<Label>& pool, int labelIndex);
