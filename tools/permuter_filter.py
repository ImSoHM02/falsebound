#!/usr/bin/env python3
"""Filter decomp-permuter outputs: keep only the ones a human could turn into natural C.

The permuter lowers a score by any means, and most of its winning mutations are
junk (``volatile int new_var``, empty ``if (k) {}``, ``(unsigned long) 1`` casts,
``sc->alpha[new_var = i]``, a constant copied into a variable that then indexes an
array, ...).  This tool reads a permuter run directory, rebuilds the permuter's
printed "before" function from each output's ``diff.txt``, compares it with the
output's ``source.c`` at token level and classifies every output.

Usage (plain Python 3, standard library only)::

    python tools/permuter_filter.py <run dir>... [--all] [--limit N]
    python tools/permuter_filter.py --selftest

A run dir holds ``settings.toml`` (``func_name``), ``log`` (``base score = N``) and
``output-<score>-<n>/{source.c,diff.txt}``.  Run dirs are only read.

For each dir the tool prints the base score, the best score, the number of outputs,
how many are CLEAN and how many are CLEAN and better than the base, then the short
unified diff of every distinct CLEAN output that lowers the score.  ``--all`` also
lists every output with the rules that rejected it.

Rejection rules (an output is CLEAN when none applies; the counts are always
output against the printed base, so constructs the original already had are fine):

  VOLATILE    adds ``volatile``
  EMPTY       adds an empty block, an empty ``if``/``for``/``while`` body or a lone ``;``
  SELFASSIGN  adds ``x = x;``
  CAST        adds a cast to an integer type
  NEWIDX      a new local appears inside an array index
  IDXASSIGN   an assignment appears inside an array index (``a[t = i]``)
  UNINIT      a local (new, or one whose initialiser went) is read before any write
  OUTSIDE     the diff edits a line outside the function (a prototype or struct)
  GOTO        adds ``goto``
  NEWCALL     calls a function that the base body does not call (a helper such as
              ``inline_fn`` that the permuter invented)
  COMMA       adds a comma expression
  MASK        adds ``& 0xFF`` / ``0xFFFF`` / ``0xFFFFFFFF`` (a no-op mask: a width or
              signedness hint, e.g. an unsigned conversion; rejected, but read the detail)
  SEMANTIC    the multiset of literal values or of operators changed (a constant or
              an operator was edited, added or dropped; moves and swapped
              comparisons do not count)
  ODDLIT      a literal changed type (``0.0f`` -> ``0.0``)

CLEAN is not "correct": a survivor is a hint to try by hand (the usual gates
apply), and the tool cannot see a variable replaced by another one.
"""
import argparse
import collections
import difflib
import os
import re
import sys

# ---------------------------------------------------------------------------
# tokenizer

TOKEN_RE = re.compile(r'''
  (?P<float>(?:\d+\.\d*|\.\d+)(?:[eE][+-]?\d+)?[fFlL]?|\d+[eE][+-]?\d+[fFlL]?)
 |(?P<int>0[xX][0-9a-fA-F]+[uUlL]*|\d+[uUlL]*)
 |(?P<id>[A-Za-z_]\w*)
 |(?P<str>"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')
 |(?P<op><<=|>>=|\.\.\.|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|[-+*/%&|^~!<>=?:.,;(){}\[\]])
''', re.X)

INT_TYPES = {
    'u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64', 'int', 'short', 'char',
    'long', 'unsigned', 'signed', 'uintptr_t', 'size_t', 'bool', 'BOOL',
}
FLOAT_TYPES = {'f32', 'f64', 'float', 'double'}
QUALS = {'const', 'volatile', 'register', 'static', 'extern'}
TYPE_WORDS = INT_TYPES | FLOAT_TYPES | QUALS | {'void', 'struct', 'union', 'enum'}
STMT_KW = {'if', 'else', 'for', 'while', 'do', 'switch', 'case', 'default', 'return',
           'break', 'continue', 'goto', 'sizeof'}
HEADER_KW = {'if', 'for', 'while', 'switch', 'return', 'sizeof'}
OPS_COUNTED = {'+', '-', '*', '/', '%', '<<', '>>', '&', '|', '^', '~', '!', '<', '>',
               '<=', '>=', '==', '!=', '&&', '||', '++', '--', '?'}


class Tok(collections.namedtuple('Tok', 'kind text')):
    __slots__ = ()


