#include "compare.h"

#include <cmath>
#include <cstddef>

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
