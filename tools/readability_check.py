#!/usr/bin/env python3
"""Readability gate: source comments describe the game, not the matching process.

Scans the comments of every C/C++ source and header under src/ and include/
and reports "process talk": lane ids, references to the PC port's files, and
matching vocabulary (objdiff, permuter, allocator, register commentary...),
build and layout notes (sections, the literal pool, inline modes, source
order) and stale progress talk ("in progress", "first batch"). How a function
was matched belongs in docs/hard-functions.md, docs/matching-notes.md or
docs/matching-log.md, not in the source.

One comment form is accepted on purpose, for functions with a row in
docs/hard-functions.md:

    /* Matching shape: docs/hard-functions.md, <name>. */

(or the same after `//` in files that use line comments).

The reader-facing docs (DOC_FILES: the handbook docs/game-engine.md, README.md
outside its generated progress section, docs/contributing.md, docs/recon.md,
CREDITS.md) are scanned too, every line, with DOC_PATTERNS: lane ids, dates,
tool findings ("found by tools/x.py", "our C") and the matching tools'
vocabulary. Compiler facts (registers, mnemonics, passes) are not flagged
there: the handbook explains the compiler on purpose. The process-history docs
(matching-log, hard-functions, effect-notes...) are not scanned.

Known exceptions: config/readability_known.txt, one per line,
    path-glob:pattern-id:reason
(path relative to the repository root, '/' separators; '#' starts a comment).

Usage:
    python tools/readability_check.py [--detail] [--skip-effect] [--docs | --no-docs] [paths...]
    python tools/readability_check.py --selftest
Exit status 1 when any HIT remains.
"""

import argparse
import fnmatch
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
KNOWN_FILE = os.path.join(ROOT, "config", "readability_known.txt")
EXTS = (".c", ".h", ".cpp", ".hpp", ".inc", ".cp")

