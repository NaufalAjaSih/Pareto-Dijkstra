#!/usr/bin/env python3
"""Server lokal PARETOPATH untuk Fase 4 (F4-03).

Server menampilkankan folder web dan meneruskan permintaan perhitungan ke
binary C++. Server tidak menghitung apa pun; C++ tetap mesin utamanya.

API:
  GET /api/calculate?map=<nama>&start=<baris,kolom>&goal=<baris,kolom>

Contoh:
  /api/calculate?map=tiny_10x10.txt&start=4,1&goal=4,8

Ketentuan:
  - map: nama file di maps/, boleh dengan awalan "maps/" dan/ tanpa ".txt".
    Hanya peta di ALLOWED_MAPS yang diizinkan (aman dari path traversal).
  - start/goal: "baris,kolom" dengan koordinat bulat 0..99.
  - Respons 200 adalah JSON hasil C++ apa adanya (ok/no_route/truncated).
  - Respons error adalah JSON {"status":"error","code":...,"error":...}.

Pemakaian:
  python3 tools/serve_web.py [--host 127.0.0.1] [--port 8000]
                             [--binary path/to/pareto-dijkstra]
                             [--timeout detik]

Default memakai localhost dan port 8000. Gunakan --port 0 untuk meminta OS
memberikan port bebas (nomor port dicetak ke stderr).

Binary C++ dipilih otomatis dari root atau build/ (termasuk pareto-dijkstra.exe
dan build/Release atau build/Debug pada build Visual Studio). Di Windows,
perintah yang lebih lazim adalah `python` atau `py -3`, bukan `python3`, bila
`python3` tidak ada di PATH.
"""

import argparse
import json
import os
import subprocess
import sys
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlparse

ROOT = Path(__file__).resolve().parent.parent
MAPS_DIR = ROOT / "maps"
WEB_DIR = ROOT / "web"
DEFAULT_BINARY = ROOT / "pareto-dijkstra"
BUILD_BINARY = ROOT / "build" / "pareto-dijkstra"
API_PATH = "/api/calculate"
VALID_STATUSES = {"ok", "no_route", "truncated"}

# Daftar peta yang boleh dipakai server. Menambahkan peta baru berarti
# menambahkannya di sini juga; path mentah tidak pernah langsung dibuka.
ALLOWED_MAPS = frozenset({
    "tiny_10x10.txt",
    "map_01.txt",
    "map_02.txt",
    "map_12x6_valid.txt",
    "uji_a_lurus_10x6.txt",
    "uji_b_dua_jalur_10x7.txt",
    "uji_c_terpisah_8x6.txt",
    "f4_01_rintangan_8x8.txt",
    "f4_02_tol_8x8.txt",
    "f4_03_sempit_7x7.txt",
    "f4_04_buntu_8x6.txt",
    "f4_05_koridor_8x8.txt",
    "f4_06_no_jalur_8x8.txt",
    "f4_bench_20x20.txt",
    "f4_bench_50x50.txt",
})


def resolve_binary(explicit):
    """Kembalikan path binary yang sah, atau None bila tidak ada."""
    candidates = []
    if explicit:
        candidates.append(Path(explicit).expanduser())
    else:
        if os.name == "nt":
            # Windows/Visual Studio: utamakan .exe di Release/Debug dulu.
            candidates.extend([
                ROOT / "pareto-dijkstra.exe",
                ROOT / "build" / "Release" / "pareto-dijkstra.exe",
                ROOT / "build" / "Debug" / "pareto-dijkstra.exe",
                ROOT / "build" / "pareto-dijkstra.exe",
                DEFAULT_BINARY,
                BUILD_BINARY,
            ])
        else:
            # Linux/macOS: root atau build/pareto-dijkstra.
            candidates.extend([
                DEFAULT_BINARY,
                BUILD_BINARY,
                ROOT / "pareto-dijkstra.exe",
                ROOT / "build" / "pareto-dijkstra.exe",
                ROOT / "build" / "Release" / "pareto-dijkstra.exe",
                ROOT / "build" / "Debug" / "pareto-dijkstra.exe",
            ])

    for candidate in candidates:
        if candidate.is_file():
            return candidate.resolve()
    return None


