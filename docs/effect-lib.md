# Effect module library (shared bodies)

**Start with the digest `docs/effect-notes.md`** (rules, tools, levers and hazards in about 27 KB); this page is the run-by-run log it indexes.

The 233 effect REL modules hold 3,997 functions but only 1,630 distinct bodies
(`tools/module_bodies.py`; 522 bodies occur in two or more modules and cover 2,889
instances). Each shared body is written once. This page describes the layout, the
tools, the workflow and what the first bodies taught about the compiler. The
module facts (slicing, protocol, imports) are in `docs/rel-modules.md`.

## Layout

```
src/effect/<module>.c                  one source per module (generated skeleton, then edited)
src/effect/lib/<group>/<name>.inc      one shared body per file, `static`, included by every module that has it
src/effect/lib/pool_prefix.inc         the stand-in for the common .rodata prefix (fakematch)
include/effect/lib/fxlib.h             types and prototypes of all shared bodies, inline helpers, includes
include/effect/lib/fxwave.h            the (still partly unknown) work-area struct of the b018 "wave" family
config/GYFEA4/effect_names.txt         registry: which body class has which shared name and file
config/GYFEA4/<module>/symbols.txt     dtk names; shared bodies are renamed to their shared name
```

A module source is a list of `@text` lines in address order, one per function of
the module (`tools/module_bodies.py --init`). A function whose body has a lib file
becomes `#include "effect/lib/<group>/<name>.inc" /* @text 0x1938 */`; a function
that only this module has is written (or left as a `/* @text 0x30 _unresolved */`
marker) in the module source. The include order is the module's address order,
because the module's `.rodata` pool is built in source order.

Why one file per body and not one `.inc` per group: a module has its own
functions between shared ones (`_unresolved` and the module-specific helpers sit
between library bodies), and the pool order, the stack layout and the anchor
decisions all follow source order. With one file per body the module source is a
plain list of includes plus its own code; a group file would need a guard macro
per body and an include/`#undef` pair at every interleaving point. The group is
the directory (`billboard`, `prim`, `sprite`, `ring`, `strip`, `beam`, `disc`,
`burst`, `orb`, `trail`, `wave`, `init`, `common`, and one folder per effect family such as `clock` or `motes_burst`). Class pairs that occur in
both orders in different modules: 9 of 2,914, so the order is almost always
consistent.

Shared bodies are `static` in every module and only declared in `fxlib.h` (a static
declared and not defined in a module is harmless). `_prolog`/`_epilog` bodies are
not static: their `.inc` files define the exported entry point (`common/`).

## Registry and renaming

`config/GYFEA4/effect_names.txt`: `<module> <dtk name> <shared name> [<group>/<file>.inc]`,
the instance names the class. `python tools/module_bodies.py --apply-names` renames
every instance of the class in the modules' `symbols.txt` (so objdiff pairs the
module's function with the static function of the shared source), `--sync` turns
`@text` lines into includes for bodies whose file exists, `--init <module>|all`
creates module sources. Classes are recomputed from the sliced disc files on every
run (masked instruction words, imports by name, data read through anchors by value,
local callees by class, 6 refinement rounds); the registry names an instance of
the class, so a change of the classification does not lose names. Run `ninja`
afterwards: dtk re-splits and the target objects get the new names.

Other commands: `module_bodies.py` (summary), `--classes [--min N] [--limit N]`,
`--module <name>`, `--status`, `--tsv FILE`. `status` per instance is `match`
(objdiff 100 percent), `C` (a source defines it) or `-`.

Names inside a body. Locals say what they hold (`turn_seed`, `progress`, `seg_depth`,
`scroll_u`); a copy of a body ("Same code as X") uses the same names as X. A few short
names are kept everywhere by convention: `q`/`q2`.. for the prim being filled, `ot` for
its ordering-table slot, `sc`/`sp` for the scratch and work pointers, `cr`/`cg`/`cb`/`ca`
and `r0`/`g0`/`b0`.. for colour bytes, `u0`/`u1`/`v0`/`v1` for texture bounds, and
`i`/`j`/`k`/`n` for loop counters. A temp with several jobs gets a neutral name. Per-body
types are `Fx<Body><Role>` (`FxOrbit64cPlaceR2Work`). Locals that a module's own macros
use keep the name the macros expect.

Folder names. The library folders say what their bodies draw; the function names inside keep their old prefixes (`fx_gr45_*` in `spark_grid384/`), so a folder's old name is the prefix of its bodies. The family headers in `include/effect/lib/` follow their folder (`fxgr45.h` became `fxspark_grid384.h`, `fxmb.h` `fxmotes_burst.h`); `scr`, `part` and `grid150` have no header of their own, and `fxra.h` keeps its name (Ra is the monster). Prim headers in the bodies use the `GFX_PRIM_*`, `GFX_VTX_PROG_*` and `GFX_PRIM_SIZE_*` constants of `include/game/gxstate.h` (handbook 2.4). Old and new folder names:

| Old | New |
|---|---|
| `b105` | `wire_ball` |
| `b177` | `obelisk_summon` |
| `b178` | `slifer_summon` |
| `b19` | `clock` |
| `b7` | `beam_rings` |
| `bgd` | `battleguard` |
| `ch125` | `chain_burst` |
| `dpath` | `double_path` |
| `dpath1` | `double_path_single` |
| `dual256` | `twin_clouds` |
| `fs9` | `flame_swordsman` |
| `gi24` | `spark_grid` |
| `gr45` | `spark_grid384` |
| `grid128` | `mote_grid128` |
| `grid150` | `mote_grid64` |
| `grid2` | `mote_grid192` |
| `hrp` | `harpie` |
| `kuri` | `kuriboh` |
| `mb` | `motes_burst` |
| `mz` | `motes_burst_multi` |
| `osb` | `orbit_sphere` |
| `osb17` | `orbit_sphere17` |
| `part` | `particle_swarm` |
| `pb31` | `point_stream` |
| `ra` | `ra_sparks` |
| `rib` | `ribbon_rings` |
| `rkt` | `rocket` |
| `scr` | `screen_mesh` |
| `scr23` | `screen_mesh_sparks` |
| `scr80` | `screen_mesh80` |
| `scr9` | `screen_ribbon` |
| `slf` | `slifer` |
| `sup` | `support_aura` |
| `tr48` | `particle_trail` |
| `vgrid` | `volley_grid` |
| `vk` | `volley_kuriboh` |
| `vz` | `travel_vortex` |
| `z110` | `slifer_beams` |
| `z267` | `screen_ribbon_multi` |
| `z298` | `polymerization` |
| `z30` | `orb_rings` |

## Workflow for a body

1. Pick a class (`--classes`), find a module with it, `python tools/module_bodies.py --module <m>`.
2. Read the asm (`build/<ver>/<m>/asm/effect/<m>.s`, or the scratch scripts below) and write the C into
   `src/effect/lib/<group>/<name>.inc`; add its types and prototype to `include/effect/lib/fxlib.h`.
3. Register it (`effect_names.txt`), `--apply-names`, `--sync`.
4. `ninja build/GYFEA4/src/effect/<m>.o` and compare with the target object (aligned diff below).
5. `ninja`; `python tools/equiv_check.py --unit <m>` (modules are covered: unit names `<m>/effect/<m>`)
   must show no WARN for the new function; fix the C if it does.

The scratch scripts used for this are in the main checkout's gitignored
`build/cw/worker_tools/effect_modules/`: `modcmp.py <module> [@func] [-m]` (aligned difflib diff of the
disassembly, `-m` masks displacements through the pool anchor), `declhc.py` (hill-climbs the order of a block of
declarations against that diff), `fn2.sh <module> <func>` (the function's asm without the FPR save noise),
`m2c_fn.py` (m2c draft of one module function), `cc1.py`/`cc2.py`/`cc3.py` (compile a scratch file and show the
disassembly, with an inline mode, and the function and pool order), `fx.py` (fast compile and score helpers).

## What the bodies showed about the compiler

- **Inline mode: `cflags_effect` uses `-inline noauto`** (changed from `auto` in the third C run; see "Inline mode"
  below). Only functions declared `inline` are inlined, the rest stay real functions with a `bl`. The evidence for
  inlining at all: a "find a free slot" helper (`for (i = 0; i < n; i++) if (p[i].life == 0) return i; return -1;`)
  leaves its early exit jumping past the `li r3, -1` and the caller tests `extsh.` on the shared result register; a
  bool helper materialises its result (`li r0,1 ... li r0,0; cmpwi r0,0`); `fn_800A2B58` (atan2 with the x == 0
  case) and libc's `extern inline sqrtf` (`frsqrte` plus three Newton steps) appear inlined. The shared helpers are
  `static inline` in `fxlib.h` (`fx_find_free_*`, `fx_type_hidden`, `fx_atan2`, `fx_sqrtf`). With `-inline off` none
  of this can be produced; with `auto` the big draw bodies are inlined into their callers too (the original keeps a
  `bl fx_strip_quad`), so every other function must not be marked `inline`.
- **Source order (settled on b039): library bodies first, then `_prolog`, `_epilog`, `_unresolved`.** The linker
  puts the three entry points first in `.text`, but the compiler saw the library bodies before them: the literal
  pool is in definition order (library bodies in ascending address order, `_unresolved` last). Plain forward order (`auto`/`noauto`)
  keeps the definition order in `.text`, so our objects have the bodies first and the entry points last; objdiff
  compares by symbol, so only the pool order matters for the match. Toy tests (`cc3.py`, three modes): `off` and
  `auto` emit and pool in definition order, `deferred` emits and pools in reverse order, and `deferred,auto` emits in
  reverse order but pools the callees an inline candidate asks for first; `static inline` bodies are emitted after the
  global functions in an order of their own. None of those reproduces "entry points first, pool bodies first" by
  itself, which is why the module sources now put the entry points last. `module_bodies.py --init` writes them in
  that order.
- **Do not include `<libc/math.h>` in a module**: its two `extern inline` functions (`sqrtf`, `sqrt`) emit their
  `_half`/`_three` statics at the head of `.rodata`, before everything; the original has one pair of 0.5 and 3.0
  doubles in the middle of the first body's pool. `fxlib.h` has its own `fx_sqrtf` (same body, plain literals).
- **A table shared by several bodies is a file-scope `static const` struct that each body copies into a local**
  (`FxAtlas atlas = fx_atlas_tbl;`: the 4 x 4 texture atlas cells of sprites, strips and motes). That gives
  the original's shape: one copy in `.rodata` (at offset 0 for b039 and its family) and an inline `lwz/stw` copy
  loop into the stack frame of every body. A local array initializer (`f32 atlas[15][4] = {...}`) makes one
  template per body (MWCC does not merge templates), a bare file-scope array is read in place and costs a base
  register. A local that is assigned completely afterwards (`GfxUV t[4]`) has no initializer: a zero template is a
  32-byte object the original does not have.
- **Templates of a body come before its literals**, in declaration order (b039's `colors` template precedes
  the `{0, 0, 2}` light descriptor only because the descriptor is declared first).

- **The .rodata layout decides the code.** A function that references three or more pool objects that already
  exist in the unit gets one `lis/addi` anchor and addresses everything by displacement; a function that is the
  first user of its constants addresses each by its own label. A body compiled in isolation therefore differs
  from the original in the anchor use until the functions before it in the module exist. Judge a body by its
  instructions with the displacements masked (`modcmp.py -m`), and expect the pool layout to come out when the
  whole module is in C.
- **Local aggregate templates** (`GfxUV t[4] = {...}`, `GXColor c = {0}`, `f32 tab[15][4] = {...}`) are copied from
  `.rodata` at the declaration; the position of the declaration (function scope or nested block) decides where
  the copy happens, and a template that is never indexed by a variable is read in place. A `static const` at file
  scope gets its own base register instead and costs one register; the original never used one.
- **`int == 0xFFFF`** compiles to `addis r0, r3, 0; cmplwi r0, 0xffff`; `x % 2 != 0` on an `int` is the
  `srwi/clrlwi/xor/subf.` sequence the modules use for "odd frame".
- **`x * 0.0f` and `x * 1.0f` are folded** when the operand is a literal; where the original keeps the multiply the
  factors came from variables (b018's `fx_wave_shape`/`fx_wave_fields` are near misses for this reason).
- **Free-slot pools**: sprites 0x28 bytes (`FxSprite`), rings 0x58 (`FxRing`), strips 0x38, beams 0x44, discs 0x40.
  Each pool entry starts with `life, delay, life_max, flags`; the per-frame tick is the inline
  `if (life == 0) 0; else if (delay) delay--, 0; else life--, 1`.
- **Prim on the stack**: `flags` first, then `count_m1`, `tag`, `tex_layers`, `vtx_prog` (a `u64` constant, high word
  first), `next`; one local struct per prim shape (`FxQuad` per-vertex colour 0x70, `FxQuad1C` single colour 0x70,
  `FxQuadT` with texture block 0x78, `FxTri` 0x48, `FxQuadCP` 0x58). Declaration order decides the stack slots (the
  first declared local gets the highest slot).

## The common `.rodata` prefix (fakematch)

157 of the 233 modules start `.rodata` with the same 0x50 bytes (pi, 32768.0, the int-to-float double, 633.0,
640.0, 480.0, 0.0, pi/2, -pi/2, 0.5, 100.0, 0.5 and 3.0 as doubles, 1.0, 0.25, -633.0, 0.15) that none of the
remaining code loads: literals of library functions the linker dropped. `src/effect/lib/pool_prefix.inc` holds four
unreferenced `static` stand-in functions that load them in that order (the module sources of the 157 modules include it
first; `module_bodies.py --init` knows which). Checked against b002: the first 0x50 bytes of our `.rodata` are identical
to the original's. The live library bodies of a module reuse these entries. Listed in `docs/hard-functions.md`.

Modules that carry the texture atlas (b039 and its family) have another head instead: the atlas table, 0x40
bytes of zeros, then the shared constants of dead library functions up to the first live body (0.0, the 0.5/3.0
doubles of `sqrtf`, +-pi/2, 2.0, 3.0, 1.0, the conversion double, 200.0, 100.0, 180.0, pi).
`src/effect/lib/pool_head_a.inc` (two `static` stand-ins) reproduces them; checked on b039: `.rodata` identical,
`tools/data_check.py --modules --unit b039` clean.

## State

`python tools/module_bodies.py` prints the counts. All 233 modules have a source skeleton; `_prolog` (239 instances)
and the seven `_epilog` variants are matched everywhere (466 instances before the first real body).

As of 2026-10-09 (end of the second C run): 3,997 function instances in 1,528 body classes; 586 instances match
(entry points), 1,932 more have C (24 + 453 classes), 1,479 have none (1,051 classes: 734 of them are module-unique
functions of 831 KB, the rest repeated bodies). 56 of the 233 modules are completely in C; `data_check` is clean
for 38 of those (the others lack pool entries of dead library functions or have the atlas table's known gap).
No library body is at 100% in `objdiff` yet: a body that is exact in its instructions still differs in the names
of its pool entries until the whole module's `.rodata` is in place, so `addbody.py` prints `ok` for those (0
differing words with the relocation targets masked) and `objdiff` prints less than 100%.

As of 2026-10-09 (end of the third C run, after the switch to `-inline noauto`): 3,997 function instances in 1,528 body
classes; 586 instances match (entry points), 1,999 more have C (536 classes), 1,412 have none. 74 of the 233 modules are
completely in C (41 of them with clean `data_check`; b054, b072 and b155 are among the clean ones, their `.rodata` is
identical to the original). The third run added by hand: `fx_bolts_step` (`bolt/`, b049/b155/b160/z168), `fx_streaks_step`
(b054), `fx_flips_step` (b072), `fx_wave_init_b` (the nine wave-ring inits, eight of them patched with `patch_init.py`), and
the `_unresolved` of b049, b054, b072, b116, b142, b155 and the nine wave-ring modules. `module_bodies.py --status` now
counts a trail init defined through `#define FXTI_NAME` as C.

Templates for `_unresolved` (several modules, same code, other constants): `wave/wr_unresolved.inc` (b020, b021, b024,
b029, b098, b101), `wave/wr_unresolved_q.inc` (b030, b158) and `wave/wr_unresolved_p.inc` (b153), each used as a
module's `_unresolved` after a block of `#define WRU_*` lines (the macros are listed in the file header; `FXTI_NAME` of
the trail init is reused). `lib/common/light_step.inc` is the `static inline` light update of b155 (see
`docs/hard-functions.md`).

What the third run did not reach: b053/b069 (`fn_180_3E5C`, 0x9CC, and their two `_unresolved`), b143, b160 (three more
unique bodies besides `_unresolved`), z168 (seven unique bodies), b118 (`_unresolved`). Module completion in C does not mean
a module can match: every shared body has to be exact first (the splines, burst, motes, strips and wave bodies are at
77% to 96%), see the near-miss table of `docs/hard-functions.md`.

As of 2026-10-10 (end of the fourth C run): 3,997 function instances in 1,528 body classes; 586 instances match (entry
points), 2,093 more have C (576 classes), 1,318 have none. 74 of the 233 modules are completely in C (the run added
bodies to modules that still miss their `_unresolved` or a unique body, so no module completed). Twelve bodies were
written by hand, each the representative of a cluster of instruction-shape siblings: `fx_grid24_place`,
`fx_grid24_draw` and `fx_grid_step` (`grid/`, the b012 family: 7 + 7 + 6 modules; the step is the module's `fn_xx_CA0`,
0x580 bytes, 22 differing words), `fx_orbs3_draw` (`orb/`), `fx_grid4x96_draw`, `fx_chain_place` (7 words from exact,
only the pool anchor differs), `fx_chain_draw`, `fx_disc_draw`, `fx_motes128f_place` (9 words) and
`fx_orbs100_draw`/`fx_orbs256_draw` (`orb/`), `fx_streams80_draw` (`trail/`, a near twin of `fx_orbit64b_draw`).
`retarget.py` / `batch_near.py` spread them to sibling classes (`_rN`, `_nN`, 28 retargeted bodies, four of them siblings of the older `fx_fnband_draw`; the run added 94 instances with C in all). The `fxmesh.h` header holds the work
types of the grid, chain and orbs3 bodies (and, moved out of their `.inc`, the motes64/sprites64 types that
`fx_grid_step` needs before their definitions).

As of 2026-10-10 (end of the fifth C run): 3,997 function instances in 1,528 body classes; 586 instances match (entry
points), 2,167 more have C (+74), 1,244 have none. **94 of the 233 modules are completely in C** (+20): b012, b033, b042,
b043, b139 (grid family), b046, b087, b089, b121, b175 (rite family), b036, b038 (grid + 256 motes), b001, b003, b127 (chain
family) and b008, b133, b134, b135, b156 (beam family). Hand-written this run: `fx_grid_init`, `grid/gr_unresolved.inc`,
`fx_rite_init`, `rite/rite_unresolved.inc`, `fx_motes256_init`, `fx_motes256_step`, `grid/gm_unresolved.inc`,
`fx_chain_init`, `fx_chain_step`, `ring/chain_unresolved.inc`, `fx_beam_step`, `fx_beam_init` and `funnel/beam_unresolved.inc`
(13 bodies; the `_unresolved` ones are templates with `#define` parameters like the wave-ring one, one include per module);
patched or retargeted from them: `fx_grid_init_p1..p6`, `fx_rite_init_p1..p3`, `fx_motes256_init_p1`, `fx_chain_init_p1/p2`,
`fx_chain_step_p1`, `fx_beam_init_p1/p2`, the seven wave bodies of z061/b137 (`fx_wave_fields_r1`, `_helices_r1`,
`_table_draw_r1`, `_ring_draw_r1/r2`, `_fields_draw_r1`, `fx_wave_ring_r1`), `fx_grid4x96_draw_r1/r2`, `fx_chain_place_r4`,
`fx_wave_shape_n1`, and the five trail inits of the rite modules (`gt.py` instantiates `trail/fx_trail_init.inc`). Left for the next run:
b032/b034/b092/b170/b171 (the 0xB88, 0x5A8 and 0x3C0 bodies plus a unique body and an `_unresolved` each), b000/b172/b173 (four
shared bodies, the same three modules), b073/b146, b097/b138 (`fn_211_45B8`, two large `_unresolved`), b053/b069
(`fn_180_3E5C` 0x9CC), b070/b160, b143, z098, b006/b013 (two bodies and an `_unresolved` each), b120, b159.

As of 2026-10-10 (end of the sixth C run): 3,997 function instances in 1,528 body classes; 586 instances match (entry
points), 2,219 more have C (+52), 1,192 have none. **104 of the 233 modules are completely in C** (+10): b032, b034, b092,
b170, b171, b000, b172, b173, b073, b146. Hand-written: `fx_scrband_draw`, `fx_scrgrid_draw`, `fx_scrmesh_step`,
`fx_scrmesh_init`, `fx_fn_init1`, `fx_fn_init2`, `fx_fn_init2b`, `fx_rib_init`, `fx_rib_place`, `fx_rib_draw`, `fx_rib_step`
(11 bodies) and three `_unresolved` templates (`funnel/fn_unresolved.inc`, `rib/rib_unresolved.inc`, parameters for
`beam_unresolved.inc`); spread: `fx_scrmesh_init_p1..p4`, `fx_rib_init_p1`, `fx_scrgrid_draw_r1`. The batch drivers got an
acceptance gate (see "Findings of the sixth C run"). Left: b097/b138, b053/b069, b070/b160, b143, z098, b006/b013, b120,
b159.

As of 2026-10-11 (end of the seventh C run): 3,997 function instances in 1,528 body classes; 588 instances match (entry
points and two more), 2,245 more have C (+26), 1,164 have none. **111 of the 233 modules are completely in C** (+7): b162, b163,
b181, b182 (the funnel family with its own init variants), b006, b013 (the eight-chain family) and b143. Hand-written: the init
variants `fx_fn_init2c`/`2d`/`2e` (patched from the b000 inits, see the findings), `ring/fx_chain8_init`, `fx_chain8_step`,
`fx_cones_step` (`debris/`), `fx_prisms_step` (`beam/`, shared by b097 and b138) and b143's `_unresolved` (written in b143.c);
parameterised templates: `funnel/fn_unresolved.inc` (`FNU_*` macros) and `ring/chain_unresolved.inc` (`CH_TOP`); copied or
patched from them: `fx_fn_init1_p3..p6`, `fx_fn_init2_p3/p4`, `fx_fn_init2e_p1`, `fx_fn_init2d_p1/p2`, `fx_chain8_init_p1`,
`fx_chain8_step_p1`, `fx_motes128f_place_n1` (z097 and z149). Two scans for PC-only bugs found and fixed one more
"result left in r3" case (`fx_blur_step`), see "Findings of the seventh C run". Left: b097 (`_unresolved` 0xCA8, with
the splines, burst and camera shake of b039's family), b138 (`_unresolved` 0xD58), b053/b069 (`fn_180_3E5C` 0x9CC and two
`_unresolved`), b070/b160, z098, b120/z175, b159, b099/b100, z097/z149 (four shared draws, one own body and `_unresolved` each),
z276/z278 (seven bodies shared by the two), z162 and the b161/b180/z180/z168/b177 family (the 0x65C, 0x620, 0x604, 0x5B8
and 0x6F0 draws).

What the fourth run did not reach, the next run could take: b053/b069 `fn_180_3E5C` (0x9CC) and their two
`_unresolved`, b143 (`fn_222_27F8`, `_unresolved`), b118, b160 (three unique bodies), z168 (seven), the b001 family's
`fn_52_9AC` (0xA58), `fn_52_1404` (0x738) and `_unresolved`, and the large unmatched clusters of `scratch/clrank.py`
(`fn_63_36C`/`CA0`-style init bodies of b012, the 0xE64 body of b008/b133-b135/b156, the 0xB88 body of b032/b034/b092/b170/b171).

## Known WARNs of `tools/equiv_check.py` (triaged 2026-10-09)

Module bodies that still show a WARN although the C is equivalent, with the reason, so later runs can skip them.
Each is a property of the shared body, so it shows in every module that includes it.

- `fx_trails_draw` (`mulli 12` missing, 18 modules): the original computes the second end point as
  `base + (k + 1) * 12` from the base kept on the stack; ours is `psp + 12` (pointer stepped per segment). Same address.
- `fx_wave_fields`, `fx_wave_helices` (`constant 3 missing`, 10 modules, plus the `_r1` copies in z061): the original's four-source copy loop keeps a
  dead induction variable stepped by 3 (`addi r9, r9, 3`); nothing reads it. Stores, offsets and strides are the same.
- `fx_debris_step`, `fx_tails_step`, `fx_tails2_step`, `fx_motes_step`, `fx_strips_step` (`reference missing: str '?}p'`):
  tool artefact. The original copies the texture atlas with a `lwzu` loop from `subi r4, rN, 4` (anchor minus 4, which is
  `fx_atlas_tbl` at pool offset 0); `equiv_check` reads the address `-4` as the last bytes of `.rodata`.
  The table itself is the same (`data_check` is clean for the modules that complete).
- Wave bodies whose work area differs by module: `fx_wave_table` is only valid for the b018 family
  (work offsets 0x834.., scratch 0x5774). `z061` and `b137` have the same code at other offsets and use
  `wave/fx_wave_table_v.inc` with the module's own `FxWaveTblWork`/`FxWaveTblScratch` typedefs (defined in the module source
  before the include). Check the field offsets in `modcmp.py` before sharing a wave body with a new module.
- `fx_funnel_orbs40` used the library `fabs` (a call the original does not have); now `__fabs`, the intrinsic.
- **Draws that call `fx_strip_quad`** (used to show `call missing: fx_strip_quad`, `extra call: atan2/PSVECSubtract/fn_800A99F4`
  and extra constants 633.0/640.0/480.0/...): gone since `-inline noauto` (the function is no longer inlined into the callers).
- **Trail init (`fn_70_B94` and the eight siblings, `fx_trail_init_b018`)**: `0xfffd8000` etc. missing, `0xfffe0000` and
  `0xffff8000` extra: the unrolled-by-8 loop's step `8 * -spread` is `lis/addi` in the original and `addis/addi` in
  ours (same sum). The `fx_trail_init` template instances the sibling sweep added (b152, z061, b017 and the b022 variant) carry the
  same WARN (accepted 2026-10-17; WARN total 110 -> 113).
- **`fx_sphere32_place*`, `fx_cyls16_place_n1`, `fx_motes128d_place_n1`** (`0x800` extra, `0x10000` and `>>5`/`>>1` missing):
  the original keeps `(i << 16) / 32` per iteration, ours strength-reduces it to a step of `0x800`. Same values.
- **`fx_swirl_a/b/c_draw*`** (`constant 14` extra): ours folds `7 + j + 7 + k` into `j + k + 14`; the original adds the two
  variables (`add r7, r27, r26`).
- **`fx_rite_v_place*`** (`constant 3` missing): the dead induction variable stepped by 3 (see `fx_wave_fields`).
- **`fx_rite_w_draw*`, `fx_wave_ring_draw` (and its `_r1`/`_r2` copies in z061/b137), `fx_wave_helices_draw`, `fx_wave_update`** (field offsets 88/8/28/96, extra float
  constants `0.0f/1.0f/4.0f/0.99/3.5`): the offsets are displacements from the pool anchor register (the original
  spills it to the stack and reads the constants through it); the constants are the same values, loaded another way.
- **`_unresolved` of b114/b140** (`_savegpr_*`/`_restgpr_*` extra): the original saves four registers with `stw`/`lwz`, ours
  five with the helper (one callee-saved register more for the two entry-point handles); equivalent.
- **`fx_orbs100_draw`, `_r1`, `_r2`** (`constant 0x48f0` extra, `mulli 6224` missing, `0.0f/1.0f/4.0f` extra, field offsets 64/104
  missing): the original keeps the row counter `3 * i` as its own induction variable and multiplies it by 0x1850 per row; ours
  folds it to `i * 0x48F0`. The 0.0f/1.0f/4.0f are loaded through a pool anchor the original keeps in a stack slot (so they show
  as field offsets 0x1C/0x40/0x68 there). Same values, same addresses. The original also adds an angle base that nothing
  sets (register r14 of the caller); the C leaves it uninitialised (`base = 0` under `TARGET_PC`).
- **Rite family trail inits** (`fx_trail_init_b121`, `fx_trail_init_b046`, `fx_trail_init_b089`, `fx_trail_init_b175`, `fx_trail_init_b087`): the same WARN as the wave-ring trail
  init above (`0xfffd4000`/`0xfffd8000` missing, `0xfffd0000`/`0xfffe0000` extra: `lis` versus `addis` for the same step sum).
- **`_unresolved` of b038** (`_savegpr_*`/`_restgpr_*` extra): as b114/b140, the original saves four registers with `stw`, ours five with the helper.
- **`fx_kuri_fade_draw`** (z034, run 28; `_savegpr`/`_restgpr` missing in ours): the other direction of the same class. The original keeps the
  address of the 1.0f literal in r27 across the projection call and saves five registers through `_savegpr_27`; ours saves four inline.
  Equivalent; accepted by the orchestrator (WARN total 109 -> 110). Shapes tried are under run 28's "Leads for polishing".
- **`fx_b159_bridges_step`** (b159, run 30; non-stack stores counted in the original only): the original keeps the address of its prim `qb`
  (r1+0x190) in r30 and writes the prim header through `0(r30)`, so `equiv_check` counts those as stores outside the stack; ours addresses the
  prim from r1. Same values to the same places. Accepted by the orchestrator (WARN total 113 -> 114); the shape that gets r30
  (`GfxPrim* hb = &qb.hdr`) made MWCC hoist the `qb.pos` reads out of the loop and was rejected.
- **`fx_wave_init_b137`** (b137, run 31; `_savegpr`/`_restgpr` missing in ours): the original unrolls the colour loop by 4 and saves r27-r31,
  ours unrolls by 6 and saves two registers. Same stores (`stconst.py`, `fcheck2.py`). Accepted by the orchestrator (WARN total 114 -> 115).
- **`fx_bgd_cracks_step`** (z008, run 35; `H store widths: target 2x stw, ours 0x stw`): the same class as `fx_b159_bridges_step`: the original
  holds `&qb` (r1+0x1C0) in r24 and writes the prim header through `0(r24)`; MWCC folds every pointer form back to r1 (ten shapes tried,
  listed in run 35's section). Same stores, same values. Accepted by the orchestrator (WARN total 115 -> 116).
- **b022 `fx_b022_update`** (SOLVED 2026-10-25, lane M1: pool-only, the WARN is gone; kept for the record) (the update, run 39; `field offset missing 0x4010, 0x4028`): the original resets the scratch's disc radii with dead
  stores in a loop unrolled by two through a scratch-pointer register; MWCC unrolls every form fully into stack-relative stores (about eight
  shapes tried). Equivalent. Accepted by the orchestrator (WARN total 116 -> 117).
- Retargeted bodies (`*_rN`, `*_nN`, `*_pN` from `retarget.py` / `patch_init.py`) carry the WARN of the body they come from; any other WARN of a
  retargeted body is a real difference (a small number mapped two ways, a structural difference): fix or
  `unregister.py` it. Checked on 2026-10-09: none left except the benign ones above.

## Findings of the second C run (2026-10-09)

### Inline mode: `-inline noauto` (third C run, 2026-10-09)

The second run found that the original keeps a real `bl` to the module's own `fx_strip_quad`, which `-inline auto`
inlined into every caller (`fx_orbit64c_draw` 695 differing words under `auto`, 156 with the call kept;
`fx_helix64b_draw` 566 to 146; `fx_wave_ring_draw` 566 to 156; `fx_wave_helices_draw` 571 to 212), and measured
`-inline deferred` as the fix. `deferred` also reverses function and pool order (it needs the sources written in
reverse, with the shared types in headers), and the third run tried that: `z310` still matches, but **b039's
`.rodata` no longer matches under `deferred`** (the `_unresolved` statics and templates move to the front: 120 of 230
words differ whatever order of `_unresolved`, entry points, bodies and pool stand-in is used; `data_check` reports it
clean, because it pairs objects by content, so check pool layouts with `modcmp.py -r` or a word compare against
the target) and 588 functions that matched the pool anchor displacements lose 0.01 to 0.09 percent.

**`-inline noauto` gives the same code with the old source layout.** Only functions declared `inline` are inlined, so
`fx_strip_quad` (not `inline`) stays a call, the `static inline` helpers of `fxlib.h` are still inlined, and functions
keep forward emission and forward pool order (single pass, the layout the modules already had). Measured against the
baseline of the start of the run: 124 functions improve (the draw bodies, 4.4 to 5 times fewer differing words, e.g.
`fx_orbit64_draw` 24 to 81 percent, `fx_helix64b_draw_*` 19 to 89, `fx_fnhelix_draw` 26 to 85, `fx_pairs128_draw` 39 to 89),
**no function drops**, `z310` still matches and links (`233 files OK`), b039's `.rodata` is still identical, `data_check
--modules` is unchanged, and 98 module WARNs of `equiv_check` disappear (231 to 133; every remaining one is in the list
above). No source changes were needed: the module sources keep the order of "Source order". The conclusion is that the
original modules were built `noauto` (single pass), not `deferred`, and the game code's use of `deferred` (reverse
order) does not carry over.

### Codegen lessons

- **Register numbers follow declaration order**: the first declared local gets the highest callee-saved register
  (GPR and FPR), the same rule as for stack slots. `fx_motes128b_place` went from 34 to 1 differing words by declaring
  `i, q` before the three angle seeds. `tools`: `hill.py` (adjacent-swap hill climb over the declaration block) and
  `permdecl2.py` (all permutations) in `build/cw/worker_tools/effect_modules/`.
- **A loop that CW unrolls by 8 with a `ctr` loop and no entry guard** needs an unsigned counter and the multiply done
  in unsigned arithmetic: `u32 u; for (u = 0; u < 128; u++) w->p[u] = ((s32)(u * -0x4000)) / 128;` (b020 `fx_trail_init`,
  z030 `fx_dual128_init` 10 words from 172). A signed `i` adds a guard (`cmpwi; bge`), `((s32)part * K)` negates the
  accumulator in the wrong place.
- `fabs` of a product that is converted to `f32` only after a later call: keep the `fabs` result in an `f64` local
  (`f64 fa = __fabs(...)`; `(f32)fa` at the use), otherwise `frsp` is scheduled before the call.
- `0.0f * x` and `1.0f * x` are folded; to keep the multiplies (b025 `fx_disc33_place`) put the factors in locals
  (`f32 zero = 0.0f; f32 one = 1.0f;`), they then live in FPRs like the original's.
- An early-computed result idiom: `ret = w->tex ? 0 : 5;` right after the texture load (before the other stores) is how
  the trail init gets `neg/or/srawi/andc` in front of the loop.
- CW puts the call result second in a commutative multiply regardless of source order (`sin(q) * k` and `k * sin(q)`
  compile the same); the original has the call result first in places, a one-word difference that stayed open.
  2026-10-14 (main.dol polishing): the call-first order comes from the result held in a named local
  (`f32 s = sin(q); ... s * k`, or `s = sin(q); s = s * k;`), checked with game flags for `fmuls` and `mullw`; not tried on
  the effect bodies yet.
- **Open puzzle, 9 words**: `fx_helix64b_place`, `fx_sphere64_place` and the other "sphere shell" bodies have an
  unfolded `cmpwi rN, 0` on a register loaded with 0 (`sel = 0; if (sel == 0)` in the original); every spelling tried
  (`sel` local, literal `0 == 0`, inline helper with a constant argument, loop `for (sel = 0; sel < 1; ...)`) either
  folds it or changes the layout. The written bodies drop the never-taken branch.
- **Open puzzle**: in draws with two `fn_800A2768` calls per iteration the original keeps `&tmp` in a register across the
  loop and reads it through the register (`lwz 0(r27)`), and the stack has two holes (0x14 and 0x8 bytes) our locals
  do not produce; the instructions are otherwise the same (`fx_orbit64c_draw` 156 differing words, size 4 bytes off).

### Shared source for siblings: `retarget.py`, `patch_init.py` and the batch drivers

Many functions are the same code in modules whose work areas sit at other offsets or whose constants differ (the
class hash tells them apart). The tools below (all in `build/cw/worker_tools/effect_modules/` of the main checkout)
cover them without writing each one:

- **`retarget.py A_mod A_fn B_mod B_fn newname group/file.inc`**: takes a function with C in a shared `.inc` and a
  function of the same code at other offsets/constants, aligns the two m2c drafts line by line, derives separate maps for
  field offsets (`unkNNN` tokens), constants, inclusive/exclusive loop bounds (which also size the arrays) and floats,
  rewrites the `.inc` (work and scratch typedefs regenerated from the fields the code uses, with a small solver for offsets
  that exist in both structs; literals mapped; types and function renamed), registers it for the target's class and
  builds. A small number that is used in two roles (a `1` that is also a start value) is not mapped: check
  `equiv_check.py`.
- **`patch_init.py`**: for init bodies (long lists of `w->field = constant;`): copies A's C and patches every constant
  whose offset B stores another constant to. Exact sizes on all the swirl, dual128, ten and fade variants.
- **`batch_retarget.py`** (shape-cluster siblings of C bodies), **`batch_near.py`** (nearest C body by instruction
  similarity, ratio >= 0.9), **`batch_init.py`** (init bodies by `patch_init`): each commits per success and rolls back a
  failure; `unregister.py NAME` undoes a registration (revert plus a skip list); `redo_all.py` regenerates all retargeted
  bodies after a tool change (with the hand fixes of constants in it); `fix_collect.py` sets the start values of the
  `fx_collect_targets*` family; `shapes.py`, `sibs.py`, `clrank.py` rank the clusters without C (736 clusters, 1,279
  instances at the end of the run: write one representative per cluster by hand and let the batch do the rest).
- **Templates with macros** (`lib/trail/fx_trail_init.inc`): the module defines `FXTI_*` and includes the template
  under its `@text` marker (nine wave-ring modules); `gen_trail.py` reads the values from `m2cp.py`.

Results of this run: about 330 instances came from the batches (`*_rN` exact-shape siblings, `*_nN` near siblings,
`*_pN` patched inits), about 20 hand-written representatives seeded them, and every retargeted body was checked with
`equiv_check` (the real differences found that way were fixed by hand or reverted: a mapped-twice constant, a missing
shell count, an extra call).

## Findings of the fourth C run (2026-10-10)

- **Types of a body that will be retargeted must be visible to `retarget.py`.** The tool rewrites a body by regenerating the
  `Work`/`Scratch` typedefs from the fields the code uses; it looks for them in the `.inc` itself, in the `HEADERS` list of
  `retarget.py` and in the other `.inc` files. A type in a header that is not in `HEADERS` (here `fxmesh.h`) is silently kept, and
  the retargeted body then reads the *source* module's offsets (`equiv_check` showed it: the whole `*_r1` family of the first
  attempt had field offsets of the wrong module). `fxmesh.h` is in `HEADERS` now (the copy of `retarget.py` is in
  `build/cw/worker_tools/effect_modules/run4/`). `unregister.py` on commits that later retargets built on left conflict markers
  in the module sources; a hard reset to the last good commit was the cleaner way back.
- **A field at offset 0 of a scratch struct cannot be derived from the drafts**: the retargeter put `pos` at 0xC or 0x10 in
  four `fx_orbs256_draw_nN` bodies where the target has it at 0x2E4/0x804/0x1200. `equiv_check` shows these as a missing constant;
  check the `addi rN, rM, 0x...` before the projection call (`run4/asmq.py`).
- **Near siblings can differ in a constant the retargeter keeps** (`fx_fnband_draw_n1..n4` kept `10.0f + depth`, the targets use
  `depth`; and their locals are `s16` where the base has `s32`: six `extsh`, size 0x590 exactly with `tsu, tsv, a, b, c, e` as `s16`).
- **A struct that ends before a documented field is a bug in the type, not in the code**: `FxStreams80Scratch` had `alpha` right
  after `pts` and compiled to `0x4698` instead of `0x4F58` (a `live[80][7]` table sits between); only `equiv_check` showed it.
- **Prims set up with a hole -- solved 2026-10-13 (`FxProjSlot`).** The projected point is not a bare `Vec` on the stack: the original has 4 bytes
  before it and 4 more (plus alignment) after it, 0x14 bytes in all, and keeps the address of the point in a callee-saved register across the
  loop, reading the copy `vp2 = vp` through that register. `typedef struct FxProjSlot { f32 pre; Vec pos; f32 post; }` (`fxlib.h`; call
  `fn_800A2768(..., &slot.pos, ...)`, copy `vp2 = slot.pos`) gives all three at once: the frame, the `addi rN, r1, off` hoisted before the loop and the
  loads through `rN`. `fx_sprites64_draw` 161 -> 22 differing words, `fx_grid24_draw` 260 -> 161, and on trial (not applied, not mine) `fx_orbs_draw_a`
  142 -> 66 and `fx_orbs_draw` 196 -> 190 (masked). Every draw that calls `fn_800A2768` with a local `Vec` (about 40 bodies in `funnel/`, `orb/`, `trail/`, ...)
  should try it (done 2026-10-13, see "FxProjSlot rollout" below). The meaning of the two floats is unknown (the shape of a 20-byte record that has a Vec in the middle).
- **Counters that the original derives from the loop index are induction variables, and their registers come in the order of first use.** A
  user counter updated in the loop (`c += 0x865;`) is a plain variable and gets a register below all pointer induction variables; the original's
  `fn_800A99F4(i * 0x865)` (or a variable assigned `a = i * K;` at the top of the loop body) is strength-reduced like an array pointer and takes its
  place among them in the order of first use in the body (prog, c1, c3, c4, start, pts, c5, size in `fx_motes64_place`). Tell-tale: the target
  has the loop-end increments of several counters next to the array-pointer increments, and the counters are numbered between pointer registers.
  Placement matters: `g = j * K;` before the first use that creates the pointers' order, not at the top. `+ 0x4000` stays a plain `addi` of the
  variable only if the product is assigned to a variable (`g + 0x4000`); writing `j * K + 0x4000` inline makes a second induction variable.
- **Pool-masked exact is not objdiff exact in a module that is not complete.** The two or one remaining words of `fx_motes64_place` /
  `fx_grid24_place` are `lfs` displacements into `.rodata`: the module's own pool (the `_unresolved` and `fx_grid_init_pN` constants before them)
  differs, so these bodies stay at 99.99 percent until the module's `_unresolved`, `fx_grid_init_pN` and `fx_dual128_init_pN` match too.
  `modcmp.py MODULE @FUNC -m` (hunks cover 2 words = only the pool anchor) is the test to use for a shared body.
- **A loop of 8 or more `u32`-counted copies needs an unsigned counter** (again, `fx_grid_step`): with `s32` the compiler adds an
  entry guard. Declaration order of the locals (`permdecl3.py`, all permutations of a block) took `fx_motes128f_place` from 46 to 9
  differing words and `fx_chain_place` from 18 to 7.
- Tools added in `build/cw/worker_tools/effect_modules/run4/`: `hdradd.py` (append a type block to `fxmesh.h` and prototypes to
  `fxlib.h`), `padtry.py` (try text variants of a block against a function's diff words), `permdecl3.py`, `asmq.py` (grep a function's
  target asm), `fuzzycmp.py` (compare two objdiff reports by unit and address), `clrank2.py` (cluster ranking with members),
  `short.py` (modules a few functions short), and the patched `retarget.py`.

## Findings of the fifth C run (2026-10-10)

- **`retarget.py` fixes.** (1) A struct with a nested anonymous `struct { ... } rec[16];` member (`FxWaveScratch`) was an "odd line";
  nested members are now merged into one pseudo field, sized from their members, and kept verbatim. (2) A nested struct's base cannot be
  derived from the drafts (`--at=rec:0x44` puts the field `rec` of the regenerated struct at 0x44); the same offset used in two structs
  (`active` at 0x38 in the work area, `rec[0].v34.y` at 0x38 in the scratch) is a conflict the solver picks wrongly: `--o=56:484` forces
  the mapping. (3) "overlap in X" when a loop-bound map hits an array dimension that is not a loop bound (`tx[4]` became `[8]`): `--keepdim=a,b`
  keeps the dimensions of named fields, and the solver now retries the whole struct with all dimensions kept (`note: dimensions kept for`);
  watch such bodies: the loops of the retargeted code still use the mapped bounds (b136's grid has 128 motes: the near sibling of
  `fx_grid_init_p6` came out with `>>6` where the target has `>>7`, and was reverted). (4) `patch_init.py` looks for types in `fxmesh.h` too.
  The wave bodies of z061 and b137 (b018 family at other work offsets) retarget with `--o=56:484 --o=60:488 --at=rec:0x44`.
- **`fx_grid4x96_draw`** retargets with `--keepdim=tx,ty,tw,th` (b006: the grid is 8 x 32, not 4 x 96, the same code). `fx_chain_place_r4`
  needs `--o=0x23c:0x270 --o=0x88:0x58`. Commits of failed near siblings were taken back with `git revert`, newest first (`unregister.py` was not needed).
- **Pool literals printed by `m2cp.py` are decimal.** `P[78=64f]` is 64.0f, not 0x64: reading it as hex gave a wrong constant in
  `fx_rite_init` (`kh0`) and `fx_beam_init` (`f7dc`: 80.0f). `modcmp.py -m` masks pool displacements, so the exact-looking diff did not show it
  and `equiv_check` did. `patch_init.py` does not patch function-call literals (texture ids in `fn_8008FC84(4, 0, id)`), indexed stores in
  loops (the colour tables `cw[k][i]`, the float table `f56c[u]`) or the helix colour loop of the rite inits (`fixloop.py` replaces the loop
  by the module's explicit stores): compare each patched init with `dm.py` (unified diff of two m2c drafts) and look at the `li`/`lfs`
  immediates of `modcmp -m`.
- **Init and `_unresolved` bodies are templates.** The effect function of a family is the same code with other constants: macros for the
  init names, the texture ids (`GRU_TEXS`, `CH_TEXS`, `BM_TEXS`), the frames of the stage steps and a few statement hooks
  (`GRU_POS`, `CH_POS`, `BM_POS`, `BM_SRCSUB`, `CH_DONE_ELSE`) for the modules that average two to four attachment points of the first target
  into the source point (the extra Vec locals are declared before `Vec dir`, in descending address order).
  An init body is called `(ctl, cmd, work)`: one that the m2c draft of its caller shows with the work area alone (`fx_chain_init(temp_r31)`)
  still takes it in r5.
- **A `u8 sc[N]` scratch plus a pointer variable** (`u8* scp = sc;`, used only where the original reads the scratch through a register)
  reproduces the original's `addi r31, r1, 0x18` kept across the calls of `fx_chain_step`; the place and draw bodies get `(T*)scratch`.
  Bodies defined later in the module are declared by their `struct Tag;` names
  (`static void fx_pairs128_place(void*, struct FxPairs128Work*, ...)`) and called with casts; the later `typedef struct Tag {...} Tag;` is
  compatible. A retargeted body has suffixed tags (`struct FxPairs128DrawR1Work`): the module's copy of the step names them.
- **Compare operand order.** The original's `v >= 0x4000` is `cmpw const, v; bgt` when the constant register is shared with a store: write
  `0x4000 <= v` (fx_chain_step); `stage < 0xFFFF` stays as written. Sum order decides which operand is loaded first
  (`(prog + step * tick) + rate`). `x + 0.0f` is folded unless the zero is a local (`f32 zero = 0.0f;`, b127). A light description
  `HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };` declared in the block is a pool copy (three `lwz`), assigned field by field it is three `lfs`.
- **The unfolded compare puzzle again.** `fx_beam_init` (`sel = 0; if (sel == 0) burst_size = burst_base_size else burst_size = burst_base_size * size`) has the dead branch in the
  original: ten words short, same as the sphere-shell bodies; not reproduced.
- **Loop counters.** A loop that CW unrolls by 8 without an entry guard needs `u32` and `((s32)(u * -0x4000)) / n`; a `float` conversion in the
  same loop is `(f32)(s32)u`; an `s32` counter adds the guard. A byte array written through a pointer the original forms as `w + (i + 0x1248)`
  (`fx_motes256_init`) stays a displacement here.
- Tools added in `build/cw/worker_tools/effect_modules/run5/`: `chk.py` (ninja plus the equiv rows of a module), `cm.py` (commit), `pi.py`
  (patch_init or retarget with commit/reset), `ru.py`/`gru.py`/`gt.py` (append a `#define` block and include a template; instantiate the trail
  init), `fixloop.py`, `dm.py` (diff of two m2c drafts), `cover.py` (which missing classes complete the most modules), `listcl.py` (clusters
  with C bodies), and the patched `retarget.py`/`patch_init.py`.

## Findings of the sixth C run (2026-10-10)

### The batch drivers reject wrong C on their own (`gate.py`)

In run 5 `batch_near.py --min 0.9` produced 5 "successes" and 4 of them were wrong C (halved array dimensions, `>>6` for the
target's `>>7`, a wrong constant); only a manual `equiv_check` caught them, because the acceptance test was "compiles and
diffwords <= 1.2 x target words", which accepts almost anything. The tools now check four things
(`build/cw/worker_tools/effect_modules/gate.py`, called by `batch_near.py`, `batch_retarget.py`, `batch_init.py` and `run6/try_pairs.py`):

1. **Size.** The compiled size must equal the target size (exact-shape retargets and patched inits). Near siblings may differ by
   2 percent of the words (`fx_orbs256_draw_n1..n4` are known good at 4 words of 236, 1.7 percent, so a stricter limit would
   reject them). A body made from an anchor that is itself a few words off (`fx_scrgrid_draw`: +3 words) may deviate as far as
   its anchor and no further.
2. **Order-independent instruction mismatch.** Both instruction streams are normalised (registers, stack displacements,
   `addi rN, r1, K`, float-pool displacements, relocation addends, local branch targets and the `_savegpr_N` number are masked;
   every other immediate, mnemonic and call target stays) and compared as multisets: the number of instructions of the target
   that the compiled body does not have. Register allocation and scheduling therefore do not count, a halved array dimension or
   a wrong shift does. Limits: 8 percent of the words for near siblings, 4 percent for exact-shape retargets and patched inits
   (the known-good near siblings come out at 0 to 2.7 percent). The positional `diffwords` of the old test is not usable (an
   incomplete module has pool displacements and a shifted frame everywhere: `fx_fnband_draw_n1` is exact in meaning and 82
   percent "different" by position).
3. **`equiv_check` against the anchor.** `equiv_check.py` is run on the new body (a one-function mini build dir under
   `build/gatebuild/` with the two module objects and a one-row report, about a second; the real `report.json` is only
   regenerated by a full `ninja`) and its hard (`H`) detail lines are compared by kind (numbers masked, a count per kind) with
   those of the anchor body. A body with a kind the anchor does not have, or more of a kind, is rejected: it inherits the
   anchor's known WARNs and nothing else.
4. **`retarget.py` linked constants.** Shift amounts (`>> k`, `<< k`) and `2^k - 1` masks are collected at the aligned sites of the two
   drafts (A value to the set of B values; a value that maps to itself at one site and to another at a second site is
   ambiguous). When a power-of-two dimension or loop bound maps (64 to 128, from the integer map, the `<=` bounds or the `<`
   bounds) and the function has a shift or mask of that size, the shift (6 to 7) and the mask (63 to 127) must map too, from the
   aligned sites: they are applied by context (only after `>>`/`<<` or `&`), otherwise the retarget is refused with "unlinked shift
   or mask". In `--near` mode a power-of-two constant with ambiguous candidates (`(64, [64, 128])`) is refused as well
   ("ambiguous power-of-two constants"); `--allow-unlinked` switches both off.
5. **Drafts below 0.95.** `batch_near.py` writes a candidate whose instruction similarity is below 0.95 to `build/near_drafts/`
   (with the gate verdict in the log) instead of committing it; `--commit-below R` lowers the threshold.

**Proof (the run-5 bad cases, same candidates, `batch_near.py --min 0.9`).** None of the four reverted commits comes back:
`fx_motes256_init_p1_n1` for b015 `fn_65_9A4` is stopped by the gate ("instruction mismatch 11 words of 135", limit 10 as a near
sibling, 5 as an init); `fx_grid_init_p6_n1` for b136 `fn_137_358` by the linked-constant check ("ambiguous power-of-two
constants: (16, [16, 128]), (64, [64, 128]), (8, [8, 16]), (32, [32, 128]), (128, [16, 128])", and when it is forced through
`patch_init` the gate says 96 words of 367); `fx_motes256_init_p1_n2` for b136 `fn_137_914` by the same check (`(32, [16, 32])`);
`fx_wave_shape_draw_n1` for b017 by the `equiv_check` comparison ("constant extra"). The new candidate `fx_strips96_draw_n1`
for b091 (field offsets of the wrong module, `20.0f` extra) is a draft only. The run committed 0 candidates and rejected all
of them, where the old test accepted the run-5 four. The known-good near siblings (`fx_fnband_draw_n1..n4`, `fx_orbs256_draw_n1..n4`,
`fx_grid24_place_n1/n2`, `fx_disc_draw_n1`, `fx_wave_shape_n1`) still pass: `run6/goodcheck.py` prints 12 PASS rows (mismatch
0 to 4 words, equiv OK or NOTE).

Other tool notes. `batch_init.py` is too slow to run over all classes (a pass over 436 anchors and 758 classes takes more than
an hour); `run6/try_pairs.py` (one line per attempt: tool, anchor, target, new name, path) runs chosen pairs through the same
gate and commits successes. The batch drivers' rollback does `git checkout -- src config`: **commit `config/` (registry and
`symbols.txt`) together with `src/`**, a body committed without them loses its registry entry and renames at the next
rollback (it happened once this run and was repaired by re-registering). Editing a body while a batch driver runs is unsafe
for the same reason. `run6/gen_init.py` drafts an init body from the m2c draft (store widths from the asm, runs of bytes or
halfwords as arrays, loops left as comments): `fx_fn_init1` came out at 0 differing instructions, `fx_fn_init2` at 0,
`fx_fn_init2b` at 1.

### What was added

Hand-written: `scr/fx_scrband_draw` (b032 `fn_82_44FC`, screen-space ribbon), `scr/fx_scrgrid_draw` (`fn_82_23C8`, 16 x 32 screen mesh;
the offsets are four 16 x 33 tables walked with a pointer, the last row reads into the next table as the original does),
`scr/fx_scrmesh_step` (`fn_82_1564`, the 0xB88 step; `fx_beam_aim`/`fx_beam_mtx` moved from `fx_beam_step.inc` to `fxlib.h`),
`scr/fx_scrmesh_init` (`fn_82_43C`), the b032/b092/b034/b170/b171 `_unresolved` as parameter blocks for
`funnel/beam_unresolved.inc` (new macros `BM_TOP` and an empty `BM_LOCALS`), `funnel/fx_fn_init1`, `fx_fn_init2`, `fx_fn_init2b` and
`funnel/fn_unresolved.inc` (b000, b172, b173), `rib/fx_rib_init`, `fx_rib_place`, `fx_rib_draw`, `fx_rib_step` and
`rib/rib_unresolved.inc` (b073, b146). Spread: `fx_scrmesh_init_p1..p4` (b092, b170, b171, b034 by `patch_init`), `fx_rib_init_p1` (b146),
`fx_scrgrid_draw_r1` (b023 `fn_73_246C`, same code at other offsets). `FxScrMeshTop` and `FxRibTop` are in `fxmesh.h`.
The orb pair of the rib modules sits `0x1924` bytes after the ribbon's area (`rib_unresolved.inc` computes it from the pointer; a
struct member offset is folded by the compiler into a single `addi`, which `equiv_check` reports).

Modules that became complete in C: b032, b034, b092, b170, b171 (the 0xB88/0x5A8/0x3C0 family), b000, b172, b173 (the funnel
family) and b073, b146 (the ribbon-ring family): 104 of 233 now. Instances with C: 586 match + 2,219 (+52), 1,192 without.
`equiv_check`: no new WARN (140 module WARNs as before, 5 accepted ones in `main.dol`); objdiff fuzzy: 0 functions dropped,
52 rose. `data_check --modules` still reports one DIFF and three ORIG-ONLY objects for each of the five b032-family modules (pool
entries of dead library functions, the same class of gap as before); the other new modules were not checked.

### Notes on the bodies

- A struct copy `q.v[i].pos = vp;` compiles to the original's `lwz/stw` triples, field-wise `pos.x = vp.x` to `lfs/stfs`; the original
  copies the vertices in the order 1, 2, 3, 0 in the first pass of the ribbon and 0, 1, 2, 3 in the second, and the loads of the
  colour bytes before an `if` are hoisted by naming them (`cr = w->rgb[0];` at the top of the loop body).
- Indexing the 33-column tables as `g[33 * i + j]` costs a `mulli` per access (size +10 words); the original keeps a row pointer and a
  column pointer and uses constant displacements, so the C does the same (`cp[1123]`, relative to the object's start so that the
  displacements are the original's).
- A signed `/ 24` (`(j << 16) / 24` with `s32 j`) is the `0x2aaaaaab` magic with `srawi 2`; `u32` gave `0xaaaaaaab` and `>>4` (the m2c
  draft's `u32` is wrong).
- An int ternary of constants (`(tick % 2 != 0) ? 0x400 : 0`) is the branchless mask idiom, an `if` assignment is not.
- Stack holes again (8 to 16 bytes between the dead prim, the vertex and the quad prim) in all three b032-family draws and in the
  step; the instruction streams are otherwise equal. Declaring the locals in the order prim, vertex, dead prim, depth makes
  the slots of `dead` and `vp` the original's.
- `fx_fn_init2b` returns the caller's `r30` (a stale pointer, not set in the function; the result is not used); the C returns 0.
- `fx_scrmesh_step`'s last test `done == 2` can never be true (`done` is only ever 0 or 1), as in `fx_chain_step` and
  `fx_fn_update2`.
- `fx_scrmesh_init` and its four copies are one word longer than the target (the three unrolled table loops).

### Left for the next run

b097/b138 (`fn_211_45B8`/`fn_221_2944` 0x544 plus two large `_unresolved`, 0xCA8 and 0xD58), b053/b069 (`fn_180_3E5C`, `fn_196_568C` 0x9CC
and the 0x106C/0xA48 `_unresolved`), b070/b160 (0x54C), b143, z098, b006/b013, b120/z175 (0x374, 0x6C0), b099/b100 (five
bodies), b180/z162. The batch drivers find few siblings now: `batch_near.py --min 0.9`, a partial `batch_retarget.py` and
`try_pairs.py` over the new seeds produced no further accepted body (the near candidates fail the gate, mostly on field offsets of
the wrong module); sizes close to the new bodies (`run6/sizes.py`): the scrband family (0x3D4/0x3E8: about 14 modules), the
0x5AC/0x5B8 grid draws, the 0x604/0x610 init family, the 0x428/0x430 init1 family and the 0x8E0/0x8DC init2 family are the next
retarget seeds (hand-written variants, then `retarget.py`). Tools of this run: `build/cw/worker_tools/effect_modules/run6/`
(`gate.py` is in the folder above; `goodcheck.py`, `try_pairs.py`, `gen_init.py`, `variants.py` (text variants of a body against
the gate), `shd.py` (instruction diff after normalisation), `count.py`, `sizes.py`, `mktails.py`, `m2.py`, `addhdr.py`).

## Findings of the seventh C run (2026-10-11)

### Scan 1: results left in r3 (`run7/scan_r3.py`)

`equiv_check` cannot see an argument that the original takes from a call result still in r3. The scan works on the compiled
objects of every function that has C (target object from the disc slice and our object, same symbol): for every pair of calls X
and Y with no branch target or unconditional branch between them (conditional branches are allowed) where the original does
not write r3 between `bl X` and `bl Y`, it looks up the same pair (callee names, occurrence number) in our object and reports it
when our code writes r3 in between (a literal or another variable was passed) or the pair is absent. Of 2,718 such pairs in
the original it reports two:

* `fx_blur_step`: `fn_800AE52C(side, mon); if (fn_80097990(0, 0) != NULL)` is `fn_80097990(fn_800AE52C(side, mon), 0)` (the model
  slot is the first argument, the zero was invented). Fixed in the shared body (8 modules: b014, b080, b081, b111, b143, b161,
  b166, z162; the second bug of this kind in this body, the first was `fn_8009F260`). With the zero the effect asked
  `fn_80097990` for model slot 0 instead of the target's.
* `_unresolved` of b072: `rand` followed by `rand`; `rand` takes no argument, so it is not a bug (our code consumes the first
  result in r3 before the second call).

The same scan for f1 (float results) reports only calls whose float register is not an argument (`fn_800A99F4` takes an `s32`,
`PSVECMag` a pointer, `fn_8009FAD4` ints), so nothing. Neither scan can see a result that the original first moves to another
register and passes later (that is an ordinary variable in C).

### Scan 2: stack scratch against the original frame (`run7/scan_frames.py`, `port/tools/effect_views.py`)

* `effect_views.py` was run over all 233 modules (not only the complete ones: wrappers for the incomplete modules were made by
  hand, `#include "effect/<m>.c"` with the three entry points renamed, which is all `-fsyntax-only` needs): 746 views, 0
  disagreeing, 0 effect structs whose x64 layout differs from the console, and 7 views bigger than the stack object they
  look at, all of them the known harmless `fx_fn_update` case (`FxFnScratch` 0x2088, of which 0x1000 is padding, over
  `FxFnUpdScratch` 0x14E4). It ran again after the last body of this run.
* `scan_frames.py` compares `stwu r1, -N` of every function with C against the original and lists the address-taken stack
  objects. 158 function bodies have a smaller frame than the original: by 16 (about 95), 32 (45), 48 (15) or 64 bytes (1), all of them
  draws and places with the unexplained holes between the prim and the points (see the fourth run) and unused int-to-float
  temporaries; none passes a scratch struct to a view larger than the scratch. Only two frames above 0x300 are smaller
  (`fx_wave_rings16_draw` by 16, `fx_bolts_step` by 32); both have plain locals only (no scratch cast to a view) and their biggest object has
  the same size. The two scratch bugs of last time (`fx_fn_update`, `fx_beam_step`) show up in this list if the fix is undone.

### New bodies and what they taught

* **`patch_init.py` patched repeated stores wrongly** (`w->k70 = 3.0f; w->k70 = 2.0f;` became two stores of the first value, because the
  m2c draft keeps the first store of an offset only). Fixed in the tool: stores of the same offset are patched occurrence by
  occurrence. It showed as a missing `lfs` (one word short) in the gate and as a wrong value in `equiv_check`; check a patched
  init with `bag.py` before trusting it.
* **Funnel family, b162/b163/b181/b182.** The inits are patches of the b000 ones (`fx_fn_init1_p3..p6` and `fx_fn_init2_p3/p4`
  exact or one word off), the restart init (`init2b`) needs hand work: the m2c draft shows when a constant is shared with a store
  (`base = 128.0f; w->stream_radius = base; r = base + 40.0f * g`, b162's `fx_fn_init2c`, 128.0f loaded once) and when it is not (b163's
  `fx_fn_init2d`, `w->stream_radius = 80.0f` and `r = 128.0f + 40.0f * g`), and the textured init of b181/b182 uses 400/500/200
  (`fx_fn_init2e`, `fx_fn_init2e_p1` with the shared base again). Everything is exact in instructions except the stale return
  value of `init2b` (`mr r3, r30`, a register the function does not set; the result is not used; one word).
  `funnel/fn_unresolved.inc` takes `FNU_SND`, `FNU_T1..T9`, `FNU_END` and the three init names; the defaults are b000's, so
  b000/b172/b173 are unchanged.
* **Eight-chain family, b006/b013.** `ring/fx_chain8_init.inc` (also defines `FxChain8Top`, 0x216C bytes) and `fx_chain8_step.inc`. The
  step is exact in instructions (the constant compares are written `0x8000 <= x`, the light colour assigns `col.b` before `col.a`, the
  prog2/prog3 sums are `a + (step * tick + rate)`; `run7/tryvar.py` finds such spellings in a few minutes); the init is one `mr`/`li` away. The
  step needs forward declarations of the suffixed view tags of the retargeted draws (`struct FxChainPlaceR4Work;` and a
  prototype) because it comes before them in the module; the scratch is `u8 sc[0x2E68]` (frame 0x2EA0). The retargeted draws still
  have 4 chains in their `from[4]`/`prog[4][8]` views while the module has 8: the loops use `w->count`, so only the declared dimension is
  wrong (the machine code is right, `effect_views` does not look at array extents). `chain_unresolved.inc` got `CH_TOP`; b013's
  `_unresolved` is b003's three-attachment-point macro block with b013's constants (2 words short, like b003).
* **b143.** `fx_cones_step` (`FxCone`, 0x34 bytes). The module is complete and `data_check` is clean (76 objects). The spawn schedule of
  `_unresolved` follows b155's layout (`fx_find_free_*`, `fx_light_step`). Points of interest: the original writes the velocity of the
  burst debris into `debris[0..1]` (the loop counter, not the slot); kept. `fr = w->frame` as a local makes the 0x17/0x29 case reuse
  the switch value; indexed stores (`w->beams[slot].x`, not a pointer) match the original; `static const GfxUV` per quad and block
  are read in place.
* **`fx_prisms_step`** (b097 and b138, `FxPrism` 0x2C bytes): a four-sided beam; the ten points live in one struct (`FxPrismPts`) because
  the loops walk from the 5 start points into the 5 end points; the pointer `pp` is kept across both loops. One `mr` extra, size equal.
* **`fx_motes128f_place_n1`**: `retarget.py` stops with "overlap" when two fields move in opposite directions (src at 0x78 and dst at
  0x54 instead of 0x20 and 0x2C); a hand-edited copy of the type is 9 words from exact (bag 0). z149 got it through the shared class.

### Tools of this run (`build/cw/worker_tools/effect_modules/run7/`, copies in the main checkout)

`scan_r3.py`, `scan_frames.py`, `pi2.py` (patch_init plus text substitutions plus gate plus commit), `copybody.py` (copy a body with text
substitutions and register it), `tryvar.py` (try text variants against the sequence/bag diff and keep the best), `bag.py` (multiset
difference of the instruction streams), `near_unres.py` (nearest covered body for every missing one), `fnu_apply.py`, `addunres.py`
(append an `_unresolved` text to a module source), and the fixed `patch_init.py` in the folder above. The batch found no further
sibling: `retarget b031 fx_motes128f_place z097 ...` failed the dimension solver and was done by hand, the other candidates of
`near_unres.py` are below 0.77 similarity.

### Left for the next run

b097/b138: `_unresolved` 0xCA8 and 0xD58 (b097 has a spline, a burst, camera shake calls and eleven pools; b138 is the five-pool version);
b053/b069: `fn_180_3E5C` (0x9CC) and the 0x106C/0xA48 `_unresolved`; b070/b160 (`fn_197_3730`/`fn_229_638C` 0x54C is 0.68 similar to
`fx_coils_step`); z098 (`fn_166_1208` 0x604, `_unresolved` 0x11D8); z097/z149 (four shared draws 0x64C, 0x570, 0x49C, 0x3BC, one own
0x5F8/0x610 body and an `_unresolved` of 0x350 each); z276/z278 (seven bodies, all shared by both).

## Findings of the eighth C run (2026-10-12)

The run completed two modules, **b097 and b138**: 113 of 233 modules are complete in C; 2,247 instances have C plus 588 matching, of 3,997
(was 2,245 + 588). Fuzzy: both new `_unresolved` bodies rose from 0 (b097 92.6 percent, b138 96.3), nothing dropped; the module WARN
total is unchanged (144 = 5 main.dol + 139 module). `scan_r3.py` (57 call pairs in the two modules) reports nothing, `scan_frames.py` lists
only the known smaller frames of the old shared bodies (`fx_discs_step`, `fx_prisms_step`, `fx_splines_step`), and `effect_views.py` finds
0 disagreeing views in b097 and b138.

### Ranking: what is left, by module

`run8/rank.py` (needs `build/bodies.tsv` from `module_bodies.py --tsv`) lists the incomplete modules by the bytes still missing. After the
two done here, only modules that need draws, steps or inits remain: the modules with one missing body had only `_unresolved`
(b097, b138). Cheapest next: b069/b053 (a shared 0x9CC draw, `fn_196_568C`/`fn_180_3E5C`, a coil/prim draw with trig and prim fills: the
m2c draft is 450 lines; plus a 0x106C and a 0xA48 `_unresolved`), b070 (`fn_197_3730`, 0x54C, is 87 percent the same instruction multiset as
`fx_coils_step`: a near sibling that needs the extra `fadds` at the start, no `flags & 1` branch and different offsets in the colour
block; plus an `_unresolved` of 0xF4C), z098 (0x604 shared with four modules, `_unresolved` 0x11D8), z276/z278 (seven bodies, all shared by
both: two inits of 0x4C4 that build the unrolled `(k << 14) / 64` tables, three draws, a step, an `_unresolved` of 0x3AC), z097/z149
(four shared draws, a 0x5F8/0x610 init and a 0x350 `_unresolved`).

### What the two `_unresolved` bodies showed

* **An `_unresolved` is cheap when a sibling module has the same skeleton.** b097 follows b047/b111 (ribbon or debris plus shake plus
  burst plus the inline light), b138 follows b090/b111 (the light prism: `fn_80093340`, `fn_800A2768` with `prio = (u32)(4.0f * depth) - 1`,
  `fx_sqrtf`/`fx_atan2` and `fn_800A28F4` for the swing). Write the work struct from the offsets the step calls use
  (`fx_xxx_step(w + K, ot, n)`: the array starts at K and ends where the next begins), then read the spawn code off the m2c draft
  (`m2c_fn.py <module> _unresolved`). Both bodies came out at 0 differing instruction multiset words after the first fixes
  (`run7/bag.py`), `.rodata` identical to the target, and 1 and 0 words short in the compiled size.
* **The instruction multiset (`bag.py`) found every real difference at once; the positional diff did not.** The registers of `w`/`ot`
  come out swapped against the target in b097 (`w` in r27, `ot` in r28; the same as b111, b047 and b143, whose `_unresolved` do not match
  either), so a masked diff shows hundreds of words; no declaration order moved it.
* **Three codegen details to remember.** (1) `(u8)(rand() >> 4)` stores through `srawi`, the original's `extrwi 8,20` is
  `(rand() >> 4) & 0xFF` (beam seed). (2) A `Vec` copied component by component with `f32` stores differs from the original's `lwz/stw`
  copy: assign the whole `Vec` (`prisms[0].start = w->pa`). (3) A float-to-`u32` cast is a call to `__cvt_fp2unsigned`; a cast to `s32` is
  an inline `fctiwz` (prism `prio`).
* **The b097 layout:** `tex[4]`, `debris[100]`, `hist[20]` and `ribbon[2]` at 0x1470/0x15B0 (the m2c showed the pointer to 0x1470 inside
  the ribbon), `discs[3]`, `beams[2]`, `loops[4]`, `tails[4]`, two `Vec` and `prisms[2]` (0x19A8..0x1A18), the shake, the burst
  (0x12F8 bytes) and the light; only `prisms[0]` is ever filled. b138: `debris[150]`, `discs[3]`, one beam, `tails[4]`, `prisms[3]`,
  three `Vec` (start, end, step), the light.

### Optional check: b080 and b119 draw nothing on PC

`equiv_check` reports no WARN for either (b119: 4 OK, 4 NOTE; b080: 4 OK, 2 NOTE). The instruction-multiset differences of the b119 functions
are register moves and scheduling only (`fx_tr48_step_b119`: one `lha` of `state[i]` and a `mr`, `fx_tr48_trail_place_b119`: two `mr`, `fx_tr48_rings_draw_b119` and
`fx_tr48_sparks_draw_b119`: the load order of a `Vec` copy); `_unresolved` differs in how `progress == 0x10000` and the `progress < 0xFFFF` clamp
are compiled (the target: `subis`/`cmplwi`/`beq`; ours: a branchless sequence), which is the same test. `.rodata` is 0x60 bytes shorter
than the target's only because the target keeps pool literals of code that no function of the module loads (the common prefix of the
module family: 633.0, 640.0, 480.0, pi, 32768.0 ...). No wrong constant, swapped argument or missing store was found; the cause of the
empty picture is not in the C that was compared (look at the textures and the prim guard on the PC side, or at the state words
`fx->state[]`/`ring_state[]` that the draws wait for).

### Tools of this run (`build/cw/worker_tools/effect_modules/run8/`)

`rank.py` (incomplete modules by missing bytes, with how many modules share each missing class), `sc.sh MODULE FUNC` (build the module
object and print the masked diff summary), `cmpfn.py M1 F1 M2 F2` (instruction diff of two functions of two modules after
normalisation, with the similarity ratio: finds near siblings quickly), `fuzzcmp.py` (report.json against the one saved at the start,
per unit and virtual address). A fresh worktree needs `orig/GYFEA4` and `build/{compilers,binutils,tools}` copied from the main
checkout, and `build/cw/{sdk_tools,m2c,worker_tools/effect_modules}` for the tools (copy the folder itself: `cp -r` of the
`effect_modules` directory into an existing `worker_tools/` put its files one level too high in this run).

### Left for the next run

The ranking above. The nearest sibling candidates found: `fn_197_3730`/`fn_229_638C` (0x54C) from `fx_coils_step` (87 percent); z276/z278 `fn_47_F54`
(0x294) and `fn_47_1720` (0x28C) from `fx_funnel_orbs40` (0.67) and `fx_funnel_orbs` (0.46); z097/z149 `fn_26_17A8` (0x3BC) from `fx_sprites64_draw`
(0.74); z162/b180/z180 `fn_167_18D4` (0x620) from `fx_beams_step` (0.77) (z162 also needs `fn_167_1278`, 0x65C, shared by five modules).

## Matching trial (2026-10-12)

A bounded run (about 1 hour) to see how hard it is to turn equivalent effect C into exact matches and what that does to "linked". Start: 588 of
3,997 instances exact (almost all entry points), 1 of 233 modules linked (`z310`). End: **637 exact (+49), still 1 linked**. Fuzzy: 956 functions
rose, none dropped (`run8/fuzzcmp.py`); `equiv_check` WARN total 144 -> 141 (the exact functions left the check; no new WARN).

### What blocks a module (`build/match1/rank_exact.py`, `cover2.py`; copies in the main checkout's `worker_tools/effect_modules/match1/`)

* Every module needs **all** its functions exact **and** `.rodata`/`.data` identical. After `z310`, the module with the fewest non-exact functions has
  5 (b059, b167-b169: `_unresolved` plus `fx_discs_step`, `fx_beams_step`, `fx_debris_step`, `fx_tails2_step`); the typical complete-C module has 6-10, and its
  `_unresolved` (module-specific, 2-4 KB, 85-96 percent) is always one of them. The generic steps sit in 25-72 modules each at 77-99 percent:
  `fx_discs_step` 72 modules/96.0, `fx_beams_step` 60/92.0, `fx_rings_step` 55/97.2, `fx_sprites_step` 53/99.2, `fx_debris_step` 50/88.1, `fx_burst_step` 49/77.5,
  `fx_spline3` 39/88.1, `fx_splines_step` 33/77.6, `fx_tails_step` 25/82.7; `fx_strip_quad` 105/99.7, `fx_quad_screen_uv` 43/98.7.
* Cheapest modules by remaining differing words (fuzzy based): b143 (169 words in 7 bodies: `_unresolved` 55, `fx_debris_step` 46, `fx_beams_step` 28,
  `fx_discs_step` 21, `fx_blur_step` 11, `fx_cones_step` 3, `fx_loops_step` 3), b138 (220), b167/b168/b169/b059 (222; the first three share one `_unresolved`, 51 words),
  and the grid family b043 (128), b038 (163), b036 (211), b012/b033/b042/b139 (about 250): `_unresolved` is tiny there but the five shared grid bodies
  (`fx_grid24_draw` 56, `fx_grid24_place` 30, `fx_sprites64_draw` 14, `fx_motes64_place` 11, `fx_grid_step` 8) are at 82-98 percent. The four generic steps
  (`discs`, `beams`, `debris`, `tails`) exact would leave b138 and b143 one `_unresolved` away (b143 also `blur`), and b167-b169/b059 one `_unresolved` plus `tails2`.
* **Data was the other blocker for about 150 modules.** `.rodata` differed in 192 of the 197 modules whose data was 0 percent. One systematic cause, fixed here:
  `fxlib.h` defined `static const FxAtlas fx_atlas_tbl` (0xF0 bytes), and a file-scope `static const` is emitted into `.rodata` even when nothing reads it, so every
  module that includes `fxlib.h` carried an atlas that the original only has in the b039 family. The table now lives in `lib/atlas_tbl.inc` (include guarded) and only the
  six files that read it include it (`fx_debris_step`, `fx_motes_step`, `fx_strips_step`, `fx_tails_step`, `fx_tails2_step`, `pool_head_a.inc`). The 36 modules
  with identical data are still identical; in the others ours is no longer 0xC4-0xF0 bytes too long and the first 0x50 bytes (the common prefix) agree; 956 functions
  gained 0.01-0.1 percent because their pool displacements no longer shift. What still differs in `.rodata` of the complete-C modules is the function-literal
  pool, which follows the exactness of the bodies (b043: 0xC0 bytes in the original against 0x94 in ours). `build/match1/rodata_classes.py` classifies.
* No module flipped. A flip needs 5-8 hard shared bodies and a unique `_unresolved` together; that did not fit in one hour.

### Bodies polished (time and attempts)

| Body | Modules | Fuzzy before -> after | Exact | Attempts / time | What it was |
|---|---|---|---|---|---|
| `fx_orbs_place_a` | 24 | 99.5 -> 100.0 | yes | 3 / about 15 min | one `fmuls` operand order, the order of three counter updates |
| `fx_orbs_place_b` | 24 | 99.5 -> 100.0 | yes | 1 (same recipe) / about 5 min | the same two, plus the operand order of a `* 1.4f` |
| `fx_strip_quad` | 105 | 99.7 -> 100.0 | yes | 3 by hand, then 1 (2026-10-12) / about 5 min | `x / 2.0f` instead of `x * 0.5f` (the same division-form rule as `fx_quad_screen_uv`) |
| `fx_rings_step` | 55 | 97.2, unchanged | no | 1 (5 declaration orders) / about 5 min | callee-saved registers one too high: open |
| `fx_grid_step` | 7 | 97.8 -> 100.0 | yes | 1 (hill climb over 9 declarations), then permuter overnight 2026-10-13 and a role search / about 15 min | `flag = phase = 0;` (not two statements), the rows loop counts with `j`, and the grid cell count reuses the motes counter `done` (permuter hint: variable reuse); b012, b033, b036, b038, b042, b043, b139 each +1 function, no module complete yet |
| `fx_quad_screen_uv` | 43 | 98.7 -> 100.0 | yes | permuter 25 min, then 3 by hand / about 10 min | `/ 4.0f` instead of `* 0.25f` (see below) |
| `fx_sprites_step` | 53 | analysed only | no | 0 | see below |
| `fx_funnel_line`, `fx_funnel_line_r1-r3` | 12 | 99.8 -> 100.0 | yes | 1 / about 1 min | `d * (f32)k / 8.0f` instead of `* 0.125f` (division form) |
| `fx_funnel_mesh`, `fx_funnel_mesh_r1-r2` | 9 | 99.91 -> 100.0 | yes | 1 / about 1 min | `span_y * (f32)row / 8.0f` (division form) |
| `fx_line9_place` | 5 | 99.8 -> 100.0 | yes | 1 / about 1 min | `f * (f32)k / 8.0f` (division form) |
| `fx_rite_l_place` | 5 | 99.7 -> 100.0 | yes | 1 / about 1 min | `f * (f32)j / 8.0f` (division form) |
| `fx_rite_u_place` | 5 | 99.5 -> 100.0 | yes | 3 / about 4 min | division alone made the registers worse (17 words); the row height as a loop temp `ring_y = height * (f32)j / 8.0f;` before the k loop gives the original allocation |
| `fx_quad_screen_uv2` | 10 | 98.8 -> 100.0 | yes | 3 / about 3 min | `/ 4.0f` for the centroid, and the last clamp written `} else if (1.0f < v)` like the other seven (it was a separate `if`, which kept a reload and a `blr` in the wrong place) |
| `fx_grid9_place` | 5 | 99.6, unchanged | no | 3 / about 2 min | same shape as `fx_rite_u_place` but the allocation (f26-f29) stays off with division, temp or `*=` |
| `fx_pairs128_place`, `fx_motes128_place`, `fx_bounce_step`, `fx_sprites_step`, `fx_trails_draw` | 4 to 53 | unchanged | no | 1 each | division form changes at most 4 words; the differences are scheduling, register allocation or frame layout |
| `fx_discs_step` (2026-10-13) | 72 | 96.0 -> 99.6 | no | about 10 / 60 min | 270 -> 8 differing words plus the frame (0x2C0 against 0x2E0): `width / 2.0f`; the previous-point copies interleaved (`q0 = p0` before the angle, `q1 = p1` after `p0`, `q2 = p2` after `p1`; the scheduler cannot move them over the `cos`/`sin` calls); the float locals declared `out_x..in_y, prev_out_x..prev_in_y, ang, rate` (FPR order follows the declaration order: the original has `rate` in f14 and `ang` in f15); header `tag` before `count_m1`; the `qb` alpha chain written `v[2] = v[3] = ...` (rightmost stored first); the triangle clears only `corner[0]` (no dead `corner[1].y = 0`). **Behaviour fix:** the flicker test is `((rand() >> 4) & 0xFF) > 0xD0` (ours had `>> 12`; `equiv_check` did not flag the shift). Left: two 12-byte stack holes (see "Stack holes" below) and `n` in r31 instead of r27 (declaration orders, `int`, ternary and reuse of `tick`/`age` did not move it) |
| `fx_beams_step` (2026-10-13) | 60 | 92.0 -> 92.1 | no | about 6 / 25 min | declaration order `q, seg_mtx, view, turn, model_view, corner, depth, dir, rot` gives the original's object order (the frame was already 0x1D0); header `tag` before `count_m1`. Left: an 8-byte hole between `corner` and `depth`, the `u8 idx` updates (the original adds 4 at once, `addi r28,r28,4` before the loads, then 1 or 2; ours folds them into +5/+6), register numbers (`len` r31, `idx` r28, `m` r27 in the original) and the int-to-float temp order |
| `fx_debris_step` (2026-10-13) | 50 | 88.1 -> 92.4 | no | 3 / 15 min | `FxAtlas atlas;` declared first (it is the top object of the original frame) and assigned after `fn_8009F7DC` (the original calls first, then copies the atlas); `vel.y + accel` and `pos.x + vel.x` operand order. Left: the original saves r26-r31 (ours r24-r31: ours hoists `&fx_debris_uv2[1]`/`&fx_debris_uv1[1]` into r30/r29, the original addresses every uv word from the pool anchor), the atlas row through a pointer (`add r10; lfs 0(r10)` against our `lfsx`), the switch temps' slots (case 1's temp above `depth`, cases 2/3 below, 12-byte hole) |
| `fx_tails2_step` (2026-10-13) | 16 | 84.9 -> 85.0 | no | 1 / 2 min | header `tag` before `count_m1` only; frame 0x380 against the original's 0x370, not analysed further |
| `fx_motes64_place` (grid family, 2026-10-13) | 7 | 95.2 -> 99.99 | masked exact (2 pool-displacement words) | 3 variant sweeps / about 25 min | the five angle counters (`c1`, `c3`, `c4`, `c5`) are products of the loop index (`fn_800A99F4(i * 0x3358)`, `i * 0x865`, `i * 0x865 + 0x4000`, `i * 0x7500`), `ra` is inline (`radius = f(c) * (kA * (1 - f(progress)))`), `Vec path` declared before `Vec offset`, `grow` before `half` |
| `fx_grid24_place` (2026-10-13) | 7 | 89.7 -> 99.99 | masked exact (1 pool word) | 5 sweeps / about 30 min | `dir_angle = i * 0x14E13; shape_angle = i * 0x7865;` at the top of the row loop and `spread_angle = j * 0x14E13;` right before `radius = (g_r * spread_prog) / 16384.0f` (its position decides the induction-variable order), the `y` product of both position blocks through a float temp (`lift = rise_max * f(...)` before the three stores), `s32 progress, j, i` declaration order |
| `fx_sprites64_draw` (2026-10-13) | 7 | 94.1 -> 96.3 (20-21 words left) | no | 3 sweeps / about 20 min | `FxProjSlot` (see below), `seed = i * 0x6580` in the loop, declaration order (`f32 sin_a` first); what is left is the schedule of the four colour byte loads/stores |
| `fx_grid24_draw` (2026-10-13) | 7 | 81.6 -> 83.1 (161 words left, 0x4B4 against 0x4B8) | no | 4 sweeps / about 25 min | `FxProjSlot`, `row_angle = i * 0x6580` in the loops; the register numbering of `angle`, the projected-point pointer and `s` is still off, and the second loop's setup is one instruction short |

Instances: 48 from the two orb bodies (24 modules each) plus one more function that reached 100 percent through the atlas change. Per exact body about 10-20 minutes and
3-4 compiles per idea once the cause is known; finding the cause took most of the time.

### Stack holes (2026-10-13 run on the four blockers; cause found 2026-10-14)

**Cause: the original's locals are bigger than ours, and MWCC 1.3.2 orders stack slots by size class.** No construct leaves an unused slot
behind: every hole is the unused part of a real object (an array declared longer than the code uses, or a record around the used `Vec`).
What hid this is the slot order, which is not plain reverse declaration:

* **Slot order rule (GC/1.3.2, measured in small files, `build/cw/worker_tools/stack_holes/h13.c`, `h15.c`, `h16.c`):** address-taken locals
  are sorted ascending by their size **rounded up to a power of two** (4, 8, 16, 32, 64, 128...), and equal keys go in **reverse declaration
  order** (last declared lowest); block-scope locals and the locals of inlined helpers count as declared after the function-scope ones (inline
  expansions after blocks, a later expansion lower). So `Vec` (12) and `f32 x[4]` (16) share a class, `Vec[4]` (48), `Mtx` (48) and `Vec[5]`
  (60) share the 64 class, `FxTri` (72) and `FxQuadCP` (88) the 128 class. GC/1.1 to 1.2.5n do not sort (pure reverse declaration); the code
  itself is 1.3.2's, so the compiler was right and the declarations were wrong.
* **Read the original's sizes from its order.** An object that sits in another class than its declared size allows, or a gap after an
  object, gives the original's size. Example `fx_beams_step`: the original has `depth` at sp+0x24, *between* the `Vec`s and `corner` instead of at
  sp+8 with the 4-byte objects, so it is in the 16 class, and the next object starts 12 bytes later: `f32 depth[3]`.

**Hole kinds found so far and their constructs:**

| Kind | How to recognise it | Construct | Bodies (verified) |
|---|---|---|---|
| A: depth array | The `f32*` passed as the 4th argument of `fn_800A2598` (prim projection) sits in the 16 class (among the `Vec`s, not at sp+8) and is followed by 4-12 unused bytes; only `depth[0]` is read | `f32 depth[N];`, pass `depth`, read `depth[0]`; N = 3 for a triangle (`FxTri`), 4 for a quad | `fx_beams_step` [3], `fx_discs_step` [4], `fx_debris_step` [4], `fx_tails2_step` [4] |
| B: projected-point record | The `Vec*` out of `fn_800A2768` (point projection) has 4 unused bytes before and 4-8 after it (32 class, above a 16-byte prim), and the original keeps `&point` in a callee-saved register | `FxProjSlot cen_view;` (`fxlib.h`), pass `&cen_view.pos` (grid-family lane, 2026-10-13) | `fx_sprites64_draw`, `fx_grid24_draw`, trial `fx_orbs_draw_a`; checked here on `fx_halo33_draw` (160 -> 36 words, while `depth[4]` gives 49: B, not A, is the real one there) |
| C: longer corner array | A 12-byte gap right above the corner array `corner` (between `corner` and the next `Mtx`, all in the 64 class) | `Vec corner[5];` with four used | `fx_discs_step` |
| D: separate small objects | The original keeps the four atlas UVs lowest of all (8 class) where ours puts `GfxUV uv[4]` in the 32 class above the `Vec`s | four `GfxUV` locals (declared `uv3`, `uv2`, `uv1`, `uv0` scored best) | `fx_tails2_step`, `fx_debris_step` |
| E: function-scope temp | One `switch` case's swap temp sits above `depth` (function scope), the other cases' temps below it (blocks) | declare that temp at function scope (`Vec t;` after `corners`) | `fx_debris_step` case 1 |

**Results on the four blockers** (all four now have the original's stack slots, every offset equal; fuzzy rose in all 198 instances, none
dropped; `equiv_check` total unchanged at 141): `fx_discs_step` 204 -> 4 differing words in most of its 72 modules (19 in b014, b059,
b167, where 15 are pool displacements of other bodies): only `n` in r27 instead of r31 is left (moving the declaration of `n` changes
nothing). `fx_beams_step` 216 -> 61 (also `beam->table[idx++]` for the one-byte z offset: the original adds 1 to the untruncated index after
the load); left: the `len`/`idx`/`m` register numbers, the order of two `stfs` into `corners`, the int-to-float temps. `fx_debris_step` 309 ->
208-214 and `fx_tails2_step` 522 -> 321-325: left is the original saving r26-r31 (debris) or r23-r31 (tails2) where ours saves two more,
because ours hoists the uv table addresses into registers; the frames are 0x10/0x20 bigger only for that reason. No module flipped.

**Rollout recipe** (tools in `build/cw/worker_tools/stack_holes/`: `var2.py MODULE FUNC INC VARS.py [-s] [-apply NAME]` scores text
variants on a copy of the `.inc` and module without touching either, `-s` prints the stack offsets of ours and of the original;
`depthscan.py` tries kind A on every short body; `depthscan.txt` is its output):
1. Take the short bodies from `scan_frames.py` (run 7). For each, print the original's offsets and map every `addi rX,r1,K` to the object
   (the call it feeds tells which).
2. Give each object its class (size rounded up to a power of two) and check the original's order against the rule. A `depth` that is not
   at sp+8 is kind A (its size is the distance to the next object); a gap of 4 before and 4-8 after a projected `Vec` is kind B; a gap right
   above an array is kind C; an object lower than its declared class allows is kind D; a block temp above function-scope objects is kind E.
3. Apply the construct, then fix the declaration order inside each class (reverse declaration) until every offset agrees, and only then
   look at registers.
4. Kind A candidates from `depthscan.txt` (82 short bodies pass `&depth`): with the original frame and a big drop, calling `fn_800A2598`:
   `fx_coils_step` [4] (193 -> 61 masked words), `fx_spinquads_step` [4] (172 -> 23), `fx_flips_step` [4] (225 -> 60), `fx_cones_step` [4]
   (126 -> 38), `fx_streaks_step` [4] (184 -> 74), `fx_prisms_step` [4] (frame only, 150 -> 108). The point draws that also improve with
   `depth[N]` (`fx_halo33_draw`, `fx_lattice5_draw`, `fx_band2_draw`, `fx_rite_b_draw`, `fx_rite_h_draw`, `fx_wave_discs_draw`,
   `fx_wave_fields_draw`, `fx_wave_table_draw` [4]; `fx_part_draw`, `fx_swirl_a_draw` [5]; `fx_disc_draw` [2]; `fx_scrband_draw` [3]; and
   their `_r*`/`_n*` copies) gain because 16 bytes move: try kind B there first (it won on `fx_halo33_draw`). Not explained by A (frame
   wrong or worse for every N): `fx_swarm40_draw`, `fx_swarm128*_draw`, `fx_swirl_b/c_draw`, `fx_rite_v_draw`, `fx_bolts_step`,
   `fx_tubes_step`, `fx_fnband_draw*`, `fx_rite_u_draw`, `fx_chain_draw`, `fx_orbs_draw_a`, `fx_rings2_draw`, `fx_discs16_draw`: classify
   them with step 2. The 77 short bodies without `depth` need step 2 as well; some are not holes at all but register pressure (the original
   saves more callee-saved registers: `fx_helix64b_place`, `fx_funnel_helix2`).

### Codegen lessons from the exact results

* **A named temp changes the operand order of a multiply.** `h = a + b * f(c); s = h * f(r);` compiles to `fmuls f0, f31, f1` (variable first, call result second);
  the original is `fmuls f0, f1, f31`. Writing it inline, `s = f(r) * (a + b * f(c));`, gives the original (and the original call order, c then r: the right operand
  is evaluated first). The *source* order of the two factors (`h * f()` or `f() * h`) changes nothing. This is the "call result first in places" puzzle from the
  fourth run: look for a temp that holds the other factor.
* **The order of the independent loop-counter updates at the end of a loop is scheduling.** `a += ..; b += ..; c += ..;` came out b, c, a; the six
  permutations scored 3, 2, 2, 5, **0**, 4 differing words (exact is `c, a, b`). Try all six (6 compiles).
* **`x *= k` versus `x = k * x` or `x = x * k` with a float constant**: `*=` gives the (x, k) operand order, the other two (k, x). The original's
  `lfs f1, scale; lfs f0, k; fmuls f0, f1, f0` is the `*=` form.
* **Not helping** (3 tries on `fx_strip_quad`): `f32 half = 0.5f;` as a local at the top, at the declaration or before use (constant-propagated, identical code),
  `s * (wa * 0.5f)` (two words more), the source order of the factors. The constant-first order of `s * wa * 0.5f` is the same family as the orb result, but there is
  no temp to remove; the rest is the f4/f5 swap of the product and the constant.
* **`fx_sprites_step` (analysis)**: the frame has the original's size, but the original has five `Vec` temps for the switch (three below `depth`, two between `corner`
  and `depth`) and ours four, so `depth`, `corner`, `rot`... sit 0xC-0x24 bytes off and every stack displacement differs; the instruction multiset is identical
  (0 words after masking registers and displacements). Which switch temps are function scope and which block scope is the lead.
* **`fx_quad_screen_uv` is exact now (2026-10-12, 43 instances, about 10 minutes by hand after the permuter run, `docs/permuter.md`)**: the centroid is written `(sum) / 4.0f`, not `(sum) * 0.25f`. MWCC turns the division by a power of two into a multiply by the reciprocal with the operands in (x, k) order (the same order as `x *= k`), and the f6/f7 swap in the other 220 words follows from that one order. **`fx_strip_quad` is exact too (2026-10-12, 105 instances, 0 differing words):** the lead was right, all eight `x * 0.5f` are `x / 2.0f` (`sin_t * wa / 2.0f`); the pool still holds 0.5, the operand order becomes (x, k) and the f4/f5 swap goes with it. No module flipped (the other bodies are still short). **`fx_rings_step`**: the original keeps `n` in
  r31, above the pool anchor (r30), so `n` is allocated before the anchor; permuting `i`, `j`, `n` does not move it.

### Cost estimate and recommendation

* One polished body: 10-20 minutes when the difference is one operand order or one statement order (2 of the 5 tried), open-ended (an hour or more, often failing)
  when it is register assignment or stack layout (3 of the 5, plus the two analysed). Matched instances per hour: about 50 in this run, from two bodies that sit in 24
  modules each.
* One linked module: not within an hour. The first flips need the four generic steps (`discs` 21 words, `beams` 28, `debris` 46, `tails` 89 or `tails2` 75, all
  stack-frame or register puzzles, each in 25-72 modules) plus the module's own `_unresolved` (50-120 words). Estimate 4-8 hours of Sonnet time for the first module,
  then each further module of the same family (b138/b143, b167-b169/b059) costs only its `_unresolved` (30-60 minutes if a sibling is exact), because the shared bodies
  carry over.
* What would make it cheaper: (1) a permuter run on the register-only bodies (`fx_strip_quad`, `fx_quad_screen_uv`, `fx_rings_step`, `fx_grid_step`, `fx_orbs_draw`);
  single functions under 400 instructions are in range; (2) for the stack-layout cases, the switch-temp/`corner`/`depth` scope experiment on `fx_sprites_step` first, then the
  same pattern on `fx_discs_step` (frame 0x2E0 against ours 0x2C0), `fx_burst_step` and `fx_debris_step`; (3) run `data_check` on every complete-C module after each body
  (the `.rodata` of a complete module is a free check of its literals); (4) keep `-inline noauto`.
* Recommendation: **alternate**. A polishing run on the shared near-misses with these recipes pays in matched instances now (each exact shared body is 24-105
  instances), and coverage runs keep adding bodies that later become polishing targets. Do not expect linked modules before the four generic steps are exact: plan one
  dedicated run on `fx_discs_step`, `fx_beams_step`, `fx_debris_step`, `fx_tails2_step` (with a permuter if there is one), then b167-b169 and b059 with the shared
  `_unresolved`, then b138/b143.

### Tools of this run (`build/cw/worker_tools/effect_modules/match1/`)

`rank_exact.py` (non-exact functions per module and per body from `report.json`), `cover2.py` (cost per module in differing words, greedy flip plan), `survey.py MODULE FN..`
(differing words, the same after masking registers and displacements, frame sizes), `side.py MODULE FN [lo hi]` (target and ours side by side), `dw.sh MODULE FN` (build and
count differing words), `tv.py MODULE FN FILE OLD NEW1 NEW2..` (text variants scored by register-sensitive differing words, keeps the best), `users.py BODY` (modules using a
body, with their data state), `rodata_classes.py` (`.rodata`/`.data` mismatch classes over all modules). Run them from the repo root of a worktree with the effect objects built.

## FxProjSlot rollout (2026-10-13)

A bounded run (about 2.5 hours, `decomp-worker`) that applied the `FxProjSlot` finding to every draw body that projects a point with `fn_800A2768`, then swept the cheap levers per
body. Start: 838 of 3,997 instances exact. End: **897 exact (+59, 15 bodies)**; fuzzy: 0 dropped (`fuzzcmp`); `equiv_check` WARN total 138 (141 at the start, no new WARN);
no module flipped (b059/b167-b169 and the grid modules still need their `_unresolved`).

**FxProjSlot.** 120 of the 131 bodies tried take it (`Vec vp;` -> `FxProjSlot vpx;`, `&vpx.pos` at the call, `vpx.pos` at every use). The differing-word count fell in all of them
(raw words: `fx_rings2_draw` 236 -> 25, `fx_band2_draw` 230 -> 29, `fx_discs16_draw` 237 -> 27, `fx_wave_discs_draw` 232 -> 21, `fx_lattice5_draw` 177 -> 65, `fx_orbs_draw_a` 160 -> 59,
`fx_halo33_draw` 166 -> 136, `fx_rite_b_draw` 232 -> 74, `fx_sprites64_draw_r1/r2` 161 -> 40). Not kept: `fx_helix64_draw`, `fx_helix64b_draw` (+ 7 copies) and `fx_wave_ring_draw` (+ 2 copies), 34
instances, because the word counts fall there too but objdiff's fuzzy dropped by 0.4 percent (they stay on a bare `Vec`); `fx_orbs3_draw`, `fx_blur_step`, `fx_grid4x96_draw`, `fx_swirl_*_draw`,
`fx_trails_draw`, `fx_scrmesh_step` (the count rose or stayed; they take other levers below). `fx_streaks_step` keeps the point inside a prim. Bodies that project prims with `fn_800A2598` are kind A (a depth array),
not this.

**Levers found by scoring** (each applied to every body where it lowered the count; natural C, no helper):

1. **`tag` before `count_m1` in every prim header** (`q.hdr.tag = 0x58; q.hdr.count_m1 = 3;`, also `dead.` and `p2.`): 8 words in about 57 bodies (the same order the discs/beams/tails2 steps need).
2. **`GfxOT* ot;` declared last**, after the loop counters: `ot` then takes the lowest of the callee-saved registers like the original (`fx_lattice5_draw`, `fx_rings2_draw`, `fx_band2_draw`,
   `fx_discs16_draw`, `fx_rite_b_draw`, the fnline family, `fx_orbs_draw_a_r*`: 48 bodies). The rest of the block is then a normal size-class and declaration-order problem (`dh.py`).
3. **A `for (m = 0; m < 1; m++)` loop that contains the k loop** (not followed by it) in `fx_lattice5_draw`, `fx_wave_fields_draw`, `fx_halo33_draw`, `fx_wave_shape_draw`: the pooled `4.0f` is then loaded above the m loop,
   and the table index is `[m]` / `[m + 1]` instead of `[0]` / `[1]`. Removes the whole structure difference (56 raw words in `fx_wave_fields_draw`).
4. **Fan copy order.** In loops that draw a fan (three vertices that move, `v[0]` the centre) the four copies are `v[0], v[1], v[2], v[3]`, not `v[1], v[2], v[3], v[0]`: the scheduler keeps stores that nobody loads
   in source order, so the centre's three stores come before the z stores of the others. This was the last difference of `fx_rite_b_draw`, `fx_wave_discs_draw`, `fx_rings2_draw`, `fx_band2_draw` and `fx_discs16_draw`.
5. **Four vertices: the four copies first, then the eight modifications** (`q.v[0].pos = vp2; q.v[1].pos = vp2; ...; q.v[0].pos.x = q.v[0].pos.x + su; ...`), not copy-and-modify per vertex (same scheduler rule as 4):
   `fx_orbs_draw_a` 31 -> 22 words, `fx_grid24_draw` -21, `fx_orbs3_draw` -39, `fx_grid4x96_draw` -11.
6. `base = w->spin * w->frame;` right after `ot = fn_800A1998();`, before the header stores (`fx_orbs_draw_a`).
7. Carried to the `_r*`/`_n*` copies of the grid-family bodies (as patches, each copy scored): `acc = i * 0x6580;` / `seed = i * 0x6580;` at the top of the body in `fx_grid24_draw_r1/r2` and `fx_sprites64_draw_r1/r2`
   (161 -> 21 words in `fx_sprites64_draw_r1/r2`), index-derived angles in `fx_grid24_place_r1-r3` (1 pool word each, like the base) and `_n1/_n2`, which also need
   `if (p < 0) { p = 0; } else if (p > 0x4000) { ... }` (the same for `q`): the original has the `else`, one `b` less per clamp.

**A behaviour bug found by the scoring.** `fx_band2_draw` and `fx_discs16_draw` (and their `_r*` copies) set the colour of vertices 2 and 3 in the `m == 1` band to `0, 0, 0, 0`; the original loads the second
colour's rgb (`w->cb[0..2]`) and clears only the alpha (black rgb at alpha 0 against the colour at alpha 0 changes the gradient across the band). `equiv_check` did not see it (stores of constants).

**Results** (representative module, raw / difflib-aligned words with `fsc.py`, before -> after; n = modules).
Exact: `fx_lattice5_draw` (+ `_r1-_r4`, 13 modules), `fx_band2_draw` (+ `_r1-_r2`, 10), `fx_discs16_draw` (+ `_r1`, 9), `fx_rite_b_draw` (+ `_r1`, 6), `fx_wave_discs_draw` (10), `fx_wave_fields_draw` (+ `_r1`, 11): 59 instances.
`fx_rings2_draw` (7): 236 -> 3 (three `lfs` displacements into the module pool: masked exact). Near: `fx_rite_h_draw` (5) 182 -> 5 (`ot`/`k` registers), `fx_sprites64_draw` (7) 19 and `_r1/_r2` 21,
`fx_orbs_draw_a` (24) and `_r1-_r4` (8) 160 -> 22, `fx_scrband_draw` (5) 19 differing (structural 179), `fx_halo33_draw` (20 with copies) and `fx_wave_shape_draw` (10) 26 differing (structural 81), `fx_wave_table_draw` (11) 27,
`fx_bands5_draw` (5) 30, `fx_grid24_draw` 79 (`_r1/_r2` 81), `fx_wave_rings16_draw` 90, `fx_fnline_draw*` 90, `fx_pairs128_draw*` 112, `fx_orbs3_draw*` 133, `fx_swarm40_draw*` 219, `fx_swarm128f_draw*` 197,
`fx_orbs_draw` (24) 175, `fx_trails_draw` (18) 290.

**Open (tried, not solved).**
* `fx_halo33_draw` / `fx_wave_shape_draw`: the original increments the scratch parameter `s` itself (`addi r31,r31,4` in the k loop, no copy); ours copies it into a free register. The original has `ot` r30 and `s` r31,
  ours the other way round; no declaration order, `ot` position or loop shape changed it.
* `fx_wave_table_draw`, `fx_scrband_draw`: the original copies `s` into a second callee-saved register before the first call (`mr r30,r26`) and reuses the parameter register for a constant that is tested
  (`li r26,0; cmpwi r26,0`; the coverage worker's `first = 0; if (first == 0)`). That is what an inlined helper with a constant argument looks like. A `static inline` helper was not inlined under `-inline noauto`
  (body too big) and the experiment was dropped.
* `fx_orbs_draw_a`, `fx_sprites64_draw`: the original issues the colour loads as g, b, alpha, r (ours r, g, b, alpha), and adds `a = (i % 3) * 0x850 + base + i * 0x1850` as `(x + base) + ind` (ours `(x + ind) + base`);
  about 20 statement-order and expression variants changed neither.
* `fx_rite_h_draw`: `ot` r20 and `k` r22 in the original, the other way round in ours; the declaration hill climb ends at 5 words.

**Tools** (`build/cw/worker_tools/effect_modules/rollout/`; copy them to `build/blockers/` of a worktree, `fsc.py` finds the repo root from its own location): `base_scan.py` (score every body that calls `fn_800A2768`
in one module), `proj_try.py` (the `FxProjSlot` transform with scoring), `dh.py` (declaration-order hill climb of the leading block, scored by `fsc`), `vr.py` (text-variant runner, `--apply=NAME`), `pb.py` (all permutations
of N consecutive statements), `hdrswap.py`, `movedecl.py`, `fanfix.py`, `copiesfirst.py`, `kinside.py` (the lever scripts above; each scores before and after and keeps only an improvement with `--keep`), `carry2.py` /
`declcopy.py` (carry an edit of a base body to its `_r*`/`_n*` copies as a patch; check each copy's score), `exactcnt.py`, `fuzzcmp.py`. `fsc.py MOD FN -d` compiles one module (0.35 s) and diffs one function; the masked
"pool displacement" words of a module that is not complete show up as 1-3 raw words and are not real differences.

## Findings of the ninth C run (2026-10-13)

The run completed **b069 and b070**: 115 of 233 modules are complete in C (was 113); 2,841 instances have C or match, of 3,997 (838 match, 2,003 have C, 1,156 have none; was 2,835). Fuzzy: six
instances rose from 0 (b070 `_unresolved` 86.5, `fx_rcoils_step` 98.5 in b070 and b160, b069 `_unresolved` 91.0, `fx_tubes_step` 95.9 in b069 and b053), nothing dropped
(`run8/fuzzcmp.py`); the `equiv_check` WARN total is unchanged (141 = 5 main.dol + 136 module), no new WARN. `scan_r3.py` finds nothing in b069, b070, b160 (77 and 40 pairs).
`scan_frames.py` lists only the known `fx_discs_step`/`fx_bolts_step` frames and one new frame difference, `fx_tubes_step` (ours 0x2E0, target 0x3E0: the original keeps the saved cross sections in
larger Vec arrays; the callees only get pointers to `v[]`, `mm` and `rm`, whose sizes are right, so nothing can write past a scratch area).

* **`fx_rcoils_step` (b070 `fn_197_3730`, b160 `fn_229_638C`)**: a copy of `fx_coils_step` with the radius growing instead of the height, 339 words like the target, 3 words of bag
  difference. Differences against `fx_coils_step`: `c->y += c->vy` each tick, `age >= flat` selects `rad = (radius / (life_max - flat)) * life` (otherwise `radius`), no texture scroll, the
  UV templates are `{0,0.5},{0,0.5},{0,0},{0,0}` (**the v values of the templates are part of the pool: read them from `m2c` before copying a sibling**), the sort depth is
  `4.0f * ((d[3] + (d[2] + (d[0] + d[1]))) * 0.25f)` of a four-float depth array. `declhc.py` took the declaration order from 118 to 102 differing words (it needs the right line range).
* **`fx_tubes_step` (b069 `fn_196_568C`, b053 `fn_180_3E5C`)**: the 0x9CC draw is a ribbon loop: for each chord of a circle (4 * nseg chords), two cross sections of two quads each, rotated onto
  the chord (`fx_atan2(len, d.y)`, `fx_atan2(d.x, d.z)`), each joined to the previous chord's and the last to the first. The instruction multiset is within 4 words of 627 (an inline
  `fx_sqrtf` that merges with one `b`, one `fmr`, one `lfs`); `-t->half` computed once per cross section in a temp (a second `fneg` otherwise).
* **`_unresolved` of b070 and b069** follow the b097/b138 skeleton (spawn frame, `memset`, noise table, textures, `fn_800ACEB0` stage calls, `FxBurst`, the inline light, the steps); see the two
  sources for the layouts. Two quirks of the originals, kept: b070 finds free sprite slots over 90 entries while the pool has 60, and b069 finds free tube slots over 4 of 6; b070 sets
  `v.y = 0.0f` right after reading the target position (a store of a pool zero that the m2c draft showed as `sp34 = 0.0`); b070's ring puts `pos.y = 0.5f` after copying `v`.
* **Open: the `HSD_LightPointDesc` `{0, 0, 2}` of `_unresolved` sits elsewhere in `.rodata`.** In both new modules the target keeps it in the middle of the shared bodies' pools (b070 between
  `fx_discs_step` and `fx_beams_step`, b069 between `fx_strips_step` and `fx_tails_step`) while ours is in front of the colours at the end; the other 3 words and the whole rest of `.rodata`
  are identical (`run9/rodiff.py`). It is the reason `.rodata` of these modules does not match; b097 and b138 do not show it (their pool matches), so the position depends on something in the
  neighbours (the pool order of an earlier body that was compiled with the descriptor pooled). A lead for whoever makes these modules exact.
* `_unresolved` of b070: ours 4 words larger than the target (two extra int-to-float constant loads: the target keeps the `0x4330...` magic in a register through the sprite loops).

### Tools of this run (`build/cw/worker_tools/effect_modules/run9/`, copies in the main checkout)

`vals.py MODULE DRAFT.c` (replaces `lbl_N_section4_0.unkXXX` of an m2c draft by `/*offset:float|hexword*/` from the module's `.rodata`: colours show as hex words, so
`80808060` is `{0x80,0x80,0x80,0x60}`), `rodiff.py MODULE` (aligned diff of the `.rodata` words, target against compiled), `run9_poolowner.py MODULE` (which function reads which pool offsets: shows
where a static lands in the target's pool).

### Left for the next run

* **b053**: only its `_unresolved` (0x106C, the m2c draft is 659 lines: phases at frames 0x28/0x3C spawn tails2 (`fx_tails2_step`), coils (`fx_coils_step`), debris and discs, plus the camera shake and burst) is missing now that `fx_tubes_step` exists.
* b160 needs `fn_229_4678` (0x990), `fn_229_5A40` (0x94C) and its `_unresolved` (0x11FC).
* z098: `_unresolved` 0x11D8 contains a jump table (m2c cannot decompile it: the table has to be passed in) plus `fn_166_1208` (0x604, shared by b161, b177, z168).
* z276/z278: seven bodies (`run9` drafts show that the funnel-like 0x294/0x28C bodies are 64-orb draws with `fn_800A99F4` sine calls and `fabs`); z097/z149: four draws, an init and a 0x350 `_unresolved`.

## Findings of the tenth C run (2026-10-14)

The run completed **b053, z098, b160 and b118**: 119 of 233 modules are complete in C (was 115); 2,857 instances have C or match, of 3,997 (838 match, 2,019 C, 1,140 none; was 2,841).
Fuzzy against the start build (`run8/fuzzcmp.py`, the start rebuilt from `a009b07c` in a scratch directory, see "Tools"): 91 instances rose (the four new `_unresolved`, `fx_kites_step`
in z098/z168 and the swirl2 bodies among them), **5 dropped by 0.002-0.023 percent, all in b118** (the shared swirl bodies `fx_swirl_update`, `fx_swirl_cyl_place`/`_draw`,
`fx_swirl_b_draw`, `fx_swirl_c_draw`): the two literals that `fx_swirl2_init` adds (5.0 and 128.0) shift the pool displacements those bodies read, see "Swirl family pool". `equiv_check` WARN
total 141 -> 138, no new row (the three that left are b160 `fx_motes_step` and z098 `fx_debris_step`/`fx_tails_step`). `scan_r3.py` finds nothing in the new bodies (b053 39 pairs,
z098 47, b160 40, b118 11); `scan_frames.py` lists only known frames (see "Frames").

### The light template: a `static inline` helper at the original's source position (the lead of run 9, solved)

The `{0, 0, 2}` `HSD_LightPointDesc` of `_unresolved` sits in the middle of the target's `.rodata` because the original had the light update as a **`static inline` helper defined between two
library bodies** and inlined into `_unresolved` (so it is not emitted); the template is created where the helper is *parsed*. `src/effect/lib/common/light_step.inc` is that helper
(`fx_light_step(FxLight*)`); a module includes it right before the first body whose pool entries come after the template. How to find the place: read the template's offset `T` from the
target `.rodata` (the three words `0, 0, 2` that `_unresolved` loads), compute for every body in address order (`_unresolved` excluded) the pool offsets it is the first to use
(`run9_poolowner.py`), and include the helper before the first body whose largest new offset is above `T` (`run10/lightfix.py` does this and checks the result). Examples: z098 is
`.rodata`-identical with the helper right after `pool_head_a.inc` (`T` = 0x178, the end of the head), b160 with it between `fx_discs_step` and `fx_motes_step` (`T` = 0x2AC).
The helper declares `desc2` before `desc` (the frame layout of the inline form). `light_step_c.inc` (`fx_light_step_c(FxLight*, GXColor*)`) takes the colour from a caller local instead,
for the modules where the original's `col` sits above the volatile slot of an earlier inlined `fx_sqrtf` (b059, b108, b109, b112, b144, b176; a helper-owned `col` swaps the two slots and
costs 0.01-0.03 percent of fuzzy). **Sweep result (`run10/lightfix.py`, `lightfix2.py`, `rocmp.py`): 26 modules' `.rodata` got closer to the target and 13 more became identical
(36 -> 49 modules with an identical `.rodata`), none got worse**: b014, b047, b051, b053, b059, b062, b067, b069, b070, b077, b080, b081, b095, b104, b108, b109, b111, b112, b144, b160, b166,
b176, z098 (b161, b177 and z168 improved through `fx_kites_step`). Modules where the template is at the very end of the pool (b049, b074, b076, b086, b167-b169) keep their inline light: their
mismatch is something else.

### New bodies

* `lib/debris/fx_kites_step.inc` (z098 `fn_166_1208`, also in b161, b177, z168; `FxKite`, 0x30 bytes): a turning kite (corners at a, a+90, a+180, a+270 degrees on radii 2*size_a, 2*size_b,
  size_a, size_b) drawn as four triangles from the middle of two projected corners to each edge. 0x61C against the target's 0x604: the stack hole between `c` and `depth` is an aggregate
  (`Vec mid`) that the compiler optimises away but keeps the slot of; declaring `mid` and assigning it fixes the frame and costs six words (the version with direct stores has the target's
  size and a worse frame, 41 points). `fx_kites_step` 97.8 percent in z098.
* `lib/bolt/fx_cbolts_step.inc` (b160 `fn_229_4678`, `FxCBolt`, 0x20 bytes) and `fx_vbolts_step.inc` (`fn_229_5A40`, `FxVBolt`, 0x2C): clones of `fx_bolts_step` with the same drawing (a ribbon
  of projected sections), another front end (two attachment points of a model / a vertical burst with `count` bolts per frame) and a **square** section (`c[] = (-w,-w),(w,-w),(w,w),(-w,w)`, middle
  `qc.pos[0] + 0.5 * (qc.pos[1] - qc.pos[0])` in x and `qc.pos[2].y + 0.5 * (qc.pos[1].y - qc.pos[2].y)` in y). Like `fx_bolts_step` they are about 0x28 bytes short of the target and their
  frame 0x20 smaller (the original hoists the stack addresses into callee-saved registers: `r27 = &qc`, `r30 = &p0`, ...; not reproduced).
* `lib/swirl/fx_swirl2_{init,update,place,draw}.inc` (b118; `place` and `draw` also in b117; `FxSwirl2Work`/`FxSwirl2Scratch` in `fxswirl.h`): the second state of b118, 64 glowing squares that fall
  along a sine curve from the source point. In `init`, `s32 i; w->prog[i] = (i * -16384) / 64;` gives the target's running negative induction variable (the `-(i << 14) / 64` and `u32`
  forms leave a `neg` and flip the sign of the constant, which `equiv_check` reports as a WARN); the loop keeps its entry guard (a `do/while` or `!=` form breaks the unrolling). `draw` keeps the
  dead `GfxPrim` of the swirl draws (`dead.tag = 0x28`, `vtx_prog = 0x9B`) and a `Vec tmp` copied into `vp` (`fn_800A2768` writes `tmp`); a local `sz = s->scale[i]` is needed (the target
  loads it once into f28).
* `_unresolved` of b053, z098, b160 and b118 follow the b069/b097/b114 skeletons. b118 is b114 plus a second state (`sv2 = (FxSwirl2Work*)(sv + 1)`: the original adds `sizeof(FxSwirlWork)` = 0x2D0
  to the swirl pointer, `&w->sw2` would put 0x5DC in the code and `equiv_check` flags the constant). z098 has a jump table: `run10/m2c_jt.py` appends the module's `jumptable_*` data to the
  function for m2c (the switch is `switch (u)` over a `u32` loop counter 0..7: cases 1/3/5/7, 2/6, 4 and 0). Fuzzy of the `_unresolved`: b053 93.1, z098 93.4, b160 93.3, b118 98.9 percent.
* Original quirks kept: b053 finds free tails over 16 entries (the pool has 10: the search runs into the coil pool); b160 searches free discs over 4 entries (the pool has 3, the fourth is the first
  ring) and writes `w->discs[0]` and the three cylinders by index without a search; z098 spawns its big kite without testing the slot (`w->kites[slot]` with `slot` = -1 would write before the
  array; it cannot happen, nine kites are spawned once at frame 0x30 and live 0x1A frames).

### Codegen lessons

* A local aggregate that is written and then fully forwarded (`mid.x = ...; qa.v[0].pos = mid;`) keeps its stack slot after optimisation; a declared-but-unused one does not. This is where
  some "stack holes" come from.
* Register numbering of the long-lived locals (loop counters, slot, the delay byte) followed the order the webs are created and could not be moved by declaration order (`declhc.py`), by sharing
  or splitting loop counters, or by `s8`/`u8`/`s32` types in b053, z098 and b160.
* `FxTwist` and `FxRing` have `pad2` where the other pool entries have `life_max`.
* A `s8` temp for a delay byte gives an `extsb` that the target does not have (b160 `_unresolved`); `u8`/`s32` removes it but moves registers.

### Frames and the swirl family pool

* `scan_frames.py`: z098 `_unresolved` frame 0xE0 against 0xF0 (the target has two more int-to-float slots), `fx_kites_step` equal, b160's three bolt bodies 0x20 smaller (see above), b118
  `fx_swirl_update` equal. The `FxSpline` scratch of the bolts is 0x260 in ours and 0x268 in the target (`EXTENT` lines; nothing can write past it).
* **Swirl family pool (b114, b117, b118):** the target pool holds the literals 3.0, 0.3 and 1.5 (b118 offsets 0xB0, 0xD8, 0xDC) at the *end* (they are read by the swirl `init`), a 0x1C-byte block
  `00FF00FF 0 0 0 0 0.1 0` before `_unresolved`'s 65536.0, and an unowned 6.0 at 0x5C. Ours creates 3.0/0.3/1.5 inside the init's own run and has neither the 6.0 nor the block, so `.rodata` is 0x24 bytes
  short and every later literal is displaced; `fx_swirl2_init` adds 5.0 and 128.0 and displaces two more words, which is the origin of the five tiny drops in b118. The block and the late
  constants look like a function-scope static or a stripped body between `init` and `_unresolved` in the original (same shape in b114: `rodiff.py b114`). Worth an hour before the swirl modules go to
  polishing. **Solved 2026-10-14**, see "Swirl family pool and polishing".

### Tools of this run (`build/cw/worker_tools/effect_modules/run10/`, copies in the main checkout)

`lightfix.py [--apply] MODULE...` (moves the inline light into `fx_light_step` at the position the target pool shows, keeps it when `.rodata` gets closer), `lightfix2.py` (switches to the `_c` helper),
`rocmp.py` (`.rodata` differing words per module against a start build in `build/base0`), `objdiff2.py MODULE FUNC` (instruction diff of one function between `build/base0` and the current build),
`m2c_jt.py MODULE FUNC` (m2c draft with the module's jump tables), `vals2.py` (`vals.py` for the `lbl_N_rodata_0` naming of z098 and others), `variants.py` + `vdef_*.py` (text variants of a body against the
diff score, nothing is kept), `sc.py` (score of one function), `rank.py` (modules by missing bytes, shared classes divided out), `fx_noauto.py` (`fx.py` with the real `-inline noauto` flags; the old `fx.py`
compiles with `-inline auto`). **A baseline of the start commit without a second worktree:** `git archive -o build/base0.tar <commit>`, untar into `build/base0`, copy `orig/GYFEA4` and
`build/{compilers,binutils,tools}` in, `python configure.py && ninja -j3` there (about 6 minutes), then `cp build/base0/build/GYFEA4/report.json build/report_start.json` for `fuzzcmp.py`.

### Left for the next run

* `rank.py`, smallest first: **z162** (4 bodies: `fn_167_7E0` 0x3A4 is a camera-facing kite-like quad with an area test; `fn_167_1278` 0x65C x5 and `fn_167_18D4` 0x620 x4 are screen-space
  textured quads shared with b161, b180, z168, b177; plus `_unresolved` 0x7AC), z276/z278 (7 bodies each, all shared by the pair; the 64-orb placers `fn_47_F54`/`fn_47_1720` are variants of
  `fx_orbs_place_a` with `fabs` terms and three running angles), z097/z149 (six bodies plus two siblings), b100/b099 (the 0xFDC/0x554/0x464/0x428 x4 family).
* The swirl pool block (above), the six words of `fx_kites_step`, the bolt family's hoisted stack addresses.
* Modules whose `.rodata` differs by a few words only after this run: b104 (4), b014 (8), b059 (16): look at `rodiff.py`.

## Findings of the eleventh C run (2026-10-14)

The run completed **z162, z276, z278, z097, z149, b099 and b100**: 126 of 233 modules are complete in C (was 119); 2,915 of 3,997 instances have C or match (902 match, 2,013 C, 1,082 none).
Fuzzy against the start build (`run8/fuzzcmp.py`, the start rebuilt in the same worktree before the first edit, `build/report_start.json`): 78 instances rose, **0 dropped**; `equiv_check` WARN total
unchanged at 135 (no new row); `scan_r3.py` finds nothing in the new bodies; `scan_frames.py` lists only the known smaller frames of bodies written earlier (`fx_sphere64_place`, `fx_helix64b_draw_r3`,
`fx_streams80_draw`) and `fx_streams32_place` (0x10 short: the original saves one more hoisted float constant, not a smaller object). Almost every new body is within a handful of words of the target
after the pool displacements (`masked(regs+stack)` column of `fsc.py`).

### New bodies

* `lib/prim/fx_screenglow_step.inc` (z162 `fn_167_1278`, also b161, b180, z168, z180; `FxScreenGlow`, 0x20 bytes): a screen-space radial glow, four quads that meet in the projected screen position of `pos`,
  colour 1 at that corner and colour 2 elsewhere; `fx_blur_step` with its layer loop replaced by the glow. Exact apart from the pool displacements once the stack follows the size-class rule:
  the four `GfxUV` of each switch case are **separate locals** (`t0`..`t3`, each `= { 0.0f, 0.0f }`; the pool holds four 8-byte templates in a row, not one 32-byte array), the projected point is
  `FxProjSlot` read in place (`vp.x = vp.x * su`), `c2` is declared before `c1` and `depth` first of the three. (`FxBlur.pad2` is now `life_max`: the blur modules set it to the same value as `life`.)
* `lib/beam/fx_beams2_step.inc` (z162 `fn_167_18D4`, also b161, b180, z180): `fx_beams_step` for the same 0x44-byte `FxBeam` entries with its own fade (flag 0x04: texture mode 0 instead of 2 and only the
  base colours' alpha shrinks, else all four channels of the base colour; the tip keeps its colour) and priority rule (flag 0x80: priority 0). The chained alpha stores are written `v[0] = v[1] = ...`
  (rightmost first). 44 words differ from the target (the same `len`/`idx` register numbers as `fx_beams_step`).
* `lib/debris/fx_shards_step.inc` (z162 `fn_167_7E0`): 0x34-byte tumbling triangles (3-4-5 proportions, `FxTriC` in `fxlib.h`, one colour); only front-facing triangles are drawn, dimmed by `>> 2` in blend
  mode 2 and doubled otherwise. **Exact apart from the pool.** The doubling is written `(c & 0x7F) << 1`; `(c * 2) & 0xFE` schedules the first `rlwinm` one slot late.
* z162 `_unresolved`: a zoom blur at frame 0x28, from frame 0x62 a screen glow, 200 shards (ten signed `(rand() >> 4) % n * 200 - k) / 100` draws each), a beam and a camera shake; follows the b053 skeleton.
* `lib/orb64/` (z276/z278, the **double orb ring**: two rings of 64 orbs that fly out of the points between the targets): `fx_orbs64_init`, `fx_orbs64_update` (**exact** apart from one pool template name),
  `fx_orbs64_place_a/b` (exact apart from pool displacements; the `fabs` of the first ring stays in double until its use), `fx_orbs64_draw_a/b` (ring A has a dimmer trail quad behind every orb whose number is not a
  multiple of four), `orb64_unresolved.inc`; types `FxOrb64Ctl`, `FxOrb64Work`, `FxOrb64Scratch` in `fxorb64.h`. The scratch of the update is 0xBAC bytes (the fields end at 0xB9C; ten more bytes are in the original frame).
* `lib/path/` (z097/z149, the **path stream**: 128 motes along a path of up to three segments plus 24 sprites round every corner and ten trailing off each of those): `fx_path_init`/`_p1`, `fx_path_update`,
  `fx_path_place_bc`, `fx_path_draw_a`, `fx_path_draw_bc`, `path_unresolved.inc` (parameters `PTH_COLLECT`, `PTH_INIT`, `PTH_T_PATH`, `PTH_T_ORBEND`, `PTH_T_MOVE`); types in `fxpath.h`. `fx_motes128f_place_n1`
  (the existing ring A placer) now takes `FxPathWork`/`FxPathScratch` (same offsets, no code change). `fx_path_update` is within 7 masked words of the target after `seg = w->seg` is read first and the
  stage test is written `0xFFFE <= w->stage`.
* `lib/streams/` (b099/b100; b048/b082 share all but the init and `_unresolved`: the **stream burst**): `fx_streams_init`/`_p1`, `fx_streams_update` (the 14-part update of the beam; the shape of
  `fx_beam_step`, with `fx_beam_aim`/`fx_beam_mtx` for the whole beam and for its two end frames), `fx_streams80_place`, `fx_streams32_place`, `fx_streams32_draw`, `streams_unresolved.inc` (parameters `STR_INIT`,
  `STR_TEX`, `STR_T3`..`STR_TEND`); types in `fxstreams.h`. The existing bodies that the update calls are declared in `fxlib.h` through **struct tags** (`struct FxBand2cWork*`, ...), which works because
  each `.inc` defines `typedef struct Tag { ... } Tag;`; the calls cast `w` and `&sc` as `fx_beam_step` does.
* `fx_orbit64c_place_r2` had its stream progress at 0x38 (the real code reads 100 words from 0x3C, the laps from 0x1CC; `equiv_check` NOTE "56: 1/3, 60: 3/1"); fixed.

### Codegen and layout lessons

* **Pool order is not text order.** In the originals `_unresolved` and the init-style functions it calls (`fx_dual128_init_p1` in z097/z149, `fx_init_tex23` in z276/z278) have their literals **last** although they sit
  early in `.text` (z098 and z162 showed it for `_unresolved`). The `module_bodies.py --init` order (address order, the prolog/epilog/collect includes at the end) is wrong for the pool of such modules:
  move the include after the bodies whose literals the pool puts first (`build/blockers/movebefore.py`), and put `_unresolved` (and `fx_init_tex23` in z276, whose 80.0 is the very last word) at the end of the file.
  Check with `run9/rodiff.py`: the whole `.rodata` of z097, z149, z276, z278, b099 and b100 is then identical to the target except for the block below.
* **The `.rodata` tail block (a fakematch class not yet done).** All 157 modules that start with `pool_prefix.inc` have, just before the literals of `_unresolved`, the same 7 words
  `00FF00FF 00000000 00000000 00000000 00000000 3DCCCCCD 00000000` (a `GXColor` {0, 255, 0, 255}, zeros and 0.1), preceded by a module-specific stretch (b034: `10.0 -320.0 240.0 0.03125`; z276/z278:
  `2.0 -100.0 320.0 240.0 16384.0`). That is a dead (stripped) static function per module that loads those literals. No completed module has it (`run9/rodiff.py` on b034, b133, ...), so every
  `_unresolved` and every later pool entry of those modules is displaced by 0x1C bytes plus the module-specific part. `build/blockers/findblock.py HEXWORDS...` lists the modules that contain a word sequence.
* **MWCC splits a frame larger than 32 KB into two `stwu`** (`stwu r1,-0x280(r1)` ... `lwz r0,0(r1); stwu r0,-0x7F10(r1)`): the big scratch struct is in the second chunk, small locals in the first. The
  scratch of `fx_streams_update` is 0x7F0C bytes (`FxStreamsScratch`).
* **Pointer variable versus `&sc`.** In `fx_streams_update` the original keeps the scratch address in a register for the field accesses of the second half (`sp = &sc;` set after the declarations, `sp->src`, `sp->dst`)
  and re-materialises `addis/addi` for every call argument and in the first statements (`&sc`, `sc.src`); the pointer everywhere gave 1001 words, the mix gives the target's 1015. In `fx_orbs64_update` the
  pointer is used for the calls too (`FxOrb64Scratch* sp = &sc;`), which also fixes the saved-register count.
* **A block-scope `HSD_LightPointDesc desc = {...}`** sits *above* function-scope Vecs in the original: use `static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };` at function scope, `HSD_LightPointDesc desc;`
  declared among the Vec locals and `desc = desc_tpl;` in the block.
* **Statement order of a lock-step loop:** a loop that advances three angle seeds (`a += ..; b += ..; c += ..;`) gets the original's instruction order in the two orb64 placers only with the statements written
  `c, a, b` (`pb.py`, 3 statements = 6 compiles).
* **`u32` loop counters drop the entry guard** of unrolled init loops; the 100-count loop then ends with `cmplwi` where the target has `cmpwi` (9 masked words left in `fx_streams_init`). A signed counter keeps an
  entry guard; a do/while does not unroll at all. A function-scope `s32 zero = 0;` that the original uses for one `if (zero == 0)` costs a callee-saved register: declare it in a block.
* `(rand() >> 4) % 4 * 200 - 400` is a signed modulo of a power of two (the `slwi/srwi/rotlwi` pattern); `% 3`, `% 30` and `% 80` use `mulhw`; both come out of the plain C.
* A `fabs` of a product that is used later as a double: declare the variable `f64` (`h`, `cs` in the orb64 placers); `(f32)__fabs(...)` rounds at once.

### Original quirks seen

* z097/z149 `_unresolved` builds the direction vector from `ctl->p2 - ctl->src` although nothing in the function (nor `fx_collect_targets_r1/2`) sets `p2`.
* `fx_path_draw_a` sets up a second quad prim for `tex2` (texture, blend, flags) and never draws it. `fx_streams32_place` (b099/b100) calls the sine function twice and discards both results.
* z276/z278's `fx_orbs64_update` rewrites the first branch of its `if (stage < 2)` origin choice right after (dead assignment).

### Tools of this run (`build/cw/worker_tools/effect_modules/run11/`, copies in the main checkout)

`reg.py MODULE OLD NEW FILE [...]` (appends to `effect_names.txt`, `--apply-names`, `--sync`, `configure.py`, `ninja`), `addu.py MODULE FILE` / `addpath.py` / `addstr.py` (put an `_unresolved` and its `#define`
parameters into a module), `movebefore.py MODULE 'moved include' 'anchor include'` (pool-order experiments), `textorder.py MODULE` (function order in the target and in ours), `findblock.py HEXWORDS...` (which
modules carry a pool sequence), `showrange.py MODULE FUNC A B` (words A..B of ours and the target side by side). `fsc.py`, `dh.py`, `pb.py` are from `rollout/`; copy them to `build/blockers/` of the worktree (they find the repo
root from there). A worktree needs `build/{compilers,binutils,tools}`, `orig/GYFEA4` and `build/cw/sdk_tools` copied in (about 0.8 GB); the first full `ninja` takes under a minute. The Bash tool's guard refuses some
heredoc forms (`python - <<EOF` with quotes and braces): write helper scripts and long text with the Write tool.

### Left for the next run

* b048 (`fn_94_5800` x8, shared by b035, b096, b130, b149, b151, b157 and b048; `fn_94_694`; `fn_94_EF4`; `_unresolved`) and b082 (the streams are in; `fn_98_5ED4`, `fn_98_5650`, `fn_98_12FC`, `fn_98_5C3C` x2 each,
  `fn_98_CBC`, `_unresolved`): `fn_94_5800` is a screen-space draw that takes the model's screen copy (`fn_80097990`, `fn_8009784C`, `fx_quad_texture`, `fx_quad_screen_uv`), a sibling of `fx_blur_step` with a 3D point.
* The `.rodata` tail block above (one stand-in per module family would fix the pool of 157 modules at once).
* Polishing: `fx_orbs64_draw_a/b` (the colour-load order puzzle of `fx_orbs_draw_a`), `fx_path_place_bc`, `fx_path_draw_bc` (32-42 masked words), `fx_streams32_place` (the original hoists 2816, 768, 1.2, 16384, 4.0 and
  one more constant into f26-f31), `fx_streams32_draw` (54), `fx_streams80_place` (82), `fx_streams_update` (22: the local order of the two `fx_beam_mtx` expansions).
## Swirl family pool and polishing (2026-10-14, Opus lane)

### Cause of the swirl `.rodata` difference (solved)

Two independent things, both shown with toy compiles (`build/wt/toys/`, copied to `build/cw/worker_tools/effect_modules/swirl/`):

* **Float literals are pooled when a function is compiled; templates when a declaration is parsed.** Literals in dead branches or in
  an uncalled `static inline` helper create nothing, but the initialiser template of a local aggregate is created at parse time even when
  the local is unused and gets no code. The 0x1C-byte block `00FF00FF 0 0 0 0 0.1 0` is three such templates: `GXColor {0, 0xFF, 0, 0xFF}`,
  `Vec {0, 0, 0}`, `Vec {0, 0.1, 0}`, unused locals at the top of `_unresolved` (created at parse, so before `_unresolved`'s own 65536.0).
  It is in **all 157 pool-prefix modules and in none of the 75 `pool_head_a` modules**, with any epilog (`blkcorr.py`), so it belongs to the
  family's `_unresolved` skeleton, not to a library body. Whether the three locals sat in `_unresolved` or in `_prolog`/`_epilog` (also
  parsed just before) cannot be told; `_unresolved` is used here. They are written as plain unused locals with a comment
  (`GXColor col`, `Vec pos`, `Vec up`).
* **The module's own start state is compiled after `_unresolved`.** In every swirl module (b037, b114, b116, b117, b118, b140, b142) the
  literals that only the init uses (3.0, 1.5; 0.3, 1.5 for `_p2`/`_p3`) end the pool, after `_unresolved`'s, and the run right after the
  common prefix is the **same in all of them** (30, 2.5, 10, 6, 15, 4, 2, 5, 24, 16, 48, 32, 20, 8; b117: 30, 2.5, 10, 8, 6, ...) whichever
  init variant the module has, with values no init of that module uses (6, 5, 8). So the original module defined its tuned start state at
  the bottom (after the entry points), and the early run is a library default start state that nothing calls (stripped):
  `lib/swirl/fx_swirl_init_dead.inc` is that stand-in (fakematch class, `docs/hard-functions.md`), included at the init's old place; the
  module's own init include moves to the end of the module source (prototypes in `fxlib.h`). `fx_swirl2_init` stays before `_unresolved`
  (its 3.0/128.0 come before the block), right before `fx_swirl2_update`. With `-inline noauto` a big `inline` function not inlined is also
  emitted after its first user (toy `t3.c`), which would give the same pool; a plain function defined after `_unresolved` is the simpler
  reading. In `.text` the original puts that init right after `_unresolved` (`fn_120_46C`, `fx_dual128_init_p12`, b115 `fn_118_5E8` ...):
  a body at `_unresolved`'s end address is the sign of this pattern in other modules too.

**Result:** b037, b114, b116, b118, b140, b142 `.rodata` identical (b117 needs its eight missing bodies first). Sweep of the block
(`blksweep.py`: the three locals added to every `_unresolved` template of the family, kept only where no user module got worse): ten
templates (`beam_`, `fn_`, `gm_`, `gr_`, `rib_`, `chain_`, `rite_`, `wr_`, `wr_..._p`, `wr_..._q unresolved.inc`, 47 modules), `.rodata`
differing words of those modules 1,233 -> 920; b018 got worse and was left out. All modules: 49 -> 58 with an identical `.rodata` (new:
b008, b037, b114, b116, b118, b134, b135, b140, b142), differing words 6,451 -> 6,026; `data_check --modules`: ORIG-ONLY 610 -> 571, six
modules now only REORDER (b000, b003, b006, b013, b172 + one: all contents present, the late init literals not yet at the end).
The late-init move was tried as a sweep (`latesweep.py`) but the init bodies' work-area typedefs live in their `.inc`, so a prototype
before `_unresolved` needs the types moved to a header first; and most modules also need a default-init stand-in for the early run
(b001's 0.7/24/0.8 run is unowned). Left for a later run.

### Swirl bodies: what made them exact

35 instances became exact (1,008 -> 1,043 exact effect functions; fuzzy 91 rose, 0 dropped): `fx_swirl_update` x6, `fx_swirl_cyl_draw` x6,
`fx_swirl_b_draw` x6, `fx_swirl_a_draw` x6, `fx_swirl_init`/`_p1`/`_p2`/`_p3` (all six), `fx_swirl2_init`, `fx_swirl2_update`,
`fx_swirl2_place` x2 (b117 too), `fx_swirl2_draw` (b118; b117's is one pool word off). The b117 `_r1` copies follow (resynced from the main
bodies with `resib.py`) and are a pool displacement or two off until b117's `.rodata` is right. The `constant 14` WARNs of the swirl draws
are gone (`equiv_check` total 135 -> 113 in this branch).

* `fx_swirl_update`: the aim and the matrix are the `fxlib.h` helpers `fx_beam_aim(ctl, &beam_a, &beam_b)` / `fx_beam_mtx(ctl)` (their locals sort
  below the function's in the 16 and 64 classes, which is where the target has `d`, `rot` and the matrices); the function's own locals are
  `Vec d; HSD_LightPointDesc desc; Vec b; Vec a;` in that order (the fade block's `Vec` is the highest 16-class slot); the scratch fields are
  written through `FxSwirlScratch* s = &sc` (the target keeps `&sc` in r30 and adds 0xC/0x18), while the place/draw calls pass `&sc`; the
  two `>=` tests against 0xFFFF and 0x10000 are written constant first (`0xFFFF <= w->stage`: `cmpw rK, rX; bgt`); `t` (the clamped fade)
  is reused as the finished-ring counter; colour stores in r, g, b, a order. **`fx_beam_mtx` now declares `m2` before `m1`** (matrix order
  of the target in the swirl, rib and beam steps: `fx_rib_step` 101 -> 95, `fx_beam_step` 151 -> 139 words).
* Draws (`cyl`, `b`, `c`, `a`, `swirl2`): `FxProjSlot vp` + `Vec tmp = vp.pos` (as in the grid family), `f32 depth[2]` in the cylinder draw
  (the 8 class: `pts` starts at sp+0x10), **the colour bytes read into four `u8` locals first** (`cr = w->colB[0]; ...; q.color.r = cr;`:
  the target loads all four bytes before the stores; an inline setter with four `u8` parameters gives the same loads in another order) --
  this is also the open "four colour byte loads/stores" of `fx_sprites64_draw`; the ring index sum as two induction variables
  (`for (j = 0, jj = 7; ...; j++, jj++)`, `for (k = 0, kk = 7; ...; k++, kk++)`, `(jj + kk) % 3`; `7 + j + 7 + k` folds to `j + k + 14`);
  `s16 r`; `(f32)r / 128.0f`; statement order `r`, `u_pos`, `u0`, `u1`, uv.v stores, uv.u stores. `fx_swirl_cyl_draw`: `cell_u`/`cell_v` copied to
  `s16` locals after the texture scroll, `s16 a, c` (the target sign-extends them) with `s32 b, d`, the colours of `qa` *and* `qb` stored in
  each of the three branches (no `aa` selector), `tsu`/`tsv` `s16`. `fx_swirl2_draw`: the row `v_bot = v_top + cell_v` with `v_top` a variable (a
  literal `0.0f + kv` is folded away), the angle `a = i * 0x9580` from the index.
* Inits: the 48-entry loop has its own `u32` counter (`v`), not the one of the 32- and 16-entry loops (a reused counter coalesces with the
  zero of the stores before it). `fx_swirl2_init`: `u32` counter and `((s32)(sq * -0x4000)) / 64` (no entry guard, as the swirl inits; with the
  `.rodata` right this is exact, unlike in run 10).
* `fx_swirl2_place`: angle `i * 0x3268` (no accumulator), `progress = 0x4000; w->prog[i] -= 0x4000;` (the target keeps the old `progress` in a copy).
  `fx_swirl2_update`: no `t`, `w->prog[i] -= 0x4000`; `cnt`/`fin` set after `fn_800A1998()`.
* Places, closer: `fx_swirl_cyl_place` 76 -> 1 word (`span * (f32)j / 32.0f`, `ring_y` before the angle, declaration order; left: the operand
  order of `ang = (j * 0x18000) / 32 + off`), `fx_swirl_a_place` 54 -> 3 (`f64 wobble` for both `__fabs` terms, `radius = fn(progress); radius = radius * (...)`,
  angle `a = j * 0x7538 + k * 0x6983`; left: the order of two induction updates), `fx_swirl_b_place` 66 -> 6 and `fx_swirl_c_place` 39 -> 6
  (same `f64` and split-multiply forms, one `y` expression; left: two GPR roles, `j`/`a2` and `k`/hoisted conversion).
* `fx_swirl_c_draw` 184 -> 22: the sum `jj + kk` lands in r7 in the target, r0 in ours (no declaration order, expression form or
  statement order moved it; a 35-minute permuter run found nothing better than 245 -> 235 weighted).
* `_unresolved`: the start path (`cmd >= 0`) uses its own temporaries (`cmd` reused for the first getter result, a new `s1`), so they do not
  share one colouring node with the frame path's `t0`/`t1` (b114 22 -> 3, b118 16 -> 5, b140 22 -> 3, b037 6 -> 3, b116 41 -> 17, b142 40 ->
  15); left: `s1` still goes through r0. b116/b142 keep `&b`, `&c` in callee-saved registers in the target (hoisted stack addresses; not
  reproduced). b118: `w->ctl.src.y += 4.0f`.

Lessons that carry over: an angle or phase that advances by a constant per iteration was usually written as an index product in the
original (`i * K`, also two-index sums), and comparisons against a register constant keep the source order. Check a function's text
neighbour of `_unresolved` before trusting the pool order.

### Tools (`build/cw/worker_tools/effect_modules/swirl/`)

`var.py MODULE FUNC FILE VDEF.py [--apply NAME] [-v NAME]` (text variants scored unmasked; a variant can build on another with `("@", name)`),
`declhill.py MODULE FUNC FILE FIRST LAST` (declaration hill climb), `try.py`, `tryall.py FUNC[,FUNC] MODULE...` (pool symbol names ignored, so
0 means exact), `fd.py MODULE FUNC [-a]` (side by side), `stk.py` (stack offsets of target and ours), `pool.py MODULE` (target pool with the
functions that read each word), `tt.py` (two target functions against each other: b117's `fn_120_3914` is `fx_swirl2_update`, `fn_120_A80`
is 7 words from `fx_swirl2_init`), `resib.py MAIN.inc SIB.inc [REPS]` (resync a retargeted sibling's body), `roall.py [--block]`,
`findblk.py WORD...`, `blkcorr.py`, `blksweep.py`, `latesweep.py`, `exactgain.py`, `toy.py FILE.c [-inline MODE]` (toy compile showing pool
and `.text` order).

### Left

* b117: eight bodies without C (`_unresolved`, `fn_120_46C` init, `fn_120_A80`, `fn_120_1234` update at other offsets, `fn_120_1D58`,
  `fn_120_2770`, `fn_120_3534` ~ `fx_swirl_a_draw`, `fn_120_3914` = `fx_swirl2_update`); needs symbol renames in `config/GYFEA4/b117/symbols.txt`.
  Then the same stand-in/late-init layout (its early run differs: 30, 2.5, 10, 8, 6, ...; late 3.5, 0.8).
* The late-init layout for the other pool-prefix modules (move the work-area typedefs of the init bodies into headers first).
* The small register leftovers above (`c_draw`, `b_place`, `c_place`, `a_place`, `cyl_place`, `_unresolved`).

## First linked modules after z310 (2026-10-14, Opus lane)

**Linked (Matching in `configure.py`, REL byte-identical, `.rodata` clean): b059, b080, b081, b138, b167, b168, b169** (with z310: 8 of
233). Exact effect functions 3,383 -> 3,586 against main after the run-11 merge (fuzzy: 0 dropped). Shared bodies made exact in every
module that has them: `fx_discs_step` (72 modules), `fx_beams_step` (60), `fx_debris_step` (50), `fx_tails_step` (25), `fx_tails2_step`
(16), `fx_prisms_step`, `fx_blur_step`, `fx_cones_step`, `fx_halos_step` (b049/z175: pool displacements only), `fx_kites_step` (z168: pool
displacements only); `_unresolved` exact in b059, b080, b081, b138, b143, b167-b169 and the swirl family b037, b114, b118, b140.

### Entry points in .init

All 233 retail RELs have `_prolog` at 0, `_epilog` at 4 and `_unresolved` next, while the literal pool has the library's literals first
and `_unresolved`'s last. Compiling the entry points into `.init` gives both: a flipped module has `#pragma section code_type ".init"`
(under `__MWERKS__`) before the prolog include, and its `config.yml` entry gets `ldscript_template: config/GYFEA4/module_init.lcf`
(`.text` = `*(.init) *(.text)`). The REL is then byte-identical. **Only in flipped modules:** in an unlinked module the pragma hides the
entry points from objdiff (fuzzy 0; b143 was reverted for that), and a global pragma dropped 583 functions.

### Writable colour statics

A `const` static's load is moved above the field stores before it; the retail spawn blocks load each colour right after the store
before it, so the colour statics are writable (`static GXColor c = {...}`) yet in `.rodata`: flipped modules (and b143) carry
`#pragma section data_type ".rodata" ".rodata"` after the `fxlib.h` include. Not global: `equiv_check` then sees the pool as a writable
section and flags every non-exact function of the module (one such WARN is left: b143 `fx_loops_step`, code identical up to registers;
it goes away when that body matches). Without the pragma the statics land in `.data` (b143 `_unresolved` 98.99%, `.data` WARN).

### One-short corner arrays

`fx_loops_step` and `fx_twists_step` declare `Vec c[3]` and write `c[3]`; the fourth corner lands on a dead `Mtx` next to it (the frame
only fits that way). Kept under `#ifndef TARGET_PC` with a real `Vec c[4]` on PC.

### Levers that made the bodies exact

* Chained assignments (rightmost stored first): corners (`c[1].x = c[2].x = h; c[0].x = c[3].x = -h; ...`, often x, z, y order), colours
  and alphas (`v1 = v2 = colour_b`), life fields (`life = life_max = 0x22`).
* A named local declared at the right place: `segs = n * 4 + 1` after `n` (discs), `sc = beam->scale` after the other floats (beams,
  tails), a quotient temp `f` in kites (`f = size_a / (f32)(life_max - flat); sa = f * (f32)life;`, floats declared `sb, sa, ang, f`).
* `f32 depth[4]` for the one-float out-parameter; `tag` before `count_m1` in every prim header; kites stores the triangle middle straight
  into `qa.v[0].pos` x, y, z (no `Vec mid`).
* uv cells through the inline atlas helpers `fx_cell_uv78`/`fx_cell_uv1c` in `atlas_tbl.inc` (the pool-head zero blocks are their
  templates); per-vertex function-scope `static const GfxUV a0..a3` instead of tables.
* A stripped library body included but not called restores a pool: `fx_tails_step` after `fx_beams_step` in b059/b167-b169,
  `fx_rings_step` after `pool_head_a` in b167-b169.
* `_unresolved`: the work area as `u8* np` (memset gets the parameter, `np` is reused as the noise cursor, `w = (BxxxWork*)np`), `Vec pt[2]`
  for the two target positions (the element address is hoisted), delays as loop expressions (`k * 2`, `j * 4`, `j`) instead of counters,
  `(rand() >> 4) & 0xFF` seeds, loop-variable role searches, `if (...) return 1; return 0;`.
* All 24 `fx_find_free_*` helpers in `fxlib.h` are `for (; i < n; p++, i++)`.
* Swirl family start (the "Inline helpers" case): `fx_set_target_joints(va, vb)` in `fxlib.h` keeps both getter results in fresh
  registers, the second in the dead work pointer's register; no form of locals in `_unresolved` itself gives that (b116/b142 call
  `fn_800ACEB0` several times on the first target and keep their own locals).

### Left per module

* b143: `fx_loops_step` only (29 register words, `docs/hard-functions.md`).
* b131: `fx_twists_step` (24 register words) and `_unresolved` (523 of 822 words; the target spills `pp = w->path` to the stack and walks
  `p = &pp[1]` with a pointer, and computes `mag / n` and `180 / n` right after `PSVECMag`; the `hx` record and the stack layout differ:
  `d` at sp+0x38 in the target).
* z098: `fx_twists_step` and `_unresolved` (about 800 words, not started).
* b166: `fx_loops_step`, `fx_rings_step` (175), `fx_coils_step` (245), `_unresolved` (749).
* Swirl b037/b114/b118/b140: `_unresolved` exact; left the shared places/draw: `fx_swirl_cyl_place` 1 word (operand order of
  `(j * 0x18000) / 32 + off`; `off + ...` and a split statement do not move it), `fx_swirl_b_place` 6 and `fx_swirl_c_place` 6 (two GPR
  roles), `fx_swirl_a_place` 3 (induction update order), `fx_swirl_c_draw` 22. These four modules link as soon as those five bodies match.
* b180, z162: `fx_beams2_step` (44), `fx_screenglow_step` (46); b180 has two bodies without C.

### Tools (`build/cw/worker_tools/effect_modules/link1/`)

`fsc.py MODULE FUNC [-d|-m]` (compile one module with its build flags and diff one function), `vr.py MODULE FUNC FILE VARFILE
[--keep=|--apply=]` (text variants; the source file must have LF line endings), `permlines.py`, `hc.py` (declaration hill climb over N
lines), `modscore.py MODULE`, `rankmods.py [report]`, `fuzzcmp.py OLD NEW` (fuzzy rose/dropped), `prepmod.py MODULE` (adds both pragmas),
`flip.py MODULE` (config.yml `ldscript_template`), `relexp.py` (REL byte compare), `sync167.py` (b167 -> b168/b169).

## Findings of the twelfth C run (2026-10-14)

The run added the integer-division guard (part 1) and completed **b048, b082, b096, b151 and b035** in C (131 of 233 modules; 940 instances match, 2,016 more have C, 1,041 have none; fuzzy: 75 rose, 0 dropped against the start build; `equiv_check` WARNs unchanged at 113).

### Part 1: division and remainder by a variable (`FX_DIV` / `FX_MOD`, `include/effect/lib/fxdiv.h`)

`a / n` and `a % n` with a variable divisor compile to `divw` (plus `mullw`/`subf` for the remainder), which does not trap on the Gekko: for `n == 0` (and
`INT_MIN / -1`) the quotient is -1 for a negative dividend and 0 otherwise (Dolphin's `divwx`), so the remainder of a non-negative dividend is the
dividend. On x64 `idiv` traps. `FX_DIV(a, n)` / `FX_MOD(a, n)` are the plain operators on CodeWarrior (all 233 modules' objects are byte-identical) and
call `fx_div_pc`/`fx_mod_pc` under `TARGET_PC`, which return the console's values (self-checked with all combinations of 0, 5, -5, INT_MAX, INT_MIN against
0, 1, -1, 3, -3). Use them for **every** divisor that is not a non-zero constant (constant divisors become multiplications).
* Sites: `(rand() >> 4) % n` in `fx_bolts_step`, `fx_cbolts_step`, `fx_vbolts_step` (`n` is 0 when the bolt's two ends coincide; the console then offsets every point
  by up to about 20 units), `i % w->ncell` / `g % w->cells` / `i % w->ncell2` / `i % w->nsrc` in the swarm, grid, orb64 and motes draws, `i % fx->joint_count` in
  b119 (two sites), and the integer `colour * alpha / max` divisions (`w->amax`, `w->col2_max`, `w->col1[3]`) of `fx_swarm40_draw*`, `fx_part_draw*`,
  `fx_orbs3_draw*`, `fx_orbs64_draw_a`; 31 sites in 36 source files. New in this run: `fx_arc_init`/`fx_arc_step` (`% w->nids`) and `fx_arc_draw`
  (`FX_DIV(tex_w, tex_cells)`).
* Scan: `build/cw/worker_tools/effect_modules/run12/divscan.py ours|orig` lists every `divw`/`divwu` of the compiled objects (ours) or of the original module
  objects; the counts per function agree wherever C exists (`divcheck.py` checks that each has an `FX_` use). The original objects have 103 more `divw` in
  functions without C (one each): every new body must use the macros where the scan shows a `divw`.
* `src/game/` battle code (listed here at the time; the game, sound and HSD sites were wrapped in `GAME_DIV`/`GAME_MOD` on 2026-10-15, verdicts in `game-engine.md` 7.1 "Division sites"): divisions by a data value in `effect.c` (`fn_800AD6E4`: `age / age_max`, `hold / hold_initial`,
  `shown / target`; `fn_800AE1F0`: `(d + target - 1) / d`; `fn_800B3DB8`/`fn_800B40A8`: `sum / (u32) n`; `fn_800B4A40`, `fn_800B5EF8`, `fn_800B6414`,
  `fn_800B6B3C`, `fn_800B6E00`: `rating / alive`; `fn_800BAA78`: `total / count`, `diff / count`; `fn_800BADC0`: `hp * 100 / hp_max`), `model.c`
  `fn_80097338` (`/ life`), `unit_800060C8.c` `fn_8002066C` (`0x80 / script byte`, `HSD_Rand() % (byte + 1)`), `unit_8002D674.c` (`0x80 / b[1]`, `0x288 / n`),
  `card_data.c` `fn_800A5A08` (guarded by `grow[k] != 0`), `unit_800CCF1C.c` `fn_800CE854` (`% n` of a list length), `unit_800A9AB8.c` `fn_800AB06C` (`% mb[i]`);
  the sound driver has `% f30` in `fn_800DFC90` (game-engine 7.1). None is known to see a zero in normal play; a script byte of 0 or an empty list would trap on x64.

### b048: the flare (`include/effect/lib/fxflare.h`, `src/effect/lib/flare/`)

b048 is a stream burst (the b099/b100 family: `fx_streams_*`) with ten **flares** on the first target: textured screen-space quads that grow with their
progress, shifted against the point's offset from the screen centre and wobbled by two sines. `fx_flare_init` (`fn_94_EF4`, exact except pool displacements),
`fx_flare_draw` (`fn_94_5800`, shared by eight modules: b035, b048, b096, b130, b149, b151, b157, b164; 61 differing words before the pool, all registers),
`fx_streams_init_p2` (`fx_streams_init` patched with `patch_init.py`: other start values, plus `w->w638 = 16.0f`) and the module's `_unresolved`
(written in `b048.c`, 9 structural words differ).
* **Stack slots again** ("Stack holes"): the projected point is a 24-byte slot (`FxProjSlot24 { f32 pre; Vec pos; f32 post[2]; }`, a 4-byte hole before
  the next 64-class array), `q` is declared before `p3` (the quad prims share the 128 class and the textured one sits higher), the effect function's scratch
  is `FxFlareScratch` padded to 0x90 bytes (`pad16`) and `vb` is a `Vec vb[2]` (the 32 class, between the Vecs and the scratch).
* **Register order**: the original loads `w->phase` into the register that the loop counter reuses later, so `i` is assigned `w->phase` first
  (`i = w->phase; ... a = i; b = i; for (i = 0; ...)`): declaration order alone did not give it (a 200-iteration hill climb of the declaration order
  found nothing; the shared temp did: masked words 25 -> 10). `e.x`/`e.y` are kept in locals (`ex`, `ey`) next to the stored `Vec e`.
* **Pool of b048**: the stream burst family with its own start values has the *library default start state* as a stripped function: the run
  `2.5, 60, 0.6, 20, 0.3, 6, 12, 2, 1.05, 10, 32, 4, 30, 80, 8` right after the pool prefix is `fx_streams_init`'s, the module's own init
  (`fx_streams_init_p2`: 40, 3, 16, 48) and `fx_flare_init` (50, 0.05) are compiled after `_unresolved`. `lib/streams/fx_streams_init_dead.inc` includes
  `fx_streams_init.inc` under another name at the old place, `lib/flare/fx_flare_init_dead.inc` stores the flare family's `14, -10, 5` (stand-ins,
  fakematch class, `hard-functions.md`); `.rodata` of b048 is identical to the target. The unused-locals trick of the swirl run (`GXColor col`, `Vec pos`,
  `Vec up` at the top of `_unresolved`) is now in `streams_unresolved.inc` too: `.rodata` of b099, b100 and b082 became identical as well.

### b082: the arc (`include/effect/lib/fxarc.h`, `src/effect/lib/arc/`)

b082 (and b137 for four of the bodies) is a stream burst with six **lightning ribbons** between the targets' attachment points. `fx_arc_init` (`fn_98_CBC`),
`fx_arc_place` (`fn_98_5C3C`: 25 points per ribbon on the line between `a[j]` and `b[j]`, two sine wobbles; on even ribbons the second wobble's y uses the
x phase, an original quirk), `fx_arc_draw` (`fn_98_5ED4`: projects the points, 24 textured segments per ribbon through `fx_line_quads3`; the original
tests an always-zero variable `m` (`m == 0`, `0 <= m < 3`) that the compiler folded in the data but not in the branches, kept as `m = 0`; a second,
untextured prim is set up and never drawn), `fx_arc_step` (`fn_98_5650`, the swirl-update skeleton: `fx_beam_aim`/`fx_beam_mtx`, ids re-asked from the model
in a frame-shifted shuffled order, light fade, width shrink from stage 0xFFFF) and `_unresolved` (in `b082.c`, 2 masked words). `fx_line_quads3` (`fn_98_12FC`) is `fx_line_quads` with three quads.
* **Lesson (`fx_line_quads`, `fx_line_quads3`): four products into temps first.** The original computes `a->x * scale_a / 640`, `a->y * scale_a / 480`, `b->x * scale_b / 640`,
  `b->y * kb / 480` into four `f32` temps and only then stores `pa.z = a->z; pb.z = b->z; pa.x = t0; ...` (the z stores after the temps); that gave masked 0 for
  both bodies (the old `fx_line_quads` had 44 masked words in b018 and its siblings).
* The init's `(j + 7) * 13 % w->nids` and the step's `(w->frame + (j + 7) * 0x11) % w->nids` use `FX_MOD` (the count is a work-area field).
* Pool: `fx_arc_init` goes before `fx_arc_step` in the source (init-style literals late), b082's `.rodata` is identical to the target.

### Tools of this run (`build/cw/worker_tools/effect_modules/run12/`, copies in the main checkout)

`divscan.py ours|orig`, `divcheck.py`, `fixdiv.py` (the mechanical `FX_MOD`/`FX_DIV` edit), `gamediv.py` (division lines of the game functions that contain a
`divw`), `cls.py MODULE...` (missing classes and every module that carries each), `mscore.py MOD FUNC [-d]` (diff words with registers, stack offsets, call
and branch offsets and **pool-anchor displacements masked**: the right score for modules whose `.rodata` is not complete; `fsc.py` counts the displacements),
`vrun.py MOD FUNC FILE VDEF.py [--apply NAME] [-v NAME]` (text variants of a body scored with `mscore`), `dh2.py MOD FUNC FILE [--metric=m|dw]` (random
hill climb of the declaration block). Scoring a module function needs `build/blockers/{fsc,reg,textorder}.py` (copy `rollout/` and `run11/`).

### b096, b151, b035: the motes burst (`include/effect/lib/fxmotes_burst.h`, `src/effect/lib/motes_burst/`)

Three modules share a "motes burst": a beam between the targets with a shell of 16 rings x 33 points, a 64-mote orbit, a 128-mote swarm, a disc and bands (the
older bodies `fx_band2b_place`, `fx_orbit64b_place_r3`, `fx_motes128e_place`, `fx_disc_draw_r1`, `fx_orbit64_draw_r2`, `fx_swarm128g_draw`), the ten flares of
b048 (`fx_flare_draw`) and a third part (256 motes) that is initialised and then ignored. New bodies: `fx_mb_init` (`fn_107_918`; `fx_mb_init_p1` for b035 is
the same body with three start values), `fx_mc_init` (`fn_107_6A8`, the third part, **exact** apart from the pool), `fx_mb_update` (`fn_107_17C0`, the swirl/funnel update skeleton:
`fx_beam_aim`, the effect sits at the end point, `PSMTXCopy(full, w->view)`, then place/draw calls and the state machine; 13 masked words left, the 64-mote loop wants a
counter next to its pointers), `fx_mb_place` (`fn_107_204C`, 5 masked words: the four 16 x 33 tables of the shell), `fx_mb_draw` (`fn_107_22C4`, **masked 0**: the
projected origin is copied as a `Vec` (`pts[k] = tmp.pos`), not stored by component, and the view matrix is the work area's own `w->view`) and the
`_unresolved` template `lib/motes_burst/mb_unresolved.inc` (parameters `MB_INIT`, `MB_FLARE_INIT`, `MB_T_FLRUN`, `MB_T_RUN`, `MB_T1`, `MB_T_MC`, `MB_T_FL`, `MB_T2`, `MB_T3`, `MB_T5`,
`MB_T6`, `MB_TB`, `MB_TEND`; 10 masked words, the same two as b048: `Vec vb[2]` and the 0x90-byte flare scratch). The start always reports success (the init results are
ignored by the original after the third init). b035's flare init is expanded inside its `_unresolved` (a `static inline fx_flare_init_p3`). Pools: the literals of
`fx_mb_init` come first (the third part's init after it), the flare family's stripped default start state (`fx_flare_init_dead.inc`, now `14, 10, -10, 5`) before the flare draw,
and a second stand-in `fx_mb_dead.inc` (12, 1.4) after it; `.rodata` of all three modules is identical to the target.
* **u32 versus s32 loop counters again** (`fx_mb_init`): the 64- and 128-mote progress loops need a `u32` counter and `(s32)(i * -16384) / n` (no entry guard); the alpha ramp
  loop in the same function needs a **signed** counter (`cmpwi`, `srawi`/`addze`), so it is a different variable (`k`). The ten-bias loop of b035's inlined init compares `i == 0`.

### Left for the next run

* The funnel-and-flare family b149, b157, b130: `fn_145_197C` (0xB9C, x3), `fn_145_2744` (0x48C, x3), `fn_145_3B00` (0x3CC, x3), `fn_145_7C8` (0x7A8, b149/b157; b130 has its own
  0x7B0), a flare init each (0x1E8) and an `_unresolved` each (0x5B0, 0x5B0, 0x5D0); `fx_flare_draw` and the stand-ins are ready. `fn_145_197C` follows a list of path points
  (`unk60 < unk64`, table at +0x68) rather than `fx_fn_update`'s two end points.
* The other `b` modules by missing bytes: b015 (five unique bodies), b122/b005/b016 (`fn_124_1870` etc. x5), b091/b093/b147 (x4/x3), b025/b026/b040 (x3).
* Original-code division by a work-area value in functions without C: 103 `divw` (see "Part 1"); `FX_MOD`/`FX_DIV` on every one.
* `fx_mb_update` loop counter (13 masked words), `fx_mb_init` (1), `_unresolved` templates (10): the same two register/stack leftovers as the flare.

## Swirl linking lane and call-first multiplies (2026-10-14, Opus lane 2)

### Swirl family bodies

Four of the five shared swirl bodies are exact in all their modules (b037, b114, b116, b117 `_r1` copies, b118, b140, b142):

* `fx_swirl_cyl_place`: `ring_ang = j * 0x18000; ring_ang = ring_ang / 32 + scroll;` (the quotient then comes first in the `add`; `(j * 0x18000) / 32 + scroll`
  and every other spelling put `off` first).
* `fx_swirl_a_place`: the second angle advances in the loop header (`for (k = 0; k < 48; k++, wobble_ang += 0x1853)`); the order of the
  induction updates at the loop end follows from it.
* `fx_swirl_b_place`: declaration order only (`p, j, k, a, a2 = 0x423`; all 120 orders tried, one exact).
* `fx_swirl_c_place`: the height `s->k24 + (s->k28 + (lift * sin(wobble_ang) + w->kc[4] * sin(progress)))` written in one expression (the right
  operand of `+` is evaluated first, so the `sin(p)` call comes before `sin(a2)`, and the sum keeps the product first); the z wobble's
  angle converted once per ring into a named `q = (s32)(k17 * (f32)p);` declared between `k` and `a` (the hoisted conversion and the
  ring counter `k` then take the target's r17/r18).
* `fx_swirl_c_draw` is still 22 words off (register-only, see below). **It is the only function left in b037, b114, b116, b118,
  b140 and b142** (their `.rodata` is identical, `data_check --modules` clean), so these six modules link as soon as it matches. b118
  also needs `fx_swirl2_init` moved in `.text` (it sits at 0x9C4 right after `fx_swirl_init_p3` in the target; ours compiles it
  after `fx_swirl_a_draw`) without moving its literals.

`fx_swirl_c_draw`: the instruction stream is identical; the sum `jj + kk` lands in r7 in the target (the `% 3` temporaries and the
`s16` cell get r0/r8/r9), in r0 in ours. No source form tried moves it: declaration order (climb over all GPR locals, `ot` positions,
`int` against `s32`), the sum as a named variable (function or block scope, before or after the uses), `% 3` as `x - x / 3 * 3`,
shifts as multiplies, statement order of the cell, the angle and the uv stores (all 60 dependency-respecting orders), the uv cell as
an inline helper, `continue` forms of both tests, colour stores through an inline setter, loops on `jj`/`kk` with `j`/`k` derived.
The same lines compile with the sum in r0 in `fx_swirl_b_draw` (exact, target r0 too), while the target's `fx_swirl_a_draw` has it in
r7 (there the `% 3` magic constant is in r0), so the choice depends on something outside these lines. A permuter run (`-j1`) reached
nothing better than the base (its 245 -> 235 was a weighting artefact, checked by hand). Left for a human or a long permuter run
(`docs/hard-functions.md`).

### `_unresolved` of the joint families (start helpers, three-joint arrays)

The swirl modules b116/b142 and the chain modules b003/b013 aim at the centre of three joints of the first target. Two things made
their `_unresolved` exact:

* The start keeps both getter results in fresh registers only through an inlined helper (as `fx_set_target_joints` for the swirls):
  `fx_set_target_joints3(a0, a1, a2, vb)` and `fx_set_target_joints2(a0, a1, vb)` are in `fxlib.h` next to it.
* The three joint positions are one array, `Vec pt[3]`: the target keeps `&pt[1]` and `&pt[2]` in callee-saved registers (an
  element address is a CSE'd expression, used twice across calls) and recomputes `&pt[0]` (the frame address itself). Three separate
  `Vec` locals give `addi rX, r1, K` at every use. Recognise it by two of three stack addresses held in r25/r26.
* b142 halves its two-joint sum with `/ 2.0f` (the (x, k) operand order).

A sweep (`jsweep.py`, `texsweep.py`) put the helpers into every `_unresolved` template whose start is
`t0 = fn_800A8684(); t1 = fn_800A86A4(); fn_800ACEB0(t0, ...); fn_800ACEB0(t1, 0, 1);` (the templates' `*_TEXS` macros became
`*_JOINTS`, `fx_set_target_joints`/`_2`/`_3` by the number of slots; b133 asks for four and keeps the plain statements), file by file,
keeping a change only when no module got worse. Exact now: chain (b001, b006), fn (b000, b162, b163, b172, b173, b181, b182), gm
(b036, b038), rib (b073, b146), wr (b020, b021, b024, b029, b098, b101, with the fade test below), wr_p (b153), grid (b012, b033), rite
(b046, b089, b121, b175), beam (b156); closer: streams (b099, b100), wr_q (b030, b158), b018, b042, b043, b139, b087, beam (b008, b032,
b034, b092, b134, b135, b170, b171). b003, b013, b127 are pool displacements only.

The wave and rite templates' fade clamp is written constant first, `if (0x8000 <= wv->fade)` (target `cmpw rK, rX; bgt`), as in
the swirl `_unresolved`. The streams template returns 0 after a failed start as well (the original's code; ours returned the init
result: a behaviour fix); one branch target is left there (the original's failure path jumps into the `ret = 0` block at the end).
b127's camera-shake frame `f` is a function-scope local (`CH_LOCALS`) and its source x shift is `+= 2.0f`. The beam template's start ends with `ret = 0;` inside the success branch and one `return ret;` after it (the failure path
then branches straight to the epilogue with the init's result in r3): b034, b170, b171 exact; b008, b134, b135 also take `Vec pt[2]`
and `/ 2.0f` for their two-joint average (17 words left: an 0x10-byte larger frame and two int-to-float temporaries).

### Call-first multiplies in the library (`fmuls` operand order)

The sound driver's lesson holds for the effect bodies: a product of a call result and a variable puts the call result first only
when the call result was stored in a variable before the multiply. Found with `fmscan.py`/`fmscan2.py` (target and ours aligned, a
commutative pair with swapped operands), then fixed by hand. Exact now in every module that has them: `fx_motes128b_place`
(`f = fn(q); f = f * k; size = size_base + f;`), `fx_motes96_place`, `fx_motes256_place`, `fx_motes128d_place` and its `_n1/_r1/_r2`
copies, `fx_swarm128_place`, `fx_swarm128b_place`, `fx_swarm256_place`, `fx_grid4x96_place`, `fx_orbs64_place_b`,
`fx_lattice9_place`, `fx_grid9_place` (the swarm/pairs bodies in b032/b034/b170/b171/b027/b028 and the pairs in all its modules are
pool displacements of their modules only); `fx_orbs64_place_a` closer (25 -> 9 words: the FPR choice of `flat` and the f64 `wobble`, and an
`fabs` temporary). The companion forms in the same bodies:

* `s->size[i] *= 1.4f;` and `s->alpha[i] *= 0.7f;` (not `x = x * k`): the (x, k) order.
* `if (w->flag != zero)` with `f32 zero = 0.0f;` a local (a literal `0.0f` puts the constant first in `fcmpu`).
* The three angle seeds advance in the order the target shows (`c1, c3, c2` in the b009 family; try the six orders); an inner
  counter that steps with the loop goes in the header (`for (k = 0; k < 2; k++, trail_prog -= 0xD00)` in `fx_pairs128_place`).
* A row height that is invariant in the inner loop is a named local computed in the outer loop (`fx_lattice9_place`,
  `fx_grid9_place`: `f32 rad; f32 y; f32 kb; f32 ka;`, `y = ka + kb * (f32)row / 8.0f;`).
* `fx_grid4x96_place`: the group's source point is read where it is used (`*(Vec*)((u8*)s + group * 0xC0 + 0x10)`), not through a pointer
  set at the top of the group loop (that pointer became an induction variable created first).
* `fx_orbs64_place_b`: one temp `v` reused for three call results and `r` reused for the products (`v = sin(t); r = v * r; v = sin(a +
  0x4000); h = fabs(v * r); ...; g = sin(a); y = 10.0f + g * k; r = ...; v = sin(t); scale = r2c + fabs(v * r)`); the variable
  identity decides which products share a register in the target.

Behaviour fix found on the way: `fx_motes128d_place_n1` (b073, b146) also halves the mote alpha on odd frames (`s->alpha[i] /= 2;`),
which our C was missing.

### b117

`fn_120_3914` is `fx_swirl2_update` (exact) and `fn_120_A80` is `fx_swirl2_init_p1` (the start state with rate 0x300; pool
displacements only until b117's `.rodata` is right); both renamed in `config/GYFEA4/b117/symbols.txt`. Six bodies without C are left
(`_unresolved`, `fn_120_46C` init, `fn_120_1234` update, `fn_120_1D58`, `fn_120_2770`, `fn_120_3534`).

### Tools (`build/v/` of this lane's worktree; the orchestrator copies them to `build/cw/worker_tools/effect_modules/swirl2/`)

`dperm.py MODULE FUNC FILE FIRST LAST [--exh|--iters N]` (exhaustive or climbing declaration order), `fmscan.py`/`fmscan2.py`
(swapped commutative operands per function, all modules), `jsweep.py` (start-helper sweep), `texsweep.py PREFIX TEMPLATE` (`*_TEXS`
to `*_JOINTS`, per-module fallback), `gsweep.py RULE FILES` (regex rewrite kept per file only when no function of any user module gets
worse), `ptsweep.py`, `modleft.py MODULE...` (non-exact functions per module), `order.py MODULE` (`.text` order, target vs ours),
and the `cd*.py` variant files of the `fx_swirl_c_draw` attempts. They use the swirl lane's `var.py`/`fx.py`/`mscore.py` from
`build/wt/` and `build/cw/sdk_tools`.

## Permuter chain 3 review (2026-10-14)

Outputs of the six draw bodies reviewed against the current sources (`build/cw/permuter_runs/b0*_*`, best 200 / 205 / 895; the other three found nothing).
Most outputs were junk (`volatile int new_var`, empty `if (k) {}`, `(unsigned long)1` casts, `sc->alpha[new_var = i]`) and are not applied.
The natural hints, and what a hand search added (difflib-aligned differing words, `fsc.py`):

* `fx_halo33_draw` / `_r1`-`_r7` / `fx_wave_shape_draw` 26 -> 24: **`Vec* cen_view = &cen_proj.pos;` as a named pointer assigned before the `if`** that guards the projection call, then `fn_800A2768(..., cen_view, &depth)` (the permuter's `new_var = &cen_proj.pos`). The original computes `addi r5,r1,36` before the progress test. Not fixed: `ot`/`s` registers (r30/r31) and the in-place increment of `s` in the k loop (ours copies it). The original has no `m` loop at all (`li r0,0; cmpwi r0,0` is a constant-argument inline helper); a `static inline` helper is not inlined under `noauto` (tried again: a call, 82 words instead of 195).
* `fx_wave_table_draw` (+ `_r1`) 27 -> 27: `first = 0;` before the call matches the original's `li r26,0` position (raw 192 -> 190); the register numbering stays (the inlined-helper copy of `s`). The permuter's score drop (360 -> 205) was register noise.
* `fx_orbs_draw_a` (+ `_r1`-`_r4`) 20 -> 1 (the one word is a pool displacement: masked exact): **colour bytes loaded into four `u8` locals (`cr`, `cg`, `cb`, `ca`, loaded in that order, then stored r, g, b, a) and `a = (i * 0x1850 + (i % 3) * 0x850) + base;` hoisted above the loads.** The same two levers made `fx_sprites64_draw` (+ `_r1`, `_r2`) exact (19 -> 0): `seed`/`t` first, then the u8 loads and stores. So the "colour byte loads/stores" puzzle of the draws is: the original computes the angle (`mulhw` for `i % N`) first and loads all four bytes before the first store; u8 locals force the loads first, the hoist puts the angle before them.
* `fx_orbs64_draw_a` 45 -> 27 (`u8` locals + `spin_angle` first for the first colour block; the `trail_quad` block's `FX_DIV` operands are loaded in another order in the original; writing `trail_quad.color.a` after the three `FX_DIV` lines helps by 3).
* Still open: `fx_scrband_draw` (inlined-helper copy of `s`; variants with an `sp` copy or a `first` constant change nothing), `fx_rite_h_draw` (5 words, `ot`/`k` registers, not retried), `fx_orbs64_draw_b` (72 words, size differs).

Effect: exact instances in the report 1248 -> 1258 (10 more; fuzzy of 20 bodies rose, 0 dropped), 109 `equiv_check` WARNs unchanged. Lever to try first on any other draw with a `q.color.r/g/b/a = w->x[..]` block followed by index arithmetic: u8 locals + hoist the arithmetic above them. Scripts (in `build/blockers/` of this lane's checkout, with `vr.py`/`fsc.py` from `rollout/`): `v_halo.py`, `gen_orbs*.py`, `gen_spr.py`, `v_wt.py`, `v_scr.py`, `v_o64*.py`, `ptrfix.py`, `orbs_copies.py`, `spr_copies.py`, `wt_r1.py`.

## `fx_sqrtf` and the intrinsic `__frsqrte` (2026-10-14, found on a 64-bit host)

`fx_sqrtf` (`fxlib.h`) is the refined `sqrtf` the original inlines everywhere an effect takes a length: `frsqrte` and three Newton steps. `__frsqrte` is a CodeWarrior intrinsic (the instruction), so the
decomp never declared it in the effect library (`src/game/math.c` and `MetroTRK/intrinsics.h` declare it by hand); CodeWarrior accepts the call and emits `frsqrte`. A host compiler has no such function in scope, assumes `int __frsqrte()`, reads the
result from the wrong place and `fx_sqrtf` returned infinity. Every length taken through it was infinite, which made the aim of an effect level (`atan2(inf, dy)` is exactly pi/2) and its splines NaN
(`fx_spline3` normalises by it). `fxlib.h` now carries `extern f64 __frsqrte(f64 x);`. The 486 GameCube objects (233 modules included) are byte-identical with and without the declaration, `ninja` prints `233 files OK` and `main.dol: OK`, the
objdiff report is unchanged.

* 109 of the 126 modules that are complete in C instantiate `fx_sqrtf` (the others inline none of its callers): the funnel (`fx_fn_update`: b000, b162, b163, b172, b173, b181, b182), the beam steps (`fx_beam_step` b008 b133-b135 b156; `fx_beams_step`/`fx_beams2_step`:
  about 60 modules), wave (`fx_wave_update`), swirl, scrmesh, streams, rib and rite updates, the tails (`fx_tails_step`, `fx_tails2_step`, `fx_tailgen_step`), `fx_motes256_step`, `fx_tubes_step`, `fx_prisms_step`, `fx_cones_step`, `fx_spline3`, and the module bodies
  b041 b053 b059 b076 b090 b103 b104 b108 b109 b112 b131 b138 b144 b145 b148 b167-b169 b176 z098 that take a length themselves.
* A scan of all 126 module sources for undeclared functions (clang `-Wimplicit-function-declaration` over every wrapper) found no other: `__frsqrte` was the only one. `src/game` and `src/sysdolphin` have none either (`compile_survey.py --warn implicit-function-declaration`).
* A host build refuses a call to an undeclared function in a module source, so a new body that calls an intrinsic or a game function without a prototype is rejected at once.

## Findings of the fourteenth C run (2026-10-14/15)

Completed **b149, b157, b130 (funnel-and-flare) and b015 (192-spark grid)** in C: 135 of 233 modules. `equiv_check` WARNs unchanged at 109 (the new bodies have none; `fx_flare_init_p4`-`p6` had four wrong constants at first, caught by `equiv_check`: the flare bias is +-20, not +-10), fuzzy: 0 dropped, `_unresolved` x7 and the shared draws they touch rose slightly; `scan_r3.py` and the frame scan show nothing for the new bodies (the two `SMALLER` lines, `fx_fnband_draw_n1` and `fx_fnline_draw_n1`, are old retargets); no new variable divisor (`divscan.py`); no stand-ins needed in this run.

### Funnel and flare (b149, b157, b130; `include/effect/lib/fxfnfl.h`, `src/effect/lib/funnel/fx_fnfl_*`)

The b000 funnel moved along a list of path points, with the flare part of b048 (`fx_flare_draw`) behind it (`FxFnFlWork` at +0x30C of the controller, `FxFlareWork` at +0x1114).
* `fx_fnfl_update` (`fn_145_197C`, 100% fuzzy, masked 0): `fx_fn_update`'s skeleton run once per path point (`idx` counts up to `npts`; the stage machine afterwards is the same, plus two loops that restart 40 streams and 128 motes at `sc.org`, the source point while stage < 5, else the end point). `fx_fnfl_rings_draw` (`fn_145_2744`, masked 0) is `fx_rings2_draw` with the first fan only while `idx + 1 < npts` from stage 5 and an integer bias (`(s32) k[j][1]`, `depth - (f32) bias`). `fx_fnhelix_draw_n4` (`fn_145_3B00`, masked 0) is the helix draw with a path-dependent count (`cnt = 2; if (idx + 1 < npts) cnt = 1`). `fx_fnfl_init` (`fn_145_7C8`, masked 2; b130 has its own values in `fx_fnfl_init_b`) and three flare inits `fx_flare_init_p4`-`p6`; one `_unresolved` template `fnfl_unresolved.inc` (parameters `FNFL_*`: ids, path count, stage frames, end frame) for the three modules (3 masked words each).
* **Two lessons.** (1) A write-only `Vec` copy survives in the original (`cur = tmpx.pos` into the slot next to `vp`) where a plain local is dead-code-eliminated; two elements of a `Vec pv[2]` keep both stores (and the layout is two 12-byte neighbours of the 32 class). (2) The target keeps `&sc` (the big scratch) in a callee-saved register across ten calls only when it is a pointer variable: `FxFnFlScratch* sp = &sc;` and every access through `sp->` (also `sp->org` assigned in a branch: through `sc.org` the compiler staged the copy through an extra temporary and the frame grew by 0x50). This is the long-known "target keeps `&sc` in r29/r31" difference of `fx_fn_update2`, `fx_swirl_*` and others; try it there.
* Stage clamps: `0xFFFE <= w->stage` (constant first, `cmpw rK, rX; bgt`) for the large stage constants and `0x8000 <= n`, but `w->t >= 0x4000` for the progress clamps (the opposite of what the older funnel bodies use).

### The 192-spark grid (b015; `include/effect/lib/fxspark_grid.h`, `src/effect/lib/spark_grid/`)

b015 (z039 has the same family: `fn_14_5AC`/`D1C`/`11D8` are `fx_gi24_init`/`update`/`place` with other offsets, and `fn_14_B00` is `fx_motes256_init_p2`) is the b036 grid (`fx_grid24_place_r1`/`_draw_r1`) with 192 glow sprites in front of it (`fx_sprites64_draw_r1`) and the 256-mote whirl behind (`fx_motes256_step`). `fx_gi24_place` is `fx_motes64_place` for 192 sparks (start at the next path point, the end point is `start + (path point - path[2]) * |target - path point| / |path point - path[2]|`, size `kC + grow + 0.4 kB (1 + sin)`, no absolute value); `fx_gi24_update` advances the sparks, the 24 row counters and the 384 grid counters and ends the effect when all three are done (`fin == 3`); `fx_gi24_init` fills the three tables. The update's scratch (`FxGi24Scratch`) is the same 0x2898 bytes the grid draws view. Source order: the four bodies sit before the library bodies (`.text` 0x450-0x1060), the effect function at the end.
Masked-word scores: init 7, update 1, place 1, `_unresolved` 9, `fx_motes256_init_p2` 74 (the pre-existing `fx_motes256_init` family loop schedule, 75 words in b036/b038 too).

### Tools of this run (`build/em/` in the worktree: copies of `effect_modules/` with the path fixed, plus `build/tryv.py`, `mk_flare_init.py`, `fixinit.py`)

`tryv.py MOD FUNC INC OLD NEW [...] [--keep]` (text replacements on an `.inc`, rebuild the module object, masked score; a literal `\n` in an argument is a newline, and the tool wrapper doubles backslashes, which the script undoes). `retarget.py` needs the instance's *current* name (the renamed one) for A.

### Left for the next run

* b122/b005/b016 (+ b004, b088): five shared bodies of 0x4A4-0x578 bytes (x5) and two more (x3: `fn_124_2570`, `fn_124_2A08`), plus per module an init (`fn_124_828`/`fn_56_810`/`fn_66_828`, 0x5D0), a 0x3FC-0x42C body and an `_unresolved`; b091/b093/b147 (+ b110): 4 + 3 shared bodies and three unique ones each; b025/b026/b040: the 0xF3C update (three aim-and-matrix blocks), `fn_75_1D58`/`1FB0`/`2C3C`/`30A8`/`347C`, an init (0x5C0, patchable between the three) and a 0x3C8 `_unresolved`.
* z039 (run 13's): its `fn_14_5AC`, `fn_14_D1C`, `fn_14_11D8` and `_unresolved` are the gi24 bodies with other offsets: `retarget.py b015 fx_gi24_init z039 fn_14_5AC ...` should do most of it.

## Findings of the thirteenth C run (2026-10-15)

The run completed **z037, z048, z071, z047, z039 and z111** in C (137 of 233 modules; 0 fuzzy drops against the start build, `equiv_check` WARNs unchanged at 112, `233 files OK`, `main.dol: OK`). z-modules only.

### Lever: the controller pointer in a typed local (`_unresolved`, exact for three templates)
The original `_unresolved(void* arg, s32 cmd)` copies its first parameter into a typed local first (`FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;`, declared before the other
locals). Compared with a typed parameter this puts the controller in r31 (the highest callee-saved register), the work pointers below it and `cmd` in r28, which is what
the target has. Applied to `path_unresolved.inc`, `path2_unresolved.inc`, `orb64_unresolved.inc` and the own `_unresolved` of z039 and z111: `_unresolved` of **z097, z149, z037,
z048, z071, z276, z278, z039** went from 80-84 register words to **0 differing words** (`.rodata` identical too). Tried on every other `_unresolved` template (`run13/unrvoid.py`,
scan `unrscan.py`): worse for all of them (the b-module templates keep the typed parameter), reverted.

### Path streams of the second and third kind (`fxpath2.h`, `src/effect/lib/path2/`, `path3/`)
z037/z048 (`FxPath2Work`) and z071/z047 (`FxPath3Work`: the same without the fourth ring-A radius `r3`, so everything after the sizes sits 4 bytes lower) are the z097
path stream with 18 sprites per segment in ring B, 6 trailing sprites per ring-B sprite in ring C, a ring D of glints (one per ring C sprite, lifted by 15 sin(progress)),
a texture-atlas window for rings A and C that slides with the frame, and a `moving` counter 0..2. Bodies: `fx_path2_init`/`_p1`, `fx_path2_update` (shared by z037 and z048: the
classes differ only in callee identity), `fx_path2_place_a`, `fx_path2_draw_a`, `fx_path2_place_bc`, `fx_path2_draw_bc`; the path3 bodies are text copies on the other struct
(`mk_path3.py`) and `fx_path3_place_a` is `fx_motes128f_place_n1` on it. `path2_unresolved.inc` takes `PTH_WORK`, `PTH_ORBS`, `PTH_DUAL`, `PTH_T_*` and `PTH_SRC_MEAN` (z047: the start
point is the mean of attachment points 0 and 1, written `x / 2.0f`). Words differing after the pool: init 14, update 7, place_a 13, place_bc 17, draw_a 52, draw_bc 137 (registers).
`fx_path2_draw_a` and z047's `_unresolved` keep a 16-byte smaller frame than the target (it saves one more callee-saved register); `scan_frames.py` lists them.

### The mote grid (`fxmote_grid192.h`, `src/effect/lib/mote_grid192/`, z039)
24 x 16 grid (b012 family) plus 192 motes that start at the attachment points: `fx_grid2_init`, `fx_grid2_step`, `fx_grid2_motes_place`, `fx_grid2_place` (**1 word** from the target),
`fx_grid2_draw`, `fx_motes256_init_p2` (a patch of `_p1`), `fx_collect_targets_2_p1` (four joint-set calls; takes the unused `cmd` the `_unresolved` passes) and its own `_unresolved` in `z039.c`
(exact). Original quirk: the restart end point has the unscaled y of the vector to the centre (`game-engine.md` 7.1). `fx_grid2_restart` is a `static inline` in `fxmote_grid192.h` used by the step
(the motes placer repeats the code by hand because the inlined copy added a second set of `Vec` locals to its frame).

### The double path (`fxdouble_path.h`, `fxtwin_clouds.h`, `src/effect/lib/double_path/`, `dual256/`, z111)
Two stream ends on the corners of the path (`fx_dpath_step`), 256 motes along the first (`fx_dpath_place_a`, `fx_dpath_draw_a`), 128 and 256 sparks along the second (existing
`fx_motes128d_place_r1`, `fx_dpath_swarm_place`), and a double 256 cloud (`fx_dual256_init`, `fx_dual256_step`, shared with b091/b093/b147). The stage field is one counter (0, 1, 0xFFFF,
0x10000). The callees that sit later in the module than the step are declared in `fxlib.h` through struct tags (as before).

### Not done / left
* Remaining z modules by hard bytes (`run13/plan.py`): z270 (+z299: `mb` family, hard bodies `fn_44_14B4`, `fn_44_E6C`, `fn_44_3148`, `_unresolved`), z180 (the shared draws of b161/b180/z168), z061, z273/z261 (share two classes), z064/z154/z068, z075/z150/z030.
* `effect_views.py` was not run (needs a CMake build dir); the new structs have only `GameTexBuf*` pointers (4 bytes on PC) and `Vec`/scalar members.
* Tools of this run: `build/cw/worker_tools/effect_modules/run13/` (`rankz.py`, `nearq.py`, `allnear.py`, `unrnear.py`, `plan.py`, `unrscan.py`, `unrvoid.py`, `mk_path3.py`, `mk_path3_init.py`).

## u8 colour locals sweep (2026-10-15)

A bounded run (about 1.5 hours, `decomp-worker`) that applied the lever of "Permuter chain 3 review" (colour bytes in four `u8` locals, loaded r, g, b, a
and stored after, the angle or index arithmetic above them) to every draw body that fills a vertex colour from byte fields, then tried the other known
levers on the bodies it touched. Start: 1,258 exact effect instances (HEAD `7bb5ca32`); end **1,281 (+23)**, fuzzy: 0 dropped (`fuzzcmp`), `equiv_check` WARN
109 unchanged, `data_check --modules` unchanged, no module became fully exact (the nearest ones still wait for `fx_swirl_c_draw`, `fx_loops_step`,
`fx_twists_step`). Scripts in `build/blockers/` of the worker's checkout (copied by the orchestrator): `scan_col.py`, `inst.py`, `sbs.py`, `autou8.py`, `keepu8.sh`,
`dtry.py`, `depth2.py`, `v_*.py` (variant files for `vr.py`).

Exact (instances; words before -> after, `fsc.py` aligned): `fx_bands5_draw` (5; 30 -> 0: the `for (m = 0; m < 1; m++)` wrapper around the colour block and the k
loop, `sel` removed), `fx_path_draw_a` (2; 38 -> 0: angle first, `u8` locals, then `off_a`/`size` declaration order by `dh.py`), `fx_orbs64_draw_a` (2; 27 -> 0:
`u8` locals, the `tq` block's three `FX_DIV` results first into locals and `tq.color.a = alpha` after them, the angle written `(i * 0x1850 + (i % 3) * 0x850) + base`),
`fx_fnscreen_draw` + `_r1`-`_r3` (12; 49 -> 0) and `fx_model8_draw` + `_r1`-`_r3` (50 -> 1 pool displacement; exact in b092 and b125): the frame was 4 bytes short and
the register numbers of `ot`/`i`/`k` swapped, both from `f32 depth;` -> **`f32 depth[2];`** passed as `depth` (the original's out-depth slot is 8 bytes; "Stack holes" rule,
class A) plus `GfxOT* ot;` declared last.

Closer, not exact (words before -> after): `fx_sparks128_draw` (+3 copies, 71 -> 19: `phase = w->spin * w->frame;` right after `ot`, `u8` locals, no `seed` counter: the
angle is `(i * 0x1850 + (i % 3) * 0x850) + base` and the compiler makes the induction variable; left: `ot` is r23 and `base` r25, the original has them the other way,
and the header-store order of the prologue), `fx_path_draw_bc` (67 -> 30, register numbers only; the original copies `i` into the angle's induction register
(`mr r21,r19`) which no loop shape reproduced), `fx_orbs64_draw_b` (72 -> 50 aligned; the original forms the first `cells2.u[idx]`/`du[idx]` loads as `addi; lhax` and later
ones as `add; lha disp`, ours always `add; lha`), `fx_grid24_draw` (+2 copies, 79 -> 54, registers only), `fx_swarm40_draw`
(219 -> 200; its frame is 32 bytes short, 368 against 400: a missing stack object), `fx_helix64b_draw`/`fx_helix64_draw` (-8), `fx_pairs128_draw` (-7), `fx_wave_ring_draw`
(-8), `fx_streams80_draw` (-13), `fx_orbs_draw`/`fx_orbs256_draw` (-14), `fx_rite_w_draw` (-6), `fx_wave_helices_draw`, `fx_grid4x96_draw`, `fx_swarm128_draw`, `fx_swarm128f_draw`
(-5 each), `fx_fnband_draw`/`fx_rite_u_draw`/`fx_rib_draw` (`depth[2]` and `ot` last: -15, -16, -86 aligned words; their remaining difference is a bigger structural one, `fx_fnband_draw`
has a 544-byte frame against 560).

No effect (tried): the generic `u8` transform on `fx_disc_draw`, `fx_chain_draw`, `fx_wave_rings16_draw`, `fx_trails_draw`, `fx_orbit64*_draw`, `fx_rite_v_draw`,
`fx_rite_l_draw`, `fx_scrgrid_draw`, `fx_mb_draw`, `fx_orbs3_draw`, `fx_strands32_draw`, `fx_sprites_step` (their colour blocks are loaded per vertex in the original, not through locals);
`fx_scrband_draw` and `fx_wave_table_draw` (the constant-argument helper that `noauto` does not inline; `fx_bands5_draw` shows the `m` loop form works where the helper has no
second use of `s`: untried on those two with the loop, worth one more look). Not touched on purpose: `fx_flare_draw` (run 14 works on
its modules), `fx_swirl_c_draw`, `fx_loops_step`, `fx_twists_step`.

Method notes: (1) read the diff first; a colour block that sits next to arithmetic and a load-order difference means the lever, a frame size difference means the stack
rule, a pure register renaming means `dh.py --metric=dw`; (2) `for (m = 0; m < 1; m++)` is the source form of a constant-argument helper wherever the original loads a pool
constant above a test of a constant (`li r0,0; cmpwi r0,0`); (3) `autou8.py` (generic u8 transform with and without hoisting the next `a = ...;` statement) is a cheap first try
but only the bodies whose angle is computed right after the colour block improve a lot.

## Swirl modules linked (2026-10-15, Opus lane)

**Linked: b037, b114, b116, b118, b140, b142** (REL byte-identical, `.rodata` clean in `data_check --modules`; 14 of 233 modules
linked with z310, b059, b080, b081, b138, b167-b169). Exact effect functions 3,765 -> 3,771 (`fx_swirl_c_draw` in six modules,
`fx_swirl_c_draw_r1` in b117), fuzzy: 0 dropped, `equiv_check` WARNs 109 unchanged.

* `fx_swirl_c_draw`: the cell's left edge is `u0 = (f32)(r + 0x00) / 128.0f;` next to `u1 = (f32)(r + 0x20) / 128.0f;`. With a plain
  `(f32)r` the sum `jj + kk` got r0 and the `% 3` temporaries r7/r6; the extra expression node gives the target's r7 for the sum. The
  hint was chain 4's best permuter output (`(f32)(r & 0xFFFFFFFFFFFFFFFF)`, score 245 -> 40, the filter's `MASK` rule: a no-op mask
  means "the compiler saw another expression here"). `(r + 0)`, `(r * 1)` and `(r + 0 * 0x20)` with `(r + 1 * 0x20)` all match;
  `(f32)(u32)cell_x`, `(f32)(u16)cell_x`, other types of `cell_x` and `(f64)` do not. `fx_swirl_a_draw`, `fx_swirl_b_draw` (and `_r1`) compile
  identically with either form and use the same one now.
* **Linking** (`build/link1/initonly.py` adds only the `.init` pragma; these modules have no writable colour statics, so no data
  pragma): the module init (`fx_swirl_init`, `_p1`, `_p2`, `_p3`) is defined after `_unresolved` and must be in `.init` too, but a
  `static` function stays in the section that was current at its **first declaration**, and its prototype was in `fxlib.h` (before
  the pragma): the init went to the end of `.text`. The four prototypes moved from `fxlib.h` into the modules, right before
  `_unresolved` (after the pragma).
* **b118**: the retail `.text` has `fx_swirl2_init` (rate 0x200) right after `fx_swirl_init_p3`, i.e. defined after `_unresolved` like
  the module inits, but its new literals (3.0, 128.0) sit before `_unresolved`'s templates in the pool. Both are explained by the
  second swirl library's start state with rate 0x300 (b117's `fx_swirl2_init_p1`) being in b118's source at the old place, unused
  and stripped by the linker, while b118's own variant is defined after `fx_swirl_init_p3` (prototype after the pragma). The same
  pattern as `fx_swirl_init_dead.inc`, but with a real library body. (A `static inline` `fx_swirl2_init` is inlined into
  `_unresolved`; a definition before `_unresolved` puts its code before `_prolog` or before `_unresolved`.)

Not solved (this lane):

* `fx_loops_step` (b143's only function): `docs/hard-functions.md` has the experiments. The difference is the colouring order of
  the hoisted constants (ours 180.0 first, the target 180.0 last next to 0.0) and, in the GPRs, the pool base before the
  conversion word. Neither declaration order, scope, types, angle forms, inline helpers nor neutral nodes move 180.0; a toy with
  the real inner loop shows that the position of a constant's uses among the variable stores decides it (0.0 stores placed
  before the x/z stores colour 0.0 above 180.0).
* `fx_twists_step` (b131, z098): the register order of the four `GfxUV` template words (target u0 v0 u1 v1 u2 j v2 u3 v3) does not
  follow from declaration order (all 24 orders: worse, they move the stack), copy-statement orders, an array `GfxUV t[4]` or the
  chain 4 hints (`t2` before `t1`: 24 -> 25). It does not link anything alone (b131 and z098 also need `_unresolved`).
* `fx_scrband_draw`, `fx_wave_table_draw`, `fx_halo33_draw`: the original shows a per-call copy of `s` (`mr r30,r26`) and a constant
  `first`, i.e. an inlined helper with a constant argument. Moving the body into a `static inline` helper gives a call: under
  `-inline noauto` MWCC inlines `inline` functions only below a size limit (toy `build/toy/toy3.py`: 8 loop bodies inlined, 16 not),
  and these helpers are above it. Neither the `for (m = 0; m < 1; m++)` form nor a copy of `s` reproduces the inliner's copy.

Tools (in `build/` of this lane's worktree; copy them to `build/cw/worker_tools/effect_modules/swirl3/`): `rollout/sbs.py MOD FN A B`
(index-aligned side by side), `link1/initonly.py`, `link1/initproto.py`, `link1/relcmp.py MOD` (REL header, section table and first
differing bytes against the original), `link1/b118exp*.py` (placement experiments), `lpclimb.py` (declaration/scope climb of
`fx_loops_step`), `toy/creg.py` (callee-saved FPR of each pool constant), `toy/bis.py VARFILE` (variants of `fx_loops_step` with
the constants' registers), `toy/toy*.py` (colouring and inlining toys), `v_cd*.py`, `v_lp*.py`, `v_tw1.py`, `v_wt1.py` (variant files).

## Findings of the eighteenth C run (2026-10-15)

**Scratch size fixed at merge (orchestrator).** `fx_fnp_update` first had a 0x14B4-byte scratch; `fx_lattice5_place` and
`fx_bands5_draw` write their alpha bytes up to 0x14BD of it, so on PC the stack cookie check stopped the self test in
`fxmod_z064_unresolved` (on the console those bytes land in the rest of the frame). 0x14C0 both covers the views and makes
`fx_fnp_update` exact in z064, z068 and z154. `port/tools/effect_views.py` did not list this case (it reported only the 7
known oversize views): its scratch scan misses this caller; check every new scratch against the largest view its callees take.

z-modules only (run 17 did the b-modules). Completed **z064, z068, z154 (path funnel)** and **z299, z257 (orbit-and-sphere burst)** in C: 159 of 233 modules
have C for every function (+5; the totals include the lanes that merged meanwhile). Fuzzy: 0 dropped against the start build, 18 more functions exact
(3,807 -> 3,826), `equiv_check` WARNs unchanged at 111, `233 files OK`, `main.dol: OK`; all new bodies use `FX_DIV`/`FX_MOD` where the divisor is a work
field (`fx_orbit16_draw`, `fx_sphere13_draw`), declare every callee through headers (`fxorbit_sphere.h`) and use no pointer members except texture pointers.

### Path funnel (z064, z068, z154; `fxfnp.h`, `src/effect/lib/funnel/fnp_unresolved.inc`)
* The run took over run 16's uncommitted z064 work (`fx_fnp_init`) and finished it: **`_unresolved` is exact in z064 and z068** and 4 words off in z154 (anchor register only).
  The template `fnp_unresolved.inc` has parameters `FNP_INIT`, `FNP_ORB_INIT`, `FNP_ORB_UPD`, `FNP_COLLECT` and the frame constants `FNP_F_*` (all or none of them: the
  `#ifndef` guards the first); `FNP_MEAN` selects z154's source point (mean of slots 0 and 1: `Vec pt[2]` with `PSVECAdd` and `x / 2.0f`; the array keeps `&pt[1]` in a
  callee-saved register, two separate `Vec` locals or a pointer variable do not, and `x * 0.5f` gives the other operand order, the division form gives the target's).
  The own inits (`fx_fnp_init`, `_p1`, `_p2` by `patch_init.py`; `fx_orbs64_init_p1`, `_p2`) are defined **after** `_unresolved`, so the template forward-declares them with
  struct tags.
* **`.rodata` identical in all three modules** through three dead stand-ins (`fx_fnp_dead_a/b/c.inc`, fakematch class, `hard-functions.md`): the pool shows the library start
  states of this family (stripped by the linker) at three places, between the prefix and `fx_fnp_update`'s light descriptor (1.5, 1.1, 5, 10, 20, 128, 4, 2, 3, 24, 64),
  after `fx_shells2_place_r2` (16, 32, 8, 48, which `fx_dual128_init` therefore does not allocate: it is compiled after that block) and after `fx_ribbon_quads_n1` (0.8, 12). The
  per-function "who first uses slot X" table (`build/slotusers.py`) found the placement: a slot whose only users are inits, sitting between two library bodies, is a stripped start
  state at that position. The unused-locals trick (`GXColor`, zero `Vec`, `up`) is in the template as in the other `_unresolved` bodies.
* `module_bodies.py --sync` (run by `retarget.py`/`patch_init.py`) turns every `#include ... /* @text 0x15C */` of a function without a registered name back into a comment
  and drops the include: the convention is `/* @text 0x15C _unresolved (size 0x454) */` followed by a plain `#include` line without the marker (as in b149), or the code inline. It also
  rewrites `b117.c`: `git checkout src/effect/b117.c` after every tool run.

### Orbit-and-sphere burst (z299, z257; `fxorbit_sphere.h`, `src/effect/lib/orbit_sphere/`)
* The two modules share nine bodies (identical code: only the names differ, so z257 includes the same files): `fx_osb_init` (`fn_50_CD8`, work area `FxOsbWork` with every
  field of the family), `fx_osb_update` (`fn_50_11C0`, 16 words off), `fx_orbit16_place` / `fx_orbit16_draw` (16 streams of 11 points, ribbons drawn as two strip quads per segment
  with the previous segment end corners reused; **both branches of `k == 0` / else must be written out in full**: one shared tail was 0x15C bytes too small, the duplicated form is
  exactly 0x810 bytes), `fx_orbit24_place` (24 streams: the `fx_orbit64b_place_r5` skeleton with `PSVECAdd(&w->center, ...)` and 11 points), `fx_sphere13_place` / `fx_sphere13_draw`
  (13 x 13 points, 12 x 12 textured quads each drawn twice), `fx_band2b_place_r3` (the 13-point band at other offsets) and `fx_scrband2_draw` (`fx_scrband_draw` with 12 segments over
  two 13-point rings, priority `4 * (depth - 8 * zr)`). Masked word differences are registers and scheduling only (`fx_sphere13_place` 17 words, `fx_osb_update` 16, `fx_band2b_place_r3` 9).
* Entry functions: z299 (`_unresolved` exact) is the z270 motes burst (`fx_mz_*` at +0x568) plus this part; z257 (`osb_unresolved.inc`, 0x518 against 0x520 bytes) has the flares of
  the b048 family behind it (`FxFlareWorkC`, `fx_flare_draw_n1`: count and blend mode are work fields, everything after +0x1C sits 8 bytes later; `fx_ten_init_p1` is its init). The target
  keeps an empty loop over the target count (`for (i = 0; i < ctl->nb; i++) {}`, unrolled by 8): the remains of a removed statement, kept because the compiled shape has it.
* Lessons: an `i * -0x4000 / 24` progress table gives the original constants (`-(i << 14)` produced a different set and an `equiv_check` WARN); `FxOsbWork` copies are views per body
  (pad arrays), the update calls its siblings through struct-tag prototypes (`fxorbit_sphere.h`).

### Left for the next run
Remaining z modules by hard bytes (`build/zplan.py`, `run13/plan.py` with a fresh `allnear.py z` / `unrnear.py z`): z061 (the wave family: seven near siblings of 0.85-0.97, but `fn_18_15BC` 0xC64 at 0.53,
`fn_18_2220` and `fn_18_50C` hard), z269 (shares the flare draw and three variants of this run's bodies: `fn_43_1E50` ~ orbit24, `fn_43_26F8` ~ scrband2, `fn_43_25A8` ~ band2b; six hard bodies of
0x1D0-0x744 bytes and its own `_unresolved`), z298, z273/z261 (share only 0x378 bytes), z075/z150/z030 (share 0x3B1C bytes). Each needs about 7-8 KB of hand-written C: budget about 0.2M tokens per module family.
Tools: `build/reg.py` (register a body: names, symbols, `@text` line, LF-safe), `build/zplan.py`, `build/slotusers.py`, `build/ophist.py` (opcode histogram ours/target), `build/poolown.py`, `build/m2cdiff2.py`.

## Findings of the seventeenth C run (2026-10-15, b-modules)

The run completed **b136, b180, b117, b141 and b150** in C (the duet family of run 15 was not started: its six draws, three inits and three
`_unresolved` are all fresh code; `fxduet.h` and `duet/fx_duet_init.inc` from the stopped lane stay in the hand-off folder). Fuzzy: 8 rose
(`_unresolved` x5, `fx_swirl2_init_p1`, `fx_part_draw_r1`, `fx_grid24_draw_r2`, `fx_orbs_draw_a_r3`), 0 dropped; exact functions 3,807 -> 3,815;
`equiv_check` WARNs 111 (unchanged); `233 files OK`, `main.dol: OK`. `.rodata` differences left (none of these modules is linked): b136 one literal (20.0),
b117 two (6.0, 24.0), b141 one block (24.0, 0.8, 128.0) and b150 three (the literals of library start functions that no body of the module uses;
stand-ins of the family's default start states would be needed before any of them can link).

* **b136** (`include/effect/lib/fxmote_grid128.h`, `src/effect/lib/mote_grid128/`): the b012 grid family with 128 motes (`FxGrid128Work`, `FxGrid128Scratch`):
  `fx_grid_init_p7`, `fx_grid_step_n1` (a text copy of `fx_grid_step` with 128 motes), `fx_motes128n_place` (13 words: the glow size grows with the
  progress, `half = 0.4f * kB` is the first statement of the loop), `fx_sprites128_draw` and `fx_grid24_draw_n1` (colour `col * alpha / amax` through
  `FX_DIV`), own `_unresolved` in `b136.c`; `fx_motes256_init_p3` is a patch of the b036 start. Init and step are exact.
* **b180**: `_unresolved` is z180's without flash, streaks and camera pan (`B180Work`, 0x2128 bytes); `w->tumble[slot].field` (not a pointer local) gives
  the original's displacement addressing.
* **b117** (`FxSwirl4Work`, `FxSwirl4Scratch` in `fxswirl.h`): the swirl family with one more float at 0x48 (everything behind sits 4 bytes higher) and 17
  cylinder rings instead of 33 (smaller scratch, the ring tables at other offsets): `fx_swirl_init_p4` (masked 0), `fx_swirl_update_n1`, `fx_swirl_cyl_place_n1` (radius
  plus `kx * (1 - cos(j * phase / 16))`, `flare_ang = (j * ((t << 14) / 16384)) / 16`), `fx_swirl_b_place_n1` (`fn_800A99F4((p << 14) / 16384 + 0x4000)`), `fx_swirl_a_draw_n1`
  (`1.5f * zmin < depth`), `fx_swirl2_update_r1`, own `_unresolved` (masked 0). `retarget.py` fails on this family ("overlap in FxSwirlWork"): a struct with one
  inserted field is faster by hand (a new typedef with shifted offsets, then the family's bodies copied with the type names swapped).
* **b141, b150** (`fxdouble_path_single.h`, `src/effect/lib/double_path_single/`): b141 is the double-path effect with one stream (`fx_dp1_init`, `_step`, `_place_a`, `_draw_a`,
  `_swarm_place`: copies of z111's bodies without the `end[]` array, the stream end in `w->end`) plus a second state of two 128-mote clouds (`FxDP1bWork`:
  `fx_dp1b_init`, `_step`, `_place`; `_place` exact, `_unresolved` exact). b150 reuses the second state (`fx_dp1b_init_p1` has other values; `fx_dp1b_step` and
  `_place` come from b141 through the class registry) behind its own grid (`FxGB150Work` in `fxmote_grid128.h`: the b012 `FxGridInitWork` behind a header 0x18/0x1C bytes
  longer, 64 motes; `fx_grid_init_p8` (1 word), `fx_grid150_step`, `fx_grid150_motes_place`, `fx_grid150_sprites_draw` (host view at +0x230, `FxWaveHost230`)).
* **Scratch sizes** (coordinator's rule from run 18): a step body that hands a stack scratch to callees has a scratch at least as big as the largest view of any
  callee: `FxDP1bScratch` 0x1500, `FxGB150Scratch` 0x1FB4 (the grid views' 0x1E34 + 0x180; 0x1FC0 made the frame 0x10 too big), `FxGrid128Scratch` 0x2418,
  `FxSwirl4Scratch` 0x4B00. Every new step frame (`stwu`) equals the original's; `effect_views.py` was not run (needs a CMake build dir): the new structs hold only
  `GameTexBuf*` pointers (handles on PC) and scalars.
* **Process notes**: `try_pairs.py` rolls a failed attempt back with `git checkout` but leaves the build tree stale: run `ninja` before the next pair (stale asm made later
  pairs fail with "function missing in the compiled or target object"); a function that already carries a shared name (an earlier lane had renamed `fn_120_3914` to
  `fx_swirl2_update`) gets its default `fn_<id>_<off>` name back before the registry can rename it; `module_bodies.py --sync` hands a registered body to every module with
  the same class (b150 received two when b141 registered them); the gate of `try_pairs.py` rejects bodies whose layout differs (all six b141 retargets failed it, the
  hand-written struct copies matched at once).
* Tools (`build/b/` of this worktree, copied by the orchestrator to `build/cw/worker_tools/effect_modules/run17/`): `reg.py MOD fn:name:path...` (registry, names, sync, build and the
  masked comparison), `fdis2.py MOD FN ours|orig [from to]` (listing of one function), `mdiff.py MA FA MB FB [n]` (line diff of two m2c drafts: shows which offsets differ),
  `plan_b.py`, `pairs_*.txt`.
* Left (b-modules by missing bytes, `rankz.py b`): b110 (burst_p draw .96, five fresh), b002 (fn_init2 variants .95-.99, four fresh), b031 (path3/path2 draws .85-.98, three fresh),
  b045, b102/b107 (`fx_grid24_draw` .92), the duet family b124/b115/b126 (six shared draws), b105/b084 (all fresh).

## b043 linked, z276/z278 closer (2026-10-15, Opus lane)

**Linked: b043** (REL byte-identical, `data_check --modules` clean; 15 of 233 with z310, b037, b059, b080, b081, b114, b116, b118,
b138, b140, b142, b167-b169). The previous lane's `.init` move (inits declared after the pragma) stays; the transitional 0% of b043's
`.init` functions is gone with the link.

* `fx_grid24_draw` (b012, b033, b036, b038, b042, b043, b139; exact in all but b033, where two `lfs` displacements of the module pool
  differ): the second loop reuses `i` (a fresh `k` gives `li` for the hoisted angle base where the target copies the counter, `mr r20,r18`)
  and the angle is written **inside the progress test of the inner loop** (`a = i * 0x6580 + (i % 5) * 0x6983;` right after the `if`);
  MWCC hoists it to the outer loop, and the induction variables are then created in the target's order. In the first loop the angle
  (`acc`, `a`) comes before the colour block.
* `fx_orbs64_place_a` (z276, z278): the ring height is `lift = fx_fabs(tmp2 * tmp);` through a new `static inline f64 fx_fabs(f64)` in `fxlib.h`:
  the inline's return value is its own double temporary, so the target rounds from a scratch register (`fabs f0,f0; frsp f28,f0`) where
  `h = (f32)__fabs(...)` rounds in place (`fabs f28,f0; frsp f28,f28`); a block-scope `f64 d = __fabs(...); h = d;` compiles the same.
  Plus the call-first product through the reused `k` (`k = fn_800A99F4(a); k = k * r; cx = w->r1c + k;`) and a declaration order.
* `fx_orbs64_draw_b` (z276, z278): the target loads the cell's `u`/`v` alone with `lhax` (index `idx * 2 + 0x9C4`) and again, for the
  `u + du` / `v + dv` sums, from a shared `w + idx * 2` base; ours shared one base for all eight loads and lost four instructions. The
  original has **no index local**: every access is written `w->cells2.u[i % w->ncell2]` (`FX_MOD`); the `divw` is still computed once,
  but the address trees differ and the lone loads keep their own form. Pointer forms, casts, `s16*` views and a second index local all
  compile like the local `idx`. The same split (lone `lhax`, sums from a base) is in the target of `fx_swarm128_draw` (and its funnel
  copies) and `fx_grid4x96_draw` (ten and seven words short there); try the inline index on them (those bodies have other differences:
  a grid4x96 trial went 435 -> 400 only and was not kept).
* `fx_collect_targets_v` (z163, z181, z271, z276, z278, z298): the parameter is `void* arg` copied into `FxTargets* w` (the `_unresolved`
  lever): the target's pool `lis` then gets r4 and is scheduled into the prologue (17 -> 4 words). Left: the first loop's pointer in r30
  instead of r31 (declaration orders, block-scope pointers, `q = arg`, loop forms, counter placements and 10-statement store orders all
  tried). The other `fx_collect_targets*` bodies (about 30 modules) show the same masked words and probably take the same `void*` lever.

* `fx_init_tex23` (z163, z181, z276, z278) and `fx_init_tex23_p1` (z271): the target returns `mr r3,r10` (a copy of the zero register
  of the field stores) on the texture-found path where every plain form gives `li r3,0` (`r = 0` at several places, a zero local used by
  all stores, returning a zeroed field, ternaries, early returns, a `void*` parameter). It ends with `return fx_tex_status(s->tex);`,
  a `static inline` helper in `fxlib.h` (`s32 r = 5; if (t != NULL) r = 0; return r;`): the inlined result variable is a temporary of its
  own and takes the caller's zero as a copy. Same lever as `fx_fabs`.

Left in z276/z278 (both stay unlinked): only `fx_collect_targets_v`, 2 register words (above). **Solved and linked the same day: see "z276/z278 linked, `fx_collect_targets*` exact" below.** Every other function of both modules is
exact (the `desc_tpl` relocation name of `fx_orbs64_update` is 100% in objdiff, as in the linked swirl modules).

Tools (`build/cw/worker_tools/effect_modules/link3/`): `rhc.py SPEC [--exhaustive] [--iters=N] [--seed=S] [--start=name:i]` (parallel
random hill climb, or the exhaustive product, over text variants of one `.inc` compiled inside its module: a SPEC gives MOD, FN, INC, a
block of lines to permute (`DECLS`) and `CHOICES` of replacement lists or callables; it writes `SPEC.best.inc`; note that the random
climb may switch a `--start` choice back), `apply1.py SPEC name:i ...`, `ordtry.py` (score given line orders), `multi.py FUNC MOD...`,
`odis.py MOD FUNC`, the `s_*.py` specs of this lane; `fsc.py` (from `link1`) gained `score_obj`.

## z276/z278 linked, `fx_collect_targets*` exact (2026-10-15, Opus lane)

**Linked: z276, z278** (REL byte-identical, `data_check --modules` clean; 17 of 233 with z310, b037, b043, b059, b080, b081, b114,
b116, b118, b138, b140, b142, b167-b169). **All 19 `fx_collect_targets*` bodies exact in all their 36 instances** (z009, z010, z030,
z034, z037, z039, z042, z047, z048, z064, z068, z069, z071, z075, z097, z110, z111, z121, z132, z149, z150, z151, z154, z163, z181,
z257, z261, z267, z269, z270, z271, z273, z276, z278, z298, z299; fuzzy 36 rose, all to 100%, 0 dropped; WARNs unchanged at 109).
None of the other 34 modules is near linking (8 or more non-exact functions each).

* **Lever: index the arrays, don't walk a pointer.** The target's `stwu r3,4(r31)` (first mask) and `stw r3,0x1C(r31); addi r31,r31,4`
  (second mask, third loop) look like a user pointer (`*++q = ...`, `q[7] = ...; q++`), and the earlier C wrote them that way. The
  original indexes the arrays: `i = 0; while (fn_800AE47C(&mask_a, &side, &mon) != 0) { w->a[i] = fn_800AE52C(side, mon); i++; }`, the
  same with `j` and `w->b[j]` (then `w->nb = j;`), and `for (j = 0; j < w->nb; j++) fn_80095844(w->b[j], 0, 1);`. MWCC strength-reduces
  each index into a pointer induction variable (base `w`, the `+4`/`+0x1C` folded into the displacement, the update form `stwu` where the
  store comes first) and drops the dead `i`; those compiler-made variables take r31 in every loop, where the first loop's user pointer
  took r30 (the `void*` lever had left 2 register words in `fx_collect_targets_v`; this one closes them, and the other variants
  go from 11 differing words to 0 with both levers). The loop counter of the first loop
  is not stored anywhere in the original.
* **`void* arg` copied into `FxTargets* w`** (the `_unresolved` lever, already in `fx_collect_targets_v`) is needed in all variants: with
  the indexed loops but a typed parameter every variant stays at 9 words (the pool `lis` is not scheduled into the prologue). The callers
  keep their `(FxTargets*)ctl` casts.
* **No prototypes in `fxlib.h` any more** for `fx_collect_targets`, `fx_collect_targets_v` and `fx_init_tex23`: a static function stays
  in the section of its first declaration, so a linked module needs its `.init` bodies declared after the pragma. Every includer defines
  the collect bodies before their callers; z276/z278 declare `fx_init_tex23` after the pragma, z163/z181 define it before `_unresolved`.
* **z276/z278 `.rodata`**: besides the code, two pool pieces were missing (0x30 bytes before `_unresolved`'s 65536.0): the pool-prefix
  family's template block `00FF00FF 0 0 0 0 0.1 0` (the unused `GXColor col`, `Vec pos`, `Vec up` at the top of `orb64_unresolved.inc`,
  as in the other `_unresolved` skeletons, "Swirl family pool and polishing") and the five literals `2.0, -100.0, 320.0, 240.0, 16384.0`
  that no function of either module loads and that no other module has: a stripped body between `fx_orbs64_draw_b` and the entry points,
  restored by the stand-in `lib/orb64/fx_orb64_dead.inc` (fakematch class, `docs/hard-functions.md`). The `.init` pragma goes before the
  prolog include as in b043.
* Tools (`build/link3/` of the worktree, copied to `build/cw/worker_tools/effect_modules/link4/`): `ctall.py [--apply] [--force] [NAME...]`
  (rewrites every `fx_collect_targets*` body to the indexed form, with the typed or the `void*` parameter, and scores each in all its
  modules), `litfind.py HEXWORD...` (original functions whose referenced `.rodata` symbols hold the given words), `near.py REPORT N`
  (unlinked modules with at most N non-exact functions), `fuzzcmp.py OLD NEW` (fuzzy rises and drops between two reports), `v_idx.py`
  (score one body text from stdin).

## b143, b131, z098 lane (2026-10-15, Opus)

No module linked; one shared body made exact, the three blockers much closer (fuzzy 15 rose, 4 to 100%, 0 dropped; WARNs
unchanged at 109; `233 files OK`, `main.dol: OK`; the three modules' data clean).

* **`fx_twists_step` exact** (b131, z098): one block per corner, each with its own uv template, and the v written into it in the
  block: `{ GfxUV uv = { 1.0f, 0.0f }; uv.v = 1.0f + step * (f32)(j - 1); q.q.v[1].uv = uv; }` (four blocks, no `a`/`b` locals).
  Four templates at the top of the loop block (`GfxUV t0..t3`) gave the u-words of all four registers before the v-words; the
  blocks interleave them like the target (24 words to 0). Sibling `fx_rings_step` (b166, 97%) has the same template block: try it there.
* **`fx_loops_step`** (b143, b161, b166): 29 -> 18 words. The FPR side is exact: the cos/sin results go through a named temporary
  (`t = cos(ang); ox = lp->rx * t;` x4) and the floats are declared `ox, oy, pox, pix, poy, piy, rate, ix, iy, ang, t`. The direct form
  `ox = lp->rx * (f32)cos(ang)` made the divisor 180.0 the first-coloured constant (f31) in every declaration, angle, store and scope
  form; in a toy, removing the four initial `cos(0.0)` calls *and* the `__cvt_fp2unsigned` call restored the target's order, i.e. it is
  the degree/simplify-sweep order, not the expression. Left: the pool base takes r31 and `n`/the `0x4330` word r30 (target swapped;
  in the target the `0x4330` node is coloured before the pool base, as in `fx_twists_step` where `step`'s conversion creates it in
  the outer body). Robust to all 120 int declaration orders, block scope, `rate = 90.0f; rate = rate / n;`, `prio` locals, segs
  forms, extra loop temps (diagnostic). `fx_discs_step` (exact) gets the same order only through its third quad's `prio` logic.
* **z098 `_unresolved`**: 800 -> 272 words (of 1142). The kite loop counter is signed (`i` reused; the target's `cmpwi`/`xoris`
  conversion), the light step takes the caller's colour (`light_step_c.inc`, `GXColor col;` among the locals, as in b059: the
  original's `col` sits above both `fx_sqrtf` temporaries), `w->ang_b += 6.28318548f;`, `(w->ang_b - w->ang_a) / 32.0f`,
  `a.y += 2.0f;` (operand orders), chained twist stores (`drx = dry = 0.0f; phase = dphase = 0.0f; len = 2.0f;`). Left: (1) the
  colour statics: writable statics (`#pragma section data_type ".rodata" ".rodata"`) take it to **91 words**, but the pragma also
  moves the kite `switch`'s jump table from `.data` (where the original has it) to `.rodata`, so it is not applied (a reset pragma is
  ignored inside a function and a reset at the end of the file changes nothing: the table is placed when the function is compiled);
  (2) the frame is 0x10 smaller: the original's conversion temporaries start at sp+0x78, ours at 0x60 (an unaccessed 24-28 byte object
  between `b` and the temporaries: unused locals, dead stores, dead conversions and dead inline-helper arrays all vanish; only a
  *used* inline-helper `Vec t[2]` reproduced the frame); (3) case 0x2A colours `dy, dx*dx+dz*dz, dx, dz` as f31, f30, f29, f28 (ours
  the sum first), robust to declaration order.
* **b131 `_unresolved`**: 523 -> 144 words (of 822); with the writable-colour pragma (no jump table here: the frame `switch` is a
  compare chain) **27 words**, all registers, but the pragma makes `equiv_check` WARN on the non-exact function (total 110), so the
  committed version keeps `const` colours. Levers: the arch's parameter block holds the output pointer (`struct { s32 n; f32 amp, a0,
  da; Vec a, b; Vec* pp; } hx;`, `hx.pp = w->path`: the target reloads n/amp/a0/da from the frame every iteration and keeps `pp` in the
  block); the arch code itself inline in `_unresolved` (`pp = hx.pp; *pp = hx.a; pp++;` then `PSMTXMultVec(m, &lp, pp); pp->x +=
  hx.a.x; ... pp++;`, `dy = mag / (f32)hx.n;` and `stepdeg` before the square root); the rotation part as a `static inline void
  fx_aim_mtx(Mtx m, Vec* d)` (its `rv` and square-root temporary below the light block's `desc`, as in the target frame); `void* arg`
  copied into `B131Work* w` first; the twist spawn indexes `w->twists[slot]` and `w->path[idx]` (no `FxTwist* tw`, no `pp`), with the
  y difference in `dy` before the square root; the tails loop counts with `idx` (`delay = idx`) and the debris loop's slot is `tick`
  (both reused locals). Left (with the pragma): the arch loop's `k` and pointer take r26/r30 where the target has r30/r26 (pointer forms,
  block scope, declaration order, roles tried), and the twist spawn's `idx` and the find-free pointer swap r4/r5.
* Tools (worktree `build/vt/`): `vt.py` (score a body variant inside its module, or a whole module variant with `INC = None`),
  `try.py SPEC [-d NAME [-w]]` (parallel variants of a spec, optional register signature), `rs.py SPEC N SEED` (random permutations of
  line blocks plus choices), `show.py MOD FUNC SRC [S E]` (side-by-side), `toy/gen*.py` (constant-colouring toys).

## Findings of the nineteenth C run (2026-10-15)

z-modules only (run 17 did the b-modules; z276/z278 and b043 belong to another lane). Completed **z030, z075, z150 (the three-effect family)** in C: 162 of 233
modules have C for every function (+3). All three modules' `.rodata` is identical to the original. Fuzzy: 0 dropped against the start build, 63 functions rose,
`equiv_check` WARNs unchanged at 111 (it found one wrong constant in `fx_band2d_place`, fixed: `modcmp -m` masks pool displacements, so a pool constant read as 2.0 instead of
4.0 shows only in `equiv_check`), `233 files OK`, `main.dol: OK`. A native x64 `clang -fsyntax-only` of the three wrappers (TARGET_PC, effect prelude,
`-Werror=implicit-function-declaration`) is clean (`build/pcchk.py` of the worktree).

### The three-effect family (z030, z075, z150; `include/effect/lib/fxorb_rings.h`, `src/effect/lib/orb_rings/`)
* 14 bodies shared by the three modules (identical code): `fx_z30_init_a`/`_init_b` (start states), `fx_z30_update_a`/`_update_b` (the two effects' frame bodies), `fx_band2d_place`,
  `fx_band2e_place` (**`fx_band2c_place` is an existing different body of b048, hence `e`**), `fx_band2f_draw`, `fx_band3_draw` (the ring between the two circles),
  `fx_rings3_place`/`_draw` (three rings of 16 points), `fx_orbs16_place`, `fx_orbs48_place`, `fx_orbs64_place_c`, `fx_orbs64_place_d`, and the entry function template
  `z30_unresolved.inc` (parameters `Z30_NOMEAN`, `Z30_COLLECT` and the seven frame constants `Z30_F_*`; z030 uses the defaults). `fxorb_rings.h` holds the work-area types of the two
  update bodies (`_unresolved` reads their stages) and the prototypes, with file-scope struct tags, so any include order compiles on clang.
* **Exact** (masked): `fx_z30_update_a`, `fx_z30_update_b`, `fx_z30_init_a`, `fx_z30_init_b`, `fx_band2d_place`, `fx_band2e_place`, `fx_band2f_draw`, `fx_orbs16_place`, `fx_orbs48_place`,
  `fx_orbs64_place_c`, `fx_orbs64_place_d`, `_unresolved` of all three modules. **Not exact**: `fx_rings3_place` (257 words: callee-saved register numbering, one word shorter;
  the target keeps `i`, `j = 7` and `a = i * 0x3268` as three loop variables and shares `ph * 0x7358`, `ph * 0x9358`, `(j + 7) * 0x6865`, `(j + 7) * 0x4635` across the three ring
  blocks; ours shares them too but colours the registers in another order; 720 declaration orders did not help), `fx_rings3_draw` (40 words, register colouring only),
  `fx_band3_draw` (63 words: the live pass is exact, the dead second pass differs in registers).
* **Levers found**: (1) an init body's loops use `u32 i` and `((s32)(i * -16384)) / n`, which compiles unrolled by 8 like the orbs64 inits; whether a later loop that fills another
  table needs another loop variable depends on the body (`fx_z30_init_a`: `i` then `j`; `fx_z30_init_b`: `i` three times: try all assignments, 9 compiles); the chained byte stores
  `w->c[3] = w->c[4]` read the byte back, so write `w->c[4] = 0xFF; w->c[3] = w->c[4];` (a chained assignment gives another shape). (2) The three-ring draw is `fx_orbs3_draw`
  per ring: colours through `u8 cr, cg, cb, al` locals loaded first, the scale in a local `sz`, `FxProjSlot vpx` (not a bare `Vec`) for the projected point (it moves the frame by
  the slot's 20 bytes), `GfxPrim p2` without pad, `acc = 0x41680; acc += 0x9580` and `j = 7; j++` as separate induction variables. (3) `static const HSD_LightPointDesc desc_tpl = {...};
  desc = desc_tpl;` as in `fx_arc_step`; the colour is stored `r, g, b, a = 0xFF` (alpha last in the source: the scheduler moves the `stb`). (4) A scratch struct's size comes from the
  frame: `frame - saved registers - 0x18`; a callee's view may reach past it into frame padding on the console, so under `TARGET_PC` the second effect's scratch is padded to 0x1138
  (its callees reach 0x1118). (5) A leftover first call `fn_800A99F4(ang);` with its result unused stays in `fx_rings3_place` (the call is not elided). (6) `fx_band3_draw` keeps a
  never-taken second pass: the target tests `li r0,0; cmpwi r0,2`, which `j = 0;` right before `if (j < 2)` reproduces (initialised at the declaration, `j` lives in a callee-saved register).
  (7) Ordering `mulli`s: `a = ph * 0x4358 + (j + 7) * 0x6635` has to come before the sine argument expression in the source. (8) Call-first products: `v = fn(x); y = v * k;`.
* **Pool order**: the target's pool is init_a, update_a's light template, the band and ring literals, init_b, update_b's template, `fx_orbs_place_b`, then `_unresolved` and
  **`fx_dual128_init` last** (its 20.0 ends the pool). Source order: library bodies in address order, but `fx_dual128_init` after `_unresolved`, plus the existing stand-in
  `funnel/fx_fnp_dead_c.inc` (literals 0.8 and 12; reused, not new) before `fx_orbs_step`. **z075 shows init_b before update_a in `.text`** but its pool needs init_b after update_a; the
  source puts init_b after `fx_swarm128f_draw_r2` (as z030 and z150 have it), so z075's `.text` order differs from the original: look at this before linking z075.
* `fx_collect_targets_n2_r2`, `_n_r2`, `_n2_r3` take an unused second parameter (`s32 cmd`): the entry function passes `(ctl, cmd)` to them.
* Behaviour notes (game): the second effect's `phase` is the controller's target count (`ctl->nb`); both effects' lights fade in until the stage reaches 0xFFFF, then out; the 48-orb swarm ends
  the effect when its time is up (`stage = 0xFFFF`, `running = 0`).
* Tools (`build/` of the worktree; copies listed in the report): `spread.py SRC DST...` (registers every C body of SRC in the DST modules by class; needs `build/bodies.tsv` from
  `module_bodies.py --tsv`), `mc.sh MODULE FUNC` (rebuild the module object, masked diff of one function), `callg.py MODULE` (calls per function), `pcchk.py MODULE...` (x64 clang syntax check
  of a module wrapper). `effect_modules/fx.py` said `-inline auto`: every score from `permdecl.py`/`declhc.py` before this run was for another inline mode (fixed to `noauto` in the worktree copy;
  the main checkout's copy still has `auto`).

### Left for the next run
z061 (wave family), z298, z273/z261, z269, z088, z009, z008, z271, z121, z175, z168 (`build/zplan.py`): none shares a body class with the finished modules; z061 has seven near siblings at
0.85-0.97 and three hard bodies. `fx_rings3_place`, `fx_rings3_draw`, `fx_band3_draw` (z030, z075, z150) are the closest to exact: a register-colouring search over the loop variables and the
shared temporaries.

## Findings of the twentieth C run (2026-10-15, b-modules)

Completed **b002, b009 and b079** in C (170 of 233 modules now have C for every function; functions without C 699 -> 673; `233 files OK`, `main.dol: OK`;
`equiv_check` WARNs unchanged at 109, the three modules have 0 WARN and 0 MISSING; `pcchk.py` clean for all three). No shared body was changed: every new body has its own
file and name (see "Hazard" below), so no other module's code moved and no fuzzy value can have dropped. Stand-ins: none. `.rodata` of the three modules is still short (b002
0x104 against 0x100 long, b009/b079 0xA8 against 0xC4: a 0x1C-byte block of unused initialised locals is missing, as in the pool-prefix family's `_unresolved`), so none can link yet.

### b002: the path funnel (`src/effect/lib/funnel/*_r1`, `fx_fn_update_r1`, `fn2_unresolved.inc`)
b002 is the b000 funnel with the first part following a path of three points and the pieces of b130's funnel-and-flare family. All 30 functions have C; 12 are exact in
the masked comparison (pool displacements only).
* **Sibling retargets, hand-fixed** (the generated `.inc` used the donor's types because they live in headers; every offset was remapped by hand):
  `fx_fn_init2_r1` / `fx_fn_init2b_r1` (`retarget.py --near`, exact except the pool), `fx_fnhelix_draw_n5` (`--near`), `fx_fn_init1_r1` (retarget plus two stores `k60 = 0; k64 = 3`
  and a constant 24 -> 40), `fx_fnfl_rings_draw_r1` (own work type `FxFnRingsDrawWork_r1`: the `k` pair sits at 0xC4, the bias is `(s32)k[j][1] * 2`; **exact** after `declhc`).
* **`fx_fn_update_r1` (0x950, masked exact)** = `fx_fn_update` with a loop over the path points (`n` at +0x64, points at +0x68, every later member 0x2C higher; generator
  `build/gen_upd1.py` shifts the struct and wraps the aim/matrix/draw block in `for (w->j = 0; w->j < w->n; w->j++)`). Levers: the stack slots follow the size-class rule
  (`desc`, `pb`, `pa`, `d`, `rot`, then `Mtx m4, m3, m1, m2`, then `col`: reverse of the original's ascending addresses); `FxFnUpdbScratch* sp = &sc;` (the scratch address in
  a callee-saved register) and a scratch sized for the frame (`pad10[0x14B4]`, 0x14D4 under `TARGET_PC` for the callees' views); **the stage tests with a constant of 0xFFFE/0xFFFF/0xFFFD
  are written constant first (`0xFFFE <= w->stage`)**, which gives `cmpw rConst, rStage; bgt` (the plain form gives `cmpw rStage, rConst; blt`).
* **`fx_fn_update2_r1` (0x70C, 17 masked words)**: `fx_fn_update2` with `j`, `pt[3]` inserted at +0x14 (0x28 bytes, later members shifted: generator-style struct copy) and the
  first part running three times before stage 2 (once per point). Levers: `FxFnOrbScratch_r1* sp = &sc;`, `fin` assigned **after** the `fn_800A1998()` call, `done` assigned
  just before its loop, `w->org8[i] = ctl->dst` (not the work copy), scratch of 0x2CE0 bytes (frame 0x2D00; under `TARGET_PC` 0x2CF8). What stays: the `stage >= 2` block of `t7c`
  loads its three constants (0xFFFF, 0x4000, 0) before the compare in the original (same in `fx_fn_update2`; ternary, local copy and `else if` forms did not move it).
* **`fn2_unresolved.inc`**: `fn_unresolved.inc` with `fx_set_target_joints3(0x30, 0x38, 0x42, 1)`, the three path-point asks (`fn_800ACE40(src_model, 0..2, &t->pts[0..2])`, for the
  second part `&t2->pt[]`) before each update while the first part's stage is below 0xFFFE, and the frames 0x14/0x1E/0x31/0x37/0x8C/0x96/0xA0/0xAA/0xAF/0xC8. **Exact at the first compile.**
* **Finding for the funnel family (b000, b162, b163, b172, b173, b181, b182):** the same levers should lift the shared `fx_fn_update2` (frame 0x2D20 instead of 0x2D00: its scratch is 0x20
  bytes too big; `sp = &sc`; `fin` after the call; `done` late) and `fx_fn_update` (stack order, `sp`, constant-first stage tests) from about 123 differing words to about 17 each in 7 modules. Not
  done here because the rule is never to rewrite a shared `.inc`; the generated `fx_fn_update_r1`/`fx_fn_update2_r1` show the exact edits. (The shared `fx_model8_mtx` has the same Mtx
  declaration order as `fx_model8_mtx_r8`: `m4, m3, m1, m2`.)
* The shared `fx_swarm40_draw_r1`, `fx_orbit64_place_r1`, `fx_orbit64_draw_r1`, `fx_swarm128f_draw_r1` of b002 are size-wrong (0x4E4 against 0x514, 0x398/0x390, 0x3B0/0x3BC, 0x404/0x42C); they
  have C and no equivalence WARN, but are not the original's shape (leftover of an earlier near-sibling run).

### b009 and b079: the screen ribbon (`src/effect/lib/screen_ribbon`, `mb/*_r1`, `fxscreen_ribbon.h`, `fxmb2.h`)
b079 uses the same bodies at other offsets (the class registry hands them out), plus `fx_scr9_init_p1`. b009 has 15 functions, b079 15, all with C.
* **`fx_scr9_init` (exact)**, **`_unresolved` (exact, template `scr9_unresolved.inc`, parameters `SC9_INIT`, `SC9_INIT_CHECK`, `SC9_JOINT`, `SC9_CLOSE_STOPS`, `SC9_T_*`, `SC9_END`)**,
  `fx_mb_draw_r1` (exact), `fx_model8_mtx_r8` and `fx_model8_draw_r4` (exact), `fx_mb_place_r1` (20 register words), `fx_scr9_step` (75), `fx_scr9_place` (49), `fx_scr9_draw` (130).
* The model is the b032 family's (eight model shells, a 16-ring shell, 128 trail motes) with a screen-space ribbon of 3 x 33 points instead of the big grid: `fx_scr9_place` builds the base points
  (x = -320, 0, 320; y from 240 down by 480/32 per row; z = -633) and two jittered copies (10 units times a sine; outer columns in y, first and last rows in x, the rest in both; the second
  copy a quarter turn ahead), `fx_scr9_draw` draws two columns of 32 quads (the second layer's quad is filled in and never drawn, depth key 0).
* **Levers:** (1) a stage test `w->stage == 0xFFFF` on an `s32` compiles to `addis r0,r3,0; cmplwi r0,0xffff` when the stage is already in r3 (m2c shows it as `(u32) x == -1U`, which is wrong:
  the fade-out runs at stage 0xFFFF, not -1). (2) `_unresolved`: `ret = init(); if (ret == 0) {...; ret = 0;} return ret;` avoids the extra `b` that `return 0; ... return ret;` leaves (the
  variant search of `build/vtry.py` found it: 31 -> 0 words). (3) Two names for the two counters of `fx_scr9_step` (`finished`, `cnt`) did not reproduce the original's registers. (4) `fx_mb_place_r1`
  takes a third (unused) scratch parameter because the step passes it; `ph = w->spin * w->frame` goes through a separate `tmpph` assigned before the loops (20 words, from 39).
* **Unexplained stack hole:** in `fx_scr9_draw` the original has 24 bytes (0x18..0x30) between the dead prim and `corners[4]`; no construct tried reproduced it (an unused `FxProjSlot24`
  is dropped by the compiler). The frame is 0x170 against 0x180 and every offset above is 0x18 lower; the draw is otherwise instruction for instruction.
* `fx_mb_draw_r1`: the original's ring 0 uses `ramp[ring]` for the second vertex (the shared `fx_mb_draw` has `ramp[ring + 1]` there); `FxProjSlot24 tmp` (not `FxProjSlot`).

### Hazard found (and fixed in this run)
`reg.py`/`retarget.py` write the new body to the file name they are given; I passed `fx_model8_mtx_r1.inc` / `fx_model8_draw_r1.inc`, which already existed (b002, b023, z088 use them), and overwrote
them: b023 stopped compiling and b002/z088 silently got the wrong code. Restored from `b6eb6116`, the b009 bodies renamed `fx_model8_mtx_r8` / `fx_model8_draw_r4`. **Always `ls src/effect/lib/*/<name>.inc`
(and `grep <name> config/GYFEA4/effect_names.txt`) before registering a retarget under a numbered suffix.** `module_bodies.py --sync` also rewrites z088 and z269 on every call (already
registered bodies): `git checkout` them; `patch_init.py` fails with "typedef not found" for bodies whose work type is in a header (copy the `.inc` and edit the constants by hand, as for `fx_scr9_init_p1`).

### Tools (`build/` of this worktree; the orchestrator copies them)
`vtry.py MODULE FUNC INC VARIANTS.py [--apply NAME]` (text variants of an `.inc` scored with `fx.py`, file restored), `perm.py MODULE FUNC INC FIRST LAST` (all permutations of a line range, best written
back), `gen_upd1.py`, `gen_mbdraw.py`, `gen_m8draw.py` (transform a donor `.inc` into a shifted-offset variant), `pairs_*.txt`. The cheap triage for the next lane: `retarget.py A fa B fb x y --dry | head -3` prints
"lines A B unaligned N" for a candidate pair; N below about 6% of the lines is a retarget, N above 25% is a rewrite.

### Left for the next run (dry-run "unaligned" counts against the closest donor)
b031: 74C (init, 65/231), C94 (update, 149/250), 18C4 (place_bc, 175/196), 1D08 (draw_bc, 329/394), 1410 (`fx_path3_draw_a` copy: types only, same size, needs a work-area struct with the head cut by 0x78/0x90 bytes),
U; b110: all seven are the burst family's part P with 128 motes and a combined work area (init 638 sets P and the second part together); the triple b078/b106/b164 and the pair b132/b129
share their missing bodies (one set of hand-written bodies completes several modules), as do b124/b115/b126 (duet) with 9 fresh bodies each.

## Small fixes: `.rodata` of seven complete modules identical (2026-10-16)

`.rodata` of **b002, b009, b079, b117, b136, b141 and b150** is now identical to the original (`data_check --modules` clean, word diff
equal); fuzzy 40 rose in these modules (16 to 100%), 0 dropped; `equiv_check` WARNs unchanged at 109. None links yet: each still has
non-exact functions (b002 16, b009/b079 5 each, b117 3, b136 7, b141 7, b150 6). Every fix follows the known pool rules:

* **The module's own inits are compiled after `_unresolved`** (their new literals end the pool); the first literals after the pool prefix
  belong to a library start state. Moved after `_unresolved` (with a prototype before it): b002 `fx_fn_init2_r1`/`fx_fn_init2b_r1`
  (`fn2_unresolved.inc` declares them with `struct` tags), b079 `fx_scr9_init_p1`, b117 `fx_swirl_init_p4`, b136 `fx_motes256_init_p3`
  (its work type is now in `init/fx_motes256_work.inc`, guarded), b141 `fx_dp1b_init`, b150 `fx_grid_init_p8` and `fx_dp1b_init_p1`.
  Where the module's own init equals the library default (b002 `fx_fn_init1_r1`, b009 `fx_scr9_init`, b136 `fx_grid_init_p7`, b141
  `fx_dp1_init`), the init stays at the top: the pool is the same either way (the `.text` order is the link lane's business; b117's
  `fx_swirl2_init_p1` sits in `.init` at 0xA80 but its literals come before `_unresolved`'s, as in b118).
* **Real library bodies included but not called:** b079 includes `fx_scr9_init.inc` (b009's start, 40/35) at the top, b150 includes
  `grid128/fx_grid_init_p7.inc` (b136's start: 16, 2, 48, 32, 10, 12, 4; b150's own `fx_grid_init_p8` has 8 where the pool has 2).
* **New stand-ins** (rows in `hard-functions.md`): `funnel/fx_fn_dead_b.inc` (1.05, 24, 16, 40, 60, 1.3, 0.7, 32, 8, 48 after
  `fx_funnel_mesh_r1`; the same store order also explains b000/b172/b173's run 1.05, 16, 40, ..., so the funnel lane can include it there),
  `swirl/fx_swirl4_init_dead.inc` (b117: the swirl run with the extra float's 8 early), `init/fx_motes256_init_dead.inc` (b136: 24, 20 before
  the cloud's step), `dpath1/fx_dp1b_init_dead.inc` (b141/b150: 24, 0.8, 128, 64, 8, 3 before `fx_dp1b_step`).
* **b009/b079:** the 0x1C block is the three unused initialised locals (`col`, `pos`, `up`) at the top of `_unresolved`
  (`scr9/scr9_unresolved.inc`), as in the pool-prefix family. The other difference (240 and 1/32 before 10 and -320) was
  `fx_scr9_place`: `(480.0f * (f32)i) / 32.0f` and `(640.0f * (f32)j) / 2.0f` instead of `* 0.03125f` / `* 0.5f` give the original's
  literal order and 11 fewer differing words (47 -> 36). A multiply by a reciprocal constant written as such enters the pool where the
  hoisted loop-invariant expression lands; the division form enters it in source order.
* **b002's 4 extra bytes** (0x104 against 0x100): our pool had the init run first, which moved the zero padding word before the 8-byte
  `0x4330` double; with the inits after `_unresolved` and the stand-in the pool is identical. b000, b172 and b173 show the same +4
  (`data_check` SIZE); the stand-in and the init move should fix them too (not touched: another lane owns `fx_fn_update`).
* `effect.c` (main.dol): its two swapped literal pairs came from the argument order of the number helpers; `BATTLE_NUM_C`/`_A` (float-first
  console prototypes, the real order under `TARGET_PC`, like `HUD_TEXT`) make its `.rodata` identical.
* Tools in `build/cw/worker_tools/small_fixes/`: `rodiff2.py` (word diff of one section of two objects), `vro.py` (variant runner that also
  reports whether the module's `.rodata` is identical), `secsizes.py` (raw section sizes), `fuzzcmp.py` (per-function fuzzy changes between two
  reports), `floatfirst.py` (call-argument reorderer).

## Funnel family polishing (2026-10-16, Opus lane): b000, b162, b163, b172, b173, b181, b182

All seven modules are now exact except three shared bodies (`fx_funnel_rings2` 8 masked words, `fx_funnel_helix2` 41, `fx_orbit64_place`
108); their `.rodata` is identical (`data_check --modules` clean). None links yet: those three bodies are the only blockers of all seven.
Exact effect functions 3,961 -> 4,092 against the start of the lane (this includes the small-fixes merge); fuzzy 0 dropped; `equiv_check`
WARNs unchanged at 109; `effect_views.py` 259 views, 0 disagree, 0 oversize (the `fx_fn_update` oversize view is gone).

Made exact in every includer (masked words before): `fx_fn_update` 412, `fx_fn_update2` 69 (and b002's `fx_fn_update2_r1`), `fx_fnmodel8_mtx` 26,
`fx_funnel_lattice` 29, `fx_funnel_orbs` 32, `fx_funnel_orbs40` 50, `fx_fnline_draw` 127, `fx_fnhelix_draw` 123, `fx_fnband_draw` 261,
`fx_swarm40_draw` 223, `fx_swarm128f_draw` 218, `fx_orbit64_draw` 162, the module inits `fx_fn_init2b`/`2c`/`2d`/`2d_p1`/`2d_p2` (about 200 each)
and `fx_fn_init1_p3`..`p6` (52 each).

* **`fx_fn_update` / `fx_fn_update2`:** the run-20 levers (size-class stack order `desc, dst_pt, src_pt, aim, rot, srt_mtx, view_mtx, local_mtx, rot_mtx, col`; `sp = &sc`; constant-first
  0xFFFE/0xFFFF/0xFFFD tests; console scratch 0x14B4 / 0x2CE0 with the bigger callee size under `TARGET_PC`; `fin` after the `fn_800A1998()` call,
  `done` just before its loop). The shared `fx_fn_update2` keeps `w->org8[i] = w->dst` (only b002's copy reads `ctl->dst`). The `t7c` block's
  constants (0x4000, 0xFFFF, 0), which the original loads above the `stage >= 2` test, come from a one-pass loop around the block
  (`for (i = 0; i < 1; i++)`, as in `fx_bands5_draw`: a loop preheader). Ternary, local-copy, `else if` and `static inline` helper forms did not move them.
* **`FxPrim1`, the dead prim (new type in `fxlib.h`):** the draws set up a one-vertex prim (tag 0x28, program 0x9B) that they hand to `fn_8009FAD4`
  and never draw. It is 0x28 bytes (header, colour, position, uv), and the funnel draws project their points straight into its vertex position. That
  is the FxProjSlot pattern: "pre" is the vertex colour, "post" its uv, and the 0x10-byte header sits right below. As one 40-byte object (64 class)
  it lands where the original has it; as `GfxPrim dead` plus `FxProjSlot` the pieces sort into the 16 and 32 classes and the offsets above move.
  Made `fx_fnhelix_draw` (with `Vec seg_view[2]`), `fx_fnline_draw`, `fx_swarm40_draw`, `fx_swarm128f_draw` and `fx_orbit64_draw` (with `seg_view[2]`) exact.
  Bodies whose `FxProjSlot` version already matches are equivalent layouts; others with a frame difference around the dead prim are candidates.
* **Named copies of the projected point:** `fx_swarm40_draw` keeps `c1 = dead.pos` / `c2 = dead.pos` (two `Vec`s, 16 class) and assigns the four
  vertices from them. Separate `Vec` copies passed straight to `fx_strip_quad` are folded into its argument temporaries; a `Vec pv[2]` array is not.
* **`fx_fnband_draw`:** the texture offsets are `s16` locals (`scroll_u`, `scroll_v`, `u_pos`, `v_pos`, `v_pos2`: the original `extsh`es them) and the sums use cached
  `s16 du, dv` (assigned after the `ot` call, declared before `a`) while the products read `w->du`/`w->dv` (the original reloads the field for the
  multiply and keeps the cached copy for the add).
* **`fx_fnline_draw`:** `f32 depth[9]` (the projection loop fills 8, the last segment reads `depth[8]` uninitialised, as in the original); the band
  colour chain is `switch (m) { case 0: case 1: ... case 2: case 3: ... }` (range tree); the sort key is `dp[0] = (depth[i] < depth[i + 1]) ? depth[i + 1]
  : depth[i];` (the `<` form gives `fcmpo` in the original's operand order without `cror`).
* **`fx_funnel_orbs` / `fx_funnel_orbs40`:** angle locals initialised at their declaration after `e, t, r`; `if (w->flicker && ...)` with `s->scale[e] *= 1.2f;
  s->alpha[e] *= 0.7f;`; counters updated `c, a, b`; the height inline (`fn(r) * (kh1 + kh2 * fn(c))`; orbs40 `(f32)fx_fabs(...)` inline); orbs40 tests `t <= 0` first.
* **`fx_swarm128f_draw`:** the cell index written at every use (`w->cx[FX_MOD(i, w->ncell)]`), the angle `(i * 0x1850 + (i % 3) * 0x850) + spin`, the dead prim set up before the quad.
* **`fx_orbit64_draw`:** `(f32)(s16)(k * 0x20) / 128.0f` for the texture rows, `u8` colour locals, `width` read after the `ot` call, statement order by hill climb.
* **Module inits:** `fx_fn_init2b` and its copies return a `ret` that nothing sets: the body is `fx_fn_init2` with the texture loads removed, and the
  original returns whatever r30 holds (r30 is saved but never written; the caller ignores the result). `ret = 0` under `TARGET_PC`. `fx_fn_init1_p3`..`p6`
  had wrong constants from their generation (first texture id 0x31 instead of 0x12, the six per-stage colours), found with `stconst.py`; `k90` is
  stored right after `k8c`.
* **`.rodata` (the small-fixes lane's finding, applied here):** the module's own inits come after `_unresolved` (prototypes with `struct FxFnInit1Work`/
  `FxFnInit2Work` tags before it; `fn_unresolved.inc` casts to the tags), `fx_fn_dead_b.inc` follows `fx_funnel_mesh.inc`, and the four modules with
  their own `fx_fn_init1_pN` (b162, b163, b181, b182) include the library `fx_fn_init1.inc` uncalled at the old place (its literals start the pool, as
  b009's `fx_scr9_init` does in b079). The `FxFnInit1Work` typedef is guarded so both can be included. Tail order: init2, init2b, init1.

**Left:** `fx_funnel_rings2` (8 words: `base` r18 and `j` r21 swapped; declaration order, initialiser, ternary, if/else, parameter reuse and block
scope tried); `fx_funnel_helix2` (94 -> 41: the original keeps per-helix angle copies `t1 = tilt0; t2 = turn0;` like `fx_shells2_place`, which has the
same unsolved register pattern: the original creates `a1`/`a2` before the `pts` walker; spin forms, header increments and pointer forms tried);
`fx_orbit64_place` (139 -> 108: the original spills `c1..c3` and both scratch walkers in another slot order and keeps `progress` in r17; declaration,
block-scope and statement-order searches done). Permuter candidates. b002's `_r*`/`_n*` copies can take the same levers (not touched: other lane).

Tools: `build/cw/worker_tools/fn_update/` (`pv.py`: parallel variant scorer and line hill climb through an overlay include directory, about 8
compiles/s at `-j 15`; `stk.py` stack-offset map; `stconst.py` constant-store compare; `rochk.py` `.rodata` + scores; `move_inits.py`,
`move_init1.py`, `try_orders.py`; the `v_*.py` variant files).

## Near links lane (2026-10-16, Opus): b117, b141, b150 linked

**Linked: b117, b141, b150** (REL byte-identical, `data_check --modules` clean; 20 of 233 with z310, b037, b043, b059, b080, b081,
b114, b116, b118, b138, b140, b142, b167-b169, z276, z278). Fuzzy 114 rose (56 to 100%), 0 dropped; `equiv_check` WARNs 109
(unchanged); the `.rodata`/`.data` of every other module whose shared bodies changed compile byte-identical before and after
(`near_links/rocmp.py`). Each link: `#pragma section code_type ".init"` before the prolog include (no data pragma needed), the module
inits declared after it and defined after `_unresolved`, `effect_matching`, `ldscript_template`.

* **b117**: `fx_swirl2_init_p1` (its own start state, rate 0x300) moves after `fx_swirl_init_p4` into `.init`; b118's library start
  `fx_swirl2_init.inc` (rate 0x200, same literals) is included unused at the old place for its 3.0/128.0 (the mirror image of b118).
  `_unresolved`: `Vec dir; Vec sum;` (reverse declaration order puts `sum` at sp+8). `fx_swirl_cyl_place_n1`: the progress angle
  `p = (t << 14) / 16384;` in a local before the loop, `ang = j * 0x18000;` after `q`, then `fn_800A99F4(ang / 16 + off)` (the split
  form again gives the quotient first in the `add`), the flare term `w->kx * (1.0f - cos(flare_ang))` inline. `fx_swirl_b_place_n1`:
  `q = (p << 14) / 16384;` as a local after `y`, and **`fx_fabs` for both glow terms** (`__fabs` gave the right GPRs but coloured the
  hoisted 16384/double/y/1.0 in another order; the inline wrapper's own temporary fixed all four). **Real fix:** `fx_swirl_cyl_draw_r1`'s
  work view had `k20` at 0x10 and `phase` at 0x44 (the retarget had shifted them; `FxSwirl4Work` keeps them at 0x20/0x40), so the
  cylinder texture scroll and the phase test read other fields.
* **b141** (dpath1): `fx_dp1_step`/`fx_dp1b_step` (shared with b150): `w->prog[i] += w->step * w->frame + w->rate;` and the
  constant-first stage test. `fx_dp1_place_a`: call-first radius (`swell = 1.0f - fn(..); swell *= glow_span;`), `Vec path; Vec target;`, the angle
  `i * 0x5853 + 0x5423` as a user counter `k` stepped in the loop header. `fx_dp1_draw_a`: u8 colour locals after the angle, `GfxOT* ot`
  after `i`. `fx_dp1_swarm_place`: the radius in one expression (`w->c2 + w->c3 * fn(wob_angle)`), `swell = fn(progress); swell = swell * tmp;` (call first),
  the angle updates in the order `a3, a1, a2`.
* **b150** (grid150): `fx_grid150_sprites_draw`: `FxPrim1 dead` set up first (tag before count). `fx_grid150_motes_place`: one `Vec span`
  for both differences (the original reuses it; the frame was 0x10 too big) and `q = 0x4000 - q;` before the fades. `fx_grid150_step`:
  `u32 u` for the start loop (drops the entry guard, as in `fx_grid_step`), then declaration order. `fx_grid24_draw_r2` is the exact
  library `fx_grid24_draw` body.

### Shared bodies made exact (every includer checked)

* **`fx_orbs256_draw` family (11 instances: b023, b073, b091, b093, b141 x2, b146, b147, b150, z111 x2)**: the dead prim is an
  `FxPrim1` (it was `GfxPrim` + a 0x18-byte pad + `FxProjSlot`), the angle `(i * 0x1850 + (i % 3) * 0x850) + base` with `base`
  computed right after the `ot` call, the uv quotients computed in the order v1, u0, u1, v0, tag before count_m1, the four corner
  copies first and the offsets after. **Real fix:** the `_n1`/`_n2` copies (b023, b073, b146) sort by `4 * (depth - scale)` like the
  swarms, not `4 * depth`.
* **`fx_sparks128_draw` family (8 instances)**: `FxPrim1`, tag before count_m1, the declaration order of `fx_orbs256_draw`
  (`ot, q, cr, cg, cb, ca, dead, c, zr, i, base, t, sn, cs, sz`); b027/b028/b123/b129/b132/b107 differ in pool displacements only.
* **`fx_model8_mtx` and `_r1`..`_r7` (16 instances)**: matrices declared `srt, view_mtx, billboard, roll` and `progress` before `i`, as in the exact
  `fx_fnmodel8_mtx` (exact up to pool displacements in the unlinked modules).
* **`fx_motes256b_place` (b015, b036, b136, z039)**: the two angle counters `c1`/`c2` were user variables stepped per mote; the
  original has induction variables (`t1 = i * 0x3850 + (lap * 0x3586 + base)`, `t2 = i * 0xA235 + lap * 0x1503`), the size sum
  `k34 + k38 * fn(r) + m * fn(t1)` inline, then declaration order.
* **`fx_motes256_step` (same four)**: the matrix block is the inline `fx_beam_mtx(ctl)` (its `Vec rot` then sits below the two aim
  helpers' `d`, its matrices in the original's slots), constant-first stage test, `prog += step * frame + rate`.
* **`fx_part_draw` / `_r1` (8 modules)**: 85.5% -> about 4 scheduling words (`FxPrim1`, u8 colour locals, angle form); see "Left".
* **`fx_shells2_place` and `_r1`/`_r2`**: `amax` is a byte at 0x174/0x168/0x1B4 (the original loads it with `lbz`, ours read a word:
  **real fix**, the alpha was wrong whenever the bytes after it were non-zero); `kr = 1.05f * kr;`; declaration order.
* **`fx_orbit64_place` / `_r1`** (funnel family and b002): the three per-orbit counters as `i * K` induction variables and `turn_seed` first:
  108 -> 47 register words, structure now equal (see "Left").
* **`fx_funnel_helix2`**: the radius written inline in both products (41 -> 32 words).

### b009/b079, b136, b002 (not linked)

* **b009/b079**: `fx_scr9_draw` exact: the "unexplained 24-byte hole" is the dead prim as an `FxPrim1` (40 bytes, 64 class, declared
  after `Vec p[4]`), plus u8 colour locals loaded once per layer. `fx_scr9_step`: the eight shell counters are **one loop of 8**
  (`for (i = 0; i < 8; i++)`: MWCC unrolls it by 2 and keeps `i` in a register; the two-per-iteration `i * 2` form loses it), `i`
  declared first, constant-first test, `prog128 += rate_b * frame + rate_a`. `fx_scr9_place`: the angles inline in the calls
  (`fn(u2 + ph2)`, `fn(u2 + ph2 + 0x4000)`, no `t`/`v` locals), declaration and init order by climb, `ph1` updated before `ph2`.
  `fx_mb_place_r1`: the ring radii in the division form (`(r0 * (f32)(j + 1)) / 16.0f`, no `sc`): 20 -> 6 words.
  **Only `fx_mb_place_r1` is left** (6 words: `ph` r27 against the row walker r28; `ph = tmpph` must stay after the ramp loop, a copy
  before it coalesces both into one callee-saved register; `ph` as `j * 0x2453 + tmpph` gives the same 6).
* **b136**: `fx_motes256_init_p3` exact: `int i` (`s32` keeps an entry guard, `u32` changes the alpha addressing), `w->alpha[i] = 0`,
  `return fx_tex_status(w->tex);` (the original returns the loop's zero register, `mr r3,r0`). `fx_motes128n_place` exact through
  `fx_fabs`. **Real fixes:** `fx_sprites128_draw` and `fx_grid24_draw_n1` blend their first quad with mode 2
  (`fn_8009FA6C(&q.hdr, 2)`, ours had 1). `fx_grid24_draw_n1` is now the library body with this copy's differences (`tex[1]`,
  colours `FX_DIV(col * alpha, amax)` in r, g, b order).
* **b002**: exact now: `fx_fn_init2_r1` (**real fix:** `cc38[4..6]` are 0x10, not 4), `fx_fn_init2b_r1` (uninitialised `ret` like
  `fx_fn_init2b`, `ret = 0` under `TARGET_PC`), `fx_funnel_lattice_r1`, `fx_funnel_orbs_r1`, `fx_funnel_orbs40_r1`, `fx_swarm40_draw_r1`,
  `fx_orbit64_draw_r1`, `fx_swarm128f_draw_r1` (the exact library bodies as they are), `fx_fnline_draw_n4` (library body; this copy
  sorts by `dp[0]`, the first point's depth, without the max), `fx_fnband_draw_n3` (library body; sort key `4 * depth[0]` without the
  10-unit bias), `fx_fnhelix_draw_n5` (library body plus this copy's `cnt`: one helix when `live + 1 < total`), `fx_model8_mtx_r1`.
  Left: `fx_funnel_rings2_r1` (8), `fx_shells2_place` (about 30 raw), `fx_orbit64_place_r1` (47), the funnel family's leftovers.

### Levers (new or confirmed)

* **A counter variable stepped in the loop is not the original when the original's register is an induction variable**, and the
  other way round: `fx_motes256b_place` and `fx_orbit64_place` had `i * K` where we had counters, `fx_dp1_place_a` had a counter where
  we had `i * K`. An induction variable is created where the loop body first uses it and colours below the user variables; a counter
  takes its place at its first assignment. Try both forms.
* **`fx_fabs` against `__fabs`** decides the FPR colouring of hoisted constants elsewhere in the function (`fx_swirl_b_place_n1`: four
  FPR words, nothing else moved them).
* **`FxPrim1`** explained the frames of `fx_scr9_draw`, `fx_orbs256_draw`, `fx_sparks128_draw`, `fx_grid150_sprites_draw` and
  `fx_part_draw`: try it first in any draw with `GfxPrim dead` plus `FxProjSlot` or a padded prim struct.
* **Retargeted `_r`/`_n` copies of a body made exact since**: replace the copy's body with the library body, keep its own signature
  (`near_links/rebody.py`; `rebody_try.py` keeps the result only when it scores better), then diff the rest against the original:
  sort keys, counts, blend modes and constants were the copies' real differences.
* **`stconst.py`** (`fn_update/`) found the wrong init constants of `fx_fn_init2_r1` at once; run it on every non-exact init.

### Left (permuter candidates for a night run)

* `fx_part_draw` / `_r1` (8 modules), `fx_sprites128_draw`, `fx_grid24_draw_n1` (b136): the same 4-word scheduling difference: the
  original materialises the `% 3` / `% 5` magic constant (`lis/addi r3`) before the colour loads, ours after the first one, when the
  colours go through `FX_DIV` (with plain colour loads, as in `fx_orbs256_draw`, both agree). Statement orders, types, an inline colour
  helper and the angle in a block did not move it. b136 links when these three match.
* `fx_mb_place_r1` (b009/b079 link with it).
* Funnel family: `fx_funnel_rings2` (8: `base` against `j`), `fx_funnel_helix2` (32: `tilt0`/`turn0` against the pts walker, as in
  `fx_shells2_place`), `fx_orbit64_place` (47: the parameters `w`/`s` take r30/r31 where the original has them lowest, r15/r16, with the
  spilled scratch walkers in r30/r31). b000, b162, b163, b172, b173, b181, b182 link when these match; b002 also needs `fx_shells2_place`.
* Tools: `build/cw/worker_tools/near_links/` (`combo.py`: product of text alternatives; `rhc.py`: random-restart climb over a line
  block, `--split` for declarations plus statements; `near.py`: nearest zero by single-line moves; `rebody.py`/`rebody_try.py`;
  `modstat.py`; `nearmods.py`: unlinked modules by non-exact count; `sbs.py`; `linkmod.py`: pragma, config line, `effect_matching`;
  `rocmp.py`: data sections of modules from a base tree against the worktree).

## Findings of the twenty-first C run (2026-10-16, b-modules)

Completed **b110, b129 and b132** in C (173 of 233 modules now have C for every function; functions without C 673 -> 645;
`233 files OK`, `main.dol: OK`; `equiv_check` WARNs unchanged at 109, the three modules 0 WARN, 0 MISSING; `pcchk.py` clean for
b110, b123, b129, b132; `stconst.py` finds no differing constant store). Fuzzy 6 rose (2 to 100%), 0 dropped. No stand-ins.

### b110: part P2 of the burst family (`fxburst.h` `FxBurstP2`, `src/effect/lib/burst/fx_burst_p2_*`)
Part P of the b091 family cut to 128 motes on two fixed lines plus 64 spray motes (the b004 family's small motes) in one work area
(0x1648 bytes); part Q at +0x1648 is the family's own body, no part R; `_unresolved` written in `b110.c` (one pool word off: the
module's `.rodata` is 0x20 short). Exact in the masked comparison: `fx_burst_p2_init`, `_update`, `_place`, `_motes_place`,
`_spray_draw`. `fx_burst_p2_draw` (a copy of `fx_burst_p_draw` with `l < 2` and 128 motes) stays at about 150 masked words: the target
spills `l` and the scratch row pointer and keeps `rem` in r19, ours spills `rem` (the shared `fx_burst_p_draw` of b091/b093/b147 has the
same problem, 355 words there).
* Levers: the three wobble angles of the place bodies are induction variables (`fn(i * 0x9265)`, `fn(i * 0x7863 + 0x4000)`), not
  counters (65 -> 6 words); `(f32)fx_fabs(...)` instead of `(f32)__fabs(...)` in the glow-size sum (6 -> 0 in both place bodies; the
  bare `fx_fabs` without the cast was worse); the two line starts of a restarting mote are a two-iteration loop
  `for (k = 0; k < 2; k++) w->start[k][i] = w->path[k];` that MWCC unrolls into the original's `add rX, w, off` addressing (63 -> 15
  words in the update; with the old `ang` counter replaced by `i * 0x3565` it reached 0); `q = 0x4000; w->prog64[i] -= 0x4000;` (the
  wrap reuses the loaded value); `k = w->k1614; kw = 0.2f * w->k1614;` (one load CSE'd into two registers, `fmr`); the scratch passed to
  the four callees is 0x1660 bytes (frame 0x16C0; the views use 0x165C). In the spray draw the colour of each kind is set with u8 locals
  inside each branch (not after the join), then a declaration climb gave 0.

### b129, b132: the surge family (`include/effect/lib/fxsurge.h`, `src/effect/lib/surge/`)
New family header `fxsurge.h` (`FxSurgeWork` 0x2094 bytes, `FxSurgeScratch` 0x9A18 bytes; included from `fxlib.h`); bodies
`fx_surge_init` (b132) / `fx_surge_init_p1` (b129: rad1 8, size1 4, wob1 1.5, gsize 1.4, glag 0xF00), `fx_surge_step` (both),
`fx_surge_sparks_place`, `fx_surge_streak_draw`, `fx_surge_bursts_place`, `fx_surge_bursts_draw`, `fx_surge_pulses_draw` (the last five
are shared with b123, which now misses 10 functions), and the `_unresolved` template `surge_unresolved.inc` (`SRG_INIT`, `SRG_ATT_A/B`,
`SRG_T_RUN/CLOSE/FADE`, `SRG_END`, `SRG_CLOSE_LT`): **exact at the first compile** in both modules. Masked words left: pulses draw 0,
streak draw 0, sparks place 9, bursts place 19, step 23, bursts draw 61, init 139 (r7/r8 swapped throughout: the plap temporary and the
128-loop counter).
* **Shared body changed (code-neutral):** `fx_pulses4_step` takes a third, unused `void* scratch` parameter because the surge step passes
  its scratch (r5) to it; its only includers are b123, b129, b132 and its code is unchanged (fuzzy unchanged). The step is defined
  before `fx_streak1_place`, `fx_pulses4_step` and `fx_sparks128_draw_r1`, so it declares them with file-scope `struct` tags.
* Levers: **two projected points that the original stores although nothing reads one of them are a `Vec pp[2]` array** (an array element
  store is not dropped; 300 -> 110 words in the bursts draw, and with `Vec p[2]` the streak draw's extra copy disappeared: 22 -> 9 -> 0
  after a declaration climb); `f32 z[4]` for the three depths of the pulses draw (one 16-byte slot, 271 -> 8 -> 0 after a climb); `u32 j`
  for the fully unrolled 16- and 96-element loops (no entry guard; 240 -> 23 in the step); `y = r * fn(...); ... off.y = y;` (the
  original stores the burst offset's y after x); the colour of the second ring square through u8 locals and `base = w->rspin * w->frame`
  after `ot` (110 -> 72); stack slots ordered by the size-class rule throughout (quads in the 128 class: `q, q3, qs`; `out` before `dead` in
  the 64 class).
* `.rodata`: the init's literals sit in two places in the original (12.0 ... 1.5 at 0x50-0x80 before the step's, 0.8 and 5.0 (b129 also
  1.4) after `_unresolved`'s 65536): the module init is compiled after `_unresolved` as in the pool-prefix family, and the earlier block
  belongs to a stripped library start with the same values (a `*_dead.inc` stand-in will be needed before either module can link).
* Original quirk: `fx_surge_bursts_draw` draws only the first 16 of each burst's 96 strip pairs (handbook 3.7).

### Tools (`build/run21/` of this worktree)
`missing.py [prefix]` (per incomplete module: its missing functions with the class and the other modules sharing each class; reads
`module_bodies.py --tsv build/run21/classes.tsv`), `shape.py MODULE FUNC [-v]` (registers and pool/branch displacements masked: only
structural differences), `fuzzy.py [BASE.json]` (fuzzy drops/rises against a saved report), `vtry.py` (run 20's, with a third tuple
element meaning replace-all), `rhc.py`/`pcchk.py` copies (rhc needs `build/fnu/` = `fn_update/`), variant files `v_*.py`.

### Left for the next run
* **The triple b078/b106/b164** (looked at, not started): six shared draw/place bodies (2754 0x3B0, 2B04 0x67C, 3180 0x2CC orbs 16x16
  place, 344C 0x390 orbs 16x16 draw (the `fx_orbs100_draw` shape with a blend-mode switch on +0x6C), 3EDC 0x538, 4414 0x2E8 orbs 10x10
  place), plus per module an A6C update (aim matrix like `fx_beam_mtx`, then the part's counters), an 0x858 init (it also calls
  `fx_fn_init2`/`_init2b` for a second part that nothing updates), a 0x2B0 model draw and `_unresolved` (b164: own 52C init, D80 flare
  init .89 to `fx_flare_init_p6`). z069, z121, z269 have near siblings of the same bodies (0x2CC/0x2B0/0x538 etc.).
* **b123** now misses 10 (its own 5 plus 5 shared with b128: 1A4C 0x554, 2200 0x364, 177C 0x2D0, 1FA0 0x260, 2564 0x218); writing those
  completes b128 too (plus b128's init 548, step E0C, `_unresolved`).
* z151 has near siblings of the surge bodies (2A4, 400, 570, 7E4, 650: retarget candidates from `src/effect/lib/surge/`).
* b031, b102/b107, the duet family b124/b115/b126 as in run 20's list.

## Findings of the twenty-second C run (2026-10-16, b-modules)

Completed **b078, b106 and b164** in C (176 of 233 modules now have C for every function; `233 files OK`, `main.dol: OK`;
`equiv_check` WARNs unchanged at 109: the three modules carry only the documented `fx_orbs100_draw` WARN, 0 MISSING; `pcchk.py` clean for
all three; `stconst.py` finds no differing constant store in the new inits, `_unresolved` and update). Fuzzy 3 rose (2 to 100%), 0 dropped
(no shared body was changed). No stand-ins.

### The vortex family (`include/effect/lib/fxvortex.h`, `src/effect/lib/orb/fx_vortex_*`, `fx_band32_*`, `fx_orbrings*`, `ring/fx_cyls16_draw`, `ring/fx_pairs160_draw`)
`FxVortexWork` (0x564 bytes at +0x30C) is shared by the three modules; the update is the same code in all three (it calls the model draw,
`fx_cyls16_draw`, which is the same body in all three though the class registry gave it three classes), so one `.inc` serves them.
Masked scores (registers and pool displacements only): **exact** `fx_vortex_update` (all three), `fx_band32_place`, `fx_orbrings16_place`,
`fx_orbrings10_place`, the `_unresolved` of b078 and b106 (template `orb/vortex_unresolved.inc`: `VXU_INIT`, `VXU_T1..VXU_T3`; exact at the
first compile); `fx_cyls16_draw` 1 word (`fadds` operand order of `u_left + 0.125f`), `fx_flare_init_p8` 1, `fx_vortex_init` 13 and its
`_p1`/`_p2` 12 (a `li`/`mr` CSE at the cyls loop start), b164 `_unresolved` 19 (volatile registers of the flare alpha loop),
`fx_band32_draw` 20 (the four scroll offsets' registers), `fx_orbrings16_draw` 35, `fx_pairs160_draw` 67 (see below).
* **Levers:** (1) the inner loop's angle in its own variable (`a = base + (j * 0x10000) / 16;`, `a` declared next to the outer `t`) took
  `fx_band32_place` 6 -> 0 and `fx_orbrings10_place` 15 -> 0 after a declaration climb, where `fx_orbrings16_place` wanted one variable
  for both (`shift_angle`); (2) the second loop of `fx_band32_place` loads `w->prog[i]` into a local before choosing the next ring (93 -> 27 in the pv
  metric); (3) progress tables `w->band[i] = (i * -0x4000) / 32;` (a negative multiplier, strength-reduced straight into the first element's
  induction variable) where `-(i * 0x4000)` and `-(i << 14)` gave a `neg` on every element (175 -> 13); `int i` for the init's loops (no
  entry guard); (4) the flare alpha loop of b164 is one loop of ten (`prog[k]`, `alpha[k]`), not five pairs: the target keeps the dead
  counter of a loop of ten unrolled by two (58 -> 19); (5) `u = (f32)j / 8.0f` (division form) for the variable-first `fmuls`; (6) the
  update's 0x7CC0-byte frame is addressed through r31 (`mr r31, r1; lwz r0, 0(r1); stwu r0, 0(r1)`): MWCC chose that by itself once the
  scratch had the original's size (`FxVortexScratch` 0x7B74; the views reach 0x7B14).
* **The uninitialised angle base** of the orb draws (`fx_orbs100_draw`'s r14 note): in the target the base is added to the strength-reduced
  `idx * 0x1850` every iteration instead of being folded into the induction variable. `idx++` inside the angle expression plus a
  block-scope `s32 base;` in the inner loop reproduced the target's structure in `fx_orbrings16_draw` (148 -> 46 -> 35 after a declaration
  climb); in `fx_pairs160_draw` (no inner loop, `i * 0x48F0`) neither block nor function scope stops the fold (67). The same applies to the
  `fx_orbs100_draw` copies (b078, b106, b164, z069, z121) and is why they are 160-205 words away.
* **Original quirks:** b078 and b106 start the funnel's second part (`fx_fn_init2` at +0x870 and its restart at frame 0x37) but never update
  or draw it; b164's start ignores the vortex init's result and always reports success; the orb draws read an uninitialised angle base
  (`base = 0` under `TARGET_PC`, as in `fx_orbs100_draw`).
* `.rodata` (not linked): each module's is short (b078 0xC4 against 0x100) and the init literals sit in two places as in the surge modules
  (1.5 ... 64.0 early at 0x50-0x78, 6.0/30.0 at 0xF0-0xFC): a stripped library start or the init compiled after `_unresolved`; stand-ins
  will be needed before linking.

### Tools (`build/run22/` of this worktree)
`near.py MODULE [N] [FUNC...]` (closest covered classes of a module's functions without C, masked target disassembly), `d.py MODULE FUNC [-c] [-r]`
(target-vs-ours diff with pool anchors masked, `-c` recompiles, `-r` masks registers), `reg.py` (run 17's registry helper that also reverts the
`--sync` noise in z088/z269 and appends LF lines), `pv.py` (`build/fnu/pv.py` with replace-all variants and a guard so `--apply` of an unknown
name no longer empties the file), `v_perm.py` (all permutations of a line block, `PERM_BLOCK` env), variant files `v_*.py`.

### Left for the next run
* Polishing: `fx_pairs160_draw` (67: the base fold), `fx_orbrings16_draw` (35), `fx_band32_draw` (20, registers of `u_base_a`, `v_base_a`, `v_base_b`, `u_base_b`), the inits
  (12-13), b164 `_unresolved` (19); z069, z121, z269 have near siblings of the vortex bodies (retarget from `src/effect/lib/orb/`).
* **b123** misses 10 (its own 5 plus 5 shared with b128: 1A4C 0x554, 2200 0x364, 177C 0x2D0, 1FA0 0x260, 2564 0x218); writing those
  completes b128 too (plus b128's init 548, step E0C, `_unresolved`).
* b007/b010/b011 share 14 bodies (about 0x4300 bytes) plus 2-4 own each; b027/b028 share five; b019 shares eight with z010.
* b031, b102/b107, the duet family b124/b115/b126 as in run 20's list.

## Findings of the twenty-third C run (2026-10-17, b-modules)

Completed **b084, b031, b128 and b123** in C (180 of 233 modules now have C for every function; `233 files OK`, `main.dol: OK`;
`equiv_check` WARNs unchanged at 109, the four modules 0 WARN, 0 MISSING; `pcchk.py` clean for all four; `stconst.py` finds no differing
constant store in the inits, `_unresolved` and steps). Fuzzy 17 rose (4 to 100%), 0 dropped (no existing shared body was changed). No stand-ins.

### b084: b119's code (`src/effect/b084.c`)
b084 is b119 (the 48-particle trail, a hand-written module whose bodies live in `b119.c`, not in the library) with other joints, frames
and colours: every function but the init and `_unresolved` is the same instruction for instruction (`build/run23/tcmp.py b084 F b119 G`
compares two target functions). Because b119 is complete and keeps its bodies local, b084 is a copy of `b119.c` with the module's own
`fn_99_*` names and constants (joints 0x25, 0x2C, 0x23, 0x4A, 0x17, 0x4D, 0x53, 0x55; frames 0x22/0x60; ring colour FF 60 10 08; spark
colour FF 40 10 80; texture cell u 0x60, v 0), plus `pool_prefix.inc` and the unused `_unresolved` templates. Its masked scores are b119's
(b119 itself is 85-100% fuzzy). `tcmp.py` missed the ring colour (it compares registers, and both modules load their bytes into the same
registers in a different order); `stconst.py` caught it: always run it on a copied init. A later polishing lane could move the b119/b084
bodies into a shared family (`.rodata` of both: the literals 12.0 and 3.0 at 0x54/0x5C belong to a stripped body).

### b031: the path stream without the path (`include/effect/lib/fxpoint_stream.h`, `src/effect/lib/point_stream/`)
`FxPb31Work` (0x1B50 bytes) is `FxPath3Work` without the corners and segment counters; its head is `FxMotes128fWork`'s (two points at
+0x20/+0x2C), so ring A is the existing `fx_motes128f_place`. Bodies: `fx_pb31_init` (**masked exact**), `fx_pb31_update` (10 words: one
`li 0` CSE), `fx_pb31_draw_a` (= `fx_path3_draw_a` on the new struct; 134, the same as the z047 original's own score), `fx_pb31_place_bc`
(49), `fx_pb31_draw_bc` (221; one `FxPrim1` instead of `GfxPrim` + `FxProjSlot`, three `Vec` copies, one per ring); `_unresolved` in
`b031.c` (**masked exact**: the gr_unresolved shape with `fx_set_target_joints2(0x33, 0x7B, 1)`, init then the dual orb init only when
the init worked, orbs from frame 10 at attachment point 0, the stream from 0x3C at point 1). Levers: ring C of the update's loop on the
reused `i` (13 -> 10). `.rodata`: one literal (2.5 at 0x64, `fx_path3_init`'s c1) of a stripped body is missing.

### b128, b123: the volley family (`include/effect/lib/fxvolley.h`, `src/effect/lib/volley/`)
`FxVolleyWork` (0x2C8C bytes) and `FxVolleyScratch` (0x3494 bytes; the step keeps its int-to-float temporaries right behind it, which is
how the size was found: with 0x34AC the frame was 0x20 too big and `equiv_check` warned about the FPR save offsets). Bodies (b128 names;
b123 shares all but the init and the step): `fx_volley_init` (**masked exact** with `int` loop counters; `s32` gave entry guards) and
`fx_volley_init_p1` (b123: 4 shots, `-i * 0x1800 / 4`, blue colours; 1 word), `volley_step.inc` (template: `VLY_STEP`,
`VLY_PAIRS_DRAW`; thin files `fx_volley_step.inc` (b128, `fx_pairs128_draw_r8`) and `fx_volley_step_r1.inc` (b123, `_r5`); 73 words),
`fx_volley_place` (45), `fx_volley_disc_draw` (39), `fx_volley_trail_place` (3), `fx_volley_trail_draw` (82), `fx_volley_sparks_place` (8),
`_unresolved` of b128 (158, mostly the camera-bob block) and b123 (119), and for b123 `fx_surge_init_p2` (= `fx_surge_init` with a red light;
126, b132's own init is at 139) plus the existing `fx_surge_step` (b123's step is a separate class only by registry noise; 23 words).
* Levers: the aim block of the step is `fx_beam_aim` with the two points copied into locals inside an inline helper
  (`fx_volley_aim(ctl, &a, &b)`: `Vec b; Vec a; Vec d; a = *pa; b = *pb;` gives the target's copy order and slots), followed by the shared
  `fx_beam_mtx` (379 -> 163 words); constant-first tests `0x8000 <= w->hit[i]`, `0xFFFF <= w->stage` (163 -> 125); per-byte colour stores
  from the work fields instead of copying a filled `GXColor` (the disc draw 103 -> 39, size exact); a separate `zb = sc->size_t[i][j]` read
  before the projection for the depth bias and `sz` read after it (the trail draw's size).
* `.rodata` of b128 is byte-identical to the original's; b123's has every entry but in another order (its inits are compiled in address
  order here; the original pool puts them elsewhere).
* Original quirks (handbook 3.7): b123's camera bob has a dead first branch (frames 0x1F..0x47 inside a 0x7D..0xAE window); the disc's
  depth bias is the outer radius truncated to an integer.

### Tools (`build/run23/` of this worktree)
`tcmp.py MODA FA MODB FB [-r]` (diff two target functions, `ours:MOD` for a compiled one), `tdis.py MODULE FUNC [o]` (disassembly with
pool values), `cpinc.py SRC DST HEADER OLD=NEW...` (copy an `.inc` with replacements; the first `=` splits, so do not use it for text that
contains `=`), `edits.py FILE SPEC.py` (list of (old, new) edits, each must occur once), `splice.py MODULE BODY [HEADER]` (replace the
`_unresolved` `@text` line with a written body), `gate.sh` (the full gate with fuzzy and WARN totals), edit specs `e_*.py`, m2c drafts in
`m2c/`.

### Left for the next run
* b085 is b119's trail with 64 particles and 10 ring points (`fx_tr48_rings_draw_b085` = b119's `fx_tr48_rings_draw_b119` with other strides, `fx_tr48_rings_place_b085` its
  `fx_tr48_rings_place_b119`, `fx_tr48_trail_draw_b085` .84 to `fx_orbs_draw_a_r1`, `_unresolved` .71 to b079's): moderate.
* b028 (with b027): `fn_78_24F4` is a `fx_mz_draw` retarget (1 unaligned of 244 lines; `retarget.py` needs `build/bodies.tsv`, from
  `tools/module_bodies.py --tsv build/bodies.tsv`), `fn_78_4958` near `fx_swarm128b_place` (15/77), init `fn_78_BB4` near
  `fx_scrmesh_init_p1` (36/342), `_unresolved` .84 to b032's; the step `fn_78_15DC` is a rewrite (100/387 against `fx_scrmesh_step`),
  `fn_78_3BE4` (.66 `fx_orbit64_draw_n1`) and `fn_78_418C` (.56 `fx_helix64b_draw_n1`) too.
* The duet family b124/b115/b126: `fn_126_1D40` (0x554) is `fx_volley_disc_draw` at other offsets (24 differing words); their steps,
  inits and `_unresolved` resemble the volley ones (b124's 0xB24 step against the volley step: 507 words) but cover two parts.
* b007/b010/b011, b019 + z010, b102/b107, b045, b105 as before (`near.py` lists the closest bodies).

## Near links 2 (2026-10-17, Opus): b009, b079, b129, b132, b136 linked

**Linked: b009, b079, b129, b132, b136** (REL byte-identical, `data_check --modules` clean; 25 of 233 with the 20 before). Fuzzy 64
rose (35 to 100%), 0 dropped; `equiv_check` WARNs 109 (unchanged). `.rodata` identical also for b078, b106, b110 and b164 (not linked:
bodies left). Each link as before: `#pragma section code_type ".init"` before the prolog include (no data pragma needed), the module's
inits declared after it and defined after `_unresolved`, `effect_matching`, `ldscript_template`.

* **b009/b079**: `fx_mb_place_r1` exact through **`u32 ph`** (the running phase as an unsigned value; the chain-6 permuter hint, without
  its constant-first loop test). Same lead as `fx_swirl_c_draw`: when a lone register pair is swapped round a value that only feeds calls,
  try it unsigned.
* **b129/b132 (surge)**: `fx_pulses4_step`: the two wobble angles are induction variables (`fn(i * 0x5357)`, `fn(i * 0x3862 + 0x4000)`),
  not counters (33 -> 0; b123 too). `fx_surge_sparks_place`: counters stepped `wob_angle, tilt, turn` and the glow size in one expression
  (`w->size0 + fn(progress) * (w->size2 + w->wob2 * fn(wob_angle))`, no `sz` local: the call-first `fmuls`). `fx_surge_bursts_place`: the same glow form
  and `fn(c1 + w->seed[i] + 0x4000)` (left to right, not `c1 + (seed + 0x4000)`). `fx_surge_step`: `w->prog[i] += w->rate_f * w->frame +
  w->rate;` and the burst element count kept in the reused `i` (the 128-loop index), the 12-loop on its own `k`: the count and the loop
  counter swapped registers until the count shared a variable with the earlier loop. `fx_surge_init`/`_p1`: the burst base
  `(s32)(i * -0x4000) / 12` written inline at both uses (no `base` local: the seed pointer, the ring row pointer, then the base induction
  are created in body order) and the ring loop on the reused `u32 u` of the 128 loop (126 -> 0). `fx_surge_bursts_draw`: tag before
  count in the dead prim, the angle `t = (j * 0x1850 + (j % 3) * 0x850) + base; k = j % 3;` before the colour loads, and the second ring
  colour's alpha read in the test (`if (s->ralpha2[i][j] != 0 && k != 0) { a2 = s->ralpha2[i][j]; ...`) instead of a local loaded before it.
* **b136**: `fx_part_draw_r1`, `fx_sprites128_draw` and `fx_grid24_draw_n1` (the `% 3`/`% 5` magic constant in r0 instead of r3): **the
  alpha is read in each colour division and assigned to its local after them** (`cr = FX_DIV(w->col[0] * w->alpha[i], w->amax); ... ca =
  w->alpha[i];`), not loaded into `ca` first. The alpha load is then CSE'd into a temporary that is live across the magic constant, which
  pushes the constant out of r0. Same fix for the library `fx_part_draw` (b007, b010, b011, b105: pool displacements only now) and both
  colour blocks of `fx_grid24_draw_n1`. `build/nearlinks2/calate.py` generates the variants (`CALATE_INC=<inc>`).
* **Funnel**: `fx_funnel_helix2` 32 -> 22 words: the point angles are `t1 + k * 0x6385` (induction variables from the helix start), the
  running angles `a1`/`a2` still stepped in the loop. Left: `a1`/`a2` against the `s->pts[j]` row pointer (the target creates the two
  angles before the row pointer) and the radius FPR. `fx_funnel_rings2` (base/j registers) and `fx_orbit64_place` unchanged: no form of
  role reuse, types, loop forms, parameter reuse or base placement moved them.

### `.rodata` of the near modules (stand-ins, rows in `hard-functions.md`)

* **Surge (b129, b132)**: `surge/fx_surge_init_dead.inc` (12, 8, 3, 15, 2, 2.5, 0.2, 20, 10, 24, 1.2, 6, 1.5: the library start), the
  module's own init after `_unresolved`, and the three unused initialised locals (`col`, `pos`, `up`) at the top of `surge_unresolved.inc`
  for the `00FF00FF` block.
* **Vortex (b078, b106, b164)**: `orb/fx_vortex_init_dead.inc` (1.5, 1.1, 20, 8, 10, 150, 4, 2, 12, 16, 64), the inits after
  `_unresolved` (b164: `fx_vortex_init_p2` then `fx_flare_init_p8`; b078/b106: `fx_fn_init2`, `fx_fn_init2b`, then the vortex init), the
  template block in `vortex_unresolved.inc` and in b164's own `_unresolved`. b164 also includes the existing `flare/fx_flare_init_dead.inc`
  before `fx_flare_draw`. **b078/b106** carry the funnel's second part as it was compiled into them: `funnel/fx_fn_init2_dead.inc` (24, 3,
  1.05, 40, 60, 1.3, 0.7, 32, 128, 48) and then the real, uncalled second-part bodies `fx_fn_update2`, `fx_fnmodel8_mtx`, `fx_fnscreen_draw`,
  `fx_funnel_orbs40`, `fx_swarm40_draw`, `fx_orbit64_place`, `fx_orbit64_draw`, `fx_funnel_orbs`, `fx_swarm128f_draw` (their 1.2, 1792,
  336, 1536 and 1/128; the minimal set orbs40 + orbit64 place/draw gives the same pool, the whole chain is what b000 has). The work type of
  `fx_fn_init2` moved into the guarded `funnel/fx_fn_init2_work.inc` (included by `fx_fn_init2.inc`, so b000/b172/b173 are unchanged) because
  the vortex `_unresolved` needs it before the init.
* **b110**: `common/fx_tail03_dead.inc` (a lone 0.3 between the last body's literals and the template block: about twenty pool-prefix modules
  have that run) and the template block in b110's `_unresolved`.
* **b136** (for the link): its own `fx_grid_init_p7` sits right after `_unresolved` in `.text`, so it moves after `_unresolved` into
  `.init`; its literal run (16, 2, 48, 32, 10, 12, 4, the library start) stays at the top through `grid128/fx_grid128_init_dead.inc`.

### Left per module

* b078, b106, b164 (vortex): `fx_orbs100_draw` (about 199 masked words, the uninitialised base), `fx_pairs160_draw` (169),
  `fx_orbrings16_draw` (73), `fx_vortex_init`/`_p1`/`_p2` (9-10), `fx_pairs160_place` (6), `fx_cyls16_place` (2 masked, 44 raw: the seed
  counter `c` and the per-cylinder radii; induction forms of `c` were worse), `fx_band32_draw` (2), `fx_cyls16_draw` (1: `fadds` operand
  order of `u + 0.125f`, every written form gives the constant first); b164 also `_unresolved` (18 raw, 0 masked), `fx_flare_init_p8` (1),
  `fx_flare_draw` (49 raw, 7 masked; shared by 8 modules).
* b110: `fx_burst_p2_draw` (298 masked), `fx_burst_q_pairs_draw` (115), `fx_burst_q_rings_draw` (130), `fx_burst_q_init` (309),
  `fx_rings12_place` (14), `fx_pairs192_place` (8), `fx_burst_q_update` (6).
* Funnel (b000, b162, b163, b172, b173, b181, b182): `fx_funnel_rings2` (8), `fx_funnel_helix2` (22), `fx_orbit64_place` (47); b002 also
  `fx_shells2_place`.
* The new lever (alpha read in the division) probably fixes the z-family bodies `fx_swarm40_draw_r2`/`_r3`/`_r4` (90.9%: `al = ...; ...
  FX_DIV(w->cb[N] * al, ...)`) and `fx_rings3_draw`; not tried (outside this lane's modules).

Tools in the lane worktree's `build/nearlinks2/` (for `build/cw/worker_tools/near_links2/`; they expect `build/fnu` = `fn_update/`, `build/link1` = `effect_modules/link1/`, `build/nl` = `near_links/`, `build/sf` = `small_fixes/`): `gate.sh` (full rebuild plus fuzzy,
WARN and module data gates), `rodump.py MODULE` (target/ours `.rodata` side by side as floats), `rorefs.py OBJ` (pool anchors per
function), `rofind.py HEXWORDS` (modules whose original pool holds a word run), `calate.py` (alpha-read variants for `pv.py`),
`fz.py REGEX` (fuzzy of matching functions per module), the edit scripts (`edit_surge.py`, `edit_vx.py`, `edit_b164.py`, `edit_b110.py`,
`edit_b136.py`) and the variant files `v_*.py` for `pv.py` (a copy of `fn_update/pv.py` whose `apply_reps` takes a third element: replace all).

## Findings of the twenty-fourth C run (2026-10-17, z-modules)

Completed **z261 (support aura) and z273 (healing aura)** in C: 178 of 233 modules have C for every function (+2). Both are the only
modules started with a non-zero `fx_arg`; the argument is only a colour choice (handbook 4.4). `233 files OK`, `main.dol: OK`; fuzzy:
2 rose (2 to 100%), 0 dropped against the start build; `equiv_check` WARNs unchanged at 109 (z261 0 WARN, z273 0 WARN and one soft NOTE
in `fx_heal_wall_draw`: "s constant missing in ours 255", no 255 in the target's code, not explained); `pcchk.py z261 z273` clean;
`stconst.py` finds no differing constant store in the two inits. No stand-ins; no existing shared `.inc` changed. Neither module can
link yet: both `.rodata` are short (z261 0x8C against 0xB0, z273 0x80 against 0xA8), the usual stripped library start states.

### The aura family (`include/effect/lib/fxsupport_aura.h`, `fxheal.h`, `src/effect/lib/support_aura/`, `dual256/fx_dual256_init_z261.inc`)
* New files: `fxsupport_aura.h` (`FxSupCtl` = the controller with both target masks and the transform, 0x30C; `FxSupWork` 0x280,
  `FxSupScratch` 0x2028), `fxheal.h` (`FxHealWork` 0x288, `FxHealScratch` 0xF70), both included only by their module's `.c`;
  `sup/fx_sup_{init,update,disc_place,disc_draw,rings_place,rings_draw,dome_place,dome_draw,motes_place,motes_draw}.inc`,
  `sup/fx_heal_{init,update,disc_place,disc_draw,wall_place,wall_draw,motes_place,motes_draw,streaks_place,streaks_draw}.inc`,
  the entry template `sup/sup_unresolved.inc` (`SUP_WORK`, `SUP_INIT`, `SUP_UPDATE`, `SUP_CLOUD_INIT`, `SUP_CLOSE`, `SUP_T_END`; exact in
  both modules) and `dual256/fx_dual256_init_z261.inc` (the cloud start shared by both modules: `patch_init.py` from `fx_dual256_init`
  plus the two texture ids by hand; exact).
* Masked scores (registers kept): exact `fx_sup_init`, `_disc_place`, `_disc_draw`, `_rings_place`, `_rings_draw`, `fx_heal_init`,
  `_disc_place`, `_disc_draw`, `_wall_place`, `_streaks_place`, both `_unresolved`, `fx_dual256_init_z261`. Register-only: both updates
  (103/123 words: ctl, w and the loop counter take r26/r27/r28 in another order; declaration, arg-copy and loop-variable variants did not
  move it), `fx_sup_dome_place` 12, `fx_sup_motes_place` 24, `fx_sup_motes_draw` 17, `fx_heal_motes_place` 5, `fx_heal_motes_draw` 28,
  `fx_heal_streaks_draw` 36. Structural: `fx_sup_dome_draw` (114) and `fx_heal_wall_draw` (92) are two words short like the existing
  `fx_sphere13_draw` (126, z257/z299): the target sign-extends the two s16 texture steps (`extsh` of `cell_u`/`cell_v` hoisted before the loops) and
  reloads `w->tw` inside the loop; `s32` locals with `(s16)` casts, `s16` sums and other types did not produce it.
* **Lever: write the matrix block out instead of using `fx_beam_mtx` inside a loop.** In a per-target loop the inlined helper's
  addresses (`&ctl->base`, `&ctl->scale`, `&ctl->pos`, `ctl->view`, `ctl->full`) were hoisted into five callee-saved registers; with the
  same statements written in the loop body MWCC recomputes them as the target does (274 -> 0 masked words in `fx_sup_update`), and the Mtx
  locals then sort by the size-class rule as `m4, m3, m1, m2` (declaration order). The same probably holds for `fx_mz_update` (z270, 189
  words), which calls `fx_beam_mtx` in its target loop.
* Other levers: a counter for the ring offset (`for (j = 0, n = -2; ...; j++, n++)` and `(f32)n`) instead of `(f32)(j - 2)` (62 -> 0 after
  a declaration climb); `y = 0.0f` hoisted into a float local for the ring points; one variable reused for the clamped row angle and the
  inner loop counter (`fx_sup_dome_place`); the colour expressions with `s->da[k]` written at every use instead of `u8 a0 = s->da[0]`
  locals (6 -> 0 in both band draws); an if/else-if chain, not a `switch`, for the four band colourings; the 60-entry progress table
  `(i * -0x4000) / 60` with an `int` counter; the reads of the texture steps after `ot = fn_800A1998()`; `vv += w->dv` (not the local);
  `s->ma[i] /= 2` (the target's signed-division sequence on a `u8`); `s->msz[i] *= 1.5f`; the quadratic angle sequences of the sparkles are
  user counters whose steps grow every sparkle (`t += d; d += K`), with the step increments in the `for` header.
* Original quirks (handbook 4.4, 3.7): z261's sparkle cell test asks for argument 1 twice (argument 2 gets the violet cell); z261's blend
  mode and sparkle colour tests have identical branches; z273's streak placement has two identical branches; both modules start a double
  256 cloud that nothing runs.

### Tools (`build/run24/` of this worktree)
`drafts.py MODULE [FUNC...]` (m2cp drafts of every function without C into `build/run24/m2c/`), `sim.py MODA MODB` (similarity matrix of
the functions without C of two modules), `asm.py MODULE FUNC [FROM TO]` (target asm with function-relative offsets), `modtpl.py MODULE
HEADER TEMPLATE NAME=VALUE...` (adds the family header include and the `_unresolved` template block to a module), `sw2if.py FILE`
(turns a `switch (j)` with case 0/1/2/default into an if/else-if chain; fix the indentation after), `lf.py` (LF line endings for every
changed file), `fixpaths.py`, the run 21/22 tools with `build/run24/` paths, variant files `v_*.py`. `patch_init.py` now also searches
every `include/effect/lib/*.h` for the work type.

### Left for the next run
* **z069 and z121** (vortex siblings; `_unresolved` 0.99 alike, update 0.78, init 0.40). Done in this run: `orb/fx_orbrings16_place_z069.inc`
  (z069 `fn_21_3AF8`, retarget of `fx_orbrings16_place`, exact). Tried and reverted (wrong C, `equiv_check` WARNs): `fx_orbrings16_place` -> z121
  `fn_29_2AA4` (the tool's offset mapping hit the `i` 8/16 conflict: five work offsets wrong), `fx_orbs100_draw_r2` -> z121 `fn_29_2D70`
  (0x24 bytes short, other angle constants) and `fx_cyls16_draw` -> z121 `fn_29_3360` (one submit call and a `fn_8009FB34` differ):
  write these by hand from the asm. Candidates from the dry runs:
  `fx_orbrings16_place` -> z069 `fn_21_3AF8` and z121 `fn_29_2AA4` (and `fn_29_3C9C` with an array-overlap warning: other ring counts),
  `fx_orbrings10_place` -> z069 `fn_21_28EC` (overlap warning), `fx_orbs100_draw_r2` -> z121 `fn_29_2D70` (unaligned 6),
  `fx_cyls16_draw` -> z121 `fn_29_3360` (5), z069 `fn_21_31C4` (9); `fx_pairs160_draw` -> z121 `fn_29_37C4` (27) and z069 `fn_21_35F8`
  (47) are near rewrites. Hand-written: the updates (0x9E4 / 0x92C), inits, z069 `fn_21_2284` (0x668), `fn_21_4484` (0x48C), `fn_21_410C`
  (0x378), `fn_21_1DF4` / z121 `fn_29_1DCC` (0x490 / 0x480, 0.73 alike), z121 `fn_29_224C` (0x858).
* z151 (surge-body retargets), z061 (wave family), z298, z088, z009, z008, z271, z175, z168 as in the brief; z269 shares only the
  `fx_cyls16_draw`-like `fn_43_33C0` (0.80) with z069.
* Polishing: the two update register rotations, the `extsh` puzzle of the textured row draws (shared with `fx_sphere13_draw`), the
  `.rodata` stand-ins of z261/z273 before either can link.

## Findings of the twenty-fifth C run (2026-10-17, b007 family lane)

Completed **b007, b010 and b011** in C (183 of 233 modules now have C for every function); b019 and z010 got four of their eight shared
bodies. `233 files OK`, `main.dol: OK`; `equiv_check` WARNs unchanged at 109 (the five modules 0 WARN; b007/b010/b011 0 MISSING, b019/z010
6 MISSING each); fuzzy 0 dropped against the start build (the new bodies carry new names, so the tool counts only the unchanged functions); `pcchk.py` clean for all five. No stand-ins; no existing
shared `.inc` changed.

### The b007 family (`include/effect/lib/fxbeam_rings.h`, `src/effect/lib/beam_rings/`)
Three parts in one work area (handbook 3.7, "Beams"): part A `FxB7AWork` (0x15D8 bytes at +0x30C; scratch `FxB7AScratch` 0x7E7C bytes,
the update's frame 0x7EB0 as in the original), part B `FxB7BWork` (0x1D4 bytes; scratch `FxB7BScratch` 0x5120, frame 0x5140), part C the
library particle swarm (`FxPartWork`, seen by its start as `FxB7PartInitWork` with the words the swarm bodies leave unnamed).
* Bodies (all hand-written from the m2c drafts and the asm; the near-scan donors served as templates): part A `fx_b7_a_init` (`_p1` for
  b010 by `patch_init.py`), `fx_b7_a_update`, `fx_b7_disc_place`, `fx_b7_disc_draw` (= `fx_wave_discs_draw` for ten beams, **exact**),
  `fx_b7_rings_place` / `fx_b7_rings_draw` (= `fx_rings3_place/_draw` for 10 x 24 points), `fx_b7_band_place` (exact in the masked
  comparison), `fx_b7_band_draw` (**exact**); part B `fx_b7_b_init` (`_p1` b010, `_p2` b011: script-made copies with the changed start
  values), `fx_b7_b_step`, `fx_b7_sprites_place` / `_draw` (= `fx_spray_b_place10/_draw10` for 5 x 10 x 5), `fx_b7_rings5_place` /
  `_draw` (= `fx_burst_q_rings_draw` with a matrix per ring), `fx_b7_pairs_place` / `_draw` (= `fx_burst_q_pairs_draw`); part C
  `fx_b7_part_init` (`_p1` b010) = `fx_motes256_init_p2` at the swarm's offsets; b007's `_epilog` (`b7/epilog_light34_dbg.inc`: the lights
  first, then `fn_8009E1C4(0)`); the entry template `b7/b7_unresolved.inc` (`B7U_AINIT/BINIT/CINIT`, `B7U_JOINTS`, `B7U_CPOINTS`,
  `B7U_CRUN/CSTOP/DONE`, `B7U_DBG`, `B7U_BEAMS`; masked exact in all three modules, only the two pool displacements of the short pool differ).
* Fuzzy: 100 `fx_b7_disc_draw`, `fx_b7_band_draw`, `fx_b7_b_init*`, `_unresolved` x3, `_epilog`; 96-99.7 the part A bodies, `fx_b7_b_step`,
  `fx_b7_rings5_draw`; 86-88 `fx_b7_sprites_draw`, `fx_b7_rings5_place`, `fx_b7_pairs_place`; 83 `fx_b7_pairs_draw`; 77.5
  `fx_b7_sprites_place`; 76 `fx_b7_part_init*` (the same loop schedule as `fx_motes256_init_p2`'s own).
* Levers: `w->x.amax = K; w->x.c[3] = w->x.amax;` (the original reloads the byte; a chained assignment stores the constant twice: 13 -> 5 words
  in the init); `int` loop counters in the inits (no entry guard; 10 straight stores for a fully unrolled clear).
* **`equiv_check` false positive found:** two constants built from one `lis` (`lis r6,4; addi rA,r6,0x305E; addi rB,r6,0x45`) are tracked
  as one value, so whichever `addi` comes last wins and a different scheduling order reports "constant missing/extra" for two constants that
  are both there. `fx_b7_sprites_place` hit it; initialising both counters at their declarations (`s32 cb = 0x4305E; s32 c1 = 0x40045;`)
  gave the original's order and cleared it. Check the asm before taking such a pair of WARNs as a wrong constant.
* `.rodata`: b007's now has every original entry (the three unused initialised locals of the template give the 00FF00FF block) but
  reordered: the part C start's 15.0 sits after `_unresolved`'s 65536, so the module's inits are compiled after `_unresolved` as in the
  pool-prefix family. b010/b011 also miss 80.0 and 2560.0 (b007's part B start values: a stripped library start; a `*_dead.inc` stand-in
  before linking).
* Original quirks (handbook 3.7): part A has room for ten beams but the modules start four, one and three, so its own end test never passes;
  b010 copies attachment point 1 twice into the swarm and gives part B the light slot of part A (3).

### b019 and z010 (`src/effect/lib/clock/`)
`fx_b19_swarm_place` (retarget of `fx_swarm128b_place` by `try_pairs.py`, 99.9%), `fx_b19_rings_draw` (`fx_spire_rings_draw` with the work
and scratch at other offsets, written by `build/run25/mk_rings19.py`; 81.6%, the donor's own score in b025), `fx_b19_orbit_place`
(`fx_orbit64c_place_r2` for 96 streams without the camera fetch, `mk_orbit19.py`; 88.6%, the donor's own level), `fx_b19_grid_place`
(hand-written: a 13 x 13 grid with a sphere push and a wave; scheduling only). `retarget.py` mapped the
rings draw's offsets wrongly (`equiv_check` refused it) and failed on the orbit place's size: both are plain offset shifts, quicker by hand.

### Tools (`build/run25/` of this worktree)
`stc.py MODULE FUNC...` (`fn_update/stconst.py` keyed by offset and width only, so a different base register neither hides nor invents a
difference; the stack-slot lines it prints for draws are frame-layout noise), `mk_unr.py` (writes the three `B7U_*` blocks), `mk_rings19.py`,
`mk_orbit19.py`, `pairs1-3.txt` (the `try_pairs.py` attempts: of nine b007 retargets none passed (overlap and unknown-type refusals, size
differences); the patch of the part A init for b010 and the b019 swarm place passed).

### Left for the next run
* **b019/z010** miss four shared bodies: `fn_69_E08` (0xC64, the step; .79 to `fx_beam_step`), `fn_69_1A6C` (0x4B8), `fn_69_1F24` (0x718,
  .56 `fx_spray_b_draw10`), `fn_69_2910` (0x76C; it draws the grid of `fx_b19_grid_place`, scratch +0x68..0x868); plus each module's init (b019 `fn_69_3F8`
  0x7B0, z010 `fn_9_5BC` 0x7A4) and `_unresolved` (b019 .98 to the streams template of b100, z010 .81 to z270's).

### Leads for polishing
* `fx_b7_sprites_place`: the original keeps three copies of each running seed (one per loop level) and steps them in the inner loop; the
  donor family (`fx_spray_b_place10`) has the same shape.
* `fx_b7_pairs_draw`, `fx_b7_rings5_draw`, `fx_b7_sprites_draw`: frame sizes differ (0x170 vs 0x160 and others): map the stack slots by the
  size-class rule first (the `pc`/`cur` copies and the `FxProjSlot`).
* `fx_b7_a_update`: the original computes the scratch address once (`addis r4,r31,0; addi r30,r4,0x18`) before the first call.
* `fx_b7_part_init*`: the alpha loop's pointer form (shared with `fx_motes256_init_p2`).
* Linking: b007's inits after `_unresolved` (the pool order), b010/b011 a stand-in for 80.0/2560.0.

## Findings of the twenty-sixth C run (2026-10-17, gods' family lane)

Completed **z164 and z182** (The Winged Dragon of Ra) in C: 180 + 2 = 182 of 233 modules have C for every function (counted on this lane's
base). **z163 and z181** (Slifer the Sky Dragon) have C for everything but their own three functions (`_unresolved`, the 0x924 start body
`fn_35_708`/`fn_38_708` and the 0xD60 update `fn_35_18B4`/`fn_38_18B0`); **z034** (Kuriboh) got only the shared `fx_quad_screen_uvc`.
`233 files OK`, `main.dol: OK`; `equiv_check` WARNs unchanged at 109 (0 in the five modules); `pcchk.py` clean for all five; `stconst.py` finds no
differing constant store into a work area (only frame-slot positions). Fuzzy: no new function dropped except `fx_fnband_draw_r1` in z164/z182
(80.110 -> 80.107: a pool displacement moved when the module's `.rodata` grew; the body was not touched). No stand-ins, no existing shared
`.inc` changed, the automatic retargets (`run6/try_pairs.py`) all failed (overlaps in the work-type solver, size or WARN gate): every body was
written by hand as a copy of its nearest sibling with the offsets and constants of the m2c diff (`build/run26/dd.py`).

### Ra (z164, z182; `include/effect/lib/fxra.h`, `src/effect/lib/funnel/*_ra.inc`, `*_z164.inc`, `src/effect/lib/ra_sparks/`)
* Layout: controller (`FxOrb64Ctl`) + path funnel (`FxFnPWork_z164`, 0x228) + second part (`FxFnUpd2Work_ra`, 0x14DC) + 256 sparks
  (`FxRaSparkWork`). Entry function template `ra/ra_unresolved.inc` (identical in both modules).
* Path funnel: `fx_fnp_update_z164` is `fx_fnp_update` with another callee set and order (helix instead of shells; helix, band, line, rings draw);
  `fx_rings2_draw_z164` is `fx_rings2_draw` at the funnel offsets with a first-fan bias of 10; start `fx_fnp_init_ra`; collect
  `fx_collect_targets_2_z164` (six start calls 0x23, 0x5F-0x63, no running clear). Exact (masked): update, rings draw, collect, `fx_fn_update2_ra`,
  `fx_fnscreen_draw_ra`, `fx_ra_sparks_draw`, `fx_funnel_orbs40_ra`/`_orbs_ra`/`fx_swarm128f_draw_ra` (2 words), `fx_fnmodel8_mtx_ra` (2).
* Second part: `fx_fn_update2_ra` (fixed rates instead of work fields; the scratch has a second origin at +0x10, so every scratch field of the b000
  funnel sits 0xC later), `fx_fn_init2_ra`, `fx_funnel_orbs40_ra`, `fx_funnel_orbs_ra`, `fx_orbit64_place_ra` (streams centred on the second origin),
  `fx_fnmodel8_mtx_ra`, `fx_swarm40_draw_ra`, `fx_swarm128f_draw_ra`, `fx_orbit64_draw_ra`, `fx_fnscreen_draw_ra`.
* Sparks: `ra/fx_ra_sparks_init/_update/_place/_draw.inc` (the `fx_dpath_swarm_place` spiral and the `fx_orbs_draw_a` squares).
* z182 differs only in constants: macros `RA_O40_*`, `RA_OB_*`, `RA_OP_K`, `RA_OD_W*`, `RA_FA_*`, `RA_FI_*`, `RA_FA_SAME_HELIX` defined in `z182.c`
  (z164's values are the defaults in each `.inc`). Both modules register the same names for their own classes (one `.inc` per body).
* Lever: the alphas of `fx_fnmodel8_mtx_ra` test a variable that holds a constant flag (`li r0,0; cmpwi r0,0`): written as
  `on = 0; c = 0; if (on != 0) c = 0x80;` and `if (on == 0) a = 0; else a = 0x80;` (a ternary of constants compiles branchless).

### Slifer (z163, z181) and z034 (`include/effect/lib/fxslifer.h`, `src/effect/lib/slifer/`, `prim/fx_quad_screen_uvc.inc`)
* `fx_quad_screen_uvc` (z034, z163, z181; exact): `fx_quad_screen_uv` with a fifth point whose screen coordinates are returned and which is replaced
  by its projection on the screen plane.
* Screen halo (`fx_slf_halo_place`, `fx_slf_halo_draw`, state `FxSlfHalo` = the `fx_init_tex23` part): four rectangles on the screen plane
  textured with the source monster's model copy.
* Main part bodies (views `FxSlfStreamsWork`, `FxSlfStrandsWork`, `FxSlfOrbitWork`, `FxSlfDiscsWork`, `FxSlfRingsWork` and their scratches; the
  scratch keeps per target and beam a direction and length at +0x18/+0xA8, and the matrices are `Mtx mtx[2][6]` at +0x84):
  `fx_streams48_place_slf`, `fx_strands40_place_slf`, `fx_streams40_draw_slf`, `fx_orbit64e_place_slf`, `fx_orbit64e_draw_slf`,
  `fx_discs10_place_slf` (`SLF_DISC_R`, z181 240), `fx_discs10_draw_slf`, `fx_rings2x2_draw_slf`. All draw once per target point
  (`ctl->nb`; `FX_MOD(i, ctl->nb)` where the target index is a remainder).
* Lever: two projected points kept as `Vec seg_view[2]` (array stores are not dropped) cleared the `stw` WARN of `fx_orbit64e_draw_slf`, with an `s16`
  texture offset counter as in `fx_streams32_draw`.

### Tools (`build/run26/` of this worktree)
`dd.py AMOD AFN BMOD BFN` (diff of two m2cp drafts with declarations dropped: the main tool of this run), `movetype.py` (moves a typedef from an
`.inc` into a header), `fixdoc.py`/`finddoc.py` (doc edits), `pairs_z164.txt`/`pairs_z163.txt` (the failed try_pairs inputs), copies of the
run 24 tools with `build/run26/` paths (`reg.py`, `drafts.py`, `asm.py`, `fuzzy.py`, `pcchk19.py`), `start_report.json`.

### Left for the next run
* z163/z181: `_unresolved` (0x5A0; z276's `orb64_unresolved.inc` shape plus the halo block that calls `fx_slf_halo_place`/`_draw` and two
  level ramps; z181 the same with its own callees), the start body `fn_35_708` (0x924, near nothing: 0.55 to `fx_beam_init_p1`) and the update
  `fn_35_18B4` (0xD60, frame 0x62C0: per target the two beam matrices as in `fx_beam_mtx`, then the 14 place/draw calls in the order of the
  m2c draft, the light, and the progress of the streams, strands, orbits, discs and rings; 0.84 to `fx_streams_update` but structurally new).
  m2c drafts: `build/run26/m2c/z163_*.c`.
* z034: 11 functions (the chain family `fx_chain8_step`/`_init_p1` near 0.80-0.88, `fn_12_2D98` 0.98 to `fx_pairs128_draw`, `fn_12_337C` 0.95
  to `fx_orbs3_draw_r3`, `fn_12_21BC` 0.96 to `fx_chain_place_r4`, `fn_12_2B04` 0.95 to `fx_pairs128_place_r2`, and three without siblings).
* `.rodata` stand-ins for z164/z182 before they can link (not checked).

### Leads for polishing
* `fx_fnp_init_ra` in z182: the target keeps a test with two equal branches around `f104/f108` and `f10C/f110` (a `cmpw` of two registers).
* `fx_orbit64_place_ra` 76 words, `fx_swarm40_draw_ra` 26: registers only, like their b000/b002 siblings.
* `fx_slf_halo_place`: the target negates the two half sizes once (`fneg` of loaded constants) where ours loads negated literals (2 words short).

## Findings of the twenty-seventh C run (2026-10-17, b019 family lane)

Completed **b019 and z010** in C (the clock family, handbook 3.7 "The clock"). `233 files OK`, `main.dol: OK`; `equiv_check` WARNs
unchanged at 109 (both modules 0 WARN, 0 MISSING); fuzzy 0 dropped against the start build, 14 rose, exact functions 4232 -> 4235;
`pcchk.py` clean; every original `divw` of the two modules is an `FX_DIV` (`divscan.py`); `stc.py` 0 constant-store differences on the inits,
`_unresolved`, step, clock and hands (the grid draw's two lines are its spilled `% 7` magic constant and a leftover r5 at a two-argument call).

### New files (all hand-written from m2c drafts and the asm)
* `include/effect/lib/fxclock.h`: `FxB19Work` (0xEC4 bytes at +0x30C, the fields the step, clock, hands, grid draw and starts use; the older
  place/draw bodies keep their own views in their `.inc` files) and `FxB19Scratch` (0x43C8 bytes: the original frame from r1 + 0x1F0 to the
  int-to-float temporaries at 0x45B8, which is also the "frame - saved registers - 0x18" rule; the largest callee view, `fx_b19_rings_draw`,
  ends at 0x3D74).
* `b19/fx_b19_step.inc` (`fn_69_E08`/`fn_9_FC0`, 99.4%): `fx_beam_step`'s set-up twice, seven places and seven draws, then the advances.
  Levers: the four aim Vecs declared `b, a, b2, a2` (size-class rule: `a` below `b`, the second pair below the first), `w->org`/`w->p` copied
  member-wise from the scratch (the original uses `lfs/stfs`, a struct copy gives `lwz/stw`), `ctl->pos = sc.src` (not `ctl->src`), scratch
  0x43C8. Left: prologue scheduling and the load order of `w->srate`/`w->sprog[i]` in the streams loop.
* `b19/fx_b19_clock_place.inc` (`fn_69_1A6C`): **exact** in both. Levers: `day_sec = w->time % 86400` in a local (the original computes it once and
  stores sec, min, hour after), the seeds assigned after the first `fn_800A99F4` call, the loop counter `i` declared first (highest register).
* `b19/fx_b19_hands_draw.inc` (`fn_69_1F24`, 85.2%): two `FxQuad1C` (hands, digit plate; `quad` declared before `plate_quad`), the dead `FxPrim1` whose
  `pos` takes the projected centre, `f32 depth`, a block-scope `Vec c` per branch. Left: one FPR too many (f22, frame 0x220 vs 0x210): the
  original reuses the length register for `cb` and `sa`'s register for `x1`.
* `b19/fx_b19_grid_draw.inc` (`fn_69_2910`, 72.9%): `FxRect1C rect, rect2` (two two-vertex prims set up and never drawn), `FxQuad1C quad`, `Vec corners[4]`,
  `Vec off[4]`, `FxPrim1 dead`, `f32 depth[2]` (stack slots as in the original). Left: register allocation; the original runs out of GPRs
  (r14-r31) and spills the row counter, the row pointer and the `% 7` magic constant (frame 0x250 vs ours 0x240).
* `b19/fx_b19_init.inc` (b019, 99.8%) and `b19/fx_b19_init_p1.inc` (z010, 99.8%; other clock constants). The halo radius is a one-pass
  `for (i = 0; i < 1; i++) { if (i == 0) ... else ... * w->size; }` like `fx_rite_init` (the original's `li r29, 0; cmpwi r29, 0`);
  `w->gcol2[3] = w->gcol[3]` and `w->hcol_b[2] = w->hcol_b[3]` read the byte back; the two progress tables are the `u32 u` loops.
* b019 `_unresolved` (in `b019.c`, 99.5%): the streams template with `fx_set_target_joints2(0x15, 1, 1)`, point 1 of the first target into
  `w->tip`, the `stop` flag at 0x8C and its own stage frames; the init's result is returned when it fails. z010 `_unresolved` (in `z010.c`):
  **exact**, the `void* arg` z-template with a local `Vec pts[6]` for the second mask's points and their mean on the first frame.
* `init/fx_collect_targets_2.inc` gained an unused `s32 cmd` parameter (z010 passes `cmd` in r4). z010 is its only includer (checked with
  `grep`), and the change is code-neutral: z010's `fx_collect_targets_2` stays exact.

No retargets: the near-scan donors (`fx_beam_step` .79, `fx_spray_b_draw10` .56) served as templates only.

### Stand-ins needed before linking
* Both modules: 8 bytes `1.5f, 1.3f` (`.rodata` 0xBC) that no function reads, between the orbit draw's 1/128 and the swarm place's 1.2/0.7.
  b025/b026/b040 have the same pair in `fx_spire_bolts_place` (`1.5f * progress` angle, `1.3f * len` height): a stripped bolts place. A
  `b19/fx_b19_bolts_dead.inc` stand-in (or the real `fx_spire_bolts_place` included uncalled, if its other literals are already pooled) at
  the position after `fx_orbit64c_draw_r1`.
* Linking also needs the `_unresolved` 3 words (below), the hands/grid draws and the older bodies at 81-94% (`fx_b19_orbit_place`,
  `fx_b19_rings_draw`, `fx_orbit64c_draw_r1`, `fx_helix64b_*_r1`, `fx_halo33_*`, `fx_swarm128_draw_r1`).

### Leads for polishing
* b019 `_unresolved`: 3 words; the original returns the failed init's value straight from r3 (`bne` to the epilogue), ours keeps `ret` in r27
  with `if (ret == 0) {...} return ret;`; `return 0` inside plus `return ret` outside adds a branch, `if (ret != 0) return ret;` is worse.
* `fx_b19_step`: `w->sprog[i] = w->srate + (w->sacc * w->frame + w->sprog[i])` loads `srate` before `sprog[i]`; the original loads it after.
* `fx_b19_hands_draw`: try the corner sums inline (`quad.v[0].pos.x += sa + wid * sin(...)`) or reusing locals so the allocator coalesces.
* `fx_helix64b_place_r1` reads 15.4% in `equiv_check` but is the same algorithm as the original (checked by hand against the asm: duplicated
  induction variables for the two angles).

### Tools (`build/run27/` of this worktree)
`report_start.json` (objdiff report at the start), `fixcomment.py`. The run used `run24/drafts.py`, `run24/asm.py`, `run23/tcmp.py`,
`run25/stc.py`, `run9/run9_poolowner.py`, `run9/rodiff.py`, `run12/divscan.py`, `run21/pcchk.py`, `rollout/fuzzcmp.py` unchanged.

## Findings of the twenty-eighth C run (2026-10-17, Slifer and Kuriboh lane)

Completed **z163, z181** (Slifer the Sky Dragon) and **z034** (Kuriboh) in C: 190 of 233 modules have C for every function (187 at the
start of the lane + 3). `233 files OK`, `main.dol: OK`; fuzzy: no function dropped against the start report; `pcchk.py` clean for all three;
`stconst.py` finds no differing constant store into a work area; every original `divw` of the new bodies is an `FX_MOD`/`FX_DIV` in ours.
`equiv_check`: 0 WARNs in z163/z181, one in z034 (`fx_kuri_fade_draw`: `_savegpr`/`_restgpr` missing in ours; the target keeps the address of
the pool's 1.0f in r27 across the projection call and so saves r27..r31 through `_savegpr_27`, ours saves r28..r31 inline; the code is
otherwise equivalent, see Leads). No stand-ins; no existing shared `.inc` changed except a code-neutral extra parameter of
`fx_collect_targets_2_r1` (only z034 includes it; still exact).

### Slifer (z163, z181; `src/effect/lib/slifer/`, `fxslifer.h`)
* `slf/slf_unresolved.inc` (z276's shape: the pool-prefix unused locals, collect / `fx_init_tex23` / start, then the halo block that sets the
  halo's target mask, places and draws the halo on a scratch whose first Vec is the source, and ramps its four levels), `slf/fx_slf_init.inc`
  (0x924 start: textures 1, 0x25, 0x41, 0x17; progress `(s32)(i * -(lag * K + 0x4000)) / n` with a `u32` counter for the orbit, stream and
  strand sets, `(i * -0x4000) / 10` for the discs; the streams family's zero block with `s32 zero`), `slf/fx_slf_update.inc` (0xD60: the
  per-target loop of two beams with the `fx_beam_aim`/`fx_beam_mtx` statements written out, as in `fx_sup_update`, then the 14 calls and the
  streams family's light and progress code). New types `FxSlfCtl` (the FxOrb64Ctl fields plus the FxWaveCtl transform), `FxSlfWork` (0xA2C),
  `FxSlfScratch` (0x6180 = the frame's scratch area; the wave-shape and halo views reach 0x617C). z181's constants are `SLF_*` macros
  (`SLF_O_WIDTH`, `SLF_D_R`, `SLF_I_K`, `SLF_I_WIDTH`, `SLF_H_R`, `SLF_H_W`, `SLF_BEAM_A_UP`, `SLF_BEAM_B_UP`) in `z181.c`; one `.inc` per body
  serves both modules (registered under the same names).
* Fuzzy: `_unresolved` 99.69, `fx_slf_init` 96.4 (registers and one extra saved register), `fx_slf_update` 99.61.

### Kuriboh (z034; `src/effect/lib/kuriboh/`, `fxkuriboh.h`)
* A variant of the eight-chain effect (`fx_chain8_init_p1`/`fx_chain8_step`, b006/b013) at other offsets (`FxKuriWork`, 0x1DDC) with 80
  instead of 128 finale items, chains aimed at target `i mod nb`, per-target draws through a matrix kept in the work area (`mtx[3]`), and a
  screen fade (`FxFadeWork` of `fx_fade_init_p1`) drawn like one ring of `fx_slf_halo_draw`. Bodies: `kuri_unresolved.inc`, `fx_kuri_init`,
  `fx_kuri_step`, `fx_kuri_chain_place` (`fx_chain_place_r4`), `fx_kuri_pairs_place`/`_draw` (`fx_pairs128_place_r2`/`fx_pairs128_draw`
  without the start offset, drawn with `w->mtx[w->cur]`), `fx_kuri_motes_place` (`fx_motes128b_place` plus a second point at 1.2x on angles
  +0x4358), `fx_kuri_orbs_draw` (`fx_orbs3_draw_r3`, its second layer projected at its own point), `fx_kuri_fade_update`/`_place`/`_draw`.
  All written as text copies of their siblings (replacement lists), checked against the m2c diffs (`dd.py`).
* Fuzzy: `_unresolved` 99.96, init 98.1, step 99.98, chain place 99.93, pairs place 99.99, pairs draw 98.2, motes 99.89, orbs draw 91.5,
  fade update 99.69, fade place 49.7 (same code, other schedule), fade draw 90.0.
* Lever confirmed: two attachment points read into `Vec pt[2]` (not two Vecs) keep the second element's address in a callee-saved register
  (`_unresolved` 59 -> 9 words; the rest is an 8-byte offset of the int-to-float temporaries).

### Stand-ins needed before linking
* z163: `.rodata` ORIG-ONLY literals 40.0f, 0.4f (0x54..0x5C), 32.0f (0x6C), 8.0f (0x7C): a stripped library start state.
* z181: the same plus 10.0f (0x5C) and 64.0f (0xBC) (z163's start uses those two, z181's 20/200).
* z034: ORIG-ONLY 1.5f at 0x7C (probably the size factor of a stripped `fx_orbs3_draw`-family body).

### Leads for polishing
* `fx_kuri_fade_draw`: the target holds the 1.0f literal's address (`addi r27, r4, lbl_40@l` right after `fx_quad_texture`) and has an 8-byte
  bigger frame; one-pass loops, a `[1][4]` scratch with an indexed loop, a float local for the 1.0 argument (initialised or assigned) did not
  reproduce it (the halo draw gets the same hoist from its four-ring loop). `Vec pts[4]` declared before `FxPrim1 dead`, `u8` colour locals
  and two `f32` locals for the kept uv took it from 208 to 69 words.
* `fx_kuri_pairs_draw`: 8 bytes of frame short (an 8-class object below the dead prim); reading `w->cur` after `fn_800A1998` helped.
* `fx_kuri_fade_place`: same code, other schedule (the target computes the alpha first); try the halo-place lead (negated half sizes).
* `fx_slf_init`: registers only plus one saved register; `s32` counters were worse than `u32`.
* z034 `_unresolved`: the int-to-float temporaries sit 8 bytes higher in the target (an unused 8-class object?).

### Tools (`build/run28/` of this worktree)
Copies of run 26's tools with `build/run28/` paths (`dd.py`, `asm.py`, `drafts.py`, `fuzzy.py`, `pcchk.py`, `reg.py`, ...), `fsc.py` and
`fuzzcmp.py` (link1), `stconst.py`, `stk.py` (fn_update), `divscan.py`, `mscore.py`, `wire_z034.py` (z034's markers to includes plus the
name registrations), `start_report.json` (this lane's base), m2c drafts `m2c/z034_*.c`.

## Sibling sweep (2026-10-17)

Near copies of bodies that already have C, for 41 incomplete modules (list from the orchestrator's opcode scan
`near_scan/pairs_20261017.tsv`). **42 functions got C** (`equiv_check` MISSING 556 -> 514), no module completed (the closest are
b120, b159, b161 with 3-4 large functions and no sibling, then z088, b028, z269 with 5-6). Of them: 29 bodies by `retarget.py`
(33 instances: b027/b028 and b115/b124/b126 share a class), 1 init by `patch_init.py` (`fx_motes256_init_p4`, b045), 4 trail inits through the
`trail/fx_trail_init.inc` template (b152, z061, b017; b022 needs alpha 0x80: `fx_trail_init_b022.inc`), 2 free completions (z269
`fn_43_3CF8` and z088 `fn_24_4BB8` joined the classes of `fx_flare_draw_n1` and `fx_fn_update2_r1` once their callees were renamed:
class hashes include the callee names), and hand variants `fx_chain_step_b125` (calls b125's `fx_pairs128_draw_r6`), `fx_burst_step_z175`
(new type `FxBurst2` at the end of `fxlib.h`), `fx_halo33_draw_n4` (b017: no upper progress test), plus hand edits of retarget output
(`fx_scr9_place_r2` wobble radius 8.0, `fx_scrgrid_draw_r3` texture mode 8 and matrix `g[15]`). `233 files OK`, `main.dol: OK`; the 25
linked modules unchanged. No stand-ins, no new pragmas.

### Why the first passes failed, and what was fixed in the tools (copies in `build/sweep/` of this lane's worktree)
The first two passes (`try_pairs.py` over the 1.000 and >= 0.95 rows, 92 attempts) gave 7 bodies. Causes and fixes:
* **`m2cp.py`** resolved only `lbl_N_section4_*` pool symbols; some modules (b152, b177, z008, z175) name their pool `lbl_N_rodata_*`, so
  the drafts had no float values. Both namings (and accesses relative to a later pool symbol) are resolved now.
* **Field offsets from the asm.** `build/sweep/offmap.py MODA FNA MODB FNB` aligns the two *target* functions (registers masked) and
  prints every changed displacement and immediate plus `OARGS`: `--o=A:B` for every load/store/addi displacement (unchanged ones pin a
  field where it is; a number seen with two partners is left out) and `--i=A:B` for constants >= 0x10. `retarget.py` takes them: forced
  offsets are placed even when a sibling orders its fields differently (b027's `mode` at +0x24E0), a field only reached through an element
  (`shell_col[3]`) is placed from that element, `--i` overrides the draft-derived integer map. This alone turned most 1.000 rows from
  wrong C into exact-size bodies (the m2c-line alignment had mapped scratch offsets and angle seeds to the wrong partners).
* **`retarget.py` fixes:** an empty regenerated struct keeps the original type; comment-only lines and `#ifdef TARGET_PC` branches inside
  a struct are skipped (the GameCube layout is mapped); local `Fx*View` typedefs are regenerated like `*Work`/`*Scratch`; types such as
  `FxMbR1Work` (family headers) are found in every `include/effect/lib/*.h`; a skipped type is reported instead of being dropped silently;
  `--nodim` keeps every array dimension and `--dim=FIELD:a,b` sets one (the volley siblings have 2 or 4 shots of 64 sprites where b123 has
  12 of 32; the shot count is a runtime field, so nothing in the code gives the dimension); `--at=FIELD:OFF` resolves a number that is a
  field offset in two structs (z151's `src` at +0xCC while the scratch's `pts` stays at +0x18).
* **`build/sweep/tp.py`** (driver, same line format as `try_pairs.py`): adds the `offmap` arguments, copies the anchor module's family
  header includes into the target module, registers a draft with no mapping at all under the anchor's own `.inc` ("reuse"), retries once with
  `--nodim`, re-splits the module after a rollback (a rollback restores `symbols.txt` but the split asm kept the failed attempt's names, and
  the next m2c draft of that module came out empty), and refuses a pair whose target draft is empty.
* **`near2.py`** ranks the anchors per missing class by a finer score (masked words that differ outside loads/stores x 10 + differing
  displacements): the scan's best sibling was often a family member with other dimensions (`fx_mz_draw` for the full-density `fx_mb_draw`
  siblings of z132/b027/b028, which differ only by a constant shift). `mk2.py` writes `tp.py` lines from it; `mkpairs.py` from the scan;
  `variant.py` writes a variant `.inc` with plain/regex substitutions and an optional struct block.
* **A gate blind spot:** `gate.py` masks every float load/store displacement as a pool access, and `equiv_check` does not compare float
  field offsets either, so two accepted retargets had wrong float fields (`fx_wave_rings16_r1`: the copied point of each 0xCC-byte
  record is at +0x78 in z061, not +0x34; `fx_scrband2_draw_r1`: z269's rings have 17 points, so the tables hold 34 entries and the
  second loop reads `k + 18`/`k + 17`). Both fixed. `build/sweep/fcheck.py MODULE FUNC ...` aligns target and ours and lists differing
  non-pool displacements; it also flags a different base register (z171's grid tables, z175's pools addressed per element, both checked by
  hand and equivalent), so read its hits. **Run it on every retarget**; the batch drivers should get it as a fifth gate check.

### Rows tried and rejected
About 330 attempts over 155 rows (several anchors per row). Most rejections: "poor alignment" of `--near` rows (about 90: real code
differences, which `retarget.py` cannot write; these need a hand edit like `fx_halo33_draw_n4`), "instruction mismatch"/"size differs"
(dimension or count changes: z151's bursts 12 -> 16, z069/z121's ring counts 8 -> 16 and 10 -> 12/16 with the `/10` divisions, z094's
pairs draw, the orbit64 draws), `equiv_check` WARNs (other constants), and the volley family's overlaps before `--dim`.

### WARNs and fuzzy
`equiv_check` WARN total 112 (start 109): the four new trail inits carry the documented trail-init WARN of the template (`0xfffd4000`
built as `lis`/`addi`, see "Known WARNs", rite family trail inits); every other new body is OK or NOTE. Fuzzy against the start
build: 7 rose, 2 dropped by pool displacements only (z132 `fx_orbit64c_place_r3` 88.328 -> 88.324, b152 `fx_trails_draw` 92.362 -> 92.359:
new bodies add literals in front of theirs).

### Left for the next run
* **z151** (6 left): the step `fn_33_E30` (0xC04, larger than `fx_surge_step`), the init `fn_33_59C`, `fn_33_1CD8` (0.93 to b084's
  `fx_tr48_rings_draw`), the bursts place/draw (16 bursts where the surge family has 12: `offmap` gives the map; dimensions by `--dim`) and
  `_unresolved`. Its work area is `FxSurgeWork` with the head re-laid (src at +0xCC, the rest +0x78).
* **z269** `_unresolved` is `osb/osb_unresolved.inc` with other frames (0x19/0x50/0x64 -> 0x46/0x8C/0x96), the flare part at +0x614 and
  its own update/init (`fn_43_FF0`, `fn_43_1734`, both still without C).
* z069/z121 orb rings (8 -> 16 rings, 10 -> 12/16 with `/10` -> `/12`): hand variants with `--dim`; b105/b045 init near rows.
* Near rows with one or two structural differences (like the halo draw): `offmap.py` lists the unaligned instructions; write the variant
  with `retarget.py` plus the pins, then edit the condition by hand.

### Leads for polishing
* `fx_burst_step` (b039, b044, z175) is 11 words longer than the target in all three: the anchor addresses each pool entry through an
  element pointer where the target uses the base with large displacements.
* `fx_trail_init.inc` (the trail-init WARN in about 18 modules): the target builds the unrolled progress step `-0x2C000` with one `addis`.

## Correctness audit (2026-10-17)

The sibling sweep found that `gate.py` masks every float load displacement and `equiv_check` compares no field offsets.
This lane checked every function instance present in both objects (3,636, of which 567 are retargeted or patched bodies:
`*_rN`, `*_nN`, `*_pN`, `*_tN`, `*_<module>`) with two new checks (scripts in `build/audit/` of the lane's worktree, to go to
`build/cw/worker_tools/effect_modules/audit/`):

* **`fcheck2.py`**: aligns target and ours (registers masked), drops pool accesses (anchor register, also through spills),
  stack accesses (r1 and registers holding r1 + k), then compares displacements of loads, stores and `addi` field
  addresses by width class (`lwz`/`lfs` alike). A displacement only one side uses is class **H**; groups moved by one
  constant (element pointer against base + displacement) are **S**; accesses that agree once the base is followed as
  parameter + offset are taken out; count-only (reload/CSE) **C**, order-only **P**, `addi`-only **A**. Only H needs reading.
* **`constchk.py`**: constant stores keyed by displacement and width (not base register) and constant arguments per callee
  (texture ids of `fn_8008FC84`). Linear register tracking: values set before a branch and stores reached by another path
  give noise (checked: `fx_beam_step`, `fx_path*_update`, `fx_rings6/12_place`, b070).

Real fixes (all GameCube objects of linked modules unchanged; the fixed bodies are in no linked module):

| Module(s) | Body | Was | Now | Effect |
|---|---|---|---|---|
| b001 b003 b006 b013 b125 b127 z034 | `fx_chain_draw` (+`_r1`, `_r2`) | ring layer: middle colour inside, rim outside | centre colour inside, middle outside; rim entry never read | chain discs' outer ring colour |
| b023 | `fx_orbit64b_draw_r1` | frame at +0x30 | +0x40 | odd-frame stream width |
| z132 | `fx_orbit64c_place_r3` | progress at +0x38 | +0x54 | stream positions and alpha |
| z088 | `fx_fnhelix_draw_n3` | struct misaligned (`u8 pad0` then the texture pointer: every field 4 late), always 2 helices | fields at the original offsets; the second helix only while `ke4 + 1 >= ke8` | helix widths, colours, count |
| b018 b020 b021 b024 b029 b030 b098 b101 b153 b158 | `fx_wave_update` | ring spread from `rate_life` (+0x238) | `step` (+0x23C), like `fx_wave_init` | ring life spacing (0x6000 instead of 0xA000) |
| b020 b021 b024 b029 b030 b098 b101 b158 | `fx_wave_init_b` (+`_p1`.._p8`, `fx_wave_init_p2`) | per-ring colours copied from `fx_wave_init` (0x20 0x40 0x80 / 0 0 0x80) | each module's own seven bytes (+0x518..+0x578) | ring shape colours |
| b073 b146 | `fx_rib_draw` | second ring radius `uv.v` | both rings `uv.u` (`uv.v` never read) | outer ribbon ring size |
| b013 | `fx_chain8_init_p1` | texture id 0x28 | 0x29 | second texture |
| b084 | `fx_tr48_init` | trail colour 0x40 0x80 0xFF (b119's) | 0xFF 0x60 0x20 | trail colour |
| b021 | `fx_trail_init_b021` (trail init template) | alphas 0xFF | 0x80 (`FXTI_ALPHA`) | trail alpha |
| b075 | `_unresolved` | ribbon spawn skips `mode` | `rb->mode = 0` (work is cleared at start, so no visible change) | none |
| b018 b020 ... (10) | `fx_wave_ring` | dead `else` copies `ring[0]` | `rec[0].dst` (+0xC); `sel` is always 0 | none |

Equivalent hits (kinds): base register or element pointer against base + displacement (`fx_scrgrid_draw_r1/_r3`,
`fx_burst_step` + `_z175`, `_unresolved` pool spawns, `fx_b7_part_init*`, `fx_motes256_init*`, `fx_trails_draw`,
`fx_wave_rings16_draw`, `fx_b19_*`, `fx_arc_*`, `fx_dual256_step`); byte copies against one word copy (`fx_b19_rings_draw`,
`fx_spire_rings_draw`); pointer walks and pre-decrements (`fx_spline3`, `fx_splines_step`, `fx_motes_step`, `fx_*bolts_step`);
dead branches the original keeps (`fx_beam_init` + `_p1/_p2`: the `else` scaling by +0x2C is never taken; `fx_sphere64_place`);
loop unrolling (`fx_wave_init*` stores); `fx_wave_update`/`fx_wave_init*` store `done_n` (+0x874) as a halfword (`sth`): typing
it `s16` is right and lowers the word diff by one, but objdiff's fuzzy for `fx_wave_update` drops (97.24 -> 96.58), so it
stays `s32` (never read; lead for polishing).

Fuzzy: every fix rose except the wave colour fixes (`fx_wave_init_b`, `_b_p1`, `_p3`, `_p5`, `_p6`, `_p8`: -0.2 to -1.0,
register allocation of the now distinct constants); kept because the old values were wrong.

`layout.py` (struct offset comments against the layout CodeWarrior gives) found only the z088 struct; it does not parse
`FX_P32` members (false hits in `fxlib.h`).

Left for the coverage lanes (only their modules include them): b137 `fx_wave_ring_r1` (same dead-branch copy as
`fx_wave_ring`, `ring[0]` for `rec[0].dst`), z175 `fx_burst_step_z175` (element-pointer hits, equivalent as in the anchor).

## Findings of the twenty-ninth C run (2026-10-17, duet and scr80 family lane)

Completed **b115, b124, b126** (the duet family) and **b027, b028** (the scr80 family) in C: 197 of 233 modules have C for every function
(192 at the start + 5). `233 files OK`, `main.dol: OK`; fuzzy against the start build: 19 rose (7 to 100%), 0 dropped; `equiv_check` total
WARN unchanged at 113 (0 WARN in the five modules; NOTEs only: counts of `0x4000`, `32`, `4`, the orbit draw's `extsh`); `pcchk.py` clean for
all five; `fcheck.py` clean on every new body except one benign hit (`fx_scr80_helix_draw`: the target copies the origin from registers where
ours reloads it from the stack); `stconst.py` shows only base-register differences on the inits and `_unresolved`; the only original `divw`s of
the new bodies (`fx_s80b_draw`'s atlas scroll) are `FX_MOD`s. No stand-ins, no new pragmas, no shared `.inc` changed. Every body was written by
hand from the m2c drafts and the nearest sibling (`build/run26/dd.py` diffs); no retarget.

### Duet (b124, b115, b126; `include/effect/lib/fxduet.h`, `src/effect/lib/duet/`)
* `FxDuetWork` (0x2590 at +0x30C; the earlier stopped duet attempt's hand-off header, checked against the init and step drafts and renamed
  after the volley family) and `FxDuetScratch` (0x279C; the shared callees' views end at 0x279C). `FxDuetTop` is the module argument.
* Bodies: `duet_init.inc` template with the wrappers `fx_duet_init` (b124), `_p1` (b115), `_p2` (b126) (`DUET_I_*` constants; 99.3%),
  `duet_step.inc` template with `fx_duet_step` (b124, b115; spark-pair draw `_r4`) and `fx_duet_step_r1` (b126; `_r7`) (98.2%; the volley step
  with the streaks, motes, rings and the motes' kind switch; the aim helper is a local copy `fx_duet_aim` of `fx_volley_aim`),
  `fx_duet_place` (85.0%), `fx_duet_rings_place` (99.8%, `fx_volley_trail_place` with two rings per shot), `fx_duet_motes_place` (99.6%),
  `fx_duet_motes_draw` (84.4%), `fx_duet_streaks_draw` (92.0%, the surge streak draw per shot). The three `_unresolved` bodies are in their
  modules (97.6-97.7%); all three keep going after the start (no `return` in the `cmd >= 0` branch), b126 has no camera code.

### scr80 (b028, b027; `include/effect/lib/fxscreen_mesh80.h`, `src/effect/lib/screen_mesh80/`)
* `FxScr80Top` (0x3EA8) is `FxScrMeshTop` with `pb[80]`/`lapb[80]`, everything after them 0x80 further on, `tex[6]` (no sort depth) and the
  light position at the end; generated from fxmesh.h by `build/run29/mk_scr80.py` (member names keep the b032 family's numbers).
* `fx_scr80_step` (97.8%): `fx_scrmesh_step` without the depth projection, other callees, the volley light (at the trail head) and the
  light-phase slip of handbook 3.7. Scratch `FxScr80Scratch` 0x50B0 (frame 0x51F0 like the target; the b032 family's 0x3FB0 left the frame 0x1100 short of the callee views).
* Copies: `fx_scr80_orbit_draw` (`fx_orbit64b_draw`, 80 x 8, sort key 0, `s16` uv counter; 88.5%), `fx_scr80_helix_draw` (key 0; 91.1%),
  `fx_scr80_swarm_place` (`fx_swarm128b_place` +0x80, flagged sparks double the wobble base; 99.6%). Inits: `scr80_init.inc` template from
  `fx_scrmesh_init_p3` with `fx_scr80_init` (b028) and `fx_scr80_init_p1` (b027) (96.0%; `build/run29/mk_scr80_init.py`).
* b028 `_unresolved`: `funnel/beam_unresolved.inc` with `BM_TOP FxScr80Top`, `BM_START 0xA`, the joints 0x50/0x32 and the source raised by 12
  (97.4%).
* b027's second part `FxS80BWork` (0x2FA0, right after the beam): `fx_s80b_init` (97.5%), `fx_s80b_step` (98.3%), `fx_s80b_place` (98.4%),
  `fx_s80b_draw` (92.2%; `fx_pb31_draw_bc` without ring B); b027 `_unresolved` **exact** once the second area is addressed as
  `(FxS80BWork*)(b + 1)` (the target adds 0x3EA8 to the beam pointer; `&w->part` added 0x41B4 to the controller and gave a WARN).

### Stand-ins needed before linking (`data_check.py --modules`)
* b124, b126: 8 bytes `12.0f, 3.0f` at `.rodata` 0x68; b115: `3.0f` at 0x6C and `10.0f` at 0x74 (stripped library start states).
* b027, b028: 16 bytes `10.0f, -320.0f, 240.0f, 0.03125f` at 0xB0 (a stripped screen-space body); b027 also `12.0f, 1.5f` at 0xD4.

### Leads for polishing
* `fx_duet_place` (85%) and `fx_duet_motes_draw` (84%): registers and the order of the clamps; the place's disc point is written x, y, z with
  the `sin` call between y and z in the target.
* `fx_scr80_orbit_draw`: the target's frame is 8 bytes larger (another 8-class local) and keeps the uv base in f28.
* `fx_scr80_helix_draw`: frame 0x170 vs ours 0x150 and one more saved GPR (r17): the target keeps the projected origin in r29-r31.
* `fx_scr80_init`/`_p1` (96%): the 80-band loop is unrolled by 8 ten times in the target; try `int`/`s32` counters.

### Tools (`build/run29/` of this worktree)
`setup.py` (copies of the run 26 tools with run29 paths: `dd.py`, `drafts.py`, `asm.py`, `fuzzy.py`, `pcchk.py`, `reg.py`, `missing.py`,
`pv.py`), `wire_duet.py` (duet markers to includes and the three `_unresolved` bodies), `mk_scr80.py` (FxScr80Top from FxScrMeshTop),
`mk_scr80_bodies.py` (the orbit/helix/swarm copies), `mk_scr80_init.py` (init template from `fx_scrmesh_init_p3`), `wire_scr80.py`,
`start_report.json`, m2c drafts `m2c/`.

## Findings of the thirtieth C run (2026-10-17, rocket family lane: b120, b161, z175, b159, b105)

Completed **b120, b161 and z175** (Rocket Warrior's special attack) in C: 195 of 233 modules have C for every function (192 at the start).
b159 is down to its `_unresolved` (0x13C4), b105 to seven functions. `233 files OK`, `main.dol: OK` (after merging main at `fa12de86`);
`pcchk.py` clean for all five modules; `fcheck2.py` on every new body and the three `_unresolved`: no hit (only perm/count/shift-only pairs:
store order, and the pointer form of the alpha loop in the b105 init). Fuzzy against this lane's start report: 42 rose, 0 dropped in this lane's
modules (6 `fx_wave_init_b*` instances dropped by up to 1% through the audit merge, not this lane). `equiv_check`: 0 WARN in b120, b161, z175,
b105; **one WARN in b159 `fx_b159_bridges_step`** (total 114, see below).

### New files (all hand-written from m2c drafts and the asm; no retargets)
* `include/effect/lib/fxrocket.h`: `FxTri60` (three colour/uv/pos vertices, tag 0x60), `FxQuadC` (one colour, four positions, tag 0x48),
  pool entries `FxRktTube` (0x34), `FxRktSpark` (0x20), `FxRktPrism` (0x24), `FxRktBeam` (0x3C), `FxRktRing` (0x3C), `FxRktFlake` (0x34),
  `FxRktPrismPts`, the free-slot searches `fx_find_free_rkt_tube`/`_spark`.
* `src/effect/lib/rocket/`: `fx_rkt_tubes_step` (b120, z175; 36 masked words), `fx_rkt_sparks_step` (b120, z175; colours through an inline
  `fx_rkt_mix` helper with by-value colour parameters, which gives the original's extra colour slots), `fx_rkt_hprisms_step` (b161, z175;
  **exact**, `fx_prisms_step` with a homing head; the target point is read into `corner[0]`, which the original reuses), `fx_rkt_beams_step`
  (b161; **exact**, `fx_beams_step` without `drot` and with a sideways scale), `fx_rkt_rings_step` (b161; two quads per segment meeting at the
  middle circle, each with its own block of UV templates; 43 words), `fx_rkt_flakes_step` (z175; 4 words, division form for the halves).
* `include/effect/lib/fxb159.h`: `FxStripB` (0x34, `FxStrip` without the texture pointer), `FxB159Bridge` (0x2C).
  `strip/fx_strips_step_b159.inc` (82.6%, NOTE), `strip/fx_b159_bridges_step.inc` (96%, WARN).
* `b7/fx_b7_part_init_b105.inc` (b105 `fn_113_728`): `fx_b7_part_init_p1` with base 0x150, rate 0x10, alpha 0x20, wave height 10.
* `_unresolved` of b120 (`B120Work`, 0x3F04), b161 (`B161Work`, 0x1DD8, plus a module `.bss` pointer `fx_b161_last` that the start writes and
  nothing reads), z175 (`Z175Work`, 0x3898) in the module sources: equiv OK, fuzzy 93-95%. b120 includes `common/light_step.inc` after the
  sparks step (the `{0, 0, 2}` template sits right before `_unresolved`'s literals). The colours are `static const` in pool order.

### The WARN in b159 `fx_b159_bridges_step`
`H store widths: target 2x stw, ours 0x stw` (and one `stb`): the store set is identical, but the original keeps the address of the second
position prim (`qb`, at r1+0x190) in r30 and writes its header word through `0(r30)`, which `equiv_check` counts as a non-stack store; ours
addresses it from r1. The original also saves one more FPR (frame 0x250 against 0x240). Tried: `FxQuadPos* pb = &qb` (folded back to r1),
`FxQuadPos qe[2]` (same), a `GfxPrim* hb = &qb.hdr` for the header (gets r30, but MWCC then hoists the reads of `qb.pos` out of the loop:
not equivalent, rejected). The C is behaviourally equal (checked store by store with `run30/ops.py`); a link lane should find the shape.

### Stand-ins needed before linking
Not checked with `rodiff` (none of the three is close to linking: the step bodies are 94-97%).

### Leads for polishing
* `fx_rkt_sparks_step`: the original stores five colour words (A, B, B, B, A at sp8..sp18); the inline mix helper gives four. Perhaps a second
  helper level or a third colour local.
* `fx_rkt_rings_step`: register order only after the block split; try the u8-colour and counter levers.
* `fx_strips_step_b159`: the atlas branch loads the UV template words before the cell (`lwz` from the pool), unlike `fx_strips_step`: the
  original has `GfxUV t[4]` initialised from a template here.
* b161/z175 `_unresolved`: the original frames are 0x10 larger (an extra 16-class object: probably a separate Vec for the start's angle
  computation).

### Left
* b159 `_unresolved` (0x13C4): one spline (`fx_splines_step`, x1, with a point list at +0x28 and an `s16` index table cleared to -1 at
  tick 0x1C), debris spawned from a table of ten point pairs at +0x2208 with `((rand() >> 4) % 2) * 200 - 200` offsets, a light, a shake and
  `fx_burst_step`; returns `frame == 0x26`. m2c draft in `build/run30/m2c/b159__unresolved.c`.
* b105: `_unresolved` (0.86 to b019's), `fn_113_404`, `944`, `C24`, `1130` (0.82 to b084 `fx_tr48_trail_draw`), `12A8`, `1648` (0.76 to
  `fx_volley_trail_draw`).

### Tools (`build/run30/` of this worktree)
`rep.py` (literal multi-line replacements from a spec file: the Bash tool refuses `sed` with variables in worktree agents), `splice.py` (puts
an `_unresolved` body file at a module's marker), `sync.py` (`module_bodies.py --apply-names` and `--sync`, then restores every other
module's source: the sync also rewrites z034, z163 and z181 now), `reg.py` (registry lines, refuses duplicates), `addhdr.py` (family header
include), `calls.py`/`ops.py` (n-th call or matching lines of target and ours), `rowords.py` (original `.rodata` words), `m2cpj.py` (`m2cp.py`
over `run10/m2c_jt.py`: pool-resolved drafts of functions with jump tables), copies of run 28's tools with `build/run30/` paths, m2c drafts in
`m2c/`, `start_report.json`.

## Findings of the thirty-first C run (2026-10-17, wave and Slifer family lane)

Completed **z110, z061 and b137** in C (three of the five modules of the brief): 195 of 233 modules have C for every function (192 at
the start). z121 and z069 (the ring variants) were not started. `233 files OK`, `main.dol: OK`; fuzzy: no function of this lane dropped
(the six `fx_wave_init_b*` drops in b020/b021/b029/b098/b101/b158 against the lane's start report come from the correctness audit merged
from main, commit `25172fb1`, not from this lane); `pcchk.py` clean for the three modules; every original `divw` is an `FX_DIV`/`FX_MOD`
(`divscan.py`); `stconst.py` clean on the inits and `_unresolved`s; `fcheck2.py` hits only unrolling/base-register pairs (read by hand).
No stand-ins; no existing shared `.inc` changed except b137's own `fx_wave_ring_r1` (dead branch, see below).

### z110 (Spike Seadra; `include/effect/lib/fxslifer_beams.h`, `src/effect/lib/slifer_beams/`, `src/effect/lib/slifer/*_z110.inc`)
* Slifer's skeleton (`fxslifer.h`) with one beam per target and no halo: `FxZ110Work` (0x7CC; FxSlfWork with the sets O = 32, S = 48,
  I = 32 and the helix block 0x260 earlier), `FxZ110Scratch` (0x47F0, the original frame), strands views `FxZ110StrandsWork/Scratch`.
* Retargets (`retarget.py` + `sweep/offmap.py` pins): `fx_orbit64e_place_z110`, `fx_rings2x2_draw_z110`, `fx_streams48_place_z110`,
  `fx_discs10_place_z110`, `fx_discs10_draw_z110`. Hand copies: `fx_orbit64e_draw_z110` (32 x 7 points), `fx_strands32_place_z110`,
  `fx_streams32_draw_z110` (32 strands of 11 points, one beam matrix per target, frequencies 8/23, amplitude 768),
  `fx_z110_init`, `fx_z110_update` (the per-target loop is fx_slf_update's beam loop without the k loop and without `ctl->pos` updates;
  the streams wrap at 0x4000, the strands at `lag * 32 + 0x4000`). `_unresolved` (in `z110.c`) **exact**.
* Pool: the init sits at its address position (before the update), not after `_unresolved` (its literals precede the update's).

### z061 (Orion the Battle King; `include/effect/lib/fxwz061.h`, `src/effect/lib/wave/*_z061.inc`)
* `FxWaveZ061Work` = FxWaveWork with a block inserted at +0x2C (`ntarg`, `pts30[6]`, `mtx[6]`, `tgt16[16]`), every later field +0x1AC
  (generated by `build/run31/mk_fxwz061.py`); `FxWaveZ061Scratch` = source, `dir[6]`, `mag[6]`, then the b018 scratch at +0x44.
* **Per-ring target index:** the wave draws index `w->mtx[w->tgt16[e]]` and the ring points scale by `s->mag[w->tgt16[e]]`; the asm
  reads `+0x198` through the ring's own pointer (`var->unk198` with the pointer stepped by 4 per ring), which a first reading takes for
  a single `cur` field. `gate.py`/`fcheck` do not see the difference (same displacement); read the stepping of the base register.
* Bodies: `fx_collect_targets_n_z061` (exact; stores the target count at +0x338), `fx_wave_rings16_pts_z061`, `fx_wave_rings16_draw_z061`,
  `fx_wave_discs_draw_z061`, `fx_wave_fields_draw_z061`, `fx_wave_helices_draw_z061`, `fx_wave_ring_z061`, `fx_wave_init_z061`
  (`tgt16[e] = e % ntarg`), `fx_wave_update_z061` (scratch 0x5E10 so the frame matches; light descriptor as a block-scope template, which
  cleared two `equiv_check` float WARNs), `_unresolved` (in `z061.c`) **exact** (`if (ret == 0) ret = trail_init(...); return ret;`).
* `done_n` (+0x874 in b018, +0xA20 here) is a **halfword** in every wave module (`sth` in init and update); `fxwave.h` types it `s32`,
  so the shared `fx_wave_init*`/`fx_wave_update` write a word (equivalent on the console only because the next two bytes are padding;
  a reader of the halfword would see 0 instead of 1). Typed `s16` in `fxwz061.h`/`fxwb137.h`; `fxwave.h` left for the orchestrator.

### b137 (`include/effect/lib/fxwb137.h`, `src/effect/lib/wave/*_b137.inc`, `arc/*_b137.inc`, `b7/fx_b7_disc_draw_b137.inc`)
* `FxWaveB137Work` = FxWaveWork with twelve rings and three halfwords after `col1` (+0x1E8..+0x1EC, the arc draw's texture window),
  size 0x70C (generated by `build/run31/mk_fxwb137.py`); the arc part (FxArcWork) follows. Update scratch `FxWaveB137Scratch` 0x47C8.
* Bodies: `fx_b7_disc_draw_b137` (exact), `fx_wave_rings12_b137` (exact), `fx_rite_w_draw_b137` (retarget), `fx_wave_table_draw_b137`
  (retarget; the depth bias by the second radius is always on), `fx_arc_init_b137` (its own 21 id pairs), `fx_wave_fields_b137`,
  `fx_wave_helices_b137` (a source is copied only while its flag is 0; helices record `live[e]`), `fx_wave_twist12_b137` (ring points
  twisted by two circles), `fx_arc_draw_b137` (the arc draw over the twelve rings with all three bands, texture step 1/4),
  `fx_wave_init_b137` (from z061's init values), `fx_wave_update_b137` (life wraps, fin == 2), `_unresolved` (in `b137.c`).
* The controller of `_unresolved` must be a 0x30C-byte view (`FxSlfCtl`): `(FxWaveCtl*)arg + 1` is +0x2D0 (`fcheck2` caught it as an
  `addi 0x30c` / `addi 0x2d0` pair).
* `fx_wave_ring_r1` (only b137 includes it): the dead branch copied `ring[0]`; it is `rec[0].dst` (+0xC), as in `fx_wave_ring`.

### WARNs
Total 114: one new, `fx_wave_init_b137` (`_savegpr`/`_restgpr` missing: the target saves r27..r31, ours two registers; the target unrolls
the colour loop by 4, ours by 6; same stores, checked with `stconst.py` and `fcheck2.py`). z061 keeps its five documented WARNs
(trail-init template, `fx_wave_fields_r1`/`fx_wave_helices_r1` constant 3, `fx_wave_ring_draw_r1` field offset 8, `fx_trails_draw`
mulli 12), b137 its `fx_wave_ring_draw_r2` one.

### Stand-ins needed before linking
`data_check --modules`: z110 clean (47 objects); z061 ORIG-ONLY literals 32.0, 0.8, 0.3 (`.rodata` 0x90..0x9C) and 30.0, 5.0, 20.0,
1.5, ... (0xBC..0xD0): stripped library start states, need a `*_dead.inc` stand-in or the real library init included uncalled; b137
all contents present but 24 of 44 objects in another order (source order of the inits/`_unresolved` to be found).

### Left for the next run
* **z121, z069** (ring variants of the vortex family): untouched; see the sibling sweep's notes (8 -> 16 and 10 -> 12/16 rings with
  `/10` -> `/12`).

### Leads for polishing
* `fx_wave_init_z061`/`_b137`: the target splits the colour loop's zero stores differently and unrolls by 4; ours unrolls by 6 (b137) and
  is 46/29 words longer. `fx_z110_update`: 31 words (stack temporaries 8 bytes apart, one `fmuls` order in the light lerp).
* `fx_wave_update_z061`: frame and registers (`_savegpr_21` vs 22); the per-target loop's locals `a`/`b`/`d` sit 36 bytes apart.
* `fx_wave_rings16_pts_z061`: the target hoists `&mag[tgt16[e]]` as an offset (`tgt * 4 + 0x54`); a pointer local got 199 vs 198.
* `fx_wave_helices_draw_z061`: widths loaded at the top of each ring (done); colour stores still scheduled differently (donor too).

### Tools (`build/run31/` of this worktree)
`reg.py` (register + `--apply-names` + `--sync`, restores module sources outside the lane), `rt.py` (offmap + retarget without rollback,
then score and `equiv_check`), `sub.py` (literal substitutions), `fixtgt.py`, `mk_fxwz061.py`, `mk_fxwb137.py` (generate the shifted
wave work types from `fxwave.h`), `mk_z061_update.py`, `mk_b137_update.py`, `mk_z110_update.py`, `mk_arc_init.py`, `mk_arc_draw.py`,
`hdr_z110.py`, `protos_z061.py`, `fin_b137.py`, `wire_z110.py`, `start_report.json`.

## Findings of the thirty-fourth C run (2026-10-17, b159, b105, b178, z298, z267)

Completed **z267** (Solar Shine; Giltia the D. Knight, Dunames Dark Witch) and **b159** in C: 202 of 233 modules have C for every function
(200 at the start). b105, b178 and z298 were not started (budget). `233 files OK`, `main.dol: OK`; fuzzy against this lane's start report:
6 rose (4 to 100%), 0 dropped; `equiv_check` total WARN unchanged at 114 (0 WARN in z267; b159 keeps run 30's `fx_b159_bridges_step` WARN,
`_unresolved` OK); `fcheck2.py` on every new body: 0 hits of any class; `constchk.py`: no difference in z267, only call-argument registers of
`rand`/`fn_800AD180` (no arguments) in b159; `stconst.py`: only the base register (r30 against r31) in b159; `pcchk.py` clean for both;
`data_check.py --modules`: `.rodata` of z267 and b159 identical (no stand-in needed). No `divw` in either module's original. No shared `.inc`
changed; no stand-ins, no pragmas. Every body hand-written from the nearest sibling and the m2c draft (no retarget: `retarget.py` refused
most z267 pairs with "overlap", the work fields move into the gaps of the donors' views).

### z267 (`include/effect/lib/fxscreen_ribbon_multi.h`, `src/effect/lib/screen_ribbon_multi/`)
* The scr9 family (b009/b079 screen ribbon) with up to six targets: `FxZ267Ctl` (the `FxOrb64Ctl` controller with the transform part of
  `FxWaveCtl` named), `FxZ267Work` (0x2DDC at +0x30C: the scr9 work with the six target points at +0x40, the rings2x2/helix block at +0xB8,
  twelve model shells, six target matrices `tmtx` at +0x27E4 and 64 sparks) and `FxZ267Scratch` (0x1624, padded to 0x2000 under
  `TARGET_PC`; larger than every callee view: scr9 place 0x1624, model8 mtx 0x834, helix 0x3C8, band2 0x22C).
* Exact: `_unresolved` (`fx_collect_targets` first, then the init; the target points are taken on frame 0 but averaged every frame), the init
  `fx_z267_init`, `fx_mb_draw_z267` (`fx_mb_draw_r1` around `src`, key 4 x `ribbon_k`), `fx_model12_draw_z267` (twelve shells),
  `fx_motes64_place_z267` (positions relative to their origin), `fx_scr9_draw_z267` (layers swapped, both quads drawn),
  `fx_rings2x2_place_z267` (group origins are the line ends a and b). Near: `fx_z267_step` 99.6% (2 register words; the depth of the nearer
  line end through a dead `FxPrim1` is the ribbon's sort key, and the spark draw runs once per target after placing the controller matrix
  there), `fx_sparks64_draw_z267` 99.9% (2 register words), `fx_helix32_place_z267` 86% (`fx_helix64b_place_r1` with 32 points; the angle
  products are computed before the frame test).

### b159 (`include/effect/lib/fxb159.h`)
* `B159Work` (0x3D78, cleared at the start): spline history and `FxRibbon2 rb[2]`, `FxDebris[100]`, `FxDisc[3]`, `FxRing[4]`, `FxBeam[8]`,
  `FxB159Bridge[20]`, `FxStripB[20]`, the 20-point line `pts`, `FxLoop[20]`, `FxCamShake`, `FxBurst`, `FxLight`, the 256-byte noise table.
  `FxB159Bridge.k4` (+0x4, set to 1, never read) named; `fx_find_free_stripb` / `fx_find_free_b159_bridge` added.
* `_unresolved` 93.1% (equiv OK; 1263 against 1265 words): the frame switch (0x1C spline, 0x26 the hit, 0x5F returns 5), the debris spawned
  from every other line point on frames 0x2B..0x3D, `fx_light_step` (included right before `_unresolved`: its `{0, 0, 2}` template sits after
  -1.0f and before the colour statics, as in the original pool), the shake, nine steps; returns `frame == 0x26`.
* The loop pool holds 20 entries but the start searches 23 (`fx_find_free_loop(w->loops, 23)`, as the original): 20 loops are spawned once,
  so the search never passes entry 19 (handbook 7.1).

### Leads for polishing
* b159 `_unresolved`: the original keeps the work pointer in r31 (`mr r31, r26` copy at entry) and has a frame 0x10 larger (one more 16-class
  local, probably a separate Vec for the strips' angle computation, which ours writes into `v`); try the copy-into-typed-local lever.
* `fx_helix32_place_z267`: register order of the two angle products and the amplitude; try the operand forms of `spin / 4 * frame`.
* `fx_z267_step` / `fx_sparks64_draw_z267`: two register words each (loop counter r26/r27 and the spark pass's `cur`/`base`).
* z267 is close to linking: besides these three, only `fx_helix64b_draw_n1` (run 28's retarget, 95 masked words) is not exact.

### Left
* b105 (seven functions; the main work at +0x30C is 0xC9C bytes, the b7 part at +0xFA8; `fn_113_404` is the main init (three textures,
  64 progress values / 64, colours 0x70 0x70 0x70 0x80, two 16-entry tables), `fn_113_944` the main step called from stage 1), b178 (8),
  z298 (12; `_unresolved` 0.94 to z276's orb64 template). m2c drafts of all of them are in `build/run34/m2c/`.

### Tools (`build/run34/` of this worktree)
`setup34.py` (copies run 30's tools with run34 paths), `allsc.py MOD [FN...]` (compile once, size / diff words / masked words per function),
`offs.py` (field offsets per base in an m2c draft), `offs2.py MOD FN` (displacement sets of ours and the target: finds a layout shift),
`cls.py` (class sharing per function from `build/bodies.tsv`), `show.py` (typedefs and signatures of library bodies), `td.py` (a typedef by
name), `fc.py MOD FN...` (fcheck2 + constchk), `rep.py` (now writes LF), `sync.py` (restores every module source but this lane's), m2c drafts
in `m2c/`, `start_report.json`.

## Findings of the thirty-third C run (2026-10-17, vgrid, volley-kuri and b085 lane)

Completed **b102, b107, z094, b085** in C: 201 of 233 modules have C for every function (197 at the start + 4). `233 files OK`,
`main.dol: OK`; fuzzy against the start build: 16 rose (3 to 100%), 0 dropped; `equiv_check` total WARN unchanged at 113 (0 WARN in the four
modules); `fcheck2.py` 0 H hits on every new body; `stconst.py` shows only base-register and stack-offset differences; `pcchk.py` clean for the
four; the twelve original `divw`s of z094 are all `FX_DIV`/`FX_MOD` (b102, b107, b085 have none). No stand-ins, no new pragmas, no shared
`.inc` of another lane changed. Every body was written by hand (templates or copies of the nearest sibling with replacements); no retarget.
b125 was not started (see "Left for the next run").

### vgrid (b102, b107; `include/effect/lib/fxvolley_grid.h`, `src/effect/lib/volley_grid/`)
* `FxVgWork102`/`FxVgWork107` (and the scratches) use the same member names with the module's shot dimension (4 and 2), so one set of
  templates serves both: `vg_init.inc` (99.97%), `vg_step.inc` (99.1%), `vg_place.inc` (shots + trail 1, 99.8%), `vg_trail_draw.inc` (used
  twice per module, 93.7%), `vg_grid_draw.inc` (`fx_grid24_draw` with two quads, 99.7%), wrappers `fx_vgrid_*_b102/_b107.inc` written by
  `build/run33/mk_vgrid.py`, plus `fx_vgrid_sparks_place_b107.inc` (`fx_orbs_place_a` round the controller's source, **exact**). The step
  wrappers carry `struct X;` declarations and prototypes of the shared callees defined later in the module. Every scratch is at least as
  large as each callee's view type (`fx_grid24_place_n1`'s view ends exactly at `sizeof(FxVgScratch102)`).
* `_unresolved`: b102 **exact** with `fx_set_target_joints(0x26, 1)` (writing the two getter calls out took one more callee-saved register:
  the inline helper's own locals free the registers of `w`/`cmd` in the start branch); b107 95.9% with `fx_set_target_joints2`.
* **Behaviour fix** (sibling sweep retargets): `fx_volley_trail_place_r3` (b102) and `_r2` (b107) restarted trail 2's sprites at
  `sc->pos[i]` (the volley's scratch disc point at the same displacement); in these modules the disc point lives in the work area
  (`w->disc[i]`, +0x15C / +0xD4), which is what the original reads. The views now have `disc` in the work, the scratch views start at the
  trail arrays. `fcheck2.py` cannot see this kind of error (same displacement, other base: work against scratch); `stconst`/`equiv_check`
  neither. Lead for the audit tools: compare the origin (parameter number) of every load/store base register.
* b102 has **one** shot (`count = 1`), not four (the arrays have room for four); `stconst.py` caught the first draft's 4.

### Volley-kuri (z094; `include/effect/lib/fxvolley_kuriboh.h`, `src/effect/lib/volley_kuriboh/`)
* `FxVkWork` = the volley work moved by 0x60 (target points `bpos[6]` at +0x320, `cur` at +0x374) with the Kuriboh finale's spark pairs and
  motes in place of the volley impact (no start arrays; per-target matrices `mtx[3]` at +0x1FE4; the shot matrices are `smtx[12]`); member
  names follow `FxVolleyWork` and `FxKuriWork` so the copies read like their sources. `FxVkScratch` (0x3550) is larger than `FxVolleyScratch`
  (0x3494), the view type of the four shared `fx_volley_*_r1` callees.
* Bodies: `fx_vk_init` (99.6%; the hit stagger is `_unresolved`'s with the shot count as the target count: four `divw`), `fx_vk_step`
  (97.7%; FxSlfCtl for `nb`, `FX_MOD(i, nb)` for the target of shot i), copies `fx_vk_pairs_place` (from `fx_volley_sparks_place` without the
  start points, 99.6%), `fx_vk_pairs_draw` (`fx_kuri_pairs_draw` x 128, 98.3%), `fx_vk_motes_place` (`fx_kuri_motes_place` x 64, z angle
  `c2 - 0x358`, 98.5%), `fx_vk_orbs_draw` (`fx_kuri_orbs_draw` x 64, layer 2 at 1.5x, 91.6%), `init/fx_collect_targets_2_z094.inc` (twelve
  joint sets, **exact**), `_unresolved` in the module (95.8%). z094's `.rodata` is identical.

### b085 (local bodies, like b084)
* All nine functions in `src/effect/b085.c` with module types `B085Fx` (0x2140), `B085Work`, `B085Scratch` (0x7840; the step's frame 0x7860).
  `_unresolved` and `fx_tr48_rings_place_b085` **exact**; init 97.1%, step 98.8%, place 96.5%, draws 84-94%. The burst A bodies are b084's ring bodies
  with 10 per particle; burst B is b084's spark place with a sine rise. Original quirks kept: the particle alpha is overwritten with the full
  colour alpha right after the fade-out value is computed; a particle with progress <= 0 is placed with `p = 0x4000`. `B085Scratch` has an
  unread 64-float block at +0x400 (nothing in the module touches it).

### Stand-ins needed before linking (`data_check.py --modules`)
* None: b107 and z094 `.rodata` identical; b102 and b085 have every object but in another order (REORDER only: b102 15 of 32, b085 17 of
  34; the source order of the bodies decides it).

### Leads for polishing
* `vg_trail_draw.inc` (93.7%, four instances): register colouring around the colour bytes; the `u8` colour locals lifted it from 85.5%.
* b107 `_unresolved` (95.9%): the two identical spark restarts (frames 0 and 0x28); try a local inline helper.
* `fx_vk_orbs_draw` (91.6%) and `fx_volley_trail_draw_r1` (85.3%, unchanged sweep body): the kuri orbs draw's own leads apply.
* b085 `fx_tr48_sparks_place_b085` (84.2%) and `fx_tr48_trail_draw_b085` (86.4%): b084's spark and particle bodies have the same shape; `fx_tr48_trail_draw_b085` switches the
  texture per particle (odd tex[0], even tex[1]) inside the progress test, `fx_tr48_sparks_draw_b085` outside it.

### Left for the next run: b125
* b125 is the chain family's first part (`fx_chain_*` at +0x30C, 0x2A50 bytes) plus a funnel-like second part right after it (at least
  0x32B0 bytes): `fn_127_3DF0` init (ctl, cmd, w2), `fn_127_4494` step (`fn_800A0848(3, ot, -1)` and `(4 * depth)` around the parts; its own
  end counter only reaches 1, so the second part never sets 0x10000 itself: the chain part's done flag ends the effect), `fn_127_5E68`,
  `4A18`, `613C`, `5AD4`, `4CB0` (siblings in `near_scan/pairs_20261017.tsv`: z171 `fx_scrgrid_draw_r3` 0.947, b002 `fx_swarm40_draw_r1`
  0.935, z110 `fx_helix64b_draw_r4` 0.897, z267 `fx_mb_place_r2` 0.871), and `_unresolved` (the chain init then `fn_127_3DF0`; a 100-entry
  restart table filled at frame 0x44). The existing views (`fx_model8_mtx_r4`, `fx_model8_draw_r2`, `fx_sphere32_place`) give part of the
  second struct's layout.

### Tools (`build/run33/` of this worktree)
`setup.py` (copies of run 29's `dd.py`, `drafts.py`, `asm.py`, `fuzzy.py`, `pcchk.py`, `reg.py`, `missing.py`, `pv.py`), `sc.py MOD [SUB]`
(scores from the report), `chk.py MOD FN...` (fcheck2 summary with `-v` on H hits, plus `stconst.py`), `cp.py SRC DST 'a=>b'...` (copy an
`.inc` with checked literal replacements), `mk_vgrid.py` (vgrid wrappers), `wire_b102.py`, `wire_b107.py`, `wire_z094.py` (+ the
`*_unres.c` bodies they insert), `appdoc.py`, `start_report.json`, m2c drafts `m2c/`.

## Findings of the thirty-second C run (2026-10-17, z269, z151, b023, z088)

Completed **z269, z151, b023** in C (three more modules with C for every function). z088 got three of its five missing functions (its
path-funnel update `fn_24_21A8` and `_unresolved` are left); b045 was not started. `233 files OK`, `main.dol: OK`; fuzzy against the start
build: 5 rose, 0 dropped; `equiv_check` total WARN 113 (unchanged; 0 WARN in the four modules); `fcheck2.py` 0 H hits on all 18 new bodies;
`constchk.py` clean except register leftovers before a one-argument call (`fn_800A99F4`); `pcchk.py` clean for z269, z151, b023, z088; every
original `divw` of the new bodies is an `FX_DIV`/`FX_MOD`. Scratch sizes checked against every callee's declared scratch type (z269 0x62C0 >=
`FxPairs160PlaceR1Scratch` 0x62B4; z151 0xCA98 >= `FxSurgeScratch` 0x9A18; b023 0x33B8 >= `FxScr9PlaceR1Scratch` 0x33B4).
No stand-ins, no new pragmas, no shared `.inc` changed.

### New files
* **z269 (`include/effect/lib/fxorbit_sphere17.h`, `src/effect/lib/orbit_sphere17/`)**: `FxOsb17Work` (0x614 at +0x30C, the flares of `fx_flare_draw_n1`
  behind it) and `FxOsb17Scratch` (0x62C0). `fx_osb17_init` (hand-written from the draft, 94%), `fx_osb17_update` (masked exact after
  `0xFFFF <= w->stage`, `r, g, b, a` colour order and a scratch pointer `sp` for the cylinder and spark-pair calls only),
  `fx_osb17_sphere_place` (copy of `fx_sphere13_place` with 16 steps, 99.3%), `fx_osb17_sphere_draw` (hand-written, 78%),
  `fx_osb17_pairs_draw` (copy of `fx_pairs160_draw` for 96 sparks, 97.4%). `_unresolved` is in `z269.c`: `osb/osb_unresolved.inc` expanded with
  the flares at +0x614, `fx_ten_init` and the stage frames 0x46/0x8C/0x96 (97.4%).
* **z151 (`include/effect/lib/fxsurge16.h`, `src/effect/lib/surge16/`)**: `FxSurge16Work` (0x284C: a new head with the camera copies, the
  second mask's path and the walker, then `FxSurgeWork` from `start` on moved by 0x78, with 16 bursts) and `FxSurge16Scratch` (0xCA98).
  `fx_surge16_bursts_place` (masked exact: `fx_surge_bursts_place` with 16 bursts and other angle constants, start 0x5863/0x2356/0x5423/
  0x5863/0x2356, steps 0x5853/0x2358/0x5358/0x2358/0x5358), `fx_surge16_bursts_draw` (99.98%; second square on odd sprites),
  `fx_surge16_sparks_draw` (99.99%, `fx_sparks128_draw_r1` with the dead prim first), `fx_surge16_init` (99.95%), `fx_surge16_step` (99.67%),
  `_unresolved` in `z151.c` (98.8%). Generators `build/run32/mk_surge16.py`, `mk_surge16b.py`.
* **b023 (`include/effect/lib/fxscreen_mesh_sparks.h`, `src/effect/lib/screen_mesh_sparks/`)**: `FxScr23Top` (0x3650, a b032-family layout with the matrix at +0x68 and
  the disc tables at +0xA8) and `FxScr23Scratch`. `fx_scr23_motes_place` and `fx_scr23_sparks_place` exact, `fx_scr23_sparks_draw` 98.8%
  (`fx_orbs256_draw_n4` with the dead prim first), `fx_scr23_init` 94.2% (from `fx_scrmesh_init`), `fx_scr23_step` 97.9% (from
  `fx_scrmesh_step`), `_unresolved` in `b023.c` 99.95% (the beam template expanded: its frame limit 0xFB has no parameter in
  `beam_unresolved.inc`).
* **z088 (`include/effect/lib/fxfnp88.h`)**: `init/fx_collect_targets_z088.inc` (exact; joint values 0x30, 0x38, 0x42 on three points),
  `funnel/fx_fn_init2_z088.inc` (32 masked words: b002's `fx_fn_init2_r1` with a `cmd == 0` variant of the 40-orb and 128-mote settings; the
  module calls it again with 1 at frame 0x37; `build/run32/mk_z088_init.py`), `funnel/fx_fnp_init_z088.inc` (12 masked words: z068's
  `fx_fnp_init_p1` on the z088 layout `FxFnPWork_z088`; `build/run32/mk_fnp88.py`).

### Stand-ins needed before linking (`data_check.py --modules`)
* z269: `768.0f`, `14.0f`, `5.0f` at `.rodata` 0xB0, 0xBC, 0xC4 (a stripped library start state).
* z151: `6.0f` at 0x88.
* b023: nothing missing; 22 of 48 `.rodata` objects in another order (the module init probably belongs after `_unresolved`).

### Left for the next run
* **z088**: `fn_24_21A8` (0xB0C) is not `fx_fnp_update_z164` at other offsets: it loops over three source points (the first target's
  attachment points 0-2, kept at +0xEC while the stage is below 0xFFFE; `ke4` is the loop counter, `ke8` = 3 the count) and builds the
  transform once per point; the walker part is z164's moved by 0x40. `_unresolved` (0x554, Ra-like) averages the second mask's attachment
  points into `ctl->p2` on the first frame, copies the walker point `b` (+0x9C) into `ctl->p20`, runs the update and `fx_fn_update2_r1`, and
  restarts the second part with `fx_fn_init2_z088(ctl, cmd, w2, 1)` at frame 0x37; stage frames 0x14, 0x1E, 0x31, 0x37, 0x3C, 0x8C, 0x96, 0xA0,
  0xAA, 0xAF, end after 0xC8. `fxfnp88.h` names only what the start writes.
* **b045**: a b043-family module (grid24 place/draw, motes64 place, sprites64 draw, a grid step, a grid init) on another layout; none of the
  b043 bodies retarget (50-100 unaligned lines each); `_unresolved` is b043's with `fn_92_5D8` and `fx_motes256_init_p4`, joints 0xE, 0x11,
  0x14.

### Leads for polishing
* `fx_surge16_step` and z151 `_unresolved`: the target passes the scratch as a third argument to `fx_pulses4_step_r1` and `cmd` to
  `fx_collect_targets_2_r2` (both `.inc` take fewer parameters; a code-neutral extra parameter would fix 2-4 words each).
* `fx_osb17_init`: `u32` counters for the 32/64/96 loops (no entry guard) and `s32` for the ten-loop keep the target's two saved registers
  (with four `u32` loops the init saves five and `equiv_check` warns). `fx_osb17_sphere_draw` (78%): `s16` row/column bases; the target keeps
  fewer values in registers.
* `fx_scr23_step`: the target saves r25-r31 (ours r27-r31). z269 `_unresolved`: the flare loop's counter is scheduled earlier in the target.

### Tools (`build/run32/` of this worktree)
`setup.py` (run 29's helpers with run32 paths: `dd.py`, `drafts.py`, `asm.py`, `fuzzy.py`, `pcchk.py`, `reg.py`, `missing.py`, `pv.py`),
`fz.py` (fuzzy of every function of given modules), `vtry.py` (text variants of an `.inc` scored with `link1/fsc.py`, flags `_savegpr`),
`mk_surge16.py`, `mk_surge16b.py`, `mk_z088_init.py`, `mk_fnp88.py`, `start_report.json`, m2c drafts `m2c/`.

## Findings of the thirty-fifth C run (2026-10-17, Battleguard / Harpie Ladies lane: z008, z168, b177, z271)

Completed **z008** (Swamp and Lava Battleguard) and **z168** (the three Harpie Ladies) in C; b177 is down to its `_unresolved` (0x22F8);
z271 was not started (budget). `233 files OK`, `main.dol: OK`; fuzzy against this lane's start report: 13 rose (4 to 100%), 0 dropped
(the 15 new bodies are renamed, so they are not in that count); `pcchk.py` clean for z008, z168, b177; `fcheck2.py` on every new body: no
H hit (one S, shift-only, pair in z008's `_unresolved`: the disc stores interleaved); `stconst.py` shows only base-register differences;
every original `divw` is an `FX_DIV`/`FX_MOD` (z008 and z168 fade alpha, z168's strike offset `% (s32)center2.y`, b177's shell alpha
grading). `equiv_check`: 0 WARN in z168 and b177, **one WARN in z008 `fx_bgd_cracks_step`** (see below; total 115 against 114 at this
lane's start). No stand-ins, no pragmas, no shared `.inc` changed. All bodies hand-written from m2c drafts and the asm (two prism variants
derived from `fx_prisms_step` / `fx_rkt_hprisms_step` by `build/run35/mk_hrp.py`); the sibling scan was rerun (`build/run35/near.py`,
`pairs_now.tsv`): `fx_strips_step_b159` (run 30) is the same code as z008's strip step.

### New files
* `include/effect/lib/fxbattleguard.h`: `FxBgdCrack` (0x20, a point path `xs`/`zs` drawn as quads between camera-facing diamonds), `FxBgdChip`
  (0x28, rising textured chips), free-slot searches. `src/effect/lib/battleguard/`: `fx_bgd_portrait_draw` (96%), `fx_bgd_split_draw` (99.96%),
  `fx_bgd_cracks_step` (93%, WARN), `fx_bgd_chips_step` (98%); `strip/fx_strips_step_z008.inc` (a renamed copy of `fx_strips_step_b159`,
  82.6% like its source). z008 `_unresolved` (`Z008Work`, 0x3210) in the module source (92.7%).
* `include/effect/lib/fxharpie.h`: `FxHrpPrism` (0x1C, `FxRktPrism` without the target: the head flies to a point passed as a fourth
  argument), `FxHrpBar` (0x2C, `FxPrism` with an unread float at +4 where the start writes 1.0), `FxHrpGlow` (0x14), searches.
  `src/effect/lib/harpie/`: `fx_hrp_prisms_step` (**100%**, untextured `fx_prisms_step`), `fx_hrp_hprisms_step` (**100%**),
  `fx_hrp_glows_step` (99.4%), `fx_hrp_portrait_draw` (95.4%, z008's portrait with row 0 of the id table and three cases),
  `fx_hrp_split_draw` (92.3%). z168 `_unresolved` (`Z168Work`, 0x25D4) in the module source (94.3%).
* `include/effect/lib/fxobelisk_summon.h`: `FxB177Square` (0x30, screen-space turning squares), `FxB177Zoom` (0x14, model zoom blur from texture slot
  3), `FxB177Tile` (0x34, eased camera-facing tiles), `FxB177Shell` (0x44, quarter-cylinder bands). `src/effect/lib/obelisk_summon/`: the four steps
  (`fx_b177_squares_step` 89.5%, `fx_b177_zoom_step` 94.3%, `fx_b177_tiles_step` 99.9%, `fx_b177_shells_step` 95.0%).

### The WARN in z008 `fx_bgd_cracks_step`
The same class as b159's `fx_b159_bridges_step` (run 30): `H store widths: target 2x stw, ours 0x stw`. The original keeps `&qb` (the second
projected prim, r1+0x1C0) in r24, hoisted before the loop, and writes the first header word (tag, count, flags) through `0(r24)`; the
other header words and every read of `qb.pos` go through r1. Ten shapes were tried, none reproduces it: a `GfxPrim* hb` (assigned before
the loop, in the loop, initialised at its declaration: the last gets r24 for the call arguments, but MWCC still folds every store through
it back to r1+0x1C0), an `FxQuadPos*` for all accesses, `FxQuadPos qb[1]` with `qb->`, `FxQuadPos qp[2]` (adjacent like qa/qb; kept,
masked words 111 -> 105), `qp + 1`, an inline header helper, a two-iteration header loop, a block-scope `qb`, casts at the call sites.
The C is behaviourally equal (same stores, same values). A link lane must find the source shape that keeps the store through the
register (the same answer should fix b159).

### Stand-ins needed before linking
Not checked (no module of this lane is close to linking; z008's `.rodata` has a run of two zero words at 0x39C..0x3A0 whose owner is unclear).

### Leads for polishing
* `fx_strips_step_z008`/`_b159` (82.6%): see run 30.
* `fx_bgd_portrait_draw`/`fx_hrp_portrait_draw`: the id table is one `s32 ids[5][3]` (all 15 stores are kept because one row is read;
  five separate arrays let MWCC drop four); 13 masked words left (register numbers of the template copies).
* `fx_hrp_split_draw` (92%) and `fx_bgd_split_draw`: the colour templates are `static const` copied into block-scope `GXColor` temps; the
  original's per-block temps sit at sp+0x8..0x20 (4-byte class).
* z008/z168 `_unresolved`: `void* arg` copied into the typed local (the target's `mr r23,r3; mr r30,r23`); the case-9/0x1C loops address
  `slot[i]` through the copy and `mpos[i]` through the work pointer (two induction pointers): try indexing one of them through `arg`.
* `fx_b177_squares_step` (89.5%): the eight cos/sin products; try the call-first product lever (`c = cos(rad); x = c * k`).

### Left
* b177 `_unresolved` (0x22F8, the largest of the lane; m2c draft in `build/run35/m2c/b177__unresolved.c` via `m2cpj.py`, it has a jump table).
* z271 (Raimei/Raigeki): nine functions, all of the Slifer family (`fxslifer.h`): four steps are the z163 bodies with other counts and work
  offsets (opcode ratio 1.000: `fx_streams40_draw_slf` 15 -> 10 segments, `fx_strands40_place_slf`, `fx_orbit64e_draw/_place_slf` 64 x 4 ->
  32 x 6), `fx_discs10_draw/_place_slf` 0.97/0.90, `fx_slf_update` 0.94 (0xD2C), `fx_slf_init` 0.89, `_unresolved` 0.95 to z276's. A z271
  variant of `FxSlfWork` and its scratch structs comes first (size every scratch against each callee's view type: run 31 lesson).

### Tools (`build/run35/` of this worktree)
`setup.py` (copies run 30's tools with run35 paths), `sync.py` (restores every module but z008/z168/b177/z271 after the sync), `splice.py`
(now writes LF), `cseq.py` (call-sequence diff of a module function, ours against the original), `fz.py` (fuzzy per function of given
modules from the report), `near.py` (the orchestrator's sibling scan writing `pairs_now.tsv`), `mk_hrp.py`, `mk_hrp_portrait.py`,
`z008_unres.c`, `z168_unres.c` (the spliced bodies), `cracks_v0.inc`/`cracks_v1.inc` (two cracks shapes), `report_base.json`, m2c drafts in
`m2c/`.

## Findings of the thirty-sixth C run (2026-10-17, travelling vortex and flame lane)

Completed **z121, z069 and z009** in C (206 of 233 modules now have C for every function; 203 at the start). `233 files OK`,
`main.dol: OK`; fuzzy against the start build: 5 rose, 0 dropped (the new bodies carry new names); `equiv_check` total WARN 115
(unchanged; the new bodies 0 WARN; z069 and z121 keep the documented `fx_orbs100_draw` WARN of their `_r1`/`_r2` retargets, z009 one soft NOTE); `pcchk.py z121 z069 z009` clean; every original `divw` of the
new bodies is an `FX_MOD`/`FX_DIV` (`divscan.py`); `fcheck2.py` 0 H on every new body (it found a wrong 0x20 pad in the first z009
struct: every field from +0x1CC8 on was 0x20 late; fixed); `constchk.py`/`stconst.py` show only base-register and stack-slot noise.
No stand-ins written, no pragmas, no existing shared `.inc` changed except the two z121-only retargets below.

### z121 and z069: the travelling vortex (`include/effect/lib/fxtravel_vortex.h`, `src/effect/lib/travel_vortex/`)
* `FxVz121Work` (0x594) / `FxVz069Work` (0x528) at +0x30C of an `FxOrb64Ctl`: `FxVortexWork`'s head with six textures, then the
  targets' points `tgt[6]` (+0x78), the current chain point and its counters (+0xC0..+0xE0), and the parts with the modules' own counts
  (z121: band 16 x 13, rings 16 x 8 (rows of 12) and 10 x 8, 160 pairs; z069: band 16 x 13, rings 16 x 12 and 8 x 8, 128 pairs and the
  water block at +0x130). Scratches `FxVz121Scratch` 0x5ADC and `FxVz069Scratch` 0x739C: the updates' frames come out as the originals'
  (0x5B40, 0x7400); the largest callee views end at 0x5A7C (`fx_pairs160_place_r3`) and 0x7338 (`fx_pairs160_place_r2`).
* Bodies, all written from the m2c drafts with the b078 bodies as templates (z121 by hand, z069 generated from z121's by
  `build/run36/mk_z069*.py` and checked against z069's drafts): `fx_vz{121,069}_init`, `_update` (the b078 update without the matrix,
  with the chain walk), `_band_place` (band32 with 13 points per ring and a wobbled copy `band2`: z121 scales x/z by
  0.9 + 0.1 sin(seed), z069 by 1 - |0.2 sin(seed)|), `_band_draw` (the band plus a screen-copy quad: `fx_quad_texture` mode 2,
  `fx_quad_screen_uv2` on the `band2` projection, positions copied from the band quad; z121 draws the band twice, the second time
  scrolled backwards), `_rings_place`/`_rings_draw` (orbrings16/orbs100), `_cyls_draw` (z121: submitted twice, the second at key 0; z069:
  only at key 0), `_pairs_draw` (z121: blend mode from +0x70 unless -1; z069: the b078 branch form, keys 0), z069's
  `fx_vz069_water_place` (17 x 17 grid, two wave layers, alphas from the update's fade) and `_water_draw`. The `_unresolved` template
  `vz/vz_unresolved.inc` (`VZU_WORK`, `VZU_INIT`, `VZU_UPDATE`) serves both modules (98.7%).
* **Retarget fixes (z121 only):** `fx_orbrings16_place_z069_r2` placed 10 orbs per ring (target 8) and `fx_orbs100_draw_r2` drew 8 of the
  10 rings; both counts and their scratch views fixed (`fx_orbrings16_place_z069_r2` now exact, `fx_orbs100_draw_r2` fuzzy rose).
* Masked scores (registers and stack): `rings_place` exact in both, `cyls_draw` 2-3, `band_place` 4-6, `update` 10, `_unresolved` 9,
  pairs draws 24-28, inits 33-48, band draws 38-60, `fx_vz069_water_place` 42, `_water_draw` 22, the rings draws 133 (the orbs100 base
  fold, below).

### z009: the flames (`include/effect/lib/fxflame_swordsman.h`, `src/effect/lib/flame_swordsman/`)
* `FxFs9Work` (0x37C0) at +0x30C of an `FxOrb64Ctl` and `FxFs9Scratch` (0x4510; the update's frame 0x4530 comes out only up to that size,
  and it is also where the last view, `d_alpha`, ends). Four sets (handbook 4.4): A 12 x 20 thrown flames, C 16 x 10 growing flames in two
  layers, B and D 80 sparks per target; set A and C quads take a cell of an animated atlas (`atlas[6]` at +0x2FD4), B too (its prim starts
  from `b_atlas`).
* Bodies (hand-written from the drafts; donors only as idioms: the path2 draw for the atlas cells): `fx_fs9_init`, `_update`,
  `_c_place`, `_c_draw`, `_a_place`, `_a_draw` (the second prim is set up and never drawn, as in `fx_path2_draw_a`), `_b_place`,
  `_b_draw`, `_d_place`, `_d_draw`; `_unresolved` in `z009.c` is **exact**.
* Masked scores: init 10 (after hoisting the row terms of set A into `t`/`p`), update 23, B/D places 5, D draw 21, C/A places 44/66,
  C/A draws 89/64, B draw 455 (fuzzy 68%, see below).

### Stand-ins needed before linking
`data_check --modules`: z009 clean (33 objects); z121 ORIG-ONLY 14.0 (0x94) and 5.0, 320.0, 240.0, -320.0, -240.0 (0x9C..0xB0), z069 the
same values at 0xB4 and 0xBC..0xCC: the literals of a stripped body of the ten-part effect (`fx_ten_init`'s family); a `*_dead.inc`
stand-in (or the real body included uncalled) is needed before either links.

### Leads for polishing
* `fx_fs9_b_draw` (68%): the setup interleaves the prim header, the atlas reads and `rem` differently; the loop's uv stores follow the
  draft order. Worth a statement-order pass.
* The orb rings draws (`fx_vz{121,069}_rings_draw`, `fx_orbs100_draw_r1/_r2`): the never-set angle base as a block-scope `s32 base;` in the
  inner loop with `idx++` in the angle (run 22's lever) makes the size exact and clears the `fx_orbs100_draw` WARN class, but lowered
  objdiff's fuzzy of `_r1`/`_r2` by 0.5%, so it is used only in the new bodies.
* `fx_vz121_band_draw`: `b` before `a` took it 164 -> 60; the rest is scheduling of the uv block.
* `fx_fs9_c_draw`/`_a_draw`/`_c_place`/`_a_place` are 4-6 words short of the target: loop shape of the row/column walks not yet tried.

### Tools (`build/run36/` of this worktree)
`drafts.py` (m2c drafts into `build/run36/m2c/`), `reg.py` (register + apply-names + sync, restores sources outside z121/z069/z009),
`sub.py` (copy a body with literal replacements, header file prepended), `debrace.py`, `basefix.py` (the orb-draw base lever),
`mk_z069.py`, `mk_z069b.py`, `mk_z069c.py` (z069's bodies from z121's), `mk_fs9.py` (set A draw from set C's), `h_*.txt` (comment heads),
`start_report.json`.

## Findings of the thirty-seventh C run (2026-10-17, z088, b045, b125)

Completed **z088, b045, b125** in C: 215 of 233 modules have C for every function (212 at the start + 3). `233 files OK`, `main.dol: OK`;
fuzzy against the start build: 4 rose, 0 dropped, exact functions 4285 -> 4286 (`fx_ch125_mb_place`); `equiv_check` total WARN unchanged at
115 (the only WARN in the three modules is b125's `fx_sphere32_place`, a known benign class that was counted before); `fcheck2.py` 0 H hits on
all 21 new or changed bodies; `stconst.py` shows only base-register and stack-slot differences; `pcchk.py` clean for the three modules; every
original `divw` of the new bodies (`fx_gr45_update`, `fx_gr45_place`: `i % npts`) is an `FX_MOD`. No new pragmas, no shared `.inc` of another
lane changed. Every body was written by hand (copies of the nearest sibling with the offsets of the m2c diff, or from the asm); no retarget.

### z088 (Blue-Eyes Ultimate Dragon's special attack; `include/effect/lib/fxfnp88.h`)
* `funnel/fx_fnp_update_z088.inc` (`fn_24_21A8`, masked exact: only pool displacements differ): `fx_fnp_update_z164` on the z088 layout with
  the transform and the ten place/draw calls inside `for (w->ke4 = 0; w->ke4 < w->ke8; w->ke4++)` (the counter lives in the work area),
  `w->a = w->att[w->ke4]` while the stage is below 0x10000, and the first `w->a = ctl->src` unconditional. The scratch is 0x14C0 bytes on
  the console (r1 + 0x118 up to the int-to-float temporaries at 0x15D8; "frame - saved registers - 0x18" overestimates it when the frame has
  conversion temporaries) and 0x2088 under `TARGET_PC` (`FxFnScratch`, the type `fx_funnel_mesh_r2` and `fx_fnband_draw_n4` take).
  `fxfnp88.h` gained `Mtx view` (+0x14), `Vec a` (+0xC0) and the callees' prototypes (file-scope `struct` tags first).
* `_unresolved` (in `z088.c`, 99.4%): the `void* arg` z-template; on the first frame `ctl->p2` is cleared from a `static const Vec zero`
  (the original copies a 12-byte `.rodata` object, `lbl_24_section4_F0`, word by word straight into the controller; a block-scope `Vec`
  with an initialiser is copied through the stack instead) and the mean of the path points; the second part's points 0-2 are re-read while the
  funnel's stage is below 0xFFFE. 4 words left: the two words of the zero copy are loaded into r0/r3 in the other order.
* **Behaviour fix:** `fx_fn_init2_z088` (run 32) tested `cmd` (r4) for its "mode 0" settings, but the original reads a fourth parameter
  (`mr r28, r6`): `_unresolved` passes 0 at the start and 1 at the frame-0x37 restart. Now `(void*, s32, FxFnInit2Work_z088*, s32 mode)`;
  its fuzzy rose (99.96%).

### b045 (`include/effect/lib/fxspark_grid384.h`, `src/effect/lib/spark_grid384/`)
* `FxGr45Work` (0x373C at +0x30C; b015's `FxGi24Work` with 384 sparks, the head moved by 0x10, two depth limits `near_s` +0x64 and `near_g`
  +0x2AA0, and three colour sets per part: `cr/cg/cb/ca[3]`, `row_r/g/b/a[3]`, `g_cr/cg/cb/ca[3]`, set i % 3) and `FxGr45Scratch` (0x3618, the
  exact console scratch; every callee takes this type). The 256-mote group of `fx_motes256_init_p4` follows at +0x3A48.
* Bodies: `fx_gr45_init` (97.4%; m2c dropped most of its stores, written from the asm), `fx_gr45_update` (99.4%, masked exact; restarts fly
  straight to `ctl->p2`, the grid starts when `prog[0] > 0x3000`), `fx_gr45_place` (95.9%; `fx_gi24_place` with straight flights and
  `(kC + rb) + (f32)fx_fabs(0.4f * kB * sin)`), `fx_gr45_sprites_draw` (80.7%, registers and scheduling only; `fx_dpath_draw_a` with the
  colour set and `if (w->near_s < depth)` around the sort), `fx_gr45_grid_place` (99.997%, from `fx_grid24_place_r3`), `fx_gr45_grid_draw`
  (99.8%, from `fx_grid24_draw_r2`); generated with `build/run37/` one-off edits of the donors. `_unresolved` (in `b045.c`, 98.4%): b015's
  template with joints 0xE, 0x11, 0x14 of the first target (the three path points, 1.5 lower), grid from frame 0x32, motes told to fade at
  0x23 (never run), fade-out at 0x6E, close at 0xAF.

### b125 (`include/effect/lib/fxchain_burst.h`, `src/effect/lib/chain_burst/`)
* `FxCh125Work` (0x32C4 at +0x2D5C, after the chain's 0x2A50 bytes) names every field the init, step, entry and the new bodies use; the older
  views (`fx_model8_mtx_r4`, `fx_model8_draw_r2`, `fx_sphere32_place`) agree with it. `FxCh125Scratch` 0x2A90 (r1 + 0x38; the largest callee
  view ends at 0x2A84). The step's dead prim is an `FxPrim1` whose `pos` takes both projections (stack 0x10..0x38).
* Bodies: `fx_ch125_init` (97.3%; from the asm, m2c lost stores again), `fx_ch125_step` (98.8%; member-wise `sc.origin` copy, the rest of
  the console's lfs/stfs vs lwz/stw choices follow the asm), `fx_ch125_mb_place` (**exact**, from `fx_mb_place_r2` without the `1 +`),
  `fx_ch125_shell_draw` (98.6%, `fx_scrgrid_draw_r3` walked from `&w->ta[0][0] - 67` with the colour computed once outside the loop),
  `fx_ch125_rays_draw` (97.9%, `fx_helix64b_draw_r4` on the sphere scratch with an `FxQuadCP` that is set up and never drawn),
  `fx_ch125_sparks_place` (99.0%, a 100-spark `fx_funnel_orbs40` relative with a boost of the alpha towards 0x80), `fx_ch125_sparks_draw`
  (98.7%, `fx_swarm40_draw_r1` with 100 sparks; the second square's texture and blend depend on `stage < 500`). `_unresolved` (in `b125.c`,
  97.6%): the chain template's frame part with the second part first (frame 0xF), the chain from 0x50, the spark restart table at 0x44.
* `ring/fx_chain_step_b125.inc` (b125's own copy) gained file-scope `struct FxPairs128DrawR6Work;` and `..Scratch..;`: its
  prototype named them first inside the parameter list, which clang rejects (the PC build had not compiled b125 before it was complete).

### Stand-ins needed before linking (`data_check.py --modules`)
* z088: none missing; 36 of 53 `.rodata` objects in another order (the module's inits are compiled in address order here; the original
  pools `fx_fn_init2_z088`/`fx_fnp_init_z088` around `_unresolved`).
* b045: `0.2f` at `.rodata` 0x80 (no function reads it: a stripped library start state).
* b125: `0.8f, 1.4f` at 0xA8 and `1792.0f, 336.0f, 1536.0f, 1/128` at 0xC0 (the same pattern as z269's stripped start literals).

### Leads for polishing
* `fx_gr45_sprites_draw` (80.7%): the original computes `(i % 5) * 0x6983` and `i % 3` interleaved with the colour loads and keeps the size
  in f30 (ours f31); try the `u8` colour locals lever and declaration order.
* `fx_ch125_rays_draw` (97.9%): frame 0x1D0 vs ours 0x1B0; the original keeps the projected-point address in r25 and has 0x18 more bytes
  below `p3` (an unused local of the 16 class, or `FxProjSlot`).
* z088 `_unresolved`: the zero copy's load order (try `ctl->p2 = zero;` with `zero` at file scope).
* `fx_ch125_init` and `fx_gr45_init`: store order of the colour blocks.

### Tools (`build/run37/` of this worktree)
`setup.py` (copies run 33's helpers with run37 paths: `dd.py`, `drafts.py`, `asm.py`, `fuzzy.py`, `pcchk.py`, `reg.py`, `missing.py`, `pv.py`,
`chk.py`, `cp.py`, `sc.py`, and the run 32/33 m2c drafts into `m2c_run32/`, `m2c_run33/`), `ins.py MOD BODY [MARKER]` (insert a body after the
`_unresolved` marker or in place of a marker line), `wire_b045.py`, `wire_b125.py` (+ `b045_unres.c`, `b125_unres.c`, `z088_unres.c`),
`start_report.json`. Needs `build/link1` (copy of `link1/`) for `fsc.py`.

## Findings of the fortieth C run (2026-10-17, b177 and z271)

Completed **b177** (its `_unresolved`, 0x22F8) and **z271** (Raimei / Raigeki, all nine functions) in C: 216 of 233 modules have C for every
function (214 at the start). `233 files OK`, `main.dol: OK`; fuzzy against this lane's start report: 2 rose, 0 dropped (the eight renamed z271
bodies are not in that count); `equiv_check` total WARN 116 (unchanged; 0 WARN in b177 and z271, MISSING 193 -> 183); `pcchk.py` clean for
both; `fcheck2.py` on every new body: no H hit in z271; in b177 `_unresolved` one H line whose "unexplained" displacements are the kite stores
through the work base (`0xFC..0x104`, `0xE4`) against ours through the kite pointer (equivalent, read against the asm); `constchk.py` and
`stconst.py` show only base-register and stack-slot differences; the original's `divw`s in z271 (strand/stream `i % nb`) are the donors'
`FX_MOD`s (b177's `_unresolved` has none). No stand-ins, no pragmas, no shared `.inc` changed.

### b177 `_unresolved` (hand-written from run 35's m2c draft and the asm)
* `B177Work` (0x3810, in `b177.c`): frame, the second target mask used directly as a model slot, four textures, `FxDisc discs[3]`, `FxKite
  kites[8]`, `FxB177Tile tiles[30]`, `FxB177Shell shells[36]`, one `FxB177Zoom`, one `FxFlash`, `FxTumble tumbles[200]`, `FxB177Square
  squares[30]`, the centre and 256 noise bytes. Free-slot searches `fx_find_free_b177_tile`/`_square` added to `fxobelisk_summon.h` (the s16 helpers'
  shape; kites and tumbles use the existing ones). 24 function-scope `static const GXColor` in pool order (0x384..0x3E0); the jump table of
  the kite sizes is the `switch (i)` over 0..7.
* The switch cases are 2, 0xE, 0x34, 0x36, 0x68, 0xD4, **0xD6** (m2c printed it as `default`), 0xD7, 0xD8, 0x120, 0x123, 0x124 and 0x14A
  (returns 5 before the steps); 0x35 and 0xD5 are explicit branches to the common tail.
* Original uninitialised read: the slow sparks of frames 0x104..0x149 store `delay = i * 2` with `i` set only by frame 0x120's loop
  (`clrlslwi r3, r28, 25, 1` on the caller's r28). `s32 i = 0;` under `TARGET_PC` (comment at the declaration).
* Fuzzy 92.59 (2252 words against 2238; ours saves r23..r31, the target r24..r31).
* `data_check` caught a wrong colour that `equiv_check`/`constchk` cannot see (pool colours): `c_kite2_a` is C0 20 20 **60**; m2c printed it
  as the float -2.50197601. Read pool colours as bytes (`objdump -s -j .rodata` of the target object) when an m2c draft shows them as floats.

### z271 (`include/effect/lib/fxslf271.h`, `src/effect/lib/slifer/*slf271*.inc`)
* `FxSlf271Work` (0x99C; the `fx_init_tex23_p1` state follows it) is FxSlfWork with the sets O = 32 x 7, S = 32 (stepped, never drawn),
  the ring block (filled, never drawn), D = 12 discs and I = 64 strands of 11 points; the beam pair at +0x6C4/+0x6DC; the helix block and light
  0x90 earlier than in Slifer. Views `FxSlf271OrbitWork/Scratch`, `FxSlf271StrandsWork/Scratch`, `FxSlf271DiscsWork/Scratch`; update
  scratch `FxSlf271Scratch` = 0x5988 bytes (the frame's scratch: frame 0x5B30; the largest callee view, the strands' `alpha_i`, ends at
  0x5514; the orbit views end at 0xF04, the disc views at 0x28D4).
* Copies with checked replacements (`build/run40/mk_slf271.py`): `fx_orbit32_place_slf271`, `fx_orbit32_draw_slf271` (counts 64 -> 32, 5 ->
  7 points), `fx_strands64_place_slf271` (40 -> 64 strands, 16 -> 11 points, amplitude 2816 -> 1792, frequencies 9/27 -> 10/20),
  `fx_streams64_draw_slf271` (15 -> 10 strips), `fx_discs12_place_slf271` (12 discs, radius 16, disc 0 without offset), `fx_discs12_draw_slf271`
  (a disc only while `0 < prog < 0x4000`). Their fuzzy equals the donors' (86.85, 88.36, 74.94, 87.54; discs 94.66 / 99.67).
* Hand-written: `fx_slf271_init` (97.52; texture 0x24 instead of 0x41, z271's constants and colours), `fx_slf271_update` (99.56; both beam
  branches are the target-point form, six calls, the strands' wrap sets the lap value to 1 and an unstarted strand jumps to its end while the
  effect ends), `_unresolved` in `z271.c` (fuzzy 100, 2 pool words: the Slifer function without the halo place/draw, `fn_8009E1C4(1)`,
  stages 4 / 5 at 0xA / 0xFFFE at 0x1E / 0xFFFF at 0x28).

### Stand-ins needed before linking
* z271: ORIG-ONLY literals 40.0f, 0.4f (`.rodata` 0x54..0x5C), 32.0f (0x6C), 30.0f (0x74), 8.0f (0x7C), 64.0f, 320.0f, 240.0f (0xB4..0xC0): a
  stripped library start state (z163/z181 have the same kind of run).
* b177: ORIG-ONLY zero blocks at 0x214..0x2CC, 1.0f at 0x314, 0x37C..0x384, and a DIFF at the `uv2` template (0x2E4): all in the library
  bodies' part of the pool (before `_unresolved`'s colours at 0x384), from runs 34/35.

### Leads for polishing
* b177 `_unresolved` (92.6%): one register too many (`_savegpr_23`); merging the angle and delay counters (`a`) did not change it. Try the
  tumble/tile `life`/`delay` locals as block-scope temporaries, or the shell loop's direction as a block-scope Vec.
* z271 copies inherit the donors' leads (run 28): `fx_strands*_place` 74.9% is the weakest Slifer body.

### Tools (`build/run40/` of this worktree)
`copytools.py` (copies the effect tool folders into a worktree), run 35's scripts with run40 paths, `mk_slf271.py` (writes the six z271 copies
with checked replacements), `chk.py MODULE FUNC...` (fcheck2 + constchk + stconst per function), `b177_unres.c` (the spliced body),
`report_base.json` (this lane's start).

## Findings of the thirty-eighth C run (2026-10-17, b105, b178, z298)

Completed **b105, b178 and z298** (Polymerization) in C: 215 of 233 modules have C for every function (212 at the start). `233 files OK`,
`main.dol: OK`; fuzzy against this lane's start report: 4 rose (3 `_unresolved`, b178's `fx_orbit64_draw_n1` by 0.004), 0 dropped; exact
functions 4285 -> 4290; `equiv_check` total WARN unchanged at 115 (0 WARN in the three modules; NOTEs only: b105 3, b178 2, z298 2);
`pcchk.py` clean for all three. Every body hand-written from the m2c drafts of run 34 and the asm (no retargets; the near scan found
nothing above 0.5 similarity). No shared `.inc` changed; no stand-ins, no pragmas. `fcheck2.py` on every new body: two H hits in b178
(`fx_b178_init`: `k10c` was a word, it is a byte; fixed; `_unresolved`: three pool loads through the original's anchor only) and two in
z298 (`fx_z298_ball_place` / `_draw`: the same displacement 0xCC88 used through `addi` against a direct load/store; benign);
`constchk.py`/`stconst.py`: no difference left but the z298 step's `dprog` clamp (the original's zero sits in a register from before the
branch). Original `divw`: only b178's and z298's spark draws (both through `FX_DIV`/`FX_MOD`) and the existing `fx_part_draw`.

### New files
* `include/effect/lib/fxwire_ball.h`, `src/effect/lib/wire_ball/`: `B105Work` (0xC9C at +0x30C; the swarm of `fx_b7_part_init_b105` follows at
  +0xC9C), `B105Scratch` (0xAD00, the step's frame 0xAD20 as in the original). Bodies `fx_b105_init`, `fx_b105_step` (**exact**),
  `fx_b105_streams_place` (64 streams x 49 points: flight with a sideways wobble, then a coil round the target), `fx_b105_streams_draw`
  (16 quads per stream over every third point, `FxQuadCP`), `fx_b105_sparks_place` / `_draw` (12 x 16 sparks in a cone over the target's
  foot point; the draw is `fx_volley_trail_draw`'s turned square with the source position copied into its own Vec first);
  `_unresolved` **exact** (the b7 part swarm runs while the main part waits; the main part starts once all particles stopped).
* `include/effect/lib/fxslifer_summon.h`, `src/effect/lib/slifer_summon/`: `B178Work` (0x7883 at +0x30C; many words set and stepped but read by nothing),
  `B178Scratch` (0x2048; larger than `fx_orbit64_draw_n1`'s view, 0x2040). Bodies `fx_b178_init`, `fx_b178_step` (**exact**),
  `fx_b178_orbit_place` (`fx_orbit64_place` with centres circling the target, 40 streams), `fx_b178_sparks_place` / `_draw` (192 sparks,
  priority 0, colour scaled by alpha / colour alpha), `fx_b178_field_step` (**exact**) / `_draw` (30 x 30 sprites, priority -1),
  `_unresolved` 98.9%. The step calls `fx_orbit64_draw_n1` before its include: its prototype in `fxslifer_summon.h` names the `.inc`'s struct tags
  (file-scope `struct X;` first).
* `include/effect/lib/fxpolymerization.h`, `src/effect/lib/polymerization/`: `FxZ298Work` (0xA44 at +0x30C), `FxZ298Scratch` (0xD514 at sp + 0xC of a
  0xD538-byte frame). Bodies `fx_z298_init`, `fx_z298_step`, `fx_z298_swirl_place` / `_draw` (screen texture twisted round the centre;
  the draw rebuilds the controller's transform first), `fx_z298_disc_place` / `_draw`, `fx_z298_ball_place` / `_draw` (48 `fx_strip_quad`
  strips), `fx_z298_sparks_place` / `_draw` (cell table with `FX_MOD(i, ncells)`), `fx_z298_fade_draw`; `_unresolved` **exact** (the
  orb64 controller copied into a typed local; a call with cmd -2 does not advance the frame). z298's `.rodata` is identical already.

### Levers that worked
* `f32 depth[2]` for the 8-byte depth slot below a 16-class Vec (`fx_z298_fade_draw` 94 -> 26 masked words), as in `fx_model8_draw`.
* A one-pass outer loop `for (j = 0; j < 1; j++)` around the ball's centre, radius, points and widths (`fx_z298_ball_place` 108 -> 83):
  the original keeps 16384.0f and the int-to-float constant in saved FPRs and copies its angle counters per pass.
* `GfxOT* ot = fn_800A1998();` as the first declaration (`fx_b105_streams_draw` 30 -> 14 words); in z298's spark draw the `ot` call comes
  before the spin product.

### Stand-ins needed before linking (`data_check.py --modules`)
* b105: one ORIG-ONLY literal 24.0f at 0x94 (a stripped library start).
* b178: ORIG-ONLY 0.0625 (0xA4), 1.2 (0xC4), a run 320, 240, 2.0, -320, ... (0xD4..0xE8) and 12 zero bytes (0xF4..0x100).
* z298: none.

### Leads for polishing
* `fx_b105_init` (10 masked words), `fx_b105_sparks_place` (8), `fx_b105_sparks_draw` (20), `fx_b105_streams_place` (49): register order.
* `fx_b178_orbit_place` (105 masked words): the original spills five angle counters and the scratch pointer (sp58..sp6C, sp8); try the
  donor's local order of `fx_orbit64_place`. `fx_b178_sparks_draw` (22): colour division order b, r, g. `_unresolved` (19): the original
  needs one register less (the start's two target handles share registers with the running part's).
* `fx_z298_ball_draw` (99): the original keeps the copy of the ball point in its own Vec at 0x34 (ours is folded into the argument copy)
  and loads the seven colour bytes once; `fx_z298_sparks_draw` (55), `fx_z298_swirl_place` (26; one more saved FPR: -633 in a register).
* z298 is the nearest to linking of the three: `.rodata` identical, `_unresolved`, `fx_z298_swirl_draw` and the library bodies exact.

### Original quirks (handbook 3.7, 7.1)
b105's start fills 64 rows of its 16 x 32 spark table (48 rows past it; `B105_SPROG_INIT_ROWS`, 16 on PC); b178's start sets `kA8[i]` to
-10 under `if (i < 0)`, and nothing sets its stage to 0xFFFF, so its own end never fires and the frame limit (0x7D0) ends it; z298 writes
`dscale` twice and its step adds the disc rate and then overwrites the sum with 0x4000.

### Tools (`build/run38/` of this worktree)
Copies of run 34's tools with run38 paths (`allsc.py`, `fsc.py`, `asm.py`, `fc.py` now reading `build/audit/`, `stconst.py`, `pcchk.py`,
`divscan.py`, `fuzzcmp.py`, `cls.py`, `near.py`), `dr.py MOD FN...` (m2c draft without declarations), `doc_ge.py` (this run's handbook
insertions), `start_report.json`, `r1.json`..`r3.json` (reports after each module).

## Findings of the thirty-ninth C run (2026-10-17, b152, b022, b017, b179)

Completed **b152 and b022** in C (214 of 233 modules have C for every function). b017 got seven of its seventeen missing functions; b179 was not
started (no budget left). `233 files OK`, `main.dol: OK`; fuzzy against the start build: 31 rose (4 to 100%: b152 `_unresolved`, `fx_rite_l_place_b152`,
`fx_rite_b_draw_b152`; b022 `_unresolved`), 0 dropped; `fcheck2.py` 0 H hits on every new body; `stconst.py` shows only base-register, stack-offset and
call-index differences; `pcchk.py` clean for b152, b022, b017; none of the four modules has a `divw` in the original. Every body was written by
hand from the m2c drafts, the asm (`build/run39/sa.py` prints a function with section offsets so the switch labels line up) and the nearest
sibling; no retarget, no shared `.inc` changed, no new header: all three modules keep their bodies local (like b085), with module types
(`B152Fx`/`B152Scratch`, `B022Fx`/`B022Scratch`) and, in b017, per-body views (`B017*Work`/`B017*Scratch`).

**WARN total is 116 (one above the 115 limit):** `fx_b022_update` (b022 update) reports "field offset missing 0x4010, 0x4028". The original
resets the scratch's disc radii (dead stores: nothing reads them after the draws) in a loop it unrolls only by two (4 iterations of 3
radius pairs, stores through a copy of the scratch pointer, `w->ra_d`/`rb_d` reloaded after every store), so the stores carry their field
displacements; MWCC unrolls every form tried here fully (nested 6 x 2, flat 12, 4 x 3, 2 x 6, a walking pointer, an inline helper taking the
scratch as a parameter, a cast pointer) and turns them into stack-relative stores with hoisted loads. Equivalent; open for a polishing lane.

### b152 (rainbow rite; bodies in `src/effect/b152.c`)
* `B152Fx` (0x330 at +0x30C, the trail work area follows) is the rite work area re-laid with eight-hue colour tables (`u8 cu[4][8]`,
  `cl[8][8]`, `cb1[3][8]` plus alpha bytes, `cv1`/`cv2`, `cw[6][8]`, `ch[6][8]` plus `amax_h[8]`), sixteen columns (`prog_v[16]`, `rad_v[16]`, read
  by the existing `fx_rite_v_place_r1`), a closing pair `close_w[2]`/`rate_close_w` for the first helix and the lattice progress `prog_h[5]` (read
  by the existing `fx_funnel_lattice_r3`). `B152Scratch` (0x6140) ends after the lattice tables (the update's frame is 0x6250).
* Init `fx_rite_init_b152` (98.4%): one `switch` per colour table (`B152_HUE` macro, eight cases); the progress table is `(i * -0x8000) / 16`.
* Update `fx_rite_update_b152`: `B152Scratch* sp = &sc;` was needed for the `_savegpr_27` frame (without it the update saved two registers fewer and
  `equiv_check` warned about the missing `_savegpr`); 98.6%.
* Exact: `_unresolved` (the rite template's shape with frame gates 0/0x19/0x23/0x2C, stages 0xFFFD/0xFFFE/0xFFFF, `fx_set_target_joints(0x71, 1)`),
  `fx_rite_l_place_b152` (line place), `fx_rite_b_draw_b152` (band draw; depth `4 * (depth - (f32)(s32)rb[1])`).

### b022 (six pillars; bodies in `src/effect/b022.c`)
* `B022Fx` (0x238) and `B022Scratch` (0x4750): six-entry colour tables per part, three closing faders (`fade_a` helix width, `fade_b` ring and
  column retract, `fade_c` discs), sparkle rings that wrap at 0x6000 and stop (counted) while closing; `_unresolved` returns 5 at frame 0x12C.
* The init's five colour switches have cases 0..4 and a `default` (case bodies in source order = ascending addresses, read off `sa.py`). It
  needed one loop counter per colour loop (`i`, `j`, `k`, `m`, `n`) to get the original's five callee-saved registers (`_savegpr_27`); with one
  shared `i` it saved four and `equiv_check` warned.
* The column draw `fx_b022_column_draw` has `fx_wave_rings16_draw`'s shape (33 points, four bands, first and last segment fade at their open end);
  the sparkle draw uses `FxQuad1C` (tag 0x70, one colour, textured), colour entry `(5 i + 7 k) % 6`, size `w_r[i]` turned by `i * 0x4327 + k * 0x3563`.
* Original quirk kept: `fx_b022_helix_place` only ever clears `live_h[i]`; under `TARGET_PC` it is set to 1 first (handbook 3.7).

### b017 (seven bodies in `src/effect/b017.c`)
* Two-point trails: `fx_trails2p_step` (`fx_trails_step` with `lap_end = step + 0x4000`) and `fx_trails2p_draw` (`fx_trails_draw` with one quad per trail,
  texture v 0..1). `B017TrailScratch` (0x1500) is `fx_trails_place_r1`'s view. **Lever:** writing the second point as `&ps0[k + 1]`
  (indexed from the outer pointer, as the original does) removes the `mulli 12` WARN that the 18 `fx_trails_draw` instances carry
  ("Known WARNs"): worth trying on `trail/fx_trails_draw.inc` itself (up to 18 fewer WARNs).
* Placers with per-body views: `fx_b017_helix_place` (helices, 48 points, second angle at a quarter of the spin, origins at the line's last and first
  point), `fx_b017_line_place` (17-point sagging line), `fx_b017_band_place` (bands of 25 points at the line ends), `fx_b017_rings_a_place` (five ring pairs, half turns of
  9 points), `fx_b017_rings_b_place` (five ring triples of 17 points). The ring placers address another part of the work area than the band placer (their
  progress arrays overlap the band's members), so they are probably called with a second work pointer: check the update when it is written.

### Stand-ins needed before linking (`data_check.py --modules`)
* b152: ORIG-ONLY 0.8, 0.3 at `.rodata` 0x74 (a stripped trail start with the rite's ring constants).
* b022: ORIG-ONLY 1280.0 at 0x5C and 32.0, 3.0 at 0x70 (stripped library literals).

### Leads for polishing
* b022 `fx_b022_update`: the radius reset loop (above).
* b152 `fx_rite_u_draw_b152` (ring draw, 79.4%): the original keeps `tsu`, `tsv`, `du`, `dv` as `s16` locals (`extsh`); probably the same in
  `fx_rite_u_draw_r1`.
* b022 `fx_b022_helix_place` (76.1%), `fx_b022_ring_place` (85.4%), `fx_b022_helix_draw` (85.2%), `fx_b022_disc_draw` (90.2%), b152 `fx_rite_w_draw_b152` (86.7%), b017 `fx_trails2p_draw`
  (89.7%), `fx_b017_rings_b_place` (91.2%): register and load order; the `u8` colour locals lever for the draws.
* `trail/fx_trails_draw.inc`: `&ps0[k + 1]` (above).

### Left
* b017: `fx_b017_init_a` (init, 0.716 to `fx_fn_init1_p6`), `fx_b017_init_b` (0.377), `fx_b017_update_a` (update, 0.845 to `fx_rite_update`), `fx_b017_line_draw`,
  `fx_b017_update_b`, `fx_b017_dome_place`, `fx_b017_dome_draw`/`fx_b017_rings_a_draw` (0.90 to `fx_rite_u_draw`, with a second scroll pair at +0x4C/+0x4E and no
  `fn_8009FB34`), `fx_b017_rings_b_draw`, `_unresolved` (0.863 to b098's).
* b179 (all ten): a large unique effect (work area 0x438C, then the fade work of `fx_fade_init`); its init `fx_b179_init` fills three trail-like
  pools (`prog[192]` plus `s16[192]` at +0x2DB0, `prog[64]` at +0x229C, `prog[128]` plus `s16[128]` at +0x3910), two point rings at
  +0x3E78/+0x40D0 and many constants; `_unresolved` calls `fn_8009E1C4(4)`, `fn_80095844`/`fn_8009575C` (not `fn_800ACEB0`/`fn_800ACE40`), and
  sets stages 2/4/5/0xA at frames 0x1E/0x31/0x1D6/0x2E4.

### Tools (`build/run39/` of this worktree)
`setup.py` (copies of run 29/33/34 helpers with run39 paths), `sa.py MOD FN [FROM TO]` (target asm with section offsets: labels line up),
`wire.py MOD FILE` (inserts `//@@ NAME` blocks after their `@text` markers; `HEAD <anchor line>` for types), `splever.py MOD FN TYPE`
(rewrites a function's scratch through `TYPE* sp = &sc;`), `wire_b152.py`, the body sources `b152_*.c`, `b022_all.c`, `b017_*.c`,
`start_report.json`, m2c drafts `m2c/`.

## Findings of the forty-first C run (2026-10-17, b017 and b179)

Completed **b017 and b179** in C (229 of 233 modules have C for every function; the four left are z020, z042, z132, z171, on hold).
`233 files OK`, `main.dol: OK`; fuzzy against the start build: 20 functions rose (b017 `_unresolved`, b179 `fx_b179_shell_draw` and
`fx_b179_glow_place` to 100%), 0 dropped; `equiv_check` total WARN 117 (unchanged; the two module WARNs left are the old `fx_trail_init_b017`
trail-init template and `fx_sphere32_place_r1`, neither touched); `fcheck2.py` 0 H hits on every new body except b179 `_unresolved`
(five "orig-only" pool displacements, 300.0f/40.0f/20.0f/65536.0f and the int-to-float double: pool anchor, not fields; `fsc` shows one
differing float load, 65536.0f at another pool slot); `constchk.py`/`stconst.py` show only stack offsets and leftover argument registers;
`pcchk.py` clean for both; neither module has a `divw` in the original. All bodies hand-written; no retarget, no shared `.inc`, no new
header (both keep their bodies local in `src/effect/<m>.c`, like b085, b152, b022).

### b017 (the ten functions left by run 39)
* Two work areas after the controller: `B017Fx` (0x13C at +0x30C; first part: guide line, bands, helices, halo, light; init `fx_b017_init_a`,
  update `fx_b017_update_a`) and `B017Fx2` (0xC0 at +0x448; second part: dome and two ring sets; init `fx_b017_init_b`, update `fx_b017_update_b`); the trail
  work area follows at +0x508. This answers run 39's question: the ring placers `fx_b017_rings_a_place`/`fx_b017_rings_b_place` get `B017Fx2`, the band placer
  `B017Fx`. `B017Band` is a scroll block (su, sv, tw, th, du, dv) that `B017Fx2` holds three times.
* `fx_b017_update_a` is `fx_rite_update` without the rings, columns and five-helix parts; its scratch `B017Sc` is exactly the original's 0xB78
  (frame 0xCA0, scratch at r1+0x118 through `B017Sc* sp = &sc;`), bigger than every callee view (largest: `fx_halo33_draw_n4`, 0xB25).
  Stage 4 sets stage 5 directly (`if (stage < 5) stage = 5`) and stage 5 sets 6 when the second helix is complete; closing advances the line
  progress by the fade (`prog_l += fade`, capped at 0x8000).
* `fx_b017_line_draw` (line draw) is the `fx_wave_rings16_draw` shape with `fx_line_quads` and per-segment end alphas (`k == 0` / `k + 1 == 16`).
* `fx_b017_dome_draw` (dome), `fx_b017_rings_a_draw` (ring pairs), `fx_b017_rings_b_draw` (ring triples) are `fx_rite_u_draw` variants; the `extsh` positions say which
  temporaries are `s16`: the start of each texture interval (`a`, `c`, `e`), not its end (`b = a + du` stays `int`); the dome adds
  `(ou, ov)` after the truncation. `B017Sc2` is 0x1DD8 (the original frame), views end at 0x1DCE.
* `_unresolved` is exact (stage compares constant-first: `0xFFFF <= fx->stage`).

### b179 (all ten)
* Laid out like b178 and b125's `FxCh125Work`: `B179Fx` (0x438C) with the b178 spark block at +0x24B0..+0x3297 (same relative layout as
  b178's +0x6A50 block), the `fx_ch125_mb_place` shell tables at +0x15C, the sphere block of `fx_sphere32_place_r1` at +0x32C0. `B179Sc`
  is 0x5D00: the int-to-float temporaries of the step start right after it (r1+0x5D38), which fixed the frame (with 0x5D24 it was 32 bytes
  bigger and `equiv_check` warned about the psq save offsets 0x5D78/0x5D88).
* Bodies by origin: `fx_b179_sparks_place`/`fx_b179_sparks_draw` are `fx_b178_sparks_place/_draw` for this layout (the draw takes the spark colour as is, no
  alpha scaling); `fx_b179_shell_place` is the `fx_ch125_mb_place` shape with a wobble scaled by `1 - cos(hold)` and a flat ramp; `fx_b179_shell_draw` the
  `fx_mb_draw_r1` shape with the colour scaled by `shell_lv` (exact); `fx_b179_rays_draw` `fx_ch125_rays_draw` without the `fn_8009FB34` call;
  `fx_b179_glow_draw` the `fx_flare_draw` shape (8 quads, screen copy via `fn_8009F260`, corners rebuilt at twice the depth); `fx_b179_glow_place` exact.
* The step draws a black full-screen layer each frame (`{GfxPrim; GXColor; Vec v[2]}`, tag 0x30, flags 7, count 1, vertex program 0x99B)
  between `fn_800A0A24` and `fn_800A0958`; its colour template is block-scope (`GXColor bg_col = {0, 0, 0, 0x80}` copied in a block at the
  use: the function-scope form moved the frame).
* `_unresolved` follows b178's (`fn_8009E1C4(4)`, `fn_80095844`, `fn_8009575C`) with the fade start first (`fx_fade_init`, then the module
  start when it returned 0). Nothing in the module sets stage 0xFFFF, so the step's done state is never reached (handbook 3.7).

### Stand-ins needed before linking (`data_check.py --modules`)
* b017: ORIG-ONLY 2.5f (0x40200000) at `.rodata` 0x50 (a stripped start's literal); also the init's literals sit later in the original
  pool (2.0f at 0xC8): the init is compiled after other functions there.
* b179: ORIG-ONLY at `.rodata` 0xC4..0xD0 (`0, 0x43300000, 0`), 0xD4..0xEC (0.03125f, 1792.0f, 336.0f, 1536.0f, ...) and 0x100..0x10C
  (zeros): the literals of a stripped body, probably the draw of the unused orbit streams or the second spark pool.

### Leads for polishing
* b179 `fx_b179_step` (99.9%: register words only), `fx_b179_sparks_place` (98.5%, two counters swapped), `fx_b179_init` (98.2%), `_unresolved`
  (98.4%: the original saves one register fewer, `_savegpr_26`; the two attachment handles probably live in other variables in the start
  and the frame branches), `fx_b179_sparks_draw` (scheduling of the colour bytes against the `i % 3` angle; the `u8` locals lever), `fx_b179_shell_place`
  (92.6%, the 17-entry ramp loop unrolled by 8 in the target), `fx_b179_glow_draw` and `fx_b179_rays_draw` (stack layout).
* b017 `fx_b017_update_a` (99.5%: the frame is 0x50 bigger, local layout), `fx_b017_line_draw` (96.8%: alpha temporaries), `fx_b017_update_b` (91.5%),
  `fx_b017_dome_draw`, `fx_b017_rings_a_draw`, `fx_b017_rings_b_draw` (87-92%: scheduling of the `s16` temporaries).

### Tools (`build/run41/` of this worktree)
`dr.py MOD FN...` (m2c draft bodies without the declaration lines), the body sources `b017_a.c`, `b179_a.c` (`//@@` blocks for
`run39/wire.py`), `s/` (target asm of every function from `run39/sa.py`), `start_report.json`.


## Findings of the forty-second C run (2026-10-18, z020 and z042)

Completed **z020 and z042** in C (231 of 233 modules have C for every function; z132 and z171 belong to run 43). `233 files OK`,
`main.dol: OK`; fuzzy against the start build: 25 functions rose (`fn_15_3370` to 100%; the retargets got new names), 0 dropped; exact
effect functions 4,308 -> 4,311; `equiv_check` total WARN 117 (unchanged; the one module WARN left in these two modules is the old
`fx_sphere32_place_r2` of z020, not touched); `fcheck2.py` 0 H hits on every new or retargeted body of both modules; `stconst.py` shows
only stack offsets, base-register differences (`lis`/`addi` constants such as 0x8000) and leftover argument registers;
`data_check.py --modules` no `DIFF` in either (pool colours right); `divscan.py`: the 17 `divw` of the originals (z020 `fn_10_602C`, z042
`fn_15_1AE4`) are `FX_DIV` sites in ours; `pcchk.py` clean for both.

### z020 (Dark Magician; `FxZ020Work` 0x4264 at +0x30C, `FxZ020Scratch` 0x3F8C)
* Controller FxSlfCtl. Four retargets/copies into the library: `scr80/fx_scr80_orbit_draw_z020.inc`, `ch125/fx_ch125_rays_draw_z020.inc`
  (retarget.py with `--at=tex:0x48`; the scratch offsets of the sphere had to be fixed by hand, 0x1B44/0x1B50: `gate.py` caught it as
  constant WARNs), `scr80/fx_scr80_swarm_place_z020a.inc` (exact; a second point per spark), `orb/fx_model8_draw_z020.inc` (exact; one
  texture call, the nearest depth kept in `near_depth`). Every other body is local in `src/effect/z020.c` under its dtk name (types at the top
  of the file, no new header): the start `fn_10_10F8` (needs only the work area; the effect function calls it before the controller
  start), the controller start `fn_10_48` (in place of `fx_collect_targets`), the picture `fn_10_1D5C` (the `fx_hrp_portrait_draw`
  pattern with function-scope static cameras), the update `fn_10_2058` (two beams; the beam matrix written out as in `fx_z110_update`),
  the shell `fn_10_30CC`/`fn_10_3374` (`fx_mb_place_r2`/`fx_mb_draw_z267` shapes, origin in the scratch, projected with the beam matrix
  at +0x4FC), the orbiting streams `fn_10_3F38` (`fx_orbit64_place_r1` per beam, 32 x 9), the rings `fn_10_47FC` (`fx_scrband2_draw`,
  per-beam colours interleaved by component: `u8 ring_ca[4][2]`), the hand sparks `fn_10_4C38`/`fn_10_4F08`, the picture and flash
  `fn_10_55F4` (screen plane z = -`fn_80093470(-1)`, corners kept in the work area), the target sparks' draw `fn_10_602C`.
* The work area's first stream set (+0x2E4..+0x4F8, 2 x 32) is only filled by the start; nothing reads it.
* `fn_8009788C`'s result is stored into the picture's texture slot in the original (then overwritten); under `TARGET_PC` it is only
  tested, because that slot is a 32-bit texture handle on PC. The picture's camera values are set before the loop under `TARGET_PC`
  (the original leaves them undefined for a model id outside the three cases).
* `retarget.py` failed on `fx_mb_draw_z267`, `fx_mb_place_r2`, `fx_orbit64_place_r1` and `fx_scr9_draw_z267` ("overlap"): those were
  written by hand from the sibling and the m2c diff (`dd.py`), as in runs 26-41.

### z042 (Aqua Madoor; `FxZ042Work` 0x314 at +0x30C, `FxZ042Scratch` 0x7B88)
* One retarget (`vz/fx_vz069_water_draw_z042.inc`); all other bodies local in `src/effect/z042.c`. The update's frame (0x7BB0) is set
  up with a frame pointer (`mr r31, r1` and a second zero-size `stwu`); the scratch starts at r1 + 0x10.
* `fn_15_3370` (the wall) is exact: `fx_scr9_draw_z267` with both quads using the same texture points, blend 0/1 swapped and the alpha
  from the work area.
* `fn_15_3C54` (`fx_vz069_water_place` for z042): `(i * 0x10000 + i * 0x8000) / 16` and `(j * 0x8000) / 16` keep the target's `srawi 4`;
  a running counter divided by 16 was strength-reduced by MWCC (WARN: constants 0x800/0x1800 extra, 0xFFFF8000 missing).
* `fn_15_2A48`/`fn_15_38F8`: the target keeps `r + 7`, `k + 7` and the angle `(i + 7) * 0x4850` as their own counters (constant 14 and
  `mulli 0x4850` WARNs otherwise), and computes the second sprite's sine pair in each branch.

### Stand-ins needed before linking (`data_check.py --modules`)
* z020: ORIG-ONLY `.rodata` 0x194..0x1A0: 1.8f, 2816.0f, 768.0f (a stripped body's literals).
* z042: ORIG-ONLY `.rodata` 0xC4 (320.0f) and 0xD0 (-240.0f) (a stripped screen-plane body).
* Both modules also need the `.init` pragma treatment and their module inits' position checked (section 1 of the digest).

### Leads for polishing
* z020: `fn_10_602C` (75.6%: the tick product after `fn_800A1998`, one more saved FPR: the second size in its own variable),
  `fx_rings2_pair_place` (81.5%, untouched library copy), `fx_sphere32_place_r2` (84.2%, old WARN), `fn_10_30CC` (85.5%, `* 0.0625f`
  products, ring loop counters), `fn_10_48` (87.1%), `fn_10_4F08`/`fn_10_55F4`/`fn_10_47FC`/`fn_10_3374`/`fx_scr80_orbit_draw_z020`
  (88-89%: stack layout; the orbit draw's frame is 0x10 bigger in the target: an extra Vec copy before `fx_strip_quad`, also in
  `fx_ch125_rays_draw_z020`), `fn_10_1D5C` (91.3%), `fn_10_10F8` (92.9%), `_unresolved` (94.0%).
* z042: `fn_15_2258` (register shifts only after the scroll products were moved up; masked 44 words), `fn_15_1AE4` (79.4%),
  `fn_15_3C54` (88.5%), `fn_15_2A48` (92.5%), `fn_15_1434`/`fn_15_E74` (93-94%).

### Tools (`build/run42/` of this worktree)
`assemble.py MOD HEAD BODY...` (builds the module source from `//@@ NAME` blocks: bodies replace their `@text` markers, `_unresolved`
goes to the end of the file, HEAD after the `fxlib.h` include), `rt.py` (retarget, restore the foreign modules `--sync` rewrote, rebuild,
audit gate), `drys.py` + `pairs1.txt` (`retarget.py --dry` triage of a list), `drafts.py`/`dr.py`/`dd.py`/`sa.py`/`fsc.py` (copies with
run42 paths), the body sources `z020_head.c`, `z020_b1.c`..`z020_b5.c`, `z042_head.c`, `z042_b1.c`..`z042_b3.c`, `pairs_20261018.tsv`
(sibling scan of the four modules), `report_start.json`.

## Findings of the forty-third C run (2026-10-18)

Completed **z132 and z171** in C (`port/tools/gen_effect_modules.py`: 231 of 233 complete; only z020 and z042, run 42's, are left). All
bodies are local to their module files (`src/effect/z132.c`, `src/effect/z171.c`) with module-local types (`Z132Ctl`, `Z132Beam` 0x3584,
`Z132BeamScratch` 0x2E38, `Z132Col` 0x2C0, `Z132ColScratch` 0x1B80; `Z171Ctl`, `Z171Work` 0x4270, `Z171Scratch` 0x3FD8); dtk names kept,
no new shared file, no family header. The only shared file touched is `init/fx_collect_targets_n2.inc`, which gained an unused `s32 cmd`
parameter (z132 is its only includer; the object is unchanged: the original's `_unresolved` passes `cmd` in r4).
Gates: 233 files OK / main.dol OK; fuzzy 33 rose (3 to 100%), 0 dropped; `equiv_check` total WARN 117 (unchanged; z171's only WARN is the
known `fx_sphere32_place_r3` class); `fcheck2` 0 H hits on all 26 new bodies; `stconst` differences are base-register names only; `pcchk`
clean; `effect_views.py` (wrappers generated into a scratch build dir) 30 views, 0 disagree, 0 oversize.

### z132 (Skull Knight)
* A scr80 relative (`fxscreen_mesh80.h`): the beam step `fn_30_1650` is `fx_scr80_step` with other parts, a two-line strand loop after the draws
  and the light at the destination; its start `fn_30_D4C` is `scr80_init.inc` at these offsets (32 bands whose progress wraps at
  `span * 32 + 0x4000`, 32 orbit streams, the 128-point trail, no "a" group). The column (`fn_30_4C04` start, `fn_30_5000` step) shares the
  beam's 0xE8..0x2AC layout (strand lines, strand progress) and adds 16 orbit streams.
* Behaviour detail the sibling did not have: the strand places (`fn_30_4228`, `fn_30_60E8`) clamp a **copy** of the progress inside the
  point loop and step the unclamped value (`r = q; clamp r; ...; q -= span`), where `fx_strands32_place_z110` clamps `q` itself. The
  first draft copied z110's shape; the asm (`var_r16 = var_r17`) showed the copy.
* Lever confirmed: the inline `fx_beam_mtx` in the strand-line loops hoisted the field addresses (`_savegpr_20` against `_savegpr_25`);
  a module-local macro `Z132_BEAM_MTX` that writes the statements out fixed the register count (diff words 752 -> 414). `fx_beam_aim`
  can stay inline in the loop.
* `fn_30_39B8` is `fx_scr80_orbit_draw` at these offsets (texture 4, 32 streams); `fn_30_5D08` the same with halved width and alpha on odd
  frames and depth sort; `fn_30_465C`/`fn_30_6508` are `fx_streams32_draw` with 8 segments, the line's matrix (`lmtx[line]` /
  `lmtx[0]`) and halved width/alpha on odd frames.

### z171 (Gemini Elf)
* `fn_37_48` (collect variant) is exact: `s32 used[3] = {0, 0, 0}` (pool template at 0x188) marks the party members of the first mask; the
  member not in it becomes `slot[2]`.
* `fn_37_1DD8` is `fx_bgd_portrait_draw`'s body for the elves (static const eye/interest/scissor/viewport per id, `fn_8009788C` with
  blend -1, the result kept in the work area): 99.9%.
* The update `fn_37_2068` loops the beam parts once per elf (`cur`); per-elf arrays everywhere (`ptr[2][80]`, `po[2][32]`, colours
  `dca[4][2]` indexed `[i][cur]`). Constant-first compares reproduced tests the compiler would otherwise fold or flip: `else if (0xFFFE <= ts)`
  after `else if (ts < 0xFFFE)`, `0x8000 <= w->rprog[k]`, `0xFFFF <= w->stage`.
* The update's scratch is 0x3FD8: the int-to-float temporaries start right after it (same rule as b179's `B179Sc`); with 0x4000 the frame
  was 0x30 bigger and `equiv_check` warned about the psq offsets.
* `sph_done` (+0x2F18) is an `s16` (both stores are `sth`; `equiv_check` reported the store width).
* `fn_37_5210`: the overlay's corner coordinates come from two locals (`hw = 320`, `hh = 240`, used negated): with literal `-320.0f`
  `equiv_check` warned about extra constants (the original has `fneg` of the pool value).
* Quick wins taken: `fn_37_3094` computes `spin * tick` first (`tmpph`, like `fx_mb_place_r2`): 85.7 -> 99.8%; `fn_37_4E9C` reads `cur`
  after `fn_800A1998`: 80.5 -> 92.3%.

### Stand-ins needed before linking (`data_check.py --modules`)
* z132: ORIG-ONLY 176.0f, 0.0f at `.rodata` 0xC0 (no user: a stripped body's literals, between `fn_30_60E8`'s 1.2 and `fn_30_4228`'s
  1.8/2816/768; check the pool order there too).
* z171: ORIG-ONLY 1.8f, 2816.0f, 768.0f at `.rodata` 0x160 (the stripped strand place of the per-elf strand tables +0x2A8/+0x3A8, which
  the start still fills).

### Leads for polishing
* z132 `fn_30_4228` / `fn_30_60E8` (80.5%): the original keeps the three phase accumulators and the scratch walkers in stack slots
  (`sp5C..sp64`, `sp54/58`) and its frame is 0x10 bigger; register allocation otherwise.
* z132 `fn_30_39B8`, `fn_30_5D08`, z171 `fn_37_4348` (88.5-89.5%): the `fx_scr80_orbit_draw` shape is 0x10 short in the frame (two more
  4-byte objects in the original; b027's own copy has the same miss).
* z132 `fn_30_1650` (96.6%) / `fn_30_5000` (94.8%): the aim's `a`/`b` copies sit in the other order in the original frame (b declared
  first?) and register colouring.
* z171 `fn_37_4E9C` (92.3%), `fn_37_5C20` (83.9%): the original keeps the colour constants 0x80 in registers (`li r9,128` once) and reads
  `spin * tick` before the OT call in 5C20; `fn_37_5210` (93.3%) scheduling of the overlay corners; `_unresolved` (96.6%).
* Proposed names: z132 `fn_30_D4C` `fx_skull_beam_init`, `fn_30_1650` `fx_skull_beam_step`, `fn_30_39B8` `fx_skull_orbit_draw`,
  `fn_30_4228` `fx_skull_strands_place`, `fn_30_465C` `fx_skull_strands_draw`, `fn_30_4C04` `fx_skull_col_init`, `fn_30_5000`
  `fx_skull_col_step`, `fn_30_5D08` `fx_skull_col_orbit_draw`, `fn_30_60E8` `fx_skull_col_strands_place`, `fn_30_6508`
  `fx_skull_col_strands_draw`; z171 `fn_37_48` `fx_gem_collect`, `fn_37_1068` `fx_gem_init`, `fn_37_1DD8` `fx_gem_portrait_draw`,
  `fn_37_2068` `fx_gem_step`, `fn_37_3094` `fx_gem_grid_place`, `fn_37_3F7C` `fx_gem_orbit_place`, `fn_37_4348` `fx_gem_orbit_draw`,
  `fn_37_4840` `fx_gem_disc_draw`, `fn_37_4BCC` `fx_gem_rise_place`, `fn_37_4E9C` `fx_gem_rise_draw`, `fn_37_5210` `fx_gem_overlay_draw`,
  `fn_37_5944` `fx_gem_sparks_place`, `fn_37_5C20` `fx_gem_sparks_draw`, `fn_37_6294` `fx_gem_rays_draw`.

### Tools (`build/run43/` of this worktree)
`setup.py` (copies run40's helpers with paths rewritten: `asm.py`, `dd.py`, `drafts.py`, `fsc.py`, `pcchk.py`, `fuzzy.py`, `divscan.py`, ...),
`near_scan.py` (the orchestrator's sibling scan writing `pairs_20261018.tsv`), `top.py MOD FN [N]` (nearest functions with C by opcode
sequence, any size), `cg.py MOD` (callees of every original function), `mfz.py MOD...` (per-function fuzzy from the report), `opd.py MOD FN`
(mnemonic-only diff: shows the structural differences that register and stack noise hide), `m2c/` (drafts of all 26 bodies),
`start_report.json`.

## Nearest links lane N (2026-10-19, Opus): z267 and b180 linked

Two modules linked (27 of 233 with them): **z267** and **b180**. Fuzzy 37 rose (12 to 100%), 0 dropped; `equiv_check` WARN 116
(unchanged), MISSING 0; `233 files OK`, `main.dol: OK`; `data_check` clean for both.

Made exact:
* z267 (all four): `fx_sparks64_draw_z267` (`s32 cur` declared before `i`), `fx_z267_step` (`f32 z[2]` for the two depth outputs of
  the end projections: the second call then sets its `&z[1]` first, as in the target; `done` after `i`), `fx_helix32_place_z267`
  (the angles are induction variables: `b1 = spin * frame;` in the first block, `b1 += 0x2B8A3;` before the loop, `a1 = b1 + k * 0x6385;`
  in it; the two products in the order a2, a1), `fx_helix64b_draw_n1` (see below).
* b180: `fx_tumble_step` (also z180; b177 pool-only): case 1's swap temp at function scope (it sits above `depth`), case 2 as
  `t0 = v0; v0 = v2; v2 = t0; t1 = v1; v1 = v3; v3 = t1;`, corners as chained stores (`c[1].x = c[2].x = sz; c[0].x = c[3].x = -sz;
  c[0].y = c[1].y = sz; c[2].y = c[3].y = -sz; c[0].z = ... = 0.0f;`), the first texture through a `GameTexBuf* tex` local (the
  `mr r0,r3; mr r4,r0` pair), `f = cos(...); f = 0.5f * (1.0f + f);`. `fx_beams2_step` (also b161, z180; z162 pool-only): the segment
  code of the exact `fx_beams_step` (`seg_scale = beam->scale;`, indexed table reads, `dir.y` before `dir.z`, the second triangle's `corner[2].x`
  early and `far_uv[2].y` last). `fx_blur_step_n1` (also z180): `Vec pv[2]` with only `pv[1]` used, as in `fx_blur_step` (the element
  address is held in a register across the loop; a plain `Vec` is rematerialised), `u1`/`v1` between the z chain and the colour
  chain. `_unresolved`: writable colour statics (the accepted `data_type` pragma), the tumble spawn draws the delay first and stores it
  after the life (`dl = (rand() >> 4) & 3; lm = ...; life = life_max = lm; delay = dl;`), declarations `j, tick, slot, dl, lm, i, np`.
* `fx_helix64b_draw_n1` (z267, z171's comment only): `FxPrim1 dead` with both projections written into its vertex (`&dead.pos` is the
  address the target keeps in r25), `Vec pe[2]` for the two ends (`pe[1]` is stored every point although only copied: an array
  element store survives), the eight colour bytes (`cr..ca`, `cr2..ca2`) loaded before the sixteen stores, `GfxOT* ot` before `k`.
  Rolled out to `fx_helix64_draw`, `fx_helix64b_draw` and `_r1`-`_r5` (22 instances, 147 -> 21 words; `build/vt/helix_roll.py`).

Closer, not exact:
* b131 `_unresolved`: 144 -> 127 words committed; **10 register words** with the writable-colour pragma. The arch is an inline helper
  on a parameter block passed by pointer (`static inline void fx_b131_arch(B131Arch* hx)`; the reloads of n/amp/a0/da from the frame
  are the aliasing of `*hx` with the stores through the path pointer), the light block is `fx_light_step_c`, the work parameter is
  typed. Left: the noise cursor's register and the twist spawn's `idx`/pointer swap (`hard-functions.md`).
* `fx_loops_step` (b143/b161/b166): three inline-helper shapes tried, still 18 words (pool base r31).
* z098, b166 (`fx_coils_step`): not reached beyond a look (leads in `hard-functions.md`).

Levers (new): an inline helper on a pointer-passed parameter block (frame reloads of its fields every iteration are the sign);
an array of two `Vec`/`f32` where the target keeps an element address in a register or stores a copy that is never read; angle
induction variables with the products in the first block; a call result through a local of another type gives `mr r0,r3; mr rX,r0`.

Tools (worktree `build/`): `link3/fsc.py` and `link3/sbs.py` (side-by-side of one function), `vt/vt.py` (variant scorer, now deletes
its temp dirs), `vt/vsbs.py` (side-by-side of an `.inc` variant), `vt/msbs.py` (of a whole-module variant), `vt/mv.py` (move a line to
every position), `vt/perm.py` (all orders of N lines; `-` for a whole-module variant, `PERM_AFTER=` to skip earlier matches),
`vt/helix_roll.py`.

## Link lane S: sprites, rings, burst (2026-10-19, Opus)

No module linked; two shared bodies exact, two closer (fuzzy 181 rose, 74 to 100%, 0 dropped; WARN 116, MISSING 0;
`233 files OK`, `main.dol: OK`).

* **`fx_sprites_step` exact** (53 instances): `f32 depth[4]` (16 class) and the switch temps at function scope in the
  original's order (`Vec t; f32 depth[4]; Vec t3; Vec t1; Vec t0;` after `corner`), case 2 as two swaps
  (`t0 = v0; v0 = v2; v2 = t0; t1 = v1; ...`), chained corner stores (`corner[1].x = corner[2].x = size;` ...,
  z chain last), `c = cos(rad); w = 0.5f * (1.0f + c);` and `c = sin(rad);` through one named temp.
* **`fx_motes_step` exact** (21 instances; not owned by any lane, it blocked b052/b060/b064/b111/b070/b072): written like
  `fx_debris_step` (atlas cell through `fx_cell_uv1c`, block-scope uv statics instead of file-scope arrays, which put
  their addresses in registers), the sprites switch layout, `Mtx mv; Mtx view; Mtx cam;`, the four corner angles written
  inline (a reused `ang` variable gave the last one another register), `k = cos(...)` named temp. **Behaviour fix:** the
  texture-mode-2 / uv x2 branch tests `flags & 1` (target `clrlwi.`), not `& 2`; `& 2` is only the odd-frame dimming.
* `fx_rings_step` 175 -> 25 register words, `fx_burst_step` 346 -> 92 (80 with writable colours): rows in
  `docs/hard-functions.md`. **`fx_burst_step`'s ring colours and the `_unresolved` colour statics of b052 are writable
  statics** (structure 0 only with `static GXColor` plus the `data_type` pragma), but the pragma names the pool and makes
  `equiv_check` WARN on every non-exact function of the module, so the files keep `static const` until a module can link.
* b052, b060, b064 `_unresolved`: spawn stores by index (`w->motes[slot].life`, the target addresses from the work base),
  `s32 slot`, `s32` delay/life temps: 93 -> 99%. b052's is 5 register words from exact with the pragma (the noise-loop
  counter and the debris slot share r26 in the target); `build/ls/idx.py` does the rewrite.
* What links next: b052, b060, b064, b111 need only `fx_rings_step`, `fx_burst_step` and their `_unresolved` (then the
  `data_type` pragma); b076 the same (its `fx_debris_step`/`fx_tails2_step` show 100.0 but are not exact yet: check pool
  displacements); b120 needs `fx_rings_step`, `fx_rkt_tubes_step`, `fx_rkt_sparks_step`, `_unresolved`.
* Tools (worktree `build/ls/`): `fsc.py` (copy of `link1/fsc.py` with `FSC_SRC`), `var.py`/`apply.py` (old/new text
  variants), `combo.py` (all subsets), `decl.py` (declaration permutations / climb), `declset.py`, `regmap.py`
  (register mapping of a diff), `fz.py` (fuzzy compare), `left.py` (modules near linking), `idx.py`.

## Link lane F, funnel family (2026-10-19, Opus): every function of b000, b002, b162, b163, b172, b173, b181, b182 exact

All eight modules now have no non-exact function (objdiff 100%, `233 files OK`, `main.dol: OK`, `equiv_check` WARN 116, MISSING 0;
fuzzy 38 rose, 37 to 100%, 0 dropped). **Not linked yet** (the lane ran out of time before the link step): each needs the usual
`#pragma section code_type ".init"` before the prolog include, its inits declared after it, `effect_matching` and the
`ldscript_template` line, then `data_check`. Their `.rodata` was already identical.

* **`fx_funnel_rings2`** (+ `_r1` b002, `_r2` b130/b149/b157, `_r3` z088): declarations `j, i, k, base` (j first, base last).
* **`fx_funnel_helix2`** (+ `_r1` z164/z182) and **`fx_shells2_place`** (+ `_r1` b130/b149/b157, `_r2` z064/z068/z154, `_r3` z088): the angles
  come from **one running point counter over both helices/shells**: `m = 0;` before the outer loop, `fn(a1 + m * 0x6385)` etc. in the point
  loop, `m++` at its end; the persistent `a1 += step` user counters and the per-helix copies `t1 = a1` (or `t1 + k * step`) were wrong.
  The compiler turns `a1 + m * step` into an induction variable that it creates in the outer loop after the org pointer, which is
  what put it above the row pointer. The radius is a user variable **assigned inside the point loop** (`rad = amp * (f32)n / 16384.0f;`,
  hoisted by the compiler: this keeps the target's order of the two hoisted float constants), declared after `sb, sa`. `_r2`
  (the fixed two-shell copy) also needs `kr = 1.05f * kr;` and `f = fabs(...)` before `h *= 0.5f`.
* **`fx_orbit64_place`** (+ `_r1` b002/z088): the sums written left to right, **`angle = turn + turn_wob_a + turn_wob_b;` and `angle = tilt_seed + tilt_wob_a + tilt_wob_b;`**
  (the parenthesised `ang + (v1 + v2)` made MWCC reassociate to `v1 + (v2 + ang)`, and with it the parameters were coloured first,
  r30/r31, instead of last, r15/r16), plus the declaration order `t28, t27, i, k, t24, t23, t22, v1, v2, v3, b1, b2, v4, q, n, ang, a`
  (read off the target: registers descend with declaration order for these). Finding it: `build/lf/regmap.py` in the lane worktree
  prints the target-to-ours register permutation per variant with variable names, which showed the parameters as one rotated block.
* Tools (lane worktree `build/lf/`, copy to `build/cw/worker_tools/link_f/`): `pv.py`/`climb.py` (variant scorer, decl/option/block
  climb), `sd.py` (diff), `rebody.py` (library body under a copy's signature), `regmap.py`, `probe.py`, `exp/` (MWCC experiments).

## Link lane P: splines family (2026-10-19)

Exact: **`fx_strips_step`** (24 instances; b039 b044 b054-b058 b061 b063 b065 b068 b069 b071 b075 b083 b090 b094 b103 b104
b113 b145 b148 b154 b165). Levers: the atlas branch is the inline `fx_cell_uv1c` (its templates at pool 0x110); the else branch
four separate `GfxUV` locals (an array went to the stack); `span` is an `s32` converted in the loop; `f32 depth[4]`; `view`
declared before `mv`; the byte differences go into `f32` temps read as `strip->table[idx]` (`lbzx`), `idx += 6` before the
floats; `x = span * strip->scale_a;` as its own statement before the temps, then `x = x * fa / 255.0f;`; the second quad is
stored z, y, x per vertex; float temps declared `f32 fa, fb, fc; f32 x, y, z; s32 span;`.

Much closer, not exact (rows in `docs/hard-functions.md`): **`fx_spline3`** 88.1 -> 99.2 (81 words, register permutation of three
pointer IVs in the middle loop): it is the textbook natural cubic spline (Okumura's `maketable`/`spline`):
`fx_spline_table(x, y, z, n)` with `h[8]`, `d[8]` (d used 1-based, h declared first), `z[n-1] = z[0] = 0`, and
`fx_spline_value(t, x, y, z, n)` with the binary search; arrays of 8; `f32 fm = (f32)sp->m;` shared by the step and the loop test;
`t[i] = t[i-1] + fx_sqrtf(...)` (call inside the sum). **`fx_splines_step`** 77.6 -> 99.5 (42 words, colouring only in the uv
block): `Vec c[5]` holds the points (c[0] = A, c[1] = B, c[3]/c[4] = the two mode-1 attachments) and later the corners;
`switch (rb->mode)`; one `FxHist* h` per record (`h->life = h->life2 = rb->life`); `/ 2.0f`; uv templates as four `GfxUV`
locals; c[0]/c[3] copied after c[1]/c[2]; `fx_find_free_hist` in index form (`p[i].life`; also nearer for `fx_tailgen_step`).

**b075 `_unresolved` is exact** with the b080 template (light through `common/light_step.inc` included after the epilog,
`w->ribbon[0].field` stores, `slot` reused as the ring loop counter, `void* arg` copied into `B075Work* w` with
`memset(arg, ...)`, strip stores color, scale_b, half, scale_a) **but only with writable colour statics and the `data_type`
pragma**; in an unlinked module that pragma makes `equiv_check` WARN on the other functions (pool symbol), so the committed
source keeps `static const` colours (42 masked words) and the exact variant is in the lane's scripts (`b075_exact_pragma.c`):
switch it in when `fx_spline3` and `fx_splines_step` are exact, then link b075 (nothing else left; `.rodata` identical).
Real fix: b075's strip `variant` is 0xA (was 0xB). b041 `_unresolved` (85%) has the same template (ribbon by slot, arch path)
and was not finished (b041 left unchanged).

Tools (worktree `build/p/`): `fsc.py`, `dump.py`, `var.py` (product of text alternatives, `MET=dw`), `movel.py` (try every
position of one or two lines), `dhr.py` (declaration climb on a line range), `rperm.py` (random topological statement orders;
never commit while it runs), `left.py` (non-exact functions per module), `proscan.py` (prologue pattern scan), `splice.py`.

## Link lane U: burst (2026-10-19, Opus)

**`fx_burst_step` is exact in its writable-colour form in all 49 includers** (b039 b044 b047 b049-b058 b060-b072 b074 b076
b077 b083 b090 b094 b095 b097 b103 b104 b108 b109 b111-b113 b144 b148 b154 b155 b159 b160 b174 b176). The committed source
keeps the `const` form (20 structural words: the colour loads move above the colour_a store), so no includer changes
status yet; fuzzy rose in all 49 (96.8%), 0 dropped; WARN 116, MISSING 0; `233 files OK`, `main.dol: OK`. No module links
from this lane alone: every includer still needs `fx_rings_step` and its `_unresolved` (lane R); b052, b056, b060, b061,
b064, b104 and b111 need nothing else.

* **From 80 to 12 words:** the ring delay and the spark angle are products of the loop counter, `delay = j * 3` and
  `3.1415927f * (j * 6 - 90) / 180.0f`, not running variables (`ang = 0; ... ang += 3` / `ang = -90; ... ang += 6`).
  As a user variable `ang` was coloured above the compiler's trigger and pool-entry pointers (r23 against the target's
  r25); as products MWCC makes the induction variable itself, at its use, and it lands where the target has it.
* **12 to 2:** the angle written inline in both `sin`/`cos` calls (no `rad` variable; with one shared `rad` the two
  spark loops wanted opposite `sp`/`rad` declaration orders), and `life = life_max = 0x18` chained in the ring variant's
  spark block.
* **2 to 0:** **one scratch int `k` holds the ring variant's spark slot and the other variant's spark delay** (the target
  gives both r21; with separate variables the slot shared r23 with the pool-entry pointer, whatever the declaration
  position or scope of either).
* **Per-module colour form:** the `.inc` starts with `#ifndef FX_BURST_COLOR_QUAL` / `#define FX_BURST_COLOR_QUAL const`
  and declares `static FX_BURST_COLOR_QUAL GXColor c_ring_a/b`. A module that links defines it empty after its
  `fxlib.h` include, next to the accepted pragma:
  ```c
  #ifdef __MWERKS__
  #pragma section data_type ".rodata" ".rodata"
  #endif
  #define FX_BURST_COLOR_QUAL
  ```
  (both in the same commit that links the module, as for every writable-colour module). Checked in that form: the
  body is exact in all 49 modules, and the `.rodata` of b052, b056, b064 and b111 is byte-identical to the original
  (those modules' `_unresolved` colours are still `const`; lane R decides theirs).
* `fx_burst_step_r1.inc` has no includer (orphan retarget); `fx_burst_step_z175` (z175) was not touched.
* Tools (worktree `build/u/`, to be copied to `build/cw/worker_tools/effect_modules/lane_u/`): `bv.py` (variant scorer:
  applies old/new pairs to the `.inc`, compiles it inline into a copy of the module with the pragma and the empty
  qualifier, `BV_CONST=1` for the committed form, 8 in parallel, prints raw/struct and the register map), `dclimb.py`
  (every insertion move of one declaration), `allmods.py [const]` (score in every includer), `v1.py`-`v11.py` (the
  variant files of this lane), plus lane S's `fsc.py`, `regmap.py`, `fz.py`.

## Link lane O: helix draws, coils, loops, z098 (2026-10-19, Opus)

No module linked (b143 still waits on `fx_loops_step`; b014, b166 and z098 have other blockers). Fuzzy 28 rose (19 to 100%),
0 dropped; `equiv_check` WARN 116, MISSING 0; `233 files OK`, `main.dol: OK`; `.rodata` of b070 and b166 identical.

Made exact:
* **The helix draws** `fx_helix64_draw`, `fx_helix64b_draw`, `_r1`-`_r5` (22 instances; exact where the module's pool is complete,
  pool displacements only elsewhere): the two addresses the target computes before the `s->live` test are pointer locals,
  `Vec* vp; f32* zp;` declared before `ot`/`k` and set before the test (`vp = &dead.pos; zp = &zr[1];`). The origin's projection
  writes through `vp`; each point's projection passes `&dead.pos` and `zp`; the copies stay `pe[0] = dead.pos;` and
  `pe[1] = dead.pos;` (a `*vp` read in the loop is folded to the stack slot and the register goes). An early return or `wa`/`wb`
  above the test (lane N) did not do it.
* **`fx_coils_step`** (b166; b014 pool-only, its `.rodata` is not complete), 248 -> 0 words: `f32 depth[4]` (the frame, 0x10
  short: the four uv templates then sit in the 8 class below it); the uv templates as one block per corner placed **before** the
  angle (the conversion-temporary slots showed the target converts `j - 1`, `j`, then the angle's `j`); the angle in two
  statements (`ang = rate * (f32)j; ang = 3.14159274f * ang / 180.0f;`: the one-statement form coloured pi first, the target pi
  last); chained corner stores (`pt[1].x = pt[2].x = radius * (f32)cos(ang); pt[1].y = 0.0f; pt[2].y = rise; pt[1].z = pt[2].z =
  ...`); the alpha chain `q.v[0].color.a = q.v[1].color.a = ...` (the target stores v[1] first); a `segs = n4 + 1;` user variable;
  declarations `n, segs, i, j, n4, tick, age` and `ang, rate, radius, step, base, rise`; the late-phase height through `rate`
  with the life converted **first** (`rise = (f32)c->life; rate = (f32)c->flat * c->rise / (f32)(c->life_max - c->flat);
  rise = rate * rise;`: the conversion order decided which of the volatile registers r4/r5 held `life` and `flat`).
* **`fx_rcoils_step`** (b070, b160; not on any lane's list, but the same body family): the same shape, the radius ratio
  `rad = (f32)c->life; rate = c->radius / (f32)(c->life_max - c->flat); rad = rate * rad;` and the mean depth written `/ 4.0f`.

Not exact:
* `fx_loops_step` (b143, b161, b166): still 18 words (pool base r31 against `n`/`0x4330` r30). The coils levers do not move it;
  a 576-combination product of statement and expression forms all keep the pool base first (`hard-functions.md` row).
* z098 `_unresolved`: unchanged (272 words, 91 with the writable-colour pragma). The pragma placed after the function does not
  help (function statics are emitted when the function is compiled); the target frame has an untouched 24-byte object at
  sp+0x60..0x78. Linking still needs a decision on the jump table (`hard-functions.md` row).
* b166 `_unresolved`: 749 words committed (the beam seed is now `(rand() >> 4) & 0xFF`, the target's `rlwinm`). The saved
  pragma variant `build/lo/b166_p2.c` (writable colours, `void* arg` copied into `B166Work* w` with `memset(arg, ...)`) is at
  592 raw / 123 masked words: left are the switch value reload at the 0x13/0x22 case (the target compares the switch register),
  the debris spawn's slot test, a counter kept for the colour-ramp loop and the light/`sv` stack order.

Levers (new): pointer locals assigned before a guarding `if` when the target computes loop addresses above the test; the order of
int-to-float conversions inside one expression decides which volatile registers the loaded operands get (convert the late
operand into the result variable first); for uv templates the "one block per corner" lever also fixes the frame and the
template-word registers; a two-statement angle changes the colouring order of the hoisted float constants.

Tools (lane worktree `build/lo/`): `vrun.py SPEC` (parallel text variants of a body or a whole module, `BASE=` override, `-d`,
`-w`), `roll.py SPEC [--apply]` (one transform over several `.inc` files, every includer scored before/after, applied only when
none gets worse), `topo.py SPEC N` (random topological statement orders with dependencies), `combo.py SPEC` (product of text
alternatives with a register signature), `cobj.py MOD SRC OUT` (compile a module source), `docrows.py`, `docsec.py`; specs
`s_h*.py` (helix), `s_c*.py` (coils), `s_r*.py` (rcoils), `s_l*.py`/`cb_l1.py` (loops), `s_u1.py` (b166).

## Link lane R: rings and the burst modules (2026-10-19, Opus)

**Seven modules linked: b052, b056, b060, b064, b072, b076, b111** (42 of 233 linked). All in the writable-colour form (the
`data_type` pragma, non-const colour statics, `#define FX_BURST_COLOR_QUAL` empty; `build/r/wform.py` writes it). Gates at the
end: `233 files OK`, `main.dol: OK`, `equiv_check` WARN 116, MISSING 0, `data_check --modules` clean for all seven, fuzzy against
the lane's start build 119 rose (71 to 100%), 0 dropped.

* **`fx_rings_step` exact** (54 instances; z008's copy is pool-only, z008's pool): a separate bound `segs = n * 4 + 1`
  declared right after `n`, the previous-point copies per point (`ix = pix; ox = pox; iy = piy; oy = poy;`), the cos/sin
  results through one temp `t`, and the float declarations in point order `pix, piy, ix, ox, iy, oy, pox, poy, ang, rate,
  u1, u0, t` (the `fx_loops_step` order translated). The temp alone or the order alone changed nothing: together they moved
  the hoisted 180.0 from f31 to f20.
* **`fx_flips_step` exact** (b072): the `fx_sprites_step` layout (`f32 depth[4]`, `Vec t; f32 depth[4]; Vec t3; Vec t1;
  Vec t0;` at function scope, case 2 as two swaps, chained corner stores), `age = f->life_max - f->life;` computed right
  after `PSMTXConcat` (it lives across the prim calls), the cos through a temp (`cv = cos(...); w = 0.5f * (f->wave + cv);`),
  `GameTexBuf* tex` declared after `i`.
* **`_unresolved` of b052, b056, b060, b064, b072, b076, b111 exact** (see the effect-notes lever lines): the noise loop
  counts with the reused `cmd` parameter (b052, b056, b060, b064) or a loop counter (`g`, b072); block-scope slots for the
  debris (`s32 dslot = ...`) and tails; `s32` (not `s16`) disc slot; spawn blocks in index form with `s32 dly, lf` temps
  (`FxDebris* d` and `tl->`/`mt->`/`fl->` block pointers were wrong); the strip stores colour, scale_b, half, scale_a (b056,
  like b075); tails delays `k` (b111) and `k * 2` (b076) instead of running `dly` counters; b076's two model points as
  `Vec p[2]` (the target keeps `&p[1]` in r29), `dy = va.y - vb.y` named before the square root, compound `rot.x -= ...`
  updates, and `if (...) return 1; return 0;` at the end.
* **b076's pool**: 0x40 bytes of uv tables before `fx_debris_step`'s literals belong to an uncalled `fx_tails_step`; the
  module now includes `tail/fx_tails_step.inc` before the debris body (the linker strips the function).
* Closer, not exact (rows in `docs/hard-functions.md`): `fx_rkt_tubes_step` 117 -> 14 register words (one uv block per corner,
  rim stores x, y, z, `z = depth[0]` read once for both submits, cos/sin temp), `fx_rcoils_step` 99 -> 28 (chained rim and alpha
  stores, per-corner uv blocks, angle after the blocks, `/ 4.0f` mean, `segs` bound), b061 `_unresolved` 28 (only its afterimage
  block, whose `FxAfterimage` base the target keeps in r9; b057 has the same block), `fx_rkt_sparks_step` (frame 0x20 short,
  dead colour copies of a by-value helper not reproduced).
* Not linked (need other bodies): b053 (`fx_tubes_step`, `fx_coils_step` of lane O, `_unresolved` 143), b070 (`fx_rcoils_step`,
  `_unresolved` 471), b104 (`_unresolved` 784, frame 0x1D0 against 0x1C0), b120 (`fx_rkt_tubes_step`, `fx_rkt_sparks_step`,
  `_unresolved` 204), b061 (afterimage block).
* Tools (worktree `build/r/`, to be copied to `build/cw/worker_tools/effect_modules/lane_r/`): `rm.py` (target-to-ours GPR and
  FPR map per variant, prologue saves ignored), `uclimb.py` (dependency-respecting statement-order climb, `.inc` or module with
  `MODSRC`), `mvar.py` (module-level variants scored in the writable-colour form), `mhc.py` (module declaration climb), `prag.py`
  (score a module in the writable-colour form), `wform.py` (write that form into the source), `slotv.py` (block-scope slot subsets
  plus `cmd` noise counter), `loopv.py` (loop-counter assignments), `fam.py` (the family transforms), `sbs.py` (side by side),
  `mods.py` (non-exact functions per module, raw-word check of the 100% ones); variant files `v*.py`, `m*.py`.

## Link lane L: splines and the writable-colour modules (2026-10-19, Opus)

Three modules linked (38 of 233 with them): **b075**, **b041**, **b131**. Fuzzy 78 rose against the start of the lane (39 `fx_spline3`, 33 `fx_splines_step`, 3 `_unresolved`, 3
`fx_tailgen_step`), 0 dropped; `equiv_check` WARN 116, MISSING 0; `233 files OK`, `main.dol: OK`; `data_check` clean for the three.

* **`fx_spline3` exact (39 instances).** Not a statement-order puzzle: the counters are `int`. `s32` is `long` under CodeWarrior,
  and a `long` counter makes MWCC create the middle loop's pointer induction variables in another order (ours d, x, h, z; the
  target d, z, x, h), which permuted three registers in each of the three inlined tables. Found by compiling the unchanged body in a
  stand-alone file: with `typedef int s32` it gave the target registers, with `long` ours; a search over the int/long choice of all
  ten counters (`build/l/ctx4.py`) showed that `FxSpline.n`, the table's `n` and `i`, the value search's `n` and `fx_spline3`'s
  `i` must be `int` (the others are free; all are `int` now, and `FxSpline.m` too). Statement forms, declaration orders, block
  scopes, a macro body and parameter orders had no effect at all on the induction-variable order.
* **`fx_splines_step` exact (32 of 33; b014 pool-only).** The uv templates are one block per corner (the `fx_twists_step` lever):
  `{ GfxUV uv = { 0.0f, 0.0f }; uv.v = step * (f32)e; q.q.v[0].uv = uv; }` four times; the `t0`/`t1` temps are gone. b014's copy
  differs only by a 28-byte block (`0, 1.0, 0, 1.0, ...`) missing in front of the templates in its pool (`data_check` ORIG-ONLY at
  0x2D0): a stripped body or another body's templates; b014 is not linkable yet anyway (`_unresolved`, `fx_coils_step`).
* **b075 linked** from lane P's exact `_unresolved` (writable colours and the `data_type` pragma, the `.init` pragma; the strip
  variant 0xA fix was already in).
* **b041 linked**: its `_unresolved` was rewritten from b131's shape and matched on the first try: lane N's arch helper (copied as
  `fx_b041_arch` with `B041Arch`), `fx_light_step_c`, the noise helper, the ribbon by slot with indexed stores
  (`w->ribbon[slot].life_max = 0x5C; ...`, ring clear `for (i = 0; i < w->ribbon[slot].n + 1; i++)`), the debris slot in `tick`,
  the tails counter `idx` as the delay, twists by slot (`drx = dry = 0.0f; phase = dphase = 0.0f; len = 2.0f;`,
  `pos = w->path[idx]`, `dx, dz, dy`).
* **b131 linked**: two inline helpers closed lane N's last 10 register words. The noise fill `fx_noise_fill(u8* np)` (its cursor
  and counter are allocated at the inlining, so the cursor gets r29 instead of the dead `cmd`'s r26) and the twist spawn's arch
  segment index `fx_b131_arch_index(f)` (`f < 0x28 ? f - 0x18 : f - 0x28` as a helper result lands in r4 below the inlined
  find-free pointer; three helper shapes all match). Declaration orders, int types, variable roles, block scopes, statement moves
  (`build/l/mvm.py`), a local find-free copy and a twist-spawn helper did not.
* **`fx_tailgen_step` 90% -> 99.4%** (b074, b077, b086; unowned splines-family body): the history record through
  `h = &hist[g->ring[0]]; h->life = h->life2 = g->life;`, the spline input through `h = &hist[g->ring[k]]`, the samples indexed
  `sp.out[j]` (the target's induction variable starts at `&sp`), `dx, dy, dz`. 33 register words left (`hard-functions.md`).

Saved variants (worktree `build/l/`): `b131_L4.c` (lane N's pragma version), `b131_N1.c` (with the noise helper, 7 words),
`b041_A.c` (the exact b041), `tg_v1.inc`..`tg_v3.inc` (tailgen steps).

Tools (worktree `build/l/`, copy to `build/cw/worker_tools/link_l/`): `rv.py` (whole-module text variants, parallel), `rvi.py`
(the same for an included `.inc`, optional signature function), `mvm.py` / `mvi.py` (move every line of a range to every
position, module / `.inc`), `ctx.py`, `ctx2.py`, `ctx3.py` (compile a body in other contexts: what in the TU changes it),
`ctx4.py` + `ctx4show.py` (int/long search over a body's counters in a stand-alone file, scored against the original), `toy3.py`,
`toyperm.py`, `toy5v.py` (induction-variable and register-order toys), `tt.py` (compile and disassemble a stand-alone file),
`inst.py FN` (fuzzy of every instance), `decls.py`, `mk041.py`, `hf_edit.py`, `doc_edit.py`, `pcchk.py` (copy of run 19's).

## Link lane 6: the burst/ribbon family `_unresolved` bodies (2026-10-20, Opus)

**Fifteen modules linked: b039, b047, b055, b058, b063, b065, b066, b068, b071, b083, b113, b145, b154, b165, b174** (60 of 233
with them). Only their `_unresolved` was left (plus `fx_burst_step`, which is exact in the writable-colour form since lane U), so
each one links in the writable-colour form (`data_type` pragma, non-const colour statics, empty `FX_BURST_COLOR_QUAL`). Gates:
`233 files OK`, `main.dol: OK`, `equiv_check` WARN 116, MISSING 0, fuzzy against the lane's start 29 rose (28 to 100%), 0 dropped,
`data_check --modules` clean for all fifteen, `pcchk.py` clean. b103's `_unresolved` is closer (tail variant after `tex`, masked
beam seed), not exact.

These bodies are one family (a ribbon, a burst, debris, discs, a beam, strips/tails/motes, a light, sometimes a camera shake and a
fountain of sprites and rings), and the same dozen source choices decide every one of them; which value each choice takes differs
per module, so the lane scored them as a product instead of by hand (`build/link6/fam2.py` holds the transforms, `famrun.py` the
search, `famlink.py` writes, checks and links):

* `void* arg` copied into the typed `w`, with `w` declared first, last or right before `ot` (b145/b066: first or last; b047:
  before `ot`); `memset(arg, ...)`.
* `FxRibbon2* rb = &w->ribbon[0];` blocks written as `w->ribbon[0].field`; the ring-clear loop counts with another existing local
  (`k`, `slot` or `j`; the target keeps its own register for it and shares the 0 with the byte stores otherwise).
* The noise loop counts with `cmd` (lane R) or with `i`: decided by which of `cmd`/`ot` the target gives which register.
* Spawn blocks by index (`w->motes[slot].x`, `w->tails[slot].x`, `w->sprites[slot].x`, `w->strips[slot].x`), debris with a
  block-scope `s32 dslot`; a rand() delay is drawn into a block-scope temp before the life stores (`u8 dly; dly = ...;
  life = life_max = K; delay = dly;`); constant lives are chained (`life = life_max = 0x18`: life_max is stored first).
* Small store orders: the tail `variant` right after `tex` (b083, b103, b113), beam `scale, half, zscale` (b055, b063, b071),
  rings `pad2` before `life` (b145, b165), the strip colour first (lane R); `s16 slot` as `s32`; seeds as `(rand() >> 4) & 0xFF`.
* Stack objects: the start probe goes through `rv` and there is no `tv` (b039, b058, b083, b113); `Vec rv` declared before `v`;
  b165 uses one `Vec v` for both the beam position and the fountain position.
* Inline helpers whose locals sit below the light helper's in the frame: the camera shake is `fx_cam_shake_step(&w->shake)`
  (new `src/effect/lib/common/shake_step.inc`; b047, b165: the shifted point `shifted` is the lowest stack object), the light is
  `fx_light_step` or, after an inlined `fx_sqrtf`, `fx_light_step_c` with the caller's `col` (b145).
* Per module: b047 counts its halo loop with `cmd`, the 80-debris loop with `tick` and stores the debris life as a chain; b154's
  strip parity is `(i * 3 + j) & 1` (the original's `k` counter is a compiler induction variable) with the outer loop on `j` and the
  inner on `i`; b145's sprite angle is `j * 0x78` (no running `ang`) and its `p.x += 7.0f` replaces the folded `0.0f + 7.0f`.

What is left of the family (raw words, writable-colour form): b103 100 (`cmd`/`ot` register swap, motes block), b057 176 (the
afterimage block of b061 plus registers), b148 260, b090 510, b044 631, b070 808, b104 1318; b061 only its afterimage block (no
C shape found, see `hard-functions.md`). The other families from the brief were not reached: `fx_loops_step` (b143) got one
int/long sweep of its counters (no change); b053, b120, b155 and z098 were not reached, b104 and b070 only got the family
search (the family work linked more modules per hour).

Tools (worktree `build/link6/`): `fam2.py` (transforms), `famrun.py MOD [--product] [--only g,..] [--fix o,..] [--start o,..]`
(coordinate descent or product over the option groups, always in the writable-colour form), `famapply.py MOD opts [--check]`,
`famlink.py MOD opts` (writes the source, `wform.py`, `linkmod.py`; refuses unless exact), `climb.py FILE MOD FN A B`
(line-move climb on a whole-module file), `perm.py FILE MOD FN LINE...` (all orders of some lines), `sbs.py` (side by side),
`left.py` (unlinked modules by non-exact count), `fuzz.py OLD NEW`, `beamzs.py`, `fix039.py`, `s_*.py` (vrun specs); it uses
lane R's `fsc.py`/`prag.py`/`wform.py` (`build/r`) and lane O's `vrun.py` (`build/lo`).

## Link lane 7: the rest of the burst family, bounce and spin-quad bodies, bolts (2026-10-21, Opus)

**Eight modules linked: b044, b050, b051, b062, b067, b070, b090, b148** (68 of 233 with them), all in the writable-colour form.
Gates: `233 files OK`, `main.dol: OK`, `equiv_check` WARN 116, MISSING 0, fuzzy against the lane's start 29 rose, 0 dropped
(exact effect functions 4724 -> 4744), `data_check --modules` clean for the eight, `pcchk.py` clean (also for b049, b053, b104,
b120, b155, b160, z168).

Levers (each found by scripted variant products, `build/e7/vr.py` with spec files):

* **Two-point loops walk `p = &pts[j];` at the top of the body** (b148, b090, b120), not `p = pts; ... p++` or a `for` with
  `p++`: the pointer then takes the target's register above `slot`, and a counter-role search over every loop of the function
  (`build/e7/roles.py`) settles the rest (b148: the 0x20 case on `i`/`j`, the 0x24 case on `k`/`i`).
* **The start probe and later points are separate objects or reuse `pts[0]`** (stack map with `build/e7/soff.py`): b090's last disc
  and light position is `pts[0]`, b104 has its own probe `tv`; b050 and b104 needed the Vec declaration orders permuted
  (`build/e7/dperm.py`).
* **Original oddities kept:** b090's ring clear reads `w->ribbon[0].n` whatever the slot (every ribbon has n = 8, so it is the same
  bound); b044's switch value is held in a `frame` local that `sel` reuses (the target does not reload `w->frame`).
* **More chained lives:** beams and quads (`life = life_max = K`), rings (`life = pad2 = K`), b090's ribbons; b070's beam position
  stored after `drot`, its sprite angle written after the radius (inline in sin/cos for the second branch), `pos.y += 2.0f`.
* **The zero stores of the two points in z/y pairs** (`pts[1].z, pts[0].z, pts[1].y, pts[0].y`).
* **`fx_bounce_step` and `fx_spinquads_step` exact** (b049, b050, b051, b062, b067): `f32 depth[4]` (a 16-byte slot), the
  case-1 and case-3 swap temps at function scope, case 2's block-scope `Vec t1; Vec t0;` used as two separate swaps
  (`t0 = v[0]; v[0] = v[2]; v[2] = t0; t1 = v[1]; ...`), the corners as chained stores (`c[1].x = c[2].x = sz;
  c[0].x = c[3].x = -sz; c[0].y = c[1].y = sz; c[2].y = c[3].y = -sz; c[0].z = c[1].z = c[2].z = c[3].z = 0.0f;`) and the
  cos result into `f` before `f = 0.5f * (d->wave + f)`.
* **`fx_bolts_step` 86.6 -> 96.6%** (b049, b155, b160, z168): the jagged path is an inline helper on a parameter block
  (`FxBoltPath {n, amp, a, b, pp}`, `fx_bolt_path(&hx)`, lane L's arch lever): the original's stack slots 0x3C..0x60 are that
  block. Left: see `hard-functions.md`.
* **b104** (structure exact, 20 register words): b041's arch helper, the counts table as a `static const` struct copied into a
  local after `ot = fn_800A1998()` (its template is the first thing in the pool), `fx_noise_fill`, `fx_light_step_c`, the twists
  indexing `w->path[j][idx]`.

Not linked: b104 (20 register words), b053 (105 register words, plus `fx_tubes_step`), b120 and b155 (`_unresolved` exact in the
writable form, blocked by `fx_rkt_tubes_step`/`fx_rkt_sparks_step` and `fx_bolts_step`); b061/b057's afterimage block and the
rocket bodies were not reached. b104, b053, b120 and b155 are committed in the const form; their writable forms are
`build/e7/*_best_writable.c` (copy them in when the blockers go, then `wform.py`/`linkmod.py`).

Tools (worktree `build/e7/`): `vr.py MOD FN BASE SPEC [--product] [--best OUT]` (text-variant products, `VR_STACK=1` masks stack
offsets), `dperm.py` (declaration permutations), `mv.py` (move one line), `roles.py` (counter-role variants for `vr.py` specs),
`dd.py` (`-r` registers, `-s` stack masked), `rmap.py` (register map), `soff.py` (stack offsets side by side), `fa.py` (lane 6's
family options to a file), `cform.py` (const form of a writable-form source), `mk104*.py`, `mkbolt.py`, `s_*.py` (specs); it uses
lane 6's `famrun.py`/`famlink.py` (`build/link6`), lane R's `fsc.py`/`wform.py` (`build/r`) and `linkmod.py` (`build/nl`).

## behav_check findings (lane Q4, 2026-10-21)

`tools/behav_check.py` (value provenance: field accesses by base, constant stores, stack-local stores, call arguments; usage in
`docs/matching-notes.md` section 7) over all 1,825 non-exact effect instances found these behaviour bugs, all in retargeted or
hand-copied bodies that `gate.py`, `fcheck2.py`, `constchk.py` and `equiv_check` had passed (no fuzzy dropped; 33 rose, z151
`fx_surge_pulses_draw_r1` and z171 `fx_model8_draw_r3` now exact):

| Body (modules) | Was | Original | Check |
|---|---|---|---|
| `fx_wave_init_b`, `_b_p1`, `_b_p3`-`_p6`, `_b_p8`, `fx_wave_init_p2`, `_p7` (b020 b021 b029 b030 b098 b101 b158 b024 b153) | helix colours hela/helb left at the template's (0x60, 0x60, 0x80 / 0, 0x40, 0xFF) | per-module values (`game-engine.md` 3.7) | CST |
| `fx_rings16x2_place` (b048 b082 b099 b100) | group origins written to the scratch's +0x650 | the work area's +0x650 (the draw `fx_discs16_draw_r1` reads `w->org`, so on PC the rings were drawn at stale positions) | ACC |
| `fx_band2b_place_r3` (z257 z299), `_r4` (z269) | position copied from the scratch's +0x14 / +0x18 | the work area's +0x14 / +0x18 | ACC |
| `fx_b19_swarm_place` (b019 z010) | sparks restart at the scratch's +4 | the work's +0x138 (`FxB19Work.tip`) | VAL |
| `fx_wave_shape_n1`, `_n1_r1` (z110 z163 z181) | `PSVECAdd(&w->center, ...)` (work +0x14) | the scratch's first vector | ARG |
| `fx_chain_place_r4` (b006 b013) | end point read at +0x58 | +0x88 (`Vec from[8]`) | ARG |
| `fx_streams_init_p2` (b048) | +0x638 = 16.0, +0x710[16] = 10.0 | 1.05 and 16.0 | CST |
| `fx_swarm128g_draw` (b035 b096 b151) | blend mode 1 | 0 | ARG |
| `fx_vz069_water_draw_z042` (z042) | texture slot 5 | slot 3 | ACC/ARG |
| `fx_surge_pulses_draw_r1` (z151) | blue pulse colours of the b123 family | green (exact now) | STK |
| `fx_model8_draw_r3` (z171) | `fx_quad_texture` mode 2 (screen copy) | mode 8 (its own texture; exact now). Possibly the cause of the "opening picture shows only streaks" known issue of z171 | ARG |

Match-only improvements found on the way: b017 `fx_b017_dome_place` has an unused first parameter (`fx_b017_update_b` 91.5 -> 99.2%), z020
`_unresolved` sums the target path through a local `Vec` (`v`) and copies it to `ctl->p2` (94.0 -> 96.5%). Benign patterns the
tool reports soft: per-frame-offset constant permutations of equal-size stack tables (z020 `fn_10_1D5C`, z171 `fn_37_1DD8`), word
copies of colour bytes (`fx_spire_rings_draw`, `fx_b19_rings_draw`), stack temps against direct fields (`fx_spire_update`), the
`done_n` halfword (`fx_wave_update`). Scripts: worktree `build/q4/` (`fx.py N` builds selftest fixture N and dumps both sides,
`cst.py MOD FUNC [OFF...]` constant stores per offset, `dis.py MOD FUNC [orig|ours|both]`, `fz.py BASE.json` fuzzy delta).

## behav_check soft-hit triage (lane B2, 2026-10-21)

The 81 soft hits that `tools/behav_check.py` reported after lane Q4 were triaged (the known list that remains is in
`docs/matching-notes.md` section 7). Real behaviour differences, fixed (no fuzzy dropped, 12 rose; z171 `fn_37_1DD8` exact):

| Body (modules) | Was | Original | Seen as |
|---|---|---|---|
| `fx_chain_draw`, `_r1`, `_r2` (b001 b003 b006 b013 b125 b127 z034) | layer 1 used colours 0 and 1 (the run-of-2026-10-17 "fix" misread the asm) | layer k reads `w->rgb[c][k]` and `[k + 1]` (the original indexes `w + k`); written with `k` now, 92.4 -> 95.4% | ACC soft (orig indexes the base) |
| `fx_chain_draw_r1` (b006 b013), `_r2` (z034) | points read at the scratch's +0x10 | +0x20, where `fx_chain_place_r4` / `fx_kuri_chain_place` write them | ARG soft (indexed) |
| `fx_rite_w_draw_b137` (b137) | helix origins from the scratch's +0x48C | the work area's +0x48C (`helix_pos`, written by `fx_wave_helices_b137`); 94.0 -> 95.0% | ARG soft, now hard (same path on another parameter) |
| z042 `fn_15_2258` | screen sheet, first column: vertex 2 took column j + 1's colour | column j's (r0/g0/b0) | STK soft (after the join fix) |
| z175 `fx_rkt_flakes_step` | colour template grey (0x80808080) | black at half alpha (pool word 0x00000080) | STK soft, now hard (per width) and POOL |
| z020 `fn_10_3374` | one colour block before the `r == 0` branch: the centre fan's vertex 1 had the centre alpha | a colour block per branch, the fan's vertices 1-3 take `ramp[r + 1]`; 88.9 -> 95.8% | STK soft |
| z171 `fn_37_1DD8`, z020 `fn_10_1D5C` | `eye` declared before `interest` | `interest` first (stack order of the two camera vectors): z171 exact, z020 91.25 -> 91.36% | STK frame-slot permutation |

Tool changes (each checked against the selftest, now 20 fixtures: the six new ones above plus a rebuilt `fn_800BC070` fixture,
four of them soft-only classes): reverse-postorder worklist; a block after a loop adopts the loop-generalised index/pointer instead of
the first iteration's constant; switch targets from each `bctr`'s own `cmplwi` bound and table; stack arrays written at an index drop
remembered constants (stack + index is a stack array); branches on constants (`sel = 0`) keep their dead side's accesses apart (and the
other side's hoisted copy of them is not reported); printf formats (Shift-JIS strings recognised) limit the compared varargs registers;
`.data` tables read through a neighbour's base are named by the original's symbol; unrolled runs of the same stores; word copies of
colour bytes, float fields and float templates count as the narrow/float stores of the other side; a word copy of four byte-stored
stack bytes counts as their byte stores; the same access path on another parameter is a hard ARG; frame-slot constants compared per
width; new `POOL` check; hits of 100% functions hidden (`--exact-hits`). Scripts: worktree `build/b2/` (`dis.py UNIT FUNC [orig|ours]`,
`trace_pc.py UNIT FUNC PC[,PC] [side]` register state the tool sees, `trace_stk.py` narrow/float stack stores, `rodump.py` pool bytes,
`fz.py BASE.json` fuzzy delta).

## Link lane 8: b103 linked, bolts and tubes frames exact (2026-10-21, Opus)

**One module linked: b103** (69 of 233), in the writable-colour form. Gates: `233 files OK`, `main.dol: OK`, `equiv_check` WARN
115, MISSING 0, `behav_check` 0 HIT / 38 SOFT (unchanged; the changed bodies show none), fuzzy against the lane's start 9 rose,
0 dropped (exact effect functions 4779 -> 4781), `data_check --modules --unit b103` clean, `fcheck2.py` clean on every changed
body, `pcchk.py` clean (b049 b053 b069 b103 b104 b155 b160 z168).

* **b103 `_unresolved`** (100 raw words, from lane 6's `b103_w.c`): the noise loop as `fx_noise_fill(w->noise)` (fixed the `cmd`/
  noise registers), the two points' zero stores in z/y pairs (`pts[1].z, pts[0].z, pts[1].y, pts[0].y`, structure exact), `Vec* p`
  declared right after `ot` (fixed the `cmd`/`ot` swap: 94 -> 77), `p = &pts[j]` at the loop top (lane 7's lever) plus a
  counter-role search over the five loops (ribbon on `i` with the ring clear on `j`, the 0x20 loop on `k`, motes and tails on `i`;
  77 -> 13), then `life = life_max = 0x18` chains for the beam and the motes (exact). The permuter hint of chain 8 (ribbon loop on
  `slot`) was not needed.
* **`fx_bolts_step`** (b049 b155 b160 z168; 162 raw / 20 structural with stack masked -> 50 raw / 8 structural, stack exact): the
  target's r30 is `&qc` hoisted out of the outer loop while byte 1 of qc stays `569(r1)`. MWCC hoists the address of an array element
  or member at a non-zero offset (an add node), never a plain local's (a leaf), and CSEs only exact-address uses with it: the quads are
  `FxQuadPos q[2]` (`q[1]` = qc, `q[0]` = qb). The bitfield header stores join the CSE only through an inline helper on a pointer
  (`fx_prim_hdr(GfxPrim*, flags, tag, prog)`, used for all three prims). Also `f32 depth[4]` (16-byte slot), `Vec c[4]` declared
  before `hx` (stack order), the corner stores as chains in the order found by a 5040-permutation search, an `f32 amp` local with
  `if (amp)` (fcmpu operand order), `nout++` after the copy, the path helper's locals `step, n, half, pp, k`. Left: see
  `hard-functions.md`.
* **`fx_tubes_step`** (b053 b069; 517 -> 115 raw, 7 structural, frame 0x2E0 -> 0x3E0 exact): the stack map showed the twelve corner
  copies at element offsets of four 96-byte objects: `Vec pa[8], pb[8], fa[8], fb[8]`; then `depth[4]`, `rot` declared last of the
  16-byte class, `Mtx rm, view, mm`, and the store orders (chains; the second block, a copy of the first with x and z swapped, stores
  each vertex z, y, x).
* **b104 `_unresolved`**: the twist direction deltas in x, y, z order (20 -> 14 words in the writable form; const form 166 -> 160).
* **`fx_rkt_sparks_step`**: the three dead copies at sp+8/12/16 behave like the by-value parameter copies of an inline helper (see
  `hard-functions.md`); not solved.

Not reached or not solved: b120's `fx_rkt_tubes_step` (14 words, bound/0x4330 and rx/`1+v_scroll` swaps; ten bound forms tried),
b053 `_unresolved`, b061/b057's afterimage block (the target keeps `&w->ai` in r9 for every field, including non-zero offsets, so it is a
real pointer, not the partial CSE of the bolt quads). Permuter candidates: `fx_tubes_step` (structure now exact, register rotation
only), `fx_bolts_step` (8 words), b104 `_unresolved` (14 words, writable form `build/e8/b104_best_writable.c`).

Tools (worktree `build/e8/`): `inl.py MOD INC OUT` (module source with one `.inc` inlined, for variant scoring), `extract.py SRC INC
MARKER FN` (write the body back into the `.inc`), `pick.py BASE SPEC OUT names...` (apply named `vr.py` choices), `dis.py`,
`s_*.py` (the `vr.py` specs of this lane), `hfedit*.py`; with lane 7's `vr.py`/`dd.py`/`soff.py`/`rmap.py`/`mv.py`/`roles.py`
(`build/e7`), lane 6's `climb.py` (`build/link6`), lane R's `fsc.py`/`wform.py` (`build/r`) and `linkmod.py` (`build/nl`).


## Link lane 9 (2026-10-23)

Eleven modules linked (69 to 80 of 233): b095, b108, b109, b112, b144 (the disc/beam/tail2/debris modules with a burst), b036,
b038 (the 256-mote grid modules), b012, b033, b042, b139 (the grid and orb ring modules). Exact effect functions 4,807 to 4,926
by report.json; fuzzy 0 dropped; `equiv_check` WARN 115, `behav_check` 0 HIT / 38 SOFT.

Ranking: `build/e9/rankall.py` compiles every unlinked module and counts, per function, the differing words with registers,
branch targets and float load displacements masked ("core" words). With the pool displacements out of the way it showed
that most library bodies at 99.9% were pool-only and that whole modules hung on one or two bodies or on `.rodata` alone.

What it took:
* **`.rodata` of stripped libraries.** Every one of these modules missed literal runs that belong to library bodies the
  module does not call: the spline library (`fx_spline3`, `fx_splines_step`), `fx_tails_step`, `fx_strips_step`,
  `fx_rings_step` (b086), the 256-mote part (`fx_motes256_init_dead`, `fx_motes256_step`, `fx_motes256b_place`,
  `fx_part_draw_r1`, b038), the grid and orb library start states. `build/e9/findseq.py HEX` finds a word run in every
  module's pool; a linked module that has it names the body. The grid modules' own inits have the same bodies as the
  library starts, so the library copy is included under another name (`#define fx_grid_init_p6 fx_grid_init_lib`) and the
  module's own init after `_unresolved` (the work typedefs are include-guarded).
* **Disc/beam family `_unresolved`** (`build/e9/fam9.py`): `Vec pt[2]` for the target points, `rot.y += K`, tail delays as
  `k * 2`, `(rand() >> 4) & 0xFF` seeds, `u8` debris delay, writable colours with `FX_BURST_COLOR_QUAL`; then link lane 6's
  `famrun.py` (index stores, `s32 slot`), a counter-role search and a declaration permutation. b109's outer tail loop counts
  with `cmd`, and its per-row tilt `switch (k)` has an empty `case 2: break;` (the target's switch has one more branch to the
  end than a two-case switch; the loop runs k over 0..2).
* **Shared bodies made exact**: `fx_orbs_draw` (24 modules), `fx_orbs_step` (23), `fx_motes256_init`, `_p1`,
  `fx_dual128_init_p1`-`p15` (store order), `fx_path_init`, `_p1`, `fx_path_update`, `fx_motes128f_place_n1`,
  `fx_pulses4_step_r1`, `fx_surge16_step`; code-neutral extra parameters for `fx_pulses4_step_r1` (scratch) and
  `fx_collect_targets_2_r2` (`cmd`), both included by z151 only.

Not linked yet:
* b074, b077, b086: everything but `fx_tailgen_step` (33 register words; 5,040 declaration orders and the counter types tried).
  Their exact `_unresolved` (writable form, with the library includes) are saved as `build/e9/b074_w.c`, `b077_w.c`,
  `b086_w.c`: copy them over the sources in the commit that links them.
* b176: exact but for the jump table of its frame switch, which the `data_type` pragma moves from `.data` to `.rodata` (the
  z098 question; `build/e9/b176_a.c`).
* z151: only `_unresolved` (3 words, the pool anchor scheduled before the controller copy; hard-functions row).
* z097, z149: `fx_path_place_bc` and `fx_path_draw_bc` left (`.rodata` identical).
* Not touched: `fx_loops_step` (b143 and five more modules), b104, b155, b120, b053/b069, b061/b057.

Tools (worktree `build/e9/`): `rankall.py` (module ranking), `mcheck.py MOD [SRC]` (every function and `.rodata` of one module),
`d9.py MOD FN [SRC] [-r]`, `rod.py`, `rows.py` (`.rodata` diffs), `findseq.py`, `incvar.py` (include sets against `.rodata`;
write the base to `build/`, not `src/`), `inl.py SRC OUT INC...`, `fam9.py`, `grfix.py`, `sr_gen.py`/`sr_*.py` (counter roles),
`sp_*.py` (variant specs for lane 7's `vr.py`), `vrall.py`, `fix_pinit.py`. They need lane 7's `build/e7`, lane 6's
`build/link6`, lane R's `build/r`, `build/link1`, `build/nl`, `build/run9` and `build/cw/sdk_tools`.

## Link lane 10 (2026-10-23)

Three modules linked (80 to 83 of 233): z097 and z149 (path stream; `fx_path_place_bc` and `fx_path_draw_bc` exact) and
z111 (double path; `fx_dpath_step`, `fx_dpath_place_a`, `fx_dpath_draw_a`, `fx_dpath_swarm_place`, `fx_dual256_step` exact,
`.rodata` identical). Also: `fx_dual256_step` exact in b091, b093, b147 too; z261 and z273 `.rodata` identical (the
module's cloud start compiled after `_unresolved`, the 00FF00FF block added to `sup_unresolved.inc`, the cloud library start
and a mote placer included uncalled), `fx_dual256_init_z261` exact in both, and their mote bodies exact (`fx_sup_motes_draw`,
`fx_sup_motes_place`, `fx_heal_motes_draw`, `fx_heal_motes_place`). Exact effect functions by report.json 4,929 to 4,955; fuzzy 0 dropped; `equiv_check` WARN 114 (cap 115); `behav_check` 0 HIT / 38 SOFT.

What it took:
* **Path stream (z097, z149).** `fx_path_place_bc`: the first ring's two products into their own temps before the calls,
  the second ring's clamped progress in its own function-scope variable `pc`, the float names per value searched (`y`/`r`,
  then `r`/`x`) and the counter roles (`i, j` / `i, j, k`). `fx_path_draw_bc`: ring C's angle computed inside the inner `if`
  (MWCC hoists it; in the middle loop it reordered the middle loop's induction pointers) and the counter roles. The module's
  orb start (`fx_dual128_init_p1`, at 0x4B0 in `.init`) is compiled after `_unresolved`; the library copy included uncalled at
  the pool place (`#define fx_dual128_init_p1 fx_dual128_init_lib`) provides the type and keeps the literals.
* **Double path (z111).** `.rodata`: the cloud start `fx_dual256_init` after `_unresolved` (its prototype moved out of
  `fxlib.h` into z111.c after the `.init` pragma: with the `fxlib.h` prototype the function stayed in `.text` and the REL
  differed), the 00FF00FF block, and `fx_dual256_init_p1` included uncalled before `fx_dual256_step` for the 64.0 the target
  carries there (`build/e10/litscan.py` finds bodies whose new literals match a missing run). `_unresolved`: the collect result
  through `ret` (`ret = collect(...); } return ret;`), not `return collect(...)` (one extra branch). The bodies: see
  `docs/effect-notes.md` (hoisted angle, per-role variables, running seed `a3`, statement order of the seed updates, the
  call-first product `f1 = fn(p); f1 = f1 * r;`, `rb = fn(q + 0x4000); rb = (1.0f - rb) * g;`, declaration orders, `Vec d`
  before `Vec off`, the u8 colour locals with the angle first, `fx_motes256_place(ctl, ...)`).
* Tools (worktree `build/e10/`): `srch.py` with the generators `g_alts.py`, `g_declperm.py`, `g_roles.py`, `g_combo.py`,
  `g_initperm.py`, `g_vars104.py`, `g_dome*.py`; `inst.py`; `litscan.py`; `rodsc.py`. They need `build/link1` (fsc.py) and
  `build/e9` (`d9.py`, `mcheck.py`, `rod.py`, `rows.py`, `findseq.py`).

Not linked yet:
* z151: `_unresolved` 3 words (left for the permuter chain). b104: 12 register words (writable form `build/e10/b104_d1.c`).
  z261: dome_place 6, dome_draw 109, update 123 (registers). z273: streaks_draw, wall_draw, update (`.rodata` identical).
  b073/b146 (rib): `.rodata` needs a stripped rib library start with 1.5 where `fx_rib_init` has its first 1.4 (none of the
  existing bodies has it: a stand-in) and a dual128 library start (12.0); `fx_rib_step` frame 64 bytes too big, `fx_rib_draw`,
  `fx_rib_place`. b045: `.rodata` needs a stripped start with 20, 16, 2, 48, 32, 10, 12 and 24, 0.2 after the place body.
* The step variables of a loop whose step clause advances them (`i++, d2 += K`) are initialised in the `for` header too
  (`for (i = 0, d2 = 0x5358; ...)`): it fixed the schedule of `li i,0` against the colour conversion in both mote placers.
* Tried briefly without gain: `fx_tubes_step` (preheader: `n4` placement, `<=`/`segs` forms, float initialisers). Read but
  not retried: `fx_loops_step`, `fx_bolts_step`, the b061 afterimage block.

## Link lane 12 (2026-10-23): b057 and b061 linked

Two modules linked (83 to 85 of 233), both in the writable-colour form: **b061** and **b057**. Gates: `233 files OK`,
`main.dol: OK`, `equiv_check` WARN 113, MISSING 0, `behav_check` 0 HIT / 38 SOFT, fuzzy against the lane's start 4 rose (all
to 100%), 0 dropped.

* **The afterimage block of b057/b061** (the hard-functions row since lane R): the target reads `w->frame` first and keeps
  `&w->ai` in a register for every field. It is an inlined pool step in the library's own shape,
  `fx_afterimages_step(FxAfterimage* ai, s32 n, s32 frame)` with `for (i = 0; i < n; i++) { if (i != 0) ai++; ... }`,
  called `fx_afterimages_step(&w->ai, 1, w->frame)` (`src/effect/lib/common/afterimage_step.inc`). The count loop is what
  keeps the base: `(ai, frame)` helpers without it fold the base like every earlier try. Then the test written
  `ai->start && !(frame & ai->mask) && frame >= ai->start && frame <= ai->end` (all parameter orders and both loop bodies
  match). b061 had nothing else left.
* **b057 `_unresolved`** (176 raw words with the family transforms before): `famrun.py` (lane 6) on the writable form with the
  helper found `arg_first, rbidx, s32slot, stripcol, notv_rv, vswap, chainmotes, ptridx_FxMote_motes_mt` (304 -> 28 words);
  the rest came from a product over `fx_noise_fill` (new shared `common/noise_fill.inc`, same body as b103's local copy), the
  mote delay type (`u8`; `s8` adds an `extsb`) and the chained mote colour `color.r = color.g = color.b = 0x90`.
* **b069 `_unresolved` exact in the writable form** (not committed: b069 still needs `fx_tubes_step`): `famrun.py` gives
  `arg_first, ring_slot` (346 -> 25), then the tube lives chained `life = life_max = 0x16`. Saved as `build/e12/b069_g.c` of
  this worktree: copy it over the source in the commit that links b069 (with `linkmod.py b069 --pragma --config --matching`).

Not solved (rows in `docs/hard-functions.md`):
* `fx_loops_step` (9 modules): a whole-body inline helper (inlined, 286 words), the tick and clamp as helpers, `n` reused as the
  loop bound (`n = n * 4 + 1`), `segs` declaration places: all keep the pool base in r31.
* `fx_tubes_step`: 1,080 declaration orders give the same score (declaration places do not matter here); the two cross-section
  halves as one inline helper (four parameter orders) is worse (127); `n4` placement, `<=`, `n * 4 + 1` forms worse.
  Register map: target pool r31, bound r30, `&v[4]` r29, `&v[0]` r28, `n4` r27, `i` r26, `j` r25, parameters r24-r22, `n` and
  the 0x4330 word r21; ours puts the two stack addresses first and the pool anchor last (r21).
* `fx_rkt_tubes_step`: `n` reused as the bound gives the target's sharing of `n` and the bound but colours `n` last (r28,
  56 words); named `segs`/inline/`<=` forms with all declaration orders worse.
* `fx_rkt_sparks_step`: the target frame (0x130) is three 4-byte dead copies (head, tail, tail at sp+8/12/16) below the two
  templates (20/24), `f32 depth[4]` (28) and `Vec p[4]` (44, below `view` at 92). `p[4]`/`depth[4]` give the frame minus the
  12 bytes of copies; no helper shape tried keeps by-value copies alive (a three-colour helper in all parameter orders, nested
  `fx_rkt_mix`, three `fx_set_color(GXColor*, GXColor)` calls in five orders): MWCC drops them every time.
* z151: the order of the template locals and `ctl` does not move the pool anchor (3 words).

Tools (worktree `build/e12/`): `v.py` (inline a variant body for one `.inc`, or a whole module source, compile in parallel and
score), `gsub.py SPEC.py [-d NAME] [-w NAME OUT]` (substitution variants from a spec), specs `s_*.py`, `gl1.py` (whole-body helper
of `fx_loops_step`), `gtub.py` (helper halves of `fx_tubes_step`), `mc.sh MOD FILE...` (lane 9's `mcheck.py` on candidates),
`fz.py` (fuzzy against the lane's start report), `append.py`. They need `build/link1` (fsc.py), `build/e9` (`d9.py`,
`mcheck.py` with the sdk_tools path pointing at the main checkout), and for `famrun.py` lane 6's `build/link6` plus `build/r`.
## Link lane 11 (2026-10-23)

Four modules linked (83 to 87 of 233): b045 (spark grid), b015 (its sibling), b073 and b146 (ribbon rings). Gates:
`233 files OK`, `main.dol: OK`, `equiv_check` WARN 113 (cap 115), MISSING 0, `behav_check` 0 HIT / 38 SOFT, report.json fuzzy
against the lane's start 34 rose (29 to 100%), 0 dropped.

What it took:
* **`.rodata`.** All four needed the module's own starts compiled after `_unresolved` (prototypes after the `.init` pragma)
  plus the literals of stripped library starts: b045 two stand-ins (`gr45/fx_gr45_init_dead.inc` 20, 16, 2, 48, 32, 10, 12,
  4, 0.4; `gr45/fx_gr45_motes_dead.inc` 24, 0.2); b015 the grid start included uncalled as `fx_gi24_init_lib` (same body as
  its own, the b012 precedent) and the existing `fx_motes256_init_dead.inc` before `fx_motes256_step`; b073/b146 the stand-in
  `rib/fx_rib_init_dead.inc` (the ribbon start's literals with 1.5 where the modules' starts store 1.4; no existing start has
  it) and the dual128 library start included uncalled as `fx_dual128_init_lib` (12.0).
* **Start blocks are the joint helpers**: b045's `_unresolved` start was `fx_set_target_joints3(0xE, 0x11, 0x14, 1)` (33
  -> 0); b015's four-point start is the new `fx_set_target_joints4` in `fxlib.h` (only addition to a shared header).
* **Bodies**: `fx_gr45_update`/`fx_gi24_update` (counter roles: the spark loop on `n`, the rest on `i`/`j`, then
  declaration order), `fx_gr45_init`/`fx_gi24_init` (two `u32` counters), `fx_gr45_place` (`wob_k = 0.4f * size_k;` at the loop
  top, `Vec e` before `Vec off`), `fx_gr45_sprites_draw` (u8 colour locals after the angle), the grid draws (declaration
  order; the angle computed with the colours in the inner test), `fx_gi24_place` (Vec stack order), `fx_motes256_init_p2`
  (same body as `_p3`, exact in b015; z039 2 words), `fx_rib_place` (p26 stepped in the `for` header, statement order of the
  other steps, declaration order), `fx_rib_step` (scratch sized like the original frame, one 32-ring loop that MWCC unrolls,
  constant-first tests, `w->progd[i] += w->step_d * w->tick + w->rate_d;`), `fx_rib_draw` (declaration order; the flat
  quad's header stores flags, tag, count_m1), b015 `_unresolved` (`Vec v[3]`, `/ 2.0f`).
* **Behaviour fixes** (code that matched in shape but read the wrong value): `fx_rib_draw` built the outer ring with the
  inner radius (it reads `s->rad[m][k]`, the scratch member is now `f32 rad[32][2]`, was a `{u, v}` pair read as `.u`
  twice); `fx_gi24_update` and `fx_gi24_place` set a restarted spark's end height to the target's (`end.y = tmp_span.y`, was
  `d.y * t`; `equiv_check` and `behav_check` did not flag either).
* Closer, not exact: z261/z273 `fx_sup_update`/`fx_heal_update` 123/103 -> 2 words (controller as `void* arg` copied into
  a typed local), `fx_sup_dome_place` and `fx_heal_streaks_draw` exact, `fx_sup_dome_draw` 109/49 -> 61/13, `fx_heal_wall_draw`
  87/43 -> 65/9 (`docs/hard-functions.md`). b104: no change (float declaration order does not move its 12 words).

Tools (worktree `build/e11/`): `climb.py MOD FN BASE.c OUT.c` (hill climb over declaration order, move and swap
neighbourhoods), `rmapf.py` (register mapping ours to target), `dis2.py MOD FN SRC|- [regex]` (aligned listing), `lits.py`
(float literals per `.inc` in source order), `putun.py` (install an `_unresolved` body keeping its comment), `fuzz.py`
(report.json comparison), `ribre.py`, `b015re.py` (module reorders), generators `g_dp*.py`, `g_ddh.py`, `g_rp*.py`,
`g_hs3.py`, `g_hdr.py`, `g_un.py`, specs `s_*.py`; with lane 10's `srch.py`/`g_*.py`/`inst.py` (`build/e10`), lane 9's
`d9.py`/`mcheck.py`/`rows.py`/`inl.py` (`build/e9`), `build/link1` (fsc.py), `build/nl` (linkmod.py).

Not linked yet: z261, z273 (two functions each), z039 (b015's z-twin: `.rodata` 0x20 short, grid2 bodies), b104.

## Link lane 13 (2026-10-23)

Five modules linked (89 to 94 of 233): **z151**, **z039**, **b074**, **b077**, **b086**. Gates: `233 files OK`,
`main.dol: OK`, `equiv_check` WARN 113 (cap 115), MISSING 0, `behav_check` 0 HIT / 38 SOFT, report.json fuzzy against the
lane's start 31 rose (all to 100%), 0 dropped.

* **Controller passed on as `arg`** (z151 `_unresolved`, `fx_sup_update`, `fx_heal_update`; each 2-3 words of one schedule
  slot since lanes 9-11): the calls that take the controller get the `void* arg` parameter itself and only the field
  accesses use the typed `ctl` copy. The parameter stays live past the first call, so its homing copy is emitted at the
  entry (before the scratch argument's `addi` / the pool anchor's `lis`), while `ctl`, coalesced with it, keeps the local's
  colour. A typed parameter gives the schedule but colours the controller with the parameters; the copy alone gives the
  colours but schedules the copy late. In z151 all three calls take `arg` (`fx_surge16_init`, `fx_collect_targets_2_r2`,
  `fx_surge16_step`), in the auras all eight place/draw calls (any subset containing the motes place was exact). z151 also
  needed its own start's prototype after the `.init` pragma (it was declared before it and stayed in `.text`).
* **z039 (the mote grid, b015's z-twin)**: its work area has the model positions in front (`Vec mpos[6]`, `cur`), so every
  field after them sits 0x4C later than in `FxGi24Work`, and the step draws the grid once per target model; otherwise the
  bodies are b015's. Written statement for statement like b015's exact bodies: `fx_grid2_init` (`u32 cell; s32 i; u32 mote;`,
  `|=`, `0x4000`/`u << 14`), `fx_grid2_motes_place` (the wobble inline in the size sum), `fx_grid2_step` (the restart
  written out like `fx_gi24_update`, constant-first stage test, then a counter-role search: the model loop on `n`, rows and
  grid on `i`/`j` counting with `done`; the now unused `fx_grid2_restart` helper left `fxmote_grid192.h`), `fx_grid2_draw`
  (`fx_grid24_draw_r1`'s locals, header order and u8 colour locals, the model offset `PSVECAdd` first in each test block).
  `.rodata`: the grid's library start included uncalled as `fx_grid2_init_lib`, `fx_motes256_init_dead.inc` before
  `fx_motes256_step`, both own starts after `_unresolved` (prototypes after the `.init` pragma; the `fx_grid2_init`
  prototype left `fxlib.h`), the 00FF00FF template locals in `_unresolved`.
* **`fx_tailgen_step`** (b074, b077, b086; 33 register words since lane L): the tail search as an indexed inline helper
  (`fx_find_free_tail2_ix`, in the `.inc`; fixed the helper's pointer/count r4/r5 swap: 33 -> 28), the spawn through a
  `FxTail2* t = &tails[slot];` pointer (28 -> 13), then the declaration order `i, hist, tails, t, j, k` (0; 6 of 720 orders).
  The three modules linked with lane 9's writable `_unresolved` forms (`build/e9/b0xx_w.c` of that lane).

Not solved (rows in `docs/hard-functions.md`): `fx_tubes_step` (the c10 permuter outputs are all non-semantic; trig
temporaries, `segs` forms and integer declaration orders leave the registers unchanged: this function's colouring ignores
declaration order), `fx_sup_dome_draw` / `fx_heal_wall_draw` (the hoisted `extsh` copies of `cell_u`/`cell_v`: no local type,
load order, initialiser or inline-helper shape makes MWCC convert an `lha`'d value again; dome 61/13 -> 59/10 with `dv`
loaded before `du`, not committed), b104 (the twist spawn as an inline helper is too big for `-inline noauto`: it stays a
call).

Tools (worktree `build/e13/`): `pa.py MOD [FN]` (pool-anchor register and saved-GPR range per original function),
`xmod.py MODA FNA MODB FNB [-v]` (two original functions side by side, relocations masked: shows when a twin differs only
in offsets), `tc.py FILE.c FN... [--mod MOD]` (compile a toy file with a module's flags and print it), `wv.py BASE GEN LABEL
OUT` (write one variant of a `srch.py` generator), generators `g_su1-3.py` (aura updates), `g_z151.py`, `g_g2s.py` (grid2
step roles), `g_tg1-3.py` (tailgen helper, pointer, declaration order), `g_dd1-3.py` (dome draw), `g_b104.py`, specs
`s_t1-3.py` (tubes). They need lane 10's `srch.py` (`build/e10`), lane 12's `v.py`/`gsub.py` (`build/e12`), lane 9's
`d9.py`/`mcheck.py`/`rows.py`/`inl.py` (`build/e9`, with the sdk_tools path pointing at the main checkout) and
`build/link1` (`fsc.py`), `build/nl` (`linkmod.py`).

## Link lane 14 (2026-10-23)

No module linked (still 94 of 233); 51 more exact effect functions by report.json (2,386 to 2,437 of 3,997), fuzzy against
the lane's start 71 rose (51 to 100%), 0 dropped; `equiv_check` WARN 113, MISSING 0; `behav_check` 0 HIT / 38 SOFT; the
x64 views check (`effect_views.py` on a fresh `yugioh_fk` build) 2,297 views, the 5 known disagreeing views (b097, b138, b161,
z168, z175), 0 bigger than their stack object.

* **Stale retargets and near siblings.** Many `_rN`/`_nN`/`_tN` bodies were retargeted or hand-copied from a library body
  before that body was made exact; they kept its old shape and stayed at 80-90%. Rebuilding them from the exact base made
  them exact at once: `fx_swarm40_draw_r2/_r3/_r4`, `fx_swarm128f_draw_r2/_r3/_t1` (only the loop bound differs; z030,
  z075, z150, z064, z068, z154), `fx_fnband_draw_r1`, `fx_fnhelix_draw_r1`, `fx_orbit64_draw_r2`-`_r5`,
  `fx_funnel_lattice_r2`-`_r4`, `fx_orbs_step_r1`, and the near siblings `fx_fnline_draw_n1/_n2/_n3/_n5`,
  `fx_fnband_draw_n1/_n2/_n4`, `fx_fnhelix_draw_n3/_n4`, `fx_fnfl_rings_draw_n1` (the funnel modules z064, z068, z154,
  z164, z182, z088, b130, b149, b157, and b035, b096, b151, z257, z269, z270, z299 for the orbit draws). Tools (worktree
  `build/e14/`): `regen.py BASE TARGET` (base body, target types and loop bounds, constant multiset check), `sweep.py`
  (every pure retarget at once, kept where every includer improves), `merge3.py` / `msweep.py` (token-level three-way merge:
  ancestor = the base when the target was added, ours = the base now, theirs = the target; renames of the target's own
  types applied first; on conflicts the base wins and constant changes are only kept with 0 core words), `ancdiff.py
  TARGET BASE` (a near sibling's own changes against the base it was copied from), `nsib.py BASE TARGET OUT [regex]`
  (base body with the target's lines matching a pattern). The near siblings' own changes: `fx_fnline_draw_n3` sorts by
  `10 + depth`; `_n1/_n2/_n5` by the first point's depth with no larger-of-two test (the old C had the base's max: a
  behaviour fix); `fx_fnband_draw_n*` without the `10 +`; `fx_fnhelix_draw_n3/_n4` draw the second helix only while
  `ke4 + 1 >= ke8` (`live + 1 >= total`), `cnt` declared last and set to 2 after `ot`; `fx_fnfl_rings_draw_n1`'s second
  ring bias is `(s32)w->k[j][1] * 2` (the old C had no `* 2`: a behaviour fix neither check saw), `bias` declared last.
  Merges that do not compile or move constants (the `fx_collect_targets*` copies, `fx_model8_mtx_r*`, `fx_halo33_draw_r*`,
  `fx_pairs128_draw_r*`, `fx_wave_*`) were left alone; `fx_wave_init_b_p*` merges moved colour constants (rejected).
* **The z30 family (z030, z075, z150)**: `fx_rings3_draw` exact (the running angle base `acc = 0x41680; acc += 0x9580`
  is `j * 0x9580` of the counter `j` that starts at 7: 7 * 0x9580 = 0x41680, so the strength-reduced value is updated
  after `j++`; the third ring reads `s->out[2].alpha[i]` again in its three divisions; `u8` colour locals declared `cg, cb,
  al, cr`; `ot` declared last), `fx_rings3_place` exact (the spark angle `i * 0x3268` instead of a running `a`, `for (i = 0,
  j = 7; i < 16; i++, j++)`, `i` declared first, the products `ph * K` in the order ang/a1 of the first two rings, and the
  four float temps rotated per ring: ring 2 and 3 load `amp, base, amp2, base2` into the first ring's `fb, fc, fa, fd`
  (names now neutral)). Left: `fx_band3_draw` (hard-functions row) and z075's `.text` order.
* **`fx_lattice5_place`** exact in z064, z068, z154, z164, z182: `turn_phase` set by if/else (`else turn_phase = 0`), `k` declared first.
* **b176 test (not committed)**: `#pragma section` is ignored inside a function and the jump table follows the pragma in
  force when the function ends; file-scope statics between an on/off pair move the pool (hard-functions row).
* **Not solved**: b104 (block-scope `wa/wb`, `dx..len`, `r0..r2` in all 8 combinations: no change), `fx_bolts_step` (named
  copies of `step.x/.y` in the path helper: worse; the hoisted 0x4330/100.0 constants keep the higher registers),
  `fx_orbs64_init_p1/_p2` (scheduling), `fx_trail_place_p1` (entry guards), z088 `_unresolved` (the `zero` template is a
  named static in ours, an anonymous pool entry in the target; `ctl->p2 = pos` copies through the stack), aura draws not
  attempted.

Nearest now: z030/z075/z150 (`fx_band3_draw` only), z064/z068 (`fx_orbs64_init`, `fx_trail_place_p1`, then `.rodata`),
z088 (`_unresolved`, pool-only bodies), b149/b157/b130 (`_unresolved`, `fx_flare_draw`, `fx_fnfl_init`, `fx_fnfl_update`).

## Sweep lane S1 (2026-10-24)

Linked **z064 and z068** (97 of 233). Fuzzy against the lane's start: 145 rose (86 to 100%), 0 dropped; `equiv_check` WARN
113, MISSING 0; `behav_check` 0 HIT / 38 SOFT.

* **Stale copies with an exact base** (E14's leftovers): only six were left, all exact now. `fx_orbs64_place_a_r1`
  (`fx_fabs` as in the base), `fx_surge_init_p2` (the base's inline `(s32)(i * -0x4000) / 12` with `u` for the inner
  loop, no `base` local), `fx_swarm128f_draw_r4` and `fx_swarm128g_draw` (the base body with the copy's own blend mode 0,
  loop bound and `w->view`; g's dead-prim setup sat in the wrong place), `fx_orbit64_draw_n1` (base body, 40 orbs, no
  `prim_set_flag_bits`). The other families named by E14 (`fx_collect_targets*`, `fx_model8_mtx_r*`) were already exact;
  `fx_halo33_draw_r*`, `fx_pairs128_draw_r*` and the `fx_wave_*` copies have a non-exact base, so there is nothing to
  re-derive until the base matches.
* **z064/z068**: `fx_orbs64_init_p1/_p2`: the 32 zero words at +0x6E4 are one array cleared by `for (i = 0; i < 32; i++)`
  (u32 `i`; MWCC unrolls it and schedules the following loads into it); `fx_trail_place_p1`: `int i` and
  `w->k768 * (f32)i / 32.0f` (the target keeps a `cmpwi`/`bgt` entry guard, which only an `int` counter gives);
  `fx_rings2_place` (also z154, z164, z182): `phase` declared after `k`. Linking: `fx_dual128_init` sits mid-pool but in
  `.init`, so the module includes an uncalled library copy at the pool place (`#define fx_dual128_init
  fx_dual128_init_lib`, as z097) and the called one after `_unresolved`, declared after the `.init` pragma; its prototype
  moved from `fxorb_rings.h` into `z30_unresolved.inc` (a static function stays in the section of its first declaration;
  z030/z075/z150 need the same split when they link).
* **Library bodies made exact** (all includers): the eight `fx_flare_init*`, `fx_fade_init`/`_p1`, `fx_ten_init`/`_p1`
  (`return fx_tex_status(w->tex);`: the target returns the zero register of the stores, `mr r3,rX`), `fx_band2b_place`
  with `_r1`/`_r4` (`f` before `amp`), `fx_chain_place` with `_r4` and `fx_kuri_chain_place` (`size *= 1.1f`),
  `fx_volley_disc_draw` with `_r1`/`_r2`, `fx_streaks_place`, `fx_kuri_motes_place`, `fx_rite_b_place`,
  `fx_z298_swirl_draw`, `fx_b7_disc_place` (declaration climbs), `fx_trails_step` (18 modules:
  `w->prog[i] += w->tick * w->speed + w->base;`), `fx_volley_trail_place` with `_r1`-`_r3` and `fx_duet_rings_place`
  (lock-step update order `c, a, b`), `fx_duet_motes_place` (`h = r * sin(a)` in its own variable), `fx_halo33_place`
  with `_r1`-`_r4` and `fx_halo33b_place` (`off` by if/else with `else off = 0`, `k` declared first). Closer:
  `fx_line_quads` (29 -> 22 register words: `w1`/`outer_w1` swapped), `fx_scrmesh_step`/`fx_scr80_step`/`fx_scr23_step` (the
  `+=` form), `fx_scr80_swarm_place` (13 -> 4), `fx_b7_part_init*` (tex status), `fx_ch125_sparks_place`,
  `fx_motes128e_place`/`_r1`, `fx_motes128f_place`, `fx_orbit16_place` (update order).
* **Not solved**: z154 `_unresolved` (4 words: the pool anchor `lis` is scheduled before the `cmd` copy in the target;
  FNP_MEAN's `pt[2]` position, `* 0.5f`, `PSVECScale` tried), `fx_band2b_place_r2/_r3` (the 0x4330 double load is
  scheduled after a pool float), the `fx_path2_init` family (the `i * -0x4000` IV gets the lowest register; counter types
  and a running sum tried), the `fx_pairs160_place` family (parameters coloured below the loop pointers; initialiser
  statements and declaration climbs 41 -> 39, not applied), `fx_cyls16_draw` (one `fadds` operand order),
  `fx_ra_sparks_init` (`or` operand order of the branchless status).
* **Tools** (worktree `build/s1/`): `rank2.py` (rankall with a third count: float displacements masked, registers not),
  `join.py` (non-exact function -> its base and whether the base is exact), `vs.py MOD FN INC VAR...` (score variants of
  one include), `hc.py MOD FN INC FILE` (declaration hill climb), `batch_hc.py`, `lockstep.py` (all orders of 2-4
  consecutive `x += K;` lines), `texst.py` (status tail to `fx_tex_status`), `xform.py` (a regex rewrite tried on every
  non-exact body, kept where no includer gets worse), `perm.py`, `rw.py`, `bd.py`, `cands.py`. `lockstep.py` and
  `xform.py` keep on mid/raw words, not fuzzy: one kept order (`fx_b178_orbit_place`) dropped fuzzy and was reverted, so
  run `fz.py` after them. The batch climb stopped at 61 of 135 bodies (`build/s1/hclist.txt`): the rest is worth a run.

## Link lane 15 (2026-10-24)

Five modules linked: **z154**, **b053**, **b094**, **b097**, **b166** (the burst/ribbon and path-funnel modules one function away).
Gates: `233 files OK`, `main.dol: OK`, `equiv_check` WARN 112, MISSING 0, `behav_check` 0 HIT / 38 SOFT, report.json fuzzy against
the lane's start: rose only, none dropped. What closed each `_unresolved` is in `docs/hard-functions.md` (row "z154, b053, b094,
b097, b166"). New levers:

* **A dead counter beside pointer IVs is an unrolled loop.** The target's b166 fade loop keeps `addi rN,rN,1` on a register nothing
  reads, next to two pointer IVs with strides of two elements and a `bdnz`: it is one loop over all ten elements that MWCC unrolled by
  two, not a loop over five with `[i * 2]` and `[i * 2 + 1]`.
* **A register the target compares that holds the wrong value can be the original's bug.** b166's debris spawn compares the outer loop
  index (`cmpwi r18,0`) where the slot belongs: `if (i >= 0)`, kept under `#ifndef TARGET_PC` (the PC build tests the slot).
* **An unused parameter keeps an argument register live.** z154's pool anchor `lis` took r5 in the target because the collector call
  passes `cmd` in r4 (`fx_collect_targets_n2_r1(arg, cmd)`, unused, like z030's collector); without the second argument r4 is free.
* **A case test that reuses the switch value's r0** comes from a local the switch is on (`tick = w->frame; switch (tick)`).
* `famrun.py` of link lane 6 still finds most of the structure of a burst/ribbon `_unresolved` (arg copy position, ring counter,
  shake helper, chained lives); the rest were counter-role products (`build/e15/vs.py` with a variant file) and stack orders.
* b014 is close (row in hard-functions): its missing `.rodata` block is `fx_rings_step`'s literals (an uncalled ring body).
* Tools (`build/cw/worker_tools/link_15/`): `vs.py MOD FN BASE.c VARFILE.py` (variants as text replacements, scored in parallel, `-d`
  diff, `-w` write), `vt.py` (the same for edits in shared `.inc` files), `srch.py` (single renumbering / edge / ghost search on a
  dump, in-process), `toy.py` (compile a toy file with a module's flags), `left.py`, `fz.py`, `heads.py` (first instructions of every
  original `_unresolved`, to find a sibling with the same entry), `mwdump.py` (lane object `/tmp/mwdump_e15.o`).
## Lane E16 (2026-10-24): second-ring links; z162 linked, `fx_rkt_tubes_step` exact, `fx_bolts_step` at 8 register words

Effect modules linked 101 -> 102 (z162). Exact: z162 `_unresolved` (writable form) and its four library bodies (they were
pool-only), `fx_rkt_tubes_step` (b120, z175).

* **z162 `.rodata`**: the block `0, 0, 1, 0, 1, 1, 0, 1, 240.0` after the common prefix is `fx_flash_step`'s uv statics and
  half height: the module carried the library body (uncalled, stripped by the linker). Included before `fx_shards_step`
  (its static uv templates land where the body is compiled, so the include position, not the call, places them); `.rodata`
  identical, no stand-in needed.
* **z162 `_unresolved`**: writable colours (the const form scheduled every colour load above the field stores before it,
  which the retail spawn blocks keep behind them); `v` first in the glow block; the noise fill counted by `slot` (frees `i`
  for the shard loop, which fixed the `ot`/`cmd` colours r29/r28); the shard start as an inline helper
  `fx_shard_start(&w->shards[slot], 0x12, (rand() >> 4) & 0xF)` with `s->life = s->life_max = life;` (the retail block calls
  rand() before it stores life_max and life); `fx_find_free_shard` steps `p` before `i` (`fxlib.h`, only z162 uses it).
* **`fx_rkt_tubes_step`**: see `hard-functions.md` (clamp ternary on the field, bound written out, angle after the copies,
  `vt = 1.0f + vs` declared after `rx, rz`).
* **`fx_bolts_step`** 50 -> 8 words (helper reads the start point through `Vec* from = &hx->a`, lerp via `Vec span`, `tag` before `count_m1`);
  the last 8 are the draw loop's `k` against the frontend's induction pointer (row in `hard-functions.md`). b155 links as
  soon as they go (its `_unresolved` is exact in the writable form).
* Not reached: b161 (`_unresolved` 637 raw words, size 0x3 words off; `fx_rkt_rings_step` 105 raw), b049/b160/z168/b159
  (each needs `fx_bolts_step` or several more bodies), `fx_rkt_sparks_step` (three tries, row updated).
* Leads: `fx_blur_step`/`fx_screenglow_step`/`fx_beams2_step`/`fx_shards_step` read below 100 only through pool offsets in
  every unlinked module (b161, z168 too): they are exact. b049's `fx_spinquads_step` and `fx_halos_step` likewise.
## Lane E17 (2026-10-25): b014 linked; bolts and rocket sparks analysed; z180 assessed

Effect modules linked 107 -> 108 (b014, writable-colour form with the uncalled `fx_rings_step` body for its pool).

* **b014 `_unresolved`** (934 of 935 words before): the joint ids and ribbon indices are products of the loop counter,
  `a0 = k * 3; a1 = k * 3 + 1; a2 = k * 3 + 2; idx = k * 2;` at the top of the ribbon loop. Their induction values are
  then backend temps (the target's `li r29,0; mr r24,r29; mr r20,r29` is constant CSE between temps, which named
  counters never are), and `w + idx * 72` stays an offset IV read through `add r7, w, off` instead of a pointer IV.
  The noise fill counts with `j` (with `cmd` the parameters swap registers, with `i` the ring loops' `i = 0` becomes a
  split temp that CSEs with the delay zero), both ribbons set `life = life_max = 0x28` chained, and the beam seed is
  `(rand() >> 4) & 0xFF` (`rlwinm`; the `(u8)` cast gave `srawi`).
* **`fx_bolts_step`** (8 register words): fresh dump and `fsim.py`: the only single changes that give the target are
  `k`'s draw-loop web numbered among the frontend loop temps (between `@1494` and `@1474`), the induction pointer
  numbered among the named locals, or the pointer interfering with the path helper's `n`. A named walking pointer
  gets the colours but not the target's IV shape (5 structural words). Types, block scopes, fade-test forms: no gain
  (row in `hard-functions.md`).
* **`fx_rkt_sparks_step`**: the three dead stack copies are never-read 4-byte objects beside the two byte-read mix
  sources. Every inline-helper form tried (about 150: three-colour helpers with every mix pair and vertex source,
  caller mix before/after, member-expression arguments) has the struct parameters substituted by the argument
  variables, so no copy survives (frame 0x120, target 0x130). Row in `hard-functions.md`.
* **z180**: not misplaced. `fx_streaks_step_n1` has the target's shape (same calls and branch order, 357 against 355
  words) but is coverage-quality C (frame 0x270 against 0x280, the per-iteration uv template copies at the loop top
  where the target loads them after `prim_set_tex`, the age difference `lmax - life` computed early in the target):
  about 240 masked words. `_unresolved` is 755 against 757 words with about 354 masked differing words (119 diff
  blocks; probably needs the writable-colour form and statement-order work). Both are polishing jobs of a few hours,
  not rewrites; skipped.
* Tools (`build/cw/worker_tools/link_17/`): `vlib17.py` (region renames `ren()`, `R`/`RA`/`chain`), `ap.py VARFILE NAME
  SRC [OUT]` (apply one variant), `mwdl.py` (mwdump with `/tmp/mwdump_e17.o`, writes `build/e17/run_dump.sh`), and the
  variant files `vb014*.py` (b014, run with `link_16/v.py b014 _unresolved effect/b014.c VARFILE`), `vb*.py` (bolts),
  `vs*.py` (sparks); `b014_exact.c` is the linked source.

## Lane D2 (2026-10-25): batch-diagnosis fixes

Started from `build/diag/` (lane T4 batch). Every "one change" register-only diagnosis that was tried was right; the
C shape that realised it (all checked with `link_16/v.py` and the gates):

* Exact: b152 `fx_rite_h_draw_b152` (`h` declared first), `fx_rite_b_place_b152` (`off += fr * 0x1537;` before the loop); z164/z182
  `_unresolved` (`ra/ra_unresolved.inc`: the second loop counts with its own `j`); z171 `fn_37_3094` (`ph = tmpph +
  j * 0x2453;` per row instead of a stepped `ph`); b031 `fx_motes128f_place` (`ra` reused for the end radius);
  b179 `fx_b179_step` and b023 `fx_scr23_sparks_draw` (prim tag before `count_m1`); b017 `fx_b017_dome_place`, `fx_b017_band_place`;
  `fx_band2_place` (b008 b133 b134 b135 b156) and `fx_band2c_place` (b048 b082 b099 b100) (declaration order); b105
  `fx_b105_streams_draw`, b119 `fx_tr48_trail_draw_b119`, b084 `fx_tr48_trail_draw` (colour locals at function scope, `ot` last);
  `fx_fnfl_rings_draw` (b130 b149 b157; `bias` declared last); b022 `fx_b022_disc_place` (`off` declared last), `fx_b022_u_place`
  (the row height in its own local `ring_y` above the inner loop); z069 `fx_vz069_rings_place` (own variable `angle` for the
  ring angle); `fx_sphere13_place` (z257 z299), `fx_osb17_sphere_place` (z269); `fx_b7_band_place` (b007 b010 b011;
  `e` first and `t = 0x4000 - t;` before the two alpha stores).
* Pool offsets only now: b022 `fx_b022_lattice_place`, ra `fx_orbit64_draw_ra` (z164 z182), b017 `fx_b017_rings_a_place`, b027
  `fx_s80b_place`.
* Closer: a tag-before-count sweep (`lane_d2/sweep_tag.py`, applied only where no includer got worse) moved
  `fx_b19_rings_draw`, `fx_cbolts_step`, `fx_vbolts_step`, `fx_rite_v_draw`, `fx_spire_rings_draw`,
  `fx_spire_sprites_draw`, `fx_spire_tip_draw`, `fx_strips_step_b159`, `fx_strips_step_z008`; z069/z121 band place
  37/40 -> 21/24 words (`j` declared after the ring counters; left: `q` should be a temp).
* Not reached (rows in `docs/hard-functions.md`): the scr80 swarm family, z175 `fx_rkt_flakes_step`, the Slifer
  `_unresolved`, b164 `_unresolved`, the `fx_halo33_draw` family; z088 `_unresolved` is exact in the writable form.
* No module became fully exact. Fuzzy: 61 rose (34 to 100%), 0 dropped.
* Tools (`build/cw/worker_tools/lane_d2/`, run from the repo root next to copies of `link_16` (as `build/d2`),
  `link_6/dep_r` (`build/r`), `link_7`, `near_links` (`build/nl`), `lane_a1`): `sm.py MOD FN` (short summary of a
  diagnosis), `dperm.py MODS FN SRC "FIRSTDECL"` (declaration permutations per register class), `sweep_tag.py
  [--apply]`, `modcmp.py MOD [SRC]` (every function of a module against the original), the variant files `v*.py`.

## Lane D3: structural diagnosis jobs (2026-10-25)

Worked from `build/diag/` (batch diagnoses) on the "one change" / "two-three changes" effect jobs of the structural class
plus the register-only ones lane D2 left. 36 instances now exact or pool-only (no module linked: every touched
module still has several far functions; the rite family is the nearest group, see `docs/hard-functions.md`).

* Exact or pool-only (lever): duet start `fx_duet_init`/`_p1`/`_p2` (b124 b115 b126: hit loop counted by `int u`);
  `fx_b7_a_init` (b007 b011) and `_p1` (b010: outer loop reuses `i`, `e` dropped); `fx_scr80_init` (b028, exact) and
  `_p1` (b027: the ring-set loop reuses `i`, `g` dropped); `fx_vz069_band_place`, `fx_vz121_band_place` (z069 z121: a
  second-loop variable `nq` and `y` declared before `d`); `fx_b105_init` (`i * -0x280` induction product, `i`/`j`
  counters); `fx_vk_init` (z094, exact: `if (w->count)`); `fx_path3_place_a` (z047 z071, exact: `radius` reused for the outer
  radius, seeds incremented `wob_angle, tilt, turn`), `fx_path2_place_a` (z048 z037, exact: sums written at each use, `wob` before
  `rb`, same seed order); `fx_rite_v_draw` (b087 b046 b089 b121 b175, exact: if/else chain on `band`, `FxPrim1 dead`
  declared after `pts`, `ot` last) and `fx_rite_h_place` (same five, pool-only: off by if/else, declarations
  `i, k, off, p, a`, `r1` before `r0`); `fx_s80b_step` (b027, exact: the second count reuses `n`); z020 `fn_10_1D5C`
  (exact: if/else chain on the model id, `i` before `set`); b179 `fx_b179_init` (exact: loop counters `i, k, i, m, i`);
  b152 `fx_rite_init_b152` (pool-only: `int j` for the 16-loop); `fx_vz069_init`, `fx_vz121_init` (pool-only: a fresh `j`
  for the cylinder loop); `fx_vz069_water_draw` (z069) and `_z042` (pool-only: `f32 depth_a; f32 depth_b;` instead of
  `depth[2]`, `f32 z = 0.0f;` for `u0 = z + scroll`, declarations `u0, scroll, u1, z`); b022 `fx_b022_column_draw` (exact:
  scratch rows indexed `s->col[i][k]` instead of a `pts` pointer, `switch (m)` with `case 0: case 1:` / `case 2: case 3:`,
  `GfxPrim dead` declared before `pa`).
* Improved: `fx_b19_step` (b019 z010) 15 -> 4 words (`w->sprog[i] += w->sacc * w->frame + w->srate;`).
* Not reached (rows in `docs/hard-functions.md`): `fx_band2b_place_r2`/`_r3`, `fx_rings12_place`, z163/z181 and b164
  `_unresolved` (D2's register jobs, further forms tried), the prologue of `fx_b19_step`. Not started (budget): b022
  `fx_b022_update`, z168 `fx_hrp_split_draw`/`fx_hrp_glows_step`, z042/b107/z171/z257/z269 `_unresolved`, z009
  `fx_fs9_update`, z020 `fx_rings2_pair_place`, b152 `fx_rite_v_draw_b152`, z175 `fx_rkt_flakes_step`. b152 `fx_rite_v_draw_b152` has
  the same "ot below k" diagnosis as `fx_rite_v_draw` and probably the same switch/if-chain and dead-prim levers.
* Fuzzy: 37 rose (15 to 100%), 0 dropped. WARN 112, behav 0 HIT / 38 SOFT, defuse 0 HIT.
* Tools (`build/cw/worker_tools/lane_d3/`, same layout as lane D2's: copy next to `link_16` content, `build/r`,
  `build/link_7`, `build/nl`, `build/lane_a1`): `vfresh.py` (env `FRESH_FN`, `FRESH_VAR`, `FRESH_TYPE`, `FRESH_MAX`:
  variants giving subsets of a function's `for (i = 0;` loops their own counters), `mswitch.py` (`if (m < 2) { if
  (m >= 0)` chains to `switch (m)` ranges), `nest.py` (variants of a nested include such as `duet_init.inc`), the
  variant files `v*.py`.
## Link lane L1 (2026-10-25): b054 linked; b049 one body away; sparks close; z180 streaks exact

Effect modules linked +1 (**b054**, writable-colour form). Exact: b054 `_unresolved`, `fx_streaks_step`; b049 `_unresolved`
(writable form, committed const; `build/cw/worker_tools/link_l1/b049_w2.c`), b049 `fx_spinquads_step`/`fx_halos_step` (were
pool-only). Closer: `fx_rkt_sparks_step` (b120, z175) 93.6 -> 99.94%; exact: z180 `fx_streaks_step_n1` (was 32.9%, so z180 needs only `_unresolved`). Rows in
`docs/hard-functions.md`.

* **A depth "scalar" can be an array.** `fx_streaks_step` passed `&depth2` to `math_prim_to_view` (one float written); the
  original's object is `f32 depth2[4]` (only `[0]` used, as `f32 depth[4]` in the draws), which explained the frame (0x250
  against 0x260, a 12-byte hole before `Vec corner[4]`). Same in z180's `fx_streaks_step_n1`.
* **Bytes read as `table[idx]`, not through a pointer.** An `lbzx` for the first byte next to `add rE, table, idx` for the
  others is `st->table[idx]`, `st->table[idx + 1]`, ... with `idx += 6` after the reads (no `u8* e = table + idx`).
* **Array element stores survive, plain struct copies do not.** `fx_rkt_sparks_step`'s three never-read stack copies (head,
  tail, tail at sp+8..16) are a `GXColor c[3]` filled and read only through `c[0]`/`c[2]`; `GXColor t = c_tail;` copies vanish
  entirely (no slot, no store) in every form tried.
* **Uncalled bodies place both literals and statics.** b049's three ORIG-ONLY `.rodata` blocks were an uncalled
  `fx_debris_step` (0.7 and its block-scope uv statics) before the spin quads and an uncalled `fx_motes_step` after them; `.rodata`
  and the spin quads' pool offsets then come out exact. `data_check.py` pairs equal bytes by content, so check the per-function
  pool offsets (`link_l1/prefs.py OBJ lo hi`) as well.
* **Index forms with a reused counter.** b049's spin quads are `w->quads[k].x` with `k = slot + g * 8;` (the slot stays the finder's
  temp, the sum gets the named counter), b054's loops and motes `w->loops[slot].x`; the rand() delay is drawn into a block-scope
  temp before chained lives in both (`life = life_max = K`).
* **Uv templates after `prim_set_tex`, one block each.** z180's two per-frame uv templates are block locals of a block that starts
  after the `prim_set_tex` call (the target loads their pool words there, not at the loop top), the second (`t3`) in a block nested
  after the `v[2].uv = t2` copy (its first word is stored after that copy), with `Mtx rm` declared after `Vec c[4]`.
* `fx_bolts_step` (blocks b049 and b155): no natural form found for `k`'s creation inside the inner loop's optimisation
  (row in `hard-functions.md`).
* Tools (`build/cw/worker_tools/link_l1/`, run from the repo root next to copies of `link_16` (as `build/e16`), `link_6/dep_r`
  (`build/r`), `link_7`, `near_links` (`build/nl`), `link_6` (`build/link6`), `lane_d2` (`build/d2`)): `v.py` (the link_16 variant
  runner with `--modsrc` used as the base for a whole-module variant), `prefs.py` (pool offsets per function), `tmpsrc.py`
  (source line of each frontend temp in a dump), `t4one.sh` (the T4 batch for one function of this worktree, ports 9171+),
  variant files `vst*.py` (streaks), `vu54*.py` (b054), `vu49a.py` (b049), `vz*.py` (z180 streaks), `vs*.py` (sparks),
  `vb*.py` (bolts).

## Lane B1 (2026-10-25): bolts proposed for retirement; rocket sparks analysed

No module linked (b049, b155 wait for `fx_bolts_step`, b120 for `fx_rkt_sparks_step`); no source change.

* **`fx_bolts_step`: PROPOSED RETIRED** (row in `docs/hard-functions.md`). The T4 diagnosis and a fresh dump of E17's
  draw-loop helper agree: the target needs the draw value of `k` created as a frontend temp before the draw loop's
  induction pointer (an inline-helper local, a promoted struct field or an inner-loop temp) while `j` stays a caller
  variable or split web. Frontend temps are numbered in reverse creation order (inlined locals, promoted fields, loop
  IVs innermost first, outer hoists, range-split webs last and lowest), so no caller variable reaches it, and putting
  the draw loop in a helper makes `j` an inline-time temp too. Ternary starts and a struct-field counter did not help.
* **`fx_rkt_sparks_step`** (13 stack words): the slot order is a size-class sort across all scopes, so the target's
  never-read head/tail/tail run at sp+8..16 is three 4-byte objects, not `GXColor c[3]`. Those are frontend struct CSE
  temps (`dst = (@tmp = template)`) as small files reproduce outside loops; inside the spark loop the frontend drops
  them for template colours in every form tried. Construct not found.
* Tools (`build/cw/worker_tools/lane_b1/`, run from the repo root next to copies of `link_16` (as `build/e16`),
  `link_17` (`build/e17`), `link_6/dep_r` (`build/r`), `link_7`): `v.py` (variant runner, tmp in `build/b1/tmp`), `tc.py`
  (compile a small test file with an effect module's flags and print the listing), `mkjob.py` (a t4-style job dir and
  dump script for any variant source; then `t4.py analyse <job> --out build/b1/diag`), `mwdl.py` (dump with the shared
  lock and `/tmp/mwdump_b1.o`), test files `t1.c`-`t3.c`, `stk.py` (frame and low stack accesses per variant), variant files `vs1.py`-`vs9.py` (sparks), `vb1.py`-`vb3.py`
  (bolts).
* WSL refused to start for about half an hour ("Insufficient system resources", HCS 0x800705aa) while only about 5 GB of
  host memory was free; `.wslconfig` asks for `memory=16GB`. It started again once about 8 GB were free.
## Lane R1 (2026-10-25): rite family and the trails pair

No module linked (the five rite modules b046 b087 b089 b121 b175 still need `fx_rite_update`, `fx_rite_w_place` and the
trail init `fn_*_910`), but the shared bodies moved a long way. Fuzzy 76 rose (44 to 100%), 0 dropped; WARN 112 -> 88
(the 18 `fx_trails_draw` WARNs went with the `mulli 12`), behav 0 HIT / 40 SOFT, defuse 0 HIT.

* Exact in all five (or pool-only): `fx_rite_l_draw` (`switch (m)` ranges plus one `FxPrim1 dead` as the projection slot,
  which also fixed the 16-byte frame hole), `fx_rite_w_draw` (`Vec pp[2]` for the origin and the stored point, `FxPrim1
  dead`, the colours read into seven `u8` locals at the loop top, `ot` declared before `k` and `i`), `fx_rite_u_draw` (`s16`
  scroll and step locals, `w->du`/`w->dv` read once into `s16 du, dv`, declarations searched with `build/r1/vud*.py`),
  `fx_rite_v_place` (if/else chain on the ring index instead of the `switch`), `fx_rite_h_draw` (`k` after `vpx`, `ot`
  last), b087 `_unresolved` (`/ 2.0f` for the source midpoint). Bonus copies: b152 `fx_rite_v_place_r1`, b017
  `fx_rite_w_draw_r1`, b137 `fx_rite_w_draw_b137`, b022 `fx_rite_u_draw_r1` (pool offsets only).
* `fx_trails_draw` (18 includers): plain `sc->live[e][k + 1]` / `sc->alpha[e][k]` / `&sc->pos[e][k + 1]` indexing (the
  walking `lvp`/`alp`/`psp` pointers were the cause of the register and spill differences), `FxPrim1 p0` as the projection
  slot, `Vec cp[2]` for the two end-point copies (the original stores the second copy and never reads it), and
  `tb = ta; tb += 0.25f;` for the operand order of the `fadds`. Exact wherever the module `.rodata` already matches.
* `fx_trails_place` (18 includers): the two angles are `tilt = e * 0x6385; turn = e * 0x9364;` at the top of the trail loop
  (two induction temps from one zero: the original's `li r27,0; mr r26,r27`), declarations `a, b, e, k, base, t, lag` and
  `radius, py, r, hgt, px`. Exact in all 18.
* Left (rows in `docs/hard-functions.md`): `fx_rite_update` (one frontend-CSE'd stack address `&sc.dir` kept in r28 that
  the original recomputes; everything else is exact after constant-first tests, two declaration orders, `t2 = w->fade`
  and `col.b` before `col.a`), `fx_rite_w_place` (13 prologue-scheduling words), `fx_trail_init` (the hoisted step
  constant; the frontend folds the strength-reduced step).
* Linking later: each rite module's `.rodata` needs its inits compiled after `_unresolved` and an uncalled library body
  for the early literals (b087: `40.0, 5.0, 64.0` before the update's light template; the trail init's `32, 0.8, 0.3`
  come right after the update's `16384.0, 0.125`).
* Tools (`build/cw/worker_tools/lane_r1/`, run from the repo root next to copies of `link_16` (as `build/e16`),
  `link_6/dep_r` (`build/r`), `link_7`, `lane_d2` (`build/d2`), `lane_d3` (`build/d3`)): `clib.py` (levers as replacement
  lists, combinations), `declperm.py` (declaration blocks), `applyv.py VARFILE NAME INC` (apply one variant in place),
  `pool.py OBJ` (pool displacements per function through the anchor register), `stk.py MOD FN` (stack offsets used, ours
  and original), `fzcmp.py BASE NEW` (fuzzy rose/dropped), `wdraw_port.py` (ports the `fx_rite_w_draw` levers onto a
  retargeted copy), `dump.sh` (mwcc-debugger dump with the shared lock and `/tmp/mwdump_r1.o`), the variant files `v*.py`.

## Lane M1 (2026-10-25): diagnosis-index mop-up

**z088 linked (115 of 233 linked after the merge with lane R2).** Its `.init` holds prolog, epilog, `fx_collect_targets_z088`, `_unresolved` and `fx_fn_init2_z088`
(0x6D0, right after `_unresolved`); `fx_fnp_init_z088` stays in `.text` at 0x1D30. `_unresolved` in the writable form (`static Vec zero`
non-const, data pragma). The pool also needed `funnel/fx_fn_init2_z088_dead.inc` after `fx_fn_update2_r1` (24, 16, 60, 1.3, 0.7, 32, 8,
48: the second part's start literals without the 30 that the module's own init adds at the end; stand-in class).

Exact or pool-only (lever in brackets):
* z020 `fx_rings2_pair_place` + z171 `_r1` (`s32 idx = w->idx;` first, `radius` declared before the loop counters, `mul` last).
* z168 `fx_hrp_glows_step` (corners as chained pair stores `corner[0].x = corner[3].x = -half;` order XB, XA, YA, YB, Z; `i, age, tick` before `tex`;
  `q.hdr.flags |= 0x40000` before `q.color = col`); z168 `fx_hrp_split_draw` (each fade block's `GXColor cN;` copied from its template
  after the cos term: `k = ...; t = ...; cN = c_x_in;`).
* z009 `fx_fs9_update` (constant-first `0xFFFF <= w->stage`, `prog += accel * frame + rate`, `over = 0` after `fn_800A1998()`, the two
  per-target loops count with their own `k`).
* b152 `fx_rite_v_draw_b152` (fx_rite_v_draw's levers: `FxPrim1 dead`, tag before count_m1, if/else chain, `ot` last), `fx_rite_w_draw_b152`
  (fx_rite_w_draw's shape: `FxPrim1 dead` set up first, `seg_view[2]`, `width_a`/`width_b`, seven `u8` colour locals per hue), `fx_rite_u_draw_b152`
  (fx_rite_u_draw's `s16` locals with `cell_u`/`cell_v` read once, and the back vertices' colours copied byte by byte
  `q.q.v[2].color.r = q.q.v[1].color.r;` instead of a struct copy), `fx_rite_u_place_b152` (`base += 0x2883` in the `for` header).
* b022 `fx_b022_update` (the draws get `&sc`, `sp` only for the set-up and the radius reset; the radius rows as four-float runs
  `f32* r = sp->rad_d[i][0]; for (j = 0; j < 4; j += 2) { r[j] = ra; r[j + 1] = rb; }` give the target's partial unroll and dead counter
  stepping by 2; constant-first stage tests; `b` before `a`). Its accepted WARN is gone (88 -> 87).
* b107 `_unresolved` (`Vec j[3]` for the joint points: the frame holds a third element; `/ 2.0f`; `u32` counters for the two spark-table
  loops, the second its own); z171 `_unresolved` (`Vec p[4]` for the slot points, `side, mon, m`, `/ 2.0f`, callees get `arg`); z042
  `_unresolved` (callees get `arg`; `init/fx_collect_targets_c.inc` = fx_collect_targets with the command as an unused second
  parameter, which keeps r4 live so the pool anchor takes r5).
* vgrid family (b102 + b107): `vg_place` (angle advances in the order c, a, b), `vg_grid_draw` (`shot_prog` declared before `q2`), `vg_step`
  (aim helper locals `d, a, b`; constant-first hit/stage tests; the first two loops count with `k` and `m`; sparks `+=`).
  b107 now needs only the two trail draws (its `.rodata` is identical); b102 the trail draws plus its `.rodata` order.
* Closer: z257/z269 `_unresolved` (callees get `arg`; 131 -> 18 words), vg_trail_draw (`pt_size` before `depth_bias`).

Not reached or left: b019 `fx_b19_step` (D3's 4 prologue words), the vgrid trail draws and the osb flare loop (rows in
`docs/hard-functions.md`). b152's `fx_trail_init_b152`, `fx_rite_update_b152`, `fx_rite_w_place_b152` are its copies of the trail init, `fx_rite_update` and
`fx_rite_w_place` (lane R2's levers should port).

Note: a variant with fewer differing words can still lower objdiff's fuzzy (vg_trail_draw: 47 -> 37 words, 93.8 -> 89.8%); check the
build's report before committing. Tools: `build/cw/worker_tools/lane_m1/` (the lane D3 set plus `pool.py`/`poolu.py` (pool order per
function), `nonexact.py`, `fresh_apply.py` (apply a vfresh subset in place), `docs_m1.py` and the variant files `v*.py`; `nest.py`
variants for templates included through a wrapper `.inc`).

## Lane R2 (2026-10-25): rite modules linked, trail start solved

Five modules linked (b046 b087 b089 b121 b175; 109 -> 114 of 233). The three blockers lane R1 left:

* `fx_trail_init` (18 includers, b018's local copy now included from the template too): `s32 spread = FXTI_SPREAD;
  s32 step = -spread;` and `w->prog[u] = (s32)(u * step) / 128;`. Unrolled by 8 (frontend), the first copy's `u * step`
  becomes an induction variable whose step `8 * step` is a hoisted temp; the backend later propagates the constant (copies
  `mulli`, step `lis/addi` in the preheader, `add` in the loop). With a literal or a one-level local the frontend folds the
  step to `-0x2c000` and the backend emits `addis/addi` inside the loop. Pool-only in all 18 (each module's pool still differs).
* `fx_rite_update`: `sc.k24 = PSVECMag(&sc.src + 2);` (same address as `&sc.dir`, other expression tree: no frontend CSE,
  `addi r3,r1,0x130` at both calls). Other spellings that work: `&(&sc.src)[2]`, `(Vec*)&sc + 2`; ones that do not:
  `(Vec*)&sc.dir.x`, `&sc.dst + 1` (`&sc.dst` is itself CSE'd), the same odd form in both calls.
* `fx_rite_w_place`: `radius = (radius_w * (f32)progress) / 16384.0f;` inside the point loop (exact; the hoisted copy now follows the
  point loop's other invariants, so 16384.0 is created before the 0x4330 conversion constant as in the target).
* `.rodata` (identical in all five): `rite/fx_rite_init_dead.inc` (stand-in, fakematch class: 2.5, 6, 4, 10, 24, 1.05, 12, 2,
  40, 5, 64 of a stripped library rite start) at the old start place, `trail/fx_trail_init_lib.inc` (the template as an
  uncalled library copy with 32, 0.8, 0.3) right after `fx_rite_u_place` (its 0.125 comes first), and the module's own rite
  start and trail start after `_unresolved` with prototypes after the `.init` pragma.
* No other trail-start includer is near a link (each still has 10-20 non-exact wave/draw bodies).
* Tools (`build/cw/worker_tools/lane_r2/`, run from the repo root next to the lane R1 copies `build/r`, `build/link_7`,
  `build/e16`, `build/r1`): `vrun.py MOD FN INC VARFILE [--grep RE]` (variant runner that also counts a pattern in our
  listing), `dis.py MOD FN [lo hi] [--ours]`, `ro.py MOD [start]` (.rodata words side by side), `riteorder.py MOD...` (the
  rite link reorder), `scan_step.py` (finds loops that add a hoisted register step), `dump.sh SRC FN NAME` (debugger dump with
  the lock and `/tmp/mwdump_r2.o`), variant files `vti*.py`, `vru*.py`, `vwp*.py`.

## Lane L2 (2026-10-25): b152, b107, b102 linked

Three modules linked (115 -> 118 of 233 on this branch).

* b152 `fx_rite_update_b152` (its own rite update, not the library one): scratch `B152Scratch` 0x6124 (the lattice callee's view
  ends there; the frame was 0x20 too big with 0x6140), the draws and placers get `&sc` while `sp = &sc` stays for the
  scratch's own fields (`dir`, `len`, `alpha_w`), `Vec b; Vec a;` (stack order), constant-first `0.0f < w->rmax_u`,
  `0.0f < w->dvmax1`, `0x8000 <= w->prog_u`, `0x8000 <= w->prog_v[i]`. `fx_rite_w_place_b152` (its rite_w_place): R2's lever
  (`f = (r * (f32)t) / 16384.0f;` inside the point loop) plus `t = spin * frame; a1 = t + 0x5863; a2 = t + 0x2356;` (the
  prog variable reused) and the two angle steps in the order a1, a2. `.rodata` identical with the trail start after
  `_unresolved` (prototype after the `.init` pragma) and `trail/fx_trail_init_lib.inc` (uncalled) after the last `.text`
  body: its 0.8 and 0.3 sit after 16384 and before the template block. No stand-in needed.
* vgrid trail draws (`vg_trail_draw.inc`, b102 + b107, both trails): the angle base written inside the sprite loop,
  `a = i * 0x1850 + (i % 3) * 0x850 + spin;` right before `math_world_to_view`. The outer loop's induction variables are
  created in the order their expressions appear; the target's `i * 0x1850` IV is stepped after the scratch position-row
  pointer and before the matrix pointer, i.e. its expression comes after `sc->pos[i][j]` was first used. Written there
  (and hoisted back out by the compiler) the IV, the add order (`(i % 3) * 0x850 + spin`, then the IV) and every register
  of the loop match. Then `n = w->count;` before `spin = ...` fixed the prologue (n is spilled to the frame; its load
  first). The batch diagnosis (`a` must be a temp numbered among the IV temps) pointed at this: the "temp" was the IV.
* b102/b107 `.rodata`: the module start's literals open the pool (before every body's), yet the start is in `.init` after
  `_unresolved`: an uncalled copy of the start right after `pool_prefix.inc` (`#define fx_vgrid_init_b107
  fx_vgrid_init_lib` around the include; the linker strips it), the real start after `_unresolved` reuses the literals.
  Same class as the grid inits of lane E9 (library start included under another name).
* Tools: `build/cw/worker_tools/l2/` (`try.py MOD FN VARFILE [FILE]` variant runner that also rewrites nested wrapper
  includes, `showv.py` diff of one variant, `st.py`, `fz.py` (fuzzy rises/drops between two reports), `t4one.sh` (lane-local
  t4 dump + diagnosis of one function, own ports 9341+ and snapshot), variant files `vwp.py`, `vtd*.py`). They need the
  lane R2 set next to them (`build/r`, `build/r2`, `build/link_7`).


## Link lane L3 (2026-10-25): b161 linked; b159 two scheduling words away

Effect modules linked +1 (**b161**, writable-colour form). Exact: b161 `_unresolved`, `fx_rkt_rings_step`, `fx_blur_step`,
`fx_screenglow_step` (the last two were pool-only); b159 `fx_strips_step_b159`, `fx_b159_bridges_step` (its accepted `equiv_check`
WARN is gone: WARN 66 -> 65). b159 `_unresolved` 93.05 -> 94.0% committed (const form); the writable form is 2 scheduling words
from exact (`build/cw/worker_tools/l3/b159_best_writable.c`, row in `docs/hard-functions.md`), so b159 links when they go.

* **b161 `.rodata`**: the missing 0x20 bytes after `fx_loops_step`'s literals were `fx_rings_step`'s uv templates: the uncalled
  library body is included after `fx_loops_step`.
* **b161 `_unresolved`**: `void* arg` with `B161Work* w = arg;` as the first declaration and `memset(arg, ...)`; the noise fill on
  `i`; a separate `Vec gp` for the glow position in case 0x68 (the target's frame has a 12-byte object below `tv`); the prism life
  drawn into a block local `s32 lf` first; `int i` (an `s32` counter kept a constant zero-trip guard before the unrolled beam loop);
  `w->ang1 += 6.28318548f` (operand order). The data pragma follows the `.bss` pointer `fx_b161_last` (the pragma would move it to
  `.rodata`).
* **`fx_rkt_rings_step`**: the `fx_rkt_tubes_step` levers (per-corner uv blocks, clamp ternary) plus declaration order.
* **`fx_strips_step_b159`**: rewritten on the exact `fx_strips_step`'s shape: `fx_cell_uv1c`, the `uv0..uv3` block, `f32 depth[4]`,
  `table[idx]` indexed inside each x branch, the second quad's per-vertex `z, y, x` store order, declarations `i, age, m, grow, idx`,
  `tag` before `count_m1`. z008's `fx_strips_step_z008.inc` is the same body (not touched: z008 is not this lane's; copying the new
  body there should make it exact too).
* **`fx_b159_bridges_step`**: `FxQuadPos end_q[2]` (the end squares) with an inline header setter like `fx_bolts_step`, the corners as
  chained stores (`c[1].x = c[2].x = s; c[0].x = c[3].x = -s; c[0].y = c[1].y = -s; c[2].y = c[3].y = s; c[0].z = c[1].z = c[2].z = c[3].z = 0.0f;`),
  `pq[1].z` instead of `qp[1].pos[0].z` in the cases.
* **b159 `_unresolved`** (writable form): see the hard-functions row (inline direction helper, light written out, `Vec rot`, named
  sum `d`, chained lives, masked seeds, ring clear on `t`, `v.y` before `v.x = v.z`, `a.y` between `dx` and `dz` in case 0x26).
* Tools (`build/cw/worker_tools/l3/`, next to copies of `link_16` (as `build/e16`), `link_6/dep_r` (`build/r`), `link_7`, `near_links`
  (`build/nl`), `lane_a1`, `run9`): `soffs.py MOD FN` (stack offsets used by ours and the target), `suse.py MOD FN LO HI [--ours]`
  (instructions touching a stack range, with the next call), `rowords.py MOD LO HI` (`.rodata` words side by side), `mwdl.py` (mwdump
  with `/tmp/mwdump_l3.o`), variant files `vr*.py` (rings), `vu*.py` (b161), `vs*.py` (strips), `vb1.py` (bridges), `vv*.py` (b159).


## Link lane L4 (2026-10-25): layout first; b130, b149, b157 linked

Modules five to eight functions from linking, `.rodata` first, then the bodies with the dumps. **b130, b149, b157 linked (119 -> 122 with
L2/L3 merged)**; z008's `fx_strips_step_z008` exact from L3's b159 form.

**Layout-only yield (the question for a sweep).** Functions that went exact by `.rodata` alone (no body edit): b130 3 of 7
(`fx_flare_init_p6`, `fx_fnhelix_draw_n4`, `fx_funnel_lattice_r2`), b149 4 of 8 and b157 4 of 8 (the same plus `fx_fnband_draw_n1`),
z037/z048/z071/z047 2 each (`fx_dual128_init_p*`, `fx_orbs_draw_a`), b031 3 of 7 (`fx_dual128_init_p2`, `fx_pb31_init`,
`fx_orbs_draw_a`): **19 functions in 8 modules**, every one of them a `no register words` row of the batch index (99.95%+ fuzzy). The
rest needed body work: `fx_flare_draw` (8 includers), `fx_fnfl_update`, `fx_fnfl_init`/`_b`, the `_unresolved` of b130/b149/b157 and
b164, `fx_strips_step_z008`. So a layout sweep finishes the `no register words` rows and little else; it links a module only where the
other bodies are already exact or one family lever away. Candidates checked and left: b084/b119 (b119's `.rodata` is a draft: 0x3C bytes
against 0x9C; b084's own start opens the pool, so L2's uncalled-start lever applies, but five bodies are 84-96%), b177 (a block of 0x7C
zero bytes plus screen constants missing: a stripped template), b178/b179 (stripped bodies plus 6-7 `none found` bodies each).

**Layout recipes used:**
* **Funnel-and-flare (b130, b149, b157):** the flare start (`fx_flare_init_p4`-`p6`) after `_unresolved` (its 25, 35, 0.05, -20 end the
  pool); the funnel start (`fx_fnfl_init`/`_b`) as an uncalled library copy at its pool place (`#define fx_fnfl_init fx_fnfl_init_lib`)
  plus the called copy after the flare start in `.init`; before `fx_flare_draw` the uncalled real `fx_funnel_orbs` (1.2, 0.7, the 0x4330
  pair) and `fx_flare_init_dead` (14, -10). The flare start prototypes `p4`-`p6` left `fxflare.h` (a static function stays in the section of
  its first declaration).
* **Path streams (z037, z048, z071, z047) and b031:** `path2_unresolved.inc` gained the three unused initialised locals (the 00FF00FF block
  was missing); the orb ring start as the uncalled library copy `fx_dual128_init_p1` (z071's values 24, 0.8, 128, 64, 12, 3) before
  `fx_orbs_step` in all five, each module's own `fx_dual128_init_pN` after `_unresolved`. The path start: z071/z047 keep theirs in place
  (their pool is right already; they need the `.init` split when they link), z037/z048 take the stand-in `fx_path2_init_dead` (32, 4, 8,
  16, 2, 2.5, 20) at the head and their own `fx_path2_init`/`_p1` after the dual start, b031 takes the real `fx_path3_init` uncalled at
  the head (its literals are exactly b031's head) and `fx_pb31_init` after the dual start.

**Body levers:**
* **`fx_flare_draw`** (b035, b048, b096, b130, b149, b151, b157, b164: exact in all; `fx_flare_draw_n1` (z257, z269) took the same form
  and differs only in pool displacements): the two wobble phases are `w->phase + i * 0x3583` / `+ i * 0x5583` written in the `sin` calls
  (induction values; the old `a = i; b = i; ... a += K;` user counters took registers below the `cv` address hoists); `ey` and `wy`
  swapped in the declarations (FPR order); the wobble and half-size products before `ex`/`ey`, `e.z = -633.0f` after them (the order in
  which the target creates the temporaries; a permutation of the six statements, five orders exact); the parallax factor through a
  named temp (`t = -(w->grow_x * (f32)p / 16384.0f); off.x = (t * ex) / 320.0f;`: the frontend puts the negated product right of `* ex`).
* **`fx_flare_step`** (new inline helper, `src/effect/lib/flare/fx_flare_step.inc`, hard-functions row): the per-frame flare block of the
  effect functions. The dump showed the alpha loop's counter `k` (a split frontend temp `@1803`) numbered below the loop's pointer IVs
  (`@1800`, `@1801`) while the target colours it first; as the inlined helper's local it is numbered above them. It made the `_unresolved`
  of b130, b149, b157 and b164 exact (with one loop of ten instead of five pairs, and the fade clamp in `k` as in b164). The mb template
  (b035, b096, b151) took it too (raw 136 -> 12 words together with `fx_set_target_joints3`, `Vec vb[2]` / `&vb[1]` and `/ 2.0f`; left:
  one stack word, `vb`'s element at 44 against 32). The osb template (z257, z269) uses `FxFlareWorkC` and was not changed.
* **`fnfl_unresolved.inc`:** the raw `effect_get_arg_c/_b` + `fn_800ACEB0` start is `fx_set_target_joints2`/`_3` (the `mr r0,r3; mr rX,r0`
  pair went away).
* **`fx_fnfl_update`:** stack order only: `desc` declared before the Vecs, then `pb, pa, d, rot`, matrices `m4, m3, m1, m2`.
* **`fx_fnfl_init`/`_b`:** the two-helix loop and the 40-stream loop count with one `int part` (the 40-loop's zero is then a temp that the
  constant CSE shares with the stores' zero, and its IV start copies it: `mr r4,r6`); `s32 u` does not give it and `u32 u` makes the
  `u == 0` test unsigned.

**Left:** `fx_cyls16_draw` (b078, b106, b164) 1 word, the `fadds` operand order of the CSE'd `u_left + 0.125f` (constant-left, `1.0f / 8.0f`, a
named temp, `j * 0.125f` tried); the path family's `draw_a` (91.7%: frame 16 bytes short, one more saved register), `draw_bc`,
`place_bc`, `update`, `init` in all five modules (only looked at); z008 `_unresolved`, `fx_bgd_*`; the mb modules' other bodies.

Tools (`build/cw/worker_tools/l4/` if the copy worked, else the lane worktree's `build/l4/`): `rank.py [report] [mod...]` (non-exact
functions per unlinked module joined with `build/diag/index.tsv`), `rod.py MOD` (`.rodata` side by side with floats), `mods.py MOD...`
(one compile, every differing function), `sbs.py MOD FN [lo hi]`, `vtry.py MOD FN FILE VARIANTS.py [--keep NAME] [--also m,m]` (text
variants of one file scored in several modules), `perm.py` (all orders of a line range; slow), `fz.py OLD NEW` (fuzzy rose/dropped),
`fnfl_layout.py`, `dual_split.py`, `path2_split.py`, `b031_layout.py`, `applyhelper.py` (flare block -> `fx_flare_step`), `mkhelper.py`;
`lane_a1/mwdump.py` patched to `/tmp/mwdump_l4.o` under the shared `flock`. `link1/fsc.py` now deletes its temporary folder after each
compile (the old copy leaks one `fsc*` folder per compile: about 230,000 of them sit in `%TEMP%`).

## Link lane P1 (2026-10-25): the path family, one function short in all five modules

z037, z048 (path2), z071, z047 (path3) and b031 (pb31): every shared path body went exact except the ring B/C/D draw, which blocks
all five (`hard-functions.md`, path row). Fuzzy: 25 functions rose (20 to 100%), 0 dropped; no module linked.

**Exact, with the lever:**
* `fx_path2_init`, `_init_p1`, `fx_path3_init`, `_init_p1`: the 18-sprite loop of rings B/C counts with its own `u32 m` (the
  original's `i * -0x4000` IV starts with its own `li 0` after the pointer copies).
* `fx_path2_update`, `fx_path3_update`, `fx_pb31_update`: the segment start is written twice (`&w->bpos[seg]`, no `p` local:
  the original computes `seg + 1` first), the innermost ring C loop counts with a fresh `q` (its zero is its own `li`, the
  store's zero another), ring C's count reuses `done`, `q` declared after `k`.
* `fx_path2_draw_a`, `fx_path3_draw_a`, `fx_pb31_draw_a`: the atlas cell is `scroll + i * cell_w` (with `k += cell_w` MWCC fused `scroll + k`
  into one IV starting at `rem`: one saved GPR fewer and the frame 16 bytes short, which was the whole "frame hole" L4 saw), the
  colour through `u8 cg, cb, ca` (the original loads g, b, a, then r, and stores r first), the window as `fu0, fv0, fu1, fv1`
  (the order of the conversion slots), declarations `u8 cg, cb, ca; s16 tw; s32 cw; s32 i, blend; s16 rem, th, v0; GfxOT* ot;
  s16 ch, cell; f32 su, sz, sv` (`s32 cw` right after `tw` is the only slot that works: as `s16` its int conversion is a temp).
* `fx_path2_place_bc`, `fx_path3_place_bc`, `fx_pb31_place_bc`: ring C's progress is its own `cprog` (with `progress` the store reused `progress`'s
  zero); ring B's `r * sin(a)` goes to `x`; ring C has its own `cr` (radius, then `cr * sin(a)`) and `cy` (lift) declared after
  `r` (sharing `r`/`x` made them later webs, i.e. frontend temps that colour before ring B's named `hy`/`r`; the dump showed `hy`
  had to colour before them); `i` declared before `a`/`b`; ring C counted `k` then `i`. Found by a 310-variant role search
  (`vroles2.py`) after the dump ruled out declaration orders.
* z047 `_unresolved` (`PTH_SRC_MEAN`): the two attachment points are `ps[0]`, `ps[1]` of `Vec ps[4]` (the element address is
  held across the call as array addresses are, and the frame keeps room for four: the conversion temps start at 72).

**Left:** the ring B/C/D draw. path2/3: 41 register words plus the ring B latch order (2 structural); pb31: 62 words. The batch
simulator reaches the original only with `cw` (and `tw`) numbered as frontend temps just above the hoisted `&vpx.pos` temp; no C
form found yet (tries in the hard-functions row). Linking each module is then `linkmod.py MOD --pragma --config --matching`; z071
and z047 still need the `.init` split of their path start (L4's note).

Tools (lane worktree `build/p1/`, copied to `build/cw/worker_tools/p1/` if the copy worked): `vi1.py`..`vbc18.py` (variant files
for `l4/vtry.py` and `d2/v.py`), `sync.py PART path3 pb31` (copies a path2 body into its siblings), `fz.py` (fuzzy rose/dropped
against the lane-start report), `t4run.sh` (the batch dump for this worktree on ports 9311-9313, own snapshot), `simsearch.py
JOBDIR gpr|fpr` (hill climb over renumberings to the original's colouring), `simrange.py` (two named nodes over every slot),
`simhy.py` (one node over every slot). `d2/v.py` is `lane_d2/v.py` placed at `build/d2` (it includes variants from
`../build/d2/tmp`) and patched to delete fsc's temporary folders.

## Lane S1 (2026-10-25): small gaps; vortex family three bodies from linking

No module linked (b159 is still two scheduling words away; the vortex, mb and volley modules each still have 3-7 non-exact bodies).
Exact now: `fx_cyls16_draw` (b078, b106, b164), the mb `_unresolved` (b035, b096, b151), `fx_vortex_init`/`_p1`/`_p2`,
`fx_band32_draw`, `fx_cyls16_place`, `fx_pairs160_place`, `fx_pairs160_draw` (each in b078, b106, b164), `fx_mb_init`/`_p1`,
`fx_volley_sparks_place` (b123, b128), `fx_volley_place` (b128; b123 differs only in two pool displacements). Fuzzy: 32 rose (27 to
100%), 0 dropped; `fx_cyls16_draw_r1` (z269) 99.924 -> 99.983 and `fx_mb_place` 96.96 -> 97.79 on the way.

* **Compound assignment for the operand order of `x + K`.** MWCC compiles `x = x + K` and `u + K` to `fadds d, K, x`; the target's
  `fadds d, x, K` comes from `x += K`. The mb `_unresolved` takes `ctl->src.y += 5.0f;`; `fx_cyls16_draw` takes a second local
  (`f32 u1;` declared before `u`, then `u1 = u; u1 += 0.125f;`), which also gives the target's register for it.
* **mb `_unresolved`:** the two attachment points are one `Vec pt[3]` (`&pt[0]`, `&pt[1]`; the unused third element is the 16-byte
  hole above them in the target's frame). With `Vec va` plus `Vec vb[2]` the second point sat at 44 instead of 32.
* **Fresh counters** (`lane_d3/vfresh.py`): the vortex inits' cylinder loop and the mb inits' 128-mote loop each want their own `int`
  counter (two separate `li 0`); with `int` the old `(s32)` cast in `(j * -16384) / 128` is a same-type cast and was dropped.
* **`fx_band32_draw`:** `scroll_v = ...` before `scroll_u = ...` in both scroll pairs (this also fixes which product goes into which `s16`).
* **`fx_cyls16_place`:** declarations `radius_lo, remain, i, m, j, angle, progress, turn_seed = ..., turn_base = ..., radius_hi, top = ..., alpha_full = ...` (the initialisers run in
  that order, so `top`'s pool address is created after `base`'s load) and `t = c + ((j * 0x4000) / 8) + base;` (left-associated).
* **`fx_pairs160_place`:** `angle = turn_seed + turn_base;` after the first `fn_800A99F4` call, declarations `seed_step, angle, i, remain, turn_seed = ..., turn_base = ..., progress, alpha_full = ...`,
  and `d` set in the for header (`for (i = 0, d = 0; ...)`), which makes its zero a copy of `i`'s.
* **`fx_pairs160_draw`:** `spin = (i % 3) * 0x850 + i * 0x48F0 + base;` (left-associated: the induction value `i * 0x48F0` stays apart from
  the uninitialised `base`, which then needs its own register as in the target) and `s32 a;` declared first.
* **`fx_volley_sparks_place`:** the size factor through `radius` (`radius = fn_800A99F4(progress); radius = radius * wob_rate;`, call-first `fmuls`), the `tail_prog -= 0xD00`
  step in the inner for header and the angle steps in the order `c, a, b`.
* **`fx_volley_place`:** `tail_prog = w->hit[i] - 0x4000;` re-reads the field (target: the load in a temp, `progress` a copy), the orbit angle as
  `a = i * 0x3832;` at its use (an induction value stepped first in the latch), declarations `off, n, k, p, q, a, i`.
* **b159** (hard-functions row): the `li`/`mr` order in the strips preheader depends on whether the preheader still ends in a branch at
  scheduling; see the row for the probes.
* **Left in the vortex family (b078, b106, b164):** `fx_orbrings16_draw` (30 words, a spill puzzle, row added) and `fx_orbs100_draw`
  (79.8%, not tried). In the mb family: `fx_mb_place` 8 words (row), `fx_mb_update` (version mismatch), `fx_mb_draw`, `fx_motes128e_place`,
  `fx_orbit64b_place_r3`, `fx_disc_draw_r1`. In the volley pair: `_unresolved`, `fx_volley_step`(`_r1`), `fx_volley_trail_draw`,
  `fx_pairs128_draw_r5/_r8`, `fx_orbs3_draw_r3`, and in b123 the pool-only inits.
* Tools: `build/cw/worker_tools/s1/` (variant files `v*.py` for `build/e16/v.py`, `mwdl.py` with `/tmp/mwdump_s1.o`, small appliers);
  `lane_d2/dperm.py` must be run as `build/d2/dperm.py` (its `v.py` writes includes to `../build/d2/tmp`) and only covers the first
  3000 permutations, i.e. orders with the first declaration fixed.

## Lane V1 (2026-10-26): the vortex trio b078, b106, b164 linked

All three modules are linked (`effect_matching` 122 -> 125). Exact now: `fx_orbs100_draw` (b078, b106, b164; 79.8% before) and
`fx_orbrings16_draw` (97.4%); the same levers took `fx_orbs100_draw_r1` (z069), `_r2` (z121), `fx_vz069_rings_draw` and
`fx_vz121_rings_draw` from 79.5-79.8% to pool-displacement-only (99.995%: z069/z121 `.rodata` still lacks the stripped ten-part
literals), and `fx_cyls16_place_r1/_r2` and `fx_pairs160_place_r2/_r3` (z069, z121) were rebuilt from lane S1's exact bases (exact).

* **The angle index is `i * 3 + j`, not a counter.** `a = (j % 3) * 0x850 + (i * 3 + j) * 0x1850 + base;` with no `idx`/`row`
  variables. The target's live `idx` stepped at the inner latch (`mr r26,r22` from an outer `+3` register, `mulli` of it for the
  angle IV) is the compiler's: the outer IV of `i * 3` copied into the inner IV of `i * 3 + j`, which MWCC keeps alive although only
  the derived `* 0x1850` IV is used. A source `idx` counter (`idx = row; ... idx++`) is always eliminated or stepped at its use.
* **`fx_orbs100_draw` frame:** the anonymous padded prim plus `FxProjSlot` was one `FxPrim1` (the projected point is its vertex,
  `&p2.pos`; frame 0x140 -> 0x130, which also brings the pool base spill of the target).
* **Colour bytes as `u8` locals** (`cr = w->col[0]; ... ca = s->alpha[i];` then the four stores), as in `fx_orbrings16_draw`.
* **`spin_angle` declared right before `base`** (`fx_orbs100_draw`: function-scope `base`; in `fx_orbrings16_draw` the block-scope `base`
  stays).
* **The four vertex copies first** (`q.v[0..3].pos = vp2;`, then the eight `x`/`y` adjustments): with each copy next to its two
  adjustments the scheduler interleaves the `z` stores with the float stores.
* Tools: `build/cw/worker_tools/v1/` (variant files for `link_16/v.py`).

## Link lane P2 (2026-10-26): the path family linked (b031, z037, z048, z071, z047); atlas draws

The last path body went exact and all five modules link (130 of 233 linked together with lane V1's trio). Fuzzy: 31 functions rose
(18 to 100%), 0 dropped; WARN 60, behav_check 0 HIT / 39 SOFT, defuse_check 0 HIT.

* **`fx_path2_draw_bc`, `fx_path3_draw_bc`** (41 register + 2 structural words to exact, three changes):
  * ring B's angle `a = k * 0x6580 + (k % 5) * 0x6983;` is the first statement of the test body (before the colour reads): the
    frontend creates the `k * 0x6580` induction variable where the expression first appears, so the target steps it before the
    `alpha_b` pointer (the "latch order" of P1's row);
  * `s16 cw` (not `s32`): a short local whose every use is an `(int)` conversion is substituted by the frontend into its first use
    and the conversion becomes one CSE temp, numbered among the frontend temps (the batch's "`cw` must be a temp" edit);
  * `rem = FX_MOD(cw * w->frame, w->atlas_c[0]);`: the divisor read from the field again. `tw` keeps its `(f32)tw` uses, which stop
    the substitution (a probe without them substituted `tw` too); with the field re-read, the `(long)(int)` divisor temp of the
    `rem` statement holds the value in ring C, numbered where the simulator wanted `tw` (above `cw`'s temp, below the ring C
    loop-motion temps).
* **`fx_pb31_draw_bc`**: the same three plus `s32 k;` declared before the colour locals (the batch's one-change edit: `k` numbered
  above `ca`).
* **Linking:** z048, z071 and z047 linked with `linkmod.py` as they were. z037 and b031 also needed their module start out of the
  shared headers: `fx_path2_init` (fxlib.h) and `fx_pb31_init` (fxpoint_stream.h) were declared there, before the `.init` pragma, so the
  starts stayed in `.text` (a `static` function keeps the section of its first declaration); both prototypes are now only in the
  module files (comment lines left in the headers).
* **Other atlas draws (optional part)**, same levers: `scroll + i * cell_w` took `fx_fs9_a_draw`, `fx_fs9_c_draw`, `fx_s80b_draw`,
  `fx_spray_a_draw`, `fx_burst_p_draw` and `fx_burst_p2_draw` from about 300 structural words each to register-only or near.
  Exact: `fx_fs9_a_draw`, `fx_fs9_c_draw` (z009) and `fx_s80b_draw` (b027) with `u8 cg, cb, ca` colour locals, uv order
  `fu0, fv0, fu1, fv1`, the `rem` divisor re-read, `ot` declared last, `su` before `sz` (fs9_a), the glint angle inside the progress
  test (fs9_c, s80b) and `v0` read before `ch` (s80b). Not exact (row in `hard-functions.md`): spray (28 words), burst_p (36;
  the line count read once into `n`, which the target spills), burst_p2 (35); all three take the angle after the colour stores.
* Tools (`build/p2/`, copied to `build/cw/worker_tools/p2/` if the copy worked): `t4run.sh`/`t4run2.sh` (batch dump of this
  worktree on ports 9361-9362), `sim.py`/`sim1.py` (score renumberings; one node over every slot), `dsearch.py JOBDIR gpr|fpr`
  (simulated declaration-order search: permutes the named locals' vreg slots), `pdump.py` (a locked single dump of a variant through
  `lane_a1/mwdump.py`), `vc3.py` (every combination of the atlas levers for a given `.inc`, through `l4/vtry.py` with `VXF=`).

### Lane T1 (2026-10-26): b084 and b119 linked (the 48-particle trail)

Both modules exact and linked (132 of 233 linked with lane P2's five). Fuzzy: 14 functions rose (all to 100%), 0 dropped; WARN 60, behav_check 0 HIT / 39 SOFT, defuse_check 0 HIT.

* **One family.** The bodies are in `src/effect/lib/particle_trail/tr48_bodies.inc` (step, trail/ring/spark place and draw), `tr48_unresolved.inc` (`TR48_JOINT0..7`, `TR48_FRAME_RUN/END`) and `tr48_init.inc` (colours and texture cell); types `FxTr48Fx`/`FxTr48Work`/`FxTr48Scratch`/`FxTr48Line`/`FxTr48Quad` in `include/effect/lib/fxparticle_trail.h`. Each module `#define`s the readable names (`fx_tr48_step`, ...) to its dtk names (`fx_tr48_step`, `fx_tr48_step_b119`, ...) before including the header, so `symbols.txt` is untouched. b084's orange trail colour (FF 60 20, the 2026-10-17 audit) is `TR48_TRAIL_*` in `b084.c`.
* **`.rodata` (identical in both):** pool prefix; `tr48/fx_tr48_init_dead.inc` (stand-in: 16, 12, 8, 3, 24, 128, 64, a start with ring radius 12 and wobble 3 that neither module uses; row in `hard-functions.md`); the bodies (16384, 4); the entry points in `.init` with the three unused template locals of `_unresolved` (00FF00FF block, 65536); the start after `_unresolved` (10, 2). The start (`fx_tr48_init`/`fx_tr48_init_b119`) went exact by layout alone. `FxTr48Line` is 56 bytes (its prim tag 0x38; the draft had 64).
* **Levers per body:** `_unresolved`: `fx_tr48_set_joints(8 joints, 1)` inline helper in `fxparticle_trail.h` (the getter results in fresh registers, as `fx_set_target_joints4`), the `ret = 5; if (finished != 0x10000) ret = 0;` tail (b085's), `int i` before `s32 h1`. Trail place: angle seeds `s32` (with `int` the `(long)(a + 0x4000)` call argument is hoisted out of the two-point loop; the target recomputes it), all locals at function scope (`p, i, a, b, q, k, v, d`). Ring draw: `FxPrim1 pt` as the dead point prim and projection slot, the angle `j * 0x1850 + (j % 3) * 0x850 + spin` before the colour, `u8` colour locals, `spin` declared last, `sc, d, c`. Spark place: `s32` seeds again, function-scope `i, j, k, p, q, a, b, c`, latch order `c, a, b`, the size as `fn(q) * (r2 + r1 * fn(c))` (no `t`). Spark draw: as the ring draw, plus `tex_v0 + tex_v1 - 1` (no parentheses: the target subtracts first), uv locals declared `v1, u1, v0, u0`, and the spark size kept in `u0` (a dead uv variable reused: its second web is a temp numbered above the named locals, which `rasim.py --what renum` showed was needed). Step: `fx->state[i]++` (keeps the target's reload after the `== 1 || == 0xA` test), `prog += accel * time + speed`, one variable `done` for all three counts (the ring and spark counts are then temps: `li; mr` zero copies), `result = 0;` after the `end` copy, declarations `i, done, j, result`.
* **For b085** (not touched, not owned): its bodies are relatives (fx_tr48_trail_place_b085 96.5%, fx_tr48_rings_draw_b085 92.8%, fx_tr48_sparks_place_b085 84.2%, fx_tr48_sparks_draw_b085 93.5%); the same levers (`s32` seeds, `FxPrim1`, `u8` colours, reused count) probably apply.
* Tools (`build/t1/`): `vt.py VARFILE` (apply a dict of text variants to a file, score each with `link1/fsc.py`, restore), `decl.py FILE MOD FN 'l1|l2|..'` (all permutations of contiguous lines), `sbs.py MOD FN` (side-by-side listing), `renum174.py` (rasim renumbering search for one dump), `fz.py` (fuzzy lookup in a report).

## Lane M2 (2026-10-26): the mb trio b035, b096, b151; three bodies from linking

No module linked: each of b035, b096, b151 is down to `fx_mb_place` (6 words), `fx_mb_draw` (15 register words) and `fx_mb_update`
(2 structural words); their `.rodata` was already identical. Fuzzy: 40 functions rose (14 to 100%), 0 dropped (lane start report against the
final one, T1's b084/b119 changes left out).

**Exact, with the lever:**
* **`fx_disc_draw_r1`** (b035, b096, b151): the anonymous padded prim plus `FxProjSlot` is one `FxPrim1 p2` (`&p2.pos` is the
  projected centre; stack offsets right); then the scratch parameter as `void* sv` copied into a typed local declared first
  (`FxDiscDrawR1Scratch* s = sv;`) and `GfxOT* ot` declared last. The dump showed `ot` coloured before the parameter
  `s` (both in the top sweep, `ot` numbered higher); as the first-declared local the copy is numbered above `ot`. Prototype in
  `fxmotes_burst.h` changed to `void* sv`. The FxPrim1 step was also applied to `fx_disc_draw` (b027, b028), `_r2` (z132) and `_n1` (z270,
  z299): they are at the same 6 register words and take the `void*` copy too, which needs their prototypes changed in
  `scr80/fx_scr80_step.inc`, `z132.c` and `fxmotes_burst_multi.h` (not done: outside this lane).
* **`fx_motes128e_place`** (b035, b096, b151) and `_r1` (z270, z299, rebuilt from the base): the frame was 16 bytes too large
  because of one more saved FPR (`f26`), not a stack object. The glow factor is one sum `m = w->size_swing + w->size_wobble * fn(c3) +
  w->size_wobble2 * fn(w->wobble_phase + c3);` (no `n` local: MWCC evaluates the right call first, as the target does), `sin(r)` through the dead
  `f` (`f = fn_800A99F4(r); f = f * m;`, call-first `fmuls`), and the odd-frame scaling as `s->size[i] *= 1.2f;` and
  `s->alpha[i] *= 0.7f;` (variable-first operand order).
* **`fx_orbit64b_place` family**: rebuilt on `fx_orbit64_place`'s exact form (the angle seeds as induction products
  `i * 0x5863 + n * 0x7863`, `f` before `b1`, sums left to right, its declaration order; `Vec off` declared before `cam`), and
  `t28`/`t27` written out at each use (`(t24 % 0x10000)`, `(t24 + t23 % 0x3000)`: the dump wanted the `w` walker copy numbered
  between `t27` and `i`, i.e. `t27`/`t28` as frontend temps above it). Exact: `_r3` (b035, b096, b151), `_r4` (z132), `_r5` (z270,
  z299; with `s->pts[i][k] = pt;` before the size store); `fx_orbit64b_place` (b032, b034, b092, b170, b171), `_r1` (b023) and `_r2`
  (b027, b028) differ only in three to five pool displacements (those modules' pools are not identical yet; the old bodies had
  the same `data_check` result).

**Closer:** `fx_mb_draw` 138 -> 15 words (also rebuilt into `_r2`/`_r3`), `fx_mb_update` 47 -> 3, `fx_mb_place` 8 -> 6; levers and
what is left in each `hard-functions.md` row. The strongest lead is `fx_mb_draw`: with the colour bytes in a `GXColor c` the
volatile half matches exactly (the target's colour values are early frontend temps), but the callee-saved half rotates.

Tools (`build/cw/worker_tools/m2/` if the copy worked, else the worktree's `build/m2/`): `ana.py MOD FUNC` (runs lane T4's
`t4.py analyse` on a lane dump in `build/m2/dumps/`, objdumps ours and the target itself), `mwdump.py` (lane A1's with
`/tmp/mwdump_m2.o`), `vperm.py` (generic declaration permutations: env `VP_DECL` file, `VP_FIX`), `regen_sib.py BASE OLD SIB...`
(rebuild sibling `_rN` copies whose body equals the old base), `regen_orb.py`, `regen_orb5.py`, `regen_m128.py`, the variant files
`v*.py` for `link_16/v.py` (`build/e16/`).

## Lane M3 (2026-10-26): mb trio, two bodies from linking

**Exact, with the lever:**
* **`fx_mb_place`** (b035, b096, b151): two reused variables. The ramp loop counts with `k`, which later holds the point's angle
  (`k = (i << 16) / 32;`); the ramp's alpha byte goes through `j` (`j = w->shell_col[3];`), which then counts the 16 rings; `ph` is the
  ring's product `ph = j * 0x1435;` at the top of the ring body. Found from the dump: with `j` reused, its loop zero became a split-web
  temp and the backend CSE turned the `ph` induction start into `mr r25,r22` (G3's rule: both values must be temps), leaving only `ang`
  and the zero swapped; `ang` must be a temp created before the zero's split web, which the reuse of the ramp counter gives (the
  colour local `c` as the angle gave the wrong creation order). 25 minutes with `build/m3/vp1.py`-`vp5.py` (role search over ramp
  counter, ramp colour and angle variables).
* **`fx_disc_draw`** (b027, b028), **`_r2`** (z132), **`_n1`** (z270, z299): M2's `fx_disc_draw_r1` lever (scratch parameter as
  `void* sv` copied into a typed local declared first, `GfxOT* ot` declared last); prototypes changed in `scr80/fx_scr80_step.inc`,
  `z132.c` and `fxmotes_burst_multi.h`. 5 minutes.

**Not closed:** `fx_mb_draw` (15 register words) and `fx_mb_update` (2 structural words); what the dump and the probes showed is in their
`hard-functions.md` rows. In short: `fx_mb_draw` needs the three colour values to be frontend CSE temps created at the top of the ring
body (numbered between the `w + r` temps and the second inner loop's walker), which no natural spelling tried gives; `fx_mb_update`
needs a frontend temp holding 0 at the top of the `stage < 0xFFFF` test (a one-pass loop hoists it only while the loop has about five
blocks, and this then-branch has three conditional blocks). `fx_mb_draw_r2`/`_r3` (b027, b028, z132) are unchanged (same body).

Fuzzy: 8 functions rose to 100%, 0 dropped. Scripts: `build/cw/worker_tools/m3/` (variant files `vp*.py` (place), `vd*.py` (draw),
`vu*.py` (update) for `link_16/v.py`; `vshow.py` prints one variant's disassembly; `chk.py MOD:FUNC...`; `disc_apply.py`).

## Lane V2 (2026-10-26): the volley pair linked

**Linked: b128 and b123** (134 of 233). Everything was exact by the end of the lane; order of work and levers:

* **`fx_volley_trail_draw`** (b123, b128, and z094's `_r1`): `vg_trail_draw`'s shape (lane L2): `u8 cr, cg, cb, ca` loaded then
  stored, the angle `a = i * 0x1850 + (i % 3) * 0x850 + spin;` inside the sprite loop after the colour, `n = w->count;` before
  `spin`, `sz` declared before `zb`. 85.30 -> 100 in one round.
* **`fx_orbs3_draw` / `_r1` / `_r2` / `_r3`** (b001, b003, b006, b013, b115, b123, b124, b125, b126, b127, b128): `FxPrim1 proj` as the
  dead prim and the projection slot (`&p2.pos`; the padded prim plus `Vec vp` had `vp` below the prim: the target's hole is the
  prim's colour word), the angle as one sum with no `acc` counter, and in the glow layer the three `FX_DIV` colours computed into
  `cr, cg, cb` first, then the r, g, b stores, alpha, `vc = p2.pos;`, the size (`build/v2/v_orbs3a.py`: 6 of 60 orders exact).
  Exact in b125 and b128, pool-only elsewhere.
* **`fx_pairs128_draw` / `_r1`.. `_r8`** (the same eleven modules): `FxPrim1 dead` projected into, `Vec ends[2]` for the two ends
  (the original stores the second end's copy at its own slot and never reads it: a plain `Vec cur` is dropped), `Vec out[4]`
  declared before `dead` (both 64-class: reverse declaration order), and the uv floats declared `v1, u1, v0, u0` (statements stay
  `v1, u0, u1, v0`). Exact in all eleven modules.
* **`volley_step.inc`** (`fx_volley_step`, `fx_volley_step_r1`): GC/2.6 and GC/1.1 give other code than GC/1.3.2 for it, so no
  dump. `FxVolleyScratch* sp = &sc;` declared after `sc` and used for `sp->len[i]` and `sp->pos[i]` only (the calls keep `&sc`):
  the target computes `addi r24,r1,268` before the first call and copies it into the third loop's IV (`mr r10,r24`). The spark and
  orb counts are one variable `n` (`n = 0` at the top, `if (n == 0x80) fin = 1; n = 0;` before the orbs): the second web is a
  temporary (the fx_s80b_step lever); declarations `i, j, fin, n`; the in-fx_volley_aim `Vec`s declared `d, a, b`
  (stack offsets); `w->prog_m[i] += w->acc_m * w->frame + w->rate_m;` (and `_o`).
* **`_unresolved`** (both): the start's twelve (b128) / six (b123) `fn_800ACEB0` calls and their two `effect_get_arg_*` values are a
  `static inline` helper (`fx_b128_attach_points`, `fx_b123_attach_points`). Evidence: the dump shows MWCC coalescing the arg_b
  result copy into the variable only in the frame part (where the variable is the split second web, a temporary), and the target
  does the opposite, so the start's values are temporaries: an inline helper's locals. b123's camera shake: the x and z offsets
  are `0.0f * fn_800A99F4(f << 13)` and `0.0f * fn_800A99F4(frame * 0x3000 + 0x4000)` (MWCC folds the product to 0, keeps the call:
  the target loads 0.0 right after the first call and copies it after the third). Declarations `f, i, t0, t1, ret` in both.
* **b123 `.rodata`**: `surge/fx_surge_init_dead.inc` after the pool prefix (b129/b132's stand-in), the uncalled library start
  `volley/fx_volley_init.inc` (b128's start) right before `fx_volley_step_r1`, and the module's own starts `fx_surge_init_p2`,
  `fx_volley_init_p1` after `_unresolved` (prototypes after the `.init` pragma). Then the pool is identical; all functions were
  exact without further edits. b128's `.rodata` was already identical.
* **z094 `fx_volley_place_r1`**: S1's `fx_volley_place` body (exact).

Leads (other lanes' files): z094's `fx_vk_orbs_draw` (91.6) and `fx_vk_pairs_draw` look like the orbs3/pairs128 draws (try
`FxPrim1`, `Vec pp[2]`); the chain modules (b001, b003, b006, b013, b127) and the duet trio (b115, b124, b126) are now down to their
own bodies (chain draw/init, grid4x96 draw, duet place/draws).

Tools (`build/cw/worker_tools/v2/`): `vr.py VARFILE [--apply NAME]` (variant runner over an edited file, scores with link1's
`fsc.py`), `tdis.py MOD FUNC [ours] [--stack]` (listing or stack-offset census), `rodump.py MOD [ours]` (pool words with floats),
`bodycmp.py`, `rebody.py SRC DST [old=new]` (copy one body over another keeping the header), `fz.py OLD NEW` (fuzzy drops and
rises), the `v_*.py` variant files.

## Lane Z1 (2026-10-26): z094 linked

**Linked: z094** (135 of 233). `.rodata` was identical from the start; six bodies were not exact:

* **`fx_vk_orbs_draw`** (91.59 -> 100): `fx_orbs3_draw`'s levers (`FxPrim1 proj` as the dead prim and the projection slot for both
  projections, the angle `i * 0x1850 + (i % 3) * 0x850 + base` with no `acc` counter), plus `s32 cur = w->cur;` read right after
  `fn_800A1998()` and `w->mtx[cur]` written at both `math_world_to_view` calls: with `MtxPtr mtx = w->mtx[w->cur];` the row
  address (`cur * 48 + 0x1FE4`) was computed in the prologue; the target loads `cur` early and computes the address in the loop
  preheader. The glow layer: colours into `cr, cg, cb`, then `q3.color.a`, the r/g/b stores, `vc`, the size
  (`build/z1/v_orbs1.py`, 3 of 33 orders exact; the alpha store comes before r/g/b here, unlike orbs3).
* **`fx_vk_pairs_draw`** (98.28 -> 100): `fx_pairs128_draw`'s text (`FxPrim1 dead` projected into, `Vec seg_view[2]`, `corners` before `dead`,
  uv floats declared `v1, u1, v0, u0`) with `s32 tc = w->cur;` declared first and `w->mtx[tc]` at the calls.
* **`fx_vk_motes_place`** (98.47 -> 100): `pt_xz2 = out_k * pt_xz;` right after the size store (the target computes it before the mote's x call).
* **`fx_vk_pairs_place`** (99.64 -> 100): `fx_volley_sparks_place`'s `radius = fn_800A99F4(p); radius = radius * grow;` (call-first product) and the seed
  steps `c, a, b`.
* **`fx_vk_step`** (97.67 -> 100; GC/2.6 differs here, no dump): `volley_step`'s levers (`FxVkScratch* sp = &sc;` for `sp->len[i]` and
  `sp->pos[i]` only, one count `n` for the pairs and the motes, `w->prog2[i] += w->step2 * w->frame + w->rate2;`, aim `Vec`s `d, a,
  b`), the parameter typed `FxWaveCtl* ctl` (an `FxSlfCtl* sctl` parameter with a `FxWaveCtl* ctl = (FxWaveCtl*)sctl;` copy put
  the copy first in the colouring; `nb` is read as `((FxSlfCtl*)ctl)->nb`), and `n` declared before `fin`.
* **`_unresolved`** (95.80 -> 100): a fresh `j` for the first frame-0 loop (`ctl->b[j]`, `w->bpos[j]`) removes the structural words
  (the `mr` IV start of the hit loop). The dump then showed the controller, work and `cmd` coloured before the loop temps: the
  third loop's induction temps (`&w->hit[i]`, `&w->pos[i]`, the counter) were pushed in sweep 1 with 27-28 neighbours, and
  `rasim.py --what ghost:r45,r44,r40` (one more neighbour for all three) gave the target colouring. Passing `arg` itself to the
  callees (`fx_vk_init(arg, ...)`, `fx_collect_targets_2_z094(arg, ...)`, `fx_vk_step(arg, cmd, w)`) keeps the parameter live beside
  its typed copy `ctl`: the coalesced copy is that neighbour. `fx_vk_step(arg, ...)` alone is enough; `_unresolved` keeps `void*
  arg` with `FxSlfCtl* ctl = (FxSlfCtl*)arg;` declared before `w` (as a typed parameter the order of ctl, w, cmd is wrong).

Tools (`build/cw/worker_tools/z1/`): the `v_*.py` variant files for V2's `vr.py`, `mwdump.py`/`ana.py` (M2's, writing
`/tmp/mwdump_z1.o` and `build/z1/`).

## Lane D1 (2026-10-26): the duet trio linked (b115, b124, b126)

All three modules are exact and linked (.init pragma only; they have no `.data`).

* **`.rodata` (all three, one fix):** the block `8, 24, 2, 15, 2.5, 0.2, 12, 3, 1.5, 10, 6, 1.15, 4, 48, 128, 64, 32, 20` that
  follows the pool prefix is identical in the three modules although their starts use other values (b126's start has no 8.0,
  b115's needs 5.0): it is the literal sequence of an uncalled library start. `duet/fx_duet_init_lib.inc` (duet_init.inc with
  strip width 12.0 and length factor 3.0, the two literals no surviving function reads; the rest b124's) sits where each module's
  own start was, and the own start (`fx_duet_init`, `_p1`, `_p2`) moves after `_unresolved` (prototype after the `.init` pragma);
  its new literals (5.0 in b115/b126) land at the pool's end as in the target. `duet_init.inc` now `#undef`s its macros. Every
  `no register words` function of the three (inits, `fx_pairs128_place_r2`, `fx_orbs3_draw_r2`, `fx_strip_quad`) went exact with it.
* **`fx_duet_place`:** `i` declared last (the diagnosis: numbered below `q`), the progress read twice (`q = w->hit[i] - 0x4000;
  p = w->hit[i];`, the target clamps the loaded copy), and the dip in a local computed before the position stores and negated at
  the store (`z = w->arc_h * fn_800A99F4(p * 2); x = 0; y = ...; sc->pos[i].z = -z;`: the target calls sin before the x/y stores
  and negates in place).
* **`fx_duet_motes_draw` / `fx_duet_streaks_draw`:** `ot = fn_800A1998();` and `n = w->count;` before the spin product, `sin_a`
  declared before `sz` (both diagnoses: numbered earlier); in the motes draw the angle `j * 0x1850 + (j % 3) * 0x850 + spin`
  (the frontend turns `(IV + X) + spin` into the target's `IV + (X + spin)`; the other orders reassociate differently and
  `(j % 3) * 0x850` written first swaps the counter and IV registers) and `u8 cr, cg, cb, ca` loaded first, stored after.
* **`duet_step.inc`:** V2's volley levers (`FxDuetScratch* sp = &sc;` for `sp->len[i]`/`sp->pos[i]`, aim `Vec path, from, to`, `+=`
  progress updates) and one count `done` for the motes, sparks and orbs (`li r6,0; mr r7,r6`: the later counts are temps).
  GC/2.6 gives other code than GC/1.3.2 here (no dump), not needed.
* **`_unresolved` (each module):** the start ends with `return 0;` (behaviour fix: the coverage C ran a first frame on the start
  call, advancing the frame counter), its attachment points are a `static inline fx_bNNN_attach_points()` helper (b123/b128
  pattern), the camera's x/z offsets are `dx = 0.0f * fn_800A99F4(f << 13)` / `dz = 0.0f * fn_800A99F4(frame * 0x3000 + 0x4000)`
  as in b123, and `f` is declared before `t0, t1, ret`.

Diagnoses: all held (the `i` / `sn` renumbering edits were cheap, about 5 min each); place about 10 min, motes draw about 35 min
(angle association), streaks 5 min, step 10 min, `_unresolved` 10 min, `.rodata` 20 min. Tools in `build/cw/worker_tools/d1x/`
(`sc.py` objdiff with `functionRelocDiffs=none` = report values, `vr.py` variant runner that follows one wrapper include,
`pown.py` pool owners with anchor tracking, `dd.py` listing diff, `fz.py`, the `v_*.py` variant files).
## Lane C1 (2026-10-26): chain modules

The chain family (b001, b003, b006, b013, b127, and the shared bodies in b125/z034) is down to one function per module
(`fx_chain_init*` 13 register words, `fx_chain8_init*` 5 words); `.rodata` identical in all five. Behaviour fixes: `fx_chain_draw`
layer 1 alphas `k`/`k + 1`; `fx_chain_draw_r1`/`_r2` 16-step fans and rings (were 8). Details in `docs/matching-log.md` "Lane C1".
To link once the inits match: `.init` pragma before the prolog include, the module's own orb start (and in b006/b013 the chain start)
declared after the pragma, writable colours if any (none seen), then `linkmod.py`.

## Lane C2 (2026-10-26): chain starts, b001 b003 b006 b013 b127 linked

`fx_chain_init` (+`_p1`, `_p2`; also b125) and `fx_chain8_init` (+`_p1`) exact through split webs (which variable
holds a start or colour value decides which loop counters are temps and their numbering; `docs/matching-notes.md`
section 4, "Split webs"). The five chain modules are linked (143 of 233). Details in `docs/matching-log.md` "Lane C2".

## Lane S2 (2026-10-26): fx_bolts_step, fx_mb_draw, fx_mb_update under the split-web rule (not closed)

No change to the sources. Findings in `hard-functions.md` (the three rows) and `matching-log.md` "Lane S2": split webs are
created after every loop and CSE temp, so they cannot lift a counter or colour above those; the rule does apply to the
locals of an inline helper (a probe gave `fx_bolts_step`'s target registers), but the draw helper has no natural int
value before its inner loop, and the inline size limit keeps the helper from starting earlier. `fx_bolts_step` proposed
retired again.

## Lane B2 (2026-10-26): b085 and b110 linked

b085 (the local-body relative of b084/b119) and b110 (burst family P2 + Q) are exact and linked (145 of 233). Levers per
function in `docs/matching-log.md` "Lane B2". In the family the Q bodies (`fx_burst_q_init`, `_update`, `_rings_draw`,
`_pairs_draw`), `fx_rings12_place` and `fx_pairs192_place` are exact in b110 and b147 and pool-only in b091/b093; b147 is
left with `fx_burst_p_update`, `fx_burst_p_place`, `fx_burst_p_draw` and `fx_dual256_init_p3`. b085 needed no stand-in
(`_unresolved` after the bodies made its `.rodata` identical).

## Lane K1 (2026-10-26): b125 and z034

`.rodata` identical in both through uncalled library bodies at their pool places (z034: `fx_chain8_init_p1` as
`fx_chain8_init_lib` at the pool head; b125: `fx_dual128_init_p1` as `fx_dual128_init_lib` plus `fx_orbs_place_b` after
`fx_grid4x96_draw`, and `fx_orbit64_place` + `fx_orbit64_draw` after `fx_ch125_init`). 18 functions exact (log:
`matching-log.md` "Lane K1"); each module one function short: `fx_sphere32_place` (3 scheduling words) and
`fx_kuri_fade_place` (4 structural words, the shared `fx_slf_halo_place` shape). Prototype change: `fx_kuri_step` takes
`struct FxWaveCtl*` (`fxkuriboh.h`). New inline helper `fx_b125_attach_points` (b125.c, as b128's).

## Lane G1x (2026-10-26): the God-summon effects b177-b179

**b178 linked** (144 of 233 linked in this lane's report; all ten functions exact). b179 has three more exact
functions and two much closer; b177 was not touched. Details and levers: `matching-log.md` "Lane G1x"; rows in
`hard-functions.md` (b179 `fx_b179_shell_place`, `fx_sphere32_place_r1`, `fx_b179_rays_draw`/`fx_b179_glow_draw` with the b179 `.rodata` plan, b177,
and the two new b178 stand-ins).

* New files: `src/effect/lib/slifer_summon/fx_b178_orbit_dead.inc`, `fx_b178_field_dead.inc` (stand-ins, fakematch class).
* `fx_b178_attach_points` / `fx_b179_attach_points`: inline helpers for the start's attachment points (V2 precedent).
* Shared files changed: `ring/fx_sphere32_place_r1.inc` and `funnel/fx_orbit64_draw_n1.inc` (only includer b179 / b178; the
  latter unchanged, exact by layout).
* b179 `.rodata` identical: stand-ins `fn_162_orbit_dead_a`/`_b` (unsigned conversion constant, -320, 0.03125), the uncalled
  library bodies `funnel/fx_orbit64_place.inc` and `fx_orbit64_draw.inc` (the 64 orbit streams the start fills; 1792, 336,
  1536, 0.3, 1/128), and `fn_162_glow_dead` (a zero `Vec` template before `fx_b179_glow_draw`'s 320). b179 is now blocked only by
  `fx_b179_shell_place` (9 register words), `fx_sphere32_place_r1` (one copy short), `fx_b179_rays_draw` and `fx_b179_glow_draw` (frame/stack).

## Lane X2 (2026-10-26): the burst modules b091, b093, b147 linked

All three exact and linked (149 of 233). `fx_burst_p_update`, `fx_burst_p_place`, `fx_burst_p_draw` exact (log:
`matching-log.md` "Lane X2"): per-mote angle seeds that restart at 0 per line are induction products of the mote
counter, not named counters. New stand-in `burst/fx_burst_dead.inc` (0.3, 1.5); `burst_unresolved.inc` declares the
unused template locals; b091/b093 include the library starts uncalled at b147's positions and compile their own starts
in `.init` after `_unresolved`.

## Lane X1 (2026-10-26): b125, z034, b179 linked

All three fully exact and linked (149 of 233 linked). Shapes: `fx_sphere32_place`/`_r1` with the first seed as the IV of
`ca + i * 0x7682` (`ca` loaded with the frame first, so the product is a second web); `fx_kuri_fade_place` and
`fx_slf_halo_place` with `grown_x = half_w; grown_y = half_h;` after the clamp and `grown_y += grow_by; grown_x += grow_by;` (z163/z181 halo now pool-only); b179's rays
draw = b125's `fx_ch125_rays_draw` body; b179's glow draw on `fx_flare_draw`'s levers plus corners copied from the stack copy `cen_view`.
Header change: `fx_kuri_init`'s prototype left `fxkuriboh.h` (declared in z034.c after the `.init` pragma). Log: `matching-log.md`
"Lane X1".

## Lane X3 (2026-10-26): mz family and orbit-and-sphere bodies

Seven bodies exact (`fx_mz_place`, `fx_mz_init`, `fx_osb_update`, `fx_osb_init`, `fx_orbit24_place`, `fx_orbit16_place`,
`fx_orbit16_draw`), no module linked (details and levers in `docs/matching-log.md`, "Lane X3"). Prototype changes in
`include/effect/lib/fxmotes_burst_multi.h`: `fx_mz_update(void* arg, s32 unused, FxMzWork* w)`. z270 `.rodata` stays identical; z257's
copies of the osb/orbit bodies differ only in pool displacements (its `.rodata` is 89%). Leads: `fx_orbit24_place_r1`
(z269) should take `fx_orbit24_place`'s form; `fx_osb17_init` (z269) probably wants `int i` like `fx_osb_init`.

## Lane S3 (2026-10-26): the spray family (b004, b005, b016, b088, b122)

Not linked: each module still needs `fx_spray_b_place10` and `fx_spray_b_draw10` (`hard-functions.md` "spray"); every
other body is exact or pool-only and `.rodata` is identical in all five (log: `matching-log.md` "Lane S3"). New
stand-ins `spray/fx_spray_dead_a.inc`, `fx_spray_dead_b.inc` (literals of two stripped starts); `spray_unresolved.inc`
declares the module starts and the unused template locals, and the modules include their starts after it. To link a
module once the two bodies are exact: `linkmod.py MOD --pragma --config --matching` (the starts go into `.init` with
`_unresolved`; no writable colours in this family).
