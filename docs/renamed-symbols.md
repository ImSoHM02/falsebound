# Renamed symbols

The batch rename of 2026-10-18 applied the names collected in `docs/proposed-names.md` to `config/GYFEA4/symbols.txt`, the decomp sources, the PC port, the toolkit and the living docs. Older notes (`docs/matching-log.md`, the run findings in `docs/effect-lib.md`, commit messages) still quote the old `fn_`/`lbl_` names: look them up here. Names nobody has proposed yet keep their `fn_`/`lbl_` form. Effect-module-local names (`fn_NN_xxxx`) were not part of this rename. A second batch on 2026-10-26 (section "Batch rename of 2026-10-26" at the end) named 835 more symbols and 44 struct fields and renamed the anonymous units (`effect.c` -> `battle.c`, `unit_800060C8.c` -> `map.c`, ...).

## How the proposals were turned into names

- Every name is `snake_case` with a subsystem prefix (`cam_`, `model_`, `gfx_`, `gxcache_`, `prim_`, `tex_slot_`, `snd_`, `dvd_`, `scene_`, `sys_`, `dbg_`, ...). Proposals written as `Subsystem_CamelCase` were converted (`Cam_GetEye` -> `cam_get_eye`), and trailing descriptions were dropped.
- Where two tables proposed different names for one symbol, the table of the symbol's own unit won over the `main.c` table, and the later batch over the earlier one (model batch 2 over batch 1).
- Changed after reading the code:
  - `fn_8009FAD4`: `main.c`'s `Quad_SetBlend` was wrong; it stores a matrix index in the prim flags: `prim_set_mtx` (gxstate table).
  - `fn_8009F69C` (`Quad_BindSnapshot`): `prim_set_main_tex` (binds the main texture slot through `prim_set_tex_keep_mode`).
  - `fn_8009F6DC` (`Snapshot_Capture`): `tex_slot_main_capture`; `fn_800A1A44` (`Gfx2D_EndPass`): `gfx_end_frame`, the pair of `gfx_begin_frame`.
  - The wildcard entries `GxCmd_*_Record` / `Gfx_Queue*` got the GX state each records: `gfx_cmd_line_width_record`, `_alpha_update_`, `_color_update_`, `_tex_capture_record` and `gfx_queue_line_width`, `_alpha_update`, `_color_update`, `_tex_capture`; `g_gxcache_*` (`lbl_801BBD38`..`lbl_801BBD70`) got one name per cached state, after the `gxcache_*` function that reads it.
  - The game's out-of-line copies of HSD inlines got game names instead of `HSD_*` ones, so they never clash with the HSD headers: `fn_80093800` `cam_cobj_set_viewing_mtx`, `fn_80094718`/`fn_80094758`/`fn_800947A8` `game_obj_unref`/`game_obj_destroy`/`game_obj_ref_dec`; likewise `fn_800932E8` `cam_cobj_copy_inv_view_mtx`, `fn_80097C80` `model_jobj_blend_tree`, and the model helpers `model_blend_angle`, `model_lerp2`, `model_anim_set_frames`, `model_anim_set_rate`.
  - `fn_8009EEB4` (`sys_init`): `sys_core_init`, so it does not read as the unit `sys_init.c`. `Debug_Nop1`-`3`: `dbg_nop1`-`3`, `CamFx_*`: `cam_fx_*`.
