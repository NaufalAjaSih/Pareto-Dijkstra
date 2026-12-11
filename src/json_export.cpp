#include "json_export.h"

#include <cmath>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <locale>
#include <sstream>

#include "compare.h"
#include "graph.h"
#include "pareto.h"

// Menulis angka desimal secara aman ke stream JSON (tanpa -0 atau NaN/Inf).
static void writeJsonNumber(std::ostringstream& oss, double value) {
  if (!std::isfinite(value)) {
    oss << 0;
    return;
  }
  const double clean = (value == 0.0) ? 0.0 : value;
  oss << clean;
}

std::string escapeJson(const std::string& text) {
  std::ostringstream oss;
  oss.imbue(std::locale::classic());

  for (unsigned char ch : text) {
    switch (ch) {
    case '"':
      oss << "\\\"";
      break;
    case '\\':
      oss << "\\\\";
      break;
    case '\b':
      oss << "\\b";
      break;
    case '\f':
      oss << "\\f";
      break;
    case '\n':
      oss << "\\n";
      break;
    case '\r':
      oss << "\\r";
      break;
    case '\t':
      oss << "\\t";
      break;
    default:
      if (ch < 0x20) {
        oss << "\\u00" << std::hex << std::setw(2) << std::setfill('0')
            << static_cast<unsigned int>(ch) << std::dec;
      } else {
        oss << static_cast<char>(ch);
      }
      break;
    }
  }

  return oss.str();
}

std::string costToJson(const CostVector& c) {
  std::ostringstream oss;
  oss.imbue(std::locale::classic());
  oss << std::setprecision(12);

  oss << "{\"distance\":";
  writeJsonNumber(oss, c.distance);
  oss << ",\"time\":";
  writeJsonNumber(oss, c.time);
  oss << ",\"energy\":";
  writeJsonNumber(oss, c.energy);
  oss << ",\"cost\":";
  writeJsonNumber(oss, c.cost);
  oss << '}';

  return oss.str();
}

std::string pathToJson(const GridMap& map, const std::vector<int>& path) {
  std::ostringstream oss;
  oss.imbue(std::locale::classic());

  oss << '[';
  for (std::size_t i = 0; i < path.size(); ++i) {
    if (i > 0) {
      oss << ',';
    }
    int row = -1;
    int col = -1;
    idToCell(map, path[i], row, col);
    oss << '[' << row << ',' << col << ']';
  }
  oss << ']';

  return oss.str();
}

// Menentukan teks status JSON sesuai kontrak Fase 3.
static const char* resultStatus(const std::vector<RouteResult>& routes,
                                const SearchStats& stats) {
  if (stats.truncated) {
    return "truncated";
  }
  if (routes.empty()) {
    return "no_route";
  }
  return "ok";
}

// Menulis bagian array "routes" ke stream JSON.
static void writeRoutesJson(std::ostringstream& oss, const GridMap& map,
                            const std::vector<RouteResult>& routes) {
  if (routes.empty()) {
    oss << "  \"routes\": [],\n";
    return;
  }

  oss << "  \"routes\": [\n";
  for (std::size_t i = 0; i < routes.size(); ++i) {
    if (i > 0) {
      oss << ",\n";
    }
    const RouteResult& route = routes[i];
    const std::size_t steps = route.path.empty() ? 0 : route.path.size() - 1;
    oss << "    {\n";
    oss << "      \"index\": " << (i + 1) << ",\n";
    oss << "      \"nickname\": \"" << escapeJson(route.nickname) << "\",\n";
    oss << "      \"total\": " << costToJson(route.totalCost) << ",\n";
    oss << "      \"steps\": " << steps << ",\n";
    oss << "      \"path\": " << pathToJson(map, route.path) << "\n";
    oss << "    }";
  }
  oss << "\n  ],\n";
}

