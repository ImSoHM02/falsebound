# Matching notes (digest)

Rules and levers for matching work, one or two lines each. Full texts are in `docs/matching-log.md`: "log: X" is the section for unit X ("log: library" the SDK/HSD sections at its top); the tags **MN1-MN3, MN4a-MN4d, MN5, MN7, MN8** are its subsections "From matching-notes.md, 2026-10-30: MN…", this digest's long entries verbatim (find a lane with `grep -n "SL301" docs/matching-log.md`). "8.2" is the handbook's compiler section, `docs/game-engine.md` 8.2. Flags per file: top of `docs/compiler-id.md`; fakematches: `docs/hard-functions.md`. This digest wins over an old log section. Effect modules: read `docs/effect-notes.md` first.

## 1. The gate and what to trust

- A unit is matched only when it is `Matching` in `configure.py` and `ninja` itself prints `build/GYFEA4/main.dol: OK` (`rm -f build/GYFEA4/ok` first; never trust a `sha1sum` of a possibly stale DOL). `check_all.py` doesn't compare `.bss`/`.sbss`.
- objdiff's "extra" functions and low data percentages on matching units are dead-stripping and dtk's data sizing. Don't prune imported source.
- **DOL SHA fails and `symshift.py` shows an SDK symbol first?** A function only the RELs call lost its caller: report it for `force_active` in `config/GYFEA4/config.yml` (no pragma). A shrunk `.bss`/`.data` end shifts the next unit: pad or ask for `align:` (log: `fog.c`).
- **Exact per function can still link wrong: function order (SL308).** objdiff pairs by name; compare `nm -n -S` of `build/GYFEA4/src/<unit>.o` and `build/GYFEA4/obj/<unit>.o` (MN7).
- Scoring traps: masked pool offsets hide wrong literals (compare the pool bytes); score with registers kept and branch targets normalised; dtk invents relocations from address-like colour words (log: `map.c`); rank by objdiff's `match_percent` too (CU3).
- m2c gets control flow right, types and sum grouping wrong (section 5). Read the disassembly.
- **Register-only diffs can hide behaviour differences (G9):** branch-free `a < b` and `b < a` share instructions (`battle_flee_roll`). Run all three checkers (section 7) before calling C "functionally equivalent".

**Natural-C rule** (owner rulings 2026-10-23..29; source of truth: `docs/contributing.md` "Matching rules", `docs/effect-notes.md` section 5, the Fakematches rows of `docs/hard-functions.md`):
- Refused: empty `if`s or blocks; no-op or same-type casts and masks, self-assignment (`slot = (u8)slot;`), widenings or masks on an argument that only move the allocator numbering, signedness casts that steer a compare, narrowing an operand the target uses raw; `volatile`, `goto` and comma tricks, invented wrappers, `int&`, `__declspec(weak)`, dead stores (`f(i = x)`), new pragma kinds, permuter junk (`tools/permuter_filter.py`).
- Accepted as ordinary C: typed literals; clamp and boolean ternaries, if/else clamps; variable reuse; field re-reads; repeated real statements; unused initialised template locals; assignment inside an expression; `x = x | 1`, `/ 4.0f`, chained assignments; `(v >> 16) & 0xFF` before a `u8` store; a narrowing the target shows (`clrlwi` before a store); a narrowing cast in a call argument; a callee taking its byte from an `int` parameter (`slot &= 0xFF;`); declared types chosen from codegen (`s32` vs `int`, 8.2); another spelling of the same address (`&sc.src + 2`; the byte-stride form where the function already uses it); C99 compound literals for colours; library bodies for N items with N = 1.
- With evidence only: one-pass loops (dump shows loop motion; a row unless over a real one-entry list or the N = 1 form); module-local inline helpers doing real work; a helper's check written out at a call site (a second helper copy is refused); `*_dead` pool stand-ins matching a sibling's literal run; compiled-out debug checks where the binary shows debug remains; console-only header views (`HUD_TEXT`, `TEXT_CODES`, ...). Each listed fakematch gets a hard-functions row.
- Exhausted functions may link through an original-code stand-in (section 7). Rulings are the orchestrator's: report new constructs.

## 2. Compiler and flags

