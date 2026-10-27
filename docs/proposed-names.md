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

### Still open after the rename of 2026-10-26

The `sure` rows of sections 1-3, the unit renames, the prefixes, the dropped `#define` aliases, the font symbol size and the source comment were applied on 2026-10-26 (`docs/renamed-symbols.md`). The rows below are what is left:

- **Ambiguous, check before applying:** `battle_fx_special_attack_weaken` vs `battle_fx_special_attack` (the handbook and the header comment disagree on which is the player's special attack), the two card-mount helpers of `save.c` (`save_card_mount` / `save_card_mount_quiet`), `marshal_init_level_keep`, `roster_set_level`, `game_get_backup_block`, and every `?` row. `GameData.unk25B` and `BattleState.unk3F4` are deliberately left unnamed (unknown meaning, and a word with several jobs).
- Scope 4 (effect-module-local `fn_NNN_XXXX`) was not reached in this lane.

## 1. Functions

### `card_data.c` (game data, tables, roster)

Object prefixes follow the table or record each function reads (`rank_`, `monster_`, `marshal_`, `skill_`, `roster_`, `army_`, `formation_`, `mission_`); getters and setters of single `GameData` fields are `game_get_*`/`game_set_*` (like `game_memset`). Older CamelCase proposals in `docs/game-structs.md` (`Roster_Get`, `ArmySlot_Build`, ...) are folded in.

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800A51DC` | `game_get_backup_block` | ? | returns `GameData.skill_cards` and the 32-rounded size up to `player.slot`; the title copies this block out and back around the attract demo |
| `fn_800A5B7C` | `marshal_init_level_keep` | ? | like `marshal_init_level` (level -> exp -> growth) but used only by the challenge roster (`challenge_roster_init`); difference not read |
| `fn_800A6648` | `roster_set_level` | ? | level -> exp then `roster_grow` without the base-stat copy of `roster_init_from_def` (used by the challenge and further-hero set-ups) |
| `fn_800A6D2C` | `game_set_unk25B` | ? | setter of `GameData.unk25B` (no caller); read by region A `map_engage_step` as a mode type |
| `fn_800A6D40` | `game_get_unk25B` | ? | getter of `GameData.unk25B`; meaning of the field not known |

### `model.c`

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_80095364` | `model_pobj_hide` | ? | sets PObj flags 0xC000 (both cull bits) |
| `fn_8009784C` | `model_capture_end` | ? | `model_pass_end()` wrapper called after module model captures |

### `thp.c` (movie player)

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800CC020` | `movie_on_header_read` | ? | DVD callback: copies the read block to its destination and steps the stage when all pending reads are done (header/open stage reads) |
| `lbl_801D1078` | `movie_player` | ? | the player block (`MOVIE()`); check the symbol's extent before renaming |

### `save.c` (memory card)

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800D5330` | `save_card_mount` | sure | `CARDProbeEx`, `CARDMountAsync`, `CARDCheckAsync` step helper |
| `fn_800D5764` | `save_card_mount_quiet` | ? | the same chain with message 0x64A shown and one more result case (0x63B); which flow needs which is not read |

### `event.c` (event-script player)

Command handlers named after the opcode table of handbook 3.4 (handler table `evt_cmd_table`, opcode order 0..20).

| old | proposed | confidence | reason |
|---|---|---|---|
| `lbl_8018CDF8` | `evt_texture_mrg_offsets` | ? | 10 offsets used by the load command with `Texture/EVENT.MRG` (the source comment above it is misplaced) |

### Sound driver (`src/sound/*.cpp`)

Prefix `sd_` (the driver state is `g_sd`), so the driver's names never clash with the game's interface `snd_*` (`sound_if.c`) or the source-only inline helpers (`snd_cancel_class`, `snd_seq_begin`, ...). The evidence for every row is the address comment in the source and in `include/sound/driver.h`/`driver_internal.h`.

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800DB978` | `sd_set_settings` | ? | stores two driver settings (meaning of the two words not read) |

### `card_menu.c` (card menu "Team Make Up", scenes 1 and 2)

Prefix `cmenu_` (not `card_`, which would read as the memory card, `card_screen_*`). Possible unit name `game/card_menu.c`.

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800C204C` | `cmenu_draw_info_window` | ? | window at (304, 88) 320x156 with a message, an icon or a skill card by `kind`; also called from the battle HUD |
| `fn_800C21E0` | `cmenu_monster_msgs` | ? | the name and description message ids of an army monster for a `kind` (trait/skill/...); NULL record gives -1, -1 |
| `fn_800C243C` | `cmenu_build_text_page` | ? | fills one page of the menu's `TextBlock` (row names from `cmenu_rows`, skill and roster state) |
| `fn_800C2D4C` | `cmenu_draw_capture` | ? | quad textured from a texture slot (`prim_set_slot_tex`) at (x, y, w, h): the 3D preview behind the unit views |
| `fn_800C323C` | `cmenu_draw_picture_tile` | ? | picture (image `sub`) in a framed tile |
| `fn_800C3514` | `cmenu_draw_marshal_tile` | ? | marshal portrait in a framed tile |
| `fn_800C3B70` | `cmenu_draw_monster_detail` | ? | builds stats of one monster (marshal stats, `stats_compute`) and draws its unit panel |
| `fn_800C3DE4` | `cmenu_draw_unit_view` | ? | army slot of the current formation drawn with `hud_draw_unit_panel` and the cursor box |
| `fn_800C4250` | `cmenu_draw_cursor_boxes` | ? | dashed cursor boxes (`ui_box_queue_now`) of the view |
| `fn_800C48C8` | `cmenu_draw_skill_help` | ? | the selected skill card's description window |
| `fn_800C49FC` | `cmenu_draw_skill_list` | ? | the skill-card list (count, slots) |
| `fn_800C4BF4` | `cmenu_draw_equipped_skills` | ? | a monster's equipped skills |
| `fn_800C5CC0` | `cmenu_draw_score_row` | ? | one score row (`%10u`, `%2d`) |
| `fn_800C5ED0` | `cmenu_draw_challenge_scores` | ? | the challenge battles' score list (army slots, rows of `fn_800C5CC0`) |
| `fn_800C6A14` | `cmenu_draw_preview_shadow` | ? | a textured ground quad under preview model `idx` in the 3D pass |
| `fn_800C782C` | `cmenu_select_formation` | ? | builds the formation's stats, sorts, loads the previews |
| `fn_800C798C` | `cmenu_use_skill_card` | ? | uses skill card `inv` on the formation's monster `slot` (growth, fusion table `cmenu_fusion_rules`) |
| `fn_800C7C78` | `cmenu_list_usable_skills` | ? | which skill cards the monster may use (traits, fusion), into `skill_seen` |
| `fn_800C80AC` | `cmenu_build_army_slot` | ? | `army_slot_build` of a formation with a monster |
| `fn_800C81FC` | `cmenu_equip_skill` | ? | equips/unequips skill card `inv` in a monster's slot |
| `fn_800C9B08` | `cmenu_setup` | ? | loads pictures, palettes, terrain and time of day for the menu |
| `lbl_8017AAAC` | `cmenu_challenge_levels` | ? | start levels 99, 80, 60, 30, 1 by difficulty passed to `challenge_roster_init` |

### `hud.c` (map HUD helper library)

Prefix `hud_` for the drawing helpers; the arena-buffer getters get `map_` names (they serve the map scene and the save code). Possible unit name `game/hud.c` (its header is already `hud_types.h`-like; owner decision).

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_80026A70` | `hud_draw_system_icon` | ? | a fixed cell (144, 224) of system image 7 at x, y |
| `fn_80026BBC` | `hud_draw_picture_framed` | ? | whole image of group/index in a frame |
| `fn_8002AB14` | `hud_draw_tint` | ? | full-screen quad with a colour over texture slot (`prim_set_slot_tex_keep_mode`); no caller in game code |
| `fn_8002C6C4` | `hud_draw_msg_width` | ? | draws a message and returns its width |
| `fn_8002C8CC` | `hud_draw_msg` | ? | draws a message (left or centred by `half`) |

### `battle.c` (the battle, scene 3)

Prefix `battle_`; the AI choosers `battle_ai_*`; the per-target skill effects `battle_fx_*` and their mask runners `battle_run_*` (each runner waits for the effect module, applies the per-target function to every monster of the mask and shows popups). Most reasons quote the prototype comments in `include/game/battle.h`. Unit name: the file is the battle, not the effect modules; proposed `game/battle.c` (owner decision; the port's `gen_pc_sources.py` patches this file by name).

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800AD180` | `battle_model_front_point` | ? | `fn_800AD20C` with the battle camera's facing |
| `fn_800AD20C` | `battle_mon_edge_point` | ? | arena position plus half the model size rotated by `rot` |
| `fn_800B0110` | `battle_draw_image_ex_u8` | ? | twin of `battle_draw_image_ex` with a `u8` alpha (texture-keep path) |
| `fn_800B5EF8` | `battle_fx_special_attack` | sure | special attack damage |
| `fn_800B6414` | `battle_fx_special_attack_weaken` | ? | `ATK +- fx.eff_val` and status reductions; the handbook calls it the special attack, the header a variant of `fn_800B5EF8`: which one the player's special uses needs a check |
| `fn_800B786C` | `battle_mon_has_night_trait` | ? | an active trait of kind 0xE ("Night Adept" in the research labels) |
| `fn_800BB224` | `battle_ai_maybe_wait` | ? | 1 in 10: phase 0xC |
| `fn_800BB2BC` | `battle_ai_maybe_guard` | ? | 1 in 6: phase 0xB |
| `fn_800C0604` | `battle_has_stat_card_2` | ? | an equipped permanent stat card of sub effect 2 |
| `fn_800C0F48` | `battle_note_event` | ? | empty in the retail build; called with event codes 0, 5, 6, 0xA at results (a stripped log or statistics hook) |

### `map.c` (region A: the map scene, scene 6)

Prefix `map_`. Most reasons quote the function comments in the source; the scene hooks follow the scene table (handbook 1.5), and the CamelCase names of `docs/game-structs.md` (`Map_Enter`, `Map_Update`, ...) and lane CU's proposals (`facility_affordable`, `refill_affordable`, `heal_affordable`, `base_list_draw`) are folded in. Possible unit name `game/map.c` (owner decision; `include/game/map_types.h` already holds its types). The source-only helpers with `_b0b4`/`_cfec`/`_066c`/`_4008` suffixes (block markers of the coverage phase) are not symbols and are left to the rename pass.

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_80008668` | `map_engage_init` | ? | resets the engagement frame and sets up its sprites |

## 2. Struct fields

Only fields whose use is shown by the code (their header comments, the handbook or the functions above); the other placeholder fields (about 220 `unk*` without a comment, and every `pad*`) stay as they are. Renaming a field touches the decomp sources, the port and possibly the toolkit's descriptors (`dat_macros.h` users); `MonsterDef`/`MonsterRoster`/`GameData` fields are also data-mod member names of the PC port (`port/docs/mods.md`), so keep the old names as aliases there or rename both sides together.

| struct | offset | old | proposed | confidence | reason |
|---|---|---|---|---|---|
| `BattleState` | 0x3F4 | `unk3F4` | `unk3F4` | ? | keep: one word with several jobs (the open command window's side, a target mask in `battle_turn_step`, the flee chance accumulator of handbook 3.6); split or name after the uses are separated |
| `GameData` (`save.h`) | 0x25B | `unk25B` | `unk25B` | ? | keep: only `game_set_unk25B`/`game_get_unk25B` and region A's `mode_type` read it; meaning not proven |
| `MapScene` | 0x1088 | `unk1088` | `script_flags` | ? | bit 0 cleared at every interpreter step |
| `CardMenu` | 0x1438 | `unk1438` | `cam_pitch` | ? | handbook 3.8 says pitch (up to 0x3900); the header comment says "yaw / pitch" for the pair: check `cmenu_update_camera` |
| `CardMenu` | 0x143C | `unk143C` | `cam_yaw` | ? | handbook 3.8 (turned by the C stick) |

## 3. Data labels

Data labels that game and sound-driver code uses, with a clear meaning. The labels of the title, event-script, movie and card-menu units are in their function tables above. Region A's and the sound driver's main state objects already have source names through `#define`s in their headers (`g_map` = `g_map`, `g_map_units` = `g_map_units`, ..., `g_sd` = `g_sd`): applying them in `symbols.txt` lets the `#define`s go. The 50 per-scene offset tables of `model.c` (`lbl_8018B00C`..`lbl_8018C070`, members of `g_arena_scene_offsets`/`g_stage_scene_offsets`) and the 60 skill-name strings of `card_tables.c` (`lbl_80178D08`..`lbl_8017907D`) are left unnamed: they are only reached through their pointer tables, and per-entry names would add nothing.

| old | proposed | confidence | reason |
|---|---|---|---|
| `lbl_8018C338` | `gxcache_line_offs` | ? | last line-width offset of `gxcache_line_width` |
| `lbl_8018C339` | `gxcache_point_offs` | ? | last point-size offset of `gxcache_point_size` |
| `lbl_801BF6F0` | `battle_menu_codes` | ? | glyph buffers of the command menu's skill rows (`battle_menu_row_build`) |
| `lbl_80182328` | `hud_marshal_blink` | ? | blink alpha of a marker in `hud_draw_unit_marshal`, timed by `lbl_80195DC0` |
| `lbl_80182329` | `hud_monster_blink` | ? | the same in `hud_draw_unit_monster`, timed by `lbl_80195DC4` |
| `lbl_80195DC0` | `hud_marshal_blink_timer` | ? | frame counter of the blink |
| `lbl_80195DC4` | `hud_monster_blink_timer` | ? | frame counter of the blink |
| `lbl_8018E268` | `sd_seq_empty` | ? | an empty sequence list |


## Effect module functions of z020 and z171 (lane SL111, 2026-10-27)

Module-local (static) functions of the Gemini Elf modules, named after the library body each one is a variant of.

| old | proposed | confidence | reason |
|---|---|---|---|
| z171 `fn_37_3F7C`, z020 `fn_10_3F38` | `fx_scr80_orbit_place_z171`, `_z020` | sure | the `fx_orbit64_place` body (declarations and sums verbatim, SL116) for 32 streams of 9 points per elf (the scr80 orbit streams) |
| z171 `fn_37_4348` | `fx_scr80_orbit_draw_z171` | sure | the `fx_scr80_orbit_draw_z020` body at z171's offsets |
| z171 `fn_37_4840` | `fx_disc_draw_z171` | sure | the `fx_disc_draw_r1` body with per-elf colours |
| z020 `fn_10_47FC` | `fx_rings2_draw_z020` | likely | draws the two rings of `fx_rings2_pair_place` (colours scaled by alpha / 128) |
| z020 `fn_10_30CC` | `fx_mb_place_z020` | sure | the `fx_mb_place_r2` shape (16 rings of 33 points) |
| z171 `fn_37_4E9C` | `fx_sparks80_draw_z171` | likely | `fx_sparks64_draw_z267` for the 80 rising sparks of the current elf |
| z171 `fn_37_5C20`, z020 `fn_10_602C` | `fx_dst_sparks_draw_z171`, `_z020` | likely | the sparks at the target point, two squares per spark (second one blend 2) |
| z171 `fn_37_6294` | `fx_ch125_rays_draw_z171` | sure | the `fx_ch125_rays_draw` body |
| z171 `fn_37_1068`, z020 `fn_10_10F8` | `fx_scr80_init_z171`, `_z020` | likely | the scr80 start (`scr80_init.inc`) with a second elf: textures, picture halves, the per-elf streams, rings, sparks and light |
| z171 `fn_37_2068`, z020 `fn_10_2058` | `fx_scr80_step_z171`, `_z020` | likely | one frame for both elves (the `fx_scr80_step` shape with a per-elf beam transform and the stage machine) |
| z171 `fn_37_5210`, z020 `fn_10_55F4` | `fx_picture_halves_draw_z171`, `_z020` | likely | the grey fade and the two sliding picture halves, then the tinted screen copy over them |
| z020 `fn_10_3374` | `fx_mb_draw_z020` | likely | the shell draw (16 rings of the `fx_mb_draw` body on z020's work area) |
| z020 `fn_10_4F08` | `fx_hand_sparks_draw_z020` | likely | the 2 x 80 rising sparks at the hands, a tinted square then a textured cell from a 4 x 2 atlas |
| z020 `fn_10_48`, z171 `fn_37_48` | `fx_z020_init_models`, `fx_z171_init_models` | likely | the start-of-effect controller reset and the model/target lists (elf and the two hand monsters) |
| z132 `fn_30_1650` | `fx_z132_beam_step` | likely | one frame of the beam (the `fx_scr80_step` shape with two strand lines aimed at the b slots) |
| z132 `fn_30_4C04` | `fx_z132_col_init` | likely | the column start (work-area constants: 2.5, 10, 0.2, colours) |
| z132 `fn_30_5000` | `fx_z132_col_step` | likely | one frame of the column (aim from attachment point 1 to 0, orbit streams and strand line 0, fade-out) |

| z042 `fn_15_3C54` | `fx_vz069_water_place_z042` | likely | the `fx_vz069_water_place` body with a 1000 x 1200 grid and a per-row/per-column lift |
| z042 `fn_15_1AE4` | `fx_z042_sheet_place` | likely | the sloping water sheet (flat, slope, curl) and its wave-moved second layer |
| z042 `fn_15_2258` | `fx_z042_sheet_draw` | likely | the sheet as textured quads, then as screen-copy quads |
| z042 `fn_15_2874`, `fn_15_2A48` | `fx_z042_drop_rings_place`, `_draw` | likely | the drop rings on the sheet: placement and their atlas squares |
| z042 `fn_15_3134`, `fn_15_3370` | `fx_z042_wall_place`, `fx_z042_wall_draw` | likely | the wobbled screen-plane wall and its screen-copy draw |
| z042 `fn_15_376C`, `fn_15_38F8` | `fx_z042_rise_place`, `fx_z042_rise_draw` | likely | the 80 rising drops on the screen plane |

| z132 `fn_30_D4C` | `fx_z132_beam_init` | likely | the beam start (`scr80_init.inc` at the beam's offsets, lane SL124) |
| z132 `fn_30_39B8` | `fx_orbit64b_draw_z132` | sure | the `fx_orbit64b_draw` body for 32 streams of 8 strips, depth 0 (lane SL124) |
| z132 `fn_30_4228`, `fn_30_60E8` | `fx_strands32_place_z132`, `fx_strands32_place_z132b` | sure | the `fx_strands32_place_z110` body (9 points; beam: current line, height 2x; column: line 0, height 1.2x) |
| z132 `fn_30_465C`, `fn_30_6508` | `fx_streams32_draw_z132`, `fx_streams32_draw_z132b` | sure | the `fx_streams32_draw_z110` body in a strand line's frame (8 strips, width and alpha halved on odd frames) |
| z132 `fn_30_5D08` | `fx_orbit64b_draw_z132b` | sure | the `fx_orbit64b_draw` body for the column's 16 orbit streams (width/alpha halved on odd frames, depth 4 * z) |
| b022 `fn_72_388`, `fn_72_580`, `fn_72_13B0` | `fx_trail_init_b022`, `fx_b022_init`, `fx_b022_update` | likely | the trail start (`fx_trail_init_b022.inc`), the effect start, the per-frame step (lane SL151) |
| b022 `fn_72_24A4`, `fn_72_2720` | `fx_b022_column_place`, `fx_b022_column_draw` | likely | the six columns of 33 points |
| b022 `fn_72_2CA8`, `fn_72_2F18` | `fx_b022_disc_place`, `fx_b022_disc_draw` | likely | the end discs (draw: the `fx_b7_disc_draw` shape) |
| b022 `fn_72_3374`, `fn_72_35D8` | `fx_b022_ring_place`, `fx_b022_ring_draw` | likely | the sparkle rings |
| b022 `fn_72_3908`, `fn_72_3ACC`, `fn_72_3E68`, `fn_72_1D60` | `fx_b022_helix_place`, `fx_b022_helix_draw`, `fx_b022_lattice_place`, `fx_b022_u_place` | likely | helices, lattice, the stacked rings |
| b017 `fn_67_448`, `fn_67_644`, `fn_67_968` | `fx_trail_init_b017`, `fx_b017_init_a`, `fx_b017_init_b` | likely | the trail start (`fx_trail_init.inc` with b017's constants) and the starts of the two parts (lane SL156) |
| b017 `fn_67_1200`, `fn_67_3B5C` | `fx_b017_update_a`, `fx_b017_update_b` | likely | the per-frame steps of the first part (line, bands, helices, halo, light) and the second (dome, two ring sets) |
| b017 `fn_67_1D68`, `fn_67_283C`, `fn_67_3FB4` | `fx_b017_line_place`, `fx_b017_helix_place`, `fx_b017_dome_place` | likely | the sagging guide line (17 points), the two 48-point helices, the 17 x 17 dome |
| b017 `fn_67_470C`, `fn_67_4EFC` | `fx_b017_rings_a_place`, `fx_b017_rings_b_place` | likely | the two ring sets of the second part (five rings, 2 x 9 and 3 x 17 points) |
| b017 `fn_67_3298`, `fn_67_35E8` | `fx_trails2p_step`, `fx_trails2p_draw` | likely | `fx_trails_step` with the `_r1` place and a one-quad-per-trail draw |
| b017 `fn_67_1EA8` | `fx_b017_line_draw` | likely | draws the 17-point guide line as four `fx_line_quads` bands per segment (exact, SL162) |
| b017 `fn_67_4174`, `fn_67_4934`, `fn_67_5130` | `fx_b017_dome_draw`, `fx_b017_rings_a_draw`, `fx_b017_rings_b_draw` | likely | the three scrolling-texture quad draws of the second part (dome 16 x 16, ring pairs, ring triples; 4174 and 5130 exact, SL159) |
