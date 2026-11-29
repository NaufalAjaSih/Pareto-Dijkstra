#pragma once

#include "types.h"

// ---------- F1-04 ----------
// Ubah (row, col) menjadi id unik = row * width + col.
// Mengembalikan -1 jika (row, col) di luar peta.
int cellToId(const GridMap& map, int row, int col);

// Ubah id menjadi (row, col).
// Mengembalikan true jika id valid; false jika tidak (row dan col diisi -1).
bool idToCell(const GridMap& map, int id, int& row, int& col);

// true jika (row, col) ada di dalam peta dan bukan rintangan '#'.
bool isWalkable(const GridMap& map, int row, int col);