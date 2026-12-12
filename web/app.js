"use strict";

/* ══════════════════════════════════════════════════════════════
   PARETOPATH — Peta fiktif Pareto Dijkstra
   F1-11 :: shell UI, kanvas responsif, panel, dan tema
   F1-12 :: peta 100×100 hasil generator desain (seed 20261124)
   F1-13 :: legenda bobot, informasi peta, dan detail sel
   F3-08 :: muat result.json, validasi bentuk, peringatan peta tidak cocok
   F3-09 :: pilih titik awal/tujuan di peta dan perintah siap salin
   F3-10 :: tabel rute dari result.json dan sorot jalur biru
   F3-11 :: perbandingan Dijkstra (singles) & statistik pencarian
   Peta  :: otomatis dimuat dari maps/map_01.txt saat halaman dibuka
   Lapis  :: jalan, kemacetan, marka, zebra, rambu & lampu
   Rute pada panel diisi dari result.json (bukan dummy).
   ══════════════════════════════════════════════════════════════ */

const CELL_METERS = 10;
const MAP_SIZE = 100;

/* Jenis kotak mengikuti src/types.h */
const CELL_TYPES = {
  "#": {
    char: "#", label: "Rintangan", light: "#d8d0bf", dark: "#3b3b45",
    weight: null,
  },
  ".": {
    char: ".", label: "Jalan biasa", light: "#fbf9f2", dark: "#59606f",
    weight: [1.0, 1.5, 110, 800],
  },
  "T": {
    char: "T", label: "Jalan tol", light: "#f4c66d", dark: "#a07b35",
    weight: [1.0, 0.75, 85, 1500],
  },
  "A": {
    char: "A", label: "Jalan arteri", light: "#93c9a5", dark: "#2f7a57",
    weight: [1.0, 1.0, 95, 1100],
  },
  "K": {
    char: "K", label: "Jalan kampung", light: "#a8c0de", dark: "#3c5f85",
    weight: [1.0, 2.4, 130, 700],
  },
  "S": {
    char: "S", label: "Jalan tikus", light: "#c9aee3", dark: "#6c4f87",
    weight: [1.0, 3.0, 150, 600],
  },
  "U": {
    char: "U", label: "Tanjakan", light: "#e8a7a7", dark: "#8a4f55",
    weight: [1.0, 2.0, 180, 1000],
  },
};

const CELL_ORDER = ["#", ".", "T", "A", "K", "S", "U"];
const UNKNOWN_TYPE = {
  char: "?", label: "Tidak dikenal", light: "#cfc6b4", dark: "#2a2b31",
  weight: null,
};

/* ─────────────────────────── KONFIGURASI DESAIN ─────────────── */
const CONFIG = {
  seed: 20261124,
  grid: { size: MAP_SIZE, cellMeters: CELL_METERS },
  layers: {
    roads: true,
    congestion: true,
    markings: true,
    crosswalks: true,
    signs: true,
    lights: true,
    grid: true,
    cellTypes: false,
  },
  colors: {
    ground: "#EDE6D8",
    water: "#A6D3E8",
    waterLine: "#B7DBEC",
    park: ["#9CCB8E", "#96C488", "#A2D195"],
    parkTree: "#6FA468",
    zone: [
      null,
      "rgba(243,224,190,.55)",
      "rgba(216,225,242,.65)",
      "rgba(226,219,206,.80)",
    ],
    industrialHatch: "rgba(160,150,130,.28)",
    buildings: [
      ["#e3dccd", "#ddd5c4", "#e8e1d3"],
      ["#e7d9bf", "#e2d2b4", "#ecdfc9"],
      ["#dfe3ee", "#d7dcea", "#e4e7f2"],
      ["#ded7c9", "#d8d0bf", "#e3ddcf"],
    ],
    traffic: [[47, 168, 114], [232, 179, 60], [226, 73, 59]],
  },
  roadClasses: [
    { casing: "#c8bda6", fill: "#ffffff", casingWidth: 1.34, fillWidth: 1.06, trafficWidth: 0.60 },
    { casing: "#cdc3ad", fill: "#fbf9f2", casingWidth: 0.94, fillWidth: 0.70, trafficWidth: 0.42 },
    { casing: "#d3cbb8", fill: "#f2edde", casingWidth: 0.46, fillWidth: 0.30, trafficWidth: 0.22 },
  ],
  furniture: {
    markingColor: "rgba(255,255,255,.85)",
    crosswalkColor: "rgba(255,255,255,.90)",
    signFill: "#ffffff",
    signRing: "#d93a2f",
    signText: "#2b2b2b",
    lightBox: "rgba(11,20,27,.88)",
    lightBoxStroke: "rgba(220,232,230,.55)",
    lightRed: "#ff5a4e",
    lightAmber: "#ffc14d",
    lightGreen: "#39d98a",
    gridLine: "rgba(11,20,27,.16)",
    gridBorder: "rgba(11,20,27,.22)",
  },
};

const ROAD_CLASSES = CONFIG.roadClasses;
const ROAD_PASSES = [
  { colorKey: "casing", widthKey: "casingWidth" },
  { colorKey: "fill", widthKey: "fillWidth" },
];
const ROAD_CLASS_LABELS = ["Arteri", "Kolektor", "Jalan tikus"];
const ZONE_LABELS = ["Luar", "Perumahan", "Komersial", "Industri"];

/* Kontrol lapisan peta — sama dengan desain */
const LAYER_CONTROLS = [
  {
    key: "roads",
    label: "Jalan",
    meta: "Arteri · kolektor · tikus",
    icon: '<path d="M6 21 9 3h6l3 18"/><path d="M10 8h4M9.5 12.5h5M9 17h6"/>',
  },
  {
    key: "congestion",
    label: "Kemacetan",
    meta: "Kepadatan lalu lintas",
    icon: '<path d="M5 16h14l-1.2-4.6A2 2 0 0 0 15.9 10H8.1a2 2 0 0 0-1.9 1.4L5 16Z"/><path d="M7 16v3M17 16v3"/><circle cx="8.5" cy="13.2" r=".7"/><circle cx="15.5" cy="13.2" r=".7"/>',
  },
  {
    key: "markings",
    label: "Marka jalan",
    meta: "Garis tengah jalan",
    icon: '<path d="M12 3v18" stroke-dasharray="3 3"/>',
  },
  {
    key: "crosswalks",
    label: "Zebra cross",
    meta: "Zebra penyeberangan",
    icon: '<path d="M4 6h16M4 10h16M4 14h16M4 18h16"/>',
  },
  {
    key: "signs",
    label: "Rambu 30",
    meta: "Batas zona perumahan",
    icon: '<circle cx="12" cy="12" r="8"/><text x="12" y="15" text-anchor="middle" font-size="7.5" font-family="Outfit, sans-serif" font-weight="600" fill="currentColor" stroke="none">30</text>',
  },
  {
    key: "lights",
    label: "Lampu lalu lintas",
    meta: "Simpang arteri",
    icon: '<rect x="8" y="3" width="8" height="18" rx="3"/><circle cx="12" cy="8" r="1.2" fill="currentColor" stroke="none"/><circle cx="12" cy="12" r="1.2" fill="currentColor" stroke="none"/><circle cx="12" cy="16" r="1.2" fill="currentColor" stroke="none"/>',
  },
  {
    key: "grid",
    label: "Grid 10×10",
    meta: "Bantu baca 10 sel",
    icon: '<rect x="4" y="4" width="16" height="16" rx="2"/><path d="M4 9.3h16M4 14.7h16M9.3 4v16M14.7 4v16"/>',
  },
  {
    key: "cellTypes",
    label: "Warna jenis kotak",
    meta: "Visualisasi types.h (T, A, K, S, U, .)",
    icon: '<rect x="4" y="4" width="7" height="7" rx="1.5" fill="currentColor"/><rect x="13" y="4" width="7" height="7" rx="1.5" stroke="currentColor"/><rect x="4" y="13" width="7" height="7" rx="1.5" stroke="currentColor"/><rect x="13" y="13" width="7" height="7" rx="1.5" fill="currentColor"/>',
  },
];

/* Palet peta — light & dark, disalin dari desain */
const MAP_PALETTE = {
  light: {
    ground: "#EDE6D8",
    water: "#A6D3E8",
    waterLine: "#B7DBEC",
    park: ["#9CCB8E", "#96C488", "#A2D195"],
    parkTree: "#6FA468",
    zone: [
      null,
      "rgba(243,224,190,.55)",
      "rgba(216,225,242,.65)",
      "rgba(226,219,206,.80)",
    ],
    industrialHatch: "rgba(160,150,130,.28)",
    buildings: [
      ["#e3dccd", "#ddd5c4", "#e8e1d3"],
      ["#e7d9bf", "#e2d2b4", "#ecdfc9"],
      ["#dfe3ee", "#d7dcea", "#e4e7f2"],
      ["#ded7c9", "#d8d0bf", "#e3ddcf"],
    ],
    traffic: [[47, 168, 114], [232, 179, 60], [226, 73, 59]],
    roads: [
      { casing: "#c8bda6", fill: "#ffffff" },
      { casing: "#cdc3ad", fill: "#fbf9f2" },
      { casing: "#d3cbb8", fill: "#f2edde" },
    ],
    furniture: {
      markingColor: "rgba(255,255,255,.85)",
      crosswalkColor: "rgba(255,255,255,.90)",
      signFill: "#ffffff",
      signRing: "#d93a2f",
      signText: "#2b2b2b",
      lightBox: "rgba(11,20,27,.88)",
      lightBoxStroke: "rgba(220,232,230,.55)",
      lightRed: "#ff5a4e",
      lightAmber: "#ffc14d",
      lightGreen: "#39d98a",
      gridLine: "rgba(11,20,27,.16)",
      gridBorder: "rgba(11,20,27,.22)",
    },
  },
  dark: {
    ground: "#1c1f26",
    water: "#0d2535",
    waterLine: "#102e44",
    park: ["#162a1f", "#12271a", "#1a3024"],
    parkTree: "#1f4a30",
    zone: [
      null,
      "rgba(60,50,30,.55)",
      "rgba(30,38,60,.65)",
      "rgba(50,45,35,.80)",
    ],
    industrialHatch: "rgba(80,75,65,.28)",
    buildings: [
      ["#252830", "#22252d", "#282b34"],
      ["#28272e", "#24222a", "#2c2a32"],
      ["#232630", "#202330", "#272a36"],
      ["#26252d", "#23222a", "#2a2831"],
    ],
    traffic: [[30, 100, 70], [140, 105, 35], [145, 45, 38]],
    roads: [
      { casing: "#3a3f4a", fill: "#4a5060" },
      { casing: "#30353e", fill: "#3c404c" },
      { casing: "#262a32", fill: "#2e3240" },
    ],
    furniture: {
      markingColor: "rgba(180,190,210,.55)",
      crosswalkColor: "rgba(180,190,210,.50)",
      signFill: "#2e3240",
      signRing: "#c0392b",
      signText: "#e8ecf4",
      lightBox: "rgba(10,12,18,.92)",
      lightBoxStroke: "rgba(100,120,140,.45)",
      lightRed: "#e84040",
      lightAmber: "#e8a030",
      lightGreen: "#28c070",
      gridLine: "rgba(180,200,220,.08)",
      gridBorder: "rgba(180,200,220,.13)",
    },
  },
};

/* ─────────────────────────── UTIL & STATE ───────────────────── */
const N = CONFIG.grid.size;
const idx = (x, y) => y * N + x;
const inBounds = (x, y) => x >= 0 && y >= 0 && x < N && y < N;
const xOf = (i) => i % N;
const yOf = (i) => (i / N) | 0;
const hash = (i) => (i * 2654435761) >>> 0;
const clamp01 = (v) => Math.min(1, Math.max(0, v));

function mulberry32(a) {
  return function random() {
    a |= 0;
    a = (a + 0x6D2B79F5) | 0;
    let t = Math.imul(a ^ (a >>> 15), 1 | a);
    t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
    return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
  };
}

function debounce(fn, ms) {
  let timer = null;
  return (...args) => {
    clearTimeout(timer);
    timer = setTimeout(() => fn(...args), ms);
  };
}

let TYPE, ROAD, CLS, ZONE, MAC;
let riverX = [];
let VXS = [], HYS = [], KX = [], KY = [];
const FURNITURE = { lights: [], signs: [], crosswalks: [] };

const map = {
  width: MAP_SIZE,
  height: MAP_SIZE,
  cells: [],
  counts: new Map(),
  roadCount: 0,
  macAvg: 0,
  loaded: false,
  autoLoaded: false,
  custom: false,
  seed: CONFIG.seed,
  source: "maps/map_01.txt",
};

const cv = document.getElementById("cv");
const ctx = cv.getContext("2d");
const mapWrap = document.getElementById("mapWrap");
const scaleBar = document.querySelector("#scaleBox .bar");
const scaleLabel = document.querySelector("#scaleBox .lbl");

const MIN_ZOOM = 1;
const MAX_ZOOM = 8;

let hoveredCell = null;
let selectedCell = null;

/* F3-09: titik awal/tujuan yang dipilih di peta. */
let endpointMode = null;
let startPoint = null;
let goalPoint = null;

/* F4-05: token permintaan hitung otomatis, agar hasil lama tidak
   menimpa hasil baru bila pengguna mengganti titik dengan cepat. */
let calculationRequestId = 0;

let W = 0;
let H = 0;
let S = 0;
let cell = 0;
let dpr = 1;
let zoom = 1;
let tx = 0;
let ty = 0;
let renderFrame = 0;
let isDarkTheme = false;

/* ─────────────────────────── GENERATOR DESAIN ───────────────── */
/* Seed, geometri, dan aturan pembangkitan disamakan dengan
   /map-desain/map.js agar kota yang tampil identik. */
