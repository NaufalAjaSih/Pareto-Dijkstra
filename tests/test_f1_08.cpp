// F1-08: uji integrasi menu main.cpp.
// Menjalankan executable dengan input terskrip lalu memeriksa perilakunya.
// Test ini otomatis SKIP (lolos) selama main.cpp masih placeholder Hello World,
// dan langsung menguji menu begitu F1-08 diimplementasikan.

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
    const std::string inFile = "pareto_f108_in.txt";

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

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "SKIP F1-08: path executable tidak diberikan\n";
        return 0;
    }
    const std::string exe = argv[1];

    // Deteksi placeholder: selama main.cpp masih Hello World, lewati.
    int code = 0;
    std::string out = runWithInput(exe, "0\n", code);
    if (out.find("Hello, World!") != std::string::npos ||
        out.find("Project initialized") != std::string::npos) {
        std::cout << "SKIP F1-08: menu belum diimplementasikan (masih placeholder)\n";
        return 0;
    }

    int failures = 0;

    // 1. Tampilkan peta sebelum ada peta dimuat: harus memberi pesan, tidak crash.
    out = runWithInput(exe, "2\n0\n", code);
    if (code != 0) {
        std::cout << "FAIL: memilih '2' sebelum muat -> exit code " << code << "\n";
        ++failures;
    } else if (out.empty()) {
        std::cout << "FAIL: memilih '2' sebelum muat tidak memberi pesan\n";
        ++failures;
    }

    // 2. Muat peta valid lalu tampilkan: isi peta harus tercetak.
    out = runWithInput(exe, "1\nmaps/uji_a_lurus_10x6.txt\n2\n0\n", code);
    if (code != 0) {
        std::cout << "FAIL: muat + tampil -> exit code " << code << "\n";
        ++failures;
    } else if (out.find("#........#") == std::string::npos) {
        std::cout << "FAIL: baris peta tidak tercetak setelah muat + tampil\n";
        ++failures;
    }

    // 3. Salah ketik nama file: tidak crash, kembali ke menu, lalu keluar normal.
    out = runWithInput(exe, "1\nmaps/tidak_ada.txt\n0\n", code);
    if (code != 0) {
        std::cout << "FAIL: nama file salah -> exit code " << code << "\n";
        ++failures;
    }

    if (failures > 0) {
        std::cout << "=== " << failures << " skenario F1-08 GAGAL ===\n";
        return 1;
    }
    std::cout << "=== Semua test F1-08 lolos ===\n";
    return 0;
}

#else

int main() {
    std::cout << "SKIP F1-08: test integrasi hanya berjalan di POSIX\n";
    return 0;
}

#endif
