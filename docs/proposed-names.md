# Proposed symbol names

Names that workers proposed for matched units, not yet applied to `config/GYFEA4/symbols.txt`. Renaming a symbol means changing `symbols.txt` and every use in `src/`, `include/`, the PC port, the toolkit and the living docs in one commit. Do it in a batch at a quiet point (few workers in flight), because an in-flight worker that still uses the old `fn_`/`lbl_` name would see relocation-name mismatches in objdiff.

Names are proposals inferred from the code; they can be refined later. Use `snake_case` with a subsystem prefix (`cam_`, `model_`, `gfx_`, `snd_`, `scene_`, ...).

**The entries applied by the batch renames of 2026-10-18 and 2026-10-26 moved to `docs/renamed-symbols.md`** (old name, new name, unit; the second batch also renamed the anonymous units: `battle.c` -> `battle.c`, `map.c` -> `map.c`, ...). What is left: the prototype notes, and lane N1's `?` rows and ambiguous pairs below.

`particle_init.c` (formerly `unit_800A2BA8.c`, renamed by RD13) is the particle-system init (`particle_init`); the evidence favours keeping it as its own unit rather than folding it into `math.c` or `light.c`.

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

## BattleState multi-job words (lane SL306, 2026-10-29; proposal, for an orchestrator ruling)

All uses are in `battle.c` (117) plus `port/src/port_autoplay.c:448`, `port_loop.c:254-255`, `port_mouse_ui.c:548-573` (`unk3F4`, `unk3F8`, `unk3FC` only; any rename of those
goes with the port side).

- `unk3F4` (s32): (a) a side*8 target mask: combo and summon targets (`battle_ai_combo`, phase 0x6x `acting_latch | bit`,
  `battle_cam_place`, `battle_fx_summon_targets`, `battle_draw_hud`), the filtered target mask of the target picker
  (`battle_mask_filter(unk3FC, ...)`); (b) the info window's side (phase 9, `battle_draw_action_hud`, toggled `% 2`);
  (c) the flee chance in percent (phase 0xA `energy * 20 + 50`, `battle_flee_roll`); (d) the result flag `out` of
  phase 0x80 (read in 0x81); (e) a skill's value (phase 0x6B; `battle_fx_summon` reads it as an id). A union of
  `s32` views (`target_mask`, `info_side`, `flee_chance`, `result`, `skill_value`) is byte-identical (same type and
  offset, every access a plain `lwz`/`stw`) but natural only if the original had one; one neutral name such as
  `work_a` with the jobs in a comment is the smaller change.
- `unk3F8` (s32): combo id (`battle_ai_combo`, phase 0x6x, `battle_fx_summon_targets`), the info window's monster
  column 0..2 (phase 9, cursor `% 3`, `battle_draw_action_hud` `x = v * 0x57 + 0x1D`), the arena/event index
  `v - 0xA1 + side * 3` (`battle_build_arena`, `evt_start_id`), 0 in the flee phases. Same verdict: an `s32` union is
  byte-identical; proposed `work_b`.
- `unk3FC` (u8): target-filter mode 0/1/2 with bit 2 "not the actor" (phases 0x17/0x1C+/0x45+, `battle_mask_filter`),
  the summoning monster (`battle_run_summon_targets`, `battle_queue_reset`, `snd_group_loaded`), the info window's page
  0..2 (`hud_draw_unit_panel`, `cmenu_monster_msgs`, `cmenu_draw_info_window`, cursor `% 3`), the flee result (0x72-0x74).
  A `u8` union is byte-identical; proposed `work_c`.
- **Applied 2026-10-29 (orchestrator):** `unk404[3]` split into `next_phase`, `after_phase`, `hud_hold` (every use had a constant index; byte-identical). Was: `unk404[3]` (u8): not multi-job but three bytes with one job each: `[0]` the phase to run next (`b->phase = [0]`;
- **Ruling 2026-10-29 (orchestrator):** `unk3F4`, `unk3F8`, `unk3FC` stay `unk*`: neutral names (`work_a`..) add nothing, and named-union views would be a console-only header shape with no evidence that the original had them. **Reversed 2026-11-15 (orchestrator, readability pass RD6):** renamed `phase_scratch`, `phase_arg`, `phase_mode`: the names say what they are (per-phase work words, every job listed in their header comment), which `unk` did not; no union views. The port renames its users (`port_autoplay.c`, `port_loop.c`, `port_mouse_ui.c`) at its next pin bump.
  0x17 attack, 0x1C+kind special, 0x45+effect skill card, 0x4D combo, ...), `[1]` the phase after it (4 or 0xD),
  `[2]` a hold timer of the HUD fade (10 frames after `plate_fade` reaches 0 or 0x80 on an AI turn; `battle_update`).
  Proposed split `u8 next_phase; u8 after_phase; u8 hud_hold;` (constant indices only, so the split should be
  byte-identical; needs a build check).