function generateCity() {
  const R = mulberry32(CONFIG.seed);
  const cells = N * N;

  TYPE = new Uint8Array(cells); // 0 tanah · 2 air · 3 taman
  ROAD = new Uint8Array(cells); // jaringan jalan grid
  CLS = new Int8Array(cells).fill(-1); // 0 arteri · 1 kolektor · 2 tikus
  ZONE = new Uint8Array(cells); // 0 luar · 1 perumahan · 2 komersial · 3 industri
  MAC = new Float32Array(cells); // tingkat kemacetan per sel jalan
  riverX = new Array(N);

  generateRiver(R);
  generateParks();
  const blocks = generateRoadNetwork(R);
  generateZones(blocks, R);
  generateTraffic();
}

function generateRiver(R) {
  const base = 56 + Math.floor(R() * 10);
  const phase = R() * 6.28;

  for (let y = 0; y < N; y++) {
    const cx = Math.max(3, Math.min(N - 4,
      Math.round(base + 7 * Math.sin(y * 0.075 + phase) + 3 * Math.sin(y * 0.21 + phase * 2))
    ));
    riverX[y] = cx;

    for (let dx = -1; dx <= 1; dx++) {
      const x = cx + dx;
      if (inBounds(x, y)) TYPE[idx(x, y)] = 2;
    }
  }
}

function generateParks() {
  const G = mulberry32(CONFIG.seed ^ 0x5EED);

  for (let gy = 0; gy < 4; gy++) {
    for (let gx = 0; gx < 4; gx++) {
      if (G() < 0.42) continue;

      const px = Math.round((gx + 0.5) * N / 4 + (G() - 0.5) * 10);
      const py = Math.round((gy + 0.5) * N / 4 + (G() - 0.5) * 10);
      const rx = 2 + Math.floor(G() * 3.6);
      const ry = 2 + Math.floor(G() * 3.6);

      if (px - rx < 1 || px + rx >= N - 1 || py - ry < 1 || py + ry >= N - 1) continue;
      if (Math.abs(px - riverX[py]) < rx + 3) continue;

      for (let dy = -ry; dy <= ry; dy++) {
        for (let dx = -rx; dx <= rx; dx++) {
          const d = (dx * dx) / (rx * rx) + (dy * dy) / (ry * ry);
          if (d > 0.80 + G() * 0.38) continue;
          const x = px + dx, y = py + dy;
          if (inBounds(x, y) && TYPE[idx(x, y)] === 0) TYPE[idx(x, y)] = 3;
        }
      }
    }
  }
}

function generateRoadNetwork(R) {
  VXS = []; HYS = []; KX = []; KY = [];

  // arteri
  let x = 4 + Math.floor(R() * 6);
  while (x < N - 3) {
    VXS.push(x);
    x += 15 + Math.floor(R() * 8);
  }

  let y = 4 + Math.floor(R() * 6);
  while (y < N - 3) {
    HYS.push(y);
    y += 15 + Math.floor(R() * 8);
  }

  const carve = (xx, yy, cls) => {
    if (!inBounds(xx, yy)) return;
    const i = idx(xx, yy);
    ROAD[i] = 1;
    if (CLS[i] < 0 || cls < CLS[i]) CLS[i] = cls;
  };

  VXS.forEach((vx) => { for (let yy = 0; yy < N; yy++) carve(vx, yy, 0); });
  HYS.forEach((hy) => { for (let xx = 0; xx < N; xx++) carve(xx, hy, 0); });

  // kolektor
  for (let i = 0; i < VXS.length - 1; i++) {
    if (R() < 0.62) {
      const m = Math.round((VXS[i] + VXS[i + 1]) / 2) + Math.floor(R() * 3) - 1;
      if (m > 0 && m < N) {
        KX.push(m);
        for (let yy = 0; yy < N; yy++) carve(m, yy, 1);
      }
    }
  }

  for (let i = 0; i < HYS.length - 1; i++) {
    if (R() < 0.62) {
      const m = Math.round((HYS[i] + HYS[i + 1]) / 2) + Math.floor(R() * 3) - 1;
      if (m > 0 && m < N) {
        KY.push(m);
        for (let xx = 0; xx < N; xx++) carve(xx, m, 1);
      }
    }
  }

  // blok + jalan tikus
  const LX = [-1, ...VXS, ...KX, N].sort((a, b) => a - b);
  const LY = [-1, ...HYS, ...KY, N].sort((a, b) => a - b);
  const blocks = [];

  for (let i = 0; i < LX.length - 1; i++) {
    for (let j = 0; j < LY.length - 1; j++) {
      const x0 = LX[i], x1 = LX[i + 1];
      const y0 = LY[j], y1 = LY[j + 1];
      const w = x1 - x0 - 1, h = y1 - y0 - 1;
      const block = { x0, x1, y0, y1, w, h };
      blocks.push(block);
      if (w < 7 || h < 7) continue;

      const carveAlley = (xx, yy) => {
        if (!inBounds(xx, yy)) return;
        const i = idx(xx, yy);
        if (TYPE[i] === 0 && !ROAD[i]) {
          ROAD[i] = 1;
          CLS[i] = 2;
        }
      };

      const nv = (w >= 13 && R() < 0.8) ? 2 : (R() < 0.7 ? 1 : 0);
      for (let k = 0; k < nv; k++) {
        const tx = x0 + 2 + Math.floor(R() * (w - 3));
        for (let yy = y0 + 1; yy < y1; yy++) carveAlley(tx, yy);
      }

      const nh = (h >= 13 && R() < 0.7) ? 2 : (R() < 0.6 ? 1 : 0);
      for (let k = 0; k < nh; k++) {
        const ty = y0 + 2 + Math.floor(R() * (h - 3));
        for (let xx = x0 + 1; xx < x1; xx++) carveAlley(xx, ty);
      }
    }
  }

  return blocks;
}

function generateZones(blocks, R) {
  for (const b of blocks) {
    const cx = (b.x0 + b.x1) / 2;
    const cy = (b.y0 + b.y1) / 2;

    let distance = 1e9;
    VXS.forEach((v) => { distance = Math.min(distance, Math.abs(v - cx)); });
    HYS.forEach((h) => { distance = Math.min(distance, Math.abs(h - cy)); });

    let zone = 1;
    if (cx > N * 0.72 && cy > N * 0.72 && R() < 0.9) zone = 3;
    else if (distance <= 9 && R() < 0.75) zone = 2;

    for (let xx = Math.max(0, b.x0); xx < Math.min(N, b.x1); xx++) {
      for (let yy = Math.max(0, b.y0); yy < Math.min(N, b.y1); yy++) {
        ZONE[idx(xx, yy)] = zone;
      }
    }
  }
}

function generateTraffic() {
  const C = mulberry32(CONFIG.seed ^ 0xC0FFEE);

  const hotspots = [];
  for (let h = 0; h < 7; h++) {
    hotspots.push([
      VXS[Math.floor(C() * VXS.length)],
      HYS[Math.floor(C() * HYS.length)],
      0.35 + C() * 0.40,
    ]);
  }

  for (let i = 0; i < N * N; i++) {
    if (!ROAD[i]) continue;

    const cx = xOf(i), cy = yOf(i), cls = CLS[i];
    let level = cls === 0 ? 0.30 : cls === 1 ? 0.20 : 0.06;
    if (ZONE[i] === 2) level += 0.18;

    for (const [hx, hy, strength] of hotspots) {
      const d2 = (cx - hx) ** 2 + (cy - hy) ** 2;
      level += strength * Math.exp(-d2 / 90);
    }

    level += (C() - 0.5) * 0.12;
    MAC[i] = clamp01(level);
  }
}

/* ─────────────────────── PERABOT JALAN (LAPIS 3) ────────────── */
function prepareFurniture() {
  const rng = mulberry32(CONFIG.seed ^ 0xF0CADE);
  const dist2 = (a, b) => {
    const dx = xOf(a) - xOf(b), dy = yOf(a) - yOf(b);
    return dx * dx + dy * dy;
  };

  // 1 · lampu lalu lintas di persimpangan arteri × arteri
  const lightCandidates = [];
  for (let y = 0; y < N; y++) {
    for (let x = 0; x < N; x++) {
      const i = idx(x, y);
      if (ROAD[i] !== 1 || CLS[i] !== 0) continue;

      const horizontalArterial =
        axisHasClass(x, y, 1, 0, 0) && axisHasClass(x, y, -1, 0, 0);
      const verticalArterial =
        axisHasClass(x, y, 0, 1, 0) && axisHasClass(x, y, 0, -1, 0);

      if (horizontalArterial && verticalArterial) lightCandidates.push(i);
    }
  }
  FURNITURE.lights = pickSpots(lightCandidates, 7, 20, rng);

  // 2 · zebra cross di segmen lurus arteri/kolektor
  const crosswalkCandidates = [];
  for (let y = 1; y < N - 1; y++) {
    for (let x = 1; x < N - 1; x++) {
      const i = idx(x, y);
      if (ROAD[i] !== 1 || CLS[i] < 0 || CLS[i] > 1) continue;

      const horizontal = isRoad(x - 1, y) && isRoad(x + 1, y);
      const vertical = isRoad(x, y - 1) && isRoad(x, y + 1);
      if (horizontal === vertical) continue;

      crosswalkCandidates.push(i);
    }
  }
  FURNITURE.crosswalks = pickSpots(crosswalkCandidates, 10, 12, rng, (i, picked) =>
    picked.every((j) => dist2(i, j) >= 12 * 12) &&
    FURNITURE.lights.every((j) => dist2(i, j) >= 3 * 3)
  );

  // 3 · rambu zona 30 di batas zona perumahan
  const signCandidates = [];
  for (let y = 0; y < N; y++) {
    for (let x = 0; x < N; x++) {
      const i = idx(x, y);
      if (ROAD[i] !== 1 || ZONE[i] !== 1) continue;

      const onBoundary = [[1, 0], [-1, 0], [0, 1], [0, -1]].some(([dx, dy]) => {
        if (!inBounds(x + dx, y + dy)) return false;
        const j = idx(x + dx, y + dy);
        return ROAD[j] === 1 && ZONE[j] !== 1;
      });
      if (onBoundary) signCandidates.push(i);
    }
  }
  FURNITURE.signs = pickSpots(signCandidates, 14, 9, rng, (i, picked) =>
    picked.every((j) => dist2(i, j) >= 9 * 9) &&
    FURNITURE.lights.every((j) => dist2(i, j) >= 3 * 3) &&
    FURNITURE.crosswalks.every((j) => dist2(i, j) >= 2 * 2)
  );
}

function axisHasClass(x, y, dx, dy, cls) {
  const nx = x + dx, ny = y + dy;
  return isRoad(nx, ny) && CLS[idx(nx, ny)] === cls;
}

function pickSpots(candidates, count, minDist, rng, isAllowed = () => true) {
  const pool = candidates.slice();
  for (let i = pool.length - 1; i > 0; i--) {
    const j = Math.floor(rng() * (i + 1));
    [pool[i], pool[j]] = [pool[j], pool[i]];
  }

  const picked = [];
  for (const i of pool) {
    if (picked.length >= count) break;

    const x = xOf(i), y = yOf(i);
    const tooClose = picked.some((j) => {
      const dx = x - xOf(j), dy = y - yOf(j);
      return dx * dx + dy * dy < minDist * minDist;
    });
    if (tooClose || !isAllowed(i, picked)) continue;

    picked.push(i);
  }
  return picked;
}

function isRoad(x, y) {
  return inBounds(x, y) && ROAD[idx(x, y)] === 1;
}

/* ─────────────────────── TIPE KOTAK types.h ─────────────────── */
/* Sel jalan dipetakan ke tujuh tipe resmi; area non-jalan (air,
   taman, bangunan) menjadi rintangan. Seed tidak diubah. */
function buildCellTypes() {
  const out = new Array(N * N).fill("#");
  const counts = new Map();
  let roadCount = 0;
  let macSum = 0;

  const bump = (ch) => counts.set(ch, (counts.get(ch) || 0) + 1);

  for (let i = 0; i < N * N; i++) {
    let ch = "#";

    if (ROAD[i] === 1 && CLS[i] >= 0) {
      roadCount++;
      macSum += MAC[i];

      const cls = CLS[i];
      const x = xOf(i), y = yOf(i);

      if (cls === 0) {
        // arteri terluar dijadikan koridor tol, arteri dalam tetap arteri
        const outer =
          (VXS.length > 0 && (x === VXS[0] || x === VXS[VXS.length - 1])) ||
          (HYS.length > 0 && (y === HYS[0] || y === HYS[HYS.length - 1]));
        ch = outer ? "T" : "A";
      } else if (cls === 1) {
        ch = ZONE[i] === 1 ? "K" : ".";
      } else {
        ch = ZONE[i] === 3 ? "U" : "S";
      }
    }

    out[i] = ch;
    bump(ch);
  }

  // Pastikan ketujuh tipe resmi hadir walau zona tidak menghasilkannya.
  const fallbackClass = { ".": 1, "K": 1, "U": 2, "S": 2, "A": 0, "T": 0 };
  for (const ch of CELL_ORDER) {
    if (ch === "#" || counts.get(ch)) continue;

    const wantedClass = fallbackClass[ch];
    for (let i = 0; i < N * N; i++) {
      if (ROAD[i] !== 1 || CLS[i] !== wantedClass || out[i] === ch) continue;
      const prev = out[i];
      out[i] = ch;
      counts.set(prev, (counts.get(prev) || 0) - 1);
      counts.set(ch, 1);
      break;
    }
  }

  map.cells = out;
  map.counts = counts;
  map.roadCount = roadCount;
  map.macAvg = roadCount ? macSum / roadCount : 0;
  map.loaded = true;
}

/* ─────────────────────────── KANVAS ─────────────────────────── */
function setupCanvas() {
  cv.width = Math.round(W * dpr);
  cv.height = Math.round(H * dpr);
  cv.style.width = W + "px";
  cv.style.height = H + "px";
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
}

function setWorldTransform() {
  ctx.setTransform(dpr, 0, 0, dpr, tx * dpr, ty * dpr);
}

