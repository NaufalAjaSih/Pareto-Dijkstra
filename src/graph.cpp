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