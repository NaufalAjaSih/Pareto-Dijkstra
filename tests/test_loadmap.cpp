#include "generator.h"
#include <iostream>
#include <string>

// F1-06: uji loadMap untuk kasus valid dan semua kasus rusak yang diwajibkan.
// Mengembalikan exit code != 0 bila ada satu saja kasus yang tidak sesuai.

static int failures = 0;

static void testLoadMap(const std::string& filename, bool expectedSuccess,
                        const std::string& testName) {
    GridMap map;
    const bool result = loadMap(filename, map);
    const bool pass = (result == expectedSuccess);
    if (!pass) {
        ++failures;
    }

    std::cout << "Test: " << testName << "\n";
    std::cout << "  File     : " << filename << "\n";
    std::cout << "  Expected : " << (expectedSuccess ? "SUCCESS" : "FAIL") << "\n";
    std::cout << "  Got      : " << (result ? "SUCCESS" : "FAIL") << "\n";
    if (result) {
        std::cout << "  Map size : " << map.width << "x" << map.height
                  << " (" << map.cells.size() << " baris)\n";
    }
    std::cout << "  " << (pass ? "PASS" : "FAIL") << "\n\n";
}

int main() {
    std::cout << "=== Testing loadMap (F1-06) ===\n\n";

    // ---- Kasus valid ----
    testLoadMap("maps/map_12x6_valid.txt", true, "Peta valid 12x6");
    testLoadMap("maps/map_01_with_header.txt", true, "Peta valid 100x100");
    testLoadMap("maps/uji_a_lurus_10x6.txt", true, "Peta uji F1-09 (a)");
    testLoadMap("maps/uji_b_dua_jalur_10x7.txt", true, "Peta uji F1-09 (b)");
    testLoadMap("maps/uji_c_terpisah_8x6.txt", true, "Peta uji F1-09 (c)");

    // ---- Kasus rusak yang diwajibkan spec ----
    testLoadMap("maps/tidak_ada.txt", false, "File tidak ada");
    testLoadMap("maps/map_corrupt_empty.txt", false, "File kosong");
    testLoadMap("maps/map_corrupt_bad_header.txt", false, "Header bukan angka");
    testLoadMap("maps/map_corrupt_invalid_dim.txt", false, "Lebar/tinggi <= 0");
    testLoadMap("maps/map_corrupt_few_rows.txt", false, "Jumlah baris kurang");
    testLoadMap("maps/map_corrupt_row_len.txt", false, "Panjang baris != lebar");
    testLoadMap("maps/map_corrupt_invalid_char.txt", false, "Karakter tidak valid");

    if (failures > 0) {
        std::cout << "=== " << failures << " test GAGAL ===\n";
        return 1;
    }
    std::cout << "=== Semua test F1-06 lolos ===\n";
    return 0;
}