def query_value(query, key):
    """Ambil satu nilai parameter; tolak duplikat/kurang."""
    values = query.get(key)
    if values is None:
        return None, f"Parameter '{key}' wajib diisi."
    if len(values) != 1:
        return None, f"Parameter '{key}' hanya boleh muncul satu kali."
    return values[0], None


def resolve_map(raw):
    """Ubah parameter map menjadi path di maps/ yang diizinkan."""
    name = Path(raw.strip()).name
    if not name.endswith(".txt") and f"{name}.txt" in ALLOWED_MAPS:
        name = f"{name}.txt"
    if name not in ALLOWED_MAPS:
        return None, "map_not_allowed", (
            "Peta tidak diizinkan. Gunakan salah satu peta dari daftar yang "
            "tersedia."
        )
    path = MAPS_DIR / name
    if not path.is_file():
        return None, "map_not_found", f"File peta tidak ditemukan: {name}"
    return path, None, None


def parse_coordinate(raw, name):
    """Parse "baris,kolom" dan validasi 0..99."""
    parts = raw.split(",")
    if len(parts) != 2 or not parts[0].strip() or not parts[1].strip():
        return None, "invalid_input", (
            f"Parameter '{name}' harus berbentuk baris,kolom (contoh 4,1)."
        )
    try:
        row = int(parts[0].strip())
        col = int(parts[1].strip())
    except ValueError:
        return None, "invalid_input", (
            f"Parameter '{name}' harus berisi angka bulat."
        )
    if not (0 <= row <= 99 and 0 <= col <= 99):
        return None, "invalid_input", (
            f"Koordinat '{name}' harus berada pada rentang 0..99."
        )
    return (row, col), None, None


def run_calculation(binary, map_path, start, goal, timeout):
    """Jalankan binary C++ dengan daftar argumen (tanpa shell)."""
    command = [
        str(binary),
        "--map",
        f"maps/{map_path.name}",
        "--start",
        f"{start[0]},{start[1]}",
        "--goal",
        f"{goal[0]},{goal[1]}",
        "--json",
    ]

    try:
        completed = subprocess.run(
            command,
            cwd=str(ROOT),
            capture_output=True,
            text=True,
            timeout=timeout,
        )
    except subprocess.TimeoutExpired:
        return None, 504, "timeout", "Waktu eksekusi binary habis."
    except OSError as exc:
        return None, 500, "binary_error", f"Binary tidak dapat dijalankan: {exc}"

    if completed.returncode != 0:
        detail = (completed.stderr or completed.stdout or "").strip()
        if len(detail) > 1000:
            detail = detail[:1000] + "..."
        message = f"Binary gagal dengan kode {completed.returncode}."
        if detail:
            message += f" {detail}"
        return None, 500, "binary_failed", message

    try:
        payload = json.loads(completed.stdout)
    except json.JSONDecodeError:
        return None, 500, "invalid_json", "Respons binary bukan JSON valid."

    if not isinstance(payload, dict) or payload.get("status") not in VALID_STATUSES:
        return None, 500, "invalid_json", (
            "Respons binary bukan hasil pencarian yang valid."
        )

    return payload, 200, None, None


