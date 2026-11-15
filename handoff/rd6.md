# RD6 hand-off (battle.c readability)

Done: every battle phase named (`BATTLE_PHASE_*`, battle_types.h), the per-phase fields renamed
(`unk3F4/unk3F8/unk3FC` -> `phase_scratch/phase_arg/phase_mode`), target filter flags (`BATTLE_FILTER_*`),
arena ids (`ARENA_SEA_SHORE`, `ARENA_GOD_*`, scene_def.h), sound cue values (`SND_CUE_*`, sound_if.h),
scene ids (`SCENE_TITLE`, `SCENE_CARD_MENU_B` from game.h), names on the combination tables, three locals in
`battle_turn_step` (`ally`, `user_slot`, `target_bit`).

Left:
- The port uses the renamed fields (`port_autoplay.c`, `port_loop.c`, `port_mouse_ui.c`, per docs/proposed-names.md):
  rename them there when the port bumps its pin. That doc's 2026-10-29 ruling ("stay unk*") is now outdated.
- Comments in battle.c still quote phase numbers (0x7E, 0x10-0x12 and others); they could say the names.
- Raw values not named: `battle_note_event` kinds (0, 1, 0xA, value + 7), `battle_popup_spawn` kinds (0 MISS,
  1 GUARD, 2 fled, 3 wait), `banner` kinds 0..3, `model_play_set` animation ids (1, 3), battle_start_music's
  marshal ids (0x11, 0x14, 0x1B, 0x1C, 0x1D, 0x2F, 0x30, 0x38: names unknown to me) and BGM cue ids,
  `battle_menu_row_build` row numbers 0..3, God ids 0xA1-0xA3 (comment only), the summon cut-scene base 0x055D4A80.
- Locals `t`, `v`, `all` in `battle_turn_step` do several jobs each; left as they are.
- Fields left `unk`: `BattleSide.unkD7` (unused in battle.c), `BattleSide.unk10C` (only cleared at init),
  `BattleState.unk3B2`, `unk41D`, `BattleSide.unk111` (padding or never read).
