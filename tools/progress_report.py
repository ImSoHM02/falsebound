#!/usr/bin/env python3
"""Generate the decomp progress chart, badges and README section from objdiff's report.json.

Standard library only, no network. The output depends only on the report's data
(no timestamps, no commit hashes), so regenerating from the same report gives
byte-identical files.

Writes (default under docs/progress/):
  progress.svg          squarified treemap, one block per unit, area = code bytes
  badge-code.svg        matched code % of main.dol
  badge-functions.svg   matched/total functions of main.dol
  badge-linked.svg      linked (complete) code % of main.dol
  badge-data.svg        matched data % of main.dol
  badge-effect.svg      matched functions of the effect modules
and rewrites the section between <!-- progress:start --> and <!-- progress:end -->
in README.md (inserted after the Status paragraph if the markers are missing).

With --standins LIST the README also says how many functions are linked as original-code stand-ins
(tools/standin.py): their units count as linked, the functions keep their own (not matched) score.

Usage: progress_report.py [--report build/GYFEA4/report.json] [--out docs/progress]
                          [--readme README.md] [--no-readme] [--standins LIST] [--warn-only]
"""

import argparse
import json
import math
import sys
from pathlib import Path
from typing import Any, Dict, List, Optional, Tuple

START_MARK = "<!-- progress:start -->"
END_MARK = "<!-- progress:end -->"

# ---------------------------------------------------------------------------
# Report model
# ---------------------------------------------------------------------------

# Chart groups: (category id, label). Order is the layout/legend order.
DOL_CATEGORIES = [
    ("game", "Game code"),
    ("hsd", "HSD (sysdolphin)"),
    ("sdk", "Dolphin SDK"),
    ("runtime", "Runtime / MSL / TRK"),
    ("sound", "Sound driver"),
]
MODULE_CATEGORIES = [("effect", "Effect modules (REL)")]


def num(d: Dict[str, Any], key: str) -> float:
    """Report numbers are strings for u64 fields; a missing key means zero."""
    v = d.get(key)
    if v is None:
        return 0.0
    return float(v)


class Unit:
    def __init__(self, raw: Dict[str, Any]):
        m = raw.get("measures", {})
        md = raw.get("metadata", {})
        self.name: str = raw["name"]
        self.short: str = self.name.rsplit("/", 1)[-1]
        self.code = int(num(m, "total_code"))
        self.matched_code = int(num(m, "matched_code"))
        self.fuzzy = num(m, "fuzzy_match_percent")
        self.functions = int(num(m, "total_functions"))
        self.matched_functions = int(num(m, "matched_functions"))
        self.linked = bool(md.get("complete"))
        self.cats: List[str] = list(md.get("progress_categories", []))
        self.matched = self.code > 0 and self.fuzzy >= 99.9999


def measures(m: Dict[str, Any]) -> Dict[str, float]:
    total_code = num(m, "total_code")
    total_data = num(m, "total_data")

    def pct(part: float, whole: float) -> float:
        return 100.0 * part / whole if whole else 0.0

    return {
        "functions": num(m, "total_functions"),
        "matched_functions": num(m, "matched_functions"),
        "code": total_code,
        "matched_code_pct": num(m, "matched_code_percent")
        if "matched_code_percent" in m
        else pct(num(m, "matched_code"), total_code),
        "fuzzy_pct": num(m, "fuzzy_match_percent"),
        "linked_pct": num(m, "complete_code_percent")
        if "complete_code_percent" in m
        else pct(num(m, "complete_code"), total_code),
        "data": total_data,
        "matched_data_pct": num(m, "matched_data_percent")
        if "matched_data_percent" in m
        else pct(num(m, "matched_data"), total_data),
        "units": num(m, "total_units"),
        "linked_units": num(m, "complete_units"),
    }


def load_report(path: Path) -> Tuple[Dict[str, Dict[str, float]], List[Unit]]:
    with open(path, "r", encoding="utf-8") as f:
        data = json.load(f)
    cats = {c["id"]: measures(c.get("measures", {})) for c in data.get("categories", [])}
    units = [Unit(u) for u in data.get("units", [])]
    return cats, units


