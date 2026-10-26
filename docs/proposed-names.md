# Proposed symbol names

Names that workers proposed for matched units, not yet applied to `config/GYFEA4/symbols.txt`. Renaming a symbol means changing `symbols.txt` and every use in `src/`, `include/`, the PC port, the toolkit and the living docs in one commit. Do it in a batch at a quiet point (few workers in flight), because an in-flight worker that still uses the old `fn_`/`lbl_` name would see relocation-name mismatches in objdiff.

Names are proposals inferred from the code; they can be refined later. Use `snake_case` with a subsystem prefix (`cam_`, `model_`, `gfx_`, `snd_`, `scene_`, ...).

**The entries applied by the batch rename of 2026-10-18 moved to `docs/renamed-symbols.md`** (old name, new name, unit; it also says where a proposal was changed). What is left (2026-10-18: the unit renames and the prototype notes):

## Unit renames

- `unit_80094AD8.c` (screen fade): proposed unit name `game/fade.c` (its own module: own state, own init as the last function, separate from `cam_init` in `game_init`). Renaming the unit means changing `splits.txt`, `configure.py` and the source/header file names together.
- `unit_800A2BA8.c` is the particle-system init (`particle_init`); the evidence favours keeping it as its own unit.
- `unit_8002D674.c` (mission hub scene): proposed unit name `game/hub.c`.

## Prototype notes

- `fn_800ACB0C(style, x, y, w, h, alpha)` and `fn_800ABB84(id, x, y, sx, sy, alpha)` take alpha last (`save.c` declares alpha second; same code only because it passes a constant: unify). `fn_8002CC58`/`fn_8002CBC8` are `(u8* p, u8 limit, u8 step)`.
- `fog_init`, `dvd_loader_init`, `fade_start`, `fade_set_paused` and `fade_set_auto_idle` return `int`; check the local declarations in `sys_init.c` against them.

## Proposals of lane N1 (2026-10-26)

Names for what was still unnamed after the 2026-10-18 rename, by scope. Every row has the evidence it rests on; `?` in the confidence column marks a name whose meaning is likely but not proven from the code (check before applying, or apply and refine later). Names follow `docs/renamed-symbols.md` ("How the proposals were turned into names"): `snake_case`, a subsystem prefix, short verb-object forms. They were checked to be unique against `symbols.txt`, the words used in `src/`/`include/`, and each other.

| Scope | Proposed | Sure | `?` | Left |
|---|---|---|---|---|
| 1. game and sound-driver functions `fn_800XXXXX` (757 in `symbols.txt`) | 503 | 465 | 38 | 254 |
| 2. placeholder struct fields | 0 | 0 | 0 | see section |
| 3. data labels `lbl_8XXXXXXX` | 19 | 16 | 3 | see section |
| 4. effect-module-local functions | 0 | 0 | 0 | see section |

## 1. Functions

### `card_data.c` (game data, tables, roster)

