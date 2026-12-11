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

// Mengubah teks "baris,kolom" menjadi dua koordinat. Mengembalikan false
// bila format salah (koma hilang, bagian kosong, atau koma berlebih).
bool parsePoint(const char* text, int& row, int& col) {
  if (!text) {
    return false;
  }
  const std::string value(text);
  const std::size_t comma = value.find(',');
  if (comma == std::string::npos) {
    return false;
  }
  const std::string rowText = value.substr(0, comma);
  const std::string colText = value.substr(comma + 1);
  if (rowText.empty() || colText.empty() ||
      colText.find(',') != std::string::npos) {
    return false;
  }
  return parseIntStrict(rowText.c_str(), row) &&
         parseIntStrict(colText.c_str(), col);
}

// Membaca titik untuk --start/--goal. Diterima bentuk "r,c" (satu argumen)
// atau "r" "c" (dua argumen). `index` menunjuk pada flag; setelah balik,
// menunjuk pada argumen terakhir yang sudah dikonsumsi.
bool readPointArg(int argc, char* argv[], int& index, int& row, int& col) {
  if (index + 1 >= argc) {
    std::cerr << "Argumen titik tidak lengkap; gunakan baris,kolom atau dua "
                 "bilangan bulat.\n";
    return false;
  }

  const char* first = argv[index + 1];
  const std::string text(first ? first : "");
  if (text.find(',') != std::string::npos) {
    if (!parsePoint(first, row, col)) {
      std::cerr << "Koordinat titik harus berbentuk baris,kolom (misalnya "
                  "4,1).\n";
      return false;
    }
    index += 1;
    return true;
  }

  if (index + 2 >= argc ||
      !parseIntStrict(argv[index + 1], row) ||
      !parseIntStrict(argv[index + 2], col)) {
    std::cerr << "Argumen titik harus berbentuk baris,kolom atau dua bilangan "
                "bulat.\n";
    return false;
  }
  index += 2;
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
      if (hasStart) {
        std::cerr << "Argumen --start duplikat.\n";
        return false;
      }
      if (!readPointArg(argc, argv, i, tmpSRow, tmpSCol)) {
        return false;
      }
      hasStart = true;
    } else if (flag == "--goal") {
      if (hasGoal) {
        std::cerr << "Argumen --goal duplikat.\n";
        return false;
      }
      if (!readPointArg(argc, argv, i, tmpGRow, tmpGCol)) {
        return false;
      }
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

  if (tmpSRow < 0 || tmpSRow > 99 || tmpSCol < 0 || tmpSCol > 99 ||
      tmpGRow < 0 || tmpGRow > 99 || tmpGCol < 0 || tmpGCol > 99) {
    std::cerr << "Koordinat titik harus berada pada rentang 0..99.\n";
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
