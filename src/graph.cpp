#include "graph.h"

// ---------- F1-04 ----------
static bool insideMap(const GridMap& map, int row, int col) {
    return row >= 0 && row < map.height && col >= 0 && col < map.width;
}

int cellToId(const GridMap& map, int row, int col) {
    if (!insideMap(map, row, col)) {
        return -1;
    }
    return row * map.width + col;
}

void idToCell(const GridMap& map, int id, int& row, int& col) {
    if (map.width <= 0 || map.height <= 0 || id < 0 || id >= map.width * map.height) {
        row = -1;
        col = -1;
        return;
    }
    row = id / map.width;
    col = id % map.width;
}

bool isWalkable(const GridMap& map, int row, int col) {
    if (!insideMap(map, row, col)) {
        return false;
    }
    return map.cells[row][col] != '#';
}

// ---------- F1-05 / F2-02 ----------
// F2-02 menambahkan dukungan jenis kotak 'A' (arteri) dan 'S' (jalan tikus).
CostVector getStepCost(char cellType) {
    switch (cellType) {
        case '.':
            return { COST_NORMAL_DISTANCE, COST_NORMAL_TIME,
                     COST_NORMAL_ENERGY,   COST_NORMAL_COST };
        case 'T':
            return { COST_TOLL_DISTANCE, COST_TOLL_TIME,
                     COST_TOLL_ENERGY,   COST_TOLL_COST };
        case 'A':
            return { COST_ARTERI_DISTANCE, COST_ARTERI_TIME,
                     COST_ARTERI_ENERGY,   COST_ARTERI_COST };
        case 'K':
            return { COST_KAMPUNG_DISTANCE, COST_KAMPUNG_TIME,
                     COST_KAMPUNG_ENERGY,   COST_KAMPUNG_COST };
        case 'S':
            return { COST_TIKUS_DISTANCE, COST_TIKUS_TIME,
                     COST_TIKUS_ENERGY,   COST_TIKUS_COST };
        case 'U':
            return { COST_TANJAKAN_DISTANCE, COST_TANJAKAN_TIME,
                     COST_TANJAKAN_ENERGY,   COST_TANJAKAN_COST };
        default:
            // '#' (rintangan) dan huruf tak dikenal tidak punya biaya langkah.
            // Sesuai spec F1-05: kembalikan semua nol.
            return { 0.0, 0.0, 0.0, 0.0 };
    }
}
