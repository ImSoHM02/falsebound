# Proposed symbol names

Names that workers proposed for matched units, not yet applied to `config/GYFEA4/symbols.txt`. Renaming a symbol means changing `symbols.txt` and every use in `src/`, `include/`, the PC port, the toolkit and the living docs in one commit. Do it in a batch at a quiet point (few workers in flight), because an in-flight worker that still uses the old `fn_`/`lbl_` name would see relocation-name mismatches in objdiff.

Names are proposals inferred from the code; they can be refined later. Use `snake_case` with a subsystem prefix (`cam_`, `model_`, `gfx_`, `snd_`, `scene_`, ...).

**The entries applied by the batch renames of 2026-10-18 and 2026-10-26 moved to `docs/renamed-symbols.md`** (old name, new name, unit; the second batch also renamed the anonymous units: `battle.c` -> `battle.c`, `map.c` -> `map.c`, ...). What is left: the prototype notes, and lane N1's `?` rows and ambiguous pairs below.

`unit_800A2BA8.c` is the particle-system init (`particle_init`); the evidence favours keeping it as its own unit (not renamed).

## Prototype notes

- `ui_draw_frame_alpha(style, x, y, w, h, alpha)` and `ui_draw_icon_alpha(id, x, y, sx, sy, alpha)` take alpha last (`save.c` declares alpha second; same code only because it passes a constant: unify). `step_up_u8`/`step_down_u8` are `(u8* p, u8 limit, u8 step)`.
- `fog_init`, `dvd_loader_init`, `fade_start`, `fade_set_paused` and `fade_set_auto_idle` return `int`; check the local declarations in `sys_init.c` against them.

## Proposals of lane N1 (2026-10-26)

Names for what was still unnamed after the 2026-10-18 rename, by scope. Every row has the evidence it rests on; `?` in the confidence column marks a name whose meaning is likely but not proven from the code (check before applying, or apply and refine later). Names follow `docs/renamed-symbols.md` ("How the proposals were turned into names"): `snake_case`, a subsystem prefix, short verb-object forms. They were checked to be unique against `symbols.txt`, the words used in `src/`/`include/`, and each other.

| Scope | Proposed | Sure | `?` | Left |
|---|---|---|---|---|
| 1. game and sound-driver functions `fn_800XXXXX` (757 in `symbols.txt`) | 757 | 711 | 46 | 0 |
| 2. placeholder struct fields | 49 | 44 | 5 | about 230 `unk*` without evidence, all `pad*` |
| 3. data labels `lbl_8XXXXXXX` used by game code | 137 | 126 | 11 | 8: lane SL286 named the 60 skill-name strings, the 50 scene offset tables and 2 gxstate colours; the port-referenced ones by lane SL288; left: the merged `event.c` blob `lbl_80181184`; the other gxstate template colours/UVs (`0x800EC9B0`-`0x800EC9D4`) are inside dtk's `lbl_800EC9AC` object and have no symbol |
| 4. effect-module-local functions | 0 | 0 | 0 | all (not reached) |

### Still open after lane SL283 (2026-10-28)

The `sure` rows were applied on 2026-10-26; lane SL283 re-read the `?` rows and applied 46 symbols and `MapScene.unk1088` (`docs/renamed-symbols.md`, "Batch of 2026-10-28 (lane SL283)"). What is left, with the reason:

**Old name used by the PC port:** all applied by lane SL288 (2026-10-28, with the port side, which the user reviews; `docs/renamed-symbols.md`, "Port-referenced names (SL288, 2026-10-28)"). (The two effect-module callees `model_capture_end` and `battle_model_front_point` were applied by lane SL286.)

**Not provable yet:** `fn_800A6D40` (`game_get_unk25B`: getter of `GameData.unk25B`; still missing what region A's `mode_type` values mean), `GameData.unk25B`, and `BattleState.unk3F4`, `unk3F8`, `unk3FC` (kept: unknown meaning, and words with several jobs: target masks, combo ids, the info window's side, monster and page; lane SL288).

Scope 4 (effect-module-local `fn_NNN_XXXX`) is covered by the effect lanes below.

## Effect module functions of z020 and z171 (lane SL111, 2026-10-27)

The `sure` and `likely` rows of z020, z171 and z132 were applied by lane SL279 (2026-10-28; `docs/renamed-symbols.md`, "Effect-module batch of 2026-10-28") (z020 `fn_10_3374` by the orchestrator at the merge). The z042 rows were applied by lane SL282 (2026-10-28; `docs/renamed-symbols.md`, "Effect-module batch z (lane SL282)"). The b022 and b017 rows are still open.


## Effect module functions b000-b099 (lane SL280)

The b017/b022 proposals were applied (see `docs/renamed-symbols.md`); b020 `fn_70_B94` -> `fx_trail_init_b020` by lane SL288 together with the port comment.
