#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "json_export.h"

int main() {
  // 1. escapeJson: teks biasa dan kosong
  assert(escapeJson("") == "");
  assert(escapeJson("Tercepat") == "Tercepat");
  assert(escapeJson("Terpendek, Paling Hemat Energi") ==
         "Terpendek, Paling Hemat Energi");

  // 2. escapeJson: kutip ganda dan garis miring balik
  assert(escapeJson("a\"b\\c") == "a\\\"b\\\\c");
  assert(escapeJson("C:\\maps\\\"demo\".txt") ==
         "C:\\\\maps\\\\\\\"demo\\\".txt");

  // 3. escapeJson: karakter kontrol (newline, tab, dan kontrol ASCII < 0x20)
  assert(escapeJson("baris1\nbaris2\r\t\\") == "baris1\\nbaris2\\r\\t\\\\");
  const std::string ctrl(1, '\x01');
  assert(escapeJson(ctrl) == "\\u0001");

  // 4. costToJson: angka bulat, desimal, dan nol
  const CostVector c1 = {7.0, 10.5, 935.0, 7100.0};
  assert(costToJson(c1) ==
         "{\"distance\":7,\"time\":10.5,\"energy\":935,\"cost\":7100}");

  const CostVector cZero = {-0.0, 0.75, 0.0, 15800.0};
  assert(costToJson(cZero) ==
         "{\"distance\":0,\"time\":0.75,\"energy\":0,\"cost\":15800}");

  // Nilai besar dan penjumlahan 2.4 * 3 tetap terbaca rapi tanpa notasi ilmiah.
  const CostVector cLarge = {120.0, 2.4 + 2.4 + 2.4, 15000.0, 1500000.0};
  assert(costToJson(cLarge) ==
         "{\"distance\":120,\"time\":7.2,\"energy\":15000,\"cost\":1500000}");

  // 5. pathToJson: contoh kartu F3-02 (peta lebar 10, id 41 dan 42 -> [[4,1],[4,2]])
  GridMap map10;
  map10.width = 10;
  map10.height = 10;
  map10.cells.assign(10, std::string(10, '.'));

  assert(pathToJson(map10, {41, 42}) == "[[4,1],[4,2]]");
  assert(pathToJson(map10, {}) == "[]");
  assert(pathToJson(map10, {0}) == "[[0,0]]");

  // Peta persegi panjang (lebar 8, tinggi 6)
  GridMap map8x6;
  map8x6.width = 8;
  map8x6.height = 6;
  map8x6.cells.assign(6, std::string(8, '.'));
  assert(pathToJson(map8x6, {9, 10, 14}) == "[[1,1],[1,2],[1,6]]");

  std::cout << "Semua test F3-02 lolos\n";
  return 0;
}