- Source-side names that went with them: `model.c`'s `g_model_aux` is now `g_model_afterimages`, the hub's `g_script` is `g_hub_script`, and the `#define` aliases (`g_sys`, `g_model_slots`, `g_hub`) are gone. `lbl_800EC950` (`s_gx_prim_types`) exists only in the source (`symbols.txt` covers it with `lbl_800EC934`). dtk's 0x104-byte `lbl_80195F7C` was split into the hub's four objects (`g_hub_script`, `hub_panel`, `hub_panel_cur`, `hub_icon_state`).
- Split as well as renamed: dtk's 0x118-byte `lbl_800EBFE0` is the int-to-float constant `float_magic_2p52` (0x4330000000000000, 8 bytes, local) followed by `asset_path.c`'s nine anonymous path literals `Texture/0_system/icon.tpl` .. `Texture/6_base/s%03d.tpl` (now `lbl_800EBFE8` .. `lbl_800EC0DC`, `data:string`, named like the unit's other literals); dtk's 8-byte `lbl_801BBC68` is the scene core's statics `dbg_x` (0x801BBC68) and `dbg_y` (0x801BBC6C), and `lbl_8018C140`/`lbl_8018C144` are `dbg_vx`/`dbg_vy` (all local; read from the debug-overlay bounce in `fade_screen_text`: x is offset by 320 and bounded at 240, y by 240 and 160).
- Not applied then: the unit renames (`fade.c`, `hub.c`); they came with the second batch ("Batch rename of 2026-10-26" below).

## Table

| Old | New | Unit |
|---|---|---|
| `fn_8008F8D4` | `asset_bind_texture` | `asset_path.c` |
| `fn_8008FB24` | `asset_alloc_tex_map` | `asset_path.c` |
| `fn_8008FC38` | `asset_reset_tex_maps` | `asset_path.c` |
| `fn_8008FC84` | `asset_get_image` | `asset_path.c` |
| `fn_8008FD14` | `asset_release` | `asset_path.c` |
| `fn_8008FDBC` | `tpl_unpack` | `asset_path.c` |
| `fn_8008FE98` | `asset_on_loaded` | `asset_path.c` |
| `fn_8008FF08` | `asset_load_file` | `asset_path.c` |
| `fn_8009005C` | `asset_load` | `asset_path.c` |
| `fn_80090654` | `asset_on_picture_archive_loaded` | `asset_path.c` |
| `fn_80090724` | `asset_load_picture_archive` | `asset_path.c` |
| `fn_80090790` | `asset_free` | `asset_path.c` |
| `fn_8009087C` | `asset_new_entry` | `asset_path.c` |
| `fn_80090918` | `game_memset` | `asset_path.c` |
| `fn_80090970` | `asset_find_loaded` | `asset_path.c` |
| `fn_800909F0` | `asset_find` | `asset_path.c` |
| `fn_80090AA8` | `asset_register` | `asset_path.c` |
| `fn_80090B94` | `asset_init` | `asset_path.c` |
| `lbl_8018AD90` | `asset_load_mode` | `asset_path.c` |
| `lbl_8018AD98` | `asset_path_formats` | `asset_path.c` |
| `lbl_8018ADBC` | `asset_archive_names` | `asset_path.c` |
| `lbl_8018ADE0` | `asset_system_offsets` | `asset_path.c` |
| `lbl_8018AE00` | `asset_event_offsets` | `asset_path.c` |
| `lbl_8018AE28` | `asset_effect_offsets` | `asset_path.c` |
| `lbl_801B7478` | `asset_state` | `asset_path.c` |
| `fn_80093064` | `cam_hud_depth` | `camera.c` |
| `fn_800930D8` | `cam_get_billboard_mtx` | `camera.c` |
| `fn_8009312C` | `cam_get_eye_angles` | `camera.c` |
| `fn_80093180` | `cam_get_projection_mtx44` | `camera.c` |
| `fn_80093290` | `cam_get_inv_view_mtx_ptr` | `camera.c` |
| `fn_800932B4` | `cam_copy_inv_view_mtx` | `camera.c` |
| `fn_800932E8` | `cam_cobj_copy_inv_view_mtx` | `camera.c` |
| `fn_8009331C` | `cam_get_view_mtx_ptr` | `camera.c` |
| `fn_80093340` | `cam_copy_view_mtx` | `camera.c` |
| `fn_80093374` | `cam_copy_slot_view_mtx` | `camera.c` |
| `fn_800933BC` | `cam_get_aspect` | `camera.c` |
| `fn_80093470` | `cam_get_focal_length` | `camera.c` |
| `fn_80093548` | `cam_get_eye_distance` | `camera.c` |
| `fn_800935A8` | `cam_stop_model_cam` | `camera.c` |
| `fn_800935F8` | `cam_is_model_cam_playing` | `camera.c` |
| `fn_8009360C` | `cam_update_model_cam` | `camera.c` |
| `fn_80093800` | `cam_cobj_set_viewing_mtx` | `camera.c` |
| `fn_8009386C` | `cam_start_model_cam` | `camera.c` |
| `fn_800938FC` | `cam_fx_cancel` | `camera.c` |
| `fn_800939B8` | `cam_fx_update` | `camera.c` |
| `fn_80093BE4` | `cam_fx_find_free` | `camera.c` |
| `fn_80093C50` | `cam_fx_start` | `camera.c` |
| `fn_80093DD4` | `cam_fx_clear_all` | `camera.c` |
| `fn_80093E40` | `cam_pop` | `camera.c` |
| `fn_80093F48` | `cam_push` | `camera.c` |
| `fn_80094100` | `cam_set_eye_interest` | `camera.c` |
| `fn_800941A0` | `cam_set_interest_rel` | `camera.c` |
| `fn_8009421C` | `cam_set_interest` | `camera.c` |
| `fn_80094298` | `cam_get_interest` | `camera.c` |
| `fn_800942F0` | `cam_set_eye_rel` | `camera.c` |
| `fn_8009436C` | `cam_set_eye` | `camera.c` |
| `fn_800943E8` | `cam_get_eye` | `camera.c` |
| `fn_80094440` | `cam_end_current` | `camera.c` |
| `fn_80094460` | `cam_select` | `camera.c` |
| `fn_800944B4` | `cam_get_cobj` | `camera.c` |
| `fn_80094544` | `cam_get_slot` | `camera.c` |
| `fn_80094584` | `cam_init_hud_slot` | `camera.c` |
| `fn_80094718` | `game_obj_unref` | `camera.c` |
| `fn_80094758` | `game_obj_destroy` | `camera.c` |
| `fn_800947A8` | `game_obj_ref_dec` | `camera.c` |
| `fn_800947E4` | `cam_init_3d_slot` | `camera.c` |
| `fn_800949A8` | `cam_init` | `camera.c` |
| `lbl_8018AE98` | `g_cur_model_cam` | `camera.c` |
| `lbl_8018AE9C` | `g_cur_cam_slot` | `camera.c` |
| `lbl_801B9AF0` | `g_cam_stack_depth` | `camera.c` |
| `lbl_801B9AF4` | `g_cam_effects` | `camera.c` |
| `lbl_801B9BF4` | `g_cam_stack` | `camera.c` |
| `lbl_801BA8B4` | `g_cam_slots` | `camera.c` |
| `fn_80091BF4` | `dvd_file_exists` | `dvd_file.c` |
| `fn_80091CA4` | `dvd_memmove` | `dvd_file.c` |
| `fn_80091DAC` | `dvd_group_find` | `dvd_file.c` |
| `fn_80091ED4` | `dvd_group_find_id` | `dvd_file.c` |
| `fn_80091EF8` | `dvd_read_callback` | `dvd_file.c` |
| `fn_80091F50` | `dvd_request_finish` | `dvd_file.c` |
| `fn_80092058` | `dvd_request_pick` | `dvd_file.c` |
| `fn_8009209C` | `dvd_request_start` | `dvd_file.c` |
| `fn_80092264` | `dvd_loader_step` | `dvd_file.c` |
| `fn_8009230C` | `dvd_loader_thread` | `dvd_file.c` |
| `fn_8009233C` | `dvd_loader_wake` | `dvd_file.c` |
| `fn_800923C0` | `dvd_loader_tick` | `dvd_file.c` |
| `fn_80092404` | `dvd_loader_pause` | `dvd_file.c` |
| `fn_80092488` | `dvd_request_find` | `dvd_file.c` |
| `fn_80092530` | `dvd_request_find_id` | `dvd_file.c` |
| `fn_80092554` | `dvd_any_pending` | `dvd_file.c` |
| `fn_800925A8` | `dvd_request_free` | `dvd_file.c` |
| `fn_8009262C` | `dvd_request_alloc` | `dvd_file.c` |
| `fn_800926BC` | `dvd_path_normalize` | `dvd_file.c` |
| `fn_80092740` | `dvd_request_queue` | `dvd_file.c` |
| `fn_80092884` | `dvd_request_queue_simple` | `dvd_file.c` |
| `fn_800928C8` | `dvd_drive_status` | `dvd_file.c` |
| `fn_800928E8` | `dvd_loader_shutdown` | `dvd_file.c` |
| `fn_80092944` | `dvd_loader_init` | `dvd_file.c` |
| `lbl_801B7500` | `game_dvd` | `dvd_file.c` |
| `fn_800A8684` | `effect_get_arg_c` | `effect_module.c` |
| `fn_800A8694` | `effect_set_arg_c` | `effect_module.c` |
| `fn_800A86A4` | `effect_get_arg_b` | `effect_module.c` |
| `fn_800A86B4` | `effect_set_arg_b` | `effect_module.c` |
| `fn_800A86C4` | `effect_set_delay` | `effect_module.c` |
| `fn_800A8750` | `effect_slot_age` | `effect_module.c` |
| `fn_800A879C` | `effect_slot_result` | `effect_module.c` |
| `fn_800A87E4` | `effect_slots_status` | `effect_module.c` |
| `fn_800A88F0` | `effect_slot_status` | `effect_module.c` |
| `fn_800A8974` | `effect_slot_set_pause` | `effect_module.c` |
| `fn_800A89F4` | `effect_free_slots` | `effect_module.c` |
| `fn_800A8A7C` | `effect_slot_free` | `effect_module.c` |
| `fn_800A8BA8` | `effect_start` | `effect_module.c` |
| `fn_800A8D74` | `effect_start_simple` | `effect_module.c` |
| `fn_800A8D9C` | `effect_update` | `effect_module.c` |
| `fn_800A8F48` | `effect_module_read_done` | `effect_module.c` |
| `fn_800A90AC` | `effect_module_load` | `effect_module.c` |
| `fn_800A93E0` | `effect_module_mark_idle` | `effect_module.c` |
| `fn_800A9498` | `effect_module_revive` | `effect_module.c` |
| `fn_800A9504` | `effect_module_find` | `effect_module.c` |
| `fn_800A95EC` | `effect_module_unload` | `effect_module.c` |
| `fn_800A9700` | `effect_module_search` | `effect_module.c` |
| `fn_800A9830` | `effect_module_set_dir` | `effect_module.c` |
| `fn_800A98C4` | `effect_module_init` | `effect_module.c` |
| `lbl_801BF220` | `g_effect_modules` | `effect_module.c` |
| `fn_800A4CB0` | `fog_disable` | `fog.c` |
| `fn_800A4CD8` | `fog_apply` | `fog.c` |
| `fn_800A4D38` | `fog_set` | `fog.c` |
| `fn_800A4ED8` | `fog_release` | `fog.c` |
| `fn_800A4F18` | `fog_set_simple` | `fog.c` |
| `fn_800A4F40` | `fog_init` | `fog.c` |
| `lbl_801BCA00` | `game_fog` | `fog.c` |
| `fn_8009F10C` | `game_tev_get_stage` | `gxstate.c` |
| `fn_8009F234` | `game_blend_get` | `gxstate.c` |
| `fn_8009F260` | `efb_tex_capture` | `gxstate.c` |
| `fn_8009F330` | `tex_buf_free` | `gxstate.c` |
| `fn_8009F350` | `tex_buf_alloc` | `gxstate.c` |
| `fn_8009F404` | `tex_buf_alloc_screen` | `gxstate.c` |
| `fn_8009F4EC` | `tex_slot_get` | `gxstate.c` |
| `fn_8009F518` | `tex_slot_capture` | `gxstate.c` |
| `fn_8009F570` | `tex_slots_free_scratch` | `gxstate.c` |
| `fn_8009F5F4` | `tex_slots_init_scratch` | `gxstate.c` |
| `fn_8009F69C` | `prim_set_main_tex` | `gxstate.c` |
| `fn_8009F6CC` | `tex_slot_main_get` | `gxstate.c` |
| `fn_8009F6DC` | `tex_slot_main_capture` | `gxstate.c` |
| `fn_8009F728` | `tex_slot_main_init` | `gxstate.c` |
| `fn_8009F774` | `prim_set_layers` | `gxstate.c` |
| `fn_8009F7DC` | `prim_set_tex` | `gxstate.c` |
| `fn_8009F914` | `prim_set_tex_keep_mode` | `gxstate.c` |
| `fn_8009F9EC` | `prim_set_blend` | `gxstate.c` |
| `fn_8009FA6C` | `prim_set_blend_mode` | `gxstate.c` |
| `fn_8009FAD4` | `prim_set_mtx` | `gxstate.c` |
| `fn_8009FB34` | `prim_set_flag_bits` | `gxstate.c` |
| `fn_8009FB84` | `gfx_draw_screen_copy` | `gxstate.c` |
| `fn_8009FCE8` | `gfx_draw_main_tex_fullscreen` | `gxstate.c` |
| `fn_8009FE20` | `gfx_fill_backdrop` | `gxstate.c` |
| `fn_8009FEF0` | `gfx_set_z_mode` | `gxstate.c` |
| `fn_8009FF10` | `gxcache_z_mode` | `gxstate.c` |
| `fn_8009FF78` | `gxcache_dst_alpha` | `gxstate.c` |
| `fn_800A0020` | `gxcache_dither` | `gxstate.c` |
| `fn_800A0074` | `gxcache_point_size` | `gxstate.c` |
| `fn_800A011C` | `gxcache_line_width` | `gxstate.c` |
| `fn_800A01D4` | `gfx_cmd_line_width_record` | `gxstate.c` |
| `fn_800A0298` | `gfx_queue_line_width` | `gxstate.c` |
| `fn_800A0320` | `gxcache_alpha_update` | `gxstate.c` |
| `fn_800A0374` | `gfx_cmd_alpha_update_record` | `gxstate.c` |
| `fn_800A0428` | `gfx_queue_alpha_update` | `gxstate.c` |
| `fn_800A04A0` | `gxcache_color_update` | `gxstate.c` |
| `fn_800A04F4` | `gfx_cmd_color_update_record` | `gxstate.c` |
| `fn_800A05A8` | `gfx_queue_color_update` | `gxstate.c` |
| `fn_800A0600` | `gxcache_tev_swap_mode` | `gxstate.c` |
| `fn_800A06A8` | `gxcache_tev_swap_table` | `gxstate.c` |
| `fn_800A077C` | `gfx_cmd_tex_capture_record` | `gxstate.c` |
| `fn_800A0848` | `gfx_queue_tex_capture` | `gxstate.c` |
| `fn_800A0A5C` | `gfx_submit_at` | `gxstate.c` |
| `fn_800A0B60` | `mem_copy_halfwords` | `gxstate.c` |
| `fn_800A0BE4` | `gfx_submit` | `gxstate.c` |
| `fn_800A0C3C` | `gfx_draw_prim` | `gxstate.c` |
| `fn_800A124C` | `gxcache_blend_mode` | `gxstate.c` |
| `fn_800A130C` | `gxcache_alpha_compare` | `gxstate.c` |
| `fn_800A1388` | `gxcache_tev_order` | `gxstate.c` |
| `fn_800A14A4` | `gxcache_tev_stage` | `gxstate.c` |
| `fn_800A15B8` | `gxcache_tex_count` | `gxstate.c` |
| `fn_800A166C` | `gxcache_current_mtx` | `gxstate.c` |
| `fn_800A16CC` | `gxcache_chan_mat_color` | `gxstate.c` |
| `fn_800A1774` | `gxcache_vtx_color` | `gxstate.c` |
| `fn_800A181C` | `gfx_replay_node` | `gxstate.c` |
| `fn_800A1940` | `gfx_replay_ot` | `gxstate.c` |
| `fn_800A19A4` | `gfx_ot_init` | `gxstate.c` |
| `fn_800A1A44` | `gfx_end_frame` | `gxstate.c` |
| `fn_800A1A9C` | `gfx_set_2d_state` | `gxstate.c` |
| `fn_800A1E80` | `gfx_begin_frame` | `gxstate.c` |
| `lbl_800EC928` | `s_blend_modes` | `gxstate.c` |
| `lbl_800EC934` | `s_tev_stage_inputs` | `gxstate.c` |
| `lbl_800EC950` | `s_gx_prim_types` | `gxstate.c` |
| `lbl_800EC96C` | `s_gx_pos_mtx_ids` | `gxstate.c` |
| `lbl_800EC98C` | `s_gx_tex_mtx_ids` | `gxstate.c` |
| `lbl_801BBD38` | `g_gxcache_vtx_color` | `gxstate.c` |
| `lbl_801BBD39` | `g_gxcache_current_mtx` | `gxstate.c` |
| `lbl_801BBD3A` | `g_gxcache_tex_count` | `gxstate.c` |
| `lbl_801BBD3B` | `g_gxcache_color_update` | `gxstate.c` |
| `lbl_801BBD3C` | `g_gxcache_alpha_update` | `gxstate.c` |
| `lbl_801BBD3D` | `g_gxcache_dither` | `gxstate.c` |
| `lbl_801BBD3E` | `g_gxcache_dst_alpha_enable` | `gxstate.c` |
| `lbl_801BBD3F` | `g_gxcache_dst_alpha` | `gxstate.c` |
| `lbl_801BBD40` | `g_gxcache_z_mode` | `gxstate.c` |
| `lbl_801BBD41` | `g_gxcache_alpha_compare` | `gxstate.c` |
| `lbl_801BBD42` | `g_gxcache_line_width` | `gxstate.c` |
| `lbl_801BBD43` | `g_gxcache_point_size` | `gxstate.c` |
| `lbl_801BBD44` | `g_gxcache_blend` | `gxstate.c` |
| `lbl_801BBD48` | `g_gxcache_swap_tex` | `gxstate.c` |
| `lbl_801BBD4C` | `g_gxcache_swap_ras` | `gxstate.c` |
| `lbl_801BBD50` | `g_gxcache_swap_table` | `gxstate.c` |
| `lbl_801BBD58` | `g_gxcache_tex_map` | `gxstate.c` |
| `lbl_801BBD5C` | `g_gxcache_tex_coord` | `gxstate.c` |
| `lbl_801BBD60` | `g_gxcache_tev_in` | `gxstate.c` |
| `lbl_801BBD70` | `g_gxcache_mat_color` | `gxstate.c` |
| `lbl_801BBD74` | `g_gfx_state` | `gxstate.c` |
| `lbl_801BC07C` | `g_efb_tex_slots` | `gxstate.c` |
| `lbl_801BC08C` | `g_gfx_ot` | `gxstate.c` |
| `fn_800A36B0` | `light_end` | `light.c` |
| `fn_800A3740` | `light_begin` | `light.c` |
| `fn_800A1FB8` | `math_plane_intersect_line` | `math.c` |
| `fn_800A2080` | `math_plane_distance` | `math.c` |
| `fn_800A20F4` | `math_plane_from_points` | `math.c` |
| `fn_800A222C` | `math_segment_intersect_2d` | `math.c` |
| `fn_800A2310` | `math_centroid` | `math.c` |
| `fn_800A24CC` | `math_view_depth` | `math.c` |
| `fn_800A2514` | `math_cam_to_world` | `math.c` |
| `fn_800A2570` | `math_image_plane_to_world` | `math.c` |
| `fn_800A2598` | `math_prim_to_view` | `math.c` |
| `fn_800A2768` | `math_world_to_view` | `math.c` |
| `fn_800A27F8` | `math_build_srt` | `math.c` |
| `fn_800A2894` | `math_mtx_translate_apply` | `math.c` |
| `fn_800A28C8` | `math_mtx_translate` | `math.c` |
| `fn_800A28F4` | `math_mtx_euler` | `math.c` |
| `fn_800A2A30` | `math_mtx_scale_apply` | `math.c` |
| `fn_800A2A64` | `math_mtx_scale` | `math.c` |
| `fn_800A2A90` | `math_mtx_look_dir` | `math.c` |
| `fn_800A2ACC` | `math_dir_to_euler` | `math.c` |
| `fn_800A2B58` | `math_atan2` | `math.c` |
| `fn_80094F68` | `model_stop_cam_anim` | `model.c` |
| `fn_80094FF8` | `model_get_cobj` | `model.c` |
| `fn_80095060` | `model_start_cam_anim` | `model.c` |
| `fn_8009514C` | `model_for_each_pobj` | `model.c` |
| `fn_80095398` | `model_set_cull_flags` | `model.c` |
| `fn_80095478` | `model_get_pobj_mask` | `model.c` |
| `fn_80095584` | `model_set_pobj_mask` | `model.c` |
| `fn_8009562C` | `model_get_joint_pos` | `model.c` |
| `fn_80095694` | `model_get_joint` | `model.c` |
| `fn_8009590C` | `model_set_color_b` | `model.c` |
| `fn_80095988` | `model_set_alpha` | `model.c` |
| `fn_800959CC` | `model_get_alpha` | `model.c` |
| `fn_80095A0C` | `model_set_color_a` | `model.c` |
| `fn_80095A88` | `model_set_scale` | `model.c` |
| `fn_80095B0C` | `model_set_unk_c0` | `model.c` |
| `fn_80095B90` | `model_set_rot` | `model.c` |
| `fn_80095C14` | `model_get_rot` | `model.c` |
| `fn_80095C74` | `model_set_pos` | `model.c` |
| `fn_80095CF8` | `model_get_center` | `model.c` |
| `fn_80095D6C` | `model_get_pos` | `model.c` |
| `fn_80095DCC` | `model_get_radius` | `model.c` |
| `fn_80095ED0` | `model_get_radius_bounds` | `model.c` |
| `fn_80096068` | `model_get_bounds` | `model.c` |
| `fn_800961AC` | `model_get_bounds_recorded` | `model.c` |
| `fn_80096254` | `model_get_xform` | `model.c` |
| `fn_800962FC` | `model_set_frame` | `model.c` |
| `fn_8009643C` | `model_get_frame` | `model.c` |
| `fn_800964E8` | `model_get_anim_length` | `model.c` |
| `fn_80096578` | `model_set_speed` | `model.c` |
| `fn_80096630` | `model_set_dir` | `model.c` |
| `fn_80096674` | `model_get_dir` | `model.c` |
| `fn_800966B8` | `model_play_anim` | `model.c` |
| `fn_80096804` | `model_swap_anim` | `model.c` |
| `fn_8009699C` | `model_cross_fade` | `model.c` |
| `fn_80096B38` | `model_set_default_set` | `model.c` |
| `fn_80096BD8` | `model_get_set` | `model.c` |
| `fn_80096C5C` | `model_anim_init` | `model.c` |
| `fn_8009700C` | `model_is_visible` | `model.c` |
| `fn_80097080` | `model_is_loading` | `model.c` |
| `fn_800970D0` | `model_is_loaded` | `model.c` |
| `fn_80097118` | `model_is_in_view` | `model.c` |
| `fn_80097338` | `model_draw_afterimages` | `model.c` |
| `fn_80097550` | `model_spawn_afterimage` | `model.c` |
| `fn_800979D0` | `model_blob_shadow` | `model.c` |
| `fn_80097C08` | `model_resolve_set` | `model.c` |
| `fn_80097C80` | `model_jobj_blend_tree` | `model.c` |
| `fn_80098058` | `model_blend_angle` | `model.c` |
| `fn_80098124` | `model_lerp2` | `model.c` |
| `fn_80098158` | `model_anim_set_frames` | `model.c` |
| `fn_80098298` | `model_anim_set_rate` | `model.c` |
| `fn_80098308` | `model_attach_anim` | `model.c` |
| `fn_80098520` | `model_attach_cam_anim` | `model.c` |
| `fn_80098618` | `model_select_anim` | `model.c` |
| `fn_800986C0` | `model_tick_anim` | `model.c` |
| `fn_80098C0C` | `model_pass_end` | `model.c` |
| `fn_80098C28` | `model_pass_clear_quad` | `model.c` |
| `fn_80098D90` | `model_pass_composite` | `model.c` |
| `fn_80098F84` | `model_pass_capture` | `model.c` |
| `fn_8009903C` | `model_pass_begin` | `model.c` |
| `fn_80099090` | `model_bounds_joint_cb` | `model.c` |
| `fn_80099190` | `model_set_shadow_flag` | `model.c` |
| `fn_8009927C` | `model_draw` | `model.c` |
| `fn_800996B8` | `model_draw_queued_cb` | `model.c` |
| `fn_800997A4` | `model_draw_queue` | `model.c` |
| `fn_80099958` | `model_draw_request` | `model.c` |
| `fn_80099D64` | `model_draw_request_default` | `model.c` |
| `fn_80099DB4` | `model_update` | `model.c` |
| `fn_8009A25C` | `model_get_index` | `model.c` |
| `fn_8009A29C` | `model_get_id` | `model.c` |
| `fn_8009A2DC` | `model_release_resources` | `model.c` |
| `fn_8009A39C` | `model_find_joint` | `model.c` |
| `fn_8009A4C4` | `model_shapeanim_length` | `model.c` |
| `fn_8009A59C` | `model_matanim_length` | `model.c` |
| `fn_8009A758` | `model_anim_length` | `model.c` |
| `fn_8009A7E8` | `model_joint_pe_defaults` | `model.c` |
| `fn_8009A924` | `model_retev_tree` | `model.c` |
| `fn_8009AA04` | `model_mobj1_make_texp` | `model.c` |
| `fn_8009AD58` | `model_mobj1_init` | `model.c` |
| `fn_8009ADB4` | `model_mobj0_load` | `model.c` |
| `fn_8009AE0C` | `model_mobj0_init` | `model.c` |
| `fn_8009AE68` | `model_build_joints` | `model.c` |
| `fn_8009AF34` | `model_load_camera` | `model.c` |
| `fn_8009AF68` | `model_parse_archive` | `model.c` |
| `fn_8009B20C` | `model_load_done` | `model.c` |
| `fn_8009B2C8` | `model_request_load` | `model.c` |
| `fn_8009B414` | `model_load` | `model.c` |
| `fn_8009B610` | `model_scene_load_done` | `model.c` |
| `fn_8009B7FC` | `model_load_scene` | `model.c` |
| `fn_8009BC54` | `model_empty` | `model.c` |
| `fn_8009BD44` | `model_reset_state` | `model.c` |
| `fn_8009BE24` | `model_create` | `model.c` |
| `fn_8009BFD0` | `model_init_all` | `model.c` |
| `lbl_8018AEA0` | `g_mobj0_info` | `model.c` |
| `lbl_8018AEF4` | `g_mobj1_info` | `model.c` |
| `lbl_8018AF48` | `g_model_category_starts` | `model.c` |
| `lbl_8018AF4C` | `g_pe_default_table` | `model.c` |
| `lbl_8018B69C` | `g_arena_scene_offsets` | `model.c` |
| `lbl_8018C0C4` | `g_stage_scene_offsets` | `model.c` |
| `lbl_8018C13C` | `g_model_gray` | `model.c` |
| `lbl_801BA9A8` | `g_model_building` | `model.c` |
| `lbl_801BA9AC` | `g_model_pass_active` | `model.c` |
| `lbl_801BA9B0` | `g_model_bounds_box` | `model.c` |
| `lbl_801BA9C8` | `g_model_afterimages` | `model.c` |
| `lbl_801BBBC8` | `g_model_slots` | `model.c` |
| `fn_80092A08` | `game_pad_get_analog` | `pad.c` |
| `fn_80092A98` | `game_pad_analog_r` | `pad.c` |
| `fn_80092AB4` | `game_pad_analog_l` | `pad.c` |
| `fn_80092AD0` | `game_pad_analog_b` | `pad.c` |
| `fn_80092AEC` | `game_pad_analog_a` | `pad.c` |
| `fn_80092B08` | `game_pad_get_stick` | `pad.c` |
| `fn_80092BA8` | `game_pad_substick_y` | `pad.c` |
| `fn_80092BC4` | `game_pad_substick_x` | `pad.c` |
| `fn_80092BE0` | `game_pad_stick_y` | `pad.c` |
| `fn_80092BFC` | `game_pad_stick_x` | `pad.c` |
| `fn_80092C18` | `game_pad_query_ports` | `pad.c` |
| `fn_80092C84` | `game_pad_query` | `pad.c` |
| `fn_80092D30` | `game_pad_released` | `pad.c` |
| `fn_80092D4C` | `game_pad_repeat` | `pad.c` |
| `fn_80092D68` | `game_pad_trigger` | `pad.c` |
| `fn_80092D84` | `game_pad_held` | `pad.c` |
| `fn_80092D9C` | `game_pad_set_stick_mode` | `pad.c` |
| `fn_80092DC8` | `game_pad_adjust_sticks` | `pad.c` |
| `fn_80092FC0` | `game_pad_update` | `pad.c` |
| `fn_80092FE8` | `game_pad_set_repeat` | `pad.c` |
| `fn_80093008` | `game_pad_set_repeat_raw` | `pad.c` |
| `fn_8009301C` | `game_pad_init` | `pad.c` |
| `lbl_801B99E8` | `game_pad` | `pad.c` |
| `fn_800D380C` | `save_is_busy` | `save.c` |
| `fn_800CA3C4` | `snd_resume` | `sound_if.c` |
| `fn_800CA43C` | `snd_pause` | `sound_if.c` |
| `fn_800CA4B4` | `snd_get_vol_a` | `sound_if.c` |
| `fn_800CA4F4` | `snd_set_vol_a` | `sound_if.c` |
| `fn_800CA574` | `snd_get_vol_b` | `sound_if.c` |
| `fn_800CA5B4` | `snd_set_vol_b` | `sound_if.c` |
| `fn_800CA634` | `snd_get_stereo` | `sound_if.c` |
| `fn_800CA674` | `snd_set_stereo` | `sound_if.c` |
| `fn_800CA6C4` | `snd_fade` | `sound_if.c` |
| `fn_800CA714` | `snd_play` | `sound_if.c` |
| `fn_800CA764` | `snd_is_done` | `sound_if.c` |
| `fn_800CA7BC` | `snd_play_in_group` | `sound_if.c` |
| `fn_800CA814` | `snd_group_loaded` | `sound_if.c` |
| `fn_800CA88C` | `snd_get_cues` | `sound_if.c` |
| `fn_800CA944` | `snd_load_cues` | `sound_if.c` |
| `fn_800CAAFC` | `snd_load_bank` | `sound_if.c` |
| `fn_800CAB1C` | `snd_set_group_bank` | `sound_if.c` |
| `fn_800CABE8` | `snd_is_active` | `sound_if.c` |
| `fn_800CAC0C` | `snd_shutdown` | `sound_if.c` |
| `fn_800CAC84` | `snd_poll` | `sound_if.c` |
| `fn_800CAD98` | `snd_init` | `sound_if.c` |
| `fn_800CAE14` | `snd_reset_state` | `sound_if.c` |
| `lbl_8018CBA0` | `snd_cue_stems` | `sound_if.c` |
| `lbl_801C1060` | `snd_if` | `sound_if.c` |
| `fn_8008F5A8` | `game_shutdown` | `sys_init.c` |
| `fn_8008F74C` | `game_set_clear_color` | `sys_init.c` |
| `fn_8008F760` | `game_cmdbuf_set_cursor` | `sys_init.c` |
| `fn_8008F79C` | `game_cmdbuf_get_cursor` | `sys_init.c` |
| `fn_8008F7AC` | `game_cmdbuf_init` | `sys_init.c` |
| `lbl_801B746C` | `game_cmdbuf` | `sys_init.c` |
| `fn_8002D674` | `hub_draw_intro_text` | `unit_8002D674.c` |
| `fn_8002D8F8` | `hub_draw_options` | `unit_8002D674.c` |
| `fn_8002E050` | `hub_init_options` | `unit_8002D674.c` |
| `fn_8002E1C4` | `hub_update_menu` | `unit_8002D674.c` |
| `fn_8002E738` | `hub_script_step` | `unit_8002D674.c` |
| `fn_8002F0EC` | `hub_on_script_loaded` | `unit_8002D674.c` |
| `fn_8002F1CC` | `hub_get_script` | `unit_8002D674.c` |
| `fn_8002F1D8` | `hub_exit` | `unit_8002D674.c` |
| `fn_8002F200` | `hub_update` | `unit_8002D674.c` |
| `fn_8002F4F4` | `hub_draw_hud` | `unit_8002D674.c` |
| `fn_8002FDA8` | `hub_draw_3d` | `unit_8002D674.c` |
| `fn_8002FDAC` | `hub_enter` | `unit_8002D674.c` |
| `lbl_80182330` | `g_hub_icons` | `unit_8002D674.c` |
| `lbl_80195DC8` | `g_hub` | `unit_8002D674.c` |
| `lbl_80195F7C` | `g_hub_script` | `unit_8002D674.c` |
| `fn_80094AD8` | `fade_is_active` | `unit_80094AD8.c` |
| `fn_80094B3C` | `fade_frames_left` | `unit_80094AD8.c` |
| `fn_80094B88` | `fade_set_paused` | `unit_80094AD8.c` |
| `fn_80094BD4` | `fade_set_auto_idle` | `unit_80094AD8.c` |
| `fn_80094C24` | `fade_draw_rect` | `unit_80094AD8.c` |
| `fn_80094D1C` | `fade_update_slot` | `unit_80094AD8.c` |
| `fn_80094E50` | `fade_draw` | `unit_80094AD8.c` |
| `fn_80094E8C` | `fade_clear` | `unit_80094AD8.c` |
| `fn_80094EB4` | `fade_start` | `unit_80094AD8.c` |
| `fn_80094F40` | `fade_init` | `unit_80094AD8.c` |
| `lbl_800EC430` | `fade_screen_rect` | `unit_80094AD8.c` |
| `lbl_801BA990` | `g_fade` | `unit_80094AD8.c` |
| `fn_8009C110` | `sys_scene_get` | `scene.c` |
| `fn_8009C148` | `scene_exit` | `scene.c` |
| `fn_8009C208` | `scene_switch_sound` (was `scene_exit_sound`: it gets the scene being entered) | `scene.c` |
| `fn_8009C268` | `scene_update` | `scene.c` |
| `fn_8009C598` | `scene_draw_hud` | `scene.c` |
| `fn_8009C6E0` | `scene_draw_3d_hudcam` | `scene.c` |
| `fn_8009C72C` | `scene_draw_3d` | `scene.c` |
| `fn_8009CB8C` | `map_stage_setup` | `scene.c` |
| `fn_8009CFD0` | `scene_unload_assets` | `scene.c` |
| `fn_8009D048` | `scene_register_assets` | `scene.c` |
| `fn_8009D180` | `scene_enter` | `scene.c` |
| `fn_8009D3B0` | `scene_reset_common` | `scene.c` |
| `fn_8009D51C` | `scene_switch` | `scene.c` |
| `fn_8009D660` | `scene_request_pop` | `scene.c` |
| `fn_8009D6D4` | `scene_request_push` | `scene.c` |
| `fn_8009D764` | `scene_request_replace` | `scene.c` |
| `fn_8009D7F4` | `sys_paused_get` | `scene.c` |
| `fn_8009D814` | `sys_paused_set` | `scene.c` |
| `fn_8009D834` | `sys_disc_error_get` | `scene.c` |
| `fn_8009D854` | `sys_disc_error_set` | `scene.c` |
| `fn_8009D874` | `sys_step_get` | `scene.c` |
| `fn_8009D894` | `sys_step_set` | `scene.c` |
| `fn_8009D8B4` | `sys_lockstep_get` | `scene.c` |
| `fn_8009D8D4` | `sys_lockstep_set` | `scene.c` |
| `fn_8009D8F4` | `sys_flag80_get` | `scene.c` |
| `fn_8009D914` | `sys_frame_retraces_get` | `scene.c` |
| `fn_8009D924` | `sys_frame_retraces_set` | `scene.c` |
| `fn_8009D948` | `sys_frame_count_inc` | `scene.c` |
| `fn_8009D960` | `sys_frame_count_get` | `scene.c` |
| `fn_8009D970` | `vi_retrace_callback` | `scene.c` |
| `fn_8009D99C` | `dbg_nop1` | `scene.c` |
| `fn_8009D9A0` | `dbg_nop2` | `scene.c` |
| `fn_8009D9A4` | `dbg_nop3` | `scene.c` |
| `fn_8009D9A8` | `fade_screen_text` | `scene.c` |
| `fn_8009DB5C` | `pause_overlay_draw` | `scene.c` |
| `fn_8009DD88` | `disc_error_draw` | `scene.c` |
| `fn_8009E018` | `disc_status_map` | `scene.c` |
| `fn_8009E094` | `vi_wait_frame` | `scene.c` |
| `fn_8009E100` | `frame_end_xfb` | `scene.c` |
| `fn_8009E130` | `frame_end_hsd` | `scene.c` |
| `fn_8009E150` | `frame_begin` | `scene.c` |
| `fn_8009E1A8` | `dbg_rect_enabled` | `scene.c` |
| `fn_8009E1C4` | `dbg_overlay_set` | `scene.c` |
| `fn_8009E1E8` | `dbg_overlay_get` | `scene.c` |
| `fn_8009E1F8` | `dbg_var_set` | `scene.c` |
| `fn_8009E22C` | `dbg_var_get` | `scene.c` |
| `fn_8009E25C` | `sys_save_busy` | `scene.c` |
| `fn_8009E26C` | `card_screen_draw` | `scene.c` |
| `fn_8009E2AC` | `card_screen_step` | `scene.c` |
| `fn_8009E440` | `card_screen_start` | `scene.c` |
| `fn_8009E4CC` | `scene_neg_update` | `scene.c` |
| `fn_8009EC5C` | `dbg_format_value` | `scene.c` |
| `fn_8009ED44` | `dbg_menu_draw` | `scene.c` |
| `fn_8009EEB4` | `sys_core_init` | `scene.c` |
| `lbl_801BBC70` | `g_sys` | `scene.c` |
| `fn_800A2BA8` | `particle_init` | `particle_init.c` |
| `lbl_801BC098` | `particle_work` | `particle_init.c` |
| `lbl_800EBFE0` | `float_magic_2p52` (8 bytes; the rest became `lbl_800EBFE8` .. `lbl_800EC0DC`) | `asset_path.c` |
| `lbl_801BBC68` | `dbg_x` (0x801BBC68) + `dbg_y` (0x801BBC6C) | `scene.c` |
| `lbl_8018C140` | `dbg_vx` | `scene.c` |
| `lbl_8018C144` | `dbg_vy` | `scene.c` |

## Batch rename of 2026-10-26

The second batch applied the `sure` rows of lane N1's proposals (`docs/proposed-names.md`, 2026-10-26): 709 functions, 126 data labels and 44 struct fields, plus the unit renames below, across `symbols.txt`, the decomp sources, the PC port, the toolkit and the living docs. The `?` rows and the pairs N1 listed as ambiguous (`battle_fx_special_attack_weaken` / `battle_fx_special_attack`, `save_card_mount` / `save_card_mount_quiet`, `marshal_init_level_keep`, `roster_set_level`, `game_get_backup_block`) keep their `fn_`/`lbl_` names and stay in `proposed-names.md`. Effect-module-local names (`fn_NNN_XXXX`) were not part of it. Older notes (`matching-log.md`, `effect-lib.md` run logs, commit messages) keep the old names and the old unit file names: look them up here.

- The source aliases the new names replace are gone: region A's `#define g_map lbl_8018E280` .. `g_map_pad`, the sound driver's `#define g_sd lbl_801D1704`, and the hub's leftover `#define g_hub_script lbl_80195F7C` (its header now declares `g_hub_script`).
- `symbols.txt` gained two objects dtk had folded into their neighbours: `skill_dev_names` (0x80178C14, the 61 internal skill names, 0xF4 bytes; `skill_defs` is 0x356 = 61 x 0xE bytes, not 0x44A) and `cmenu_preview_offsets` (0x8017AA14, `Vec[3]`, 0x24 bytes; `cmenu_fusion_rules` before it is 0x2A bytes, not 0x50). `font_image` (0x80148EBC) is now 0x10084 bytes, the whole font up to `light.c`'s `.rodata`; the six labels dtk had inside it were unused and are gone.
- The type headers whose names the new unit headers needed moved: `include/game/battle.h` -> `battle_types.h`, `map.h` -> `map_types.h`, `hud.h` -> `hud_types.h` (contents unchanged; the unit headers include them).
- `struct_diag.py --selftest` translates fixture bodies taken from commits before a rename through this file's tables, and the fixtures' `old_file` names the file as it was then.

### Units

| Old | New | What it is |
|---|---|---|
| `game/effect.c`, `include/game/effect.h` | `game/battle.c`, `include/game/battle.h` | the battle scene (scene 3) |
| `game/unit_800060C8.c`, `include/game/unit_800060C8.h` | `game/map.c`, `include/game/map.h` | the map scene (scene 6, region A) |
| `game/unit_80026718.c`, `include/game/unit_80026718.h` | `game/hud.c`, `include/game/hud.h` | the map HUD helper library |
| `game/unit_800A9AB8.c`, `include/game/unit_800A9AB8.h` | `game/ui.c`, `include/game/ui.h` | the 2D widget library |
| `game/unit_800C204C.c`, `include/game/unit_800C204C.h` | `game/card_menu.c`, `include/game/card_menu.h` | the card menu (Team Make Up) |
| `game/unit_800CCF1C.c`, `include/game/unit_800CCF1C.h` | `game/title.c`, `include/game/title.h` | the title (scene 8) |
| `game/unit_800CFFBC.c`, `include/game/unit_800CFFBC.h` | `game/event.c`, `include/game/event.h` | the event-script player |
| `game/unit_80094AD8.c`, `include/game/unit_80094AD8.h` | `game/fade.c`, `include/game/fade.h` | the screen fade |
| `game/unit_8002D674.c`, `include/game/unit_8002D674.h` | `game/hub.c`, `include/game/hub.h` | the mission hub scene |
| `game/unit_800A99F4.c`, `include/game/unit_800A99F4.h` | `game/sin.c`, `include/game/sin.h` | the table sine |
| `sound/unit_800DAF34.cpp` | `sound/sd_master.cpp` | master volumes, pause and resume |
| `sound/unit_800DDB3C.cpp` | `sound/sd_stream.cpp` | streams |
| `sound/unit_800E00AC.cpp` | `sound/sd_group.cpp` | voice groups |
| `sound/unit_800E16C0.cpp` | `sound/sd_loader.cpp` | DVD and ARAM loading |
| `sound/unit_800E2494.cpp` | `sound/sd_util.cpp` | memory helpers |
| `sound/unit_800E25F4.cpp` | `sound/sd_init.cpp` | driver set-up and state |
| `sound/unit_800E2CC0.cpp` | `sound/sd_seq.cpp` | sequences |

### Struct fields

The five `MonsterDef` members are also data-mod keys of the PC port and member names of the toolkit's Text & Data tab: `unk0_hi` -> `class_id`, `unk4` -> `luck`, `unk5` -> `initiative`, `unkA` -> `book_order`, `unkB` -> `alpha_order` (old keys are refused; `port/docs/mods.md` "Renamed keys"). `MissionDef`'s mod keys were already `deploy_max`, `allowed`, `required`.

| Struct | Offset | Old | New |
|---|---|---|---|
| `MonsterDef` | 0x00 | `unk0_hi` | `class_id` |
| `MonsterDef` | 0x04 | `unk4` | `luck` |
| `MonsterDef` | 0x05 | `unk5` | `initiative` |
| `MonsterDef` | 0x0A | `unkA` | `book_order` |
| `MonsterDef` | 0x0B | `unkB` | `alpha_order` |
| `MonsterRoster` | 0x00 | `flag7` | `owned` |
| `MonsterRoster` | 0x00 | `flag6` | `seen` |
| `MonsterRoster` | 0x02 | `unk2` | `initiative` |
| `MonsterStats` | 0x03 | `unk3` | `luck` |
| `MonsterStats` | 0x04 | `unk4` | `initiative` |
| `MissionDef` | 0x01 | `unk1` | `deploy_max` |
| `MissionDef` | 0x02 | `unk2` | `allowed` |
| `MissionDef` | 0x04 | `unk4` | `required` |
| `BattleSide` | 0x104 | `unk104` | `score` |
| `BattleSide` | 0x108 | `unk108` | `score_shown` |
| `BattleSide` | 0x110 | `flag_b0` | `cpu` |
| `BattleState` | 0x410 | `unk410` | `marker_fade` |
| `BattleState` | 0x415 | `unk415` | `winner` |
| `MapScene` | 0x024 | `unk24` | `stage_id` |
| `MapScene` | 0x036 | `unk36[7]` | `facility_price` |
| `MapScene` | 0x5F0 | `unk5F0` | `radar_flags` |
| `MapUnit` | 0x008 | `unk8` | `respawn_timer` |
| `MapUnit` | 0x01A | `unk1A` | `terrain` |
| `CardMenu` | 0x134C | `unk134C[11]` | `round_points` |
| `CardMenu` | 0x1432 | `unk1432` | `formations_present` |
| `CardMenu` | 0x1434 | `unk1434` | `formations_fielded` |
| `CardMenu` | 0x1436 | `unk1436` | `formations_picked` |
| `CardMenu` | 0x1443 | `unk1443` | `detail_page` |
| `CardMenu` | 0x1446 | `unk1446[3]` | `sort_key` |
| `CardMenu` | 0x1449 | `unk1449` | `grid_top` |
| `CardMenu` | 0x144A | `unk144A` | `grid_col` |
| `CardMenu` | 0x144B | `unk144B` | `grid_row` |
| `CardMenu` | 0x144C | `unk144C` | `skill_slot` |
| `CardMenu` | 0x144D | `unk144D` | `info_fade` |
| `CardMenu` | 0x144E | `unk144E` | `skill_top` |
| `CardMenu` | 0x1450 | `unk1450` | `skill_row` |
| `CardMenu` | 0x1451 | `unk1451` | `page_fade` |
| `CardMenu` | 0x1452 | `unk1452` | `summary_fade` |
| `CardMenu` | 0x1453 | `unk1453` | `glow` |
| `CardMenu` | 0x1454 | `unk1454` | `glow_step` |
| `CardMenu` | 0x1456 | `unk1456` | `deploy_max` |
| `CardMenu` | 0x1457 | `unk1457` | `rounds_played` |
| `CardMenu` | 0x1458 | `unk1458` | `rank_place` |
| `TitleState` | 0x14 | `unk14` | `pad14` |

### Symbols

| Old | New | Unit |
|---|---|---|
| `fn_800060C8` | `map_push_units_apart` | `map.c` |
| `fn_80006C80` | `map_fx_update` | `map.c` |
| `fn_80006F20` | `map_dust_init` | `map.c` |
| `fn_80007108` | `map_spark_c_init` | `map.c` |
| `fn_800072EC` | `map_spark_b_init` | `map.c` |
| `fn_80007480` | `map_spark_a_init` | `map.c` |
| `fn_80007618` | `map_draw_gauges` | `map.c` |
| `fn_800079D4` | `map_engage_step` | `map.c` |
| `fn_800088DC` | `map_frame_step` | `map.c` |
| `fn_80008C50` | `map_heal_affordable` | `map.c` |
| `fn_80008D10` | `map_shop_affordable` | `map.c` |
| `fn_80008E58` | `map_refill_affordable` | `map.c` |
| `fn_80008F64` | `map_item_apply` | `map.c` |
| `fn_800091B0` | `map_item_use` | `map.c` |
| `fn_80009274` | `map_item_usable` | `map.c` |
| `fn_8000932C` | `map_facility_affordable` | `map.c` |
| `fn_80009414` | `map_draw_base_menu` | `map.c` |
| `fn_8000BBA8` | `map_draw_base_list` | `map.c` |
| `fn_8000E210` | `map_base_menu_init` | `map.c` |
| `fn_8000E5C8` | `map_menu_outline_init` | `map.c` |
| `fn_8000E704` | `map_draw_info_box` | `map.c` |
| `fn_8000EEA4` | `map_draw_unit_info` | `map.c` |
| `fn_8000F748` | `map_unit_info_init` | `map.c` |
| `fn_8000F808` | `map_draw_sel_panel` | `map.c` |
| `fn_8001068C` | `map_sel_panel_init` | `map.c` |
| `fn_80010B28` | `map_draw_monster_status` | `map.c` |
| `fn_80011988` | `map_draw_marshal_status` | `map.c` |
| `fn_8001236C` | `map_draw_base_status` | `map.c` |
| `fn_80012AF4` | `map_draw_status_portraits` | `map.c` |
| `fn_80013614` | `map_status_update` | `map.c` |
| `fn_80013C84` | `map_status_init` | `map.c` |
| `fn_800140D0` | `map_radar_update` | `map.c` |
| `fn_80014950` | `map_radar_init` | `map.c` |
| `fn_80014D94` | `map_draw_briefing` | `map.c` |
| `fn_80015464` | `map_draw_event_popup` | `map.c` |
| `fn_80015A24` | `map_draw_clock` | `map.c` |
| `fn_80015C20` | `map_clock_init` | `map.c` |
| `fn_80015E98` | `map_draw_pointer_arrow` | `map.c` |
| `fn_80016058` | `map_pointer_update` | `map.c` |
| `fn_800164C0` | `map_rings_init` | `map.c` |
| `fn_800166B8` | `map_pointer_init` | `map.c` |
| `fn_800168E0` | `map_affinity_drift` | `map.c` |
| `fn_80016A48` | `map_army_rating` | `map.c` |
| `fn_80016B04` | `map_cannon_update` | `map.c` |
| `fn_800170C0` | `map_draw_range_ring` | `map.c` |
| `fn_800174AC` | `map_hover_update` | `map.c` |
| `fn_80017780` | `map_draw_marker` | `map.c` |
| `fn_800178B8` | `map_base_event` | `map.c` |
| `fn_80017A6C` | `map_unit_enter_base` | `map.c` |
| `fn_80017B94` | `map_unit_arrive` | `map.c` |
| `fn_80018070` | `map_unit_check_contact` | `map.c` |
| `fn_80018318` | `map_units_move` | `map.c` |
| `fn_80018F50` | `map_enemy_ai` | `map.c` |
| `fn_80019638` | `map_unit_leave_base` | `map.c` |
| `fn_80019AAC` | `map_send_queue` | `map.c` |
| `fn_80019C14` | `map_send_unit` | `map.c` |
| `fn_80019CE0` | `map_units_upkeep` | `map.c` |
| `fn_8001A27C` | `map_spawn_units` | `map.c` |
| `fn_8001AAF0` | `map_build_bases` | `map.c` |
| `fn_8001AE84` | `map_on_script_loaded` | `map.c` |
| `fn_8001B0B4` | `map_draw_menu_panels` | `map.c` |
| `fn_8001B638` | `map_menu_panel_set_row` | `map.c` |
| `fn_8001B6FC` | `map_menu_panel_clear` | `map.c` |
| `fn_8001B768` | `map_terrain_at` | `map.c` |
| `fn_8001B8FC` | `map_terrain_spark_kind` | `map.c` |
| `fn_8001B968` | `map_env_unpack` | `map.c` |
| `fn_8001BB30` | `map_fog_update` | `map.c` |
| `fn_8001BE54` | `map_lights_update` | `map.c` |
| `fn_8001C464` | `map_lights_init` | `map.c` |
| `fn_8001C74C` | `map_cam_update` | `map.c` |
| `fn_8001C97C` | `map_cam_cycle` | `map.c` |
| `fn_8001CFEC` | `map_input` | `map.c` |
| `fn_800205C4` | `map_script_call` | `map.c` |
| `fn_8002066C` | `map_script_step` | `map.c` |
| `fn_80024008` | `map_clock_tick` | `map.c` |
| `fn_800240F0` | `map_exit` | `map.c` |
| `fn_800240F4` | `map_update` | `map.c` |
| `fn_8002478C` | `map_draw_hud` | `map.c` |
| `fn_80025174` | `map_draw_3d` | `map.c` |
| `fn_80025724` | `map_enter` | `map.c` |
| `fn_80026718` | `hud_konami_step` | `hud.c` |
| `fn_800269FC` | `hud_draw_msg_window` | `hud.c` |
| `fn_80026D88` | `hud_draw_tile_cursor` | `hud.c` |
| `fn_80027218` | `hud_draw_unit_monster` | `hud.c` |
| `fn_80028848` | `hud_draw_unit_marshal` | `hud.c` |
| `fn_800293D0` | `hud_draw_unit_panel` | `hud.c` |
| `fn_80029C1C` | `hud_frame_draw` | `hud.c` |
| `fn_80029CB4` | `hud_frame_init` | `hud.c` |
| `fn_80029EA4` | `hud_draw_billboards` | `hud.c` |
| `fn_8002A048` | `hud_draw_trail` | `hud.c` |
| `fn_8002A350` | `hud_draw_trail_3d` | `hud.c` |
| `fn_8002A63C` | `hud_draw_polyline` | `hud.c` |
| `fn_8002A7B0` | `hud_draw_sparks` | `hud.c` |
| `fn_8002ACF0` | `hud_draw_fade` | `hud.c` |
| `fn_8002AE84` | `hud_draw_rot_sprite` | `hud.c` |
| `fn_8002B1D4` | `hud_draw_sprite` | `hud.c` |
| `fn_8002B388` | `hud_draw_bar` | `hud.c` |
| `fn_8002B59C` | `hud_draw_line_strip` | `hud.c` |
| `fn_8002B6D0` | `skill_icon` | `hud.c` |
| `fn_8002B758` | `map_script_fetch` | `hud.c` |
| `fn_8002B7C8` | `map_script_offset_to_index` | `hud.c` |
| `fn_8002B7DC` | `map_script_index_to_offset` | `hud.c` |
| `fn_8002B7EC` | `save_get_ctx` | `hud.c` |
| `fn_8002B818` | `map_script_cmd` | `hud.c` |
| `fn_8002B848` | `map_get_script` | `hud.c` |
| `fn_8002B86C` | `map_get_world_file` | `hud.c` |
| `fn_8002B888` | `map_get_terrain_file` | `hud.c` |
| `fn_8002B8A0` | `hud_panel_draw` | `hud.c` |
| `fn_8002BBE4` | `hud_panel_set_row` | `hud.c` |
| `fn_8002BC50` | `hud_panel_init` | `hud.c` |
| `fn_8002BCCC` | `hud_draw_msg_value` | `hud.c` |
| `fn_8002BE78` | `hud_draw_msg2_wrapped` | `hud.c` |
| `fn_8002C2B0` | `hud_draw_msg_wrapped` | `hud.c` |
| `fn_8002CB6C` | `step_down_f32` | `hud.c` |
| `fn_8002CB9C` | `step_down_s32` | `hud.c` |
| `fn_8002CBC8` | `step_down_u8` | `hud.c` |
| `fn_8002CBFC` | `step_up_f32` | `hud.c` |
| `fn_8002CC2C` | `step_up_s32` | `hud.c` |
| `fn_8002CC58` | `step_up_u8` | `hud.c` |
| `fn_8002CC8C` | `vec_step_toward` | `hud.c` |
| `fn_8002CD64` | `hud_mon_order` | `hud.c` |
| `fn_8002CD8C` | `map_sphere_visible` | `hud.c` |
| `fn_8002CF28` | `vec_place_at_dist` | `hud.c` |
| `fn_8002CFE0` | `vec_circles_touch` | `hud.c` |
| `fn_8002D088` | `vec_midpoint` | `hud.c` |
| `fn_8002D0E4` | `vec_distance` | `hud.c` |
| `fn_8002D188` | `map_world_to_screen` | `hud.c` |
| `fn_8002D210` | `hud_xform_build` | `hud.c` |
| `fn_8002D260` | `hud_xform_reset` | `hud.c` |
| `fn_8002D298` | `dbg_format_flags` | `hud.c` |
| `fn_80090BC4` | `text_draw_box` | `text.c` |
| `fn_80090D1C` | `text_format_codes` | `text.c` |
| `fn_80090FE8` | `text_printf` | `text.c` |
| `fn_800910E0` | `text_expand_node` | `text.c` |
| `fn_800911B8` | `text_get_message` | `text.c` |
| `fn_80091250` | `text_measure` | `text.c` |
| `fn_800913E0` | `text_draw_codes_layer` | `text.c` |
| `fn_80091810` | `text_draw_codes` | `text.c` |
| `fn_80091848` | `text_draw_codes_alpha` | `text.c` |
| `fn_80091894` | `text_draw_codes_at` | `text.c` |
| `fn_800918E0` | `text_draw_codes_alpha_at` | `text.c` |
| `fn_80091938` | `text_draw_msg_layer` | `text.c` |
| `fn_800919C4` | `text_draw_msg` | `text.c` |
| `fn_800919F0` | `text_draw_msg_at` | `text.c` |
| `fn_80091A30` | `text_draw_msg_alpha_at` | `text.c` |
| `fn_80091A84` | `game_fill_words` | `text.c` |
| `fn_80091ADC` | `text_set_screen_size` | `text.c` |
| `fn_80091B00` | `text_set_depth` | `text.c` |
| `fn_80091B2C` | `text_register_font` | `text.c` |
| `fn_80091B60` | `text_space_code` | `text.c` |
| `fn_80091B70` | `text_newline_code` | `text.c` |
| `fn_80091B80` | `text_init` | `text.c` |
| `fn_800952CC` | `model_pobj_save_cull` | `model.c` |
| `fn_80095318` | `model_pobj_restore_cull` | `model.c` |
| `fn_80095500` | `mem_copy_bytes` | `model.c` |
| `fn_8009575C` | `model_get_attach_pos` | `model.c` |
| `fn_80095844` | `model_set_attach_joint` | `model.c` |
| `fn_80096418` | `model_set_frame0` | `model.c` |
| `fn_800964C4` | `model_get_frame0` | `model.c` |
| `fn_8009660C` | `model_set_speed0` | `model.c` |
| `fn_80096978` | `model_swap_anim_default` | `model.c` |
| `fn_80096B14` | `model_play_set` | `model.c` |
| `fn_80096C38` | `model_get_set0` | `model.c` |
| `fn_80096CCC` | `model_set_paused` | `model.c` |
| `fn_80096D20` | `model_set_fog` | `model.c` |
| `fn_80096D74` | `model_set_shadow_pass` | `model.c` |
| `fn_80096DC8` | `model_get_user_flag` | `model.c` |
| `fn_80096E18` | `model_set_user_flag` | `model.c` |
| `fn_80096E6C` | `model_set_blob_shadow` | `model.c` |
| `fn_80096EC0` | `model_set_cull` | `model.c` |
| `fn_80096F14` | `model_set_track_bounds` | `model.c` |
| `fn_80096F68` | `model_get_visible_flag` | `model.c` |
| `fn_80096FB8` | `model_set_visible` | `model.c` |
| `fn_8009786C` | `fx_tex_slot_get` | `model.c` |
| `fn_8009788C` | `model_capture` | `model.c` |
| `fn_80097990` | `model_capture_simple` | `model.c` |
| `fn_80098130` | `model_jobj_anim_all` | `model.c` |
| `fn_800981B0` | `model_set_anim_frames` | `model.c` |
| `fn_800981DC` | `model_aobj_set_frames_cb` | `model.c` |
| `fn_800982DC` | `model_set_anim_rate` | `model.c` |
| `fn_8009F43C` | `prim_set_slot_tex` | `gxstate.c` |
| `fn_8009F4A0` | `prim_set_slot_tex_keep_mode` | `gxstate.c` |
| `fn_800A0000` | `gfx_set_dither` | `gxstate.c` |
| `fn_800A00FC` | `gfx_set_line_width` | `gxstate.c` |
| `fn_800A01A4` | `gfx_cmd_line_width` | `gxstate.c` |
| `fn_800A0300` | `gfx_cmd_alpha_update` | `gxstate.c` |
| `fn_800A0480` | `gfx_cmd_color_update` | `gxstate.c` |
| `fn_800A0754` | `gfx_cmd_tex_capture` | `gxstate.c` |
| `fn_800A08A0` | `gfx_group_end_at` | `gxstate.c` |
| `fn_800A0958` | `gfx_group_end` | `gxstate.c` |
| `fn_800A09B0` | `gfx_group_begin_at` | `gxstate.c` |
| `fn_800A0A24` | `gfx_group_begin` | `gxstate.c` |
| `fn_800A147C` | `gfx_set_tex_coord_gen` | `gxstate.c` |
| `fn_800A1998` | `gfx_get_ot` | `gxstate.c` |
| `fn_800A1A78` | `gfx_invalidate_hsd_state` | `gxstate.c` |
| `fn_800A1C78` | `gfx_get_tex_mtx` | `gxstate.c` |
| `fn_800A1CA8` | `gfx_load_tex_mtx` | `gxstate.c` |
| `fn_800A1D40` | `mem_copy_words` | `gxstate.c` |
| `fn_800A1DC4` | `gfx_get_pos_mtx` | `gxstate.c` |
| `fn_800A1DF0` | `gfx_load_pos_mtx` | `gxstate.c` |
| `fn_800A2C24` | `light_shadow_drawn` | `light.c` |
| `fn_800A2C40` | `light_shadow_prepass` | `light.c` |
| `fn_800A35EC` | `light_set_shadow_blur` | `light.c` |
| `fn_800A363C` | `light_set_shadow_blur_passes` | `light.c` |
| `fn_800A3670` | `light_set_shadow_cull_dist` | `light.c` |
| `fn_800A367C` | `light_lobj_remove_current` | `light.c` |
| `fn_800A370C` | `light_lobj_add_current` | `light.c` |
| `fn_800A37EC` | `light_set_attn` | `light.c` |
| `fn_800A3880` | `light_set_spot_desc` | `light.c` |
| `fn_800A3924` | `light_set_point_desc` | `light.c` |
| `fn_800A39A4` | `light_set_interest` | `light.c` |
| `fn_800A3A20` | `light_set_position` | `light.c` |
| `fn_800A3A9C` | `light_set_color` | `light.c` |
| `fn_800A3B1C` | `light_set_flags` | `light.c` |
| `fn_800A3BB0` | `light_restore` | `light.c` |
| `fn_800A3E1C` | `light_get` | `light.c` |
| `fn_800A3E58` | `light_shadow_create` | `light.c` |
| `fn_800A3FB0` | `light_shadow_set_intensity` | `light.c` |
| `fn_800A4004` | `light_shadow_create_default` | `light.c` |
| `fn_800A402C` | `light_set_spot_attn` | `light.c` |
| `fn_800A4294` | `light_set_spot` | `light.c` |
| `fn_800A44F4` | `light_set_point_attn` | `light.c` |
| `fn_800A46E4` | `light_set_point` | `light.c` |
| `fn_800A48BC` | `light_set_infinite` | `light.c` |
| `fn_800A4A68` | `light_set_ambient` | `light.c` |
| `fn_800A4B94` | `light_remove` | `light.c` |
| `fn_800A4C1C` | `light_init` | `light.c` |
| `fn_800A4F74` | `rank_get` | `card_data.c` |
| `fn_800A4FA0` | `rank_insert` | `card_data.c` |
| `fn_800A517C` | `rank_clear` | `card_data.c` |
| `fn_800A520C` | `game_get_save_payload` | `card_data.c` |
| `fn_800A523C` | `mission_get_stage` | `card_data.c` |
| `fn_800A52C0` | `mission_get_deploy_max` | `card_data.c` |
| `fn_800A5348` | `mission_get_required_mask` | `card_data.c` |
| `fn_800A53D0` | `mission_get_allowed_mask` | `card_data.c` |
| `fn_800A5460` | `level_to_exp` | `card_data.c` |
| `fn_800A54A8` | `exp_to_level` | `card_data.c` |
| `fn_800A5580` | `monster_card_number` | `card_data.c` |
| `fn_800A55C0` | `monster_from_card_number` | `card_data.c` |
| `fn_800A5660` | `skill_def_get` | `card_data.c` |
| `fn_800A568C` | `marshal_def_get` | `card_data.c` |
| `fn_800A56B8` | `monster_slot_mask_bit` | `card_data.c` |
| `fn_800A571C` | `monster_get_radius` | `card_data.c` |
| `fn_800A5828` | `monster_get_size` | `card_data.c` |
| `fn_800A58D4` | `monster_def_get` | `card_data.c` |
| `fn_800A5900` | `stage_def_get` | `card_data.c` |
| `fn_800A592C` | `arena_def_get` | `card_data.c` |
| `fn_800A5958` | `marshal_stats_build` | `card_data.c` |
| `fn_800A5A08` | `marshal_grow` | `card_data.c` |
| `fn_800A5C28` | `marshal_init_level` | `card_data.c` |
| `fn_800A5CFC` | `stats_compute` | `card_data.c` |
| `fn_800A63AC` | `roster_grow` | `card_data.c` |
| `fn_800A66F4` | `roster_init_from_def` | `card_data.c` |
| `fn_800A67E8` | `army_slot_get` | `card_data.c` |
| `fn_800A6848` | `army_slot_build` | `card_data.c` |
| `fn_800A69F4` | `army_slot_refresh` | `card_data.c` |
| `fn_800A6A88` | `formation_get` | `card_data.c` |
| `fn_800A6AE8` | `formation_set` | `card_data.c` |
| `fn_800A6BF0` | `marshal_rec_get` | `card_data.c` |
| `fn_800A6C94` | `roster_get` | `card_data.c` |
| `fn_800A6D08` | `game_set_story_clear` | `card_data.c` |
| `fn_800A6D1C` | `game_get_story_clear` | `card_data.c` |
| `fn_800A6D50` | `game_set_sound_a` | `card_data.c` |
| `fn_800A6D64` | `game_get_sound_a` | `card_data.c` |
| `fn_800A6D74` | `game_set_sound_b` | `card_data.c` |
| `fn_800A6D88` | `game_get_sound_b` | `card_data.c` |
| `fn_800A6D98` | `game_set_flags` | `card_data.c` |
| `fn_800A6DAC` | `game_get_flags` | `card_data.c` |
| `fn_800A6DBC` | `skill_card_compare` | `card_data.c` |
| `fn_800A6E80` | `skill_cards_sort` | `card_data.c` |
| `fn_800A6EBC` | `skill_card_add` | `card_data.c` |
| `fn_800A6F10` | `skill_card_set` | `card_data.c` |
| `fn_800A6F54` | `skill_card_count` | `card_data.c` |
| `fn_800A7000` | `skill_card_get` | `card_data.c` |
| `fn_800A702C` | `game_set_gold` | `card_data.c` |
| `fn_800A7040` | `game_get_gold` | `card_data.c` |
| `fn_800A7050` | `game_set_time_of_day` | `card_data.c` |
| `fn_800A7094` | `game_get_time_of_day` | `card_data.c` |
| `fn_800A70B8` | `game_set_terrain_bonus` | `card_data.c` |
| `fn_800A7114` | `game_get_terrain_bonus` | `card_data.c` |
| `fn_800A7124` | `game_set_terrain` | `card_data.c` |
| `fn_800A714C` | `game_get_terrain` | `card_data.c` |
| `fn_800A715C` | `game_set_mission` | `card_data.c` |
| `fn_800A71DC` | `game_get_mission` | `card_data.c` |
| `fn_800A71EC` | `game_set_story` | `card_data.c` |
| `fn_800A7218` | `game_get_story` | `card_data.c` |
| `fn_800A7228` | `marshal_set_army_slot` | `card_data.c` |
| `fn_800A7300` | `marshal_get_army_slot` | `card_data.c` |
| `fn_800A73AC` | `roster_set_formation` | `card_data.c` |
| `fn_800A7448` | `roster_get_formation` | `card_data.c` |
| `fn_800A74C4` | `monster_set_seen` | `card_data.c` |
| `fn_800A7550` | `monster_is_seen` | `card_data.c` |
| `fn_800A75D8` | `marshal_set_unlocked` | `card_data.c` |
| `fn_800A76B8` | `marshal_is_unlocked` | `card_data.c` |
| `fn_800A7770` | `monster_set_owned` | `card_data.c` |
| `fn_800A7814` | `monster_is_owned` | `card_data.c` |
| `fn_800A789C` | `debug_duel_setup` | `card_data.c` |
| `fn_800A7B1C` | `mission_setup_enemy` | `card_data.c` |
| `fn_800A7DD8` | `start_unit_give` | `card_data.c` |
| `fn_800A7EB8` | `mission_setup_player` | `card_data.c` |
| `fn_800A7F74` | `challenge_roster_init` | `card_data.c` |
| `fn_800A8280` | `game_next_hero_setup` | `card_data.c` |
| `fn_800A8428` | `game_data_init` | `card_data.c` |
| `fn_800A99F4` | `math_sin` | `sin.c` |
| `fn_800A9AB8` | `ui_draw_dashed_rect` | `ui.c` |
| `fn_800A9F10` | `ui_box_moving` | `ui.c` |
| `fn_800AA010` | `ui_boxes_draw` | `ui.c` |
| `fn_800AA320` | `ui_box_queue` | `ui.c` |
| `fn_800AA404` | `ui_box_queue_now` | `ui.c` |
| `fn_800AA484` | `ui_dash_step` | `ui.c` |
| `fn_800AA4B0` | `ui_boxes_reset` | `ui.c` |
| `fn_800AA4FC` | `ui_text_block_draw` | `ui.c` |
| `fn_800AADB0` | `ui_text_block_set_msg` | `ui.c` |
| `fn_800AAE38` | `ui_text_block_set_text` | `ui.c` |
| `fn_800AAED8` | `ui_text_block_clear` | `ui.c` |
| `fn_800AB06C` | `ui_draw_clock` | `ui.c` |
| `fn_800AB618` | `ui_draw_clock_alpha` | `ui.c` |
| `fn_800AB654` | `ui_draw_icon_rot` | `ui.c` |
| `fn_800ABB34` | `ui_draw_icon_layer` | `ui.c` |
| `fn_800ABB5C` | `ui_draw_icon` | `ui.c` |
| `fn_800ABB84` | `ui_draw_icon_alpha` | `ui.c` |
| `fn_800ABBC4` | `ui_cells_format` | `ui.c` |
| `fn_800ABF40` | `ui_cells_draw_layer` | `ui.c` |
| `fn_800AC26C` | `ui_cells_draw` | `ui.c` |
| `fn_800AC2A4` | `ui_cells_draw_alpha` | `ui.c` |
| `fn_800AC2F0` | `ui_num_printf` | `ui.c` |
| `fn_800AC410` | `ui_num_printf_alpha` | `ui.c` |
| `fn_800AC534` | `ui_font_get_palette` | `ui.c` |
| `fn_800AC5FC` | `ui_font_set_palette` | `ui.c` |
| `fn_800AC6F8` | `ui_draw_frame_layer` | `ui.c` |
| `fn_800ACAE4` | `ui_draw_frame` | `ui.c` |
| `fn_800ACB0C` | `ui_draw_frame_alpha` | `ui.c` |
| `fn_800ACB4C` | `ui_frame_get_palette` | `ui.c` |
| `fn_800ACC30` | `ui_frame_set_palette` | `ui.c` |
| `fn_800ACD48` | `ui_images_loaded` | `ui.c` |
| `fn_800ACDB8` | `battle_model_afterimage` | `battle.c` |
| `fn_800ACE40` | `battle_model_attach_pos` | `battle.c` |
| `fn_800ACEB0` | `battle_model_set_attach_joint` | `battle.c` |
| `fn_800ACF20` | `battle_model_set_rot` | `battle.c` |
| `fn_800ACF80` | `battle_model_get_rot` | `battle.c` |
| `fn_800ACFE0` | `battle_mask_center` | `battle.c` |
| `fn_800AD120` | `battle_model_center` | `battle.c` |
| `fn_800AD378` | `battle_mon_place` | `battle.c` |
| `fn_800AD684` | `battle_mon_put_in_place` | `battle.c` |
| `fn_800AD6E4` | `battle_popup_draw` | `battle.c` |
| `fn_800ADE38` | `battle_popups_draw` | `battle.c` |
| `fn_800AE080` | `battle_popups_update` | `battle.c` |
| `fn_800AE140` | `battle_popup_rows` | `battle.c` |
| `fn_800AE1F0` | `battle_popup_spawn` | `battle.c` |
| `fn_800AE304` | `battle_mask_filter` | `battle.c` |
| `fn_800AE398` | `battle_mon_filter` | `battle.c` |
| `fn_800AE47C` | `battle_mask_pop` | `battle.c` |
| `fn_800AE52C` | `battle_mon_model_slot` | `battle.c` |
| `fn_800AE578` | `battle_assign_model_slots` | `battle.c` |
| `fn_800AE5FC` | `battle_side_is_cpu` | `battle.c` |
| `fn_800AE63C` | `battle_side_set_cpu` | `battle.c` |
| `fn_800AE69C` | `battle_get_winner` | `battle.c` |
| `fn_800AE6AC` | `battle_side_score` | `battle.c` |
| `fn_800AE6DC` | `battle_side_army_slot` | `battle.c` |
| `fn_800AE710` | `battle_side_set_army_slot` | `battle.c` |
| `fn_800AE768` | `battle_draw_team_plate` | `battle.c` |
| `fn_800AEA74` | `battle_draw_intro` | `battle.c` |
| `fn_800AED60` | `battle_intro_draw` | `battle.c` |
| `fn_800AEDA0` | `battle_intro_update` | `battle.c` |
| `fn_800AEE20` | `battle_intro_reset` | `battle.c` |
| `fn_800AEEF0` | `battle_draw_command_banner` | `battle.c` |
| `fn_800AF4E0` | `battle_draw_action_hud` | `battle.c` |
| `fn_800AF7EC` | `battle_draw_image_ex` | `battle.c` |
| `fn_800B00D8` | `battle_draw_image` | `battle.c` |
| `fn_800B03E8` | `battle_draw_image_u8` | `battle.c` |
| `fn_800B0420` | `battle_draw_line` | `battle.c` |
| `fn_800B05FC` | `battle_fill_rect` | `battle.c` |
| `fn_800B07F0` | `battle_draw_highlight_bar` | `battle.c` |
| `fn_800B0B18` | `battle_draw_mon_portrait` | `battle.c` |
| `fn_800B0C74` | `battle_draw_mon_portrait_alpha` | `battle.c` |
| `fn_800B0DC4` | `battle_draw_marshal_portrait` | `battle.c` |
| `fn_800B0F58` | `battle_draw_summary` | `battle.c` |
| `fn_800B1200` | `battle_draw_mon_result` | `battle.c` |
| `fn_800B1C28` | `battle_draw_marshal_result` | `battle.c` |
| `fn_800B2520` | `battle_draw_status_plate` | `battle.c` |
| `fn_800B2ACC` | `battle_draw_portrait_cell` | `battle.c` |
| `fn_800B2CEC` | `battle_menu_row_build` | `battle.c` |
| `fn_800B3080` | `battle_draw_hud` | `battle.c` |
| `fn_800B3494` | `battle_mon_fade` | `battle.c` |
| `fn_800B36EC` | `battle_mons_fade` | `battle.c` |
| `fn_800B3760` | `battle_draw_3d` | `battle.c` |
| `fn_800B3808` | `battle_mon_move_toward` | `battle.c` |
| `fn_800B3958` | `battle_mon_lunge` | `battle.c` |
| `fn_800B3AB0` | `battle_mon_turn` | `battle.c` |
| `fn_800B3C00` | `battle_mon_anim` | `battle.c` |
| `fn_800B3DB8` | `battle_fx_summon` | `battle.c` |
| `fn_800B3FF8` | `battle_run_summon` | `battle.c` |
| `fn_800B40A8` | `battle_fx_summon_targets` | `battle.c` |
| `fn_800B4264` | `battle_run_summon_targets` | `battle.c` |
| `fn_800B4308` | `battle_fx_debuff` | `battle.c` |
| `fn_800B43F0` | `battle_run_debuff` | `battle.c` |
| `fn_800B44E4` | `battle_fx_buff` | `battle.c` |
| `fn_800B4760` | `battle_run_buff` | `battle.c` |
| `fn_800B4854` | `battle_fx_skill_status` | `battle.c` |
| `fn_800B494C` | `battle_run_skill_status` | `battle.c` |
| `fn_800B4A40` | `battle_fx_damage` | `battle.c` |
| `fn_800B4E44` | `battle_run_damage` | `battle.c` |
| `fn_800B4F7C` | `battle_fx_revive` | `battle.c` |
| `fn_800B50CC` | `battle_run_revive` | `battle.c` |
| `fn_800B51C0` | `battle_fx_heal` | `battle.c` |
| `fn_800B52E4` | `battle_run_heal` | `battle.c` |
| `fn_800B53D8` | `battle_fx_energy` | `battle.c` |
| `fn_800B5458` | `battle_run_energy` | `battle.c` |
| `fn_800B5544` | `battle_fx_initiative` | `battle.c` |
| `fn_800B55C4` | `battle_run_initiative` | `battle.c` |
| `fn_800B56B0` | `battle_fx_attack` | `battle.c` |
| `fn_800B5730` | `battle_run_attack` | `battle.c` |
| `fn_800B581C` | `battle_fx_revive_plain` | `battle.c` |
| `fn_800B5918` | `battle_run_revive_plain` | `battle.c` |
| `fn_800B5A04` | `battle_fx_special_status` | `battle.c` |
| `fn_800B5AE4` | `battle_run_special_status` | `battle.c` |
| `fn_800B5C1C` | `battle_special_lands` | `battle.c` |
| `fn_800B5D38` | `battle_fx_heal_percent` | `battle.c` |
| `fn_800B5E0C` | `battle_run_heal_percent` | `battle.c` |
| `fn_800B62F8` | `battle_run_special_attack` | `battle.c` |
| `fn_800B68A0` | `battle_run_special_attack_weaken` | `battle.c` |
| `fn_800B6A4C` | `battle_special_attack_lands` | `battle.c` |
| `fn_800B6B3C` | `battle_fx_counter` | `battle.c` |
| `fn_800B6E00` | `battle_fx_attack_basic` | `battle.c` |
| `fn_800B7578` | `battle_run_attack_basic` | `battle.c` |
| `fn_800B76F0` | `battle_target_dodges` | `battle.c` |
| `fn_800B791C` | `battle_mon_is_class` | `battle.c` |
| `fn_800B7960` | `battle_mon_is_down` | `battle.c` |
| `fn_800B799C` | `battle_mon_is_alive` | `battle.c` |
| `fn_800B79D8` | `battle_mon_present` | `battle.c` |
| `fn_800B7A00` | `battle_skill_targets` | `battle.c` |
| `fn_800B7BFC` | `battle_usable_skills` | `battle.c` |
| `fn_800B7CFC` | `battle_special_targets` | `battle.c` |
| `fn_800B7ED4` | `battle_special_ready` | `battle.c` |
| `fn_800B804C` | `battle_mon_can_act` | `battle.c` |
| `fn_800B80CC` | `battle_mon_status_mask` | `battle.c` |
| `fn_800B81C0` | `battle_apply_status` | `battle.c` |
| `fn_800B83E4` | `battle_status_tick` | `battle.c` |
| `fn_800B8758` | `battle_statuses_tick` | `battle.c` |
| `fn_800B88A0` | `battle_mon_clear_guard` | `battle.c` |
| `fn_800B88D8` | `battle_queue_reset` | `battle.c` |
| `fn_800B8918` | `battle_queue_advance` | `battle.c` |
| `fn_800B8938` | `battle_queue_remove` | `battle.c` |
| `fn_800B899C` | `battle_queue_next` | `battle.c` |
| `fn_800B8B0C` | `battle_queue_build` | `battle.c` |
| `fn_800B8D20` | `battle_can_continue` | `battle.c` |
| `fn_800B8DD8` | `battle_cam_push_out` | `battle.c` |
| `fn_800B8FF4` | `battle_cam_push_out_cur` | `battle.c` |
| `fn_800B9024` | `battle_cam_cursor_step` | `battle.c` |
| `fn_800B91B4` | `battle_cam_frame` | `battle.c` |
| `fn_800B9698` | `battle_cam_place` | `battle.c` |
| `fn_800B99B0` | `battle_skill_cues` | `battle.c` |
| `fn_800B9A90` | `battle_mon_cues` | `battle.c` |
| `fn_800B9BBC` | `battle_mon_load_sounds` | `battle.c` |
| `fn_800B9C60` | `battle_side_combo` | `battle.c` |
| `fn_800B9D88` | `battle_pair_combo` | `battle.c` |
| `fn_800B9EBC` | `battle_flee_roll` | `battle.c` |
| `fn_800BA01C` | `battle_result` | `battle.c` |
| `fn_800BA11C` | `battle_count_toward` | `battle.c` |
| `fn_800BA1D8` | `battle_hp_display_update` | `battle.c` |
| `fn_800BA268` | `battle_score_display_update` | `battle.c` |
| `fn_800BA328` | `battle_add_score` | `battle.c` |
| `fn_800BA40C` | `battle_exp_display_step` | `battle.c` |
| `fn_800BA474` | `battle_add_exp` | `battle.c` |
| `fn_800BA594` | `battle_mon_regrow` | `battle.c` |
| `fn_800BA5F4` | `battle_marshal_exp_display_step` | `battle.c` |
| `fn_800BA658` | `battle_add_marshal_exp` | `battle.c` |
| `fn_800BA6C4` | `battle_marshal_regrow` | `battle.c` |
| `fn_800BA728` | `battle_affinity_drift` | `battle.c` |
| `fn_800BAA78` | `battle_exp_catch_up` | `battle.c` |
| `fn_800BABB8` | `battle_pick_target` | `battle.c` |
| `fn_800BAD14` | `battle_compare` | `battle.c` |
| `fn_800BADC0` | `battle_mask_filter_stat` | `battle.c` |
| `fn_800BB354` | `battle_ai_skill_card` | `battle.c` |
| `fn_800BB4EC` | `battle_ai_special` | `battle.c` |
| `fn_800BB64C` | `battle_ai_attack` | `battle.c` |
| `fn_800BB780` | `battle_ai_cure` | `battle.c` |
| `fn_800BB934` | `battle_ai_combo` | `battle.c` |
| `fn_800BBBB4` | `battle_ai_heal` | `battle.c` |
| `fn_800BBDB4` | `battle_ai_revive` | `battle.c` |
| `fn_800BBF48` | `battle_ai_choose` | `battle.c` |
| `fn_800BC070` | `battle_turn_step` | `battle.c` |
| `fn_800BF650` | `battle_update` | `battle.c` |
| `fn_800C0590` | `battle_exit` | `battle.c` |
| `fn_800C068C` | `battle_apply_traits` | `battle.c` |
| `fn_800C096C` | `battle_marshal_ability` | `battle.c` |
| `fn_800C0A0C` | `battle_mon_reset` | `battle.c` |
| `fn_800C0B00` | `battle_mon_init` | `battle.c` |
| `fn_800C0B8C` | `battle_load_mon_assets` | `battle.c` |
| `fn_800C0CF4` | `battle_attach_mask` | `battle.c` |
| `fn_800C0DE8` | `battle_attach_all` | `battle.c` |
| `fn_800C0F4C` | `battle_start_music` | `battle.c` |
| `fn_800C10B4` | `battle_cam_fit_positions` | `battle.c` |
| `fn_800C1178` | `battle_cam_setup` | `battle.c` |
| `fn_800C13C4` | `battle_setup_models` | `battle.c` |
| `fn_800C159C` | `battle_build_arena` | `battle.c` |
| `fn_800C1BC0` | `battle_load_assets` | `battle.c` |
| `fn_800C1D08` | `battle_enter` | `battle.c` |
| `fn_800C2330` | `cmenu_draw_ranking_if_any` | `card_menu.c` |
| `fn_800C23A4` | `cmenu_load_ranking_pictures` | `card_menu.c` |
| `fn_800C2944` | `cmenu_draw_text` | `card_menu.c` |
| `fn_800C29E0` | `cmenu_draw_line` | `card_menu.c` |
| `fn_800C2BBC` | `cmenu_fill_rect` | `card_menu.c` |
| `fn_800C2F24` | `cmenu_draw_image_uv` | `card_menu.c` |
| `fn_800C3204` | `cmenu_draw_image` | `card_menu.c` |
| `fn_800C33F8` | `cmenu_draw_roster_tile` | `card_menu.c` |
| `fn_800C36D8` | `cmenu_draw_formation_marshal` | `card_menu.c` |
| `fn_800C3770` | `cmenu_draw_monster_card` | `card_menu.c` |
| `fn_800C3AC8` | `cmenu_draw_monster_card_known` | `card_menu.c` |
| `fn_800C3EFC` | `cmenu_draw_skill` | `card_menu.c` |
| `fn_800C4364` | `cmenu_draw_codes_fit` | `card_menu.c` |
| `fn_800C4530` | `cmenu_draw_msg_wrapped` | `card_menu.c` |
| `fn_800C4E98` | `cmenu_draw_monster_grid` | `card_menu.c` |
| `fn_800C551C` | `cmenu_draw_formations` | `card_menu.c` |
| `fn_800C5910` | `cmenu_draw_ranking` | `card_menu.c` |
| `fn_800C62EC` | `cmenu_draw_views` | `card_menu.c` |
| `fn_800C6714` | `cmenu_draw_hud` | `card_menu.c` |
| `fn_800C6D3C` | `cmenu_draw_3d` | `card_menu.c` |
| `fn_800C6E80` | `cmenu_cmp_affinity` | `card_menu.c` |
| `fn_800C6FDC` | `cmenu_cmp_energy` | `card_menu.c` |
| `fn_800C70A0` | `cmenu_cmp_def` | `card_menu.c` |
| `fn_800C715C` | `cmenu_cmp_atk` | `card_menu.c` |
| `fn_800C7218` | `cmenu_cmp_hp` | `card_menu.c` |
| `fn_800C72D4` | `cmenu_cmp_level` | `card_menu.c` |
| `fn_800C7390` | `cmenu_cmp_class` | `card_menu.c` |
| `fn_800C7484` | `cmenu_cmp_alpha` | `card_menu.c` |
| `fn_800C7570` | `cmenu_cmp_book` | `card_menu.c` |
| `fn_800C7604` | `cmenu_cmp_keys` | `card_menu.c` |
| `fn_800C76D0` | `cmenu_sort_list` | `card_menu.c` |
| `fn_800C770C` | `cmenu_load_preview` | `card_menu.c` |
| `fn_800C7BE4` | `cmenu_formation_has_monster` | `card_menu.c` |
| `fn_800C8134` | `cmenu_skill_slot_used` | `card_menu.c` |
| `fn_800C8448` | `cmenu_update_camera` | `card_menu.c` |
| `fn_800C85A4` | `cmenu_setup_lights` | `card_menu.c` |
| `fn_800C8664` | `cmenu_update` | `card_menu.c` |
| `fn_800C9AA4` | `cmenu_exit` | `card_menu.c` |
| `fn_800C9CF8` | `cmenu_deploy_selected` | `card_menu.c` |
| `fn_800C9DB0` | `cmenu_preselect_units` | `card_menu.c` |
| `fn_800CA068` | `cmenu_enter` | `card_menu.c` |
| `fn_800CAF74` | `movie_draw` | `thp.c` |
| `fn_800CB014` | `movie_draw_frame` | `thp.c` |
| `fn_800CB6F4` | `movie_get_frame_count` | `thp.c` |
| `fn_800CB738` | `movie_get_cur_frame` | `thp.c` |
| `fn_800CB77C` | `movie_decode_audio` | `thp.c` |
| `fn_800CB830` | `movie_decode_video` | `thp.c` |
| `fn_800CB8A4` | `movie_update` | `thp.c` |
| `fn_800CBA78` | `movie_set_volume` | `thp.c` |
| `fn_800CBBD8` | `movie_set_audio_on` | `thp.c` |
| `fn_800CBC88` | `movie_set_paused` | `thp.c` |
| `fn_800CBD28` | `movie_restart` | `thp.c` |
| `fn_800CBD9C` | `movie_stop` | `thp.c` |
| `fn_800CBE04` | `movie_on_frame_read` | `thp.c` |
| `fn_800CBF2C` | `movie_queue_reads` | `thp.c` |
| `fn_800CC0B4` | `movie_player_step` | `thp.c` |
| `fn_800CC590` | `movie_wake_thread` | `thp.c` |
| `fn_800CC614` | `movie_thread_main` | `thp.c` |
| `fn_800CC64C` | `movie_open_path` | `thp.c` |
| `fn_800CC74C` | `movie_open` | `thp.c` |
| `fn_800CC794` | `movie_shutdown` | `thp.c` |
| `fn_800CC82C` | `movie_mix_audio` | `thp.c` |
| `fn_800CCBB8` | `movie_ai_dma_cb` | `thp.c` |
| `fn_800CCD4C` | `movie_init` | `thp.c` |
| `fn_800CCEC4` | `movie_fill_s16` | `thp.c` |
| `fn_800CCF1C` | `title_draw_blend_image` | `title.c` |
| `fn_800CD2D4` | `title_draw_image` | `title.c` |
| `fn_800CD5C8` | `title_fill_rect` | `title.c` |
| `fn_800CD720` | `title_draw_codes_shadow` | `title.c` |
| `fn_800CD8A0` | `title_draw_msg_shadow` | `title.c` |
| `fn_800CD904` | `title_draw_hud` | `title.c` |
| `fn_800CE6E8` | `title_draw_3d` | `title.c` |
| `fn_800CE6EC` | `title_start_model_cam` | `title.c` |
| `fn_800CE758` | `title_show_models` | `title.c` |
| `fn_800CE7F0` | `title_has_ranking` | `title.c` |
| `fn_800CE854` | `title_update` | `title.c` |
| `fn_800CFBC0` | `title_exit` | `title.c` |
| `fn_800CFC70` | `title_setup_lights` | `title.c` |
| `fn_800CFD84` | `title_enter` | `title.c` |
| `fn_800CFFBC` | `evt_portrait_selected` | `event.c` |
| `fn_800CFFE8` | `evt_window_busy` | `event.c` |
| `fn_800D00D8` | `evt_talk` | `event.c` |
| `fn_800D02CC` | `evt_no_shadow` | `event.c` |
| `fn_800D02FC` | `evt_is_running` | `event.c` |
| `fn_800D0318` | `evt_fill_screen` | `event.c` |
| `fn_800D0464` | `evt_draw_image` | `event.c` |
| `fn_800D0784` | `evt_draw_codes_centred` | `event.c` |
| `fn_800D0900` | `evt_draw_codes_left` | `event.c` |
| `fn_800D0A88` | `evt_draw_msg_line` | `event.c` |
| `fn_800D0B58` | `evt_draw_msg_wrapped` | `event.c` |
| `fn_800D0F5C` | `evt_draw_2d` | `event.c` |
| `fn_800D176C` | `evt_draw_3d` | `event.c` |
| `fn_800D1BE4` | `evt_run_cues` | `event.c` |
| `fn_800D1CEC` | `evt_update` | `event.c` |
| `fn_800D2044` | `evt_cmd_no_shadow` | `event.c` |
| `fn_800D2070` | `evt_cmd_mark` | `event.c` |
| `fn_800D20A8` | `evt_cmd_end` | `event.c` |
| `fn_800D20B4` | `evt_cmd_return` | `event.c` |
| `fn_800D20E4` | `evt_cmd_call` | `event.c` |
| `fn_800D2134` | `evt_cmd_jump` | `event.c` |
| `fn_800D215C` | `evt_cmd_sound_fade` | `event.c` |
| `fn_800D21D0` | `evt_cmd_sound` | `event.c` |
| `fn_800D2218` | `evt_cmd_picture_alpha` | `event.c` |
| `fn_800D2258` | `evt_cmd_curtain_color` | `event.c` |
| `fn_800D22A0` | `evt_cmd_curtain_alpha` | `event.c` |
| `fn_800D22DC` | `evt_cmd_window` | `event.c` |
| `fn_800D24BC` | `evt_cmd_talk` | `event.c` |
| `fn_800D2684` | `evt_cmd_effect` | `event.c` |
| `fn_800D2814` | `evt_cmd_camera` | `event.c` |
| `fn_800D286C` | `evt_cmd_joint_mask` | `event.c` |
| `fn_800D2960` | `evt_cmd_anim` | `event.c` |
| `fn_800D2A48` | `evt_cmd_picture` | `event.c` |
| `fn_800D2AD4` | `evt_cmd_wait` | `event.c` |
| `fn_800D2F30` | `evt_cmd_unload` | `event.c` |
| `fn_800D2FA0` | `evt_cmd_load` | `event.c` |
| `fn_800D33C8` | `evt_run` | `event.c` |
| `fn_800D3480` | `evt_stop` | `event.c` |
| `fn_800D34AC` | `evt_start` | `event.c` |
| `fn_800D378C` | `evt_start_id` | `event.c` |
| `fn_800D3834` | `save_msg_draw` | `save.c` |
| `fn_800D40E4` | `save_checksum` | `save.c` |
| `fn_800D41C4` | `save_write` | `save.c` |
| `fn_800D4860` | `save_on_icon_loaded` | `save.c` |
| `fn_800D48BC` | `save_card_close` | `save.c` |
| `fn_800D4A08` | `save_card_delete` | `save.c` |
| `fn_800D4B50` | `save_card_create` | `save.c` |
| `fn_800D4DA8` | `save_card_format` | `save.c` |
| `fn_800D4EEC` | `save_card_check_space` | `save.c` |
| `fn_800D4FE4` | `save_read` | `save.c` |
| `fn_800D5218` | `save_card_open` | `save.c` |
| `fn_800D5B54` | `save_flow_save` | `save.c` |
| `fn_800D68E8` | `save_flow_load` | `save.c` |
| `fn_800D6FD8` | `save_flow_check` | `save.c` |
| `fn_800D797C` | `save_ctx_init` | `save.c` |
| `fn_800D7B68` | `save_card_cb` | `save.c` |
| `fn_800D7BBC` | `save_card_detach_cb` | `save.c` |
| `fn_800DAF34` | `sd_resume_all` | `sd_master.cpp` |
| `fn_800DAFB0` | `sd_pause_all` | `sd_master.cpp` |
| `fn_800DB028` | `sd_get_volume_a` | `sd_master.cpp` |
| `fn_800DB040` | `sd_get_volume_b` | `sd_master.cpp` |
| `fn_800DB058` | `sd_set_volume_c` | `sd_master.cpp` |
| `fn_800DB23C` | `sd_set_volume_a` | `sd_master.cpp` |
| `fn_800DB420` | `sd_set_volume_b` | `sd_master.cpp` |
| `fn_800DB604` | `sd_fade_finish` | `sd_master.cpp` |
| `fn_800DB8A0` | `sd_owner_volume` | `sd_master.cpp` |
| `fn_800DB99C` | `sd_get_output_mode` | `sd_master.cpp` |
| `fn_800DB9B4` | `sd_set_output_mode` | `sd_master.cpp` |
| `fn_800DBBA4` | `sd_voice_stop` | `sd_master.cpp` |
| `fn_800DBDB0` | `sd_voice_free` | `sd_master.cpp` |
| `fn_800DBE44` | `sd_voice_alloc` | `sd_master.cpp` |
| `fn_800DC054` | `sd_path_entry` | `sd_master.cpp` |
| `fn_800DC094` | `sd_aram_used` | `sd_master.cpp` |
| `fn_800DC138` | `sd_rand_range` | `sd_master.cpp` |
| `fn_800DC190` | `sd_rand` | `sd_master.cpp` |
| `fn_800DC1D0` | `sd_srand` | `sd_master.cpp` |
| `fn_800DC1E8` | `sd_ax_callback` | `sd_master.cpp` |
| `fn_800DC5FC` | `sd_update_voices` | `sd_master.cpp` |
| `fn_800DD1F0` | `sd_update_pitch` | `sd_master.cpp` |
| `fn_800DD3A0` | `sd_shutdown` | `sd_master.cpp` |
| `fn_800DD9F4` | `sd_stream_reset` | `sd_master.cpp` |
| `fn_800DDB3C` | `sd_streams_pause_script` | `sd_stream.cpp` |
| `fn_800DDD20` | `sd_sound_ready` | `sd_stream.cpp` |
| `fn_800DDEF0` | `sd_streams_resume` | `sd_stream.cpp` |
| `fn_800DE190` | `sd_streams_pause` | `sd_stream.cpp` |
| `fn_800DE348` | `sd_streams_stop` | `sd_stream.cpp` |
| `fn_800DE6C8` | `sd_streams_fade` | `sd_stream.cpp` |
| `fn_800DE948` | `sd_streams_set_volume` | `sd_stream.cpp` |
| `fn_800DEBDC` | `sd_stream_place` | `sd_stream.cpp` |
| `fn_800DEC44` | `sd_script_run_ok` | `sd_stream.cpp` |
| `fn_800DEC70` | `sd_script_run` | `sd_stream.cpp` |
| `fn_800DF684` | `sd_stream_start_checked` | `sd_stream.cpp` |
| `fn_800DF6F8` | `sd_stream_start` | `sd_stream.cpp` |
| `fn_800DFC90` | `sd_event_post` | `sd_stream.cpp` |
| `fn_800DFD28` | `sd_stream_requests_run` | `sd_stream.cpp` |
| `fn_800DFEC8` | `sd_stream_request` | `sd_stream.cpp` |
| `fn_800E00AC` | `sd_group_load_bank` | `sd_group.cpp` |
| `fn_800E0224` | `sd_group_has_bank` | `sd_group.cpp` |
| `fn_800E0248` | `sd_group_reset` | `sd_group.cpp` |
| `fn_800E0360` | `sd_group_place` | `sd_group.cpp` |
| `fn_800E03C8` | `sd_groups_resume` | `sd_group.cpp` |
| `fn_800E059C` | `sd_groups_pause` | `sd_group.cpp` |
| `fn_800E07A8` | `sd_groups_pause_script` | `sd_group.cpp` |
| `fn_800E09D8` | `sd_group_stop_voices` | `sd_group.cpp` |
| `fn_800E0A5C` | `sd_sound_fade` | `sd_group.cpp` |
| `fn_800E0C4C` | `sd_group_sound_fade` | `sd_group.cpp` |
| `fn_800E0E14` | `sd_play_b` | `sd_group.cpp` |
| `fn_800E0F68` | `sd_play_a` | `sd_group.cpp` |
| `fn_800E10BC` | `sd_play_check` | `sd_group.cpp` |
| `fn_800E115C` | `sd_play_voice` | `sd_group.cpp` |
| `fn_800E1430` | `sd_make_room` | `sd_group.cpp` |
| `fn_800E164C` | `sd_voice_fade_finish` | `sd_group.cpp` |
| `fn_800E16C0` | `sd_volume_curve` | `sd_loader.cpp` |
| `fn_800E16F0` | `sd_poll` | `sd_loader.cpp` |
| `fn_800E1714` | `sd_bank_loader_step` | `sd_loader.cpp` |
| `fn_800E1AF0` | `sd_bank_arq_cb` | `sd_loader.cpp` |
| `fn_800E1B10` | `sd_bank_dvd_cb` | `sd_loader.cpp` |
| `fn_800E1B44` | `sd_stream_loader_step` | `sd_loader.cpp` |
| `fn_800E22B8` | `sd_stream_arq_cb` | `sd_loader.cpp` |
| `fn_800E22EC` | `sd_stream_dvd_cb` | `sd_loader.cpp` |
| `fn_800E2380` | `sd_read_pack_headers` | `sd_loader.cpp` |
| `fn_800E245C` | `sd_str_header_cb` | `sd_loader.cpp` |
| `fn_800E2478` | `sd_grp_header_cb` | `sd_loader.cpp` |
| `fn_800E2494` | `sd_memset` | `sd_util.cpp` |
| `fn_800E24EC` | `sd_copy_halfwords` | `sd_util.cpp` |
| `fn_800E2570` | `sd_memcpy` | `sd_util.cpp` |
| `fn_800E25F4` | `sd_command` | `sd_init.cpp` |
| `fn_800E2758` | `sd_headers_ready` | `sd_init.cpp` |
| `fn_800E2790` | `sd_init` | `sd_init.cpp` |
| `fn_800E2CC0` | `sd_reverb_setup` | `sd_seq.cpp` |
| `fn_800E2DA4` | `sd_seq_step` | `sd_seq.cpp` |
| `fn_800E2F58` | `sd_seq_start` | `sd_seq.cpp` |
| `lbl_800ECAA0` | `text_msg_index` | DOL data (no unit) |
| `lbl_800F157C` | `text_bank` | DOL data (no unit) |
| `lbl_80148EBC` | `font_image` | DOL data (no unit) |
| `lbl_8015AE80` | `debug_duels` | `card_data.c` |
| `lbl_8015AFFC` | `mission_counts` | `card_data.c` |
| `lbl_8015B000` | `start_units` | `card_data.c` |
| `lbl_8015B230` | `arena_defs` | `card_tables.c` |
| `lbl_80167170` | `stage_table` | `card_tables.c` |
| `lbl_80175540` | `monster_defs` | `card_tables.c` |
| `lbl_80177F9E` | `marshal_defs` | `card_tables.c` |
| `lbl_801781D8` | `exp_table` | `card_tables.c` |
| `lbl_801782A0` | `monster_growth` | `card_tables.c` |
| `lbl_80178750` | `marshal_growth` | `card_tables.c` |
| `lbl_8017876E` | `affinity_bonus` | `card_tables.c` |
| `lbl_801788B8` | `affinity_thresholds` | `card_tables.c` |
| `lbl_801788BE` | `skill_defs` | `card_tables.c` |
| `lbl_80178C14` | `skill_dev_names` | `card_tables.c` |
| `lbl_80179092` | `monster_card_numbers` | `card_tables.c` |
| `lbl_80179280` | `math_sin_table` | `sin_table.c` |
| `lbl_8017A9E8` | `cmenu_fusion_rules` | `card_menu.c` |
| `lbl_8017AA14` | `cmenu_preview_offsets` | `card_menu.c` |
| `lbl_8017AF80` | `evt_offsets` | `title.c` |
| `lbl_8017AFE8` | `evt_commands` | `title.c` |
| `lbl_80181540` | `map_stage_nodes` | `map.c` |
| `lbl_801821C0` | `map_radar_blink` | `map.c` |
| `lbl_8018C340` | `light_shadow_blur_passes` | `light.c` |
| `lbl_8018C344` | `light_shadow_blur` | `light.c` |
| `lbl_8018C380` | `mission_defs` | `card_data.c` |
| `lbl_8018C950` | `cmenu_rows` | `card_menu.c` |
| `lbl_8018CAD0` | `cmenu_comparators` | `card_menu.c` |
| `lbl_8018CBB0` | `movie_volume_table` | `thp.c` |
| `lbl_8018CCB0` | `movie_names` | `thp.c` |
| `lbl_8018CD40` | `evt_cmd_table` | `event.c` |
| `lbl_8018CD94` | `evt_scene_mrg_offsets` | `event.c` |
| `lbl_8018D040` | `sd_volume_table` | `sd_loader.cpp` |
| `lbl_8018D168` | `sd_evt_empty` | `sd_init.cpp` |
| `lbl_8018D16C` | `sd_evt_1000` | `sd_init.cpp` |
| `lbl_8018D188` | `sd_evt_1036` | `sd_init.cpp` |
| `lbl_8018D1A4` | `sd_evt_1037` | `sd_init.cpp` |
| `lbl_8018D1C0` | `sd_evt_1044` | `sd_init.cpp` |
| `lbl_8018D1F4` | `sd_evt_1038` | `sd_init.cpp` |
| `lbl_8018D210` | `sd_evt_1039` | `sd_init.cpp` |
| `lbl_8018D22C` | `sd_evt_103B` | `sd_init.cpp` |
| `lbl_8018D248` | `sd_evt_103C` | `sd_init.cpp` |
| `lbl_8018D264` | `sd_evt_1009` | `sd_init.cpp` |
| `lbl_8018D280` | `sd_evt_100A` | `sd_init.cpp` |
| `lbl_8018D29C` | `sd_evt_103A` | `sd_init.cpp` |
| `lbl_8018D2B8` | `sd_evt_1041` | `sd_init.cpp` |
| `lbl_8018D2D4` | `sd_evt_100C` | `sd_init.cpp` |
| `lbl_8018D308` | `sd_evt_100D` | `sd_init.cpp` |
| `lbl_8018D33C` | `sd_evt_103D` | `sd_init.cpp` |
| `lbl_8018D380` | `sd_evt_1001` | `sd_init.cpp` |
| `lbl_8018D3C4` | `sd_evt_103E` | `sd_init.cpp` |
| `lbl_8018D3E0` | `sd_evt_1002` | `sd_init.cpp` |
| `lbl_8018D424` | `sd_evt_1003` | `sd_init.cpp` |
| `lbl_8018D468` | `sd_evt_1004` | `sd_init.cpp` |
| `lbl_8018D4AC` | `sd_evt_1005` | `sd_init.cpp` |
| `lbl_8018D4F0` | `sd_evt_1006` | `sd_init.cpp` |
| `lbl_8018D534` | `sd_evt_1007` | `sd_init.cpp` |
| `lbl_8018D578` | `sd_evt_1008` | `sd_init.cpp` |
| `lbl_8018D5BC` | `sd_evt_1034` | `sd_init.cpp` |
| `lbl_8018D600` | `sd_evt_1035` | `sd_init.cpp` |
| `lbl_8018D644` | `sd_evt_1040` | `sd_init.cpp` |
| `lbl_8018D688` | `sd_evt_1042` | `sd_init.cpp` |
| `lbl_8018D6CC` | `sd_evt_1043` | `sd_init.cpp` |
| `lbl_8018D710` | `sd_evt_100E` | `sd_init.cpp` |
| `lbl_8018D79C` | `sd_evt_100F` | `sd_init.cpp` |
| `lbl_8018D828` | `sd_evt_1010` | `sd_init.cpp` |
| `lbl_8018D8B4` | `sd_evt_1011` | `sd_init.cpp` |
| `lbl_8018D940` | `sd_evt_1012` | `sd_init.cpp` |
| `lbl_8018D9BC` | `sd_evt_1013` | `sd_init.cpp` |
| `lbl_8018DA38` | `sd_evt_1014` | `sd_init.cpp` |
| `lbl_8018DAB4` | `sd_evt_1015` | `sd_init.cpp` |
| `lbl_8018DB30` | `sd_evt_1016` | `sd_init.cpp` |
| `lbl_8018DB74` | `sd_evt_1018` | `sd_init.cpp` |
| `lbl_8018DBB8` | `sd_evt_1019` | `sd_init.cpp` |
| `lbl_8018DBFC` | `sd_evt_101A` | `sd_init.cpp` |
| `lbl_8018DC88` | `sd_evt_101B` | `sd_init.cpp` |
| `lbl_8018DD14` | `sd_evt_1020` | `sd_init.cpp` |
| `lbl_8018DD58` | `sd_evt_1022` | `sd_init.cpp` |
| `lbl_8018DD9C` | `sd_evt_1023` | `sd_init.cpp` |
| `lbl_8018DE28` | `sd_evt_1024` | `sd_init.cpp` |
| `lbl_8018DEB4` | `sd_evt_1029` | `sd_init.cpp` |
| `lbl_8018DEF8` | `sd_evt_102B` | `sd_init.cpp` |
| `lbl_8018DF3C` | `sd_evt_102E` | `sd_init.cpp` |
| `lbl_8018DF80` | `sd_evt_102F` | `sd_init.cpp` |
| `lbl_8018DFC4` | `sd_evt_1030` | `sd_init.cpp` |
| `lbl_8018E008` | `sd_evt_1031` | `sd_init.cpp` |
| `lbl_8018E04C` | `sd_evt_1032` | `sd_init.cpp` |
| `lbl_8018E090` | `sd_evt_1033` | `sd_init.cpp` |
| `lbl_8018E0D4` | `sd_evt_103F` | `sd_init.cpp` |
| `lbl_8018E118` | `sd_event_scripts` | `sd_init.cpp` |
| `lbl_8018E230` | `sd_reverb_presets` | `sd_seq.cpp` |
| `lbl_8018E260` | `sd_seq_0` | `sd_seq.cpp` |
| `lbl_8018E26C` | `sd_seq_by_cmd` | `sd_seq.cpp` |
| `lbl_8018E270` | `sd_seq_by_id` | `sd_seq.cpp` |
| `lbl_8018E280` | `g_map` | `map.c` |
| `lbl_80190CF4` | `map_menu_panels` | `map.c` |
| `lbl_80190DA4` | `map_menu_panel_cur` | `map.c` |
| `lbl_80190DA8` | `g_map_units` | `map.c` |
| `lbl_801958A8` | `g_map_nodes` | `map.c` |
| `lbl_80195A48` | `g_map_fog` | `map.c` |
| `lbl_80195A80` | `g_map_fog_keys` | `map.c` |
| `lbl_80195AE0` | `g_map_lights` | `map.c` |
| `lbl_80195BE8` | `g_map_light_descs` | `map.c` |
| `lbl_80195C0C` | `g_map_light_keys` | `map.c` |
| `lbl_80195D2C` | `g_map_camera` | `map.c` |
| `lbl_80195DB0` | `g_map_pad` | `map.c` |
| `lbl_801BC6B8` | `light_shadow_cull_dist` | `light.c` |
| `lbl_801BC6BC` | `light_shadow_result` | `light.c` |
| `lbl_801BCA80` | `g_game` | `card_data.c` |
| `lbl_801BF3E8` | `ui_boxes` | `ui.c` |
| `lbl_801BF7E0` | `g_battle` | `battle.c` |
| `lbl_801BFC00` | `g_cmenu` | `card_menu.c` |
| `lbl_801D1080` | `title_game_backup` | `title.c` |
| `lbl_801D1084` | `title_movie_ready` | `title.c` |
| `lbl_801D1088` | `title_demo_running` | `title.c` |
| `lbl_801D108C` | `title_state` | `title.c` |
| `lbl_801D10B8` | `evt_state` | `event.c` |
| `lbl_801D1550` | `sd_load_state` | `sd_loader.cpp` |
| `lbl_801D15A0` | `sd_str_header` | `sd_init.cpp` |
| `lbl_801D1700` | `g_sd_stream_buf` | `sd_init.cpp` |
| `lbl_801D1704` | `g_sd` | `sd_init.cpp` |
| `lbl_801D1720` | `sd_dvd_buf` | `sd_init.cpp` |
| `lbl_80251760` | `sd_state` | `sd_init.cpp` |
| `lbl_802841A0` | `sd_grp_header` | `sd_init.cpp` |

## Effect-module batch of 2026-10-28 (lane SL279)

The `sure` and `likely` rows of lane SL111's effect-module proposals for z020, z171 and z132 (`docs/proposed-names.md`), in the modules' `symbols.txt` and sources. z020 `fn_10_3374` (`fx_mb_draw_z020`), named in `tools/behav_check.py`'s known list, was applied by the orchestrator at the merge together with that entry. Bytes unchanged (main.dol OK, 233 modules OK).

| Old | New | Unit |
|---|---|---|
| `fn_37_3F7C` | `fx_scr80_orbit_place_z171` | `effect/z171.c` |
| `fn_37_4348` | `fx_scr80_orbit_draw_z171` | `effect/z171.c` |
| `fn_37_4840` | `fx_disc_draw_z171` | `effect/z171.c` |
| `fn_37_4E9C` | `fx_sparks80_draw_z171` | `effect/z171.c` |
| `fn_37_5C20` | `fx_dst_sparks_draw_z171` | `effect/z171.c` |
| `fn_37_6294` | `fx_ch125_rays_draw_z171` | `effect/z171.c` |
| `fn_37_1068` | `fx_scr80_init_z171` | `effect/z171.c` |
| `fn_37_2068` | `fx_scr80_step_z171` | `effect/z171.c` |
| `fn_37_5210` | `fx_picture_halves_draw_z171` | `effect/z171.c` |
| `fn_37_48` | `fx_z171_init_models` | `effect/z171.c` |
| `fn_10_3F38` | `fx_scr80_orbit_place_z020` | `effect/z020.c` |
| `fn_10_47FC` | `fx_rings2_draw_z020` | `effect/z020.c` |
| `fn_10_30CC` | `fx_mb_place_z020` | `effect/z020.c` |
| `fn_10_602C` | `fx_dst_sparks_draw_z020` | `effect/z020.c` |
| `fn_10_10F8` | `fx_scr80_init_z020` | `effect/z020.c` |
| `fn_10_2058` | `fx_scr80_step_z020` | `effect/z020.c` |
| `fn_10_55F4` | `fx_picture_halves_draw_z020` | `effect/z020.c` |
| `fn_10_4F08` | `fx_hand_sparks_draw_z020` | `effect/z020.c` |
| `fn_10_48` | `fx_z020_init_models` | `effect/z020.c` |
| `fn_30_D4C` | `fx_z132_beam_init` | `effect/z132.c` |
| `fn_30_1650` | `fx_z132_beam_step` | `effect/z132.c` |
| `fn_30_4C04` | `fx_z132_col_init` | `effect/z132.c` |
| `fn_30_5000` | `fx_z132_col_step` | `effect/z132.c` |
| `fn_30_39B8` | `fx_orbit64b_draw_z132` | `effect/z132.c` |
| `fn_30_4228` | `fx_strands32_place_z132` | `effect/z132.c` |
| `fn_30_60E8` | `fx_strands32_place_z132b` | `effect/z132.c` |
| `fn_30_465C` | `fx_streams32_draw_z132` | `effect/z132.c` |
| `fn_30_6508` | `fx_streams32_draw_z132b` | `effect/z132.c` |
| `fn_30_5D08` | `fx_orbit64b_draw_z132b` | `effect/z132.c` |
| `fn_10_3374` | `fx_mb_draw_z020` | z020 (applied by the orchestrator at the SL279 merge, with `tools/behav_check.py`'s known entry) |

## Effect module functions b000-b099 (lane SL280, 2026-10-28)

Module-local functions of the effect modules b017-b098, named after the library body they are (`fx_trail_init_<module>`: `fx_trail_init.inc` with the module's constants; `fx_tr48_*`: the `tr48` family, b085's relatives with a `_b085` suffix) or after their role (b017's and b022's starts, steps, places and draws, the proposals of lanes SL151/SL162). `fn_70_B94` (b020) was not renamed: `port/tools/gen_effect_modules.py` names it (see `docs/proposed-names.md`).

| Old | New | Unit |
|---|---|---|
| `fn_67_448` | `fx_trail_init_b017` | `effect/b017.c` |
| `fn_67_644` | `fx_b017_init_a` | `effect/b017.c` |
| `fn_67_968` | `fx_b017_init_b` | `effect/b017.c` |
| `fn_67_1200` | `fx_b017_update_a` | `effect/b017.c` |
| `fn_67_1D68` | `fx_b017_line_place` | `effect/b017.c` |
| `fn_67_1EA8` | `fx_b017_line_draw` | `effect/b017.c` |
| `fn_67_22C4` | `fx_b017_band_place` | `effect/b017.c` |
| `fn_67_283C` | `fx_b017_helix_place` | `effect/b017.c` |
| `fn_67_3298` | `fx_trails2p_step` | `effect/b017.c` |
| `fn_67_35E8` | `fx_trails2p_draw` | `effect/b017.c` |
| `fn_67_3B5C` | `fx_b017_update_b` | `effect/b017.c` |
| `fn_67_3FB4` | `fx_b017_dome_place` | `effect/b017.c` |
| `fn_67_4174` | `fx_b017_dome_draw` | `effect/b017.c` |
| `fn_67_470C` | `fx_b017_rings_a_place` | `effect/b017.c` |
| `fn_67_4934` | `fx_b017_rings_a_draw` | `effect/b017.c` |
| `fn_67_4EFC` | `fx_b017_rings_b_place` | `effect/b017.c` |
| `fn_67_5130` | `fx_b017_rings_b_draw` | `effect/b017.c` |
| `fn_68_BD4` | `fx_trail_init_b018` | `effect/b018.c` |
| `fn_71_B88` | `fx_trail_init_b021` | `effect/b021.c` |
| `fn_72_388` | `fx_trail_init_b022` | `effect/b022.c` |
| `fn_72_580` | `fx_b022_init` | `effect/b022.c` |
| `fn_72_13B0` | `fx_b022_update` | `effect/b022.c` |
| `fn_72_1D60` | `fx_b022_u_place` | `effect/b022.c` |
| `fn_72_24A4` | `fx_b022_column_place` | `effect/b022.c` |
| `fn_72_2720` | `fx_b022_column_draw` | `effect/b022.c` |
| `fn_72_2CA8` | `fx_b022_disc_place` | `effect/b022.c` |
| `fn_72_2F18` | `fx_b022_disc_draw` | `effect/b022.c` |
| `fn_72_3374` | `fx_b022_ring_place` | `effect/b022.c` |
| `fn_72_35D8` | `fx_b022_ring_draw` | `effect/b022.c` |
| `fn_72_3908` | `fx_b022_helix_place` | `effect/b022.c` |
| `fn_72_3ACC` | `fx_b022_helix_draw` | `effect/b022.c` |
| `fn_72_3E68` | `fx_b022_lattice_place` | `effect/b022.c` |
| `fn_74_B98` | `fx_trail_init_b024` | `effect/b024.c` |
| `fn_79_B9C` | `fx_trail_init_b029` | `effect/b029.c` |
| `fn_80_BE0` | `fx_trail_init_b030` | `effect/b030.c` |
| `fn_93_890` | `fx_trail_init_b046` | `effect/b046.c` |
| `fn_99_3A0` | `fx_tr48_init` | `effect/b084.c` |
| `fn_99_818` | `fx_tr48_step` | `effect/b084.c` |
| `fn_99_CBC` | `fx_tr48_trail_place` | `effect/b084.c` |
| `fn_99_F2C` | `fx_tr48_trail_draw` | `effect/b084.c` |
| `fn_99_1080` | `fx_tr48_rings_place` | `effect/b084.c` |
| `fn_99_1234` | `fx_tr48_rings_draw` | `effect/b084.c` |
| `fn_99_1568` | `fx_tr48_sparks_place` | `effect/b084.c` |
| `fn_99_1758` | `fx_tr48_sparks_draw` | `effect/b084.c` |
| `fn_100_3C4` | `fx_tr48_init_b085` | `effect/b085.c` |
| `fn_100_8BC` | `fx_tr48_step_b085` | `effect/b085.c` |
| `fn_100_D98` | `fx_tr48_trail_place_b085` | `effect/b085.c` |
| `fn_100_10F4` | `fx_tr48_trail_draw_b085` | `effect/b085.c` |
| `fn_100_149C` | `fx_tr48_rings_place_b085` | `effect/b085.c` |
| `fn_100_1658` | `fx_tr48_rings_draw_b085` | `effect/b085.c` |
| `fn_100_198C` | `fx_tr48_sparks_place_b085` | `effect/b085.c` |
| `fn_100_1BF4` | `fx_tr48_sparks_draw_b085` | `effect/b085.c` |
| `fn_101_910` | `fx_trail_init_b087` | `effect/b087.c` |
| `fn_103_8A4` | `fx_trail_init_b089` | `effect/b089.c` |
| `fn_108_BA0` | `fx_trail_init_b098` | `effect/b098.c` |

## Effect-module batch b100-b199 (lane SL281)

Every module-local `fn_NN_XXXX` of b100-b199 (34), in the modules' `symbols.txt`, sources and the current docs. The trail starts (the `FXTI_NAME` body of `fx_trail_init.inc`) are `fx_trail_init_<module>`; b119's bodies are the tr48 family its macros already named (`fx_tr48_*_b119`); b152's module-local rainbow-rite bodies take the rite part names (`fx_rite_<part>_b152`, replacing the comments' `fx_r152_*` proposals); b179's are the names its comments proposed. All `sure` (a library body or the role its source comment documents). Not renamed: `fn_162_1774` in `tools/struct_diag_fixtures.json` (a fixture at the historical commit `1da0cebb^`, where the old name is right) and the old names in `docs/matching-log.md` (history). Bytes unchanged (main.dol OK, 233 modules OK).

| Old | New | Unit |
|---|---|---|
| `fn_111_B90` | `fx_trail_init_b101` | `effect/b101.c` |
| `fn_123_89C` | `fx_trail_init_b121` | `effect/b121.c` |
| `fn_149_BE0` | `fx_trail_init_b153` | `effect/b153.c` |
| `fn_152_BF4` | `fx_trail_init_b158` | `effect/b158.c` |
| `fn_160_8C4` | `fx_trail_init_b175` | `effect/b175.c` |
| `fn_148_3EC` | `fx_trail_init_b152` | `effect/b152.c` |
| `fn_122_3A0` | `fx_tr48_init_b119` | `effect/b119.c` |
| `fn_122_80C` | `fx_tr48_step_b119` | `effect/b119.c` |
| `fn_122_CB0` | `fx_tr48_trail_place_b119` | `effect/b119.c` |
| `fn_122_F20` | `fx_tr48_trail_draw_b119` | `effect/b119.c` |
| `fn_122_1074` | `fx_tr48_rings_place_b119` | `effect/b119.c` |
| `fn_122_1228` | `fx_tr48_rings_draw_b119` | `effect/b119.c` |
| `fn_122_155C` | `fx_tr48_sparks_place_b119` | `effect/b119.c` |
| `fn_122_174C` | `fx_tr48_sparks_draw_b119` | `effect/b119.c` |
| `fn_148_844` | `fx_rite_init_b152` | `effect/b152.c` |
| `fn_148_11C8` | `fx_rite_update_b152` | `effect/b152.c` |
| `fn_148_1BCC` | `fx_rite_u_place_b152` | `effect/b152.c` |
| `fn_148_1D20` | `fx_rite_u_draw_b152` | `effect/b152.c` |
| `fn_148_22E8` | `fx_rite_l_place_b152` | `effect/b152.c` |
| `fn_148_240C` | `fx_rite_b_place_b152` | `effect/b152.c` |
| `fn_148_2618` | `fx_rite_b_draw_b152` | `effect/b152.c` |
| `fn_148_2CFC` | `fx_rite_v_draw_b152` | `effect/b152.c` |
| `fn_148_30AC` | `fx_rite_w_place_b152` | `effect/b152.c` |
| `fn_148_3284` | `fx_rite_w_draw_b152` | `effect/b152.c` |
| `fn_148_3808` | `fx_rite_h_draw_b152` | `effect/b152.c` |
| `fn_162_BC8` | `fx_b179_init` | `effect/b179.c` |
| `fn_162_1774` | `fx_b179_step` | `effect/b179.c` |
| `fn_162_1E90` | `fx_b179_shell_place` | `effect/b179.c` |
| `fn_162_21F8` | `fx_b179_shell_draw` | `effect/b179.c` |
| `fn_162_2968` | `fx_b179_rays_draw` | `effect/b179.c` |
| `fn_162_2CF0` | `fx_b179_sparks_place` | `effect/b179.c` |
| `fn_162_2F08` | `fx_b179_sparks_draw` | `effect/b179.c` |
| `fn_162_3200` | `fx_b179_glow_place` | `effect/b179.c` |
| `fn_162_32FC` | `fx_b179_glow_draw` | `effect/b179.c` |

## Effect-module batch z (lane SL282)

The last `fn_NN_XXXX` module-local functions of the z effect modules, in the modules' `symbols.txt`, sources, `tools/behav_check.py` (z042 sheet draw known entry) and `tools/struct_diag_fixtures.json`; all `likely`. No `port/` reference to any old name. Every z module is now fully named.

| Old | New | Unit | Reason |
|---|---|---|---|
| `fn_10_1D5C` | `fx_hrp_portrait_draw_z020` | `effect/z020.c` | the `fx_hrp_portrait_draw` pattern (picture of the two models on the first frame) |
| `fn_10_4C38` | `fx_hand_sparks_place_z020` | `effect/z020.c` | the `fx_scr80_swarm_place` pattern for the hand sparks drawn by `fx_hand_sparks_draw_z020` |
| `fn_15_E74` | `fx_z042_init` | `effect/z042.c` | start state |
| `fn_15_1434` | `fx_z042_step` | `effect/z042.c` | one frame |
| `fn_15_1AE4` | `fx_z042_sheet_place` | `effect/z042.c` | SL111 proposal |
| `fn_15_2258` | `fx_z042_sheet_draw` | `effect/z042.c` | SL111 proposal |
| `fn_15_2874` | `fx_z042_drop_rings_place` | `effect/z042.c` | SL111 proposal |
| `fn_15_2A48` | `fx_z042_drop_rings_draw` | `effect/z042.c` | SL111 proposal |
| `fn_15_3134` | `fx_z042_wall_place` | `effect/z042.c` | SL111 proposal |
| `fn_15_3370` | `fx_z042_wall_draw` | `effect/z042.c` | SL111 proposal |
| `fn_15_376C` | `fx_z042_rise_place` | `effect/z042.c` | SL111 proposal |
| `fn_15_38F8` | `fx_z042_rise_draw` | `effect/z042.c` | SL111 proposal |
| `fn_15_3C54` | `fx_vz069_water_place_z042` | `effect/z042.c` | SL111 proposal |
| `fn_18_50C` | `fx_trail_init_z061` | `effect/z061.c` | `fx_trail_init.inc` with z061's constants (`FXTI_NAME`) |
| `fn_37_1DD8` | `fx_bgd_portrait_draw_z171` | `effect/z171.c` | `fx_bgd_portrait_draw`'s body for the elves |
| `fn_37_3094` | `fx_mb_place_z171` | `effect/z171.c` | the `fx_mb_place_r2` pattern (grid tables for `fx_scrgrid_draw_r3`); z020's slot is `fx_mb_place_z020` |
| `fn_37_4BCC` | `fx_sparks80_place_z171` | `effect/z171.c` | the 80 rising sparks drawn by `fx_sparks80_draw_z171` |
| `fn_37_5944` | `fx_dst_sparks_place_z171` | `effect/z171.c` | the 100 sparks drawn by `fx_dst_sparks_draw_z171` |

## Batch of 2026-10-28 (lane SL283)

Lane N1's `?` rows (`docs/proposed-names.md`) re-read against the code: 46 symbols and one struct field applied, several of them with a name changed after reading (marked *refined*). Rows whose old name the PC port still uses, and the two effect-module callees, were left (see `proposed-names.md`).

- Refined: `fn_800A5B7C` `marshal_set_level` (as `marshal_init_level` but keeps `unlocked`/`seen`/`army_slot`, the pair of `roster_set_level`); `fn_80095364` `model_pobj_set_saved_cull` (sets the saved cull bits 14..15 that `model_pobj_restore_cull` copies back); `fn_800D5764` `save_card_mount_first` (each flow's state-1 mount, shows message 0x64A; `save_card_mount` is the re-mount of later states and sets `retry` on no card); `fn_800DB978` `sd_set_voice_limits` (the second word is the busy-voice limit `sd_group.cpp` steals voices above; the first is not read); `fn_800C798C` `cmenu_fuse_monster` (applies a `cmenu_fusion_rules` row: replaces the monster by its fusion); `fn_800C80AC` `cmenu_formation_rating` (sum of the formation's monster ratings); `fn_800C9B08` `cmenu_load_assets`; `fn_8002C6C4` `hud_draw_msg_centered` (centred on x, scaled to `a` cells, returns the half width); `fn_8002C8CC` `hud_draw_msg_fit` (left-aligned, scaled to `half * 2` cells); `fn_800B786C` `battle_mon_has_night_adept` (trait kind 14, handbook 3.7); `fn_800C0604` `battle_has_special_card` (a card with `sub_effect` 2, which enables the kind-8 special); `MapScene.unk1088` `msg_window_flags` (bit 0: the map message window is open; the word heads the `HudMsgRef` that `hud_draw_msg_window` reads).

| Old | New | Unit |
|---|---|---|
| `fn_800A51DC` | `game_get_backup_block` | `card_data.c` |
| `fn_800A5B7C` | `marshal_set_level` | `card_data.c` |
| `fn_800A6648` | `roster_set_level` | `card_data.c` |
| `fn_80095364` | `model_pobj_set_saved_cull` | `model.c` |
| `fn_800CC020` | `movie_on_header_read` | `thp.c` |
| `fn_800D5330` | `save_card_mount` | `save.c` |
| `fn_800D5764` | `save_card_mount_first` | `save.c` |
| `fn_800DB978` | `sd_set_voice_limits` | `sd_master.cpp` |
| `fn_800C204C` | `cmenu_draw_info_window` | `card_menu.c` |
| `fn_800C2D4C` | `cmenu_draw_capture` | `card_menu.c` |
| `fn_800C323C` | `cmenu_draw_picture_tile` | `card_menu.c` |
| `fn_800C3514` | `cmenu_draw_marshal_tile` | `card_menu.c` |
| `fn_800C3B70` | `cmenu_draw_monster_detail` | `card_menu.c` |
| `fn_800C48C8` | `cmenu_draw_skill_help` | `card_menu.c` |
| `fn_800C49FC` | `cmenu_draw_skill_list` | `card_menu.c` |
| `fn_800C4BF4` | `cmenu_draw_equipped_skills` | `card_menu.c` |
| `fn_800C5CC0` | `cmenu_draw_score_row` | `card_menu.c` |
| `fn_800C5ED0` | `cmenu_draw_challenge_scores` | `card_menu.c` |
| `fn_800C6A14` | `cmenu_draw_preview_shadow` | `card_menu.c` |
| `fn_800C782C` | `cmenu_select_formation` | `card_menu.c` |
| `fn_800C798C` | `cmenu_fuse_monster` | `card_menu.c` |
| `fn_800C7C78` | `cmenu_list_usable_skills` | `card_menu.c` |
| `fn_800C80AC` | `cmenu_formation_rating` | `card_menu.c` |
| `fn_800C81FC` | `cmenu_equip_skill` | `card_menu.c` |
| `fn_800C9B08` | `cmenu_load_assets` | `card_menu.c` |
| `lbl_8017AAAC` | `cmenu_challenge_levels` | `card_menu.c` |
| `fn_80026A70` | `hud_draw_system_icon` | `hud.c` |
| `fn_80026BBC` | `hud_draw_picture_framed` | `hud.c` |
| `fn_8002AB14` | `hud_draw_tint` | `hud.c` |
| `fn_8002C6C4` | `hud_draw_msg_centered` | `hud.c` |
| `fn_8002C8CC` | `hud_draw_msg_fit` | `hud.c` |
| `lbl_80182328` | `hud_marshal_blink` | `hud.c` |
| `lbl_80182329` | `hud_monster_blink` | `hud.c` |
| `lbl_80195DC0` | `hud_marshal_blink_timer` | `hud.c` |
| `lbl_80195DC4` | `hud_monster_blink_timer` | `hud.c` |
| `fn_800AD20C` | `battle_mon_edge_point` | `battle.c` |
| `fn_800B0110` | `battle_draw_image_ex_u8` | `battle.c` |
| `fn_800B786C` | `battle_mon_has_night_adept` | `battle.c` |
| `fn_800BB224` | `battle_ai_maybe_wait` | `battle.c` |
| `fn_800BB2BC` | `battle_ai_maybe_guard` | `battle.c` |
| `fn_800C0604` | `battle_has_special_card` | `battle.c` |
| `fn_800C0F48` | `battle_note_event` | `battle.c` |
| `fn_80008668` | `map_engage_init` | `map.c` |
| `lbl_8018C338` | `gxcache_line_offs` | `gxstate.c` |
| `lbl_8018C339` | `gxcache_point_offs` | `gxstate.c` |
| `lbl_8018E268` | `sd_seq_empty` | `sd_seq.cpp` |
| `unk1088` | `msg_window_flags` | `MapScene` field (`map_types.h`) |

## Batch of 2026-10-28 (lane SL286)

Two main.dol functions the effect modules call, confirmed from their bodies: `model_capture_end` is the one-line
`model_pass_end()` wrapper the modules call after a model capture (11 modules); `battle_model_front_point` pops a
battle handle and returns `battle_mon_edge_point` with the battle camera's facing (`math_dir_to_euler(look_dir)`, yaw
+ pi; 64 modules). Data labels: the 60 strings of `skill_dev_names` are named `skill_name_<name>` after the text they
spell (the two Shift-JIS ones as `skill_name_wormhole` and `skill_name_ancient_jar`); the 50 21-word scenery offset
tables are named after the archive and the index of their pointer table (`g_arena_scene_offsets[i]` ->
`scene_offsets_battleNN` for Model/BATTLE%02d.MRG, `g_stage_scene_offsets[i]` -> `scene_offsets_localNN` for
Model/LOCAL%02d.MRG); `s_gx_default_mat_color` is the material colour `gxcache_chan_mat_color(NULL)` falls back to and
`s_gx_copy_clear_color` the `GXSetCopyClear` colour. Left because `port/` uses them: the three `MissionDef` arrays
(`lbl_80159118`/`lbl_80159D4C`/`lbl_8015A8F4`, proposed `mission_defs_yugi`/`_kaiba`/`_joey`;
`port/src/port_data_tables.c:82-84,102-104`) and `lbl_8017AA38` (proposed `cmenu_slot_order`; `port/docs/mouse.md:156`).
Left as it is: `lbl_80181184`, a dtk-merged block of `event.c` rodata (window positions, message ids, floats).

