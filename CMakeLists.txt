cmake_minimum_required(VERSION 3.15)
project(ParetoDijkstra VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Default ke Debug supaya assert() pada test tetap aktif.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Aturan kode Fase 1: build dengan -Wall -Wextra tanpa warning.
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra)
endif()

# Source files
set(SOURCES
    src/main.cpp
    src/graph.cpp
    src/generator.cpp
    src/cost.cpp
    src/pareto.cpp
    src/dijkstra.cpp
    src/display.cpp
    src/json_export.cpp
    src/compare.cpp
    src/cli.cpp
    src/bruteforce.cpp
    src/selftest.cpp
    src/benchmark.cpp
)

# Main executable
add_executable(pareto-dijkstra ${SOURCES})
target_include_directories(pareto-dijkstra PRIVATE src)

# Salin binary ke root agar ./pareto-dijkstra dan ./paretopath (tautan)
# selalu memakai hasil build terbaru, bukan salinan lama.
add_custom_command(TARGET pareto-dijkstra POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:pareto-dijkstra>
            ${CMAKE_SOURCE_DIR}/pareto-dijkstra)

# Testing
enable_testing()

add_executable(test_f1_04 tests/test_f1_04.cpp src/graph.cpp)
target_include_directories(test_f1_04 PRIVATE src)
add_test(NAME test_f1_04 COMMAND test_f1_04)

add_executable(test_f1_05 tests/test_f1_05.cpp src/graph.cpp)
target_include_directories(test_f1_05 PRIVATE src)
add_test(NAME test_f1_05 COMMAND test_f1_05)

