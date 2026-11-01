#!/usr/bin/env python3
"""Cross-translation-unit function declaration checker (PC port rules 1 and 2).

CodeWarrior never checks a prototype against the definition in another file, and a pointer
parameter or return declared as an integer compiles to the same PowerPC code. On a 64-bit host
that truncates the pointer. This tool compiles every C unit with clang (`-ast-dump=json`), collects
the type of every function declaration and definition by name, and compares them across units.

Classes (per mismatch, against the definition when there is one):
  a  pointer against integer/float/void in a parameter or return        (must fix)
  b  integer width (or sub-word sign) or float/double in a param/return (fix unless matching needs it)
  c  parameter count (both sides prototyped)                            (fix)
  d  harmless: int/long, s32/u32, enum/int, void against an ignored return, pointee type differs
  i  implicit declaration (call to a function with no prototype in scope)

Usage (repo root; the includes and prelude are given on the command line so the decomp side never
needs to know about the port tree; <port> is a checkout of the PC port repository):
  python tools/decl_check.py --prelude <port>/include/port_prelude.h --include <port>/include \
      --include <aurora>/include [--files game|hsd|all|everything] [--cpp] [--show d]

Without --prelude/--include it only sees src/ and include/ (may fail to parse some units).
Needs clang (CLANG env var or the Visual Studio LLVM copy) and, on Windows, a Visual Studio
install for the CRT headers (the environment is captured from vcvarsall.bat).
"""
import argparse
import collections
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
CLANG_DEFAULT = r"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\Llvm\x64\bin\clang.exe"
VCVARS = [
    r"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat",
    r"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat",
    r"C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat",
]

sys.setrecursionlimit(20000)


def msvc_env():
    env = dict(os.environ)
    if os.name != "nt":
        return env
    bat = os.environ.get("VCVARSALL") or next((c for c in VCVARS if Path(c).exists()), None)
    if not bat:
        return env
    out = subprocess.run(f'cmd /c ""{bat}" x64 >nul && set"', capture_output=True, text=True,
                         shell=True, env=env).stdout
    for line in out.splitlines():
        if "=" in line:
            k, v = line.split("=", 1)
            env[k] = v
    return env


# ---------------------------------------------------------------------------------------------
# Type classification
# ---------------------------------------------------------------------------------------------
BUILTIN = {
    "void": ("void", 0, None),
    "_Bool": ("int", 1, False), "bool": ("int", 1, False),
    "char": ("int", 1, None), "signed char": ("int", 1, True), "unsigned char": ("int", 1, False),
    "short": ("int", 2, True), "unsigned short": ("int", 2, False),
    "int": ("int", 4, True), "unsigned int": ("int", 4, False),
    "long": ("int", 4, True), "unsigned long": ("int", 4, False),   # Windows LLP64 and CodeWarrior
    "long long": ("int", 8, True), "unsigned long long": ("int", 8, False),
    "__int64": ("int", 8, True), "unsigned __int64": ("int", 8, False),
    "float": ("float", 4, None), "double": ("float", 8, None), "long double": ("float", 8, None),
}
QUALS = re.compile(r"\b(const|volatile|restrict|__restrict|__unaligned|register)\b")


def clean(t):
    t = re.sub(r"\((?:unnamed|anonymous) [^)]*\)", "ANON", t)
    t = QUALS.sub("", t)
    return re.sub(r"\s+", " ", t).strip()


def classify(t, typedefs, depth=0):
    """-> (kind, size, signed) with kind in void/int/float/ptr/struct/enum/unknown."""
    t = clean(t)
    if not t:
        return ("unknown", 0, None)
    if t.endswith("*") or "[" in t or "(*" in t or t.endswith("&"):
        return ("ptr", 0, None)
    if t.startswith("enum"):
        return ("int", 4, None)
    if t.startswith("struct") or t.startswith("union"):
        return ("struct", 0, None)
    if t in BUILTIN:
        return BUILTIN[t]
    if t in typedefs and depth < 20:
        return classify(typedefs[t], typedefs, depth + 1)
    # builtin with extra words, e.g. "long int", "unsigned"
    words = t.split()
    if "unsigned" in words and len(words) == 1:
        return BUILTIN["unsigned int"]
    t2 = re.sub(r"\b(int)\b", "", t).strip() if t != "int" else t
    if t2 in BUILTIN:
        return BUILTIN[t2]
    return ("unknown", 0, None)


