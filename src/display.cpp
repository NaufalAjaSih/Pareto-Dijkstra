#include "display.h"

#include <cstddef>
#include <iomanip>
#include <string>

#include "graph.h"

// Cetak jalur sebagai deretan id. Jalur panjang diringkas (awal + akhir)
// supaya keluaran terminal tetap terbaca.
static void printPath(const std::vector<int>& path, std::ostream& os) {
    if (path.empty()) {
        os << "(kosong)";
        return;
    }

    // Jalur pendek dicetak utuh.
    const std::size_t batasUtuh = 20;
    if (path.size() <= batasUtuh) {
        for (std::size_t i = 0; i < path.size(); ++i) {
            if (i > 0) {
                os << " -> ";
            }
            os << path[i];
        }
        return;
    }

    // Jalur panjang: 10 kotak pertama, elipsis, lalu 5 kotak terakhir.
    const std::size_t awal = 10;
    const std::size_t akhir = 5;
    for (std::size_t i = 0; i < awal; ++i) {
        if (i > 0) {
            os << " -> ";
        }
        os << path[i];
    }
    os << " -> ... -> ";
    for (std::size_t i = path.size() - akhir; i < path.size(); ++i) {
        if (i > path.size() - akhir) {
            os << " -> ";
        }
        os << path[i];
    }
}

void printRoutes(const GridMap& map, const std::vector<RouteResult>& routes,
                 std::ostream& os) {
    os << "=== Hasil Pencarian Rute ===\n";

    if (routes.empty()) {
        os << "Tidak ada rute untuk ditampilkan.\n";
        return;
    }

    // ---------- Detail tiap rute ----------
    for (std::size_t i = 0; i < routes.size(); ++i) {
        const RouteResult& route = routes[i];
        // Jumlah langkah = banyak edge yang dilalui (kotak awal tidak dihitung).
        const std::size_t langkah =
            route.path.empty() ? 0 : route.path.size() - 1;

        os << "\nRute " << (i + 1) << " dari " << routes.size() << "\n";
        os << "  Julukan : "
           << (route.nickname.empty() ? "(tanpa julukan)" : route.nickname)
           << "\n";
        os << "  Langkah : " << langkah << "\n";
        os << "  Jarak   : " << route.totalCost.distance << " km\n";
        os << "  Waktu   : " << route.totalCost.time << " menit\n";
        os << "  Energi  : " << route.totalCost.energy << " Wh\n";
        os << "  Biaya   : Rp" << route.totalCost.cost << "\n";

        if (!route.path.empty()) {
            int startRow = -1;
            int startCol = -1;
            int goalRow = -1;
            int goalCol = -1;
            idToCell(map, route.path.front(), startRow, startCol);
            idToCell(map, route.path.back(), goalRow, goalCol);

            os << "  Awal    : (" << startRow << ", " << startCol << ")\n";
            os << "  Tujuan  : (" << goalRow << ", " << goalCol << ")\n";
        }

        os << "  Jalur   : ";
        printPath(route.path, os);
        os << "\n";
    }

    // ---------- Tabel ringkas ----------
    os << "\n=== Ringkasan Rute ===\n";
    os << std::left << std::setw(3) << "No"
       << " " << std::setw(30) << "Julukan"
       << " " << std::right << std::setw(7) << "Langkah"
       << " " << std::setw(10) << "Jarak(km)"
       << " " << std::setw(11) << "Waktu(mnt)"
       << " " << std::setw(11) << "Energi(Wh)"
       << " " << std::setw(10) << "Biaya(Rp)" << "\n";

    for (std::size_t i = 0; i < routes.size(); ++i) {
        const RouteResult& route = routes[i];
        const std::string nickname =
            route.nickname.empty() ? "(tanpa julukan)" : route.nickname;
        const std::size_t langkah =
            route.path.empty() ? 0 : route.path.size() - 1;

        os << std::left << std::setw(3) << (i + 1)
           << " " << std::setw(30) << nickname
           << " " << std::right << std::setw(7) << langkah
           << " " << std::setw(10) << route.totalCost.distance
           << " " << std::setw(11) << route.totalCost.time
           << " " << std::setw(11) << route.totalCost.energy
           << " " << std::setw(10) << route.totalCost.cost << "\n";
    }
}
