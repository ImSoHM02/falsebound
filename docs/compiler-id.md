# Compiler identification: Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4)

## For current work (2026-10-07)

The rest of this file is the history of how the compilers were identified; `configure.py` is the source of truth for flags, and the open questions below are mostly settled. Current state:

- **Game code** (GC/1.3.2): `cflags_game` is `-O4,p -inline off -use_lmw_stmw on -sdata 0 -sdata2 0 -str reuse,readonly`. The inline mode is set per file:
  - `off` (default): `pad`, `sys_init`, `camera`, `fog`, `dvd_file`, `unit_80094AD8`, `math`, `unit_800A2BA8`, `asset_path`, `text`, `gxstate`, `card_data`, `effect_module`, `unit_800A99F4`, `sin_table`, `sound_if`, `unit_800CCF1C`, `save`.
  - `deferred` (`cflags_game_deferred`, source in reverse address order): `light`, `unit_8009C110`.
  - `off,deferred` (`cflags_game_off_deferred`, reverse source): `model`, `thp`, `unit_800A9AB8`, `effect`, `unit_800C204C`, `unit_800CFFBC`.
  - `deferred,auto` (`cflags_game_a`, reverse source): all of region A (`main`, `unit_800060C8`, `unit_80026718`, `unit_8002D674`).
  - `-O0` (`cflags_game_data`): `card_tables.c`, a data-only unit.
- **Exact version (2026-10-21):** whole-unit sweeps put the game code at GC/1.3.2 itself: 1.3.2r, 2.0, 2.0p1, 2.5 and 2.7 each lose functions in some unit (2.0 in the card menu only). No other flag or version closes any remaining blocker; see the last addendum.
- **Effect REL modules**: `cflags_effect` is `cflags_game` without `-use_lmw_stmw` and with `-fp_contract off`.
- **Other regions**: HSD GC/1.3.2 `-inline auto`; SDK GC/1.2.5n (`mtx.c` and THP GC/1.2.5); MSL, TRK, runtime GC/1.3 `deferred,auto`; sound driver GC/1.3.2 with C++ exceptions, `deferred,auto`.

Date: 2026-10-02. Investigation only; no source or build files were changed.

Method in one line: compile Melee's matched source (doldecomp/melee, commit `3a2a8c0fd80a0fee002c63f0dcfc9a1e5e203b46`) and small hand-written C with every CodeWarrior GameCube compiler in the dtk-template compiler set (`compilers_20251118.zip` from files.decomp.dev), then compare the object code with `main.dol` (SHA-1 `1fad2150196a99221f9f52bf748eb25b17076825`). No original assembly is reproduced here; evidence is described in words and counts.

## 1. Conclusions

