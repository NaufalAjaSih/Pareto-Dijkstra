#include "compare.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string>

#include "cost.h"

// true bila keempat kriteria kedua biaya sama dalam toleransi EPSILON.
static bool sameCostVector(const CostVector& a, const CostVector& b) {
  for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
    if (std::fabs(getValue(a, criterion) - getValue(b, criterion)) > EPSILON) {
      return false;
    }
  }
  return true;
}

int findMatchingRoute(const RouteResult& single,
                      const std::vector<RouteResult>& routes) {
  for (std::size_t i = 0; i < routes.size(); ++i) {
    if (sameCostVector(single.totalCost, routes[i].totalCost)) {
      return static_cast<int>(i) + 1;
    }
  }
  return 0;
}

namespace {

const char* criterionUnit(int criterion) {
  switch (criterion) {
    case 0:
      return "km";
    case 1:
      return "mnt";
    case 2:
      return "Wh";
    default:
      return "Rp";
  }
}

}  // namespace

// ---------- F4-10 ----------
std::vector<ComparisonRow> buildComparisonRows(
    const std::vector<RouteResult>& pareto,
    const std::vector<RouteResult>& singles) {
  std::vector<ComparisonRow> rows;
  if (pareto.empty()) {
    return rows;
  }

  static const char* names[NUM_CRITERIA] = {"Jarak", "Waktu", "Energi",
                                           "Biaya"};
  rows.reserve(NUM_CRITERIA);

  for (int criterion = 0; criterion < NUM_CRITERIA; ++criterion) {
    ComparisonRow row{};
    row.criterion = criterion;
    row.criterionName = names[criterion];

    const RouteResult* single =
        (criterion < static_cast<int>(singles.size()) ? &singles[criterion] :
                                                        nullptr);
    row.dijkstraFound = single != nullptr && !single->path.empty();
    row.dijkstraValue =
        row.dijkstraFound ? getValue(single->totalCost, criterion) : 0.0;

    double best = std::numeric_limits<double>::infinity();
    for (const RouteResult& route : pareto) {
      best = std::min(best, getValue(route.totalCost, criterion));
    }
    row.paretoBestValue = best;

    // Status cocok memakai pencocokan biaya 4 kriteria, bukan hanya nilai
    // satu kriteria. Rute Dijkstra bisa punya nilai kriteria sama dengan
    // rute Pareto lain, tetapi tetap tidak ada di himpunan Pareto.
    row.matches =
        row.dijkstraFound && findMatchingRoute(*single, pareto) != 0;

    rows.push_back(row);
  }
  return rows;
}

void printComparisonTable(const std::vector<ComparisonRow>& rows,
                         std::ostream& os) {
  if (rows.empty()) {
    os << "Tidak ada jalur: belum ada rute Pareto untuk dibandingkan.\n";
    return;
  }

  os << "\n=== Perbandingan Dijkstra Biasa vs Pareto ===\n";
  os << std::left << std::setw(12) << "Kriteria"
     << std::right << std::setw(24) << "Terbaik Dijkstra"
     << std::setw(24) << "Terbaik Pareto" << "  Status\n";
  os << std::string(78, '-') << "\n";

  for (const ComparisonRow& row : rows) {
    std::ostringstream dijkstraText;
    if (row.dijkstraFound) {
      dijkstraText << std::fixed << std::setprecision(2) << row.dijkstraValue
                   << " " << criterionUnit(row.criterion);
    } else {
      dijkstraText << "tidak ada rute";
    }

    std::ostringstream paretoText;
    paretoText << std::fixed << std::setprecision(2)
               << row.paretoBestValue << " " << criterionUnit(row.criterion);

    os << std::left << std::setw(12) << row.criterionName
       << std::right << std::setw(24) << dijkstraText.str()
       << std::setw(24) << paretoText.str() << "  "
       << (row.matches ? "cocok" : "tidak cocok") << "\n";
  }

  os << "\nCatatan: status 'cocok' berarti rute Dijkstra ada di Pareto (biaya "
        "4 kriteria sama).\n"
        "     'tidak cocok' berarti rute Dijkstra tidak ada di Pareto; nilai "
        "kriteria\n"
        "     bisa sama dengan rute Pareto lain, tetapi rute utamanya "
        "berbeda/didominasi.\n";
}