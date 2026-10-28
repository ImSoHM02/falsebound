# Game structures: type recovery notes

Recovered from the game's own code (m2c output, disassembly and automated
pointer-taint tracing across all 1,112 game functions of regions A and D). The
headers are in `include/game/`:

| Header | Contents |
|---|---|
| `game.h` | scene ids, `GameSysState`, frame timing, pad query kinds |
| `card.h` | `MonsterDef`, `MarshalDef`, `SkillDef`, `MonsterRoster` (static tables and the per-player roster) |
| `marshal.h` | `MarshalRec`, `Formation`, `MonsterStats`, `ArmySlot`, `UnitSetup`, `MissionDef` |
| `save.h` | `GameData` (progress/save state), `RankEntry`, memory card file layout and checksum, `SaveCtx` |
| `map_types.h` | `MapScene`, `MapUnit`, `MapNode`, `MapCamera` (the real-time map) |
| `battle_types.h` | `BattleState`, `BattleSide`, `BattleMonster`, `BattlePopup` |
| `model.h` | `ModelSlot`, `CamSlot` (HSD usage) |
| `scene_def.h` | `ModelPlacement`, `SceneLight`, `SceneEnv`, `StageDef`, `StageTable`, `ArenaDef` (the static stage and arena tables, typed in `card_tables.c`) |
| `hud_types.h` | `Sprite2D` and the HUD coordinate space |

All headers compile with the game flags (GC/1.3.2, `cflags_game`); every size
and the offsets that matter are checked by `GAME_STATIC_ASSERT`. No table
contents are recorded anywhere, only layouts.

Confidence legend: **high** = offsets and widths seen in several independent
functions and cross-checked (sizes also match symbol sizes or array bounds);
**medium** = layout certain, meaning inferred from one or two users;
**low** = offsets only. Field names are inferred, so treat them as proposals;
the offsets are the fact.

Method in one paragraph: m2c on every game function (with jump tables patched
in), then a forward register-taint scanner over the disassembly that follows a
pointer from where it is produced (global base, array index, getter return
value, function parameter) and records every load/store offset and width,
including through calls. Each header struct was then re-validated against the
observed accesses (0 mismatches for `GameSysState`, `MonsterRoster`,
`ArmySlot`, `GameData` head, `MapUnit`, `MapScene` head). The FKSE save editor
was not consulted (no public description could be found); all save meanings
come from the code.

## 1. Where things are

Game code is two blocks, the data is in `.rodata`, `.data` and `.bss` only
(`-sdata 0 -sdata2 0`).

| Range | Role |
|---|---|
| `0x80005BA0` `main` | main loop |
| `0x800060C8`-`0x8002D650` | map scene (real-time map): update `0x800240F4`, HUD pass `0x8002478C`, 3D pass `0x80025174`, enter `0x80025724` |
| `0x8002D658`-`0x8002F1CC` | small helpers (bit test `0x8002D658`, vector/anim helpers `0x8002CBC8..0x8002D298`, arena accessors `0x8002B7EC..0x8002B888`) |
| `0x8002D674`-`0x80030000` | mission hub scene (scene 5): update `0x8002F200`, HUD `0x8002F4F4`, enter `0x8002FDAC` |
| `0x8008F5A8`-`0x80092A00` | system: init/shutdown, memory wrappers, async file loader (`0x80091BF4..0x80092A00`), text (`0x800910E0..0x80091A84`) |
| `0x80092A08`-`0x80093064` | pad wrappers |
| `0x80093064`-`0x80094AD8` | camera slots, CObj wrappers |
| `0x80094AD8`-`0x80094F68` | fade / screen overlay (`0x801BA990`) |
| `0x80094F68`-`0x8009BFD0` | model slot manager (HSD JObj/CObj/archive, anim, visibility, loading) |
| `0x8009C110`-`0x8009EEB4` | scene state machine, frame wait, system state accessors |
| `0x8009F10C`-`0x800A2BA8` | 2D render layer: GX state shadow, draw primitives, matrices |
| `0x800A2BA8`-`0x800A4F40` | particles init, render-to-texture pre-pass (`0x800A2C40`), lights, fog, shadow |
| `0x800A4F74`-`0x800A8428` | `GameData` API: ranking, roster, marshals, formations, army slots, stats, mission setup |
| `0x800A86C4`-`0x800A9830` | relocatable module (REL) loader, state at `0x801BF220` |
| `0x800A99F4`-`0x800AC6F8` | HUD helpers: sin table, text, sprites, numbers |
| `0x800ACDB8`-`0x800C1D08` | battle scene (scenes 3 and 0), state at `0x801BF7E0` |
| `0x800C1D08`-`0x800C243C` | battle enter `0x800C1D08`, scene exit `0x800C0590` |
| `0x800C243C`-`0x800CA068` | monster/card list menu (scenes 1 and 2), state at `0x801BFC00`, update `0x800C8664` |
| `0x800CA3C4`-`0x800CAF74` | sound wrappers around the C++ driver (`0x801C1060`, 0x10018 bytes) |
| `0x800CAF74`-`0x800CC82C` | movie (THP) player and DVD streaming (scene 10) |
| `0x800CCF1C`-`0x800CFC70` | title menu (scene 8), update `0x800CE854`, enter `0x800CFD84` |
| `0x800CFFBC`-`0x800D37B0` | message/overlay window state (`0x801D10B8`) |
| `0x800D380C`-`0x800D7BBC` | memory card save/load (UI `0x800D3834`, file `0x800D41C4`/`0x800D4FE4`, flows `0x800D5B54`, `0x800D68E8`, `0x800D6FD8`) |

The effect code is not in the DOL: `effect/B_MODULE.MRG` and `effect/Z_MODULE.MRG`
hold relocatable modules that `0x800A90AC` loads with `OSLink` (format string
`%s%c%03d.rel`, module slots of 0x8000 bytes at arena + 0xC8000 + idx * 0x8000; see `docs/rel-modules.md`). The recon note
"no REL modules" refers to separate `.rel` files only.

## 2. Boot, main loop and timing

`main` (0x80005BA0) calls `Game_Init` (`fn_8008F5FC`, which ends by switching to
scene 8, the title) and then loops forever. One iteration is one displayed
frame:

```
loop:
  disc   = disc_status_map()           // DVDGetDriveStatus mapped: -1 ok, 1 busy ok, 0 fatal, 2..6 errors
  paused = SYSFLAG_PAUSED bit
  vi0    = VIGetRetraceCount()
  reset  = game_pad_update()           // polls the pads (HSD_PadRenewStatus) and returns the reset switch
  if reset and not save_busy: shut down (game_shutdown) and OSResetSystem
  if disc error:   draw the disc error screen (disc_error_draw) and skip game logic
  elif paused:     draw pause overlay (pause_overlay_draw), START unpauses
  else:
      Scene_Update   scene_update        // one logic tick (guarded by cam_select(0))
      HSD_StartRender via frame_begin   // also runs the render-to-texture pre-pass light_shadow_prepass
      3D pass:  cam_update_model_cam (camera anim), Scene_Draw3D scene_draw_3d, scene_draw_3d_hudcam
      HUD pass: Scene_Draw2D scene_draw_hud (+ debug overlay)
  frame_end_hsd / frame_end_xfb        // end of frame, XFB copy and flip
  elapsed = vi_wait_frame(vi0)       // VIWaitForRetrace until >= min_retraces since vi0
  sys_frame_retraces_set(lockstep ? 0 : elapsed)              // frame_retraces = max(arg, min_retraces); lockstep is on from frame 2, so always 2
  sys_lockstep_set(sys_flag80_get())                       // lockstep = flag 0x80 (set at boot)
  frame_count++                                    // sys_frame_count_inc
```

Timing variables, all in `GameSysState` at `0x801BBC70`:

| Field | Offset | Meaning |
|---|---|---|
| `min_retraces` | `+0xBF` | retraces per frame, initialised to 2, so logic and rendering run at 30 Hz (a 60 Hz VI) |
| `frame_retraces` | `+0xC0` | retraces the previous frame took (>= `min_retraces`); read by `0x8009360C` (camera animation rate), `0x800939B8`, `0x80094D1C` (fade) and `0x800986C0` (model animation rate) |
| `frame_count` | `+0x04` | incremented once per iteration, used for blinking and timeouts |
| `flags & SYSFLAG_LOCKSTEP` | `+0xC5` bit 6 | wait until the elapsed retrace count is a multiple of `min_retraces` |

`vi_retrace_callback` is the VI post-retrace callback: it stores the retrace count at
`+0x00`, then advances both RNGs (`HSD_Rand` and libc `rand`) once per vertical
retrace, so random outcomes depend on wall-clock retrace counts, not on logic
ticks. A deterministic port has to either reproduce this or replace it
consciously.

