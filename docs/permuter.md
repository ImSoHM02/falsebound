# decomp-permuter (setup, speed, how to run)

Status 2026-10-12: set up and proven (score 0 on a matched function). The permuter runs inside WSL (Ubuntu, user `<user>`, no sudo) against our CodeWarrior
compiler (GC/1.3.2 `mwcceppc.exe`, a Windows exe that WSL runs through interop). Everything lives in the main checkout's gitignored `build/cw/`, so it
survives worktree cleanup. Nothing here edits the build; a result is applied by hand to the C source and then goes through the usual gates.

## Layout (all under the main checkout, gitignored)

| Path | What |
|---|---|
| `build/cw/decomp-permuter/` | clone of simonlindholm/decomp-permuter plus `venv/` (pynacl, toml, Levenshtein) |
| `build/cw/permuter_bin/cpp` | shim: the permuter calls `cpp -P -nostdinc -DPERMUTER file`, WSL has no cpp (no apt); our `base.c` is already preprocessed by mwcc, so the shim prints the file |
| `build/cw/worker_tools/permuter/setup_fn.py` | makes a permuter directory for one function (see below) |
| `build/cw/worker_tools/permuter/run.sh`, `status.sh`, `stop.sh` | start detached with a time limit, check, stop by PID |
| `build/cw/permuter_runs/<unit>_<function>/` | one directory per target: `base.c`, `target.o`, `compile.sh`, `objdump.sh`, `settings.toml`, then `log`, `pid`, `done`, `output-<score>-<n>/source.c` |
| `~/fbk` (in Ubuntu) | symlink to the main checkout, so no path with spaces reaches a script |

## One-time setup (already done on this machine)

1. WSL with Ubuntu, user `<user>`, Python 3.14 with venv/pip, git (the user installed these).
2. `git clone https://github.com/simonlindholm/decomp-permuter` into `build/cw/`, `python3 -m venv venv`, `venv/bin/pip install pynacl toml Levenshtein`
   (the repo has no requirements file).
3. `ln -s "<project>" ~/fbk` and the `cpp` shim above.

Calling Linux from the Windows shell: `wsl.exe -d Ubuntu -- bash ~/fbk/build/cw/worker_tools/permuter/<script>.sh ...`. Quoting a long `bash -c '...'` through
PowerShell breaks easily; put the commands in a small `.sh` file and run that.

## Making a target

```
python build/cw/worker_tools/permuter/setup_fn.py <module|src/path.c|src/path.cpp> <function> [--root DIR] [--obj target.o] [--out DIR]
                                                [--keep-after] [--wsl-dir DIR] [--no-splice]
```

(`.cpp` units, `-inline auto` units and address declarations: see "C++ units, stripped bodies and Shift-JIS" at the end.)

* `<module>` is an effect module (`b164`, `z310`); other units give the `src` path and `--obj` (the dtk split object of that unit).
* It runs `mwcc -E` with the exact flags of the unit's rule in `build.ninja`, strips comments, and **cuts the file after the target function**. The functions
  before it stay: they decide the literal-pool offsets (`lfs fN, 0x10(r5)` displacements), so the candidate has the same pool as the real build. Later functions
  cannot change an earlier function's code and are dropped to save compile time.
