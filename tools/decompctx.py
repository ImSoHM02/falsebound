#!/usr/bin/env python3

###
# Generates a ctx.c file, usable for "Context" on https://decomp.me.
#
# Usage:
#   python3 tools/decompctx.py src/file.cpp
#
# If changes are made, please submit a PR to
# https://github.com/encounter/dtk-template
###

import argparse
import fnmatch
import os
import re
from typing import List, Optional, Tuple

script_dir = os.path.dirname(os.path.realpath(__file__))
root_dir = os.path.abspath(os.path.join(script_dir, ".."))
src_dir = os.path.join(root_dir, "src")
include_dirs: List[str] = []  # Set with -I flag
exclude_globs: List[str] = []  # Set with -x flag

include_pattern = re.compile(r'^#\s*include\s*[<"](.+?)[>"]')
guard_pattern = re.compile(r"^#\s*ifndef\s+(\w+)\s*$")
guard_if_pattern = re.compile(r"^#\s*if\s+!\s*defined\s*\(?\s*(\w+)\s*\)?\s*$")
define_pattern = re.compile(r"^#\s*define\s+(\w+)\b")
once_pattern = re.compile(r"^#\s*pragma\s+once\b")
if_pattern = re.compile(r"^#\s*if(?:n?def)?\b")
endif_pattern = re.compile(r"^#\s*endif\b")

defines = set()
deps = []
# Files currently being expanded (outermost first). Used to break include
# cycles in headers that have no recognisable include guard.
include_stack: List[str] = []
# Number of files being expanded that the compiler might not see, because they
# were included from inside an #if block.
uncertain_depth = 0


def generate_prelude(defines) -> str:
    if len(defines) == 0:
        return ""

    out_text = "/* decompctx prelude */\n"
    for define in defines:
        parts = define.split("=", 1)
        if len(parts) == 2:
            macro_name, macro_val = parts
            out_text += f"#define {macro_name} {macro_val}\n"
        else:
            out_text += f"#define {parts[0]}\n"
    out_text += "/* end decompctx prelude */\n\n"

    return out_text


def import_h_file(in_file: str, r_path: str, conditional: bool = False) -> str:
    rel_path = os.path.join(root_dir, r_path, in_file)
    if os.path.exists(rel_path):
        return import_c_file(rel_path, conditional)
    for include_dir in include_dirs:
        inc_path = os.path.join(include_dir, in_file)
        if os.path.exists(inc_path):
            return import_c_file(inc_path, conditional)
    found = find_in_src(in_file, r_path)
    if found is not None:
        return import_c_file(found, conditional)
    print("Failed to locate", in_file)
    return ""


def find_in_src(in_file: str, r_path: str) -> Optional[str]:
    """Last resort for includes that are not under any -I directory, such as
    the SDK's private headers ("os/__os.h"), which the compiler finds through
    a recursive `-ir src/dolphin` flag that the build doesn't pass on. Looks
    for a file under src/ whose path ends with the include, nearest to the
    including file first."""
    suffix = "/" + in_file.replace("\\", "/")
    from_dir = os.path.join(root_dir, r_path)
    best = None
    best_score = -1
    for dirpath, _, files in os.walk(src_dir):
        if os.path.basename(in_file) not in files:
            continue
        path = os.path.join(dirpath, os.path.basename(in_file))
        if not path.replace("\\", "/").endswith(suffix):
            continue
        score = len(os.path.commonpath([from_dir, path]))
        if score > best_score:
            best, best_score = path, score
    return best


def read_lines(in_file: str) -> List[str]:
    # Only the read is retried with another encoding. Processing must stay
    # outside of the try block: an error raised while expanding a nested
    # include would otherwise make every level re-expand its whole file.
    try:
        with open(in_file, encoding="utf-8") as file:
            return list(file)
    except UnicodeDecodeError:
        with open(in_file) as file:
            return list(file)


def import_c_file(in_file: str, conditional: bool = False) -> str:
    in_file = os.path.relpath(in_file, root_dir)
    deps.append(in_file)
    return process_file(in_file, read_lines(in_file), conditional)


def code_lines(lines: List[str]):
    """Yields (index, text) for each line that has code on it, with comments
    and surrounding whitespace removed."""
    in_comment = False
    for idx, line in enumerate(lines):
        text = ""
        pos = 0
        while pos < len(line):
            if in_comment:
                end = line.find("*/", pos)
                if end == -1:
                    pos = len(line)
                else:
                    in_comment = False
                    pos = end + 2
                    text += " "
            elif line.startswith("//", pos):
                break
            elif line.startswith("/*", pos):
                in_comment = True
                pos += 2
            else:
                text += line[pos]
                pos += 1
        text = text.strip()
        if text:
            yield idx, text


