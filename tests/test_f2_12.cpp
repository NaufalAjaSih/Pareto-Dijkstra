// F2-12: uji integrasi menu "Cari rute" pada executable utama.
// Menjalankan program dengan input terskrip lalu memeriksa pesan validasi
// dan hasil pencarian.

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

static std::string runWithInput(const std::string& exe, const std::string& input,
                                int& exitCode) {
    exitCode = -1;
    const std::string inFile = "pareto_f212_in.txt";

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

static int failures = 0;

static void cek(const std::string& nama, bool kondisi) {
    if (!kondisi) {
        std::cout << "FAIL: " << nama << "\n";
        ++failures;
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "SKIP F2-12: path executable tidak diberikan\n";
        return 0;
    }
    const std::string exe = argv[1];
    int code = 0;
    std::string out;

    // 1. Menu cari rute sebelum peta dimuat.
    out = runWithInput(exe, "4\n0\n", code);
    cek("exit code saat peta belum dimuat", code == 0);
    cek("pesan peta belum dimuat",
        out.find("Peta belum dimuat") != std::string::npos);

    const std::string muatTiny = "1\nmaps/tiny_10x10.txt\n";

    // 2. Input bukan angka ditolak, program kembali ke menu.
    out = runWithInput(exe, muatTiny + "4\na\n0\n", code);
    cek("exit code input huruf", code == 0);
    cek("pesan input harus angka",
        out.find("Input harus berupa angka") != std::string::npos);

    // 3. Titik awal di luar peta.
    out = runWithInput(exe, muatTiny + "4\n99\n0\n0\n0\n0\n", code);
    cek("exit code titik awal luar peta", code == 0);
    cek("pesan titik awal luar peta",
        out.find("Titik awal di luar peta") != std::string::npos);

    // 4. Titik awal berupa rintangan.
    out = runWithInput(exe, muatTiny + "4\n0\n0\n4\n8\n0\n", code);
    cek("exit code titik awal rintangan", code == 0);
    cek("pesan titik awal rintangan",
        out.find("Titik awal adalah rintangan") != std::string::npos);

    // 5. Titik tujuan berupa rintangan.
    out = runWithInput(exe, muatTiny + "4\n4\n1\n0\n0\n0\n", code);
    cek("exit code titik tujuan rintangan", code == 0);
    cek("pesan titik tujuan rintangan",
        out.find("Titik tujuan adalah rintangan") != std::string::npos);

    // 6. Pencarian valid (4,1) -> (4,8): 3 rute + pembanding Dijkstra.
    out = runWithInput(exe, muatTiny + "4\n4\n1\n4\n8\n0\n", code);
    cek("exit code pencarian valid", code == 0);
    cek("julukan rute 1", out.find("Terpendek, Paling Hemat Energi") !=
                              std::string::npos);
    cek("julukan rute 2", out.find("Tercepat") != std::string::npos);
    cek("julukan rute 3", out.find("Termurah") != std::string::npos);
    cek("total biaya rute 2", out.find("Rp15800") != std::string::npos);
    cek("titik awal pengguna", out.find("Awal    : (4, 1)") != std::string::npos);
    cek("titik tujuan pengguna", out.find("Tujuan  : (4, 8)") != std::string::npos);
    cek("statistik pencarian", out.find("Statistik:") != std::string::npos);
    cek("tabel pembanding Dijkstra",
        out.find("Perbandingan Dijkstra Biasa") != std::string::npos);

    // 7. Tidak ada jalur pada peta terpisah.
    out = runWithInput(exe,
                       "1\nmaps/uji_c_terpisah_8x6.txt\n4\n1\n1\n1\n6\n0\n",
                       code);
    cek("exit code tanpa jalur", code == 0);
    cek("pesan tanpa jalur",
        out.find("Tidak ada rute untuk ditampilkan") != std::string::npos);

    // 8. Awal sama dengan tujuan: satu rute berisi satu kotak.
    out = runWithInput(exe, muatTiny + "4\n4\n1\n4\n1\n0\n", code);
    cek("exit code awal sama tujuan", code == 0);
    cek("satu rute awal=tujuan", out.find("Rute 1 dari 1") != std::string::npos);

    if (failures > 0) {
        std::cout << "=== " << failures << " skenario F2-12 GAGAL ===\n";
        return 1;
    }
    std::cout << "=== Semua test F2-12 lolos ===\n";
    return 0;
}

#else

int main() {
    std::cout << "SKIP F2-12: test integrasi hanya berjalan di POSIX\n";
    return 0;
}

#endif