- Game code: GC/1.3.2 `-O4,p -use_lmw_stmw on -sdata 0 -sdata2 0 -str reuse,readonly`, `-inline` per file (one flag list per mode in `configure.py`; `extra_cflags` can't override it). Modules: `cflags_effect` (`docs/rel-modules.md`). No flag or compiler change closes a game-code blocker (F3).
- **Inline modes.** `off`: SDK `static inline` GX writers become out-of-line copies after their first user (include `<dolphin/gx.h>`, don't write them). `deferred`: reverse source emission, templates at parse time: source in descending address order. `off,deferred`: the same without inlining. `deferred,auto` (region A): `static` helpers inlined in place, also MSL's `sqrtf`. Per-file modes: the box at the top of `docs/compiler-id.md`.
- **Telling the modes apart:** `.rodata` templates in reverse function order with a forward pool mean reversed source under `deferred`; `2^52` or `1.0f` before the first function's literals mean a dead `static` helper compiled first. Compile the unit under each mode and compare; report, the orchestrator sets flags (log: `hub.c`, `hud.c`, `model.c`).
- **Inline budget under `auto` (SL182, SL190):** a total over the caller plus its inlines (section 5; 8.2).
- **Data-only units:** `-O1`+ pads data objects, so a naturally packed range is a separate `-O0` unit (`card_data.c`); game content that is never C is a source-less NonMatching data unit (`game/event_data.c`, SL312; MN7).
- `<math.h>` under `-inline off` turns `sqrtf` into `sqrtf__Ff`: declare `sinf`, `cosf`, `atan2f`, `sqrtf` locally; under `deferred,auto` include it. Declare `snprintf` (MSL lacks it) or the call loses `crclr cr1eq`.
- `#pragma scheduling off` and `opt_*` are for diagnosis only. A stripped early `asm` function still changes its file's codegen (`OS.c`). Library units: try every compiler version on the whole unit before chasing a one-instruction tie (MN4a).

## 3. Data and pool layout

Full text: MN3; 8.2.
- **Pool anchor:** three or more objects of one section defined earlier in the unit share one `lis/addi` anchor; others use their own symbol. Definition position decides the code.
- **`.rodata` order:** file-scope `static const` aggregates first; local templates at parse time; literals in code order; `0x4330...` after a function's other literals; initialiser arithmetic creates its literal at parse time (`f32 a; a = 40.0f * scale;`).
- **Templates:** `GXColor c = {...}` and `T v = {0}` copy from `.rodata` at the declaration (nested block for a mid-function copy; try both scopes); identical small templates are one local per function; `s32 score[2] = {0, 0};` is an 8-byte template.
- A `const` table used before its definition lands in `.data`; a table addressed behind the pool needs its own unit (`sin_table.c`); an order that won't come out may be several units.
- **`.bss`:** uninitialised globals reverse definition order, `= 0` scalars first, `= {0}` arrays in `.data`; `.sbss` statics and `= 0` first. Count the offsets the code uses before trusting dtk sizes.
- **A short `.rodata` shifts every later displacement** (all at 99.9%): `data_check.py` `SIZE`, `objdump -h`.
- **Argument order shows in the pool (U1):** arguments are evaluated in parameter order, so swapped literal pairs around a call mean a float-first console prototype (`TEXT_CODES`, `HUD_TEXT`, `BATTLE_NUM_C/_A`). `* 0.03125f` in a loop pools where the hoist lands, `/ 32.0f` in source order.
- **Stand-ins (fakematch policy):** pool or `.bss` order wrong while code matches means a stripped earlier function; a small `*_dead*` stand-in restores it (report it); a weak `extern inline` copy explains `sqrtf` pool doubles.
- **REL modules:** function-scope `static const` colours are read in place and pool first; shared tables are file-scope `static const` copied into a local; never `<libc/math.h>` (`docs/effect-notes.md` 4b).
- Literals are the nearest float, not always the short decimal (`0.037914693f`). Referenced data needs real names in `symbols.txt`; a section's last object takes its real size (SL312).

## 4. Register allocation and scheduling

Full text: MN4a (general levers, CU2-CU11), MN4b (dumps; A1, G1-G10, E16-E17), MN4c (batch diagnoses; 2026-10-25/26 lanes), MN4d (SL181-SL302). Compiler rules: 8.2. Effect levers: `docs/effect-notes.md` section 4.

**The model.**
- **Numbering:** parameters; named locals in reverse declaration order; frontend `@` temps in reverse creation order (inlined locals, promoted fields, IVs and hoists, CSE temps, split webs lowest); backend temps in codegen order (A1, G4, B1, S2).
- **The allocator, as verified by simulation (A1):** simplify sweeps ascending vregs, pushing nodes with fewer than K = 29 GPR / 32 FPR neighbours; select colours in reverse push order (lowest free volatile or used saved register, else the next from r31 down). Later sweep, then higher vreg, is coloured first.
- **Coalescing (SL272, V2):** only temp-temp or into a machine register (8.2 "When the allocator coalesces a copy"); a coalesced copy is a permanent ghost neighbour (Z1).
- **Constant CSE only targets temporaries (G3):** a target `li rA,0; mr rB,rA` means both are temps (M3, SL207).
- **Split webs (C2):** a local's later webs become `@` temps, variable by variable in first-use order, webs in reverse source order; declaration order plays no part (SL174, SL225, SL223).
- **How MWCC's scheduler picks the next instruction (G5, SL175):** ALAP reached, more successors made ready, height, opcode class (`mr` 0, stores 1, arithmetic 2, loads 3, `li` 4), list order; dead pre-RA ops count; post-RA revisits only blocks the allocator changed.
- **Block cuts (SL187, SL228):** after 100 initial instructions, rejoined if at most 100. **Loop motion (SL213, SL191):** out of conditional blocks only in loops of at most 25 instructions; `for` vs `do/while` sets hoist numbers.
- **`int` versus `s32` (SL302, K1, SL197, SL226, CU8, G9):** `int` copies are propagated, `long` ones kept; `long` counters keep zero-trip guards and separate IV starts; `s32` into an `int` parameter adds a conversion temp. Flip whole chains and callee prototypes.

**Declarations and roles.**
- **Read the target's register order as a declaration order (2026-10-23, `cmenu_draw_msg_wrapped`):** uninitialised locals take saved registers in declaration order.
- **Declaration point, initialiser and scope are search dimensions (2026-10-14):** `T x = e;` vs `T x; x = e;`, block vs function scope, reuse vs a new variable.
- **Role search with variable reuse (H2, CU2, P1, SL223, SL229, G1x):** put one counter or one web on an existing dead local at a time (`vec_distance`). **A fresh local per job** (CU5, CU10, SL208, SL211, SL219): per-case block locals, one result local per case.
- Reuse the parameter as the working variable; declare a result variable first (`sd_command`); a reassigned parameter's copy won't coalesce (`gfx_submit_at`). `T* g = &game_x;` first keeps one base, but is propagated away in loop-free functions (SL203).
- **Types change allocation:** callee prototypes (`model_get_id(int)`), local types, `u8` vs `int` (SL194, SL196), enums, callee bodies proving argument types.
- **Expression versus named local (G1, G9, D1, SL198, SL214, SL216):** coloured before the backend temps = an expression; coloured last = a local declared last. Read the field where it is used, or test it and read it again (CU8, C1, G10). `&x->slot->stats` at a non-zero offset is an early temp (G10, CU7).
- Ternary assignments make early temps (G1, G2, E16); initialisers run before statements; a second definition stops substitution (G10); `(int)`-only locals are substituted (P2); `u8 x = (int)expr` is a backend temp (G3).

**Inline helpers.** **Colour classes (CU4):** inlined locals colour before the caller's parameters and hoists, caller locals last (`snd_seq_begin`); in a helper, parameters number below locals (G6, G7). A fresh `lis/addi` of a global mid-function is a helper's own `g` (CU6, SL193); repeated blocks or loops are helpers (CU8, S1); simple arguments are substituted, complex ones get a temp (G8); a counter above its loop's IVs is a helper local (lane L4); a helper indexing itself beats a caller-built pointer (SL219).

**Loops.** **Derived induction variables: write `y + i * K`, not a second counter (2026-10-14, CU9, SL217);** index the array, let MWCC make the pointer. An IV is created where its expression first appears (lanes L2, C1); an unread kept index is the IV of `i * K + j` (V1); `x += K` lands last in the latch (X1); unfoldable constants come from another local (R2). Identical statements or a dead counter beside pointer IVs are an unrolled loop (CU2, SL197, `int` counter); two pointers over one table are two counters (G2); one walking pointer per `switch` case.

**Order.** **Commutative weight rule (G10):** multiply, call or `?:` operands go right; call-first products need a named result (8.2). **The order of the stores in a run decides (CU6, CU9, CU11):** constants load once in first-use order (`rperm.py`). **Dead pre-RA ops steer the schedule (SL185, SL194, SL200, SL213, SL218):** avoid the truncation (`& 0xFF`, `-=` with a `u16`, `u8` typing). **An explicit narrowing or same-width cast in a call argument** schedules its load early; a ternary last argument evaluates the others first (G5). Scheduling-only diffs: permuter, then a helper for the loop tail. `x += K` keeps `x` first in `fadds` (S1).

**Stack:** size classes (section 5); slots 8 low = an array one class short (SL186); never-read stores are array elements or struct temps (R1, B1, L1).

**Method.** **Search, don't guess:** climb declaration, statement, loop-form, operand and role variants; read every permuter win. For register puzzles dump first (section 7), map vregs, ask the model (`rasim.py --what`, `permnum.py`), then choose the lever for the edit kind (D1, D2). Start from `build/diag/` (T4) or `tools/struct_diag.py` (T5).

## 5. Structure and inlining patterns

Full text: MN5; 8.2.
- **Reassociation and chain order (region A, SL177, T1).** Write `x + C + i*K` for the target's `x + (i*K + C)`, `x + C + j` for an IV `j`, `a + b - K` for `(a + b) - K`; check each site. Chain assignments store the rightmost member first. A helper that modifies its own parameter is never inlined.
- **Wrap counters (SL172, SL173).** `(n + pos + d) % n` keeps `pos + d` together; a constant materialised a block early, or `li; cmpw` for a `cmpwi`-sized constant, is a one-pass loop's preheader (`licmp.py`).
- **Branch shapes.** An unfolded `bne body; b exit` is an `||`/`&&` chain in one `if`; shared tails are `goto`; an int ternary of constants is branchless, an enum one branches; a branch plus an unthreaded `b` is a small `switch` or a last `||` test before `return` (CU10); both outcomes jumping to one place mean a removed test (`stats_compute`). Probe shapes in a ten-line file.
- **`switch`.** 3-4 cases give a compare tree, shared-body ranges a range tree; bodies in source order; implied empty labels are real.
- **Loops.** Trip count 16/32 with `<` unrolls fully; `i != 20` by ten; `while (n--)` copies 4x or 8x; a `u32` counter drops the entry guard; pointer-increment loops coalesce with their start variable (log: `dvd_file.c`, `camera.c`, `thp.c`). **Counter or induction variable (2026-10-16):** a constant step can be a user counter or the IV of `i * K`; try both.
- **Bit-fields** fill from the MSB, one read-modify-write per assignment; `on != 0` adds `neg/or`; `!ptr` is `cntlzw`. **Floats:** `x / 2.0f` loads `x` first, `x * 0.5f` the constant; `if (f)` and `f != 0.0f` differ in `fcmpu` order. **Calls:** small structs return in r3, varargs set `crclr cr1eq`; a frame bigger than the locals can mean a longer struct (`THPAudioDecodeInfo`).
- **Objects that are really one (2026-10-16).** A stack hole beside a prim header is the one-vertex dead prim (`FxPrim1`, tag 0x28); a saved register only returned is an uninitialised return variable (keep it; `TARGET_PC` assignment).
- **Stack slot order (GC/1.3.2).** Address-taken locals sort ascending by size rounded up to a power of two, reverse declaration order within a class, block-scope and inlined locals after; a hole is the unused end of a real object (`docs/effect-lib.md` "Stack holes").
- **`static inline` helpers** only where the original has no standalone copy; `tmp = ...; return tmp;` costs each caller a stack slot.
- **Inline budget (SL182) and a helper's check written out at a call site (SL190):** shrink the source without changing the code (measure with `inline_max_total_size` in scratch copies); a written-out copy keeps the helper's own `g`, its pointer as a reused caller local and an `ok` flag.

## 6. Headers and shared types

- Game types are in `include/game/<unit>.h`, evidence in `docs/game-structs.md`. A prototype's types affect callers, so change a shared prototype only with the orchestrator and re-check dependents.
- Cross-file prototypes come from the defining unit's header (DECLTIDY, 2026-11-02: 248 local copies removed, no match lost). What moved codegen: a `void`/`int` return or an `int`/`s32` parameter difference did not; an `s32` local that takes an `int` return did (`save_msg_draw`: `s32 count = text_get_message(...)` 99.41 until `count` became `int`, the s32-versus-int copy kind); a returned `s8` against an `int` view adds an `extsb` after the call (`battle_turn_step` keeps a console-only view). `<sysdolphin/baselib/random.h>` brings `Runtime/platform.h`'s `MIN`/`MAX`/`ABS`, which clash with a unit's own macros (card_data.c declares `HSD_Rand` itself).
- `include/game/hsd/jobj.h` (keep the file name) wraps Melee's header with this game's assert lines (2 lower than Melee's); add other accessors there. HSD asserts take explicit line numbers that differ from Melee's in every file; assert strings in `.data` reveal original identifiers.
- Use array shapes the code shows (`MapUnit units[3][8]`); a colour used as `u32` and `GXColor` is a union; Shift-JIS text is written as hex escapes.
- Archive and file-image structs: mark them, add `DAT_*` annotations (PC rules 3, 4).

## 7. Tools and workspace

Full text: MN7 (debugger: MN4b).

**Gates** (after `ninja`, repo root; a merge adds no `WARN` and no `HIT`). Baselines (2026-10-28/29): `equiv_check` 0 WARN, 0 MISSING; `behav_check` 0 HIT, 0 SOFT (since SL152); `defuse_check` 0 HIT, 0 KNOWN, `--selftest` 5/5.
- **`python tools/equiv_check.py`** (1 s): calls, data, constants, field offsets and store widths of every <100% function; OK / NOTE / WARN / MISSING (`--unit`, `--function`, `-v`, `--no-detail`). Check each WARN in the asm; NOTEs are mostly codegen noise; `--matched` on modules WARNs on exact functions (known noise).
- **`python tools/behav_check.py`** (25 s): value provenance (`ACC`, `CST`, `VAL`, `STK`, `ARG`, `POOL`); `H` hit, `s` soft (`-v`; `--function`, `--dump`, `--selftest`, `--exact-hits`). A hit is not a verdict: read both sides' asm. Benign: unused parameters, word vs byte copies, a stack temp vs a field, 28 `--exact-hits` naming hits on SDK/HSD statics.
- **behav_check soft hits: the known list** (lane B2, 2026-10-21; 0 HIT, 38 SOFT over the whole build after it). A SOFT hit not in this list is worth reading (`--function NAME -v`, then the asm): the indexed classes (a field of the wrong element, a point read at the wrong scratch offset inside a loop) only reach soft. The first run's 7 real bugs are fixed (`effect-lib.md` "behav_check soft-hit triage"); the benign ones:
  - `fx_wave_update` and every `fx_wave_init*` (b018 b020 b021 b024 b029 b030 b098 b101 b153 b158; 20 hits): `CST` at `+0x874` `{0:2}`/`{1:2}` against `{0:4}`/`{1:4}`: `done_n` is a halfword in the original (`sth`), `s32` in `fxwave.h`; never read, `+0x876` is padding (typing it `s16` costs fuzzy, run 31).
  - `fx_spire_update` (b025 b026 b040): `ARG PSVECSubtract r4: orig stack, ours arg0+0x20c`: the original subtracts from a stack copy of the field.
  - `fx_spire_rings_draw` (b025 b026 b040), `fx_b19_rings_draw` (b019 z010): `ACC ... inside a wider access of the other side (a struct copy)`: our colour is one word copy, the original's four bytes.
  - `fx_b7_sprites_place`, `fx_b7_rings5_place` (b007 b010 b011): `STK constant stores at sp+...`: the same random-seed accumulators (`0x20145`, `0x2BD5E`, `0x1E3E0`) in other frame slots; both sides materialise every value.
  - b022 `fx_b022_update`: `STK (f4)` counts of the `+0xCC`/`+0xD0` pair: the copy loop unrolled by 6 in the original, by 2 in ours.
  - z269 `fx_osb17_sphere_draw`: `STK (2)`: ours spills the halfword at `+0x1C6`.
  - b160 `fx_vbolts_step`: `STK (f4) *(arg0[i]+0x8)`: the original spills `amp`.
  - z008 `_unresolved`: `STK (f4) *(arg0+0xc)`: the original stores `0.0f + x` where ours stores `x`.
  - `fx_rkt_sparks_step` (b120 z175; lane L1, 2026-10-25, baseline 38 -> 40): `STK constant stores at sp+-0x128..-0x118 (same frame layout)`: the head/tail colours land in the other 4-byte slots because the mix's two parameter copies sit at sp+8/12 and the `GXColor c[3]` at 16..24 where the original has the array first (its 13 remaining words); same values, same reads.
- **`python tools/defuse_check.py`** (10 s; T3): register-only near-misses: every store, compare, call and return must read the same values; `OK`, `HIT`, `SOFT`, `KNOWN`, `SHAPE:*` (not checked) (`--function` for detail, `--selftest`). First baseline (2026-10-25): 417 OK, 1,085 SHAPE.
- **`python tools/data_check.py`**: data sections against the original split objects (`DIFF`, `ORIG-ONLY`, `SIZE`, `REORDER`, `EXTRA`; `--modules`); a linked unit must be clean.

**Linking.**
- **Original-code stand-ins (`tools/standin.py`; SL307, SL309, SL311; rule in `docs/contributing.md`):** the original's words for a retired or parked function are spliced into a copy of our object at build time (`config/GYFEA4/standins.txt`: a word budget, or `whole:<orig size>/<our size>/<jump tables>`); objdiff and the checkers read the pure C object; `--non-matching` links the C. It checks size, relocations, references, the budget and function order; survey with `standin.py --c <ours.o> --orig <split.o> --function NAME --check` (`--whole`).
- Function order before linking (SL308; section 1); data-only NonMatching units for game content (SL312; section 2). A linked module's `.init` functions are paired by objdiff (identity `symbol_mappings`) and read by the three checkers in either code section (SL311).

**Diagnosis** (main checkout's gitignored `build/cw/worker_tools/`, READMEs there):
- mwcc-debugger dumps (below); **scheduler simulator** `schedsim/` (SL175: `validate|show|whatif|search`, `cutsearch.py`); **batch diagnoses** `debugger_batch/` -> `build/diag/index.md` and per-function edit sets (T4); **`python tools/struct_diag.py --out build/diag`** classifies structural near-misses and quotes the levers this file, `effect-notes.md` and the log give (T5; `--function`, `--selftest`).
- **Natural-C permuter** `ncperm/` (SL300, SL305): only accepted source changes, beam search over combined moves; every find goes to the orchestrator. **Source-pattern catalogue** `srccat/` (SL301): constructs mapped to allocator patterns from 801 exact functions (`query.py`; 8.2 "Allocator rules checked on the matched corpus").

**Workspace.**
- Shared helpers: `build/cw/sdk_tools/` (`odiff.py`, `check_all.py`, `fdis.py`, `symshift.py`). Copy tool directories into the worktree; **never junction or symlink them** (removing a worktree once emptied the main checkout's compilers). Keep scripts in the worktree's `build/`, not named after stdlib modules. Commit often; never `git checkout <file>` to reset a file the harness restores.
- decomp-permuter (off unless a lane asks): recipe in log: library `Tools and workspace`, `gxstate.c`.
- The Bash worktree guard refuses heredocs with `python -` and `cd x && ...`: write scripts with the Write tool. `open(..., "w")` writes `\r\n` on Windows; use `newline=""` for `src/`. `decompctx.py` contexts need `-DMUST_MATCH`; m2c needs `mwcceppc -EP -DM2CTX` first.

### Reading allocator dumps (mwcc-debugger) (lane A1, 2026-10-23)

[cadmic/mwcc-debugger](https://github.com/cadmic/mwcc-debugger) runs `mwcceppc.exe` under retrowin32 in WSL Ubuntu (`~/mwccdbg/`; build notes and the GC/1.3.2 profile in MN4b) and dumps the frontend AST, the PCode after every pass and the allocator graph. Scripts: `build/cw/worker_tools/lane_a1/` (copy to `<worktree>/build/lane_a1/`); short lanes get `mwdump.py`, `ana.py`, `mdiff.py`, `show.py` from their setup.
- **Profiles: GC/1.3.2 (since SL163), GC/2.6, GC/1.1.** Game, sound and effect code is GC/1.3.2, the default; `vercmp.py` (versions must agree) only for 2.6/1.1 dumps.
- Dump: `python build/<LANE>/mwdump.py SRC FUNC [--ver ...] [--src-override scratch.c] [--out DIR] [--port N --nolock]`, then `wsl.exe -d Ubuntu -- bash /mnt/f/.../run_dump.sh` from the PowerShell tool (the Bash tool refuses `wsl.exe` in worktrees); about 70 s.
- Read: `rasum.py DUMP [gpr|fpr]`, `regmap.py`, `vmap.py`/`vmap2.py`, `ana.py UNIT FUNC [DUMPDIR]`. What-if: `rasim.py DUMP --what renum:rA:N|add:rA:rB|del:rA:rB|ghost:rA,rB` (`--expect`, `--target`), `permnum.py`, `lane_g4/edgesearch.py`, `lane_g6/sim2.py`, in-process `fsim.py`.

## 8. PC port rules

The seven PC port rules in `docs/contributing.md` apply to all new code; matching wins. Full text: MN8.
- `uintptr_t` is `unsigned int`, `u32` `unsigned long` under CodeWarrior: after a swap check objdiff and cast each operand (`(uintptr_t)base + K + (uintptr_t)(slot << 19)`).
- A copy of a struct with pointers must not be a console-sized byte blob (`CamLightSave` dropped the map's lights on 64-bit): type it with the source's members under `#ifdef TARGET_PC`, keep the blob in `#else`, check the offsets in a self test.
- Effect structs keep the console layout on PC (`FX_P32`, the PC build's texture-pointer prelude), so console byte offsets into a work area (`(u8*)w + 0x2214`) are right there too; measure effect struct sizes with that prelude (`docs/effect-notes.md` section 7, FXPARTS).
- Division or remainder by a variable that can be 0 traps on x64: `GAME_DIV`/`GAME_MOD`/`GAME_DIVU`/`GAME_MODU` (`include/game/gdiv.h`; effects `FX_DIV`/`FX_MOD`), byte-identical on CodeWarrior; sites in `docs/game-engine.md` 7.1.

## 9. Library phase (done; log: library sections)

SDK (GC/1.2.5n), HSD (GC/1.3.2, a different revision from Melee's) and MSL/TRK/runtime (GC/1.3, `deferred,auto`) are done but for a few functions. The C++ unwinder needs the hidden pragmas `exception_terminate`/`exception_magic` and `extab_padding=[0x25, 0x00]`. Paired-single in a compiled game function is an `asm {}` block with `register` operands (log: `math.c`).

## 10. Unit notes (moved out of the source comments)

What the source headers used to say about how a unit is built. The source keeps a one-line pointer to the entry here. Per-file inline modes: `docs/compiler-id.md`.

### Descending address order

Under `-inline deferred` (alone, `,auto` or `off,deferred`) the compiler emits functions and data in reverse source order, so these units define their functions in descending address order (the unit's last function first) to get the original `.text` order:
- `game/hub.c`, `game/map.c`, `game/hud.c` (region A, `deferred,auto`): the uninitialised variables are also defined from the highest address down, as `.bss` comes out in reverse order of definition.
- `game/model.c`, `game/ui.c`, `game/thp.c`, `game/title.c`, `game/event.c` (`off,deferred`; `game/light.c` the same under `deferred`): local aggregate templates (`Vec zero = {...}`) are created at parse time, so they land in reverse function order at the start of `.rodata`, with the float and string literals after them in code order. `off` keeps the SDK and HSD `static inline` accessors (`HSD_JObjSetTranslate/Rotation/Scale` in `model.c`) out of line, emitted after their first user; helpers are defined above their first user and later callees need a prototype.
- `game/card_menu.c`; the sound driver units ("Sound driver"); the MSL, TRK and runtime units written or adapted for this game (`deferred,auto`, section 9).

### game/hub.c

Only `-inline deferred,auto` gives all 12 functions (`compiler-id.md`, "Region A"). The `static` helpers (`hub_draw_*`, `hub_init_icons`) are inlined into their callers; the compiler also emits them out of line and the linker strips those copies, but they are why the pool has the unsigned int-to-float constant and 1.0f ahead of `hub_draw_hud`'s own literals. In `hub_draw_hud` the separate `q`/`w` scene pointers, assigned in the helper calls, give the original's register order; `hub_draw_options`' unused `sel` colour is kept for its `.rodata` template.

### game/map.c

Region A (`deferred,auto`): descending address order (above). The unit was matched in batches by address order, each batch added above the previous one.

### game/card_menu.c

Descending address order. `cmenu_fusion_rules` (0x8017A9E8, 0x2A bytes) is the first object of the unit's `.rodata` and the anchor the float pool is addressed from; `cmenu_preview_offsets` (0x8017AA14, 0x24 bytes) follows.

### game/main.c

`main.c` matches only when the compiler inlines its two `static inline` helpers (`-inline auto`, or any mode that honours `inline`; only `off` fails). `game/scene.c` has the same overlay-colour helper and is built `-inline deferred`, which expands it too.

### game/model.c

See "Descending address order": the `off,deferred` units listed there share this note.

### game/sin.c

`math_sin` reaches its table through the table's own symbol (`math_sin_table`), not through the unit's pool anchor. The table sits behind the unit's float pool (1.0, -1.0, 0.0, 0.0625, the signed int-to-float double, then a double 0.0). Defined in the same file it would come first in `.rodata` (defined before the function) or go to `.data` (referenced before its definition), and either way be addressed through the anchor; so it is its own unit, `game/sin_table.c`. `sin16_dead` restores the double 0.0 at 0x80179278 so the table lands at 0x80179280.

### game/card_data.c

The mission and unit tables (`card_data_missions.inc`, 0x80159118-0x8015B1FE) are included at the top of the unit, before the first function that uses a float literal: objects and literals are laid out in source order, and the tables come first in `.rodata`.

### game/card_tables.c

A data-only unit built at `-O0`: there objects are laid out back to back at their natural alignment, which is what the DOL has; at `-O4,p` the compiler pads them to 4 or 8 bytes (section 2, "Data-only units").

### Sound driver

The sound driver units (`src/sound/sd_*.cpp`) are built `-inline deferred,auto` and define their functions in descending address order; in `sd_loader.cpp` callbacks therefore come before the functions that register them.

### Float-first views

`ui_num_printf` (colour), `ui_num_printf_alpha` (alpha) and `text_draw_codes` take the colour or alpha (and for `text_draw_codes` the count and codes) before the floats in their definitions. The original's calls evaluate the float arguments first: their literals enter the `.rodata` pool before the format strings (battle.c: 4.0 before `"%2d"`, 6.0 before `"/%4d"`; map.c: 306.0 before `"\x82r"`, 18.0 before `"%4d"`). So the console build declares them with the floats first (`UI_TEXT_FLOAT_FIRST` and the local prototypes); the argument registers are the same either way, as floats and integers are passed separately. The calls are written through `HUD_TEXT`, `TEXT_CODES` (hud.c), `BATTLE_NUM_C/_A` (battle.c) and `MAP_NUM_C/_A` (map.c); on PC the real prototypes are used and the macros put the arguments back in the definition's order. In hud.c the view's alpha is a `u8` (an `int` in the definition): the original call sites pass the byte without re-extending it, and an `int` prototype adds a narrowing per call. `ui_draw_frame_alpha`/`ui_draw_icon_alpha` take a `u8` alpha in their definitions too (both bodies match only so). In ui.c, `ui_text_block_draw`'s calls of `text_draw_codes` evaluate every float before the count (the count is loaded right before the call), and its calls of `ui_draw_frame` every float before the colour pointer: so ui.c defines and calls `ui_draw_frame` with the colour last (`FRAME_BOX`); the argument registers are the same either way, so the other units' int-first declaration still fits the calling convention.

### Placeholders for stripped functions

The `*_dead*` functions in game units (Fakematches in `docs/hard-functions.md`) restore constants, templates or strings of original functions the linker stripped; their comments say only what remains, the function's row says where it sits. `battle.c`'s `effect_dead_neg_one` puts -1.0f between pi (`battle_model_front_point`) and 0.5f (`battle_mon_edge_point`). `battle_mon_fade`'s `battle_status_tint` is a function-local static: its place in `.rodata` is the parse position of that function. `camera.c`'s `cam_up_a/b/c` work because the compiler keeps unreferenced `static const` objects. `battle.c`'s data in front of the code (`.rodata` 0x8017A6C0..0x8017A8C4) holds the file-scope tables and strings, then the aggregate templates of the functions after `battle_popup_draw` in reverse function order; everything the code reaches through the pool anchor (0x8017A6C0, `battle_hud_slot`) has its offset from there.