def tokenize(text):
    out = []
    for m in TOKEN_RE.finditer(text):
        out.append(Tok(m.lastgroup, m.group()))
    return out


def lit_value(tok):
    s = tok.text
    if tok.kind == 'float':
        return float(s.rstrip('fFlL'))
    t = s.rstrip('uUlL')
    try:
        return int(t, 0)
    except ValueError:
        return int(t, 8)


def lit_kind(tok):
    if tok.kind == 'int':
        return 'int'
    return 'float' if tok.text[-1] in 'fF' else 'double'


# ---------------------------------------------------------------------------
# function extraction

def extract_function(text, name):
    """Source text of the definition of `name` (signature to closing brace)."""
    for m in re.finditer(r'(?<![\w])' + re.escape(name) + r'\s*\(', text):
        i = m.end()
        depth = 1
        while i < len(text) and depth:
            depth += {'(': 1, ')': -1}.get(text[i], 0)
            i += 1
        j = i
        while j < len(text) and text[j].isspace():
            j += 1
        if j < len(text) and text[j] == '{':
            k = j
            depth = 0
            while k < len(text):
                if text[k] == '{':
                    depth += 1
                elif text[k] == '}':
                    depth -= 1
                    if depth == 0:
                        start = text.rfind('\n', 0, m.start()) + 1
                        # include a return type on the previous line if the name starts a line
                        return text[start:k + 1]
                k += 1
    return text


def rebuild_base(source_lines, diff_text):
    """Reverse-apply diff.txt (printed base -> output) onto the output's lines.

    Returns (printed base lines, outside) where `outside` lists the hunks (before, after)
    that are not in source.c at all: those change something outside the function."""
    hunks = []
    cur = None
    for line in diff_text.splitlines():
        if line.startswith('@@'):
            cur = ([], [])
            hunks.append(cur)
        elif cur is None or line.startswith('\\'):
            continue
        elif line.startswith('+'):
            cur[1].append(line[1:])
        elif line.startswith('-'):
            cur[0].append(line[1:])
        elif line.startswith(' ') or line == '':
            cur[0].append(line[1:])
            cur[1].append(line[1:])
    lines = list(source_lines)
    cursor = 0
    outside = []
    for before, after in hunks:
        idx = find_seq(lines, after, cursor)
        if idx < 0:
            # source.c ends where the function ends: the hunk's trailing blank lines are not in it
            while after and not after[-1].strip():
                after = after[:-1]
            while before and not before[-1].strip():
                before = before[:-1]
            idx = find_seq(lines, after, cursor)
        if idx < 0:
            outside.append((before, after))
            continue
        lines[idx:idx + len(after)] = before
        cursor = idx + len(before)
    return lines, outside


def find_seq(lines, seq, start):
    if not seq:
        return start
    n = len(seq)
    ls = [x.strip() for x in lines]
    ss = [x.strip() for x in seq]
    for i in range(start, len(ls) - n + 1):
        if ls[i:i + n] == ss:
            return i
    return -1


# ---------------------------------------------------------------------------
# structure helpers

def body_tokens(toks):
    """Tokens inside the outermost braces of a function (None if there is none)."""
    try:
        i = next(k for k, t in enumerate(toks) if t.text == '{')
    except StopIteration:
        return None
    depth = 0
    for k in range(i, len(toks)):
        if toks[k].text == '{':
            depth += 1
        elif toks[k].text == '}':
            depth -= 1
            if depth == 0:
                return toks[i + 1:k]
    return toks[i + 1:]


def split_statements(toks):
    """Split on ; { } at paren/bracket depth 0.  Yields (start, end) token index pairs."""
    stmts = []
    depth = 0
    start = 0
    for i, t in enumerate(toks):
        if t.text in '([':
            depth += 1
        elif t.text in ')]':
            depth -= 1
        elif depth == 0 and t.text in (';', '{', '}'):
            if i > start:
                stmts.append((start, i))
            start = i + 1
    if start < len(toks):
        stmts.append((start, len(toks)))
    return stmts