Decoupling update from render (for uncapped FPS):

* The logic tick is `scene_update` (scene update) once per frame. It runs
  before the render passes and is not interleaved with drawing.
* The HUD pass (`scene_draw_hud` -> `map_draw_hud` for the map) is **not** pure
  drawing: it advances the map game clock (`map_clock_tick`) and several HUD state
  machines. The 3D pass (`map_draw_3d`) and `cam_update_model_cam` also mutate state
  (camera anim). So rendering extra frames needs those parts split or guarded.
* Game logic counts frames (u8/u16 timers, `frame_count`), so a fixed 30 Hz
  tick is the right unit. Model/camera animations are the exception: they advance
  by `frame_retraces` HSD frames per tick, i.e. 60 Hz animation time; an
  interpolating renderer should blend `ModelSlot` transforms (`pos/rot/scale`)
  and the HSD animation frame, not re-run logic.

### Confirmed by the matched `unit_8009C110.c` (2026-10-05)

* **`frame_retraces` is effectively constant.** `sys_core_init` boots with `flag 0x80 = 1`, `lockstep = 0`, `step = 1`; every frame ends with `sys_lockstep_set(sys_flag80_get())`, so lockstep is on from the second frame and `frame_retraces` is always `min_retraces` (2), even when a frame really took longer. A slow frame slows the game down instead of raising dt. A fixed 30 Hz tick with dt = 2 retraces is therefore faithful. Consumers: `cam_update_model_cam`, `cam_fx_update` (camera), `model_tick_anim` (model animation), `fade_update_slot` (fade).
* **The wait** `vi_wait_frame`: `VIWaitForRetrace` until `elapsed >= min_retraces` and, under lockstep, `elapsed % min_retraces == 0` (a 3-retrace frame waits for 4). It is the only frame limiter; the port replaces it with its own pacing plus a 30 Hz tick accumulator.
* **The logic tick** is `scene_update` only: the scene fade state machine, `effect_module_mark_idle(-1, -1)`, the marshal/loader steps, then (if no fade overlay is running, `fade_is_active(1) == 0`) the scene's update handler (-2/-1 `scene_neg_update`, 1/2 `cmenu_update`, 3 `battle_update`, 5 `hub_update`, 6 `map_update`, 8 `title_update`, 10 movie), then `model_update` for every active model slot. Sound loading is polled from it (`snd_poll`).
* **Frame order in `main`:** tick; `frame_begin` (render-to-texture shadow pre-pass `light_shadow_prepass`, skipped when `evt_is_running()` and `evt_no_shadow()` are both non-zero, then `HSD_StartRender(0)`), so offscreen textures show the post-tick state; if camera 0 is valid: `cam_update_model_cam`, lights, OT 1, 3D pass `scene_draw_3d`, flush, OT 0, `scene_draw_3d_hudcam`, flush; if camera 1: HUD pass `scene_draw_hud`, debug rect, snapshot overlay, fade overlay `fade_draw`, fade text `fade_screen_text`, flush; snapshot capture when STEP or DISC_ERROR is set; `frame_end_hsd`, `frame_end_xfb`; wait. Pause and disc-error frames still run `frame_begin` and then draw over the snapshot quad.
* **Draw passes that mutate state** (must be split or guarded before extra render frames): (1) the map clock and HUD state machines in the HUD pass (`map_draw_hud`); (2) `cam_update_model_cam` camera animation before the 3D pass; (3) the screen fade timer in `fade_draw`; (4) model animation `model_tick_anim`, reached from the tick (`model_update`) and from the draw path (`model_draw_afterimages(-1)` via `model_draw` in `scene_draw_3d`); (5) the 3D pass animates placeholder wall quads for slots with model id 0x2710. `fade_level` changes only in the tick.
* **Scene fade:** `scene_switch` sets `fade_state = 2`, `fade_level = 0`, `fade_enabled` (scene 6, or scene 8 while sound group 0 is not loaded), `fade_color`. State 2 raises `fade_level` by 8 to 0x80 and waits for `started || frame_count >= 0x3C`, sound loads done (`snd_poll`) and the DVD loader idle (`dvd_any_pending() == 0`); state 1 lowers it by 8 to 0, then the scene update runs in the same tick. Scenes without `fade_enabled` pass both states in one tick once loads are done. While `fade_state != 0` the three draw passes draw nothing and the scene update does not run.
* **Scene dispatch:** ten compiler-generated jump tables (exit, exit sound, update, HUD, 3D, map unload, map register, enter, disc status, debug menu). Scenes: -2/-1 transition/debug, 0 debug battle, 1/2 card menu, 3 battle, 5 hub, 6 map, 8 title, 10 movie; 4, 7, 9 have no handlers. Requests (`scene_request_push` push, `scene_request_replace` replace, `scene_request_pop` pop) set `cur_scene = -2`, `next_scene`, `next_op` (+1/0/-1) and start a 0x3C-retrace fade; `scene_neg_update` (scene -2) calls `scene_switch(next_scene, next_op)` once loads are done.
* **RNG:** `vi_retrace_callback` (installed by `sys_core_init`) runs at 60 Hz wall-clock; a port that wants the same distribution calls it at a virtual 60 Hz.
* `GameSysState` flags at +0xC5 are bit-fields from the top: 0x80 unk80, 0x40 lockstep, 0x20 step, 0x10 disc_error, 0x08 paused, 0x04 fatal_error, 0x02 fade_enabled, 0x01 fade_color; `started` is bit 0x80 of +0xC6; +0xB0..+0xB7 is `u8 scene_stack_arg[8]` (all in `include/game/game.h`).

## 3. Scene system (confidence: high)

`GameSysState` holds a stack of 8 scene ids. `scene_switch` runs
the exit function of the old scene, `scene_reset_common` (resets all 40 model slots),
the enter function of the new one, then arms the fade state machine; the
scene's update only starts when the fade is done. Push/replace/pop requests
(`scene_request_push`, `scene_request_replace`, `scene_request_pop`) go through the transition scene
-2 (`scene_neg_update`), which calls `Scene_Switch` once files have finished loading.
`debug_var[i]` (+0x48) is both the debug menu value table and the argument
passed to scene `i` (for example `[6]` is the stage number of the map).

| Id | Name | enter (`scene_enter`) | update (`scene_update`) | 3D (`scene_draw_3d`) | HUD (`scene_draw_hud`) | exit (`scene_exit`) |
|---|---|---|---|---|---|---|
| -2 | `SCENE_TRANSITION` | | `scene_neg_update` | | | |
| -1 | `SCENE_DEBUG_MENU` | sets flag | `scene_neg_update` | | `dbg_menu_draw` | |
| 0 | `SCENE_BATTLE_DEBUG` | `battle_enter(0x11, var[0], story)` | none | none | text only | `battle_exit` |
| 1, 2 | `SCENE_CARD_MENU_A/B` | `cmenu_enter` | `cmenu_update` | `cmenu_draw_3d` | `cmenu_draw_hud` | `cmenu_exit` |
| 3 | `SCENE_BATTLE` | `battle_enter(0xC/0xD, var[3], story)` | `battle_update` | `battle_draw_3d` | `battle_popups_draw`, `battle_draw_hud` | `battle_exit` |
| 5 | `SCENE_HUB` | `hub_enter` | `hub_update` | `hub_draw_3d` (empty) | `hub_draw_hud` | `hub_exit` |
| 6 | `SCENE_MAP` | `map_stage_setup`, `map_enter` | `map_update` | `map_draw_3d` | `map_draw_hud` | `map_exit` (empty) |
| 8 | `SCENE_TITLE` | `title_enter` | `title_update` | `title_draw_3d` (empty) | `title_draw_hud` | `title_exit` |
| 10 | `SCENE_MOVIE` | opening movie init | `movie_update` | | `movie_draw` | `movie_shutdown` |

Transitions seen in the code: boot -> 8; 8 replaces with 5 or pushes 2; 5
replaces with 8, pushes 1 or pushes 6; 6 pushes 3 (battle) and pops; 3 pops.
Scene 0 has no update or draw handler (never usable, enter code only).

## 4. Structures

### 4.1 `GameSysState`, 0xC8 bytes, `0x801BBC70`, high

See `game.h`. Scene stack at +0xA8/+0xB0, depth +0xBC, pending switch
+0xB8..+0xBB, fade state +0xC1/+0xC4, flags +0xC5/+0xC6, save-in-progress
flag +0xC3 (blocks the soft reset in `main`). The 16 entry tables at +0x08,
+0x48, +0x88, +0x98 drive the editable debug menu (`scene_neg_update`); indices
11..15 are system debug options (11 = overlay level 0..6 drawn in `main`).
Users: `sys_scene_get`, `scene_update`, `scene_draw_hud`, `scene_draw_3d`, `scene_enter`,
`scene_switch`, `scene_request_pop`..`fade_screen_text`, `vi_wait_frame`..`scene_neg_update`,
`sys_core_init` (init).

