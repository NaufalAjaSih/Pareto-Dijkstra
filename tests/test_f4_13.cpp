// F4-13: uji mode --test pada executable utama.
// Tes menjalankan binary, lalu memastikan semua pemeriksaan internal PASS,
// ringkasan tercetak, dan exit code 0.

#include <cassert>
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
    std::cerr << "Pemakaian: test_f4_13 <executable>\n";
    return 1;
  }
  const std::string exe = argv[1];

  std::string output;
  const int exitCode =
      runCapture("\"" + exe + "\" --test", output);

  assert(exitCode == 0);
  assert(output.find("=== Self Test Fase 4 ===") != std::string::npos);
  assert(output.find("[PASS]") != std::string::npos);
  assert(output.find("[FAIL]") == std::string::npos);
  assert(output.find("Ringkasan:") != std::string::npos);

  // Argumen tambahan setelah --test harus ditolak.
  std::string badOutput;
  const int badExit =
      runCapture("\"" + exe + "\" --test tambahan", badOutput);
  assert(badExit != 0);

  std::cout << "Semua test F4-13 lolos\n";
  return 0;
}
