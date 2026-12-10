#include "json_export.h"

#include <cmath>
#include <cstddef>
#include <iomanip>
#include <locale>
#include <sstream>

#include "graph.h"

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
