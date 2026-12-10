#include "pareto.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <functional>
#include <queue>
#include <utility>

#include "cost.h"

// Mengubah satu label menjadi rute lengkap dengan menelusuri parentLabel
// mundur sampai label awal (-1), lalu membalik urutan node-nya.
RouteResult buildRoute(const std::vector<Label>& pool, int labelIndex) {
  RouteResult route;
  route.totalCost = CostVector{0.0, 0.0, 0.0, 0.0}; // jalur kosong = biaya nol

  // Indeks label tidak valid: anggap tidak ada rute.
  if (labelIndex < 0 || labelIndex >= static_cast<int>(pool.size())) {
    return route;
  }

  int current = labelIndex;
  bool reachedStart = false;

  // Batas langkah = ukuran pool, supaya rantai induk yang melingkar berhenti.
  for (int step = 0; step < static_cast<int>(pool.size()); ++step) {
    if (current < 0 || current >= static_cast<int>(pool.size())) {
      break; // parentLabel menunjuk label yang tidak ada
    }
    route.path.push_back(pool[current].nodeId);
    if (pool[current].parentLabel == -1) {
      reachedStart = true;
      break;
    }
    current = pool[current].parentLabel;
  }

  // Rantai tidak sampai titik awal (melingkar/rusak): jangan kembalikan
  // jalur setengah jadi.
  if (!reachedStart) {
    route.path.clear();
    return route;
  }

  std::reverse(route.path.begin(), route.path.end());
  route.totalCost = pool[labelIndex].totalCost;
  return route;
}

// ============================================================
// F2-08: Pareto Dijkstra
// ============================================================

// Kunci urutan antrean prioritas. array<double,4> sudah dibandingkan
// secara leksikografis oleh C++, jadi tidak perlu functor/class.
using QueueItem = std::pair<std::array<double, 4>, int>;

// Wadah data satu pencarian. Hanya berisi data (tanpa fungsi) sesuai
// aturan proyek: tanpa class dan tanpa fungsi di dalam struct.
struct ParetoSearch {
  const Graph* graph;
  int goalId;
  std::vector<Label> pool;               // semua label dalam satu daftar besar
  std::vector<std::vector<int>> labelsAt; // indeks label milik tiap kotak
  std::priority_queue<QueueItem, std::vector<QueueItem>, std::greater<QueueItem>>
      pq;                                // terkecil keluar duluan
  SearchStats stats;
};

// Ubah CostVector menjadi kunci urutan: jarak, lalu waktu, energi, biaya.
static std::array<double, 4> toArray(const CostVector& c) {
  return {c.distance, c.time, c.energy, c.cost};
}

// Urutan rute hasil: menaik secara leksikografis menurut empat kriteria.
// Bila keempatnya sama, rute dengan jalur lebih pendek tampil lebih dulu
// supaya keluaran selalu stabil.
static bool routeLess(const RouteResult& a, const RouteResult& b) {
  for (int i = 0; i < NUM_CRITERIA; ++i) {
    const double av = getValue(a.totalCost, i);
    const double bv = getValue(b.totalCost, i);
    if (av < bv) {
      return true;
    }
    if (av > bv) {
      return false;
    }
  }
  return a.path.size() < b.path.size();
}

