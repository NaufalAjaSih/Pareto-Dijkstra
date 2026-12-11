#pragma once

#include <string>

// Mengubah teks "baris,kolom" menjadi dua koordinat. Diterima bentuk "r,c"
// dengan dua integer valid. Diterapkan di cli.cpp dan dipakai bersama oleh
// mode normal dan mode --compare.
bool parsePoint(const char* text, int& row, int& col);

// Membaca titik untuk --start/--goal. Diterima bentuk "r,c" (satu argumen)
// atau "r" "c" (dua argumen). `index` menunjuk pada flag; setelah balik,
// menunjuk pada argumen terakhir yang sudah dikonsumsi.
bool readPointArg(int argc, char* argv[], int& index, int& row, int& col);

// ---------- F3-05 ----------
// Membaca argumen mode perintah:
//   --map <file> --start <baris> <kolom> --goal <baris> <kolom> --out <file>
// Batas awal/tujuan juga bisa ditulis sebagai satu argumen "baris,kolom",
// misalnya --start 4,1. Koordinat wajib berada pada rentang 0..99.
// Mengembalikan false bila argumen tidak ada (argc <= 1), kurang, duplikat,
// tidak dikenal, atau bukan bilangan bulat yang valid.
bool parseArgs(int argc, char* argv[], std::string& mapFile, int& sRow,
               int& sCol, int& gRow, int& gCol, std::string& outFile);

// ---------- F4-02 ----------
// Versi dengan opsi --json. --out tidak wajib bila --json dipakai; JSON
// dicetak ke stdout. Koordinat tetap wajib 0..99 dan mendukung r,c.
bool parseArgs(int argc, char* argv[], std::string& mapFile, int& sRow,
               int& sCol, int& gRow, int& gCol, std::string& outFile,
               bool& json);
