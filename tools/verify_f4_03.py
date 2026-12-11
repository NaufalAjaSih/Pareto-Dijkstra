#!/usr/bin/env python3
"""F4-03: uji server lokal dan endpoint /api/calculate.

Pemakaian:
  python3 tools/verify_f4_03.py [path-binary]

Server dijalankan di 127.0.0.1 pada port bebas, diuji beranda/aset statik,
endpoint API (termasuk dibandingkan dengan CLI), lalu dihentikan. Keluaran
PASS/FAIL; kode keluar non-nol bila ada gagal.
"""

import json
import socket
import subprocess
import sys
import time
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SERVER = Path(__file__).resolve().parent / "serve_web.py"
LOG = ROOT / ".cache" / "f4_03_server.log"


def free_port():
    with socket.socket() as sock:
        sock.bind(("127.0.0.1", 0))
        return sock.getsockname()[1]


def http_request(url, method="GET", timeout=5):
    request = urllib.request.Request(url, method=method)
    try:
        with urllib.request.urlopen(request, timeout=timeout) as response:
            return (
                response.status,
                response.headers,
                response.read().decode("utf-8"),
            )
    except urllib.error.HTTPError as exc:
        return exc.code, exc.headers, exc.read().decode("utf-8")


def wait_ready(base, process, timeout=5.0):
    deadline = time.time() + timeout
    while time.time() < deadline:
        if process.poll() is not None:
            raise RuntimeError(
                "Server berhenti sebelum siap; lihat .cache/f4_03_server.log"
            )
        try:
            status, _, _ = http_request(base + "/", timeout=1)
            if status == 200:
                return
        except (urllib.error.URLError, TimeoutError):
            pass
        time.sleep(0.05)
    raise RuntimeError("Server tidak merespons beranda dalam 5 detik.")


def api(base, **params):
    url = base + "/api/calculate?" + urllib.parse.urlencode(params)
    return http_request(url)


def cli_json(binary, map_name, start, goal):
    command = [
        str(binary),
        "--map",
        f"maps/{map_name}",
        "--start",
        start,
        "--goal",
        goal,
        "--json",
    ]
    result = subprocess.run(
        command, capture_output=True, text=True, cwd=str(ROOT)
    )
    if result.returncode != 0:
        raise AssertionError(f"CLI gagal ({result.returncode}): {result.stderr}")
    return json.loads(result.stdout)


def assert_error(status, body, code, label):
    try:
        payload = json.loads(body)
    except json.JSONDecodeError as exc:
        raise AssertionError(f"{label}: respons bukan JSON: {body!r}") from exc
    if payload.get("status") != "error" or payload.get("code") != code:
        raise AssertionError(f"{label}: kode/response salah: {payload!r}")
    if not payload.get("error"):
        raise AssertionError(f"{label}: pesan error kosong")