# (id, regex). Case-insensitive unless the pattern sets (?-i) itself.
PATTERNS = [
    # Lane ids and the word "lane".
    ("lane-id", r"(?-i:\bSL\d+[a-z]?\b)"),
    ("lane", r"\blanes?\b"),
    # References to the PC port's files.
    ("port-path", r"\bport/"),
    ("port-file", r"\bport_\w+\.(?:c|h|cpp)\b"),
    ("pc-port", r"\bPC[- ]port\b"),
    # Matching vocabulary.
    ("objdiff", r"\bobjdiff\b"),
    ("fuzzy", r"\bfuzzy\b"),
    ("permuter", r"\bpermut(?:er|ed|ing)\b"),
    ("m2c", r"\bm2c\b"),
    ("ncperm", r"\bncperm\b"),
    ("allocator", r"\b(?:regalloc|register alloc\w*|allocator)\b"),
    ("coalesce", r"\bcoalesc\w*"),
    ("web", r"\bwebs?\b"),
    ("stand-in", r"\bstand-?ins?\b"),
    ("fakematch", r"\bfake-?match\w*"),
    ("to-match", r"\bto match\b"),
    ("matches-target", r"\bmatch(?:es|ed|ing)? the (?:target|original|retail)\b"),
    ("target-binary",
     r"\b(?:the )?target(?:'s)? (?:binary|build|object|asm|assembly|code|pool|"
     r"order|instruction|has|shows|emits|uses|keeps|needs|reads|does|loads|"
     r"stores|computes|tests|compares|wants|schedules)\b"),
    ("codegen", r"\bcode-?gen\w*"),
    ("scheduling", r"\b(?:instruction )?schedul(?:er|ing)\b"),
    ("register", r"(?-i:\b(?:r(?:[0-9]|[12][0-9]|3[01])|f(?:[0-9]|[12][0-9]|3[01]))\b)"),
    ("mwcc", r"\bmwcc\w*"),
    ("compiler", r"\b(?:frontend|front end|CSE|copy propagation|peephole)\b"),
    # Compiler passes. "backend" means the compiler's, not an audio or graphics backend.
    ("backend", r"(?<!audio )(?<!sound )(?<!graphics )\bback-?end\b"),
    ("reassociate", r"\breassociat\w*"),
    ("hoist", r"\bhoist\w*"),
    ("preheader", r"\bpre-?headers?\b"),
    ("loop-invariant", r"\bloop[- ]invariant\w*"),
    ("colouring", r"\bcolou?ring\b|\b(?:graph|register|vreg|node)s? colou?r\w*|"
     r"\bcolou?r(?:s|ed)? (?:the )?(?:graph|registers?|vregs?|nodes?)\b"),
    ("cse", r"\bcommon sub-?expressions?\b"),
    # Instruction names used as commentary (case-sensitive).
    ("mnemonic",
     r"(?-i:\b(?:li|lis|addi|addis|addic|mr|fmr|rlwinm|rlwimi|clrlwi|clrrwi|slwi|srwi|srawi|"
     r"stw|stwu|stwx|sth|sthx|stb|stbx|lwz|lwzx|lhz|lha|lbz|lbzx|lfs|lfd|lfsx|stfs|stfd|lmw|stmw|"
     r"extsb|extsh|cmpw|cmplw|cmpwi|cmplwi|fcmpu|fcmpo|mullw|mulli|mulhw|divw|divwu|subf|subfic|neg|"
     r"cntlzw|blr|bctr|bctrl|mtctr|mflr|mtlr|fmadds|fmsubs|fnmsubs|fmuls|fadds|fsubs|fdivs|frsp|"
     r"fctiwz|fneg|xoris|oris|andi|crxor|srw|slw|sraw|bdnz|extrwi)\b)"),
    ("dump", r"\b(?:compiler )?dumps?\b"),
    # Build and layout notes: sections, the literal pool, inline modes, source order (how a unit was made to match;
    # docs/matching-notes.md section 10 holds them).
    ("section", r"(?<![\w\"])\.(?:rodata|sdata2?|sbss2?)\b"),
    ("pool", r"\b(?:literal|constant|float|string) pools?\b|\bpool (?:order|offsets?|place|slots?|anchor)\b"),
    ("register-order", r"\bregister order\b"),
    ("reverse-order", r"\breversed? (?:address|source|definition) order\b"),
    ("inline-mode", r"(?<![\w-])-inline\b|\binline (?:deferred|auto|off)\b"),
    ("build-notes", r"\bbuild notes?\b"),
    # Progress talk that goes stale.
    ("progress", r"\b(?:unit|file|module|work|matching) (?:is )?(?:still )?in progress\b|\bfirst batch\b|"
     r"\bnot yet matched\b|\bto be matched\b|\bthe workers\b"),
    # Process history: dates, confidence ratings, our tools as findings.
    ("date", r"\b20\d\d-\d\d-\d\d\b"),
    ("confidence", r"\bconfidence:"),
    ("tool-finding", r"\btools/\w+\.py\b|\bour (?:C|code|source|version)\b"),
    # Bare addresses used as names (D797C), not 0x-prefixed numbers or fn_ symbols.
    ("bare-address", r"(?-i:(?<![\w.])(?=[0-9A-F]*[A-F])(?=[0-9A-F]*[0-9])[0-9A-F]{5,8}\b)"),
]
COMPILED = [(pid, re.compile(rx, re.I)) for pid, rx in PATTERNS]

# Reader-facing docs: (path, skip-from marker, skip-to marker).
DOC_FILES = [
    ("docs/game-engine.md", None, None),
    ("README.md", "<!-- progress:start -->", "<!-- progress:end -->"),
    ("docs/contributing.md", None, None),
    ("docs/recon.md", None, None),
    ("CREDITS.md", None, None),
]