def standin_totals(report: Path, standins: Path) -> Dict[str, Tuple[int, int]]:
    """Original-code stand-ins (tools/standin.py) per side, 'dol' and 'modules': (functions, code bytes).

    Their units count as linked; the functions keep the C's own match (not matched)."""
    wanted = []
    for line in standins.read_text(encoding="utf-8").splitlines():
        parts = line.split("#", 1)[0].split()
        if len(parts) >= 2:
            stem = parts[0].rsplit(".", 1)[0]  # game/map.c -> game/map
            wanted.append((stem, parts[1]))
    with open(report, "r", encoding="utf-8") as f:
        data = json.load(f)
    out = {"dol": (0, 0), "modules": (0, 0)}
    for u in data.get("units", []):
        md = u.get("metadata", {})
        for stem, fn in wanted:
            if u["name"].endswith("/" + stem):
                for f in u.get("functions", []):
                    if f["name"] == fn:
                        side = "dol" if md.get("module_id", 0) == 0 else "modules"
                        n, b = out[side]
                        out[side] = (n + 1, b + int(num(f, "size")))
    return out


# ---------------------------------------------------------------------------
# Formatting helpers (all deterministic)
# ---------------------------------------------------------------------------


def floor_pct(x: float, digits: int = 2) -> str:
    """Floor, never round up: 99.996 must not read as 100.00."""
    k = 10**digits
    v = math.floor(x * k + 1e-9) / k
    return f"{v:.{digits}f}"


def fnum(x: float) -> str:
    s = f"{x:.1f}"
    return s[:-2] if s.endswith(".0") else s


def esc(s: str) -> str:
    return s.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;").replace('"', "&quot;")


# ---------------------------------------------------------------------------
# Squarified treemap (Bruls, Huizing, van Wijk)
# ---------------------------------------------------------------------------

Rect = Tuple[float, float, float, float]  # x, y, w, h


def squarify(items: List[Tuple[Any, float]], rect: Rect) -> List[Tuple[Any, Rect]]:
    """Lay out (key, weight) items, weights > 0, sorted descending, into rect."""
    out: List[Tuple[Any, Rect]] = []
    items = [(k, w) for k, w in items if w > 0]
    if not items:
        return out
    total = sum(w for _, w in items)
    x, y, w, h = rect
    scale = (w * h) / total
    areas = [(k, wt * scale) for k, wt in items]

    def worst(row: List[float], side: float) -> float:
        s = sum(row)
        if s <= 0 or side <= 0:
            return float("inf")
        return max(max(side * side * a / (s * s), (s * s) / (side * side * a)) for a in row)

    i = 0
    while i < len(areas):
        side = min(w, h)
        row = [areas[i]]
        j = i + 1
        while j < len(areas):
            cur = worst([a for _, a in row], side)
            nxt = worst([a for _, a in row] + [areas[j][1]], side)
            if nxt <= cur:
                row.append(areas[j])
                j += 1
            else:
                break
        s = sum(a for _, a in row)
        if w >= h:
            # Row is a column on the left, of width s / h
            cw = s / h if h else 0
            cy = y
            for k, a in row:
                ch = a / cw if cw else 0
                out.append((k, (x, cy, cw, ch)))
                cy += ch
            x += cw
            w -= cw
        else:
            rh = s / w if w else 0
            cx = x
            for k, a in row:
                cw2 = a / rh if rh else 0
                out.append((k, (cx, y, cw2, rh)))
                cx += cw2
            y += rh
            h -= rh
        i = j
    return out


# ---------------------------------------------------------------------------
# Chart
# ---------------------------------------------------------------------------

BG = "#0d1117"
PANEL = "#161b22"
INK = "#e6edf3"
INK2 = "#9da7b3"
FONT = "-apple-system,BlinkMacSystemFont,'Segoe UI',Helvetica,Arial,sans-serif"

# Fuzzy % bins for units that are not fully matched: (upper bound, fill)
BINS = [
    (25.0, "#3d4455", "0-25%"),
    (50.0, "#3b5a8a", "25-50%"),
    (75.0, "#3a78bd", "50-75%"),
    (90.0, "#4a93d8", "75-90%"),
    (99.0, "#74b0ea", "90-99%"),
    (100.0, "#a9d2f5", "99-99.99%"),
]
MODULE_MIN_SHARE = 0.14
# The 233 modules hold about four times the code of main.dol; cap their share of the chart so
# main.dol stays readable (area is then no longer proportional between the two groups).
MODULE_MAX_SHARE = 0.5
LINKED_FILL = "#238636"
LINKED_EDGE = "#56d364"
MATCHED_FILL = "#2f7d6d"
MATCHED_EDGE = "#7ee0c7"


