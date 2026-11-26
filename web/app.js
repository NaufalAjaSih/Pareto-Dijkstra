"use strict";

/* ══════════════════════════════════════════════════════════════
   PARETOPATH — Peta grid Pareto Dijkstra
   F1-11 :: shell UI, kanvas responsif, panel, dan tema
   F1-12 :: pemuatan data dan render grid berwarna
   ══════════════════════════════════════════════════════════════ */

const TYPE_META = {
  0: { char: "#", label: "Rintangan", light: "#d8d0bf", dark: "#3b3b45" },
  1: { char: ".", label: "Jalan biasa", light: "#fbf9f2", dark: "#59606f" },
  2: { char: "T", label: "Jalan tol", light: "#f4c66d", dark: "#a07b35" },
  3: { char: "A", label: "Jalan arteri", light: "#93c9a5", dark: "#2f7a57" },
  4: { char: "S", label: "Jalan tikus", light: "#a8c0de", dark: "#3c5f85" },
};

const UNKNOWN_TYPE = { char: "?", label: "Tidak dikenal", light: "#cfc6b4", dark: "#2a2b31" };

const cv = document.getElementById("cv");
const ctx = cv.getContext("2d");
const mapWrap = document.getElementById("mapWrap");
const scaleBar = document.querySelector("#scaleBox .bar");
const scaleLabel = document.querySelector("#scaleBox .lbl");

const MIN_ZOOM = 1;
const MAX_ZOOM = 10;

const map = {
  width: 20,
  height: 20,
  nodes: [],
  nodeGrid: [],
  edges: [],
  routes: [],
  degree: new Map(),
  loaded: false,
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

  if (!map.loaded) {
    drawPlaceholderGrid();
    return;
  }

  ctx.save();
  ctx.shadowColor = "rgba(0, 0, 0, .38)";
  ctx.shadowBlur = Math.max(18, Math.min(48, cell * 0.8));
  ctx.fillStyle = isDarkTheme ? "#1c1f26" : "#EDE6D8";
  ctx.fillRect(0, 0, mapW, mapH);
  ctx.restore();

  drawCells();
  drawSelection();

  ctx.strokeStyle = isDarkTheme ? "rgba(180,200,220,.18)" : "rgba(11,20,27,.22)";
  ctx.lineWidth = 1;
  ctx.strokeRect(0.5, 0.5, mapW - 1, mapH - 1);
}

function drawPlaceholderGrid() {
  ctx.fillStyle = "#EDE6D8";
  ctx.fillRect(0, 0, mapW, mapH);

  ctx.save();
  ctx.strokeStyle = "rgba(11,20,27,.10)";
  ctx.lineWidth = 1;
  ctx.beginPath();
  for (let x = 1; x < map.width; x++) {
    ctx.moveTo(x * cell, 0);
    ctx.lineTo(x * cell, mapH);
  }
  for (let y = 1; y < map.height; y++) {
    ctx.moveTo(0, y * cell);
    ctx.lineTo(mapW, y * cell);
  }
  ctx.stroke();
  ctx.strokeStyle = "rgba(11,20,27,.22)";
  ctx.strokeRect(0.5, 0.5, mapW - 1, mapH - 1);
  ctx.restore();
}

