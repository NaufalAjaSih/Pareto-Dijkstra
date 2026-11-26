#pragma once

#include "types.h"
#include <string>

// Memuat peta dari file teks ke struct GridMap.
// Format file:
//   baris 1: <lebar> <tinggi> (dua integer dipisah spasi)
//   baris 2..tinggi+1: tepat <tinggi> baris, masing-masing panjang <lebar> karakter
// Karakter valid: # . T K U A S
// Mengembalikan true jika berhasil, false jika gagal (pesan error dicetak ke stderr).
bool loadMap(const std::string& filename, GridMap& map);