def unit_style(u: Unit) -> Tuple[str, str, str]:
    """Return (fill, stroke, text colour)."""
    if u.linked:
        return LINKED_FILL, LINKED_EDGE, "#ffffff"
    if u.matched:
        return MATCHED_FILL, MATCHED_EDGE, "#ffffff"
    for hi, fill, _ in BINS:
        if u.fuzzy < hi:
            dark = fill in ("#3d4455", "#3b5a8a", "#3a78bd")
            return fill, "none", "#ffffff" if dark else "#0d1117"
    return BINS[-1][1], "none", "#0d1117"


def text_width(s: str, size: float) -> float:
    return len(s) * size * 0.58


def chart_svg(cats: Dict[str, Dict[str, float]], units: List[Unit]) -> str:
    W, H = 1200, 760
    PAD = 12
    HEAD = 20  # header strip height inside a group
    top = 62  # title area
    bottom = 46  # legend area
    area: Rect = (PAD, top, W - 2 * PAD, H - top - bottom)

    by_cat: Dict[str, List[Unit]] = {}
    for u in units:
        if u.code <= 0:
            continue
        for c in u.cats:
            if c not in ("dol", "modules"):
                by_cat.setdefault(c, []).append(u)

    def cat_total(cid: str) -> int:
        return sum(u.code for u in by_cat.get(cid, []))

    dol_total = sum(cat_total(c) for c, _ in DOL_CATEGORIES)
    mod_total = sum(cat_total(c) for c, _ in MODULE_CATEGORIES)
    # The effect group is far smaller than main.dol; widen it to a minimum share so its labels fit.
    widened = mod_total < dol_total * (MODULE_MIN_SHARE / (1 - MODULE_MIN_SHARE))
    mod_weight = max(float(mod_total), dol_total * MODULE_MIN_SHARE / (1 - MODULE_MIN_SHARE))
    narrowed = mod_weight > dol_total * (MODULE_MAX_SHARE / (1 - MODULE_MAX_SHARE))
    if narrowed:
        mod_weight = dol_total * MODULE_MAX_SHARE / (1 - MODULE_MAX_SHARE)

    p: List[str] = []
    p.append(
        f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" height="{H}" '
        f'font-family="{FONT}" role="img" aria-labelledby="t d">'
    )
    p.append("<title id=\"t\">Decompilation progress by unit</title>")
    p.append(
        '<desc id="d">Treemap of every unit, area proportional to code size, coloured by '
        "fuzzy match percentage. Green units are fully matched; solid green with a bright "
        "border is linked into the rebuilt binary.</desc>"
    )
    p.append(f'<rect width="{W}" height="{H}" rx="8" fill="{BG}"/>')
    p.append(
        f'<text x="{PAD + 4}" y="28" font-size="18" font-weight="700" fill="{INK}">'
        "Yu-Gi-Oh! The Falsebound Kingdom: decompilation progress</text>"
    )
    dol = cats.get("dol", {})
    p.append(
        f'<text x="{PAD + 4}" y="48" font-size="12" fill="{INK2}">'
        f"Block area = code bytes. main.dol: {floor_pct(dol.get('matched_code_pct', 0), 1)}% matched, "
        f"{floor_pct(dol.get('linked_pct', 0), 1)}% linked, "
        f"{int(dol.get('matched_functions', 0))} / {int(dol.get('functions', 0))} functions."
        + (" Effect-module column widened for legibility." if widened else "")
        + (" Effect-module column narrowed (area not to scale between the two groups)." if narrowed else "")
        + "</text>"
    )

    # Top-level split: main.dol vs effect modules.
    tops = [("dol", float(dol_total)), ("modules", mod_weight)]
    gap = 8
    top_rects = dict(squarify(tops, area))
    # Keep gaps between the two big groups.
    top_titles = {
        "dol": ("main.dol", cats.get("dol", {})),
        "modules": ("Effect modules", cats.get("modules", {})),
    }

    def group_header(x: float, y: float, w: float, label: str, m: Dict[str, float], size: float = 12) -> str:
        txt = label
        if m:
            txt += (
                f"  {floor_pct(m.get('matched_code_pct', 0), 1)}% matched / "
                f"{floor_pct(m.get('linked_pct', 0), 1)}% linked"
            )
        if text_width(txt, size) > w - 8:
            txt = label
        if text_width(txt, size) > w - 8:
            return ""
        return f'<text x="{fnum(x + 5)}" y="{fnum(y + 14)}" font-size="{size}" font-weight="600" fill="{INK}">{esc(txt)}</text>'

    for key, rect in squarify(tops, area):
        x, y, w, h = rect
        x += gap / 2
        y += 0
        w -= gap
        label, m = top_titles[key]
        p.append(f'<g><rect x="{fnum(x)}" y="{fnum(y)}" width="{fnum(w)}" height="{fnum(h)}" rx="4" fill="{PANEL}"/>')
        p.append(group_header(x, y, w, label, m, 13))
        inner: Rect = (x + 4, y + HEAD + 2, w - 8, h - HEAD - 6)
        cat_list = DOL_CATEGORIES if key == "dol" else MODULE_CATEGORIES
        items = sorted(
            [(cid, float(cat_total(cid))) for cid, _ in cat_list],
            key=lambda t: (-t[1], t[0]),
        )
        labels = dict(cat_list)
        for cid, crect in squarify(items, inner):
            cx, cy, cw, ch = crect
            cx += 1.5
            cy += 1.5
            cw -= 3
            ch -= 3
            if cw <= 2 or ch <= 2:
                continue
            p.append(f'<rect x="{fnum(cx)}" y="{fnum(cy)}" width="{fnum(cw)}" height="{fnum(ch)}" rx="3" fill="#1c2128"/>')
            p.append(group_header(cx, cy, cw, labels[cid], cats.get(cid, {}), 11))
            body: Rect = (cx + 2, cy + HEAD - 2, cw - 4, ch - HEAD)
            us = sorted(by_cat.get(cid, []), key=lambda u: (-u.code, u.name))
            for u, ur in squarify([(u, float(u.code)) for u in us], body):
                ux, uy, uw, uh = ur
                ux += 0.5
                uy += 0.5
                uw -= 1
                uh -= 1
                if uw <= 0.5 or uh <= 0.5:
                    continue
                fill, stroke, tcol = unit_style(u)
                status = "linked" if u.linked else ("matched, not linked" if u.matched else "in progress")
                tip = (
                    f"{u.name}: {u.matched_functions}/{u.functions} functions, "
                    f"{floor_pct(100.0 * u.matched_code / u.code, 1)}% matched code, "
                    f"{floor_pct(u.fuzzy, 2)}% fuzzy, {u.code} bytes, {status}"
                )
                attrs = f'x="{fnum(ux)}" y="{fnum(uy)}" width="{fnum(uw)}" height="{fnum(uh)}" fill="{fill}"'
                if u.linked:
                    attrs += f' stroke="{stroke}" stroke-width="1.2"'
                elif u.matched:
                    attrs += f' stroke="{stroke}" stroke-width="1.2" stroke-dasharray="3 2"'
                p.append(f"<g><title>{esc(tip)}</title><rect {attrs}/>")
                # Label if it fits.
                size = 10.0
                lab = u.short
                if uw >= text_width(lab, size) + 6 and uh >= 15:
                    p.append(
                        f'<text x="{fnum(ux + 3)}" y="{fnum(uy + 11.5)}" font-size="{fnum(size)}" '
                        f'fill="{tcol}">{esc(lab)}</text>'
                    )
                elif uh >= uw and uw >= 12 and uh >= text_width(lab, size) + 6:
                    tx, ty = ux + 11.5, uy + 3
                    p.append(
                        f'<text transform="translate({fnum(tx)} {fnum(ty)}) rotate(90)" '
                        f'font-size="{fnum(size)}" fill="{tcol}">{esc(lab)}</text>'
                    )
                if u.linked and uw >= 14 and uh >= 14:
                    # Linked marker: small tick in the bottom-right corner.
                    bx, by = ux + uw - 9, uy + uh - 8
                    p.append(
                        f'<path d="M{fnum(bx)} {fnum(by + 2)}l2.2 2.4 4-5" fill="none" stroke="#ffffff" '
                        f'stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"/>'
                    )
                p.append("</g>")
        p.append("</g>")

    # Legend
    ly = H - 30
    lx = PAD + 4
    p.append(f'<text x="{lx}" y="{ly + 11}" font-size="11" fill="{INK2}">Fuzzy match:</text>')
    lx += 82
    for _, fill, lab in BINS:
        p.append(f'<rect x="{lx}" y="{ly}" width="14" height="14" rx="2" fill="{fill}"/>')
        p.append(f'<text x="{lx + 19}" y="{ly + 11}" font-size="11" fill="{INK2}">{lab}</text>')
        lx += 19 + int(text_width(lab, 11)) + 16
    lx += 8
    p.append(f'<rect x="{lx}" y="{ly}" width="14" height="14" rx="2" fill="{MATCHED_FILL}" stroke="{MATCHED_EDGE}" stroke-width="1.2" stroke-dasharray="3 2"/>')
    p.append(f'<text x="{lx + 19}" y="{ly + 11}" font-size="11" fill="{INK2}">100%, not linked</text>')
    lx += 19 + int(text_width("100%, not linked", 11)) + 16
    p.append(f'<rect x="{lx}" y="{ly}" width="14" height="14" rx="2" fill="{LINKED_FILL}" stroke="{LINKED_EDGE}" stroke-width="1.2"/>')
    p.append(f'<path d="M{lx + 3.5} {ly + 8}l2.2 2.4 4-5" fill="none" stroke="#ffffff" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"/>')
    p.append(f'<text x="{lx + 19}" y="{ly + 11}" font-size="11" fill="{INK2}">100% and linked</text>')
    p.append("</svg>")
    return "\n".join(s for s in p if s) + "\n"