def split_function_type(qt):
    """'ret (params)' -> (ret text, variadic, noproto). Params come from ParmVarDecl nodes."""
    qt = qt.strip()
    # strip trailing attributes like ' __attribute__((x))'
    depth = 0
    end = qt.rfind(")")
    if end < 0:
        return qt, False, True
    i = end
    while i >= 0:
        if qt[i] == ")":
            depth += 1
        elif qt[i] == "(":
            depth -= 1
            if depth == 0:
                break
        i -= 1
    ret = qt[:i].strip()
    inside = qt[i + 1:end].strip()
    return ret, inside.endswith("..."), inside == ""


def sig_text(sig):
    def one(c):
        k, s, sg = c
        if k == "int":
            return ("s" if sg else "u" if sg is False else "i") + str(s * 8)
        if k == "float":
            return "f32" if s == 4 else "f64"
        return k
    if sig is None:
        return "?"
    ret, params, variadic, noproto = sig
    ps = "()" if noproto else "(" + ", ".join(one(p) for p in params) + (", ..." if variadic else "") + ")"
    return one(ret) + " " + ps


# ---------------------------------------------------------------------------------------------
# Per-translation-unit extraction
# ---------------------------------------------------------------------------------------------
def walk_state(node, st, top=None):
    """Replay file/line tracking over `node` in dump order (clang omits repeated file/line)."""
    for key in ("loc", "range"):
        v = node.get(key)
        if not v:
            continue
        locs = [v] if key == "loc" else [v.get("begin") or {}, v.get("end") or {}]
        for loc in locs:
            for sub in ((loc.get("spellingLoc"), loc.get("expansionLoc")) if ("spellingLoc" in loc or "expansionLoc" in loc) else (loc,)):
                if not sub:
                    continue
                if "file" in sub:
                    st["file"] = sub["file"]
                if "line" in sub:
                    st["line"] = sub["line"]
        if key == "loc" and top is not None:
            top["file"], top["line"] = st["file"], st["line"]
    for ch in node.get("inner", ()):
        if isinstance(ch, dict):
            walk_state(ch, st)


