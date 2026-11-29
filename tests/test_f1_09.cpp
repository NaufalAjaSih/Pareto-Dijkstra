#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
#include "generator.h"
#include "graph.h"

// BFS 4 arah untuk cek keterhubungan dua sel.
static bool reachable(const GridMap& map, int sr, int sc, int tr, int tc) {
    if (!isWalkable(map, sr, sc) || !isWalkable(map, tr, tc)) {
        return false;
    }

    std::vector<std::vector<bool>> seen(map.height, std::vector<bool>(map.width, false));
    std::queue<std::pair<int, int>> q;
    q.push({ sr, sc });
    seen[sr][sc] = true;

    const int dr[4] = { -1, 1, 0, 0 };
    const int dc[4] = { 0, 0, -1, 1 };

    while (!q.empty()) {
        std::pair<int, int> cur = q.front();
        q.pop();
        if (cur.first == tr && cur.second == tc) {
            return true;
        }
        for (int k = 0; k < 4; ++k) {
            int nr = cur.first + dr[k];
            int nc = cur.second + dc[k];
            if (isWalkable(map, nr, nc) && !seen[nr][nc]) {
                seen[nr][nc] = true;
                q.push({ nr, nc });
            }
        }
    }
    return false;
}

static bool contains(const GridMap& map, char ch) {
    for (const std::string& row : map.cells) {
        for (char c : row) {
            if (c == ch) {
                return true;
            }
        }
    }
    return false;
}

int main() {
    // (a) jalur lurus 10 x 6
    GridMap a;
    assert(loadMap("maps/uji_a_lurus_10x6.txt", a));
    assert(a.width == 10 && a.height == 6);
    assert(reachable(a, 2, 1, 2, 8)); // ujung kiri ke ujung kanan jalur lurus

    // (b) dua jalur berbeda jenis 10 x 7 (Tol dan Kampung)
    GridMap b;
    assert(loadMap("maps/uji_b_dua_jalur_10x7.txt", b));
    assert(b.width == 10 && b.height == 7);
    assert(contains(b, 'T'));
    assert(contains(b, 'K'));
    assert(reachable(b, 1, 1, 5, 8));

    // (c) dua area terpisah rintangan 8 x 6
    GridMap c;
    assert(loadMap("maps/uji_c_terpisah_8x6.txt", c));
    assert(c.width == 8 && c.height == 6);
    assert(!reachable(c, 1, 1, 1, 6)); // area kiri tidak terhubung ke area kanan

    std::cout << "Semua test F1-09 lolos\n";
    return 0;
}
