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

// ---------- F2-10 ----------
// Beri julukan otomatis pada tiap rute: nilai terkecil di jarak -> "Terpendek",
// waktu -> "Tercepat", energi -> "Paling Hemat Energi", biaya -> "Termurah".
// Beberapa julukan digabung dengan koma mengikuti urutan kriteria. Rute yang
// tidak terbaik di kriteria mana pun diberi "Seimbang".
// Nilai yang sama (dalam toleransi EPSILON) membuat semua pemiliknya mendapat
// julukan tersebut. Daftar kosong tidak melakukan apa-apa.
void assignNicknames(std::vector<RouteResult>& routes);

// ---------- F2-11 ----------
// Hitung berapa rute Pareto yang TIDAK ditemukan oleh Dijkstra biasa.
// Sebuah rute dihitung bila vektor biayanya (4 kriteria) tidak sama dengan
// satupun rute pembanding, memakai toleransi EPSILON. Daftar kosong -> 0.
int countParetoOnlyRoutes(const std::vector<RouteResult>& pareto,
                          const std::vector<RouteResult>& singles);
