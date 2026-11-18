# Effect module library (shared bodies)

The 233 effect REL modules hold 3,997 functions but only 1,528 distinct bodies (`tools/module_bodies.py`); about a third of the
bodies occur in two or more modules and cover most instances. Each shared body is written once, in `src/effect/lib/`, and
included by every module that has it. This page describes the layout, the registry, the workflow, what the bodies show about the
compiler, and where each family lives. The levers for matching a body, the accepted constructs and the PC-build hazards are in
`docs/effect-notes.md`; the module format (slicing, protocol, imports) in `docs/rel-modules.md`; what the effects draw in
`docs/game-engine.md` 4.4.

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
2. Read the asm and write the C into
   `src/effect/lib/<group>/<name>.inc`; add its types and prototype to `include/effect/lib/fxlib.h`.
3. Register it (`effect_names.txt`), `--apply-names`, `--sync`.
4. `ninja build/GYFEA4/src/effect/<m>.o` and compare with the target object (`build/GYFEA4/<m>/obj/effect/<m>.o`).
5. `ninja`; `python tools/equiv_check.py --unit <m>` (modules are covered: unit names `<m>/effect/<m>`)
   must show no WARN for the new function; fix the C if it does.

Read the target code in `build/GYFEA4/<m>/asm/effect/<m>.s` (the split assembly, generated by `ninja`, never committed) and
draft with m2c. A one-module compile takes well under a second, so variant scripts that rewrite a body's text and score each
compile against the target object are the usual way to search declaration orders, loop forms and counter roles.

## What the bodies showed about the compiler

- **Inline mode: `cflags_effect` uses `-inline noauto`** (see "Inline mode" below). Only functions declared `inline` are inlined, the rest stay real functions with a `bl`. The evidence for
  inlining at all: a "find a free slot" helper (`for (i = 0; i < n; i++) if (p[i].life == 0) return i; return -1;`)
  leaves its early exit jumping past the `li r3, -1` and the caller tests `extsh.` on the shared result register; a
  bool helper materialises its result (`li r0,1 ... li r0,0; cmpwi r0,0`); `fn_800A2B58` (atan2 with the x == 0
  case) and libc's `extern inline sqrtf` (`frsqrte` plus three Newton steps) appear inlined. The shared helpers are
  `static inline` in `fxlib.h` (`fx_find_free_*`, `fx_type_hidden`, `fx_atan2`, `fx_sqrtf`). With `-inline off` none
  of this can be produced; with `auto` the big draw bodies are inlined into their callers too (the original keeps a
  `bl fx_strip_quad`), so every other function must not be marked `inline`.
- **Source order: library bodies first, then `_prolog`, `_epilog`, `_unresolved`** ("Source order" below).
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
  instructions with the pool displacements masked, and expect the pool layout to come out when the
  whole module is in C.
- **Local aggregate templates** (`GfxUV t[4] = {...}`, `GXColor c = {0}`, `f32 tab[15][4] = {...}`) are copied from
  `.rodata` at the declaration; the position of the declaration (function scope or nested block) decides where
  the copy happens, and a template that is never indexed by a variable is read in place. A `static const` at file
  scope gets its own base register instead and costs one register; the original never used one.
- **`int == 0xFFFF`** compiles to `addis r0, r3, 0; cmplwi r0, 0xffff`; `x % 2 != 0` on an `int` is the
  `srwi/clrlwi/xor/subf.` sequence the modules use for "odd frame".
- **`x * 0.0f` and `x * 1.0f` are folded** when the operand is a literal; where the original keeps the multiply the
  factors came from variables (`fx_disc33_place` keeps them with `f32 zero = 0.0f; f32 one = 1.0f;` locals).

### Inline mode

`cflags_effect` is `-inline noauto`: only functions declared `inline` are inlined, the rest stay real functions with a `bl`, and
functions keep forward emission and forward pool order. The original keeps a real `bl` to the module's own `fx_strip_quad`,
which `-inline auto` inlines into every caller (the draw bodies then differ by hundreds of words). `-inline deferred` keeps the
call too but reverses function and pool order, and b039's `.rodata` no longer matches under it whatever the source order; `noauto`
gives the same code with the forward layout, so the original modules were built single-pass `noauto`, unlike the game code's
`deferred` units. Under `noauto` MWCC inlines an `inline` function only below a size limit, so a body that looks like an inlined
helper with a constant argument (a per-call copy of `s`, a constant `first`: `fx_scrband_draw`, `fx_wave_table_draw`) cannot be
written as one; the real shape is a one-pass loop over two-dimensional ring arrays (`docs/effect-notes.md` section 4).