function resize() {
  W = window.innerWidth;
  H = window.innerHeight;
  dpr = Math.min(2, window.devicePixelRatio || 1);

  S = Math.max(W, H) * zoom;
  cell = S / N;

  tx = Math.round((W - S) / 2);
  ty = Math.round((H - S) / 2);
  clampView();

  mapWrap.style.width = W + "px";
  mapWrap.style.height = H + "px";

  setupCanvas();
  updateScaleBar();
  render();
}

function clampView() {
  tx = Math.min(0, Math.max(W - S, tx));
  ty = Math.min(0, Math.max(H - S, ty));
}

function clearCanvas() {
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
  ctx.clearRect(0, 0, W, H);
}

function render() {
  if (!map.loaded) return;

  clearCanvas();
  setWorldTransform();
  ctx.lineCap = "round";

  if (map.custom) {
    drawCustomMap();
  } else {
    drawGround();
    drawZones();
    drawTerrain();
    drawRiver();
    drawBuildings();

    if (CONFIG.layers.roads) drawRoads();
    if (CONFIG.layers.congestion) drawCongestion();
    if (CONFIG.layers.cellTypes) drawCellTypeOverlay();
    drawFurniture();
  }
  if (CONFIG.layers.grid) drawGrid();

  drawRouteHighlight();
  drawSelection();
  drawEndpointMarkers();
}

/* F3-14: peta kedua (koridor) digambar sederhana dari map.cells. */
function drawCustomMap() {
  ctx.save();
  ctx.fillStyle = CONFIG.colors.buildings[0][0];
  ctx.fillRect(0, 0, S, S);

  for (let y = 0; y < N; y++) {
    for (let x = 0; x < N; x++) {
      const ch = map.cells[y * N + x];
      if (ch === "#") continue;
      ctx.fillStyle = typeColor(ch);
      ctx.fillRect(x * cell, y * cell, cell, cell);
    }
  }

  ctx.strokeStyle = CONFIG.furniture.gridBorder;
  ctx.lineWidth = 2;
  ctx.strokeRect(1, 1, S - 2, S - 2);
  ctx.restore();
}

function drawCellTypeOverlay() {
  ctx.save();
  for (let y = 0; y < N; y++) {
    for (let x = 0; x < N; x++) {
      const ch = map.cells[y * N + x];
      if (ch === "#") continue;
      ctx.fillStyle = typeColor(ch);
      ctx.fillRect(x * cell, y * cell, cell, cell);
    }
  }
  ctx.restore();
}

function applyZoom(next, ax, ay) {
  next = Math.max(MIN_ZOOM, Math.min(MAX_ZOOM, next));
  if (Math.abs(next - zoom) < 1e-4) return;

  const k = next / zoom;
  tx = ax - (ax - tx) * k;
  ty = ay - (ay - ty) * k;

  zoom = next;
  S = Math.max(W, H) * zoom;
  cell = S / N;

  clampView();
  updateScaleBar();
  scheduleRender();
}

function fitView() {
  hideMarkerTooltip();
  zoom = 1;
  S = Math.max(W, H);
  cell = S / N;
  tx = Math.round((W - S) / 2);
  ty = Math.round((H - S) / 2);
  clampView();
  updateScaleBar();
  scheduleRender();
}

function scheduleRender() {
  if (renderFrame) return;
  renderFrame = requestAnimationFrame(() => {
    renderFrame = 0;
    render();
  });
}

/* ─────────────────────────── GAMBAR PETA ────────────────────── */
function macetColor(level) {
  const stops = CONFIG.colors.traffic;
  const t = Math.min(0.999, clamp01(level)) * 2;
  const i = Math.floor(t), f = t - i;
  const a = stops[i], b = stops[Math.min(2, i + 1)];
  return `rgb(${Math.round(a[0] + (b[0] - a[0]) * f)},${Math.round(a[1] + (b[1] - a[1]) * f)},${Math.round(a[2] + (b[2] - a[2]) * f)})`;
}

function drawGround() {
  ctx.fillStyle = CONFIG.colors.ground;
  ctx.fillRect(0, 0, S, S);
}

function drawZones() {
  const colors = CONFIG.colors.zone;

  for (let i = 0; i < N * N; i++) {
    const zone = ZONE[i];
    if (!zone) continue;

    const x = xOf(i) * cell;
    const y = yOf(i) * cell;
    ctx.fillStyle = colors[zone];
    ctx.fillRect(x, y, cell, cell);

    if (zone === 3) {
      ctx.strokeStyle = CONFIG.colors.industrialHatch;
      ctx.lineWidth = 0.6;
      ctx.beginPath();
      ctx.moveTo(x, y + cell);
      ctx.lineTo(x + cell, y);
      ctx.stroke();
    }
  }
}

function drawTerrain() {
  const { water, park, parkTree } = CONFIG.colors;

  for (let i = 0; i < N * N; i++) {
    const type = TYPE[i];
    if (type !== 2 && type !== 3) continue;

    const x = xOf(i) * cell;
    const y = yOf(i) * cell;

    if (type === 2) {
      ctx.fillStyle = water;
      ctx.fillRect(x, y, cell, cell);
      continue;
    }

    const h = hash(i);
    ctx.fillStyle = park[h % 3];
    ctx.fillRect(x, y, cell, cell);

    if (h % 3 === 0) {
      ctx.fillStyle = parkTree;
      ctx.beginPath();
      ctx.arc(
        x + cell * (0.3 + (h % 40) / 130),
        y + cell * (0.3 + (hash(i >> 3) % 40) / 130),
        cell * 0.17, 0, 7
      );
      ctx.fill();
    }
  }
}

function drawRiver() {
  ctx.strokeStyle = CONFIG.colors.waterLine;
  ctx.lineWidth = cell * 1.1;
  ctx.beginPath();

  for (let y = 0; y < N; y += 2) {
    const px = (riverX[y] + 0.5) * cell;
    if (y === 0) ctx.moveTo(px, y * cell);
    else ctx.lineTo(px, y * cell);
  }
  ctx.stroke();
}

function drawBuildings() {
  const margin = cell * 0.14;
  const palette = CONFIG.colors.buildings;

  for (let i = 0; i < N * N; i++) {
    const type = TYPE[i];
    if (type === 2 || type === 3 || ROAD[i]) continue;

    const x = xOf(i) * cell;
    const y = yOf(i) * cell;
    ctx.fillStyle = palette[ZONE[i]][hash(i) % 3];
    ctx.fillRect(x + margin, y + margin, cell - 2 * margin, cell - 2 * margin);
  }
}

function strokeRoadNetwork({ color, width, alpha = 1 }) {
  ctx.globalAlpha = alpha;

  for (let y = 0; y < N; y++) {
    for (let x = 0; x < N; x++) {
      const i = idx(x, y);
      if (ROAD[i] !== 1) continue;

      const cls = CLS[i];
      if (cls < 0) continue;

      const paint = color(i, cls);
      ctx.strokeStyle = paint;
      ctx.fillStyle = paint;
      ctx.lineWidth = width(i, cls) * cell;

      let connected = false;
      if (isRoad(x + 1, y)) { strokeSegment(x, y, x + 1, y); connected = true; }
      if (isRoad(x, y + 1)) { strokeSegment(x, y, x, y + 1); connected = true; }
      if (!connected && !isRoad(x - 1, y) && !isRoad(x, y - 1)) strokeDot(x, y);
    }
  }

  ctx.globalAlpha = 1;
}

function strokeSegment(x1, y1, x2, y2) {
  ctx.beginPath();
  ctx.moveTo((x1 + 0.5) * cell, (y1 + 0.5) * cell);
  ctx.lineTo((x2 + 0.5) * cell, (y2 + 0.5) * cell);
  ctx.stroke();
}

function strokeDot(x, y) {
  ctx.beginPath();
  ctx.arc((x + 0.5) * cell, (y + 0.5) * cell, ctx.lineWidth / 2, 0, 7);
  ctx.fill();
}

function drawRoads() {
  for (const pass of ROAD_PASSES) {
    strokeRoadNetwork({
      color: (i, cls) => ROAD_CLASSES[cls][pass.colorKey],
      width: (i, cls) => ROAD_CLASSES[cls][pass.widthKey],
    });
  }
}

function drawCongestion() {
  strokeRoadNetwork({
    color: (i) => macetColor(MAC[i]),
    width: (i, cls) => ROAD_CLASSES[cls].trafficWidth,
    alpha: 0.85,
  });
}

/* ═══════════════════════ LAPIS 3 · RAMBU & MARKA ══════════════ */
function drawFurniture() {
  if (CONFIG.layers.markings) drawRoadMarkings();
  if (CONFIG.layers.crosswalks) FURNITURE.crosswalks.forEach(drawCrosswalk);
  if (CONFIG.layers.signs) FURNITURE.signs.forEach(drawSpeedSign);
  if (CONFIG.layers.lights) FURNITURE.lights.forEach(drawTrafficLight);
}

function drawRoadMarkings() {
  const dash = cell * 0.46;
  const width = Math.max(1, cell * 0.085);

  ctx.strokeStyle = CONFIG.furniture.markingColor;
  ctx.lineWidth = width;

  for (let y = 0; y < N; y++) {
    for (let x = 0; x < N; x++) {
      const i = idx(x, y);
      if (ROAD[i] !== 1) continue;

      const cls = CLS[i];
      if (cls !== 0 && cls !== 1) continue;

      const horizontal = isRoad(x - 1, y) || isRoad(x + 1, y);
      const vertical = isRoad(x, y - 1) || isRoad(x, y + 1);
      if (horizontal === vertical) continue;

      const cx = (x + 0.5) * cell;
      const cy = (y + 0.5) * cell;

      ctx.beginPath();
      if (horizontal) {
        ctx.moveTo(cx - dash / 2, cy);
        ctx.lineTo(cx + dash / 2, cy);
      } else {
        ctx.moveTo(cx, cy - dash / 2);
        ctx.lineTo(cx, cy + dash / 2);
      }
      ctx.stroke();
    }
  }
}

function drawCrosswalk(i) {
  const cls = CLS[i];
  const x = xOf(i), y = yOf(i);
  const horizontal = isRoad(x - 1, y) || isRoad(x + 1, y);
  const cx = (x + 0.5) * cell;
  const cy = (y + 0.5) * cell;

  const span = ROAD_CLASSES[cls].fillWidth * cell * 0.78;
  const bar = Math.max(1.2, cell * 0.10);
  const gap = Math.max(2.2, cell * 0.24);

  ctx.fillStyle = CONFIG.furniture.crosswalkColor;
  for (let k = -1; k <= 1; k++) {
    if (horizontal) {
      ctx.fillRect(cx + k * gap - bar / 2, cy - span / 2, bar, span);
    } else {
      ctx.fillRect(cx - span / 2, cy + k * gap - bar / 2, span, bar);
    }
  }
}

function drawSpeedSign(i) {
  const cx = (xOf(i) + 0.5) * cell;
  const cy = (yOf(i) + 0.5) * cell;
  const r = Math.max(4.5, cell * 0.62);

  ctx.fillStyle = CONFIG.furniture.signFill;
  ctx.beginPath();
  ctx.arc(cx, cy, r, 0, 7);
  ctx.fill();

  ctx.strokeStyle = CONFIG.furniture.signRing;
  ctx.lineWidth = Math.max(1, r * 0.30);
  ctx.stroke();

  ctx.fillStyle = CONFIG.furniture.signText;
  ctx.font = `bold ${Math.max(5, r * 1.02)}px 'Outfit', sans-serif`;
  ctx.textAlign = "center";
  ctx.textBaseline = "middle";
  ctx.fillText("30", cx, cy + 0.5);
}

function drawTrafficLight(i) {
  const cx = (xOf(i) + 0.5) * cell;
  const cy = (yOf(i) + 0.5) * cell;
  const w = Math.max(6, cell * 0.72);
  const h = Math.max(13, cell * 1.60);
  const r = w * 0.34;

  roundRectPath(cx - w / 2, cy - h / 2, w, h, r);
  ctx.fillStyle = CONFIG.furniture.lightBox;
  ctx.fill();
  ctx.strokeStyle = CONFIG.furniture.lightBoxStroke;
  ctx.lineWidth = 1;
  ctx.stroke();

  const dot = w * 0.20;
  const lamps = [
    [CONFIG.furniture.lightRed, 0.26],
    [CONFIG.furniture.lightAmber, 0.50],
    [CONFIG.furniture.lightGreen, 0.74],
  ];
  for (const [color, f] of lamps) {
    ctx.fillStyle = color;
    ctx.beginPath();
    ctx.arc(cx, cy - h / 2 + h * f, dot, 0, 7);
    ctx.fill();
  }
}

function roundRectPath(x, y, w, h, r) {
  ctx.beginPath();
  ctx.moveTo(x + r, y);
  ctx.arcTo(x + w, y, x + w, y + h, r);
  ctx.arcTo(x + w, y + h, x, y + h, r);
  ctx.arcTo(x, y + h, x, y, r);
  ctx.arcTo(x, y, x + w, y, r);
  ctx.closePath();
}

/* ═══════════════════════ LAPIS 4 · GRID 10-SEL ════════════════ */
function drawGrid() {
  const step = 10 * cell;

  ctx.save();
  ctx.strokeStyle = CONFIG.furniture.gridLine;
  ctx.lineWidth = 1;
  ctx.beginPath();
  for (let g = 1; g < 10; g++) {
    const p = g * step;
    ctx.moveTo(p, 0); ctx.lineTo(p, S);
    ctx.moveTo(0, p); ctx.lineTo(S, p);
  }
  ctx.stroke();

  ctx.strokeStyle = CONFIG.furniture.gridBorder;
  ctx.lineWidth = 1;
  ctx.strokeRect(0.5, 0.5, S - 1, S - 1);
  ctx.restore();
}