function drawCells() {
  const lineWidth = Math.max(0.5, Math.min(1, cell * 0.025));

  for (let y = 0; y < map.height; y++) {
    for (let x = 0; x < map.width; x++) {
      const node = map.nodeGrid[y]?.[x];
      const meta = node ? (TYPE_META[node.type] || UNKNOWN_TYPE) : UNKNOWN_TYPE;
      const color = isDarkTheme ? meta.dark : meta.light;

      const px = x * cell;
      const py = y * cell;

      ctx.fillStyle = color;
      ctx.fillRect(px, py, cell, cell);

      if (node && node.type === 0) drawBlockedHatch(px, py, color);
    }
  }

  ctx.strokeStyle = isDarkTheme ? "rgba(180,200,220,.10)" : "rgba(11,20,27,.10)";
  ctx.lineWidth = lineWidth;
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

function drawBlockedHatch(px, py, baseColor) {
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

  const steps = [1, 2, 5, 10, 20];
  const ideal = Math.max(40, Math.min(110, cell * 2.5));
  let cells = steps[0];
  for (const step of steps) {
    if (Math.abs(step * cell - ideal) < Math.abs(cells * cell - ideal)) cells = step;
  }

  scaleBar.style.width = (cells * cell).toFixed(1) + "px";
  scaleLabel.textContent = cells === 1 ? "1 sel" : cells + " sel";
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
  return { x, y, node: map.nodeGrid[y]?.[x] || null };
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

  document.getElementById("btnFit")?.addEventListener("click", fitView);
  document.getElementById("btnFitPanel")?.addEventListener("click", fitView);
}

/* ─────────────────────────── DATA PETA ──────────────────────── */
async function loadMapData() {
  const response = await fetch("data/map.json", { cache: "no-store" });
  if (!response.ok) throw new Error("HTTP " + response.status);

  const data = await response.json();
  if (!Array.isArray(data.nodes) || !Number.isFinite(data.width) || !Number.isFinite(data.height)) {
    throw new Error("Format map.json tidak valid");
  }

  map.width = data.width;
  map.height = data.height;
  map.nodes = data.nodes;
  map.edges = Array.isArray(data.edges) ? data.edges : [];
  map.routes = Array.isArray(data.routes) ? data.routes : [];
  map.nodesById = new Map(map.nodes.map((node) => [node.id, node]));
  map.nodeGrid = buildNodeGrid(map.nodes);
  map.degree = buildDegreeMap(map.edges);
  map.loaded = true;
}

function buildNodeGrid(nodes) {
  const grid = Array.from({ length: map.height }, () => new Array(map.width).fill(null));
  for (const node of nodes) {
    if (node.y >= 0 && node.y < map.height && node.x >= 0 && node.x < map.width) {
      grid[node.y][node.x] = node;
    }
  }
  return grid;
}

function buildDegreeMap(edges) {
  const degree = new Map();
  for (const edge of edges) {
    degree.set(edge.source, (degree.get(edge.source) || 0) + 1);
    degree.set(edge.target, (degree.get(edge.target) || 0) + 1);
  }
  return degree;
}

function syncMapLabels() {
  const size = `${map.width}×${map.height}`;

  const badge = document.getElementById("gridBadge");
  if (badge) badge.textContent = size;

  const subtitle = document.getElementById("hudSubtitle");
  if (subtitle) subtitle.innerHTML = `Peta Fiktif · <strong>Grid ${size}</strong>`;

  const legendSubtitle = document.getElementById("legendSubtitle");
  if (legendSubtitle) {
    legendSubtitle.innerHTML = `Grid <span class="font-medium text-zinc-800">${size}</span> · Jenis kotak pada peta`;
  }

  buildLegend();
  buildMapInfo();
}

/* ─────────────────────────── LEGENDA ────────────────────────── */
function countByType() {
  const counts = new Map();
  for (const node of map.nodes) {
    counts.set(node.type, (counts.get(node.type) || 0) + 1);
  }
  return counts;
}

function typeColor(meta) {
  return isDarkTheme ? meta.dark : meta.light;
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

  const counts = countByType();
  const types = Object.keys(TYPE_META)
    .map(Number)
    .filter((type) => (counts.get(type) || 0) > 0)
    .sort((a, b) => a - b);

  const total = map.nodes.length || 1;

  list.innerHTML = types.map((type) => {
    const meta = TYPE_META[type];
    const count = counts.get(type) || 0;
    const percent = Math.round((count / total) * 100);

    return `
      <div class="legendItem" role="listitem">
        <span class="legendSwatch" style="background:${typeColor(meta)}"></span>
        <span class="legendText">
          <span class="legendNameRow">
            <span class="legendName">${meta.label}</span>
            <span class="legendChar">${meta.char}</span>
          </span>
          <span class="legendMeta">Tipe ${type} · ${percent}% sel</span>
        </span>
        <span class="legendCount">${count}</span>
      </div>`;
  }).join("");

  if (countLabel) countLabel.textContent = `${types.length} Jenis`;
}

/* ─────────────────────────── INFO PETA ──────────────────────── */
function infoRow(label, value) {
  return `<div class="infoRow"><span>${label}</span><strong>${value}</strong></div>`;
}

function buildMapInfo() {
  const container = document.getElementById("mapInfo");
  const badge = document.getElementById("infoBadge");
  if (!container || !map.loaded) return;

  const counts = countByType();
  const blocked = counts.get(0) || 0;
  const passable = map.nodes.length - blocked;
  const size = `${map.width} × ${map.height}`;

  if (badge) badge.textContent = `${map.nodes.length} Sel`;

  container.innerHTML = [
    infoRow("Ukuran grid", size),
    infoRow("Total sel", map.width * map.height),
    infoRow("Jalan", passable),
    infoRow("Rintangan", blocked),
    infoRow("Sisi berarah", map.edges.length),
    infoRow("Rute contoh", map.routes.length),
    infoRow("Sumber", "map.json"),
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

  const { x, y, node } = target;
  badge.textContent = `${x}, ${y}`;
  badge.className = "text-[11px] font-medium px-2 py-0.5 rounded-md bg-zinc-100 text-zinc-600 tabular-nums";

  if (!node) {
    detail.innerHTML = `<p class="infoNote">Tidak ada node pada koordinat ini.</p>`;
    return;
  }

  const meta = TYPE_META[node.type] || UNKNOWN_TYPE;
  const degree = map.degree.get(node.id) || 0;

  detail.innerHTML = `
    ${infoRow("Jenis kotak", `${meta.char} · ${meta.label}`)}
    ${infoRow("ID node", node.id)}
    ${infoRow("Derajat simpul", degree)}
    <p class="infoNote">${node.type === 0 ? "Rintangan — tidak dapat dilalui." : "Dapat dilalui oleh pencarian rute."}</p>`;
}

function showLoadError(error) {
  console.error("Gagal memuat peta:", error);

  ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
  ctx.fillStyle = "#9fb0c0";
  ctx.font = "500 14px 'Outfit', sans-serif";
  ctx.textAlign = "center";
  ctx.textBaseline = "middle";
  ctx.fillText("Gagal memuat data/map.json", W / 2, H / 2 - 10);
  ctx.fillStyle = "#6f8391";
  ctx.font = "400 12px 'Outfit', sans-serif";
  ctx.fillText("Jalankan web lewat server lokal (bukan file://).", W / 2, H / 2 + 14);

  const mapInfo = document.getElementById("mapInfo");
  if (mapInfo) {
    mapInfo.innerHTML = `<span class="text-red-500">Gagal memuat data peta.</span> Jalankan lewat server lokal.`;
  }

  const legendList = document.getElementById("legendList");
  if (legendList) {
    legendList.innerHTML = `<p class="px-2 py-3 text-xs text-zinc-400">Legenda tidak tersedia.</p>`;
  }
}

/* ─────────────────────────── PANEL ──────────────────────────── */
let panelOpen = false;

function setPanelOpen(open) {
  panelOpen = open;

  const panel = document.getElementById("legendSidebar");
  const button = document.getElementById("btnToggleLegend");

  panel?.classList.toggle("panel-open", open);
  button?.classList.toggle("active", open);
  button?.setAttribute("aria-expanded", String(open));
  document.body.classList.toggle("panel-active", open);
}

function bindPanelManager() {
  document.getElementById("btnToggleLegend")?.addEventListener("click", (event) => {
    event.stopPropagation();
    setPanelOpen(!panelOpen);
  });

  document.getElementById("legendCollapse")?.addEventListener("click", (event) => {
    event.stopPropagation();
    setPanelOpen(false);
  });

  window.addEventListener("keydown", (event) => {
    if (event.key === "Escape") setPanelOpen(false);
  });

  setPanelOpen(window.innerWidth > 900);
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

/* ─────────────────────────── HELPER ─────────────────────────── */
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
  buildLegend();

  resize();
  window.addEventListener("resize", debounce(resize, 120));

  try {
    await loadMapData();
    syncMapLabels();
    fitView();
    render();
  } catch (error) {
    showLoadError(error);
  }

  if (document.fonts) document.fonts.ready.then(() => scheduleRender());
}

init();
