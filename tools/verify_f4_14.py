#!/usr/bin/env python3
"""F4-14: bandingkan hasil server /api/calculate dengan CLI --json.

Pemakaian:
  python3 tools/verify_f4_14.py [path-binary]

Server dijalankan di 127.0.0.1 pada port bebas. Untuk 5 pasangan titik berbeda,
script memanggil API dan CLI, memparsing JSON, lalu membandingkan seluruh field
kecuali stats.timeMs (waktu eksekusi volatile dan memang bisa berbeda). Bila
ada perbedaan, script mencetak bidang pertama yang berbeda dan keluar kode
non-nol. Server dihentikan di akhir.
"""

import copy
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
LOG = ROOT / ".cache" / "f4_14_server.log"

# Lima pasangan titik berbeda, mencakup banyak rute, awal=tujuan, dan no_route.
CASES = [
    {
        "name": "tiny 3 rute",
        "map": "tiny_10x10.txt",
        "start": "4,1",
        "goal": "4,8",
    },
    {
        "name": "tiny awal=tujuan",
        "map": "tiny_10x10.txt",
        "start": "4,1",
        "goal": "4,1",
    },
    {
        "name": "map_02 3 rute",
        "map": "map_02.txt",
        "start": "50,15",
        "goal": "50,85",
    },
    {
        "name": "f4_05 9 rute",
        "map": "f4_05_koridor_8x8.txt",
        "start": "1,1",
        "goal": "6,6",
    },
    {
        "name": "uji_c no_route",
        "map": "uji_c_terpisah_8x6.txt",
        "start": "1,1",
        "goal": "1,6",
    },
]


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
                "Server berhenti sebelum siap; lihat .cache/f4_14_server.log"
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


def without_time_ms(payload):
    """Salin JSON dan buang stats.timeMs, yang volatile antar-run."""
    copy_payload = copy.deepcopy(payload)
    copy_payload.get("stats", {}).pop("timeMs", None)
    return copy_payload


def first_difference(a, b, path="$"):
    """Kembalikan deskripsi bidang pertama yang berbeda, atau None."""
    if type(a) is not type(b):
        return f"{path}: tipe {type(a).__name__} != {type(b).__name__}"
    if isinstance(a, dict):
        for key in a.keys() | b.keys():
            if key not in a:
                return f"{path}.{key}: hanya ada di hasil CLI"
            if key not in b:
                return f"{path}.{key}: hanya ada di hasil API"
            difference = first_difference(a[key], b[key], f"{path}.{key}")
            if difference is not None:
                return difference
        return None
    if isinstance(a, list):
        if len(a) != len(b):
            return f"{path}: panjang {len(a)} != {len(b)}"
        for index, (left, right) in enumerate(zip(a, b)):
            difference = first_difference(left, right, f"{path}[{index}]")
            if difference is not None:
                return difference
        return None
    if a != b:
        return f"{path}: {a!r} != {b!r}"
    return None


def compare_pair(base, binary, case):
    status, _, body = api(
        base, map=case["map"], start=case["start"], goal=case["goal"]
    )
    if status != 200:
        raise AssertionError(f"{case['name']}: API HTTP {status}: {body}")

    api_data = json.loads(body)
    cli_data = cli_json(binary, case["map"], case["start"], case["goal"])

    if api_data.get("stats", {}).get("timeMs", -1) < 0:
        raise AssertionError(f"{case['name']}: API timeMs tidak valid")
    if cli_data.get("stats", {}).get("timeMs", -1) < 0:
        raise AssertionError(f"{case['name']}: CLI timeMs tidak valid")

    api_normalized = without_time_ms(api_data)
    cli_normalized = without_time_ms(cli_data)
    difference = first_difference(api_normalized, cli_normalized)
    if difference is not None:
        raise AssertionError(f"{case['name']}: {difference}")

    return api_data, cli_data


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

        for case in CASES:
            api_data, cli_data = compare_pair(base, binary, case)
            print(
                f"PASS  {case['name']}: status={api_data['status']}, "
                f"routes={len(api_data['routes'])}, "
                f"singles={len(api_data['singles'])}, "
                f"paretoOnly={api_data['paretoOnlyCount']}"
            )

        print(
            f"\nSELESAI: {len(CASES)} pasangan API vs CLI identik "
            "(kecuali stats.timeMs)."
        )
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