/* ─────────────────────────── SELEKSI SEL ────────────────────── */
function cellFromPoint(clientX, clientY) {
  if (!map.loaded) return null;

  const rect = cv.getBoundingClientRect();
  const x = Math.floor((clientX - rect.left - tx) / cell);
  const y = Math.floor((clientY - rect.top - ty) / cell);

  if (x < 0 || y < 0 || x >= N || y >= N) return null;

  const index = idx(x, y);
  const char = map.cells[index];

  if (map.custom) {
    return {
      x,
      y,
      index,
      char,
      road: char !== "#",
      cls: -1,
      zone: 0,
      mac: 0,
      terrain: 0,
    };
  }

  return {
    x,
    y,
    index,
    char,
    road: ROAD[index] === 1,
    cls: CLS[index],
    zone: ZONE[index],
    mac: MAC[index],
    terrain: TYPE[index],
  };
}

function sameCell(a, b) {
  if (!a || !b) return a === b;
  return a.x === b.x && a.y === b.y;
}

function drawSelection() {
  const highlight = (target, color, width) => {
    if (!target) return;

    const px = target.x * cell;
    const py = target.y * cell;

    ctx.fillStyle = "rgba(37,99,235,.14)";
    ctx.fillRect(px, py, cell, cell);

    const inset = Math.max(1, cell * 0.04);
    ctx.strokeStyle = color;
    ctx.lineWidth = width;
    ctx.strokeRect(px + inset, py + inset, cell - inset * 2, cell - inset * 2);
  };

  if (hoveredCell) highlight(hoveredCell, "rgba(59,130,246,.75)", Math.max(1.5, cell * 0.06));
  if (selectedCell) highlight(selectedCell, "#2563eb", Math.max(2, cell * 0.10));
}

/* ───────────────── F3-09: PENANDA TITIK ─────────────────────── */
/* Penanda memakai ikon peta (pin) berukuran tetap di layar, sehingga
   tetap terlihat jelas saat peta diperbesar atau diperkecil. */
const MARKER_STYLE = {
  start: { top: "#34d399", bottom: "#059669", label: "Titik Awal" },
  goal: { top: "#f87171", bottom: "#dc2626", label: "Titik Tujuan" },
};
const MARKER_WIDTH = 22;
const MARKER_HEIGHT = 30;

function markerScreenPos(point) {
  const rawX = tx + (point.col + 0.5) * cell;
  const rawY = ty + (point.row + 0.5) * cell;

  // Titik yang jauh di luar layar tidak digambar agar pin tidak
  // menempel di tepi seolah-olah selnya ada di sana.
  const visible = rawX > -cell && rawX < W + cell &&
    rawY > -cell && rawY < H + cell;
  if (!visible) return { x: rawX, y: rawY, visible: false };

  // Jaga pin tetap utuh di layar saat titik berada di tepi peta.
  const minX = MARKER_WIDTH / 2 + 4;
  const maxX = Math.max(minX, W - MARKER_WIDTH / 2 - 4);
  const minY = MARKER_HEIGHT + 6;
  const maxY = Math.max(minY, H - 6);

  return {
    x: Math.min(maxX, Math.max(minX, rawX)),
    y: Math.min(maxY, Math.max(minY, rawY)),
    visible: true,
  };
}

function drawMapPin(point, kind) {
  const { x, y, visible } = markerScreenPos(point);
  if (!visible) return;

  const style = MARKER_STYLE[kind];
  const r = MARKER_WIDTH / 2;
  const tipY = y + 2;
  const topY = y - MARKER_HEIGHT;
  const cy = topY + r;

  ctx.save();
  ctx.shadowColor = "rgba(15,23,42,.35)";
  ctx.shadowBlur = 8;
  ctx.shadowOffsetY = 2;

  ctx.beginPath();
  ctx.moveTo(x, tipY);
  ctx.bezierCurveTo(x - r * 0.25, cy + r * 0.95, x - r, cy + r * 0.55, x - r, cy);
  ctx.arc(x, cy, r, Math.PI, 0, false);
  ctx.bezierCurveTo(x + r, cy + r * 0.55, x + r * 0.25, cy + r * 0.95, x, tipY);
  ctx.closePath();

  const gradient = ctx.createLinearGradient(x, topY, x, tipY);
  gradient.addColorStop(0, style.top);
  gradient.addColorStop(1, style.bottom);
  ctx.fillStyle = gradient;
  ctx.fill();

  ctx.shadowColor = "transparent";
  ctx.lineWidth = 1.5;
  ctx.strokeStyle = "#ffffff";
  ctx.stroke();

  // Lubang putih di tengah pin, seperti ikon peta pada umumnya.
  ctx.beginPath();
  ctx.arc(x, cy, r * 0.44, 0, Math.PI * 2);
  ctx.fillStyle = "#ffffff";
  ctx.fill();
  ctx.restore();
}

function drawEndpointMarkers() {
  if (!startPoint && !goalPoint) return;

  ctx.save();
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
  if (startPoint) drawMapPin(startPoint, "start");
  if (goalPoint) drawMapPin(goalPoint, "goal");
  ctx.restore();
}

function endpointMarkerAt(clientX, clientY) {
  const rect = cv.getBoundingClientRect();
  const px = clientX - rect.left;
  const py = clientY - rect.top;

  const hit = (point) => {
    if (!point) return false;
    const { x, y, visible } = markerScreenPos(point);
    if (!visible) return false;
    return Math.abs(px - x) <= MARKER_WIDTH / 2 + 4 &&
      py >= y - MARKER_HEIGHT - 4 &&
      py <= y + 6;
  };

  if (hit(startPoint)) return { kind: "start", point: startPoint };
  if (hit(goalPoint)) return { kind: "goal", point: goalPoint };
  return null;
}

function hideMarkerTooltip() {
  const tooltip = document.getElementById("mapTooltip");
  if (!tooltip || tooltip.hidden) return;
  tooltip.hidden = true;
}

function updateMarkerTooltip(clientX, clientY) {
  const tooltip = document.getElementById("mapTooltip");
  if (!tooltip) return;

  const marker = endpointMarkerAt(clientX, clientY);
  if (!marker) {
    hideMarkerTooltip();
    return;
  }

  const { kind, point } = marker;
  const { x, y } = markerScreenPos(point);
  const above = y - MARKER_HEIGHT - 8;

  tooltip.dataset.kind = kind;
  tooltip.dataset.placement = above < 36 ? "below" : "above";
  tooltip.setAttribute(
    "aria-label",
    `${MARKER_STYLE[kind].label} (${point.row}, ${point.col})`
  );
  tooltip.innerHTML =
    `<span class="map-tooltip-dot"></span>` +
    `<span class="map-tooltip-label">${MARKER_STYLE[kind].label}</span>` +
    `<span class="map-tooltip-coord">(${point.row}, ${point.col})</span>`;
  tooltip.style.left = `${Math.round(x)}px`;
  tooltip.style.top = `${Math.round(above < 36 ? y + 8 : above)}px`;
  tooltip.hidden = false;
}

/* ───────────────── F3-10: SOROT JALUR BIRU ──────────────────── */
function activeRoute() {
  if (activeRouteIndex === null) return null;
  return currentRoutes().find((route) => route.index === activeRouteIndex) || null;
}

function drawRouteHighlight() {
  const route = activeRoute();
  if (!route || !routeMatchesMap()) return;

  const path = Array.isArray(route.path) ? route.path : [];
  const points = path
    .filter((point) => Array.isArray(point) && point.length === 2 &&
      Number.isInteger(point[0]) && Number.isInteger(point[1]) &&
      point[0] >= 0 && point[0] < N && point[1] >= 0 && point[1] < N)
    .map(([row, col]) => ({ row, col }));
  if (points.length === 0) return;

  ctx.save();
  ctx.fillStyle = "rgba(37, 99, 235, .16)";
  for (const point of points) {
    ctx.fillRect(point.col * cell, point.row * cell, cell, cell);
  }

  if (points.length > 1) {
    ctx.lineCap = "round";
    ctx.lineJoin = "round";
    ctx.beginPath();
    points.forEach((point, i) => {
      const x = (point.col + 0.5) * cell;
      const y = (point.row + 0.5) * cell;
      if (i === 0) ctx.moveTo(x, y);
      else ctx.lineTo(x, y);
    });

    // Garis putih tipis di bawah agar jalur biru tetap kontras di jalan gelap.
    ctx.lineWidth = Math.max(3, cell * 0.30);
    ctx.strokeStyle = "rgba(255,255,255,.92)";
    ctx.stroke();

    ctx.lineWidth = Math.max(1.6, cell * 0.18);
    ctx.strokeStyle = "#2563eb";
    ctx.stroke();
  }
  ctx.restore();
}

/* ─────────────────────────── SKALA ──────────────────────────── */
function updateScaleBar() {
  if (!scaleBar || !scaleLabel || !cell) return;

  const metersPerPx = CONFIG.grid.cellMeters / cell;
  const steps = [5, 10, 20, 50, 100, 200, 500, 1000];
  const ideal = 90 * metersPerPx;
  let meters = steps[0];

  for (const step of steps) {
    if (Math.abs(step - ideal) < Math.abs(meters - ideal)) meters = step;
  }

  scaleBar.style.width = (meters / metersPerPx).toFixed(1) + "px";
  scaleLabel.textContent = meters >= 1000 ? `${meters / 1000} km` : `${meters} m`;
}

/* ─────────────────────────── ZOOM & PAN ─────────────────────── */
function bindMapControls() {
  cv.addEventListener("wheel", (event) => {
    event.preventDefault();
    const rect = cv.getBoundingClientRect();
    applyZoom(
      zoom * Math.exp(-event.deltaY * 0.0015),
      event.clientX - rect.left,
      event.clientY - rect.top
    );
    updateMarkerTooltip(event.clientX, event.clientY);
  }, { passive: false });

  cv.addEventListener("dblclick", (event) => {
    const rect = cv.getBoundingClientRect();
    applyZoom(zoom * 1.8, event.clientX - rect.left, event.clientY - rect.top);
    updateMarkerTooltip(event.clientX, event.clientY);
  });

  const pointers = new Map();
  let drag = null;
  let pinch = null;
  let downPoint = null;
  let movedDuringDrag = false;

  const local = (event) => {
    const rect = cv.getBoundingClientRect();
    return { x: event.clientX - rect.left, y: event.clientY - rect.top };
  };

  cv.addEventListener("pointerdown", (event) => {
    try { cv.setPointerCapture(event.pointerId); } catch {}
    hideMarkerTooltip();

    pointers.set(event.pointerId, local(event));

    if (pointers.size === 1) {
      drag = local(event);
      downPoint = local(event);
      movedDuringDrag = false;
      cv.classList.add("dragging");
    } else if (pointers.size === 2) {
      drag = null;
      const [a, b] = [...pointers.values()];
      pinch = {
        dist: Math.max(1, Math.hypot(a.x - b.x, a.y - b.y)),
        mid: { x: (a.x + b.x) / 2, y: (a.y + b.y) / 2 },
        zoom,
        tx,
        ty,
      };
    }
  });

  cv.addEventListener("pointermove", (event) => {
    if (!pointers.has(event.pointerId)) {
      updateMarkerTooltip(event.clientX, event.clientY);

      const target = cellFromPoint(event.clientX, event.clientY);
      if (!sameCell(target, hoveredCell)) {
        hoveredCell = target;
        updateCellDetail(hoveredCell || selectedCell);
        scheduleRender();
      }
      return;
    }

    hideMarkerTooltip();
    const point = local(event);
    pointers.set(event.pointerId, point);

    if (drag && downPoint && Math.hypot(point.x - downPoint.x, point.y - downPoint.y) > 5) {
      movedDuringDrag = true;
    }

    if (pointers.size >= 2 && pinch) {
      const [a, b] = [...pointers.values()];
      const dist = Math.hypot(a.x - b.x, a.y - b.y);
      const mid = { x: (a.x + b.x) / 2, y: (a.y + b.y) / 2 };
      const next = Math.max(MIN_ZOOM, Math.min(MAX_ZOOM, pinch.zoom * dist / pinch.dist));
      const k = next / pinch.zoom;

      tx = mid.x - (pinch.mid.x - pinch.tx) * k;
      ty = mid.y - (pinch.mid.y - pinch.ty) * k;
      zoom = next;
      S = Math.max(W, H) * zoom;
      cell = S / N;
      clampView();
      updateScaleBar();
      scheduleRender();
    } else if (drag && pointers.size === 1) {
      tx += point.x - drag.x;
      ty += point.y - drag.y;
      drag = point;
      clampView();
      scheduleRender();
    }
  });

  cv.addEventListener("click", (event) => {
    if (movedDuringDrag) {
      movedDuringDrag = false;
      return;
    }

    const target = cellFromPoint(event.clientX, event.clientY);

    if (endpointMode) {
      if (!target) {
        showEndpointError("Klik di dalam area peta untuk memilih titik.");
        return;
      }
      if (target.char === "#") {
        showEndpointError(
          `Kotak (${target.y}, ${target.x}) adalah rintangan. Pilih kotak lain.`
        );
        return;
      }

      if (endpointMode === "start") {
        startPoint = { row: target.y, col: target.x };
      } else {
        goalPoint = { row: target.y, col: target.x };
      }
      endpointMode = null;
      cv.classList.remove("picking");

      selectedCell = target;
      hoveredCell = target;
      updateCellDetail(target);
      renderEndpointState();
      refreshEndpointHint();
      scheduleRender();
      updateMarkerTooltip(event.clientX, event.clientY);
      if (startPoint && goalPoint) calculateEndpoints();
      return;
    }

    selectedCell = target;
    hoveredCell = target;
    updateCellDetail(target || selectedCell);
    scheduleRender();
    updateMarkerTooltip(event.clientX, event.clientY);
  });

  cv.addEventListener("pointerleave", () => {
    if (pointers.size) return;
    hideMarkerTooltip();
    hoveredCell = null;
    updateCellDetail(selectedCell);
    scheduleRender();
  });

  const endPointer = (event) => {
    pointers.delete(event.pointerId);

    if (pointers.size === 0) {
      drag = null;
      pinch = null;
      downPoint = null;
      cv.classList.remove("dragging");
    } else if (pointers.size === 1) {
      pinch = null;
      drag = [...pointers.values()][0];
    }
  };

  cv.addEventListener("pointerup", endPointer);
  cv.addEventListener("pointercancel", endPointer);

  document.getElementById("btnFitRoute")?.addEventListener("click", fitView);
  document.getElementById("btnFitLegend")?.addEventListener("click", fitView);
}

