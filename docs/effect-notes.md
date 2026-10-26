# Effect notes (digest)

The short version of `docs/effect-lib.md` (a run-by-run log of 24 coverage runs and the polishing lanes) for anyone writing or
polishing effect-module C. Read this instead of the log; section 9 says where the details are. Module format and imports:
`docs/rel-modules.md`. Compiler lessons that also apply to main.dol: `docs/matching-notes.md`. Facts here are the latest ones;
where an early run said otherwise, the later fact won (the report of the digest lists the corrections).

## 1. Layout

| Path | What |
|---|---|
| `src/effect/<module>.c` | One source per module (`b000`..`b182`, `z...`): a list of `@text` lines in address order, each an `#include` of a shared body, own code, or a `/* @text 0x30 _unresolved */` marker. |
| `src/effect/lib/<family>/<name>.inc` | One shared body per file, `static`, included by every module that has it. `_prolog`/`_epilog` (in `common/`) are the only non-static ones. |
| `src/effect/lib/<family>/*_unresolved.inc` | `_unresolved` templates: the module writes `#define XXX_*` parameters, then includes the template under its `@text` marker. |
| `src/effect/lib/pool_prefix.inc`, `pool_head_a.inc` | Stand-ins for the two common `.rodata` heads (157 and 75 modules). |
| `src/effect/lib/atlas_tbl.inc` | The 4x4 texture atlas (`fx_atlas_tbl`) and the `fx_cell_uv*` helpers; include-guarded, included only by the bodies that read it. |
| `include/effect/lib/fxlib.h` | Common types (`GfxPrim`, `FxProjSlot`, `FxPrim1`, ...), prototypes, `static inline` helpers, `FX_P32`, `__frsqrte`. |
| `include/effect/lib/fx<family>.h` | Family work/scratch types (`fxmesh.h`, `fxswirl.h`, `fxsurge.h`, `fxvortex.h`, ...). |
| `include/effect/lib/fxdiv.h` | `FX_DIV`/`FX_MOD` (on top of `include/game/gdiv.h`). |
| `config/GYFEA4/effect_names.txt` | Registry: `<module> <dtk name> <shared name> [<group>/<file>.inc]`. One instance names its body class. |
| `config/GYFEA4/<module>/symbols.txt` | dtk names; shared bodies renamed to their shared name so objdiff pairs them. |
| `config/GYFEA4/module_init.lcf` | Link script for linked modules (`.text` = `*(.init) *(.text)`). |

**How a body becomes shared.** Write the `.inc`, put its types in a family header (or in `fxlib.h`), register it in
`effect_names.txt`, then `python tools/module_bodies.py --apply-names` (renames every instance of the class in the
`symbols.txt` files) and `--sync` (turns `@text` lines of bodies with a file into includes), then `ninja`. Body classes
are recomputed from the disc on every run (1,528 classes for 3,997 instances); other commands: `--classes`, `--module <m>`,
`--status`, `--tsv FILE`, `--init <m>|all`.

**Source order and pool.** The `.rodata` pool is built in definition order, so the include order decides the pool.
Library bodies come first in address order, then `_prolog`, `_epilog`, `_unresolved`. Exceptions found later: the module's
own init (start state) is usually compiled **after** `_unresolved` (its literals end the pool), and `_unresolved`'s callees
that are inits (`fx_dual128_init_p1`, `fx_init_tex23`) may also belong after it. Check with a word diff of `.rodata`.

**Linking a module** (all functions exact, `.rodata`/`.data` identical, `data_check --modules` clean):
1. `#pragma section code_type ".init"` (under `__MWERKS__`) right before the prolog include. All retail RELs have `_prolog`
   at 0, `_epilog` at 4, `_unresolved` next, while the pool has the library first.
2. Functions that belong in `.init` too (the module inits defined after `_unresolved`, `fx_collect_targets*`,
   `fx_init_tex23`) must be **declared after the pragma**: a `static` function stays in the section current at its first
   declaration. So their prototypes are in the module source, not in `fxlib.h`.
3. Only if the module has writable colour statics: `#pragma section data_type ".rodata" ".rodata"` after the `fxlib.h`
   include (see section 5).
4. Add the module to `effect_matching` in `configure.py` and `ldscript_template: config/GYFEA4/module_init.lcf` to its
   `config.yml` entry. The rebuilt REL must be byte-identical.
5. Never add the `.init` pragma to an unlinked module: objdiff no longer sees the entry points (fuzzy 0). A global pragma
   dropped 583 functions.

87 of 233 modules are linked (2026-10-23; 97 after sweep lane S1 of 2026-10-24 added z064 and z068; lanes R and L of 2026-10-19, link lane 6 (fifteen burst/ribbon modules), link lane 7 (eight more), link lane 8 (b103), link lane 9 (eleven), link lane 10 (three) and link lane 11 (four)):
z310, b000, b002, b009, b037, b039, b041, b043, b044, b047, b050, b051, b052, b055, b056, b058, b059, b060, b062, b063, b064,
b065, b066, b067, b068, b070, b071, b072, b075, b076, b079, b080, b081, b083, b090, b103, b111, b113, b114, b116, b117, b118, b129,
b131, b132, b136, b138, b140, b141, b142, b145, b148, b150, b154, b162, b163, b165, b167, b168, b169, b172, b173, b174, b180,
b181, b182, z267, z276, z278; link lane 9: b012, b033, b036, b038, b042, b095, b108, b109, b112, b139, b144; link lane 10: z097, z111, z149; link lane 11: b015, b045, b073, b146; link lane 15 (2026-10-24): z154, b053, b094, b097, b166; lane L4 (2026-10-25): b130, b149, b157. Lane V2 (2026-10-26): b123, b128.

## 2. Workflow and gates

**One body:** find the class (`module_bodies.py --classes`, `--module <m>`), read the asm and an m2c draft, write the `.inc`,
add types and prototype, register, `--apply-names`, `--sync`, build the module object, compare (masked diff), `ninja`, then
`python tools/equiv_check.py --unit <m>` (unit names are `<m>/effect/<m>`): no WARN for the new function.

**One module (coverage):** pick modules whose missing functions share classes with others (`near_scan/near.py`, `rank.py`,
`missing.py`), write the module-unique bodies and `_unresolved` (cheap when a sibling module has the same skeleton: write the
work struct from the offsets the step calls use, then read the spawn code off the m2c draft), spread siblings with
`retarget.py`/`patch_init.py`, check, commit.

**Gates before reporting a run:**
- `ninja` prints `233 files OK` and `build/GYFEA4/main.dol: OK`.
- Fuzzy: no function dropped against a report saved at the start (`fuzzcmp.py OLD NEW`; a baseline build of the start commit
  is described in effect-lib "Findings of the tenth C run", Tools).
