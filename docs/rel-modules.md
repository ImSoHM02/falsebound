# Effect REL modules

Measured from the disc files by the `effect_module.c` worker (2026-10-05); the loader itself (`src/game/effect_module.c`) is matched. This is the input for two later tasks: splitting the modules with dtk, and linking the effect code statically in the PC port.

## Archives

There is no table of contents. The module for `(kind, id)` is the 0x8000-byte slot at byte offset `id << 15` of the kind's archive.

| Kind | Letter | Archive | Size | Slots | Valid modules |
|---|---|---|---|---|---|
| 0 | `b` | `effect/B_MODULE.MRG` | 5,996,544 bytes | 183 | 183 |
| 1 | `z` | `effect/Z_MODULE.MRG` | 10,190,848 bytes | 311 | 50 (259 slots are all zero; slots 165 and 176 hold stray non-REL data that no loader path treats as a module) |
| 2 | `e` | none on the disc | | | |

Valid Z slots: 8, 9, 10, 20, 30, 34, 37, 39, 42, 47, 48, 61, 64, 68, 69, 71, 75, 88, 94, 97, 98, 110, 111, 121, 132, 149, 150, 151, 154, 162, 163, 164, 168, 171, 175, 180, 181, 182, 257, 261, 267, 269, 270, 271, 273, 276, 278, 298, 299, 310.

## Module format

- 233 valid modules, REL header version 2 (`align`/`bssAlign` present). The header `id` is not the slot number but is unique across both archives (B: 51..239 with gaps; Z: 7..50 and 165..170). Used extent is at most 0x7DB8, so every module fits one slot.
- Header id order (checked 2026-10-23): 7 is z310, 8-50 are the other z modules in ascending slot order, 51-164 b modules ascending; 165-170 (z008, z098, z162, z168, z175, z180) and 171-239 (69 b modules) start the order again, which reads like a later build batch (inference). Ids 1-6 are not used. Six modules have 16 sections and b161 has 15.
- Leftover bytes after the trim point: 2,425,944 bytes over the 226 fourteen-section modules, 2,487,150 over all 233. Only 340 of the non-empty 32-byte windows match other modules' live code exclusively (327 of them in b178, funnel code of b000/b162/b163/b172/b173/b181/b182); siblings have near-identical leftovers (34 modules match another's at over 90%). Debug strings found only there: "LOCAL FRM:%04d" / "USE WORK:%04XH" (42 modules, all ids 165-239), "USING%3d/%3d" (b050, b120, b159, z008, z175), "IN_RING2" / "ACT_RING2" (b053), b178's "Time > %d", "EffeData Flg > %d", "Beam10 Flg > %d" (id 161) and z270's "Size = 0x%x", "Time > %d", "EffeData Flg > %d", "Noroi4Z Flg > %d", "Target > %d" (id 44). Details in `docs/game-engine.md` 3.7.
- 14 sections, section table at +0x48. Section 1 is `.text` at 0xB8 (up to about 28 KB); sections 2 and 3 are 4 bytes each; section 4 is 0x18..0x110 bytes; 5..13 are empty. `bssSize` 0..4.
- `prologSection = epilogSection = unresolvedSection = 1`; `prolog` at offset 0 (a `blr` stub), `epilog` at 4, and `unresolved` (varies) is the effect entry point. `nameOffset`/`nameSize` are garbage (they point into code).
- `relOffset` and `impOffset` lie inside the slot. The import table has two entries: id 0 (`main.dol`) and the module's own id. No cross-module imports.
- Relocations: against `main.dol`, 45,175 `R_PPC_REL24` calls only (no data references into the DOL); against the module itself, 4,798 `ADDR16_HA`, 4,798 `ADDR16_LO` and 103 `ADDR32`.

## Imports from main.dol

120 distinct functions. Heaviest by call count: `fn_800A99F4` (6,617), `prim_set_mtx` (2,527), `gfx_submit` (2,285), `rand` (1,591), `asset_get_image` (1,475), then `sin`/`cos`/`atan2`, the camera/model/gxstate/math wrappers, `effect_get_arg_c`/`effect_get_arg_b` and `fn_800ACDB8`..`fn_800AD180`. The save/restore helpers (`_savegpr_*` etc.) are imported too; they live in the always-linked runtime.

