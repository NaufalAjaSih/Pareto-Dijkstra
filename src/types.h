#pragma once

// TODO: Define struct CostVector, Label, Graph, dll#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <vector>

// ============================================================
// CostVector: menyimpan 4 kriteria biaya satu langkah
// ============================================================
struct CostVector {
  double distance; // km
  double time;     // menit
  double energy;   // Wh
  double cost;     // Rupiah
};

// ============================================================
// GridMap: merepresentasikan peta sebagai grid
// ============================================================
struct GridMap {
  int width;                      // jumlah kolom
  int height;                     // jumlah baris
  std::vector<std::string> cells; // cells[baris][kolom] = huruf kotak
};

// ============================================================
// Karakter resmi jenis kotak (DIKUNCI - F1-03)
// ============================================================
// # = Rintangan
// . = Jalan biasa
// T = Jalan tol
// A = Jalan arteri
// K = Jalan kampung
// S = Jalan tikus (sempit)
// U = Tanjakan

// ============================================================
// Bobot final per jenis kotak (DIKUNCI oleh Lead - F1-03)
// Asumsi tim. Harus disebutkan sebagai asumsi di laporan.
// ============================================================

// Jalan biasa (.)
const double COST_NORMAL_DISTANCE = 1.0;
const double COST_NORMAL_TIME = 1.5;
const double COST_NORMAL_ENERGY = 110.0;
const double COST_NORMAL_COST = 800.0;

// Jalan tol (T)
const double COST_TOLL_DISTANCE = 1.0;
const double COST_TOLL_TIME = 0.75;
const double COST_TOLL_ENERGY = 85.0;
const double COST_TOLL_COST = 1500.0;

// Jalan arteri (A)
const double COST_ARTERI_DISTANCE = 1.0;
const double COST_ARTERI_TIME = 1.0;
const double COST_ARTERI_ENERGY = 95.0;
const double COST_ARTERI_COST = 1100.0;

// Jalan kampung (K)
const double COST_KAMPUNG_DISTANCE = 1.0;
const double COST_KAMPUNG_TIME = 2.4;
const double COST_KAMPUNG_ENERGY = 130.0;
const double COST_KAMPUNG_COST = 700.0;

// Jalan tikus / sempit (S)
const double COST_TIKUS_DISTANCE = 1.0;
const double COST_TIKUS_TIME = 3.0;
const double COST_TIKUS_ENERGY = 150.0;
const double COST_TIKUS_COST = 600.0;

// Tanjakan (U)
const double COST_TANJAKAN_DISTANCE = 1.0;
const double COST_TANJAKAN_TIME = 2.0;
const double COST_TANJAKAN_ENERGY = 180.0;
const double COST_TANJAKAN_COST = 1000.0;

#endif // TYPES_H