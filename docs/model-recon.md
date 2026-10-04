> **Superseded (2026-10-05):** `model.c` is now fully written (124 of 125 match); the code, `include/game/model.h` and `docs/game-structs.md` 4.16 are authoritative. Some layouts below were corrected there (the animation-length walkers are Melee's layouts; the blob shadow's `vtx_prog` is 0x9B9B9B).

# model.c: groundwork for the remaining functions

Recovered from the asm by the batch 2 worker (2026-10-05), which stopped before writing code. The next `model.c` worker starts at `fn_80098C28`, then the draw functions in address order, then the loaders; `fn_800979D0` and `fn_80098308` are also open. Batch 1's scorer and helpers are in `build/cw/model_tools/` (main checkout).

## Globals and .bss

- `lbl_801BA9A8` is a `ModelSlot*` (the slot whose model is being built), not an `s32`: `fn_8009AF68` sets it before `fn_8009AE68` builds the joint tree, `fn_800986C0` zeroes it before the cross-fade tree, and `fn_8009AE68` uses the custom MObj class only while it is non-null. Fix the extern and the definition.
- `.bss` definition order: `slots, aux, lbl_801BA9B0, lbl_801BA9AC, lbl_801BA9A8`. `lbl_801BA9B0` is a `Vec[2]` (min/max bounds accumulator, used by `fn_80099090` and `fn_80099DB4`); batch 1 left it out.
- `lbl_8018AD90` (outside this unit, `.data`) selects the loader mode (0, 1/2, other); used by `fn_8009B414`.

## .data

- `lbl_8018AEA0` and `lbl_8018AEF4`: two 0x54-byte `HSD_MObjInfo`. First word is the init function (`fn_8009AE0C`, `fn_8009AD58`). Classes `"custom_hsd_mobj0"` (parent `hsdMObj`, load override `fn_8009ADB4`) and `"custom_hsd_mobj1"` (parent mobj0, `make_texp` override `fn_8009AA04`), registered with `hsdInitClassInfo` in library `"custom_class_library"`, info size 0x54, object size 0x24 (`HSD_MObj` plus a `u32` at +0x20 holding the `ModelSlot*`).
- `lbl_8018AF48` = `{0}`, `lbl_8018AF49` = `{0x14, 0x28, 0}`, `lbl_8018AF4C` = 16 `HSD_PEDesc` (12 bytes each).
- From `0x8018B00C`: 0x54-byte MRG offset tables (21 words each). `fn_8009B610` indexes `lbl_8018B69C` and `lbl_8018C0C4` by hand, so check the layout before writing the data. The section ends with `lbl_8018C13C` (already defined).

## Draw path

- `fn_800979D0` is a ground blob shadow, not a debug draw: a 32-step triangle fan in the XZ plane, centre vertex black with alpha 0x80, transparent rim. `GfxPrim` flags `0x83 | 0x40000`, tag 0x48, `vtx_prog` 0x9C9B9B.
- `fn_80098C28` and `fn_80098D90`: full-screen quad builders on the `GfxQuadPrim` pattern (rodata defaults: colour plus two UVs). `fn_80098D90` gets z from `fn_800A24CC`; its signature is `(blend, color, blend_b, color_b, cb2, Vec* center)` and it never reads the third and fourth.
- `fn_8009927C` (draw now) and `fn_80099958` (queue) share a 0x88-byte `ModelDrawReq`: `ModelAnim` 0x00, `ModelXform` 0x20, mask 0x50, `color_a` 0x70, `color_b` 0x74, `cb` 0x78 (called after the draw, passed to `fn_80098F84`), `cb2` 0x7C (called before, passed to `fn_80098D90`), `ModelSlot*` 0x80; flag byte 0x84 `blend_a:3, blend_b:3, has_anim (0x02), has_color_a (0x01)`; 0x85 `has_color_b (0x80), has_mask (0x40)`. `cb`/`cb2` are `void (*)(void)`. Batch 1's prototype has wrong argument names after `mask`; `fn_80099958`'s last two arguments are `flag` and `Vec* pos`, passed on to `fn_800997A4`. Keep `camera.c`/`main.c` compatible when fixing `model.h`.
- `fn_800997A4` queues the request as a type-8 `GfxCmd` via `fn_800996B8` with a malloc'd copy; `fn_800996B8` draws and frees it.

## HSD walkers

- `fn_8009A4C4`, `fn_8009A59C`, `fn_8009A758` find the longest frame count of an animation set. `fn_8009A59C` walks `HSD_MatAnimJoint` (mat, tex, render anims). `fn_8009A758` walks a shape-anim joint whose +8 points straight at an `HSD_AObjDesc` (`HSD_ShapeAnimJoint` is incomplete in this tree; use a local struct). `fn_8009A4C4` walks an `HSD_AnimJoint` whose +8 is a list leading to `HSD_AObjDesc`: not Melee's layout, check this HSD revision.
- `fn_8009A7E8` sets default PE descriptors per mobj (`pe |= 0x42` or `0x46` with `dst_alpha = 0xFF`, else an entry of `lbl_8018AF4C` chosen by the rendermode bits). `fn_8009A924` adds a `TObj` to every mobj.

## Loaders

- `fn_8009B414` (per-slot load), by `category` and the `lbl_8018AD90` mode:
  - Category 0: mode 0 loads `"m%03d.dat"` by model id; modes 1/2 load `"Model/MONSTER.MRG"` at offset `index << 19`, length 0x80000, index from `fn_800A55C0` (0xBB or more releases the slot); any other mode leaves the name buffer uninitialised (looks like an original bug). Buffer `arena + 0x170000 + (slot << 19) - 0x8000`.
  - Category 1: modes 1/2 release the slot; other modes load `"stage%04d.dat"` with a NULL buffer.
  - Anything else releases the slot.
- `fn_8009B7FC` (scene loader): category 0 `"Model/BATTLE%02d.MRG"`, category 1 `"Model/LOCAL%02d.MRG"`, into `arena + 0xB70000 - 0x8000`, after releasing scenery slots 0x14..0x27. `fn_8009B610` is its completion callback (parses 20 sub-archives).
- `fn_8009B2C8` is the per-slot async request. Both spin loops (`fn_8009B2C8`, `fn_8009BC54`) poll `fn_80092264` around `fn_80092404`/`OSEnableInterrupts`.
- Not yet read: `fn_8009BD44`, `fn_8009BE24`, `fn_8009BFD0`.

## .rodata layout (from `build/GYFEA4/asm/game/model.s`)

First an 8-byte object; `lbl_800EC448` (0x80 bytes) of local aggregate defaults; three zero `Vec`s and one all-ones `Vec`; `0x80808080`; the assert strings; floats and doubles; then `"custom_class_library"`, `"custom_hsd_mobj1"`, `"custom_hsd_mobj0"` and the file names in first-use order.