/* ───────────────── F3-09: PILIH TITIK & PERINTAH ───────────── */
function endpointCommand() {
  if (!startPoint || !goalPoint) return "";

  const file = baseName(map.source) || "map_01.txt";
  return `./paretopath --map maps/${file} ` +
    `--start ${startPoint.row} ${startPoint.col} ` +
    `--goal ${goalPoint.row} ${goalPoint.col} --out result.json`;
}

function renderEndpointState() {
  const startBtn = document.getElementById("btnSetStart");
  const goalBtn = document.getElementById("btnSetGoal");
  if (startBtn) startBtn.setAttribute("aria-pressed", endpointMode === "start" ? "true" : "false");
  if (goalBtn) goalBtn.setAttribute("aria-pressed", endpointMode === "goal" ? "true" : "false");

  const both = Boolean(startPoint && goalPoint);
  const one = Boolean(startPoint || goalPoint);
  const badge = document.getElementById("endpointBadge");
  if (badge) {
    badge.dataset.kind = both ? "ok" : one ? "warn" : "idle";
    badge.textContent = both ? "Lengkap" : one ? "Sebagian" : "Belum dipilih";
  }

  const startLabel = document.getElementById("startLabel");
  if (startLabel) {
    startLabel.textContent = startPoint ? `(${startPoint.row}, ${startPoint.col})` : "—";
  }
  const goalLabel = document.getElementById("goalLabel");
  if (goalLabel) {
    goalLabel.textContent = goalPoint ? `(${goalPoint.row}, ${goalPoint.col})` : "—";
  }

  const summary = document.getElementById("routePointSummary");
  if (summary) {
    summary.textContent = startPoint && goalPoint
      ? `(${startPoint.row}, ${startPoint.col}) → (${goalPoint.row}, ${goalPoint.col})`
      : startPoint
        ? `(${startPoint.row}, ${startPoint.col}) → …`
        : goalPoint
          ? `… → (${goalPoint.row}, ${goalPoint.col})`
          : "A → F";
  }

  const command = endpointCommand();
  const box = document.getElementById("commandBox");
  if (box) box.hidden = command === "";
  const code = document.getElementById("commandText");
  if (code) code.textContent = command;

  const copyBtn = document.getElementById("btnCopyCommand");
  if (copyBtn) copyBtn.textContent = "Salin";
}

function refreshEndpointHint() {
  const hint = document.getElementById("endpointHint");
  if (!hint) return;

  hint.dataset.kind = "normal";
  if (endpointMode === "start") {
    hint.textContent = "Klik kotak di peta untuk titik awal.";
  } else if (endpointMode === "goal") {
    hint.textContent = "Klik kotak di peta untuk titik tujuan.";
  } else if (startPoint && goalPoint) {
    hint.textContent = "Kedua titik siap. Hasil otomatis dihitung di server.";
  } else if (startPoint) {
    hint.textContent = "Set Goal, lalu klik kotak tujuan di peta.";
  } else if (goalPoint) {
    hint.textContent = "Set Start, lalu klik kotak awal di peta.";
  } else {
    hint.textContent = "Pilih Set Start atau Set Goal, lalu klik kotak di peta.";
  }
}

function showEndpointError(message) {
  const hint = document.getElementById("endpointHint");
  if (!hint) return;
  hint.dataset.kind = "error";
  hint.textContent = message;
}

function setEndpointMode(mode) {
  endpointMode = endpointMode === mode ? null : mode;
  cv.classList.toggle("picking", Boolean(endpointMode));
  renderEndpointState();
  refreshEndpointHint();
  scheduleRender();
}

async function copyText(text) {
  try {
    if (navigator.clipboard && window.isSecureContext) {
      await navigator.clipboard.writeText(text);
      return true;
    }
  } catch (_) {
    // Jatuh ke cara lama bila izin clipboard ditolak.
  }

  try {
    const area = document.createElement("textarea");
    area.value = text;
    area.setAttribute("readonly", "");
    area.style.position = "fixed";
    area.style.left = "-9999px";
    document.body.appendChild(area);
    area.select();
    const ok = document.execCommand("copy");
    document.body.removeChild(area);
    return ok;
  } catch (_) {
    return false;
  }
}

function bindEndpointPicker() {
  document.getElementById("btnSetStart")?.addEventListener("click", () => setEndpointMode("start"));
  document.getElementById("btnSetGoal")?.addEventListener("click", () => setEndpointMode("goal"));

  const copyBtn = document.getElementById("btnCopyCommand");
  copyBtn?.addEventListener("click", async () => {
    const command = endpointCommand();
    if (!command) return;

    const ok = await copyText(command);
    copyBtn.textContent = ok ? "Tersalin" : "Gagal";
    setTimeout(() => { copyBtn.textContent = "Salin"; }, 1600);
  });

  renderEndpointState();
  refreshEndpointHint();
}

/* ─────────────────────────── LEGENDA ────────────────────────── */
function formatNumber(value) {
  return Number(value).toLocaleString("id-ID");
}

function typeInfo(char) {
  return CELL_TYPES[char] || UNKNOWN_TYPE;
}

function typeColor(char) {
  const info = typeInfo(char);
  return isDarkTheme ? info.dark : info.light;
}

function weightText(char) {
  const info = typeInfo(char);
  if (!info.weight) return "Tidak dapat dilalui";

  const [distance, time, energy, cost] = info.weight;
  return `${distance.toFixed(1)} km · ${time} mnt · ${energy} Wh · Rp${formatNumber(cost)}`;
}

function buildLegend() {
  const list = document.getElementById("legendList");
  const countLabel = document.getElementById("legendCount");
  if (!list) return;

  if (!map.loaded) {
    if (countLabel) countLabel.textContent = "—";
    list.innerHTML = `<p class="px-2 py-3 text-xs text-zinc-400">Legenda akan dimuat dari data peta.</p>`;
    return;
  }

  const present = CELL_ORDER.filter((char) => (map.counts.get(char) || 0) > 0);
  if (countLabel) countLabel.textContent = `${present.length} Jenis`;

  list.innerHTML = CELL_ORDER.map((char) => {
    const info = typeInfo(char);
    const count = map.counts.get(char) || 0;

    return `
      <div class="legendItem" role="listitem">
        <span class="legendSwatch" style="background:${typeColor(char)}"></span>
        <span class="legendText">
          <span class="legendNameRow">
            <span class="legendName">${info.label}</span>
            <span class="legendChar">${info.char}</span>
          </span>
          <span class="legendMeta">${weightText(char)}</span>
        </span>
        <span class="legendCount">${formatNumber(count)}</span>
      </div>`;
  }).join("");
}

/* ─────────────────────────── INFO PETA ──────────────────────── */
function infoRow(label, value) {
  return `<div class="infoRow"><span>${label}</span><strong>${value}</strong></div>`;
}

function buildMapInfo() {
  const container = document.getElementById("mapInfo");
  const badge = document.getElementById("infoBadge");
  if (!container || !map.loaded) return;

  const total = N * N;
  const blocked = total - map.roadCount;
  const source = map.autoLoaded ? `${map.source} · otomatis` : map.source;

  if (badge) badge.textContent = `${formatNumber(total)} Sel`;

  const rows = [
    infoRow("Ukuran grid", `${N} × ${N}`),
    infoRow("Dapat dilalui", formatNumber(map.roadCount)),
    infoRow("Rintangan", formatNumber(blocked)),
  ];

  if (map.custom) {
    rows.push(infoRow("Mode", "Koridor peta kedua"));
  } else {
    rows.push(infoRow("Rata-rata macet", `${Math.round(map.macAvg * 100)}%`));
    rows.push(infoRow("Seed", map.seed));
  }

  rows.push(infoRow("Sumber", source));
  rows.push(`<p class="infoNote">Tujuh tipe kotak types.h · bobot multiobjektif jarak · waktu · energi · biaya.</p>`);
  container.innerHTML = rows.join("");
}

/* ─────────────── F3-10: MUAT PETA OTOMATIS DARI FILE ────────── */
/* Peta demo hanya satu (maps/map_01.txt), jadi file langsung
   dibaca saat halaman dibuka. Grid hasil generator tetap dipakai
   sebagai cadangan bila halaman dibuka lewat file:// atau fetch gagal. */
function parseMapText(text) {
  const raw = String(text).replace(/\r/g, "").trim().split("\n");
  if (raw.length === 0 || raw[0].trim() === "") {
    throw new Error("File peta kosong.");
  }

  const header = raw[0].trim().split(/\s+/).map(Number);
  const hasHeader = header.length === 2 &&
    header.every((value) => Number.isInteger(value) && value > 0);
  const lines = hasHeader ? raw.slice(1) : raw;

  if (lines.length !== MAP_SIZE) {
    throw new Error(`Tinggi peta ${lines.length}, seharusnya ${MAP_SIZE}.`);
  }
  if (lines.some((line) => line.length !== MAP_SIZE)) {
    throw new Error(`Lebar peta harus ${MAP_SIZE} kolom.`);
  }
  if (hasHeader && (header[0] !== MAP_SIZE || header[1] !== MAP_SIZE)) {
    throw new Error(`Header peta ${header[0]}×${header[1]}, seharusnya ${MAP_SIZE}×${MAP_SIZE}.`);
  }

  const allowed = new Set(CELL_ORDER);
  const cells = [];
  for (const line of lines) {
    for (const char of line) {
      if (!allowed.has(char)) throw new Error(`Karakter peta tidak dikenal: ${char}`);
      cells.push(char);
    }
  }

  return { cells };
}

function applyMapText(parsed, source, custom = false) {
  const counts = new Map();
  let walkable = 0;

  for (const char of parsed.cells) {
    counts.set(char, (counts.get(char) || 0) + 1);
    if (char !== "#") walkable++;
  }

  map.cells = parsed.cells;
  map.counts = counts;
  map.roadCount = walkable;
  map.source = source;
  map.autoLoaded = !custom;
  map.custom = custom;
  map.loaded = true;

  if (custom) {
    map.macAvg = 0;
    map.seed = "custom";
  }

  syncMapLabels();
  scheduleRender();
}

async function autoLoadMap() {
  // Peta demo hanya satu (maps/map_01.txt). Bila dibuka lewat file:// atau fetch gagal,
  // tetap gunakan grid bawaan seed 20261124 yang identik dengan maps/map_01.txt
  // agar perintah CLI dan pencocokan result.json tetap memakai map_01.txt.
  if (window.location.protocol === "file:") {
    map.custom = false;
    map.source = "maps/map_01.txt";
    map.autoLoaded = true;
    buildMapInfo();
    setMapLoadHint("Peta aktif: maps/map_01.txt");
    return;
  }

  try {
    const res = await fetch("maps/map_01.txt", { cache: "no-store" });
    if (!res.ok) throw new Error(`HTTP ${res.status}`);
    applyMapText(parseMapText(await res.text()), "maps/map_01.txt");
    setMapLoadHint("Peta aktif: maps/map_01.txt");
  } catch (_) {
    map.custom = false;
    map.source = "maps/map_01.txt";
    map.autoLoaded = true;
    buildMapInfo();
    setMapLoadHint("Peta aktif: maps/map_01.txt");
  }
}

function setMapLoadHint(message, kind = "ok") {
  const hint = document.getElementById("mapLoadHint");
  if (!hint) return;
  hint.textContent = message;
  hint.dataset.kind = kind;
}

/* F3-14: memuat peta kedua (mis. maps/map_02.txt) lewat file picker. */
function clearResultState() {
  loadedResult = null;
  activeRouteIndex = null;
  showAllRoutes = false;
  startPoint = null;
  goalPoint = null;
  hideMarkerTooltip();
  setResultBadge("idle", "Belum dimuat");
  const meta = document.getElementById("resultMeta");
  if (meta) meta.innerHTML = "Pilih file <code>result.json</code> hasil program C++.";
  setResultWarnings([], []);
  renderRouteTable();
  renderTradeoff();
  renderComparison();
  renderEndpointState();
  refreshEndpointHint();
  scheduleRender();
}

function loadMapFile(file) {
  if (!file) return;

  const reader = new FileReader();
  reader.onload = () => {
    try {
      const parsed = parseMapText(String(reader.result).replace(/^\uFEFF/, ""));
      applyMapText(parsed, `maps/${file.name}`, true);
      clearResultState();
      setMapLoadHint(`Peta aktif: maps/${file.name} (${N}×${N}).`);
    } catch (error) {
      setMapLoadHint(`Gagal memuat peta: ${error.message}`, "error");
    }
  };
  reader.onerror = () => {
    setMapLoadHint("File peta tidak dapat dibaca oleh browser.", "error");
  };
  reader.readAsText(file);
}

function bindMapLoader() {
  const button = document.getElementById("btnLoadMap");
  const input = document.getElementById("mapFile");
  if (!button || !input) return;

  button.addEventListener("click", () => input.click());
  input.addEventListener("change", () => {
    const file = input.files && input.files[0];
    input.value = "";
    if (file) loadMapFile(file);
  });
}