add_executable(test_loadmap tests/test_loadmap.cpp src/generator.cpp)
target_include_directories(test_loadmap PRIVATE src)
add_test(NAME test_loadmap COMMAND test_loadmap WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

add_executable(test_f1_07 tests/test_f1_07.cpp src/generator.cpp)
target_include_directories(test_f1_07 PRIVATE src)
add_test(NAME test_f1_07 COMMAND test_f1_07)

add_executable(test_f1_09 tests/test_f1_09.cpp src/generator.cpp src/graph.cpp)
target_include_directories(test_f1_09 PRIVATE src)
add_test(NAME test_f1_09 COMMAND test_f1_09 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F1-08: uji integrasi menu (menjalankan executable utama).
add_executable(test_f1_08 tests/test_f1_08.cpp)
target_include_directories(test_f1_08 PRIVATE src)
add_dependencies(test_f1_08 pareto-dijkstra)
add_test(NAME test_f1_08
         COMMAND test_f1_08 $<TARGET_FILE:pareto-dijkstra>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F1-10: verifikasi peta demo 100x100.
add_executable(test_f1_10 tests/test_f1_10.cpp src/generator.cpp)
target_include_directories(test_f1_10 PRIVATE src)
add_test(NAME test_f1_10 COMMAND test_f1_10 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F2-02: tujuh jenis kotak dan peta uji tiny_10x10.
add_executable(test_f2_02 tests/test_f2_02.cpp src/graph.cpp src/generator.cpp)
target_include_directories(test_f2_02 PRIVATE src)
add_test(NAME test_f2_02 COMMAND test_f2_02 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F2-03: operasi CostVector (zeroCost, addCost, getValue).
add_executable(test_f2_03 tests/test_f2_03.cpp src/cost.cpp)
target_include_directories(test_f2_03 PRIVATE src)
add_test(NAME test_f2_03 COMMAND test_f2_03)

# F2-04: relasi dominasi Pareto (dominates, weaklyDominates).
add_executable(test_f2_04 tests/test_f2_04.cpp src/cost.cpp)
target_include_directories(test_f2_04 PRIVATE src)
add_test(NAME test_f2_04 COMMAND test_f2_04)

# F2-05: buildGraph (GridMap menjadi Graph adjacency list).
add_executable(test_f2_05 tests/test_f2_05.cpp src/graph.cpp src/generator.cpp)
target_include_directories(test_f2_05 PRIVATE src)
add_test(NAME test_f2_05 COMMAND test_f2_05 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F2-06: printGraphInfo (ringkasan graf dan detail tetangga satu kotak).
add_executable(test_f2_06 tests/test_f2_06.cpp src/graph.cpp src/generator.cpp)
target_include_directories(test_f2_06 PRIVATE src)
add_test(NAME test_f2_06 COMMAND test_f2_06 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F2-07: dijkstraSingle (rute pembanding satu kriteria).
add_executable(test_f2_07 tests/test_f2_07.cpp src/dijkstra.cpp src/cost.cpp
               src/graph.cpp src/generator.cpp)
target_include_directories(test_f2_07 PRIVATE src)
add_test(NAME test_f2_07 COMMAND test_f2_07 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F2-08: Pareto Dijkstra (himpunan rute Pareto-optimal).
add_executable(test_f2_08 tests/test_f2_08.cpp src/pareto.cpp src/cost.cpp
               src/graph.cpp src/generator.cpp)
target_include_directories(test_f2_08 PRIVATE src)
add_test(NAME test_f2_08 COMMAND test_f2_08 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F2-10: assignNicknames (julukan otomatis tiap rute).
add_executable(test_f2_10 tests/test_f2_10.cpp src/pareto.cpp src/cost.cpp
               src/graph.cpp src/generator.cpp)
target_include_directories(test_f2_10 PRIVATE src)
add_test(NAME test_f2_10 COMMAND test_f2_10 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F2-11: countParetoOnlyRoutes (rute Pareto yang tidak ditemukan Dijkstra).
add_executable(test_f2_11 tests/test_f2_11.cpp src/pareto.cpp src/cost.cpp
               src/dijkstra.cpp src/graph.cpp src/generator.cpp)
target_include_directories(test_f2_11 PRIVATE src)
add_test(NAME test_f2_11 COMMAND test_f2_11 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F2-09: buildRoute (rekonstruksi jalur dari label).
add_executable(test_f2_09 tests/test_f2_09.cpp src/pareto.cpp src/cost.cpp)
target_include_directories(test_f2_09 PRIVATE src)
add_test(NAME test_f2_09 COMMAND test_f2_09)

# F2-12: uji integrasi menu pencarian (menjalankan executable utama).
add_executable(test_f2_12 tests/test_f2_12.cpp)
target_include_directories(test_f2_12 PRIVATE src)
add_dependencies(test_f2_12 pareto-dijkstra)
add_test(NAME test_f2_12
         COMMAND test_f2_12 $<TARGET_FILE:pareto-dijkstra>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F2-13: printRoutes (detail rute dan tabel ringkas di terminal).
add_executable(test_f2_13 tests/test_f2_13.cpp src/display.cpp src/pareto.cpp
               src/cost.cpp src/graph.cpp src/generator.cpp)
target_include_directories(test_f2_13 PRIVATE src)
add_test(NAME test_f2_13 COMMAND test_f2_13 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F2-15: tes end-to-end (tabel Bagian 4.6 + kasus tepi Bagian 4.7).
add_executable(test_f2_15 tests/test_f2_15.cpp src/pareto.cpp src/cost.cpp
               src/dijkstra.cpp src/graph.cpp src/generator.cpp)
target_include_directories(test_f2_15 PRIVATE src)
add_test(NAME test_f2_15 COMMAND test_f2_15 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F3-02: fungsi bantu JSON (escapeJson, costToJson, pathToJson).
add_executable(test_f3_02 tests/test_f3_02.cpp src/json_export.cpp src/compare.cpp
               src/pareto.cpp src/cost.cpp src/graph.cpp)
target_include_directories(test_f3_02 PRIVATE src)
add_test(NAME test_f3_02 COMMAND test_f3_02)

# F3-03: writeResultJson (menulis seluruh hasil pencarian ke file JSON).
add_executable(test_f3_03 tests/test_f3_03.cpp src/json_export.cpp src/compare.cpp
               src/pareto.cpp src/dijkstra.cpp src/cost.cpp src/graph.cpp src/generator.cpp)
target_include_directories(test_f3_03 PRIVATE src)
add_test(NAME test_f3_03 COMMAND test_f3_03 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F3-04: findMatchingRoute dan penghitungan paretoOnlyCount.
add_executable(test_f3_04 tests/test_f3_04.cpp src/compare.cpp src/pareto.cpp
               src/dijkstra.cpp src/cost.cpp src/graph.cpp src/generator.cpp)
target_include_directories(test_f3_04 PRIVATE src)
add_test(NAME test_f3_04 COMMAND test_f3_04 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F3-05: mode perintah CLI (parseArgs + validasi executable).
add_executable(test_f3_05 tests/test_f3_05.cpp src/cli.cpp)
target_include_directories(test_f3_05 PRIVATE src)
add_dependencies(test_f3_05 pareto-dijkstra)
add_test(NAME test_f3_05
         COMMAND test_f3_05 $<TARGET_FILE:pareto-dijkstra>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F3-06: menu "Cari rute dan ekspor JSON" (integrasi executable).
add_executable(test_f3_06 tests/test_f3_06.cpp)
target_include_directories(test_f3_06 PRIVATE src)
add_dependencies(test_f3_06 pareto-dijkstra)
add_test(NAME test_f3_06
         COMMAND test_f3_06 $<TARGET_FILE:pareto-dijkstra>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F3-07: validasi JSON hasil tiga skenario.
add_custom_target(test_f3_07 DEPENDS pareto-dijkstra)
add_test(NAME test_f3_07
         COMMAND ${CMAKE_SOURCE_DIR}/tools/verify_f3_07.sh
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F3-14: peta kedua dengan rute kompromi.
add_executable(test_f3_14 tests/test_f3_14.cpp src/pareto.cpp
               src/dijkstra.cpp src/cost.cpp src/graph.cpp src/generator.cpp
               src/compare.cpp)
target_include_directories(test_f3_14 PRIVATE src)
add_test(NAME test_f3_14 COMMAND test_f3_14 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F3-15: skrip end-to-end tiga skenario CLI sampai result.json.
add_custom_target(test_f3_15 DEPENDS pareto-dijkstra)
add_test(NAME test_f3_15
         COMMAND ${CMAKE_SOURCE_DIR}/tools/verify_f3_15.sh
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F4-11: peta uji Fase 4 valid, punya jalur (atau sengaja tidak), dan
# benchmark 20x20/50x50 merupakan potongan map_01 yang benar.
add_custom_target(test_f4_11 DEPENDS pareto-dijkstra)
add_test(NAME test_f4_11
         COMMAND ${CMAKE_SOURCE_DIR}/tools/verify_f4_11.sh
                 ${CMAKE_BINARY_DIR}/f4_11
                 $<TARGET_FILE:pareto-dijkstra>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F4-07: brute force DFS dibandingkan Pareto Dijkstra di peta kecil.
add_executable(test_f4_07 tests/test_f4_07.cpp src/bruteforce.cpp
               src/pareto.cpp src/dijkstra.cpp src/cost.cpp src/graph.cpp
               src/generator.cpp src/compare.cpp)
target_include_directories(test_f4_07 PRIVATE src)
add_test(NAME test_f4_07
         COMMAND test_f4_07
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F4-09: tes kasus tepi (awal=tujuan, terkurung rintangan, di rintangan/
# luar peta, biaya identik, dua area terpisah) dan CLI no_route.
add_executable(test_f4_09 tests/test_f4_09.cpp src/bruteforce.cpp
               src/pareto.cpp src/dijkstra.cpp src/cost.cpp src/graph.cpp
               src/generator.cpp src/compare.cpp)
target_include_directories(test_f4_09 PRIVATE src)
add_test(NAME test_f4_09
         COMMAND test_f4_09 $<TARGET_FILE:pareto-dijkstra>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F4-10: tabel pembanding Dijkstra vs Pareto per kriteria.
add_executable(test_f4_10 tests/test_f4_10.cpp src/compare.cpp
               src/pareto.cpp src/dijkstra.cpp src/cost.cpp src/graph.cpp)
target_include_directories(test_f4_10 PRIVATE src)
add_test(NAME test_f4_10
         COMMAND test_f4_10 $<TARGET_FILE:pareto-dijkstra>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F4-01: argumen CLI dengan format r,c dan validasi koordinat 0..99.
add_executable(test_f4_01 tests/test_f4_01.cpp src/cli.cpp)
target_include_directories(test_f4_01 PRIVATE src)
add_dependencies(test_f4_01 pareto-dijkstra)
add_test(NAME test_f4_01
         COMMAND test_f4_01 $<TARGET_FILE:pareto-dijkstra>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F4-02: keluaran JSON ke stdout yang bersih lewat --json.
add_executable(test_f4_02 tests/test_f4_02.cpp)
add_dependencies(test_f4_02 pareto-dijkstra)
add_test(NAME test_f4_02
         COMMAND test_f4_02 $<TARGET_FILE:pareto-dijkstra>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F4-03: server lokal dan endpoint /api/calculate.
add_test(NAME test_f4_03
         COMMAND python3 ${CMAKE_SOURCE_DIR}/tools/verify_f4_03.py
                 $<TARGET_FILE:pareto-dijkstra>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F4-14: bandingkan JSON API server dan CLI untuk 5 pasangan titik.
add_test(NAME test_f4_14
         COMMAND python3 ${CMAKE_SOURCE_DIR}/tools/verify_f4_14.py
                 $<TARGET_FILE:pareto-dijkstra>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F4-13: mode --test dengan PASS/FAIL dan exit code yang benar.
# Executable palsu dipakai untuk menguji jalur FAIL, bukan hanya kasus lulus.
add_executable(test_f4_13_fake tests/test_f4_13_fake.cpp)
add_executable(test_f4_13 tests/test_f4_13.cpp)
target_include_directories(test_f4_13 PRIVATE src)
add_dependencies(test_f4_13 pareto-dijkstra test_f4_13_fake)
add_test(NAME test_f4_13
         COMMAND test_f4_13 $<TARGET_FILE:pareto-dijkstra>
                 $<TARGET_FILE:test_f4_13_fake>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# F4-12: mode --bench dan validasi isi benchmark.csv.
add_executable(test_f4_12 tests/test_f4_12.cpp)
target_include_directories(test_f4_12 PRIVATE src)
add_dependencies(test_f4_12 pareto-dijkstra)
add_test(NAME test_f4_12
         COMMAND test_f4_12 $<TARGET_FILE:pareto-dijkstra>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# Target praktis: build lalu jalankan semua test sekaligus.
add_custom_target(check
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    DEPENDS pareto-dijkstra test_f1_04 test_f1_05 test_loadmap
            test_f1_07 test_f1_08 test_f1_09 test_f1_10
            test_f2_02 test_f2_03 test_f2_04 test_f2_05 test_f2_06 test_f2_07 test_f2_08 test_f2_09 test_f2_10
            test_f2_11 test_f2_12 test_f2_13 test_f2_15 test_f3_02 test_f3_03 test_f3_04 test_f3_05
            test_f3_06
            test_f3_07
            test_f3_14
            test_f3_15
            test_f4_11
            test_f4_07
            test_f4_09
            test_f4_10
            test_f4_01
            test_f4_02
            test_f4_13
            test_f4_12
            test_f4_14
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    USES_TERMINAL)