* `target.o` is the dtk split object of the whole module; `objdump.sh` disassembles one function only (`objdump --disassemble=<function>`, Windows binutils from
  `build/binutils`), for the target and the candidate alike. So the target needs no assembling and the pool/symbol names need not agree (the scorer treats
  the compiler's `@123` labels as matching any relocation symbol).
* `settings.toml`: `compiler_type = "mwcc"`, `func_name`, `objdump_command`. The permuter ignores branch targets by default.
* Because the function sits inside the whole module's preprocessed source, `base.c` is 190-220 KB (the headers). The permuter parses it once; the printing of the
  AST for each candidate costs about 14 percent of the time, acceptable.
* The function must have been compiled in the unit with `-inline noauto` flags etc. as in the build; whatever `build.ninja` says is used. A function that is
  currently exact gives a base score of 0 (checked, below).

## Running

All commands inside WSL (prefix `wsl.exe -d Ubuntu -- bash ~/fbk/build/cw/worker_tools/permuter/` and the script name).

```
run.sh    <dir> <minutes> [jobs]   # detached (setsid), `timeout -k 30 -s INT`, stops at the first score 0 (STOP_ON_ZERO=0 to keep going); prints the Linux PID
status.sh <dir>                    # running / done, base score and last status line, best outputs
stop.sh   <dir>                    # stops every process of that run (found by the PID file's session, never by name), writes <dir>/done
```

`<dir>` is the permuter directory (a relative or `~/fbk/...` path). Results are `<dir>/output-<score>-<n>/source.c` (only the function, `--no-context-output`) plus
`diff.txt`. To wait for the end without polling: run `run.sh` and then `while [ ! -f <dir>/done ]; do sleep 15; done` in one command.

Rules that matter:

* Use **jobs 2** unless the PC is idle. A run needs the WSL path `/tmp` for its temp files: a temp dir on the Windows drive makes Python 3.14's multiprocessing
  `forkserver` fail (`OSError: Operation not supported`, no unix sockets on drvfs) for `-j` above 1. `compile.sh` and `objdump.sh` therefore stage the candidate to
  `build/cw/permuter_tmp/stage.<pid>/` on the Windows drive (the Windows compiler reads it fast) and copy the result back.
* Stop only by PID (`stop.sh` does). `Ctrl+C` equivalents on the Windows side do not reach the WSL processes.
* WSL has 4 CPUs and 7 GB; two jobs leave the PC usable.

## Speed (measured 2026-10-12, `fx_orbs_place_a` in b001, 189-217 KB `base.c`)

| Setup | Iterations (compiles) per second |
|---|---|
| `-j1`, temp dir on the Windows drive (F:) | 5.5 (221 in 40 s) |
| `-j1`, temp dir in WSL `/tmp` with staging | 5.0 (199 in 40 s) |
| `-j2`, temp dir in WSL `/tmp` with staging | about 9.5 (370 in 40 s, including about 3 s of start) |
| `-j2`, temp dir on the Windows drive | does not run (forkserver socket), see above |

Time split at `-j1`: 50 percent compiling (about 0.14 s per `mwcceppc.exe` call through interop, including the staging copies), 32 percent scoring (the
`objdump.exe` call plus the diff), 14 percent turning the AST back into text, 5 percent permuting. A 25 minute run at `-j2` is therefore about 13,000 candidates.

## Proof

`b001` `fx_orbs_place_a` (exact in the real build): the permuter's base score is **0** and `--stop-on-zero` ends at iteration 1. The candidate object's bytes for the
function equal the target's (relocations included).

## First target: `fx_quad_screen_uv` (43 modules), run of 2026-10-12

Directory `permuter_runs/b164_fx_quad_screen_uv` (b164 has it early, at `.text` 0x10FC). Base score 370 (74 register-field mismatches at 5 points: the f6/f7 swap), 25 minutes
at `-j2`, **13,901 iterations (9.3 per second), 458 compile errors from random mutations, best score 105, no zero**. The scores found: 105, 115, 125, 160, 265, ...

What the 105 result changed: it defines `inline float inline_fn(f32 a, float b) { return a * b; }` and routes **every float multiply** of the body through it
(`0.5f + inline_fn(p[0].x, s0) / 640.0f`, `cu = inline_fn(sum, 0.25f)`, `cu + inline_fn(t, q->v[0].uv.u - cu)`). An inlined helper evaluates its arguments into temps
first, which changes the operand order of the `fmuls` (the same family as the "named temp" lesson in `docs/effect-lib.md`). It is **not natural C** (and not 0), so it was not
applied; it is in `docs/hard-functions.md` as a fakematch lead only. The useful information is that multiply operand order in the projection and the centroid
arithmetic carries most of the 370 points; a hand search along that line (explicit temps for `p[i].x * s`, `x * 0.25f` written as `0.25f * x`) is the next move, or a
longer run with `PERM_RANDOMIZE` around the projection block only.

## Hang at the limit, and the fix

The first 25 minute run did not end by itself: at the limit `timeout -s INT` interrupted the main process, which hit a second `KeyboardInterrupt` while printing
"Exiting." and never exited (idle workers left). `run.sh` now starts `timeout -k 30 -s INT <secs>` (a KILL 30 s after the interrupt) and, when `timeout` returns, kills
whatever is left of the run's session before writing `done`. A 1 minute test run ended after 65 s with no process left; `stop.sh` does the same kill by session.

## Next targets (directories exist; base scores from `--debug`)

| Directory | Function | Base score | Note |
|---|---|---|---|
| `b059_fx_discs_step` | `fx_discs_step` (72 modules, 96.0%) | 2130 | blocker |
| `b059_fx_beams_step` | `fx_beams_step` (60 modules, 92.0%) | 3385 | blocker |
| `b059_fx_debris_step` | `fx_debris_step` (50 modules, 88.1%) | 4405 | blocker |
| `b059_fx_tails2_step` | `fx_tails2_step` | 7730 | blocker (big: expect a long run) |
| `b013_fx_strip_quad` | `fx_strip_quad` (105 modules, 99.7%) | 85 | a 1 minute test run reached 85 -> 85 with 567 iterations; worth 25 minutes |
| `b112_fx_rings_step` | `fx_rings_step` (55 modules, 97.2%) | 1070 | callee-saved registers one too high |
| `b038_fx_grid_step` | `fx_grid_step` | 435 | r7/r8/r9 loop counter roles |

Start one: `wsl.exe -d Ubuntu -- bash ~/fbk/build/cw/worker_tools/permuter/run.sh ~/fbk/build/cw/permuter_runs/<dir> 25 2`, then wait for `<dir>/done`
(`while [ ! -f done ]; do sleep 15; done` in one command, no polling), `status.sh`, read `output-<score>-<n>/source.c`. More targets: `python
build/cw/worker_tools/permuter/setup_fn.py <module> <function>`. Large bodies (the blockers are 600-2000 instructions) score in the thousands; a result counts only at 0
with natural C, then it goes into the shared `.inc` and the usual gates (`ninja`, `equiv_check`, fuzzy comparison) apply.

## Not needed from the user

No apt package, Wine or sudo was needed: the Windows `mwcceppc.exe` and binutils run fast enough through WSL interop (about 0.14 s per compile), and the missing
`cpp` is a one-line shim. The only host-specific fact is the `~/fbk` symlink and the user name `<user>` in the generated scripts.

## Chain scripts (chains 2 and 3)

`build/cw/permuter_runs/chain2.sh` / `chain3.sh` run several dirs one after another (`timeout -k 30 -s INT <secs>`, `--stop-on-zero`, kill the session leftovers, write
`<dir>/done`, log to `chain_log` / `chain3_log`, `chainN_done` at the end, PID of the script in `chain_pid` / `chain3_pid`). `chain_status.sh` lists chain 3's dirs and
chain 2's (log, base score, last status line, three best outputs). `skip_current.sh [chain3_pid]` ends the current run early (the chain moves on; default pidfile is
`chain_pid`). Stop a whole chain: `kill -INT -<pid in the pid file>` inside WSL, or `wsl --terminate Ubuntu`. Call them as `wsl.exe -d Ubuntu -- bash ~/fbk/build/cw/permuter_runs/<script>`
(from Git Bash with `MSYS_NO_PATHCONV=1`). Base score of a fresh dir: run the permuter 25 s with `--stop-on-zero` and read the `base score` line of the log.