// Menulis bagian array "singles" ke stream JSON.
static void writeSinglesJson(std::ostringstream& oss,
                             const std::vector<RouteResult>& routes,
                             const std::vector<RouteResult>& singles,
                             const std::vector<std::size_t>& validIndices) {
  static const char* CRITERION_KEYS[NUM_CRITERIA] = {
      "distance", "time", "energy", "cost"};

  if (validIndices.empty()) {
    oss << "  \"singles\": [],\n";
    return;
  }

  oss << "  \"singles\": [\n";
  for (std::size_t k = 0; k < validIndices.size(); ++k) {
    if (k > 0) {
      oss << ",\n";
    }
    const std::size_t idx = validIndices[k];
    const RouteResult& single = singles[idx];
    const int match = findMatchingRoute(single, routes);

    oss << "    {\n";
    oss << "      \"criterion\": \"" << CRITERION_KEYS[idx] << "\",\n";
    oss << "      \"total\": " << costToJson(single.totalCost) << ",\n";
    oss << "      \"matchesRoute\": ";
    if (match > 0) {
      oss << match;
    } else {
      oss << "null";
    }
    oss << "\n    }";
  }
  oss << "\n  ],\n";
}

std::string buildResultJson(const GridMap& map, const std::string& mapFile,
                           int startId, int goalId,
                           const std::vector<RouteResult>& routes,
                           const std::vector<RouteResult>& singles,
                           const SearchStats& stats) {
  int startRow = -1;
  int startCol = -1;
  int goalRow = -1;
  int goalCol = -1;
  idToCell(map, startId, startRow, startCol);
  idToCell(map, goalId, goalRow, goalCol);

  // Hanya masukkan pembanding berjalur valid; kosongkan bila tidak ada rute.
  std::vector<std::size_t> validSingleIndices;
  std::vector<RouteResult> validSingles;
  if (!routes.empty()) {
    const std::size_t maxSingles = static_cast<std::size_t>(NUM_CRITERIA);
    for (std::size_t i = 0; i < singles.size() && i < maxSingles; ++i) {
      if (!singles[i].path.empty()) {
        validSingleIndices.push_back(i);
        validSingles.push_back(singles[i]);
      }
    }
  }

  const int paretoOnlyCount = countParetoOnlyRoutes(routes, validSingles);

  std::ostringstream oss;
  oss.imbue(std::locale::classic());
  oss << std::setprecision(12);

  oss << "{\n";
  oss << "  \"version\": 1,\n";
  oss << "  \"status\": \"" << resultStatus(routes, stats) << "\",\n";
  oss << "  \"map\": {\n";
  oss << "    \"file\": \"" << escapeJson(mapFile) << "\",\n";
  oss << "    \"width\": " << map.width << ",\n";
  oss << "    \"height\": " << map.height << "\n";
  oss << "  },\n";
  oss << "  \"start\": { \"row\": " << startRow << ", \"col\": " << startCol << " },\n";
  oss << "  \"goal\": { \"row\": " << goalRow << ", \"col\": " << goalCol << " },\n";
  oss << "  \"stats\": {\n";
  oss << "    \"labelsCreated\": " << stats.labelsCreated << ",\n";
  oss << "    \"labelsPruned\": " << stats.labelsPruned << ",\n";
  oss << "    \"timeMs\": ";
  writeJsonNumber(oss, stats.timeMs);
  oss << ",\n";
  oss << "    \"truncated\": " << (stats.truncated ? "true" : "false") << "\n";
  oss << "  },\n";

  writeRoutesJson(oss, map, routes);
  writeSinglesJson(oss, routes, singles, validSingleIndices);

  oss << "  \"paretoOnlyCount\": " << paretoOnlyCount << "\n";
  oss << "}\n";
  return oss.str();
}

bool writeJsonString(const std::string& filename, const std::string& json) {
  std::ofstream out(filename);
  if (!out.is_open()) {
    return false;
  }
  out << json;
  out.flush();
  return static_cast<bool>(out);
}

bool writeResultJson(const std::string& filename, const GridMap& map,
                     const std::string& mapFile, int startId, int goalId,
                     const std::vector<RouteResult>& routes,
                     const std::vector<RouteResult>& singles,
                     const SearchStats& stats) {
  return writeJsonString(filename, buildResultJson(map, mapFile, startId,
                                                   goalId, routes, singles,
                                                   stats));
}