def decl_info(toks, a, b):
    """If toks[a:b] is a declaration return (type_end, [(name, name_idx, has_init)])."""
    i = a
    while i < b and toks[i].text in QUALS:
        i += 1
    if i >= b:
        return None
    first = toks[i]
    if first.kind != 'id' or first.text in STMT_KW:
        return None
    if first.text in ('struct', 'union', 'enum'):
        i += 1
    elif first.text in INT_TYPES | FLOAT_TYPES | {'void'}:
        while i + 1 < b and toks[i + 1].text in INT_TYPES:  # unsigned long long
            i += 1
    if i >= b or toks[i].kind != 'id':
        return None
    j = i + 1
    while j < b and toks[j].text in QUALS:
        j += 1
    while j < b and toks[j].text == '*':
        j += 1
    if j >= b or toks[j].kind != 'id':
        return None
    if j + 1 < b and toks[j + 1].text not in (';', '=', '[', ',') and j + 1 != b:
        return None
    names = []
    k = j
    while k < b:
        while k < b and toks[k].text == '*' or toks[k].text in QUALS:
            k += 1
        if k >= b or toks[k].kind != 'id':
            break
        name_idx = k
        k += 1
        while k < b and toks[k].text == '[':
            d = 0
            while k < b:
                d += {'[': 1, ']': -1}.get(toks[k].text, 0)
                k += 1
                if d == 0:
                    break
        has_init = k < b and toks[k].text == '='
        names.append((toks[name_idx].text, name_idx, has_init))
        d = 0
        while k < b and not (d == 0 and toks[k].text == ','):
            d += {'(': 1, '[': 1, '{': 1, ')': -1, ']': -1, '}': -1}.get(toks[k].text, 0)
            k += 1
        k += 1
    return (j, names)


def locals_of(body):
    """Names declared in a function body -> declaration token indices."""
    names = {}
    for a, b in split_statements(body):
        info = decl_info(body, a, b)
        if info:
            for n, idx, _ in info[1]:
                names.setdefault(n, idx)
    return names


def first_use_status(body):
    """name -> 'read' / 'write' / 'unknown' by the textually first use (locals only)."""
    decl_idx = {}
    init = set()
    for a, b in split_statements(body):
        info = decl_info(body, a, b)
        if info:
            for n, idx, has_init in info[1]:
                decl_idx[idx] = n
                if has_init:
                    init.add(n)
    status = {}
    for n in set(decl_idx.values()):
        if n in init:
            status[n] = 'write'
    names = set(decl_idx.values())
    for i, t in enumerate(body):
        if t.kind != 'id' or t.text not in names or i in decl_idx:
            continue
        if t.text in status:
            continue
        nxt = body[i + 1].text if i + 1 < len(body) else ''
        prv = body[i - 1].text if i > 0 else ''
        prv2 = body[i - 2] if i > 1 else None
        if nxt == '=':
            status[t.text] = 'write'
        elif prv == '&' and (prv2 is None or prv2.kind == 'op' and prv2.text not in (')', ']')):
            status[t.text] = 'write'
        elif nxt in ('.', '['):
            status[t.text] = 'unknown'
        else:
            status[t.text] = 'read'
    return status


def is_cast_at(toks, i):
    """If toks[i] is '(' opening a cast return (end index, type text, integer?, float?)."""
    if toks[i].text != '(':
        return None
    j = i + 1
    words = []
    while j < len(toks) and toks[j].text != ')':
        words.append(toks[j])
        j += 1
    if j >= len(toks) or not words:
        return None
    prev = toks[i - 1] if i else None
    if prev is not None and (prev.kind == 'id' and prev.text not in ('return', 'sizeof')
                             or prev.text in (')', ']')):
        return None  # a call
    if prev is not None and prev.text == 'sizeof':
        return None
    texts = [w.text for w in words]
    ptr = texts[-1] == '*'
    core = [x for x in texts if x not in ('*',) and x not in QUALS]
    if not core:
        return None
    if all(x in INT_TYPES for x in core):
        kind = 'int'
    elif all(x in FLOAT_TYPES for x in core):
        kind = 'float'
    elif ptr or core[0] in ('struct', 'union', 'void'):
        kind = 'ptr'
    else:
        return None
    if ptr:
        kind = 'ptr'
    return (j, ' '.join(texts), kind)


def casts(toks):
    c = collections.Counter()
    for i in range(len(toks)):
        r = is_cast_at(toks, i)
        if r and r[2] == 'int':
            nxt = toks[r[0] + 1] if r[0] + 1 < len(toks) else Tok('op', '')
            c[(r[1], nxt.text if nxt.kind in ('int', 'float', 'id') else '(')] += 1
    return c