Chain 3 (started 2026-10-14 09:12 WSL time, 120 min per run at `-j2`, base score in brackets, ascending): `b046_fx_rite_h_draw` (30), `b032_fx_scrband_draw` (140),
`b008_fx_halo33_draw` (260), `b018_fx_wave_table_draw` (360), `b001_fx_orbs_draw_a` (975), `b012_fx_sprites64_draw` (1185). One module instance per body; a
result applies to the shared `.inc` and so to every instance.

## Output filter (`tools/permuter_filter.py`, 2026-10-15)

Policy (user decision 2026-10-14): the permuter is a free overnight job; a worker reviews a chain only when something survives this filter.

```
python tools/permuter_filter.py <run dir>... [--all] [--limit N]
python tools/permuter_filter.py --selftest
```

Plain Python 3, reads the run dirs only. A permuter output dir has `source.c` (the function plus the preamble up to it, printed by the permuter) and `diff.txt`
(printed base -> output, whole-file hunks). The filter reverse-applies `diff.txt` onto `source.c` to rebuild the printed base function (a hunk that is not in
`source.c` edited a prototype or struct outside the function: rule `OUTSIDE`), tokenizes both functions and compares them. Per dir it prints base score, best score,
outputs, CLEAN, and CLEAN-and-better (score below the base), then the short diff of each distinct CLEAN-and-better output (`--all` lists every output with its rules).

