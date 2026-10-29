#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4): main.dol plus the effect REL modules
# (cut out of effect/*_MODULE.MRG by tools/slice_modules.py, see docs/rel-modules.md).
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import re
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools import slice_modules
from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "GYFEA4",  # 0 (USA)
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.4"
config.objdiff_tag = "v3.8.3"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
# The REL hashes are checked from their own file (one quiet summary line).
config.check_modules_sha_path = Path("config") / config.version / "modules.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Original-code stand-ins: retired functions whose units link with the original's words for that
# function, spliced from dtk's split objects at build time (tools/standin.py). The units are Matching
# objects below; objdiff and the gate tools keep measuring the C. Not applied with --non-matching.
config.standins_path = Path("config") / config.version / "standins.txt"

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = [config.standins_path]

# Effect REL modules: cut out of the disc's archives at build time, before
# `dtk dol split` reads them (config.yml `modules:`). The outputs are gitignored
# (orig/*/*) and must never be committed.
effect_dir = Path("orig") / config.version / "files" / "effect"
module_dir = Path("orig") / config.version / "modules"
config.custom_build_rules = [
    {
        "name": "slice_modules",
        "command": f"$python tools/slice_modules.py --effect-dir {effect_dir} --out-dir {module_dir}",
        "description": "SLICE effect modules",
        "restat": True,
    },
]
if all((effect_dir / f"{letter.upper()}_MODULE.MRG").is_file() for letter in "bz"):
    config.pre_split_steps = [
        {
            "rule": "slice_modules",
            "outputs": slice_modules.module_paths(effect_dir, module_dir),
            "inputs": [effect_dir / f"{letter.upper()}_MODULE.MRG" for letter in "bz"],
            "implicit": [Path("tools/slice_modules.py")],
        },
    ]

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Include search paths, mirroring doldecomp/melee. Melee keeps the SDK headers in
# libs/dolphin/include and the shared headers in libs/doldecomp/include; both
# are merged into include/ here (include/libc is Melee's libs/dolphin/include/libc).
# MSL, MetroTRK, Runtime and sysdolphin headers sit next to their sources under
# src/ (src/MSL, src/MetroTRK, src/Runtime, src/sysdolphin/baselib), so sources
# include them as <sysdolphin/baselib/...>, <Runtime/platform.h> and so on.
# Everything outside the SDK searches src, include, src/MSL (math.h, string.h
# ... come from src/MSL); SDK sources search include, include/libc, src/MSL
# (math.h, stdlib.h and assert.h come from include/libc), see DolphinLib.
includes_base = ["src", "include", "src/MSL"]
includes_sdk = ["include", "include/libc", "src/MSL"]

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    *[f"-i {path}" for path in includes_base],
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
    # Melee builds everything with MUST_MATCH: it selects the fixed-line
    # asserts of the HSD headers and enables ASSERT_SIZE/ASSERT_OFFSET.
    "-DMUST_MATCH",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Compilers were identified in docs/compiler-id.md: Dolphin SDK GC/1.2.5n,
# HSD and the Konami game code GC/1.3.2, MSL/TRK/runtime GC/1.3. The linker
# version is an untested guess (GC/1.3.2, see compiler-id.md section 7).
# The game and sound libraries are configured by their own work items;
# until then their units are linked as dtk's auto splits.
config.linker_version = "GC/1.3.2"


# Flags that a library overrides are dropped from the common base first, so
# the effective command line has no duplicates.
def without(flags: List[str], *prefixes: str) -> List[str]:
    return [flag for flag in flags if not flag.startswith(prefixes)]


# Dolphin SDK flags: Melee's DolphinLib flags (-O4,p -inline auto
# -fp_contract off) on top of the common base flags, with the SDK include
# order of Melee's DolphinLib (includes_sdk instead of includes_base).
# -cwd source and -nowraplines match Melee's SDK build; -ir lets SDK sources
# find their private headers (for example "os/__os.h") under src/dolphin.
cflags_sdk = [
    *without(cflags_base, "-fp_contract", *[f"-i {path}" for path in includes_base]),
    *[f"-i {path}" for path in includes_sdk],
    "-fp_contract off",
    "-nowraplines",
    "-cwd source",
    "-ir src/dolphin",
]


# Helper function for Dolphin SDK libraries (GC/1.2.5n: 1.2.5 plus the
# stack-pointer scheduler fix, which matches the original SDK code best).
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": objects,
    }


# Metrowerks libraries: MetroTRK, the PPC EABI/C++ runtime and the MSL C
# library were built with GC/1.3 (not 1.3.2, not Melee's 1.1p1/1.2.5), see
# docs/compiler-id.md sections 3.4 and 6 and the per-library notes below.
# All three keep -O4,p. `without` (above) drops the base flags that a library
# overrides.

# MSL C library: Melee's libc flags plus -char signed. -inline deferred,auto
# is confirmed by the original emitting functions in reverse source order
# (mem_funcs.c, string.c, printf.c). -char signed is needed for printf.c
# long2str/longlong2str; mem_funcs.c's __copy_longs_* only match under GC/1.3.
cflags_msl = [
    *without(cflags_base, "-inline", "-str "),
    "-nowraplines",
    "-cwd source",
    "-inline deferred,auto",
    "-use_lmw_stmw on",
    "-str pool,readonly",
    "-common off",
    "-char signed",
]

