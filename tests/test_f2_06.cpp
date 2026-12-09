#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

#include "generator.h"
#include "graph.h"

static int countSubstring(const std::string& text, const std::string& needle) {
    int count = 0;
    std::string::size_type pos = 0;
    while ((pos = text.find(needle, pos)) != std::string::npos) {
        ++count;
        pos += needle.size();
    }
    return count;
}

int main() {
    GridMap map;
    assert(loadMap("maps/tiny_10x10.txt", map));

    Graph graph;
    buildGraph(map, graph);

    // ---- Ringkasan graf dan detail kotak id 41 ----
    std::ostringstream out;
    printGraphInfo(map, graph, 41, out);
    const std::string info = out.str();

    assert(info.find("Jumlah simpul jalan : 38") != std::string::npos);
    assert(info.find("Jumlah edge         : 80") != std::string::npos);

    // Tiga tetangga id 41 beserta jenis dan harganya.
    assert(info.find("id 31") != std::string::npos);
    assert(info.find("id 42") != std::string::npos);
    assert(info.find("id 51") != std::string::npos);
    assert(countSubstring(info, "  id ") == 3);

    assert(info.find("'T'") != std::string::npos); // id 31 tol
    assert(info.find("'A'") != std::string::npos); // id 42 arteri
    assert(info.find("'S'") != std::string::npos); // id 51 jalan tikus
    assert(info.find("Rp1500") != std::string::npos); // biaya tol
    assert(info.find("Rp1100") != std::string::npos); // biaya arteri
    assert(info.find("Rp600") != std::string::npos);  // biaya tikus

    // ---- Rintangan: tidak punya tetangga ----
    std::ostringstream outRintangan;
    printGraphInfo(map, graph, 0, outRintangan);
    assert(outRintangan.str().find("Rintangan tidak punya tetangga") !=
           std::string::npos);

    // ---- Id di luar rentang: pesan jelas, bukan crash ----
    std::ostringstream outInvalid;
    printGraphInfo(map, graph, 999, outInvalid);
    assert(outInvalid.str().find("tidak valid") != std::string::npos);

    std::cout << "Semua test F2-06 lolos\n";
    return 0;
}