### 4.2 `GameData`, 0x27A0 bytes, `0x801BCA80`, high

The progress state and the persistent save payload (bytes 0..0x114C).

| Offset | Size | Field |
|---|---|---|
| 0x000 | 0x50 | `RankEntry ranking[5]` (best teams, descending by score) |
| 0x050 | 0x200 | `u8 skill_cards[512]` owned skill/magic cards (SkillDef ids, 0xFF empty) |
| 0x250 | 4 | `gold` |
| 0x254 | 4 | `flags` (runtime bits, bit 1 replay, 0x400 script yielded) |
| 0x259/0x25A | 1+1 | sound settings (from the sound driver getters at init) |
| 0x25C | 1 | story clear bits (Yugi 1, Seto 2, Joey 4) |
| 0x25D | 1 | current story 0..2 |
| 0x25E | 1 | current mission within the story |
| 0x260 | 0x12EC | `PlayerData` |
| 0x154C | 0x124C | `OpponentData` |
| 0x2798 | 1+1 | battle terrain 0..7 and terrain bonus (set by the battle enter) |

`PlayerData`: `MonsterRoster roster[0xB1]` (0xDD4), `MarshalRec marshals[3][10]`
(per story, 0xF0), `Formation formation[10]` (0x28), `ArmySlot slot[8]`
(0x400). `OpponentData` is the same with a single marshal row.
Monster ids index the roster directly; ids 0xB4..0xB6 are aliases of
0xA1..0xA3 (`roster_get`), ids 0xB1..0xBA exist only in the static table.

Users: `rank_get`..`game_data_init` (all accessors, each range-checked),
`cmenu_update` (ranking insert), `save_write`/`save_read` (save/load),
`map_enter`, `battle_enter` (scene enter).

### 4.3 Roster and army structures (`card.h`, `marshal.h`), high

`MonsterRoster` (0x14): assigned formation 0..9 (10 = none, 6 bits) plus two flags (bit 6 "seen/owned"), `energy`
nibble, three affinity bytes, three u16 stats (`hp`, `atk`, `def` in
`MonsterStats` after bonuses), `exp` (level from `exp_to_level`, threshold table
`0x801781D8`, 100 u16), three equipped skills (`id`, `uses`). Created by
`roster_init_from_def` from `MonsterDef`, levelled by `roster_grow` (random growth per
level with `HSD_Rand`, growth table `0x801782A0` = 12 classes x 20 level
groups x 5 bytes).

`MarshalRec` (8): flags + deployed ArmySlot index (8 = none), three level-grown stats (nibbles 0..10),
three affinity bytes, exp. `Formation` (4): marshal type and three monster
ids; 10 per side.

`ArmySlot` (0x80, runtime, built by `army_slot_build`/`army_slot_refresh`): pointers to
`MarshalDef`/`MarshalRec`, `MarshalStats` (level, affinity, exp), three
`ArmySlotMonster` (0x24: `MonsterDef*`, `MonsterRoster*`, `MonsterStats`
(0x1A, computed by `stats_compute`: level, energy cap, movement kind and speed
class nibble, caps, hp/atk/def with terrain-trait and affinity bonuses,
current hp, power rating, three skill pairs), id) and `id = side << 4 | formation`.
Both scenes hold pointers into this array (`MapUnit.data`,
`BattleMonster.slot`), so HP and buffs persist across battles.

Affinity: the three affinity bytes of a monster and its marshal are compared
(difference bucketed by the u8[5] thresholds at `0x801788B8`, bonus tables at
`0x8017876E`, three 11x5 u16 tables) in `stats_compute`.

### 4.4 Static tables (`.rodata`), high for strides/counts

| Address | Count x size | Struct | Getter |
|---|---|---|---|
| `0x80175540` | 0xBB x 0x3A | `MonsterDef` (the USA monster/card table; presumably the one PAL cheat codes address near `0x80186280`) | `monster_def_get` |
| `0x80179092` | 0xBC x u16 | monster id -> card number (9999 = none), inverse `monster_from_card_number` | `monster_card_number` |
| `0x80177F9E` | 0x39 x 0xA | `MarshalDef` | `marshal_def_get` |
| `0x801788BE` | 0x3D x 0xE | `SkillDef` | `skill_def_get` |
| `0x801781D8` | 100 x u16 | exp thresholds per level | `exp_to_level`, `level_to_exp` |
| `0x801782A0` | 12 x 20 x 5 | monster growth | `roster_grow` |
| `0x80178750` | 10 x 3 | marshal growth periods | `marshal_grow` |
| `0x8017876E` | 3 x 11 x 5 x u16 | affinity bonus tables | `stats_compute` |
| `0x80159118`, `0x80159D4C`, `0x8015A8F4` | 22 / 21 / 10 x 0x8E | `MissionDef` per story (pointer table `0x8018C380`, counts `u8[3]` at `0x8015AFFC`) | `mission_get_stage` etc. |
| `0x8015B000` | 3 x 10 x 0x11 | player's starting `UnitSetup` per story | `game_data_init` |
| `0x80167170` | 0x1B x 0x7A0 + 3 x 0x750 | `StageTable` (27 `StageDef`, then three empty `BlankStageDef`) | `stage_def_get` |
| `0x8015B230` | 0x14 x 0x990 | `ArenaDef` | `arena_def_get` |
| `0x80181540` (.data) | 25 x 8 x 0x10 | per stage node geometry (x, y, z, radius, type) | `map_build_bases` |
| `0x800ECAA0` / `0x800F157C` | u32 index / u16 text | message offset table and text stream (`text_get_message(maxw, out, id)`) | |

Disc formats seen: `Model/MONSTER.MRG` is 187 records of 0x80000 bytes (record =
`monster_from_card_number(card number)`), loaded into slot buffers at arena+0x170000+(slot<<19)-0x8000;
`y/s/j%02d.lsc` mission scripts (`MissionScript`, exactly 0x4130 bytes): header with start
day/hour/minute at +2..+4 and end time +5..+7, eight 0x11-byte node records from +0x11,
sixteen 8-byte unit placements from +0xA8 (mode 0 garrisoned in a base, 1 on the map at an s16 position),
then 0x400 commands of 0x10 bytes from +0x130 run by the interpreter `map_script_step`
(opcode = byte 1 of a kind-0 command, opcodes 12-65; kind 0x4C is a block marker that sets the script mode, 0xFF a skip record that
ends a section; every opcode and operand in the handbook, game-engine.md 3.3).
The execution context is at `0x80195F7C` while the map runs (`MapScriptCtx`:
pc +0x08, current command +0x10, 16 flag bytes +0x1C).

### 4.5 Map scene (`map_types.h`), medium to high

One object at `0x8018E280` (to `0x80195DC8`, 0x7B48 bytes): flags, mode,
gold, game clock (`day/hour/minute/second` at +0x88, second += 2 per update so
30 updates are one game minute), selection (`sel_player/sel_enemy/sel_node`
+0x75..+0x77), engagement state machine (+0x98 and +0x9C..+0xAC), 25+ HUD
widgets (first word is a flag word with bit 0 = active; offsets +0x5F0,
+0x77C, +0x978, +0xA58, +0xC34, +0x1088, +0x1104.., +0x2A74 (two 0x58 gauges)),
then `MapUnit units[3][8]` at +0x2B28 (0x80190DA8), `MapNode nodes[8]` plus
mission layout at +0x7628 (0x801958A8), and the camera at +0x7AAC.

