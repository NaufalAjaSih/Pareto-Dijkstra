#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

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
  std::string content((std::istreambuf_iterator<char>(in)),
                      std::istreambuf_iterator<char>());
  return content;
}

static void writeFile(const std::string& path, const std::string& content) {
  std::ofstream out(path);
  assert(out.is_open());
  out << content;
}

#if PARETO_POSIX
// Jalankan executable dan pisahkan stdout/stderr lewat file sementara.
static int runCommandSeparate(const std::string& exe, const std::string& args,
                             std::string& out, std::string& err) {
  const std::string outPath = "test_f4_02_stdout.tmp";
  const std::string errPath = "test_f4_02_stderr.tmp";
  const std::string cmd = "\"" + exe + "\" " + args + " > " + outPath + " 2> " +
                          errPath;

  FILE* pipe = popen(cmd.c_str(), "r");
  assert(pipe != nullptr);
  char buf[256];
  while (fgets(buf, sizeof(buf), pipe)) {
  }
  const int status = pclose(pipe);

  out = readAll(outPath);
  err = readAll(errPath);
  std::remove(outPath.c_str());
  std::remove(errPath.c_str());

  if (status != -1 && WIFEXITED(status)) {
    return WEXITSTATUS(status);
  }
  return -1;
}

static bool isValidJsonFile(const std::string& path) {
  const std::string cmd = "python3 -m json.tool " + path + " > /dev/null 2>&1";
  FILE* pipe = popen(cmd.c_str(), "r");
  assert(pipe != nullptr);
  char buf[128];
  while (fgets(buf, sizeof(buf), pipe)) {
  }
  const int status = pclose(pipe);
  return status != -1 && WIFEXITED(status) && WEXITSTATUS(status) == 0;
}
#endif

int main(int argc, char** argv) {
#if PARETO_POSIX
  if (argc >= 2) {
    const std::string exe = argv[1];
    std::string out;
    std::string err;

    // 1. --json tanpa --out: stdout murni JSON, ringkasan di stderr.
    assert(runCommandSeparate(
        exe, "--map maps/tiny_10x10.txt --start 4,1 --goal 4,8 --json", out,
        err) == 0);
    assert(out.find('{') == 0);
    assert(out.find("\"status\": \"ok\"") != std::string::npos);
    assert(out.find("Peta ") == std::string::npos);
    assert(err.find("Peta ") != std::string::npos);
    assert(err.find("stdout") != std::string::npos);
    writeFile("test_f4_02_check.json", out);
    assert(isValidJsonFile("test_f4_02_check.json"));
    std::remove("test_f4_02_check.json");

    // 2. --json --out: stdout sama persis dengan file, keduanya JSON valid.
    const std::string withOut = "test_f4_02_with_out.json";
    std::remove(withOut.c_str());
    assert(runCommandSeparate(
        exe,
        "--map maps/tiny_10x10.txt --start 4,1 --goal 4,8 --json --out " +
            withOut,
        out, err) == 0);
    assert(readAll(withOut) == out);
    assert(isValidJsonFile(withOut));
    assert(err.find("Peta ") != std::string::npos);
    assert(err.find(withOut) != std::string::npos);
    std::remove(withOut.c_str());

    // 3. Mode lama tanpa --json: ringkasan di stdout, file tetap valid.
    const std::string oldOut = "test_f4_02_old.json";
    std::remove(oldOut.c_str());
    assert(runCommandSeparate(
        exe,
        "--map maps/tiny_10x10.txt --start 4,1 --goal 4,8 --out " + oldOut,
        out, err) == 0);
    assert(out.find("Peta ") != std::string::npos);
    assert(out.find('{') != 0);
    assert(isValidJsonFile(oldOut));
    assert(err.empty());
    std::remove(oldOut.c_str());

    // 4. no_route dengan --json tetap JSON bersih.
    assert(runCommandSeparate(
        exe,
        "--map maps/uji_c_terpisah_8x6.txt --start 1,1 --goal 1,6 --json",
        out, err) == 0);
    assert(out.find("\"status\": \"no_route\"") != std::string::npos);
    assert(out.find("\"routes\": []") != std::string::npos);
    assert(out.find("Peta ") == std::string::npos);
    assert(err.find("Peta ") != std::string::npos);
    writeFile("test_f4_02_check.json", out);
    assert(isValidJsonFile("test_f4_02_check.json"));
    std::remove("test_f4_02_check.json");

    // 5. Argumen salah: kode 1, stdout kosong, pesan di stderr.
    assert(runCommandSeparate(
        exe,
        "--map maps/tiny_10x10.txt --start 100,0 --goal 4,8 --json", out,
        err) == 1);
    assert(out.empty());
    assert(err.find("0..99") != std::string::npos);

    // 6. --json duplikat ditolak dan tidak menulis file.
    const std::string dupOut = "test_f4_02_dup.json";
    std::remove(dupOut.c_str());
    assert(runCommandSeparate(
        exe,
        "--map maps/tiny_10x10.txt --start 1,1 --goal 2,2 --json --json --out " +
            dupOut,
        out, err) == 1);
    assert(out.empty());
    assert(!fileExists(dupOut));
    assert(err.find("--json") != std::string::npos);

    // 7. Koordinat salah dengan --out: tidak ada file dan tidak ada JSON di stdout.
    assert(runCommandSeparate(
        exe,
        "--map maps/tiny_10x10.txt --start 100,0 --goal 4,8 --json --out " +
            dupOut,
        out, err) == 1);
    assert(out.empty());
    assert(!fileExists(dupOut));
    assert(err.find("0..99") != std::string::npos);
  }
#else
  (void)argc;
  (void)argv;
#endif

  std::cout << "Semua test F4-02 lolos\n";
  return 0;
}