By unit: runtime 31, `gxstate.c` 19 (2D drawing), `model.c` 15, `camera.c` 13, battle unit (`effect.c` range) 10, `math.c` 6, `vec.c` 6, `light.c` 4, `mtx.c` 3, `effect_module.c` 2, `unit_8009C110.c` 2 (the debug overlay and debug-variable accessors `dbg_overlay_set`, `dbg_var_get`), one each in `asset_path.c`, `card_data.c`, `unit_800A99F4.c`, `w_atan2.c`, `rand.c`, `s_cos.c`, `s_sin.c`, `mtxvec.c`, plus one outside any split. The battle-unit imports (`fn_800ACDB8`..`fn_800AD180`) are wrappers that resolve a battle handle with `fn_800AE47C`/`fn_800AE52C` and then pose or animate that monster's model through `model.c`. With no data references into `main.dol` either, the modules look like pure presentation: they draw, move the camera and animate models, and don't change game state directly (checked from the m2c drafts, 2026-10-07).

**Functions with no `bl` caller in `main.dol` that the modules import** (they need `force_active` entries when their unit links, unless something in `main.dol` takes their address):

- In `force_active` already: `cam_get_billboard_mtx`, `cam_get_eye_angles`, `cam_get_aspect`, `cam_get_focal_length` (camera), `math_mtx_translate_apply`, `math_mtx_scale_apply` (math), `model_get_pos`, `fn_8009786C` (model), `effect_get_arg_c`, `effect_get_arg_b` (effect_module).
- Still to check when their units link: `prim_set_flag_bits`, `gfx_fill_backdrop`, `gfx_queue_color_update`, `gfx_queue_tex_capture` (gxstate.c); `fn_800ACDB8`, `fn_800ACE40`, `fn_800ACEB0`, `fn_800ACF20`, `fn_800ACF80`, `fn_800AD120`, `fn_800AD180` (effect.c range).

The scanner scripts (`relscan2.py`, `relimp.py`, `rel_imports.json`) are in the main checkout's gitignored `build/cw/rel_tools/`.

## Setup with dtk (2026-10-07)

What works end to end: `python configure.py && ninja` slices the modules from the user's disc files, runs dtk on the configured ones, builds each REL from dtk's asm objects (or from `src/effect/<name>.c` when the module is `Matching`), and checks it byte for byte. Nothing extracted is committed. The full table of modules is in `docs/rel-module-table.md`.

### Naming and slicing

- Module name = archive letter + slot, 3 digits: `b002`, `z310`. This is also the name of the game's own loose files (`effect/org/b002.rel`) and the `(kind, id)` the effect code asks for. The REL header id is different (b002 = 53, z310 = 7) and is listed in the table.
- `tools/slice_modules.py` cuts each valid slot to `max(section ends, impOffset + impSize)` into `orig/GYFEA4/modules/<name>.rel` (gitignored by `orig/*/*`). It checks the SHA-1 and size of both archives first (`B_MODULE.MRG` 4ff07e48..., `Z_MODULE.MRG` c391ac3e...), skips all-zero slots and Z 165 and 176, and fails on anything else that is not a REL v2. The bytes after the trim point of a slot are build-tool leftovers (mostly zero, some junk), not part of the module. Extras: `--list` (table with SHA-1), `--yaml NAME...` (config.yml entries), `--sha1 NAME...` (lines for `config/GYFEA4/modules.sha1`).
- Ninja wiring: `configure.py` declares a `slice_modules` rule (restat) whose outputs are all 233 `.rel` files; `tools/project.py` got a `pre_split_steps` hook that makes `dtk dol split` (the step that produces `build/GYFEA4/config.json`) depend on them. A fresh checkout with the disc extracted therefore slices first.
- The REL hashes are checked from `config/GYFEA4/modules.sha1` by a second quiet check (`config.check_modules_sha_path`, prints `N files OK`), so the DOL's own `build/GYFEA4/main.dol: OK` line stays visible in the ninja output. Each line is the SHA-1 of the sliced original, i.e. what the rebuilt REL must be.

### Byte-identical rebuild

