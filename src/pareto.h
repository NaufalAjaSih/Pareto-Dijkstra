#pragma once

#include <vector>

#include "types.h"

// ---------- F2-09 ----------
// Bangun rute lengkap dari satu label: mulai dari label tujuan, ikuti
// parentLabel mundur sampai -1, kumpulkan nodeId, lalu balik urutannya.
// Mengembalikan rute dengan path kosong bila labelIndex tidak valid atau
// rantai induknya rusak/melingkar.
RouteResult buildRoute(const std::vector<Label>& pool, int labelIndex);

// ---------- F2-08 ----------
// Pareto Dijkstra: cari semua rute Pareto-optimal dari startId ke goalId.
// Penyaringan dominasi terjadi sambil menjelajah (bukan cari semua dulu).
// Rute hasil selalu terurut naik secara leksikografis menurut
// (jarak, waktu, energi, biaya). Daftar kosong berarti tidak ada rute.
//
// Catatan: fungsi ini hanya memeriksa id di dalam rentang graf. Pemeriksaan
// "kotak rintangan" dilakukan pemanggil memakai isWalkable(GridMap).
std::vector<RouteResult> paretoDijkstra(const Graph& g, int startId,
                                        int goalId, SearchStats& stats);