| old | new | unit |
|---|---|---|
| `fn_8009784C` | `model_capture_end` | `model.c` |
| `fn_800AD180` | `battle_model_front_point` | `battle.c` |
| `lbl_80178D08` | `skill_name_legendary_sword` | `card_tables.c` |
| `lbl_80178D18` | `skill_name_dark_energy` | `card_tables.c` |
| `lbl_80178D24` | `skill_name_beast_fangs` | `card_tables.c` |
| `lbl_80178D30` | `skill_name_laser_cannon_armor` | `card_tables.c` |
| `lbl_80178D43` | `skill_name_silver_bow_and_arrow` | `card_tables.c` |
| `lbl_80178D58` | `skill_name_dragon_treasure` | `card_tables.c` |
| `lbl_80178D68` | `skill_name_cyber_shield` | `card_tables.c` |
| `lbl_80178D75` | `skill_name_violet_crystal` | `card_tables.c` |
| `lbl_80178D84` | `skill_name_book_of_secret_arts` | `card_tables.c` |
| `lbl_80178D98` | `skill_name_black_pendant` | `card_tables.c` |
| `lbl_80178DA6` | `skill_name_chaos_blaze` | `card_tables.c` |
| `lbl_80178DB2` | `skill_name_solar_shine` | `card_tables.c` |
| `lbl_80178DBE` | `skill_name_bless_of_moonlight` | `card_tables.c` |
| `lbl_80178DD1` | `skill_name_power_of_nature` | `card_tables.c` |
| `lbl_80178DE1` | `skill_name_dragon_capture_jar` | `card_tables.c` |
| `lbl_80178DF4` | `skill_name_raimei` | `card_tables.c` |
| `lbl_80178DFB` | `skill_name_raigeki` | `card_tables.c` |
| `lbl_80178E03` | `skill_name_blue_medicine` | `card_tables.c` |
| `lbl_80178E11` | `skill_name_red_medicine` | `card_tables.c` |
| `lbl_80178E1E` | `skill_name_goblins_secret_remedy` | `card_tables.c` |
| `lbl_80178E35` | `skill_name_sparks` | `card_tables.c` |
| `lbl_80178E3C` | `skill_name_hinotama` | `card_tables.c` |
| `lbl_80178E45` | `skill_name_final_flame` | `card_tables.c` |
| `lbl_80178E51` | `skill_name_swords_of_revealing_light` | `card_tables.c` |
| `lbl_80178E6B` | `skill_name_spellbinding_circle` | `card_tables.c` |
| `lbl_80178E7F` | `skill_name_metalmorph` | `card_tables.c` |
| `lbl_80178E8A` | `skill_name_black_luster_ritual` | `card_tables.c` |
| `lbl_80178E9E` | `skill_name_monster_reborn` | `card_tables.c` |
| `lbl_80178EAD` | `skill_name_yami` | `card_tables.c` |
| `lbl_80178EB2` | `skill_name_magic_jammer` | `card_tables.c` |
| `lbl_80178EBF` | `skill_name_black_shield` | `card_tables.c` |
| `lbl_80178ECC` | `skill_name_call_of_the_grave` | `card_tables.c` |
| `lbl_80178EDE` | `skill_name_gift_of_the_mystical_elf` | `card_tables.c` |
| `lbl_80178EF7` | `skill_name_dian_keto_the_cure_master` | `card_tables.c` |
| `lbl_80178F11` | `skill_name_sword_of_dragons_soul` | `card_tables.c` |
| `lbl_80178F28` | `skill_name_enchanted_javelin` | `card_tables.c` |
| `lbl_80178F3A` | `skill_name_shadow_spell` | `card_tables.c` |
| `lbl_80178F47` | `skill_name_mesmeric_control` | `card_tables.c` |
| `lbl_80178F58` | `skill_name_gravity_bind` | `card_tables.c` |
| `lbl_80178F65` | `skill_name_mirror_force` | `card_tables.c` |
| `lbl_80178F72` | `skill_name_mirror_wall` | `card_tables.c` |
| `lbl_80178F7E` | `skill_name_quick_attack` | `card_tables.c` |
| `lbl_80178F8B` | `skill_name_polymerization` | `card_tables.c` |
| `lbl_80178F9A` | `skill_name_riryoku` | `card_tables.c` |
| `lbl_80178FA2` | `skill_name_dragonic_attack` | `card_tables.c` |
| `lbl_80178FB2` | `skill_name_super_rejuvenation` | `card_tables.c` |
| `lbl_80178FC5` | `skill_name_snake_fang` | `card_tables.c` |
| `lbl_80178FD0` | `skill_name_dragonic_fury` | `card_tables.c` |
| `lbl_80178FDE` | `skill_name_deal_of_phantom` | `card_tables.c` |
| `lbl_80178FEE` | `skill_name_destruction_punch` | `card_tables.c` |
| `lbl_80179000` | `skill_name_electro_whip` | `card_tables.c` |
| `lbl_8017900D` | `skill_name_mage_power` | `card_tables.c` |
| `lbl_80179018` | `skill_name_germ_infection` | `card_tables.c` |
| `lbl_80179027` | `skill_name_multiply` | `card_tables.c` |
| `lbl_80179030` | `skill_name_slifers_orb` | `card_tables.c` |
| `lbl_8017903D` | `skill_name_soul_of_obelisk` | `card_tables.c` |
| `lbl_8017904D` | `skill_name_eye_of_ra` | `card_tables.c` |
| `lbl_80179057` | `skill_name_shock_shell` | `card_tables.c` |
| `lbl_80179063` | `skill_name_wormhole` | `card_tables.c` |
| `lbl_80179070` | `skill_name_ancient_jar` | `card_tables.c` |
| `lbl_8017907D` | `skill_name_cocoon_of_evolution` | `card_tables.c` |
| `lbl_8018B00C` | `scene_offsets_battle00` | `model.c` |
| `lbl_8018B060` | `scene_offsets_battle01` | `model.c` |
| `lbl_8018B0B4` | `scene_offsets_battle02` | `model.c` |
| `lbl_8018B108` | `scene_offsets_battle03` | `model.c` |
| `lbl_8018B15C` | `scene_offsets_battle04` | `model.c` |
| `lbl_8018B1B0` | `scene_offsets_battle05` | `model.c` |
| `lbl_8018B204` | `scene_offsets_battle06` | `model.c` |
| `lbl_8018B258` | `scene_offsets_battle07` | `model.c` |
| `lbl_8018B2AC` | `scene_offsets_battle08` | `model.c` |
| `lbl_8018B300` | `scene_offsets_battle09` | `model.c` |
| `lbl_8018B354` | `scene_offsets_battle10` | `model.c` |
| `lbl_8018B3A8` | `scene_offsets_battle11` | `model.c` |
| `lbl_8018B3FC` | `scene_offsets_battle12` | `model.c` |
| `lbl_8018B450` | `scene_offsets_battle13` | `model.c` |
| `lbl_8018B4A4` | `scene_offsets_battle14` | `model.c` |
| `lbl_8018B4F8` | `scene_offsets_battle15` | `model.c` |
| `lbl_8018B54C` | `scene_offsets_battle16` | `model.c` |
| `lbl_8018B5A0` | `scene_offsets_battle17` | `model.c` |
| `lbl_8018B5F4` | `scene_offsets_battle18` | `model.c` |
| `lbl_8018B648` | `scene_offsets_battle19` | `model.c` |
| `lbl_8018B6EC` | `scene_offsets_local00` | `model.c` |
| `lbl_8018B740` | `scene_offsets_local01` | `model.c` |
| `lbl_8018B794` | `scene_offsets_local02` | `model.c` |
| `lbl_8018B7E8` | `scene_offsets_local03` | `model.c` |
| `lbl_8018B83C` | `scene_offsets_local04` | `model.c` |
| `lbl_8018B890` | `scene_offsets_local05` | `model.c` |
| `lbl_8018B8E4` | `scene_offsets_local06` | `model.c` |
| `lbl_8018B938` | `scene_offsets_local07` | `model.c` |
| `lbl_8018B98C` | `scene_offsets_local08` | `model.c` |
| `lbl_8018B9E0` | `scene_offsets_local09` | `model.c` |
| `lbl_8018BA34` | `scene_offsets_local10` | `model.c` |
| `lbl_8018BA88` | `scene_offsets_local11` | `model.c` |
| `lbl_8018BADC` | `scene_offsets_local12` | `model.c` |
| `lbl_8018BB30` | `scene_offsets_local13` | `model.c` |
| `lbl_8018BB84` | `scene_offsets_local14` | `model.c` |
| `lbl_8018BBD8` | `scene_offsets_local15` | `model.c` |
| `lbl_8018BC2C` | `scene_offsets_local16` | `model.c` |
| `lbl_8018BC80` | `scene_offsets_local17` | `model.c` |
| `lbl_8018BCD4` | `scene_offsets_local18` | `model.c` |
| `lbl_8018BD28` | `scene_offsets_local19` | `model.c` |
| `lbl_8018BD7C` | `scene_offsets_local20` | `model.c` |
| `lbl_8018BDD0` | `scene_offsets_local21` | `model.c` |
| `lbl_8018BE24` | `scene_offsets_local22` | `model.c` |
| `lbl_8018BE78` | `scene_offsets_local23` | `model.c` |
| `lbl_8018BECC` | `scene_offsets_local24` | `model.c` |
| `lbl_8018BF20` | `scene_offsets_local25` | `model.c` |
| `lbl_8018BF74` | `scene_offsets_local26` | `model.c` |
| `lbl_8018BFC8` | `scene_offsets_local27` | `model.c` |
| `lbl_8018C01C` | `scene_offsets_local28` | `model.c` |
| `lbl_8018C070` | `scene_offsets_local29` | `model.c` |
| `lbl_800EC9AC` | `s_gx_default_mat_color` | `gxstate.c` |
| `lbl_800EC9DC` | `s_gx_copy_clear_color` | `gxstate.c` |

