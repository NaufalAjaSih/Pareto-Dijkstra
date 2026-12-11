// F4-12: uji mode --bench dan isi benchmark.csv.
// Tes menjalankan binary dengan file CSV sementara, lalu memeriksa header,
// jumlah skenario, jumlah kolom, dan kewajaran nilainya.
//
// Cek memakai fungsi check() eksplisit, bukan assert(), supaya test tetap
// bermakna saat dibuild dengan NDEBUG (Release).

#include <cstdio>
#include <cstdlib>
#include <exception>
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
#include <unistd.h>
#define PARETO_GETPID getpid
#else
#define POPEN _popen
#define PCLOSE _pclose
#include <process.h>
#define PARETO_GETPID _getpid
#endif

namespace {

int g_failures = 0;

void check(bool ok, const std::string& message) {
  if (!ok) {
    std::cerr << "[FAIL] " << message << "\n";
    ++g_failures;
  }
}

}  // namespace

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
  const std::string csvPath =
      "test_f4_12_bench_" + std::to_string(static_cast<long long>(PARETO_GETPID())) +
      ".csv";
  const int exitCode =
      runDiscard("\"" + exe + "\" --bench " + csvPath);

  check(exitCode == 0, "--bench exit code " + std::to_string(exitCode));

  std::ifstream csv(csvPath);
  check(csv.is_open(), "tidak bisa membuka CSV: " + csvPath);
  if (!csv.is_open()) {
    return g_failures == 0 ? 0 : 1;
  }

  std::string header;
  if (!std::getline(csv, header)) {
    check(false, "baris header CSV tidak ditemukan");
    csv.close();
    std::remove(csvPath.c_str());
    return g_failures == 0 ? 0 : 1;
  }
  check(header ==
            "peta,ukuran,start,goal,waktu_ms,label,rute_pareto,waktu_dijkstra_ms",
        "header CSV tidak sesuai");
  if (g_failures != 0) {
    csv.close();
    std::remove(csvPath.c_str());
    return 1;
  }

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
    check(fields.size() == 8,
          "baris data ke-" + std::to_string(rows + 1) + " tidak punya 8 kolom");
    if (fields.size() != 8) {
      continue;
    }

    bool knownMap = false;
    if (fields[0].find("f4_bench_20x20") != std::string::npos) {
      ada20 = true;
      knownMap = true;
      check(fields[1] == "20x20" && fields[2] == "1,1" && fields[3] == "18,18",
            "baris 20x20 memiliki ukuran/titik yang salah");
    } else if (fields[0].find("f4_bench_50x50") != std::string::npos) {
      ada50 = true;
      knownMap = true;
      check(fields[1] == "50x50" && fields[2] == "1,1" && fields[3] == "48,48",
            "baris 50x50 memiliki ukuran/titik yang salah");
    } else if (fields[0].find("map_01") != std::string::npos) {
      ada100 = true;
      knownMap = true;
      check(fields[1] == "100x100" && fields[2] == "0,1" &&
                fields[3] == "99,86",
            "baris 100x100 memiliki ukuran/titik yang salah");
    }
    check(knownMap, "peta benchmark tidak dikenal: " + fields[0]);

    double waktu = 0.0;
    double waktuDijkstra = 0.0;
    long long label = 0;
    int rute = 0;
    try {
      waktu = std::stod(fields[4]);
      label = std::stoll(fields[5]);
      rute = std::stoi(fields[6]);
      waktuDijkstra = std::stod(fields[7]);
    } catch (const std::exception& e) {
      check(false,
            "angka tidak valid pada baris ke-" + std::to_string(rows + 1) +
                ": " + e.what());
      continue;
    }

    check(waktu >= 0.0, "waktu_ms negatif pada baris ke-" + std::to_string(rows + 1));
    check(label > 0, "label harus > 0 pada baris ke-" + std::to_string(rows + 1));
    check(rute >= 0, "rute_pareto harus >= 0 pada baris ke-" +
                        std::to_string(rows + 1));
    check(waktuDijkstra >= 0.0,
          "waktu_dijkstra_ms negatif pada baris ke-" +
              std::to_string(rows + 1));
    ++rows;
  }

  csv.close();
  std::remove(csvPath.c_str());

  check(rows == 3, "jumlah baris data != 3 (terbaca " + std::to_string(rows) + ")");
  check(ada20 && ada50 && ada100, "tidak ada skenario 20x20/50x50/100x100");

  if (g_failures != 0) {
    std::cerr << g_failures << " pemeriksaan gagal\n";
    return 1;
  }

  std::cout << "Semua test F4-12 lolos\n";
  return 0;
}