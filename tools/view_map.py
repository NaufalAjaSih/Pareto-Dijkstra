#!/usr/bin/env python3
"""
tools/view_map.py

Pratinjau peta teks di terminal dengan ANSI color dan statistik (F1-10 & F1-07).
Menampilkan peta 100x100 (atau ukuran lain) dengan warna resmi tiap jenis kotak types.h.
"""

import sys
import argparse
from pathlib import Path
from collections import Counter

# Bobot dan warna sesuai types.h & web UI
CELL_INFO = {
    "#": {"name": "Rintangan",    "ansi": "\033[90m#\033[0m",  "cost": None},
    ".": {"name": "Jalan biasa",  "ansi": "\033[97m.\033[0m",  "cost": "J:1.0 W:1.5 E:110 C:800"},
    "T": {"name": "Jalan tol",    "ansi": "\033[93mT\033[0m",  "cost": "J:1.0 W:0.75 E:85 C:1500"},
    "A": {"name": "Jalan arteri", "ansi": "\033[92mA\033[0m",  "cost": "J:1.0 W:1.0 E:95 C:1100"},
    "K": {"name": "Jalan kampung","ansi": "\033[94mK\033[0m",  "cost": "J:1.0 W:2.4 E:130 C:700"},
    "S": {"name": "Jalan tikus",  "ansi": "\033[95mS\033[0m",  "cost": "J:1.0 W:3.0 E:150 C:600"},
    "U": {"name": "Tanjakan",     "ansi": "\033[91mU\033[0m",  "cost": "J:1.0 W:2.0 E:180 C:1000"},
}

def load_map(path: Path):
    if not path.is_file():
        raise FileNotFoundError(f"File peta tidak ditemukan: {path}")
    with open(path, "r", encoding="utf-8") as f:
        lines = [line.rstrip("\r\n") for line in f]

    # Buang baris kosong di akhir file.
    while lines and lines[-1].strip() == "":
        lines.pop()
    if not lines:
        raise ValueError("File peta kosong.")

    # Header opsional sesuai spesifikasi Bagian 4.1: "<lebar> <tinggi>".
    declared = None
    head = lines[0].split()
    if len(head) == 2 and all(token.isdigit() for token in head):
        declared = (int(head[0]), int(head[1]))
        lines = lines[1:]
        if not lines:
            raise ValueError("File peta tidak berisi grid.")

    height = len(lines)
    width = len(lines[0])
    if declared is not None and declared != (width, height):
        raise ValueError(
            f"Header {declared[0]}x{declared[1]} tidak cocok dengan grid {width}x{height}."
        )
    for i, line in enumerate(lines):
        if len(line) != width:
            raise ValueError(f"Baris {i+1} memiliki panjang {len(line)}, berbeda dari lebar {width}.")
        for j, ch in enumerate(line):
            if ch not in CELL_INFO:
                raise ValueError(f"Karakter tidak dikenal '{ch}' di baris {i+1}, kolom {j+1}.")
    return lines, width, height

def print_stats(lines, width, height, filepath):
    total = width * height
    counter = Counter("".join(lines))
    road_count = total - counter.get("#", 0)

    print("\033[1;36m=== INFORMASI PETA ===\033[0m")
    print(f"File       : {filepath}")
    print(f"Dimensi    : {width} × {height} ({total} sel)")
    print(f"Jalan      : {road_count} sel ({(road_count/total)*100:.2f}%)")
    print(f"Rintangan  : {counter.get('#', 0)} sel ({(counter.get('#', 0)/total)*100:.2f}%)\n")

    print("\033[1;36m=== DISTRIBUSI JENIS KOTAK (types.h) ===\033[0m")
    print(f"{'Simbol':<8} {'Jenis Kotak':<16} {'Jumlah':<10} {'Persen':<10} {'Bobot (Jarak/Waktu/Energi/Biaya)'}")
    print("-" * 75)
    for ch in ["#", ".", "T", "A", "K", "S", "U"]:
        count = counter.get(ch, 0)
        info = CELL_INFO[ch]
        cost_str = info["cost"] if info["cost"] else "— (Tidak dapat dilalui)"
        pct = (count / total) * 100
        styled_symbol = f"  {info['ansi']}   "
        print(f"{styled_symbol:<16} {info['name']:<16} {count:<10} {pct:>5.2f}%     {cost_str}")
    print()

def print_grid(lines, width, height, start_x=0, start_y=0, view_w=None, view_h=None):
    end_x = min(width, start_x + (view_w if view_w else width))
    end_y = min(height, start_y + (view_h if view_h else height))

    print(f"\033[1;33mGrid Window: x=[{start_x}..{end_x-1}], y=[{start_y}..{end_y-1}]\033[0m")

    # Header kolom koordinat x
    header_tens = "   " + "".join(str((x // 10) % 10) if x % 10 == 0 else " " for x in range(start_x, end_x))
    header_ones = "   " + "".join(str(x % 10) for x in range(start_x, end_x))
    print(header_tens)
    print(header_ones)
    print("   " + "-" * (end_x - start_x))

    for y in range(start_y, end_y):
        row_str = "".join(CELL_INFO.get(lines[y][x], {}).get("ansi", lines[y][x]) for x in range(start_x, end_x))
        print(f"{y:02d}|{row_str}")
    print()

def main():
    parser = argparse.ArgumentParser(description="Pratinjau peta Pareto-Dijkstra di terminal.")
    parser.add_argument("map_file", nargs="?", default="maps/map_01.txt", help="Path ke file peta (default: maps/map_01.txt)")
    parser.add_argument("--full", action="store_true", help="Cetak seluruh grid 100x100 di terminal")
    parser.add_argument("--crop", action="store_true", help="Cetak potongan grid (default 50x30 agar muat di layar)")
    parser.add_argument("--x", type=int, default=0, help="Koordinat x awal potong")
    parser.add_argument("--y", type=int, default=0, help="Koordinat y awal potong")
    parser.add_argument("--w", type=int, default=60, help="Lebar potong")
    parser.add_argument("--h", type=int, default=30, help="Tinggi potong")
    parser.add_argument("--stats-only", action="store_true", help="Hanya tampilkan statistik")

    args = parser.parse_args()
    map_path = Path(args.map_file)

    try:
        lines, w, h = load_map(map_path)
    except Exception as e:
        print(f"\033[91mError: {e}\033[0m", file=sys.stderr)
        sys.exit(1)

    print_stats(lines, w, h, map_path)

    if not args.stats_only:
        if args.full:
            print_grid(lines, w, h, 0, 0, w, h)
        elif args.crop:
            print_grid(lines, w, h, args.x, args.y, args.w, args.h)
        else:
            # Default preview: potong window tengah/awal yang menarik (misal 60x30)
            print("\033[90m(Menampilkan pratinjau potongan 60×30. Gunakan --full untuk cetak 100×100 penuh, atau --crop --x ... --y ...)\033[0m")
            print_grid(lines, w, h, 0, 0, 60, 30)

if __name__ == "__main__":
    main()