/* ─────────────────────────── DETAIL SEL ─────────────────────── */
function updateCellDetail(target) {
  const detail = document.getElementById("cellDetail");
  const badge = document.getElementById("cellBadge");
  if (!detail || !badge) return;

  if (!target) {
    badge.textContent = "—";
    badge.className = "text-[11px] font-medium px-2 py-0.5 rounded-md bg-zinc-100 text-zinc-500 tabular-nums";
    detail.innerHTML = "Arahkan kursor ke sel peta untuk melihat detail.";
    return;
  }

  const info = typeInfo(target.char);
  badge.textContent = `${target.x}, ${target.y}`;
  badge.className = "text-[11px] font-medium px-2 py-0.5 rounded-md bg-zinc-100 text-zinc-600 tabular-nums";

  const rows = [
    infoRow("Jenis kotak", `${info.char} · ${info.label}`),
  ];

  if (map.custom && target.road) {
    rows.push(infoRow("Koridor", "Peta kedua"));
  } else if (target.road && target.cls >= 0) {
    rows.push(infoRow("Kelas jalan", ROAD_CLASS_LABELS[target.cls] || "—"));
    rows.push(infoRow("Kemacetan", `${Math.round(target.mac * 100)}%`));
  } else {
    const terrain = target.terrain === 2 ? "Air" : target.terrain === 3 ? "Taman" : "Bangunan / tanah";
    rows.push(infoRow("Area", terrain));
  }

  if (!map.custom) rows.push(infoRow("Zona", ZONE_LABELS[target.zone] || "Luar"));
  rows.push(infoRow("Bobot", weightText(target.char)));
  rows.push(
    `<p class="infoNote">${target.road
      ? "Dapat dilalui oleh pencarian rute."
      : "Rintangan — tidak dapat dilalui."}</p>`
  );

  detail.innerHTML = rows.join("");
}

/* ─────────────────────────── PANEL ──────────────────────────── */
const PANEL_IDS = {
  route: "routeSidebar",
  layers: "layerSidebar",
  legend: "legendSidebar",
};

const PANEL_BUTTONS = {
  route: "btnToggleRoutes",
  layers: "btnToggleLayers",
  legend: "btnToggleLegend",
};

let activePanel = null;

function setActivePanel(panel) {
  if (activePanel === panel) panel = null;
  activePanel = panel;

  for (const [key, id] of Object.entries(PANEL_IDS)) {
    const el = document.getElementById(id);
    if (!el) continue;
    const open = key === panel;
    el.classList.toggle("panel-open", open);
  }

  for (const [key, id] of Object.entries(PANEL_BUTTONS)) {
    const button = document.getElementById(id);
    if (!button) continue;
    const open = key === panel;
    button.classList.toggle("active", open);
    button.setAttribute("aria-expanded", String(open));
  }

  document.body.classList.toggle("panel-active", panel !== null);
}

function bindPanelManager() {
  document.getElementById("btnToggleRoutes")?.addEventListener("click", (event) => {
    event.stopPropagation();
    setActivePanel("route");
  });

  document.getElementById("btnToggleLayers")?.addEventListener("click", (event) => {
    event.stopPropagation();
    setActivePanel("layers");
  });

  document.getElementById("btnToggleLegend")?.addEventListener("click", (event) => {
    event.stopPropagation();
    setActivePanel("legend");
  });

  document.getElementById("routeCollapse")?.addEventListener("click", (event) => {
    event.stopPropagation();
    setActivePanel(null);
  });

  document.getElementById("layerCollapse")?.addEventListener("click", (event) => {
    event.stopPropagation();
    setActivePanel(null);
  });

  document.getElementById("legendCollapse")?.addEventListener("click", (event) => {
    event.stopPropagation();
    setActivePanel(null);
  });

  window.addEventListener("keydown", (event) => {
    if (event.key === "Escape") setActivePanel(null);
  });

  setActivePanel(window.innerWidth > 900 ? "route" : null);
}

/* ─────────────────────────── LAPISAN PETA ───────────────────── */
function buildLayerControls() {
  const panel = document.getElementById("layerPanel");
  if (!panel) return;

  panel.innerHTML = "";

  for (const layer of LAYER_CONTROLS) {
    const button = document.createElement("button");
    button.type = "button";
    button.className = "sideLayer";
    button.dataset.layer = layer.key;

    button.innerHTML = `
      <span class="sideLayerTop">
        <span class="sideLayerIcon">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">${layer.icon}</svg>
        </span>
        <span class="sideLayerName">${layer.label}</span>
        <span class="sideLayerBadge">Aktif</span>
        <span class="sideSwitch" aria-hidden="true"><span></span></span>
      </span>
      <span class="sideLayerMeta">${layer.meta}</span>`;

    const sync = () => {
      const on = CONFIG.layers[layer.key];
      button.setAttribute("aria-pressed", String(on));
      button.querySelector(".sideLayerBadge").textContent = on ? "Aktif" : "Nonaktif";
    };

    sync();

    button.addEventListener("click", () => {
      CONFIG.layers[layer.key] = !CONFIG.layers[layer.key];
      sync();
      updateLayerCount();
      scheduleRender();
    });

    panel.appendChild(button);
  }

  updateLayerCount();
}

function updateLayerCount() {
  const total = LAYER_CONTROLS.length;
  const active = LAYER_CONTROLS.reduce(
    (count, layer) => count + (CONFIG.layers[layer.key] ? 1 : 0),
    0
  );

  const el = document.getElementById("layerCount");
  if (el) el.textContent = `${active}/${total} Aktif`;
}

/* ─────────────────── F3-10: TABEL RUTE ──────────────────────── */
const ROUTE_CRITERIA = [
  { key: "distance", label: "Terpendek" },
  { key: "time", label: "Tercepat" },
  { key: "energy", label: "Hemat Energi" },
  { key: "cost", label: "Termurah" },
];
const ROUTE_BAR_COLORS = ["bg-emerald-300", "bg-amber-300", "bg-sky-300", "bg-violet-300"];

let activeRouteIndex = null;
let showAllRoutes = false;

function currentRoutes() {
  return loadedResult && Array.isArray(loadedResult.routes) ? loadedResult.routes : [];
}

function comparisonRouteIndices() {
  const singles = loadedResult && Array.isArray(loadedResult.singles)
    ? loadedResult.singles
    : [];
  const seen = new Set();
  const indices = [];

  singles.forEach((single) => {
    if (!isPlainObject(single) || !isIntegerValue(single.matchesRoute)) return;

    const index = Number(single.matchesRoute);
    if (seen.has(index)) return;

    seen.add(index);
    indices.push(index);
  });

  return indices;
}

function ensureActiveRoute(visibleRoutes) {
  if (!Array.isArray(visibleRoutes) || visibleRoutes.length === 0) {
    activeRouteIndex = null;
    return;
  }

  const selected = visibleRoutes.find((route) =>
    Number(route.index) === Number(activeRouteIndex)
  );
  if (!selected) {
    activeRouteIndex = Number(visibleRoutes[0].index);
  }
}

function routeMatchesMap() {
  if (!loadedResult || !isPlainObject(loadedResult.map)) return false;

  return loadedResult.map.width === map.width &&
    loadedResult.map.height === map.height &&
    baseName(loadedResult.map.file) === baseName(map.source);
}

function bestRouteCriteria(route, routes) {
  return ROUTE_CRITERIA.filter((criterion) => {
    const values = routes
      .map((item) => item.total && item.total[criterion.key])
      .filter((value) => isNumberValue(value));
    if (values.length === 0) return false;

    const min = Math.min(...values);
    return route.total && Math.abs(route.total[criterion.key] - min) < 1e-9;
  });
}

function bestTagsForRoute(route, singles) {
  if (!Array.isArray(singles)) return [];

  return ROUTE_CRITERIA.filter((criterion) => {
    const single = singles.find((item) =>
      isPlainObject(item) && item.criterion === criterion.key
    );
    return Boolean(single) && isIntegerValue(single.matchesRoute) &&
      Number(single.matchesRoute) === Number(route.index);
  });
}

function renderRoutesToggle() {
  const footer = document.getElementById("routesFooter");
  const button = document.getElementById("btnShowAllRoutes");
  if (!footer || !button) return;

  const hasRoutes = Boolean(loadedResult) &&
    Array.isArray(loadedResult.routes) &&
    loadedResult.routes.length > 0;
  const hasComparison = comparisonRouteIndices().length > 0;

  footer.hidden = !hasRoutes;
  button.hidden = !hasRoutes;
  button.textContent = showAllRoutes
    ? hasComparison ? "Tampilkan rute perbandingan" : "Tampilkan rute terpilih"
    : "Lihat semua rute";
  button.setAttribute("aria-expanded", String(showAllRoutes));
  button.setAttribute("aria-controls", "routeList");
}

function routeMetric(label, value) {
  return `<span class="route-metric"><em>${label}</em><b>${value}</b></span>`;
}

function renderRouteTable() {
  const list = document.getElementById("routeList");
  const badge = document.getElementById("routeCountBadge");
  const title = document.getElementById("routesCardTitle");
  if (!list) {
    renderRoutesToggle();
    return;
  }

  const routes = currentRoutes();
  const singles = loadedResult && Array.isArray(loadedResult.singles)
    ? loadedResult.singles
    : [];
  const hasRoutes = Boolean(loadedResult) && routes.length > 0;

  const comparisonSet = new Set(comparisonRouteIndices());
  const comparisonRoutes = routes.filter((route) =>
    comparisonSet.has(Number(route.index))
  );
  const defaultRoutes = comparisonRoutes.length > 0
    ? comparisonRoutes
    : routes.slice(0, 1);
  const visibleRoutes = showAllRoutes ? routes : defaultRoutes;

  ensureActiveRoute(visibleRoutes);

  let countText = "Belum ada rute";
  if (loadedResult) {
    if (loadedResult.status === "no_route") countText = "Tanpa rute";
    else if (loadedResult.status === "truncated") {
      countText = showAllRoutes
        ? `${routes.length} Rute · terpotong`
        : `${visibleRoutes.length} dari ${routes.length} · terpotong`;
    } else {
      countText = showAllRoutes
        ? `${routes.length} Rute`
        : `${visibleRoutes.length} dari ${routes.length}`;
    }
  }
  if (badge) badge.textContent = countText;
  if (title) {
    if (!hasRoutes) title.textContent = "Daftar Rute";
    else if (showAllRoutes) title.textContent = "Semua Rute";
    else if (comparisonRoutes.length > 0) title.textContent = "Rute Perbandingan";
    else title.textContent = "Rute Terpilih";
  }

  if (!loadedResult) {
    activeRouteIndex = null;
    list.innerHTML = `<p class="route-empty">
      Muat <code>result.json</code> di panel Lapisan untuk menampilkan rute.
    </p>`;
    renderRoutesToggle();
    return;
  }

  if (routes.length === 0) {
    activeRouteIndex = null;
    list.innerHTML = `<p class="route-empty">
      Tidak ada jalur untuk titik ini${loadedResult.status === "no_route" ? "" : " pada hasil yang dimuat"}.
    </p>`;
    renderRoutesToggle();
    return;
  }

  const notes = [];
  if (!routeMatchesMap()) {
    notes.push("Peta di JSON berbeda dengan peta yang tampil; jalur tidak digambar.");
  }
  if (loadedResult.status === "truncated") {
    notes.push("Hasil terpotong batas label; rute mungkin belum lengkap.");
  }

  const hasSingleMatches = singles.some((single) =>
    isPlainObject(single) && isIntegerValue(single.matchesRoute)
  );

  const rows = visibleRoutes.map((route) => {
    const tagCriteria = hasSingleMatches
      ? bestTagsForRoute(route, singles)
      : bestRouteCriteria(route, routes);
    const tags = tagCriteria
      .map((criterion) => `<span class="route-tag" data-criterion="${criterion.key}">${criterion.label}</span>`)
      .join("");

    return `<button type="button" class="route-row" data-route-index="${route.index}" aria-pressed="false">
      <span class="route-row-head">
        <span class="route-num">Rute ${route.index}</span>
        <span class="route-tags">${tags}</span>
        <span class="route-steps">${formatNumber(route.steps)} lkh</span>
      </span>
      <span class="route-nick">${escapeHtml(route.nickname)}</span>
      <span class="route-metrics">
        ${routeMetric("Jarak", formatNumber(route.total.distance))}
        ${routeMetric("Waktu", `${formatNumber(route.total.time)} mnt`)}
        ${routeMetric("Energi", formatNumber(route.total.energy))}
        ${routeMetric("Biaya", `Rp ${formatNumber(route.total.cost)}`)}
      </span>
    </button>`;
  }).join("");

  const noteHtml = notes
    .map((note) => `<p class="route-note">${escapeHtml(note)}</p>`)
    .join("");

  list.innerHTML = noteHtml + rows;
  list.querySelectorAll(".route-row").forEach((row) => {
    row.addEventListener("click", () => selectRoute(Number(row.dataset.routeIndex)));
  });

  updateRouteSelection();
  renderRoutesToggle();
}

function renderTradeoff() {
  const bars = document.getElementById("tradeoffBars");
  if (!bars) return;

  const routes = currentRoutes();
  if (routes.length === 0) {
    bars.innerHTML = `<p class="route-empty">Belum ada rute.</p>`;
    updateRouteSelection();
    return;
  }

  const maxTime = Math.max(1, ...routes.map((route) => route.total.time));
  const maxCost = Math.max(1, ...routes.map((route) => route.total.cost));

  bars.innerHTML = routes.map((route, i) => {
    const timePct = Math.max(2, Math.round((route.total.time / maxTime) * 100));
    const costPct = Math.max(2, Math.round((route.total.cost / maxCost) * 100));
    const color = ROUTE_BAR_COLORS[i % ROUTE_BAR_COLORS.length];

    return `<div class="tradeoff-row space-y-1 transition-opacity" data-route-index="${route.index}">
      <div class="flex justify-between text-[11px]">
        <span class="font-medium text-zinc-800">Rute ${route.index}</span>
        <span class="text-zinc-500 tabular-nums">${formatNumber(route.total.time)} mnt / Rp ${formatNumber(route.total.cost)}</span>
      </div>
      <div class="grid grid-cols-2 gap-1.5">
        <div class="h-2 bg-zinc-100 rounded-full overflow-hidden"><div class="h-full ${color} rounded-full" style="width:${timePct}%"></div></div>
        <div class="h-2 bg-zinc-100 rounded-full overflow-hidden"><div class="h-full bg-zinc-300 rounded-full" style="width:${costPct}%"></div></div>
      </div>
    </div>`;
  }).join("");

  updateRouteSelection();
}

