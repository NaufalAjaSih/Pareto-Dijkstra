#pragma once

#include <iostream>

#include "types.h"

// ---------- F1-04 ----------
// Ubah (row, col) menjadi id unik = row * width + col.
// Mengembalikan -1 jika (row, col) di luar peta.
int cellToId(const GridMap& map, int row, int col);

// Ubah id menjadi (row, col).
// Jika id tidak valid, row dan col diisi -1.
void idToCell(const GridMap& map, int id, int& row, int& col);

// true jika (row, col) ada di dalam peta dan bukan rintangan '#'.
bool isWalkable(const GridMap& map, int row, int col);

// ---------- F1-05 / F2-02 ----------
// Biaya satu langkah masuk ke kotak berjenis cellType.
// Mengembalikan semua nol untuk rintangan '#' atau huruf tak dikenal.
CostVector getStepCost(char cellType);

// ---------- F2-05 ----------
// Ubah peta grid menjadi graf adjacency list.
// Setiap kotak walkable menjadi simpul; tiap tetangga 4 arah (tanpa diagonal)
// menjadi edge dengan bobot getStepCost dari jenis kotak TUJUAN.
// Rintangan tidak punya simpul/edge. Peta berukuran <= 0 menghasilkan graf kosong.
void buildGraph(const GridMap& map, Graph& graph);

// ---------- F2-06 ----------
// Cetak ringkasan graf (jumlah simpul jalan & total edge) lalu detail satu
// kotak: posisi, jenis, dan daftar tetangganya (id, jenis, harga masuk).
// nodeId di luar 0..numNodes-1 dicetak sebagai id tidak valid.
void printGraphInfo(const GridMap& map, const Graph& graph, int nodeId,
                    std::ostream& os = std::cout);