| Region | Contents | Compiler | Flags | Confidence |
|---|---|---|---|---|
| HSD, `0x80063C10`-`0x8008F5A8` | HAL sysdolphin (dobj.c to texpdag.c) | **GC/1.3.2** (compiler 2.4.2 build 81) | `-O4,p -inline auto`, `-fp_contract on` (default), `-str reuse`, no lmw/stmw, default small data | High. 1.2.5n, 1.3, 2.0p1 and 2.5-2.7 are ruled out; 2.0 is ruled out by one idiom (3.1). 1.3.2 and 1.3.2r are indistinguishable. |
| Game code A `0x80005BA0`-`0x800301B0` and D `0x8008F5A8`-`0x800D7F68` | Konami game (plain C) | **GC/1.3.2** | `-O4,p -inline off -use_lmw_stmw on -sdata 0 -sdata2 0 -str reuse,readonly`, `-proc gekko`, `-fp_contract on` (`-inline off` settled for region D by matched units, see the 2026-10-04 game-code addendum; region A untested) | "1.3.2 or newer but below 3.0": high. "Exactly 1.3.2": medium (1.3.2 through 2.7 emit identical code for everything tested; HSD in the same binary is provably 1.3.2). Flags `-O4,p`, `-sdata 0 -sdata2 0`, `-use_lmw_stmw on`, `-fp_contract on`: high. `-inline`, `-str`: settled later, see the addendum. |
| Dolphin SDK: B front `0x8003021C` to about `0x80051700`, debug stubs `0x80063018`-`0x80063C10`, E `0x800D7F68`-`0x800DB000` | OS, GX, CARD, DVD, AX, PAD, VI, MTX, AI, DSP, DB, SI, EXI | **GC/1.2.5n** (1.2.5 plus the stack-pointer scheduler fix) | `-O4,p -inline auto -fp_contract off` (Melee's DolphinLib flags) | High |
| MSL C library, B back, about `0x80052178`-`0x80063134` (shared with TRK and runtime) | string, mem, printf, ctype, rand, trig, exit ... | **GC/1.3** (compiler 2.4.2 build 53) | Melee's libc flags plus `-char signed`: `-O4,p -inline deferred,auto -use_lmw_stmw on -str pool,readonly -common off` | Medium. Best single configuration found, but Melee's MSL source is a different MSL revision. |
| MetroTRK and PPC runtime (`__init_cpp_exceptions`, `Gecko_ExceptionPPC`, `global_destructor_chain`, `__mod2u` ...), same B back range, `.init` | | **GC/1.3** (1.3.2 is equally good except for one object) | TRK: `-O4,p -inline auto -use_lmw_stmw on -pool off -sdata 0 -sdata2 0 -rostr`; runtime: `-O4,p -inline auto -use_lmw_stmw on -str reuse,pool,readonly -common off` | Medium. Definitely not Melee's 1.1p1 (TRK) or 1.2.5 (runtime). |
| Sound driver F `0x800DB000`-`0x800EAD00` | Konami C++ sound driver with exception tables | Probably **GC/1.3.2** | `-Cpp_exceptions on`, small data enabled (not `-sdata 0`) | Low (only indirect evidence, 3.5). |
| Linker | | **GC/1.3.2** | | Low. Not tested; it is the natural pairing and what Melee uses. |

For `configure.py`: `GC/1.3.2` for HSD and Konami code, `GC/1.2.5n` for the Dolphin SDK, `GC/1.3` for the prebuilt Metrowerks libraries (MSL, TRK, runtime), linker `GC/1.3.2`. Concrete settings are in section 6.

A plausible reading of this: the SDK libraries came from Nintendo built with an older compiler; MSL, TRK and the PPC runtime shipped prebuilt in the CodeWarrior package; the game and HSD were built by the developers with the then-current 1.3.2 release.

## 2. Method

1. Compiled with Melee's own cflags (`-nowraplines -cwd source -proc gekko -fp hardware -align powerpc -nosyspath -fp_contract on -multibyte -enum int -nodefaults -str reuse -O4,p -inline auto`, plus `-use_lmw_stmw on -str pool,readonly -common off` for libc, `-fp_contract off` for the SDK), changing only the compiler version or the one flag under test.
2. Disassembled `main.dol` with capstone, using dtk's `symbols.txt` for function boundaries. For every function in each compiled Melee object, searched the DOL for the best match by size and instruction-sequence similarity. Relocated operands (branch targets, `lis`/`addi` halves, small-data offsets) were masked using the compiled object's relocation table, since the DOL has no relocations to compare.
3. Match tiers:
   - **exact**: every instruction word identical after masking relocated operands.
   - **assert-line**: exact except for the line-number constant loaded for an `__assert` call (HSD's source revision differs from Melee's, see section 4).
   - **structural**: as above, additionally tolerating differences only in `addi`/`li` immediates with identical registers (string-pool offsets, constants).
   Counts are for comparing compilers with each other, not a coverage claim: tiny functions can match by coincidence, and many original functions differ from Melee's at the source level.
4. For the game code there is no reference source. Ran m2c (mechanical decompilation) on every game function of 0x10 to 0x300 bytes (942 functions; 584 produced C that compiles), compiled that C with each compiler and flag set, and counted exact matches against the original. This is a blunt but source-free test: mechanical C reproduces only straightforward functions, but the exact-match count per configuration is a usable score. A few functions were also rewritten by hand.
5. Compared compilers with each other over large corpora (all 913 Melee game files, 74 sysdolphin files, 148 SDK files, MSL, TRK, runtime) to find the few constructs where adjacent versions differ, then looked for those constructs in the DOL.

## 3. Evidence

### 3.1 HSD (sysdolphin): GC/1.3.2

Corpus: the 35 Melee sysdolphin files that exist in the DOL (781 functions compiled), flags `-O4,p -inline auto`.

| Compiler | exact | + assert-line | structural (functions of 0x20 bytes or more) |
|---|---|---|---|
| GC/1.2.5n (Melee's own compiler) | 73 | 0 | 18 |
| GC/1.3 | 252 | 100 | 306 |
| GC/1.3.2 | 270 | 103 | 327 |
| GC/1.3.2r | 270 | 103 | 327 |
| GC/2.0 | 270 | 103 | 327 |
| GC/2.0p1 | 255 | 101 | 309 |
| GC/2.5, 2.6, 2.7 | 269 | 103 | 326 |

The exact and assert-line columns count every function including tiny ones; the structural column counts only functions of 0x20 bytes or more.

What separates the versions:

- **Older than 1.3 is out.** 1.2.5n (Melee's compiler) saves the link register before allocating the stack frame; every function in HSD and in all game code allocates the frame first. The match count collapses.
- **1.3 vs 1.3.2.** 22 functions match under 1.3.2 but not 1.3; one the other way round (the inlining anomaly below). Two visible causes. (a) 1.3.2 inlines more: for example `CObjForeachAnim`, `LObjForeachAnim` and `JObjForeachAnim` (aobj.c; originals at `0x8006A18C`, `0x8006A86C`, `0x8006B4F8`, sizes 0x6E0, 0x6EC, 0x358) are exact under 1.3.2 while 1.3 builds 0x168, 0x174 and 0x3FC bytes; `_hsdClassInfoInit` (`0x80087640`) is 0x9C bytes under 1.3.2 and 0x84 under 1.3. (b) Copying a base pointer into an argument register is emitted as an add-immediate-zero by 1.3.2 and as a plain register move by 1.3; the original uses the 1.3.2 form (shadow.c `HSD_ShadowSetSize` and texpdag.c `HSD_TExpMakeDag`).
- **1.3.2 vs 2.0.** Only 3 of 781 functions compile differently, and the original agrees with 1.3.2 on the decisive one. In `drawShapeAnim` (pobj.c; original at `0x80074440`, 0x73C bytes) a float-to-int cast is clamped against zero in two places. 1.3.2 emits a long carry-propagating sequence for that; 2.0 and later emit a two-instruction shift-and-mask. The original has the long form in both places. (The other two differing functions, `splArcLengthPolynomial` and `make_full_dependancy_mtx`, have no counterpart close enough to compare.)
- **2.0 vs 2.5.** Only `HSD_SetMaterialColor` differs (original at `0x800675CC`, 0x40 bytes): exact under 1.3.2, 1.3.2r and 2.0; 2.5, 2.6 and 2.7 schedule the frame allocation later (13 of 16 words match).
- **2.0p1** loses 18 functions that 2.0 matches.
- **1.3.2 vs 1.3.2r** produce byte-identical code for the whole corpus.

Flag variants, all GC/1.3.2, same corpus (structural total; baseline 327):

| Variant | structural | | Variant | structural |
|---|---|---|---|---|
| `-O4,s` | 265 | | `-inline deferred` | 234 |
| `-O3,p` | 35 | | `-inline noauto` or `on` | 234 |
| `-fp_contract off` | 319 | | `-inline off` | 232 |
| `-use_lmw_stmw on` | 298 | | `-inline deferred,auto` | 287 |
| `-str pool` | 187 | | `-inline auto,level=1` | 288 |
| `-sdata 0 -sdata2 0` | 144 | | `-char signed` or `unsigned` | 327 (no change) |

So HSD uses exactly Melee's flags. The binary agrees: HSD calls the out-of-line `_savegpr`/`_restgpr` helpers (79 functions) and uses r13/r2 small-data addressing (306 of 518 functions), neither of which the game code does.

One residual anomaly (open question 1). In `drawShapeAnim` the original calls its three `get_shape_*_xyz` helpers out of line, while 1.3.2 with `-inline auto` inlines them (0x20F0 bytes). Compiling Melee's source with those helpers kept out of line gives an instruction-for-instruction identical function (463 words) except six words that differ only in string-pool offsets and assert line numbers. Every other pobj.c function behaves as under 1.3.2 `auto` (for example `HSD_PObjResolveRefsAll` has `resolveEnvelope` inlined, matching 1.3.2 and not 1.3). So this looks like a per-function source or pragma difference, not a different compiler.

### 3.2 Game code, regions A and D: GC/1.3.2 with game-specific flags

Facts from the binary (function counts):

| Property | A (150 funcs) | D (965) | HSD (518) | B (912) | E (48) | F (96) |
|---|---|---|---|---|---|---|
| Functions using small data (r13/r2) | 0 | 0 | 306 | 389 | 7 | 19 |
| Functions with `stmw`/`lmw` | 63 | 202 | 1 | 84 | 18 | 26 |
| Functions calling `_savegpr`/`_restgpr` | 0 | 3 | 79 | 1 | 0 | 0 |
| Old-style prologue (LR saved before frame allocation), including scheduling variants | 0 | 1 | 0 | 340 | 42 | 7 |
| Paired-single load/store instructions | 254 | 489 | 190 | 331 | 0 | 1152 |

So the game code is built without small data (globals and float constants are reached through absolute `lis`/`addi`; the float constants sit in `.rodata`), with `-use_lmw_stmw on`, and with `-proc gekko` (paired-single loads and stores copy 8-byte float pairs).

Compiler version (584 compilable m2c-derived functions; flags `-O4,p -inline auto -use_lmw_stmw on -sdata 0 -sdata2 0`; exact matches out of 584):

| Compiler | exact |
|---|---|
| GC/1.2.5n | 48 |
| GC/1.3, 1.3.2, 2.0, 2.0p1, 2.5, 2.6, 2.7 | 136 each (the same functions) |
| GC/3.0a3 | 61 |

So the game code belongs to the 1.3-to-2.7 family. Four small hand-written functions (one-bit bitfield store with a range check, a branch-free "x == 1 ? 0 : x" select, a six-register stmw/lmw wrapper, and a fused multiply-add expression) matched exactly under 1.3 through 2.7. The bitfield store and the select fail under 1.2.5n; the bitfield store (and a float-compare function that otherwise matches everything below 3.0) fail under 3.0a.

1.3 versus 1.3.2 in game code: for a read-modify-write of a 32-bit field with a constant mask, 1.3 loads the mask into a register and uses a register `and`/`or`; 1.3.2 and later fold it into a single rotate-and-mask or `oris`/`ori`. Over Melee's 913 game files, "load, register-and, store" occurs 102 times under 1.3 and once under 1.3.2, 2.0 and 2.5; "load, rotate-and-mask, store" occurs 10 times under 1.3 and 133 times under 1.3.2/2.0/2.5. In the DOL's game code (A plus D) the register-and form occurs 0 times and the rotate-and-mask form 103 times: the 1.3.2 pattern. 1.3 is therefore ruled out for game code.

1.3.2 versus 2.0 and later in game code could not be separated. Across Melee's 913 game files only 12 functions compile differently between 1.3.2 and 2.0 (operand order of compares against large constants, a bit-negation idiom, operand order of 64-bit equality tests, a few scheduling swaps) and only 16 between 2.0 and 2.5 (scheduling and register choice). None of those constructs could be located in the DOL's game code, and all 584 m2c-derived functions are bit-identical across 1.3.2, 2.0, 2.5, 2.6 and 2.7. The tiebreaker is project consistency: the same binary's HSD is provably 1.3.2, and the scheduling/idiom changes that separate later versions were never observed in the game code.

Flag variants for game code (m2c-derived corpus, GC/1.3.2, baseline 136 exact):

| Variant | exact |
|---|---|
| `-O4,p -inline auto -use_lmw_stmw on -sdata 0 -sdata2 0` | 136 |
| `-O4,s` | 113 |
| `-O3,p` | 71 |
| small data enabled (no `-sdata 0 -sdata2 0`) | 67 |
| `-use_lmw_stmw` off | 134 (the two stmw/lmw functions fail) |
| `-fp_contract off` | 136 on this set (no function in it uses fused multiply-add), but the hand-written fused multiply-add function matches only with contraction on |
| `-inline off`, `deferred` or `auto` | 136 (the test files hold one function each, so the setting cannot be observed) |

### 3.3 Dolphin SDK: GC/1.2.5n

Compiled all 148 files of Melee's `libs/dolphin/src` with Melee's DolphinLib flags and matched against regions B and E (1,446 functions of 0x20 bytes or more).

| Compiler | exact |
|---|---|
| GC/1.1, GC/1.2.5 | 368 |
| **GC/1.2.5n** | **545** |
| GC/1.3 | 68 |
| GC/1.3.2, 2.0, 2.5 | 64 |

The `n` patch (scheduler fix for code motion past the stack-pointer restore) accounts for 177 more functions than plain 1.2.5. By library, 1.2.5n exact matches (of the Melee functions compiled, which include libraries not linked into this game): OS 138 of 275, GX 113 of 248, CARD 67 of 104, dvd/dvdlow/dvdfs 41, 18 and 11, AX 29 of 59, PAD 18, VI 17, MTX 13, AI 12 of 13, DSP 11 of 15. Flag variants on 1.2.5n: `-fp_contract off` 545 vs `on` 540; `-O4,s` 325; `-inline deferred` 400; `-inline off` 420; `-inline noauto` 422; `-O3,p` 105; `-use_lmw_stmw on` 545 (no effect). Melee's DolphinLib flags are right.

Layout: old-style-prologue code (the 1.2.5n signature) runs from `0x8003021C` to about `0x80051700`, again in the debug stubs `0x80063198`-`0x800638CC`, and in E.

### 3.4 MSL, MetroTRK, runtime: GC/1.3

Code with the new prologue starts again at about `0x80052178` and runs to about `0x80063134` (174 functions). Compiling Melee's MSL (23 files), TRK (20) and Runtime (7) with Melee's libc/TRK/runtime flags (functions of 0x20 bytes or more):

| Corpus | 1.1, 1.2.5, 1.2.5n | 1.3 | 1.3.2, 2.0 |
|---|---|---|---|
| MSL (50 functions) | 6 | 17 (19 with `-char signed`) | 13 |
| TRK (83), Melee's TRK flags | 14 | 33 | 32 |
| TRK (83), same but `-inline auto` instead of `on,noauto` | 11 (1.1p1), 14 (1.2.5n) | 50 | 49 |
| Runtime (19) | 6 | 12 | 12 |

- TRK needs `-inline auto` (Melee uses `on,noauto`) and `-sdata 0 -sdata2 0` (27 exact without it, 50 with); `-pool off`, `-rostr` and `-use_lmw_stmw` make no difference on this corpus.
- Four `__copy_longs_*` functions in MSL `mem_funcs.c`, TRK's `TRK_fill_mem`, and the `sin`/`cos` helpers in `trigf.c` match only under 1.3 (1.3.2 folds a constant mask differently and inlines differently).
- `printf.c` (`long2str`, `longlong2str`, `round_decimal`) matches only when characters compare as signed. Plain `char` is unsigned by default in 1.3 and signed in 1.3.2, so under 1.3 the `-char signed` flag is needed (this lifts MSL from 17 to 19).
- Everything else (ctype, mem, rand, `Gecko_ExceptionPPC`, `__init_cpp_exceptions`, `global_destructor_chain`, `__mod2u`, most of TRK) is identical on 1.3 and 1.3.2.

Caveat: Melee's MSL is an older revision than this game's, so many functions differ at source level and a per-library compiler cannot be proven. 1.3 is the best single configuration; override per object if one matches better with 1.3.2.

### 3.5 Sound driver F

Not testable directly (no reference source). Indirect evidence: frame-first prologues (54 of 96 functions, 7 old-style), no register-and read-modify-write forms but 18 rotate-and-mask ones (the 1.3.2 pattern from 3.2), small data in use (19 functions), 2,376 paired-single arithmetic instructions (hand-written or intrinsic DSP-style math), and exception tables. Treat as GC/1.3.2 with default small data until a function-level match says otherwise.

## 4. Differences between this HSD revision and Melee's

The file order is identical to Melee's (dobj, tobj, state, tev, mobj, aobj, lobj, cobj, fobj, pobj, jobj, displayfunc, initialize, video, pad code, spline, mtx, util, objalloc, robj, id, wobj, fog, perf, list, object, memory, shadow, archive, random, bytecode, class, hash, texp, texpdag). Of 781 Melee functions compiled, 373 (48%) match exactly or exactly-but-for-assert-line and 52 more are 90 to 99% similar. Not linked (no matches beyond a few tiny coincidental ones): the GObj family, particle/generator/psdisp, synth/axdriver/sobj/sis, card, debug console, devcom, crypt, leak and the `hsd_3xxx` stubs. The roughly 7 KB between video.c and spline.c (`0x8007D040`-`0x8007ECFF`, 11 functions) is plausibly HSD's pad/rumble code in a different revision; it does not match Melee's controller.c/rumble.c.

Observed revision differences:

- **Assert line numbers differ in every file** (a different source revision of the same files). Melee line to original line: dobj.c 312 to 319, 378 to 385, 525 to 532 (+7); tobj.c 574 to 585, 680 to 691, 1191 to 1202 (+11); tev.c 656 to 721, 1010 to 1075 (+65); cobj.c 661 to 700, 733 to 772 (+39); initialize.c 265 to 244 (-21); pobj.c 1102 to 1082, 1145 to 1125 (-20); lobj.c 1610 to 1599 (-11); texp.c +1 and +2. The offsets are not constant inside a file, so lines were added and removed in several places.
- **Struct layout and signature changes.** `HSD_VISetUserPreRetraceCallback` stores its field at +0x1DC (Melee +0x1D8); `HSD_LObjSetup` tests flag mask 0x14 where Melee tests 0x4; `HSD_StateSetColorUpdate`, `SetAlphaUpdate`, `SetZCompLoc` and `SetDither` compare an unsigned value where Melee's compare signed.
- **Different function content or function set.** dobj.c has about 12 functions in the original against 27 in Melee (the flag accessors and some animation helpers are absent or inlined); `TObjLoad` is 0x128 bytes (Melee 0x120); `CObjLoad` 0x22C (Melee 0x230); texpdag.c is rearranged (`HSD_TExpMakeDag` 0x4B0 vs 0x4A8, `SimplifyThis` 0x840 vs 0x7EC).
- **One inlining anomaly** (`drawShapeAnim`, 3.1).
- Asserts are compiled in, as in Melee (`HSD_ASSERT` expands to a real `__assert` call with file name and condition strings).

## 5. Falsebound address to Melee function mapping

Established by byte-level match with relocations masked. "exact" is identical after masking; "exact except assert line" differs only in the assert line number; "placed by file order" means several Melee functions have identical code and the position was assigned from the file order. Small wrapper functions are matched by instruction shape only, so entries of 0x20 to 0x40 bytes are less certain (callee identity is not verified). 17 functions whose identical-shaped code is claimed by more than one Melee function were left out.

First, the extent of each file as seen from functions that reference the file's `__FILE__` string (a lower bound, true extents are slightly wider) or, where there are none, from exact matches:

| Melee file | Falsebound extent (assert-referencing functions; exact matches if none) | exact-matched functions | assert-referencing functions |
|---|---|---|---|
| dobj.c | 0x80063D34 to 0x80063F50 | 4 | 3 |
| tobj.c | 0x80064350 to 0x80066DB8 | 21 | 21 |
| state.c | 0x80067288 to 0x80067A54 | 8 | 0 |
| tev.c | 0x8006836C to 0x8006867C | 12 | 4 |
| mobj.c | 0x80068B3C to 0x80069A48 | 13 | 7 |
| aobj.c | 0x8006A0EC to 0x8006B850 | 5 | 3 |
| lobj.c | 0x8006C970 to 0x8006E374 | 15 | 7 |
| cobj.c | 0x8006EF0C to 0x80070F1C | 19 | 17 |
| fobj.c | 0x80071444 to 0x80072E80 | 7 | 3 |
| pobj.c | 0x80073058 to 0x80075428 | 7 | 10 |
| jobj.c | 0x800763D0 to 0x80079FE8 | 14 | 10 |
| displayfunc.c | 0x8007B054 to 0x8007B154 | 11 | 2 |
| initialize.c | 0x8007BA54 to 0x8007C0B8 | 4 | 3 |
| video.c | 0x8007C398 to 0x8007CC3C | 6 | 3 |
| spline.c | 0x8007ED00 to 0x8007F6F8 | 3 | 0 |
| mtx.c | 0x8008054C to 0x800805CC | 3 | 2 |
| util.c | 0x800807D8 to 0x800807D8 | 3 | 1 |
| objalloc.c | 0x80080894 to 0x80080C70 | 4 | 2 |
| robj.c | 0x80080F94 to 0x80082B68 | 15 | 11 |
| id.c | 0x80082CB0 to 0x80082CB0 | 3 | 1 |
| wobj.c | 0x80082F7C to 0x80083628 | 12 | 3 |
| fog.c | 0x800837A0 to 0x80083B78 | 4 | 3 |
| perf.c | 0x80083F7C to 0x80083F7C | 1 | 1 |
| list.c | 0x8008401C to 0x800841E8 | 4 | 5 |
| object.c | 0x80084288 to 0x80084288 | 1 | 0 |
| memory.c | 0x80084300 to 0x80084300 | 2 | 1 |
| shadow.c | 0x80084594 to 0x80085448 | 12 | 11 |
| archive.c | 0x800858C8 to 0x800858C8 | 1 | 0 |
| random.c | 0x8008596C to 0x800859F4 | 3 | 0 |
| bytecode.c | 0x80085A30 to 0x80085A30 | 0 | 1 |
| class.c | 0x80086FF8 to 0x800870E0 | 9 | 2 |
| hash.c | 0x80087884 to 0x80087884 | 0 | 1 |
| texp.c | 0x80087FC4 to 0x8008A854 | 5 | 14 |
| texpdag.c | 0x8008B35C to 0x8008B80C | 1 | 2 |

Function mapping (271 entries):

**dobj.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80063D34` | 0x110 | `DObjLoad` | exact except assert line |
| `0x80063E44` | 0x98 | `HSD_DObjLoadDesc` | exact except assert line |
| `0x80063EDC` | 0x74 | `HSD_DObjRemoveAll` | exact, placed by file order |
| `0x80063F50` | 0x5C | `HSD_DObjAlloc` | exact except assert line, placed by file order |
| `0x80063FAC` | 0x6C | `HSD_DObjResolveRefsAll` | exact |
| `0x800640D8` | 0x5C | `DObjRelease` | exact |
| `0x80064134` | 0x48 | `DObjAmnesia` | exact, placed by file order |

**tobj.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80064838` | 0x98 | `HSD_TObjLoadDesc` | exact except assert line |
| `0x800648D0` | 0x4C | `HSD_TlutLoadDesc` | exact |
| `0x8006491C` | 0x4C | `HSD_TObjTevLoadDesc` | exact |
| `0x80064968` | 0x3C | `_HSD_TObjGetCurrentByType` | exact |
| `0x800649A4` | 0x94 | `HSD_TexMapID2PTTexMtx` | exact except assert line |
| `0x80064C0C` | 0x2E8 | `TObjSetupMtx` | exact except assert line |
| `0x80064EF4` | 0x290 | `HSD_TObjSetupTextureCoordGen` | exact |
| `0x80065184` | 0x120 | `HSD_TObjSetupVolatileTev` | exact |
| `0x800652A4` | 0x8C8 | `MakeColorGenTExp` | exact except assert line |
| `0x800661D4` | 0x260 | `HSD_TObjAssignResources` | exact except assert line |
| `0x80066710` | 0x94 | `HSD_TGTex2Index` | exact except assert line |
| `0x800667A4` | 0x88 | `HSD_TexCoordID2TexGenSrc` | exact except assert line |
| `0x8006682C` | 0x90 | `HSD_TexCoord2Index` | exact except assert line, placed by file order |
| `0x800668BC` | 0x90 | `HSD_Index2TexCoord` | exact except assert line, placed by file order |
| `0x8006694C` | 0xB0 | `HSD_TexMtx2Index` | exact except assert line |
| `0x800669FC` | 0xBC | `HSD_Index2TexMtx` | exact except assert line |
| `0x80066AB8` | 0x90 | `HSD_Index2TexMap` | exact except assert line, placed by file order |
| `0x80066B48` | 0x90 | `HSD_TexMap2Index` | exact except assert line, placed by file order |
| `0x80066BD8` | 0x74 | `HSD_TObjRemoveAll` | exact |
| `0x80066C4C` | 0x5C | `HSD_TObjAlloc` | exact except assert line, placed by file order |
| `0x80066CA8` | 0x34 | `HSD_TObjFree` | exact |
| `0x80066CDC` | 0x58 | `HSD_TlutAlloc` | exact except assert line |
| `0x80066D34` | 0x2C | `HSD_TlutRemove` | exact |
| `0x80066D60` | 0x58 | `HSD_TObjTevAlloc` | exact except assert line |
| `0x80066DB8` | 0x58 | `HSD_ImageDescAlloc` | exact except assert line |
| `0x80066E8C` | 0xBC | `TObjRelease` | exact |
| `0x80066F48` | 0x60 | `TObjAmnesia` | exact, placed by file order |

**state.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80067288` | 0x174 | `HSD_SetupPEMode` | exact |
| `0x800673FC` | 0x1D0 | `HSD_SetupRenderModeWithCustomPE` | exact |
| `0x800675CC` | 0x40 | `HSD_SetMaterialColor` | exact |
| `0x8006761C` | 0x3C | `HSD_StateSetCullMode` | exact |
| `0x80067658` | 0xA0 | `HSD_StateSetBlendMode` | exact |
| `0x80067788` | 0xB0 | `HSD_StateSetAlphaCompare` | exact |
| `0x800679FC` | 0x58 | `_HSD_StateInvalidateRenderMode` | exact |
| `0x80067A54` | 0x60 | `HSD_StateInvalidate` | exact |

**tev.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80067AB4` | 0x5C | `HSD_RenderInitAllocData` | exact |
| `0x80067B10` | 0x3A4 | `HSD_SetupChannel` | exact |
| `0x80068068` | 0x30 | `HSD_StateRegisterTexGen` | exact |
| `0x80068098` | 0x30 | `HSD_StateSetNumTexGens` | exact, placed by file order |
| `0x800680DC` | 0x2C | `HSD_StateAssignTev` | exact |
| `0x80068108` | 0x30 | `HSD_StateSetNumTevStages` | exact, placed by file order |
| `0x80068138` | 0xF8 | `HSD_SetupTevStage` | exact |
| `0x80068230` | 0x13C | `HSD_SetupTevStageAll` | exact |
| `0x8006836C` | 0xB0 | `HSD_Channel2Num` | exact except assert line |
| `0x8006841C` | 0xD0 | `HSD_Index2TevStage` | exact except assert line |
| `0x800684EC` | 0xD0 | `HSD_TevStage2Num` | exact except assert line |
| `0x8006867C` | 0xC8 | `HSD_TexCoordID2Num` | exact except assert line |
| `0x80068744` | 0x58 | `_HSD_StateInvalidateColorChannel` | exact |
| `0x800687A8` | 0x20 | `_HSD_StateInvalidateTevRegister` | exact |

**mobj.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x800687DC` | 0x68 | `HSD_MObjAddAnim` | exact |
| `0x80068844` | 0x210 | `MObjUpdateFunc` | exact |
| `0x80068A9C` | 0xA0 | `MObjLoad` | exact |
| `0x80068BAC` | 0xA0 | `HSD_MObjLoadDesc` | exact except assert line |
| `0x80069618` | 0x120 | `HSD_MObjCompileTev` | exact |
| `0x80069738` | 0x78 | `MObjSetupTev` | exact except assert line |
| `0x800697B0` | 0x144 | `HSD_MObjSetup` | exact |
| `0x800698F4` | 0x24 | `HSD_MObjUnset` | exact |
| `0x8006993C` | 0x50 | `HSD_MObjRemove` | exact |
| `0x8006998C` | 0x5C | `HSD_MObjAlloc` | exact except assert line, placed by file order |
| `0x800699E8` | 0x60 | `HSD_MaterialAlloc` | exact except assert line |
| `0x80069A48` | 0x64 | `HSD_MObjAddShadowTexture` | exact except assert line |
| `0x80069AAC` | 0x64 | `HSD_MObjDeleteShadowTexture` | exact |
| `0x80069B10` | 0x9C | `MObjRelease` | exact |
| `0x80069BAC` | 0x64 | `MObjAmnesia` | exact, placed by file order |

**aobj.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80069D00` | 0x5C | `HSD_AObjInvokeCallBacks` | exact |
| `0x80069D5C` | 0x40 | `HSD_AObjReqAnim` | exact |
| `0x8006A07C` | 0x70 | `HSD_AObjRemove` | exact |
| `0x8006A0EC` | 0x6C | `HSD_AObjAlloc` | exact |
| `0x8006A158` | 0x34 | `HSD_AObjFree` | exact, placed by file order |
| `0x8006B4F8` | 0x358 | `JObjForeachAnim` | exact |

**lobj.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x8006C554` | 0x48 | `HSD_LObjGetActiveByID` | exact |
| `0x8006C59C` | 0x2C | `HSD_LObjGetActiveByIndex` | exact |
| `0x8006C970` | 0x148 | `HSD_LObjSetupSpecularInit` | exact except assert line |
| `0x8006D600` | 0x178 | `HSD_LObjDeleteCurrent` | exact |
| `0x8006D778` | 0x258 | `HSD_LObjDeleteCurrentAll` | exact |
| `0x8006DA04` | 0xEC | `HSD_LightID2Index` | exact except assert line |
| `0x8006DAF0` | 0x70 | `HSD_Index2LightID` | exact |
| `0x8006DB60` | 0x20C | `HSD_LObjRemoveAll` | exact |
| `0x8006DDD0` | 0x88 | `HSD_LObjSetPosition` | exact except assert line |
| `0x8006DE58` | 0x40 | `HSD_LObjGetPosition` | exact |
| `0x8006DE98` | 0x88 | `HSD_LObjSetInterest` | exact except assert line |
| `0x8006DF20` | 0x40 | `HSD_LObjGetInterest` | exact |
| `0x8006DF60` | 0x414 | `LObjLoad` | exact except assert line |
| `0x8006E374` | 0xF0 | `HSD_LObjLoadDesc` | exact except assert line |
| `0x8006E464` | 0x164 | `LObjRelease` | exact |
| `0x8006E5C8` | 0x60 | `LObjAmnesia` | exact, placed by file order |

**cobj.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x8006E6A8` | 0x58 | `HSD_CObjRemoveAnim` | exact |
| `0x8006E700` | 0x7C | `HSD_CObjAddAnim` | exact |
| `0x8006E77C` | 0x144 | `CObjUpdateFunc` | exact |
| `0x8006F410` | 0x24 | `HSD_CObjEndCurrent` | exact |
| `0x8006F434` | 0x40 | `HSD_CObjGetInterestWObj` | exact except assert line |
| `0x8006F474` | 0x40 | `HSD_CObjGetEyePositionWObj` | exact except assert line |
| `0x8006F4B4` | 0x6C | `HSD_CObjGetInterest` | exact except assert line, placed by file order |
| `0x8006F520` | 0x6C | `HSD_CObjSetInterest` | exact except assert line, placed by file order |
| `0x8006F58C` | 0x6C | `HSD_CObjGetEyePosition` | exact except assert line, placed by file order |
| `0x8006F5F8` | 0x6C | `HSD_CObjSetEyePosition` | exact except assert line, placed by file order |
| `0x8006F7B8` | 0x104 | `HSD_CObjGetEyeDistance` | exact except assert line |
| `0x800700FC` | 0x4C | `HSD_CObjMtxIsDirty` | exact |
| `0x80070148` | 0x34 | `HSD_CObjGetViewingMtx` | exact |
| `0x8007017C` | 0x64 | `HSD_CObjGetInvViewingMtxPtrDirect` | exact |
| `0x800706A0` | 0x20 | `HSD_CObjSetFov` | exact |
| `0x800706C0` | 0x20 | `HSD_CObjSetAspect` | exact |
| `0x800709E0` | 0x8C | `HSD_CObjSetViewport` | exact |
| `0x80070A6C` | 0x2C | `HSD_CObjSetViewportf` | exact |
| `0x80070ADC` | 0x24 | `HSD_CObjSetFrustum` | exact |
| `0x80070B00` | 0x24 | `HSD_CObjSetOrtho` | exact |
| `0x80070B5C` | 0x5C | `HSD_CObjAlloc` | exact except assert line, placed by file order |
| `0x80070DE4` | 0xC4 | `HSD_CObjLoadDesc` | exact except assert line |
| `0x80070EA8` | 0x74 | `CObjInit` | exact |
| `0x80070F1C` | 0x184 | `CObjRelease` | exact except assert line |
| `0x800710A0` | 0x60 | `CObjAmnesia` | exact, placed by file order |

**fobj.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x800711BC` | 0x28 | `HSD_FObjRemove` | exact |
| `0x800711E4` | 0x124 | `HSD_FObjRemoveAll` | exact |
| `0x80071308` | 0xA4 | `HSD_FObjReqAnimAll` | exact |
| `0x800713AC` | 0x98 | `HSD_FObjStopAnimAll` | exact |
| `0x80072BE8` | 0x70 | `HSD_FObjInterpretAnimAll` | exact |
| `0x80072C58` | 0x228 | `HSD_FObjLoadDesc` | exact |
| `0x80072E80` | 0x5C | `HSD_FObjAlloc` | exact |
| `0x80072EDC` | 0x2C | `HSD_FObjFree` | exact, placed by file order |

**pobj.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80072FB0` | 0x4C | `PObjUpdateFunc` | exact |
| `0x80073294` | 0x98 | `HSD_PObjLoadDesc` | exact except assert line |
| `0x8007332C` | 0x74 | `HSD_PObjRemoveAll` | exact, placed by file order |
| `0x800733A0` | 0x5C | `HSD_PObjAlloc` | exact except assert line, placed by file order |
| `0x800735D0` | 0x2C | `HSD_ClearVtxDesc` | exact |
| `0x800735FC` | 0x38C | `get_shape_vertex_xyz` | exact except assert line |
| `0x80073988` | 0x38C | `get_shape_normal_xyz` | exact except assert line |
| `0x8007411C` | 0x324 | `interpretShapeAnimDisplayList` | exact |
| `0x80075428` | 0x2E0 | `HSD_PObjDisp` | exact except assert line |

**jobj.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80075998` | 0x12C | `HSD_JObjCheckDepend` | exact except assert line |
| `0x80075B8C` | 0x2D0 | `HSD_JObjMakeMatrix` | exact except assert line |
| `0x80075E5C` | 0x58 | `JObjSortAnim` | exact |
| `0x80075EB4` | 0x140 | `HSD_JObjAddAnim` | exact |
| `0x80075FF4` | 0x3DC | `HSD_JObjAddAnimAll` | exact |
| `0x800771C0` | 0x3C | `HSD_JObjAnimAll` | exact |
| `0x800778E8` | 0x238 | `JObjLoad` | exact except assert line |
| `0x80077B20` | 0xA8 | `HSD_JObjLoadJoint` | exact except assert line |
| `0x80078060` | 0x148 | `HSD_JObjUnref` | exact |
| `0x800781A8` | 0xA8 | `HSD_JObjUnrefThis` | exact |
| `0x8007839C` | 0x9C | `HSD_JObjSetFlags` | exact except assert line |
| `0x80078710` | 0x9C | `HSD_JObjClearFlags` | exact except assert line |
| `0x80078A88` | 0x5C | `HSD_JObjAlloc` | exact except assert line, placed by file order |
| `0x80079F84` | 0x64 | `JObjInit` | exact |
| `0x8007A4BC` | 0x98 | `JObjRelease` | exact |
| `0x8007A554` | 0x64 | `JObjAmnesia` | exact, placed by file order |

**displayfunc.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x8007A6A4` | 0x23C | `mkVBillBoardMtx` | exact |
| `0x8007A8E0` | 0x2D4 | `mkHBillBoardMtx` | exact |
| `0x8007ABB4` | 0x2B8 | `mkBillBoardMtx` | exact |
| `0x8007B054` | 0x100 | `HSD_JObjMakePositionMtx` | exact |
| `0x8007B154` | 0x10C | `_HSD_mkEnvelopeModelNodeMtx` | exact |
| `0x8007B260` | 0xD0 | `HSD_JObjDispSub` | exact |
| `0x8007B330` | 0x208 | `HSD_JObjDispDObj` | exact except assert line |
| `0x8007B6A4` | 0x50 | `_HSD_ZListSort` | exact |
| `0x8007B6F4` | 0xC8 | `_HSD_ZListDisp` | exact |
| `0x8007B7BC` | 0xA0 | `_HSD_ZListClear` | exact |
| `0x8007B85C` | 0xAC | `HSD_JObjDisp` | exact |

**initialize.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x8007BA54` | 0x240 | `HSD_AllocateXFB` | exact except assert line |
| `0x8007BC94` | 0xC4 | `HSD_AllocateFifo` | exact except assert line |
| `0x8007BD58` | 0xAC | `HSD_GXInit` | exact |
| `0x8007C114` | 0x44 | `HSD_ObjInit` | exact |

**video.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x8007C344` | 0x54 | `HSD_VISetUserPostRetraceCallback` | exact |
| `0x8007C398` | 0x270 | `HSD_VIPreRetraceCB` | exact |
| `0x8007C608` | 0x20C | `HSD_VIPostRetraceCB` | exact |
| `0x8007C814` | 0x44 | `HSD_VIGXDrawDoneCB` | exact |
| `0x8007C868` | 0x258 | `HSD_VICopyEFB2XFBPtr` | exact |
| `0x8007CE18` | 0x228 | `HSD_VIInit` | exact |

**spline.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x8007ED00` | 0x60 | `splGetHelmite` | exact |
| `0x8007ED60` | 0x490 | `splGetSplinePoint` | exact |
| `0x8007F6F8` | 0x48 | `splArcLengthPoint` | exact |

**mtx.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x8007FEAC` | 0x198 | `HSD_MtxGetScale` | exact |
| `0x80080378` | 0x110 | `HSD_MtxSRTQuat` | exact |
| `0x80080488` | 0xC4 | `HSD_MtxScaledAdd` | exact |
| `0x8008054C` | 0x4C | `HSD_VecAlloc` | exact except assert line, placed by file order |
| `0x80080598` | 0x34 | `HSD_VecFree` | exact, placed by file order |
| `0x800805CC` | 0x4C | `HSD_MtxAlloc` | exact except assert line, placed by file order |
| `0x80080618` | 0x34 | `HSD_MtxFree` | exact, placed by file order |
| `0x8008064C` | 0x30 | `HSD_VecInitAllocData` | exact, placed by file order |
| `0x8008067C` | 0x30 | `HSD_MtxInitAllocData` | exact, placed by file order |

**util.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x800806AC` | 0x6C | `HSD_MulColor` | exact |
| `0x80080718` | 0xC0 | `HSD_GetNbBits` | exact |
| `0x800807D8` | 0xA0 | `HSD_Index2PosNrmMtx` | exact |

**objalloc.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80080894` | 0x25C | `HSD_ObjAllocAddFree` | exact |
| `0x80080AF0` | 0x158 | `HSD_ObjAlloc` | exact |
| `0x80080C48` | 0x28 | `HSD_ObjFree` | exact |
| `0x80080C70` | 0xE0 | `HSD_ObjAllocInit` | exact |

**robj.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80080D94` | 0x58 | `HSD_RObjGetByType` | exact |
| `0x80080DEC` | 0x44 | `RObjUpdateFunc` | exact |
| `0x80080E30` | 0x68 | `HSD_RObjAnimAll` | exact |
| `0x80080E98` | 0x6C | `HSD_RObjRemoveAnimAll` | exact |
| `0x80080F04` | 0x90 | `HSD_RObjAddAnimAll` | exact |
| `0x80080F94` | 0x1B4 | `HSD_RObjGetGlobalPosition` | exact except assert line |
| `0x80081730` | 0x208 | `resolveLimits` | exact except assert line |
| `0x80081DBC` | 0x114 | `HSD_RObjResolveRefsAll` | exact except assert line |
| `0x80081ED0` | 0x474 | `HSD_RObjLoadDesc` | exact except assert line |
| `0x80082344` | 0x9C | `HSD_RObjRemoveAll` | exact |
| `0x800823E0` | 0x5C | `HSD_RObjAlloc` | exact except assert line |
| `0x8008243C` | 0x2C | `HSD_RObjFree` | exact, placed by file order |
| `0x8008290C` | 0x70 | `HSD_RvalueRemoveAll` | exact |
| `0x8008297C` | 0xF4 | `expLoadDesc` | exact except assert line |
| `0x80082A70` | 0xF8 | `bcexpLoadDesc` | exact except assert line |
| `0x80082B68` | 0xE8 | `HSD_RvalueResolveRefsAll` | exact except assert line |

**id.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80082CB0` | 0xEC | `HSD_IDInsertToTable` | exact |
| `0x80082D9C` | 0xAC | `HSD_IDRemoveByIDFromTable` | exact |
| `0x80082E48` | 0x88 | `HSD_IDGetDataFromTable` | exact |

**wobj.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80082ED0` | 0x44 | `HSD_WObjRemoveAnim` | exact |
| `0x80082F14` | 0x68 | `HSD_WObjAddAnim` | exact |
| `0x80082F7C` | 0x144 | `WObjUpdateFunc` | exact except assert line |
| `0x80083108` | 0x68 | `WObjLoad` | exact |
| `0x80083170` | 0x74 | `HSD_WObjInit` | exact |
| `0x800831E4` | 0x98 | `HSD_WObjLoadDesc` | exact except assert line |
| `0x8008327C` | 0x48 | `HSD_WObjSetPosition` | exact |
| `0x800832C4` | 0xD4 | `HSD_WObjSetPositionX` | exact except assert line |
| `0x80083398` | 0xD4 | `HSD_WObjSetPositionY` | exact except assert line |
| `0x8008346C` | 0xD4 | `HSD_WObjSetPositionZ` | exact except assert line |
| `0x80083540` | 0xE8 | `HSD_WObjGetPosition` | exact except assert line |
| `0x80083628` | 0x5C | `HSD_WObjAlloc` | exact except assert line, placed by file order |
| `0x80083684` | 0x54 | `WObjRelease` | exact |
| `0x800836D8` | 0x48 | `WObjAmnesia` | exact, placed by file order |

**fog.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80083A5C` | 0x90 | `HSD_FogLoadDesc` | exact except assert line |
| `0x80083AEC` | 0x8C | `HSD_FogInit` | exact |
| `0x80083B78` | 0x7C | `HSD_FogAdjLoadDesc` | exact except assert line |
| `0x80083E08` | 0xCC | `FogRelease` | exact |

**perf.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80083F7C` | 0x5C | `HSD_PerfCountEnvelopeBlending` | exact |

**list.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x8008401C` | 0x5C | `HSD_SListAlloc` | exact |
| `0x80084078` | 0x80 | `HSD_SListAllocAndAppend` | exact, placed by file order |
| `0x800840F8` | 0x80 | `HSD_SListAllocAndPrepend` | exact, placed by file order |
| `0x80084178` | 0x70 | `HSD_SListAppendList` | exact |
| `0x800841E8` | 0x50 | `HSD_SListPrependList` | exact |
| `0x80084238` | 0x50 | `HSD_SListRemove` | exact |

**object.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80084288` | 0x44 | `ObjInfoInit` | exact |

**memory.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x800842CC` | 0x34 | `HSD_Free` | exact |
| `0x80084300` | 0x60 | `HSD_MemAlloc` | exact |

**shadow.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80084390` | 0xFC | `HSD_ShadowAlloc` | exact |
| `0x8008448C` | 0x108 | `HSD_ShadowRemove` | exact |
| `0x80084594` | 0x70 | `HSD_ShadowInit` | exact |
| `0x80084604` | 0x160 | `HSD_ShadowSetSize` | exact |
| `0x80084764` | 0x2C8 | `HSD_ShadowStartRender` | exact |
| `0x80084A2C` | 0x198 | `HSD_ShadowEndRender` | exact |
| `0x80084D04` | 0x1C8 | `HSD_ShadowSetActive` | exact |
| `0x80084ECC` | 0xAC | `HSD_ShadowAddObject` | exact |
| `0x80084F78` | 0x94 | `HSD_ShadowDeleteObject` | exact |
| `0x8008500C` | 0x110 | `makeMatrix` | exact |
| `0x80085300` | 0xE0 | `HSD_ViewingRectInit` | exact |
| `0x800853E0` | 0x68 | `HSD_ViewingRectCheck` | exact |

**archive.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x800858C8` | 0xA4 | `HSD_ArchiveGetPublicAddress` | exact |

**random.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x8008596C` | 0x30 | `HSD_Rand` | exact |
| `0x8008599C` | 0x58 | `HSD_Randf` | exact |
| `0x800859F4` | 0x3C | `HSD_Randi` | exact |

**class.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80086FF8` | 0xE8 | `hsdInitClassInfo` | exact |
| `0x8008732C` | 0x1C0 | `hsdAllocMemPiece` | exact |
| `0x800874EC` | 0x58 | `hsdFreeMemPiece` | exact |
| `0x80087544` | 0x58 | `_hsdClassAlloc` | exact |
| `0x800875A8` | 0x6C | `_hsdClassDestroy` | exact |
| `0x80087614` | 0x2C | `_hsdClassAmnesia` | exact |
| `0x80087640` | 0x9C | `_hsdClassInfoInit` | exact |
| `0x800877A4` | 0xA0 | `hsdIsDescendantOf` | exact |
| `0x80087844` | 0x40 | `hsdSearchClassInfo` | exact |

**texp.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x80087984` | 0x3C | `HSD_TExpGetType` | exact |
| `0x800882E4` | 0xC0 | `HSD_TExpTev` | exact except assert line |
| `0x80088C4C` | 0x108 | `HSD_TExpColorIn` | exact except assert line, placed by file order |
| `0x8008914C` | 0x108 | `HSD_TExpAlphaIn` | exact except assert line, placed by file order |
| `0x80089254` | 0xC4 | `HSD_TExpOrder` | exact except assert line |
| `0x8008A7E8` | 0x6C | `HSD_TExpSetupTev` | exact |
| `0x8008AAFC` | 0x40 | `HSD_TExpFreeTevDesc` | exact |

**texpdag.c**

| Falsebound | Size | Melee function | Match |
|---|---|---|---|
| `0x8008B80C` | 0x368 | `HSD_TExpSchedule` | exact |

## 6. Recommended `configure.py` settings

dtk-template style. Compiler set: `config.compilers_tag = "20251118"` (any tag containing `GC/1.2.5n`, `GC/1.3` and `GC/1.3.2`).

The block below is shorthand (library name, `mw_version`, cflags), not literal `configure.py` code.

```python
config.linker_version = "GC/1.3.2"          # untested, see section 7

cflags_base = [
    "-nodefaults", "-proc gekko", "-align powerpc", "-enum int", "-fp hardware",
    "-Cpp_exceptions off", "-RTTI off", "-str reuse", "-fp_contract on",
    "-nowraplines", "-cwd source", "-nosyspath", "-multibyte",
    '-pragma "cats off"', '-pragma "warn_notinlined off"',
]

# HAL sysdolphin, 0x80063C10 - 0x8008F5A8
hsd:     mw_version "GC/1.3.2"; cflags = cflags_base + ["-O4,p", "-inline auto"]

# Konami game code, 0x80005BA0 - 0x800301B0 and 0x8008F5A8 - 0x800D7F68
game:    mw_version "GC/1.3.2"
         cflags = cflags_base + ["-O4,p", "-inline auto", "-use_lmw_stmw on", "-sdata 0", "-sdata2 0"]

# Dolphin SDK: old-style code in B, debug stubs 0x80063018 - 0x80063C10, and E
sdk:     mw_version "GC/1.2.5n"
         cflags = cflags_base + ["-O4,p", "-inline auto", "-fp_contract off"]

# MSL C library (frame-first code in B, about 0x80052178 - 0x80063134)
msl:     mw_version "GC/1.3"
         cflags = cflags_base + ["-O4,p", "-inline deferred,auto", "-char signed",
                                 "-use_lmw_stmw on", "-str pool,readonly", "-common off"]

# MetroTRK (same B range)
trk:     mw_version "GC/1.3"
         cflags = cflags_base + ["-O4,p", "-inline auto", "-use_lmw_stmw on", "-pool off",
                                 "-sdata 0", "-sdata2 0", "-rostr"]

# PPC runtime (Gecko_ExceptionPPC, __init_cpp_exceptions, global_destructor_chain, __mod2u ...)
runtime: mw_version "GC/1.3"
         cflags = cflags_base + ["-O4,p", "-inline auto", "-use_lmw_stmw on",
                                 "-str reuse,pool,readonly", "-common off"]

# Konami sound driver, 0x800DB000 - 0x800EAD00 (C++)
sound:   mw_version "GC/1.3.2"
         cflags = cflags_base + ["-O4,p", "-inline auto", "-Cpp_exceptions on"]
```

Notes for the build agent:

- Do not add `-DNDEBUG` to HSD: its asserts are live in the original. The game code has almost no strings, so asserts there were stripped or never existed.
- `-sym on`/`-sym dwarf` do not change code and are fine for objdiff.
- Per-object overrides will be needed: MSL `mem_funcs.c` and `trigf.c` and TRK `mem_TRK.c` only match under GC/1.3; `printf.c` matches under 1.3 with `-char signed` or under 1.3.2.
- Reasonable first HSD targets (many exact matches): `tobj.c`, `cobj.c`, `robj.c`, `texp.c`, `shadow.c`, `wobj.c`, `class.c`. Small, clean smoke-test files: `util.c`, `objalloc.c`, `list.c`, `memory.c`, `id.c`, `object.c`.
- `pobj.c` `drawShapeAnim` needs its helper functions kept out of line (3.1); expect special handling.

## 7. Open questions

1. `drawShapeAnim` (pobj.c), described in 3.1: the original does not inline the three `get_shape_*_xyz` helpers although 1.3.2 `-inline auto` does. Candidates: a no-inline pragma or attribute in the original source, a per-file inline flag, or a compiler build between 1.3 and 1.3.2 that is not in the zip (all other codegen evidence matches 1.3.2). It does not change the version conclusion but matters for matching that function.
2. The game-code compiler between 1.3.2 and 2.7 is inferred from project consistency, not proven. A game function containing a float-to-int cast clamped against zero, a bit-field negation, or a 64-bit compare against a constant would settle it; none was found among the functions checked.
3. `-char` for the game code is still unknown. `-inline` (off, region D) and `-str` (reuse,readonly) are settled, see the 2026-10-04 game-code addendum.
4. MSL, TRK and runtime reproduce partly as 1.3 and partly as 1.3.2 output; most likely they are prebuilt Metrowerks libraries with a source revision newer than Melee's. Re-test once real splits exist.
5. The linker version was not tested. `GC/1.3.2` is the default guess.
6. The sound driver's compiler and flags are a guess; if it was prebuilt by a middleware vendor its flags may differ from the game's.
7. Region boundaries in `docs/recon.md` should be refined: HSD runs from `0x80063C10` (debug stubs before it) to `0x8008F5A8`, not `0x8008B000`, and the SDK/runtime split in B is at about `0x80051700`/`0x80052178`.

## 8. Reproducing this

Nothing from this investigation is committed except this document. The scratch work lived under `build/cw/` of the investigating worktree (gitignored, so it is not part of the repository): the compiler zip extracted to `build/cw/compilers`, a shallow sparse clone of Melee, and a handful of Python scripts (capstone and pyelftools) that compile a corpus with each compiler, extract per-function code and relocations from the ELF objects, mask relocated operands, and rank DOL candidates by size and sequence similarity. The experiments can be recreated from section 2; the compile command is `mwcceppc.exe <cflags> -i src -i libs/doldecomp/include -i src/MSL -i libs/dolphin/include -c <file>.c -o <file>.o`, run from the Melee root.

## Addendum: corrections from the SDK split (2026-10-02)

Found while defining the SDK translation units (see `configure.py` and `config/GYFEA4/splits.txt`):

- The SDK block in region B ends at `0x80052178` (GXPerf.c starts at `0x800518D0`), not at about `0x80051700`.
- `0x80063018`-`0x80063158` is MSL math wrappers (`powf`, `tanf`, `sinf`, `cosf`), not debug stubs. The debug stubs are `0x80063158`-`0x80063C10` (`AmcExi2Stubs.c`, `odenotstub.c`).
- Region E (SDK SI/EXI) is `0x800D7C10`-`0x800DAF34`, so the game code region D ends at `0x800D7C10`.
- Per-file overrides measured against Melee's SDK source: `dolphin/mtx/mtx.c` matches plain GC/1.2.5 (four functions only match without the 1.2.5n fix), and `dolphin/odenotstub/odenotstub.c` needs `-inline deferred,auto` (its functions are emitted in reverse source order).
- With Melee's SDK source dropped in unchanged (scratch only, not committed), 647 of 732 SDK functions (88%) match 100%, and 49 of 89 units match fully. Most of the rest differ by a struct offset or an immediate. A few units are clearly a different SDK revision (`ar.c`, `AXCL.c`, `mtxvec.c`, `dvderror.c`, `AXAux.c`, `OSUartExi.c`).

## Addendum: corrections from the MSL/TRK/runtime split (2026-10-02)

- Region B back is `0x80052178`-`0x80063158` with 272 functions, ordered MetroTRK (`0x80052178`-`0x80058EC4`), runtime (to `0x8005AE8C`), then MSL (to `0x80063158`). Melee puts MSL first. The "174 functions, to `0x80063134`" figure above is wrong.
- MetroTRK uses `-inline deferred,auto`, not `-inline auto` (51 vs 50 exact; functions are emitted in reverse source order). `-use_lmw_stmw on` does matter for TRK (51 vs 46 exact), contrary to section 3.4.
- MSL also uses `-inline deferred,auto` (confirmed by reverse emission order). `-char signed` is needed for `printf.c`.
- `Runtime/NMWException.cp` and `Runtime/Gecko_ExceptionPPC.cp` need `-Cpp_exceptions on -RTTI on`. The C++ sound driver probably needs the same.
- This binary has no `trigf.c`. `sinf`, `cosf`, `tanf` and `powf` wrap the double-precision fdlibm functions, and the full fdlibm set is linked. The remark about `trigf.c` matching only under 1.3 doesn't apply here.
- The MSL/runtime revision differs from Melee's more than first stated: this build has `NMWException`, `GCN_mem_alloc`, a fuller `Gecko_ExceptionPPC`, extra MSL files and the full fdlibm.
- Melee's `MetroTRK/targimpl.c` hits a compiler internal error on GC/1.3 and 1.3.2 because of its two `AT_ADDRESS` re-definitions (`__OSActiveThreadQueue`, `__OSCurrentThread`). It compiles once those are removed.
- Source reuse (scratch only): of 272 functions, 117 match Melee's source exactly, 22 are at 95-99.99%, 23 are lower, and 110 have no Melee counterpart.

## Addendum: corrections from the HSD split (2026-10-03)

- HSD is `0x80063C10`-`0x8008F5A8` (178,584 bytes, 518 functions, 40 units), but it does not end with texpdag.c. texpdag.c ends at `0x8008E554`. It is followed by `debug.c` (`__assert`, `HSD_Panic`) and an early, reduced particle system (provisionally `particle.c`, `generator.c`, `psappsrt.c`). Sections 1, 4 and 6 are wrong on this point.
- Linked: debug.c and the early particle code. Not linked: GObj, psdisp, synth, leak, quatlib.
- The `0x8007D040`-`0x8007ED00` block is `controller.c` (to `0x8007E874`) and `rumble.c`. Section 4's claim that it doesn't match Melee is wrong. `spline.c` is `0x8007ED00`-`0x8007F740`, and `mtx.c` starts at `0x8007F740`. The section 5 extent table is a lower bound; `config/GYFEA4/splits.txt` has the real boundaries.
- HSD asserts are controlled by `MUST_MATCH` in Melee's headers, not `NDEBUG`. The HSD cflags drop `-DNDEBUG` and add `-DMUST_MATCH`.
- No per-object overrides are needed. The base flags tie or beat 11 variants on every unit.
- Source reuse (scratch only, supersedes section 3.1's counts): of 518 functions, 251 match Melee's source exactly, 84 differ only in an assert line number, 26 are 99%+, 57 are 90-99%, 63 are lower, and 37 have no Melee counterpart. So 335 (65%) match unchanged or with only the assert line changed. `drawShapeAnim` still needs a source-level fix (see section 7).
- Game code region D is exactly `0x8008F5A8`-`0x800D7C10`.

## Addendum: game code findings from the splits (2026-10-04)

- Game strings live in `.rodata`, interleaved with float literals in first-use order: `-str reuse,readonly` (now in `cflags_game`).
- With `-sdata 0 -sdata2 0`, a function that uses three or more objects of a section reaches them through one base register at its unit's own pool start. This is how the region A and D splits found unit boundaries.
- **`-inline` for game code (resolved: `off` for region D, see the next addendum).** The region A split saw no small function with a caller inside its own unit, which fits `-inline auto`. The region D split found 49 `bl` calls to tiny leaf getters (0x10-0x28 bytes) defined earlier in the same unit. A test compile shows `-inline auto` would inline those and `-inline noauto` keeps the call. Either `-inline` differs per unit, or some region D boundaries are wrong. `cflags_game` keeps `-inline auto` until the first matched game functions settle it. Check this first when matching starts.

## Addendum: game-code `-inline` (2026-10-04)

Settled by the first matched game units, `game/pad.c` (22 functions) and `game/sys_init.c` (9 functions), both 100 percent with correct relocations and a full-link `main.dol: OK`. The game code is built with **`-inline off`**, not `auto`, `noauto`, `on` or `deferred`.

Evidence, per setting (GC/1.3.2, `-O4,p -use_lmw_stmw on -sdata 0 -sdata2 0 -str reuse,readonly`):

| `-inline` | `pad.c` | `sys_init.c` |
|---|---|---|
| `auto` | 21 of 22 (`game_pad_init`, the pad init, comes out 0x58 bytes instead of 0x48: it inlines `game_pad_set_stick_mode` and `game_pad_set_repeat`, which are defined earlier in the unit) | 9 of 9 |
| `auto,level=1`, `auto,level=2` | 21 of 22 (still inlines one or both) | 9 of 9 |
| `deferred,auto` | 16 of 22 (inlines callees defined later too, so `game_pad_get_analog`, `game_pad_get_stick`, `game_pad_query_ports`, `game_pad_query`, `game_pad_set_repeat` and the init all change) | 8 of 9 (`game_init`) |
| `noauto`, `on`, `deferred`, `off` | 22 of 22 | 9 of 9 |

`auto` is therefore out, and so is `deferred,auto`. The unit-level test cannot tell `off` from `noauto`, `on` and `deferred` (they differ only for functions marked `inline`). The tiebreaker is the SDK's own `static inline` vertex writers in `GXVert.h` and `GXEnd` in `GXGeometry.h`:

- `gxstate.c`'s draw code (`gfx_draw_prim`) and `thp.c` call the writers with `bl`. They sit in the unit as tiny out-of-line functions: `GXColor4u8` (`fn_800A120C`, four byte stores to `0xCC008000`), `GXEnd` (`fn_800A1224`, an empty `blr`), `GXTexCoord2f32`/`GXPosition2f32` (`fn_800A1228`, two float stores), `GXPosition3f32` (`fn_800A1238`, three), and in `thp.c` `fn_800CB6A4` (empty), `fn_800CB6A8` (two `sth`) and `fn_800CB6B8` (three floats).
- A test compile of a draw function that calls `GXPosition3f32`, `GXTexCoord2f32`, `GXColor4u8` and `GXEnd`: under `noauto`, `on` and `deferred` every call is expanded in place and no helper is emitted. Under `off` the calls stay `bl`, and the compiler emits the called `static inline` functions as local functions **after the function that first uses them, in reverse order of first use**. In `gxstate.c` the first uses are `fn_800A1238`, `fn_800A1228`, `fn_800A1224`, `fn_800A120C` (in that order along the function) and the emitted order is `fn_800A120C`, `fn_800A1224`, `fn_800A1228`, `fn_800A1238`, exactly reversed. `-inline off` reproduces this byte for byte.

Consequences for matching:

- Every small function in the original source is a real function; nothing is inlined, including `inline`-marked functions. Don't hand-write the GX vertex helpers in a unit that draws: include `<dolphin/gx.h>`, call `GXPosition3f32` and so on, and the compiler emits the same out-of-line copies. Only the helpers actually called are emitted.
- Callee-before-caller or caller-before-callee order in the unit no longer matters for inlining, only for the order of the emitted functions (source order, with the `static inline` helpers after their first user).

Open: regions A and D may not share a setting. Region A (`game/unit_800060C8.c`, `unit_80026718.c`, `unit_8002D674.c`, `main.c`) contains no function smaller than 0x6C bytes that is called from inside its own unit (`docs/game-splits-a.md`), which is what `-inline auto` with static helpers produces, but is equally what a file without small helpers produces. Nothing in region A has been compiled yet. If a region A unit needs `auto`, give that object `extra_cflags=["-inline auto"]` in `configure.py`; `-inline off` is the default for all game code until then.

## Addendum: per-file inline settings in region D (2026-10-05)

`game/light.c` does not use region D's `-inline off`. With its source in reverse address order and `-inline deferred` (which emits functions in reverse source order), objdiff gives 28 of 29 functions and `.rodata` 100%; under `-inline off` the same source gives 27 of 29 and `.rodata` 85.6%. `pad.c`, `sys_init.c` and `gxstate.c` are confirmed `off` (linked matches, and `gxstate.c`'s out-of-line GX helpers). So the inline mode was set per file in the original build. `configure.py` has `cflags_game_deferred` for such units; `extra_cflags` cannot override `-inline` because the first `-inline` option wins.

Region A (2026-10-05): `game/unit_8002D674.c` matches all 12 functions only under `-inline deferred,auto` with its source in reverse address order. With the same reversed source: `off`, `noauto`, `auto`, `on` give 4/12 and a wrong `.rodata`/`.bss` layout; `deferred` gives 10/12 (the two functions with inlined `static` helpers differ); `deferred,auto` 12/12. Forward-order source fails `.rodata` in every mode. `main.c` matches under `noauto`, `auto`, `on`, `deferred` and `deferred,auto` (only `off` fails), so region A may be `deferred,auto` throughout, the same setting MSL and TRK use. For now the unit has a per-object `cflags_game_deferred_auto`; `game_a` stays `-inline auto` until `unit_80026718.c` or `unit_800060C8.c` is tested.

Region D, 2026-10-05: `game/unit_8009C110.c` also needs `-inline deferred` with descending source order (`off` 38/54 and `.text` 0x304C, `auto` 36/54 and `.text` 0x3320, against 0x2FFC; under `deferred` the local aggregate templates come out in parse order, i.e. reverse function order, and the float pool in codegen order). So far: `off` for `pad.c`, `sys_init.c`, `gxstate.c`, `camera.c`, `fog.c`, `dvd_file.c`, fade (`unit_80094AD8.c`), `math.c`, `asset_path.c`, `sound_if.c`; `deferred` for `light.c` and `unit_8009C110.c`; region A `deferred,auto` for `unit_8002D674.c`.

`game/model.c` (2026-10-05) needs `-inline off,deferred` with its source in reverse address order: `.rodata` is 100% only that way (`deferred` alone 96.1%, `off` alone 28.9%; forward source 53.9% at best). `deferred` emits functions in reverse source order and creates local aggregate templates in source order; `off` keeps the HSD JObj accessor copies out of line. Hypothesis to test: region D may be `-inline off,deferred` with reversed source throughout. For the units matched in forward order under `off` (`pad.c`, `sys_init.c`, `gxstate.c`, `camera.c`, ...), reversed source under `off,deferred` gives the same function order, and units without local aggregate templates or inline candidates can't tell the two apart; `light.c` and `unit_8009C110.c` (matched under plain `deferred`) may equally be `off,deferred`.

Region A, 2026-10-07 (user decision): `cflags_game_a` is `-inline deferred,auto` for the whole library, with each source file in reverse address order. `main.c` (1/1) and `unit_8002D674.c` (12/12) still match under it, and `unit_80026718.c` gets 30 exact plus 13 pool-offset-only of 56 (37-40 under the other modes). `game/thp.c` and `game/unit_800A9AB8.c` (region D) also need `-inline off,deferred` with reversed source, which supports the region D `off,deferred` hypothesis above. `game/card_tables.c` is a data-only unit built at `-O0`: at `-O4,p` MWCC pads each data object, the DOL has them packed.

## Addendum: flag and version sweeps over the remaining blockers (2026-10-21, lane F3)

Question: were any of the units that still have "impossible" functions built with other settings than the ones in `configure.py`? Method: every non-matching game and sound unit was compiled whole (its current source) under each variant and scored per function against the original split object (exact = all words and relocations equal); a setting only counts if no function that matches today is lost. Scripts: the lane's worktree `build/f3/` (`fx.py` compile-and-score with flag edits, `sweep.py` variant lists, `perfn.py` per-function tables, `grid.py` version x `-proc` x `-O` grids, `scanfold.py`, `pt.py` pooling probes).

Variants per unit (14 units: region A `unit_800060C8`, `unit_80026718`; `asset_path`, `unit_8009C110`, `gxstate`, `unit_800A9AB8`, `effect`, `unit_800C204C`, `unit_800CCF1C`, `unit_800CFFBC`; sound `unit_800DAF34`, `unit_800DDB3C`, `unit_800E00AC`, `unit_800E2CC0`): GC/1.3, 1.3.2r, 2.0, 2.0p1, 2.5, 2.7; `-proc 750`, `7400`, `7450`; every `-inline` mode (`off`, `deferred`, `off,deferred`, `deferred,auto`, `auto`, `noauto`, `noauto,deferred`); `-O3,p`; `-opt nolifetimes`, `nocse`, `nopropagation`; `-fp_contract off`; `-use_lmw_stmw off`; `-sdata2 8`; `-char unsigned`; `-enum min`. The blocker units also got 1.0-1.2.5n and 3.0a3-3.0a5.2, `-proc 601/603/603e/604/604e/602/740/801/821/860/505/555/401/403/8240/8260/e500/generic`, `-O4,s`, `-O2`, `-opt level=4,...` spellings, `-schedule on/off`, `-opt nopeephole/noschedule`, `-sym on`, `-func_align`, `-pool(data) off`, the `-str` variants, `-common on`, `-sdata 8`, and for the sound driver `-Cpp_exceptions off`, `-RTTI on`, `-lang c` (on a C copy of the unit), `-bool on`, `-ansi`, `-relax_pointers`.

**Result: no setting gains a function anywhere without losing others.** The current per-file settings are the best in every unit; the only gains seen were the four scene-core flag setters under `-proc 7450` (see below), which loses 12 other functions.

**The compiler is exactly GC/1.3.2 (was "1.3.2 or newer below 3.0, exactly 1.3.2 medium").** The whole-unit sweeps finally separate the versions that the 2026-10-02 corpus could not:

| Version | Functions lost against GC/1.3.2 (units that differ) |
|---|---|
| 1.3 | 3-28 per unit in 11 of 14 units |
| 1.3.2r | 2-20 per unit in 8 units (`unit_800060C8` 20, `unit_800C204C` 15, `effect.c` 12) |
| 2.0 | 8 in `unit_800C204C` (`fn_800C6FDC`-`fn_800C7570`: 2.0 moves the first argument loads above or below the prologue stores), identical elsewhere |
| 2.0p1 | 1-19 per unit in 8 units |
| 2.5, 2.7 | 8 in `unit_800C204C`, 1 in `gxstate.c`, identical elsewhere |
| 3.0a3 and later | most functions |

The sound driver units cannot tell 1.3.2 from 1.3.2r-2.7 (all equal there; 1.3 loses 2-4), so `GC/1.3.2` stays for it on grounds of consistency, as before.

Per blocker:

- **`unit_8009C110.c` flag setters (`sys_paused_set`, `sys_disc_error_set`, `sys_step_set`, `sys_lockstep_set`).** A grid of every GC version x 8 `-proc` values x `-O4,p`/`-O4,s`/`-O3,p`/`-O2,p` on the setter alone: exact only with `-O4,p` and `-proc 7450` or `-proc 601` (GC/1.3 to 2.7), or GC/3.0a3+ at any `-proc` (3.0 changed the gekko scheduling model). Whole unit: `-proc 7450` gives the four setters but loses 12 (`scene_update`, `scene_draw_hud`, `scene_draw_3d`, `map_stage_setup`, `scene_enter`, `scene_request_*`, `fade_screen_text`, `pause_overlay_draw`, `disc_error_draw`, `card_screen_*`, `scene_neg_update`, `dbg_*`, `sys_core_init` are all scheduled differently); `-proc 601` hangs GC/1.3, 1.3.2 and 2.0 on the whole unit (killed after 400 s each); 3.0a3 loses 17. Every other flag listed above leaves the setters at 9 words. Unit-boundary check: the getters, setters, `sys_flag80_get`, the frame-count functions, `vi_retrace_callback` and the three `dbg_nop`s (`0x8009D7F4`-`0x8009D9A8`) all match under `-proc 7450`, but the range has no data of its own, no padding (contiguous 0x20-byte functions, 4-byte alignment like every game unit boundary) and its order fits the unit's reversed-source `deferred` order, so nothing supports a separate translation unit built with another scheduling model. A scan of every game object of the original (`scanfold.py`) finds the sign-bit fold (`neg; or rB,..; rlwimi rA,rB,n+1,...`) in all 27 `x->flag = v != 0` inserts (the four setters included) and the unfolded `srwi` form nowhere: the fold is the normal outcome, and only these four leaf functions on a `lis/addi` global get the other pre-allocation order under the gekko model (ours: `neg` scheduled before `lis`, the address lands in r3 and the `or` result in r0, which the `lbz` reuses, so the peephole cannot fold). Verdict: a scheduling/source question, not a flag.
- **Sound driver in-place `u8` narrowing** (`unit_800E00AC` `fn_800E0F68`, `fn_800E0E14`, `fn_800E0C4C`, `fn_800E0A5C`; also the rest of the four units): no version, `-proc`, `-O`, `-inline`, `-opt`, `-Cpp_exceptions`/`-RTTI`, `-char`, `-enum`, `-bool` or `-lang` setting changes the narrowing (a full grid of version x `-proc` x `-O` on `fn_800E0F68`: no exact). The unit compiled as C (`-lang c`, `extern "C"` removed, one C89 declaration hoisted) gives the same 11/16 with the same scores as C++, so C or C++ cannot be told apart here either. K&R definitions (`int fn_800E0F68(group, slot) int group; u8 slot;`, with or without a prototype in scope) do not narrow the promoted argument at all in MWCC (the `u8` parameter is trusted like a prototyped one), so an old-style definition does not explain the in-place `clrlwi` either. A `u8` parameter on the inlined `fn_800E10BC` narrows late into a new register and lets MWCC drop its `slot < 0` test (the standalone copy keeps it: the original parameter is `int`). The target's `mr r30,r4 ... clrlwi r30,r30,24` is the `s = slot` conversion coloured into the parameter's own register (the two webs do not interfere); ours colours the parameter web first into r27. That is register colouring, not a flag.
- **`asset_path.c` `asset_load` (`.data` tables addressed by their own symbols).** Every GC version from 1.0 to 3.0a5.2 pools them; no `-str`, `-pool(data)`, `-common`, `-sdata`, `-inline`, `-O` or `-opt` setting unpools the `.data` tables while keeping the strings pooled (`-pooldata off` and `-pool off` unpool both, 29 structural words). The original's string offsets prove the table strings are in the same object as `asset_load` (its `.rodata` anchor is the first table string, `0x800EBE80`, and with the tables `extern` our offsets come out exactly 0x160 smaller, the size of the table strings), so a separate data unit is ruled out again. Probes of the pooling rule in a test file (`pt.py`): `#pragma pool_data off` is read at the *function's* codegen, not at the objects' definitions (wrapping only the definitions has no effect); function-scope `static` tables are pooled like file-scope ones (and keep the unit's `.rodata`/`.data` layout identical, a useful fact); `__attribute__((aligned))`, `__declspec(export)`, an object whose address is used in another initialiser, function-pointer initialisers, an earlier function referencing one of them, `char`/2-D arrays and 8 KB objects are all pooled. A 32 KB unreferenced `.data` object in front of three small tables makes MWCC address them by symbol, but in the real unit (six objects, many references) it pools them anyway through a second `addis` base (sizes 0x7C00 to 0x40004 bytes tried), so that is no route either. Open: what makes the original treat six already-defined objects as unpoolable.
- **`gxstate.c` `prim_set_blend`.** Version x `-proc` x `-O` grid (480 compiles) and the per-unit flag list: always the same 2 register words or worse. No flag evidence for the empty-`if` block boundary.

What the sweeps also show (for future flag questions): `-proc 750` is identical to `-proc gekko` in every unit; `-char unsigned` and `-enum min` change nothing in the game units except `gxstate.c` (`-enum min` loses 9); `-O3,p` equals `-O4,p` in about half of the units, so it is no discriminator there.