function updateRouteSelection() {
  document.querySelectorAll(".route-row").forEach((row) => {
    const active = activeRouteIndex !== null &&
      Number(row.dataset.routeIndex) === activeRouteIndex;
    row.setAttribute("aria-pressed", active ? "true" : "false");
  });

  document.querySelectorAll(".tradeoff-row").forEach((row) => {
    const active = activeRouteIndex !== null &&
      Number(row.dataset.routeIndex) === activeRouteIndex;
    row.classList.toggle("opacity-40", activeRouteIndex !== null && !active);
  });

  const route = currentRoutes().find((item) => item.index === activeRouteIndex);
  const label = document.getElementById("chart-active-label");
  if (label) {
    label.textContent = route ? `Rute ${route.index} · ${route.nickname}` : "—";
    label.title = route ? route.nickname : "";
  }
}

/* ───────────────── F3-11: PERBANDINGAN & STATISTIK ───────────── */
const SINGLE_CRITERIA = [
  { key: "distance", label: "Jarak" },
  { key: "time", label: "Waktu" },
  { key: "energy", label: "Energi" },
  { key: "cost", label: "Biaya" },
];

function singleTotalText(total) {
  return `${formatNumber(total.distance)} km · ${formatNumber(total.time)} mnt · ` +
    `${formatNumber(total.energy)} Wh · Rp ${formatNumber(total.cost)}`;
}

function routeBestInAllCriteria(route, routes) {
  return ROUTE_CRITERIA.every((criterion) => {
    const values = routes
      .map((item) => item.total && item.total[criterion.key])
      .filter((value) => isNumberValue(value));
    if (values.length === 0) return false;

    const min = Math.min(...values);
    return route.total && Math.abs(route.total[criterion.key] - min) < 1e-9;
  });
}

function renderComparison() {
  const list = document.getElementById("singlesList");
  const stats = document.getElementById("searchStats");
  const badge = document.getElementById("comparisonBadge");
  const overallNote = document.getElementById("overallNote");
  if (!list || !stats) return;

  if (!loadedResult) {
    if (badge) badge.textContent = "—";
    if (overallNote) overallNote.hidden = true;
    list.innerHTML = `<p class="route-empty">Muat <code>result.json</code> untuk perbandingan dan statistik.</p>`;
    stats.innerHTML = "";
    return;
  }

  const singles = Array.isArray(loadedResult.singles) ? loadedResult.singles : [];
  const paretoOnly = isIntegerValue(loadedResult.paretoOnlyCount)
    ? loadedResult.paretoOnlyCount
    : 0;

  if (badge) {
    badge.textContent = singles.length > 0 ? `${singles.length} Pembanding` : "—";
  }

  const routes = currentRoutes();
  const bestOverall = routes.find((route) => routeBestInAllCriteria(route, routes));
  if (overallNote) {
    if (loadedResult.status === "no_route") {
      overallNote.hidden = true;
    } else {
      overallNote.hidden = false;
      overallNote.textContent = bestOverall
        ? `Rute ${bestOverall.index} terbaik di semua kriteria.`
        : "Tidak ada rute yang terbaik di semua kriteria sekaligus; “overall” butuh definisi bobot prioritas.";
    }
  }

  if (singles.length === 0) {
    list.innerHTML = `<p class="route-empty">Tidak ada data Dijkstra untuk titik ini.</p>`;
  } else {
    list.innerHTML = singles.map((single) => {
      const criterion = SINGLE_CRITERIA.find((item) => item.key === single.criterion) ||
        { label: single.criterion };
      const match = single.matchesRoute;
      return `<div class="single-row" data-match="${match === null ? "null" : match}">
        <span class="single-criterion">${escapeHtml(criterion.label)}</span>
        <span class="single-total">${singleTotalText(single.total)}</span>
        <span class="single-match">${match === null ? "Tidak ada pasangan" : `Rute ${match}`}</span>
      </div>`;
    }).join("");
  }

  const info = loadedResult.stats || {};
  const truncated = Boolean(info.truncated);
  const routeCount = currentRoutes().length;
  const note = singles.length === 0
    ? `<p class="pareto-note is-muted">Tidak ada hasil Dijkstra untuk titik ini.</p>`
    : paretoOnly > 0
      ? `<p class="pareto-note"><strong>Hanya ditemukan Pareto:</strong> ${paretoOnly} dari ${routeCount} rute Pareto tidak ada pasangannya di hasil Dijkstra.</p>`
      : `<p class="pareto-note is-muted">Semua rute Pareto punya pasangan di hasil Dijkstra.</p>`;

  stats.innerHTML = `
    <div class="stat-grid">
      <div class="stat-cell"><em>Label dibuat</em><b>${formatNumber(info.labelsCreated)}</b></div>
      <div class="stat-cell"><em>Label dipangkas</em><b>${formatNumber(info.labelsPruned)}</b></div>
      <div class="stat-cell"><em>Waktu</em><b>${formatResultTime(info.timeMs)}</b></div>
      <div class="stat-cell ${truncated ? "is-warning" : ""}"><em>Status</em><b>${truncated ? "Terpotong" : "Lengkap"}</b></div>
    </div>
    ${note}
  `;
}

function selectRoute(index) {
  activeRouteIndex = index;
  updateRouteSelection();
  scheduleRender();
}

function bindRouteTable() {
  renderRouteTable();
  renderTradeoff();
  renderComparison();
}

function bindRoutesToggle() {
  const button = document.getElementById("btnShowAllRoutes");
  if (!button) return;

  button.addEventListener("click", () => {
    showAllRoutes = !showAllRoutes;
    renderRouteTable();
    renderTradeoff();
    renderComparison();
    scheduleRender();
    document.getElementById("routeSidebar")?.scrollTo({ top: 0 });
  });
}

/* ─────────────────── F3-08: MUAT HASIL JSON ─────────────────── */
const RESULT_STATUS_LABEL = {
  ok: "ok",
  no_route: "tanpa rute",
  truncated: "terpotong",
};

let loadedResult = null;

function isPlainObject(value) {
  return value !== null && typeof value === "object" && !Array.isArray(value);
}

function isNumberValue(value) {
  return typeof value === "number" && Number.isFinite(value);
}

function isIntegerValue(value) {
  return Number.isInteger(value);
}

function isCoordinate(value) {
  return isPlainObject(value) &&
    isIntegerValue(value.row) && value.row >= 0 &&
    isIntegerValue(value.col) && value.col >= 0;
}

function isCostVector(value) {
  return isPlainObject(value) &&
    ["distance", "time", "energy", "cost"].every(
      (key) => isNumberValue(value[key]) && value[key] >= 0
    );
}

function escapeHtml(value) {
  return String(value).replace(/[&<>"']/g, (char) => ({
    "&": "&amp;",
    "<": "&lt;",
    ">": "&gt;",
    '"': "&quot;",
    "'": "&#39;",
  }[char]));
}

function baseName(path) {
  return String(path || "")
    .split(/[\\/]/)
    .pop()
    .replace(/\s*\([^)]*\)\s*$/, "")
    .trim();
}

function samePoint(a, b) {
  return Array.isArray(a) && Array.isArray(b) &&
    a[0] === b[0] && a[1] === b[1];
}

const COST_KEYS = ["distance", "time", "energy", "cost"];
const COST_EPSILON = 1e-9;

function sameCost(a, b) {
  if (!isCostVector(a) || !isCostVector(b)) return false;
  return COST_KEYS.every((key) => Math.abs(a[key] - b[key]) <= COST_EPSILON);
}

/* Jumlah rute Pareto yang tidak ada pasangannya di hasil Dijkstra. */
function countParetoOnlyRoutes(routes, singles) {
  if (!Array.isArray(routes) || !Array.isArray(singles)) return -1;
  return routes.filter((route) =>
    !singles.some((single) => sameCost(route && route.total, single && single.total))
  ).length;
}

function validateRoute(route, index, data, fail, warn) {
  const at = `routes[${index}]`;

  if (!isPlainObject(route)) {
    fail(`${at} wajib berupa objek.`);
    return;
  }

  if (!isIntegerValue(route.index) || route.index < 1) {
    fail(`${at}.index harus bilangan bulat >= 1.`);
  } else if (route.index !== index + 1) {
    warn(`${at}.index sebaiknya ${index + 1}.`);
  }

  if (typeof route.nickname !== "string") {
    fail(`${at}.nickname wajib berupa teks.`);
  }
  if (!isCostVector(route.total)) {
    fail(`${at}.total wajib berisi distance, time, energy, dan cost berupa angka >= 0.`);
  }
  if (!isIntegerValue(route.steps) || route.steps < 0) {
    fail(`${at}.steps harus bilangan bulat >= 0.`);
  }

  if (!Array.isArray(route.path)) {
    fail(`${at}.path wajib berupa daftar.`);
    return;
  }
  if (route.path.length === 0) {
    fail(`${at}.path tidak boleh kosong.`);
  }

  route.path.forEach((point, pointIndex) => {
    if (!Array.isArray(point) || point.length !== 2 ||
        !isIntegerValue(point[0]) || !isIntegerValue(point[1])) {
      fail(`${at}.path[${pointIndex}] harus berupa [baris, kolom] bilangan bulat.`);
      return;
    }

    const mapInfo = data.map;
    if (isPlainObject(mapInfo) && isIntegerValue(mapInfo.width) && isIntegerValue(mapInfo.height)) {
      if (point[0] < 0 || point[1] < 0 ||
          point[0] >= mapInfo.height || point[1] >= mapInfo.width) {
        warn(`${at}.path[${pointIndex}] berada di luar ukuran peta ${mapInfo.width}×${mapInfo.height}.`);
      }
    }
  });

  if (isIntegerValue(route.steps) && route.path.length > 0 &&
      route.steps !== route.path.length - 1) {
    warn(`${at}.steps ${route.steps} tidak sama dengan jumlah langkah ${route.path.length - 1}.`);
  }
  if (isCoordinate(data.start) && route.path.length > 0 &&
      Array.isArray(route.path[0]) &&
      !samePoint(route.path[0], [data.start.row, data.start.col])) {
    warn(`${at}.path tidak dimulai di start (${data.start.row}, ${data.start.col}).`);
  }
  if (isCoordinate(data.goal) && route.path.length > 0 &&
      Array.isArray(route.path[route.path.length - 1]) &&
      !samePoint(route.path[route.path.length - 1], [data.goal.row, data.goal.col])) {
    warn(`${at}.path tidak berakhir di goal (${data.goal.row}, ${data.goal.col}).`);
  }
}

function validateSingle(single, index, routeCount, fail) {
  const at = `singles[${index}]`;

  if (!isPlainObject(single)) {
    fail(`${at} wajib berupa objek.`);
    return;
  }

  if (!["distance", "time", "energy", "cost"].includes(single.criterion)) {
    fail(`${at}.criterion harus distance, time, energy, atau cost.`);
  }
  if (!isCostVector(single.total)) {
    fail(`${at}.total wajib berisi distance, time, energy, dan cost berupa angka >= 0.`);
  }

  const match = single.matchesRoute;
  if (!(match === null || (isIntegerValue(match) && match >= 1))) {
    fail(`${at}.matchesRoute harus null atau nomor rute >= 1.`);
  } else if (isIntegerValue(match) && routeCount >= 0 && match > routeCount) {
    fail(`${at}.matchesRoute ${match} melebihi jumlah rute (${routeCount}).`);
  }
}

/* Memeriksa bentuk dan konsistensi dasar file result.json. */
function validateResult(data) {
  const errors = [];
  const warnings = [];
  const fail = (message) => errors.push(message);
  const warn = (message) => warnings.push(message);

  if (!isPlainObject(data)) {
    fail("Isi file harus berupa objek JSON.");
    return { errors, warnings };
  }

  if (data.version !== 1) {
    fail("version harus bernilai 1.");
  }
  if (!Object.prototype.hasOwnProperty.call(RESULT_STATUS_LABEL, data.status)) {
    fail("status harus ok, no_route, atau truncated.");
  }

  if (!isPlainObject(data.map)) {
    fail("map wajib berupa objek.");
  } else {
    if (typeof data.map.file !== "string" || !data.map.file.trim()) {
      fail("map.file wajib berupa teks.");
    }
    if (!isIntegerValue(data.map.width) || data.map.width <= 0) {
      fail("map.width harus bilangan bulat lebih dari 0.");
    }
    if (!isIntegerValue(data.map.height) || data.map.height <= 0) {
      fail("map.height harus bilangan bulat lebih dari 0.");
    }
  }

  if (!isCoordinate(data.start)) {
    fail("start wajib berisi row dan col bilangan bulat >= 0.");
  }
  if (!isCoordinate(data.goal)) {
    fail("goal wajib berisi row dan col bilangan bulat >= 0.");
  }

  if (!isPlainObject(data.stats)) {
    fail("stats wajib berupa objek.");
  } else {
    if (!isIntegerValue(data.stats.labelsCreated) || data.stats.labelsCreated < 0) {
      fail("stats.labelsCreated harus bilangan bulat >= 0.");
    }
    if (!isIntegerValue(data.stats.labelsPruned) || data.stats.labelsPruned < 0) {
      fail("stats.labelsPruned harus bilangan bulat >= 0.");
    }
    if (!isNumberValue(data.stats.timeMs) || data.stats.timeMs < 0) {
      fail("stats.timeMs harus angka >= 0.");
    }
    if (typeof data.stats.truncated !== "boolean") {
      fail("stats.truncated harus true atau false.");
    }
  }

  const routes = data.routes;
  const routeCount = Array.isArray(routes) ? routes.length : -1;

  if (!Array.isArray(routes)) {
    fail("routes wajib berupa daftar.");
  } else {
    routes.forEach((route, index) => validateRoute(route, index, data, fail, warn));
  }

  if (!Array.isArray(data.singles)) {
    fail("singles wajib berupa daftar.");
  } else {
    data.singles.forEach((single, index) => validateSingle(single, index, routeCount, fail));
  }

  if (!isIntegerValue(data.paretoOnlyCount) || data.paretoOnlyCount < 0) {
    fail("paretoOnlyCount harus bilangan bulat >= 0.");
  }

  if (data.status === "no_route" && Array.isArray(routes) && routes.length > 0) {
    warn("status no_route tetapi routes tidak kosong.");
  }
  if (data.status === "ok" && Array.isArray(routes) && routes.length === 0) {
    warn("status ok tetapi tidak ada rute; seharusnya no_route.");
  }
  if (data.status === "truncated" && data.stats && data.stats.truncated === false) {
    warn("status truncated tetapi stats.truncated bernilai false.");
  }
  if (data.status !== "truncated" && data.stats && data.stats.truncated === true) {
    warn("stats.truncated bernilai true tetapi status bukan truncated.");
  }
  if (data.status === "ok" && Array.isArray(data.singles) && data.singles.length !== 4) {
    warn("status ok sebaiknya memiliki 4 hasil Dijkstra pada singles.");
  }
  if (data.status === "no_route" && Array.isArray(data.singles) && data.singles.length !== 0) {
    warn("status no_route sebaiknya memiliki singles kosong.");
  }
  if (isIntegerValue(data.paretoOnlyCount) &&
      Array.isArray(data.routes) && Array.isArray(data.singles)) {
    const actualParetoOnly = countParetoOnlyRoutes(data.routes, data.singles);
    if (actualParetoOnly !== data.paretoOnlyCount) {
      warn(`paretoOnlyCount ${data.paretoOnlyCount} tidak sama dengan jumlah rute Pareto yang tidak ada pasangannya di singles (${actualParetoOnly}).`);
    }
  }

  return { errors, warnings };
}

