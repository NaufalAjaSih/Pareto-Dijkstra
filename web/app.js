"use strict";

/* ══════════════════════════════════════════════════════════════
   PARETOPATH — Peta grid Pareto Dijkstra
   F1-11 :: shell UI, kanvas responsif, panel, dan tema
   F1-12 :: peta grid 100×100 berwarna sesuai tipe types.h
   F1-13 :: legenda bobot, informasi peta, dan detail sel
   Rute pada panel still dummy (placeholder F2).
   ══════════════════════════════════════════════════════════════ */

const DEMO_SIZE = 100;
const CELL_METERS = 10;
const DEMO_SEED = 20261126;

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

const cv = document.getElementById("cv");
const ctx = cv.getContext("2d");
const mapWrap = document.getElementById("mapWrap");
const scaleBar = document.querySelector("#scaleBox .bar");
const scaleLabel = document.querySelector("#scaleBox .lbl");

const MIN_ZOOM = 1;
const MAX_ZOOM = 12;

const map = {
  width: DEMO_SIZE,
  height: DEMO_SIZE,
  cells: [],
  counts: new Map(),
  loaded: false,
  source: "Demo 100×100",
};

let hoveredCell = null;
let selectedCell = null;

let W = 0;
let H = 0;
let cell = 0;
let dpr = 1;
let zoom = 1;
let baseS = 0;
let baseCell = 0;
let mapW = 0;
let mapH = 0;
let tx = 0;
let ty = 0;
let renderFrame = 0;

/* ─────────────────────────── UTIL DEMO ──────────────────────── */
function mulberry32(seed) {
  let a = seed >>> 0;
  return function random() {
    a |= 0;
    a = (a + 0x6D2B79F5) | 0;
    let t = Math.imul(a ^ (a >>> 15), 1 | a);
    t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
    return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
  };
}

function paintBlob(cells, cx, cy, rx, ry, char, rng, density = 0.8) {
  const size = cells.length;
  const y0 = Math.max(0, cy - ry);
  const y1 = Math.min(size - 1, cy + ry);
  const x0 = Math.max(0, cx - rx);
  const x1 = Math.min(size - 1, cx + rx);

  for (let y = y0; y <= y1; y++) {
    for (let x = x0; x <= x1; x++) {
      const dx = (x - cx) / Math.max(1, rx);
      const dy = (y - cy) / Math.max(1, ry);
      const d = dx * dx + dy * dy;
      if (d <= 1 && (d < 0.55 || rng() < density)) cells[y][x] = char;
    }
  }
}

function paintBrush(cells, x, y, width, char) {
  const size = cells.length;
  const half = Math.floor(width / 2);

  for (let dy = -half; dy <= half; dy++) {
    for (let dx = -half; dx <= half; dx++) {
      const px = x + dx;
      const py = y + dy;
      if (px >= 0 && py >= 0 && px < size && py < size) cells[py][px] = char;
    }
  }
}

function paintVertical(cells, x, width, char) {
  for (let y = 0; y < cells.length; y++) paintBrush(cells, x, y, width, char);
}

function paintHorizontal(cells, y, width, char) {
  for (let x = 0; x < cells.length; x++) paintBrush(cells, x, y, width, char);
}

function paintLine(cells, x1, y1, x2, y2, width, char) {
  let x = x1;
  let y = y1;
  const dx = Math.abs(x2 - x1);
  const sx = x1 < x2 ? 1 : -1;
  const dy = -Math.abs(y2 - y1);
  const sy = y1 < y2 ? 1 : -1;
  let err = dx + dy;

  while (true) {
    paintBrush(cells, x, y, width, char);
    if (x === x2 && y === y2) break;
    const e2 = 2 * err;
    if (e2 >= dy) { err += dy; x += sx; }
    if (e2 <= dx) { err += dx; y += sy; }
  }
}

