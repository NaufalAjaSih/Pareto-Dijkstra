#include "generator.h"
#include <iostream>

void testLoadMap(const std::string& filename, bool expectedSuccess, const std::string& testName) {
    GridMap map;
    bool result = loadMap(filename, map);
    std::cout << "Test: " << testName << std::endl;
    std::cout << "  File: " << filename << std::endl;
    std::cout << "  Expected: " << (expectedSuccess ? "SUCCESS" : "FAIL") << std::endl;
    std::cout << "  Got:      " << (result ? "SUCCESS" : "FAIL") << std::endl;
    if (result) {
        std::cout << "  Map size: " << map.width << "x" << map.height << " (" << map.cells.size() << " rows)" << std::endl;
    }
    std::cout << "  " << (result == expectedSuccess ? "PASS" : "FAIL") << std::endl;
    std::cout << std::endl;
}

int main() {
    std::cout << "=== Testing loadMap Function ===" << std::endl << std::endl;

    // Test 1: Valid 12x6 map
    testLoadMap("maps/map_12x6_valid.txt", true, "Valid 12x6 map");

    // Test 2: Valid 100x100 map with header
    testLoadMap("maps/map_01_with_header.txt", true, "Valid 100x100 map (with header)");

    // Test 3: File not found
    testLoadMap("maps/nonexistent.txt", false, "File not found");

    // Test 4: Invalid dimensions (zero)
    testLoadMap("maps/map_corrupt_invalid_dim.txt", false, "Invalid dimensions (zero width)");

    // Test 5: Not enough rows
    testLoadMap("maps/map_corrupt_few_rows.txt", false, "Not enough rows");

    // Test 6: Row length mismatch
    testLoadMap("maps/map_corrupt_row_len.txt", false, "Row length mismatch");

    // Test 7: Invalid character
    testLoadMap("maps/map_corrupt_invalid_char.txt", false, "Invalid character (X)");

    std::cout << "=== All Tests Complete ===" << std::endl;
    return 0;
}