# MetroTRK: Melee's TRK flags, but -inline deferred,auto (Melee uses on,noauto,
# which loses 18 of 51 matches) and GC/1.3. The original also emits functions
# in reverse source order. -sdata 0 -sdata2 0 and -use_lmw_stmw on each add
# several matches; -pool off and -rostr make no measurable difference.
cflags_trk = [
    *without(cflags_base, "-inline"),
    "-nowraplines",
    "-cwd source",
    "-inline deferred,auto",
    "-use_lmw_stmw on",
    "-pool off",
    "-sdata 0",
    "-sdata2 0",
    "-rostr",
]

# PPC EABI/C++ runtime (__mem.c, __va_arg.c, runtime.c, global_destructor_chain
# .c, __init_cpp_exceptions.cpp, Gecko_ExceptionPPC.cp, ...): Melee's runtime
# flags. Functions are emitted in source order (-inline auto) and small data is
# on (-sdata 0 loses 3 of 12 matches). -char signed: __va_arg reads the
# va_list's char gpr/fpr fields with lbz + extsb.
cflags_runtime = [
    *without(cflags_base, "-inline", "-str "),
    "-nowraplines",
    "-cwd source",
    "-inline auto",
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-common off",
    "-char signed",
]


def MetrowerksLib(lib_name: str, cflags: List[str], objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3",
        "cflags": cflags,
        "progress_category": "runtime",
        "objects": objects,
    }


# HAL's sysdolphin base library (HSD): GC/1.3.2 with Melee's sysdolphin flags,
# -O4,p -inline auto -fp_contract on -str reuse, default small data (r13/r2)
# and no lmw/stmw (docs/compiler-id.md section 3.1: the same flags score best
# on all 35 shared files; -inline deferred, -O4,s, -str pool and -sdata 0 all
# lose 25 to 45 percent of the matches). -DNDEBUG is dropped because HSD's
# asserts are live in the original; -DMUST_MATCH (in cflags_base) selects the
# fixed-line HSD_ASSERT of Melee's headers. No unit has exception tables, so
# -Cpp_exceptions stays off (Melee's particle/generator units use it, this
# game's do not).
cflags_hsd = [
    *without(cflags_base, "-DNDEBUG"),
    "-nowraplines",
    "-cwd source",
]


def HSDLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_hsd,
        "progress_category": "hsd",
        "objects": objects,
    }


# Konami game code (regions A and D): GC/1.3.2, no small data, lmw/stmw on
# (docs/compiler-id.md section 1). -inline off: confirmed by matched units
# (docs/compiler-id.md, "Game code -inline"). Small functions defined earlier in
# the same unit are called, not inlined (pad.c's pad init calls two tiny
# earlier functions, which -inline auto inlines), and the SDK's `static inline`
# vertex writers (GXPosition3f32, GXTexCoord2f32, GXColor4u8, GXEnd) are
# separate functions that the draw code calls with bl, which noauto, on and
# deferred would expand in place. Only `off` leaves them out of line, emitted
# after their first user in reverse order of first use as in the original.
cflags_game = [
    # Strings sit in .rodata interleaved with float literals in first-use
    # order, which -str reuse,readonly reproduces (docs/game-splits-a.md).
    *without(cflags_base, "-str", "-inline"),
    "-inline off",
    "-str reuse,readonly",
    "-use_lmw_stmw on",
    "-sdata 0",
    "-sdata2 0",
]

# Region A (game_a): -inline deferred,auto with each source file in reverse
# address order (user decision 2026-10-07). main() only matches when its two
# `static inline` helpers are expanded in place (auto); hub.c matches
# all 12 functions only under deferred,auto (every other mode fails the .rodata
# pool and .bss order), and hud.c gets 43/56 under it against 37-40
# in the other modes. deferred emits functions in reverse source order.
cflags_game_a = [
    *without(cflags_game, "-inline"),
    "-inline deferred,auto",
]

# Per-file exception in region D: game/light.c reproduces its .rodata order
# only with -inline deferred and its source in reverse address order (the
# light.c worker's finding, 2026-10-05; checked with objdiff). Re-check when
# the unit links. extra_cflags can't override -inline (the first one wins),
# hence a full flag list.
cflags_game_deferred = [
    *without(cflags_game, "-inline"),
    "-inline deferred",
]

# game/model.c: -inline off,deferred with its source in reverse address order
# (2026-10-05). deferred emits functions in reverse source order and creates
# local aggregate templates in source order (start of .rodata, reverse function
# order); off keeps the three HSD JObj accessor copies out of line. .rodata is
# 100% only this way (deferred alone 96.1%, off alone 28.9%).
cflags_game_off_deferred = [
    *without(cflags_game, "-inline"),
    "-inline off,deferred",
]

# game/card_tables.c: data-only unit (card_data.c's stat, name and growth
# tables). At -O4,p MWCC pads each data object; the DOL has them packed, which
# only -O0 reproduces (2026-10-06).
cflags_game_data = [*without(cflags_game, "-O"), "-O0"]


def GameLib(
    lib_name: str, objects: List[Object], cflags: List[str] = cflags_game
) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags,
        "progress_category": "game",
        "objects": objects,
    }


# Effect REL modules (src/effect/<name>.c, one file per module, named after the
# slicing: <archive letter><slot>, see docs/rel-modules.md). Compiler and flags
# are settled by the first matched module (docs/rel-modules.md, "Compiler and
# flags"). RELs are linked with -sdata 0 -sdata2 0 by tools/project.py.
# -inline noauto: only functions declared `inline` are inlined, everything else stays a real
# function with a `bl` (the shared find-free-slot, bool, atan2 and sqrtf helpers are `static
# inline` in fxlib.h; the modules keep `fx_strip_quad` as a function; docs/effect-lib.md,
# "Inline mode"). `auto` inlines the big draw bodies too; `deferred` reverses the function
# and pool order and breaks the layout of b039.
cflags_effect = [*without(cflags_game, "-use_lmw_stmw", "-fp_contract", "-inline"), "-inline noauto", "-fp_contract off"]