def called_names(toks):
    s = set()
    for i in range(len(toks) - 1):
        if toks[i].kind == 'id' and toks[i + 1].text == '(' and toks[i].text not in HEADER_KW | TYPE_WORDS:
            s.add(toks[i].text)
    return s


def notes_for(base_fn, out_fn):
    """Soft remarks on a CLEAN output (not rejections)."""
    bb, ob = body_tokens(tokenize(base_fn)), body_tokens(tokenize(out_fn))
    if bb is None or ob is None:
        return []
    names = set(locals_of(bb))

    def writes(body):
        c = collections.Counter()
        for i in range(len(body) - 1):
            if body[i].kind == 'id' and body[i].text in names and body[i + 1].text == '=':
                c[body[i].text] += 1
        return c
    more = {k: v for k, v in counter_diff(writes(bb), writes(ob)).items() if v > 0}
    out = []
    new = set(locals_of(ob)) - names
    wo = collections.Counter()
    for i in range(len(ob) - 1):
        if ob[i].kind == 'id' and ob[i].text in new and ob[i + 1].text == '=':
            wo[ob[i].text] += 1
    multi = sorted(k for k, v in wo.items() if v > 1)
    if multi:
        out.append('new local %s is written more than once: check that every read sees the intended write' % ', '.join(multi))
    if more:
        out.append('extra write to existing local %s: check the value is not read later' % ', '.join(sorted(more)))
    return out


def count_empty(toks):
    n = 0
    i = 0
    while i < len(toks):
        t = toks[i]
        if t.text in ('if', 'for', 'while', 'switch') and i + 1 < len(toks) and toks[i + 1].text == '(':
            d = 0
            j = i + 1
            while j < len(toks):
                d += {'(': 1, ')': -1}.get(toks[j].text, 0)
                j += 1
                if d == 0:
                    break
            if j < len(toks) and (toks[j].text == ';' or
                                  (toks[j].text == '{' and j + 1 < len(toks) and toks[j + 1].text == '}')):
                if not (t.text == 'while' and i > 0 and toks[i - 1].text == '}'):
                    n += 1
        elif t.text == 'else' and i + 1 < len(toks) and (
                toks[i + 1].text == ';' or (toks[i + 1].text == '{' and i + 2 < len(toks) and toks[i + 2].text == '}')):
            n += 1
        elif t.text == '{' and i + 1 < len(toks) and toks[i + 1].text == '}':
            n += 1
        elif t.text == ';' and i > 0 and toks[i - 1].text in (';', '{', '}'):
            n += 1
        i += 1
    return n


def count_selfassign(body):
    n = 0
    for a, b in split_statements(body):
        st = body[a:b]
        d = 0
        for k, t in enumerate(st):
            if t.text in '([':
                d += 1
            elif t.text in ')]':
                d -= 1
            elif d == 0 and t.text == '=':
                lhs = [x.text for x in st[:k]]
                rhs = [x.text for x in st[k + 1:]]
                while len(rhs) > 2 and rhs[0] == '(' and rhs[-1] == ')':
                    rhs = rhs[1:-1]
                if lhs and lhs == rhs:
                    n += 1
                break
    return n


def count_comma(body):
    n = 0
    for a, b in split_statements(body):
        st = body[a:b]
        decl = decl_info(body, a, b) is not None
        stack = []  # True = grouping paren/bracket (commas are expressions)
        for k, t in enumerate(st):
            if t.text in ('(', '['):
                prv = st[k - 1] if k else None
                if t.text == '[':
                    group = True
                else:
                    call = prv is not None and (
                        (prv.kind == 'id' and prv.text not in ('return',)) or prv.text in (')', ']'))
                    group = not call or (prv.kind == 'id' and prv.text in ('if', 'while', 'switch', 'for'))
                stack.append(group)
            elif t.text in (')', ']'):
                if stack:
                    stack.pop()
            elif t.text == ',':
                if stack:
                    if stack[-1]:
                        n += 1
                elif not decl:
                    n += 1
    return n


def idx_regions(toks):
    """Yield (start, end) of the contents of each [...] (nested ones too)."""
    stack = []
    for i, t in enumerate(toks):
        if t.text == '[':
            stack.append(i)
        elif t.text == ']' and stack:
            yield (stack.pop() + 1, i)


