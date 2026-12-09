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

// ---------- F2-05 ----------
// Empat arah tetangga: atas, bawah, kiri, kanan (tanpa diagonal).
static const int NEIGHBOR_DR[4] = { -1, 1, 0, 0 };
static const int NEIGHBOR_DC[4] = { 0, 0, -1, 1 };

void buildGraph(const GridMap& map, Graph& graph) {
    // Peta tidak valid: graf kosong, tidak ada simpul.
    if (map.width <= 0 || map.height <= 0) {
        graph.numNodes = 0;
        graph.adjList.clear();
        return;
    }

    graph.numNodes = map.width * map.height;
    // assign() sekaligus mengosongkan isi lama bila graph dipakai ulang.
    graph.adjList.assign(graph.numNodes, {});

    for (int row = 0; row < map.height; ++row) {
        for (int col = 0; col < map.width; ++col) {
            if (!isWalkable(map, row, col)) {
                continue; // rintangan tidak punya simpul
            }

            const int fromId = cellToId(map, row, col);
            for (int k = 0; k < 4; ++k) {
                const int nr = row + NEIGHBOR_DR[k];
                const int nc = col + NEIGHBOR_DC[k];

                // isWalkable() menolak tetangga di luar peta dan rintangan.
                if (!isWalkable(map, nr, nc)) {
                    continue;
                }

                Edge edge;
                edge.to = cellToId(map, nr, nc);
                // Bobot edge = harga masuk ke kotak tujuan.
                edge.weight = getStepCost(map.cells[nr][nc]);
                graph.adjList[fromId].push_back(edge);
            }
        }
    }
}

// ---------- F2-06 ----------
// Cetak satu CostVector dalam bentuk yang mudah dibaca.
static void printCostVector(const CostVector& cost, std::ostream& os) {
    os << "jarak " << cost.distance << " km, waktu " << cost.time
       << " menit, energi " << cost.energy << " Wh, biaya Rp" << cost.cost;
}

void printGraphInfo(const GridMap& map, const Graph& graph, int nodeId,
                    std::ostream& os) {
    // Ringkasan: hitung kotak jalan dari peta, edge dari adjacency list.
    int walkableNodes = 0;
    for (int row = 0; row < map.height; ++row) {
        for (int col = 0; col < map.width; ++col) {
            if (map.cells[row][col] != '#') {
                ++walkableNodes;
            }
        }
    }

    long long totalEdges = 0;
    for (const std::vector<Edge>& neighbors : graph.adjList) {
        totalEdges += static_cast<long long>(neighbors.size());
    }

    os << "=== Info Graf ===\n";
    os << "Jumlah simpul jalan : " << walkableNodes << "\n";
    os << "Jumlah edge         : " << totalEdges << "\n";

    // Detail satu kotak yang diminta.
    int row = -1;
    int col = -1;
    idToCell(map, nodeId, row, col);
    if (row < 0 || col < 0 || nodeId < 0 || nodeId >= graph.numNodes) {
        os << "Kotak id " << nodeId << " tidak valid (rentang 0.."
           << (graph.numNodes - 1) << ").\n";
        return;
    }

    const char cellType = map.cells[row][col];
    os << "\nKotak id " << nodeId << ": baris " << row << ", kolom " << col
       << ", jenis '" << cellType << "'\n";

    if (cellType == '#') {
        os << "Rintangan tidak punya tetangga.\n";
        return;
    }

    if (nodeId >= static_cast<int>(graph.adjList.size())) {
        os << "Simpul ini tidak ada di adjacency list.\n";
        return;
    }

    const std::vector<Edge>& neighbors = graph.adjList[nodeId];
    os << "Tetangga (" << neighbors.size() << "):\n";
    for (const Edge& edge : neighbors) {
        int nr = -1;
        int nc = -1;
        idToCell(map, edge.to, nr, nc);
        const char neighborType =
            (nr >= 0 && nc >= 0) ? map.cells[nr][nc] : '?';

        os << "  id " << edge.to << " (baris " << nr << ", kolom " << nc
           << ", '" << neighborType << "') ";
        printCostVector(edge.weight, os);
        os << "\n";
    }
}