| Rule | Rejects an output that |
|---|---|
| `VOLATILE` | adds `volatile` (also in a prototype outside the function) |
| `EMPTY` | adds an empty block, an empty `if`/`for`/`while` body, a lone `;` |
| `SELFASSIGN` | adds `x = x;` |
| `CAST` | adds a cast to an integer type |
| `NEWIDX` | uses a new local inside an array index (`w->c2[new_var]`) |
| `IDXASSIGN` | assigns inside an index (`a[t = i]`) |
| `UNINIT` | reads a local (new, or one that lost its initialiser) before its first write, by textual order |
| `GOTO`, `COMMA` | adds `goto` or a comma expression |
| `NEWCALL` | calls a function the base body does not call (the invented `inline_fn` helpers) |
| `OUTSIDE` | edits a line outside the function |
| `MASK` | adds `& 0xFF/0xFFFF/0xFFFFFFFF/0xFFFFFFFFFFFFFFFF`: a no-op mask. Rejected, but the detail is a hint: the compiler saw a width or signedness change (try an unsigned or narrower type) |
| `SEMANTIC` | changes the multiset of literal values or operators (moves and swapped comparisons are fine; `!x` against `x == 0` too). Misses: a variable replaced by another, and constant folding (`0x6580` as `3248 * 8` is flagged though equal) |
| `ODDLIT` | changes a literal's type (`0.5f` to `0.5`) |

CLEAN is not "correct": it means no junk pattern. Notes printed under a CLEAN output: `new local x is written more than once` (e.g. `thp_fn_800CBF2C` output 45-2 reuses one temp for `intr` and `id`, so `OSRestoreInterrupts` would get the wrong value) and `extra write to existing local x` (a reused local; check the value is not read afterwards,
as in `fx_swirl_c_draw` output 235-2, where `kk = ...` changes the later `jj + kk`). Test it by hand with the unit's flags; the usual gates apply.

Calibration on chain 3 (2026-10-14, 186 outputs in six dirs): 19 CLEAN, 17 CLEAN-and-better; the human review had found one natural permuter hint (`fx_halo33_draw`: named pointer
`Vec* vp = &vpx.pos;` before the guarding `if`); the filter's best survivor there is exactly that (`output-200-1`), plus the `first = 0;` move in `fx_wave_table_draw` and the
`u8` local loads in `fx_sprites64_draw` (the review's colour-byte lever; the `fx_orbs_draw_a` outputs carrying that idea also carried `volatile`, `& 0xFFFFFFFFu` and similar, so they are
rejected there). Everything else the review called junk is rejected.

## C++ units, stripped bodies and Shift-JIS (2026-10-22)

`setup_fn.py` now takes the sound driver's `.cpp` units (`src/sound/*.cpp`), and every folder it writes compiles candidates like the real build. **Folders made before
this date score against a floor** (the first two points below): the exact `fx_strip_quad` of b013 scores 85 in the old `b013_fx_strip_quad` folder (45 when made from today's
source) and 0 in a new one, so `--stop-on-zero` could never fire there; `c9_hud_2D0E4` reads 35 where a new folder reads 20. Regenerate a folder before trusting its score.

* **The permuter strips other function bodies.** decomp-permuter's `extract_fn` (`src/ast_util.py`) replaces every non-`inline` function definition other than the
  target by its declaration and drops `static` from all function declarations. Two effects: (1) the candidate's literal pool loses the earlier functions'
  literals, so the target's pool displacements differ from the real build (a constant score floor in every unit where the target is not first in its pool:
  the old claim above that "earlier functions decide the literal-pool offsets" held for the compile of `base.c`, not for the permuter's candidates); (2) under
  `-inline auto` (the sound units and region A use `deferred,auto`) MWCC inlines small functions on its own, so the candidate also compiles differently: sound
  `fn_800DC1E8` scored 2815 (24 deletions) and `fn_800E0F68` 4250 for functions objdiff puts at 99.85% and 3 words. The script now writes `bodies.json` (each
  stripped definition: name, text, `static` or not, how many declarations of that name precede it) and copies `splice_bodies.py` into the folder; `compile.sh` pipes
  every candidate through it, which puts each definition back in place of the declaration it became and restores `static` on the declarations of static functions
  (`snd_voice_fade`). The base scores then agree with a plain compile of `base.c` (`fn_800DC1E8` 40 = the 8 register words objdiff shows). `--no-splice` turns it
  off (faster, with the floor).
* **Deferred units keep the functions after the target** (automatic, as `--keep-after`): they are written in reverse address order and emitted in reverse source
  order, so later source functions come first in `.text` and its pool, and can be inlined into the target.
* **Rule and object of `.cpp` units.** The sound objects are built by the `mwcc_sjis` rule as `build/GYFEA4/src/sound/<unit>.o` (the build object name follows the
  source path; the target is the dtk split object `build/GYFEA4/obj/sound/<unit>.o`). The script accepts any `mwcc*` rule and finds the build line by the source's
  real extension. The flags are the unit's own (`cflags_sound`: GC/1.3.2, `-lang=c++ -Cpp_exceptions on -inline deferred,auto ...`), and `compile.sh` compiles every
  candidate with exactly those flags, still as C++.