def main():
    binary = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "pareto-dijkstra"
    if not binary.is_file():
        binary = ROOT / "build" / "pareto-dijkstra"
    if not binary.is_file():
        print("GAGAL: binary C++ tidak ditemukan (build dulu atau beri path).")
        return 1

    LOG.parent.mkdir(parents=True, exist_ok=True)
    port = free_port()
    log_file = LOG.open("w", encoding="utf-8")
    process = subprocess.Popen(
        [
            sys.executable,
            str(SERVER),
            "--host",
            "127.0.0.1",
            "--port",
            str(port),
            "--binary",
            str(binary),
        ],
        stdout=subprocess.DEVNULL,
        stderr=log_file,
        text=True,
    )
    base = f"http://127.0.0.1:{port}"

    try:
        wait_ready(base, process)

        # 1. Beranda dan aset statik.
        status, headers, body = http_request(base + "/")
        assert status == 200, f"beranda HTTP {status}"
        assert "PARETOPATH" in body.upper(), "beranda tidak berisi PARETOPATH"
        assert "text/html" in headers.get("Content-Type", "").lower()
        status, headers, _ = http_request(base + "/app.js")
        assert status == 200, f"app.js HTTP {status}"
        assert "javascript" in headers.get("Content-Type", "").lower()
        status, _, body = http_request(base + "/maps/map_01.txt")
        assert status == 200 and body.startswith("100 100"), "peta statik tidak dimuat"

        # 2. API sama dengan CLI (kecuali stats.timeMs).
        status, _, body = api(base, map="tiny_10x10.txt", start="4,1", goal="4,8")
        assert status == 200, f"API tiny HTTP {status}: {body}"
        data = json.loads(body)
        expected = cli_json(binary, "tiny_10x10.txt", "4,1", "4,8")
        assert data["status"] == "ok" and len(data["routes"]) == 3
        for key in ("version", "map", "start", "goal", "routes", "singles",
                    "paretoOnlyCount"):
            assert data[key] == expected[key], f"API/CLI berbeda pada '{key}'"
        for key in ("labelsCreated", "labelsPruned", "truncated"):
            assert data["stats"][key] == expected["stats"][key]
        assert data["map"]["file"] == "maps/tiny_10x10.txt"

        # 3. Alias map: tanpa .txt, dengan awalan maps/, keduanya.
        for alias in ("map_01", "maps/map_01.txt", "maps/map_01"):
            status, _, body = api(base, map=alias, start="18,0", goal="18,2")
            assert status == 200, f"alias {alias!r} HTTP {status}: {body}"
            alias_data = json.loads(body)
            assert alias_data["map"]["file"] == "maps/map_01.txt"
            assert alias_data["status"] == "ok"

        # 4. no_route tetap 200 dengan JSON jelas.
        status, _, body = api(base, map="uji_c_terpisah_8x6.txt",
                             start="1,1", goal="1,6")
        assert status == 200, f"no_route HTTP {status}: {body}"
        no_route = json.loads(body)
        assert no_route["status"] == "no_route"
        assert no_route["routes"] == [] and no_route["singles"] == []

        # 5. Input salah -> 400 JSON error.
        bad_cases = [
            {"map": "tiny_10x10.txt", "start": "100,0", "goal": "4,8"},
            {"map": "tiny_10x10.txt", "start": "4,1,2", "goal": "4,8"},
            {"map": "tiny_10x10.txt", "start": "abc,1", "goal": "4,8"},
            {"map": "tiny_10x10.txt", "start": "4,1"},
        ]
        for params in bad_cases:
            status, _, body = api(base, **params)
            assert status == 400, f"input {params} HTTP {status}: {body}"
            assert_error(status, body, "invalid_input", f"input {params}")

        # Parameter ekstra diabaikan.
        status, _, body = api(
            base, map="tiny_10x10.txt", start="4,1", goal="4,8", extra="x"
        )
        assert status == 200 and json.loads(body)["status"] == "ok"

        # 6. Path traversal / peta tidak diizinkan.
        status, _, body = api(base, map="../../etc/passwd",
                             start="1,1", goal="1,2")
        assert status == 400, f"traversal HTTP {status}: {body}"
        assert_error(status, body, "map_not_allowed", "traversal")
        assert "passwd" not in body.lower(), "respons membocorkan input/path"

        # 7. Duplikat parameter.
        url = (
            base
            + "/api/calculate?map=tiny_10x10.txt&map=map_01.txt"
            + "&start=1,1&goal=2,2"
        )
        status, _, body = http_request(url)
        assert status == 400, f"duplikat HTTP {status}: {body}"
        assert_error(status, body, "invalid_input", "duplikat")

        # 8. Metode/route API salah.
        status, _, body = http_request(base + "/api/calculate", method="POST")
        assert status == 405, f"POST HTTP {status}: {body}"
        assert_error(status, body, "method_not_allowed", "POST")

        status, _, body = http_request(base + "/api/unknown")
        assert status == 404, f"API unknown HTTP {status}: {body}"
        assert_error(status, body, "not_found", "API unknown")

        print("SELESAI: server F4-03 dan endpoint /api/calculate lolos.")
        return 0
    except AssertionError as exc:
        print(f"GAGAL: {exc}")
        print(f"Log server: {LOG}")
        try:
            print(LOG.read_text(encoding="utf-8")[-2000:])
        except OSError:
            pass
        return 1
    finally:
        process.terminate()
        try:
            process.wait(timeout=3)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait(timeout=3)
        log_file.close()


if __name__ == "__main__":
    raise SystemExit(main())