* `MapUnit` (0x320): groups 0/1 are player/enemy units, group 2 are bases.
  Position `x,y,z` +0x2C, radius +0x24, target +0x50, velocity +0x5C, home base
  +0x13, `data` (+0x0C) = `ArmySlot*` for units and `MapNode*` for bases.
  The region +0x68..+0x30F (lane SL296, 2026-10-28) is drawing state, every byte
  accounted for (all accesses are in `map.c`; `hud.c`, `battle.c` and the effect
  modules never touch it):

  | Offset | Field | What it is, who writes and reads it |
  |---|---|---|
  | +0x068..+0x0BB | `HudXform ring_xf` | matrix +0x68, scale +0x98, rot +0xA4, pos +0xB0. `map_draw_3d` resets it (frame 0) and every frame sets pos = the unit's position with y 0 (units and bases), then builds it; `unit_rings_draw` adds pos.x/z to the ring points and passes the matrix as the line strip's view. Scale and rot keep the reset values (1, 0). |
  | +0x0BC..+0x24B | `ring_flags` .. `ring[32]` | a `HudLineStrip` (0x190) written out as fields, as in `MapPointer`: flags, draw count, blend, width (0x24), `ring_pad[2]` (the strip's `padA`, never accessed), `ring_color` (by side), 32 ring points. Built by `map_rings_init` (and by `map_script_step` for a unit a script adds), drawn by `hud_draw_line_strip`. |
  | +0x24C, +0x250 | `ring_radius`, `ring_pulse` | radius of the ring points (`MapUnit.radius` at init); lift of the points above the ground (0.5). |
  | +0x254..+0x2A7 | `HudXform spark_xf` | units only: pos = the unit's position (y kept), built every frame by `map_draw_3d`; the matrix is the view `map_fx_update` passes to `hud_draw_sparks`. Scale (+0x284) and rot (+0x290) keep the reset values (the old `unk284`/`unk288`/`unk28C` cover scale, rot and pos). |
  | +0x2A8..+0x2AA | `pad2A8[3]` | never accessed (padding before the byte). |
  | +0x2AB | `spark_alpha` | alpha of the unit's spark emitter, stepped by `map_fx_update` (the grid id under the unit, `terrain` +0x1A, picks emitter a for 5, b for 2 and 3, c for 1, none otherwise). |
  | +0x2AC..+0x2FF | `HudXform dust_xf` | units only: scale (+0x2DC, the old `dust_scale[3]`) is held at 0.2 while the unit has a target (flag bit 1) and grows toward 3.0 by 0.2 a frame after it stops (`map_fx_update`); rot (+0x2E8) stays 0; pos (+0x2F4, the old `head`) is the model centre from `model_get_center`, also the point of the HUD markers (`map_draw_marker`) and of the camera cycle (`cam_track`); the matrix is the view of `hud_draw_billboards`. |
  | +0x300..+0x302 | `pad300[3]` | never accessed. |
  | +0x303 | `dust_alpha` | alpha of the dust puff: held at 0x30 while the unit moves; once it stops the puff is drawn and fades by 2 a frame (24 frames). `map_fx_update` tests the bit through `MAPUNIT_TARGET` (map.h; called `MAPUNIT_ENEMY` before 2026-10-28): bit 1 of `MapUnit.flags` is "has a target" (3.5), set and cleared for player units too. |
  | +0x304..+0x30F | `Vec screen` | `dust_xf.pos` projected by `map_world_to_screen` every frame (x, y pixels from the screen centre, z view depth); written by `map_draw_3d`, read by nothing in main.dol. |
  | +0x310..+0x31B | `push_x`, `push_y`, `push_z` | the push-out target; `push_y` (was `unk314`) is the ground height `map_terrain_at(&push_x)` stores. |

  Bases (group 2) use only `ring_xf` and the ring; their spark and dust records stay at
  the reset values.
* `MapNode` (0x34): built from the stage geometry table and the script: owner,
  garrison list (+0x13/+0x14), facility kinds, three shop entries (skill id and
  price).
* `MapCamera` (0x94, `0x80195D2C`): focus point, eye, offset, pitch/yaw/distance,
  unit cycling index; applied with `cam_set_interest`/`cam_set_eye`.
* Engagement: when a unit reaches a base (`map_unit_arrive`) it either garrisons or,
  for an enemy base, sets `sel_*`, mode 9 and flag 0x400; `map_update` then
  pushes scene 3.

### 4.6 Battle (`battle_types.h`), medium

`BattleState` (0x420, `0x801BF7E0`): two `BattleSide` (0x114) each with three
`BattleMonster` (0x30: `ArmySlotMonster*`, attack power +0x24, energy +0x28
(0..12), flags +0x29, two status words +0x2A/+0x2B), model slot ids +0xD2, a
marshal copy at +0xFC, flags +0x110 (army slot index in bits 7..3); 18
`BattlePopup` (0xE, damage counters) at +0x228; info-view selection frame
`hud_rect[4]` +0x324 (x, y, w, h); camera depth per grid viewpoint `cam[10][3]`
+0x334 (10 columns by 3 rows, `f32`, `battle_cam_setup`/`battle_cam_push_out`; `game-engine.md` 3.6);
turn queue +0x3AC; arena
+0x3FE (index of `Model/BATTLE%02d.MRG` and `ArenaDef`), story +0x3FF; phase
+0x403 (0 init, 1 enter, 2..5 acting, 0x7F results); HUD fade levels +0x404..;
flags +0x41C. Skill effects are in `battle_fx_summon`..`battle_can_continue` (damage
`battle_fx_damage`, debuff `battle_fx_debuff`, buff/heal `battle_fx_buff`). There are no
combo structures: each monster acts with one of three skill pairs.

### 4.7 Save data (`save.h`), high

Memory card file (one file, 3 blocks, 0x6000 bytes): comments at 0x00 and 0x20,
banner+icon image at 0x40 (0x4000 bytes copied from `icon/card_{y,s,j}.bin`,
story selects), header (`u16 checksum`, `u16 version = 1`) at 0x4200, payload
at 0x4400 = `GameData[0..0x1160)` (0x1160 = 0x114C rounded up to 32). Checksum
= XOR of every big-endian halfword of the payload XOR `0x4C6B`, computed with
the checksum field zeroed (`save_checksum`). Names: file name, game name and
comment strings live at `0x80181338`/`0x80181358`. The work context
(`SaveCtx`, 0xA148+ bytes, CARD work area first) is at
`((((arena+0x15213F)&~0x1F)+0x61F)&~0x1F)+0x414F` aligned (`save_get_ctx`).

### 4.8 HSD usage (`model.h`, `hud_types.h`)

* `ModelSlot` (0x214): 40 slots (`ModelSlot*[0x28]` at `0x801BBBC8`), embeds an
  `HSD_Archive` at +0x04, points to the `scene_data` public symbol (+0x48), the
  archive's `HSD_CObj` (+0x4C) and the root `HSD_JObj` (+0x54); transform
  vectors +0xA8/+0xB4/+0xCC; flags +0x210..+0x213. Slots 0..0x13 and 0x14..0x27
  are two categories. Category 1 slots are filled from `ModelPlacement` lists.
  Confirmed and corrected by the matched part of `model.c` (see `model.h`):
  `scene_data` is a `SceneData*` (`{ ModelSetDesc** models; ModelSetDesc*
  camera; }`, models NULL-terminated); +0x7C is an `s32` joint count, +0x80 an
  `s32` (init -1), +0x84 `s8 cur_set` (init -1); +0x88 `ModelAnim` (0x20:
  `chan[2]` of {speed, frame, weight}, `set[3]` with -1 = none and [2] the
  default, `s8 dir` 1/-1/0, fade length and position, `hold_frames` at +0x1E); +0xA8 `ModelXform`
  (0x30); +0xF8 `u16[16]` (0x8000 = valid) and +0x118 `Vec[16]`; +0x1D8 the
  bounds centre and +0x1E4 two corners; `color_a`/`color_b` are `GXColor`.
  +0x210..+0x211 is one u16 bit-field group (`blend_a:3, blend_b:3, 3 bits,
  then seven single bits`). Animation steps by `chan.speed * frame_retraces`
  per tick (`model_tick_anim`; default speed 0.5, so 1 HSD frame per 30 Hz tick);
  backward playback sets the frame directly instead of using the AObj rate.
  Cross fades rebuild a temporary joint tree every tick while they run.
* Model afterimages (`g_model_aux` at `0x801BA9C8`, confidence high): 32 x
  `ModelAux` (0x90): a snapshot of a slot's animation, transform, bounds
  centre and pobj mask, two colours blended over `life`/`age`, the slot index
  (-1 = free). `model_spawn_afterimage` spawns one, `model_draw_afterimages` draws and ages them.
* Game code that uses the HSD JObj inline setters includes
  `include/game/hsd/jobj.h`, a wrapper that redefines them with this game's
  HSD assert line numbers (Melee's are 2 higher).
* `CamSlot` (0x6C) x2 at `0x801BA8B4` (confirmed by the matched `camera.c`):
  each embeds an `HSD_CObjDesc` and two `HSD_WObjDesc` (eye, interest).
  `0x800EC298` holds the four default `HSD_WObjDesc` (0x14 each): slot 0 eye
  (150, 15, 0) and interest (0, 15, 0), slot 1 eye (0, 0, 0.1) and interest
  (0, 0, 16384). Slot 0 is the 3D frustum camera, `HSD_CObjDesc` at
  `0x800EC2E8`: 640x480 viewport and scissor, near 0.1, far 16384, bounds 0 in
  the template and filled in by `cam_init_3d_slot` as top +-0.037914693 and
  left/right +-0.050552927 (4:3, from float literals at `0x800EC428`/`0x800EC42C`).
  Slot 1 is the HUD orthographic camera, `HSD_CObjDesc` at `0x800EC328`: bounds
  left -320, right 320, top 240, bottom -240. `Cam_Init` (`cam_init`, from
  `game_init`) builds both once. `cam_select(n)` selects one.
* Camera effects (`camera.c`): 8 timed moves of 0x20 bytes at `0x801B9AF4`
  (flags byte: active, paused, mode 0..3, slot; tag; duration and elapsed in
  retraces; start and end vectors), advanced by `frame_retraces` in
  `cam_fx_update` with sine easing. Camera stack: depth 4 at `0x801B9BF4`, 0x330
  bytes per level (eye, interest, scissor, viewport, 8 saved lights).
  `sys_frame_retraces_get` returns `frame_retraces` (callers treat it as `s32`).
* HSD functions used directly by game code: `HSD_JObj*`, `HSD_CObj*`,
  `HSD_LObj*`, `HSD_Fog*`, `HSD_Shadow*`, `HSD_Archive*`, `HSD_Pad*`, `HSD_VI*`.
  Lights (`0x801BC6C0`, 0x340), fog (`0x801BCA00`, 0x80) and the GX state shadow
  (`0x801BBD74`, 0x308) are game-side wrappers.
* Fog (`GameFogState` at `0x801BCA00`, confirmed by the matched `fog.c`):
  +0x00 `HSD_FogDesc`, +0x14 `HSD_FogAdjDesc`, +0x5C stage fog type byte,
  +0x60 `HSD_Fog*`, +0x64..+0x7F unused. Stage types 0..5 map to GX none, LIN,
  EXP, EXP2, REVEXP, REVEXP2. The range adjustment is never enabled (adj flags
  stay 0), so it is dead in practice. Fog goes through `HSD_FogSet`, which uses
  the current CObj's near/far planes.
* `Sprite2D`: the HUD quad consumed by `hud_draw_sprite`; widgets embed it.
* 2D render layer (`gxstate.c`, 75 of 84 functions matched): the HUD is
  record-and-replay. Callers build a `GfxPrim` (0x10-byte header: tag = size,
  vertex count, texture layers, 20 flag bits; `next`; a u64 nibble program,
  0xB colour, 0xD texcoord, 0x9 position, 0 end) plus its data on the stack;
  `gfx_submit_at`/`gfx_submit` copy it into the 0xC0000-byte command buffer at
  `game_arena_base` and link it into an ordering table (`0x801BC08C`, 1<<12
  buckets of 8 bytes, made by `gfx_begin_frame(1)`); `gfx_replay_ot` replays it
  highest bucket first. Prim type 0xF empty, 0xA nested list, 8 calls fn(arg)
  after invalidating HSD state, 9 calls fn(arg) under the 2D GX state, others
  draw through `gfx_draw_prim`. `main.c`'s `DrawQuad` is the textured-rectangle
  form of the same record. The unit keeps shadow caches of most GX state
  (Z mode, blend, alpha compare, TEV order/stages/swap, current matrix, channel
  colours) and `g_gfx_state` (`0x801BBD74`: 8 position and 8 texture
  matrices). Four 640x480 EFB copy textures live in `0x801BC07C` (slot 0 main
  target; scratch RGB565, Z16, RGB5A3); prim flag bit 14 captures the EFB into
  slot 3 before drawing. Full-screen quads are hard-coded -320..320 x
  -240..240; the backdrop `gfx_fill_backdrop` is +-8282.59 x +-6211.94 at z 16383.999
  (the 4:3 frustum at the far plane), so it needs aspect scaling for widescreen.

### 4.9 Platform services (call signatures as found)

| Function | Proposed name | Notes |
|---|---|---|
| `game_pad_query(port, kind, mask)` | `Pad_Query` | kind 0 held, 1 trigger, 2 repeat, 3 release of `HSD_PadStatus`; mask in HSD_PAD bits (dpad 1/2/4/8 = left/right/down/up, 0x10 Z, 0x20 R, 0x40 L, 0x100 A, 0x200 B, 0x400 X, 0x800 Y, 0x1000 START) plus stick-as-digital bits: 0x10000/0x20000/0x40000/0x80000 = main stick up/down/left/right, 0x100000..0x800000 the C-stick (seen in battle and map code); only pad port 0 is read by the map and battle |
| `game_pad_get_stick(port, axis)` | `Pad_Stick` | s8: axis 0/1 main stick X/Y (`HSD_PadStatus` +0x18/+0x19), 2/3 C-stick X/Y (+0x1A/+0x1B) |
| `game_pad_get_analog(port, which)` | `Pad_Analog` | u8: 0 analog A (+0x1E), 1 analog B (+0x1F), 2 analog L (+0x1C), 3 analog R (+0x1D) |
| `dvd_request_queue_simple(id, path, dest, size, callback(req, ok), user)` | `File_LoadAsync` | linked list of 0xA8-byte requests allocated with `game_alloc` (no fixed limit), loader state at `0x801B7500` (0x24E8); id's top nibble is a category 0..5 (model, effect REL, sound, asset_path, save, THP); `dvd_any_pending` = any pending (polls the 6 categories). Matched in `dvd_file.c` |
| `text_get_message(maxw, out, id)` | `Msg_Get` | text from the u16 stream, returns length |
| `fn_8008F83C` / `fn_8008F7F8` | `Game_Alloc` / `Game_Free` | `OSDisableInterrupts` + `HSD_MemAlloc/Free` |
| `game_memset(p, v, n)` | `Game_Memset` | |
| `snd_play(id)` | `Snd_Play` | sound effect/music id (0x1000.., 0x9000..), driver state `0x801C1060` |
| `gfx_begin_frame(layer)` / `gfx_end_frame(layer)` | `Gfx_BeginLayer` / `Gfx_EndLayer` | 3D layer when 1, HUD when 0; resets the scratch bump allocator |
| `gfx_draw_prim(prim)` | `Gfx_DrawPrim` | bitfield-described GX primitive |
| `ui_draw_icon_alpha(id, a, x, y, sx, sy)`, `ui_num_printf`, `ui_draw_frame_alpha` | HUD sprite, number and window draw | virtual 640x480 coordinates |
| `math_sin(angle)` | `Math_Sin16` | 16-bit angle (0x4000 = 90 deg), cos = sin(a + 0x4000) |
| `fn_8002D658(flags, bit)` | `Bit_Test` | |

Input consumers (all call `Pad_Query` with port 0; useful hook points for mouse
and keyboard): map input/command state machine `map_input` (also the only
user of `Pad_Analog`; fills the snapshot at `MapCamera` +0x8C), map update
`map_update`, `hud_konami_step`; hub `hub_update_menu`, `hub_update`; battle input
`battle_turn_step` (0x35E0, also `Pad_Stick`) and `battle_update`; card menu
`cmenu_update` (with `Pad_Stick`), `cmenu_draw_monster_card_known`, `cmenu_draw_monster_grid`; title
`title_update`; save UI `save_flow_save`, `save_flow_load`, `save_flow_check`, `evt_cmd_wait`;
debug menu `scene_neg_update` via the all-ports wrapper `game_pad_query_ports`; main
(START/reset) and `scene_update`. The map command mode is `MapScene.phase`
(+0x18; tentative: 0 cursor/idle, 0xB L/R unit cycling, 0xC and 0x15 d-pad menus).

### 4.10 Memory map of the game arena

`fn_8008F88C` reserves 0xD38000 bytes above `OSGetArenaLo()`; the base is
`lbl_801B7468` (`g_arena`). Known regions (offsets from `g_arena`): 0..0xC0000
transient scratch bump allocator (`0x801B746C`); 0xC0000.. audio streaming
state; 0xC8000 + n*0x8000 relocatable modules (the code computes 0xD0000 + (n << 15) - 0x8000); 0x148000 + j*0x8000 (j = 0..3) effect work areas (the earlier "0x148000 map data file" overlaps this range: re-check it); 0x15213F
(aligned) world map file; script (`.lsc`) buffer after it; save context after
that; 0x170000 + (slot << 19) - 0x8000 model file buffers (0x80000 each);
0xB68000 battle/stage archive; end 0xD38000. A port should keep these as
indices into one host allocation or replace them consciously.

## 5. Proposed `symbols.txt` names

Not applied (the split workers own `symbols.txt`). Confidence in parentheses.

Globals:

| Address | Name | Type / size |
|---|---|---|
| `0x801BBC70` | `g_sys` (high) | `GameSysState` 0xC8 |
| `0x801BCA80` | `g_game_data` (high) | `GameData` 0x27A0 |
| `0x801BF7E0` | `g_battle` (high) | `BattleState` 0x420 |
| `0x8018E280` | `g_map` (high) | `MapScene` (0x2B28 identified head; to 0x80195DC8) |
| `0x80190DA8` | `g_map_units` (high) | `MapUnit[3][8]`, 0x4B00 (inside `g_map`, +0x2B28) |
| `0x801958A8` | `g_map_nodes` (medium) | `MapNode[8]` + layout, 0x484 (`g_map` +0x7628) |
| `0x80195D2C` | `g_map_camera` (high) | `MapCamera` 0x94 |
| `0x80195DC8` | `g_hub` (medium) | hub scene state, 0x2B8 |
| `0x801BFC00` | `g_card_menu` (medium) | menu state, 0x1460 |
| `0x801BBBC8` | `g_model_slots` (high) | `ModelSlot*[0x28]` |
| `0x801BA9C8` | `g_model_aux` (low) | 32 x 0x90 |
| `0x801BA8B4` | `g_cam_slots` (high) | `CamSlot[2]` |
| `0x8018AE98` / `0x8018AE9C` | `g_cur_model_cam` / `g_cur_cam_slot` (high) | s32 |
| `0x801BA990` | `g_fade` (medium) | 0x18 |
| `0x801B99E8` | `g_pad_queue` (medium) | 0x108, +0x104 stick filter mode |
| `0x801BBC68` | `g_loading_icon_pos` (medium) | 2 x s32 (velocity in `0x8018C140`) |
| `0x801B7468` | `g_arena` (high) | u32 base pointer |
| `0x801B746C` | `g_scratch_heap` (medium) | {base, end, cursor} |
| `0x801B7500` | `game_dvd` (`DvdLoader`, confirmed) | 0x24E8: `DVDFileInfo` +0x00, `OSThread` +0x40 (0x310 in this SDK), 0x2000 stack +0x350, 32 group slots of 12 bytes +0x2350, request list head +0x24D0, current request +0x24D4, flags +0x24E0 (0x80 busy, 0x40 paused, 0x20 running) |
| `0x801BF220` | `g_modules` (medium) | REL module table, 12-byte entries |
| `0x801C1060` | `g_snd` (high) | sound driver state 0x10018 |
| `0x801BBD74` | `g_gx_state` (medium) | GX state shadow 0x308 |
| `0x801BC6C0` / `0x801BCA00` | `g_lights` / `g_fog` (medium) | 0x340 / 0x80 |
| `0x80181540` | `g_stage_node_geom` (high) | 25 x 8 x 0x10, .data |
| `0x8018C380` | `g_mission_tables` (high) | `MissionDef*[3]` |
| `0x80175540` | `g_monster_defs` (high) | `MonsterDef[0xBB]` |
| `0x80179092` | `g_monster_card_no` (high) | `u16[0xBC]` |
| `0x80177F9E` | `g_marshal_defs` (high) | `MarshalDef[0x39]` |
| `0x801788BE` | `g_skill_defs` (high) | `SkillDef[0x3D]` |
| `0x801781D8` | `g_level_exp` (high) | `u16[100]` |
| `0x801782A0` | `g_monster_growth` (medium) | 12 x 20 x 5 |
| `0x80178750` | `g_marshal_growth` (medium) | 10 x 3 |
| `0x8017876E` | `g_affinity_bonus` (medium) | 3 x 11 x 5 x u16 |
| `0x801788B8` | `g_affinity_thresholds` (medium) | `u8[5]` |
| `0x80167170` | `g_stage_defs` (high) | `StageTable` |
| `0x8015B230` | `g_arena_defs` (high) | `ArenaDef[0x14]` |
| `0x8015AFFC` | `g_mission_counts` (high) | `u8[3]` |
| `0x8015B000` | `g_player_start_units` (high) | `UnitSetup[3][10]` |
| `0x800ECAA0` / `0x800F157C` | `g_msg_index` / `g_msg_text` (high) | |

Functions (high unless noted): `fn_8008F5FC` `Game_Init`, `game_shutdown`
`Game_Shutdown`, `sys_scene_get` `Scene_GetId`, `scene_switch` `Scene_Switch`,
`scene_request_push` `Scene_Push`, `scene_request_replace` `Scene_Replace`, `scene_request_pop`
`Scene_Pop`, `dbg_var_set`/`dbg_var_get` `Scene_SetVar`/`Scene_GetVar`,
`scene_update` `Scene_Update`, `scene_draw_hud` `Scene_DrawHud`, `scene_draw_3d`
`Scene_Draw3D`, `scene_exit` `Scene_Exit`, `scene_enter` `Scene_Enter`,
`vi_wait_frame` `Frame_Wait`, `disc_status_map` `Disc_GetState`, `sys_core_init`
`Sys_Init`, `sys_frame_count_get` `Sys_GetFrameCount`, `sys_frame_retraces_set` `Sys_SetFrameRetraces`,
`vi_retrace_callback` `VI_PostRetraceCallback`, `monster_def_get` `MonsterDef_Get`,
`marshal_def_get` `MarshalDef_Get`, `skill_def_get` `SkillDef_Get`, `roster_get`
`Roster_Get`, `army_slot_get` `ArmySlot_Get`, `formation_get` `Formation_Get`,
`marshal_rec_get` `MarshalRec_Get`, `army_slot_build` `ArmySlot_Build`, `army_slot_refresh`
`ArmySlot_Refresh`, `stats_compute` `Stats_Compute`, `roster_init_from_def`
`Roster_InitFromDef`, `roster_grow` `Roster_LevelUp`, `exp_to_level`
`Exp_ToLevel`, `rank_insert` `Rank_Insert`, `game_data_init` `GameData_Init`,
`mission_setup_enemy` `Mission_SetupEnemy`, `mission_setup_player` `Mission_SetupPlayer`,
`save_checksum` `SaveFile_Checksum`, `save_write` `SaveFile_Write`,
`save_read` `SaveFile_Read`, `save_ctx_init` `SaveCtx_Init`, `map_enter`
`Map_Enter`, `map_update` `Map_Update`, `map_draw_hud` `Map_DrawHud`,
`map_draw_3d` `Map_Draw3D`, `map_clock_tick` `Map_AdvanceClock`, `map_spawn_units`
`Map_SpawnUnits`, `map_build_bases` `Map_BuildNodes`, `map_unit_arrive`
`Map_UnitArrive`, `map_cam_update` `Map_UpdateCamera`, `battle_enter`
`Battle_Enter`, `battle_update` `Battle_Update`, `battle_fx_damage`
`Battle_ApplyDamage`, `battle_mon_is_alive` `Battle_IsAlive`, `battle_popup_spawn`
`Battle_SpawnPopup`, `battle_popups_update` `Battle_UpdatePopups`, `model_create`
`Model_AllocSlot`, `model_set_pos` `Model_SetPos`, `model_set_rot` `Model_SetRot`,
`model_set_scale` `Model_SetScale`, `model_set_visible` `Model_SetVisible`, `model_load`
`Model_LoadById` (medium), `game_pad_query` `Pad_Query`, `dvd_request_queue_simple`
`File_LoadAsync`, `text_get_message` `Msg_Get`, `fn_8002D658` `Bit_Test`.

## 6. Open questions

* `.gitignore` ignores any directory named `game/`, which also hides
  `include/game/`. The headers were added with `git add -f`; the pattern
  should be anchored (`/game/`).
* (`GameData.flags` (+0x254) answered 2026-10-28: every bit with its setter, clearer and
  readers is in the table of `game-engine.md` 3.10; bits 0-3, 7, 8 and 10 are used, value 4
  (bit 2) has no reader.) (`MapScene.flags`
  answered 2026-10-28: every bit with its setter, clearer and readers is in the table of
  `game-engine.md` 3.5; bits 0, 1, 10-13, 20, 24, 29-31 are used.)
* (Map HUD widgets answered 2026-10-28: the draw order and the state word of each are in
  `game-engine.md` 3.5. `BattleState` +0x324..+0x3AB answered 2026-10-28: `hud_rect` and
  `cam[10][3]`, see 4.6. The `MapUnit` region +0x68..+0x30F answered 2026-10-28, lane
  SL296: three `HudXform` records, the ring strip and a screen point, see 4.5.)
* `MonsterDef` +0x1A..+0x2D; the light description words of `SceneLight.desc` (union of three
  HSD description types, kept as `u32[6]`); why the empty `BlankStageDef` block has its own shape (who reaches it: only
  `stage_def_get(27..29)`, reading it with the `StageDef` stride and layout, `game-engine.md` 4.6, lane SL293).
* Scene 0 (`SCENE_BATTLE_DEBUG`) has no update handler. (Answered 2026-10-21: it is the debug menu's PREVIEW row, and the debug menu itself is unreachable in retail; `game-engine.md` 1.5.1.)
* The meaning of the 16 `debug_var` slots other than 6 (map stage), 7 (story /
  mode), 5 (hub), 3 (battle arena), 11 (overlay level).
* The unit/battle "terrain trait" kinds 7..13 of `MonsterDef.trait[].kind`
  match terrain ids 0..6 (`stats_compute`). (Answered 2026-10-22 from the trait descriptions, message `0x7FE + kind`: road, field,
  wasteland, forest, mountains, water, castles and towns; `game-engine.md` 4.2.)

### 4.10 Memory card save file (from `save.c`, branch `worktree-agent-ad170c7d8371ab169`)

* One file `Yu_Gi_Oh_FK`, 0x5600 bytes rounded up to the sector size, which must be 0x2000 (other sizes are refused with message 0x63F). `CARDFreeBlocks` must report at least 0x6000 bytes and 1 file.
* Layout: +0x00 comment line 1 `Yu-Gi-Oh!`, +0x20 line 2 `The Falsebound Kingdom`, +0x40 banner and icons (0x4000 bytes, read from disc `icon/card_y.bin`, `card_s.bin` or `card_j.bin` by story, `game_get_story`), +0x4200 header (`u16` checksum, `u16` version 1), +0x4400 `GameData[0..0x1160)` (from `game_get_save_payload`).
* `CARDStat`: comment address 0, icon address 0x40, RGB5A3 banner, five RGB5A3 icons (speeds slow, middle, slow, slow, slow), looping animation.
* Checksum: XOR of the payload halfwords from +0x4400 (`data_size / 2` of them), then XOR 0x4C6B.
* `SaveCtx` is 0xA148 bytes; the file image buffer is `(ctx + 0xA148 + 0x1F) & ~0x1F`. Menus `save_flow_save` (save), `save_flow_load` (load), `save_flow_check` (card check) return 0 running, 0x100 done, 0x200 cancelled, 0x300 card erased (load only). `GameSysState.save_busy` 1 = card check, 2 = load, 3..5 = save with mode `save_busy - 3`; `main` polls `save_is_busy` while it is set.
* For the port, map these CARD calls to host files: `CARDProbeEx`, `CARDMountAsync` + `CARDCheckAsync`, `CARDOpen`, `CARDFreeBlocks`, `CARDCreateAsync`, `CARDFormatAsync`, `CARDDeleteAsync`, `CARDGetStatus`, `CARDSetStatusAsync`, `CARDWriteAsync`, `CARDReadAsync`.

### 4.11 Lights and shadows (from `light.c`, branch `worktree-agent-ab102ee1794601010`)

* `g_lights` at `0x801BC6C0`: 8 slots of 0x68 bytes: `HSD_LightDesc` +0x00, position `HSD_WObjDesc` +0x1C, interest +0x30, point/spot/attenuation union +0x44, type +0x5C (0 none, 1 ambient, 2 infinite, 3 point, 4 point+attn, 5 spot, 6 spot+attn), shadow +0x60, `HSD_LObj*` +0x64. Creator flag `0x8000` makes a shadow map. `0x801BC6B8` is a separate float (shadow distance limit), `0x801BC6BC` the "rendered" flag; `.data` `0x8018C340` blur passes (2), `0x8018C344` blur strength (0.5).
* Shadow maps are `HSD_Shadow` render-to-texture targets, 512x512 by default (`light_shadow_create_default`; `light_shadow_create` takes width and height); spot and point lights use a frustum camera, infinite lights an orthographic one. The pre-pass `light_shadow_prepass` (called from `frame_begin`) renders the caster JObjs into each light's texture, reads it back with `GXCopyTex` and blurs it by drawing four offset 2D quads per caster per pass (passes capped at 10, strength at 10.0). A shader blur could replace it. No 640x480 assumption; casters are culled by distance from camera 0.

### 4.12 Screen fade (`fade.c`, matched)

* `g_fade` at `0x801BA990`: two `FadeSlot`s of 0xC bytes (`GXColor color`, `u8 mode`, `u8 speed` (0 = use `frame_retraces`), `u8 cur`, `u8 max`, flags `idle:1, auto_idle:1, paused:1`). Slot 0 is the scene switcher's fade out (mode 1, `max` 60, black), slot 1 the fade in (mode 0, `max` 60). `game_init` arms slot 1 with `max` 90, `auto_idle` and `paused`, so the screen stays black until the pause is cleared. The scene switch fires when `fade_frames_left(0) == 0`.
* Alpha is `color.a * (mode == 0 ? max - cur : cur) / max`. `fade_draw` (from `main`'s HUD pass, once per 30 Hz frame) draws and advances both slots in one go, adding `frame_retraces` (every caller passes `speed` 0), so `max` is in 60 Hz retrace units and a fade lasts the same real time at any output rate.
* **Port:** update and draw share `fade_update_slot`; for uncapped FPS split it into an update on the logic tick (or add dt * 60) and a draw every render frame. The rect is hard-coded -320..320 x -240..240 at depth 0.1, drawn immediately through `gfx_draw_prim` (not the ordering table): for widescreen it must follow the HUD camera's real extents or be oversized.

### 4.13 Texture registry and asset paths (`asset_path.c`, 17 of 18 matched)

* A TPL texture registry. `tpl_unpack` relocates a loaded TPL (magic `0x0020AF30`, offsets to pointers); `asset_bind_texture` binds a descriptor (`GXInitTexObj` or the CI variant plus `GXLoadTlut`, then LOD and `GXLoadTexObj`). `gxstate.h`'s `GameTexBuf`/`GameTexImage` are the standard `TplDescriptor`/`TplImage` (0x24 bytes; `GameTexImage` lacks the `unpacked` byte at +0x23).
* Assets are keyed by `(kind 0..8, sub 0..0xFE)` in a linked list of 0x8C-byte entries; the palette pointer is `0x80000000` while a load is pending. Kinds: 0 system, 1 picture, 2 minimap, 3 event, 4 effect, 5 general, 6 base; 8 is the text table `text.c` registers. State at `0x801B7478` (0x28: eight texture-map slots, list head +0x20, round-robin cursor +0x24).
* `asset_load_mode` = `{2, 0}`: load mode. Nonzero (retail) reads members of `Texture/<KIND>.MRG` at fixed offsets and sizes (system/event/effect from offset tables; minimap `id * 0x1240`; general and base `id * 0x1840`; picture `monster_from_card_number(id) * 0x1240`, ids 0x372..0x37C remapped to 0x360..0x362). Zero reads loose files (`sys%03d`, `m%03d`, `map%03d`, `p%03d`, `c%03d`, `b%03d`, `s%03d`, the named system files, `Texture/4_battle/battle_effect.tpl`). Reads are queued with id `0x30000000 | kind`.
* **Mod hooks:** the choke point is `asset_load_file` (queues a file and byte range through `dvd_request_queue`); setting the load mode to 0 switches the game to loose-file lookup, so a virtual file system can serve `Texture/<dir>/<name>.tpl`; `asset_register(kind, sub, name, tpl)` registers any TPL already in memory.

### 4.14 Sound interface (`sound_if.c`, matched) and what an audio backend must provide

* State `SndIfState` at `0x801C1060` (0x10012 bytes; dtk sizes it 0x10018): `cues[256][64]` of 4-byte cues, `u16 group_bank[8]` at +0x10000 (init 0xFFFF), flags at +0x10010 (MSB first: `active`, `loaded`, `ready`, `paused`). Play/fade/done/group calls need `active && loaded`; volume, mode and shutdown only `active`.
* Lifecycle: `snd_reset_state` clears the state, `snd_init` inits the driver, `snd_poll` is polled per frame by `scene_update` (sets `loaded` once the driver has read `grp.pac` and `str.pac`, assigns bank 0xBC to group 0 and bank 0 to group 7, queues the cue load; `ready` when group 0 is loaded), `snd_shutdown` shuts down. Volumes and stereo mode come from the save options (`card_screen_step`). `main` pauses/resumes on disc errors (`snd_pause`/`snd_resume`, which register/unregister the AX frame callback).
* Ids (`sd_command` dispatches on `id & 0xF000`): 0x1nnn/0x2nnn (nnn <= 0x44) run event script nnn (music and jingles, streamed from `sd_strm/str.pac`); 0x9nbb plays sound bb of group n's bank with volume A (UI sounds 0x9000-0x9021 in group 0: 0x9001 cancel, 0x9002 decide, 0x9005 done, 0x9006 cursor, 0x900A error); 0x8nbb the same with volume B (looping sounds 0x8700-0x8705 in group 7); 0xFnnn timed random sequences; 0x3000, 0x5000, 0xA000 ignored. `snd_fade(id, time, volume, flags)` fades (e.g. `(0x8704, 300, 0, 0x8000)` fades out over 300 frames and stops).
* Groups and banks: 8 groups hold one bank each (0x6020-byte state per group); bank 0xBC is the common bank in group 0; battle code assigns groups 1-6 (three per side) the bank of monster id + 1 (`battle_mon_load_sounds`).
* Cue tables: 256 slots = 0xBB monsters, 0x3D items, 8 `etc`; each slot is a 0xF-terminated list of 4-byte cues (bits 15-12 type, 11-10 mode, 9-0 anim, then `u16 sound`). Battle and map code walk a slot when an animation starts and play each cue with that anim (`battle_skill_cues`, `battle_mon_cues`, `evt_run_cues`); mode 1/2 restrict a cue to one value of a battle flag. Retail reads all slots from `sd_intr/SECTL.MRG` (0xF800 bytes, DVD loader category 2, priority 0); load mode 0 reads loose `sd_intr/m%03d.bin`, `item%03d.bin`, `etc%03d.bin` (0x100 bytes each).
* The driver reads `sd_intr/grp.pac` (about 60 MB of banks) and `sd_strm/str.pac` (about 171 MB of streams) with its own DVD and ARAM/ARQ code.
* **Port:** a replacement backend implements the `fn_800CA***` API with the semantics above (poll/ready gating, two volumes, stereo), bank load into 8 groups from `grp.pac`, one-shot play, fade-and-stop, the event-script interpreter streaming from `str.pac`, `Snd_IsDone`, pause/resume, and the `SECTL.MRG` cue decoding. The alternative is decompiling the sound driver (region F) and implementing AX/AR/ARQ/AI/AXFX in Aurora.

### 4.15 Mission hub scene (`hub.c`, matched; SCENE_HUB = 5)

* The story map between missions: a 640x480 picture, up to 20 location icons switched by the story script, the mission intro text, the story script interpreter (dialogue windows, movies, fades, army changes) and a menu (A card menu = push scene 1, Y sound options, Z save, START begins the mission = push scene 6 after setting up the armies; refused with an info window if a deployed marshal has no monsters). After a story's last mission: memory card save, ending movie, title (scene 8).
* `.bss` is one 0x2B8 block of five objects: `g_hub` (`HubScene`, 0x1B4 at `0x80195DC8`), `g_hub_script` (`HubScript`/`MapScriptCtx`, 0x3C at `0x80195F7C`, reached by the map scene through `hub_get_script`; a separate object, not part of the hub state), `hub_panel` (2 `HudPanel`, 0xB0), `hub_panel_cur` (4), `hub_icon_state` (0x14, no user in this unit). `.data` `0x80182330`: `g_hub_icons` (20 `HubIcon`: x, y, image). The map scene's two 0x58-byte widgets are the same `HudPanel` type.
* `GameData.flags` (`game_get_flags`/`game_set_flags`) doubles as the script interpreter state: 0x80 command in progress, 0x400 yield this frame, bit 1 replay.
* **Port:** HUD coordinates are virtual 640x480 (background at (-320, -240) in HUD-camera space; icons at (-320 + x, -240 + y); windows in top-left pixels: options (110, 78, 300x325), info (110, 110, 420x90), menu panel (426, 228), hint box (410, 416, 146x48), stage text (502, 424)), all 4:3 hard-coded. Timing is per 30 Hz tick (intro text timers 60/90/120 frames, alpha +8 text / +0x10 windows per frame, icon blink `frame_count % 30`), none via `frame_retraces`. Input: `Pad_Query` port 0 triggers A/Y/Z/START; the options window uses d-pad repeat.

### 4.16 Model draw and load path (`model.c`, 124 of 125 matched)

* `ModelSlot` corrections (details in `include/game/model.h`): `state` is the slot's own index (-1 unused); +0x50 `HSD_LObj* lobj`; +0x204 `GXColor color_b_cur`; the 3-bit field at +0x210 is `blend_b_cur`; +0x7C `joint_count`, +0x80 `pobj_count`; `unkF8[16]` is a joint index in the low 15 bits (0x7FFF none) plus a 0x8000 "exists" bit, `unk118[16]` the matching world positions; +0x1D8 the world position of joint 1; +0x1E4 min/max over all joint positions. `SceneData.camera` is `SceneCamera { HSD_CObjDesc* cobj; HSD_CameraAnim** anim; }`. The blob shadow uses `vtx_prog` 0x9B9B9B.
* Draw: `model_draw` draws now; `model_draw_request` queues a `ModelDrawReq` (0x88) as a type-8 `GfxCmd` in the HUD ordering table with priority = depth(pos) * 4. A model is drawn in two `HSD_JObjDispAll` passes (masks 5 and 2). When blend_a != 0, color_a isn't neutral gray, or a callback is given, it goes through a capture pass: EFB copy to texture slot 1 (`model_pass_capture`), then `model_pass_composite` composites a full-screen or sphere-sized quad with a Z texture. `model_is_in_view` culls with a sphere test against a 640x480 screen and focal constant 633.0 (widen for widescreen). The custom MObj classes (`custom_hsd_mobj0/1`) store the slot in the MObj; mobj1's `make_texp` builds the colour/blend effect into the TEV expression (modes 0 modulate, 1 add, 2 subtract, 3 reverse subtract, 4 off) and `model_retev_tree` recompiles every MObj's TEV when the effect changes, so Aurora needs HSD's TEV compile path or an equivalent.
* Load: retail (`asset_load_mode` = 2) reads `Model/MONSTER.MRG` at `index << 19` (512 KB blocks, index from `monster_from_card_number`, at most 0xBB models) into `game_arena_base + 0x170000 + (slot << 19) - 0x8000`, so a model is capped at 0x80000 bytes; mode 0 reads loose `m%03d.dat`. Scenery slots 0x14..0x27 come from `Model/BATTLE%02d.MRG` (20 arenas) or `Model/LOCAL%02d.MRG` (30 stages) into `arena + 0xB70000 - 0x8000`, cut by 21-word offset tables in `.data`. Everything is parsed by `HSD_ArchiveParse` (public symbol `"scene_data"`), which relocates 32-bit pointers in place: the port spike's 64-bit and endianness decision point. Mod hook: replace the path selection in `model_load`/`model_load_scene` with a VFS lookup and make the offset tables data-driven.
* `scene_data` holds four root pointers in all 601 archives on the disc, not two: `models`, `camera`, `lights` (1,277 light sets, 83 with an animation list) and `fog` (41 archives, 10 animated). The game's code reads only the first two; `SceneData` declares all four (`SceneLightSet`, `SceneFogSet` added 2026-10-08, found by the descriptor-generator worker 2026-10-07) so that the port's archive loader accounts for every relocation. No code reads `lights` or `fog`, and the HSD functions that would attach or play light and fog animations are dead-stripped from `main.dol` (handbook 2.5, lane SL294).

### 4.17 Movie playback (`thp.c`, branch `worktree-agent-afe5365646baeca49`, 26 of 29)

* One file, `Movie/fka_opmv.thp` (THP 1.0): the title scene (8) plays it as a non-looping attract movie after the title jingle (0x103D); START skips it from frame 240. Scene 10 is a debug viewer (loops, START exits).
* Pacing is one video frame per 30 Hz logic tick (`movie_update`: `THPVideoDecode` + `THPAudioDecode`), not the file's fps; it stalls while the 6-slot audio ring holds unplayed samples. A detached thread (priority 9) runs the open state machine; DVD callbacks (ids `0x5000xxxx`) prefetch up to 20 frames. After a read or decode error that thread spins until `movie_shutdown` cancels it (hang risk on bad reads).
* Audio: 32 kHz s16 stereo, no resampling; the AI DMA callback runs every 5 ms (two 0x280-byte buffers) and mixes into the sound driver's last DMA buffer, or plays alone when the driver is down (`movie_init(mode)`: 0 own DMA, 1/2 mix). Q15 128-entry volume table with a linear fade; muted until `movie_set_audio_on(1)`.
* Video: a 640x480 quad at (-320, -240) in the 2D layer from Y/U/V planes (4:2:0, `GX_TF_I8`) through a 4-stage TEV YUV-to-RGB; 4:3 only (widescreen needs a pillarbox or stretch decision).
* **Port:** a replacement provides open-by-path with a loop flag, a per-tick "consume one frame" call, current-frame and frame-count queries, volume with fade, pause, stop, restart, and 32 kHz stereo audio mixed into the game output. It can use the imported SDK decoder (`THPDec.c`, `THPAudio.c`) or a converted video file.