/* Peta demo 100×100 sampai generator C++ menghasilkan map.json final. */
function generateDemoCells() {
  const cells = Array.from({ length: DEMO_SIZE }, () => new Array(DEMO_SIZE).fill("."));
  const rng = mulberry32(DEMO_SEED);

  const blobs = [
    ["K", 9, 4, 9, 0.82],
    ["S", 11, 3, 6, 0.80],
    ["U", 3, 4, 7, 0.78],
    ["#", 18, 3, 8, 0.84],
  ];

  for (const [char, count, minR, maxR, density] of blobs) {
    for (let i = 0; i < count; i++) {
      const cx = 3 + Math.floor(rng() * (DEMO_SIZE - 6));
      const cy = 3 + Math.floor(rng() * (DEMO_SIZE - 6));
      const rx = minR + Math.floor(rng() * (maxR - minR + 1));
      const ry = minR + Math.floor(rng() * (maxR - minR + 1));
      paintBlob(cells, cx, cy, rx, ry, char, rng, density);
    }
  }

  // Jaringan arteri utama
  for (const x of [16, 34, 52, 70, 88]) paintVertical(cells, x, 2, "A");
  for (const y of [18, 36, 54, 72, 90]) paintHorizontal(cells, y, 2, "A");

  // Tol diagonal + satu koridor horizontal
  paintLine(cells, 2, 97, 97, 2, 2, "T");
  paintHorizontal(cells, 63, 2, "T");

  // Pastikan semua tipe hadir walau blob saling menimpa
  const fallback = {
    "#": [2, 2], ".": [0, 0], "T": [98, 98], "A": [5, 5],
    "K": [4, 95], "S": [96, 5], "U": [92, 12],
  };
  const present = new Set(cells.flat());
  for (const char of CELL_ORDER) {
    if (present.has(char)) continue;
    const [x, y] = fallback[char];
    cells[y][x] = char;
  }

  return cells;
}

/* ─────────────────────────── DATA PETA ──────────────────────── */
function parseMapPayload(data) {
  const raw = data?.cells ?? data?.grid;
  if (!Array.isArray(raw)) return null;

  let rows = null;

  if (raw.length === DEMO_SIZE && typeof raw[0] === "string") {
    rows = raw.map((row) => row.split(""));
  } else if (raw.length === DEMO_SIZE && Array.isArray(raw[0])) {
    rows = raw.map((row) => row.map((value) => String(value)));
  } else if (raw.length === DEMO_SIZE * DEMO_SIZE && typeof raw[0] === "string") {
    rows = [];
    for (let i = 0; i < DEMO_SIZE; i++) {
      rows.push(raw.slice(i * DEMO_SIZE, (i + 1) * DEMO_SIZE));
    }
  }

  if (!rows || rows.length !== DEMO_SIZE || rows.some((row) => row.length !== DEMO_SIZE)) {
    return null;
  }

  return rows.map((row) => row.map((char) => (CELL_TYPES[char] ? char : "#")));
}

async function loadMapData() {
  map.cells = generateDemoCells();
  map.width = DEMO_SIZE;
  map.height = DEMO_SIZE;
  map.source = "Demo 100×100";

  try {
    const response = await fetch("data/map.json", { cache: "no-store" });
    if (response.ok) {
      const data = await response.json();
      const parsed = parseMapPayload(data);
      if (parsed) {
        map.cells = parsed;
        map.source = "map.json";
      } else {
        console.info("map.json bukan grid 100×100 bertipe types.h; memakai peta demo.");
      }
    }
  } catch (error) {
    console.info("map.json belum tersedia; memakai peta demo 100×100.", error);
  }

  recountCells();
  map.loaded = true;
}

function recountCells() {
  const counts = new Map();
  for (const row of map.cells) {
    for (const char of row) {
      counts.set(char, (counts.get(char) || 0) + 1);
    }
  }
  map.counts = counts;
}

function typeInfo(char) {
  return CELL_TYPES[char] || UNKNOWN_TYPE;
}

