#pragma once

#include <string>
#include <vector>

#include "types.h"

// ---------- F3-02 ----------
// Loloskan karakter khusus JSON pada teks (kutip ganda, garis miring balik,
// dan karakter kontrol) agar aman disisipkan ke dalam string JSON.
std::string escapeJson(const std::string& text);

// Ubah CostVector menjadi objek JSON:
// {"distance":..,"time":..,"energy":..,"cost":..}
std::string costToJson(const CostVector& c);

// Ubah daftar id kotak menjadi array koordinat JSON [[baris,kolom],...]
// memakai idToCell. Daftar kosong menghasilkan "[]".
std::string pathToJson(const GridMap& map, const std::vector<int>& path);

// ---------- F3-03 ----------
// Tulis seluruh hasil pencarian ke file JSON sesuai kontrak Fase 3.
// Mengembalikan false bila file gagal dibuka atau ditulis.
bool writeResultJson(const std::string& filename, const GridMap& map,
                     const std::string& mapFile, int startId, int goalId,
                     const std::vector<RouteResult>& routes,
                     const std::vector<RouteResult>& singles,
                     const SearchStats& stats);

// ---------- F4-02 ----------
// Bangun teks JSON hasil pencarian; isinya sama dengan result.json.
std::string buildResultJson(const GridMap& map, const std::string& mapFile,
                           int startId, int goalId,
                           const std::vector<RouteResult>& routes,
                           const std::vector<RouteResult>& singles,
                           const SearchStats& stats);

// Tulis teks JSON ke file. Mengembalikan false bila file gagal dibuka/ditulis.
bool writeJsonString(const std::string& filename, const std::string& json);
