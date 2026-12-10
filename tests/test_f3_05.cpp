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

  // 1. Unit test parseArgs
  assert(!runParseArgs({"paretopath"}, mapFile, sRow, sCol, gRow, gCol, outFile));

  assert(runParseArgs({"paretopath", "--map", "maps/tiny_10x10.txt", "--start",
                       "4", "1", "--goal", "4", "8", "--out", "result.json"},
                      mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(mapFile == "maps/tiny_10x10.txt");
  assert(sRow == 4 && sCol == 1);
  assert(gRow == 4 && gCol == 8);
  assert(outFile == "result.json");

  // Urutan flag berbeda tetap diterima.
  assert(runParseArgs({"paretopath", "--out", "out.json", "--goal", "10", "20",
                       "--start", "0", "2", "--map", "maps/map_01.txt"},
                      mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(mapFile == "maps/map_01.txt");
  assert(sRow == 0 && sCol == 2);
  assert(gRow == 10 && gCol == 20);
  assert(outFile == "out.json");

  // Kasus gagal: kurang flag, bukan angka, desimal, flag asing, duplikat, kosong.
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "4", "1",
                        "--goal", "4", "8"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "4",
                        "--goal", "4", "8", "--out", "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "4", "abc",
                        "--goal", "4", "8", "--out", "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "4", "1",
                        "--goal", "4.5", "8", "--out", "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--start", "4", "1",
                        "--goal", "4", "8", "--out", "r.json", "--extra", "x"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "a.txt", "--map", "b.txt",
                        "--start", "4", "1", "--goal", "4", "8", "--out",
                        "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));
  assert(!runParseArgs({"paretopath", "--map", "", "--start", "4", "1",
                        "--goal", "4", "8", "--out", "r.json"},
                       mapFile, sRow, sCol, gRow, gCol, outFile));

  // 2. Uji integrasi executable CLI (POSIX)
#if PARETO_POSIX
  if (argc >= 2) {
    const std::string exe = argv[1];
    std::string output;

    const std::string validOut = "test_f3_05_valid.json";
    std::remove(validOut.c_str());
    const int okCode = runCommand(
        "\"" + exe +
            "\" --map maps/tiny_10x10.txt --start 4 1 --goal 4 8 --out " +
            validOut,
        output);
    assert(okCode == 0);
    assert(fileExists(validOut));
    const std::string json = readAll(validOut);
    assert(json.find("\"status\": \"ok\"") != std::string::npos);
    assert(json.find("\"paretoOnlyCount\": 0") != std::string::npos);
    std::remove(validOut.c_str());

    // Titik di luar peta -> kode 1, tidak menulis file.
    const std::string badOut = "test_f3_05_should_not_exist.json";
    std::remove(badOut.c_str());
    assert(runCommand("\"" + exe +
                          "\" --map maps/tiny_10x10.txt --start 99 99 --goal "
                          "4 8 --out " +
                          badOut,
                      output) == 1);
    assert(!fileExists(badOut));

    // Titik berupa rintangan -> kode 1, tidak menulis file.
    assert(runCommand("\"" + exe +
                          "\" --map maps/tiny_10x10.txt --start 0 0 --goal 4 "
                          "8 --out " +
                          badOut,
                      output) == 1);
    assert(!fileExists(badOut));

    // Peta tidak ada -> kode 1, tidak menulis file.
    assert(runCommand("\"" + exe +
                          "\" --map maps/tidak_ada.txt --start 4 1 --goal 4 "
                          "8 --out " +
                          badOut,
                      output) == 1);
    assert(!fileExists(badOut));

    // Argumen kurang -> kode 1, tidak menulis file.
    assert(runCommand("\"" + exe + "\" --map maps/tiny_10x10.txt --out " +
                          badOut,
                      output) == 1);
    assert(!fileExists(badOut));
  }
#else
  (void)argc;
  (void)argv;
#endif

  std::cout << "Semua test F3-05 lolos\n";
  return 0;
}