Object prefixes follow the table or record each function reads (`rank_`, `monster_`, `marshal_`, `skill_`, `roster_`, `army_`, `formation_`, `mission_`); getters and setters of single `GameData` fields are `game_get_*`/`game_set_*` (like `game_memset`). Older CamelCase proposals in `docs/game-structs.md` (`Roster_Get`, `ArmySlot_Build`, ...) are folded in.

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800A4F74` | `rank_get` | sure | returns `&GameData.ranking[rank]`, range-checked |
| `fn_800A4FA0` | `rank_insert` | sure | finds the first lower score, shifts the table down, stores the entry; game-structs `Rank_Insert` |
| `fn_800A517C` | `rank_clear` | sure | sets every ranking entry's marshal and monster ids to 0xFF |
| `fn_800A51DC` | `game_get_backup_block` | ? | returns `GameData.skill_cards` and the 32-rounded size up to `player.slot`; the title copies this block out and back around the attract demo |
| `fn_800A520C` | `game_get_save_payload` | sure | returns `GameData` and the 0x1160-byte payload size written to the card (handbook 3.10) |
| `fn_800A523C` | `mission_get_stage` | sure | `MissionDef[story][mission].stage` |
| `fn_800A52C0` | `mission_get_deploy_max` | sure | `MissionDef.unk1`, how many units may go (handbook 4.5 `deploy_max`) |
| `fn_800A5348` | `mission_get_required_mask` | sure | `MissionDef.unk4`, the units that always go (handbook 4.5 `required`) |
| `fn_800A53D0` | `mission_get_allowed_mask` | sure | `MissionDef.unk2`, the units that may be picked (handbook 4.5 `allowed`) |
| `fn_800A5460` | `level_to_exp` | sure | threshold of a level in the 100-entry table `0x801781D8`; inverse of `fn_800A54A8` |
| `fn_800A54A8` | `exp_to_level` | sure | highest level whose threshold is reached; game-structs `Exp_ToLevel` |
| `fn_800A5580` | `monster_card_number` | sure | `lbl_80179092[id]`, the card number (9999 none) |
| `fn_800A55C0` | `monster_from_card_number` | sure | first table index with that card number (handbook 4.2) |
| `fn_800A5660` | `skill_def_get` | sure | `&SkillDef[id]`; game-structs `SkillDef_Get` |
| `fn_800A568C` | `marshal_def_get` | sure | `&MarshalDef[id]` |
| `fn_800A56B8` | `monster_slot_mask_bit` | sure | tests bit `bit` (0..2) of `MonsterDef.slot_mask` |
| `fn_800A571C` | `monster_get_radius` | sure | half of the largest model extent from `fn_800A5828`, at least 1.0 |
| `fn_800A5828` | `monster_get_size` | sure | `MonsterDef.size_x/y/z / 10` |
| `fn_800A58D4` | `monster_def_get` | sure | `&MonsterDef[id]` (handbook 4.2 getter) |
| `fn_800A5900` | `stage_def_get` | sure | `&StageTable[id]`, ids 0..29 |
| `fn_800A592C` | `arena_def_get` | sure | `&ArenaDef[id]` |
| `fn_800A5958` | `marshal_stats_build` | sure | fills `MarshalStats` (level from exp, affinities) from `MarshalDef` and `MarshalRec` |
| `fn_800A5A08` | `marshal_grow` | sure | applies the marshal growth periods (`0x80178750`) up to an exp value |
| `fn_800A5B7C` | `marshal_init_level_keep` | ? | like `fn_800A5C28` (level -> exp -> growth) but used only by the challenge roster (`fn_800A7F74`); difference not read |
| `fn_800A5C28` | `marshal_init_level` | sure | sets a marshal record to a level: `level_to_exp` then `marshal_grow` (handbook 4.5) |
| `fn_800A5CFC` | `stats_compute` | sure | computed monster stats into `ArmySlotMonster.stats` (handbook 4.2); game-structs `Stats_Compute` |
| `fn_800A63AC` | `roster_grow` | sure | replays monster level-ups from the growth table (handbook 4.2); game-structs `Roster_LevelUp` |
| `fn_800A6648` | `roster_set_level` | ? | level -> exp then `roster_grow` without the base-stat copy of `fn_800A66F4` (used by the challenge and further-hero set-ups) |
| `fn_800A66F4` | `roster_init_from_def` | sure | copies base HP/ATK/DEF, energy, affinities, then replays level-ups (handbook 4.2) |
| `fn_800A67E8` | `army_slot_get` | sure | `&ArmySlot[side][slot]` |
| `fn_800A6848` | `army_slot_build` | sure | builds an `ArmySlot` from formation, marshal and roster (game-structs `ArmySlot_Build`) |
| `fn_800A69F4` | `army_slot_refresh` | sure | `army_slot_get` + `army_slot_build` |
| `fn_800A6A88` | `formation_get` | sure | `&Formation[side][formation]` |
| `fn_800A6AE8` | `formation_set` | sure | writes marshal and three monster ids into a formation |
| `fn_800A6BF0` | `marshal_rec_get` | sure | `&MarshalRec` of side/slot (player: per story) |
| `fn_800A6C94` | `roster_get` | sure | `&MonsterRoster[id]`, 0xB4..0xB6 aliased |
| `fn_800A6D08` | `game_set_story_clear` | sure | `GameData.story_clear = v` |
| `fn_800A6D1C` | `game_get_story_clear` | sure | returns `GameData.story_clear` |
| `fn_800A6D2C` | `game_set_unk25B` | ? | setter of `GameData.unk25B` (no caller); read by region A `fn_800079D4` as a mode type |
| `fn_800A6D40` | `game_get_unk25B` | ? | getter of `GameData.unk25B`; meaning of the field not known |
| `fn_800A6D50` | `game_set_sound_a` | sure | `GameData.sound_a = v` (sound option byte, new-game default) |
| `fn_800A6D64` | `game_get_sound_a` | sure | getter |
| `fn_800A6D74` | `game_set_sound_b` | sure | `GameData.sound_b = v` |
| `fn_800A6D88` | `game_get_sound_b` | sure | getter |
| `fn_800A6D98` | `game_set_flags` | sure | `GameData.flags` (script interpreter state word, handbook 3.3) |
| `fn_800A6DAC` | `game_get_flags` | sure | getter |
| `fn_800A6DBC` | `skill_card_compare` | sure | `qsort` comparator: category, then id |
| `fn_800A6E80` | `skill_cards_sort` | sure | `qsort(GameData.skill_cards, ...)` with `fn_800A6DBC` |
| `fn_800A6EBC` | `skill_card_add` | sure | stores the id in the first free (0xFF) skill-card slot |
| `fn_800A6F10` | `skill_card_set` | sure | sets one skill-card slot |
| `fn_800A6F54` | `skill_card_count` | sure | counts slots holding a valid skill |
| `fn_800A7000` | `skill_card_get` | sure | returns one skill-card slot |
| `fn_800A702C` | `game_set_gold` | sure | `GameData.gold = v` |
| `fn_800A7040` | `game_get_gold` | sure | getter |
| `fn_800A7050` | `game_set_time_of_day` | sure | `dbg_var_set(7, v)` for 0..2 (handbook 1.5.1 TIME) |
| `fn_800A7094` | `game_get_time_of_day` | sure | `dbg_var_get(7)` |
| `fn_800A70B8` | `game_set_terrain_bonus` | sure | packs side, tier and extra bit into `GameData.terrain_bonus` |
| `fn_800A7114` | `game_get_terrain_bonus` | sure | getter |
| `fn_800A7124` | `game_set_terrain` | sure | `GameData.terrain`, clamped to 7 |
| `fn_800A714C` | `game_get_terrain` | sure | getter |
| `fn_800A715C` | `game_set_mission` | sure | `GameData.mission`, bounded by the story's mission count |
| `fn_800A71DC` | `game_get_mission` | sure | getter |
| `fn_800A71EC` | `game_set_story` | sure | `GameData.story`, 0..2 |
| `fn_800A7218` | `game_get_story` | sure | getter |
| `fn_800A7228` | `marshal_set_army_slot` | sure | `MarshalRec.army_slot` (deployment) |
| `fn_800A7300` | `marshal_get_army_slot` | sure | getter |
| `fn_800A73AC` | `roster_set_formation` | sure | `MonsterRoster.formation` |
| `fn_800A7448` | `roster_get_formation` | sure | getter |
| `fn_800A74C4` | `monster_set_seen` | sure | `MonsterRoster.flag6` (set together with owned by `fn_800A7770`) |
| `fn_800A7550` | `monster_is_seen` | sure | reads `flag6` (card menu list) |
| `fn_800A75D8` | `marshal_set_unlocked` | sure | `MarshalRec.unlocked`, also marks seen |
| `fn_800A76B8` | `marshal_is_unlocked` | sure | script opcode 58 (handbook 3.3) |
| `fn_800A7770` | `monster_set_owned` | sure | `MonsterRoster.flag7`, also marks seen (handbook 3.3 opcode 35) |
| `fn_800A7814` | `monster_is_owned` | sure | script opcode 59 |
| `fn_800A789C` | `debug_duel_setup` | sure | builds both armies from `BattleSetup[2][10]` at `0x8015AE80` (handbook 4.5 debug duels) |
| `fn_800A7B1C` | `mission_setup_enemy` | sure | builds the enemy army from `MissionDef` (handbook 1.5.1) |
| `fn_800A7DD8` | `start_unit_give` | sure | gives the story's start unit (marshal unlocked, monsters owned, formation set) |
| `fn_800A7EB8` | `mission_setup_player` | sure | builds the player's army slots from the deployed marshals |
| `fn_800A7F74` | `challenge_roster_init` | sure | grants the challenge-mode start roster (handbook 3.8) |
| `fn_800A8280` | `game_next_hero_setup` | sure | further-hero set-up: keeps roster, cards, gold; resets mission and deployments (handbook 3.1) |
| `fn_800A8428` | `game_data_init` | sure | writes the new-game defaults into `GameData` (handbook 1.3) |

### `text.c` (font and messages)

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_80090BC4` | `text_draw_box` | sure | one untextured quad with a default colour `{0x40, 0x20, 0x20, 0x80}` |
| `fn_80090D1C` | `text_format_codes` | sure | `vsnprintf` into 256 bytes, converts ASCII/Shift-JIS to glyph codes (handbook 2.6) |
| `fn_80090FE8` | `text_printf` | sure | formats with `fn_80090D1C` and draws with `fn_800918E0` at x, y with an alpha |
| `fn_800910E0` | `text_expand_node` | sure | recursive walk of one message node chain (reference nodes) |
| `fn_800911B8` | `text_get_message` | sure | expands message `index` into glyph codes, clamped to `max` (handbook 2.6) |
| `fn_80091250` | `text_measure` | sure | width and height of a code run for a scale and spacing |
| `fn_800913E0` | `text_draw_codes_layer` | sure | draws a glyph-code run as textured quads on a given layer; the family below wraps it |
| `fn_80091810` | `text_draw_codes` | sure | colour, codes, x, y, scale, spacing |
| `fn_80091848` | `text_draw_codes_alpha` | sure | same with an alpha byte over grey `0x80` |
| `fn_80091894` | `text_draw_codes_at` | sure | colour, codes, x, y, default scale |
| `fn_800918E0` | `text_draw_codes_alpha_at` | sure | alpha, codes, x, y |
| `fn_80091938` | `text_draw_msg_layer` | sure | `text_get_message` then `text_draw_codes_layer` |
| `fn_800919C4` | `text_draw_msg` | sure | colour, message id, x, y, scale, spacing |
| `fn_800919F0` | `text_draw_msg_at` | sure | colour, message id, x, y |
| `fn_80091A30` | `text_draw_msg_alpha_at` | sure | alpha, message id, x, y |
| `fn_80091A84` | `game_fill_words` | sure | fills `count` u32 words with a value (used by the movie player); no text state |
| `fn_80091ADC` | `text_set_screen_size` | sure | stores width and height rounded up to 32 |
| `fn_80091B00` | `text_set_depth` | sure | `text_state.depth = cam_hud_depth(arg)` |
| `fn_80091B2C` | `text_register_font` | sure | `asset_register(8, 0, 0, font)` for the font at `0x80148EBC` |
| `fn_80091B60` | `text_space_code` | sure | returns `text_state.space_code` (message 1's first code) |
| `fn_80091B70` | `text_newline_code` | sure | returns `text_state.newline_code` (message 0's first code) |
| `fn_80091B80` | `text_init` | sure | depth, 640x480, newline and space codes from messages 0 and 1 |

### `light.c` (lights and shadow maps)

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800A2C24` | `light_shadow_drawn` | sure | returns the result the shadow pre-pass stored |
| `fn_800A2C40` | `light_shadow_prepass` | sure | renders each light's casters into its shadow map (handbook 2.5) |
| `fn_800A35EC` | `light_set_shadow_blur` | sure | blur strength `0x8018C344`, clamped 0..10 |
| `fn_800A363C` | `light_set_shadow_blur_passes` | sure | blur passes `0x8018C340`, clamped 0..10 |
| `fn_800A3670` | `light_set_shadow_cull_dist` | sure | casters further than this are skipped in the pre-pass (map sets 100.0) |
| `fn_800A367C` | `light_lobj_remove_current` | sure | `HSD_LObjDeleteCurrentAll` + setup init |
| `fn_800A370C` | `light_lobj_add_current` | sure | `HSD_LObjAddCurrent` + setup init |
| `fn_800A37EC` | `light_set_attn` | sure | `HSD_LObjSetAttn` on a slot's lobj |
| `fn_800A3880` | `light_set_spot_desc` | sure | `HSD_LObjSetSpot` + distance attenuation |
| `fn_800A3924` | `light_set_point_desc` | sure | `HSD_LObjSetDistAttn` |
| `fn_800A39A4` | `light_set_interest` | sure | `HSD_LObjSetInterest` |
| `fn_800A3A20` | `light_set_position` | sure | `HSD_LObjSetPosition` |
| `fn_800A3A9C` | `light_set_color` | sure | `HSD_LObjSetColor` |
| `fn_800A3B1C` | `light_set_flags` | sure | diffuse/specular/alpha flags (no specular for ambient) |
| `fn_800A3BB0` | `light_restore` | sure | recreates a slot from a saved `GameLight` copy by its type (the camera stack's pop) |
| `fn_800A3E1C` | `light_get` | sure | `&g_lights[slot]` unless the slot is empty |
| `fn_800A3E58` | `light_shadow_create` | sure | `HSD_ShadowAlloc` with size, projection and colour |
| `fn_800A3FB0` | `light_shadow_set_intensity` | sure | asserts `shadow` and stores the intensity |
| `fn_800A4004` | `light_shadow_create_default` | sure | `fn_800A3E58` at 512x512 |
| `fn_800A402C` | `light_set_spot_attn` | sure | creates `GAMELIGHT_SPOT_ATTN` |
| `fn_800A4294` | `light_set_spot` | sure | creates `GAMELIGHT_SPOT` |
| `fn_800A44F4` | `light_set_point_attn` | sure | creates `GAMELIGHT_POINT_ATTN` |
| `fn_800A46E4` | `light_set_point` | sure | creates `GAMELIGHT_POINT` |
| `fn_800A48BC` | `light_set_infinite` | sure | creates `GAMELIGHT_INFINITE` |
| `fn_800A4A68` | `light_set_ambient` | sure | creates `GAMELIGHT_AMBIENT` |
| `fn_800A4B94` | `light_remove` | sure | removes a slot's shadow and lobj |
| `fn_800A4C1C` | `light_init` | sure | clears all slots, white ambient 0, grey infinite 1 |

### `gxstate.c`

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_8009F43C` | `prim_set_slot_tex` | sure | `prim_set_tex(prim, tex_slot_get(slot), ...)` |
| `fn_8009F4A0` | `prim_set_slot_tex_keep_mode` | sure | `prim_set_tex_keep_mode(prim, tex_slot_get(slot), ...)` |
| `fn_800A0000` | `gfx_set_dither` | sure | wrapper of `gxcache_dither` |
| `fn_800A00FC` | `gfx_set_line_width` | sure | wrapper of `gxcache_line_width` |
| `fn_800A01A4` | `gfx_cmd_line_width` | sure | command-buffer callback: unpacks width/offset from one word |
| `fn_800A0300` | `gfx_cmd_alpha_update` | sure | command callback for `gxcache_alpha_update` (pair of `gfx_cmd_alpha_update_record`) |
| `fn_800A0480` | `gfx_cmd_color_update` | sure | command callback for `gxcache_color_update` |
| `fn_800A0754` | `gfx_cmd_tex_capture` | sure | command callback: `tex_slot_capture(slot, 0, 1)` |
| `fn_800A08A0` | `gfx_group_end_at` | sure | links the group's start prim into the OT and writes an empty end prim at the cursor |
| `fn_800A0958` | `gfx_group_end` | sure | `fn_800A08A0` on the command-buffer cursor |
| `fn_800A09B0` | `gfx_group_begin_at` | sure | writes a group-start prim (flags 0xA) at the cursor |
| `fn_800A0A24` | `gfx_group_begin` | sure | `fn_800A09B0` on the cursor, returns the start (paired with `gfx_group_end` in HUD and effect code) |
| `fn_800A147C` | `gfx_set_tex_coord_gen` | sure | `GXSetTexCoordGen2(..., 0, 0x7D)` |
| `fn_800A1998` | `gfx_get_ot` | sure | returns `&g_gfx_ot` (484 module users) |
| `fn_800A1A78` | `gfx_invalidate_hsd_state` | sure | `HSD_StateInvalidate(-1)` |
| `fn_800A1C78` | `gfx_get_tex_mtx` | sure | returns the cached texture matrix `i` (reloaded by the state restore) |
| `fn_800A1CA8` | `gfx_load_tex_mtx` | sure | loads (optionally) and caches texture matrix `i` |
| `fn_800A1D40` | `mem_copy_words` | sure | word copy, returns the end (sibling of `mem_copy_halfwords`) |
| `fn_800A1DC4` | `gfx_get_pos_mtx` | sure | returns the cached position matrix `i` |
| `fn_800A1DF0` | `gfx_load_pos_mtx` | sure | loads and caches position matrix `i` |

### `model.c`

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800952CC` | `model_pobj_save_cull` | sure | copies cull flag bits 0..1 to 14..15 (callback of `model_for_each_pobj`) |
| `fn_80095318` | `model_pobj_restore_cull` | sure | copies bits 14..15 back to 0..1 |
| `fn_80095364` | `model_pobj_hide` | ? | sets PObj flags 0xC000 (both cull bits) |
| `fn_80095500` | `mem_copy_bytes` | sure | byte copy loop |
| `fn_8009575C` | `model_get_attach_pos` | sure | `attach_pos[index]` when `attach_joint[index]` has bit 15 |
| `fn_80095844` | `model_set_attach_joint` | sure | `attach_joint[index] = value` (effect modules, handbook 3.7) |
| `fn_80096418` | `model_set_frame0` | sure | `model_set_frame(slot, 0, frame)` |
| `fn_800964C4` | `model_get_frame0` | sure | `model_get_frame(slot, 0)` |
| `fn_8009660C` | `model_set_speed0` | sure | `model_set_speed(slot, 0, speed)` |
| `fn_80096978` | `model_swap_anim_default` | sure | `model_swap_anim(slot, 10)` |
| `fn_80096B14` | `model_play_set` | sure | `model_cross_fade(slot, set, 10)`: the common "play animation set" call |
| `fn_80096C38` | `model_get_set0` | sure | `model_get_set(slot, 0)` |
| `fn_80096CCC` | `model_set_paused` | sure | `m->paused` |
| `fn_80096D20` | `model_set_fog` | sure | `m->fog` |
| `fn_80096D74` | `model_set_shadow_pass` | sure | `m->shadow_pass` |
| `fn_80096DC8` | `model_get_user_flag` | sure | `m->user_flag` (read by the shadow pre-pass) |
| `fn_80096E18` | `model_set_user_flag` | sure | `m->user_flag` (battle: casts shadows) |
| `fn_80096E6C` | `model_set_blob_shadow` | sure | `m->blob_shadow` |
| `fn_80096EC0` | `model_set_cull` | sure | `m->cull` |
| `fn_80096F14` | `model_set_track_bounds` | sure | `m->track_bounds` |
| `fn_80096F68` | `model_get_visible_flag` | sure | `m->visible` without the loaded test of `model_is_visible` |
| `fn_80096FB8` | `model_set_visible` | sure | `m->visible`; game-structs `Model_SetVisible` |
| `fn_8009784C` | `model_capture_end` | ? | `model_pass_end()` wrapper called after module model captures |
| `fn_8009786C` | `fx_tex_slot_get` | sure | `tex_slot_get(index)` exported to the effect modules (screen copies) |
| `fn_8009788C` | `model_capture` | sure | draws a slot's model into the EFB with options and returns texture slot 3 |
| `fn_80097990` | `model_capture_simple` | sure | `fn_8009788C(slot, NULL, ..., flag)`, the modules' model capture |
| `fn_80098130` | `model_jobj_anim_all` | sure | `HSD_JObjAnimAll(m->jobj)` |
| `fn_800981B0` | `model_set_anim_frames` | sure | `model_anim_set_frames(JOBJ_TYPE, m->jobj, ...)` |
| `fn_800981DC` | `model_aobj_set_frames_cb` | sure | per-AObj callback: rewind, end, frame, rate where >= 0 |
| `fn_800982DC` | `model_set_anim_rate` | sure | `model_anim_set_rate(JOBJ_TYPE, m->jobj, rate)` |

### `unit_800A9AB8.c` (2D widgets: dashed boxes, text blocks, clock, icons, the cell font, window frames)

Prefix `ui_`. Possible unit name `game/ui.c` (owner decision, listed under "Unit renames").

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800A9AB8` | `ui_draw_dashed_rect` | sure | dashed rectangle outline with a scrolling phase (header comment) |
| `fn_800A9F10` | `ui_box_moving` | sure | 1 while an entry of the group still moves |
| `fn_800AA010` | `ui_boxes_draw` | sure | draws and ages the queued rectangle moves of a group |
| `fn_800AA320` | `ui_box_queue` | sure | queues a rectangle move (32 entries) |
| `fn_800AA404` | `ui_box_queue_now` | sure | `ui_box_queue` with `now == 0` |
| `fn_800AA484` | `ui_dash_step` | sure | next dash phase 0..3 |
| `fn_800AA4B0` | `ui_boxes_reset` | sure | frees every entry and resets the phase |
| `fn_800AA4FC` | `ui_text_block_draw` | sure | draws two pages of a `TextBlock` with frames and shadows |
| `fn_800AADB0` | `ui_text_block_set_msg` | sure | fills a slot with a message index |
| `fn_800AAE38` | `ui_text_block_set_text` | sure | fills a slot with a text pointer |
| `fn_800AAED8` | `ui_text_block_clear` | sure | marks all 32 slots unused |
| `fn_800AB06C` | `ui_draw_clock` | sure | analog clock (the map clock) |
| `fn_800AB618` | `ui_draw_clock_alpha` | sure | `ui_draw_clock` with the neutral colour and an alpha |
| `fn_800AB654` | `ui_draw_icon_rot` | sure | icon 0..0x4C of the icon atlas, scaled and rotated |
| `fn_800ABB34` | `ui_draw_icon_layer` | sure | `ui_draw_icon_rot` with rotation 0 |
| `fn_800ABB5C` | `ui_draw_icon` | sure | the same on the default layer |
| `fn_800ABB84` | `ui_draw_icon_alpha` | sure | neutral colour with an alpha |
| `fn_800ABBC4` | `ui_cells_format` | sure | formats text into cells of the icon (digit) font |
| `fn_800ABF40` | `ui_cells_draw_layer` | sure | draws font cells right to left |
| `fn_800AC26C` | `ui_cells_draw` | sure | default layer |
| `fn_800AC2A4` | `ui_cells_draw_alpha` | sure | neutral colour with an alpha |
| `fn_800AC2F0` | `ui_num_printf` | sure | formats and draws in the cell font with a colour (the battle's `BATTLE_NUM_C`, the map's `MAP_NUM_C`) |
| `fn_800AC410` | `ui_num_printf_alpha` | sure | the same with an alpha (`HUD_TEXT`, `BATTLE_NUM_A`) |
| `fn_800AC534` | `ui_font_get_palette` | sure | palette entries 0, 14, 15 of the font image |
| `fn_800AC5FC` | `ui_font_set_palette` | sure | sets them |
| `fn_800AC6F8` | `ui_draw_frame_layer` | sure | nine-patch window frame of style 0..2 |
| `fn_800ACAE4` | `ui_draw_frame` | sure | frame with a colour on the default layer (`FRAME_BOX`) |
| `fn_800ACB0C` | `ui_draw_frame_alpha` | sure | frame with a neutral colour and an alpha |
| `fn_800ACB4C` | `ui_frame_get_palette` | sure | palette entries 0..3 of the window image |
| `fn_800ACC30` | `ui_frame_set_palette` | sure | sets them (event scripts tint their windows) |
| `fn_800ACD48` | `ui_images_loaded` | sure | 1 when the clock and window images (system images 3..5 and 10) are loaded |

### `unit_800A99F4.c` (sine)

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800A99F4` | `math_sin` | sure | table sine of a 16-bit angle (0x4000 = 90 degrees), 1,024 floats at `0x80179280` (handbook 2.7); about 6,600 effect calls. Joins `math.c`'s `math_*` names; the unit could become part of `sin_table.c` or `math` later (unit rename optional) |

### `thp.c` (movie player)

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800CAF74` | `movie_draw` | sure | scene 10 HUD hook: draws the frame full screen and captures it into a texture slot (`thp.h`) |
| `fn_800CB014` | `movie_draw_frame` | sure | draws the current frame as a YUV quad at x, y, z, w, h |
| `fn_800CB6F4` | `movie_get_frame_count` | sure | number of frames of the open movie |
| `fn_800CB738` | `movie_get_cur_frame` | sure | the frame in the planes |
| `fn_800CB77C` | `movie_decode_audio` | sure | `THPAudioDecode` of one frame into the audio ring |
| `fn_800CB830` | `movie_decode_video` | sure | `THPVideoDecode` |
| `fn_800CB8A4` | `movie_update` | sure | per tick: decode the next frame and queue the next read (scene 10 update, also from the title) |
| `fn_800CBA78` | `movie_set_volume` | sure | volume with a linear fade |
| `fn_800CBBD8` | `movie_set_audio_on` | sure | turns the audio output on or off |
| `fn_800CBC88` | `movie_set_paused` | sure | pause/resume |
| `fn_800CBD28` | `movie_restart` | sure | rebuilds the ring and prefetches from frame 0 |
| `fn_800CBD9C` | `movie_stop` | sure | playing becomes stopped, opening goes idle |
| `fn_800CBE04` | `movie_on_frame_read` | sure | DVD callback of a frame read: advances the ring, loops, queues the next |
| `fn_800CBF2C` | `movie_queue_reads` | sure | queues the next `n` frame reads |
| `fn_800CC020` | `movie_on_header_read` | ? | DVD callback: copies the read block to its destination and steps the stage when all pending reads are done (header/open stage reads) |
| `fn_800CC0B4` | `movie_player_step` | sure | the player thread's state machine (`MovieState.stage`) |
| `fn_800CC590` | `movie_wake_thread` | sure | `OSResumeThread` of the player thread |
| `fn_800CC614` | `movie_thread_main` | sure | thread body: steps until idle, then suspends |
| `fn_800CC64C` | `movie_open_path` | sure | opens a THP file by path |
| `fn_800CC74C` | `movie_open` | sure | opens movie `index` of the name table (`Movie/fka_opmv.thp`) |
| `fn_800CC794` | `movie_shutdown` | sure | restores the AI DMA callback, cancels the thread (scene 10 exit, title exit) |
| `fn_800CC82C` | `movie_mix_audio` | sure | mixes the movie's samples (volume table `0x8018CBB0`, stereo) into the output buffer |
| `fn_800CCBB8` | `movie_ai_dma_cb` | sure | AI DMA callback: mixes and restarts the DMA |
| `fn_800CCD4C` | `movie_init` | sure | `THPInit`, AI hook, thread; mode 0 own DMA, 1/2 mix |
| `fn_800CCEC4` | `movie_fill_s16` | sure | fills `count` halfwords with a value |
| `lbl_8018CBB0` | `movie_volume_table` | sure | 128-entry Q15 volume table |
| `lbl_8018CCB0` | `movie_names` | sure | the one-entry movie file name table |
| `lbl_801D1078` | `movie_player` | ? | the player block (`MOVIE()`); check the symbol's extent before renaming |

### `save.c` (memory card)

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800D3834` | `save_msg_draw` | sure | the save/load message window (source header comment) |
| `fn_800D40E4` | `save_checksum` | sure | XOR of the payload halfwords with 0x4C6B (handbook 3.10); game-structs `SaveFile_Checksum` |
| `fn_800D41C4` | `save_write` | sure | builds the file image (icon file by story, header, payload) and `CARDWriteAsync` |
| `fn_800D4860` | `save_on_icon_loaded` | sure | DVD callback of the icon file read: step 1 on success |
| `fn_800D48BC` | `save_card_close` | sure | `CARDClose` + `CARDUnmount` step helper |
| `fn_800D4A08` | `save_card_delete` | sure | `CARDDeleteAsync` step helper |
| `fn_800D4B50` | `save_card_create` | sure | `CARDCreateAsync` step helper |
| `fn_800D4DA8` | `save_card_format` | sure | `CARDFormatAsync` step helper |
| `fn_800D4EEC` | `save_card_check_space` | sure | `CARDFreeBlocks` step helper |
| `fn_800D4FE4` | `save_read` | sure | `CARDReadAsync`, checksum and version check, copy into `GameData`; game-structs `SaveFile_Read` |
| `fn_800D5218` | `save_card_open` | sure | `CARDOpen` step helper |
| `fn_800D5330` | `save_card_mount` | sure | `CARDProbeEx`, `CARDMountAsync`, `CARDCheckAsync` step helper |
| `fn_800D5764` | `save_card_mount_quiet` | ? | the same chain with message 0x64A shown and one more result case (0x63B); which flow needs which is not read |
| `fn_800D5B54` | `save_flow_save` | sure | the save menu flow (`save.c` header comment; scene core `save_busy - 3`) |
| `fn_800D68E8` | `save_flow_load` | sure | the load flow |
| `fn_800D6FD8` | `save_flow_check` | sure | the card check flow |
| `fn_800D797C` | `save_ctx_init` | sure | sets up the work context; game-structs `SaveCtx_Init` |
| `fn_800D7B68` | `save_card_cb` | sure | CARD callback: stores the result for the context's channel |
| `fn_800D7BBC` | `save_card_detach_cb` | sure | CARD detach callback |

### `unit_800CCF1C.c` (title, scene 8)

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800CCF1C` | `title_draw_blend_image` | sure | image `base` with image `top` blended through TEV (header comment) |
| `fn_800CD2D4` | `title_draw_image` | sure | image `index` of the title asset |
| `fn_800CD5C8` | `title_fill_rect` | sure | fills a rectangle with a colour |
| `fn_800CD720` | `title_draw_codes_shadow` | sure | centred glyphs with a dark shadow, squeezed to 180 px |
| `fn_800CD8A0` | `title_draw_msg_shadow` | sure | the same for a message id |
| `fn_800CD904` | `title_draw_hud` | sure | scene 8 HUD hook |
| `fn_800CE6E8` | `title_draw_3d` | sure | scene 8 3D hook (empty) |
| `fn_800CE6EC` | `title_start_model_cam` | sure | starts the selected model's camera once |
| `fn_800CE758` | `title_show_models` | sure | shows or hides the three title models |
| `fn_800CE7F0` | `title_has_ranking` | sure | 1 when the ranking holds an entry |
| `fn_800CE854` | `title_update` | sure | scene 8 update hook: the menu state machine |
| `fn_800CFBC0` | `title_exit` | sure | scene 8 exit hook |
| `fn_800CFC70` | `title_setup_lights` | sure | the title's two lights |
| `fn_800CFD84` | `title_enter` | sure | scene 8 enter hook |
| `lbl_801D108C` | `title_state` | sure | `TitleState` |
| `lbl_801D1080` | `title_game_backup` | sure | copy of the `GameData` block (`game_get_backup_block`) kept over the attract demo |
| `lbl_801D1084` | `title_movie_ready` | sure | 1 when `movie_init` succeeded |
| `lbl_801D1088` | `title_demo_running` | sure | set when the attract-demo battle is pushed, cleared on return |

### `unit_800CFFBC.c` (event-script player)

Command handlers named after the opcode table of handbook 3.4 (handler table `lbl_8018CD40`, opcode order 0..20).

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800CFFBC` | `evt_portrait_selected` | sure | 1 when the selected window is a portrait window |
| `fn_800CFFE8` | `evt_window_busy` | sure | 1 while window `sel` (>= 16 all) is showing or fading |
| `fn_800D00D8` | `evt_talk` | sure | shows a message in a portrait window with a face (also used by mission scripts) |
| `fn_800D02CC` | `evt_no_shadow` | sure | script's `no_shadow` flag |
| `fn_800D02FC` | `evt_is_running` | sure | 1 while a script runs (main skips the shadow pre-pass with `evt_no_shadow`) |
| `fn_800D0318` | `evt_fill_screen` | sure | full-screen colour fill (curtain) |
| `fn_800D0464` | `evt_draw_image` | sure | draws an asset image centred with a source rectangle |
| `fn_800D0784` | `evt_draw_codes_centred` | sure | centred glyph line with shadow |
| `fn_800D0900` | `evt_draw_codes_left` | sure | left-aligned line squeezed to 440 px |
| `fn_800D0A88` | `evt_draw_msg_line` | sure | one-line message |
| `fn_800D0B58` | `evt_draw_msg_wrapped` | sure | message wrapped to 40 glyphs per line |
| `fn_800D0F5C` | `evt_draw_2d` | sure | 2D pass |
| `fn_800D176C` | `evt_draw_3d` | sure | 3D pass |
| `fn_800D1BE4` | `evt_run_cues` | sure | sound cues of effect slot i |
| `fn_800D1CEC` | `evt_update` | sure | per-frame update |
| `fn_800D2044` | `evt_cmd_no_shadow` | sure | opcode 20 |
| `fn_800D2070` | `evt_cmd_mark` | sure | opcode 19 |
| `fn_800D20A8` | `evt_cmd_end` | sure | opcode 18 |
| `fn_800D20B4` | `evt_cmd_return` | sure | opcode 17 |
| `fn_800D20E4` | `evt_cmd_call` | sure | opcode 16 |
| `fn_800D2134` | `evt_cmd_jump` | sure | opcode 15 |
| `fn_800D215C` | `evt_cmd_sound_fade` | sure | opcode 14 |
| `fn_800D21D0` | `evt_cmd_sound` | sure | opcode 13 |
| `fn_800D2218` | `evt_cmd_picture_alpha` | sure | opcode 12 |
| `fn_800D2258` | `evt_cmd_curtain_color` | sure | opcode 11 |
| `fn_800D22A0` | `evt_cmd_curtain_alpha` | sure | opcode 10 |
| `fn_800D22DC` | `evt_cmd_window` | sure | opcode 9 |
| `fn_800D24BC` | `evt_cmd_talk` | sure | opcode 8 |
| `fn_800D2684` | `evt_cmd_effect` | sure | opcode 7 |
| `fn_800D2814` | `evt_cmd_camera` | sure | opcode 6 |
| `fn_800D286C` | `evt_cmd_joint_mask` | sure | opcode 5 |
| `fn_800D2960` | `evt_cmd_anim` | sure | opcode 4 |
| `fn_800D2A48` | `evt_cmd_picture` | sure | opcode 3 |
| `fn_800D2AD4` | `evt_cmd_wait` | sure | opcode 2 |
| `fn_800D2F30` | `evt_cmd_unload` | sure | opcode 1 |
| `fn_800D2FA0` | `evt_cmd_load` | sure | opcode 0 |
| `fn_800D33C8` | `evt_run` | sure | runs the script until it waits |
| `fn_800D3480` | `evt_stop` | sure | stops the script |
| `fn_800D34AC` | `evt_start` | sure | starts script `index` |
| `fn_800D378C` | `evt_start_id` | sure | starts the script with id `id` |
| `lbl_801D10B8` | `evt_state` | sure | `EvtState` |
| `lbl_8018CD40` | `evt_cmd_table` | sure | 21-entry handler table |
| `lbl_8018CD94` | `evt_scene_mrg_offsets` | sure | member offsets of `Model/SCENE.MRG` (25 words) |
| `lbl_8018CDF8` | `evt_texture_mrg_offsets` | ? | 10 offsets used by the load command with `Texture/EVENT.MRG` (the source comment above it is misplaced) |
| `lbl_8017AF80` | `evt_offsets` | sure | script offset table (handbook 3.4) |
| `lbl_8017AFE8` | `evt_commands` | sure | the command block |

### Sound driver (`src/sound/*.cpp`)

Prefix `sd_` (the driver state is `g_sd`), so the driver's names never clash with the game's interface `snd_*` (`sound_if.c`) or the source-only inline helpers (`snd_cancel_class`, `snd_seq_begin`, ...). The evidence for every row is the address comment in the source and in `include/sound/driver.h`/`driver_internal.h`.

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800DAF34` | `sd_resume_all` | sure | registers the AX callback, un-pauses every stream and group |
| `fn_800DAFB0` | `sd_pause_all` | sure | pauses every stream and group, unregisters the AX callback |
| `fn_800DB028` | `sd_get_volume_a` | sure | master volume at +0x325B8 |
| `fn_800DB040` | `sd_get_volume_b` | sure | master volume at +0x325B4 |
| `fn_800DB058` | `sd_set_volume_c` | sure | sets master volume C (+0x325BC) and rescales its voices |
| `fn_800DB23C` | `sd_set_volume_a` | sure | sets master volume A and rescales |
| `fn_800DB420` | `sd_set_volume_b` | sure | sets master volume B and rescales |
| `fn_800DB604` | `sd_fade_finish` | sure | finishes a fade command (stop, pause, pitch class changes) |
| `fn_800DB8A0` | `sd_owner_volume` | sure | product of a group's or stream's three fades |
| `fn_800DB978` | `sd_set_settings` | ? | stores two driver settings (meaning of the two words not read) |
| `fn_800DB99C` | `sd_get_output_mode` | sure | +0x325C8 |
| `fn_800DB9B4` | `sd_set_output_mode` | sure | `AXSetMode`/`OSSetSoundMode` and every voice's mix |
| `fn_800DBBA4` | `sd_voice_stop` | sure | frees a quiet voice at once, else fades it out |
| `fn_800DBDB0` | `sd_voice_free` | sure | parks the AX voice |
| `fn_800DBE44` | `sd_voice_alloc` | sure | AX voice plus a table slot, -1 when full |
| `fn_800DC054` | `sd_path_entry` | sure | `DVDConvertPathToEntrynum(dir + name)` |
| `fn_800DC094` | `sd_aram_used` | sure | ARAM bytes in use |
| `fn_800DC138` | `sd_rand_range` | sure | random number in [lo, hi] |
| `fn_800DC190` | `sd_rand` | sure | LCG 214013, 2531011 |
| `fn_800DC1D0` | `sd_srand` | sure | seeds it |
| `fn_800DC1E8` | `sd_ax_callback` | sure | AX frame callback (handbook 6.1) |
| `fn_800DC5FC` | `sd_update_voices` | sure | per-frame fades and volumes to the AX voices |
| `fn_800DD1F0` | `sd_update_pitch` | sure | ramps the streams' sample rates |
| `fn_800DD3A0` | `sd_shutdown` | sure | cancels everything, waits for the voices, `AXQuit` |
| `fn_800DD9F4` | `sd_stream_reset` | sure | resets a stream record and cancels its queued events |
| `fn_800DDB3C` | `sd_streams_pause_script` | sure | pause flag 0x10 (the scripts' own pause) |
| `fn_800DDD20` | `sd_sound_ready` | sure | is sound `id` buffered far enough to play |
| `fn_800DDEF0` | `sd_streams_resume` | sure | resumes the streams paused by `fn_800DE190` |
| `fn_800DE190` | `sd_streams_pause` | sure | pause flag 0x200 (the driver's own pause) |
| `fn_800DE348` | `sd_streams_stop` | sure | stops the selected streams |
| `fn_800DE6C8` | `sd_streams_fade` | sure | starts a fade of one fade slot of the selected streams |
| `fn_800DE948` | `sd_streams_set_volume` | sure | sets a fade slot's volume and pushes it |
| `fn_800DEBDC` | `sd_stream_place` | sure | ARAM offset of a stream |
| `fn_800DEC44` | `sd_script_run_ok` | sure | runs a sound script and reports whether it ran |
| `fn_800DEC70` | `sd_script_run` | sure | the sound-event script interpreter (ids 0x1nnn/0x2nnn, handbook 6.3) |
| `fn_800DF684` | `sd_stream_start_checked` | sure | starts a stream sound unless its format cannot stream |
| `fn_800DF6F8` | `sd_stream_start` | sure | starts the stream voice(s) of a stream-bank sound |
| `fn_800DFC90` | `sd_event_post` | sure | queues an event for the host |
| `fn_800DFD28` | `sd_stream_requests_run` | sure | starts pending stream requests whose stream is free |
| `fn_800DFEC8` | `sd_stream_request` | sure | queues a stream start request or retargets a playing one |
| `fn_800E00AC` | `sd_group_load_bank` | sure | queues the load of a `grp.pac` bank into a group |
| `fn_800E0224` | `sd_group_has_bank` | sure | does the group hold a bank |
| `fn_800E0248` | `sd_group_reset` | sure | stops the group's voices and clears its bank, fades and flags |
| `fn_800E0360` | `sd_group_place` | sure | ARAM offset and size of a group |
| `fn_800E03C8` | `sd_groups_resume` | sure | resumes groups paused by `fn_800E059C` |
| `fn_800E059C` | `sd_groups_pause` | sure | pause flag 0x200 |
| `fn_800E07A8` | `sd_groups_pause_script` | sure | pause flag 0x10 |
| `fn_800E09D8` | `sd_group_stop_voices` | sure | stops every voice the group owns |
| `fn_800E0A5C` | `sd_sound_fade` | sure | volume fade of a one-shot by its 0x8nbb/0x9nbb id |
| `fn_800E0C4C` | `sd_group_sound_fade` | sure | volume fade of the voices of sound `slot` of a group |
| `fn_800E0E14` | `sd_play_b` | sure | plays sound `slot` of a group in volume class B |
| `fn_800E0F68` | `sd_play_a` | sure | plays it as a one-shot in volume class A |
| `fn_800E10BC` | `sd_play_check` | sure | starts the sound through `fn_800E115C` when it is ADPCM |
| `fn_800E115C` | `sd_play_voice` | sure | starts a group sound on a free voice |
| `fn_800E1430` | `sd_make_room` | sure | frees a voice for a new instance of the sound |
| `fn_800E164C` | `sd_voice_fade_finish` | sure | 0x1000 clears the fade flag, 0x8000 stops the voice |
| `fn_800E16C0` | `sd_volume_curve` | sure | 0..0x7F to 0..0x400 |
| `fn_800E16F0` | `sd_poll` | sure | runs both load state machines |
| `fn_800E1714` | `sd_bank_loader_step` | sure | the bank load machine |
| `fn_800E1AF0` | `sd_bank_arq_cb` | sure | ARQ callback of the bank transfer |
| `fn_800E1B10` | `sd_bank_dvd_cb` | sure | DVD callback of the bank reads |
| `fn_800E1B44` | `sd_stream_loader_step` | sure | the stream machine |
| `fn_800E22B8` | `sd_stream_arq_cb` | sure | ARQ callback of the stream data |
| `fn_800E22EC` | `sd_stream_dvd_cb` | sure | DVD callback of the stream reads |
| `fn_800E2380` | `sd_read_pack_headers` | sure | reads the `grp.pac` and `str.pac` headers |
| `fn_800E245C` | `sd_str_header_cb` | sure | DVD callback, `str.pac` header read |
| `fn_800E2478` | `sd_grp_header_cb` | sure | DVD callback, `grp.pac` header read |
| `fn_800E2494` | `sd_memset` | sure | byte fill |
| `fn_800E24EC` | `sd_copy_halfwords` | sure | halfword copy |
| `fn_800E2570` | `sd_memcpy` | sure | byte copy |
| `fn_800E25F4` | `sd_command` | sure | the command dispatcher (0x1nnn/0x2nnn scripts, 0x8nbb/0x9nbb one-shots, 0xFnnn sequences) |
| `fn_800E2758` | `sd_headers_ready` | sure | both pack headers read |
| `fn_800E2790` | `sd_init` | sure | initialises the driver |
| `fn_800E2CC0` | `sd_reverb_setup` | sure | reverb preset `0x2nnn`, AUX A callback |
| `fn_800E2DA4` | `sd_seq_step` | sure | every 16th frame steps the running sequences |
| `fn_800E2F58` | `sd_seq_start` | sure | starts timed sequence `0xFnnn` |

### `unit_800C204C.c` (card menu "Team Make Up", scenes 1 and 2)

Prefix `cmenu_` (not `card_`, which would read as the memory card, `card_screen_*`). Possible unit name `game/card_menu.c`.

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800C204C` | `cmenu_draw_info_window` | ? | window at (304, 88) 320x156 with a message, an icon or a skill card by `kind`; also called from the battle HUD |
| `fn_800C21E0` | `cmenu_monster_msgs` | ? | the name and description message ids of an army monster for a `kind` (trait/skill/...); NULL record gives -1, -1 |
| `fn_800C2330` | `cmenu_draw_ranking_if_any` | sure | draws the ranking table (`fn_800C5910`) when the ranking holds an entry (battle HUD after challenge mode) |
| `fn_800C23A4` | `cmenu_load_ranking_pictures` | sure | loads the portraits and monster pictures of every ranking entry |
| `fn_800C243C` | `cmenu_build_text_page` | ? | fills one page of the menu's `TextBlock` (row names from `lbl_8018C950`, skill and roster state) |
| `fn_800C2944` | `cmenu_draw_text` | sure | clears and refills both pages by the transition value `unk1451`, draws the block at (0x1D0, 0x150) |
| `fn_800C29E0` | `cmenu_draw_line` | sure | line of a width between two points |
| `fn_800C2BBC` | `cmenu_fill_rect` | sure | filled rectangle |
| `fn_800C2D4C` | `cmenu_draw_capture` | ? | quad textured from a texture slot (`prim_set_slot_tex`) at (x, y, w, h): the 3D preview behind the unit views |
| `fn_800C2F24` | `cmenu_draw_image_uv` | sure | asset image with colour, rectangle and uv rectangle |
| `fn_800C3204` | `cmenu_draw_image` | sure | the same with the whole image |
| `fn_800C323C` | `cmenu_draw_picture_tile` | ? | picture (image `sub`) in a framed tile |
| `fn_800C33F8` | `cmenu_draw_roster_tile` | sure | monster tile coloured by owned / seen / in a formation |
| `fn_800C3514` | `cmenu_draw_marshal_tile` | ? | marshal portrait in a framed tile |
| `fn_800C36D8` | `cmenu_draw_formation_marshal` | sure | the formation's marshal tile when the marshal is unlocked |
| `fn_800C3770` | `cmenu_draw_monster_card` | sure | monster detail card (stats as `%d`, icons) on one of two pages |
| `fn_800C3AC8` | `cmenu_draw_monster_card_known` | sure | `cmenu_draw_monster_card` for an owned or seen monster, page by a held button |
| `fn_800C3B70` | `cmenu_draw_monster_detail` | ? | builds stats of one monster (marshal stats, `stats_compute`) and draws its unit panel |
| `fn_800C3DE4` | `cmenu_draw_unit_view` | ? | army slot of the current formation drawn with `fn_800293D0` and the cursor box |
| `fn_800C3EFC` | `cmenu_draw_skill` | sure | skill card name, icon and uses (`%d`) in a rectangle |
| `fn_800C4250` | `cmenu_draw_cursor_boxes` | ? | dashed cursor boxes (`ui_box_queue_now`) of the view |
| `fn_800C4364` | `cmenu_draw_codes_fit` | sure | glyph line with a shadow squeezed to a maximum width |
| `fn_800C4530` | `cmenu_draw_msg_wrapped` | sure | message wrapped to `max_cols` with shadow (space/newline codes) |
| `fn_800C48C8` | `cmenu_draw_skill_help` | ? | the selected skill card's description window |
| `fn_800C49FC` | `cmenu_draw_skill_list` | ? | the skill-card list (count, slots) |
| `fn_800C4BF4` | `cmenu_draw_equipped_skills` | ? | a monster's equipped skills |
| `fn_800C4E98` | `cmenu_draw_monster_grid` | sure | the 3-column monster grid (owned/seen tiles, cursor, sort icons) |
| `fn_800C551C` | `cmenu_draw_formations` | sure | formation list with the `GO` marks |
| `fn_800C5910` | `cmenu_draw_ranking` | sure | ranking table (`rank_get`, scores `%10u`) |
| `fn_800C5CC0` | `cmenu_draw_score_row` | ? | one score row (`%10u`, `%2d`) |
| `fn_800C5ED0` | `cmenu_draw_challenge_scores` | ? | the challenge battles' score list (army slots, rows of `fn_800C5CC0`) |
| `fn_800C62EC` | `cmenu_draw_views` | sure | draws the views of the two shown menu modes (`mode[0..1]`) with the transition |
| `fn_800C6714` | `cmenu_draw_hud` | sure | scene 1/2 HUD hook |
| `fn_800C6A14` | `cmenu_draw_preview_shadow` | ? | a textured ground quad under preview model `idx` in the 3D pass |
| `fn_800C6D3C` | `cmenu_draw_3d` | sure | scene 1/2 3D hook |
| `fn_800C6E80` | `cmenu_cmp_affinity` | sure | sort key 8: affinity against the current marshal |
| `fn_800C6FDC` | `cmenu_cmp_energy` | sure | sort key 7: `energy_max` |
| `fn_800C70A0` | `cmenu_cmp_def` | sure | sort key 6 |
| `fn_800C715C` | `cmenu_cmp_atk` | sure | sort key 5 |
| `fn_800C7218` | `cmenu_cmp_hp` | sure | sort key 4: `hp_max` |
| `fn_800C72D4` | `cmenu_cmp_level` | sure | sort key 3 |
| `fn_800C7390` | `cmenu_cmp_class` | sure | sort key 2: icon class (`unk0_hi`) |
| `fn_800C7484` | `cmenu_cmp_def_b` | ? | sort key 1: `MonsterDef.unkB` (meaning of the byte not known) |
| `fn_800C7570` | `cmenu_cmp_def_a` | ? | sort key 0: `MonsterDef.unkA` |
| `fn_800C7604` | `cmenu_cmp_keys` | sure | applies the two selected keys `unk1446[0..1]` through `lbl_8018CAD0` |
| `fn_800C76D0` | `cmenu_sort_list` | sure | `qsort` of the monster list |
| `fn_800C770C` | `cmenu_load_preview` | sure | loads a formation monster's model as a preview, scaled by its radius |
| `fn_800C782C` | `cmenu_select_formation` | ? | builds the formation's stats, sorts, loads the previews |
| `fn_800C798C` | `cmenu_use_skill_card` | ? | uses skill card `inv` on the formation's monster `slot` (growth, fusion table `lbl_8017A9E8`) |
| `fn_800C7BE4` | `cmenu_formation_has_monster` | sure | 1 when the formation has a marshal and a monster |
| `fn_800C7C78` | `cmenu_list_usable_skills` | ? | which skill cards the monster may use (traits, fusion), into `skill_seen` |
| `fn_800C80AC` | `cmenu_build_army_slot` | ? | `army_slot_build` of a formation with a monster |
| `fn_800C8134` | `cmenu_skill_slot_used` | sure | 1 when equipped skill `skill` of the monster is set |
| `fn_800C81FC` | `cmenu_equip_skill` | ? | equips/unequips skill card `inv` in a monster's slot |
| `fn_800C8448` | `cmenu_update_camera` | sure | camera eye/interest from the preview models' centroid; moves a light |
| `fn_800C85A4` | `cmenu_setup_lights` | sure | ambient and point light, removes others |
| `fn_800C8664` | `cmenu_update` | sure | scene 1/2 update hook |
| `fn_800C9AA4` | `cmenu_exit` | sure | scene 1/2 exit hook |
| `fn_800C9B08` | `cmenu_setup` | ? | loads pictures, palettes, terrain and time of day for the menu |
| `fn_800C9CF8` | `cmenu_deploy_selected` | sure | deploys the formations of the selection mask `unk1436` into army slots |
| `fn_800C9DB0` | `cmenu_preselect_units` | sure | applies the mission's deploy max / required / allowed masks |
| `fn_800CA068` | `cmenu_enter` | sure | scene 1/2 enter hook |
| `lbl_801BFC00` | `g_cmenu` | sure | `CardMenu` |
| `lbl_8018C950` | `cmenu_rows` | sure | menu row table |
| `lbl_8018CAD0` | `cmenu_comparators` | sure | nine sort comparators |
| `lbl_8017A9E8` | `cmenu_fusion_rules` | sure | seven `{monster, card, result}` rules (handbook 3.8) |
| `lbl_8017AA14` | `cmenu_preview_offsets` | sure | the three preview models' positions |
| `lbl_8017AAAC` | `cmenu_challenge_levels` | ? | start levels 99, 80, 60, 30, 1 by difficulty passed to `challenge_roster_init` |

### `unit_80026718.c` (map HUD helper library)

Prefix `hud_` for the drawing helpers; the arena-buffer getters get `map_` names (they serve the map scene and the save code). Possible unit name `game/hud.c` (its header is already `hud.h`-like; owner decision).

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_80026718` | `hud_konami_step` | sure | steps a state byte through Up Up Down Down Left Right Left Right B A on pad 0 (the map's Konami code, handbook 3.5) |
| `fn_800269FC` | `hud_draw_msg_window` | sure | window (75, 197, 490x85) with a 3-line wrapped message |
| `fn_80026A70` | `hud_draw_system_icon` | ? | a fixed cell (144, 224) of system image 7 at x, y |
| `fn_80026BBC` | `hud_draw_picture_framed` | ? | whole image of group/index in a frame |
| `fn_80026D88` | `hud_draw_tile_cursor` | sure | the pulsing tile cursor (corner pieces); the port's `port_hud_cursor_orig` wraps it |
| `fn_80027218` | `hud_draw_unit_monster` | sure | monster page of the unit panel (stats, `%4d/%4d` HP, skills) |
| `fn_80028848` | `hud_draw_unit_marshal` | sure | marshal page of the unit panel |
| `fn_800293D0` | `hud_draw_unit_panel` | sure | the unit panel of an `ArmySlot` (marshal or monster page, level `%2d`) |
| `fn_80029C1C` | `hud_frame_draw` | sure | builds the five outline points of a `HudFrame` and draws its trail |
| `fn_80029CB4` | `hud_frame_init` | sure | sets a `HudFrame`'s rectangle and image |
| `fn_80029EA4` | `hud_draw_billboards` | sure | `HudBillboards` in 3D |
| `fn_8002A048` | `hud_draw_trail` | sure | `HudTrail` (textured line strip) in 2D |
| `fn_8002A350` | `hud_draw_trail_3d` | sure | the same projected through a view matrix |
| `fn_8002A63C` | `hud_draw_polyline` | sure | `HudPolyline` |
| `fn_8002A7B0` | `hud_draw_sparks` | sure | `HudSparks` |
| `fn_8002AB14` | `hud_draw_tint` | ? | full-screen quad with a colour over texture slot (`prim_set_slot_tex_keep_mode`); no caller in game code |
| `fn_8002ACF0` | `hud_draw_fade` | sure | steps and draws a `HubFade` |
| `fn_8002AE84` | `hud_draw_rot_sprite` | sure | `HudRotSprite` |
| `fn_8002B1D4` | `hud_draw_sprite` | sure | `Sprite2D` |
| `fn_8002B388` | `hud_draw_bar` | sure | `HubBar` (gauge) projected |
| `fn_8002B59C` | `hud_draw_line_strip` | sure | `HudLineStrip` |
| `fn_8002B6D0` | `skill_icon` | sure | icon id of a skill card by its category |
| `fn_8002B758` | `map_script_fetch` | sure | points the context at command `pc` and returns its kind (0x4C6B at the end marker) |
| `fn_8002B7C8` | `map_script_offset_to_index` | sure | `(offset - 0x130) / 16` |
| `fn_8002B7DC` | `map_script_index_to_offset` | sure | the inverse |
| `fn_8002B7EC` | `save_get_ctx` | sure | the save work context in the arena (every `save.c` user) |
| `fn_8002B818` | `map_script_cmd` | sure | `&MissionScript.cmd[index]` |
| `fn_8002B848` | `map_get_script` | sure | the mission script buffer in the arena (`dbg.lsc`/mission file) |
| `fn_8002B86C` | `map_get_world_file` | sure | buffer of `map%03dW.dat` |
| `fn_8002B888` | `map_get_terrain_file` | sure | buffer of `map%03d_map_%03d.dat` at arena + 0x148000 |
| `fn_8002B8A0` | `hud_panel_draw` | sure | draws a `HudPanel`'s six message rows with icons |
| `fn_8002BBE4` | `hud_panel_set_row` | sure | sets row message, length and icon |
| `fn_8002BC50` | `hud_panel_init` | sure | clears a `HudPanel` at x, y with an alpha |
| `fn_8002BCCC` | `hud_draw_msg_value` | sure | message, number (`%d`), message on one line |
| `fn_8002BE78` | `hud_draw_msg2_wrapped` | sure | two messages wrapped into lines |
| `fn_8002C2B0` | `hud_draw_msg_wrapped` | sure | one message wrapped into lines |
| `fn_8002C6C4` | `hud_draw_msg_width` | ? | draws a message and returns its width |
| `fn_8002C8CC` | `hud_draw_msg` | ? | draws a message (left or centred by `half`) |
| `fn_8002CB6C` | `step_down_f32` | sure | decrements toward a limit, 0 when it got there |
| `fn_8002CB9C` | `step_down_s32` | sure | same for `s32` |
| `fn_8002CBC8` | `step_down_u8` | sure | same for `u8` |
| `fn_8002CBFC` | `step_up_f32` | sure | increments toward a limit |
| `fn_8002CC2C` | `step_up_s32` | sure | same for `s32` |
| `fn_8002CC58` | `step_up_u8` | sure | same for `u8` |
| `fn_8002CC8C` | `vec_step_toward` | sure | moves `a` by 1/n of the way to `b`, decrements n |
| `fn_8002CD64` | `hud_mon_order` | sure | listing order of a unit's three monsters (0 <-> 1 swapped) |
| `fn_8002CD8C` | `map_sphere_visible` | sure | is the sphere on screen (one of the game's 4:3 visibility tests, the port widens it) |
| `fn_8002CF28` | `vec_place_at_dist` | sure | puts `out` at `dist` from `b` towards `a` on the ground plane |
| `fn_8002CFE0` | `vec_circles_touch` | sure | ground-plane distance below r1 + r2 |
| `fn_8002D088` | `vec_midpoint` | sure | midpoint of a and b |
| `fn_8002D0E4` | `vec_distance` | sure | 3D distance |
| `fn_8002D188` | `map_world_to_screen` | sure | projects a point through camera slot's view |
| `fn_8002D210` | `hud_xform_build` | sure | view matrix times the `HudXform` SRT |
| `fn_8002D260` | `hud_xform_reset` | sure | unit scale, zero rotation and position |
| `fn_8002D298` | `dbg_format_flags` | sure | formats 32 flag bits as four `O`/`X` groups into a local buffer that nothing prints (debug leftover, the map passes `game_get_flags()`) |

