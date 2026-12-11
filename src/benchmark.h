#pragma once

#include <string>

// ---------- F4-12 ----------
// Jalankan benchmark Pareto Dijkstra pada peta 20x20, 50x50, dan 100x100.
// Tiap skenario diulang 5 kali dan waktunya dirata-rata, lalu hasilnya ditulis
// ke file CSV. Mengembalikan true bila seluruh skenario berhasil.
bool runBenchmark(const std::string& outputFile);