# ---------------------------------------------------------------------------
# Badges (flat style, text widths from a per-character table)
# ---------------------------------------------------------------------------

# Approximate Verdana 11px advance widths.
_W = {
    " ": 3.8, "!": 4.4, "%": 9.3, "(": 4.7, ")": 4.7, "+": 8.9, ",": 4.0, "-": 4.8, ".": 4.0,
    "/": 4.7, ":": 4.7, "<": 8.9, "=": 8.9, ">": 8.9,
    "0": 6.9, "1": 6.9, "2": 6.9, "3": 6.9, "4": 6.9, "5": 6.9, "6": 6.9, "7": 6.9, "8": 6.9, "9": 6.9,
    "a": 6.6, "b": 6.9, "c": 5.9, "d": 6.9, "e": 6.6, "f": 3.9, "g": 6.9, "h": 7.0, "i": 3.0,
    "j": 3.6, "k": 6.5, "l": 3.0, "m": 10.5, "n": 7.0, "o": 6.8, "p": 6.9, "q": 6.9, "r": 4.7,
    "s": 5.9, "t": 4.4, "u": 7.0, "v": 6.4, "w": 9.1, "x": 6.4, "y": 6.4, "z": 5.8,
}


def badge_text_width(s: str) -> float:
    return sum(_W.get(c, 7.4 if c.isupper() else 6.9) for c in s)