def extract(args):
    path, flags, clang, env, is_cpp = args
    cmd = [clang] + flags + (["-x", "c++", "-std=c++17"] if is_cpp else ["-x", "c", "-std=gnu11"]) + [
        "-fsyntax-only", "-Wimplicit-function-declaration", "-Xclang", "-ast-dump=json", str(path)]
    r = subprocess.run(cmd, capture_output=True, env=env, cwd=REPO)
    implicit = []
    for line in r.stderr.decode("utf-8", "replace").splitlines():
        m = re.search(r"(\S+):(\d+):\d+: (?:warning|error): (?:call to undeclared function|implicit declaration of function) '(\w+)'", line)
        if m:
            implicit.append((m[3], m[1], int(m[2])))
    try:
        root = json.loads(r.stdout)
    except Exception as e:  # noqa: BLE001
        return path, None, [], r.stderr.decode("utf-8", "replace")[:400]
    st = {"file": None, "line": 0}
    typedefs = {}
    funcs = []

    def handle(node, in_c_linkage, top):
        k = node.get("kind")
        if k == "TypedefDecl":
            typedefs[node.get("name")] = node.get("type", {}).get("qualType", "")
        elif k == "FunctionDecl" and in_c_linkage:
            if node.get("isImplicit") or node.get("storageClass") == "static" or not node.get("name"):
                return
            qt = node.get("type", {}).get("qualType", "")
            ret, variadic, noproto = split_function_type(qt)
            params = []
            for ch in node.get("inner", ()):
                if ch.get("kind") == "ParmVarDecl":
                    params.append(ch.get("type", {}).get("qualType", ""))
            has_body = any(ch.get("kind") == "CompoundStmt" for ch in node.get("inner", ()))
            funcs.append({"name": node["name"], "ret": ret, "params": params, "variadic": variadic,
                          "noproto": noproto and not params and not is_cpp, "body": has_body,
                          "file": top["file"], "line": top["line"]})

    for node in root.get("inner", ()):
        top = {"file": st["file"], "line": st["line"]}
        walk_state(node, st, top)
        k = node.get("kind")
        if k == "LinkageSpecDecl":
            if node.get("language") == "C":
                for ch in node.get("inner", ()):
                    t2 = {"file": top["file"], "line": top["line"]}
                    # nested decl locations: replay is already done; resolve from the child's own loc
                    loc = ch.get("loc") or {}
                    sub = loc.get("expansionLoc") or loc.get("spellingLoc") or loc
                    t2["file"] = sub.get("file", t2["file"])
                    t2["line"] = sub.get("line", t2["line"])
                    handle(ch, True, t2)
        else:
            handle(node, not is_cpp, top)
    # classify now (typedef map is complete per TU)
    out = []
    for f in funcs:
        f["sig"] = (classify(f["ret"], typedefs), tuple(classify(p, typedefs) for p in f["params"]),
                    f["variadic"], f["noproto"])
        f["rawsig"] = f["ret"] + " (" + ", ".join(f["params"]) + (", ..." if f["variadic"] else "") + ")"
        out.append(f)
    return path, out, implicit, ""


# ---------------------------------------------------------------------------------------------
# Comparison
# ---------------------------------------------------------------------------------------------
def compare_one(truth, other, is_ret=False):
    """Return class letter for a single type pair, or None when identical."""
    if truth == other:
        return None
    tk, ts, tsg = truth
    ok, os_, osg = other
    if tk == "unknown" or ok == "unknown":
        return "d"
    if "ptr" in (tk, ok):
        if tk == ok:
            return "d"       # pointee differs
        return "a"
    if tk == ok == "int":
        if ts != os_:
            return "b"
        if ts < 4 and tsg is not None and osg is not None and tsg != osg:
            return "b"
        return "d"
    if tk == ok == "float":
        return "b" if ts != os_ else None
    if "float" in (tk, ok):
        return "b"
    if "void" in (tk, ok):
        return "d" if is_ret else "b"
    if tk == "struct" or ok == "struct":
        return "b"
    return "d"


def compare_sig(truth, other):
    """-> (class, detail) or None. class: the worst of a > c > b > d."""
    t_ret, t_par, t_var, t_nop = truth
    o_ret, o_par, o_var, o_nop = other
    issues = []
    c = compare_one(t_ret, o_ret, True)
    if c:
        # void against a value is harmless only when the value is not a pointer
        issues.append((c, "return"))
    if not t_nop and not o_nop:
        if len(t_par) != len(o_par):
            issues.append(("c", f"params {len(t_par)} vs {len(o_par)}"))
        else:
            for i, (tp, op) in enumerate(zip(t_par, o_par)):
                c = compare_one(tp, op)
                if c:
                    issues.append((c, f"param {i + 1}"))
    elif t_nop != o_nop:
        issues.append(("d", "unprototyped on one side"))
    if not issues:
        return None
    order = "acbd"
    worst = min(issues, key=lambda x: order.index(x[0]))[0]
    return worst, ", ".join(f"{c}:{d}" for c, d in issues)


