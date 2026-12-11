// F4-13: uji mode --test pada executable utama.
// Tes menjalankan binary, memastikan semua pemeriksaan internal PASS dan exit
// code 0, memastikan argumen tambahan ditolak, lalu menguji jalur FAIL dengan
// executable palsu. Cek memakai fungsi check() eksplisit, bukan assert(), agar
// test tetap bermakna saat dibuild dengan NDEBUG (Release).
//
// Pemakaian:
//   test_f4_13 <executable> [executable_palsu]

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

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

namespace {

int g_failures = 0;

void check(bool ok, const std::string& message) {
  if (!ok) {
    std::cerr << "[FAIL] " << message << "\n";
    ++g_failures;
  }
}

}  // namespace

// Jalankan perintah, tangkap stdout, dan kembalikan exit code program.
static int runCapture(const std::string& command, std::string& output) {
  FILE* pipe = POPEN(command.c_str(), "r");
  if (!pipe) {
    return -1;
  }
  char buffer[512];
  while (std::fgets(buffer, sizeof(buffer), pipe)) {
    output += buffer;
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

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Pemakaian: test_f4_13 <executable> [executable_palsu]\n";
    return 1;
  }
  const std::string exe = argv[1];
  const std::string fake = (argc > 2) ? argv[2] : "";

  std::string output;
  const int exitCode = runCapture("\"" + exe + "\" --test", output);

  check(exitCode == 0, "--test exit code " + std::to_string(exitCode));
  check(output.find("=== Self Test Fase 4 ===") != std::string::npos,
        "output --test tidak memakai header yang diharapkan");
  check(output.find("[PASS]") != std::string::npos,
        "output --test tidak memuat [PASS]");
  check(output.find("[FAIL]") == std::string::npos,
        "output --test memuat [FAIL]");
  check(output.find("Ringkasan:") != std::string::npos,
        "output --test tidak memuat ringkasan");
  check(output.find("F4-07") != std::string::npos,
        "output --test tidak memuat F4-07 brute force");
  check(output.find("[SKIP]") == std::string::npos,
        "--test masih memuat [SKIP] setelah F4-07 diintegrasikan");
  check((exitCode == 0) || (output.find("[FAIL]") != std::string::npos),
        "--test keluar non-nol tanpa menandai [FAIL]");

  // Argumen tambahan setelah --test harus ditolak.
  std::string badOutput;
  const int badExit =
      runCapture("\"" + exe + "\" --test tambahan", badOutput);
  check(badExit != 0, "--test dengan argumen tambahan tetap exit 0");

  // Jalur FAIL: executable palsu harus keluar non-nol dan menandai [FAIL].
  // Ini memastikan test_f4_13 tidak meluluskan binary yang secara paksa
  // menghasilkan FAIL, termasuk saat assert()/NDEBUG mematikan cek.
  if (!fake.empty()) {
    std::string fakeOutput;
    const int fakeExit = runCapture("\"" + fake + "\" --test", fakeOutput);
    check(fakeExit != 0, "executable palsu dengan [FAIL] tetap exit 0");
    check(fakeOutput.find("[FAIL]") != std::string::npos,
          "executable palsu tidak menandai [FAIL]");
  }

  if (g_failures != 0) {
    std::cerr << g_failures << " pemeriksaan gagal\n";
    return 1;
  }

  std::cout << "Semua test F4-13 lolos\n";
  return 0;
}