def badge_color(pct: float) -> str:
    if pct >= 90:
        return "#44cc11"
    if pct >= 75:
        return "#97ca00"
    if pct >= 50:
        return "#a4a61d"
    if pct >= 25:
        return "#dfb317"
    if pct >= 10:
        return "#fe7d37"
    return "#e05d44"


def badge_svg(label: str, value: str, color: str) -> str:
    lw = int(badge_text_width(label) + 12)
    vw = int(badge_text_width(value) + 12)
    w = lw + vw
    lt = lw * 5  # text x in tenths (scale 10)
    vt = (lw + vw / 2) * 10
    return (
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="20" role="img" aria-label="{esc(label)}: {esc(value)}">\n'
        f"<title>{esc(label)}: {esc(value)}</title>\n"
        '<linearGradient id="s" x2="0" y2="100%"><stop offset="0" stop-color="#bbb" stop-opacity=".1"/><stop offset="1" stop-opacity=".1"/></linearGradient>\n'
        f'<clipPath id="r"><rect width="{w}" height="20" rx="3" fill="#fff"/></clipPath>\n'
        f'<g clip-path="url(#r)"><rect width="{lw}" height="20" fill="#555"/><rect x="{lw}" width="{vw}" height="20" fill="{color}"/>'
        f'<rect width="{w}" height="20" fill="url(#s)"/></g>\n'
        '<g fill="#fff" text-anchor="middle" font-family="Verdana,Geneva,DejaVu Sans,sans-serif" text-rendering="geometricPrecision" font-size="110">\n'
        f'<text aria-hidden="true" x="{lt}" y="150" fill="#010101" fill-opacity=".3" transform="scale(.1)" textLength="{int(badge_text_width(label) * 10)}">{esc(label)}</text>\n'
        f'<text x="{lt}" y="140" transform="scale(.1)" fill="#fff" textLength="{int(badge_text_width(label) * 10)}">{esc(label)}</text>\n'
        f'<text aria-hidden="true" x="{int(vt)}" y="150" fill="#010101" fill-opacity=".3" transform="scale(.1)" textLength="{int(badge_text_width(value) * 10)}">{esc(value)}</text>\n'
        f'<text x="{int(vt)}" y="140" transform="scale(.1)" fill="#fff" textLength="{int(badge_text_width(value) * 10)}">{esc(value)}</text>\n'
        "</g>\n</svg>\n"
    )