* **`extern "C"` blocks.** pycparser reads C only. The sound units are a C subset whose only C++ syntax is the linkage blocks (the unit's own and
  `driver_internal.h`'s). `base.c` gets each `extern "C" {` and its matching `}` removed (a one-declaration `extern "C" decl;` loses the prefix); `compile.sh` wraps the
  whole candidate in one `extern "C" { ... }` again. That restores the linkage exactly as long as every function was inside a block: the script stops when a function
  declaration or definition sits outside one (it would lose its C++ mangling). Variables and typedefs outside the blocks are fine: MWCC does not mangle global
  variable names (`lbl_8018E230` in `unit_800E2CC0`, `lbl_802841A0` in `unit_800E00AC` are plain in the real objects). Any other C++-only token left (`class`,
  `::`, `bool`, ...) stops the script with its line.
* **Shift-JIS text.** For an `mwcc_sjis` unit the script runs `mwcc -E` under `build/tools/sjiswrap.exe` like the real rule (UTF-8 source strings such as region A's
  "ＢＡＴＴＬＥ" become Shift-JIS), then writes every byte above 0x7F inside a string or char literal as an octal escape (a lead byte takes its trail byte along, so a
  trail 0x5C is never read as a backslash). `mwcc -E` turns the source's own `\x82\x61` escapes into raw bytes, so this also covers `unit_80026718.c` and the card
  menu, whose folders needed hand escaping before (the permuter reads `base.c` as UTF-8). Same bytes in the object; `compile.sh` needs no sjiswrap.
* **Absolute-address declarations.** `dolphin/os.h` declares MWCC's `volatile u16 __VIRegs[59] : 0xCC002000;` and
  `u32 __OSPhysicalMemSize : ((0x8000 << 16) | 0x0028);` (17 or 18 in every folder). Stock pycparser rejects them; the permuter's own parser accepts them but
  **prints them without the address** (`volatile u16 __VIRegs[59];`, a definition), so older folders compiled every candidate with those as ordinary variables
  (harmless unless the target uses one). `base.c` now gets them as plain `extern` declarations (file-scope lines only, so bit-fields stay), and one `sed` in
  `compile.sh` puts the addresses back on the staged copy.
* **Staging and speed.** Folders always stage the candidate on the Windows drive (`build/cw/permuter_tmp/stage.<pid>/in.c`); the splice runs with the permuter's
  venv Python. A compile now covers the whole unit up to the target (or all of it for a deferred unit): about 0.38 s for a sound unit, 0.48 s for an effect module
  (b013) and 2.5 s for region A (99 bodies, 512 KB), measured inside WSL with two permuter chains running, against about 0.14 s for an old single-function
  candidate. For the big game units, consider `--no-splice` for a long exploratory run and a spliced folder to confirm a candidate.
* **`--wsl-dir`** sets the WSL path that `settings.toml`'s `objdump_command` names (default `~/fbk/build/cw/permuter_runs/<folder name>`), for folders that
  live elsewhere (a worktree). From Git Bash pass it with `MSYS_NO_PATHCONV=1`, or MSYS rewrites `/home/...` into a Windows path.

Calibration (2026-10-22, `permuter.py <dir> --debug`, which compiles the base candidate once, prints the penalty list and exits; it needs `PATH` with
`build/cw/permuter_bin` and `TMPDIR=/tmp/pt_tmp` like `run.sh`): the exact functions `fn_800DD3A0` (`unit_800DAF34`), `fn_800DFEC8` (`unit_800DDB3C`), `fn_800E2DA4`
(`unit_800E2CC0`) and `fn_800E0248` (`unit_800E00AC`) score 0, and so do C folders of exact functions (`fx_strip_quad` in b013, region A `fn_8002478C`,
`unit_80026718` `fn_80028848`). Base scores of the sound near-misses (folders `snd_<address>`): `fn_800DB8A0` 50 (10 register), `fn_800DC1E8` 40 (8 register),
`fn_800DE348` 180 (24 register, 1 reordering), `fn_800DDEF0` 190 (38 register), `fn_800E2F58` 350 (30 register, 1 insertion, 1 deletion), `fn_800E0F68` 265
(1 register, 1 reordering, 1 insertion, 1 deletion), `fn_800DF6F8` 145 (17 register, 1 reordering). (Each `--debug` run also prints `### mwcceppc.exe Driver Error:
Cannot find my executable` once before loading; it appears for the old C folders too and does not affect the score.)
