#!/usr/bin/env python3
"""F2-17: membuat lima SVG ilustrasi penelusuran label di peta kecil.

Peta ilustrasi 5x5 dengan satu rintangan di tengah; titik awal (1, 1) dan
tujuan (3, 3). Dua rute mengelilingi rintangan dipakai pada panel hasil.
"""

from pathlib import Path

CELL = 56
MARGIN = 24
LABEL_FONT = 11

MAP = [
    "#####",
    "#...#",
    "#.#.#",
    "#...#",
    "#####",
]

COLORS = {
    "ground": "#f4f1ea",
    "road": "#fbf9f2",
    "wall": "#cfc6b4",
    "border": "#b9ae97",
    "active": "#10b981",
    "activeFill": "rgba(16, 185, 129, 0.28)",
    "discard": "#ef4444",
    "discardFill": "rgba(239, 68, 68, 0.22)",
    "routeA": "#10b981",
    "routeB": "#f59e0b",
    "text": "#27272a",
}

ROWS = len(MAP)
COLS = len(MAP[0])
WIDTH = MARGIN * 2 + COLS * CELL
GRID_HEIGHT = ROWS * CELL
HEIGHT = MARGIN * 2 + GRID_HEIGHT + 64


def cell_xy(row, col):
    return MARGIN + col * CELL, MARGIN + row * CELL


def cell_center(row, col):
    x, y = cell_xy(row, col)
    return x + CELL / 2, y + CELL / 2


def draw_grid():
    parts = []
    for row, line in enumerate(MAP):
        for col, ch in enumerate(line):
            x, y = cell_xy(row, col)
            fill = COLORS["wall"] if ch == "#" else COLORS["road"]
            parts.append(
                f'<rect x="{x}" y="{y}" width="{CELL}" height="{CELL}" '
                f'fill="{fill}" stroke="{COLORS["border"]}" stroke-width="1"/>'
            )
    return "\n".join(parts)


def draw_highlight(row, col, color, fill):
    x, y = cell_xy(row, col)
    return (
        f'<rect x="{x + 3}" y="{y + 3}" width="{CELL - 6}" height="{CELL - 6}" '
        f'rx="6" fill="{fill}" stroke="{color}" stroke-width="3"/>'
    )


def draw_label(row, col, text, color):
    cx, cy = cell_center(row, col)
    return (
        f'<text x="{cx}" y="{cy + 4}" text-anchor="middle" '
        f'font-family="ui-monospace, Menlo, monospace" font-size="{LABEL_FONT}" '
        f'font-weight="700" fill="{color}">{text}</text>'
    )


def draw_route(points, color):
    coords = " ".join(f"{cell_center(r, c)[0]:.1f},{cell_center(r, c)[1]:.1f}"
                      for r, c in points)
    return (
        f'<polyline points="{coords}" fill="none" stroke="{color}" '
        f'stroke-width="6" stroke-linecap="round" stroke-linejoin="round" '
        f'opacity="0.85"/>'
    )


def svg_document(title, body, caption):
    caption_y = MARGIN + GRID_HEIGHT + 34
    return f"""<svg xmlns="http://www.w3.org/2000/svg" width="{WIDTH}" height="{HEIGHT}" viewBox="0 0 {WIDTH} {HEIGHT}" role="img">
  <rect width="{WIDTH}" height="{HEIGHT}" fill="{COLORS['ground']}"/>
  <text x="{MARGIN}" y="{MARGIN - 6}" font-family="ui-sans-serif, system-ui, sans-serif" font-size="15" font-weight="700" fill="{COLORS['text']}">{title}</text>
{body}
  <text x="{MARGIN}" y="{caption_y}" font-family="ui-sans-serif, system-ui, sans-serif" font-size="12" fill="{COLORS['text']}">{caption}</text>
</svg>
"""


PANELS = [
    {
        "name": "label_01_awal",
        "title": "1. Label awal",
        "caption": "Label awal di titik start: jarak 0, waktu 0, energi 0, biaya 0.",
        "highlights": [((1, 1), COLORS["active"], COLORS["activeFill"])],
        "labels": [((1, 1), "(0,0,0,0)", COLORS["active"])],
        "routes": [],
    },
    {
        "name": "label_02_menyebarkan",
        "title": "2. Label menyebar",
        "caption": "Setiap tetangga yang bisa dilewati mendapat label baru.",
        "highlights": [
            ((1, 1), COLORS["active"], COLORS["activeFill"]),
            ((1, 2), COLORS["active"], COLORS["activeFill"]),
            ((2, 1), COLORS["active"], COLORS["activeFill"]),
        ],
        "labels": [
            ((1, 2), "(1,...)", COLORS["active"]),
            ((2, 1), "(1,...)", COLORS["active"]),
        ],
        "routes": [],
    },
    {
        "name": "label_03_kalah",
        "title": "3. Label kalah dibuang",
        "caption": "Label yang kalah di semua kriteria pada kotak yang sama dibuang.",
        "highlights": [
            ((1, 2), COLORS["active"], COLORS["activeFill"]),
            ((1, 3), COLORS["active"], COLORS["activeFill"]),
            ((2, 1), COLORS["discard"], COLORS["discardFill"]),
        ],
        "labels": [
            ((1, 3), "(hemat)", COLORS["active"]),
            ((2, 1), "✗ kalah", COLORS["discard"]),
        ],
        "routes": [],
    },
    {
        "name": "label_04_tujuan",
        "title": "4. Tujuan tercapai",
        "caption": "Beberapa label bisa sampai di tujuan sekaligus; semuanya disimpan.",
        "highlights": [
            ((2, 3), COLORS["active"], COLORS["activeFill"]),
            ((3, 2), COLORS["active"], COLORS["activeFill"]),
            ((3, 3), COLORS["active"], COLORS["activeFill"]),
        ],
        "labels": [
            ((2, 3), "(...)", COLORS["active"]),
            ((3, 2), "(...)", COLORS["active"]),
            ((3, 3), "2 rute", COLORS["text"]),
        ],
        "routes": [],
    },
    {
        "name": "label_05_hasil",
        "title": "5. Hasil akhir",
        "caption": "Dua rute Pareto mengelilingi rintangan: hijau dan oranye.",
        "highlights": [],
        "labels": [
            ((3, 3), "2 rute", COLORS["text"]),
        ],
        "routes": [
            ([(1, 1), (1, 2), (1, 3), (2, 3), (3, 3)], COLORS["routeA"]),
            ([(1, 1), (2, 1), (3, 1), (3, 2), (3, 3)], COLORS["routeB"]),
        ],
    },
]


def build_panel(panel):
    body = [draw_grid()]
    for points, color in panel["routes"]:
        body.append(draw_route(points, color))
    for (row, col), color, fill in panel["highlights"]:
        body.append(draw_highlight(row, col, color, fill))
    for (row, col), text, color in panel["labels"]:
        body.append(draw_label(row, col, text, color))
    return svg_document(panel["title"], "\n".join(body), panel["caption"])


def main():
    out_dir = Path(__file__).resolve().parent.parent / "docs" / "images"
    out_dir.mkdir(parents=True, exist_ok=True)
    for panel in PANELS:
        path = out_dir / f"{panel['name']}.svg"
        path.write_text(build_panel(panel), encoding="utf-8")
        print(f"ditulis: {path}")


if __name__ == "__main__":
    main()