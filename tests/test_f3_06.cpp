// F3-06: uji integrasi menu "Cari rute dan ekspor JSON".
// Menjalankan executable dengan input terskrip, lalu memeriksa isi JSON
// yang ditulis menu serta pesan galat untuk input salah.

#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>

#if defined(__unix__) || defined(__APPLE__)
#include <sys/wait.h>
#define PARETO_POSIX 1
#else
#define PARETO_POSIX 0
#endif

#if PARETO_POSIX

// Jalankan exe dengan input tertentu; kembalikan gabungan stdout+stderr.
static std::string runWithInput(const std::string& exe, const std::string& input,
                                int& exitCode) {
    exitCode = -1;
    const std::string inFile = "pareto_f306_in.txt";

    {
        std::ofstream f(inFile);
        f << input;
    }

    const std::string cmd = "\"" + exe + "\" < \"" + inFile + "\" 2>&1";
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) {
        std::remove(inFile.c_str());
        return "";
    }

    std::string out;
    char buf[4096];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), pipe)) > 0) {
        out.append(buf, n);
    }

    const int status = pclose(pipe);
    if (status != -1 && WIFEXITED(status)) {
        exitCode = WEXITSTATUS(status);
    }

    std::remove(inFile.c_str());
    return out;
}

static bool readFile(const std::string& path, std::string& out) {
    std::ifstream f(path);
    if (!f.is_open()) return false;
    out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    return true;
}

static bool contains(const std::string& text, const std::string& needle) {
    return text.find(needle) != std::string::npos;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "SKIP F3-06: path executable tidak diberikan\n";
        return 0;
    }
    const std::string exe = argv[1];

    int failures = 0;
    int code = 0;
    std::string out;

    // 1. Menu tanpa peta: harus memberi pesan, tidak crash.
    out = runWithInput(exe, "5\n0\n", code);
    if (code != 0) {
        std::cout << "FAIL: menu 5 tanpa peta -> exit code " << code << "\n";
        ++failures;
    } else if (!contains(out, "Peta belum dimuat")) {
        std::cout << "FAIL: menu 5 tanpa peta tidak memberi pesan\n";
        ++failures;
    }

    // 2. tiny_10x10: muat lalu ekspor JSON (4,1) -> (4,8).
    const std::string tinyOut = ".cache/test_f3_06_tiny.json";
    out = runWithInput(exe,
                       "1\nmaps/tiny_10x10.txt\n"
                       "5\n4\n1\n4\n8\n" + tinyOut + "\n0\n",
                       code);
    if (code != 0) {
        std::cout << "FAIL: ekspor tiny -> exit code " << code << "\n";
        ++failures;
    } else if (!contains(out, "3 rute, hanya Pareto: 0")) {
        std::cout << "FAIL: ringkasan ekspor tiny salah\n";
        ++failures;
    } else {
        std::string json;
        if (!readFile(tinyOut, json)) {
            std::cout << "FAIL: file JSON tiny tidak terbaca\n";
            ++failures;
        } else if (!contains(json, "\"status\": \"ok\"") ||
                   !contains(json, "\"paretoOnlyCount\": 0") ||
                   !contains(json, "maps/tiny_10x10.txt")) {
            std::cout << "FAIL: isi JSON tiny tidak sesuai\n";
            ++failures;
        }
        std::remove(tinyOut.c_str());
    }

    // 3. Titik awal berupa rintangan: pesan jelas, kembali ke menu.
    out = runWithInput(exe,
                       "1\nmaps/tiny_10x10.txt\n"
                       "5\n0\n0\n4\n8\n.cache/test_f3_06_bad.json\n0\n",
                       code);
    if (code != 0) {
        std::cout << "FAIL: titik awal rintangan -> exit code " << code << "\n";
        ++failures;
    } else if (!contains(out, "rintangan")) {
        std::cout << "FAIL: titik awal rintangan tidak diberi pesan\n";
        ++failures;
    }

    // 4. Input bukan angka: pesan jelas, program tidak crash.
    out = runWithInput(exe,
                       "1\nmaps/tiny_10x10.txt\n"
                       "5\nabc\n0\n",
                       code);
    if (code != 0) {
        std::cout << "FAIL: input bukan angka -> exit code " << code << "\n";
        ++failures;
    } else if (!contains(out, "Input harus berupa angka")) {
        std::cout << "FAIL: input bukan angka tidak diberi pesan\n";
        ++failures;
    }

    // 5. Peta tanpa rute: status no_route tetap ditulis.
    const std::string noRouteOut = ".cache/test_f3_06_noroute.json";
    out = runWithInput(exe,
                       "1\nmaps/uji_c_terpisah_8x6.txt\n"
                       "5\n1\n1\n1\n6\n" + noRouteOut + "\n0\n",
                       code);
    if (code != 0) {
        std::cout << "FAIL: ekspor no_route -> exit code " << code << "\n";
        ++failures;
    } else {
        std::string json;
        if (!readFile(noRouteOut, json)) {
            std::cout << "FAIL: file JSON no_route tidak terbaca\n";
            ++failures;
        } else if (!contains(json, "\"status\": \"no_route\"") ||
                   !contains(json, "\"paretoOnlyCount\": 0")) {
            std::cout << "FAIL: isi JSON no_route tidak sesuai\n";
            ++failures;
        }
        std::remove(noRouteOut.c_str());
    }

    if (failures > 0) {
        std::cout << "=== " << failures << " skenario F3-06 GAGAL ===\n";
        return 1;
    }
    std::cout << "=== Semua test F3-06 lolos ===\n";
    return 0;
}

#else

int main() {
    std::cout << "SKIP F3-06: test integrasi hanya berjalan di POSIX\n";
    return 0;
}

#endif
