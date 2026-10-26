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
| 1. game and sound-driver functions `fn_800XXXXX` (757 in `symbols.txt`) | 757 | 711 | 46 | 0 |
| 2. placeholder struct fields | 49 | 44 | 5 | about 230 `unk*` without evidence, all `pad*` |
| 3. data labels `lbl_8XXXXXXX` used by game code | 137 | 126 | 11 | about 120 (the 50 scene offset tables, 60 skill-name strings, gxstate templates) |
| 4. effect-module-local functions | 0 | 0 | 0 | all (not reached) |

### For the owner and the rename pass

- **Unit renames suggested by these names** (each needs `splits.txt`, `configure.py`, the source and header file names and the port's references, in particular `port/tools/gen_pc_sources.py` for `effect.c` and `unit_800060C8.c`): `effect.c` -> `battle.c` (it is the battle scene, not the effect modules), `unit_800060C8.c` -> `map.c`, `unit_80026718.c` -> `hud.c`, `unit_800A9AB8.c` -> `ui.c`, `unit_800C204C.c` -> `card_menu.c`, `unit_800CCF1C.c` -> `title.c`, `unit_800CFFBC.c` -> `event.c`, `unit_800A99F4.c` -> part of `math`/`sin_table.c` or `sin.c`; the sound units could be named by role (`sd_master.cpp` for `unit_800DAF34`, `sd_stream.cpp` for `unit_800DDB3C`, `sd_group.cpp` for `unit_800E00AC`, `sd_loader.cpp` for `unit_800E16C0`, `sd_util.cpp` for `unit_800E2494`, `sd_init.cpp` for `unit_800E25F4`, `sd_seq.cpp` for `unit_800E2CC0`), together with the two older ones (`fade.c`, `hub.c`).
- **Prefixes chosen:** `sd_` for the sound driver (so the game's `snd_*` interface stays separate), `cmenu_` for the card menu (not `card_`, which reads as the memory card of `card_screen_*`), `ui_` for the widget library, `evt_` for the event-script player with `evt_cmd_*` handlers in opcode order, `battle_fx_*`/`battle_run_*` for the per-target skill effects and their mask runners, `game_get_*`/`game_set_*` for single `GameData` fields. Change a prefix in one place if the owner prefers another.
- **Ambiguous, check before applying:** `battle_fx_special_attack_weaken` vs `battle_fx_special_attack` (the handbook and the header comment disagree on which is the player's special attack), the two card-mount helpers of `save.c` (`save_card_mount` / `save_card_mount_quiet`), `marshal_init_level_keep`, `roster_set_level`, `game_get_backup_block`, and every `?` row. `GameData.unk25B` and `BattleState.unk3F4` are deliberately left unnamed (unknown meaning, and a word with several jobs).
- **Names already in the source** that the rename makes real symbols: the region A and sound-driver `#define`s (`g_map`, `g_map_units`, ..., `g_sd`) and `g_sd_stream_buf` (section 3); drop the `#define`s in the same commit. The "word used in src/include" warnings of the uniqueness check are only those.
- **Source comment to fix with the rename:** in `unit_800CFFBC.c` the comment "The script commands, indexed by the first byte of a command" sits above `lbl_8018CDF8` (the `EVENT.MRG` texture offsets), not above the handler table.
- **Symbol size:** `lbl_80148EBC` (the font) is 0x10 bytes in `symbols.txt`; the font is 0x10084 bytes (the DOL extractor already knows).
- Scope 4 (effect-module-local `fn_NNN_XXXX`) was not reached in this lane.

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
| `fn_800C7484` | `cmenu_cmp_alpha` | sure | sort key 1: `MonsterDef.unkB`, the alphabetical position (handbook 4.2) |
| `fn_800C7570` | `cmenu_cmp_book` | sure | sort key 0: `MonsterDef.unkA`, the book order (handbook 4.2) |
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

### `effect.c` (the battle, scene 3)

Prefix `battle_`; the AI choosers `battle_ai_*`; the per-target skill effects `battle_fx_*` and their mask runners `battle_run_*` (each runner waits for the effect module, applies the per-target function to every monster of the mask and shows popups). Most reasons quote the prototype comments in `include/game/effect.h`. Unit name: the file is the battle, not the effect modules; proposed `game/battle.c` (owner decision; the port's `gen_pc_sources.py` patches this file by name).

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800ACDB8` | `battle_model_afterimage` | sure | mask wrapper of `model_spawn_afterimage` (effect modules import these) |
| `fn_800ACE40` | `battle_model_attach_pos` | sure | wrapper of `model_get_attach_pos` |
| `fn_800ACEB0` | `battle_model_set_attach_joint` | sure | wrapper of `model_set_attach_joint` |
| `fn_800ACF20` | `battle_model_set_rot` | sure | wrapper of `model_set_rot` |
| `fn_800ACF80` | `battle_model_get_rot` | sure | wrapper of `model_get_rot` |
| `fn_800ACFE0` | `battle_mask_center` | sure | mean bounds centre over all monsters of a mask |
| `fn_800AD120` | `battle_model_center` | sure | wrapper of `model_get_center` |
| `fn_800AD180` | `battle_model_front_point` | ? | `fn_800AD20C` with the battle camera's facing |
| `fn_800AD20C` | `battle_mon_edge_point` | ? | arena position plus half the model size rotated by `rot` |
| `fn_800AD378` | `battle_mon_place` | sure | the monster's place in the formation |
| `fn_800AD684` | `battle_mon_put_in_place` | sure | `model_set_pos` to that place |
| `fn_800AD6E4` | `battle_popup_draw` | sure | one number/text popup at a world position |
| `fn_800ADE38` | `battle_popups_draw` | sure | all popups, farthest first (a scene 3 HUD hook) |
| `fn_800AE080` | `battle_popups_update` | sure | advances every popup |
| `fn_800AE140` | `battle_popup_rows` | sure | rows in use by a model slot |
| `fn_800AE1F0` | `battle_popup_spawn` | sure | spawns a popup |
| `fn_800AE304` | `battle_mask_filter` | sure | the monsters of a mask passing the filter flags |
| `fn_800AE398` | `battle_mon_filter` | sure | 1 if one monster passes |
| `fn_800AE47C` | `battle_mask_pop` | sure | pops the lowest monster of a handle mask |
| `fn_800AE52C` | `battle_mon_model_slot` | sure | `BattleSide.model_slot` |
| `fn_800AE578` | `battle_assign_model_slots` | sure | model slots of the six monsters |
| `fn_800AE5FC` | `battle_side_is_cpu` | sure | `BattleSide.flag_b0`, set for computer control (debug menu, attract demo) |
| `fn_800AE63C` | `battle_side_set_cpu` | sure | sets it |
| `fn_800AE69C` | `battle_get_winner` | sure | `BattleState.unk415`: 0/1 the winning side, 2 none (set at the result; the map reads it after the battle) |
| `fn_800AE6AC` | `battle_side_score` | sure | `BattleSide.unk104`, the score |
| `fn_800AE6DC` | `battle_side_army_slot` | sure | `BattleSide.army_slot` |
| `fn_800AE710` | `battle_side_set_army_slot` | sure | sets it |
| `fn_800AE768` | `battle_draw_team_plate` | sure | marshal frame, name and three monster icons |
| `fn_800AEA74` | `battle_draw_intro` | sure | intro transition frame 0..50 |
| `fn_800AED60` | `battle_intro_draw` | sure | draws the intro transition while it runs |
| `fn_800AEDA0` | `battle_intro_update` | sure | advances it |
| `fn_800AEE20` | `battle_intro_reset` | sure | loads the formations' assets, resets the intro |
| `fn_800AEEF0` | `battle_draw_command_banner` | sure | banner with the selected monster's name, class, skill |
| `fn_800AF4E0` | `battle_draw_action_hud` | sure | acting side's formation window and selection frame |
| `fn_800AF7EC` | `battle_draw_image_ex` | sure | image with source offset and scale |
| `fn_800B00D8` | `battle_draw_image` | sure | `fn_800AF7EC` with no offset |
| `fn_800B0110` | `battle_draw_image_ex_u8` | ? | twin of `fn_800AF7EC` with a `u8` alpha (texture-keep path) |
| `fn_800B03E8` | `battle_draw_image_u8` | sure | `fn_800B0110` with the whole image |
| `fn_800B0420` | `battle_draw_line` | sure | line of a width |
| `fn_800B05FC` | `battle_fill_rect` | sure | rectangle, RGB scaled by `hud_dim` |
| `fn_800B07F0` | `battle_draw_highlight_bar` | sure | two gradient quads |
| `fn_800B0B18` | `battle_draw_mon_portrait` | sure | monster portrait in a window |
| `fn_800B0C74` | `battle_draw_mon_portrait_alpha` | sure | neutral window |
| `fn_800B0DC4` | `battle_draw_marshal_portrait` | sure | the side's marshal portrait |
| `fn_800B0F58` | `battle_draw_summary` | sure | two-sided summary panel |
| `fn_800B1200` | `battle_draw_mon_result` | sure | result window for one monster |
| `fn_800B1C28` | `battle_draw_marshal_result` | sure | result window for the marshal |
| `fn_800B2520` | `battle_draw_status_plate` | sure | hp, status icons, energy pips |
| `fn_800B2ACC` | `battle_draw_portrait_cell` | sure | cell 0..2 of the 64x64 sheet |
| `fn_800B2CEC` | `battle_menu_row_build` | sure | fills one row of the command menu |
| `fn_800B3080` | `battle_draw_hud` | sure | battle HUD hook |
| `fn_800B3494` | `battle_mon_fade` | sure | model fade and status tint |
| `fn_800B36EC` | `battle_mons_fade` | sure | the same for all six |
| `fn_800B3760` | `battle_draw_3d` | sure | scene 3 3D hook (start-up and fades) |
| `fn_800B3808` | `battle_mon_move_toward` | sure | moves monster a towards b by t |
| `fn_800B3958` | `battle_mon_lunge` | sure | moves a along the line to b following its attack animation |
| `fn_800B3AB0` | `battle_mon_turn` | sure | turns between the side's facing and the camera |
| `fn_800B3C00` | `battle_mon_anim` | sure | the model animation for the action mode |
| `fn_800B3DB8` | `battle_fx_summon` | sure | replaces the monster with a newly built one |
| `fn_800B3FF8` | `battle_run_summon` | sure | effect module step then the summon |
| `fn_800B40A8` | `battle_fx_summon_targets` | sure | summon variant for `unk3F4` targets |
| `fn_800B4264` | `battle_run_summon_targets` | sure | its runner |
| `fn_800B4308` | `battle_fx_debuff` | sure | lowers attack and energy |
| `fn_800B43F0` | `battle_run_debuff` | sure | runner |
| `fn_800B44E4` | `battle_fx_buff` | sure | attack up, energy, drain |
| `fn_800B4760` | `battle_run_buff` | sure | runner |
| `fn_800B4854` | `battle_fx_skill_status` | sure | skill card's status (`fn_800B81C0` with the card's values, score 0xFA, status popups) |
| `fn_800B494C` | `battle_run_skill_status` | sure | its runner |
| `fn_800B4A40` | `battle_fx_damage` | sure | damage skill |
| `fn_800B4E44` | `battle_run_damage` | sure | runner |
| `fn_800B4F7C` | `battle_fx_revive` | sure | revive skill |
| `fn_800B50CC` | `battle_run_revive` | sure | runner |
| `fn_800B51C0` | `battle_fx_heal` | sure | heal skill |
| `fn_800B52E4` | `battle_run_heal` | sure | runner |
| `fn_800B53D8` | `battle_fx_energy` | sure | special effect on energy |
| `fn_800B5458` | `battle_run_energy` | sure | runner |
| `fn_800B5544` | `battle_fx_initiative` | sure | special effect on `MonsterStats.unk4`, the initiative value (turn order, handbook 4.2) |
| `fn_800B55C4` | `battle_run_initiative` | sure | runner |
| `fn_800B56B0` | `battle_fx_attack` | sure | special effect on attack |
| `fn_800B5730` | `battle_run_attack` | sure | runner |
| `fn_800B581C` | `battle_fx_revive_plain` | sure | revive without the skill power |
| `fn_800B5918` | `battle_run_revive_plain` | sure | runner |
| `fn_800B5A04` | `battle_fx_special_status` | sure | the monster's own status effect (`fx.eff_val`) |
| `fn_800B5AE4` | `battle_run_special_status` | sure | runner (score 500 and exp for the rest) |
| `fn_800B5C1C` | `battle_special_lands` | sure | random check on `unk3` |
| `fn_800B5D38` | `battle_fx_heal_percent` | sure | heal by a level-scaled percentage |
| `fn_800B5E0C` | `battle_run_heal_percent` | sure | runner |
| `fn_800B5EF8` | `battle_fx_special_attack` | sure | special attack damage |
| `fn_800B62F8` | `battle_run_special_attack` | sure | runner |
| `fn_800B6414` | `battle_fx_special_attack_weaken` | ? | `ATK +- fx.eff_val` and status reductions; the handbook calls it the special attack, the header a variant of `fn_800B5EF8`: which one the player's special uses needs a check |
| `fn_800B68A0` | `battle_run_special_attack_weaken` | sure | runner |
| `fn_800B6A4C` | `battle_special_attack_lands` | sure | random check |
| `fn_800B6B3C` | `battle_fx_counter` | sure | counter damage |
| `fn_800B6E00` | `battle_fx_attack_basic` | sure | the basic attack (handbook 3.6 Damage): power from ATK, passive and card bonuses, critical hit |
| `fn_800B7578` | `battle_run_attack_basic` | sure | moves to the target, then `battle_fx_attack_basic` |
| `fn_800B76F0` | `battle_target_dodges` | sure | the target avoids the hit: `unk3 * 5` per mille (x4 while guarding), +750 when the attacker has status 7, never against passive kind 10 or a stat card of sub effect 3 (handbook 4.2) |
| `fn_800B786C` | `battle_mon_has_night_trait` | ? | an active trait of kind 0xE ("Night Adept" in the research labels) |
| `fn_800B791C` | `battle_mon_is_class` | sure | `MonsterDef.unk0_hi == cls` |
| `fn_800B7960` | `battle_mon_is_down` | sure | hp 0 |
| `fn_800B799C` | `battle_mon_is_alive` | sure | hp not 0 |
| `fn_800B79D8` | `battle_mon_present` | sure | the slot has a monster |
| `fn_800B7A00` | `battle_skill_targets` | sure | target mask of a skill card |
| `fn_800B7BFC` | `battle_usable_skills` | sure | mask of the equipped skills with uses and targets |
| `fn_800B7CFC` | `battle_special_targets` | sure | target mask of the special attack |
| `fn_800B7ED4` | `battle_special_ready` | sure | special attack available: 2+ energy, no status 6, linked partners alive and ready (handbook 3.6) |
| `fn_800B804C` | `battle_mon_can_act` | sure | alive with 1+ energy |
| `fn_800B80CC` | `battle_mon_status_mask` | sure | active status effects |
| `fn_800B81C0` | `battle_apply_status` | sure | applies status bits to a battle monster, returns how many landed |
| `fn_800B83E4` | `battle_status_tick` | sure | one frame of a status |
| `fn_800B8758` | `battle_statuses_tick` | sure | every active status |
| `fn_800B88A0` | `battle_mon_clear_guard` | sure | clears the guard flag |
| `fn_800B88D8` | `battle_queue_reset` | sure | turn queue starts with the monster |
| `fn_800B8918` | `battle_queue_advance` | sure | next position |
| `fn_800B8938` | `battle_queue_remove` | sure | removes a monster |
| `fn_800B899C` | `battle_queue_next` | sure | next monster to act |
| `fn_800B8B0C` | `battle_queue_build` | sure | turn order by `unk4` with +-25 % spread |
| `fn_800B8D20` | `battle_can_continue` | sure | both formations can fight |
| `fn_800B8DD8` | `battle_cam_push_out` | sure | moves a camera position out of the scenery |
| `fn_800B8FF4` | `battle_cam_push_out_cur` | sure | for the current cursor |
| `fn_800B9024` | `battle_cam_cursor_step` | sure | steps a camera cursor |
| `fn_800B91B4` | `battle_cam_frame` | sure | frames the monsters of a mask |
| `fn_800B9698` | `battle_cam_place` | sure | places the camera for a cursor mode |
| `fn_800B99B0` | `battle_skill_cues` | sure | sound cues of a skill card |
| `fn_800B9A90` | `battle_mon_cues` | sure | sound cues of a monster |
| `fn_800B9BBC` | `battle_mon_load_sounds` | sure | sound bank and cue file of a monster |
| `fn_800B9C60` | `battle_side_combo` | sure | combination of the side's three monsters |
| `fn_800B9D88` | `battle_pair_combo` | sure | combination of two monsters |
| `fn_800B9EBC` | `battle_flee_roll` | sure | flee chance (handbook 3.6) |
| `fn_800BA01C` | `battle_result` | sure | who won |
| `fn_800BA11C` | `battle_count_toward` | sure | moves a counter towards a target |
| `fn_800BA1D8` | `battle_hp_display_update` | sure | shown hp of every monster |
| `fn_800BA268` | `battle_score_display_update` | sure | shown score |
| `fn_800BA328` | `battle_add_score` | sure | saturating add to `BattleSide.unk104` (not for the gods in challenge mode) |
| `fn_800BA40C` | `battle_exp_display_step` | sure | monster experience counter |
| `fn_800BA474` | `battle_add_exp` | sure | monster experience plus an affinity bonus |
| `fn_800BA594` | `battle_mon_regrow` | sure | roster record at the displayed experience |
| `fn_800BA5F4` | `battle_marshal_exp_display_step` | sure | marshal experience counter |
| `fn_800BA658` | `battle_add_marshal_exp` | sure | marshal experience, capped |
| `fn_800BA6C4` | `battle_marshal_regrow` | sure | marshal record at the displayed experience |
| `fn_800BA728` | `battle_affinity_drift` | sure | moves the monster's and marshal's affinities towards each other (`BOND_MOVE`) |
| `fn_800BAA78` | `battle_exp_catch_up` | sure | experience catch-up |
| `fn_800BABB8` | `battle_pick_target` | sure | picks one target of a mask by mode |
| `fn_800BAD14` | `battle_compare` | sure | comparison by op 0..6 |
| `fn_800BADC0` | `battle_mask_filter_stat` | sure | monsters whose stat compares with a reference |
| `fn_800BB224` | `battle_ai_maybe_wait` | ? | 1 in 10: phase 0xC |
| `fn_800BB2BC` | `battle_ai_maybe_guard` | ? | 1 in 6: phase 0xB |
| `fn_800BB354` | `battle_ai_skill_card` | sure | chooses a skill card |
| `fn_800BB4EC` | `battle_ai_special` | sure | special attack |
| `fn_800BB64C` | `battle_ai_attack` | sure | attack target choice |
| `fn_800BB780` | `battle_ai_cure` | sure | status cure |
| `fn_800BB934` | `battle_ai_combo` | sure | combination |
| `fn_800BBBB4` | `battle_ai_heal` | sure | heal |
| `fn_800BBDB4` | `battle_ai_revive` | sure | revive |
| `fn_800BBF48` | `battle_ai_choose` | sure | action in priority order |
| `fn_800BC070` | `battle_turn_step` | sure | one frame of the acting monster's turn (phase machine) |
| `fn_800BF650` | `battle_update` | sure | scene 3 update hook |
| `fn_800C0590` | `battle_exit` | sure | scene 3 exit hook |
| `fn_800C0604` | `battle_has_stat_card_2` | ? | an equipped permanent stat card of sub effect 2 |
| `fn_800C068C` | `battle_apply_traits` | sure | passive traits at battle start |
| `fn_800C096C` | `battle_marshal_ability` | sure | `BattleSide.marshal_active` |
| `fn_800C0A0C` | `battle_mon_reset` | sure | per-battle state of a battle monster |
| `fn_800C0B00` | `battle_mon_init` | sure | (re)initialise from an army slot monster |
| `fn_800C0B8C` | `battle_load_mon_assets` | sure | sound banks and effect modules of a mask |
| `fn_800C0CF4` | `battle_attach_mask` | sure | re-attaches the army monsters of a mask, optionally traits |
| `fn_800C0DE8` | `battle_attach_all` | sure | attaches the army monsters to both sides |
| `fn_800C0F48` | `battle_note_event` | ? | empty in the retail build; called with event codes 0, 5, 6, 0xA at results (a stripped log or statistics hook) |
| `fn_800C0F4C` | `battle_start_music` | sure | picks and plays the battle music |
| `fn_800C10B4` | `battle_cam_fit_positions` | sure | pushes the arena's 30 camera positions out of the scenery |
| `fn_800C1178` | `battle_cam_setup` | sure | arena camera set-up |
| `fn_800C13C4` | `battle_setup_models` | sure | loads the monster models, visible, random start frame |
| `fn_800C159C` | `battle_build_arena` | sure | lights, fog, scenery |
| `fn_800C1BC0` | `battle_load_assets` | sure | portraits, pictures, ranking pictures |
| `fn_800C1D08` | `battle_enter` | sure | scene 3 enter hook |
| `lbl_801BF7E0` | `g_battle` | sure | `BattleState` |

### `unit_800060C8.c` (region A: the map scene, scene 6)

Prefix `map_`. Most reasons quote the function comments in the source; the scene hooks follow the scene table (handbook 1.5), and the CamelCase names of `docs/game-structs.md` (`Map_Enter`, `Map_Update`, ...) and lane CU's proposals (`facility_affordable`, `refill_affordable`, `heal_affordable`, `base_list_draw`) are folded in. Possible unit name `game/map.c` (owner decision; `include/game/map.h` already holds its types). The source-only helpers with `_b0b4`/`_cfec`/`_066c`/`_4008` suffixes (block markers of the coverage phase) are not symbols and are left to the rename pass.

| old | proposed | confidence | reason |
|---|---|---|---|
| `fn_800060C8` | `map_push_units_apart` | sure | after a battle, pushes overlapping units apart (handbook 3.5; three development `printf`s left) |
| `fn_80006C80` | `map_fx_update` | sure | advances and draws the spark emitters and the dust billboards (`map.h` `MapEffects`) |
| `fn_80006F20` | `map_dust_init` | sure | initialises `fx.dust` |
| `fn_80007108` | `map_spark_c_init` | sure | initialises `fx.spark_c` |
| `fn_800072EC` | `map_spark_b_init` | sure | initialises `fx.spark_b` |
| `fn_80007480` | `map_spark_a_init` | sure | initialises `fx.spark_a` |
| `fn_80007618` | `map_draw_gauges` | sure | the three bottom HUD icons and windows (messages 0xA6-0xA8), faded by `gauge[]` |
| `fn_800079D4` | `map_engage_step` | sure | the engagement and post-battle step (handbook 3.5) |
| `fn_80008668` | `map_engage_init` | ? | resets the engagement frame and sets up its sprites |
| `fn_800088DC` | `map_frame_step` | sure | steps a `HudFrame` toward its target rectangle |
| `fn_80008C50` | `map_heal_affordable` | sure | HEALING row: missing HP costs 1 gold each and the gold covers it (lane CU proposal) |
| `fn_80008D10` | `map_shop_affordable` | sure | shop row: the price (`shop_price`) is within the menu gold and the 512-card list keeps room for the marked items |
| `fn_80008E58` | `map_refill_affordable` | sure | REPLENISH row (lane CU proposal) |
| `fn_80008F64` | `map_item_apply` | sure | the map effect step of a used card (handbook 4.4 cards 58/59) |
| `fn_800091B0` | `map_item_use` | sure | uses a card on the map (returns 2 for card 58) |
| `fn_80009274` | `map_item_usable` | sure | USE menu: categories 1 and 3 |
| `fn_8000932C` | `map_facility_affordable` | sure | "this facility is not built yet and the gold covers it" (lane CU proposal) |
| `fn_80009414` | `map_draw_base_menu` | sure | base menu window (facilities, shop, REPLENISH, HEALING rows) |
| `fn_8000BBA8` | `map_draw_base_list` | sure | the garrison list screen of a base (source comment; lane CU's `base_list_draw`) |
| `fn_8000E210` | `map_base_menu_init` | sure | source comment |
| `fn_8000E5C8` | `map_menu_outline_init` | sure | source comment |
| `fn_8000E704` | `map_draw_info_box` | sure | info box of the hovered unit |
| `fn_8000EEA4` | `map_draw_unit_info` | sure | the unit info window |
| `fn_8000F748` | `map_unit_info_init` | sure | source comment |
| `fn_8000F808` | `map_draw_sel_panel` | sure | unit selection panel |
| `fn_8001068C` | `map_sel_panel_init` | sure | source comment |
| `fn_80010B28` | `map_draw_monster_status` | sure | monster status window |
| `fn_80011988` | `map_draw_marshal_status` | sure | marshal status window |
| `fn_8001236C` | `map_draw_base_status` | sure | base status window |
| `fn_80012AF4` | `map_draw_status_portraits` | sure | portraits of the status window |
| `fn_80013614` | `map_status_update` | sure | per-frame update of the status window |
| `fn_80013C84` | `map_status_init` | sure | source comment |
| `fn_800140D0` | `map_radar_update` | sure | the radar |
| `fn_80014950` | `map_radar_init` | sure | source comment |
| `fn_80014D94` | `map_draw_briefing` | sure | popup 0: conditions or rewards |
| `fn_80015464` | `map_draw_event_popup` | sure | popup 1: unit or base event |
| `fn_80015A24` | `map_draw_clock` | sure | dial, hands and time gauge |
| `fn_80015C20` | `map_clock_init` | sure | source comment |
| `fn_80015E98` | `map_draw_pointer_arrow` | sure | arrow marker of the pointer |
| `fn_80016058` | `map_pointer_update` | sure | moves the map pointer (port hooks it for the mouse) |
| `fn_800164C0` | `map_rings_init` | sure | ground ring of every unit and base |
| `fn_800166B8` | `map_pointer_init` | sure | source comment |
| `fn_800168E0` | `map_affinity_drift` | sure | moves the affinities of a unit's marshal and monsters toward each other |
| `fn_80016A48` | `map_army_rating` | sure | total rating / 10 of the player's living monsters |
| `fn_80016B04` | `map_cannon_update` | sure | cannons (facilities) firing at units in range (handbook 3.5 Cannons) |
| `fn_800170C0` | `map_draw_range_ring` | sure | range circle of a base |
| `fn_800174AC` | `map_hover_update` | sure | units and bases under the pointer |
| `fn_80017780` | `map_draw_marker` | sure | marker and text over a unit |
| `fn_800178B8` | `map_base_event` | sure | event at a base, prize payout |
| `fn_80017A6C` | `map_unit_enter_base` | sure | garrisons a unit |
| `fn_80017B94` | `map_unit_arrive` | sure | arrival at the target base (game-structs `Map_UnitArrive`) |
| `fn_80018070` | `map_unit_check_contact` | sure | player unit touching an enemy stages an engagement |
| `fn_80018318` | `map_units_move` | sure | per-frame movement of every unit |
| `fn_80018F50` | `map_enemy_ai` | sure | the AI of the enemy units |
| `fn_80019638` | `map_unit_leave_base` | sure | sends a unit out of its base |
| `fn_80019AAC` | `map_send_queue` | sure | sends the queued units |
| `fn_80019C14` | `map_send_unit` | sure | sends a unit to the pointer |
| `fn_80019CE0` | `map_units_upkeep` | sure | respawn, healing in bases, move-wait |
| `fn_8001A27C` | `map_spawn_units` | sure | builds units and bases (game-structs `Map_SpawnUnits`) |
| `fn_8001AAF0` | `map_build_bases` | sure | the eight base records (game-structs `Map_BuildNodes`) |
| `fn_8001AE84` | `map_on_script_loaded` | sure | start callback of the mission script read |
| `fn_8001B0B4` | `map_draw_menu_panels` | sure | the two menu panels of the unit info window |
| `fn_8001B638` | `map_menu_panel_set_row` | sure | source comment |
| `fn_8001B6FC` | `map_menu_panel_clear` | sure | source comment |
| `fn_8001B768` | `map_terrain_at` | sure | terrain id and ground height at a position |
| `fn_8001B8FC` | `map_terrain_spark_kind` | sure | terrain id to spark/effect kind |
| `fn_8001B968` | `map_env_unpack` | sure | unpacks the stage environment keys |
| `fn_8001BB30` | `map_fog_update` | sure | fog with the clock |
| `fn_8001BE54` | `map_lights_update` | sure | lights with the clock |
| `fn_8001C464` | `map_lights_init` | sure | picks each light's key by the hour and sets it at once (enter) |
| `fn_8001C74C` | `map_cam_update` | sure | map camera (game-structs `Map_UpdateCamera`) |
| `fn_8001C97C` | `map_cam_cycle` | sure | camera cycles through the units (next/previous, 30-frame timer) and follows |
| `fn_8001CFEC` | `map_input` | sure | the map input and menu machine (Konami code included) |
| `fn_800205C4` | `map_script_call` | sure | call/return of the interpreter |
| `fn_8002066C` | `map_script_step` | sure | the mission script interpreter (handbook 3.3) |
| `fn_80024008` | `map_clock_tick` | sure | adds 2 seconds per tick (game-structs `Map_AdvanceClock`) |
| `fn_800240F0` | `map_exit` | sure | scene 6 exit hook (empty) |
| `fn_800240F4` | `map_update` | sure | scene 6 update hook |
| `fn_8002478C` | `map_draw_hud` | sure | scene 6 HUD hook |
| `fn_80025174` | `map_draw_3d` | sure | scene 6 3D hook |
| `fn_80025724` | `map_enter` | sure | scene 6 enter hook |

## 2. Struct fields

Only fields whose use is shown by the code (their header comments, the handbook or the functions above); the other placeholder fields (about 220 `unk*` without a comment, and every `pad*`) stay as they are. Renaming a field touches the decomp sources, the port and possibly the toolkit's descriptors (`dat_macros.h` users); `MonsterDef`/`MonsterRoster`/`GameData` fields are also data-mod member names of the PC port (`port/docs/mods.md`), so keep the old names as aliases there or rename both sides together.

| struct | offset | old | proposed | confidence | reason |
|---|---|---|---|---|---|
| `MonsterDef` (`card.h`) | 0x00 | `unk0_hi` | `class_id` | sure | the monster class tested by killer abilities and class-bound cards (handbook 4.2) |
| `MonsterDef` | 0x04 | `unk4` | `luck` | sure | copied to `MonsterStats.unk3`; critical-hit and dodge chance (handbook 4.2) |
| `MonsterDef` | 0x05 | `unk5` | `initiative` | sure | the roster's initiative base (`MonsterRoster.unk2`, lower acts first) |
| `MonsterDef` | 0x0A | `unkA` | `book_order` | sure | card-menu book order (sort key 0, `cmenu_cmp_book`) |
| `MonsterDef` | 0x0B | `unkB` | `alpha_order` | sure | alphabetical order (sort key 1, `cmenu_cmp_alpha`) |
| `MonsterRoster` | 0x00 | `flag7` | `owned` | sure | set by `monster_set_owned`, read by `monster_is_owned` |
| `MonsterRoster` | 0x00 | `flag6` | `seen` | sure | set by `monster_set_seen` and with owned, read by `monster_is_seen` |
| `MonsterRoster` | 0x02 | `unk2` | `initiative` | sure | from `MonsterDef.unk5`, the turn-order base |
| `MonsterStats` (`marshal.h`) | 0x03 | `unk3` | `luck` | sure | 0..99, critical-hit and dodge chance (handbook 3.6, 4.2) |
| `MonsterStats` | 0x04 | `unk4` | `initiative` | sure | 1..255, the turn-order value (`battle_queue_build`), lowered by matching-terrain traits, flee chance |
| `MissionDef` (`marshal.h`) | 0x01 | `unk1` | `deploy_max` | sure | `mission_get_deploy_max` (handbook 4.5) |
| `MissionDef` | 0x02 | `unk2` | `allowed` | sure | `mission_get_allowed_mask` (handbook 4.5) |
| `MissionDef` | 0x04 | `unk4` | `required` | sure | `mission_get_required_mask` (handbook 4.5) |
| `BattleSide` (`battle.h`) | 0x104 | `unk104` | `score` | sure | saturating score (`battle_add_score`) |
| `BattleSide` | 0x108 | `unk108` | `score_shown` | sure | counts up to `score` (`battle_score_display_update`) |
| `BattleSide` | 0x110 | `flag_b0` | `cpu` | sure | computer control (`battle_side_set_cpu`, the debug menu and the attract demo set it) |
| `BattleState` | 0x3F4 | `unk3F4` | `unk3F4` | ? | keep: one word with several jobs (the open command window's side, a target mask in `battle_turn_step`, the flee chance accumulator of handbook 3.6); split or name after the uses are separated |
| `BattleState` | 0x410 | `unk410` | `marker_fade` | sure | marker fade level 0..0x80 |
| `BattleState` | 0x415 | `unk415` | `winner` | sure | 0/1 winning side, 2 none (`battle_get_winner`) |
| `GameData` (`save.h`) | 0x25B | `unk25B` | `unk25B` | ? | keep: only `game_set_unk25B`/`game_get_unk25B` and region A's `mode_type` read it; meaning not proven |
| `MapScene` (`map.h`) | 0x024 | `unk24` | `stage_id` | sure | `mission_get_stage()` at enter (`map_enter`) |
| `MapScene` | 0x036 | `unk36[7]` | `facility_price` | sure | the seven facility prices from the script header, x10 (`map_facility_affordable`) |
| `MapScene` | 0x5F0 | `unk5F0` | `radar_flags` | sure | flags of the radar widget |
| `MapScene` | 0x1088 | `unk1088` | `script_flags` | ? | bit 0 cleared at every interpreter step |
| `MapUnit` (`map.h`) | 0x008 | `unk8` | `respawn_timer` | sure | 0x2328 stored at elimination, counted down by `map_units_upkeep` before the unit reappears (handbook 3.5 Garrison upkeep) |
| `MapUnit` | 0x01A | `unk1A` | `terrain` | sure | `map_terrain_at` result at the unit's position |
| `CardMenu` (`unit_800C204C.h`) | 0x134C | `unk134C[11]` | `round_points` | sure | ranking: points per round and the total |
| `CardMenu` | 0x1432 | `unk1432` | `formations_present` | sure | bit set of formations that exist |
| `CardMenu` | 0x1434 | `unk1434` | `formations_fielded` | sure | the ones already fielded |
| `CardMenu` | 0x1436 | `unk1436` | `formations_picked` | sure | the ones picked (`cmenu_deploy_selected`) |
| `CardMenu` | 0x1438 | `unk1438` | `cam_pitch` | ? | handbook 3.8 says pitch (up to 0x3900); the header comment says "yaw / pitch" for the pair: check `cmenu_update_camera` |
| `CardMenu` | 0x143C | `unk143C` | `cam_yaw` | ? | handbook 3.8 (turned by the C stick) |
| `CardMenu` | 0x1443 | `unk1443` | `detail_page` | sure | detail window page 0..2 |
| `CardMenu` | 0x1446 | `unk1446[3]` | `sort_key` | sure | the selected sort keys (handbook 3.8) |
| `CardMenu` | 0x1449 | `unk1449` | `grid_top` | sure | first visible grid row |
| `CardMenu` | 0x144A | `unk144A` | `grid_col` | sure | grid cursor column |
| `CardMenu` | 0x144B | `unk144B` | `grid_row` | sure | grid cursor row |
| `CardMenu` | 0x144C | `unk144C` | `skill_slot` | sure | selected skill slot of the monster |
| `CardMenu` | 0x144D | `unk144D` | `info_fade` | sure | fade of the marker window |
| `CardMenu` | 0x144E | `unk144E` | `skill_top` | sure | first visible skill card |
| `CardMenu` | 0x1450 | `unk1450` | `skill_row` | sure | skill list cursor row |
| `CardMenu` | 0x1451 | `unk1451` | `page_fade` | sure | page transition 0..0x80 |
| `CardMenu` | 0x1452 | `unk1452` | `summary_fade` | sure | formation summary fade |
| `CardMenu` | 0x1453 | `unk1453` | `glow` | sure | glow phase of the selected monster |
| `CardMenu` | 0x1454 | `unk1454` | `glow_step` | sure | its signed step |
| `CardMenu` | 0x1456 | `unk1456` | `deploy_max` | sure | how many formations the mission fields |
| `CardMenu` | 0x1457 | `unk1457` | `rounds_played` | sure | ranking mode battles played |
| `CardMenu` | 0x1458 | `unk1458` | `rank_place` | sure | ranking place won, 0xFF none |
| `TitleState` (`unit_800CCF1C.h`) | 0x14 | `unk14` | `pad14` | sure | cleared on entering, never read: a dead store, name it as padding-like |

## 3. Data labels

Data labels that game and sound-driver code uses, with a clear meaning. The labels of the title, event-script, movie and card-menu units are in their function tables above. Region A's and the sound driver's main state objects already have source names through `#define`s in their headers (`g_map` = `lbl_8018E280`, `g_map_units` = `lbl_80190DA8`, ..., `g_sd` = `lbl_801D1704`): applying them in `symbols.txt` lets the `#define`s go. The 50 per-scene offset tables of `model.c` (`lbl_8018B00C`..`lbl_8018C070`, members of `g_arena_scene_offsets`/`g_stage_scene_offsets`) and the 60 skill-name strings of `card_tables.c` (`lbl_80178D08`..`lbl_8017907D`) are left unnamed: they are only reached through their pointer tables, and per-entry names would add nothing.

| old | proposed | confidence | reason |
|---|---|---|---|
| `lbl_801BCA80` | `g_game` | sure | `GameData` (every `card_data.c` accessor) |
| `lbl_80175540` | `monster_defs` | sure | `MonsterDef[0xBB]` (handbook 4.2) |
| `lbl_80177F9E` | `marshal_defs` | sure | `MarshalDef[0x39]` |
| `lbl_801788BE` | `skill_defs` | sure | `SkillDef[0x3D]` |
| `lbl_801781D8` | `exp_table` | sure | 100 exp thresholds per level |
| `lbl_801782A0` | `monster_growth` | sure | 12 x 20 x 5 growth table |
| `lbl_80178750` | `marshal_growth` | sure | 10 x 3 marshal growth periods |
| `lbl_8017876E` | `affinity_bonus` | sure | 3 x 11 x 5 affinity bonus tables (`stats_compute`) |
| `lbl_801788B8` | `affinity_thresholds` | sure | the six distance thresholds `stats_compute` compares against (the port's data-mod table of the same name) |
| `lbl_80179092` | `monster_card_numbers` | sure | card number per monster (`monster_card_number`) |
| `lbl_8015B230` | `arena_defs` | sure | `ArenaDef[0x14]` |
| `lbl_80167170` | `stage_table` | sure | `StageTable` |
| `lbl_8015AFFC` | `mission_counts` | sure | missions per story |
| `lbl_8018C380` | `mission_defs` | sure | `MissionDef` pointer table per story |
| `lbl_8015B000` | `start_units` | sure | each story's ten start units |
| `lbl_8015AE80` | `debug_duels` | sure | `BattleSetup[2][10]` of the debug menu |
| `lbl_80178C14` | `skill_dev_names` | sure | 61 internal skill names nothing reads (handbook 4.4) |
| `lbl_800ECAA0` | `text_msg_index` | sure | start index of every message (handbook 2.6) |
| `lbl_800F157C` | `text_bank` | sure | the `u16` message blob |
| `lbl_80148EBC` | `font_image` | sure | the font registered by `text_register_font` (the symbol's 0x10 size is too small: the font is 0x10084 bytes) |
| `lbl_80179280` | `math_sin_table` | sure | 1,026 floats of the table sine (`math_sin`) |
| `lbl_8018C340` | `light_shadow_blur_passes` | sure | `light_set_shadow_blur_passes` |
| `lbl_8018C344` | `light_shadow_blur` | sure | `light_set_shadow_blur` |
| `lbl_801BC6B8` | `light_shadow_cull_dist` | sure | `light_set_shadow_cull_dist` |
| `lbl_801BC6BC` | `light_shadow_result` | sure | what the pre-pass drew (`light_shadow_drawn`) |
| `lbl_8018C338` | `gxcache_line_offs` | ? | last line-width offset of `gxcache_line_width` |
| `lbl_8018C339` | `gxcache_point_offs` | ? | last point-size offset of `gxcache_point_size` |
| `lbl_801BF3E8` | `ui_boxes` | sure | `SelRectState` of the dashed-box queue |
| `lbl_801BF6F0` | `battle_menu_codes` | ? | glyph buffers of the command menu's skill rows (`battle_menu_row_build`) |
| `lbl_8018E280` | `g_map` | sure | `MapScene` (`#define` in `unit_800060C8.h`) |
| `lbl_80190DA8` | `g_map_units` | sure | `#define` |
| `lbl_801958A8` | `g_map_nodes` | sure | `#define` |
| `lbl_80195A48` | `g_map_fog` | sure | `#define` |
| `lbl_80195A80` | `g_map_fog_keys` | sure | `#define` |
| `lbl_80195AE0` | `g_map_lights` | sure | `#define` |
| `lbl_80195BE8` | `g_map_light_descs` | sure | `#define` |
| `lbl_80195C0C` | `g_map_light_keys` | sure | `#define` |
| `lbl_80195D2C` | `g_map_camera` | sure | `#define` |
| `lbl_80195DB0` | `g_map_pad` | sure | `#define` |
| `lbl_80190CF4` | `map_menu_panels` | sure | the two `HudPanel`s the unit info window flips between |
| `lbl_80190DA4` | `map_menu_panel_cur` | sure | index of the shown panel |
| `lbl_80181540` | `map_stage_nodes` | sure | `MapStageNode[25][8]` stage geometry (`map_build_bases`) |
| `lbl_801821C0` | `map_radar_blink` | sure | alpha of the blinking radar dot, stepped 0x20..0x80 |
| `lbl_80182328` | `hud_marshal_blink` | ? | blink alpha of a marker in `hud_draw_unit_marshal`, timed by `lbl_80195DC0` |
| `lbl_80182329` | `hud_monster_blink` | ? | the same in `hud_draw_unit_monster`, timed by `lbl_80195DC4` |
| `lbl_80195DC0` | `hud_marshal_blink_timer` | ? | frame counter of the blink |
| `lbl_80195DC4` | `hud_monster_blink_timer` | ? | frame counter of the blink |
| `lbl_801D1704` | `g_sd` | sure | pointer to the driver state (`#define` in `driver_state.h`) |
| `lbl_80251760` | `sd_state` | sure | the 0x32A28-byte `SndState` |
| `lbl_801D1700` | `g_sd_stream_buf` | sure | pointer into the DVD read buffer (proposed in the source comment) |
| `lbl_801D1720` | `sd_dvd_buf` | sure | the 0x80040-byte DVD read buffer |
| `lbl_801D15A0` | `sd_str_header` | sure | the `str.pac` header (0x160 bytes) |
| `lbl_802841A0` | `sd_grp_header` | sure | the `grp.pac` header (offset table) |
| `lbl_801D1550` | `sd_load_state` | sure | `SndLoadState snd_load` (source name) |
| `lbl_8018D040` | `sd_volume_table` | sure | the 128-entry volume curve (`sd_volume_curve`) |
| `lbl_8018E118` | `sd_event_scripts` | sure | sound-event script per id (handbook 6.3) |
| `lbl_8018E230` | `sd_reverb_presets` | sure | `SndReverbPreset[2]` |
| `lbl_8018E260` | `sd_seq_0` | sure | the one timed sequence's data |
| `lbl_8018E268` | `sd_seq_empty` | ? | an empty sequence list |
| `lbl_8018E26C` | `sd_seq_by_cmd` | sure | sequence table by command (source comment) |
| `lbl_8018E270` | `sd_seq_by_id` | sure | sequence table by sequence id |
| `lbl_8018D168` | `sd_evt_empty` | sure | the empty sound-event script (just -1), used by the unused ids |
| `lbl_8018D16C` | `sd_evt_1000` | sure | sound-event script of id 0x1000 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D188` | `sd_evt_1036` | sure | sound-event script of id 0x1036 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D1A4` | `sd_evt_1037` | sure | sound-event script of id 0x1037 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D1C0` | `sd_evt_1044` | sure | sound-event script of id 0x1044 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D1F4` | `sd_evt_1038` | sure | sound-event script of id 0x1038 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D210` | `sd_evt_1039` | sure | sound-event script of id 0x1039 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D22C` | `sd_evt_103B` | sure | sound-event script of id 0x103B (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D248` | `sd_evt_103C` | sure | sound-event script of id 0x103C (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D264` | `sd_evt_1009` | sure | sound-event script of id 0x1009 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D280` | `sd_evt_100A` | sure | sound-event script of id 0x100A (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D29C` | `sd_evt_103A` | sure | sound-event script of id 0x103A (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D2B8` | `sd_evt_1041` | sure | sound-event script of id 0x1041 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D2D4` | `sd_evt_100C` | sure | sound-event script of id 0x100C (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D308` | `sd_evt_100D` | sure | sound-event script of id 0x100D (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D33C` | `sd_evt_103D` | sure | sound-event script of id 0x103D (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D380` | `sd_evt_1001` | sure | sound-event script of id 0x1001 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D3C4` | `sd_evt_103E` | sure | sound-event script of id 0x103E (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D3E0` | `sd_evt_1002` | sure | sound-event script of id 0x1002 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D424` | `sd_evt_1003` | sure | sound-event script of id 0x1003 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D468` | `sd_evt_1004` | sure | sound-event script of id 0x1004 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D4AC` | `sd_evt_1005` | sure | sound-event script of id 0x1005 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D4F0` | `sd_evt_1006` | sure | sound-event script of id 0x1006 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D534` | `sd_evt_1007` | sure | sound-event script of id 0x1007 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D578` | `sd_evt_1008` | sure | sound-event script of id 0x1008 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D5BC` | `sd_evt_1034` | sure | sound-event script of id 0x1034 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D600` | `sd_evt_1035` | sure | sound-event script of id 0x1035 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D644` | `sd_evt_1040` | sure | sound-event script of id 0x1040 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D688` | `sd_evt_1042` | sure | sound-event script of id 0x1042 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D6CC` | `sd_evt_1043` | sure | sound-event script of id 0x1043 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D710` | `sd_evt_100E` | sure | sound-event script of id 0x100E (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D79C` | `sd_evt_100F` | sure | sound-event script of id 0x100F (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D828` | `sd_evt_1010` | sure | sound-event script of id 0x1010 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D8B4` | `sd_evt_1011` | sure | sound-event script of id 0x1011 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D940` | `sd_evt_1012` | sure | sound-event script of id 0x1012 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018D9BC` | `sd_evt_1013` | sure | sound-event script of id 0x1013 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DA38` | `sd_evt_1014` | sure | sound-event script of id 0x1014 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DAB4` | `sd_evt_1015` | sure | sound-event script of id 0x1015 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DB30` | `sd_evt_1016` | sure | sound-event script of id 0x1016 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DB74` | `sd_evt_1018` | sure | sound-event script of id 0x1018 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DBB8` | `sd_evt_1019` | sure | sound-event script of id 0x1019 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DBFC` | `sd_evt_101A` | sure | sound-event script of id 0x101A (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DC88` | `sd_evt_101B` | sure | sound-event script of id 0x101B (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DD14` | `sd_evt_1020` | sure | sound-event script of id 0x1020 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DD58` | `sd_evt_1022` | sure | sound-event script of id 0x1022 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DD9C` | `sd_evt_1023` | sure | sound-event script of id 0x1023 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DE28` | `sd_evt_1024` | sure | sound-event script of id 0x1024 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DEB4` | `sd_evt_1029` | sure | sound-event script of id 0x1029 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DEF8` | `sd_evt_102B` | sure | sound-event script of id 0x102B (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DF3C` | `sd_evt_102E` | sure | sound-event script of id 0x102E (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DF80` | `sd_evt_102F` | sure | sound-event script of id 0x102F (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018DFC4` | `sd_evt_1030` | sure | sound-event script of id 0x1030 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018E008` | `sd_evt_1031` | sure | sound-event script of id 0x1031 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018E04C` | `sd_evt_1032` | sure | sound-event script of id 0x1032 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018E090` | `sd_evt_1033` | sure | sound-event script of id 0x1033 (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |
| `lbl_8018E0D4` | `sd_evt_103F` | sure | sound-event script of id 0x103F (`lbl_8018E118[id & 0xFFF]`, labels.toml `sound_event`) |