# Process talk in prose. "lane" alone is a game word (roads), so only a lane
# with an id or a kind ("lane SL296", "lane NEWARENA", "link lane 7") counts.
DOC_PATTERNS = [
    ("lane-id", r"(?-i:\bSL\d+[a-z]?\b)"),
    ("lane", r"(?-i:\b[Ll]anes? [A-Z0-9][A-Za-z0-9-]*\b)|"
     r"\b(?:link|linking|matching|short|polishing|naming) lanes?\b"),
    ("date", r"\b20\d\d-\d\d-\d\d\b"),
    ("confidence", r"\bconfidence:"),
    ("tool-finding",
     r"\b(?:found|flagged|caught|reported|shown|triage) (?:by|of) (?:the )?`?tools/\w+\.py|"
     r"\bour (?:C|code|source|version|build)\b"),
    ("objdiff", r"\bobjdiff\b"),
    ("fuzzy", r"\bfuzzy\b"),
    ("permuter", r"\bpermut(?:er|ed|ing)\b"),
    ("ncperm", r"\bncperm\b"),
    ("m2c", r"\bm2c\b"),
    ("stand-in", r"\bstand-?ins?\b"),
    ("fakematch", r"\bfake-?match\w*"),
]
DOC_COMPILED = [(pid, re.compile(rx, re.I)) for pid, rx in DOC_PATTERNS]

ACCEPTED_LINE = re.compile(
    r"^\s*Matching shape:\s+"
    r"docs/hard-functions\.md,\s+[A-Za-z_][A-Za-z0-9_]*\.\s*$")


def extract_comments(text):
    """Yield (line_number, comment_text_line) for every line of every comment."""
    i, n, line = 0, len(text), 1
    while i < n:
        c = text[i]
        if c == "\n":
            line += 1
            i += 1
        elif c in "\"'":
            q = c
            i += 1
            while i < n and text[i] != q:
                if text[i] == "\\":
                    i += 1
                elif text[i] == "\n":
                    line += 1
                    break
                i += 1
            i += 1
        elif text.startswith("//", i):
            j = text.find("\n", i)
            if j < 0:
                j = n
            yield line, text[i + 2:j]
            i = j
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            if j < 0:
                j = n
            body = text[i + 2:j]
            # The accepted one-line form counts as a whole comment.
            if ACCEPTED_LINE.match(body.replace("\n", " ")):
                line += body.count("\n")
                i = j + 2
                continue
            for k, part in enumerate(body.split("\n")):
                yield line + k, part
            line += body.count("\n")
            i = j + 2
        else:
            i += 1


def scan_text(text):
    """Return a list of (line, pattern_id, comment line) hits."""
    hits = []
    for ln, part in extract_comments(text):
        stripped = part.strip().lstrip("*").strip()
        if not stripped or ACCEPTED_LINE.match(stripped):
            continue
        for pid, rx in COMPILED:
            if rx.search(part):
                hits.append((ln, pid, stripped))
    return hits


def scan_doc(text, skip_from=None, skip_to=None):
    """Return (line, pattern_id, line text) hits for a Markdown doc.

    Lines from skip_from to skip_to (markers included) are not scanned.
    """
    hits = []
    skipping = False
    for ln, line in enumerate(text.split("\n"), 1):
        if skip_from and skip_from in line:
            skipping = True
        if skipping:
            if skip_to and skip_to in line:
                skipping = False
            continue
        for pid, rx in DOC_COMPILED:
            if rx.search(line):
                hits.append((ln, pid, line.strip()))
    return hits


def load_known(path):
    known = []
    if not os.path.exists(path):
        return known
    with open(path, encoding="utf-8") as f:
        for raw in f:
            s = raw.split("#", 1)[0].strip()
            if not s:
                continue
            parts = s.split(":", 2)
            if len(parts) < 3:
                print(f"readability_known.txt: bad line: {raw.rstrip()}", file=sys.stderr)
                continue
            known.append((parts[0].strip(), parts[1].strip()))
    return known


def is_known(known, rel, pid):
    return any(fnmatch.fnmatch(rel, g) and (p == pid or p == "*") for g, p in known)


