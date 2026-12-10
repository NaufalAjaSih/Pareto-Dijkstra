#pragma once

#include <iostream>
#include <vector>

#include "types.h"

// ---------- F2-13 ----------
// Cetak hasil pencarian rute ke terminal (atau stream lain):
// detail tiap rute (nomor, julukan, langkah, 4 total biaya, awal/tujuan,
// jalur) lalu tabel ringkas semua rute. Daftar kosong menghasilkan pesan
// "Tidak ada rute untuk ditampilkan." tanpa crash.
void printRoutes(const GridMap& map, const std::vector<RouteResult>& routes,
                 std::ostream& os = std::cout);