## Struct fields of hud.h and battle headers (lane SL285, 2026-10-28)

| Struct | Offset | Old | New | Evidence (short) |
|---|---|---|---|---|
| `HudQuad4`, `HudQuad2`, `HudQuadC`, `HudLineQ`, `HudLineC`, `HudQuadCT` (`hud.h`) | 0x04 | `unk4` | `next` | always stored 0 when the prim is built; `GfxPrim.next` at the same offset (ordering-table link) |
| same six | 0x08 (console) | `unk8` | `vtx_prog_hi` | high word of `GfxPrim.vtx_prog` (0, or 9 for the 4-vertex textured quad's `0x9_D9D9D9DB`) |
| same six | 0x0C (console) | `unkC` | `vtx_prog_lo` | low word of `vtx_prog`: `0x99B`, `0x9B9B`, `0x9D9DB`, `0x9B9B9B9B`, `0xD9D9D9DB` stores |
| `BattleMenuEntry` (`battle.h`) | 0x00 | `unk0` | `button` | `battle_turn_step`: `pressed & e->button`, then `switch (e->button)`; table values are single pad bits |
| `BattleSide` | 0x0D5 | `unkD5` | `merged_mask` | `battle_fx_summon` stores the combiners' mask (0xFF for a god); `battle_exp_catch_up` walks it |
| `BattleSide` | 0x0D6 | `unkD6` | `merged_into` | summon stores `mon`; `battle_exp_catch_up` reads `monster[merged_into]` as the lead |
| `BattleSide` | 0x110 bit 2 | `unk_b2` | `fled` | set when `battle_flee_roll` succeeds (phase 0x74); `battle_result` treats it as giving up |
| `BattleState` | 0x3D8 | `unk3D8` | `targets` | target mask passed to `effect_start_simple` and every `battle_run_*`; set by the target filters |
| `BattleState` | 0x3DC | `unk3DC` | `menu_actor` | `battle_update` stores the player's acting mask; the HUD builds the command menu rows for it |
| `BattleState` | 0x3E0 | `unk3E0` | `banner_actor` | `battle_draw_command_banner` pops its monster from it |
| `BattleState` | 0x3E8 | `unk3E8` | `excluded` | `excluded & ~pick` stores; ORed with `acting_latch \| targets` for the camera |
| `BattleState` | 0x3EC | `unk3EC` | `roll_mask` | bits ORed in where `battle_target_dodges` / `battle_special_attack_lands` / `battle_special_lands` return true |
| `BattleState` | 0x409 | `unk409` | `hud_408_step` | +-0x10 set by the shoulder buttons, added to `hud_408` every frame |
| `BattleState` | 0x412 | `unk412` | `banner_fade` | 0..0x80 fade, passed as `battle_draw_command_banner`'s alpha |
| `BattleState` | 0x41B | `unk41B` | `dbg_overlay_saved` | `= dbg_overlay_get()` at init, `dbg_overlay_set(...)` later |

Left: `HudMsgRef.unk0/unk4` (never read), `BattleMonster.unk2D`, `BattleSide.unkD7/unk10C/unk111`, `BattleState.unk3B2/unk41D` (padding or only zeroed), `BattleState.unk404[3]` (an array with three jobs: next phase, return phase, a HUD delay timer), `unk3F4` (ruled unnamed). Skipped because `port/` uses them: `unk3F0` (`port/docs/audio.md:313`), `unk3F8` (`port/src/port_loop.c:255`, `port/src/port_mouse_ui.c:572`), `unk3FC`/`unk3FD` (`port/src/port_autoplay.c:448`, `port/src/port_mouse_ui.c:584`), `unk416` (`port/src/port_autoplay.c:450`).

## Struct fields of map_types.h (lane SL284, 2026-10-28)

| Struct | Offset | Old | New | Evidence (short) |
|---|---|---|---|---|
| `MapScene` | 0x004 | `unk4` | `draw_count` | `++` at the end of `map_draw`; every HUD blink tests `% 20`, `% 30`, `% 15` |
| `MapScene` | 0x044 | `unk44` | `konami_state` | `hud_konami_step(&g->unk44)`, reset to 0 |
| `MapScene` | 0x048 | `unk48[3]` | `battle_pos` | x, z of the engaged units/base (or their midpoint) on every engagement start; camera steps to it in `map_engage_step` |
| `MapScene` | 0x074 | `unk74` | `battle_terrain` | `map_terrain_at(battle_pos)` or node type / script byte; `dbg_var_set(3, ...)` before the battle scene push |
| `MapScene` | 0x078 | `unk78` | `battle_winner` | `= battle_get_winner()`, tested 0/1 |
| `MapScene` | 0x094 | `unk94` | `engage_wait` | 0x1E set in `map_cannon_update` state 1, counted down in state 2 |
| `MapScene` | 0x0AA | `unkAA` | `engage_event` | `facility[k] - 1`, then `evt_start(...)` in state 0 |
| `MapScene` | 0xC64 | `unkC64[3]` | `list_anim_ywh` | 16, 280, 448 = `list_y/w/h` (0x10, 0x118, 0x1C0) as floats, beside `list_anim` (= list_x) |
| `MapScene` | 0xC80 | `unkC80` | `win_xf` | -280 at init (`win_x` -0x118); `win_x = (s32) unkC80` |
| `MapScene` | 0xC84 | `unkC84` | `win_yf` | 88 at init (`win_y` 0x58) |
| `MapUnit` | 0x011 | `unk11` | `target_group` | `= tkind` (2 base, 0xFF none) with `target_x/z = t->x/z` |
| `MapUnit` | 0x012 | `unk12` | `target_index` | `= tidx` / `idx` beside it |
| `MapUnit` | 0x014 | `unk14` | `queued_group` | `= g->sel_side` in `map_send_queue` while garrisoned; passed to `map_unit_leave_base` as `tkind` |
| `MapUnit` | 0x015 | `unk15` | `queued_index` | `= g->sel_unit`; `tidx` |
| `MapUnit` | 0x020 | `unk20` | `y_offset` | `y += unk20` after every `map_terrain_at` |
| `MapUnit` | 0x028 | `unk28` | `target_radius` | base radius / 0 / 1.0; the arrival `vec_circles_touch` radius |
| `MapUnit` | 0x038 | `unk38` | `rot_x` | `model_set_rot(&unk38)`: Vec of +0x38, heading, +0x40 |
| `MapUnit` | 0x0BC | `unkBC` | `ring_flags` | `hud_draw_line_strip((HudLineStrip*) &unkBC)`; ring_color/ring at +0xC/+0x10 of it |
| `MapUnit` | 0x0C0 | `unkC0` | `ring_draw_count` | HudLineStrip +4 |
| `MapUnit` | 0x0C4 | `unkC4` | `ring_blend` | HudLineStrip +8 (0) |
| `MapUnit` | 0x0C5 | `unkC5` | `ring_width` | HudLineStrip +9 (0x24) |
| `MapNode` | 0x0C | `unkC` | `heading` | `MapStageNode.heading`; `MapUnit.heading = pi * unkC / 180` |
| `MapNode` | 0x11 | `unk11` | `attitude` | message `0x5B4 + unk11` (SUBJUGATED .. REBELLIOUS), 0..5, heal timing |
| `MapNode` | 0x24 | `unk24` | `reward_card` | `popup id`, `skill_card_add` below 0x3D when a base is first taken |
| `MapCursor` | 0x418 | `unk418` | `ring_flags` | `hud_draw_line_strip((u8*) q + 0x418)`; ring_color/ring at +0xC/+0x10 |
| `MapCursor` | 0x41C | `unk41C` | `ring_draw_count` | HudLineStrip +4 |
| `MapCursor` | 0x420 | `unk420` | `ring_blend` | HudLineStrip +8 (1) |
| `MapCursor` | 0x421 | `unk421` | `ring_width` | HudLineStrip +9 (0x18) |
| `MapCursor` | 0x5AC | `unk5AC` | `ring_pulse` | added to every ring point's ground height, after `ring_radius` as in `MapUnit` |
| `MapCamera` | 0x08 | `unk8[0x48]` | `xform` | `hud_xform_reset/hud_xform_build((HudXform*) unk8)` |
| `ScriptNode` | 0x01 | `unk1` | `attitude` | copied to `MapNode.attitude` |
| `ScriptNode` | 0x06 | `unk6` | `reward_card` | copied to `MapNode.reward_card` |

Not renamed because port/ uses them (same struct): `MapScene.unk8` (input guard, port_mouse_ui.c, port_autoplay.c:305, port_selftest_mouse.c), `MapScene.unk30`/`unk31` (port_loop.c:201-202), `MapScene.unk90` (port_cheats_world.c:667, port_autoplay.c:298), `MapScene.unkC47` (port_mouse_ui.c:933-954, port_autoplay.c:305/352).

## Struct fields of gxstate.h, hub.h, title.h, text.h (lane SL287, 2026-10-28)

| Struct | Offset | Old | New | Evidence (short) |
|---|---|---|---|---|
| `GameTexImage` (`gxstate.h`) | 0x0C | `unkC` | `wrap_s` | `TplImage` layout: the textured-prim draw in `gxstate.c` passes the `GameTexBuf` to `asset_bind_texture` (a `TplDescriptor`), which reads `wrap_s` here; `tex_buf_alloc` stores its argument `a` |
| `GameTexImage` | 0x10 | `unk10` | `wrap_t` | same; argument `b` |
| `GameTexImage` | 0x14 | `unk14` | `min_filter` | same; argument `c` |
| `GameTexImage` | 0x18 | `unk18` | `mag_filter` | same; argument `d` |
| `GameTexImage` | 0x1C | `unk1C` | `lod_bias` | same; `0.0f` |
| `GameTexImage` | 0x20 | `unk20` | `edge_lod` | same; 0 |
| `GameTexBuf` | 0x04 | `unk4` | `clut` | `TplDescriptor.clut` (tested `!= NULL` by `asset_bind_texture`); 0 for EFB copies. Type kept `u32` |
| `DrawRect` (`text.h`) | 0x04 | `unk4` | `next` | always stored 0 when built; `GfxPrim.next` (as SL285's `HudQuad*` prims) |
| `DrawQuadLayered` (`title.h`) | 0x04 | `unk4` | `next` | same |

Left: `GfxOT.unk8` (never used), `DrawQuad.unk3C[3]`, `DrawQuadLayered.unk3C`/`unk40` (never touched), `HubFade.unk4`,
`HubSprite.unkC`/`unk30`, `HudPanel.unk4`/`unk10`/`unk14`, `HubScene.unk4`/`unkC`/`unk14`/`unk74`/`unk78`/`unkC8`/`unkE4`
(never used or only zeroed at init).

Not renamed because port/ names them: `DrawQuad.unk4` (`next`; port/src/port_loop.c:365), `DrawQuad.unk8`/`unkC`
(`vtx_prog_hi`/`vtx_prog_lo`; port/src/port_loop.c:363-364), `DrawRect.unk8`/`unkC` and `DrawQuadLayered.unk8`/`unkC`
(`vtx_prog_hi`/`vtx_prog_lo`; named in port/docs/prim-handles.md:106 together with DrawQuad's).

## Struct fields of the card, save, scene, model headers and unit-local structs (lane SL289, 2026-10-28)

| Struct | Offset | Old | New | Evidence (short) |
|---|---|---|---|---|
| `ModelAnim` (model.h) | 0x1E | `unk1E` | `hold_frames` | `model_tick_anim`: set 7 at frame >= 10 holds (step 0) while `< 15` and counts up; cleared whenever a set starts |
| `Draw2DTex` (light.c) | 0x0C | `unkC` | `wrap_s` | same 0x24-byte layout as `TplImage` and `GameTexImage` (min/max LOD at 0x21/0x22 = `mip_lo`/`mip_hi`, mipmapped when they differ); stored 0 = `GX_CLAMP` |
| `Draw2DTex` (light.c) | 0x10 | `unk10` | `wrap_t` | as above, 0 |
| `Draw2DTex` (light.c) | 0x14 | `unk14` | `min_filter` | as above, 1 = `GX_LINEAR` |
| `Draw2DTex` (light.c) | 0x18 | `unk18` | `mag_filter` | as above, 1 |
| `Draw2DTex` (light.c) | 0x1C | `unk1C` | `lod_bias` | as above, 0.0f |
| `Draw2DTex` (light.c) | 0x20 | `unk20` | `edge_lod` | as above |
| `Draw2DTex` (light.c) | 0x21 | `unk21` | `min_lod` | as above |
| `Draw2DTex` (light.c) | 0x22 | `unk22` | `max_lod` | as above |
| `stats_compute` locals (card_data.c) | - | `unk4` / `unk2` | `luck` / `initiative` | seeded from `def->luck` / `roster->initiative`, clamped into `out->luck` / `out->initiative` |

Skipped because port/ uses the same struct's field (proposed name in brackets): `SkillDef.unk0` [`req_level`: card_menu.c shows the card only when it is nonzero and at most the monster's level; port_dol_data.c:329, port_selftest_moddata.c:513], `MonsterDef.unk9` (port_dol_data.c:219), `MarshalDef.unk5`/`unk8[2]` (port_dol_data.c:302-306), `CardMenu.unk1459_b6` [`rank_mode`, stored from the ranking argument; port_autoplay.c:274, port_mouse_ui.c:322], `CardMenu.unk1459_b5` [`no_setup`; port_mouse_ui.c:322], `CardMenu.unk1438`/`unk143C` (brief), `Draw2DQuad.unk4`/`unk8`/`unkC` in light.c (the split vertex program named in port/docs/model-archives.md:177; `unk4` mirrors `GfxPrim`, lane SL287's header).

Left (never read, init-only or padding): `CardMenu.unkA`, `unk1431`, `unk1455` (init 0), `unk1459_lo`, `unk145A`; the `fxm` views' `unkC_lo`/`unkD_hi`; `GrowthRec.unk3`; `MonsterRoster.unk1_hi`; `RankEntry.unkC` (stored 0); `GameData.unk258`, `unk25B` (ruled), `unk25F`, `unk279A`; `BlankPlacement.unk2`/`unk10`/`unk14` (data only); `ModelXform.unkC0` (set by `model_set_unk_c0`, never read); `ModelAux.unk8C_07`; marshal.h `unk1_hi` (x2), `unkE`, `unk7D`; `Sprite2D.unkC`, `unk30`; `HudBillboards.unk10`/`unk14` (stored 3.0/20.0, never read); `Draw2DQuad.unk40`. The `src/game/*.c` files define no other structs with placeholder fields (the other `unk*` uses in src/game belong to the map, battle, hud, gxstate, hub, title and text headers).

## Struct fields of MapUnit (lane SL296, 2026-10-28)

The region +0x68..+0x30F was reshaped to its true layout (three `HudXform` records; `HudXform` moved from hud.h to hud_fx.h
so map_types.h can embed it). The build stayed byte-identical (main.dol OK, 233 files OK, fuzzy rose 0 / dropped 0).
The `UNIT_XF` / `UNIT_SPARK_XF` macros of map.c are gone (the fields are reached directly).

| Struct | Offset | Old | New | Evidence (short) |
|---|---|---|---|---|
| `MapUnit` | 0x068 | `unk68[0x54]` | `ring_xf` (`HudXform`) | `hud_xform_reset`/`_build` in `map_draw_3d`; pos = unit pos with y 0; matrix is the view of the ring's `hud_draw_line_strip` |
| `MapUnit` | 0x0C6 | `unkC6[2]` | `ring_pad[2]` | the ring strip's `HudLineStrip.padA`, never accessed |
| `MapUnit` | 0x254 | `spark_view` + `unk284[4]`, `unk288`, `unk28C[0x1F]` (to 0x2AA) | `spark_xf` (`HudXform`, `.m` is the old `spark_view`) + `pad2A8[3]` | reset/built with the unit pos in `map_draw_3d`; matrix passed to `hud_draw_sparks`; the 3 bytes before `spark_alpha` are never accessed |
| `MapUnit` | 0x2AC | `dust_view`, `dust_scale[3]`, `unk2E8[0xC]`, `head` | `dust_xf` (`HudXform`: `.m`, `.scale`, `.rot`, `.pos`) | reset/built in `map_draw_3d`; `model_get_center` writes pos; `map_fx_update` steps the scale |
| `MapUnit` | 0x300 | `unk300[3]` | `pad300[3]` | never accessed |
| `MapUnit` | 0x304 | `unk304[0xC]` | `screen` (`Vec`) | `map_world_to_screen(&dust_xf.pos, &screen)` every frame; never read |
| `MapUnit` | 0x314 | `unk314` | `push_y` | ground height written by `map_terrain_at(&push_x)` |
| `MapScene` | 0x074 | `battle_terrain` | `battle_arena` | holds an arena number (SL292, handbook 4.6): grid id, base type mapping or script byte; `dbg_var_set(3, ...)` |

Function: `map_terrain_spark_kind` (`fn_8001B8FC`, `map.c`) -> `map_base_arena`: its only caller (`map_script_step` opcode 34)
turns a base node type into the battle's arena (0 -> 13, ..., else 14); it has nothing to do with sparks.

Renamed by the orchestrator at the merge (map.h): `MAPUNIT_ENEMY` -> `MAPUNIT_TARGET` (bit 1 of `MapUnit.flags`) is really "has a target": it is set and
cleared for player units too (hover, selection, `map_script_step`), and `map_fx_update` draws the dust puff only while it is clear.
No port/ file uses any field of the region.

## Port-referenced names (SL288, 2026-10-28)

The names the naming lanes SL280, SL283-SL287 and SL289 skipped because `port/` used the old ones, renamed on both
sides in one branch (the port side reviewed by the user). Field renames change only names, never types or layout.
Refined from the proposals: `lbl_801D1078` is the player's "up" flag, not the `MOVIE()` block (`movie_active`, not
`movie_player`); `fn_800C4250` draws the skill-slot cursor boxes (`cmenu_draw_skill_cursor`); `lbl_801BF6F0` holds
the skill rows' glyph codes (`battle_menu_skill_codes`); `MapScene.unk8` is the port docs' "input guard"
(`input_guard`); `CardMenu.unk1459_b5` is cleared once the deferred setup has run (`setup_pending`). The skill table's
mod-data key stays `"unk0"` (`port/src/port_data_tables.c`; mod files and the toolkit's `fkd_tables.c` use it), only
the member it points at is renamed.

| Old | New | Unit / struct | Evidence (short) |
|---|---|---|---|
| `fn_800A6D2C` | `game_set_unk25B` | `card_data.c` | stores its argument in `GameData.unk25B` (the field's meaning is still open) |
| `lbl_801D1078` | `movie_active` | `thp.c` (`s32[2]`, `[0]` used) | `movie_init` sets `[0] = 1`, `movie_shutdown` clears it; every `movie_*` entry returns early while it is 0 |
| `lbl_8018CDF8` | `evt_texture_mrg_offsets` | `event.c` | member offsets of `Texture/EVENT.MRG` read by the load command (`start = t[n]`, `size = t[n + 1] - start`); sibling of `evt_scene_mrg_offsets` |
| `fn_800C21E0` | `cmenu_monster_msgs` | `card_menu.c` | returns the name and description message ids of a monster's trait / ability / skill `idx` for `kind` 0..2, -1 = none |
| `fn_800C243C` | `cmenu_build_text_page` | `card_menu.c` | sets each `cmenu_rows[mode]` row's `enabled` by its condition code and fills the page of the `TextBlock` (`ui_text_block_set_msg`) |
| `fn_800C3DE4` | `cmenu_draw_unit_view` | `card_menu.c` | draws the formation's army slot (`hud_draw_unit_panel`, the tile cursor) and moves cursor box 0 to the selected monster |
| `fn_800C4250` | `cmenu_draw_skill_cursor` | `card_menu.c` | the dashed box at `skill_slot * 0x1B + 0x8D` and the cursor box moved to the skill slot or list row |
| `fn_800B5EF8` | `battle_fx_special_attack` | `battle.c` | called once per target by `battle_run_special_attack` |
| `fn_800B6414` | `battle_fx_special_attack_weaken` | `battle.c` | called once per target by `battle_run_special_attack_weaken`; `eff_up == 1` lowers the target's attack by `eff_val2` |
| `lbl_801BF6F0` | `battle_menu_skill_codes` | `battle.c` (`u16[3][0x28]`) | glyph-code buffers of the command menu's three skill rows, filled by `battle_menu_row_build` |
| `lbl_80159118` | `mission_defs_yugi` | `card_data_missions.inc` | `mission_defs[0]`, 22 missions (story 0 Yugi) |
| `lbl_80159D4C` | `mission_defs_kaiba` | `card_data_missions.inc` | `mission_defs[1]`, 21 missions |
| `lbl_8015A8F4` | `mission_defs_joey` | `card_data_missions.inc` | `mission_defs[2]`, 10 missions |
| `lbl_8017AA38` | `cmenu_slot_order` | `card_menu.c` | `{ 1, 0, 2, 0 }`: the formation's monster slot of each listed position (`[m->sel]`) |
| b020 `fn_70_B94` | `fx_trail_init_b020` | `effect/b020.c` | the trail start (`fx_trail_init.inc` with b020's constants), as its eight siblings |
| `MapScene.unk8` | `input_guard` | `map_types.h` | `++` on every menu step that starts a HUD animation, `--` when it ends; `map_input` does nothing while it is not 0 |
| `MapScene.unk30` | `pick_side` | `map_types.h` | `= hover_side` when the hovered unit or base is picked; selects the group of the info window, orders and items |
| `MapScene.unk31` | `pick_unit` | `map_types.h` | `= hover_unit` beside it; `g_map_units[pick_side][pick_unit]` |
| `MapScene.unk90` | `cannon_flags` | `map_types.h` | bit 11 set when an enemy facility fires at a player unit (`map_cannon_update`'s trigger); script condition 62 tests and clears it |
| `MapScene.unkC47` | `menu_item` | `map_types.h` | cursor row 0..2 of the base menu: wraps at 2 (or 1), indexes `menu_flags`, `facility[]`, `shop[]`, `refill_cost` |
| `BattleState.unk3F0` | `fx_slot` | `battle_types.h` | `= effect_start_simple(...)` for every action effect; `effect_slot_status` / `_result` poll it; -1 at init |
| `BattleState.unk3FD` | `info_row` | `battle_types.h` | the info window's row 0..2 (up and down in phase 0x7E; `cmenu_monster_msgs` idx; `y = row * 0x1C + 0xFE`) |
| `BattleState.unk416[4]` | `cam_pos_idx[4]` | `battle_types.h` | indices into the arena's `cam_pos_a[col][row]` ([0] 0..9, [1] 0..2), `cam_pos_b[]` ([2]) and `cam_pos_c[]` ([3]) |
| `CardMenu.unk1438` | `cam_pitch` | `card_menu.h` | `rot.x = -(pi * v / 0x8000)`, clamped to 0..0x3900 (`cmenu_update_camera` / the preview draw) |
| `CardMenu.unk143C` | `cam_yaw` | `card_menu.h` | `rot.y = pi * v / 0x8000`, wraps at 0x10000 |
| `CardMenu.unk1459_b6` | `rank_mode` | `card_menu.h` | `= rank_mode` (the init argument): the ranking (challenge) menu |
| `CardMenu.unk1459_b5` | `setup_pending` | `card_menu.h` | 1 when entered with a negative argument (no setup), 0 once the units are preselected and the assets loaded |
| `SkillDef.unk0` | `req_level` | `card.h` | `cmenu_list_usable_skills` lists a card only when `req_level != 0 && req_level <= mon->stats.level` |
| `DrawQuad.unk4`, `DrawRect`/`DrawQuadLayered` (`next` since SL287), light.c `Draw2DQuad.unk4` | `next` | `gxstate.h`, `light.c` | stored 0 when built; `GfxPrim.next` (as SL285's `HudQuad*` prims) |
| `unk8` of `DrawQuad`, `DrawRect`, `DrawQuadLayered`, `Draw2DQuad` | `vtx_prog_hi` | `gxstate.h`, `text.h`, `title.h`, `light.c` | high word of `GfxPrim.vtx_prog` (stored 0); the `TARGET_PC` order swap kept |
| `unkC` of the same four | `vtx_prog_lo` | same | low word of `vtx_prog` (`0x9D9DB`, `0x99B`) |

Left: `BattleState.unk3F8` and `unk3FC` (several jobs each: a combo id, an arena index and the info window's monster;
a target-filter mode, a monster and the info page), beside the ruled-unnamed `unk3F4`; `MonsterDef.unk9`,
`MarshalDef.unk5`/`unk8[2]` (no game evidence).

## Last names with evidence (lane SL306, 2026-10-29)

| Struct/unit | Old | New | Evidence |
|---|---|---|---|
| `gxstate.c` | `lbl_800EC9B0` | `s_backdrop_color` | `gfx_fill_backdrop`: `q.color = ...` (the backdrop rect's colour, 0 0 0 0) |
| `gxstate.c` | `lbl_800EC9B4` | `s_fullscreen_tex_color` | `gfx_draw_main_tex_fullscreen`: the colour when the argument is NULL (80 80 80 40) |
| `gxstate.c` | `lbl_800EC9B8`, `lbl_800EC9C0` | `s_fullscreen_tex_uv0`, `s_fullscreen_tex_uv1` | the same quad's `uv0` (0,0) and `uv1` (1,1) |
| `gxstate.c` | `lbl_800EC9C8` | `s_screen_copy_color` | `gfx_draw_screen_copy`: the colour when the argument is NULL |
| `gxstate.c` | `lbl_800EC9CC`, `lbl_800EC9D4` | `s_screen_copy_uv0`, `s_screen_copy_uv1` | that quad's `uv0` / `uv1` |
| `SndStreamReq` (`driver_state.h`) | `arg14` | `stop_delay` | `= delay`; copied to `SndStream.timer`, which `snd_stream_timers` counts down by 5 and then stops the group |
| `SndStreamReq` | `arg18`, `arg1C` | `fade_in_time`, `fade_in_volume` | `sd_streams_fade(m, 0, time, volume, 0x1000, 1)` after `fade[0].cur = 0` (handbook command 2: `in_time`, `in_vol`); `sd_stream_request`'s parameters `a18`/`a1C` and the script locals renamed alike |
| `SndStreamReq` | `arg20`, `arg24` | `volume1`, `volume2` | `sd_streams_set_volume(m, 1 / 2, ...)`, from `vol1`/`vol2` |

The seven gxstate templates are C objects of their own in our source (dtk keeps one 0x30-byte `s_gx_default_mat_color`
over 0x800EC9AC..0x800EC9DB, no symbols.txt change); the DOL and every gate are unchanged.

Left unnamed (evidence missing): `MapScene.unk1244[4]` (set 60 40 40 60 at map start, `[3]` stepped 0..0xFF by the stick
in a debug start; nothing reads it, so what it drives is unknown; comment added); `MapPointer.unk344`, `MapScene.unkC38`,
`HudBillboards.unk14` (and `unk10`), `HubScene.unk14`, `HudPanel.unk14`, `RankEntry.unkC`: each only stored (zero or a
constant), never read through the field in our C (whole-struct copies such as `rank_insert` aside); `ModelXform.unkC0` (set by `model_set_unk_c0`, called only with NULL,
never read apart from the whole-block `model_get_xform` copy). Port-referenced, skipped: `lbl_800EC948` (vertex strides
8..0x28 by texture count; `port/src/gxstate_host.c:302`; proposed `s_tex_layer_strides`), `ScriptNode.unkB[5]`
(`port/src/port_mission_select.c:762`; proposed split `u8 unkB[5]; u8 reward_gold;`, the gold reward / 10 of node 7).

At the merge (orchestrator, 2026-10-29): `BattleState.unk404[3]` -> `next_phase` (0x404), `after_phase` (0x405), `hud_hold` (0x406), one job per byte, every use constant-indexed (34 uses in battle.c); byte-identical.

## Port-referenced names, second pass (lane PORTNAMES, 2026-11-16)

Names kept as placeholders because the PC port used them, renamed on both sides (the port side reviewed by the owner).
Names only, no type or layout change; every object byte-identical except `gxstate.o`, whose symbol table carries the
new data name (sections and symbol values unchanged).

| Old | New | Struct / unit | Evidence (short) |
|---|---|---|---|
| `SndSlot08` | `SndSeqSlot` | `driver_state.h` | one running timed sequence: id and key (`sd_seq_start`, `sd_seq_step`) |
| `SndState.f32A08[4]` | `seq_slot[4]` | `driver_state.h` | the four running sequences |
| `SndState.f32440` / `f32444` | `greq_head` / `greq_tail` | `driver_state.h` | head and tail of the bank load queue `greq[16]` (`& 0xF` wrap) |
| `SndState.f32448` | `bank_load_step` | `driver_state.h` | the step of `sd_bank_loader_step`, 0 idle; the callbacks advance it |
| `SndState.f325AC` | `unused_limit` | `driver_state.h` | first value of `sd_set_voice_limits` (its parameter's name); never read |
| `SndState.f325B0` | `one_shot_max` | `driver_state.h` | most one-shot voices at once; `sd_make_room` frees one above it |
| `SndStream.f10` | `load_step` | `driver_state.h` | the step of `sd_stream_loader_step` (`SND_LOAD_*` and inner steps) |
| `SndStream.f30` | `chunk_count` | `driver_state.h` | `aram_size / 0x40000`, the pieces of the ARAM ring |
| `SndStream.f3C` | `fill_chunk` | `driver_state.h` | the piece filled next, also the next event's serial |
| `SndStream.fB4` | `read_offset` | `driver_state.h` | bytes of sample data read so far |
| `SndStream.fCC` | `end_addr` | `driver_state.h` | end address of the sample data (from the sound's `end_addr`) |
| `SndVoice.f18`, `SndSound.f4A` | `excl_class` | `driver_state.h` | a sound of the same class still playing in the group is stopped first |
| `SndGroupBank.f00` | `sample_size` | `driver_state.h` | bytes of sample data behind the bank header (`sd_bank_loader_step` reads it as the load size) |
| `SndVoiceRow`, `SndStreamRow`, `SndReqRow`, `SndEventRow`, `SndBankRow`, `SndSlotRow` | `SndVoiceView`, `SndStreamView`, `SndReqView`, `SndEventView`, `SndBankView`, `SndSeqView` | `driver_state.h` | stride views from `g_sd`; members `v s r e b s` -> `voice stream req event bank seq` |
| `SndVoiceTail`, `SndSlotTail`, `SndStreamTail`, `SndGroupTail`, `SndGreqTail` | `SndVoiceHiView`, `SndSeqHiView`, `SndStreamHiView`, `SndGroupHiView`, `SndGreqHiView` | `driver_state.h` | the same views from `g_sd + 0x30000`; members `v s s g r` -> `voice seq stream group greq` |
| `SND_ROW` / `SND_TAIL` | `SND_VIEW` / `SND_HI_VIEW` | `driver_state.h` | the macros that form those addresses |
| `MissionScript.pad128[2]` | `u16 resume_cmd` | `map_types.h` | the hub's resume entry (`HubScript.entry_a`); the hub read it and `start_cmd` through `*(u16*)&pad128[0]` / `[2]` |
| `ScriptNode.unkB[6]` | `unused[5]`, `clear_gold10` | `map_types.h` | +0xB..+0xF read by nothing, zero on the disc; +0x10 of node 7 is the mission's clear gold / 10 (opcode 39) |
| `lbl_800EC948` | `s_tex_layer_strides` | `gxstate.c` | bytes of one extra texture layer by vertex count (8..0x28); a C object inside dtk's `s_tev_stage_inputs` range, so no `symbols.txt` entry |
| `BattleMonster.flags29` / view `f29` | `stance` / `stance_bits` | `battle_types.h` | `link_a`, `link_b`, `guard` |
| `BattleMonster.flags2C` / view `f2C` | `protect` / `protect_bits` | `battle_types.h` | `immune` (statuses 4..7 blocked), `reduced` (damage at 80%) |

Left, with the reason: `MonsterDef.unk9`, `MarshalDef.unk5` / `unk8[2]`, `GrowthRec.unk3` (table bytes no game code
reads; the port's mod files keep these keys); `BattleMonster.unk2D[3]`, `BattleSide.unkD7` / `unk111[3]`,
`BattleState.unk3B2[2]` (padding, never touched); `BattleSide.unk10C` (only stored 0); `RankEntry.unkC` (only stored
0); `GameData.unk258` / `unk25F` (never read); `SndStream.fB0` (never read); `ArenaDef.pad98A` and the environment
records' `pad5` (padding).

## Names and enums, round 3 (lane RD36, 2026-11-18)

Names only, no type or layout change; every object's sections identical (the renamed functions change only symbol
names in `card_data.o`, `hub.o` and `map.o`).

| Old | New | Struct / unit | Evidence (short) |
|---|---|---|---|
| `fn_800A6D40` / `game_set_unk25B` | `game_get_swap_off` / `game_set_swap_off` | `card_data.c` | getter and setter of the byte below |
| `GameData.unk25B` | `swap_off` | `save.h` | the options window's SWAP MODE (text 0xB4; 0 ON, 1 OFF): `map_engage_step` pushes the units apart when 0, else they back off |
| `HubScene.opt_sub` / `saved_sub` | `opt_swap_off` / `saved_swap_off` | `hub.h` | row 3 of the options window, SWAP MODE |
| `BattleState.hud_407` | `plate_fade` | `battle_types.h` | alpha of the six HP plates (`battle_draw_status_plate`) |
| `BattleState.hud_408` / `hud_408_step` | `top_plate_slide` / `top_plate_slide_step` | `battle_types.h` | the C-stick slides the top row of plates off the screen and back |
| `BattleState.hud_40A` | `result_fade` | `battle_types.h` | the result window's panels |
| `BattleState.hud_40B` | `summary_fade` | `battle_types.h` | `battle_draw_summary` while START is held |
| `BattleState.hud_40C` | `command_fade` | `battle_types.h` | command menu row 0, faded in during the turn phases |
| `BattleState.hud_40D` | `card_list_fade` | `battle_types.h` | menu row 1 in `BATTLE_PHASE_ITEM_LIST` (the equipped card list) |
| `BattleState.hud_40E` | `info_fade` | `battle_types.h` | the information window, `BATTLE_PHASE_INFO` |
| `BattleState.hud_40F` | `info_detail_fade` | `battle_types.h` | its detail page, `BATTLE_PHASE_INFO_DETAIL` |
| `BattleState.fl.hud4` | `fl.show_plates` | `battle_types.h` | `plate_fade` steps up while set, down while clear |
| `BattleState.fl.hud6` | `fl.step_saved` | `battle_types.h` | `sys_step_get()` at init, given back to `sys_step_set` at exit |
| `MapCursor.unk344` | `arrow_rot` | `map_types.h` | the rot of the arrow's HudXform at MapScene 0x308 (its pos is `pos`, 0x350) |
| `MapCursor.unk304` / `unk3C1` | `arrow_xf_head` / `ring_xf_head` | `map_types.h` | bytes holding the arrow's and the ring's HudXform heads (`map_draw_3d` builds them through `&...[4]` / `[3]`) |
| `MapScene.unkE0` | `range_scale_rot` | `map_types.h` | scale and rot of the range ring's HudXform at 0xB0 (matrix `range_view`, pos `range_center`) |
| `HubFade.unk4`, `HudPanel.unk4`, `HubScene.unkC8` / `unkE4`, `MapScene.unk780` / `unkA5C` / `unkC38` / `unk2A0` | `draw_count`, `draw_count`, `info_draw_count` / `opt_draw_count`, `stat_draw_count` / `sel_draw_count` / `menu_draw_count` / `fade_draw_count` | `hub.h`, `map_types.h` | the counter word after the flags word of every HUD record (as `HubBar.draw_count`), cleared with the flags; nothing counts these up |
| `BattleMonster.unk2D`, `BattleSide.unkD7` / `unk111`, `BattleState.unk3B2` / `unk41D`, `CardMenu.unk1431`, `MapNode.unk32`, `MapUnit.unk1E`, `MapCamera.unk81`, `MapPadSnap.unkE`, `MapCursor.unk422`, `MapScene.unk35` / `unk45` / `unk7B` / `unk8F` / `unkAD` / `unk98B` / `unkA6E` / `unkC4F` / `unkFAD`, `ArmySlot.unkE` / `unk7D`, `ModelAnim.unk1F` | `pad<offset>` | several | alignment or tail padding, never accessed |