def count_idx_assign(toks):
    n = 0
    for a, b in idx_regions(toks):
        d = 0
        for k in range(a, b):
            t = toks[k]
            if t.text in '([':
                d += 1
            elif t.text in ')]':
                d -= 1
            elif t.text == '=' or (t.kind == 'op' and len(t.text) == 2 and t.text[1] == '=' and t.text not in ('==', '!=', '<=', '>=')):
                n += 1
    return n


def expr_tokens(body):
    """Body tokens without declarations (type words, pointer stars, array sizes);
    an initialiser is kept."""
    out = []
    for a, b in split_statements(body):
        info = decl_info(body, a, b)
        if info is None:
            out.extend(body[a:b])
            continue
        k = a
        while k < b:
            if body[k].text == '=':
                d = 0
                m = k + 1
                while m < b and not (d == 0 and body[m].text == ','):
                    d += {'(': 1, '[': 1, ')': -1, ']': -1}.get(body[m].text, 0)
                    out.append(body[m])
                    m += 1
                k = m
            k += 1
    return out


def lit_counters(toks):
    vals = collections.Counter()
    kinds = collections.Counter()
    for t in toks:
        if t.kind in ('int', 'float'):
            vals[lit_value(t)] += 1
            kinds[(lit_value(t), lit_kind(t))] += 1
    return vals, kinds


def op_counter(toks):
    c = collections.Counter()
    for t in toks:
        if t.kind == 'op' and t.text in OPS_COUNTED:
            c[{'>': '<', '>=': '<='}.get(t.text, t.text)] += 1
    return c


def counter_diff(a, b):
    """b - a as a dict of non-zero deltas."""
    keys = set(a) | set(b)
    return {k: b[k] - a[k] for k in keys if b[k] != a[k]}


# ---------------------------------------------------------------------------
# classification

def analyze(base_fn, out_fn):
    """Return a sorted list of (rule, detail) for an output against the printed base."""
    bt, ot = tokenize(base_fn), tokenize(out_fn)
    bb, ob = body_tokens(bt), body_tokens(ot)
    if bb is None or ob is None:
        return [('UNPARSED', 'no function body')]
    hits = []

    def add(rule, detail=''):
        hits.append((rule, detail))

    def more(f):
        return f(ob) - f(bb)

    if sum(1 for t in ot if t.text == 'volatile') > sum(1 for t in bt if t.text == 'volatile'):
        add('VOLATILE')
    if more(count_empty) > 0:
        add('EMPTY')
    if more(count_selfassign) > 0:
        add('SELFASSIGN')
    cd = casts(ob) - casts(bb)
    if cd:
        add('CAST', ', '.join('(%s)%s' % (k[0], k[1]) for k in sorted(cd)))
    if sum(1 for t in ob if t.text == 'goto') > sum(1 for t in bb if t.text == 'goto'):
        add('GOTO')
    if more(count_comma) > 0:
        add('COMMA')

    nc = called_names(ob) - called_names(bb)
    if nc:
        add('NEWCALL', ', '.join(sorted(nc)))

    blocals, olocals = locals_of(bb), locals_of(ob)
    new = set(olocals) - set(blocals)
    used = set()
    for a, b in idx_regions(ob):
        used.update(t.text for t in ob[a:b] if t.kind == 'id' and t.text in new)
    if used:
        add('NEWIDX', ', '.join(sorted(used)))
    if count_idx_assign(ob) > count_idx_assign(bb):
        add('IDXASSIGN')

    bs, os_ = first_use_status(bb), first_use_status(ob)
    bad = [n for n in sorted(os_) if os_[n] == 'read' and bs.get(n) != 'read']
    if bad:
        add('UNINIT', ', '.join(bad))

    be, oe = expr_tokens(bb), expr_tokens(ob)
    bv, bk = lit_counters(be)
    ov, ok = lit_counters(oe)
    lit_delta = counter_diff(bv, ov)
    op_delta = counter_diff(op_counter(be), op_counter(oe))
    # `!x` <-> `x == 0` is the same test
    if op_delta.get('!') and op_delta.get('==') == -op_delta['!'] and lit_delta.get(0) == -op_delta['!']:
        lit_delta.pop(0)
        op_delta.pop('!')
        op_delta.pop('==')
    masks = []
    for v in sorted(k for k in lit_delta if isinstance(k, int) and k in (0xFF, 0xFFFF, 0xFFFFFFFF, 0xFFFFFFFFFFFFFFFF)):
        while lit_delta.get(v, 0) > 0 and op_delta.get('&', 0) > 0:
            lit_delta[v] -= 1
            op_delta['&'] -= 1
            masks.append('0x%X' % v)
        for d in (lit_delta, op_delta):
            for k in [k for k, c in d.items() if c == 0]:
                del d[k]
    if masks:
        add('MASK', 'added & ' + ', '.join(masks) + ' (a no-op mask: the compiler sees a width or signedness change; '
            'try an unsigned or narrower type in the source)')
    if lit_delta or op_delta:
        parts = []
        if lit_delta:
            parts.append('literals ' + ', '.join('%+d x %s' % (v, k) for k, v in sorted(lit_delta.items(), key=str)))
        if op_delta:
            parts.append('operators ' + ', '.join('%+d x %s' % (v, k) for k, v in sorted(op_delta.items())))
        add('SEMANTIC', '; '.join(parts))
    elif not masks and counter_diff(bk, ok):
        add('ODDLIT', ', '.join('%s %s' % (k[1], k[0]) for k in counter_diff(bk, ok)))
    return sorted(hits)