class CalculateHandler(SimpleHTTPRequestHandler):
    """Menyajikan web dan menerjemahkan /api/calculate ke binary C++."""

    server_version = "PARETOPATH/1.0"

    def __init__(self, *args, binary, timeout, **kwargs):
        self.binary_path = Path(binary)
        self.timeout = timeout
        super().__init__(*args, directory=str(WEB_DIR), **kwargs)

    def _send_json(self, status, payload):
        body = json.dumps(payload, ensure_ascii=False).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        if self.command != "HEAD":
            try:
                self.wfile.write(body)
            except (BrokenPipeError, ConnectionResetError):
                pass

    def _send_error_json(self, status, code, message):
        self._send_json(status, {"status": "error", "code": code, "error": message})

    def do_GET(self):
        parsed = urlparse(self.path)
        if parsed.path == API_PATH:
            self._handle_calculate(parse_qs(parsed.query, keep_blank_values=True))
            return
        if parsed.path.startswith("/api/"):
            self._send_error_json(404, "not_found", "Endpoint API tidak ditemukan.")
            return
        super().do_GET()

    def do_HEAD(self):
        parsed = urlparse(self.path)
        if parsed.path == API_PATH or parsed.path.startswith("/api/"):
            self._send_error_json(
                405, "method_not_allowed", "Gunakan GET untuk /api/calculate."
            )
            return
        super().do_HEAD()

    def do_POST(self):
        parsed = urlparse(self.path)
        if parsed.path == API_PATH or parsed.path.startswith("/api/"):
            self._send_error_json(
                405, "method_not_allowed", "Gunakan GET untuk /api/calculate."
            )
            return
        super().do_POST()

    def _handle_calculate(self, query):
        raw_map, error = query_value(query, "map")
        if error:
            self._send_error_json(400, "invalid_input", error)
            return

        raw_start, error = query_value(query, "start")
        if error:
            self._send_error_json(400, "invalid_input", error)
            return

        raw_goal, error = query_value(query, "goal")
        if error:
            self._send_error_json(400, "invalid_input", error)
            return

        map_path, code, message = resolve_map(raw_map)
        if map_path is None:
            status = 404 if code == "map_not_found" else 400
            self._send_error_json(status, code, message)
            return

        start, code, message = parse_coordinate(raw_start, "start")
        if start is None:
            self._send_error_json(400, code, message)
            return

        goal, code, message = parse_coordinate(raw_goal, "goal")
        if goal is None:
            self._send_error_json(400, code, message)
            return

        payload, status, code, message = run_calculation(
            self.binary_path, map_path, start, goal, self.timeout
        )
        if payload is None:
            self._send_error_json(status, code, message)
            return

        self._send_json(200, payload)


def main(argv=None):
    parser = argparse.ArgumentParser(
        description="Server lokal PARETOPATH (web + jembatan ke binary C++)."
    )
    parser.add_argument(
        "--host",
        default="127.0.0.1",
        help="Host bind; default/only localhost (127.0.0.1 atau localhost).",
    )
    parser.add_argument(
        "--port",
        type=int,
        default=8000,
        help="Port; default 8000, gunakan 0 untuk port bebas.",
    )
    parser.add_argument(
        "--binary",
        default=None,
        help="Path binary C++; default otomatis root/build/.exe/Release/Debug.",
    )
    parser.add_argument(
        "--timeout",
        type=float,
        default=10.0,
        help="Batas waktu binary dalam detik; default 10.",
    )
    args = parser.parse_args(argv)

    if args.host not in {"127.0.0.1", "localhost"}:
        parser.error("Hanya localhost yang didukung (127.0.0.1 atau localhost).")
    if args.timeout <= 0:
        parser.error("--timeout harus lebih dari 0.")

    binary = resolve_binary(args.binary)
    if binary is None:
        parser.error(
            "Binary C++ tidak ditemukan. Build dulu atau pakai --binary <path>."
        )

    handler = partial(CalculateHandler, binary=str(binary), timeout=args.timeout)
    httpd = ThreadingHTTPServer((args.host, args.port), handler)
    _, port = httpd.server_address[:2]

    print(f"PARETOPATH server: http://localhost:{port}", file=sys.stderr)
    print(f"Binary: {binary}", file=sys.stderr)
    print(f"Web: {WEB_DIR}", file=sys.stderr)
    print("Tekan Ctrl+C untuk menghentikan.", file=sys.stderr)

    try:
        httpd.serve_forever()
    except KeyboardInterrupt:
        print("\nServer dihentikan.", file=sys.stderr)
    finally:
        httpd.server_close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())