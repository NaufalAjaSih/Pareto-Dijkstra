#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "dijkstra.h"
#include "generator.h"
#include "graph.h"
#include "json_export.h"
#include "pareto.h"

static std::string readAll(const std::string& path) {
  std::ifstream in(path);
  assert(in.is_open());
  std::ostringstream oss;
  oss << in.rdbuf();
  return oss.str();
}

static bool contains(const std::string& haystack, const std::string& needle) {
  return haystack.find(needle) != std::string::npos;
}

int main() {
  // 1. Skenario utama: tiny_10x10.txt (4,1) -> (4,8)
  GridMap tiny;
  assert(loadMap("maps/tiny_10x10.txt", tiny));
  Graph gTiny;
  buildGraph(tiny, gTiny);

  const int startId = cellToId(tiny, 4, 1);
  const int goalId = cellToId(tiny, 4, 8);

  SearchStats stats = {0, 0, 0.0, false};
  std::vector<RouteResult> routes =
      paretoDijkstra(gTiny, startId, goalId, stats);
  assignNicknames(routes);
  assert(routes.size() == 3);

  std::vector<RouteResult> singles;
  for (int c = 0; c < NUM_CRITERIA; ++c) {
    singles.push_back(dijkstraSingle(gTiny, startId, goalId, c));
  }

  const std::string tinyOut = "test_f3_03_tiny.json";
  assert(writeResultJson(tinyOut, tiny, "tiny_10x10.txt", startId, goalId,
                         routes, singles, stats));

  const std::string tinyJson = readAll(tinyOut);
  assert(contains(tinyJson, "\"version\": 1"));
  assert(contains(tinyJson, "\"status\": \"ok\""));
  assert(contains(tinyJson, "\"file\": \"tiny_10x10.txt\""));
  assert(contains(tinyJson, "\"width\": 10"));
  assert(contains(tinyJson, "\"height\": 10"));
  assert(contains(tinyJson, "\"start\": { \"row\": 4, \"col\": 1 }"));
  assert(contains(tinyJson, "\"goal\": { \"row\": 4, \"col\": 8 }"));
  assert(contains(tinyJson, "\"truncated\": false"));
  assert(contains(tinyJson, "\"nickname\": \"Terpendek, Paling Hemat Energi\""));
  assert(contains(tinyJson, "\"steps\": 7"));
  assert(contains(
      tinyJson,
      "\"path\": [[4,1],[4,2],[4,3],[4,4],[4,5],[4,6],[4,7],[4,8]]"));
  assert(contains(tinyJson, "\"nickname\": \"Tercepat\""));
  assert(contains(tinyJson, "\"nickname\": \"Termurah\""));
  assert(contains(tinyJson, "\"criterion\": \"distance\""));
  assert(contains(tinyJson, "\"criterion\": \"time\""));
  assert(contains(tinyJson, "\"criterion\": \"energy\""));
  assert(contains(tinyJson, "\"criterion\": \"cost\""));
  assert(contains(tinyJson, "\"matchesRoute\": 1"));
  assert(contains(tinyJson, "\"matchesRoute\": 2"));
  assert(contains(tinyJson, "\"matchesRoute\": 3"));
  assert(contains(tinyJson, "\"paretoOnlyCount\": 0"));
  std::remove(tinyOut.c_str());

  // 2. Skenario tanpa rute: uji_c_terpisah_8x6.txt (1,1) -> (1,6)
  GridMap sep;
  assert(loadMap("maps/uji_c_terpisah_8x6.txt", sep));
  Graph gSep;
  buildGraph(sep, gSep);

  const int sepStart = cellToId(sep, 1, 1);
  const int sepGoal = cellToId(sep, 1, 6);
  SearchStats sepStats = {0, 0, 0.0, false};
  std::vector<RouteResult> sepRoutes =
      paretoDijkstra(gSep, sepStart, sepGoal, sepStats);
  assert(sepRoutes.empty());

  std::vector<RouteResult> sepSingles;
  for (int c = 0; c < NUM_CRITERIA; ++c) {
    sepSingles.push_back(dijkstraSingle(gSep, sepStart, sepGoal, c));
  }

  const std::string noRouteOut = "test_f3_03_noroute.json";
  assert(writeResultJson(noRouteOut, sep, "uji_c_terpisah_8x6.txt", sepStart,
                         sepGoal, sepRoutes, sepSingles, sepStats));
  const std::string noRouteJson = readAll(noRouteOut);
  assert(contains(noRouteJson, "\"status\": \"no_route\""));
  assert(contains(noRouteJson, "\"routes\": []"));
  assert(contains(noRouteJson, "\"singles\": []"));
  assert(contains(noRouteJson, "\"paretoOnlyCount\": 0"));
  std::remove(noRouteOut.c_str());

  // 3. Skenario truncated dan matchesRoute null + paretoOnlyCount > 0
  SearchStats truncStats = {100, 20, 1.25, true};
  RouteResult r1 = {{startId, goalId}, {2.0, 2.0, 200.0, 2000.0}, "Seimbang"};
  RouteResult r2 = {{startId, goalId}, {3.0, 1.0, 250.0, 3000.0}, "Tercepat"};
  RouteResult sUnmatched = {{startId, goalId}, {9.0, 9.0, 999.0, 9999.0}, ""};
  const std::string truncOut = "test_f3_03_trunc.json";
  assert(writeResultJson(truncOut, tiny, "tiny_10x10.txt", startId, goalId,
                         {r1, r2}, {sUnmatched, r2, sUnmatched, sUnmatched},
                         truncStats));
  const std::string truncJson = readAll(truncOut);
  assert(contains(truncJson, "\"status\": \"truncated\""));
  assert(contains(truncJson, "\"truncated\": true"));
  assert(contains(truncJson, "\"matchesRoute\": null"));
  assert(contains(truncJson, "\"matchesRoute\": 2"));
  assert(contains(truncJson, "\"paretoOnlyCount\": 1"));
  std::remove(truncOut.c_str());

  // 4. Penanganan gagal tulis file
  assert(!writeResultJson("", tiny, "tiny_10x10.txt", startId, goalId, routes,
                          singles, stats));
  assert(!writeResultJson("/nonexistent_dir_f3_03/result.json", tiny,
                          "tiny_10x10.txt", startId, goalId, routes, singles,
                          stats));

  std::cout << "Semua test F3-03 lolos\n";
  return 0;
}