# ---------------------------------------------------------------------------
# run directories

def read(path):
    with open(path, encoding='utf-8', errors='replace') as f:
        return f.read()


def run_info(d):
    name = None
    if os.path.exists(os.path.join(d, 'settings.toml')):
        m = re.search(r'func_name\s*=\s*"([^"]+)"', read(os.path.join(d, 'settings.toml')))
        name = m.group(1) if m else None
    base = None
    lp = os.path.join(d, 'log')
    if os.path.exists(lp):
        log = re.sub(r'\x1b\[[0-9;]*[A-Za-z]', '', read(lp))
        m = re.search(r'base score\s*=\s*(\d+)', log)
        base = int(m.group(1)) if m else None
    outs = []
    for e in sorted(os.listdir(d)):
        m = re.match(r'output-(\d+)-(\d+)$', e)
        if m and os.path.exists(os.path.join(d, e, 'source.c')):
            outs.append((int(m.group(1)), int(m.group(2)), e))
    return name, base, outs


def classify_dir(d):
    name, base, outs = run_info(d)
    results = []
    for score, n, e in outs:
        src = read(os.path.join(d, e, 'source.c'))
        dp = os.path.join(d, e, 'diff.txt')
        if not os.path.exists(dp):
            results.append((score, n, e, [('UNPARSED', 'no diff.txt')], None, None))
            continue
        rebuilt, outside = rebuild_base(src.splitlines(), read(dp))
        fn = name or ''
        base_fn = extract_function('\n'.join(rebuilt), fn) if fn else '\n'.join(rebuilt)
        out_fn = extract_function(src, fn) if fn else src
        hits = analyze(base_fn, out_fn)
        for before, after in outside:  # a declaration outside the function was edited
            gone = [l.strip() for l in after if l not in before]
            hits.append(('OUTSIDE', gone[0] if gone else 'lines removed'))
            if 'volatile' in ' '.join(after) and 'volatile' not in ' '.join(before):
                hits.append(('VOLATILE', 'outside the function'))
        results.append((score, n, e, sorted(set(hits)), base_fn, out_fn))
    return name, base, results


def short_diff(base_fn, out_fn, label):
    a = [l.rstrip() for l in base_fn.splitlines()]
    b = [l.rstrip() for l in out_fn.splitlines()]
    lines = list(difflib.unified_diff(a, b, 'base', label, n=1, lineterm=''))
    return '\n'.join('    ' + l for l in lines)


def report(d, show_all, limit):
    name, base, results = classify_dir(d)
    label = os.path.basename(os.path.normpath(d))
    scores = [r[0] for r in results]
    clean = [r for r in results if not r[3]]
    better = [r for r in clean if base is not None and r[0] < base]
    print('== %s  (%s)' % (label, name or '?'))
    print('   base %s  best %s  outputs %d  clean %d  clean-and-better %d' % (
        base if base is not None else '?', min(scores) if scores else '-',
        len(results), len(clean), len(better)))
    seen = collections.OrderedDict()
    for r in sorted(better, key=lambda r: (r[0], r[1])):
        key = short_diff(r[4], r[5], 'out')
        seen.setdefault(key, []).append(r)
    for i, (key, group) in enumerate(seen.items()):
        if i >= limit:
            print('   ... %d more distinct clean diffs (--limit)' % (len(seen) - limit))
            break
        g = group[0]
        extra = ' (+%d identical)' % (len(group) - 1) if len(group) > 1 else ''
        print('  CLEAN %s score %d%s' % (g[2], g[0], extra))
        for note in notes_for(g[4], g[5]):
            print('    note: ' + note)
        print(short_diff(g[4], g[5], g[2]))
    if show_all:
        for score, n, e, hits, _, _ in sorted(results):
            if hits:
                print('  %-18s %5d  %s' % (e, score, '; '.join(
                    h[0] + (' [' + h[1] + ']' if h[1] else '') for h in hits)))
            elif not (base is not None and score < base):
                print('  %-18s %5d  clean, not better than base' % (e, score))
    return len(results), len(clean), len(better)


