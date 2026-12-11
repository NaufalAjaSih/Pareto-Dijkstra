// Executable palsu untuk menguji jalur FAIL test_f4_13.
// Program ini sengaja melaksanakan --test dengan hasil FAIL dan exit non-nol.

#include <iostream>

int main() {
  std::cout << "=== Self Test Fase 4 ===\n";
  std::cout << "[FAIL] simulasi kegagalan\n";
  std::cout << "\nRingkasan: 0 PASS, 1 FAIL, 0 SKIP\n";
  return 1;
}