# ---------------------------------------------------------------------------
# README section
# ---------------------------------------------------------------------------


def table_row(label: str, m: Dict[str, float]) -> str:
    return (
        f"| {label} | {int(m.get('matched_functions', 0))} / {int(m.get('functions', 0))} "
        f"| {floor_pct(m.get('matched_code_pct', 0))}% | {floor_pct(m.get('fuzzy_pct', 0))}% "
        f"| {floor_pct(m.get('linked_pct', 0))}% |"
    )


TABLE_HEAD = (
    "| {first} | Functions matched | Matched code | Fuzzy match | Linked code |\n"
    "|---|---:|---:|---:|---:|"
)


def standin_note(side: str, si: Optional[Dict[str, Tuple[int, int]]]) -> List[str]:
    if not si or not si[side][0]:
        return []
    n, b = si[side]
    return [
        "",
        f"Linked code includes {n} function{'s' if n != 1 else ''} ({b:,} bytes) linked as original-code stand-ins "
        "(`config/GYFEA4/standins.txt`): their units count as linked, the functions as not matched.",
    ]


def readme_section(cats: Dict[str, Dict[str, float]], rel: str,
                   si: Optional[Dict[str, Tuple[int, int]]] = None) -> str:
    lines = [START_MARK]
    lines.append(
        f"![matched code]({rel}/badge-code.svg) ![functions]({rel}/badge-functions.svg) "
        f"![linked code]({rel}/badge-linked.svg) ![matched data]({rel}/badge-data.svg) "
        f"![effect modules]({rel}/badge-effect.svg)"
    )
    lines.append("")
    lines.append(f"![Decompilation progress chart]({rel}/progress.svg)")
    lines.append("")
    lines.append("**main.dol**")
    lines.append("")
    lines.append(TABLE_HEAD.format(first="Category"))
    for cid, label in DOL_CATEGORIES:
        if cid in cats:
            lines.append(table_row(label, cats[cid]))
    if "dol" in cats:
        lines.append(table_row("**Total**", cats["dol"]))
    lines.extend(standin_note("dol", si))
    lines.append("")
    lines.append("**Effect modules (REL)**")
    lines.append("")
    lines.append(TABLE_HEAD.format(first="Modules"))
    mod_units = int(cats.get("modules", {}).get("units", 0))
    mod_linked = int(cats.get("modules", {}).get("linked_units", 0))
    if "modules" in cats:
        lines.append(table_row(f"{mod_units} modules configured ({mod_linked} linked)", cats["modules"]))
    lines.extend(standin_note("modules", si))
    lines.append("")
    lines.append(
        "*Matched code* counts bytes of functions that match exactly; *fuzzy* is objdiff's partial-match score; "
        "*linked* is code in units built from C into the rebuilt binary. "
        "Generated locally by `tools/progress_report.py` from the build's objdiff report "
        "(`build/GYFEA4/report.json`) on every `ninja`; the output depends only on that report."
    )
    lines.append(END_MARK)
    return "\n".join(lines) + "\n"


