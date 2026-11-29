#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include "generator.h"

int main() {
    // ---- Peta kecil 12 x 6: harus tercetak persis seperti isi cells ----
    GridMap small;
    small.width = 12;
    small.height = 6;
    small.cells = {
        "############",
        "#..TTTTTT..#",
        "#.##....##.#",
        "#K#......#.#",
        "#KKKKKKKU..#",
        "############",
    };

    std::ostringstream ossSmall;
    printMap(small, ossSmall);

    std::string expected;
    for (const std::string& row : small.cells) {
        expected += row;
        expected += "\n";
    }
    assert(ossSmall.str() == expected);

    // ---- Peta kosong: memberi pesan, tidak crash ----
    GridMap empty;
    empty.width = 0;
    empty.height = 0;
    std::ostringstream ossEmpty;
    printMap(empty, ossEmpty);
    assert(!ossEmpty.str().empty());

    // ---- Peta besar 100 x 100: harus ada nomor baris dan kolom ----
    GridMap big;
    big.width = 100;
    big.height = 100;
    big.cells.assign(100, std::string(100, '.'));
    std::ostringstream ossBig;
    printMap(big, ossBig);
    const std::string out = ossBig.str();

    // 1 baris header kolom + 100 baris isi.
    int lines = 0;
    for (char ch : out) {
        if (ch == '\n') {
            ++lines;
        }
    }
    assert(lines == 101);

    // Baris isi terakhir diawali label nomor baris "99 ".
    assert(out.find("\n99 ") != std::string::npos);

    // ---- cells lebih pendek dari height: tidak boleh out-of-bounds ----
    GridMap shortMap;
    shortMap.width = 100;
    shortMap.height = 100;
    shortMap.cells.assign(2, std::string(100, '.'));
    std::ostringstream ossShort;
    printMap(shortMap, ossShort);  // cukup tidak crash

    std::cout << "Semua test F1-07 lolos\n";
    return 0;
}
