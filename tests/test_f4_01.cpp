#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "cli.h"

#if defined(__unix__) || defined(__APPLE__)
#include <sys/wait.h>
#define PARETO_POSIX 1
#else
#define PARETO_POSIX 0
#endif

static bool fileExists(const std::string& path) {
  std::ifstream in(path);
  return in.good();
}

static std::string readAll(const std::string& path) {
  std::ifstream in(path);
  assert(in.is_open());
  std::ostringstream oss;
  oss << in.rdbuf();
  return oss.str();
}

// Membuat peta 100x100 dengan koridor L dari (3,4) ke (90,95) untuk menguji
// contoh pada kartu F4-01 di ujung batas koordinat 0..99.
static bool writeWideMap(const std::string& path) {
  std::vector<std::string> rows(100, std::string(100, '#'));
  for (int col = 4; col <= 95; ++col) rows[3][col] = '.';
  for (int row = 3; row <= 90; ++row) rows[row][95] = '.';

  std::ofstream out(path);
  if (!out.is_open()) {
    return false;
  }
  out << "100 100\n";
  for (const std::string& row : rows) {
    out << row << "\n";
  }
  return static_cast<bool>(out);
}

static bool runParseArgs(std::vector<std::string> args, std::string& mapFile,
                         int& sRow, int& sCol, int& gRow, int& gCol,
                         std::string& outFile) {
  std::vector<char*> ptrs;
  ptrs.reserve(args.size());
  for (std::string& arg : args) {
    ptrs.push_back(&arg[0]);
  }
  return parseArgs(static_cast<int>(ptrs.size()), ptrs.data(), mapFile, sRow,
                   sCol, gRow, gCol, outFile);
}

#if PARETO_POSIX
static int runCommand(const std::string& cmd, std::string& output) {
  output.clear();
  FILE* pipe = popen((cmd + " 2>&1").c_str(), "r");
  assert(pipe != nullptr);

  char buf[4096];
  std::size_t n = 0;
  while ((n = fread(buf, 1, sizeof(buf), pipe)) > 0) {
    output.append(buf, n);
  }

  const int status = pclose(pipe);
  if (status != -1 && WIFEXITED(status)) {
    return WEXITSTATUS(status);
  }
  return -1;
}
#endif