# ---------------------------------------------------------------------------
# self test

BASE_FN = '''
static void f(Work *w, Scratch *s)
{
  Quad q;
  Vec p;
  f32 depth;
  s32 i;
  s32 base;
  base = 5;
  for (i = 0; i < 4; i++)
  {
    q.c.r = w->col[0];
    q.c.g = w->col[1];
    q.c.b = w->col[2];
    if (i > 0 && w->prog < 0x4000)
    {
      g(&p, &depth);
      q.v[i].x = (base + i * 3) * 0.5f;
    }
  }
}
'''


def _case(sub):
    out = BASE_FN
    for a, b in sub:
        assert a in out, a
        out = out.replace(a, b, 1)
    return out


SELFTEST = [
    # (name, substitutions, expected rule set)
    ('clean named pointer', [('  s32 base;', '  s32 base;\n  Vec *vp;'),
                             ('g(&p, &depth);', 'vp = &p;\n      g(vp, &depth);')], []),
    ('clean u8 locals', [('  s32 base;', '  s32 base;\n  u8 cr;\n  u8 cb;'),
                         ('q.c.r = w->col[0];', 'cr = w->col[0];\n    cb = w->col[2];\n    q.c.r = cr;'),
                         ('q.c.b = w->col[2];', 'q.c.b = cb;')], []),
    ('clean swapped compare', [('i < 4', '4 > i')], []),
    ('volatile', [('  s32 base;', '  s32 base;\n  volatile int new_var;'),
                  ('q.c.r = w->col[0];', 'q.c.r = (new_var = w->col[0]);')], ['VOLATILE']),
    ('empty if', [('  base = 5;', '  base = 5;\n  if (base)\n  {\n  }')], ['EMPTY']),
    ('empty if semicolon', [('  base = 5;', '  base = 5;\n  if (base) ;')], ['EMPTY']),
    ('self assignment', [('  base = 5;', '  base = 5;\n  base = base;')], ['SELFASSIGN']),
    ('cast of literal', [('g(&p, &depth)', 'g(&p, (unsigned long) 1)')], ['CAST', 'SEMANTIC']),
    ('cast of variable', [('q.c.g = w->col[1];', 'q.c.g = (u8) w->col[1];')], ['CAST']),
    ('new var index', [('  s32 base;', '  s32 base;\n  int new_var;'), ('base = 5;', 'base = 5;\n  new_var = 2;'),
                       ('w->col[2]', 'w->col[new_var]')], ['NEWIDX']),
    ('assign in index', [('w->col[1]', 'w->col[base = 1]')], ['IDXASSIGN']),
    ('uninit new local', [('  s32 base;', '  s32 base;\n  s32 t;'), ('q.c.r = w->col[0];', 'q.c.r = t;')], ['UNINIT', 'SEMANTIC']),
    ('initialiser removed', [('  base = 5;', '')], ['UNINIT', 'SEMANTIC']),
    ('new helper call', [('q.c.r = w->col[0];', 'q.c.r = helper(w->col[0]);')], ['NEWCALL']),
    ('goto', [('  base = 5;', '  base = 5;\n  goto out;\nout:\n  ;')], ["GOTO"]),
    ('comma expression', [('  base = 5;', '  base = 5;\n  i = (base = 1, 2);')], ['COMMA', 'SEMANTIC']),
    ('changed constant', [('0x4000', '0x4001')], ['SEMANTIC']),
    ('changed operator', [('base + i * 3', 'base - i * 3')], ['SEMANTIC']),
    ('double literal', [('0.5f', '0.5')], ['ODDLIT']),
    ('mask no-op', [('w->prog <', '(w->prog & 0xFFFFFFFFu) <')], ['MASK']),
]