function typeColor(char) {
  const info = typeInfo(char);
  return isDarkTheme ? info.dark : info.light;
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

function computeGeometry() {
  cell = baseCell * zoom;
  mapW = map.width * cell;
  mapH = map.height * cell;
}

function clampView() {
  computeGeometry();

  if (mapW <= W) tx = (W - mapW) / 2;
  else tx = Math.min(0, Math.max(W - mapW, tx));

  if (mapH <= H) ty = (H - mapH) / 2;
  else ty = Math.min(0, Math.max(H - mapH, ty));
}

function resize() {
  W = window.innerWidth;
  H = window.innerHeight;
  dpr = Math.min(2, window.devicePixelRatio || 1);

  const pad = Math.min(72, Math.min(W, H) * 0.09);
  baseS = Math.max(240, Math.min(W, H) - pad * 2);
  baseCell = baseS / Math.max(map.width, map.height);

  clampView();
  if (zoom === 1) {
    tx = (W - mapW) / 2;
    ty = (H - mapH) / 2;
  }

  mapWrap.style.width = W + "px";
  mapWrap.style.height = H + "px";

  setupCanvas();
  updateScaleBar();
  render();
}

function clearCanvas() {
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
  ctx.clearRect(0, 0, W, H);
}

function render() {
  clearCanvas();
  setWorldTransform();

  ctx.save();
  ctx.shadowColor = "rgba(0, 0, 0, .38)";
  ctx.shadowBlur = Math.max(18, Math.min(48, cell * 6));
  ctx.fillStyle = isDarkTheme ? "#1c1f26" : "#EDE6D8";
  ctx.fillRect(0, 0, mapW, mapH);
  ctx.restore();

  drawCells();
  drawSelection();

  ctx.strokeStyle = isDarkTheme ? "rgba(180,200,220,.18)" : "rgba(11,20,27,.22)";
  ctx.lineWidth = 1;
  ctx.strokeRect(0.5, 0.5, mapW - 1, mapH - 1);
}

function drawCells() {
  if (!map.loaded || map.cells.length !== map.height) return;

  const showLabels = cell >= 26;
  const showHatch = cell >= 7;
  const fontSize = Math.max(7, Math.min(15, cell * 0.42));

  for (let y = 0; y < map.height; y++) {
    for (let x = 0; x < map.width; x++) {
      const char = map.cells[y][x];
      const px = x * cell;
      const py = y * cell;

      ctx.fillStyle = typeColor(char);
      ctx.fillRect(px, py, cell, cell);

      if (char === "#" && showHatch) drawBlockedHatch(px, py);

      if (showLabels && char !== ".") {
        ctx.fillStyle = isDarkTheme ? "rgba(255,255,255,.72)" : "rgba(11,20,27,.46)";
        ctx.font = `600 ${fontSize}px 'Outfit', sans-serif`;
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";
        ctx.fillText(char, px + cell / 2, py + cell / 2 + 0.5);
      }
    }
  }

  ctx.strokeStyle = isDarkTheme ? "rgba(180,200,220,.10)" : "rgba(11,20,27,.10)";
  ctx.lineWidth = Math.max(0.35, Math.min(1, cell * 0.04));
  ctx.beginPath();
  for (let x = 0; x <= map.width; x++) {
    ctx.moveTo(x * cell, 0);
    ctx.lineTo(x * cell, mapH);
  }
  for (let y = 0; y <= map.height; y++) {
    ctx.moveTo(0, y * cell);
    ctx.lineTo(mapW, y * cell);
  }
  ctx.stroke();
}

function drawBlockedHatch(px, py) {
  ctx.save();
  ctx.beginPath();
  ctx.rect(px, py, cell, cell);
  ctx.clip();

  ctx.strokeStyle = isDarkTheme ? "rgba(180,190,210,.14)" : "rgba(90,80,60,.16)";
  ctx.lineWidth = Math.max(0.6, cell * 0.035);
  ctx.beginPath();
  for (let offset = -cell; offset < cell * 2; offset += Math.max(4, cell * 0.22)) {
    ctx.moveTo(px + offset, py + cell);
    ctx.lineTo(px + offset + cell, py);
  }
  ctx.stroke();
  ctx.restore();
}

function drawSelection() {
  const highlight = (target, color, width) => {
    if (!target) return;

    const px = target.x * cell;
    const py = target.y * cell;

    ctx.fillStyle = "rgba(37,99,235,.10)";
    ctx.fillRect(px, py, cell, cell);

    const inset = Math.max(1, cell * 0.04);
    ctx.strokeStyle = color;
    ctx.lineWidth = width;
    ctx.strokeRect(px + inset, py + inset, cell - inset * 2, cell - inset * 2);
  };

  if (hoveredCell) highlight(hoveredCell, "rgba(37,99,235,.55)", Math.max(1.5, cell * 0.045));
  if (selectedCell) highlight(selectedCell, "#2563eb", Math.max(2, cell * 0.075));
}

/* ─────────────────────────── SKALA ──────────────────────────── */
function updateScaleBar() {
  if (!scaleBar || !scaleLabel || !cell) return;

  const metersPerPx = CELL_METERS / cell;
  const steps = [20, 50, 100, 200, 500, 1000];
  const ideal = Math.max(40, Math.min(110, 90 * metersPerPx));
  let meters = steps[0];

  for (const step of steps) {
    if (Math.abs(step / metersPerPx - ideal) < Math.abs(meters / metersPerPx - ideal)) {
      meters = step;
    }
  }

  scaleBar.style.width = (meters / metersPerPx).toFixed(1) + "px";
  scaleLabel.textContent = meters >= 1000 ? `${meters / 1000} km` : `${meters} m`;
}

/* ─────────────────────────── ZOOM & PAN ─────────────────────── */
function applyZoom(next, ax, ay) {
  next = Math.max(MIN_ZOOM, Math.min(MAX_ZOOM, next));
  if (Math.abs(next - zoom) < 1e-4) return;

  const k = next / zoom;
  tx = ax - (ax - tx) * k;
  ty = ay - (ay - ty) * k;

  zoom = next;
  clampView();
  updateScaleBar();
  scheduleRender();
}

function fitView() {
  zoom = 1;
  computeGeometry();
  tx = (W - mapW) / 2;
  ty = (H - mapH) / 2;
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

/* ─────────────────────────── SELEKSI SEL ────────────────────── */
function cellFromPoint(clientX, clientY) {
  if (!map.loaded) return null;

  const rect = cv.getBoundingClientRect();
  const x = Math.floor((clientX - rect.left - tx) / cell);
  const y = Math.floor((clientY - rect.top - ty) / cell);

  if (x < 0 || y < 0 || x >= map.width || y >= map.height) return null;
  return { x, y, char: map.cells[y][x] };
}

function sameCell(a, b) {
  if (!a || !b) return a === b;
  return a.x === b.x && a.y === b.y;
}

function bindMapControls() {
  cv.addEventListener("wheel", (event) => {
    event.preventDefault();
    const rect = cv.getBoundingClientRect();
    applyZoom(
      zoom * Math.exp(-event.deltaY * 0.0015),
      event.clientX - rect.left,
      event.clientY - rect.top
    );
  }, { passive: false });

  cv.addEventListener("dblclick", (event) => {
    const rect = cv.getBoundingClientRect();
    applyZoom(zoom * 1.8, event.clientX - rect.left, event.clientY - rect.top);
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
      const target = cellFromPoint(event.clientX, event.clientY);
      if (!sameCell(target, hoveredCell)) {
        hoveredCell = target;
        updateCellDetail(hoveredCell || selectedCell);
        scheduleRender();
      }
      return;
    }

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
    selectedCell = target;
    hoveredCell = target;
    updateCellDetail(target);
    scheduleRender();
  });

  cv.addEventListener("pointerleave", () => {
    if (pointers.size) return;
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

/* ─────────────────────────── LEGENDA ────────────────────────── */
function formatNumber(value) {
  return Number(value).toLocaleString("id-ID");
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

  const total = map.width * map.height;
  const blocked = map.counts.get("#") || 0;
  const passable = total - blocked;

  if (badge) badge.textContent = `${formatNumber(total)} Sel`;

  container.innerHTML = [
    infoRow("Ukuran grid", `${map.width} × ${map.height}`),
    infoRow("Total sel", formatNumber(total)),
    infoRow("Dapat dilalui", formatNumber(passable)),
    infoRow("Rintangan", formatNumber(blocked)),
    infoRow("Jenis kotak", "7 tipe"),
    infoRow("Skala", `${CELL_METERS} m / sel`),
    infoRow("Sumber", map.source),
    `<p class="infoNote">Bobot multiobjektif: jarak · waktu · energi · biaya.</p>`,
  ].join("");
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

  const { x, y, char } = target;
  const info = typeInfo(char);

  badge.textContent = `${x}, ${y}`;
  badge.className = "text-[11px] font-medium px-2 py-0.5 rounded-md bg-zinc-100 text-zinc-600 tabular-nums";

  detail.innerHTML = `
    ${infoRow("Jenis kotak", `${info.char} · ${info.label}`)}
    ${infoRow("Bobot", weightText(char))}
    <p class="infoNote">${char === "#" ? "Rintangan — tidak dapat dilalui." : "Dapat dilalui oleh pencarian rute."}</p>`;
}

/* ─────────────────────────── PANEL ──────────────────────────── */
let activePanel = null;

function setActivePanel(panel) {
  if (activePanel === panel) panel = null;
  activePanel = panel;

  const routePanel = document.getElementById("routeSidebar");
  const legendPanel = document.getElementById("legendSidebar");
  const routeButton = document.getElementById("btnToggleRoutes");
  const legendButton = document.getElementById("btnToggleLegend");

  const routeOpen = panel === "route";
  const legendOpen = panel === "legend";

  routePanel?.classList.toggle("panel-open", routeOpen);
  legendPanel?.classList.toggle("panel-open", legendOpen);

  if (routeButton) {
    routeButton.classList.toggle("active", routeOpen);
    routeButton.setAttribute("aria-expanded", String(routeOpen));
  }
  if (legendButton) {
    legendButton.classList.toggle("active", legendOpen);
    legendButton.setAttribute("aria-expanded", String(legendOpen));
  }

  document.body.classList.toggle("panel-active", panel !== null);
}

function bindPanelManager() {
  document.getElementById("btnToggleRoutes")?.addEventListener("click", (event) => {
    event.stopPropagation();
    setActivePanel("route");
  });

  document.getElementById("btnToggleLegend")?.addEventListener("click", (event) => {
    event.stopPropagation();
    setActivePanel("legend");
  });

  document.getElementById("routeCollapse")?.addEventListener("click", (event) => {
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

/* ─────────────────────────── RUTE DUMMY ─────────────────────── */
const ROUTE_META = [
  {
    label: "Rute 1 · Tercepat",
    badge: "text-[11px] font-medium px-2 py-0.5 rounded-md bg-emerald-100/80 text-emerald-800",
  },
  {
    label: "Rute 2 · Seimbang",
    badge: "text-[11px] font-medium px-2 py-0.5 rounded-md bg-amber-100/80 text-amber-800",
  },
  {
    label: "Rute 3 · Termurah",
    badge: "text-[11px] font-medium px-2 py-0.5 rounded-md bg-sky-100/80 text-sky-800",
  },
];

const ROUTE_ACTIVE_CLASSES = ["route-active-1", "route-active-2", "route-active-3"];
const ROUTE_BASE_CLASSES = [
  ...ROUTE_ACTIVE_CLASSES,
  "border-emerald-300", "bg-emerald-50/35",
  "border-transparent", "hover:bg-zinc-50",
];

function selectRoute(index) {
  document.querySelectorAll(".route-btn").forEach((button, i) => {
    button.classList.remove(...ROUTE_BASE_CLASSES);

    const group = document.getElementById(`bar-group-${i}`);
    if (i === index) {
      button.classList.add(`route-active-${i + 1}`);
      group?.classList.remove("opacity-40");
    } else {
      button.classList.add("border-transparent", "hover:bg-zinc-50");
      group?.classList.add("opacity-40");
    }
  });

  const label = document.getElementById("chart-active-label");
  if (label) {
    label.textContent = ROUTE_META[index].label;
    label.className = ROUTE_META[index].badge;
  }
}

function bindRouteDummy() {
  document.querySelectorAll(".route-btn").forEach((button) => {
    button.addEventListener("click", () => selectRoute(Number(button.dataset.route)));
  });

  selectRoute(0);
}

/* ─────────────────────────── TEMA ───────────────────────────── */
let isDarkTheme = false;

function applyTheme(dark) {
  isDarkTheme = dark;
  document.body.classList.toggle("dark", dark);

  document.getElementById("themeIconMoon")?.classList.toggle("hidden", dark);
  document.getElementById("themeIconSun")?.classList.toggle("hidden", !dark);

  buildLegend();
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
  const size = `${map.width}×${map.height}`;

  const badge = document.getElementById("gridBadge");
  if (badge) badge.textContent = size;

  const subtitle = document.getElementById("hudSubtitle");
  if (subtitle) subtitle.innerHTML = `Peta Fiktif · <strong>Grid ${size}</strong>`;

  const legendSubtitle = document.getElementById("legendSubtitle");
  if (legendSubtitle) {
    legendSubtitle.innerHTML = `Grid <span class="font-medium text-zinc-800">${size}</span> · Bobot tiap jenis kotak`;
  }

  buildLegend();
  buildMapInfo();
}

function debounce(fn, ms) {
  let timer = null;
  return (...args) => {
    clearTimeout(timer);
    timer = setTimeout(() => fn(...args), ms);
  };
}

async function init() {
  bindPanelManager();
  bindThemeToggle();
  bindMapControls();
  bindRouteDummy();
  buildLegend();

  resize();
  window.addEventListener("resize", debounce(resize, 120));

  await loadMapData();
  syncMapLabels();
  fitView();
  render();

  if (document.fonts) document.fonts.ready.then(() => scheduleRender());
}

init();
