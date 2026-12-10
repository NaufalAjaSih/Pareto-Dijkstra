#include "cli.h"

#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

// Mengubah teks menjadi bilangan bulat secara ketat (tanpa spasi awal atau
// karakter sisa). Mengembalikan false bila format salah atau di luar rentang int.
static bool parseIntStrict(const char* text, int& value) {
  if (!text || text[0] == '\0' ||
      std::isspace(static_cast<unsigned char>(text[0]))) {
    return false;
  }

  errno = 0;
  char* end = nullptr;
  const long parsed = std::strtol(text, &end, 10);
  if (errno == ERANGE || end == text || *end != '\0') {
    return false;
  }
  if (parsed < std::numeric_limits<int>::min() ||
      parsed > std::numeric_limits<int>::max()) {
    return false;
  }

  value = static_cast<int>(parsed);
  return true;
}

bool parseArgs(int argc, char* argv[], std::string& mapFile, int& sRow,
               int& sCol, int& gRow, int& gCol, std::string& outFile) {
  if (argc <= 1 || !argv) {
    return false;
  }

  bool hasMap = false;
  bool hasStart = false;
  bool hasGoal = false;
  bool hasOut = false;

  std::string tmpMap;
  std::string tmpOut;
  int tmpSRow = 0;
  int tmpSCol = 0;
  int tmpGRow = 0;
  int tmpGCol = 0;

  for (int i = 1; i < argc; ++i) {
    const std::string flag = argv[i] ? argv[i] : "";

    if (flag == "--map") {
      if (hasMap || i + 1 >= argc || !argv[i + 1] || argv[i + 1][0] == '\0') {
        std::cerr << "Argumen --map tidak valid atau duplikat.\n";
        return false;
      }
      tmpMap = argv[++i];
      hasMap = true;
    } else if (flag == "--out") {
      if (hasOut || i + 1 >= argc || !argv[i + 1] || argv[i + 1][0] == '\0') {
        std::cerr << "Argumen --out tidak valid atau duplikat.\n";
        return false;
      }
      tmpOut = argv[++i];
      hasOut = true;
    } else if (flag == "--start") {
      if (hasStart || i + 2 >= argc ||
          !parseIntStrict(argv[i + 1], tmpSRow) ||
          !parseIntStrict(argv[i + 2], tmpSCol)) {
        std::cerr << "Argumen --start harus diikuti dua bilangan bulat.\n";
        return false;
      }
      i += 2;
      hasStart = true;
    } else if (flag == "--goal") {
      if (hasGoal || i + 2 >= argc ||
          !parseIntStrict(argv[i + 1], tmpGRow) ||
          !parseIntStrict(argv[i + 2], tmpGCol)) {
        std::cerr << "Argumen --goal harus diikuti dua bilangan bulat.\n";
        return false;
      }
      i += 2;
      hasGoal = true;
    } else {
      std::cerr << "Argumen tidak dikenal: " << flag << "\n";
      return false;
    }
  }

  if (!hasMap || !hasStart || !hasGoal || !hasOut) {
    std::cerr << "Argumen kurang. Wajib sertakan --map, --start, --goal, dan --out.\n";
    return false;
  }

  mapFile = tmpMap;
  sRow = tmpSRow;
  sCol = tmpSCol;
  gRow = tmpGRow;
  gCol = tmpGCol;
  outFile = tmpOut;
  return true;
}
