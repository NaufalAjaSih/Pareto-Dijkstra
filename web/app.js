"use strict";

/* ══════════════════════════════════════════════════════════════
   PARETOPATH — Kerangka antarmuka peta Pareto Dijkstra
   F1-11 :: shell UI, kanvas responsif, panel, dan tema
   ══════════════════════════════════════════════════════════════ */

const MAP_SIZE = 20;

const cv = document.getElementById("cv");
const ctx = cv.getContext("2d");
const mapWrap = document.getElementById("mapWrap");
const scaleBar = document.querySelector("#scaleBox .bar");
const scaleLabel = document.querySelector("#scaleBox .lbl");

const MIN_ZOOM = 1;
const MAX_ZOOM = 10;

let W = 0;
let H = 0;
let S = 0;
let cell = 0;
let dpr = 1;
let zoom = 1;
let baseS = 0;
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

function resize() {
  W = window.innerWidth;
  H = window.innerHeight;
  dpr = Math.min(2, window.devicePixelRatio || 1);

  const pad = Math.min(72, Math.min(W, H) * 0.09);
  baseS = Math.max(240, Math.min(W, H) - pad * 2);

  S = baseS * zoom;
  cell = S / MAP_SIZE;

  if (S <= W) tx = (W - S) / 2;
  else tx = Math.min(0, Math.max(W - S, tx));
  if (S <= H) ty = (H - S) / 2;
  else ty = Math.min(0, Math.max(H - S, ty));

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

  // Bidang dasar peta. Sel berwarna akan digambar pada fase F1-12.
  ctx.fillStyle = "#EDE6D8";
  ctx.fillRect(0, 0, S, S);

  drawEmptyGrid();

  ctx.strokeStyle = "rgba(11,20,27,.22)";
  ctx.lineWidth = 1;
  ctx.strokeRect(0.5, 0.5, S - 1, S - 1);
}

function drawEmptyGrid() {
  ctx.save();
  ctx.strokeStyle = "rgba(11,20,27,.10)";
  ctx.lineWidth = 1;
  ctx.beginPath();
  for (let i = 1; i < MAP_SIZE; i++) {
    const p = i * cell;
    ctx.moveTo(p, 0);
    ctx.lineTo(p, S);
    ctx.moveTo(0, p);
    ctx.lineTo(S, p);
  }
  ctx.stroke();
  ctx.restore();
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
function clampView() {
  S = baseS * zoom;
  cell = S / MAP_SIZE;

  if (S <= W) tx = (W - S) / 2;
  else tx = Math.min(0, Math.max(W - S, tx));

  if (S <= H) ty = (H - S) / 2;
  else ty = Math.min(0, Math.max(H - S, ty));
}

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
  tx = (W - baseS) / 2;
  ty = (H - baseS) / 2;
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

  const local = (event) => {
    const rect = cv.getBoundingClientRect();
    return { x: event.clientX - rect.left, y: event.clientY - rect.top };
  };

  cv.addEventListener("pointerdown", (event) => {
    try { cv.setPointerCapture(event.pointerId); } catch {}
    pointers.set(event.pointerId, local(event));

    if (pointers.size === 1) {
      drag = local(event);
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
    if (!pointers.has(event.pointerId)) return;
    const point = local(event);
    pointers.set(event.pointerId, point);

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

  const endPointer = (event) => {
    pointers.delete(event.pointerId);

    if (pointers.size === 0) {
      drag = null;
      pinch = null;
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

  scheduleRender();
}

function bindThemeToggle() {
  document.getElementById("btnToggleTheme")?.addEventListener("click", (event) => {
    event.stopPropagation();

    const apply = () => applyTheme(!isDarkTheme);
    if (document.startViewTransition) {
      document.startViewTransition(apply);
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

function init() {
  bindPanelManager();
  bindThemeToggle();
  bindMapControls();

  resize();
  window.addEventListener("resize", debounce(resize, 120));

  if (document.fonts) document.fonts.ready.then(() => scheduleRender());
}

init();