def EffectLib(objects: List[Object], cflags: List[str] = cflags_effect) -> Dict[str, Any]:
    return {
        "lib": "effect",
        "mw_version": "GC/1.3.2",
        "cflags": cflags,
        "progress_category": "effect",
        "objects": objects,
    }


# Konami sound driver (region F, docs/sound-splits.md): 18 functions
# reconstructed from the disassembly (random numbers, accessors, callbacks, copy
# and fill loops, a sprintf wrapper, a table lookup, a flag command) compile
# byte-identically with GC/1.3.2 to 2.7, 17 of 18 with GC/1.3 (it lacks the
# folded rlwinm mask) and 5 of 18 with 1.2.5/1.2.5n. The flags that reproduce
# the original:
#   -Cpp_exceptions on  extab entries for every function with a frame (C code
#                       gets them too, so this says nothing about the language)
#   -sdata 0 -sdata2 0  the globals sit in .bss and are reached with lis/addi
#   -str readonly       literals are in .rodata, not .data
#   -inline deferred    functions come out in reverse source order, callbacks
#                       and wrappers show it, and callees defined later inline
# stmw/lmw is the compiler default. GC/1.3.2 is chosen for consistency with the
# rest of the game. A whole unit (src/sound/sd_util.cpp, three loops) built
# with exactly these flags matches 100 percent, see docs/sound-splits.md.
# The language is unknown (no vtables, ctors or runtime calls), so the
# placeholders are .cpp.
cflags_sound = [
    *without(cflags_base, "-Cpp_exceptions", "-inline", "-str "),
    "-Cpp_exceptions on",
    "-inline deferred,auto",
    "-str reuse,readonly",
    "-sdata 0",
    "-sdata2 0",
    "-use_lmw_stmw on",
]


def SoundLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_sound,
        "progress_category": "sound",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False