def find_guard(in_file: str, code: List[Tuple[int, str]]) -> Optional[Tuple[str, int]]:
    """Finds what marks a file as "already included", as (key, depth).

    That is the include guard macro (`#ifndef X` or `#if !defined(X)`,
    followed by `#define X`; depth 1, as the guard opens an #if block) or, for
    `#pragma once`, the file path (depth 0). The directive may be preceded by
    blank lines and comments, such as a license or "Adapted from" header.
    Returns None if the file has neither."""
    if len(code) == 0:
        return None
    first = code[0][1]
    if once_pattern.match(first):
        return os.path.normcase(in_file), 0
    guard_match = guard_pattern.match(first) or guard_if_pattern.match(first)
    if guard_match and len(code) > 1:
        define_match = define_pattern.match(code[1][1])
        if define_match and define_match[1] == guard_match[1]:
            return guard_match[1], 1
    return None


def process_file(in_file: str, lines: List[str], conditional: bool = False) -> str:
    """Expands the includes of a file. `conditional` is set when the #include
    that brought us here sits inside an #if block, so the compiler might not
    actually see this file."""
    global uncertain_depth
    code = list(code_lines(lines))
    guard = find_guard(in_file, code)
    if guard is not None:
        if guard[0] in defines:
            return ""
        # Only a file that is certainly included may suppress later includes
        # of itself. If it sits inside an #if block (for example
        # `#if defined(__clang__)`), the compiler might skip it, and a later
        # include outside of the block still has to provide the contents.
        if not conditional and uncertain_depth == 0:
            defines.add(guard[0])

    key = os.path.normcase(in_file)
    if key in include_stack:
        # The compiler skips a guarded file that is already being included. An
        # unguarded one is a real cycle that would recurse forever (the
        # compiler would give up with "include nested too deeply"), so cut it.
        if guard is None:
            print("Include cycle without include guard, skipping", in_file)
        return f'/* decompctx: skipped recursive include "{in_file}" */\n'

    if conditional:
        uncertain_depth += 1
    include_stack.append(key)
    try:
        return expand_includes(
            in_file, lines, dict(code), guard[1] if guard is not None else 0
        )
    finally:
        include_stack.pop()
        if conditional:
            uncertain_depth -= 1


def expand_includes(
    in_file: str, lines: List[str], code: dict, guard_depth: int
) -> str:
    print("Processing file", in_file)

    # `code` has the text of each line outside of comments. Directives are
    # only recognised in there, so an #include or #if in a comment is left
    # alone. The include guard's own #if block doesn't make the file's
    # contents conditional (guard_depth).
    depth = 0
    out_text = ""
    for idx, line in enumerate(lines):
        text = code.get(idx, "")
        include_match = include_pattern.match(text)
        if include_match and not include_match[1].endswith(".s"):
            excluded = False
            for glob in exclude_globs:
                if fnmatch.fnmatch(include_match[1], glob):
                    excluded = True
                    break

            out_text += f'/* "{in_file}" line {idx} "{include_match[1]}" */\n'
            if excluded:
                out_text += "/* Skipped excluded file */\n"
            else:
                out_text += import_h_file(
                    include_match[1], os.path.dirname(in_file), depth > guard_depth
                )
            out_text += f'/* end "{include_match[1]}" */\n'
        else:
            out_text += line
            if if_pattern.match(text):
                depth += 1
            elif endif_pattern.match(text):
                depth -= 1

    return out_text


def sanitize_path(path: str) -> str:
    return path.replace("\\", "/").replace(" ", "\\ ")


def main():
    parser = argparse.ArgumentParser(
        description="""Create a context file which can be used for decomp.me"""
    )
    parser.add_argument(
        "c_file",
        help="""File from which to create context""",
    )
    parser.add_argument(
        "-o",
        "--output",
        help="""Output file""",
        default="ctx.c",
    )
    parser.add_argument(
        "-d",
        "--depfile",
        help="""Dependency file""",
    )
    parser.add_argument(
        "-I",
        "--include",
        help="""Include directory""",
        action="append",
    )
    parser.add_argument(
        "-x",
        "--exclude",
        help="""Excluded file name glob""",
        action="append",
    )
    parser.add_argument(
        "-D",
        "--define",
        help="""Macro definition""",
        action="append",
    )
    args = parser.parse_args()

    if args.include is None:
        exit("No include directories specified")
    global include_dirs
    include_dirs = args.include
    global exclude_globs
    exclude_globs = args.exclude or []
    prelude_defines = args.define or []
    output = generate_prelude(prelude_defines)
    output += import_c_file(args.c_file)

    with open(os.path.join(root_dir, args.output), "w", encoding="utf-8") as f:
        f.write(output)

    if args.depfile:
        with open(os.path.join(root_dir, args.depfile), "w", encoding="utf-8") as f:
            f.write(sanitize_path(args.output) + ":")
            for dep in deps:
                path = sanitize_path(dep)
                f.write(f" \\\n\t{path}")


if __name__ == "__main__":
    main()
