#!/bin/sh
# F4-11: verifikasi peta uji Fase 4.
#
# Setiap peta kecil 6x6-8x8 harus bisa dibaca, punya jalur dari awal ke
# tujuan (kecuali f4_06 yang sengaja tidak punya jalur), dan menghasilkan
# jumlah rute Pareto yang sesuai. Dua peta benchmark juga diperiksa sebagai
# potongan persis dari maps/map_01.txt.
#
# Pemakaian:
#   tools/verify_f4_11.sh [out_dir] [binary]
#
# Default: out_dir=.cache/f4_11 dan binary=./build/pareto-dijkstra.
# Contoh:
#   tools/verify_f4_11.sh
#   BIN=./build/pareto-dijkstra tools/verify_f4_11.sh .cache/f4_11

set -eu

OUT=${1:-.cache/f4_11}
BIN=${2:-${BIN:-./build/pareto-dijkstra}}
mkdir -p "$OUT"

python3 - "$BIN" "$OUT" <<'PY'
import json
import os
import subprocess
import sys

BIN = sys.argv[1]
OUT = sys.argv[2]

CRITERIA = ("distance", "time", "energy", "cost")
VALID_CHARS = set("#.TKAUS")


def close(a, b):
    return abs(a - b) <= 1e-9


def same_cost(a, b):
    return all(close(a[k], b[k]) for k in CRITERIA)


def read_map(path):
    with open(path, encoding="utf-8") as f:
        lines = f.read().splitlines()
    width, height = map(int, lines[0].split())
    grid = lines[1:1 + height]
    assert len(grid) == height, f"{path}: jumlah baris {len(grid)} != {height}"
    assert all(len(row) == width for row in grid), f"{path}: lebar baris tidak konsisten"
    assert all(set(row) <= VALID_CHARS for row in grid), f"{path}: karakter tidak valid"
    return width, height, grid


CASES = [
    {
        "file": "f4_01_rintangan_8x8.txt",
        "width": 8, "height": 8, "start": (1, 1), "goal": (6, 6),
        "routes": 3,
        "description": "banyak rintangan, dua koridor berliku",
    },
    {
        "file": "f4_02_tol_8x8.txt",
        "width": 8, "height": 8, "start": (1, 1), "goal": (6, 6),
        "routes": 2,
        "description": "banyak tol, L tol vs L murah",
    },
    {
        "file": "f4_03_sempit_7x7.txt",
        "width": 7, "height": 7, "start": (1, 1), "goal": (5, 5),
        "routes": 2,
        "description": "jalan sempit 1-cell, serpenting vs lurus",
    },
    {
        "file": "f4_04_buntu_8x6.txt",
        "width": 8, "height": 6, "start": (1, 1), "goal": (5, 4),
        "routes": 1,
        "description": "buntu, jalan utama + cul-de-sac",
    },
    {
        "file": "f4_05_koridor_8x8.txt",
        "width": 8, "height": 8, "start": (1, 1), "goal": (6, 6),
        "routes": 9,
        "description": "tiga koridor, banyak rute Pareto",
    },
    {
        "file": "f4_06_no_jalur_8x8.txt",
        "width": 8, "height": 8, "start": (1, 1), "goal": (6, 6),
        "routes": 0,
        "description": "sengaja tidak ada jalur (dua komponen)",
        "no_route": True,
    },
    {
        "file": "f4_bench_20x20.txt",
        "width": 20, "height": 20, "start": (1, 1), "goal": (18, 18),
        "routes": 8,
        "description": "benchmark 20x20, potongan map_01",
        "crop": ("map_01.txt", 17, 41),
    },
    {
        "file": "f4_bench_50x50.txt",
        "width": 50, "height": 50, "start": (1, 1), "goal": (48, 48),
        "routes": 64,
        "description": "benchmark 50x50, potongan map_01",
        "crop": ("map_01.txt", 6, 37),
    },
]