def selftest():
    bad = 0
    for name, sub, expect in SELFTEST:
        if name == 'clean chained assignment':
            sub = [('  s32 base;', '  s32 base;\n  s32 j;'), ('base = 5;', 'j = base = 5;'),
                   ('q.c.r = w->col[0];', 'q.c.r = w->col[j];')]
            expect = ['NEWIDX', 'SEMANTIC']
        got = [h[0] for h in analyze(BASE_FN, _case(sub))]
        ok = sorted(got) == sorted(expect)
        bad += not ok
        print('%-4s %-28s -> %s%s' % ('ok' if ok else 'FAIL', name, ','.join(got) or 'CLEAN',
                                       '' if ok else '   (expected %s)' % (','.join(expect) or 'CLEAN')))
    # chained assignment that stays clean: reuse of one counter for two roles
    chained = _case([('  s32 base;', '  s32 base;\n  s32 j;'), ('base = 5;', 'base = j = 5;'),
                     ('q.c.r = w->col[0];', 'q.c.r = w->col[0] + j - j;')])
    got = [h[0] for h in analyze(BASE_FN, chained)]
    ok = got == ['SEMANTIC']  # +/- operators were added, so this is flagged; a pure chain below is clean
    print('%-4s %-28s -> %s' % ('ok' if ok else 'FAIL', 'extra operators flagged', ','.join(got) or 'CLEAN'))
    bad += not ok
    pure = _case([('  s32 base;', '  s32 base;\n  s32 j;\n  s32 k;'), ('  base = 5;', '  base = 5;\n  j = k = base;'),
                  ('q.c.g = w->col[1];', 'q.c.g = w->col[1];\n    k = j;')])
    got = [h[0] for h in analyze(BASE_FN, pure)]
    ok = got == []
    print('%-4s %-28s -> %s' % ('ok' if ok else 'FAIL', 'clean chained assignment', ','.join(got) or 'CLEAN'))
    bad += not ok

    nt = notes_for(BASE_FN, _case([('q.c.r = w->col[0];', 'base = w->col[0];' + chr(10) + '    q.c.r = base;')]))
    ok = len(nt) == 1 and 'base' in nt[0]
    print('%-4s %-28s -> %s' % ('ok' if ok else 'FAIL', 'note: extra write', nt))
    bad += not ok
    nt = notes_for(BASE_FN, _case([('  s32 base;', '  s32 base;' + chr(10) + '  s32 t;'),
                                   ('q.c.r = w->col[0];', 't = w->col[0];' + chr(10) + '    q.c.r = t;' + chr(10) + '    t = base;')]))
    ok = len(nt) == 1 and 'new local t' in nt[0]
    print('%-4s %-28s -> %s' % ('ok' if ok else 'FAIL', 'note: new local reused', nt))
    bad += not ok

    # diff reconstruction
    out_lines = BASE_FN.splitlines()
    diff = '--- before\n+++ after\n@@ -1,3 +1,4 @@\n s32 i;\n+int x;\n s32 base;\n'
    out_lines = ['a', 'b', 's32 i;', 'int x;', 's32 base;', 'c']
    rb, outside = rebuild_base(out_lines, diff)
    ok = outside == [] and rb == ['a', 'b', 's32 i;', 's32 base;', 'c']
    print('%-4s %-28s' % ('ok' if ok else 'FAIL', 'reverse-apply diff.txt'))
    bad += not ok
    print('selftest: %s' % ('FAILED (%d)' % bad if bad else 'all passed'))
    return 1 if bad else 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('dirs', nargs='*', help='permuter run directories')
    ap.add_argument('--all', action='store_true', help='also list rejected outputs and their rules')
    ap.add_argument('--limit', type=int, default=6, help='distinct clean diffs to print per dir (default 6)')
    ap.add_argument('--selftest', action='store_true')
    args = ap.parse_args(argv)
    if args.selftest:
        return selftest()
    if not args.dirs:
        ap.error('give at least one run dir (or --selftest)')
    total = [0, 0, 0]
    for d in args.dirs:
        if not os.path.isdir(d):
            print('%s: not a directory' % d, file=sys.stderr)
            continue
        for i, v in enumerate(report(d, args.all, args.limit)):
            total[i] += v
    if len(args.dirs) > 1:
        print('-- total: %d outputs, %d clean, %d clean-and-better' % tuple(total))
    return 0


if __name__ == '__main__':
    sys.exit(main())