def iter_files(paths, skip_effect):
    for p in paths:
        full = os.path.join(ROOT, p)
        if os.path.isfile(full):
            yield full
            continue
        for dirpath, dirnames, filenames in os.walk(full):
            dirnames.sort()
            rel_dir = os.path.relpath(dirpath, ROOT).replace("\\", "/")
            if skip_effect and (rel_dir == "src/effect" or rel_dir.startswith("src/effect/")):
                dirnames[:] = []
                continue
            for fn in sorted(filenames):
                if fn.endswith(EXTS):
                    yield os.path.join(dirpath, fn)


def selftest():
    cases = [
        ("/* SL123: moved the load */", {"lane-id"}),
        ("// lane X3 found this", {"lane"}),
        ("/* see port/src/port_gx.c */", {"port-path", "port-file"}),
        ("/* the PC port reads this */", {"pc-port"}),
        ("/* objdiff 99%, fuzzy */", {"objdiff", "fuzzy"}),
        ("/* keeps r31 live for the allocator */", {"register", "allocator"}),
        ("/* the target has the extsb here */", {"target-binary", "mnemonic"}),
        ("/* the constant written first keeps the backend from */", {"backend"}),
        ("/* reassociating the sum and hoisting d + n out of the loop */", {"reassociate", "hoist"}),
        ("/* the 1 stored below lands in the loop preheader */", {"preheader"}),
        ("/* a loop-invariant load */", {"loop-invariant"}),
        ("/* a compiler temp (register colouring) */", {"colouring"}),
        ("/* common subexpression of both arms */", {"cse"}),
        ("/* loaded with a plain lbz, so u8; a bare blr */", {"mnemonic"}),
        ("/* the audio backend replaces this call */", set()),
        ("/* the ring colour fades; coloured light */", set()),
        ("/* fabs through an inline wrapper */", set()),
        ("/* written so to match */", {"to-match"}),
        ("/* the unit's attack target */", set()),
        ("/* 0x10 */", set()),
        ("/* Matching shape: docs/hard-functions.md, map_draw_base_list. */", set()),
        ("/* Matching shape: docs/hard-functions.md,\n   map_draw_base_list. */", set()),
        ("// Matching shape: docs/hard-functions.md, map_draw_base_list.", set()),
        ("/* Written this way to match the original build; see docs/hard-functions.md, map_draw_base_list. */",
         {"to-match", "matches-target"}),
        ('const char* s = "/* SL1 */"; /* fine */', set()),
        ("/* line one\n * stand-in body\n */", {"stand-in"}),
        ("x = 1; /* r = radius, f = frame */", set()),
        ("/* added 2026-11-05. Confidence: medium */", {"date", "confidence"}),
        ("/* found by tools/behav_check.py: our C had them swapped */", {"tool-finding"}),
        ("/* D797C copies them; 0x800D797C and fn_800D797C are fine */", {"bare-address"}),
        ("/* their literals enter the .rodata pool before the strings */", {"section"}),
        ("// .sbss", {"section"}),
        ("/* the float pool follows; the pool anchor 0x8017A6C0 */", {"pool"}),
        ("/* the register order the original has */", {"register-order"}),
        ("/* written in reverse address order; reverse source order */", {"reverse-order"}),
        ("/* -inline deferred emits them; built with inline off */", {"inline-mode"}),
        ("/* Build notes (docs/matching-notes.md): */", {"build-notes"}),
        ("/* this unit is in progress (first batch: 0x800C204C) */", {"progress"}),
        ("/* split by the workers who match their users */", {"progress"}),
        ("/* a command is in progress; the stream read in progress */", set()),
        ("/* The functions are defined in descending address order (docs/matching-notes.md). */", set()),
        ("/* static inline helpers, expanded in place; the read-only data at 0x80159118 */", set()),
    ]
    doc_cases = [
        ("No map battle selects arena 19 (lane SL296).", {"lane-id", "lane"}),
        ("**Every place** (lane NEWARENA): all of battle.c.", {"lane"}),
        ("Effect quirks found by link lane 7.", {"lane"}),
        ("both sides of lanes about 40 units wide; each lane", set()),
        ("No lane ids, tools or register talk in comments.", set()),
        ("The HUD draw keeps logic state too (2026-11-02).", {"date"}),
        ("(found by `tools/behav_check.py`; our C had them swapped)", {"tool-finding"}),
        ("predictor `tools/rng_predict.py` decodes them", set()),
        ("objdiff fuzzy 99.5 after a permuter run", {"objdiff", "fuzzy", "permuter"}),
        ("listed as a stand-in and a fakematch", {"stand-in", "fakematch"}),
        ("`divw` does not trap; r3 holds the result", set()),
        ("COMING IN WINTER 2003", set()),
    ]
    ok = 0
    for src, want in doc_cases:
        got = {pid for _, pid, _ in scan_doc(src)}
        if got == want:
            ok += 1
        else:
            print(f"FAIL doc: {src!r}: want {sorted(want)}, got {sorted(got)}")
    # The README's generated progress section is skipped.
    skipped = scan_doc("a\n<!-- progress:start -->\nobjdiff 2026-11-02\n<!-- progress:end -->\nSL5\n",
                       "<!-- progress:start -->", "<!-- progress:end -->")
    if [(ln, pid) for ln, pid, _ in skipped] == [(5, "lane-id")]:
        ok += 1
    else:
        print(f"FAIL doc: progress section skip {skipped}")
    for src, want in cases:
        got = {pid for _, pid, _ in scan_text(src)}
        if got == want:
            ok += 1
        else:
            print(f"FAIL: {src!r}: want {sorted(want)}, got {sorted(got)}")
    # Line numbers survive multi-line comments.
    lines = [ln for ln, _, _ in scan_text("int a;\n/* one\n two\n SL5 */\n")]
    if lines == [4]:
        ok += 1
    else:
        print(f"FAIL: line numbers {lines}, want [4]")
    total = len(cases) + 1 + len(doc_cases) + 1
    print(f"selftest {ok}/{total}")
    return 0 if ok == total else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("paths", nargs="*", help="source paths (default: src include, plus the docs)")
    ap.add_argument("--detail", action="store_true", help="list file:line, pattern and text")
    ap.add_argument("--skip-effect", action="store_true", help="skip src/effect/")
    ap.add_argument("--docs", action="store_true", help="scan only the reader-facing docs")
    ap.add_argument("--no-docs", action="store_true", help="do not scan the reader-facing docs")
    ap.add_argument("--selftest", action="store_true")
    args = ap.parse_args()
    if args.selftest:
        return selftest()

    known = load_known(KNOWN_FILE)
    total = known_n = 0
    src_paths = args.paths or ([] if args.docs else ["src", "include"])
    scan_docs = args.docs or (not args.paths and not args.no_docs)
    if scan_docs:
        for rel, skip_from, skip_to in DOC_FILES:
            full = os.path.join(ROOT, rel)
            if not os.path.exists(full):
                continue
            with open(full, encoding="utf-8", errors="replace") as f:
                text = f.read()
            hits = []
            for ln, pid, s in scan_doc(text, skip_from, skip_to):
                if is_known(known, rel, pid):
                    known_n += 1
                else:
                    hits.append((ln, pid, s))
            if hits:
                print(f"{rel}: {len(hits)} HIT")
                if args.detail:
                    for ln, pid, s in hits:
                        print(f"  {rel}:{ln}: [{pid}] {s[:120]}")
            total += len(hits)
    for full in iter_files(src_paths, args.skip_effect):
        rel = os.path.relpath(full, ROOT).replace("\\", "/")
        with open(full, encoding="utf-8", errors="replace") as f:
            text = f.read()
        hits = []
        for ln, pid, s in scan_text(text):
            if is_known(known, rel, pid):
                known_n += 1
            else:
                hits.append((ln, pid, s))
        if hits:
            print(f"{rel}: {len(hits)} HIT")
            if args.detail:
                for ln, pid, s in hits:
                    print(f"  {rel}:{ln}: [{pid}] {s[:120]}")
        total += len(hits)
    print(f"TOTAL {total} HIT, {known_n} KNOWN")
    return 1 if total else 0


if __name__ == "__main__":
    sys.exit(main())
