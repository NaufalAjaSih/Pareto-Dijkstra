#!/bin/sh
# F3-07: validasi JSON hasil untuk tiga skenario.
#
# Skenario: (1) tiga rute, (2) tanpa rute, (3) awal sama dengan tujuan.
# Setiap file diperiksa dengan validator (python3 -m json.tool) plus pemeriksaan
# koma berlebih / kutip kurang.
#
# Pemakaian:
#   tools/verify_f3_07.sh [out_dir]

set -eu

BIN=${BIN:-./build/pareto-dijkstra}
OUT=${1:-.cache/f3_07}
mkdir -p "$OUT"

validate() {
    file="$1"
    python3 -m json.tool "$file" >/dev/null
    python3 - "$file" <<'PY'
import json, re, sys

path = sys.argv[1]
with open(path, encoding="utf-8") as f:
    text = f.read()

# json.tool sudah memastikan JSON sah; periksa juga koma berlebih.
if re.search(r",\s*[\]}]", text):
    raise SystemExit(f"koma berlebih di {path}")

json.loads(text)
PY
    echo "  -> $file valid (tanpa koma berlebih)"
}

echo "== Skenario 1: tiga rute (tiny_10x10) =="
"$BIN" --map maps/tiny_10x10.txt --start 4 1 --goal 4 8 --out "$OUT/tiga_rute.json"
python3 - "$OUT/tiga_rute.json" <<'PY'
import json, sys
with open(sys.argv[1], encoding="utf-8") as f:
    d = json.load(f)
assert d["status"] == "ok"
assert len(d["routes"]) == 3
assert d["paretoOnlyCount"] == 0
print("  -> 3 rute, paretoOnlyCount 0")
PY
validate "$OUT/tiga_rute.json"

echo "== Skenario 2: tanpa rute (uji_c_terpisah) =="
"$BIN" --map maps/uji_c_terpisah_8x6.txt --start 1 1 --goal 1 6 --out "$OUT/no_route.json"
python3 - "$OUT/no_route.json" <<'PY'
import json, sys
with open(sys.argv[1], encoding="utf-8") as f:
    d = json.load(f)
assert d["status"] == "no_route"
assert d["routes"] == []
assert d["singles"] == []
assert d["paretoOnlyCount"] == 0
print("  -> no_route, routes/singles kosong")
PY
validate "$OUT/no_route.json"

echo "== Skenario 3: awal sama dengan tujuan =="
"$BIN" --map maps/tiny_10x10.txt --start 4 1 --goal 4 1 --out "$OUT/awal_sama.json"
python3 - "$OUT/awal_sama.json" <<'PY'
import json, sys
with open(sys.argv[1], encoding="utf-8") as f:
    d = json.load(f)
assert d["status"] == "ok"
assert len(d["routes"]) == 1
assert d["routes"][0]["steps"] == 0
assert d["routes"][0]["total"] == {"distance": 0, "time": 0, "energy": 0, "cost": 0}
assert d["routes"][0]["path"] == [[4, 1]]
assert d["paretoOnlyCount"] == 0
assert len(d["singles"]) == 4
assert all(s["matchesRoute"] == 1 for s in d["singles"])
print("  -> 1 rute, steps 0, semua total 0")
PY
validate "$OUT/awal_sama.json"

echo
echo "SELESAI: ketiga skenario JSON valid (keluaran di $OUT)."