// Coba sisipkan label baru (nodeId, cost) ke pool.
// Mengembalikan true bila label diterima (masuk antrean) dan false bila ditolak.
static bool insertLabel(ParetoSearch& search, int nodeId,
                        const CostVector& cost, int parentLabel) {
  // Pengaman memori: jangan membuat label melebihi MAX_LABELS.
  if (static_cast<long long>(search.pool.size()) >= MAX_LABELS) {
    search.stats.truncated = true;
    return false;
  }

  const std::vector<int>& here = search.labelsAt[nodeId];

  // Penolakan 1: sudah ada label hidup di kotak ini yang tidak lebih buruk,
  // jadi label baru pasti kalah atau sama -> buang.
  for (int index : here) {
    if (search.pool[index].alive &&
        weaklyDominates(search.pool[index].totalCost, cost)) {
      ++search.stats.labelsPruned;
      return false;
    }
  }

  // Penolakan 2 (pruning): bila kotak ini bukan tujuan dan sudah ada label
  // hidup di tujuan yang tidak lebih buruk, memperluas label ini hanya akan
  // menambah biaya -> buang.
  if (nodeId != search.goalId) {
    for (int index : search.labelsAt[search.goalId]) {
      if (search.pool[index].alive &&
          weaklyDominates(search.pool[index].totalCost, cost)) {
        ++search.stats.labelsPruned;
        return false;
      }
    }
  }

  // Label lama di kotak ini yang kalah dari label baru ditandai mati.
  for (int index : here) {
    if (search.pool[index].alive &&
        dominates(cost, search.pool[index].totalCost)) {
      search.pool[index].alive = false;
      ++search.stats.labelsPruned;
    }
  }

  // Simpan label baru di pool, catat di kotaknya, lalu masukkan ke antrean.
  Label label;
  label.nodeId = nodeId;
  label.totalCost = cost;
  label.parentLabel = parentLabel;
  label.alive = true;

  search.pool.push_back(label);
  const int newIndex = static_cast<int>(search.pool.size()) - 1;
  search.labelsAt[nodeId].push_back(newIndex);
  search.pq.push(QueueItem{toArray(cost), newIndex});
  ++search.stats.labelsCreated;
  return true;
}

// Inti algoritma: jelajah label dari titik awal, saring dengan dominasi,
// lalu kumpulkan label hidup di titik tujuan sebagai rute Pareto-optimal.
std::vector<RouteResult> paretoDijkstra(const Graph& g, int startId,
                                        int goalId, SearchStats& stats) {
  stats.labelsCreated = 0;
  stats.labelsPruned = 0;
  stats.timeMs = 0.0;
  stats.truncated = false;

  std::vector<RouteResult> routes;

  // Id di luar graf atau graf tidak konsisten: tidak ada rute, tidak crash.
  if (g.numNodes <= 0 || startId < 0 || startId >= g.numNodes || goalId < 0 ||
      goalId >= g.numNodes) {
    return routes;
  }
  if (static_cast<int>(g.adjList.size()) < g.numNodes) {
    return routes;
  }

  const std::chrono::steady_clock::time_point begin =
      std::chrono::steady_clock::now();

  ParetoSearch search;
  search.graph = &g;
  search.goalId = goalId;
  search.pool.reserve(1024);
  search.labelsAt.assign(g.numNodes, {});
  // Wadah lokal juga harus dimulai dari nol, bukan nilai acak.
  search.stats.labelsCreated = 0;
  search.stats.labelsPruned = 0;
  search.stats.timeMs = 0.0;
  search.stats.truncated = false;

  // Langkah 1: mulai di titik awal dengan biaya nol dan induk -1.
  insertLabel(search, startId, zeroCost(), -1);

  // Langkah 2-6: ulangi sampai antrean kosong atau kena MAX_LABELS.
  while (!search.pq.empty()) {
    const QueueItem item = search.pq.top();
    search.pq.pop();

    const int labelIndex = item.second;
    if (labelIndex < 0 || labelIndex >= static_cast<int>(search.pool.size())) {
      continue;
    }

    // Label yang sudah dibuang karena kalah, atau label di tujuan, dilewati.
    // Salinan dibuat karena pool bisa tumbuh saat insertLabel().
    const Label current = search.pool[labelIndex];
    if (!current.alive) {
      continue;
    }
    if (current.nodeId == goalId) {
      continue; // tidak perlu diperluas dari tujuan
    }

    // Perluas ke semua tetangga. Rintangan tidak punya edge, jadi otomatis
    // tidak pernah dikunjungi.
    for (const Edge& edge : g.adjList[current.nodeId]) {
      insertLabel(search, edge.to, addCost(current.totalCost, edge.weight),
                  labelIndex);
      if (search.stats.truncated) {
        break;
      }
    }
    if (search.stats.truncated) {
      break;
    }
  }

  // Label hidup di titik tujuan = rute Pareto-optimal.
  for (int index : search.labelsAt[goalId]) {
    if (!search.pool[index].alive) {
      continue;
    }
    RouteResult route = buildRoute(search.pool, index);
    if (!route.path.empty()) {
      routes.push_back(route);
    }
  }

  std::sort(routes.begin(), routes.end(), routeLess);

  const std::chrono::steady_clock::time_point end =
      std::chrono::steady_clock::now();
  stats.labelsCreated = search.stats.labelsCreated;
  stats.labelsPruned = search.stats.labelsPruned;
  stats.truncated = search.stats.truncated;
  stats.timeMs = std::chrono::duration<double, std::milli>(end - begin).count();

  return routes;
}

