// F4-12: uji mode --bench dan isi benchmark.csv.
// Tes menjalankan binary dengan file CSV sementara, lalu memeriksa header,
// jumlah skenario, jumlah kolom, dan kewajaran nilainya.

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#if defined(__unix__) || defined(__APPLE__)
#include <sys/wait.h>
#define PARETO_POSIX 1
#else
#define PARETO_POSIX 0
#endif

#if PARETO_POSIX
#define POPEN popen
#define PCLOSE pclose
#else
#define POPEN _popen
#define PCLOSE _pclose
#endif

// Jalankan perintah, buang stdout, dan kembalikan exit code program.
static int runDiscard(const std::string& command) {
  FILE* pipe = POPEN(command.c_str(), "r");
  if (!pipe) {
    return -1;
  }
  char buffer[512];
  while (std::fgets(buffer, sizeof(buffer), pipe)) {
  }
  const int status = PCLOSE(pipe);
#if PARETO_POSIX
  if (status != -1 && WIFEXITED(status)) {
    return WEXITSTATUS(status);
  }
  return -1;
#else
  return status;
#endif
}

// Pisahkan satu baris CSV dengan menghormati tanda kutip.
static std::vector<std::string> splitCsv(const std::string& line) {
  std::vector<std::string> fields;
  std::string current;
  bool inQuote = false;
  for (char c : line) {
    if (c == '"') {
      inQuote = !inQuote;
    } else if (c == ',' && !inQuote) {
      fields.push_back(current);
      current.clear();
    } else {
      current.push_back(c);
    }
  }
  fields.push_back(current);
  return fields;
}

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Pemakaian: test_f4_12 <executable>\n";
    return 1;
  }

  const std::string exe = argv[1];
  const std::string csvPath = "test_f4_12_bench.csv";
  const int exitCode =
      runDiscard("\"" + exe + "\" --bench " + csvPath);

  assert(exitCode == 0);

  std::ifstream csv(csvPath);
  assert(csv.is_open());

  std::string header;
  assert(std::getline(csv, header));
  assert(header ==
         "peta,ukuran,start,goal,waktu_ms,label,rute_pareto,waktu_dijkstra_ms");

  int rows = 0;
  bool ada20 = false;
  bool ada50 = false;
  bool ada100 = false;
  std::string line;
  while (std::getline(csv, line)) {
    if (line.empty()) {
      continue;
    }
    const std::vector<std::string> fields = splitCsv(line);
    assert(fields.size() == 8);

    if (fields[0].find("f4_bench_20x20") != std::string::npos) {
      ada20 = true;
      assert(fields[1] == "20x20" && fields[2] == "1,1" && fields[3] == "18,18");
    } else if (fields[0].find("f4_bench_50x50") != std::string::npos) {
      ada50 = true;
      assert(fields[1] == "50x50" && fields[2] == "1,1" && fields[3] == "48,48");
    } else if (fields[0].find("map_01") != std::string::npos) {
      ada100 = true;
      assert(fields[1] == "100x100" && fields[2] == "0,1" &&
             fields[3] == "99,86");
    } else {
      assert(false && "peta benchmark tidak dikenal");
    }

    const double waktu = std::stod(fields[4]);
    const long long label = std::stoll(fields[5]);
    const int rute = std::stoi(fields[6]);
    const double waktuDijkstra = std::stod(fields[7]);
    assert(waktu >= 0.0);
    assert(label > 0);
    assert(rute >= 0);
    assert(waktuDijkstra >= 0.0);
    ++rows;
  }

  csv.close();
  std::remove(csvPath.c_str());

  assert(rows == 3);
  assert(ada20 && ada50 && ada100);

  std::cout << "Semua test F4-12 lolos\n";
  return 0;
}