def rel(p):
    if not p:
        return "?"
    try:
        return str(Path(p).resolve().relative_to(REPO)).replace("\\", "/")
    except Exception:  # noqa: BLE001
        return str(p).replace("\\", "/")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--files", choices=["game", "hsd", "all", "everything"], default="all",
                    help="game=src/game, hsd=baselib, all=both, everything=every .c under src (incl. SDK/MSL)")
    ap.add_argument("--cpp", action="store_true", help="also parse src/sound/*.cpp (extern \"C\" declarations)")
    ap.add_argument("--prelude", action="append", default=[], help="header to force-include (-include)")
    ap.add_argument("--include", action="append", default=[], help="extra -I directory (searched before src/ and include/)")
    ap.add_argument("--define", action="append", default=[])
    ap.add_argument("--show", default="abc", help="classes to list in detail (default abc; add d for harmless ones)")
    ap.add_argument("--only", action="append", default=[], help="substring filter: show only functions whose name or any file matches")
    ap.add_argument("--noproto", action="store_true", help="list declarations without a prototype in decomp C sources")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    ap.add_argument("--json", help="write all mismatches to this JSON file")
    ap.add_argument("--all-sides", action="store_true",
                    help="also report pairs where neither side is in the decomp tree (src/ or include/)")
    args = ap.parse_args()

    clang = os.environ.get("CLANG", CLANG_DEFAULT)
    flags = ["--target=x86_64-pc-windows-msvc", "-fms-extensions", "-fms-compatibility", "-ferror-limit=0",
             "-fno-color-diagnostics", "-fno-caret-diagnostics", "-fdiagnostics-absolute-paths", "-Wno-everything",
             "-DTARGET_PC=1", "-DVERSION_GYFEA4", "-DBUILD_VERSION=0", "-DNDEBUG=1", "-D_CRT_SECURE_NO_WARNINGS"]
    for p in args.prelude:
        flags += ["-include", str(Path(p).resolve())]
    for i in args.include:
        flags += ["-I", str(Path(i).resolve())]
    flags += ["-I", str(REPO / "src"), "-I", str(REPO / "include")]
    flags += [f"-D{d}" for d in args.define]

    game = sorted((REPO / "src/game").glob("*.c"))
    hsd = sorted((REPO / "src/sysdolphin/baselib").glob("*.c"))
    if args.files == "everything":
        files = sorted(REPO.glob("src/**/*.c"))
    else:
        files = {"game": game, "hsd": hsd, "all": game + hsd}[args.files]
    jobs = [(f, flags, clang, None, False) for f in files]
    if args.cpp:
        jobs += [(f, flags, clang, None, True) for f in sorted((REPO / "src/sound").glob("*.cpp"))]
    env = msvc_env()
    jobs = [(a, b, c, env, e) for (a, b, c, _, e) in jobs]

    decls = collections.defaultdict(dict)   # name -> {(file, line): record}
    implicit = collections.defaultdict(set)
    failed = []
    with ProcessPoolExecutor(max_workers=args.jobs) as ex:
        for path, funcs, impl, err in ex.map(extract, jobs):
            if funcs is None:
                failed.append((path, err))
                continue
            for f in funcs:
                key = (rel(f["file"]), f["line"], f["rawsig"])
                f["file"] = key[0]
                old = decls[f["name"]].get(key)
                if old is None or (f["body"] and not old["body"]):
                    decls[f["name"]][key] = f
            for name, fl, ln in impl:
                implicit[name].add((rel(fl), ln))

    in_tree = lambda p: p.startswith("src/") or p.startswith("include/")  # noqa: E731
    results = []   # (cls, name, truth_rec or None, other_recs)
    for name, recs in sorted(decls.items()):
        recs = list(recs.values())
        if args.only and not any(o in name or any(o in r["file"] for r in recs) for o in args.only):
            continue
        defs = [r for r in recs if r["body"]]
        # signature groups
        groups = collections.defaultdict(list)
        for r in recs:
            groups[r["sig"]].append(r)
        if len(groups) < 2:
            continue
        if defs:
            truth = defs[0]
            for d in defs[1:]:
                if d["sig"] != truth["sig"] and compare_sig(truth["sig"], d["sig"]):
                    pass
            others = [(sig, rs) for sig, rs in groups.items() if sig != truth["sig"]]
            for sig, rs in others:
                res = compare_sig(truth["sig"], sig)
                if not res:
                    continue
                if not args.all_sides and not (in_tree(truth["file"]) or any(in_tree(r["file"]) for r in rs)):
                    continue
                results.append((res[0], res[1], name, truth, sig, rs, True))
        else:
            # no definition anywhere in the scanned units: decl against decl; baseline = a header decl
            base_sig = max(groups.items(), key=lambda kv: (any(in_tree(r["file"]) and r["file"].endswith(".h") for r in kv[1]), len(kv[1])))[0]
            truth = groups[base_sig][0]
            for sig, rs in groups.items():
                if sig == base_sig:
                    continue
                res = compare_sig(base_sig, sig)
                if not res:
                    continue
                if not args.all_sides and not (in_tree(truth["file"]) or any(in_tree(r["file"]) for r in rs)):
                    continue
                results.append((res[0], res[1], name, truth, sig, rs, False))

    # Declarations without a prototype in decomp C sources (`int f();`): rule 1 wants `(void)` or real parameters.
    noproto = collections.defaultdict(list)
    for name, recs in decls.items():
        for r in recs.values():
            if r["noproto"] and in_tree(r["file"]) and not r["file"].endswith(".cpp"):
                noproto[name].append(f"{r['file']}:{r['line']}")
    counts = collections.Counter(r[0] for r in results)
    print(f"units scanned: {len(files) + (len(jobs) - len(files))}  functions: {len(decls)}  failed to parse: {len(failed)}")
    for p, e in failed:
        print(f"  PARSE FAIL {rel(p)}: {e.strip().splitlines()[0] if e.strip() else ''}")
    for cls, label in (("a", "pointer vs non-pointer"), ("b", "int width/sign, float vs double, struct"),
                       ("c", "parameter count"), ("d", "harmless")):
        print(f"class {cls} ({label}): {counts.get(cls, 0)}")
    print(f"class i (implicit declaration): {len(implicit)} functions")
    print(f"unprototyped declarations (int f();) in decomp C sources: {len(noproto)} functions")

    order = "abcd"
    for cls in order:
        if cls not in args.show:
            continue
        sel = [r for r in results if r[0] == cls]
        if not sel:
            continue
        print(f"\n===== class {cls} =====")
        for _, detail, name, truth, sig, rs, has_def in sel:
            kind = "definition" if has_def else "reference decl"
            print(f"{name}: {detail}")
            print(f"    {kind}: {sig_text(truth['sig'])}   [{truth['file']}:{truth['line']}]  {truth['rawsig']}")
            shown = ", ".join(f"{r['file']}:{r['line']}" for r in rs[:4]) + (f" (+{len(rs) - 4})" if len(rs) > 4 else "")
            print(f"    declared:   {sig_text(sig)}   [{shown}]  {rs[0]['rawsig']}")
    if args.noproto and noproto:
        print("\n===== unprototyped declarations =====")
        for name, locs in sorted(noproto.items()):
            print(f"{name}: " + ", ".join(sorted(set(locs))[:4]))
    if implicit:
        print("\n===== class i =====")
        for name, locs in sorted(implicit.items()):
            ls = sorted(locs)
            print(f"{name}: " + ", ".join(f"{f}:{l}" for f, l in ls[:4]) + (f" (+{len(ls) - 4})" if len(ls) > 4 else ""))

    if args.json:
        Path(args.json).write_text(json.dumps([
            {"class": c, "detail": d, "name": n, "truth": f"{t['file']}:{t['line']}", "truth_sig": t["rawsig"],
             "decl_sig": rs[0]["rawsig"], "decl_at": [f"{r['file']}:{r['line']}" for r in rs], "has_def": hd}
            for c, d, n, t, s, rs, hd in results], indent=1))
    return 1 if (counts.get("a") or counts.get("b") or counts.get("c") or implicit) else 0


if __name__ == "__main__":
    sys.exit(main())