// ============================================================
// F2-10: julukan otomatis
// ============================================================

// Julukan untuk tiap kriteria, urut indeks 0..3 sesuai CostVector.
static const char* NICKNAME_BY_CRITERIA[NUM_CRITERIA] = {
    "Terpendek", "Tercepat", "Paling Hemat Energi", "Termurah"};

void assignNicknames(std::vector<RouteResult>& routes) {
  // Tidak ada rute: tidak ada yang perlu dijuluki (dan routes[0] tidak ada).
  if (routes.empty()) {
    return;
  }

  // Julukan lama dibuang dulu supaya fungsi ini aman dipanggil berulang.
  for (RouteResult& route : routes) {
    route.nickname.clear();
  }

  for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
    // Cari nilai terkecil kriteria ini di antara semua rute.
    double best = getValue(routes[0].totalCost, criterion);
    for (const RouteResult& route : routes) {
      const double value = getValue(route.totalCost, criterion);
      if (value < best) {
        best = value;
      }
    }

    // Semua rute yang menyentuh nilai terkecil mendapat julukan kriteria ini,
    // termasuk bila ada beberapa rute dengan angka yang sama.
    for (RouteResult& route : routes) {
      const double value = getValue(route.totalCost, criterion);
      if (value <= best + EPSILON) {
        if (!route.nickname.empty()) {
          route.nickname += ", ";
        }
        route.nickname += NICKNAME_BY_CRITERIA[criterion];
      }
    }
  }

  // Rute yang tidak unggul di kriteria mana pun diberi satu julukan netral.
  for (RouteResult& route : routes) {
    if (route.nickname.empty()) {
      route.nickname = "Seimbang";
    }
  }
}

// ============================================================
// F2-11: nilai tambah Pareto dibanding Dijkstra biasa
// ============================================================

// true bila keempat kriteria kedua biaya sama dalam toleransi EPSILON.
static bool sameCost(const CostVector& a, const CostVector& b) {
  for (int i = 0; i < NUM_CRITERIA; ++i) {
    if (std::fabs(getValue(a, i) - getValue(b, i)) > EPSILON) {
      return false;
    }
  }
  return true;
}

int countParetoOnlyRoutes(const std::vector<RouteResult>& pareto,
                          const std::vector<RouteResult>& singles) {
  int count = 0;

  // Setiap rute Pareto dicari pasangannya di hasil Dijkstra biasa.
  // Bila tidak ada yang biayanya sama, rute itu hanya ditemukan oleh Pareto.
  for (const RouteResult& route : pareto) {
    bool ditemukan = false;
    for (const RouteResult& single : singles) {
      if (sameCost(route.totalCost, single.totalCost)) {
        ditemukan = true;
        break;
      }
    }
    if (!ditemukan) {
      ++count;
    }
  }

  return count;
}