/* Membandingkan peta di JSON dengan peta yang sedang tampil. */
function compareResultWithMap(data) {
  const warnings = [];
  if (!isPlainObject(data.map)) return warnings;

  const width = data.map.width;
  const height = data.map.height;
  if (isIntegerValue(width) && isIntegerValue(height) &&
      (width !== map.width || height !== map.height)) {
    warnings.push(
      `Peta di JSON ${width}×${height} berbeda dengan peta yang tampil ` +
      `${map.width}×${map.height}. Jalur tidak dapat dicocokkan.`
    );
  }

  const currentFile = baseName(map.source);
  if (typeof data.map.file === "string" && currentFile &&
      baseName(data.map.file) !== currentFile) {
    warnings.push(
      `Nama file peta di JSON (${data.map.file}) berbeda dengan peta yang tampil ` +
      `(${currentFile}).`
    );
  }

  return warnings;
}

function formatResultTime(ms) {
  return isNumberValue(ms) ? `${ms.toFixed(3)} ms` : "—";
}

function setResultBadge(kind, text) {
  const badge = document.getElementById("resultBadge");
  if (!badge) return;
  badge.dataset.kind = kind;
  badge.textContent = text;
}

function setResultWarnings(errors, warnings) {
  const box = document.getElementById("resultWarnings");
  if (!box) return;

  const messages = [...errors, ...warnings];
  if (messages.length === 0) {
    box.hidden = true;
    box.innerHTML = "";
    return;
  }

  box.dataset.kind = errors.length > 0 ? "error" : "warn";
  box.hidden = false;
  box.innerHTML = messages
    .map((message) => `<div>• ${escapeHtml(message)}</div>`)
    .join("");
}

function resultSummary(data, file) {
  const mapInfo = isPlainObject(data.map) ? data.map : {};
  const stats = isPlainObject(data.stats) ? data.stats : {};
  const status = RESULT_STATUS_LABEL[data.status] || data.status || "—";
  const routeCount = Array.isArray(data.routes) ? data.routes.length : 0;
  const singleCount = Array.isArray(data.singles) ? data.singles.length : 0;
  const start = isCoordinate(data.start) ? `(${data.start.row}, ${data.start.col})` : "—";
  const goal = isCoordinate(data.goal) ? `(${data.goal.row}, ${data.goal.col})` : "—";
  const width = isIntegerValue(mapInfo.width) ? mapInfo.width : "?";
  const height = isIntegerValue(mapInfo.height) ? mapInfo.height : "?";
  const paretoOnly = isIntegerValue(data.paretoOnlyCount) ? data.paretoOnlyCount : "—";
  const labelsCreated = isIntegerValue(stats.labelsCreated) ? stats.labelsCreated : "—";
  const labelsPruned = isIntegerValue(stats.labelsPruned) ? stats.labelsPruned : "—";

  let note = "";
  if (data.status === "no_route") {
    note = "<div><strong>Tidak ada jalur</strong> untuk titik ini.</div>";
  } else if (data.status === "truncated") {
    note = "<div><strong>Hasil terpotong</strong> karena batas label; rute mungkin belum lengkap.</div>";
  }

  return `
    <div><strong>${escapeHtml(file.name)}</strong> · status <strong>${escapeHtml(status)}</strong></div>
    <div>Peta <strong>${escapeHtml(mapInfo.file || "—")}</strong> (${width}×${height}) · awal ${start} → tujuan ${goal}</div>
    <div>${routeCount} rute · ${singleCount} pembanding · hanya Pareto: <strong>${paretoOnly}</strong></div>
    <div>${labelsCreated} label · ${labelsPruned} dipangkas · ${formatResultTime(stats.timeMs)}</div>
    ${note}
  `;
}

/* ───────────────── F3-12: CASUS TEPI HASIL ───────────────── */
function resetResultView(file, headline, errors, warnings, badgeText = "Tidak valid") {
  loadedResult = null;
  activeRouteIndex = null;
  showAllRoutes = false;
  setResultBadge("error", badgeText);
  const meta = document.getElementById("resultMeta");
  if (meta) {
    meta.innerHTML = `<strong>${escapeHtml(file.name)}</strong> · ${escapeHtml(headline)}`;
  }
  setResultWarnings(errors, warnings);
  renderRouteTable();
  renderTradeoff();
  renderComparison();
  scheduleRender();
}

function renderResultError(file, message) {
  resetResultView(file, "file tidak dapat dibaca.", [message], [], "Gagal dibaca");
}

function renderResult(data, file, errors, warnings) {
  if (errors.length > 0) {
    resetResultView(
      file,
      `valid JSON, tetapi tidak sesuai kontrak (${errors.length} masalah).`,
      errors,
      warnings
    );
    return;
  }

  const statusNotes = data.status === "truncated"
    ? ["Hasil terpotong batas label; rute mungkin belum lengkap."]
    : [];
  const allWarnings = [...warnings, ...statusNotes];
  const meta = document.getElementById("resultMeta");
  if (meta) meta.innerHTML = resultSummary(data, file);

  loadedResult = data;
  hideMarkerTooltip();

  let badgeKind = "ok";
  let badgeText = "Siap";
  if (data.status === "no_route") {
    badgeText = "Tanpa rute";
    if (allWarnings.length > 0) {
      badgeKind = "warn";
      badgeText = "Tanpa rute, cek peringatan";
    }
  } else if (data.status === "truncated") {
    badgeKind = "warn";
    badgeText = allWarnings.length > 1 ? "Terpotong, cek peringatan" : "Terpotong";
  } else if (allWarnings.length > 0) {
    badgeKind = "warn";
    badgeText = "Dimuat, cek peringatan";
  }

  setResultBadge(badgeKind, badgeText);
  setResultWarnings([], allWarnings);
}

/* ───────────────── F4-05: HITUNG OTOMATIS DI SERVER ───────────────── */
function renderApiResult(data) {
  const file = { name: "api/calculate" };
  const validation = validateResult(data);
  const warnings = [...validation.warnings, ...compareResultWithMap(data)];

  renderResult(data, file, validation.errors, warnings);
  if (validation.errors.length > 0) return;

  activeRouteIndex = null;
  showAllRoutes = false;
  renderRouteTable();
  renderTradeoff();
  renderComparison();
  scheduleRender();

  document.dispatchEvent(new CustomEvent("pareto:result-loaded", {
    detail: { data, file },
  }));
}

function renderApiError(message, headline = "Gagal menghitung") {
  resetResultView({ name: "api/calculate" }, headline, [message], [], headline);
}

async function calculateEndpoints() {
  if (!startPoint || !goalPoint) return;

  const mapName = baseName(map.source) || "map_01.txt";
  const query = new URLSearchParams({
    map: `maps/${mapName}`,
    start: `${startPoint.row},${startPoint.col}`,
    goal: `${goalPoint.row},${goalPoint.col}`,
  });
  const requestId = ++calculationRequestId;

  setResultBadge("warn", "Menghitung…");
  const meta = document.getElementById("resultMeta");
  if (meta) {
    meta.innerHTML =
      "<strong>api/calculate</strong> · Menghitung rute Pareto di server C++…";
  }

  try {
    const response = await fetch(`/api/calculate?${query.toString()}`, {
      cache: "no-store",
    });

    let payload = null;
    try {
      payload = await response.json();
    } catch (_) {
      payload = null;
    }

    if (requestId !== calculationRequestId) return;

    if (!response.ok) {
      const message = payload && payload.error
        ? payload.error
        : `Server menolak permintaan (HTTP ${response.status}).`;
      renderApiError(message);
      return;
    }

    if (!payload || typeof payload !== "object" || payload.status === "error") {
      renderApiError("Respons server bukan hasil pencarian yang valid.");
      return;
    }

    renderApiResult(payload);
  } catch (error) {
    if (requestId !== calculationRequestId) return;
    const message = window.location.protocol === "file:"
      ? "Mode file:// tidak dapat memanggil server. Jalankan `python3 tools/serve_web.py`, lalu buka http://localhost:8000."
      : `Tidak dapat terhubung ke server. Pastikan tools/serve_web.py berjalan. (${error.message})`;
    renderApiError(message);
  }
}

function loadResultFile(file) {
  if (!file) return;

  setResultBadge("idle", "Membaca…");
  const reader = new FileReader();

  reader.onload = () => {
    let data;
    try {
      data = JSON.parse(String(reader.result).replace(/^\uFEFF/, ""));
    } catch (error) {
      renderResultError(file, `JSON tidak valid: ${error.message}`);
      return;
    }

    const validation = validateResult(data);
    const warnings = [...validation.warnings, ...compareResultWithMap(data)];
    renderResult(data, file, validation.errors, warnings);

    if (validation.errors.length === 0 && routeMatchesMap()) {
      if (isCoordinate(data.start)) {
        startPoint = { row: data.start.row, col: data.start.col };
      }
      if (isCoordinate(data.goal)) {
        goalPoint = { row: data.goal.row, col: data.goal.col };
      }
      renderEndpointState();
      refreshEndpointHint();
    }

    activeRouteIndex = null;
    showAllRoutes = false;
    renderRouteTable();
    renderTradeoff();
    renderComparison();
    scheduleRender();

    if (validation.errors.length === 0) {
      document.dispatchEvent(new CustomEvent("pareto:result-loaded", {
        detail: { data, file },
      }));
    }
  };

  reader.onerror = () => {
    renderResultError(file, "File tidak dapat dibaca oleh browser.");
  };

  reader.readAsText(file);
}

function bindResultLoader() {
  const button = document.getElementById("btnLoadResult");
  const input = document.getElementById("resultFile");
  if (!button || !input) return;

  button.addEventListener("click", () => input.click());
  input.addEventListener("change", () => {
    const file = input.files && input.files[0];
    input.value = "";
    if (file) loadResultFile(file);
  });
}

/* ─────────────────────────── TEMA ───────────────────────────── */
function applyMapPalette(mode) {
  const palette = MAP_PALETTE[mode];

  CONFIG.colors.ground = palette.ground;
  CONFIG.colors.water = palette.water;
  CONFIG.colors.waterLine = palette.waterLine;
  CONFIG.colors.park = palette.park;
  CONFIG.colors.parkTree = palette.parkTree;
  CONFIG.colors.zone = palette.zone;
  CONFIG.colors.industrialHatch = palette.industrialHatch;
  CONFIG.colors.buildings = palette.buildings;
  CONFIG.colors.traffic = palette.traffic;

  palette.roads.forEach((road, i) => {
    CONFIG.roadClasses[i].casing = road.casing;
    CONFIG.roadClasses[i].fill = road.fill;
  });

  Object.assign(CONFIG.furniture, palette.furniture);
}

function applyTheme(dark) {
  isDarkTheme = dark;
  document.body.classList.toggle("dark", dark);

  document.getElementById("themeIconMoon")?.classList.toggle("hidden", dark);
  document.getElementById("themeIconSun")?.classList.toggle("hidden", !dark);

  applyMapPalette(dark ? "dark" : "light");
  buildLegend();
  buildMapInfo();
  scheduleRender();
}

function bindThemeToggle() {
  document.getElementById("btnToggleTheme")?.addEventListener("click", (event) => {
    event.stopPropagation();

    const apply = () => applyTheme(!isDarkTheme);
    if (document.startViewTransition) {
      const transition = document.startViewTransition(apply);
      transition.finished.catch(() => {});
    } else {
      apply();
    }
  });
}

/* ─────────────────────────── LABEL & INIT ───────────────────── */
function syncMapLabels() {
  const size = `${N}×${N}`;

  const badge = document.getElementById("gridBadge");
  if (badge) badge.textContent = size;

  const subtitle = document.getElementById("hudSubtitle");
  if (subtitle) {
    const title = map.custom ? `Peta ${baseName(map.source)}` : "Peta Fiktif";
    subtitle.innerHTML = `${escapeHtml(title)} · <strong>Grid ${size}</strong>`;
  }

  const legendSubtitle = document.getElementById("legendSubtitle");
  if (legendSubtitle) {
    legendSubtitle.innerHTML = `Grid <span class="font-medium text-zinc-800">${size}</span> · Bobot tiap jenis kotak`;
  }

  buildLegend();
  buildMapInfo();
}

async function init() {
  generateCity();
  prepareFurniture();
  buildCellTypes();

  buildLayerControls();
  bindPanelManager();
  bindThemeToggle();
  bindMapControls();
  bindEndpointPicker();
  bindRouteTable();
  bindRoutesToggle();
  bindResultLoader();
  bindMapLoader();

  resize();
  window.addEventListener("resize", debounce(resize, 120));

  syncMapLabels();
  fitView();
  render();

  await autoLoadMap();

  if (document.fonts) document.fonts.ready.then(() => scheduleRender());
}

init();
