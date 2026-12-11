#pragma once

#include <string>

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
