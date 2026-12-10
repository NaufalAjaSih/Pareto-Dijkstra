#!/bin/sh
# F3-15: uji end-to-end tiga skenario dari perintah CLI sampai result.json.
#
# Pemakaian:
#   tools/verify_f3_15.sh [out_dir]
#
# Default keluaran: .cache/f3_15/. Binari dapat diganti lewat BIN,
# misalnya BIN=./build/pareto-dijkstra tools/verify_f3_15.sh

set -eu

BIN=${BIN:-./build/pareto-dijkstra}
OUT=${1:-.cache/f3_15}
mkdir -p "$OUT"

echo "== Skenario 1: tiny_10x10.txt, (4,1) -> (4,8) =="
"$BIN" --map maps/tiny_10x10.txt --start 4 1 --goal 4 8 --out "$OUT/tiny.json"
python3 - "$OUT/tiny.json" <<'PY'
import json, sys

with open(sys.argv[1], encoding="utf-8") as f:
    d = json.load(f)

assert d["version"] == 1
assert d["status"] == "ok"
assert d["map"] == {"file": "maps/tiny_10x10.txt", "width": 10, "height": 10}
assert d["start"] == {"row": 4, "col": 1}
assert d["goal"] == {"row": 4, "col": 8}
assert len(d["routes"]) == 3
assert [r["index"] for r in d["routes"]] == [1, 2, 3]
assert [r["nickname"] for r in d["routes"]] == [
    "Terpendek, Paling Hemat Energi",
    "Tercepat",
    "Termurah",
]
assert d["routes"][0]["total"] == {"distance": 7, "time": 10.5, "energy": 935, "cost": 7100}
assert d["routes"][1]["total"] == {"distance": 11, "time": 9, "energy": 960, "cost": 15800}
assert d["routes"][2]["total"] == {"distance": 11, "time": 31.5, "energy": 1610, "cost": 6800}
assert d["routes"][0]["steps"] == 7
assert d["routes"][1]["steps"] == 11
assert d["routes"][2]["steps"] == 11
assert len(d["singles"]) == 4
assert d["paretoOnlyCount"] == 0
print("  -> 3 rute, paretoOnlyCount 0")
PY

echo "== Skenario 2: uji_c_terpisah_8x6.txt, (1,1) -> (1,6) =="
"$BIN" --map maps/uji_c_terpisah_8x6.txt --start 1 1 --goal 1 6 --out "$OUT/noroute.json"
python3 - "$OUT/noroute.json" <<'PY'
import json, sys

with open(sys.argv[1], encoding="utf-8") as f:
    d = json.load(f)

assert d["version"] == 1
assert d["status"] == "no_route"
assert d["map"] == {"file": "maps/uji_c_terpisah_8x6.txt", "width": 8, "height": 6}
assert d["routes"] == []
assert d["singles"] == []
assert d["paretoOnlyCount"] == 0
assert d["stats"]["truncated"] is False
print("  -> status no_route, routes kosong")
PY

echo "== Skenario 3: map_01.txt, (18,0) -> (18,2) =="
"$BIN" --map maps/map_01.txt --start 18 0 --goal 18 2 --out "$OUT/map_01.json"
python3 - "$OUT/map_01.json" <<'PY'
import json, sys

with open(sys.argv[1], encoding="utf-8") as f:
    d = json.load(f)

assert d["version"] == 1
assert d["status"] in ("ok", "no_route", "truncated")
assert d["map"] == {"file": "maps/map_01.txt", "width": 100, "height": 100}
assert isinstance(d["routes"], list)
assert len(d["routes"]) >= 1
assert isinstance(d["paretoOnlyCount"], int) and d["paretoOnlyCount"] >= 0
assert d["stats"]["truncated"] is False
print(f"  -> {len(d['routes'])} rute, paretoOnlyCount {d['paretoOnlyCount']}")
PY

echo
echo "SELESAI: ketiga skenario CLI lolos (keluaran di $OUT)."