- Proven for all 233 modules (scratch run with every module in `modules:` and dtk's automatic splits: `233 files OK` and `main.dol: OK`), and for the 5 committed samples (b002, b119, b161, z132, z310). Build time for all 233: 16 s without compiling.
- dtk copies the junk header fields from the original: `dtk rel make -c config.yml` reads each configured module's `object:` (the sliced REL) and takes `nameOffset`/`nameSize`, version (2), `align`/`bssAlign`, the section count and the module id from its header. So the slicing step must stay a prerequisite of the REL step (it is, through `config.json`). Section alignment comes from the module's `ldscript.lcf` (`.text` 4, `.rodata` 8, `.bss` 8); `.ctors`/`.dtors` (4 bytes each) are mwld's terminators and belong to no split unit.
- No dtk patch, trim change or post-processing was needed.
- dtk finds the functions itself (3997 over all modules); `_prolog`/`_epilog`/`_unresolved` are named from the header. Module data labels are `lbl_<id>_section4_<off>`; the 6 modules with 16 sections have a `.data` holding switch jump tables; `.bss` appears in one (b161, 4 bytes). The modules' own unit `effect/<name>.c` with all sections reproduced them too (checked with b152 in a scratch run).
- The 120 imports resolve to `main.dol` symbol names (every external callee in the asm is a name from `symbols.txt`; no data references into the DOL). dtk also adds every function a configured module imports to the DOL's `FORCEACTIVE` list by itself. Functions that only modules call (no reference in main.dol's asm) and are not in `force_active` yet: `prim_set_flag_bits`, `gfx_fill_backdrop`, `gfx_queue_color_update`, `gfx_queue_tex_capture` (gxstate.c) and `fn_800ACDB8`, `fn_800ACE40`, `fn_800ACEB0`, `fn_800ACF20`, `fn_800ACF80`, `fn_800AD120`, `fn_800AD180` (effect.c range). With all 233 modules configured (2026-10-08) dtk adds all of them by itself; the list shrank to the one data label `lbl_80178C14` (main.dol rebuilds identically). The `_savegpr_*`/`_restgpr_*` entries have references from the runtime unit.

### Recipe for a module

1. `python tools/module_setup.py add <name>` (adds the config.yml `modules:` and `modules.sha1` lines), then `ninja`: dtk writes `config/GYFEA4/<name>/symbols.txt` and `splits.txt`; the rebuilt REL is already checked.
2. `python tools/module_setup.py splits <name>`: one unit `effect/<name>.c` with all sections, data labels marked `scope:local` (otherwise mwld warns about FORCEACTIVE labels the compiler does not emit).
3. Write `src/effect/<name>.c` (the work-area struct first; `include/effect/effect.h` has the protocol, `include/effect/imports.h` the battle wrappers that have no header yet). Entry points are `_prolog`, `_epilog`, `_unresolved(work, cmd)`; module-local functions are `static` with the dtk names (`fn_<id>_<off>`), prototypes first, definitions in address order. `python tools/module_setup.py status` lists what is configured and matching.
4. `python configure.py && ninja build/GYFEA4/src/effect/<name>.o`, then compare with `build/GYFEA4/<name>/obj/effect/<name>.o` (objdiff, or a script that compares function bytes with relocations masked).
5. When every function matches, including `.rodata`: add the name to `effect_matching` in `configure.py` and run the gate.

### Compiler and flags