# Dolphin SDK units (OS, GX, CARD, DVD, AX, PAD, VI, MTX, AI, DSP, DB, SI, EXI
# and the debug stubs). The source under src/dolphin is adapted from
# doldecomp/melee (libs/dolphin/src, same relative paths), with fixes for this
# game's SDK revision. A Matching object is compiled from that source; a
# NonMatching one is linked from dtk's split output instead, which reproduces
# the original main.dol byte for byte.
#
# The SDK source is kept complete (functions and data the game doesn't use are
# not removed): the CodeWarrior linker dead-strips functions and data nothing
# references, which is how the original objects ended up without them. Unused
# functions therefore show up as "extra" in objdiff but are not in the DOL.
# Melee's `#pragma force_active` blocks were removed because they would keep
# those functions alive. Because dtk's split objects are what a Matching object
# is linked next to, symbols that cross unit boundaries (for example
# __CARDBlock, __OSCurrHeap, __DSP_*_task) are named in symbols.txt, and a few
# data symbols carry align: hints so the neighbouring split objects keep the
# alignment the original link used.
# Units dtk generates automatically (`auto_*` names, game code and the sound
# driver for now) don't trigger a "missing configuration" warning.
#
# The Metrowerks libraries (MetroTRK, Gekko runtime, MSL) follow the SDK
# libraries in the same way: an object is NonMatching until its compiled code,
# data and relocations are byte-identical, and then it is linked from src/.
# Source adapted from doldecomp/melee carries a header comment naming the file;
# the rest was written from the disassembly, and the fdlibm files from the
# public fdlibm 5.3 source. Paths follow doldecomp/melee (MetroTRK/...,
# Runtime/..., MSL/...) where Melee has the file. Units Melee does not have use the names
# of the later MetroTRK/MSL/runtime source trees: MetroTRK/targsupp.s,
# target_options.c, Runtime/NMWException.cp, GCN_mem_alloc.c and the MSL
# fdlibm math files (e_*.c, k_*.c, s_*.c, w_*.c). MetroTRK/mslsupp.c and
# MSL/math_float.c are provisional names for units whose real file name is
# not known.
#
# HAL's sysdolphin library (HSD) is split the same way, using Melee's file
# names (sysdolphin/baselib/*.c, in Melee's link order) so its HSD source can
# be dropped in under src/. It covers 0x80063C10-0x8008F5A8. Against Melee's
# file set it has no quatlib.c, leak.c, synth.c, gobj*.c or psdisp*.c, and
# after texpdag.c comes debug.c (__assert, HSD_Panic) followed by a reduced,
# early revision of the particle system: particle.c, generator.c and
# psappsrt.c. Those three are original decompilation (src/sysdolphin/baselib):
# the file names follow Melee's, and their boundaries are confirmed by the
# source linking byte-identical (two separate copies of the object.h assert
# strings, one set of u16 counters defined in particle.c and shared by all
# three, generator.c's 0x100 id counter in .sdata, a separate 0.0/1.0 constant
# pool in generator.c and psappsrt.c). The original objects held more
# functions than survive in the DOL (the data bank loader, the generator
# emission code), which the linker stripped; psInitDataBankLoad and
# psGeneratorEmit are kept, unlinked, because their first uses fix the .bss
# and .sdata2 order. Other
# boundaries come from Melee-source matches, call targets and data: every
# unit's .data/.sdata/.sbss/.bss/.sdata2/.rodata range is contiguous and in
# link order, with no function referring only to another unit's data. 8 bytes
# of .sdata at 0x80284A20 (the audio heap handle that HSD_OSInit sets; Melee
# keeps it in synth.c) stay in dtk's auto split. Not every function of
# Melee's files exists in this revision; mtx.c, for example, starts with
# HSD_MtxInverseConcat at 0x8007F740 (its float constants are shared with
# HSD_MtxGetRotation, so the boundary with spline.c is there, not at
# 0x8007FB70).
#
# HSD has no per-object override. With Melee's HSD source dropped in
# unchanged (scratch only), the base flags match as many functions as any of
# -fp_contract off, -use_lmw_stmw on, -inline deferred, deferred,auto, noauto
# or auto,level=1, -O4,s, -str pool, -sdata 0 -sdata2 0, -schedule off and
# -pragma "peephole off" on every one of the units (335 of 518 functions are
# exact or differ only in the assert line number, against 327 for
# -fp_contract off and 309 for -use_lmw_stmw on). pobj.c's drawShapeAnim
# (0x80074440) keeps its three get_shape_*_xyz helpers out of line because
# GC/1.3.2 -inline auto won't inline a function with a for loop inside a
# switch case; the helpers are written that way in pobj.c, no pragma needed.
#
# Per-object overrides, each backed by a measurement (the SDK ones against
# Melee's SDK source; docs/compiler-id.md section 3.3 covers the library-wide
# SDK settings):
# - dolphin/mtx/mtx.c uses plain GC/1.2.5: four of its C functions
#   (MTXRotRad, PSMTXRotAxisRad, MTXLookAt, MTXLightPerspective) only match
#   without the 1.2.5n stack-pointer fix. Every other SDK unit is equal or
#   better under 1.2.5n.
# - dolphin/odenotstub/odenotstub.c uses -inline deferred,auto: the original
#   emits its functions in the reverse of source order, which is what deferred
#   inlining does (plain -inline auto keeps source order). Function bodies are
#   identical either way.
# - Runtime/New.cp, Runtime/exception.cp, Runtime/NMWException.cp and
#   Runtime/Gecko_ExceptionPPC.cp use -Cpp_exceptions on -RTTI on: the original
#   has exception tables (extab and extabindex) for their functions and an
#   8-byte RTTI record for std::exception in .sdata. A small std::exception
#   test compiled with GC/1.3 emits both only with those two flags (mangled
#   names such as __dt__Q23std9exceptionFv and __vt__Q23std9exception match
#   the symbols too). Other units keep the base -Cpp_exceptions off -RTTI off
#   (their functions have no exception tables).
# - The first eight functions after global_destructor_chain.c are three units,
#   not one NMWException.cp: New.cp (operator delete only), exception.cp
#   (std::exception's destructor and what(), with its vtable, RTTI record and
#   name strings) and NMWException.cp proper (__throw_catch_compare and the
#   terminate/unexpected handlers). As one unit the .sdata order could not be
#   reproduced: the original has the RTTI record before the two handler
#   pointers and MWCC always emits RTTI after every static of the translation
#   unit (only a typeid or dynamic_cast earlier in the file moves it, and no
#   code in the unit does either). The split also removes the need for
#   -inline noauto, which the single unit had because the deleting destructor
#   inlined operator delete; across units there is nothing to inline. The names
#   New.cp and exception.cp are provisional, the boundaries are inferred.
# - Runtime/Gecko_ExceptionPPC.cp (the C++ exception unwinder) also needs
#   -str nopool (4-aligned adjacent literals) and extab_padding=[0x25, 0x00]
#   for the trailing bytes of its extab; its source keeps the unit alive with
#   #pragma force_active (its functions only reference each other). It is
#   built with GC/1.3.2, not the GC/1.3 of the other runtime units: under 1.3
#   __unexpected loads its offset-0 literal with `mr` instead of the original's
#   `addi r3,r30,0`; under 1.3.2 every function matches.
# - Runtime/global_destructor_chain.c keeps __register_global_object under
#   #pragma force_active: nothing in the DOL references it, yet the original
#   link kept it. A force_active entry in config.yml would do the same.
# Effect REL modules (docs/rel-modules.md). The configured modules are the
# `modules:` entries of config.yml (`python tools/slice_modules.py --yaml NAME`
# prints one); each has its own splits and symbols under config/<version>/<name>/
# and one unit, effect/<name>.c. A module is flipped to Matching by adding its
# name to effect_matching once src/effect/<name>.c reproduces it (the check of
# its rebuilt REL is config/<version>/modules.sha1). All 233 modules are
# configured (tools/module_setup.py add --all); src/effect/<name>.c includes the
# shared library bodies from src/effect/lib (docs/effect-lib.md). z310 matched
# first; b059 and b167-b169 (discs, beams, debris, tails2) followed on 2026-10-14.
effect_matching = {"z310", "b000", "b001", "b002", "b003", "b004", "b005", "b006", "b007", "b008", "b009", "b010", "b011", "b012", "b013", "b014", "b015", "b016", "b017", "b018", "b019", "b020", "b021", "b022", "b023", "b024", "b025", "b026", "b027", "b028", "b029", "b030", "b031", "b032", "b033", "b034", "b035", "b036", "b037", "b038", "b039", "b040", "b041", "b042", "b043", "b044", "b045", "b046", "b047", "b048", "b049", "b050", "b051", "b052", "b053", "b054", "b055", "b056", "b057", "b058", "b059", "b060", "b061", "b062", "b063", "b064", "b065", "b066", "b067", "b068", "b069", "b070", "b071", "b072", "b073", "b074", "b075", "b076", "b077", "b078", "b079", "b080", "b081", "b082", "b083", "b084", "b085", "b086", "b087", "b088", "b089", "b090", "b091", "b092", "b093", "b094", "b095", "b096", "b097", "b098", "b099", "b100", "b101", "b102", "b103", "b104", "b105", "b106", "b107", "b108", "b109", "b110", "b111", "b112", "b113", "b114", "b115", "b116", "b117", "b118", "b119", "b120", "b121", "b122", "b123", "b124", "b125", "b126", "b127", "b128", "b129", "b130", "b131", "b132", "b133", "b134", "b135", "b136", "b137", "b138", "b139", "b140", "b141", "b142", "b143", "b144", "b145", "b146", "b147", "b148", "b149", "b150", "b151", "b152", "b153", "b154", "b155", "b156", "b157", "b158", "b159", "b160", "b161", "b162", "b163", "b164", "b165", "b166", "b167", "b168", "b169", "b170", "b171", "b172", "b173", "b174", "b175", "b176", "b177", "b178", "b179", "b180", "b181", "b182", "z008", "z009", "z010", "z020", "z030", "z034", "z037", "z039", "z042", "z047", "z048", "z061", "z064", "z068", "z069", "z071", "z075", "z088", "z094", "z097", "z098", "z110", "z111", "z121", "z132", "z149", "z150", "z151", "z154", "z162", "z163", "z164", "z168", "z171", "z175", "z180", "z181", "z182", "z257", "z261", "z267", "z269", "z270", "z271", "z273", "z276", "z278", "z298", "z299"}
effect_names = re.findall(
    r"^- object: modules/(\w+)\.rel", config.config_path.read_text(), re.M
)
effect_objects = [
    Object(Matching if name in effect_matching else NonMatching, f"effect/{name}.c")
    for name in effect_names
]