### Source order

The linker puts the three entry points first in `.text`, but the compiler saw the library bodies before them: the literal pool
is in definition order (library bodies in ascending address order, `_unresolved` last). Forward emission (`auto`/`noauto`) keeps
the definition order in `.text`, so our objects have the bodies first and the entry points last; objdiff compares by symbol, so
only the pool order matters for the match, and a linked module puts the entry points into `.init` ("Entry points in .init").
In toy compiles `off` and `auto` emit and pool in definition order, `deferred` emits and pools in reverse order, `deferred,auto`
emits in reverse order but pools the callees an inline candidate asks for first, and `static inline` bodies are emitted after the
global functions in an order of their own; none gives "entry points first, pool bodies first" by itself. `module_bodies.py --init`
writes the sources in this order. The module's own start state is the usual exception: it is defined after `_unresolved`
("Swirl family pool and polishing").

### Inline helpers

Some blocks of the bodies only come out as `static inline` helpers, because an inlined helper's locals are numbered and
coloured as their own class (`docs/matching-notes.md` section 4, "Inline helpers"):
- **Start helpers.** A start that reads `effect_get_arg_c()`/`_b()` and sets attachment points keeps both getter results in fresh
  registers (the second in the dead work pointer's register) only through an inlined helper; no locals of `_unresolved` give that.
  `fx_set_target_joints(va, vb)` (swirl family), `fx_set_target_joints2`/`3` (two or three slots, chain modules) and `_4` (b015)
  are in `fxlib.h`. Raw `battle_model_set_attach_joint` start blocks are these helpers.
- **Joint positions** of the three-joint starts are one array `Vec pt[3]`: the target keeps `&pt[1]` and `&pt[2]` in callee-saved
  registers (an element address is a CSE'd expression) and recomputes `&pt[0]`.
- **Free-slot searches** (`fx_find_free_*`, all `for (; i < n; p++, i++)`): the early exit jumps past the `li r3, -1` and the caller
  tests `extsh.` on the shared result register. A bool helper materialises its result (`li r0,1 ... li r0,0; cmpwi r0,0`).
- **Other helpers** with their evidence are listed in `docs/effect-notes.md` section 5 (camera shake `fx_cam_shake_step`, light
  `fx_light_step`, flare `fx_flare_step`, noise fill, pool steps such as `afterimage_step.inc`).

### Float literals are pooled when a function is compiled

Templates are created when a declaration is parsed. Literals in dead branches or in an uncalled `static inline` helper create
nothing, but the initialiser template of a local aggregate is created at parse time even when the local is unused and gets no
code. So an unused initialised local leaves its template in the pool (the pool-prefix family's tail below), and a stand-in that
must put a literal before a template needs two functions. A product with a reciprocal constant inside a loop pools its literal
where the hoisted invariant lands; the division form keeps source order.

### Prims, pools and small idioms

- **Free-slot pools:** sprites 0x28 bytes (`FxSprite`), rings 0x58 (`FxRing`), strips 0x38, beams 0x44, discs 0x40. Each entry starts
  with `life, delay, life_max, flags`; the per-frame tick is the inline `if (life == 0) 0; else if (delay) delay--, 0; else life--, 1`.
- **Prim on the stack:** `flags` first, then `count_m1`, `tag`, `tex_layers`, `vtx_prog` (a `u64` constant, high word first), `next`;
  one local struct per prim shape (`FxQuad` per-vertex colour 0x70, `FxQuad1C` single colour 0x70, `FxQuadT` with a texture block
  0x78, `FxTri` 0x48, `FxQuadCP` 0x58). The header's `tag` is the record size; the fields use the `GFX_PRIM_*` constants of
  `include/game/gxstate.h`. Store `tag` before `count_m1`; fans copy `v[0]` first, four-vertex draws copy all four then modify.
- **Counted loops:** a loop that CodeWarrior unrolls by 8 into a `ctr` loop with no entry guard needs an unsigned counter and the
  multiply in unsigned arithmetic (`u32 u; for (u = 0; u < 128; u++) w->p[u] = ((s32)(u * -0x4000)) / 128;`); a signed `i` adds a
  guard. Some loops want `int` instead (`fx_motes256_init_p3`): try both.
- `fabs` of a product converted to `f32` only after a later call: keep the result in an `f64` local (`f64 fa = __fabs(...)`).
- An early result idiom: `ret = w->tex ? 0 : 5;` right after the texture load gives the trail inits' `neg/or/srawi/andc` before
  the loop; `return fx_tex_status(w->tex);` gives the `mr r3, rX` return of the others.
- One-short corner arrays: `fx_loops_step` and `fx_twists_step` declare `Vec c[3]` and write `c[3]`; the fourth corner lands on a
  dead `Mtx` beside it (the frame only fits that way). Kept under `#ifndef TARGET_PC` with a real `Vec c[4]` on PC.

## The common `.rodata` prefix (fakematch)

157 of the 233 modules start `.rodata` with the same 0x50 bytes (pi, 32768.0, the int-to-float double, 633.0,
640.0, 480.0, 0.0, pi/2, -pi/2, 0.5, 100.0, 0.5 and 3.0 as doubles, 1.0, 0.25, -633.0, 0.15) that none of the
remaining code loads: literals of library functions the linker dropped. `src/effect/lib/pool_prefix.inc` holds four
unreferenced `static` stand-in functions that load them in that order (the module sources of the 157 modules include it
first; `module_bodies.py --init` knows which). Checked against b002: the first 0x50 bytes of our `.rodata` are identical
to the original's. The live library bodies of a module reuse these entries. Listed in `docs/hard-functions.md` "Fakematches".

Modules that carry the texture atlas (b039 and its family) have another head instead: the atlas table, 0x40
bytes of zeros, then the shared constants of dead library functions up to the first live body (0.0, the 0.5/3.0
doubles of `sqrtf`, +-pi/2, 2.0, 3.0, 1.0, the conversion double, 200.0, 100.0, 180.0, pi).
`src/effect/lib/pool_head_a.inc` (two `static` stand-ins) reproduces them; checked on b039: `.rodata` identical,
`tools/data_check.py --modules --unit b039` clean.

### The pool-prefix family's tail

The 0x1C-byte block `00FF00FF 0 0 0 0 0.1 0` near the end of the pool is three initialiser templates: `GXColor {0, 0xFF, 0, 0xFF}`,
`Vec {0, 0, 0}`, `Vec {0, 0.1, 0}`, unused locals at the top of `_unresolved` (created at parse time, so before `_unresolved`'s own
literals such as 65536.0). It is in all 157 pool-prefix modules and in none of the `pool_head_a` ones, with any epilog, so it
belongs to the family's `_unresolved` skeleton, not to a library body. Whether the three locals sat in `_unresolved` or in
`_prolog`/`_epilog` (also parsed just before) cannot be told; the sources put them in `_unresolved` as plain unused locals with a
comment (`GXColor col`, `Vec pos`, `Vec up`), and every `_unresolved` template of the family carries them. A family template that
lacks them leaves the whole family's pool 0x1C short. Some modules have own literals between the templates and the end
(a module's own start, below).

### Swirl family pool and polishing

**The module's own start state is compiled after `_unresolved`.** In every swirl module (b037, b114, b116, b117, b118, b140, b142)
the literals only the init uses end the pool, after `_unresolved`'s, and the run right after the common prefix is the same in all
of them (30, 2.5, 10, 6, 15, 4, 2, 5, 24, 16, 48, 32, 20, 8; b117: 30, 2.5, 10, 8, 6, ...) whichever init variant the module has,
with values no init of that module uses. So the original module defined its tuned start state at the bottom (after the entry
points), and the early run is a library default start state that nothing calls and the linker stripped:
`lib/swirl/fx_swirl_init_dead.inc` is its stand-in, included at the init's old place, and the module's own init is included at
the end of the module source. In `.text` the original puts such an init right after `_unresolved`: a body at `_unresolved`'s end
address is the sign of this pattern in other modules too (orb, chain, duet, dual128 starts). Where the library's start is a real
body, the uncalled copy is included at its pool place under another name instead of a `_dead` stand-in (`docs/effect-notes.md`
section 5).

## Linking a module

The steps are in `docs/effect-notes.md` section 1. The facts behind them:

### Entry points in .init

All 233 retail RELs have `_prolog` at 0, `_epilog` at 4 and `_unresolved` next, while the literal pool has the library's literals
first and `_unresolved`'s last. Compiling the entry points into `.init` gives both: a linked module has
`#pragma section code_type ".init"` (under `__MWERKS__`) before the prolog include, and its `config.yml` entry has
`ldscript_template: config/GYFEA4/module_init.lcf` (`.text` = `*(.init) *(.text)`). The REL is then byte-identical. Only in linked
modules: in an unlinked module the pragma hides the entry points from objdiff (fuzzy 0), and a global pragma drops every module
function from the comparison.

### Writable colour statics

A `const` static's load is moved above the field stores before it; the retail spawn blocks load each colour right after the store
before it, so their colour statics were writable (`static GXColor c = {...}`) yet in `.rodata`. The modules linked with this form
carry `#pragma section data_type ".rodata" ".rodata"` after the `fxlib.h` include (or right before `_unresolved`, when a library
body above it has its own jump tables or writable statics that must stay in `.data`). The pragma also sends uninitialised statics
to `.rodata`, so a module `.bss` pointer is defined before it. A switch's jump table goes with its function into the current data
section, so no placement splits it from the same function's statics. Newer links use C99 compound literals at the use instead
(`docs/effect-notes.md` section 1): an anonymous `.rodata` object per literal, treated as writable, no pragma.

### Swirl modules linked

The module init (`fx_swirl_init`, `_p1`, `_p2`, `_p3`) is defined after `_unresolved` and must be in `.init` too, but a `static`
function stays in the section that was current at its first declaration: with its prototype in `fxlib.h` (before the pragma) the
init went to the end of `.text`. The prototypes of such starts are in the module sources, after the pragma. In b118 the retail
`.text` has `fx_swirl2_init` (rate 0x200) right after `fx_swirl_init_p3`, defined after `_unresolved` like the module inits, while
its new literals (3.0, 128.0) sit before `_unresolved`'s templates: the second swirl library's start state with rate 0x300 (b117's
`fx_swirl2_init_p1`) was in b118's source at the old place, unused and stripped, and b118's own variant is defined after
`fx_swirl_init_p3`. b117 is the same with rate 0x300 against its own start. (A `static inline` start is inlined into
`_unresolved`; a definition before `_unresolved` puts its code before `_prolog` or `_unresolved`.)

## Stack holes

**The original's locals are bigger than ours, and MWCC GC/1.3.2 orders stack slots by size class.** No construct leaves an unused
slot behind: every hole is the unused part of a real object (an array declared longer than the code uses, or a record around the
used `Vec`).

- **Slot order rule (GC/1.3.2):** address-taken locals are sorted ascending by their size rounded up to a power of two (4, 8, 16,
  32, 64, 128...), equal keys in reverse declaration order (last declared lowest); block-scope locals and the locals of inlined
  helpers count as declared after the function-scope ones (inline expansions after blocks, a later expansion lower, a call inside
  another inline helper expanded after the caller's direct calls). So `Vec` (12) and `f32 x[4]` (16) share a class, `Vec[4]`
  (48), `Mtx` (48) and `Vec[5]` (60) share the 64 class, `FxTri` (72) and `FxQuadCP` (88) the 128 class. GC/1.1 to 1.2.5n do not
  sort (pure reverse declaration order).
- **Read the original's sizes from its order.** An object in another class than its declared size allows, or a gap after an
  object, gives the original's size. Example `fx_beams_step`: `depth` sits between the `Vec`s and `corner` instead of at sp+8 with
  the 4-byte objects, so it is in the 16 class, and the next object starts 12 bytes later: `f32 depth[3]`.

| Kind | How to recognise it | Construct | Examples |
|---|---|---|---|
| Depth array | The `f32*` passed as the 4th argument of the prim projection (`math_prim_to_view`) sits in the 16 class and is followed by 4-12 unused bytes; only `depth[0]` is read | `f32 depth[N];`, N = 3 for a triangle (`FxTri`), 4 for a quad; `f32 depth[2]` for an 8-byte slot | `fx_beams_step` [3], `fx_discs_step`, `fx_debris_step`, `fx_tails2_step` [4], `fx_model8_draw` [2] |
| Projected-point record | The `Vec*` out of the point projection (`math_world_to_view`) has 4 unused bytes before and 4-8 after it (32 class, above a 16-byte prim), and the original keeps `&point` in a callee-saved register | `FxProjSlot vp;` (`fxlib.h`), pass `&vp.pos` (`FxProjSlot24` in the flare) | `fx_sprites64_draw`, `fx_grid24_draw`, `fx_halo33_draw`, about 120 point draws |
| Dead one-vertex prim | A 40-byte object (64 class) next to the projected point, its header tag 0x28 | `FxPrim1 dead;`: the projected point is its vertex position (`&dead.pos`); try it first wherever `GfxPrim dead` plus `FxProjSlot` or a padded prim appears | `fx_scr9_draw`, `fx_orbs256_draw`, `fx_sparks128_draw`, `fx_part_draw`, `fx_rite_l_draw`, `fx_trails_draw` |
| Longer corner array | A 12-byte gap right above the corner array (between it and the next `Mtx`, all in the 64 class) | `Vec corner[5];` with four used | `fx_discs_step` |
| Separate small objects | The original keeps the four atlas UVs lowest of all (8 class) where `GfxUV uv[4]` would sit in the 32 class | four `GfxUV` locals | `fx_tails2_step`, `fx_debris_step` |
| Function-scope temp | One `switch` case's swap temp sits above `depth` (function scope), the other cases' temps below it (blocks) | declare that temp at function scope | `fx_debris_step` case 1 |
| Strip-draw pairs with one half used | 4 bytes after the depth and 12 after the projected point in a draw with one projection per point | `f32 zr[2]` (8 class), `Vec pv[2]` (32 class), plus `FxPrim1 dead` | b022 `fx_b022_ring_draw` |

Method: print the original's stack offsets and map every `addi rX,r1,K` to the object whose call it feeds; give each object its
class and check the original's order against the rule; apply the construct, then fix the declaration order inside each class
until every offset agrees, and only then look at registers. Some short frames are not holes but register pressure (the original
saves more callee-saved registers: `fx_helix64b_place`, `fx_funnel_helix2`).

## Findings of the twelfth C run: division by a variable

`a / n` and `a % n` with a variable divisor compile to `divw` (plus `mullw`/`subf` for the remainder), which does not trap on the
Gekko: for `n == 0` (and `INT_MIN / -1`) the quotient is -1 for a negative dividend and 0 otherwise, so the remainder of a
non-negative dividend is the dividend. On x64 `idiv` traps. `FX_DIV(a, n)` / `FX_MOD(a, n)` (`include/effect/lib/fxdiv.h`) are the
plain operators on CodeWarrior (the module objects are byte-identical) and call `fx_div_pc`/`fx_mod_pc` under `TARGET_PC`, which
return the console's values. Use them for every divisor that is not a non-zero constant (constant divisors become
multiplications). Sites include `(rand() >> 4) % n` in the bolt steps (`n` is 0 when a bolt's two ends coincide; the console then
offsets every point by up to about 20 units), `i % w->ncell`-style cell indexes in the swarm, grid, orb64 and motes draws,
`i % fx->joint_count` in b119, and the integer `colour * alpha / max` divisions of the swarm, particle and orb draws. Every
`divw`/`divwu` of an original function must be an `FX_` use in its C. The game code's sites use `GAME_DIV`/`GAME_MOD`
(`include/game/gdiv.h`; verdicts in `docs/game-engine.md` 7.1).

## `fx_sqrtf` and `__frsqrte`

`fx_sqrtf` (`fxlib.h`) is the refined `sqrtf` the original inlines wherever an effect takes a length: `frsqrte` and three Newton
steps, the body of libc's `extern inline sqrtf` with plain literals. `__frsqrte` is a CodeWarrior intrinsic (the instruction),
so CodeWarrior accepts the call without a declaration; a host compiler has no such function in scope, assumes `int __frsqrte()`
and reads the result from the wrong place, so `fx_sqrtf` returned infinity on PC (every aim level, splines NaN). `fxlib.h`
declares `extern f64 __frsqrte(f64 x);`, which leaves the GameCube objects byte-identical, and the PC build refuses undeclared
calls.

## Families

Where the bodies of a family live, the header with their work and scratch types (besides `fxlib.h`, which every body uses), and
the modules that include the folder. `python tools/module_bodies.py --module <m>` lists a module's functions with their body
files; `config/GYFEA4/effect_names.txt` maps every registered body to its file. What each effect draws is in
`docs/game-engine.md` 4.4.

| Folder | Bodies | Header | Modules |
|---|---|---|---|
| `arc/` | 7 | `fxarc.h` | b082 b137 |
| `battleguard/` | 4 | `fxbattleguard.h` | z008 |
| `beam/` | 3 | `fxlib.h` | b014 b039 b041 b044 b047 b049 b050 b053 b055 b056 b057 b058 ... (64) |
| `beam_rings/` | 26 | `fxbeam_rings.h` | b007 b010 b011 b105 b137 |
| `billboard/` | 3 | `fxlib.h` | b000 b001 b002 b003 b004 b005 b006 b007 b008 b010 b011 b013 ... (105) |
| `bolt/` | 6 | `fxlib.h` | b049 b054 b155 b160 z168 z180 |
| `burst/` | 22 | `fxburst.h` | b039 b044 b047 b049 b050 b051 b052 b053 b054 b055 b056 b057 ... (54) |
| `chain_burst/` | 8 | `fxchain_burst.h` | b125 z020 |
| `clock/` | 10 | `fxclock.h` | b019 z010 |
| `common/` | 15 | `fxlib.h` | b000 b001 b002 b003 b004 b005 b006 b007 b008 b009 b010 b011 ... (232) |
| `debris/` | 10 | `fxlib.h` | b014 b039 b041 b044 b047 b049 b050 b051 b052 b053 b054 b055 ... (74) |
| `disc/` | 1 | `fxlib.h` | b014 b039 b041 b044 b047 b049 b050 b051 b052 b053 b054 b055 ... (72) |
| `double_path/` | 5 | `fxdouble_path.h` | z111 |
| `double_path_single/` | 10 | `fxdouble_path_single.h` | b141 b150 |
| `duet/` | 13 | `fxduet.h` | b115 b124 b126 |
| `flame_swordsman/` | 10 | `fxflame_swordsman.h` | z009 |
| `flare/` | 13 | `fxflare.h` | b035 b048 b096 b130 b149 b151 b157 b164 z069 z121 z257 z269 z270 z299 |
| `funnel/` | 164 | `fxfunnel.h` | b000 b002 b008 b019 b022 b023 b025 b026 b027 b028 b032 b034 ... (57) |
| `grid/` | 12 | `fxlib.h` | b012 b015 b033 b036 b038 b042 b043 b102 b107 b136 b139 b150 |
| `harpie/` | 5 | `fxharpie.h` | z168 |
| `init/` | 58 | `fxlib.h` | b001 b003 b006 b012 b013 b015 b031 b033 b036 b038 b042 b043 ... (61) |
| `kuriboh/` | 11 | `fxkuriboh.h` | z034 |
| `line/` | 2 | `fxlib.h` | b017 b018 b020 b021 b022 b024 b029 b030 b082 b098 b101 b137 ... (15) |
| `misc/` | 6 | `fxlib.h` | b025 b026 b040 b115 b123 b124 b126 b129 b132 z151 z163 z181 ... (15) |
| `mote_grid128/` | 6 | `fxmote_grid128.h` | b136 b150 |
| `mote_grid192/` | 5 | `fxmote_grid192.h` | z039 |
| `mote_grid64/` | 4 | `fxlib.h` | b150 |
| `motes_burst/` | 13 | `fxmotes_burst.h` | b009 b027 b028 b035 b079 b096 b151 z132 z267 |
| `motes_burst_multi/` | 4 | `fxmotes_burst_multi.h` | z270 z299 |
| `obelisk_summon/` | 4 | `fxobelisk_summon.h` | b177 |
| `orb/` | 69 | `fxlib.h` | b001 b002 b003 b006 b008 b009 b012 b013 b019 b023 b025 b026 ... (75) |
| `orb64/` | 15 | `fxorb64.h` | z064 z068 z154 z276 z278 |
| `orb_rings/` | 15 | `fxorb_rings.h` | z030 z075 z150 |
| `orbit_sphere/` | 4 | `fxorbit_sphere.h` | z257 z269 z299 |
| `orbit_sphere17/` | 5 | `fxorbit_sphere17.h` | z269 |
| `particle_swarm/` | 14 | `fxlib.h` | b004 b005 b007 b010 b011 b015 b016 b019 b027 b028 b032 b034 ... (30) |
| `particle_trail/` | 4 | `fxparticle_trail.h` | b084 b119 |
| `path/` | 7 | `fxpath.h` | z097 z149 |
| `path2/` | 9 | `fxpath2.h` | z037 z047 z048 z071 |
| `path3/` | 7 | `fxlib.h` | b031 z047 z071 |
| `point_stream/` | 5 | `fxpoint_stream.h` | b031 |
| `polymerization/` | 11 | `fxpolymerization.h` | z298 |
| `prim/` | 11 | `fxlib.h` | b000 b002 b009 b014 b023 b027 b028 b032 b034 b035 b037 b048 ... (75) |
| `ra_sparks/` | 5 | `fxlib.h` | z164 z182 |
| `ribbon_rings/` | 7 | `fxlib.h` | b073 b146 |
| `ring/` | 127 | `fxlib.h` | b001 b002 b003 b004 b005 b006 b008 b009 b012 b013 b014 b015 ... (157) |
| `rite/` | 27 | `fxrite.h` | b017 b022 b046 b087 b089 b121 b137 b152 b175 |
| `rocket/` | 6 | `fxrocket.h` | b120 b161 z175 |
| `screen_mesh/` | 13 | `fxlib.h` | b023 b032 b034 b092 b170 b171 z171 z257 z269 z299 |
| `screen_mesh80/` | 15 | `fxscreen_mesh80.h` | b027 b028 z020 z171 |
| `screen_mesh_sparks/` | 6 | `fxscreen_mesh_sparks.h` | b023 |
| `screen_ribbon/` | 8 | `fxscreen_ribbon.h` | b009 b023 b027 b028 b032 b034 b079 b092 b170 b171 z267 |
| `screen_ribbon_multi/` | 9 | `fxscreen_ribbon_multi.h` | z267 |
| `slifer/` | 32 | `fxslifer.h` | z042 z110 z163 z181 z271 |
| `slifer_beams/` | 2 | `fxslifer_beams.h` | z110 |
| `slifer_summon/` | 9 | `fxslifer_summon.h` | b178 |
| `spark_grid/` | 3 | `fxspark_grid.h` | b015 |
| `spark_grid384/` | 8 | `fxspark_grid384.h` | b045 |
| `spire/` | 10 | `fxspire.h` | b019 b025 b026 b040 z010 |
| `spline/` | 2 | `fxlib.h` | b014 b039 b041 b044 b047 b049 b050 b051 b054 b055 b057 b058 ... (45) |
| `spray/` | 19 | `fxspray.h` | b004 b005 b016 b088 b122 |
| `sprite/` | 8 | `fxlib.h` | b009 b012 b015 b027 b028 b033 b036 b038 b039 b042 b043 b044 ... (70) |
| `streams/` | 9 | `fxstreams.h` | b048 b082 b099 b100 |
| `strip/` | 4 | `fxlib.h` | b039 b044 b054 b055 b056 b057 b058 b061 b063 b065 b068 b069 ... (32) |
| `support_aura/` | 21 | `fxsupport_aura.h` | z261 z273 |
| `surge/` | 14 | `fxsurge.h` | b123 b129 b132 z151 |
| `surge16/` | 6 | `fxsurge16.h` | z151 |
| `swirl/` | 31 | `fxswirl.h` | b037 b114 b116 b117 b118 b140 b142 |
| `tail/` | 3 | `fxlib.h` | b041 b044 b051 b052 b053 b059 b060 b062 b064 b067 b069 b072 ... (39) |
| `trail/` | 10 | `fxlib.h` | b017 b018 b020 b021 b022 b024 b029 b030 b046 b048 b082 b087 ... (26) |
| `travel_vortex/` | 20 | `fxtravel_vortex.h` | z042 z069 z121 |
| `twin_clouds/` | 6 | `fxtwin_clouds.h` | b091 b093 b147 z111 z261 z273 |
| `volley/` | 17 | `fxvolley.h` | b102 b107 b115 b123 b124 b126 b128 z094 |
| `volley_grid/` | 18 | `fxvolley_grid.h` | b102 b107 |
| `volley_kuriboh/` | 6 | `fxvolley_kuriboh.h` | z094 |
| `wave/` | 58 | `fxwave.h` | b018 b020 b021 b024 b027 b028 b029 b030 b032 b034 b092 b098 ... (22) |
| `wire_ball/` | 7 | `fxwire_ball.h` | b105 |

Headers named after one module or part: `fxb159.h` (b159's own pool entries), `fxfnfl.h` (the funnel-and-flare of b130, b149,
b157), `fxfnp.h` (the path funnel of z064, z068, z154), `fxfnp88.h` (z088's path funnel), `fxheal.h` (z273's healing aura),
`fxmb2.h` (the shell of b009's and b079's motes burst), `fxmesh.h` (lattices of points and the grid, chain and orbs3 bodies),
`fxra.h` (The Winged Dragon of Ra, z164, z182), `fxslf271.h` (z271, Raimei and Raigeki), `fxten.h` (the ten-part start of the
z069 family), `fxvortex.h` (the vortex of b078, b106, b164), `fxwb137.h` and `fxwz061.h` (b137's and z061's wave work areas),
`fxdiv.h` (`FX_DIV`/`FX_MOD`).

## Original quirks in the bodies

Kept in the C because the retail code has them (most are also in `docs/game-engine.md` 3.7; out-of-bounds writes and
uninitialised reads stay under `#ifndef TARGET_PC`):
- Free-slot searches past the end of a pool: b070 finds free sprite slots over 90 entries while the pool has 60; b069 free tube
  slots over 4 of 6; b053 free tails over 16 (the pool has 10: the search runs into the coil pool); b160 free discs over 4 (the
  pool has 3, the fourth is the first ring), and it writes `w->discs[0]` and the three cylinders by index without a search. z098
  spawns its big kite without testing the slot (it cannot fail: nine kites spawn once at frame 0x30 and live 0x1A frames).
- b070 sets `v.y = 0.0f` right after reading the target position, and its ring puts `pos.y = 0.5f` after copying `v`.
- z097/z149 `_unresolved` build the direction vector from `ctl->p2 - ctl->src` although nothing sets `p2`.
- `fx_path_draw_a` sets up a second quad prim for `tex2` and never draws it; `fx_arc_draw` sets up a second, untextured prim and
  never draws it, and tests an always-zero variable `m`; `fx_streams32_place` (b099/b100) calls the sine function twice and
  discards both results.
- z276/z278's `fx_orbs64_update` rewrites the first branch of its `if (stage < 2)` origin choice right after (a dead assignment).
- The orb draws (`fx_orbs100_draw` and the vortex orbs) read an uninitialised angle base (`base = 0` under `TARGET_PC`).
- b078 and b106 start the funnel's second part (`fx_fn_init2` and its restart at frame 0x37) but never update or draw it; b164's
  start ignores the vortex init's result and always reports success.
- `fx_surge_bursts_draw` draws only the first 16 of each burst's 96 strip pairs.
- b123's camera bob has a dead first branch (frames 0x1F..0x47 inside a 0x7D..0xAE window); the disc's depth bias is the outer
  radius truncated to an integer.
- z261's sparkle cell test asks for argument 1 twice (argument 2 gets the violet cell); z261's blend mode and sparkle colour tests
  have identical branches; z273's streak placement has two identical branches; both start a double 256 cloud that nothing runs.
- The b007 family's part A has room for ten beams but the modules start four, one and three, so its own end test never passes;
  b010 copies attachment point 1 twice into the swarm and gives part B the light slot of part A.
- b085 overwrites the particle alpha with the full colour alpha right after the fade-out value is computed, places a particle
  with progress <= 0 at `p = 0x4000`, and has an unread 64-float block in its scratch.
- b105's start fills 64 rows of its 16 x 32 spark table (48 rows past it; 16 on PC); b178's start sets `kA8[i]` to -10 under
  `if (i < 0)`, and nothing sets its stage to 0xFFFF, so the frame limit (0x7D0) ends it; z298 writes `dscale` twice and its step
  adds the disc rate and then overwrites the sum with 0x4000.
- `fx_b022_helix_place` only ever clears `live_h[i]` (set to 1 first under `TARGET_PC`).
- The z039 mote grid's restart end point has the unscaled y of the vector to the centre.
