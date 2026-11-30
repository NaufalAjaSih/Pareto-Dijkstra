#!/usr/bin/env node
"use strict";

/**
 * tools/export_map.js
 *
 * Menerjemahkan peta 100×100 dari generator desain web (seed 20261124)
 * ke dalam file teks maps/map_01.txt sesuai spesifikasi F1-10 & src/types.h.
 */

const fs = require("fs");
const path = require("path");
const vm = require("vm");

const rootDir = path.resolve(__dirname, "..");
const appJsPath = path.join(rootDir, "web", "app.js");
const outMapPath = path.join(rootDir, "maps", "map_01.txt");

if (!fs.existsSync(appJsPath)) {
  console.error("Error: web/app.js tidak ditemukan di", appJsPath);
  process.exit(1);
}

const code = fs.readFileSync(appJsPath, "utf8");
const endMarker = "/* ─────────────────────────── KANVAS";
const cutIdx = code.indexOf(endMarker);
if (cutIdx === -1) {
  console.error("Error: Penanda batas logika peta tidak ditemukan di web/app.js");
  process.exit(1);
}

const script = code.substring(0, cutIdx);

const sandbox = {
  document: {
    getElementById: () => ({ getContext: () => ({}) }),
    querySelector: () => ({}),
  },
  window: {},
  console,
};

vm.createContext(sandbox);
const result = vm.runInContext(
  script +
    "\ngenerateCity(); buildCellTypes(); ({ cells: map.cells, width: map.width, height: map.height, counts: Object.fromEntries(map.counts), roadCount: map.roadCount });",
  sandbox
);

const { cells, width, height, counts, roadCount } = result;

if (width !== 100 || height !== 100 || cells.length !== 10000) {
  console.error(`Error: Dimensi peta ${width}x${height} (total ${cells.length} sel), diharapkan 100x100.`);
  process.exit(1);
}

const lines = [];
for (let y = 0; y < height; y++) {
  const row = cells.slice(y * width, (y + 1) * width).join("");
  lines.push(row);
}

const mapsDir = path.dirname(outMapPath);
if (!fs.existsSync(mapsDir)) {
  fs.mkdirSync(mapsDir, { recursive: true });
}

// Baris pertama = header "<lebar> <tinggi>" sesuai spesifikasi Bagian 4.1.
fs.writeFileSync(outMapPath, `${width} ${height}\n` + lines.join("\n") + "\n", "utf8");

console.log("=== Ekspor Peta maps/map_01.txt Berhasil ===");
console.log(`Dimensi         : ${width} × ${height} (${lines.length} baris)`);
console.log(`Dapat dilalui   : ${roadCount} sel`);
console.log(`Rintangan       : ${counts["#"]} sel (${((counts["#"] / 10000) * 100).toFixed(2)}%)`);
console.log("Distribusi Tipe :");
for (const [ch, count] of Object.entries(counts)) {
  console.log(`  ${ch} : ${String(count).padStart(5, " ")} sel (${((count / 10000) * 100).toFixed(2)}%)`);
}
console.log(`Tersimpan di    : ${outMapPath}`);