def check_case(case):
    name = case["file"]
    src = os.path.join("maps", name)
    width, height, grid = read_map(src)
    assert (width, height) == (case["width"], case["height"]), (
        f"{name}: ukuran {width}x{height} != {case['width']}x{case['height']}"
    )

    sr, sc = case["start"]
    gr, gc = case["goal"]
    assert grid[sr][sc] != "#", f"{name}: titik awal di rintangan"
    assert grid[gr][gc] != "#", f"{name}: titik tujuan di rintangan"

    if "crop" in case:
        src_name, y0, x0 = case["crop"]
        _, _, source = read_map(os.path.join("maps", src_name))
        expected = [row[x0:x0 + width] for row in source[y0:y0 + height]]
        assert grid == expected, f"{name}: bukan potongan {src_name} pada offset ({y0},{x0})"

    out = os.path.join(OUT, name + ".json")
    proc = subprocess.run(
        [BIN, "--map", src, "--start", str(sr), str(sc),
         "--goal", str(gr), str(gc), "--out", out],
        capture_output=True, text=True,
    )
    assert proc.returncode == 0, f"{name}: binary keluar kode {proc.returncode}: {proc.stderr}"

    with open(out, encoding="utf-8") as f:
        data = json.load(f)

    assert data["version"] == 1, f"{name}: version != 1"
    assert data["map"] == {"file": src, "width": width, "height": height}, (
        f"{name}: blok map tidak sesuai"
    )
    assert data["start"] == {"row": sr, "col": sc}, f"{name}: start tidak sesuai"
    assert data["goal"] == {"row": gr, "col": gc}, f"{name}: goal tidak sesuai"
    assert data["stats"]["truncated"] is False, f"{name}: hasil terpotong (truncated)"

    if case.get("no_route"):
        assert data["status"] == "no_route", f"{name}: status {data['status']} != no_route"
        assert data["routes"] == [], f"{name}: no_route tapi ada rute"
        assert data["singles"] == [], f"{name}: no_route tapi ada hasil single"
        assert data["paretoOnlyCount"] == 0, f"{name}: no_route tapi paretoOnlyCount != 0"
        print(f"  OK  {name:32s} no_route (sengaja)          labels={data['stats']['labelsCreated']:5d}")
        return

    assert data["status"] == "ok", f"{name}: status {data['status']} != ok"
    assert len(data["routes"]) == case["routes"], (
        f"{name}: {len(data['routes'])} rute != expected {case['routes']}"
    )
    assert len(data["singles"]) == 4, f"{name}: singles harus 4 entri"

    by_index = {r["index"]: r for r in data["routes"]}
    for route in data["routes"]:
        assert route["path"][0] == [sr, sc], f"{name}: rute {route['index']} tidak dari start"
        assert route["path"][-1] == [gr, gc], f"{name}: rute {route['index']} tidak ke goal"
        assert route["steps"] == len(route["path"]) - 1, (
            f"{name}: rute {route['index']} steps tidak konsisten"
        )
        assert all(
            abs(a[0] - b[0]) + abs(a[1] - b[1]) == 1
            for a, b in zip(route["path"], route["path"][1:])
        ), f"{name}: rute {route['index']} ada lompatan tak berurutan"
        assert route["total"]["distance"] == route["steps"], (
            f"{name}: rute {route['index']} distance != steps"
        )
        assert all(route["total"][k] > 0 for k in CRITERIA), (
            f"{name}: rute {route['index']} ada biaya nol/negatif"
        )

    single_totals = [s["total"] for s in data["singles"]]
    expected_only = 0
    for route in data["routes"]:
        if not any(same_cost(route["total"], single) for single in single_totals):
            expected_only += 1
    assert data["paretoOnlyCount"] == expected_only, (
        f"{name}: paretoOnlyCount {data['paretoOnlyCount']} != hitung sendiri {expected_only}"
    )

    print(
        f"  OK  {name:32s} ok routes={len(data['routes']):2d} "
        f"paretoOnly={data['paretoOnlyCount']:2d} "
        f"labels={data['stats']['labelsCreated']:5d} "
        f"time={data['stats']['timeMs']:7.2f}ms  ({case['description']})"
    )


def main():
    failures = 0
    for case in CASES:
        try:
            check_case(case)
        except AssertionError as err:
            failures += 1
            print(f"FAIL  {case['file']:32s} {err}")

    if failures:
        print(f"\nGAGAL: {failures} dari {len(CASES)} peta tidak lolos.")
        sys.exit(1)

    print(f"\nSELESAI: {len(CASES)} peta F4-11 valid dan siap dipakai untuk tes.")


if __name__ == "__main__":
    main()
PY
