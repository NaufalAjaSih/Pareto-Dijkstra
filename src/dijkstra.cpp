#include "dijkstra.h"

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

#include "cost.h"

// Cari rute dengan total terkecil hanya pada satu kriteria.
// Bobot tiap edge tetap vektor 4 angka; yang dijumlahkan untuk prioritas
// hanyalah getValue(weight, criterion), sedangkan totalCost menyimpan
// penjumlahan keempat kriteria agar bisa ditampilkan lengkap.
RouteResult dijkstraSingle(const Graph& g, int startId, int goalId,
                           int criterion) {
    RouteResult route;
    route.totalCost = zeroCost(); // route kosong = biaya nol

    // Kriteria hanya 0..3.
    if (criterion < 0 || criterion >= NUM_CRITERIA) {
        return route;
    }

    // Id di luar graf atau graf tidak konsisten: tidak ada rute, tidak crash.
    if (g.numNodes <= 0 || startId < 0 || startId >= g.numNodes || goalId < 0 ||
        goalId >= g.numNodes) {
        return route;
    }
    if (static_cast<int>(g.adjList.size()) < g.numNodes) {
        return route;
    }

    const double INF = std::numeric_limits<double>::infinity();

    std::vector<double> best(g.numNodes, INF);     // jarak terbaik per kriteria
    std::vector<CostVector> total(g.numNodes);     // total 4 kriteria
    std::vector<int> parent(g.numNodes, -1);       // kotak asal jalur terbaik
    std::vector<bool> done(g.numNodes, false);     // sudah final

    // Antrean prioritas: (nilai kriteria, id simpul), terkecil keluar dulu.
    using QueueItem = std::pair<double, int>;
    std::priority_queue<QueueItem, std::vector<QueueItem>,
                        std::greater<QueueItem>>
        pq;

    best[startId] = 0.0;
    total[startId] = zeroCost();
    pq.push(QueueItem{0.0, startId});

    while (!pq.empty()) {
        const QueueItem item = pq.top();
        pq.pop();

        const int u = item.second;
        if (done[u]) {
            continue; // salinan lama yang sudah tidak berlaku
        }
        done[u] = true;

        if (u == goalId) {
            break; // Dijkstra: begitu tujuan final, tidak perlu lanjut
        }

        for (const Edge& edge : g.adjList[u]) {
            if (edge.to < 0 || edge.to >= g.numNodes) {
                continue; // edge rusak: abaikan
            }
            if (done[edge.to]) {
                continue;
            }

            const double weight = getValue(edge.weight, criterion);
            const double candidate = best[u] + weight;

            // Toleransi EPSILON menjaga angka desimal yang sama tetap dianggap
            // tidak lebih baik, sehingga jalur tidak terus diperbarui.
            if (candidate < best[edge.to] - EPSILON) {
                best[edge.to] = candidate;
                total[edge.to] = addCost(total[u], edge.weight);
                parent[edge.to] = u;
                pq.push(QueueItem{candidate, edge.to});
            }
        }
    }

    if (!done[goalId]) {
        return route; // tujuan tidak terjangkau
    }

    // Rekonstruksi jalur: telusuri parent mundur dari tujuan ke awal.
    // Batas langkah = numNodes supaya rantai parent yang melingkar berhenti.
    int current = goalId;
    for (int step = 0; step <= g.numNodes; ++step) {
        if (current == -1) {
            break;
        }
        route.path.push_back(current);
        if (current == startId) {
            break;
        }
        current = parent[current];
    }

    // Jaga-jaga bila rantai parent rusak: jangan kembalikan jalur setengah jadi.
    if (route.path.empty() || route.path.back() != startId) {
        route.path.clear();
        return route;
    }

    std::reverse(route.path.begin(), route.path.end());
    route.totalCost = total[goalId];
    return route;
}