- `equiv_check` WARN total unchanged (117 since run 39 on 2026-10-17: the accepted `fx_kuri_fade_draw` and `fx_wave_init_b137` `_savegpr` WARNs, three more `fx_trail_init` template instances, `fx_b159_bridges_step` / `fx_bgd_cracks_step` (prim address held in a register) and b022 `fn_72_13B0` (dead stores unrolled by two)), no new row; new bodies have none.
- `audit/fcheck2.py MODULE FUNC` (field displacements, class H = a displacement only one side uses; pool, stack, base
  shifts, reload counts and parameter-relative addresses are taken out) and `audit/constchk.py MODULE FUNC` (constant stores by
  displacement, texture ids in calls) on every new or retargeted body: `gate.py` masks float load displacements and
  `equiv_check` sees neither, so wrong float fields and constants passed both (audit of 2026-10-17, effect-lib "Correctness
  audit"). The audit copy of `gate.py` runs fcheck2 as check 4 (rejects more H displacements than the anchor has).
- `stconst.py MODULE FUNC` on every init, `_unresolved` and copied body: `equiv_check` cannot see constant stores (wrong
  texture ids, colours and stage values were found only this way).
- `tools/data_check.py --modules --unit <m>` for `.rodata` (also reports `SIZE`); a word diff (`run9/rodiff.py`) for order.
- `divscan.py` (run 12): every `divw` in the original must be an `FX_DIV`/`FX_MOD` in our C.
- `pcchk.py MODULE...` (run 19/21/24): x64 clang syntax check of the module (see section 7).
- Optional scans: `run7/scan_r3.py` (an argument taken from a call result left in r3, which `equiv_check` cannot see) and
  `run7/scan_frames.py` (frames smaller than the original's).

**Coverage-only rule (user decision 2026-10-17).** Coverage runs aim for complete C. A function is done when it builds,
passes `gate.py` (for batch output) or `equiv_check` with no new WARN, and has a high fuzzy score. Spend at most one quick
try on exactness; write leads into a "Leads for polishing" list in the run's effect-lib section. Correctness is never relaxed:
wrong constants, offsets, sort keys or blend modes are bugs. Exact matching is the job of link and polishing lanes.

## 3. Tools

All in the main checkout's gitignored `build/cw/worker_tools/effect_modules/` (subfolders per run). Copy them into the
worktree's `build/` (they find the repo root from their own place or from the cwd; some expect `build/fnu` = `fn_update/`,
`build/link1`, `build/nl` = `near_links/`, `build/sf` = `small_fixes/`). A worktree also needs `orig/GYFEA4`,
`build/{compilers,binutils,tools}` and `build/cw/{sdk_tools,m2c}` copied in.

| Tool | Where | What / pitfalls |
|---|---|---|
| `modcmp.py MOD [@FN] [-m]` | top | Aligned diff; `-m` masks pool displacements and **hides wrong pool constants** (use `equiv_check`). |
| `m2c_fn.py`, `m2cp.py`, `run10/m2c_jt.py` | top | m2c draft of one function (`m2c_jt.py`: with jump tables); **`m2cp.py` pool literals are decimal** (`P[78=64f]` is 64.0f). |
| `fx.py` | top | Fast compile and score helpers; scores with `-inline noauto` (before 2026-10-15 it used `auto`: older `permdecl`/`declhc` scores are void). |
| `fsc.py MOD FN [-d\|-m]` | `rollout/`, `link1/` | Compile one module (0.35 s), diff one function; counts pool displacements in unlinked modules. |
| `mscore.py` | `run12/` | Score with registers, stack, branch and pool-anchor displacements masked (right for incomplete modules). |
| `pv.py` | `fn_update/` (copies in `run22/`, `run24/`, `near_links2/`) | Parallel variant scorer and line hill climb; `run22` copy fixed so `--apply` of an unknown name no longer empties the file. |
| `vr.py`, `dh.py`, `pb.py` | `rollout/` | Text variants; declaration hill climb; all permutations of N statements. Source must have LF endings. |
| `rhc.py`, `combo.py` | `link3/`, `near_links/` | Random-restart climb / product over text alternatives. |
| `stconst.py`, `stk.py`, `rochk.py` | `fn_update/` | Constant-store compare; stack-offset map; `.rodata` plus scores. |
| `gate.py` | top (`audit/` copy) | Acceptance test used by the batch drivers (size, masked instruction multiset, `equiv_check` kinds vs the anchor, linked shift/mask constants; the `audit/` copy adds the fcheck2 field check). |
| `fcheck2.py`, `constchk.py`, `sbs.py`, `layout.py` | `audit/` | Field-displacement check (`--all [--retargets]`, `-l` locates, `-v`; classes H/S/C/P/A, read H); constant stores; side-by-side diff; struct offset comments vs real layout. |
| `retarget.py A_mod A_fn B_mod B_fn new group/file.inc` | top (`run4`/`run5` older) | Same code at other offsets/constants. Options `--o=A:B`, `--at=NAME:OFF`, `--keepdim=a,b`, `--near`, `--dry`. Needs the instance's current (renamed) name and `build/bodies.tsv`. Types in headers outside its `HEADERS` list are kept silently (wrong offsets). Fails on structs with an inserted field ("overlap"): copy by hand. |
| `patch_init.py` | top | Init bodies: patches constants per store (repeated stores fixed in run 7). Misses call literals (texture ids), indexed loop stores, helix colour loops. Searches every `include/effect/lib/*.h` for the work type since 2026-10-17. |
| `batch_near.py`, `batch_retarget.py`, `batch_init.py` | top | Commit per success, roll back with `git checkout -- src config`. A full `batch_near`/`batch_init` pass takes over an hour: use `run6/try_pairs.py` for chosen pairs (run `ninja` after a rolled-back pair). Treat output below 0.95 similarity as a draft. |
| `module_bodies.py --sync` | `tools/` | **Rewrites z088, z269 and b117.c on every call** and drops `@text` includes of unregistered bodies: `git checkout` them after. Hands a registered body to every module of the class. |
| `run8/rank.py`, `run21/missing.py`, `run13/plan.py`, `run22/near.py` | | What is left per module, shared classes, nearest C body. |
| `near_scan/near.py` | `near_scan/` | Orchestrator's sibling scan: each class without C against the nearest with C; writes `pairs_<date>.tsv`, `summary_<date>.txt`. |
| `run9/rodiff.py`, `run9/run9_poolowner.py`, `run18/slotusers.py` | | `.rodata` word diff; first user of each pool slot (finds stripped start states). |
| `run10/lightfix.py`, `run12/divscan.py` | | Light helper placement; `divw` per function (ours or original). |
| `run23/tcmp.py`, `run23/cpinc.py`, `run24/drafts.py`, `run24/modtpl.py` | | Diff two target functions; copy an `.inc` with replacements; m2c drafts of all missing functions; add header and template to a module. |
| `link1/flip.py`, `near_links/linkmod.py`, `swirl3/relcmp.py` | | Link a module; REL byte compare. |

Triage of a retarget candidate: `retarget.py A fa B fb x y --dry | head -3` prints "unaligned N": under about 6% of the lines is a
retarget, above 25% a rewrite. The Bash tool refuses some heredoc forms: write helper scripts with the Write tool.

## 4. Matching levers by symptom

| Symptom | Lever (example; run) |
|---|---|
| **Constant-multiply operand order** (`fmuls` k, x vs x, k) | Division form: `x / 2.0f`, `/ 4.0f`, `/ 8.0f` instead of `* 0.5f` etc. (`fx_strip_quad` 105 instances, `fx_quad_screen_uv`; matching trial). Also fixes pool literal order (`fx_scr9_place`, small fixes). `x *= k` gives (x, k) too. |
| **Call result second in a product** | Store the call result first: `f = fn(q); f = f * k;` (`fx_motes128b_place`, swirl lane 2). Inline `s = f(r) * (a + b * f(c));` when a temp holds the other factor (matching trial). |
| **`+`/sum operand order** | The right operand of `+` is evaluated first; split forms: `ang = j * 0x18000; ang = ang / 32 + off;` (`fx_swirl_cyl_place`). |
| **Compare against a constant** | Constant first: `0xFFFE <= w->stage`, `0x8000 <= x` gives `cmpw rK, rX; bgt` (funnel, swirl, chain8). Progress clamps may be the plain form: check. A redundant `else if (0xFFFE <= ts)` after `ts < 0xFFFE` that the target still tests is the constant-first form (MWCC folds `ts >= 0xFFFE` away; z171, run 43). |
| **`fadds` with the field and the constant in swapped registers; two spilled locals' stack slots swapped; conversion temps 8 bytes low at the same frame size** | `v.y += K;` instead of `v.y = v.y + K;` (the long form loads the constant first); swap the two locals' declarations (`s32 n;` before `s32 j;`); make the scratch struct 8 bytes bigger (the frame's 16-byte rounding hides it). All three in `fx_slf_update`/`fx_slf271_update`/`fx_z110_update` and `fx_rings2x2_draw_slf` (lane SL65). |
| **IV copy of a parameter in a one-pass `m` loop** (`mr rX,rS` before the k loop, the target walks `s`'s own register) | The one-pass loop really indexes arrays: `f32 x[2][33]` read as `s->x[m][k]` / `s->x[m + 1][k]` instead of separate `xo`/`xi` fields; with `m` in the address the IV is coalesced with `s` (`fx_halo33_draw` family, `fx_wave_shape_draw`, 30 instances; lane SL48). Aliases and inline helpers do not help. The mirror case, a missing `mr rX,rS` (the target's walkers start from a copy of `s`) or a constant `first = 0` compared in `s`'s old register: the loop is missing altogether; add `for (n = 0; n < 1; n++)` round the projection call and the pass loop (the `first` test becomes `n == 0`), index a flat `x[2*N]` as `x[n][k]`/`x[n + 1][k]`, then sweep where `ot` is declared (`fx_scrband_draw`, `fx_scrband2_draw`, `fx_wave_table_draw`, `fx_z298_disc_draw`, 21 instances; lane SL53). |
| **Registers permuted among identical code** | Change the shape around them: named temp for a call result (`t = cos(a); ox = rx * t;`, `fx_loops_step`), one block per template (`fx_twists_step`), a reused loop counter (`i`, `idx`, `tick`). Declarations rarely help then (b143/b131 lane). |
| **Register order of locals** | First declared local gets the highest callee-saved register (`fx_motes128b_place`); `GfxOT* ot` declared last (FxProjSlot rollout); hill climb (`dh.py`). |
| **Loop counter coloured below the IV copy of a base pointer** (`mr` of the base and `li 0` counter swapped, a split temp of `i` created after the IV pass's copy) | The loop lives in a module-local inline helper: its local counter is created at inline time, before the IV pass (`fx_slf_halo_step`, z163/z181 `_unresolved`, lane SL72). Fresh variables and declaration orders do not move it. |
| **Counter vs induction variable** | A value stepped per iteration may be `i * K` (induction variable, created at first use, coloured below user variables) or a user counter: try both (`fx_motes256b_place`, `fx_dp1_place_a`; near links). Lock-step updates: try all 6 orders (`c, a, b` in the orb placers). |
| **A live index copied from an outer `+3` register, stepped at the inner latch, never read** | The inner IV of a sum: write `(i * 3 + j) * K` instead of an `idx = row; ... idx++` counter (`fx_orbs100_draw`, `fx_orbrings16_draw`, lane V1). |
| **Loop unrolled by 8 without entry guard** | `u32 u` counter and `((s32)(u * -0x4000)) / n` (trail and swirl inits); some loops want `int` (`fx_motes256_init_p3`), some `s32` (alpha ramps): try all three. Progress tables `(i * -0x4000) / 32`, not `-(i << 14)`. |
| **Two counters of a nest swapped, or `li; li` where the target has `li; mr` at a loop start** | Split webs: the counter must be a later web (a temp) of a variable whose first surviving use lies between the other webs' variables; hold a start value or colour value in that variable first (`a = (s32)(u * -0x1000) / 16;`, `v = al - ...;`) and reuse it as the counter (`fx_chain_init`, `fx_chain8_init`; lane C2, matching-notes section 4). |
| **Unrolled loop's step in the loop as `addis/addi` (target: `lis/addi` in the preheader, `add` in the loop)** | The multiplier as a local computed from another local, `spread = K; step = -spread; ... (s32)(u * step) / 128` (all 18 trail starts; lane R2). A literal or one-level local is folded before the induction pass. |
| **Stack address kept in a callee-saved register across a call (target recomputes `addi rX,r1,off`)** | The two `&sc.field` uses are one CSE'd tree: spell one as another tree, `&sc.src + 2` for `&sc.dir` (`fx_rite_update`; lane R2; accepted by the owner 2026-10-25). |
| **Prologue: pool constants of a hoisted invariant created in the wrong order** | Write the invariant inside the inner loop and let it be hoisted (`f = (rr * (f32)p) / 16384.0f;` in the point loop, `fx_rite_w_place`; lane R2). |
| **Outer-loop induction variables stepped in another order (an IV between two row pointers)** | Write the per-iteration expression inside the inner loop where the target first needs it; IVs are created in the order their expressions appear (`a = i * 0x1850 + (i % 3) * 0x850 + spin;` before `math_world_to_view`, `vg_trail_draw`; lane L2). |
| **Module start's literals first in the pool, start in `.init`** | Uncalled copy of the start right after the pool prefix (`#define <start> <start>_lib` around its include), own start after `_unresolved` (b102, b107; lane L2). |
| **A start that returns early: the target branches straight to the epilogue (`bne`), ours `beq; b`** | `ret = A(); if (ret == 0) ret = B(); if (ret == 0) { ...; return 0; }` with the frame code in an `else` and one final `return ret;` (spray `_unresolved`; lane S3). |
| **A reused variable's later web coloured too early (dump: the split temp must sit below a named local)** | Give that value its own named local, declared where the dump puts it (`amp` in `fx_motes48_place`; lane S3). |
| **Target has no strength reduction of `iv * invariant` (`mullw` every iteration), with a per-group copy of an IV stepped inside the inner loop** | The multiplied value is itself a product of a never-reset counter: `n * (k * K)` with `k` stepped in the inner `for (...; j++, k++)`; the outer loop's IV of `k * K` is copied into the inner one and `n *` it stays a `mullw` (second level). Seeds the target spills are such IVs too: `n * K + lap * L`, not running `sa += K`. Add an invariant first as its own statement (`a = n * (k * K) + t; a += lap * L;`): in one expression the frontend moves it last (`fx_spray_b_place10`, lane SL14). |
| **Loop of identical statements** | One loop of 8 that MWCC unrolls by 2 (`fx_scr9_step`); a two-iteration loop for paired copies (`fx_burst_p2_update`); `for (m = 0; m < 1; m++)` around a block where the original loads a constant above a test of a constant (`fx_bands5_draw`, `fx_fn_update2`). |
| **Loop-top colour locals coloured after a branch's CSE address temp** | A named local is numbered below every frontend temp; re-read the field (`w->rgb[0]`) at the first store of one branch: the frontend CSE then makes the top load a temp created before the branch's address temp. Only the first read after the top is CSE'd (any u8 store kills u8 loads for the frontend). `fx_scrgrid_draw` 33 to 24 (lane SL68). |
| **Colour byte loads in the wrong order** | Load the four bytes into `u8 cr, cg, cb, ca` first, store after; put the angle arithmetic (`(i * 0x1850 + (i % 3) * 0x850) + base`) above them (chain 3 review, u8 sweep). Only where the original loads the colour once. |
| **`% 3` magic constant in r0 vs r3** | Read the alpha inside each colour division and name it after: `cr = FX_DIV(w->col[0] * w->alpha[i], w->amax); ... ca = w->alpha[i];` (`fx_part_draw`; near links 2). |
| **Running value swapped with a lone register** | Try it unsigned (`u32 ph`, `fx_mb_place_r1`) or an extra expression node (`(f32)(r + 0x00) / 128.0f`, `fx_swirl_c_draw`). |
| **`_unresolved` controller in the wrong register** | `void* arg` copied first into a typed local (`FxOrb64Ctl* ctl = arg;`): z-module templates (run 13). The b-module templates keep the typed parameter. Same for `fx_collect_targets*` (`FxTargets* w = arg;`). |
| **Walking pointer vs indexed array** | Index the arrays (`w->a[i] = ...; i++;`) and let MWCC make the pointer (`fx_collect_targets*`, 36 instances). An index written at every use (`w->cells2.u[i % n]`, no `idx`) keeps lone `lhax` loads apart (`fx_orbs64_draw_b`; also `fx_swarm128_draw` (14 instances) and `fx_z298_sparks_draw`, lane SL62: symptom `addi; lhax` for the single uv reads and `add rX,w,c*2; lha disp` for the sums, ours one shared base). |
| **Scratch address not kept in a register** | `FxXxxScratch* sp = &sc;` and access through `sp->` (`fx_fnfl_update`, `fx_fn_update`, `fx_orbs64_update`). |
| **`fabs` rounding / FPR colouring** | `fx_fabs(x)` (inline wrapper) instead of `__fabs`; keep `f64` until the use; `(f32)fx_fabs(...)` in sums (`fx_orbs64_place_a`, `fx_burst_p2_place`; `k + (f32)fx_fabs(x)` when the target loads `k` into f1 and rounds the fabs in f0, `fx_b7_sprites_place`, lane SL25). |
| **`mr r3, rX` return of a zero** | `return fx_tex_status(w->tex);` (inline helper's own temp; `fx_init_tex23`, `fx_motes256_init_p3`). |
| **Start keeps getter results in fresh registers** | `fx_set_target_joints(va, vb)` / `_2` / `_3` (swirl, chain, funnel templates). Joint positions as `Vec pt[3]`/`pt[2]` (element addresses kept in callee-saved registers). |
| **Inlined matrix helper hoists addresses in a loop** | Write the `fx_beam_mtx` statements out in the loop body (`fx_sup_update` 274 -> 0; run 24). Outside loops use `fx_beam_aim`/`fx_beam_mtx` (`m2` declared before `m1`). |
| **Fields of a parameter block re-read from the frame every iteration** | The code is an inline helper on a block passed by pointer (`fx_b131_arch(B131Arch* hx)`: stores through the output pointer may alias `*hx`); inlining also moves the helper's loop webs (counter, `0x4330`) to the target's registers (b131, lane N). |
| **Loop addresses computed above a guarding `if`** | Pointer locals set before the test (`vp = &dead.pos; zp = &zr[1];`), used as call arguments; keep plain struct copies (`pe[1] = dead.pos;`), a `*vp` read gets folded (helix draws, lane O). |
| **`&slot.pos` in a callee-saved register set before a guarding `if`, ours copies it from the argument register (`addi r5,r1,K; mr r26,r5`)** | Read the copies through the pointer too (`vp = &tmpx.pos;` before the test, `math_world_to_view(..., vp, ...)`, `c = *vp;`): with `c = tmpx.pos` the first call takes the address copy-propagated (`fx_spire_tip_draw`, lane SL42). |
| **`addi rN,r1,&sc` in the prologue, `mr r4,rN; addi r3,rN,12; addi r5,rN,24` for one subtract/mag pair** | A scratch pointer local initialised at its declaration (`FxSpireScratch* sp = &sc;`) used only for that pair (`PSVECSubtract(&sp->dst, &sp->src, &sp->dir); sc.len = PSVECMag(&sp->dir);`); the other `sc.` uses stay direct (`fx_spire_update`, lane SL45). |
| **A dead `b end` after an init block's `return 0` (`li r3,0; b end; b end`), the target branches `bne end` straight off the init result** | The init path and the main path are an `if (cmd >= 0) {...} else {...}` sharing the final `return ret;` (no `return ret;` inside the init branch) (spire `_unresolved`, lane SL45). |
| **Two loaded operands swapped between volatile registers** | Change the conversion order: convert the late operand into the result first (`rise = (f32)c->life; rate = ...; rise = rate * rise;`, `fx_coils_step`/`fx_rcoils_step`, lane O). |
| **Element address of a local held in a register / copy stored but never read** | A two-element array: `Vec pv[2]` with only `pv[1]` used (`fx_blur_step_n1`), `Vec pe[2]` for both ends (`fx_helix64b_draw_n1`), `f32 z[2]` for two depth outputs (`fx_z267_step`); with `FxPrim1 dead` the projections go into `dead.pos`. |
| **`mr r0,r3; mr rX,r0` after one call only** | The result goes through a local of another type (`GameTexBuf* tex = (GameTexBuf*)asset_get_image(...)`, `fx_tumble_step`). |
| **A value computed before a call but stored after the next one** | Draw it into a temp first: `dl = (rand() >> 4) & 3; lm = ...; life = life_max = lm; delay = dl;` (b180). |
| **Loop bound shares `n`'s register or a constant's (`n*4+1`)** | A separate bound variable declared right after `n`: `segs = n * 4 + 1; for (j = 1; j < segs; j++)` (`fx_rings_step`; `fx_rcoils_step` with `segs = n4 + 1` after `i`). |
| **`li rA,0; mr rB,rA` (a loop zero copied into an induction start) or a named local that must be numbered above a temp** | Reuse variables so both values are split-web temps: an earlier loop's counter or a colour local that later counts the loop (`fx_mb_place`: ramp counter `k` reused for the angle, alpha byte through `j`, which then counts the rings, `ph = j * 0x1435;`). Search the roles (which variable plays which job), not declaration orders. |
| **Hoisted constant (180.0) coloured first in a cos/sin ring loop** | The call results through one temp (`t = cos(ang); pix = ring->inner * t;` x4) *together with* the float declarations in point order (`pix, piy, ix, ox, iy, oy, pox, poy, ang, rate`, as in `fx_loops_step`); neither alone moved it (`fx_rings_step`, lane R). |
| **Spawn-block slot or delay in the wrong callee-saved register** (`_unresolved`) | Block scope or function scope per variable is the search dimension: a block-scope `s32 dslot = fx_find_free_debris(...)` (b052, b056), the tails slot block-scope with the motes delay at function scope (b060, b064), the noise loop counting with the reused `cmd` parameter (b052, b056, b060, b064) or a loop counter (`g`, b072); a running `dly += 2` is `k * 2` (b076), `dly++` is `k` (b111). `build/r/slotv.py`, `m060d.py` of lane R. |
| **Pool 0x40 too short before a library body, the gap = another body's uv tables** | An uncalled library body compiled at that place (`fx_tails_step` before `fx_debris_step` in b076; the linker strips it). |
| **Stack layout** | Size-class rule (section 4a). |
| **Pool entry addressed from the work base** (`add rX, w, slot*N` then displacements 0x2B4+) | Index the field (`w->motes[slot].life`), no block pointer `FxMote* mt = &w->motes[slot]`; `s32 slot` (b052/b060/b064 `_unresolved`, `fx_burst_step`; lane S). |
| **Colour load kept behind an earlier field store** | The colour static is writable (`static GXColor`) and needs the `data_type` pragma, which only pays once the module links (the pragma makes `equiv_check` WARN on non-exact functions). Function-scope statics, not file-scope tables (those put the address in a register; `fx_burst_step`, `fx_motes_step`). |
| **Running counter rotates the registers of compiler pointers** | A value stepped with the loop counter (`ang += 6`, `delay += 3`) may be a product `j * 6 - 90` written at each use: as a product it is an induction variable created at its use and coloured like the original; as a user variable it took the register above the compiler's IV/CSE pointers (`fx_burst_step` 80 -> 12 words; lane U). |
| **Two values of different loops share a register the target gives neither alone** | One scratch variable for both (`fx_burst_step`: `k` = the ring variant's spark slot and the other variant's spark delay, r21); a separate variable for either value alone changed nothing (any declaration position), one variable for both did. |
| **Last of several reused-variable webs in another register** | Write the expression inline at each use or use one variable per use (`fx_motes_step` corner angles). |
| **Prim header stores** | `tag` before `count_m1` in every prim (57 bodies). Fan draws copy `v[0]` first; four-vertex draws copy all four then modify. Chained stores are stored rightmost first (`v[2] = v[3] = ...`, `life = life_max = 0x22`). |
| **Write-only copy dropped** | A `Vec pp[2]` array element store survives where a plain local is eliminated (surge draws, `fx_fnfl_update`). |
| **Counter divided by a constant: WARN `constant extra 0x800`** | A running counter divided in the loop (`c += 0x8000; ... c / 16`) is strength-reduced by MWCC into its own counter; where the target keeps `srawi`/`addze` write the index product, `(j * 0x8000) / 16`, or a sum of products for steps an `addi` cannot hold (`(i * 0x10000 + i * 0x8000) / 16` for 0x18000; z042 run 42). Keep separate counters where the target does (`r + 7` as its own variable, the angle `(i + 7) * 0x4850` as a running sum): folding them gives constant WARNs. |
| **`mr rN,r3` before the pool `lis r3` in `_unresolved`** | `void* arg` copied into the typed local and `memset(arg, ...)` through the parameter (b075; b059's `u8* np` form). |
| **Store order of a spawn block differs** | Try each position of the stray stores (`movel.py`); b075's strip wants color, scale_b, half, scale_a. A ring-clearing loop may reuse `slot` as its counter. |
| **Accumulating update `x[i] = (a * b + x[i]) + c` loads in the wrong order** | `x[i] += a * b + c;` (`fx_trails_step`, 18 modules; the scr steps; sweep S1). |
| **`li r3,0` vs `mr r3,rX` at an init's return** | `return fx_tex_status(w->tex);` for every `ret = 5; if (tex) ret = 0;` tail (flare, fade, ten inits; sweep S1). |
| **Zero stores scheduled differently in an init** | A run of zero words may be one array cleared by a constant loop that MWCC unrolls (`fx_orbs64_init_p1`; sweep S1). |
| **Small idioms** | `w->c[4] = 0xFF; w->c[3] = w->c[4];` (byte read back); `int == 0xFFFF` is `addis r0,r3,0; cmplwi` (m2c's `== -1U` is wrong); int ternary of constants for branchless masks; `(rand() >> 4) & 0xFF` for `extrwi`; float to `u32` is a call, to `s32` inline. |
| **Template order / place** | Templates of a body come before its literals, in declaration order; a block-scope light descriptor sits above function-scope Vecs: `static const HSD_LightPointDesc desc_tpl = {...};` plus `desc = desc_tpl;` in the block. |
| **Pointer IVs of a loop permuted (and nothing in the loop changes them)** | Try `int` for the counters and the count fields: `s32` is `long` under CodeWarrior and a `long` counter changes the order in which MWCC creates the loop's pointer induction variables (`fx_spline3`: the spline's `n`, `i` and `FxSpline.n` are `int`; found by compiling the body in a stand-alone file with `typedef int s32`; link lane L). |
| **A loop cursor or index takes a parameter's register / sits above the find-free pointer** | The code is an inline helper whose locals are allocated at the inlining: the noise table fill `fx_noise_fill(u8* np)` (b041, b131: cursor r29, not cmd's r26), the twist spawn's arch segment index `fx_b131_arch_index(f)` (r4 below the inlined find-free pointer; link lane L). |
| **uv template words one register off** | One block per corner with its own template, as in `fx_twists_step`: `{ GfxUV uv = { 0.0f, 0.0f }; uv.v = step * (f32)e; q.q.v[0].uv = uv; }` (`fx_splines_step`, 33 instances). |
| **Spawn through a block pointer vs by index** | Arch-and-twist modules spawn by slot with indexed stores (`w->ribbon[slot].life`, `w->twists[slot].pos = w->path[idx]`), the ring clear `for (i = 0; i < w->ribbon[slot].n + 1; i++)`: b041 matched at once from b131's helpers (link lane L). |
| **Light descriptor `{0, 0, 2}` in the middle of the pool** | `common/light_step.inc` (`fx_light_step`) or `light_step_c.inc` included at the original's position (`run10/lightfix.py`). |
| **Zero constant shared with the next loop's counter** (`li rX,0` coalesced with a store's zero, `mr` IV init) or a **separate `li` where the original copies** (`mr r4,r9` IV init from the counter) | The loop counter is a variable's first web (named local: its 0 is a constant, the IV init is a separate `li`) or a later web of a reused variable (a frontend temp: the IV init copies it). Give the loop its own fresh counter, or reuse an earlier counter, until each loop matches: b179 init `i, k, i, m, i` over five loops, z069/z121 inits a fresh `j` for one loop, b7 and scr80 inits the outer loop reusing `i`, duet init the hit loop counted by `u` (`int u`) so the 64-loop's `u` is a temp; b105 init `i * -0x280` as an induction product instead of a `base` user counter (`build/cw/worker_tools/lane_d3/vfresh.py` tries every loop subset; lane D3). |
| **A call before stores it does not feed** (target calls sin before the x/y stores of a position, then negates in place) | The call's product in a local computed above the stores, negated at its own store: `z = w->arc_h * math_sin(p * 2); ...x...; ...y...; sc->pos[i].z = -z;` (`fx_duet_place`; lane D1). |
| **A start that runs no frame** (`li r3,0; b epilogue` right after the start block) | `return 0;` at the end of the `cmd >= 0` block, the attachment-point calls in a `static inline` helper (duet, volley; lane D1). |
| **A second count variable** (`m`) in a named-local register | Reuse the first count (`n = 0; ... n++;` twice): the second web is a temp (`fx_s80b_step`; lane D3). |
| **Second loop's value in another register than the first loop's same variable** | A fresh variable for the second loop's value (`nq` for the next ring's progress in the band placers), declared next to the first (`fx_vz069_band_place`; lane D3). |
| **`if (m < 2) { if (m >= 0) ... } else if (m < 4)` compiled as a compare tree with an unthreaded `b`** | `switch (m) { case 0: case 1: ... break; case 2: case 3: ... break; }` (range tree; b022 `fn_72_2720`, partial in `fx_rite_l_draw`). A three-way `switch (r)` with a default compiled as an `if (r == 0) ... else if (r == 1)` chain in the original (`fx_rite_v_draw`, z020 `fn_10_1D5C`): read the compare order. |
| **`if (x != 0)` loads the field again where the original reuses the loop test's load** | `if (x)` (`fx_vk_init`; lane D3). |
| **`0.0f + x` folded away** (the original keeps the `fadds`) | A named zero `f32 z = 0.0f;` (`fx_vz069_water_draw`, like `fx_rite_h_place`'s `z0`). A sum `rb = a + (b + c)` used twice may be the expression's temp: compute into an existing variable (`ra = ...`) or write it at each use (`fx_path3_place_a`, `fx_path2_place_a`). |
| **`&depth[1]` hoisted into a register in a loop** (the original recomputes `addi rX,r1,K` per call) | Separate scalars (`f32 d1; f32 d0;`): scalar addresses are not hoisted (`fx_vz069_water_draw`). |
| **Increment order of lock-step seeds at a loop end** | Try all orders (`c1, c3, c2` in `fx_path3_place_a`/`fx_path2_place_a`). |
| **Frame 16 bytes short with a `GfxPrim dead` and an `FxProjSlot` in the same draw** | One `FxPrim1 dead` that is also the projection slot: `math_world_to_view(..., &dead.pos, ...)` and no `FxProjSlot`/`Vec vp` (`fx_rite_l_draw`, `fx_rite_w_draw`, `fx_trails_draw`; lane R1). Its class is 64 (0x28 bytes): place it in the declarations by the stack offset of `dead.hdr`. |
| **A never-read copy of a projected or source point is stored in the original but dropped in ours** | The copies are elements of one array: `Vec pp[2]` (origin and point, `fx_rite_w_draw`), `Vec cp[2]` (the two end points, `fx_trails_draw`); plain struct copies are dead-store eliminated, array element stores are not. |
| **The original reads a work array through a strength-reduced pointer per index (`0x2804(rX)` = `live[e][k + 1]`, `0x3200(rY)` = `alpha[e][k]`)** | Plain indexing `sc->live[e][k + 1]`, `sc->alpha[e][k]`, `&sc->pos[e][k + 1]` (MWCC makes the pointer IVs and the `mulli 12`); hand-written walking pointers (`lvp++`) give other registers and frames (`fx_trails_draw`). |
| **Two IVs that start from one zero (`li rA,0; mr rB,rA`) for angles stepped per outer iteration** | The angles are `e * K` products assigned at the top of the loop body (`a = e * 0x6385; b = e * 0x9364;`), not running sums (`fx_trails_place`); for angles that keep counting over an inner loop, `a1 + n * K` with one running counter `n` (`fx_rite_w_place`). |
| **`s16` extensions (`extsh`) of scroll and step values** | `s16` locals for the products and the first value of each pair (`s16 tsu = w->su * w->frame;`, `s16 a = tsu + k * w->du;`, `s32 b = a + du;`), the step fields read once into `s16 du, dv` (`fx_rite_u_draw`). |
| **Field loads at the top in another order than the source (a later read scheduled before an earlier one)** | A single-use local's initialiser is forwarded into its use, so its load moves there; put the other reads after that use (`vv = v0 - fm; du = w->du; dv = w->dv;` in `fx_sup_dome_draw`/`fx_heal_wall_draw`; lane SL1). |
| **`fadds` with the constant first where the original has the variable first (`x + K`)** | Compound assignment: `ctl->src.y += 5.0f;` (mb `_unresolved`), `u1 = u; u1 += 0.125f;` with `f32 u1;` declared before `u` (`fx_cyls16_draw`); `x = x + K` and `u + K` put the constant left, constant-left spelling, `1.0f / 8.0f` and named temps do not help (lane S1). |
| **Two `li 0` where ours has `li rA,0; mr rB,rA` (a counter's zero shared with an IV start)** | A fresh `int` counter for that loop (`fx_vortex_init` cylinder loop, `fx_mb_init` 128-mote loop; `lane_d3/vfresh.py`); drop a cast that became same-type (`(j * -16384) / 128`). The reverse (target `mr`, ours two `li`) wants the second zero set in the for header after the counter: `for (i = 0, d = 0; ...)` (`fx_pairs160_place`; lane S1). |
| **Latch steps of user variables in another order than ours** | Move the step into the for header (`for (k = 0; k < 2; k++, q -= 0xD00)`) and permute the per-iteration `+=` statements (`c, a, b` in `fx_volley_sparks_place`); for a value stepped like an IV, write it as `a = i * K;` at its first use (`fx_volley_place`; lane S1). |
| **A 12-byte template copy `w->f = tpl;` loads all three words before the stores; the target does load, load, store, store, load, store (r3, r0, r0)** | The template is not `const` in the original: a `static const` source cannot alias `w`, so ours hoists the third load. `static Vec tpl` gives the target's order (b7 `fx_b7_a_update`'s `lpos_tpl`; lane SL13); it is the writable-colour form, so it goes into the module's link commit with the data pragma. |
| **Pair statements `a = ...; b = ...;` scheduled the wrong way** | Swap them in the source (`b` before `a` in both `fx_band32_draw` scroll pairs; lane S1). |
| **A used `Vec` element at the wrong stack offset with a callee-saved address register** | One `Vec pt[3]` for both points (`&pt[0]`, `&pt[1]`), the unused third element fills the 16-byte hole (mb `_unresolved`; lane S1). |
| **A late loop's induction temps coloured after the controller and work pointers** (one neighbour short of the second sweep in the dump) | Pass `arg` itself on to the callees (`fx_vk_step(arg, cmd, w)`): the parameter stays live as a coalesced copy beside its typed local, one more neighbour for everything live there (z094 `_unresolved`; lane Z1). |
| **A matrix row address (`idx * 48 + K`) computed in the prologue where the original computes it in the loop preheader** | An index local read at the top (`cur = w->cur;`) and `w->mtx[cur]` at each use, no `MtxPtr` local (`fx_vk_orbs_draw`, `fx_vk_pairs_draw`; lane Z1). |
| **A cast copy of a parameter coloured first** (`FxWaveCtl* ctl = (FxWaveCtl*)sctl;`) | Type the parameter as the view the body uses most and cast at the few other uses (`fx_vk_step(FxWaveCtl* ctl, ...)`, `((FxSlfCtl*)ctl)->nb`; lane Z1). |
| **`addi rX,seed,0x4000` computed in an inner loop in the target, hoisted to the preheader in ours** | Type the angle seeds `s32`, not `int`: the `int` to `long` conversion of the call argument is what gets hoisted (`fx_tr48_trail_place`, `fx_tr48_sparks_place`; lane T1). |
| **A per-iteration float coloured above every named local** | Reuse an earlier dead variable for it (`u0 = s->spark_scale[i][j];` after the uv stores): a variable's second job is a temp (`fx_tr48_sparks_draw`; lane T1). |
| **`v0 + v1 - 1` computes `v1 - 1` first in the target** | Write it without parentheses, `fx->tex_v0 + fx->tex_v1 - 1`; `v0 + (v1 - 1)` gets reassociated to `(v1 + v0) - 1` (`fx_tr48_sparks_draw`; lane T1). |
| **The dump says the original spreads a value over two registers** (`lfs f0` then `fmr f29,f0`; `ana.py` "Values the original spreads over two registers") | The value went through a second variable: `r = w->coil; amp = r; amp2 = 1.5f * r;`. A partial sum kept in a local (`r2 = k * sin(p); r = a + b * sin(q) + r2;`) is reassociated to `r2 + (...)`; write the product in place (`r = a + b * sin(q) + k * sin(p);`, the right operand's call still runs first). A per-row value used in an inner loop (`ia = (s32)ra;`) as an expression at each use becomes a temp coloured above the pointer IVs (b105, lane SL6). |
| **A call result's copy coalesced in one branch, `mr r0,r3; mr r3,rX; mr rT,r0` in the other** | Only temporaries coalesce: the coalescing branch's values are an inline helper's locals (`fx_b128_attach_points`, b123/b128 `_unresolved`; lane V2). |
| **A zero offset loaded right after a discarded call, copied after another** | `0.0f * call(...)`: MWCC folds it to 0 and keeps the call (b123's camera shake; lane V2). |
| **Never-read copy of a projected end kept at its own slot** | `Vec pp[2]` for both ends with `FxPrim1 dead` as the projection slot (`fx_pairs128_draw*`; lane V2). |
| **Strip draw (two projections per segment): copies `pe[n] = ...` read through a callee-saved register (`lwz rX,0(r27)`), `&zr[1]` in a register too** | `Vec* vp; f32* zp;` assigned **at the top of the inner segment loop** (`vp = &dead.pos; zp = &zr[1];`), both projections pass `vp`, copies `pe[0] = *vp;` (set once before the loop, the reads fold to stack offsets). With `FxPrim1 dead`, `Vec pe[2]`, `s16 v = k * 0x20; u0 = (f32)v / 128.0f;` (division: operand order and hoist order), `uv.u = 0` stored before the `v` line, `u8` colour temps (`fx_orbit64b_draw`, `fx_scr80_orbit_draw`, `fx_orbit64e_draw_*`; lane SL57). Lane SL59: a second colour needs its own temps (reusing `cr` delays its loads past the first stores); a per-strand matrix is an index local used in each call (`w->mat[seg]`), not a `MtxPtr` local, so LICM makes the target's register (`fx_streams32_draw`, `fx_wave_*_draw`). |
| **Angle seeds whose start constant is a multiple of their step** (`0x12145` = 7 * `0x2953`, `0x2AF5E` = 7 * `0x6232`), increments placed after the address IVs in the latch | Products of the counter that starts there: `t1 = n * 0x2953 + (n % 3) * 0x2556;` with `n` = 7 stepped in the `for` header (`fx_pairs192_place`; lane B2). `i * K + base` gives the registers but the frontend's own IV order in the latch. |
| **Angle counter reset to 0 before an inner loop and stepped once per iteration**, numbered among the loop's pointer IVs | It is `i * K` written at its use (`fx_burst_p_place`'s third seed `i * 0x3268`, `fx_burst_p_update`'s wobble `i * 0x3565`; lane X2). Seeds that keep running across outer iterations are real variables. |
| **Seeds stored per element that start as `li rA,0; mr rB,rA`** | `s->seed1[i] = i * 0x4820;` products, no running `c1`/`c2` locals (`fx_rings12_place`; lane B2). |
| **A loop-invariant value recomputed inside a loop coloured above a named local (FPR)** | Compute it once before the loop: the recomputed variable becomes a frontend CSE temp numbered above every named local (`fv0` of `fx_burst_p2_draw`; lane B2). |
| **Chained assignment `a[i] = b[i] = x` stores in the wrong order** | The target stores the left member last: swap to `b[i] = a[i] = x` (b085 start). |
| **Loop counters of a step or start: zero copies, `li` vs `mr`, counter/IV registers swapped** | Role search over the counters of every loop (which variable counts which loop, the reset loop reusing the first loop's counter): b085 step and start, `fx_burst_q_init` exact by role alone (`build/cw/worker_tools/b2/rs.py`; lane B2). |
| **Frame 32 bytes off in a ring draw with `GfxPrim dead`, `Vec pts[4]`, four `Mtx`** | `FxPrim1 dead` (64-byte class), `f32 depth[2]` (8-byte class) and `pts` declared before `dead` (`fx_burst_q_rings_draw`; lane B2). |
| **An entry test (`li rX,0; cmpwi rX,N; bge`) before a counted loop the target enters directly** | Declare the counter `int`, not `s32` (`long`): b125 `_unresolved`, `fx_ch125_init` (lane K1; lane L's `fx_spline3`). |
| **A one-ring copy of a ring-loop body (halo, fade)** | Keep the loop as `for (i = 0; i < 1; i++)`: its loop code motion is what puts pool addresses and negations where the target has them (`fx_kuri_fade_draw`; lane K1). |
| **A body that reads a table through a pointer at a byte offset (`cp[1123]`)** | Index the tables (`w->tc[i - 1][j + 1]`): the compiler's own row pointer starts at the work area itself (`fx_ch125_shell_draw`; lane K1). |
| **Angle seeds spilled at the loop end with one `li r0,0` for all their starts (or extra `li 0` stores)** | They are IVs of `i * K` products, not user counters (`fx_b178_orbit_place`: `fn(i * 0x3368)`, `t24 = i * 0x5863 + n * 0x7863`; lane G1x). |
| **All colour bytes loaded before the first colour store; the divisor loaded once** | Compute the colours into `u8` locals first, then store; if the alpha scales them, read the alpha at each use instead of a `ca` local and permute the computation/store orders (`fx_b178_sparks_draw`: g, b, r then a, r, g, b; lane G1x). |
| **`cmpwi i,N; bge` entry guard before an unrolled constant-count loop** | Make the counter `int` (`s32` = `long` keeps the guard; b179 `fn_162_1E90`). The same `int` gives the signed remainder test `cmpwi i,N` (`cmplwi` with `u32`) of an unrolled count that is not a multiple of 8 (stream starts, 100 streams, lane SL71). |
| **A constant-count loop the target unrolls by 4 (not 8) with `add rX,w,i; addi i,i,1` before each copy's byte stores, ours by 8 over a walking pointer** | Write the test as `i != N` (`for (e = 0; e != 16; e++)`, `int e`); and a lone `cmpwi rZ,0` on the shared zero before an if/else that ours keeps in its own `li` (`sel = 0; if (sel == 0)`) is a one-pass loop `for (e = 0; e < 1; e++) { ...; if (e == 0) ... }` (all twelve wave starts; lane SL76). |
| **Running angle seeds (`c1 += K` per spark) numbered in the wrong place against the counters; their `addi`s rotated at the loop end** | Sweep all declaration orders of the int locals with initialisers kept (vr.py, 720 variants in ~4 min; the counters usually go first, `s32 j; s32 i; s32 c1 = ...;`), then permute the increment statements: the target's scheduled order is not its source order (z009 `fx_fs9_b_place` source `c3, c1, c2`). A radius reused as `r = r * sin(c1)` that the target keeps apart from the first `r`: a second named temp (`h = r * sin(c1)`, `y = ...; off.y = y;`); lane SL5. |
| **Angle seed constants that are 7 x K (0x40045 = 7 x 0x9253, 0x2DA5A = 7 x 0x6856); the target keeps one copy of each seed per enclosing loop level, all stepped together (`mr` copies at each loop entry), and does not strength-reduce `n * seed`** | The seeds are products of running counters started at 7: `n = 7` before the loops, `for (j = 0; j < 10; j++, n++)`, `a = n * 0x4953;` per cluster, and per sprite `for (k = 0, t = n; k < 5; k++, t++)` with `t * 0x6856` (or a second counter `m` from 7, `n * (m * 0x9253)`). Where `n = 7` is set fixes where the outer copy is materialised (`fx_b7_sprites_draw` exact, `fx_b7_sprites_place` 77 to 94.9; lane SL20). |
| **`li rN,0; ... cmpwi rN,0` never folded, both angle seeds held twice (a carried copy and an `mr` copy at the inner loop entry, both stepped), point pointer set up in the entry block, `&org` hoisted to the inner preheader** | A one-pass library loop over N = 1 instances around the whole body: `for (sel = 0; sel < 1; sel++)` with `s->org[sel]`, `s->pts[sel][k]` (scratch fields `Vec org[1]; Vec pts[1][64];`) and seeds from a running counter `n = 7` set before the loop (`b1 = a1 + n * K`). The frontend strength-reduces against the outer loop (dump: frontend-01 temps); the backend drops the back edge (`fx_helix64b_place` 14.5 to 90.2, lane SL40). Same form closed `fx_wave_ring`; `fx_wave_helices` has one counter `c = 7` across 16 helices, never reset (lane SL73). |
| **Pool float constants 0.0 and 1.0 loaded before a loop (`ra + 0.0f * rb`, `ra + 1.0f * rb`), and in the inner loop the row base kept in its own register with a separate offset IV (`add r3,rBase,rOff`) instead of one walking pointer** | A two-pass loop MWCC unrolls: `for (i = 0; i < 2; i++) { r = ra + (f32)i * rb; tab[e][i][k] = ...; }` inside the point loop (`fx_wave_fields` 90.8 to 100; lane SL73). |
| **A local reused for several jobs (`r = ...; x = r * ...; ... r = ...;`) whose webs the target colours after the named locals** | The frontend turns each single-block def of a reused local into a temp (`@936`), and temps are coloured first: give each job its own named local (`big`, `small`) and sweep the declaration order (`fx_wave_rings16_pts`; lane SL73). |
| **Two FPRs swapped after the first call of a `K * size * sin(a)` / `K * size * sin(b)` pair (the CSE'd product took the size's register, the target gives it to the first result)** | Compute the product after the first call into its own variable: `sn = sin(a); sz = K * size; sn = sz * sn; cs = sz * sin(b);` (a `sz = K * size;` statement before the call is structural; `sn = (sz = K * size) * sin(a)` also matches). `fx_spray_b_draw10`, lane SL24. |
| **Commutative `add` with the operands the other way round (target `add rD,prod,var`, ours `add rD,var,prod`); source order of the two terms changes nothing** | The frontend puts a leaf variable left of a non-leaf operand whatever the source order, and `x += y` is always `add x,x,y`. Write the sum as one expression with the other non-leaf term first: `a = lap * K2 + n * (k * K) + t;` is reassociated to `lap*K2 + (n*(k*K) + t)` and keeps `prod + t` (spray `fx_spray_b_place10`, lane SL26). |
| **Two loops' FPR values swapped in colour order (inner-loop products coloured before the sizes/radii the target colours first)** | A variable reused in two loops is range-split into frontend temps numbered above every local, so coloured first; give the inner loop its own named locals and place them by declaration (spray `fx_spray_b_place10`, lane SL26: `ox`/`oy`). The same holds for GPRs: reused angle locals (`a`/`b` in both loops) swap with a loop-invariant like `t`; split them (`a2`/`b2`) and re-sweep the declarations (b7 `fx_b7_sprites_place`, lane SL29). |
| **Per-iteration seed counters kept on the stack (`lwz; addi K; stw` at the loop end) in other slots than the target's, relative to the pointer IVs** | Write the seeds as products of the loop index (`t = i * 0x5863 + n * 0x7863`), not as running sums started at 0: the strength-reduced counters are then created next to the pointer IVs and take the target's slots (`fx_orbit64c_place`, lane SL30). |
| **An `i % 2` sign flag stored in its own stack slot in the outer loop, in another slot (and with one `li r0,0` fewer) than the target's** | Write the test in the inner loop (`if (i % 2 != 0)`), not as a named `odd = i % 2;` local before it: the backend hoists the invariant itself into the target's slot. Angle sums all written plain left to right (`ang + v1 + v2 + 0x4000`, `t23 + v3 + v4`); parenthesised forms come out reassociated (`fx_orbit64d_place`, lane SL36). |
| **Two loads of a repeated block coloured the other way round (the block reuses locals set in an earlier block)** | A later block's reads of reused locals become range-split temps created in read order; when the load order is right but the colours are swapped, read each value into the other local (swap the two names in that block only; b7 `fx_b7_rings_place`, lane SL32: `base2 = w->ring[2].amp2; amp2 = w->ring[2].base2;`). Reordering the reads gets the colours but swaps the loads. |
| **`addi rT,b,K; add rD,t,rT` in the target (constant added to the inner term first), ours `add; addi`** | Write the sum plain left to right, `t + b + K`, not `t + (b + K)`: the frontend reassociates the parenthesised form to `(t + b) + K` and keeps the plain one as the target has it (`fx_strands32_place`, lane SL33). |
| **A loop whose counter has its own `li 0` while other zeros are shared** | Give that loop its own counter variable (first web = named); b178's init uses `i, j, k, l, m` (lane G1x). The share is made by the second CSE pass (after loop transforms), even across the exit of an unrolled earlier loop, so ana.py only shows a numbering hint; z009 `fx_fs9_init` gave the b and d loops `k` (lane SL15). |
| **Unrolled init loop: target adds `i + 0x1260` to the work base at each step (`addi; add; stb 0..7(rX)`), ours walks a pointer IV** | `int i` and plain `w->alpha[i] = 0;` (a `u32` counter or a byte-offset form `((u8*)w)[0x1260 + i]` is strength-reduced); a running angle the dump numbers between two pointer IVs is an IV of the counter: `c = i * K;` once per row, not `c += K` (b105 part init and streams; lane SL8). Call result first in `fmuls`: one expression `r = sin(p) * (a + b * sin(q));` (the right operand's call still runs first). |
| **An extra `frsp fA,fB` (float copy) before a loop-invariant `(b.z - a.z) / K` that the target reads straight from the sum's register** | The original hoisted the step itself (`dx = (b.x - a.x) / 7.0f; dz = ...;` before the inner loop). Dump: the frontend left the invariant inside the loop (6-pass loop: copied pointer temps), the backend's loop code motion hoisted the load and the second CSE forwarded the stored sum through an uncoalesced `frsp` (z008 `_unresolved` g-cracks; the 10-pass 9-crack loop in the same function was hoisted by the frontend and has no copy); lane SL7. |
| **A clamp's `0` (`if (x < 0) x = 0;`) loaded into a non-r0 register at the top of the block, before an earlier compare (`li r5,0` above `cmpw stage,0xFFFF`)** | A one-pass loop round the whole if/else with the clamp storing the counter (`for (i = 0; i < 1; i++) { if (...) {...} else { ...; if (x < 0) x = i; } }`): the zero is the counter's own `li` in the merged preheader, a named-local vreg (low number, coloured late). A literal `0` hoisted by loop code motion lands right but keeps its high backend vreg (r0); MWCC hoists only from small loops anyway (`fx_mb_update`, `fx_mz_update`; lane SL19). If the loop also hoists the other branch's clamp constant (`li r0,0x4000` next to the zero) and the target loads it at the store, end that clamp with `break;` (`{ x = 0x4000; break; }`): a block that leaves the loop is not a loop member, so its constant stays put (`fx_streams_update`, lane SL81; in `fx_mb_update` a following `if` in the same branch has the same effect). |
| **Frame 16+ bytes short; the target's `Vec a, b` sit after the `Mtx` with a gap before the next object** | `a`/`b` are the first two elements of a `Vec ln[4]` (class 64, reverse declaration order puts it after `m`); z008 `_unresolved`, lane SL7. A class-4 inlined temp (`fx_sqrtf`'s `y`) below a colour local means the colour is a function-scope local, not an inline helper's (the fade code in place, its colour a file-scope static at the old pool place). |
| **Frame 16 bytes short, int-to-float slots 8 bytes low, and the target keeps `&vb` of two address-taken `Vec va, vb` in a saved GPR** | One `Vec pt[3]` with two elements used (a 36-byte object: the slots start 8 bytes higher, and `&pt[1]` is one CSE'd address); beam template midpoint `_unresolved` of b028, b032, b092, lane SL54. |
| **Repeated blocks that reload the same named locals (`amp = w->ring[k].amp; ...`): the earlier blocks' loads become frontend temps coloured in another order than the target's** | Give one block its own block-scope declarations of the names (b7 `fx_b7_rings_place` ring 0: 22 to 10 FPR words), then sweep the outer declaration order (to 5; lane SL27). Block-locals in every block broke the body. |
| **Two scratch FPRs swapped in a loop that recomputes values the prologue also computed (uv of an atlas cell); int-to-float slots in another order in the prologue** | Separate loop-local temps (`cu0, cv0, cu1, cv1`) instead of reusing the prologue's `fu0..fv1`; the prologue's statement order follows its int-to-float slot order (`fv1` first). `fx_fs9_b_draw`, lane SL16. |
| **The target hoists an `extsh` copy of an `s16` local loaded by `lha` out of the loops (ours uses the `lha` register directly)** | Declare the local `const s16 x = w->x;`: MWCC folds the frontend's hoisted `(int)x` into `mr` for a plain `s16`, but not for a `const` one (SL31: z261, z273). Needs initialised declarations, so the statements before it become initialisers too. |
| **A loop-invariant value hoisted by the backend (high vreg) is coloured high in ours and low in the target (sim2/ana: it must be numbered as a local); or a field load (`lha w->tw`) must be created before the conversions of the locals it is divided with** | A block-scope initialised local at the top of the inner loop body (`s16 cu = (c * 0x40) / 10;`) survives the frontend, unlike a function-scope one; and an assignment inside the first use (`(f32)(a = cu + uu) / (f32)w->tw`, `w->cr[j] * (al = s->doa[j])`) moves the codegen order of the field load before the local's conversion (short lane SL34, z261/z273 exact). |
| **Two frontend CSE temps of one statement pair numbered the wrong way round (`ana.py`: `@s+i` must be created earlier than `@0x4000-p`)** | The repeated sub-expression was a variable reused for a second job: `p = 0x4000 - p;` then `w->c * p / 4096` twice (`fx_discs16_place`, SL38). Swapping operands does not move the temps. |
| **A float constant of a statement after a call is loaded before the call (`lis; addi rX; lfs fN,0(rX)` into a callee-saved FPR) and two instructions short** | A one-pass loop round the call and the statement: `for (i = 0; i < 1; i++) { math_world_to_view(...); zb = 8.0f * s->zr; }` (loop-invariant motion hoists the constant above the call; MWCC then drops the loop). `fx_scrband2_draw` and `_r1`, SL43: 97.22 to 99.42. |
| **Values the target keeps in a dead parameter's register (`mr r29,r3` after `effect_get_arg_c` where `r29` held `cmd`), ours in the function's own callee-saved locals plus a `mr r0,r3` copy** | They are an inline helper's locals: use the existing helper (`fx_set_target_joints4(...)` for the beam family's `BM_JOINTS`, lane SL56) instead of the function's `t0`/`t1`. |
| **A compare (or a store) on a constant-zero register the target shares with earlier zero stores, ours with its own `li 0`** | The late backend CSE replaces a `li 0` with an existing zero register only for frontend temps: a later web of a multi-web variable (renamed `@NNN`) or an inline helper's local, never a single-web named local (lane SL56 dump, `fx_beam_init`). Lane SL67 (the `s32 zero` burst-reset block of the slf, z110 and streams starts): a helper with the zero as a **local** works (`fx_slf271_burst_reset(w)`); a constant **argument** is folded by the frontend and the compare disappears, as it does for an `int`, `u32`, `s16` or `u8` local: only `s32` (long) keeps `zero == 0`. |
| **A pool float hoisted in front of the int-to-float conversion double at the entry (`lis/lfs K` before `lis/lfd 0x4330...`) although ours converts first (`f = (a * (f32)p) / K;` before a loop)** | Compute the value inside the loop that uses it (`f = ...` as the first statement of the point loop): loop code motion hoists the whole invariant expression and puts `K` first (`fx_funnel_helix2` precedent; made the 14 `fx_helix64b_place`/`fx_sphere64_place` includers exact, lane SL49). Precedent finder: `build/cw/worker_tools/SL49/hoistscan.py` (pool `lfs` hoisted before the conversion `lfd` in exact target listings). |
| **A strength-reduced pointer IV or a hoisted address temp (`@ = w`, `s + m * 24`) coloured above two named loop-invariant locals in ours, below them in the target (`ana.py`: "numbered below `t27`")** | The locals were not locals: write `t24 % 0x10000` and `t24 + t23 % 0x3000` inline at their uses in the inner loop (loop code motion makes them temps numbered above the IV). Made the slf `fx_orbit64e_place_*`/`fx_strands40_place_slf` family exact (lane SL61). |
| **A spilled clamped copy compared from its load register with an extra `mr rQ,rLoad` (the target: `lwz r5; cmpwi r5,0; stw r5,72(r1); mr r17,r5`), ours compares `q` or reloads the spill** | Read the field twice: `q = w->prog[i]; ... p0 = w->prog[i];` then clamp `p0`. The frontend CSE makes one load temp copied into both (lane SL61: `fx_strands32_place_z110`, `fx_strands40_place_slf`, `fx_streams48_place_*`). |
| **A start's zero-store loop (`w->lap[u] = 0`, unrolled) keeps its `li 0` in a saved register the target reuses as a later loop's counter (`xoris rS` of `(f32)g`), or the reverse: ours copies the hoisted zero into the next loop's counter (`mr rX,rZ`), the target has its own `li 0`** | The counter the target coalesces with the zero is the same variable as an earlier loop's (`i`, as the exact scr80 start): use it instead of a new `g`; a loop whose counter the target re-materialises gets its own variable (`u32 k` for b023's second table). The same in a step body's projection: `FxPrim1 dead` (`&dead.pos`), `f32 d[2]` (lane SL64: `fx_scrmesh_init*`, `fx_scr23_init`, `fx_scrmesh_step`). |
| **`cmpw rK,rX; bgt` with the constant in a register first (`lis r3,1; addi r3,r3,-1` then the field) where ours has `cmpw rX,rK; blt` for `x >= 0xFFFF`** | Write the test constant-left: `0xFFFF <= w->stage`, `0x8000 <= w->fade` (lane SL66, `fx_wave_update`; the rite/mb bodies already use `0x8000 <= w->prog`). |
| **A range test chain the target lays out as a compare tree (`cmpwi m,2; bge A; cmpwi m,0; bge B; b end; A: cmpwi m,4; bge end; b C`, then-blocks after both tests) where ours has `if (m < 2) { if (m >= 0) ... } else if (m < 4)`** | It is a `switch (m) { case 0: case 1: ...; break; case 2: case 3: ...; break; }` (m2c renders MWCC's binary-search switch as nested range tests). `fx_wave_rings16_draw`, lane SL69. Same lane: a frame address held in a saved register that the loop IVs `mr`-copy (`addi r26,r1,280` then `mr r30,r26`) is a pointer local to the scratch (`s = &sc;`, `fx_wave_update_z061`). |
| **Two call-argument `addi`s swapped at the entry (`addi r4,&sc.src` early, `addi r3,&sc.dst` after the first parameter load; ours a CSE temp for `&sc.dst` in r3 early)** | A scratch pointer `T* sp = &sc;` used for the call (`PSVECSubtract(&sp->dst, &sp->src, &sp->dir)`) **and once after the first frontend block** (`w->p674 = sp->src;` after an inlined helper). Uses only in its own block are copy-propagated away (no change); one later use keeps `sp`, the backend folds the copies to `r1` offsets and `sp` coalesces into r4 (`fx_beam_step`, `fx_b19_step`, lane SL74). |
| **Two volatile values swapped in one block (a value the target gives r0, ours r3 or r6) where `ana.py` says a field-load CSE temp (`@` of `w->col0.a`) and a backend `addi` (`n + 1`) of degree ~32 interfere and the CSE temp is coloured first** | Rerun `rasim.py` on the **pass-2** graph when a variable is spilled (copy `regalloc-gpr-pass-2-*.txt` to a folder as `pass-1`; pass 1 is not the final colouring) and `permnum.py` the nodes: it gives the numbering the target needs. Here: a named `s32 n1 = n + 1` declared first, an **`s32 a0 = w->col0.a;`** declared between it and the `u8` results (a `u8` copy is propagated back into the frontend temp, an `s32` survives as a local), results declared `x1, x2, x3, x4` (lane SL80, `fx_wave_rings16_draw`). |
| **Loop IV increments in another order (`addi k; addi slot; cmpwi k; addi ptr` in the target, ours the pointer IV or `slot++` earlier), or an `addi rX,52` address temp where the target loads `52(rP)`** | Put the extra counter into the for header (`for (k = 0; k < 2; k++, slot++)` with the break before it; `for (j = 0, n = 1; j < 6; j++, n += 2)` instead of `j * 2 + 1`), index the array in the call through a row local (`m = FX_MOD(...); f(w->ids[m][k])`, not `id = &w->ids[...][0]`), then sweep declaration orders (lane SL83, `fx_arc_step`/`fx_arc_init`). |
| **`fmuls f0,f0,f1` with the field loaded before the pool constant, ours `lfs` of the constant first (`x * 0.5f` and `0.5f * x` compile the same)** | Write `x / 2.0f`: the frontend folds it to `* 0.5f` with the field as the first operand (lane SL83, b048 `_unresolved`; `mb_unresolved.inc` has the same `/ 2.0f`). |
| **Entry-block pool `lis` in another order (`lis @dbl`, `lis 0x4330`, `lis K`, `lfs K` before `lfd @dbl`) with identical instructions, and an exact sibling body that has an outer loop over N items** | Write the body as that library body with N = 1: `for (i = 0; i < 1; i++)` round the whole computation and `[1]` arrays indexed by `i` (the loop alone fixes the `lis` order, the indexed arrays the rest). `fx_band2b_place_r2/_r3` as the N = 1 form of the slf `fx_discs10_place_*` (lane SL86). |
| **Loop-top colour locals coloured after a branch's address temp (`w + i` of `w->alpha[i]`), the target has the colours first; re-reading the fields at each store only fixes the first colour** | Reassign the locals from the fields at the top of the branch that needs it (`cr = w->rgb[0]; cg = ...; cb = ...;` repeated after the loop-top reads) and store the locals: with no store between the two reads the frontend CSE makes every colour a temp created before the address temp (lane SL82, `fx_scrgrid_draw`, `fx_mb_draw`). |
| **A dead loop counter (`li rC,0` ... `addi rC,rC,1` beside pointer IVs and `bdnz`) that ours drops; or ours keeps it but the clamped value before the loop takes another register than the target's (rotation of the counter and two pointer IVs)** | Loop over all N elements, one element per iteration (MWCC unrolls it by two and keeps the counter); then, if a value computed before the loop must colour with the counter, the block is an inlined helper (its locals are numbered as temps above the IVs): z257/z269 `_unresolved` through `fx_flare_step_n1`, the flare frame of `fx_flare_step` (lane SL89). |
| **Linking: a static entry function stays in .text (emitted last) although it is defined after the .init pragma** | A `static` prototype in a shared header comes before the pragma, and MWCC binds the section at the first declaration: move the prototype into the module after the pragma (lane SL82, b035/b096/b151 starts). |
| **An if/else that sets one local (`if (c) r = A; else r = B;`) whose value sits in a backend temp (`ana.py`: a `fadds` node numbered after the frontend temps) where the target colours the named local** | The frontend made it an ECOND (one assignment per branch). Two statements per branch through a scratch local (`f1 = k * math_sin(p); r = k0 + f1;`) keep the if/else; a bare call result in the local is not enough. And a hoisted loop-invariant temp (`@ = iv / 12`) coloured like a named local: name it in the outer loop (`pb = (i * -0x1800) / 12;`), then sweep declarations (lane SL87, `fx_scr80_swarm_place`, `fx_s80b_init`). |
| **A switch-shaped compare chain on a constant (`li r3,0; cmpwi r3,0; beq A; blt end; cmpwi r3,3; bge end; b B`) where `m = 0;` plus a `switch` folds away; or six user phase counters (`p0 += K` per point) that colour below the compiler IVs; or `mr rP,rS` plus `916(rP)` stores where ours makes an `addi` pointer temp** | The band loop of the library body run for one band, `for (m = 0; m < 1; m++) { switch (m) { case 0: ...; case 1: case 2: ... } ... }` (b137's instance of the same body loops `m < 3`); the phases as index products `p + i * K` at each use (strength reduction makes them IVs created after the others); the points indexed at each use `s->pts[j][i]` instead of a stepped `pt` (`fx_arc_draw`, `fx_arc_place`, lane SL85). |
| **Hoisted loop invariants (`e % 2`, `e % 2 + 4`, `e % 3 + 5`) coloured in another order, register-only; `ana.py` says a frontend temp `@ = (e % 2)` (type `int`) must be created after the others** | An `x % 2 == 0` test makes the frontend create an `int` temp at its first use; `!(x % 2)` does not, so the later uses create it. Also: a variant whose load the target hoists (`lwz` of `w->tgt16[e]` early, ours after a branch) wants the index in a named `s32 tg = w->tgt16[e];` at the top of the body (lane SL90, `fx_wave_twist12_b137`, the z061 wave draws). |
| **The hoisted int-to-float magic double (`lfd fN,8(rPool)` in a loop preheader) coloured in another order, FPR only** | The backend creates that `lfd` at the first conversion it generates in the loop body; move the statement with the `(f32)i` conversion above the loads that come before it (`vv = ...` above the `dp[0]`/`dp[1]` depth reads: `fx_arc_draw_b137`, lane SL92). Check with `rasim.py --what renum:fMAGIC:N` first. |
| **A field reloaded (`lwz r0,68(r30)`) at an if-join where the target keeps the earlier value; the frontend dump shows `EINDIRECT long` there and `EINDIRECT int` in the earlier CSE'd reads** | The compare partner is an `s32` (`long`) local: declare it `int` (`int lim;` in `w->stage < lim`), and the frontend CSE temp covers the read. Also: an increment the target keeps in only one unrolled copy, never read, is a reused counter whose variable is read later (`fin++` for the finished sparks, `fin = 0` at the top; a fresh dead `n++` is deleted entirely) (`fx_scr23_step`, lane SL92). |

### 4a. Stack layout (GC/1.3.2)

Address-taken locals are sorted ascending by size **rounded up to a power of two** (4, 8, 16, 32, 64, 128...); within a class
in reverse declaration order; block-scope and inlined locals after function-scope ones. Every "hole" is the unused part of a
real object. Map each original offset to an object (the call it feeds), give each its class, then:

| Hole | Construct |
|---|---|
| Depth out-parameter of `math_prim_to_view` in the 16 class | `f32 depth[3]` (triangle) / `[4]` (quad); `f32 depth[2]` for an 8-byte slot (`fx_model8_draw`). |
| 4 bytes before / after a projected point (`math_world_to_view`) | `FxProjSlot vp;` pass `&vp.pos` (`FxProjSlot24` in the flare). |
| Dead one-vertex prim (tag 0x28) next to the point | `FxPrim1 dead;` (40 bytes, 64 class): the projected point is its vertex position. Try it first wherever `GfxPrim dead` + `FxProjSlot` or a padded prim appears. |
| 12 bytes above a corner array | `Vec c[5]` with four used. |
| UVs lowest of all | Separate `GfxUV` locals (8 class), not `GfxUV uv[4]`. |
| One switch case's temp above others | That temp at function scope. |
| Scratch struct size | `frame - saved registers - 0x18`; at least as big as the largest callee view (see section 7). |
| `behav_check` "STK constant stores at sp+X (same frame layout)" with the two sides' values swapped between two offsets | Two equal-size locals declared in the other order (z171 `fn_37_1DD8`: `interest` before `eye`, exact). |

A local aggregate that is written and fully forwarded keeps its slot; one declared but unused does not. Frames larger than
32 KB are split into two `stwu`.

### 4b. Pool and `.rodata`

- Literals are pooled when a function is compiled; local aggregate templates when the declaration is parsed (even unused).
- A run `0.99 3.5 0x00000002` that no `lfs` loads (the target copies it with three `lwz`) is a block-scope
  `HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };`; three field stores leave the `2` out of the pool (`fx_wave_update`, lane SL63).
- The pool-prefix family's 0x1C block `00FF00FF 0 0 0 0 0.1 0` = three unused initialised locals at the top of `_unresolved`
  (`GXColor col`, `Vec pos`, `Vec up`); in all 157 pool-prefix modules, in none of the `pool_head_a` ones. The templates carry them.
  A family `_unresolved` include that lacks them leaves the whole family's pool 0x1C short (`spire_unresolved.inc`, lane SL37).
- An unowned run of literals right after the pool prefix is a stripped library start state: a `*_dead.inc` stand-in, or the
  real library init included uncalled (section 5). A slot whose only users are inits, between two library bodies, is one.
- A literal block shared word for word by sibling modules whose starts use other values is an uncalled library start: include it at the block's place and move each module's own start after `_unresolved` (duet trio; lane D1).
- One `_unresolved` static that sits among the bodies' templates, apart from its siblings, is defined at that place in the
  source: a `static inline` helper's static, or a file-scope `static const` (z008's screen-fade colour `c_fade`: lane SL3
  used a helper, lane SL7 found the stack wants the fade code in place with a file-scope colour).
- A stripped library body can also be restored by including a real body nothing calls (`fx_tails_step` in b059/b167-b169).
  It may belong to another family: b009's `fx_scr9_place` is the 10, -320, 240, 0.03125 run of the scrmesh modules (lane SL50).
- A file-scope `static const` is emitted even unused: keep shared tables out of `fxlib.h` (`atlas_tbl.inc` lesson).
- A shared table is a file-scope `static const` struct copied into a local (`FxAtlas atlas = fx_atlas_tbl;`).
- Do not include `<libc/math.h>` in a module; use `fx_sqrtf`.
- A stand-in that must put a literal before a template needs two functions: templates are pooled at parse, literals at compile (`b178/fx_b178_field_dead.inc`).
- A product with a reciprocal constant in a loop puts its literal where the hoisted invariant lands; the division form keeps
  source order.
- A single-use literal loaded as `lis; addi rX; lfs 0(rX)` (rX not the `lis` register) is not a CSE: every literal starts as
  `lis/addi/lfs 0` and the final peephole folds the `addi` only when the allocator gives it the `lis` register. The target's
  first scheduler put other `lis` (hoisted loop literals) between the `addi` and the load: move the multiplied local's read
  next to the literal's use (`k9C = w->k9C;` right before `k30 = 0.3f * k9C;`), and give a loop invariant with a literal its
  own variable before the inner loop (`fx_spray_b_place10`, lane SL17; `mwdump` `backend-14` shows the pre-RA order).
- In the writable-colour form non-const statics land in `.rodata` in declaration order, after the const ones only if declared
  later. Loads from a writable static stay below earlier stores through `w` while pool literals hoist past them: if the
  target loads a static `Vec`/colour template late but its literals early, the template is non-const too (z180's four pose
  `Vec`s; two equal colours used in two cases are two statics there).
- The data pragma can go **right before `_unresolved`** instead of after `fxlib.h`: the library bodies above it keep their
  jump tables (and other writable statics) in `.data` while `_unresolved`'s writable colours go to `.rodata` (z008: `.data`
  0x20-byte table kept, `data_check` clean in the writable form; lane SL7). It does not help b176/z098: their table belongs to `_unresolved` itself (ruled 2026-10-27, hard-functions.md).
  When a library body above `_unresolved` has writable statics too (`fx_burst_step` with an empty `FX_BURST_COLOR_QUAL`), put the
  pragma right before that body's include instead, or its statics go to `.data` (b159: every later pool offset 8 short; lane SL12).

### 4c. Inline mode

`cflags_effect` is `-inline noauto` (only `inline`-declared helpers inline; `deferred` breaks b039's pool; `auto` inlines
`fx_strip_quad` into its callers, which the original calls). Under `noauto` MWCC inlines `inline` functions only below a size
limit, so bodies that look like an inlined constant-argument helper (`fx_scrband_draw`, `fx_wave_table_draw`,
`fx_halo33_draw`: `li r0,0; cmpwi r0,0` and a copy of `s`) cannot be written that way: open question, no change without evidence. (`fx_halo33_draw` was solved without a helper: 2-D ring arrays indexed by `m`, lane SL48.)

- **A user step lands last in the latch** (lane X1): the backend sinks `x += K` to the end of the latch block past every compiler
  IV step; a seed the target steps between IVs is an IV (`ca + i * K` at its use). If the product that starts it is written
  straight into the IV register, make the base a second web (`ca = w->frame; ca = w->seed * ca;`, `fx_sphere32_place`).
- **A screen constant reloaded inside the loop** (lane X1): `x = hw; y = hh;` inside the loop, the plain corner stores from
  `x`/`y`, then `y += f; x += f;` (`fx_kuri_fade_place`, `fx_slf_halo_place`); `hw += f` gets renamed and propagated away.
- **Copy loop-invariant points from a non-address-taken copy** (lane X1, b179 glow): `q.v[k].pos = c;` keeps the words in saved
  registers (frame and saved-GPR count of the target), `= vp.pos` reloads them after every call.

## 5. Accepted and not accepted

Accepted (rows in `docs/hard-functions.md` "Fakematches" where they are stand-ins):
- Pool stand-ins: `pool_prefix.inc`, `pool_head_a.inc`, and the `*_dead.inc` family (`fx_swirl_init_dead`,
  `fx_swirl4_init_dead`, `fx_streams_init_dead`, `fx_flare_init_dead`, `fx_mb_dead`, `fx_orb64_dead`, `fx_fnp_dead_a/b/c`,
  `fx_fn_dead_b`, `fx_fn_init2_dead`, `fx_motes256_init_dead`, `fx_dp1b_init_dead`, `fx_surge_init_dead`, `fx_vortex_init_dead`,
  `fx_grid128_init_dead`, `fx_tail03_dead`). Name a new one `<family>/fx_<family>_..._dead.inc`, add its row.
- Real library bodies included but not called (link lane 10: z097/z149 `fx_dual128_init_p1` as `fx_dual128_init_lib`, z111 `fx_dual256_init_p1` as `fx_dual256_init_lib`, z261/z273 that one plus `fx_motes128d_place`; b079 `fx_scr9_init`, b150 `fx_grid_init_p7`, b118 `fx_swirl2_init_p1`,
  b162/b163/b181/b182 `fx_fn_init1`, b078/b106 the funnel second part, b075 `fx_rings_step`).
- The two section pragmas in linked modules only (section 1).
- Helpers in `fxlib.h`: `fx_fabs`, `fx_tex_status`, `fx_sqrtf`, `fx_atan2`, `fx_find_free_*`, `fx_set_target_joints`/`_2`/`_3`,
  `fx_beam_aim`, `fx_beam_mtx`; module-local inline helpers that do real work (`fx_aim_mtx` in b131, `fx_volley_aim`,
  `fx_light_step`).
- One-pass loops `for (m = 0; m < 1; m++)` / `for (i = 0; i < 1; i++)` (a loop preheader), and empty loops the target really has
  (z257's `for (i = 0; i < ctl->nb; i++) {}`, unrolled in the target).
- Original bugs reproduced: uninitialised reads and returns (`fx_orbs100_draw` base, `fx_fn_init2b` ret, `fx_fnline_draw`
  `depth[8]`), out-of-bounds `Vec c[3]` writes, all under `#ifndef TARGET_PC` with a safe PC branch.

Not accepted: empty `if`s, `volatile`, invented wrappers whose only job is operand order, no-op casts or masks, self-assignments,
comma tricks (permuter junk; `tools/permuter_filter.py` flags them). A permuter output is only a hint (e.g. a no-op mask meant
"another expression node here"); check it for changed semantics.

## 6. Known WARN classes of `equiv_check` (modules)

Benign, listed in effect-lib "Known WARNs": dead induction variables stepped by 3 (`constant 3 missing`: `fx_wave_fields`,
`fx_wave_helices`, `fx_rite_v_place`); `lis` vs `addis` of the same step sum (trail inits); strength-reduced `(i << 16) / 32`
(`0x800` extra); `mulli` folded (`fx_trails_draw`, `fx_orbs100_draw` family); constants read through a spilled pool anchor
(field offsets 88/8/28/96: wave and rite draws); `str '?}p'` from the atlas copy loop (`subi rN, anchor, 4`); `_savegpr` extra
(one more saved register); the b143 writable-`.rodata` pragma. Retargeted `_rN`/`_nN`/`_pN` copies inherit their source's WARN;
any other WARN on them is real. A WARN on a constant or offset is a bug until shown otherwise. `equiv_check` does not see:
constant stores (`stconst.py`), an argument left in r3 (`scan_r3.py`), wrong scratch sizes, wrong shifts in some cases.

## 7. PC-build hazards (keep the GameCube object byte-identical)

- **Division by a variable:** `FX_DIV(a, n)` / `FX_MOD(a, n)` for every divisor that is not a non-zero constant (x64 traps on
  zero; the console gives quotient 0/-1, remainder = dividend). `divscan.py` lists the original's `divw`.
- **Pointer members** of effect structs are `T* FX_P32 p` (4 bytes on PC, so every view keeps the console layout). Texture
  pointers (`GameTexBuf*`) are handled by the PC build itself. Avoid other pointer members.
- **Scratch sizes:** a body that hands a stack scratch to callees declares it at least as big as the largest callee view. When
  the console frame is smaller (callees write into its padding), pad under `TARGET_PC` only (`FxZ30UpdBScratch`,
  `fx_fn_update`). An undersized scratch crashed the PC self test (`fx_fnp_update`, run 18).
  "Callee view" includes a callee that takes a generic family type (`FxWaveScratch` is 0x5DB8 bytes): casting a smaller module
  scratch to it counts, even if the callee only touches the start. Run 31 missed two (`FxZ110Scratch` 4 bytes short: a stack-cookie
  crash in the PC self test; `FxWaveScratch_b137` against the generic view), padded under `TARGET_PC` by the orchestrator.
  Size every scratch against each callee prototype's pointer type, not only the fields it reads.
- **Prototypes before use**, always: the PC build compiles effect sources with `-Werror=implicit-function-declaration`.
  Intrinsics too (`extern f64 __frsqrte(f64)` is in `fxlib.h`; without it every `fx_sqrtf` was infinite on PC and every aim
  went vertical). Game functions through their headers (`game/card_data.h` for `monster_get_size`).
- **Struct tags:** a prototype whose parameter names a `struct Tag` not yet declared makes the tag local to that prototype in
  C (clang rejects the later call). Put `struct Tag;` at file scope first (`fxfnfl.h`, `fxlib.h`, `fxz30.h` do).
- **Original uninitialised reads/returns and out-of-bounds writes** stay under `#ifndef TARGET_PC`, with a defined value or a
  bigger array on PC (`base = 0`, `ret = 0`, `Vec c[4]`).
- A struct that copies part of a pointer-bearing struct must be typed with its members under `TARGET_PC`, not a byte block
  (matching-notes section 8).
- Run `pcchk.py MODULE...` (x64 clang syntax check with `TARGET_PC` and `-Werror=implicit-function-declaration`).

## 8. Lane hygiene

- **Never rewrite a shared `.inc` that other modules include.** Add a variant (`_rN`, `_nN`, `_pN`, a family name, or a
  `_<module>` suffix such as `fx_dual256_init_z261.inc`). A rewrite of `fx_orbit64b_place_r4` broke z132's copy once.
  Code-neutral signature changes (an unused extra parameter) are fine if every includer still compiles identically.
- **Check a name is free** before registering: `git ls-files 'src/effect/lib/*/<name>.inc'` and
  `grep <name> config/GYFEA4/effect_names.txt` (run 20 overwrote `fx_model8_mtx_r1.inc`). Parallel b and z lanes: use distinctive
  family names.
- Commit `src/`, `include/` and `config/` together (the batch rollback is `git checkout -- src config`; a body committed without
  its registry entry loses it). Never edit while a batch driver runs. Take back failed batch commits with `git revert`, newest
  first, or a reset (not `unregister.py` once later retargets sit on top).
- After any `module_bodies.py --sync`: `git checkout` z088, z269 and b117.c if they changed.
- Read the template's v values of UV templates and pool colours from the draft (`run9/vals.py`) before copying a sibling.
- Keep scripts in the worktree's `build/` and list them in the report; the orchestrator copies them to
  `build/cw/worker_tools/effect_modules/<run>/`.
- New facts about the game go into `docs/game-engine.md` (original quirks: handbook 3.7, effect modules 4.4).

## 9. Index into `docs/effect-lib.md`

| Topic | Sections |
|---|---|
| Layout, registry, workflow, early compiler facts | "Layout", "Registry and renaming", "Workflow for a body", "What the bodies showed about the compiler", "Inline mode" |
| Pool prefix, tail block, unused locals, stand-ins | "The common `.rodata` prefix", eleventh run (Codegen), "Swirl family pool and polishing", "Small fixes", "Near links 2", eighteenth run |
| Known WARNs | "Known WARNs of `tools/equiv_check.py`" |
| Sibling tools and `gate.py` | "Shared source for siblings", fourth to sixth runs |
| Scans (r3, frames) | seventh run |
| Stack holes, `FxProjSlot`, `FxPrim1` | "Stack holes" (in "Matching trial"), "FxProjSlot rollout", "Funnel family polishing" |
| Division form, operand order | "Matching trial" |
| Call-first products, start helpers | "Swirl linking lane and call-first multiplies" |
| Light template | tenth run |
| Linking, pragmas | "First linked modules after z310", "Swirl modules linked", "Near links lane" |
| `FX_DIV`, `__frsqrte` | twelfth run Part 1, "`fx_sqrtf` and the intrinsic `__frsqrte`" |
| `void* arg`, indexed arrays | thirteenth run, "z276/z278 linked" |
| u8 colour locals, alpha read in use | "Permuter chain 3 review", "u8 colour locals sweep", "Near links 2" |
| Shape levers for colouring | "b143, b131, z098 lane" |
| Counter vs induction variable, `fx_fabs` | "Near links lane" (Levers) |
| Matrix block written out | twenty-fourth run |
| What is left | each lane's last "Left" list; `docs/hard-functions.md` |
- **Running counter across nested loops** (link lane F): two persistent angles stepped per point over two helices were one counter `m` (`a + m * step`), not user counters plus per-helix copies (`fx_funnel_helix2`, `fx_shells2_place`). A loop-invariant value assigned inside the inner loop (`rad = ...;`) can be the original (hoisted by MWCC).
- **Write sums left to right** (`a = ang + v1 + v2;`): a parenthesised `ang + (v1 + v2)` reassociates and can rotate the whole register assignment, parameters included (`fx_orbit64_place`). `build/lf/regmap.py` (lane F) shows the permutation.
- **Family `_unresolved` bodies** (link lane 6): the burst/ribbon family takes the same dozen choices in every module (arg copy position, ribbon by index, ring-clear and noise counters, spawn blocks by index with the rand() delay drawn first, chained lives, small store orders, `rv` probe without `tv`); search them as a product (`build/link6/famrun.py`) instead of by hand: 15 modules linked in one lane.
- **Camera shake and light are inline helpers** (`fx_cam_shake_step`, `common/shake_step.inc`; `fx_light_step`/`_c`) where their temporaries (`sv`, `col`, the light descriptors) sit lowest in the frame, in inlining order (b047, b145, b165).
- **A counter that is `i * 3 + j`** (b154's strip parity): the target's extra register stepped by 3 in the outer loop and copied into the inner is a compiler induction variable from `(i * 3 + j) & 1`, not a user `k++`.
- **Two-point loops: `p = &pts[j];` at the top of the body** (link lane 7: b148, b090, b120), not `p = pts; ... p++`: fixes the p/slot/j rotation together with a counter-role search over all loops (`build/e7/roles.py`).
- **Swap temps of the corner-rotation switch** (`fx_bounce_step`, `fx_spinquads_step`; lane 7): `f32 depth[4]`, cases 1 and 3 at function scope, case 2 block-scope `Vec t1; Vec t0;` as two separate swaps, the corners as chained stores (`c[1].x = c[2].x = sz;` ...).
- **A stack block re-read every iteration is an inline helper's parameter block** again in `fx_bolts_step` (`FxBoltPath`, `fx_bolt_path(&hx)`; 86.6 -> 96.6%).
- **A table template before the colour statics** is a `static const` struct copied into a local after the first call (b104's `B104Counts`).
- **A stack address kept in a callee-saved register, used only at displacement 0** (`addi r30,r1,K` before the loop; `lwz/stw 0(r30)`, `mr r3,r30`, `addi r4,r30,-4` for a struct copy, while `K+1(r1)` stays frame-relative): the object is an array element or member at a non-zero offset (`FxQuadPos q[2]`, `q[1]` for the current quad, `q[0]` for the previous one), whose address MWCC hoists as an expression; a plain local's address is a leaf and is never hoisted. The bitfield header stores join it only when they go through an inline helper on a pointer (`fx_prim_hdr(GfxPrim* p, flags, tag, prog)`; `fx_bolts_step`, link lane 8).
- **Several `Vec` copies of a corner array whose stack slots are 12 bytes apart with gaps** are elements of arrays of the same length: `fx_tubes_step`'s previous and first corners are `Vec pa[8], pb[8], fa[8], fb[8]` (elements 1, 2, 5 and 0, 3, 4 used), not twelve `Vec`s (frame 0x3E0 exact; link lane 8).
- **A block that is a copy of another with two axes swapped keeps the per-vertex store order of the copy** (`v[k].z, .y, .x` in the second half of `fx_tubes_step`); a reversed run of stores is a chain (`v[3].x = v[3].y = v[3].z = 0.0f`).
- **The `p` local of the two-point spawn loops** goes right after `ot` among the declarations, with `p = &pts[j]` at the loop top and the loop counters searched as roles (b103: the 0x20 loop on `k`, the motes loop on `i`); the point zero stores in z/y pairs; beam and mote lives chained (`life = life_max = 0x18`); the noise fill as `fx_noise_fill` (link lane 8).
- **A module whose own init has the same body as the library's stripped start** (link lane 9: b012, b033, b036, b038): include the library copy uncalled under another name at its pool place (`#define fx_grid_init_p6 fx_grid_init_lib` / `#include` / `#undef`, the work typedef is include-guarded) and the module's own init after `_unresolved` (declared after the `.init` pragma). Missing literals of a stripped library: try including the library bodies a sibling module calls (`fx_spline3`, `fx_splines_step`, `fx_tails_step`, `fx_strips_step`, `fx_rings_step`, the 256-mote part) before writing a `_dead` stand-in; `build/e9/findseq.py` finds the run of words in other modules' pools and so the body that owns it.
- **Disc/beam/tail/debris family `_unresolved`** (b095, b108, b109, b112, b144): the two target points are `Vec pt[2]`, rotation updates `rot.y += K`, running tail delays are `k * 2` of the inner counter, the beam seed `(rand() >> 4) & 0xFF`, the debris delay a `u8`; then a counter-role search (b109's outer loop counts with `cmd`, b112's tails loop on `j`/`k` as in b059) and a declaration permutation. b144 computes `dy` with `dx`/`dz` before the square root.
- **Unrolled init loops**: the shape of the exact `fx_motes256_init_p3` (`int` counter, `w->alpha[i] = 0`, `return fx_tex_status(w->tex)`) fixed `fx_motes256_init` and `_p1`; `fx_path_init` wants signed counters for the nested loops with the innermost declared first.
- **Orb library**: `fx_orbs_draw` exact in all 24 includers from `fx_orbs_draw_a`'s statement shape plus the uv divisions in the order `v1, u0, u1, v0` (declared `v1, u1, v0, u0`); `fx_orbs_step` progress as `w->prog_x[i] += w->base_x + w->rate_x * w->frame;`; the dual128 inits store `f338` before `f33c` (not the base `fx_dual128_init`).
- **A float temp coalesced with another value**: reuse the first block's variable (`ra`) for the second radius instead of a new `rb` (`fx_motes128f_place_n1`); found by a product over which variable takes each value.
- **A value that is the same in every iteration, written inside the loop** (link lane 10): MWCC hoists it, and where it is written decides the order of the loop's induction pointers and temps. `fx_path_draw_bc`'s ring C angle `a = j * 0x6580 + (j % 5) * 0x6983` inside the inner `if` (not in the middle loop), b104's twist angles `wa`/`wb` inside the `if (slot >= 0)` block (fixed the `k` conversion temps). Try the innermost place first.
- **One variable per role, also for values the C could share** (link lane 10): `fx_path_place_bc`'s second ring keeps its clamped progress in its own `pc` (with `p` the target's store of 0 to `live_c` shared the clamped register); the first ring's two products go into their own temps before the calls (`y = ...; r = ...; h = __fabs(y * fn(a + 0x4000)); r = r * fn(a);`). Which float name takes which value is a search dimension (`x`/`r`/`y` products; `build/e10/s_pbc5.py`).
- **A running angle seed as a user variable** (`a3 = 0x5423; ... a3 += 0x5853;` in `fx_dpath_place_a`) instead of `i * 0x5853 + 0x5423` when the target's register for it is the lowest of the loop (user running variables can sit below compiler induction variables); in `fx_dpath_swarm_place` the order of the three `aN += K` statements at the loop end set the order of their registers.
- **Declaration order fixed counters** that are only assigned later: `fx_dual256_step` `done` before `fin` (exact in z111, b091, b093, b147), `fx_dpath_step` `fin, sw, done, ta, sa, sb, tb`, `fx_dpath_place_a` `q` before `i`, `fx_dpath_draw_a` `i` before `ot`.
- **A pointer argument the original passes is the caller's live register**: `fx_motes256_place(ctl, ...)` in `fx_dual256_step` (the callee ignores it; `NULL` cost a `li r3,0` and a schedule change).
- **A module's own start compiled into `.init` whose prototype was in `fxlib.h`** lands in `.text` (the REL check fails): move the prototype into the module after the `.init` pragma (`fx_dual256_init`, z111).
- **Step variables of a `for` whose step clause advances them** start in the header too: `for (i = 0, d2 = 0x5358; i < 48; i++, d2 += 0x1358, ...)` (`fx_heal_motes_place`, `fx_sup_motes_place`: the target sets `i = 0` before the colour conversion's `clrlwi`).
- **Scripted searches used in lane 10** (`build/e10/`): `srch.py MOD FN BASE.c GEN.py` (compile and score every variant), generators `g_alts.py` (product of text alternatives), `g_declperm.py` (declaration permutations), `g_roles.py` (loop-counter roles), `g_combo.py`, `g_initperm.py`; `inst.py` copies a function from a variant into its `.inc`; `litscan.py MOD OFF HEX...` lists library bodies whose new literals start with a missing `.rodata` run; `rodsc.py` checks `.rodata` of include variants.
- **A struct base the target keeps in a register (`addi rX,w,off`, then `0(rX)`, `4(rX)` ...) can be an inlined pool step** written like the library's steps (link lane 12): b057/b061's afterimage block is `fx_afterimages_step(&w->ai, 1, w->frame)` with `for (i = 0; i < n; i++) { if (i != 0) ai++; if (...) battle_model_afterimage(...); }` (`src/effect/lib/common/afterimage_step.inc`). Helpers on `(ai, frame)` without the count loop, a local `ai`, one-pass loops and `void*` parameters all fold the base into the displacements. The test `ai->start && !(frame & ai->mask) && ...` (no `!= 0`, `frame & mask` in that order) set the last volatile registers.
- **Burst/ribbon `_unresolved` leftovers after `famrun.py`** (link lane 12): b069's tube lives chained `life = life_max = 0x16` (that fixed a separate `li` for the ring-clear counter); b057 needed `fx_noise_fill` (`common/noise_fill.inc`), a `u8` mote delay (an `s8` adds an `extsb`) and the chained colour `color.r = color.g = color.b = 0x90` (store order 42 before 41).
- **Declaration order does not move `fx_tubes_step`'s registers at all** (link lane 12: 1,080 orders of `i, j, k, n, n4, tick` with and without a named `segs` give the same score): its leftover is decided by the interference graph, not by declaration places.
- **Raw `battle_model_set_attach_joint` start blocks are the joint helpers** (link lane 11): a start that reads `effect_get_arg_c()`/`_b()` and sets attachment points is `fx_set_target_joints2/3` (b045: 33 -> 0 words; its own variables never existed) or the new `fx_set_target_joints4` (b015). Search the remaining unlinked starts for the raw pattern first.
- **A 16-iteration loop with two copies of the body is a 32-iteration loop MWCC unrolled** (link lane 11, `fx_rib_step`: the target keeps the counter alive with one `addi` per two copies); the scr9 counters were the same.
- **Two counters of unsigned type** (link lane 11, `fx_gr45_init`, `fx_gi24_init`): the spark loop on a `u32` declared after the grid counter, the grid point loop on the earlier `u32`; only then does the inner loop lose its zero-trip guard (`li` for the induction start instead of `mr` from the counter). In a module that includes the library copy of its own start, edit the `.inc` (the uncalled copy comes first in an inlined test file).
- **A scratch area sized bigger than the original frame shifts the conversion temps** (`fx_rib_step`: 0x19B8 -> 0x1984, the end of the original frame; every callee view still fits): read the frame size before polishing registers.
- **`Vec v[3]` for two used points** (link lane 11, b015 `_unresolved`: `&v[1]` hoisted into a callee-saved register, the third element only sizes the stack), the precedent of b116/b142's `Vec pt[3]`.
- **Header store order differs per prim**: `fx_rib_draw`'s flat quad stores flags, tag, count_m1 (the textured one flags, count_m1, tag); search the order per header.
- **Pass the controller on as `arg`** (link lane 13): when a `void* arg` copied into a typed `ctl` has the right registers but the copy is scheduled after the first call's scratch `addi` (or after the pool anchor's `lis`), the original passed `arg` itself to the callees and used `ctl` only for fields: the parameter then stays live past the first call, its homing copy goes to the entry and `ctl` coalesces with it (`fx_sup_update`, `fx_heal_update`, z151 `_unresolved`: 2-3 words to 0). The typed-parameter form gets the schedule but colours the controller with the parameters.
- **A free-slot search that swaps its pointer and count registers is an indexed loop** (link lane 13, `fx_tailgen_step`): `for (i = 0; i < n; i++) if (p[i].life == 0) return i;` in an inline helper instead of the pointer-walking `fx_find_free_tail2`; then a `T* t = &tails[slot];` spawn pointer gave the declaration-order rule something to work with.
- **A z-twin of a linked b-module with other work offsets**: write its bodies statement for statement like the exact b-module bodies (same locals, counters, header order, u8 colour locals), only the field names changing (z039 from b015: five bodies exact at the first compile, the sixth after one counter-role search); copy its `.rodata` arrangement too (uncalled library start, `*_dead.inc`, own starts after `_unresolved`, template locals).
- **Rebuild stale retargets from the exact base first** (link lane 14): a `_rN`/`_nN` body written before its base was exact keeps the old shape; the base's body with the target's types, loop bounds and own changes (`build/e14/ancdiff.py` shows them) is usually exact at once (26 bodies, two behaviour fixes among them).
- **A running base `acc = C; ... acc += K` with `C` a multiple of `K`** is `j * K` of a counter that starts at `C / K` (`fx_rings3_draw`: `j * 0x9580`, j from 7): the strength-reduced value is then updated right after `j++`, as in the target. Also `fx_b7_pairs_place` (lane SL23: `0x43845 = 7 * 0x9A53`, `0x1CF5E = 7 * 0x4232`, `n` from 7; symptom: an outer copy of each base stepped in the inner loop plus an inner copy started from it, three IVs spilled).
- **Two counters stepped together** go in one `for` header (`for (i = 0, j = 7; i < 16; i++, j++)`, `fx_rings3_place`), and a value that only grows with the loop (`a += 0x3268`) is `i * K` (an induction temporary, coloured with the pointers).
- **Float temps reused in rotation per block**: when the second and third copies of a block take the first copy's float registers in another order, the source loads the fields into the same four variables in a rotated assignment (`fx_rings3_place`); search the 24 x 24 name permutations of the later blocks (rename variables only, never field names).
- **A 0-or-value assignment as if/else** (`if (odd) off = phase; else off = 0;`, `fx_lattice5_place`): an initialiser plus `if` gives a different block layout (`b` over `li`).
- **Data pragma and a module `.bss` pointer** (link lane L3, b161): `#pragma section data_type ".rodata" ".rodata"` also sends uninitialised statics to `.rodata`; a module that has one (`fx_b161_last`) defines it before the pragma, which then sits right before `_unresolved`.
- **A stripped library body found by its uv templates** (L3): b161's 0x20-byte `.rodata` gap `0 0 0 0 0 1 0 1` was `fx_rings_step`'s four uv templates; the uncalled body included after `fx_loops_step` made `.rodata` identical and `fx_blur_step`/`fx_screenglow_step` exact.
- **A second `Vec` for a second use** (L3): b161 case 0x68 projects into its own `Vec gp` (a 12-byte frame hole below `tv`), b159's debris block its own `Vec rot`; found by mapping every target stack offset to the call it feeds (`build/cw/worker_tools/l3/suse.py`).
- **`s32` loop counter keeps a zero-trip guard** (`li r0,0; cmpwi r0,24; bge`) before an unrolled CTR loop; `int i` removes it (b161 beam position loop, like `fx_spline3`).
- **End-square prims of a bridge/bolt draw** are `FxQuadPos qp[2]` with the headers through an inline setter (`fx_b159_prim_hdr`, the shape of `fx_bolts_step`'s `fx_prim_hdr`): `&qp[1]` is then hoisted into a callee-saved register (`fx_b159_bridges_step` exact, its accepted WARN gone).
- **Nested inline expansion order shows in the stack** (L3): the volatile temps of three `fx_sqrtf` calls sat in the order 2, 1, 3 because calls 1 and 3 were inside another inline helper (expanded later); a helper `fx_b159_dir()` reproduced it.
- **A loop counter coloured above the loop's own pointer IVs is an inlined helper's local** (lane L4): the frontend numbers a split
  counter web below the IV temps it made first, so no variable of the effect function gets the target's register; the flare block of
  the funnel/vortex/mb `_unresolved` bodies is `fx_flare_step(ctl, fl, &sc, a)` (`flare/fx_flare_step.inc`, scratch by pointer),
  exact in b130, b149, b157, b164 at once.
- **Phases stepped by constants per quad are `phase + i * K` in the call** (`fx_flare_draw`, 8 modules), not `a = phase; ... a += K`:
  user counters take the registers below the hoisted addresses, induction values take them above.
- **Two loops that share one counter variable**: the second loop's zero becomes a temp the constant CSE shares with earlier zero stores
  and its IV start a `mr` copy; `int` here, `s32` (long) does not do it (`fx_fnfl_init`, lane L4).
- **Layout first pays only for `no register words` rows** (lane L4: 19 functions in 8 modules exact by `.rodata` alone, every one a
  `no register words` row of the batch index; the modules then still needed their real body puzzles solved to link).

- **A parameter copied into a typed local can outrank `ot`** (lane M2, `fx_disc_draw_r1`): when the dump wants a pointer
  parameter coloured before a local that is numbered above it, pass it as `void*` and copy it into a typed local declared first
  (`T* s = sv;`): the copy is the highest-numbered local.
- **Colour bytes as early temps** (lane M2, `fx_mb_draw`): a `GXColor c` (or `u8 c[3]`) whose fields are read from the work area
  puts the three bytes above the CSE address temps in the volatile order (promoted fields are numbered like early temps, as G2's
  `Vec d`); `u8` locals are numbered below every temp.
- **Colour stores that read the tables again** (lane C1, `fx_chain_draw`): where the target's shared colour loads sit in r5, r4, r3, r0
  (r, g, b, a), write each vertex's colour store with its own table read; the frontend CSE makes them temps. `u8` locals took the other order.
- **Module starts in `.init` show in the text addresses** (lane C1): a start whose `@text` address follows `_unresolved` directly
  (orb start at 0x3B8 = 0x30 + size) is compiled after `_unresolved`; check every start that sits contiguously after it (b006/b013 had
  two: orb start, then chain start) and include the library's copy uncalled at its pool place.
