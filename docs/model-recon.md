> **Superseded (2026-10-05):** `model.c` is now fully written (124 of 125 match); the code, `include/game/model.h` and `docs/game-structs.md` 4.16 are authoritative. Some layouts below were corrected there (the animation-length walkers are Melee's layouts; the blob shadow's `vtx_prog` is 0x9B9B9B).

# model.c: groundwork for the remaining functions

Recovered from the asm by the batch 2 worker (2026-10-05), which stopped before writing code. The next `model.c` worker starts at `model_pass_clear_quad`, then the draw functions in address order, then the loaders; `model_blob_shadow` and `model_attach_anim` are also open. Batch 1's scorer and helpers are in `build/cw/model_tools/` (main checkout).

## Globals and .bss

- `g_model_building` is a `ModelSlot*` (the slot whose model is being built), not an `s32`: `model_parse_archive` sets it before `model_build_joints` builds the joint tree, `model_tick_anim` zeroes it before the cross-fade tree, and `model_build_joints` uses the custom MObj class only while it is non-null. Fix the extern and the definition.
- `.bss` definition order: `slots, aux, g_model_bounds_box, g_model_pass_active, g_model_building`. `g_model_bounds_box` is a `Vec[2]` (min/max bounds accumulator, used by `model_bounds_joint_cb` and `model_update`); batch 1 left it out.
- `asset_load_mode` (outside this unit, `.data`) selects the loader mode (0, 1/2, other); used by `model_load`.

## .data

- `g_mobj0_info` and `g_mobj1_info`: two 0x54-byte `HSD_MObjInfo`. First word is the init function (`model_mobj0_init`, `model_mobj1_init`). Classes `"custom_hsd_mobj0"` (parent `hsdMObj`, load override `model_mobj0_load`) and `"custom_hsd_mobj1"` (parent mobj0, `make_texp` override `model_mobj1_make_texp`), registered with `hsdInitClassInfo` in library `"custom_class_library"`, info size 0x54, object size 0x24 (`HSD_MObj` plus a `u32` at +0x20 holding the `ModelSlot*`).
- `g_model_category_starts` = `{0}`, `lbl_8018AF49` = `{0x14, 0x28, 0}`, `g_pe_default_table` = 16 `HSD_PEDesc` (12 bytes each).
- From `0x8018B00C`: 0x54-byte MRG offset tables (21 words each). `model_scene_load_done` indexes `g_arena_scene_offsets` and `g_stage_scene_offsets` by hand, so check the layout before writing the data. The section ends with `g_model_gray` (already defined).

## Draw path

- `model_blob_shadow` is a ground blob shadow, not a debug draw: a 32-step triangle fan in the XZ plane, centre vertex black with alpha 0x80, transparent rim. `GfxPrim` flags `0x83 | 0x40000`, tag 0x48, `vtx_prog` 0x9C9B9B.
- `model_pass_clear_quad` and `model_pass_composite`: full-screen quad builders on the `GfxQuadPrim` pattern (rodata defaults: colour plus two UVs). `model_pass_composite` gets z from `math_view_depth`; its signature is `(blend, color, blend_b, color_b, cb2, Vec* center)` and it never reads the third and fourth.
- `model_draw` (draw now) and `model_draw_request` (queue) share a 0x88-byte `ModelDrawReq`: `ModelAnim` 0x00, `ModelXform` 0x20, mask 0x50, `color_a` 0x70, `color_b` 0x74, `cb` 0x78 (called after the draw, passed to `model_pass_capture`), `cb2` 0x7C (called before, passed to `model_pass_composite`), `ModelSlot*` 0x80; flag byte 0x84 `blend_a:3, blend_b:3, has_anim (0x02), has_color_a (0x01)`; 0x85 `has_color_b (0x80), has_mask (0x40)`. `cb`/`cb2` are `void (*)(void)`. Batch 1's prototype has wrong argument names after `mask`; `model_draw_request`'s last two arguments are `flag` and `Vec* pos`, passed on to `model_draw_queue`. Keep `camera.c`/`main.c` compatible when fixing `model.h`.
- `model_draw_queue` queues the request as a type-8 `GfxCmd` via `model_draw_queued_cb` with a malloc'd copy; `model_draw_queued_cb` draws and frees it.

## HSD walkers

- `model_shapeanim_length`, `model_matanim_length`, `model_anim_length` find the longest frame count of an animation set. `model_matanim_length` walks `HSD_MatAnimJoint` (mat, tex, render anims). `model_anim_length` walks a shape-anim joint whose +8 points straight at an `HSD_AObjDesc` (`HSD_ShapeAnimJoint` is incomplete in this tree; use a local struct). `model_shapeanim_length` walks an `HSD_AnimJoint` whose +8 is a list leading to `HSD_AObjDesc`: not Melee's layout, check this HSD revision.
- `model_joint_pe_defaults` sets default PE descriptors per mobj (`pe |= 0x42` or `0x46` with `dst_alpha = 0xFF`, else an entry of `g_pe_default_table` chosen by the rendermode bits). `model_retev_tree` adds a `TObj` to every mobj.

## Loaders

- `model_load` (per-slot load), by `category` and the `asset_load_mode` mode:
  - Category 0: mode 0 loads `"m%03d.dat"` by model id; modes 1/2 load `"Model/MONSTER.MRG"` at offset `index << 19`, length 0x80000, index from `monster_from_card_number` (0xBB or more releases the slot); any other mode leaves the name buffer uninitialised (looks like an original bug). Buffer `arena + 0x170000 + (slot << 19) - 0x8000`.
  - Category 1: modes 1/2 release the slot; other modes load `"stage%04d.dat"` with a NULL buffer.
  - Anything else releases the slot.
- `model_load_scene` (scene loader): category 0 `"Model/BATTLE%02d.MRG"`, category 1 `"Model/LOCAL%02d.MRG"`, into `arena + 0xB70000 - 0x8000`, after releasing scenery slots 0x14..0x27. `model_scene_load_done` is its completion callback (parses 20 sub-archives).
- `model_request_load` is the per-slot async request. Both spin loops (`model_request_load`, `model_empty`) poll `dvd_loader_step` around `dvd_loader_pause`/`OSEnableInterrupts`.
- Not yet read: `model_reset_state`, `model_create`, `model_init_all`.

## .rodata layout (from `build/GYFEA4/asm/game/model.s`)

First an 8-byte object; `lbl_800EC448` (0x80 bytes) of local aggregate defaults; three zero `Vec`s and one all-ones `Vec`; `0x80808080`; the assert strings; floats and doubles; then `"custom_class_library"`, `"custom_hsd_mobj1"`, `"custom_hsd_mobj0"` and the file names in first-use order.