def update_readme(path: Path, section: str) -> bool:
    text = path.read_text(encoding="utf-8")
    nl = "\r\n" if "\r\n" in text else "\n"
    text = text.replace("\r\n", "\n")
    s = text.find(START_MARK)
    e = text.find(END_MARK)
    if s != -1 and e != -1 and e > s:
        new = text[:s] + section.rstrip("\n") + text[e + len(END_MARK):]
    else:
        # Insert after the line that starts the Status paragraph (end of that paragraph).
        idx = text.find("\nStatus:")
        if idx == -1:
            new = text.rstrip("\n") + "\n\n" + section
        else:
            para_end = text.find("\n\n", idx + 1)
            if para_end == -1:
                para_end = len(text)
            new = text[:para_end] + "\n\n" + section.rstrip("\n") + text[para_end:]
    if nl == "\r\n":
        new = new.replace("\n", "\r\n")
    old_raw = path.read_bytes().decode("utf-8")
    if new == old_raw:
        return False
    path.write_bytes(new.encode("utf-8"))
    return True


def write_if_changed(path: Path, content: str) -> bool:
    data = content.encode("utf-8")
    if path.exists() and path.read_bytes() == data:
        return False
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
    return True


def generate(report: Path, out: Path, readme: Optional[Path], standins: Optional[Path] = None) -> None:
    cats, units = load_report(report)
    si = standin_totals(report, standins) if standins is not None and standins.is_file() else None
    dol = cats.get("dol")
    if dol is None:
        raise ValueError("report has no 'dol' category")

    write_if_changed(out / "progress.svg", chart_svg(cats, units))
    cp = dol["matched_code_pct"]
    write_if_changed(out / "badge-code.svg", badge_svg("main.dol code", f"{floor_pct(cp, 1)}%", badge_color(cp)))
    fp = 100.0 * dol["matched_functions"] / dol["functions"] if dol["functions"] else 0.0
    write_if_changed(
        out / "badge-functions.svg",
        badge_svg("main.dol functions", f"{int(dol['matched_functions'])} / {int(dol['functions'])}", badge_color(fp)),
    )
    lp = dol["linked_pct"]
    write_if_changed(out / "badge-linked.svg", badge_svg("main.dol linked", f"{floor_pct(lp, 1)}%", badge_color(lp)))
    dp = dol["matched_data_pct"]
    write_if_changed(out / "badge-data.svg", badge_svg("main.dol data", f"{floor_pct(dp, 1)}%", badge_color(dp)))

    mod = cats.get("modules")
    if mod is not None:
        mf = int(mod["matched_functions"])
        write_if_changed(
            out / "badge-effect.svg",
            badge_svg("effect modules", f"{mf} / {int(mod['functions'])}", badge_color(100.0 * mf / mod["functions"] if mod["functions"] else 0.0)),
        )

    if readme is not None and readme.exists():
        rel = out.as_posix()
        # Make the path relative to the README's directory.
        try:
            rel = out.resolve().relative_to(readme.resolve().parent).as_posix()
        except ValueError:
            pass
        update_readme(readme, readme_section(cats, rel, si))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--report", type=Path, default=Path("build/GYFEA4/report.json"))
    ap.add_argument("--out", type=Path, default=Path("docs/progress"))
    ap.add_argument("--readme", type=Path, default=Path("README.md"))
    ap.add_argument("--no-readme", action="store_true")
    ap.add_argument("--standins", type=Path, help="original-code stand-in list (config/GYFEA4/standins.txt)")
    ap.add_argument(
        "--warn-only",
        action="store_true",
        help="print a warning and exit 0 on any failure (used by the build so it can't break the DOL build)",
    )
    args = ap.parse_args()
    try:
        if not args.report.is_file():
            raise FileNotFoundError(f"report not found: {args.report}")
        generate(args.report, args.out, None if args.no_readme else args.readme, args.standins)
    except Exception as exc:  # noqa: BLE001
        print(f"progress_report: WARNING: {exc}", file=sys.stderr)
        return 0 if args.warn_only else 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
