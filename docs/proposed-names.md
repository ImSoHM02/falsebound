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
| 3. data labels `lbl_8XXXXXXX` used by game code | 137 | 126 | 11 | about 120 (the 50 scene offset tables, 60 skill-name strings, gxstate templates) |
| 4. effect-module-local functions | 0 | 0 | 0 | all (not reached) |

### Still open after lane SL283 (2026-10-28)

The `sure` rows were applied on 2026-10-26; lane SL283 re-read the `?` rows and applied 46 symbols and `MapScene.unk1088` (`docs/renamed-symbols.md`, "Batch of 2026-10-28 (lane SL283)"). What is left, with the reason:

**Old name used by the PC port** (`port/`; renaming needs the port side too, reviewed by the user):

| old | proposed | port reference | evidence |
|---|---|---|---|
| `fn_800A6D2C` | `game_set_unk25B` | `port/src/port_mouse_ui.c:1226` | setter of `GameData.unk25B`; meaning of the field not known (the getter `fn_800A6D40` waits with it) |
| `lbl_801D1078` | `movie_player` | `port/src/port_loop.c:339`, `:519`; `port/docs/fast-forward.md:71` | the movie player block (`MOVIE()`) |
| `lbl_8018CDF8` | `evt_texture_mrg_offsets` | `port/src/port_mods_layouts.c:100` (a string) | 10 offsets of the event load command with `Texture/EVENT.MRG` |
| `fn_800C21E0` | `cmenu_monster_msgs` | `port/docs/playability.md:432` | name and description message ids of an army monster for a `kind` |
| `fn_800C243C` | `cmenu_build_text_page` | `port/docs/mouse.md:162` | fills one page of the menu's `TextBlock` |
| `fn_800C3DE4` | `cmenu_draw_unit_view` | `port/src/port_selftest_mouse.c:793` (comment) | army slot of the formation drawn with `hud_draw_unit_panel` and the cursor box |
| `fn_800C4250` | `cmenu_draw_cursor_boxes` | `port/src/port_selftest_mouse.c:793` (comment) | dashed cursor boxes of the view |
| `fn_800B5EF8` / `fn_800B6414` | `battle_fx_special_attack` / `battle_fx_special_attack_weaken` | `port/tools/gen_pc_sources.py:137` (comment) | also still ambiguous: which one the player's special uses needs a check |
| `lbl_801BF6F0` | `battle_menu_codes` | `port/docs/team-departure-notes.md:39` | glyph buffers of the command menu's skill rows (`battle_menu_row_build`) |
| `CardMenu.unk1438` / `unk143C` | `cam_pitch` / `cam_yaw` | `port/src/port_autoplay.c:275`, `port/src/port_mouse_game.c:95`, `port/docs/mouse.md:260` | handbook 3.8 (C stick); the header comment says "yaw / pitch" for the pair: check `cmenu_update_camera` |

**Called from effect modules** (left while the effect lanes rename there): `fn_8009784C` `model_capture_end` (`model_pass_end()` wrapper after module model captures; 11 modules), `fn_800AD180` `battle_model_front_point` (`battle_mon_edge_point` with the battle camera's facing; 64 modules).

**Not provable yet:** `fn_800A6D40` (`game_get_unk25B`: getter of `GameData.unk25B`; still missing what region A's `mode_type` values mean), `GameData.unk25B` and `BattleState.unk3F4` (kept: unknown meaning, and a word with several jobs).

Scope 4 (effect-module-local `fn_NNN_XXXX`) is covered by the effect lanes below.

## Effect module functions of z020 and z171 (lane SL111, 2026-10-27)

The `sure` and `likely` rows of z020, z171 and z132 were applied by lane SL279 (2026-10-28; `docs/renamed-symbols.md`, "Effect-module batch of 2026-10-28") (z020 `fn_10_3374` by the orchestrator at the merge). The z042, b022 and b017 rows are still open.

Module-local (static) functions of the Gemini Elf modules, named after the library body each one is a variant of.

| old | proposed | confidence | reason |
|---|---|---|---|

| z042 `fn_15_3C54` | `fx_vz069_water_place_z042` | likely | the `fx_vz069_water_place` body with a 1000 x 1200 grid and a per-row/per-column lift |
| z042 `fn_15_1AE4` | `fx_z042_sheet_place` | likely | the sloping water sheet (flat, slope, curl) and its wave-moved second layer |
| z042 `fn_15_2258` | `fx_z042_sheet_draw` | likely | the sheet as textured quads, then as screen-copy quads |
| z042 `fn_15_2874`, `fn_15_2A48` | `fx_z042_drop_rings_place`, `_draw` | likely | the drop rings on the sheet: placement and their atlas squares |
| z042 `fn_15_3134`, `fn_15_3370` | `fx_z042_wall_place`, `fx_z042_wall_draw` | likely | the wobbled screen-plane wall and its screen-copy draw |
| z042 `fn_15_376C`, `fn_15_38F8` | `fx_z042_rise_place`, `fx_z042_rise_draw` | likely | the 80 rising drops on the screen plane |


## Effect module functions b000-b099 (lane SL280)

The b017/b022 proposals above were applied (see `docs/renamed-symbols.md`). Not applied:

| Symbol | Proposed | Confidence | Why not applied |
|---|---|---|---|
| b020 `fn_70_B94` | `fx_trail_init_b020` | sure | the trail start (`fx_trail_init.inc` with b020's constants); `port/tools/gen_effect_modules.py` names it in a comment, so it waits for a rename that also edits the port |