GC/1.3.2 like the game code, `-O4,p -inline noauto -str reuse,readonly -sdata 0 -sdata2 0 -enum int ...`, with three differences from the game flags, all proven by the code: **no `-use_lmw_stmw`** (registers are saved with `bl _savegpr_N`/`_restgpr_N`; no `stmw` in the modules), **`-fp_contract off`** (no `fmadds`/`fmsubs` in any module, while the game code has them) and **`-inline noauto`** (only `inline`-declared helpers are inlined, the others stay calls; the library bodies contain inlined helpers: a free-slot search whose early exit jumps past the `li r3, -1`, a materialised bool, the `x == 0` case of atan2, libc's `sqrtf`; see `docs/effect-lib.md`). The "paired-single" instructions in 37 modules are not hand-written: they are the compiler's `psq_st`/`psq_l` (and the indexed `psq_stx`/`psq_lx` for frames above 0x7FF) that save the non-volatile FPRs, as in the game code; no asm is needed. `-O4,p` is confirmed (fn_122_1074 matches only with it). The REL link flags from the dtk template (`-sdata 0 -sdata2 0 -r1 -m _prolog -strip_partial`) work. `cflags_effect` in `configure.py` holds all this.

### Shared bodies and module sources (2026-10-08)

All 233 modules are configured (`python tools/module_setup.py add --all`, `splits --all`; the REL rebuild stays byte-identical, `233 files OK`; a full rebuild of the 233 module objects takes about 15 s at `-j4`) and every one has a source skeleton `src/effect/<name>.c`. The 3997 function instances fall into 1528 body classes (`python tools/module_bodies.py`; the 1630 of the first count counted pool displacements as differences). Each shared body is written once as a `static` function in `src/effect/lib/<group>/<name>.inc` and included where the class occurs; the per-module `symbols.txt` carry the shared names, so objdiff pairs them by name. Layout, registry, workflow, tools and the compiler lessons are in `docs/effect-lib.md`.

- Source order of a module: the library bodies first (ascending), then `_prolog`, `_epilog`, `_unresolved`. The linker puts the entry points first in `.text`, but the compiler saw the library first, and the literal pool is in definition order.
- Two pool heads are stand-ins for dead library functions (fakematch, `docs/hard-functions.md`): `pool_prefix.inc` (157 modules) and `pool_head_a.inc` (75 modules, atlas first). A module may also keep a library body that its live code does not call (b075 keeps `fx_rings_step`), because the original object still had its pool entries.
- With all 233 modules configured, dtk keeps every function the modules import alive by itself, so the `force_active` list in `config.yml` shrank to `lbl_80178C14`.

Status: see the table printed by `python tools/module_bodies.py --status` and `docs/effect-lib.md`. `z310` matches (linked); `b039` has all functions in C and a `.rodata` identical to the original; the other modules compile with whatever bodies exist.

Second C run (2026-10-09, `docs/effect-lib.md` "Findings of the second C run"): 1,932 instances have C besides the 586 matched entry points, 56 modules are completely in C, 38 of them with clean `data_check`. Two findings change the plan: the modules were built with `-inline noauto`, not `auto` (the draw bodies keep their `bl fx_strip_quad`; applied in the third run, no source change; `deferred` was tried and breaks the pool layout of b039), and the repeated bodies come in sibling families (same code at other offsets and constants) that `retarget.py` converts mechanically (about 300 instances). What remains is mostly the 734 module-unique functions (831 KB).

### Matched so far

- `z310` (smallest module, 3 functions): 100 percent, the rebuilt REL is identical. It is a full-screen black fade (alpha +8 per frame up to 0x80, then holds).
- `b119` (7184 bytes `.text`, 11 functions): draft in `src/effect/b119.c`, NonMatching (a trail of 48 particles that sheds rings and sparks between two model attachment points). `_prolog`, `_epilog` and `fn_122_1074` match; `fn_122_3A0` matches except for `.rodata` pool offsets; `fn_122_F20` has only a register-order difference; the others are structurally close (`_unresolved` 8 words, `fn_122_80C` 15, `fn_122_CB0` 30, `fn_122_155C` about 58, `fn_122_1228` 43, `fn_122_174C` open).
- The shared library bodies that match 100 percent: `fx_quad_texture` (55 modules), `fx_ribbon_quads` (22), `fx_wave_table`, `fx_wave_rings16`, `fx_copy_params`, `fx_wave_pair`; the rest are near misses (`docs/hard-functions.md`).

### Lessons from the samples

- **Work area:** `work` is a 0x8000-byte area the module lays out itself. A typical effect keeps its frame counter at +0 and a big state struct (b119: 0x1BC4 bytes at +0x30C, 48 particles x (8 rings + 16 sparks)); m2c shows only offsets, so recover the arrays from the loop strides (an outer stride of 0x20 with 4-byte inner steps is `s32 a[N][8]`). Per-frame scratch is a huge local struct (b119's `fn_122_80C` has a 0x7550-byte frame) passed to the draw helpers.
- **Parameters:** a call that passes the caller's own `r3`/`r4` unchanged means the callee has those parameters too (`fn_122_3A0(w, cmd, fx)`); m2c's extra call arguments are leftover registers.
- **Prims on the stack:** a prim whose `tag` is 0x28 may be declared as only `{GfxPrim; GXColor}` (0x14 bytes); the slot size decides where the next local goes. An unused `u8 tail[0x10]` in the struct reproduces a frame that is 0x10 larger. Stack offsets follow declaration order but not strictly: permute the declarations of the uninitialised locals.
- **Expression shape matters more than declarations:** `(i * -0x4000) / 48` (not `-(i << 14) / 48`) gave the unrolled loop with the running value in r5; one expression `fn(p) * (r2 + r1 * fn(c))` without a temporary removed a float register swap; `x = x + 1; x = x % 0x1000000;` produces the `slwi/srwi/subf/rotlwi/add` wrap; `0xFFFF <= v` gives `cmpw r_const, r_v; bgt`.
- **Integer locals:** declaring the loop counters (`i`, `j`) before the angle accumulators (`a`, `b`, `c`) reproduced the register order of fn_122_1074; a counter such as `done` must be assigned just before its loop, not initialised at the top, or it becomes callee-saved.
- **Open register-allocation problems:** in `fn_122_F20` the target gives the highest callee-saved register to the OT pointer from `fn_800A1998` (a second use of it in the loop reproduces the allocation but adds code); in `fn_122_155C` the target does not hoist `a + 0x4000` out of the 2-iteration inner loop and keeps two more outer pointers in registers; in `_unresolved` the create path's locals land in r29/r28 (the dead parameters' registers) in the target, r27/r28 here. A brute force over declaration orders is cheap (about 1 s per variant with one mwcc run) for up to 6 locals; the decomp-permuter is the next tool.
- **`.rodata` is the whole library pool, not just the module's constants.** 157 of the 233 modules start their `.rodata` with the same 0x50 bytes (pi, 32768.0, the int-to-float double, 633.0, 640.0, 480.0, 0.0, pi/2, -pi/2, ...), and b119 has 0x50..0x90 more that none of its code loads, then its own constants (65536.0, 10.0, 2.0) at the end. The modules were linked with a common effect library whose unused functions were dead-stripped but whose literals stayed in the pool. Matching `.rodata` therefore needs a stand-in function (fakematch class, `docs/hard-functions.md`) placed before the module's own functions that loads those constants in pool order; write it once for the 157-module prefix. The other 76 modules (like z310) have no such prefix.
- **Effort data (all 233 modules):** 3997 functions, 4.17 MB of `.text` (1.04 million instructions); median 16 functions and 17.8 KB per module (3 to 34 functions, 0.4 to 28 KB). Only 1608 distinct function bodies (relocation fields and `bl` offsets masked): 520 bodies occur in two or more modules and cover 2909 of the 3997 instances, 43 occur in 10 or more modules (`_prolog` 239 times, `_epilog` 182, b000's `fn_51_1938`, 608 bytes, 105 times), and 1088 bodies occur in exactly one module (1.43 MB). A module has a median of 3 functions of its own (0 to 23). Modules form families (best function-level overlap with another module: median 0.71); b000/b172/b173, b051/b062, b114/b140 and z276/z278 have identical `.text`, and b084 and b119 differ in 2 of 11 functions. So the work is about the 1088 unique bodies plus the shared library functions once: match a family's shared functions in one module, reuse the source (a shared `.inc`), and finish each sibling's few own functions. A first draft of a 7 KB module with 11 functions came out within 0x20 bytes of the target size; reading the asm and writing structs is fast, the register-allocation tail (20 to 100 words per function) is what costs time. Rough budget: a 3-function module like z310 takes minutes, a 10-function module several worker hours, a 30-function 28 KB module a full worker batch.

## Runtime behaviour (from `effect_module.c`)

- Callers in `effect.c` ask for `(kind, id)` with kind 0 or 1 (id from a byte at +0x22 of an effect table entry, or a 12-bit field at +0xC), priority 1 or 2, `force` 0.
- 16 module entries of 12 bytes (`EffectModule`: FREE, LOADING, LINKED, IDLE; types in `include/game/effect_module.h`), state `g_effect_modules` at `0x801BF220` (0x1C8). `effect_module_load` takes a free entry or evicts the lowest-priority IDLE one (`effect_module_unload`), and queues a DVD read (request id `0x10000000`, category 1) of 0x8000 bytes straight into `arena + 0xC8000 + idx * 0x8000`. The DVD callback `effect_module_read_done` rejects an all-zero header, calls `ICInvalidateRange`, allocates the `.bss` with `game_alloc(bssSize)`, calls `OSLink` and sets LINKED.
- Load mode (`asset_load_mode`): 2 retail (archive), 0 loose `effect/org/<b|z|e><id:03>.rel`, 1 loose only when `force` is set.
- 4 effect slots of 0x20 bytes (`EffectSlot`), each with a 0x8000-byte work area at `arena + 0x148000 + j * 0x8000`. `effect_start` takes the last free slot, calls the module's `prolog()` if no other slot uses it, publishes the two arguments and calls `entry(work, arg)`; result 5 means finished (slot freed at once). Per frame `effect_update` calls `entry(work, -1)`, or `-2` when a pause is requested (result 5 parks the slot) or `-3` on stop; `delay` skips frames. `effect_slot_free` runs `on_end(user)` and, for the module's last user, `epilog()`, leaving the module IDLE (linked, revivable). `effect_module_unload` frees the slots, `OSUnlink`s and `game_free`s.

## Static replacement for the PC port

Provide a `(kind, id) -> {prolog, epilog, entry}` table, the 120 imports with the original ABI, per-slot 0x8000-byte work areas, `effect_get_arg_c`/`effect_get_arg_b` (current arguments c and b), the command protocol (`cmd >= 0` create, -1 tick, -2 pause, -3 stop, result 5 done) and the state-machine semantics above, so the `main.dol` callers keep working. `OSLink`, `ICInvalidateRange` and the `.bss` allocation go away. Until a module is decompiled, the table maps it to a stub that reports finished (result 5) at once; decompiled modules plug in as they match. No translator or recompiler (user decision 2026-10-07).
