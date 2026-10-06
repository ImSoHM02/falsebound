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
- 14 sections, section table at +0x48. Section 1 is `.text` at 0xB8 (up to about 28 KB); sections 2 and 3 are 4 bytes each; section 4 is 0x18..0x110 bytes; 5..13 are empty. `bssSize` 0..4.
- `prologSection = epilogSection = unresolvedSection = 1`; `prolog` at offset 0 (a `blr` stub), `epilog` at 4, and `unresolved` (varies) is the effect entry point. `nameOffset`/`nameSize` are garbage (they point into code).
- `relOffset` and `impOffset` lie inside the slot. The import table has two entries: id 0 (`main.dol`) and the module's own id. No cross-module imports.
- Relocations: against `main.dol`, 45,175 `R_PPC_REL24` calls only (no data references into the DOL); against the module itself, 4,798 `ADDR16_HA`, 4,798 `ADDR16_LO` and 103 `ADDR32`.

## Imports from main.dol

120 distinct functions. Heaviest by call count: `fn_800A99F4` (6,617), `fn_8009FAD4` (2,527), `fn_800A0BE4` (2,285), `rand` (1,591), `fn_8008FC84` (1,475), then `sin`/`cos`/`atan2`, the camera/model/gxstate/math wrappers, `fn_800A8684`/`fn_800A86A4` and `fn_800ACDB8`..`fn_800AD180`. The save/restore helpers (`_savegpr_*` etc.) are imported too; they live in the always-linked runtime.

By unit: runtime 31, `gxstate.c` 19 (2D drawing), `model.c` 15, `camera.c` 13, battle unit (`effect.c` range) 10, `math.c` 6, `vec.c` 6, `light.c` 4, `mtx.c` 3, `effect_module.c` 2, `unit_8009C110.c` 2 (the debug overlay and debug-variable accessors `fn_8009E1C4`, `fn_8009E22C`), one each in `asset_path.c`, `card_data.c`, `unit_800A99F4.c`, `w_atan2.c`, `rand.c`, `s_cos.c`, `s_sin.c`, `mtxvec.c`, plus one outside any split. The battle-unit imports (`fn_800ACDB8`..`fn_800AD180`) are wrappers that resolve a battle handle with `fn_800AE47C`/`fn_800AE52C` and then pose or animate that monster's model through `model.c`. With no data references into `main.dol` either, the modules look like pure presentation: they draw, move the camera and animate models, and don't change game state directly (checked from the m2c drafts, 2026-10-07).

**Functions with no `bl` caller in `main.dol` that the modules import** (they need `force_active` entries when their unit links, unless something in `main.dol` takes their address):

- In `force_active` already: `fn_800930D8`, `fn_8009312C`, `fn_800933BC`, `fn_80093470` (camera), `fn_800A2894`, `fn_800A2A30` (math), `fn_80095D6C`, `fn_8009786C` (model), `fn_800A8684`, `fn_800A86A4` (effect_module).
- Still to check when their units link: `fn_8009FB34`, `fn_8009FE20`, `fn_800A05A8`, `fn_800A0848` (gxstate.c); `fn_800ACDB8`, `fn_800ACE40`, `fn_800ACEB0`, `fn_800ACF20`, `fn_800ACF80`, `fn_800AD120`, `fn_800AD180` (effect.c range).

The scanner scripts (`relscan2.py`, `relimp.py`, `rel_imports.json`) are in the main checkout's gitignored `build/cw/rel_tools/`.

## Splitting with dtk

The modules are decompiled and matched (user decision 2026-10-07; the setup task and its checks are in `docs/matching-plan.md`, "Effect REL modules"). Slice each valid slot into its own `.rel`, trimmed at `max(section ends, impOffset + impSize)`, at build time from the user's disc. There is no cross-module linking to model. Each module then needs its own dtk module config and splits.

## Runtime behaviour (from `effect_module.c`)

- Callers in `effect.c` ask for `(kind, id)` with kind 0 or 1 (id from a byte at +0x22 of an effect table entry, or a 12-bit field at +0xC), priority 1 or 2, `force` 0.
- 16 module entries of 12 bytes (`EffectModule`: FREE, LOADING, LINKED, IDLE; types in `include/game/effect_module.h`), state `g_effect_modules` at `0x801BF220` (0x1C8). `effect_module_load` (`fn_800A90AC`) takes a free entry or evicts the lowest-priority IDLE one (`fn_800A95EC`), and queues a DVD read (request id `0x10000000`, category 1) of 0x8000 bytes straight into `arena + 0xC8000 + idx * 0x8000`. The DVD callback `fn_800A8F48` rejects an all-zero header, calls `ICInvalidateRange`, allocates the `.bss` with `game_alloc(bssSize)`, calls `OSLink` and sets LINKED.
- Load mode (`lbl_8018AD90`): 2 retail (archive), 0 loose `effect/org/<b|z|e><id:03>.rel`, 1 loose only when `force` is set.
- 4 effect slots of 0x20 bytes (`EffectSlot`), each with a 0x8000-byte work area at `arena + 0x148000 + j * 0x8000`. `effect_start` (`fn_800A8BA8`) takes the last free slot, calls the module's `prolog()` if no other slot uses it, publishes the two arguments and calls `entry(work, arg)`; result 5 means finished (slot freed at once). Per frame `effect_update` (`fn_800A8D9C`) calls `entry(work, -1)`, or `-2` when a pause is requested (result 5 parks the slot) or `-3` on stop; `delay` skips frames. `effect_slot_free` (`fn_800A8A7C`) runs `on_end(user)` and, for the module's last user, `epilog()`, leaving the module IDLE (linked, revivable). `effect_module_unload` frees the slots, `OSUnlink`s and `game_free`s.

## Static replacement for the PC port

Provide a `(kind, id) -> {prolog, epilog, entry}` table, the 120 imports with the original ABI, per-slot 0x8000-byte work areas, `fn_800A8684`/`fn_800A86A4` (current arguments c and b), the command protocol (`cmd >= 0` create, -1 tick, -2 pause, -3 stop, result 5 done) and the state-machine semantics above, so the `main.dol` callers keep working. `OSLink`, `ICInvalidateRange` and the `.bss` allocation go away. Until a module is decompiled, the table maps it to a stub that reports finished (result 5) at once; decompiled modules plug in as they match. No translator or recompiler (user decision 2026-10-07).
