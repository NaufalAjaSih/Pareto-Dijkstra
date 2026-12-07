#include "generator.h"
#include <fstream>
#include <iostream>
#include <sstream>

bool loadMap(const std::string& filename, GridMap& map) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "[loadMap] Error: File tidak ditemukan: " << filename << std::endl;
        return false;
    }

    // Baca lebar dan tinggi dari baris pertama
    std::string firstLine;
    if (!std::getline(file, firstLine)) {
        std::cerr << "[loadMap] Error: File kosong: " << filename << std::endl;
        return false;
    }

    std::stringstream ss(firstLine);
    int width, height;
    if (!(ss >> width >> height)) {
        std::cerr << "[loadMap] Error: Format header tidak valid (harus: lebar tinggi): " << filename << std::endl;
        return false;
    }

    // Validasi lebar dan tinggi
    if (width <= 0 || height <= 0) {
        std::cerr << "[loadMap] Error: Lebar atau tinggi tidak valid (<= 0): " << width << "x" << height << std::endl;
        return false;
    }

    // Baca tepat 'height' baris
    map.width = width;
    map.height = height;
    map.cells.clear();
    map.cells.reserve(height);

    std::string line;
    int row = 0;
    while (row < height && std::getline(file, line)) {
        // Hapus karakter carriage return jika ada (Windows line ending)
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        // Validasi panjang baris
        if (static_cast<int>(line.size()) != width) {
            std::cerr << "[loadMap] Error: Panjang baris " << (row + 1)
                      << " tidak sama dengan lebar (" << line.size() << " != " << width << "): " << filename << std::endl;
            return false;
        }

        // Validasi karakter (F2-02: tujuh jenis kotak, termasuk 'A' dan 'S')
        for (int col = 0; col < width; ++col) {
            char c = line[col];
            if (c != '#' && c != '.' && c != 'T' && c != 'K' && c != 'U' && c != 'A' && c != 'S') {
                std::cerr << "[loadMap] Error: Karakter tidak valid '" << c
                          << "' di baris " << (row + 1) << ", kolom " << (col + 1)
                          << " (hanya # . T K U A S): " << filename << std::endl;
                return false;
            }
        }

        map.cells.push_back(line);
        ++row;
    }

    // Validasi jumlah baris
    if (row < height) {
        std::cerr << "[loadMap] Error: Jumlah baris kurang (" << row << " < " << height << "): " << filename << std::endl;
        return false;
    }

    return true;
}

// ---------- F1-07 ----------
void printMap(const GridMap& map, std::ostream& os) {
    if (map.width <= 0 || map.height <= 0 || map.cells.empty()) {
        os << "(peta kosong)\n";
        return;
    }

    // Peta kecil dicetak persis seperti isi file (tanpa nomor).
    // Peta besar (mis. 100 x 100) diberi nomor kolom di atas dan nomor baris
    // di kiri supaya mudah dibaca di terminal.
    const int SMALL_MAP_MAX = 40;
    const bool isSmall = (map.width <= SMALL_MAP_MAX && map.height <= SMALL_MAP_MAX);

    if (isSmall) {
        for (const std::string& row : map.cells) {
            os << row << "\n";
        }
        return;
    }

    // lebar label nomor baris, mengikuti jumlah digit baris terakhir
    const int labelW = static_cast<int>(std::to_string(map.height - 1).size());

    // header nomor kolom (hanya digit terakhir agar sejajar)
    os << std::string(labelW, ' ') << " ";
    for (int col = 0; col < map.width; ++col) {
        os << (col % 10);
    }
    os << "\n";

    // isi peta
    for (int row = 0; row < map.height; ++row) {
        const std::string label = std::to_string(row);
        os << std::string(labelW - label.size(), ' ') << label << " ";
        if (row < static_cast<int>(map.cells.size())) {
            os << map.cells[row];
        }
        os << "\n";
    }
}