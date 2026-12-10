#pragma once

#include <string>

// ---------- F3-05 ----------
// Membaca argumen mode perintah:
//   --map <file> --start <baris> <kolom> --goal <baris> <kolom> --out <file>
// Mengembalikan false bila argumen tidak ada (argc <= 1), kurang, duplikat,
// tidak dikenal, atau bukan bilangan bulat yang valid.
bool parseArgs(int argc, char* argv[], std::string& mapFile, int& sRow,
               int& sCol, int& gRow, int& gCol, std::string& outFile);
