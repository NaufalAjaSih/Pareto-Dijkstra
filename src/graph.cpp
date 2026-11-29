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

bool idToCell(const GridMap& map, int id, int& row, int& col) {
    if (map.width <= 0 || map.height <= 0 || id < 0 || id >= map.width * map.height) {
        row = -1;
        col = -1;
        return false;
    }
    row = id / map.width;
    col = id % map.width;
    return true;
}

bool isWalkable(const GridMap& map, int row, int col) {
    if (!insideMap(map, row, col)) {
        return false;
    }
    return map.cells[row][col] != '#';
}

// ---------- F1-05 ----------
bool getStepCost(char tile, CostVector& out) {
    switch (tile) {
        case '.':
            out = { COST_NORMAL_DISTANCE, COST_NORMAL_TIME,
                    COST_NORMAL_ENERGY,   COST_NORMAL_COST };
            return true;
        case 'T':
            out = { COST_TOLL_DISTANCE, COST_TOLL_TIME,
                    COST_TOLL_ENERGY,   COST_TOLL_COST };
            return true;
        case 'A':
            out = { COST_ARTERI_DISTANCE, COST_ARTERI_TIME,
                    COST_ARTERI_ENERGY,   COST_ARTERI_COST };
            return true;
        case 'K':
            out = { COST_KAMPUNG_DISTANCE, COST_KAMPUNG_TIME,
                    COST_KAMPUNG_ENERGY,   COST_KAMPUNG_COST };
            return true;
        case 'S':
            out = { COST_TIKUS_DISTANCE, COST_TIKUS_TIME,
                    COST_TIKUS_ENERGY,   COST_TIKUS_COST };
            return true;
        case 'U':
            out = { COST_TANJAKAN_DISTANCE, COST_TANJAKAN_TIME,
                    COST_TANJAKAN_ENERGY,   COST_TANJAKAN_COST };
            return true;
        default:    // '#' dan karakter tidak dikenal
            return false;
    }
}

bool getStepCost(const GridMap& map, int row, int col, CostVector& out) {
    if (!isWalkable(map, row, col)) {
        return false;
    }
    return getStepCost(map.cells[row][col], out);
}