config.libs = [
    DolphinLib(
        "os",
        [
            Object(Matching, "dolphin/os/init/__start.c"),
            Object(Matching, "dolphin/os/OS.c"),  # ClearArena: original-code stand-in (standins.txt)
            Object(Matching, "dolphin/os/OSAlarm.c"),
            Object(Matching, "dolphin/os/OSAlloc.c"),
            Object(Matching, "dolphin/os/OSArena.c"),
            Object(Matching, "dolphin/os/OSAudioSystem.c"),
            Object(Matching, "dolphin/os/OSCache.c"),
            Object(Matching, "dolphin/os/OSContext.c"),
            Object(Matching, "dolphin/os/OSError.c"),
            Object(Matching, "dolphin/os/OSFont.c"),
            Object(Matching, "dolphin/os/OSInterrupt.c"),
            Object(Matching, "dolphin/os/OSLink.c"),
            Object(Matching, "dolphin/os/OSMemory.c"),
            Object(Matching, "dolphin/os/OSMutex.c"),
            Object(Matching, "dolphin/os/OSReboot.c"),
            Object(Matching, "dolphin/os/OSReset.c"),
            Object(Matching, "dolphin/os/OSResetSW.c"),
            Object(Matching, "dolphin/os/OSRtc.c"),
            Object(Matching, "dolphin/os/OSSync.c"),
            Object(Matching, "dolphin/os/OSThread.c"),
            Object(Matching, "dolphin/os/OSTime.c"),
            Object(Matching, "dolphin/os/init/__ppc_eabi_init.c"),
            Object(Matching, "dolphin/os/OSSerial.c"),
            Object(Matching, "dolphin/os/OSExi.c"),
            Object(Matching, "dolphin/os/OSUartExi.c"),
        ],
    ),
    DolphinLib(
        "base",
        [
            Object(Matching, "dolphin/base/PPCArch.c"),
        ],
    ),
    DolphinLib(
        "db",
        [
            Object(Matching, "dolphin/db/db.c"),
        ],
    ),
    DolphinLib(
        "mtx",
        [
            Object(Matching, "dolphin/mtx/mtx.c", mw_version="GC/1.2.5"),
            Object(Matching, "dolphin/mtx/mtxvec.c"),
            Object(Matching, "dolphin/mtx/mtx44.c"),
            Object(Matching, "dolphin/mtx/vec.c"),
        ],
    ),
    DolphinLib(
        "dvd",
        [
            Object(Matching, "dolphin/dvd/dvdlow.c"),
            Object(Matching, "dolphin/dvd/dvdfs.c"),
            Object(Matching, "dolphin/dvd/dvd.c"),
            Object(Matching, "dolphin/dvd/dvdqueue.c"),
            Object(Matching, "dolphin/dvd/dvderror.c"),
            Object(Matching, "dolphin/dvd/fstload.c"),
        ],
    ),
    DolphinLib(
        "vi",
        [
            Object(Matching, "dolphin/vi/vi.c"),
        ],
    ),
    DolphinLib(
        "pad",
        [
            Object(Matching, "dolphin/pad/PadClamp.c"),
            Object(Matching, "dolphin/pad/pad.c"),
        ],
    ),
    DolphinLib(
        "ai",
        [
            Object(Matching, "dolphin/ai/ai.c"),
        ],
    ),
    DolphinLib(
        "ar",
        [
            Object(Matching, "dolphin/ar/ar.c"),
            Object(Matching, "dolphin/ar/arq.c"),
        ],
    ),
    DolphinLib(
        "ax",
        [
            Object(Matching, "dolphin/ax/AX.c"),
            Object(Matching, "dolphin/ax/AXAlloc.c"),
            Object(Matching, "dolphin/ax/AXAux.c"),
            Object(Matching, "dolphin/ax/AXCL.c"),
            Object(Matching, "dolphin/ax/AXOut.c"),
            Object(Matching, "dolphin/ax/AXSPB.c"),
            Object(Matching, "dolphin/ax/AXVPB.c"),
            Object(Matching, "dolphin/ax/AXProf.c"),
            # DSP firmware blob: source deliberately not committed (original binary data).
            Object(NonMatching, "dolphin/ax/DSPCode.c"),
        ],
    ),
    DolphinLib(
        "axfx",
        [
            Object(Matching, "dolphin/axfx/reverb_std.c"),
            Object(Matching, "dolphin/axfx/axfx.c"),
        ],
    ),
    DolphinLib(
        "dsp",
        [
            Object(Matching, "dolphin/dsp/dsp.c"),
            Object(Matching, "dolphin/dsp/dsp_debug.c"),
            Object(Matching, "dolphin/dsp/dsp_task.c"),
        ],
    ),
    DolphinLib(
        "card",
        [
            Object(Matching, "dolphin/card/CARDBios.c"),
            Object(Matching, "dolphin/card/CARDUnlock.c"),
            Object(Matching, "dolphin/card/CARDRdwr.c"),
            Object(Matching, "dolphin/card/CARDBlock.c"),
            Object(Matching, "dolphin/card/CARDDir.c"),
            Object(Matching, "dolphin/card/CARDCheck.c"),
            Object(Matching, "dolphin/card/CARDMount.c"),
            Object(Matching, "dolphin/card/CARDFormat.c"),
            Object(Matching, "dolphin/card/CARDOpen.c"),
            Object(Matching, "dolphin/card/CARDCreate.c"),
            Object(Matching, "dolphin/card/CARDRead.c"),
            Object(Matching, "dolphin/card/CARDWrite.c"),
            Object(Matching, "dolphin/card/CARDDelete.c"),
            Object(Matching, "dolphin/card/CARDStat.c"),
        ],
    ),
    DolphinLib(
        "gx",
        [
            Object(Matching, "dolphin/gx/GXInit.c"),
            Object(Matching, "dolphin/gx/GXFifo.c"),
            Object(Matching, "dolphin/gx/GXAttr.c"),
            Object(Matching, "dolphin/gx/GXMisc.c"),
            Object(Matching, "dolphin/gx/GXGeometry.c"),
            Object(Matching, "dolphin/gx/GXFrameBuf.c"),
            Object(Matching, "dolphin/gx/GXLight.c"),
            Object(Matching, "dolphin/gx/GXTexture.c"),
            Object(Matching, "dolphin/gx/GXBump.c"),
            Object(Matching, "dolphin/gx/GXTev.c"),
            Object(Matching, "dolphin/gx/GXPixel.c"),
            Object(Matching, "dolphin/gx/GXStubs.c"),
            Object(Matching, "dolphin/gx/GXDisplayList.c"),
            Object(Matching, "dolphin/gx/GXTransform.c"),
            Object(Matching, "dolphin/gx/GXPerf.c"),
        ],
    ),
    MetrowerksLib(
        "MetroTRK (Metrowerks Target Resident Kernel)",
        cflags_trk,
        [
            Object(Matching, "MetroTRK/mainloop.c"),
            Object(Matching, "MetroTRK/nubevent.c"),
            Object(Matching, "MetroTRK/nubinit.c"),
            Object(Matching, "MetroTRK/msg.c"),
            Object(Matching, "MetroTRK/msgbuf.c"),
            Object(Matching, "MetroTRK/serpoll.c"),
            Object(Matching, "MetroTRK/usr_put.c"),
            Object(Matching, "MetroTRK/dispatch.c"),
            Object(Matching, "MetroTRK/msghndlr.c"),
            Object(Matching, "MetroTRK/support.c"),
            Object(Matching, "MetroTRK/mutex_TRK.c"),
            Object(Matching, "MetroTRK/notify.c"),
            Object(Matching, "MetroTRK/flush_cache.c"),
            Object(Matching, "MetroTRK/mem_TRK.c"),
            Object(Matching, "MetroTRK/__exception.s"),
            Object(Matching, "MetroTRK/targimpl.c"),
            Object(Matching, "MetroTRK/targsupp.s"),
            Object(Matching, "MetroTRK/dolphin_trk.c"),
            Object(Matching, "MetroTRK/mpc_7xx_603e.c"),
            Object(Matching, "MetroTRK/main_TRK.c"),
            Object(Matching, "MetroTRK/dolphin_trk_glue.c"),
            Object(Matching, "MetroTRK/targcont.c"),
            Object(Matching, "MetroTRK/target_options.c"),
            Object(Matching, "MetroTRK/mslsupp.c"),
        ],
    ),
    MetrowerksLib(
        "Gekko runtime",
        cflags_runtime,
        [
            Object(Matching, "Runtime/__va_arg.c"),
            Object(Matching, "Runtime/global_destructor_chain.c"),
            Object(Matching, "Runtime/New.cp", extra_cflags=["-Cpp_exceptions on", "-RTTI on"]),
            Object(Matching, "Runtime/exception.cp", extra_cflags=["-Cpp_exceptions on", "-RTTI on"]),
            Object(Matching, "Runtime/NMWException.cp", extra_cflags=["-Cpp_exceptions on", "-RTTI on"]),
            Object(Matching, "Runtime/runtime.c"),
            Object(Matching, "Runtime/__init_cpp_exceptions.cpp"),
            Object(Matching, "Runtime/Gecko_ExceptionPPC.cp", mw_version="GC/1.3.2", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-str nopool"], extab_padding=[0x25, 0x00]),
            Object(Matching, "Runtime/GCN_mem_alloc.c", extra_cflags=["-str nopool"]),
            Object(Matching, "Runtime/__mem.c"),
        ],
    ),
    MetrowerksLib(
        "MSL (Metrowerks Standard Libraries)",
        cflags_msl,
        [
            Object(Matching, "MSL/abort_exit.c"),
            Object(Matching, "MSL/alloc.c"),
            Object(Matching, "MSL/errno.c"),
            Object(Matching, "MSL/ansi_files.c"),
            Object(Matching, "MSL/ansi_fp.c"),
            Object(Matching, "MSL/buffer_io.c"),
            Object(Matching, "MSL/ctype.c"),
            Object(Matching, "MSL/direct_io.c"),
            Object(Matching, "MSL/file_io.c"),
            Object(Matching, "MSL/FILE_POS.c"),
            Object(Matching, "MSL/mbstring.c"),
            Object(Matching, "MSL/mem.c"),
            Object(Matching, "MSL/mem_funcs.c"),
            Object(Matching, "MSL/misc_io.c"),
            Object(Matching, "MSL/printf.c"),
            Object(Matching, "MSL/qsort.c"),
            Object(Matching, "MSL/rand.c"),
            Object(Matching, "MSL/signal.c"),
            Object(Matching, "MSL/string.c"),
            Object(Matching, "MSL/float.c"),
            Object(Matching, "MSL/uart_console_io.c"),
            Object(Matching, "MSL/wchar_io.c"),
            Object(Matching, "MSL/e_acos.c"),
            Object(Matching, "MSL/e_asin.c"),
            Object(Matching, "MSL/e_atan2.c"),
            Object(Matching, "MSL/e_exp.c"),
            Object(Matching, "MSL/e_fmod.c"),
            Object(Matching, "MSL/e_log.c"),
            Object(Matching, "MSL/e_pow.c"),
            Object(Matching, "MSL/e_rem_pio2.c"),
            Object(Matching, "MSL/k_cos.c"),
            Object(Matching, "MSL/k_rem_pio2.c"),
            Object(Matching, "MSL/k_sin.c"),
            Object(Matching, "MSL/k_tan.c"),
            Object(Matching, "MSL/s_atan.c"),
            Object(Matching, "MSL/s_copysign.c"),
            Object(Matching, "MSL/s_cos.c"),
            Object(Matching, "MSL/s_floor.c"),
            Object(Matching, "MSL/s_frexp.c"),
            Object(Matching, "MSL/s_ldexp.c"),
            Object(Matching, "MSL/s_modf.c"),
            Object(Matching, "MSL/s_sin.c"),
            Object(Matching, "MSL/s_tan.c"),
            Object(Matching, "MSL/w_acos.c"),
            Object(Matching, "MSL/w_asin.c"),
            Object(Matching, "MSL/w_atan2.c"),
            Object(Matching, "MSL/w_exp.c"),
            Object(Matching, "MSL/w_fmod.c"),
            Object(Matching, "MSL/w_log.c"),
            Object(Matching, "MSL/w_pow.c"),
            Object(Matching, "MSL/math_float.c"),
        ],
    ),
    DolphinLib(
        "amcstubs",
        [
            Object(Matching, "dolphin/amcstubs/AmcExi2Stubs.c"),
        ],
    ),
    DolphinLib(
        "OdemuExi2",
        [
            Object(Matching, "dolphin/odenotstub/odenotstub.c", extra_cflags=["-inline deferred,auto"]),
        ],
    ),
    HSDLib(
        "sysdolphin (HAL base library)",
        [
            Object(Matching, "sysdolphin/baselib/dobj.c"),
            Object(Matching, "sysdolphin/baselib/tobj.c"),
            Object(Matching, "sysdolphin/baselib/state.c"),
            Object(Matching, "sysdolphin/baselib/tev.c"),
            Object(Matching, "sysdolphin/baselib/mobj.c"),
            Object(Matching, "sysdolphin/baselib/aobj.c"),
            Object(Matching, "sysdolphin/baselib/lobj.c"),
            Object(Matching, "sysdolphin/baselib/cobj.c"),
            Object(Matching, "sysdolphin/baselib/fobj.c"),
            Object(Matching, "sysdolphin/baselib/pobj.c"),
            Object(Matching, "sysdolphin/baselib/jobj.c"),
            Object(Matching, "sysdolphin/baselib/displayfunc.c"),
            Object(Matching, "sysdolphin/baselib/initialize.c"),
            Object(Matching, "sysdolphin/baselib/video.c"),
            Object(Matching, "sysdolphin/baselib/controller.c"),
            Object(Matching, "sysdolphin/baselib/rumble.c"),
            Object(Matching, "sysdolphin/baselib/spline.c"),
            Object(Matching, "sysdolphin/baselib/mtx.c"),
            Object(Matching, "sysdolphin/baselib/util.c"),
            Object(Matching, "sysdolphin/baselib/objalloc.c"),
            Object(Matching, "sysdolphin/baselib/robj.c"),
            Object(Matching, "sysdolphin/baselib/id.c"),
            Object(Matching, "sysdolphin/baselib/wobj.c"),
            Object(Matching, "sysdolphin/baselib/fog.c"),
            Object(Matching, "sysdolphin/baselib/perf.c"),
            Object(Matching, "sysdolphin/baselib/list.c"),
            Object(Matching, "sysdolphin/baselib/object.c"),
            Object(Matching, "sysdolphin/baselib/memory.c"),
            Object(Matching, "sysdolphin/baselib/shadow.c"),
            Object(Matching, "sysdolphin/baselib/archive.c"),
            Object(Matching, "sysdolphin/baselib/random.c"),
            Object(Matching, "sysdolphin/baselib/bytecode.c"),
            Object(Matching, "sysdolphin/baselib/class.c"),
            Object(Matching, "sysdolphin/baselib/hash.c"),
            Object(Matching, "sysdolphin/baselib/texp.c"),
            Object(Matching, "sysdolphin/baselib/texpdag.c"),
            Object(Matching, "sysdolphin/baselib/debug.c"),
            Object(Matching, "sysdolphin/baselib/particle.c"),
            Object(Matching, "sysdolphin/baselib/generator.c"),
            Object(Matching, "sysdolphin/baselib/psappsrt.c"),
        ],
    ),
    DolphinLib(
        "si",
        [
            Object(Matching, "dolphin/si/SISamplingRate.c"),
        ],
    ),
    # Game code region A (0x80005BA0-0x800301B0), see docs/game-splits-a.md.
    GameLib(
        "game_a",
        [
            Object(Matching, "game/main.c"),
            Object(Matching, "game/map.c"),  # map_draw_base_list: original-code stand-in (standins.txt)
            Object(Matching, "game/hud.c"),
            Object(Matching, "game/hub.c"),
        ],
        cflags=cflags_game_a,
    ),
    # Game code region D (0x8008F5A8-0x800D7C10): filled by the region D split.
    GameLib(
        "game_d",
        [
            Object(Matching, "game/sys_init.c"),
            Object(Matching, "game/asset_path.c"),  # asset_load: original-code stand-in, whole function (standins.txt)
            Object(Matching, "game/text.c", cflags=cflags_game_off_deferred),
            Object(Matching, "game/dvd_file.c"),
            Object(Matching, "game/pad.c"),
            Object(Matching, "game/camera.c"),
            Object(Matching, "game/fade.c"),
            Object(Matching, "game/model.c", cflags=cflags_game_off_deferred),
            Object(Matching, "game/unit_8009C110.c", cflags=cflags_game_deferred),
            Object(Matching, "game/gxstate.c"),
            Object(Matching, "game/math.c"),
            Object(Matching, "game/unit_800A2BA8.c"),
            Object(Matching, "game/light.c", cflags=cflags_game_deferred),
            Object(Matching, "game/fog.c"),
            Object(Matching, "game/card_data.c"),
            Object(Matching, "game/card_tables.c", cflags=cflags_game_data),
            Object(Matching, "game/effect_module.c"),
            Object(Matching, "game/sin.c"),
            Object(Matching, "game/sin_table.c"),
            Object(Matching, "game/ui.c", cflags=cflags_game_off_deferred),
            Object(Matching, "game/battle.c", cflags=cflags_game_off_deferred),  # three original-code stand-ins (standins.txt)
            Object(Matching, "game/card_menu.c", cflags=cflags_game_off_deferred),
            Object(Matching, "game/sound_if.c"),
            Object(Matching, "game/thp.c", cflags=cflags_game_off_deferred),
            Object(Matching, "game/title.c", cflags=cflags_game_off_deferred),  # one original-code stand-in (standins.txt)
            # Event scripts (evt_offsets, evt_commands; read only by game/event.c): game content, so no
            # source is committed (owner decision 2026-10-07; the PC port extracts them from the user's
            # DOL). The linker takes dtk's split object, as for DSPCode.c. Which TU owned these tables in
            # the original (the end of title.c's .rodata, the start of event.c's, or one of their own)
            # is unknown; the unit only keeps title.c linkable.
            Object(NonMatching, "game/event_data.c"),
            Object(Matching, "game/event.c", cflags=cflags_game_off_deferred),
            Object(Matching, "game/save.c"),
        ],
    ),
    # Konami sound driver (region F, 0x800DAF34-0x800E3264). See docs/sound-splits.md
    # for the evidence behind every unit boundary.
    SoundLib(
        "sound",
        [
            Object(Matching, "sound/sd_master.cpp"),
            Object(Matching, "sound/sd_stream.cpp"),
            Object(Matching, "sound/sd_group.cpp"),  # four original-code stand-ins (standins.txt)
            Object(Matching, "sound/sd_loader.cpp"),
            Object(Matching, "sound/sd_util.cpp"),
            Object(Matching, "sound/sd_init.cpp"),
            Object(Matching, "sound/sd_seq.cpp"),
        ],
    ),
    # Dolphin SDK THP movie decoder (0x800E3264-0x800EACD4), directly after the sound
    # driver. An older revision than Melee's. Its tail (0x800EA7A4-0x800EACD4) is the
    # ADPCM audio decoder, probably THPAudio.c in the SDK; splitting it off lets the
    # rest of THPDec.c flip to Matching (see the report).
    DolphinLib(
        "thp",
        [
            # Compiled with plain GC/1.2.5: the 1.2.5n scheduler fix changes the
            # epilogue order of __THPReadQuantizationTable and friends.
            Object(Matching, "dolphin/thp/THPDec.c", mw_version="GC/1.2.5"),
            Object(Matching, "dolphin/thp/THPAudio.c", mw_version="GC/1.2.5"),
        ],
    ),
    # Effect REL modules, one object per module (src/effect/<name>.c).
    EffectLib(effect_objects),
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("hsd", "HSD (sysdolphin) Code"),
    ProgressCategory("sdk", "Dolphin SDK Code"),
    ProgressCategory("runtime", "Runtime (MSL, Runtime, TRK) Code"),
    ProgressCategory("sound", "Sound Driver Code"),
    ProgressCategory("effect", "Effect Modules (REL)"),
]
# Off: there will be 233 modules, and the "effect" category above covers them.
config.progress_each_module = False
# Chart, badges and README section generated from report.json by `ninja`
config.progress_chart_script = Path("tools") / "progress_report.py"
config.progress_chart_outputs = [
    Path("docs") / "progress" / name
    for name in (
        "progress.svg",
        "badge-code.svg",
        "badge-functions.svg",
        "badge-linked.svg",
        "badge-data.svg",
    )
]
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
