#include "bruteforce.h"

#include <algorithm>
#include <utility>
#include <vector>

#include "cost.h"

namespace {

// State DFS untuk satu pencarian. Hanya berisi data, tanpa fungsi di dalam
// struct, sesuai aturan proyek.
struct DfsState {
  const Graph* graph;
  int goalId;
  std::vector<char> visited;
  std::vector<int> path;
  std::vector<RouteResult>* routes;
  long long maxPaths;
  long long pathsFound;
  bool truncated;
};

// Menelusuri semua jalur sederhana. Biaya dikumpulkan terus menerus: edge
// menyimpan harga masuk ke kotak tujuan, seperti pada buildGraph().
void dfs(DfsState& state, int node, CostVector cost) {
  if (node == state.goalId) {
    RouteResult route;
    route.path = state.path;
    route.totalCost = cost;
    state.routes->push_back(route);
    ++state.pathsFound;
    return;
  }

  // Batas jumlah jalur lengkap. Kalau terlampaui, hentikan dan tandai
  // terpotong agar pemanggil tahu hasilnya tidak lengkap.
  if (state.pathsFound >= state.maxPaths) {
    state.truncated = true;
    return;
  }

  for (const Edge& edge : state.graph->adjList[node]) {
    if (edge.to < 0 || edge.to >= state.graph->numNodes) {
      continue; // edge rusak: abaikan
    }
    if (state.visited[edge.to]) {
      continue; // jalur sederhana: tidak kunjungi simpul yang sama
    }

    state.visited[edge.to] = 1;
    state.path.push_back(edge.to);
    dfs(state, edge.to, addCost(cost, edge.weight));
    state.path.pop_back();
    state.visited[edge.to] = 0;

    if (state.truncated) {
      return;
    }
  }
}

// Satu biaya dianggap sama bila semua empat kriteria sama dalam EPSILON.
bool sameCost(const CostVector& a, const CostVector& b) {
  for (int i = 0; i < NUM_CRITERIA; ++i) {
    const double av = getValue(a, i);
    const double bv = getValue(b, i);
    if (av > bv + EPSILON || bv > av + EPSILON) {
      return false;
    }
  }
  return true;
}

// Urutan stabil yang sama dengan Pareto: jarak, waktu, energi, biaya, lalu
// panjang jalur bila keempat biaya identik.
bool routeLess(const RouteResult& a, const RouteResult& b) {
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

}  // namespace

// ---------- F4-07 ----------
BruteForceResult bruteForcePareto(const Graph& graph, int startId, int goalId,
                                 int maxPaths) {
  BruteForceResult result;
  result.truncated = false;
  result.pathsFound = 0;

  // Input tidak valid: tidak ada rute, tidak crash.
  if (graph.numNodes <= 0 || startId < 0 || startId >= graph.numNodes ||
      goalId < 0 || goalId >= graph.numNodes ||
      static_cast<int>(graph.adjList.size()) < graph.numNodes) {
    return result;
  }
  if (maxPaths <= 0) {
    result.truncated = true;
    return result;
  }

  DfsState state;
  state.graph = &graph;
  state.goalId = goalId;
  state.visited.assign(graph.numNodes, 0);
  state.path.clear();
  state.routes = &result.routes;
  state.maxPaths = maxPaths;
  state.pathsFound = 0;
  state.truncated = false;

  state.visited[startId] = 1;
  state.path.push_back(startId);
  dfs(state, startId, zeroCost());

  // Jalur dengan biaya identik dianggap rute yang sama, mirip perilaku
  // Pareto Dijkstra yang membuang label identik.
  std::vector<RouteResult> unique;
  unique.reserve(result.routes.size());
  for (const RouteResult& route : result.routes) {
    bool alreadyExists = false;
    for (const RouteResult& existing : unique) {
      if (sameCost(existing.totalCost, route.totalCost)) {
        alreadyExists = true;
        break;
      }
    }
    if (!alreadyExists) {
      unique.push_back(route);
    }
  }

  // Simpan hanya rute yang tidak dominasikan rute lain.
  std::vector<RouteResult> pareto;
  pareto.reserve(unique.size());
  for (const RouteResult& route : unique) {
    bool dominated = false;
    for (const RouteResult& other : unique) {
      if (&other == &route) {
        continue;
      }
      if (dominates(other.totalCost, route.totalCost)) {
        dominated = true;
        break;
      }
    }
    if (!dominated) {
      pareto.push_back(route);
    }
  }

  std::sort(pareto.begin(), pareto.end(), routeLess);
  result.routes = std::move(pareto);
  result.truncated = state.truncated;
  result.pathsFound = state.pathsFound;
  return result;
}