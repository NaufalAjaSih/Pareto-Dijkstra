#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "generator.h"
#include "graph.h"
#include "pareto.h"

// Rute buatan tangan: hanya butuh totalCost + nickname untuk diuji.
static RouteResult buatRute(double distance, double time, double energy,
                            double cost) {
  RouteResult route;
  route.path.push_back(0);
  route.totalCost = CostVector{distance, time, energy, cost};
  return route;
}

static void cekJulukan(const RouteResult& route, const std::string& harapan) {
  if (route.nickname != harapan) {
    std::cout << "GAGAL: julukan '" << route.nickname << "', seharusnya '"
              << harapan << "'\n";
    assert(false);
  }
}

int main() {
  // ============================================================
  // 1. Contoh resmi kartu F2-10 pada tiny_10x10.txt
  // ============================================================
  GridMap map;
  assert(loadMap("maps/tiny_10x10.txt", map));
  Graph graph;
  buildGraph(map, graph);

  SearchStats stats;
  std::vector<RouteResult> routes =
      paretoDijkstra(graph, cellToId(map, 4, 1), cellToId(map, 4, 8), stats);
  assert(routes.size() == 3);

  assignNicknames(routes);
  cekJulukan(routes[0], "Terpendek, Paling Hemat Energi");
  cekJulukan(routes[1], "Tercepat");
  cekJulukan(routes[2], "Termurah");

  // ============================================================
  // 2. Rute yang tidak terbaik di mana pun -> "Seimbang"
  // ============================================================
  std::vector<RouteResult> adaKompromi;
  adaKompromi.push_back(buatRute(7.0, 10.5, 935.0, 7100.0));   // terbaik jarak
  adaKompromi.push_back(buatRute(11.0, 9.0, 960.0, 15800.0));  // terbaik waktu
  adaKompromi.push_back(buatRute(11.0, 31.5, 1610.0, 6800.0)); // terbaik biaya
  // Rute kompromi: kalah di semua kriteria dibanding salah satu rute di atas.
  adaKompromi.push_back(buatRute(10.0, 12.0, 1000.0, 7200.0));

  assignNicknames(adaKompromi);
  cekJulukan(adaKompromi[0], "Terpendek, Paling Hemat Energi");
  cekJulukan(adaKompromi[1], "Tercepat");
  cekJulukan(adaKompromi[2], "Termurah");
  cekJulukan(adaKompromi[3], "Seimbang");

  // ============================================================
  // 3. Satu rute saja: terbaik di semua kriteria, jadi dapat empat julukan
  // ============================================================
  std::vector<RouteResult> satu;
  satu.push_back(buatRute(5.0, 3.0, 400.0, 2000.0));
  assignNicknames(satu);
  cekJulukan(satu[0], "Terpendek, Tercepat, Paling Hemat Energi, Termurah");

  // ============================================================
  // 4. Nilai seri: semua pemilik nilai terkecil mendapat julukan itu
  // ============================================================
  std::vector<RouteResult> seri;
  seri.push_back(buatRute(4.0, 6.0, 500.0, 1500.0));
  seri.push_back(buatRute(4.0, 8.0, 450.0, 1500.0));
  seri.push_back(buatRute(6.0, 5.0, 550.0, 2500.0));

  assignNicknames(seri);
  // Jarak 4 km seri untuk dua rute pertama.
  cekJulukan(seri[0], "Terpendek, Termurah");
  cekJulukan(seri[1], "Terpendek, Paling Hemat Energi, Termurah");
  cekJulukan(seri[2], "Tercepat");

  // ============================================================
  // 5. Aman dipanggil berulang (tidak menumpuk julukan) dan daftar kosong
  // ============================================================
  assignNicknames(routes);
  assignNicknames(routes);
  cekJulukan(routes[0], "Terpendek, Paling Hemat Energi");
  cekJulukan(routes[2], "Termurah");

  std::vector<RouteResult> kosong;
  assignNicknames(kosong); // tidak boleh crash
  assert(kosong.empty());

  // ============================================================
  // 6. Hasil Pareto pada peta tol vs jalan tikus
  // ============================================================
  GridMap dua;
  dua.width = 4;
  dua.height = 2;
  dua.cells = {"TTTT", "SSSS"};
  Graph graphDua;
  buildGraph(dua, graphDua);

  SearchStats statsDua;
  std::vector<RouteResult> duaRute =
      paretoDijkstra(graphDua, cellToId(dua, 0, 0), cellToId(dua, 1, 3),
                     statsDua);
  assert(duaRute.size() == 4);

  assignNicknames(duaRute);
  // Semua rute berjarak 4 km, jadi semuanya "Terpendek".
  cekJulukan(duaRute[0], "Terpendek, Tercepat, Paling Hemat Energi");
  cekJulukan(duaRute[3], "Terpendek, Termurah");

  std::cout << "Semua test F2-10 lolos\n";
  return 0;
}