int main(int argc, char** argv) {
  std::string mapFile;
  std::string outFile;
  int sRow = -1;
  int sCol = -1;
  int gRow = -1;
  int gCol = -1;

  // 1. Bentuk lama dua argumen tetap didukung.
  assert(runParseArgs({"paretopath", "--map", "maps/tiny_10x10.txt", "--start",
                       "4", "1", "--goal", "4", "8", "--out", "result.json"},
                      mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(mapFile == "maps/tiny_10x10.txt");
  assert(sRow == 4 && sCol == 1);
  assert(gRow == 4 && gCol == 8);
  assert(outFile == "result.json");

  // 2. Bentuk baris,kolom pada satu argumen.
  assert(runParseArgs({"paretopath", "--map", "maps/tiny_10x10.txt",
                       "--start", "4,1", "--goal", "4,8", "--out",
                       "result.json"},
                      mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(sRow == 4 && sCol == 1);
  assert(gRow == 4 && gCol == 8);
  assert(outFile == "result.json");

  // Urutan flag bebas tetap berjalan dengan format r,c.
  assert(runParseArgs({"paretopath", "--out", "out.json", "--goal", "10,20",
                       "--start", "0,2", "--map", "maps/map_01.txt"},
                      mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(mapFile == "maps/map_01.txt");
  assert(sRow == 0 && sCol == 2);
  assert(gRow == 10 && gCol == 20);
  assert(outFile == "out.json");

  // 3. Kasus gagal: koordinat di luar rentang 0..99.
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "100,0",
                        "--goal", "4,8", "--out", "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "-1,2",
                        "--goal", "4,8", "--out", "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "0,0",
                        "--goal", "4,100", "--out", "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));

  // 4. Kasus gagal: format r,c tidak valid.
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "4,1,2",
                        "--goal", "4,8", "--out", "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "4,abc",
                        "--goal", "4,8", "--out", "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", ",1",
                        "--goal", "4,8", "--out", "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "4,",
                        "--goal", "4,8", "--out", "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));

  // 5. Kasus gagal: kurang flag, duplikat, flag asing, peta kosong.
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "4,1",
                        "--goal", "4,8"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "4,1",
                        "--goal", "4,8", "--out", "r.json", "--extra", "x"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--map", "b.txt",
                        "--start", "4,1", "--goal", "4,8", "--out",
                        "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "", "--start", "4,1",
                        "--goal", "4,8", "--out", "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));

  // 6. Uji integrasi executable CLI (POSIX).
#if PARETO_POSIX
  if (argc >= 2) {
    const std::string exe = argv[1];
    std::string output;

    // Format r,c berhasil menulis JSON.
    const std::string commaOut = "test_f4_01_comma.json";
    std::remove(commaOut.c_str());
    assert(runCommand("\"" + exe +
                          "\" --map maps/tiny_10x10.txt --start 4,1 --goal "
                          "4,8 --out " +
                          commaOut,
                      output) == 0);
    assert(fileExists(commaOut));
    const std::string json = readAll(commaOut);
    assert(json.find("\"status\": \"ok\"") != std::string::npos);
    assert(json.find("\"paretoOnlyCount\": 0") != std::string::npos);
    std::remove(commaOut.c_str());

    // Bentuk lama dua argumen masih menghasilkan file yang sama.
    const std::string oldOut = "test_f4_01_old.json";
    std::remove(oldOut.c_str());
    assert(runCommand("\"" + exe +
                          "\" --map maps/tiny_10x10.txt --start 4 1 --goal "
                          "4 8 --out " +
                          oldOut,
                      output) == 0);
    assert(fileExists(oldOut));
    std::remove(oldOut.c_str());

    // Contoh kartu F4-01: (3,4) -> (90,95) di peta 100x100.
    const std::string wideMap = "test_f4_01_wide_100x100.txt";
    const std::string wideOut = "test_f4_01_wide.json";
    std::remove(wideMap.c_str());
    std::remove(wideOut.c_str());
    assert(writeWideMap(wideMap));
    assert(runCommand("\"" + exe +
                          "\" --map " + wideMap + " --start 3,4 --goal "
                          "90,95 --out " +
                          wideOut,
                      output) == 0);
    assert(fileExists(wideOut));
    const std::string wideJson = readAll(wideOut);
    assert(wideJson.find("\"status\": \"ok\"") != std::string::npos);
    std::remove(wideMap.c_str());
    std::remove(wideOut.c_str());

    // Koordinat 100 ditolak, kode 1, dan tidak ada file.
    const std::string badOut = "test_f4_01_should_not_exist.json";
    std::remove(badOut.c_str());
    assert(runCommand("\"" + exe +
                          "\" --map maps/tiny_10x10.txt --start 100,0 --goal "
                          "4,8 --out " +
                          badOut,
                      output) == 1);
    assert(!fileExists(badOut));

    // Format r,c rusak ditolak, kode 1, dan tidak ada file.
    assert(runCommand("\"" + exe +
                          "\" --map maps/tiny_10x10.txt --start 4,1,2 --goal "
                          "4,8 --out " +
                          badOut,
                      output) == 1);
    assert(!fileExists(badOut));

    // Titik rintangan tetap ditolak oleh validasi peta.
    assert(runCommand("\"" + exe +
                          "\" --map maps/tiny_10x10.txt --start 0,0 --goal "
                          "4,8 --out " +
                          badOut,
                      output) == 1);
    assert(!fileExists(badOut));
  }
#else
  (void)argc;
  (void)argv;
#endif

  std::cout << "Semua test F4-01 lolos\n";
  return 0;
}