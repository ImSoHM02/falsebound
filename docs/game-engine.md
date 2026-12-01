# Game and engine handbook

How Yu-Gi-Oh! The Falsebound Kingdom (USA, `GYFEA4`) works: the engine under it, the game systems on top, its data and file
formats, the sound driver and the quirks of the original code. It is written for people who want to understand the game
(contributors, modders), not how the decompilation was made: matching tips are in [matching-notes.md](matching-notes.md).

Addresses are USA addresses. Names like `monster_def_get` are the project's own (the original's names are not known); the few
functions still named after their address (`fn_8...`) have no settled role yet. The types are in [include/game/](../include/game/). Most sections end with a
"Details:" line that points at the deeper documents, headers or sources. Statements come from the code or the disc unless the
text calls them inferred (read off the code, not confirmed elsewhere) or unconfirmed (seen once, or only in a test run).

This is the one place that explains how the game works. Every new finding about the game (a struct meaning, a rule, a table, a
file format, an original bug) goes here, in the same commit that records it elsewhere. Keep the section structure, use tables for
ids and addresses, say how sure you are, and cite the header or source. Put no game content (text, art, audio) in this file, only
identifiers and numbers. Findings about the project's tools belong in the matching docs.

Several facts here were first documented in the research sheets of Tom and ZZNap1 (Falsebound Kingdom Discord) and adopted
after checking them in the code; see [CREDITS.md](../CREDITS.md).

---

## 1. Overview and main loop

### 1.1 The game and the hardware

Yu-Gi-Oh! The Falsebound Kingdom is a GameCube real-time strategy and monster-battle game by Konami, built on HAL Laboratory's
"sysdolphin" (HSD) library, the engine layer Super Smash Bros. Melee also uses. The player leads marshals with up to three
monsters each across a map in real time. When two armies meet, they fight a 3D arena battle with a small command menu. There are
three campaigns (Yugi, Seto, Joey) of missions, plus a "challenge" mode, a ranked series of battles with a team. The game code is
plain C (no `.ctors`). Only the sound driver is built with exception tables, and it too reads like C.

The console has a PowerPC "Gekko" CPU, 24 MB of main memory (the game claims about 13 MB of it as its arena) and a fixed-function
GPU programmed through GX. The game is one `main.dol` (SHA-1 `1fad2150196a99221f9f52bf748eb25b17076825`, 2,732 functions) plus 233
relocatable effect modules on the disc. Each part was built with a different version of Metrowerks CodeWarrior; 8.1 has the table.

Details: [compiler-id.md](compiler-id.md) (first box), [recon.md](recon.md).

### 1.2 Where things are in `main.dol`

`.text` runs from `0x80005BA0` to `0x800EACD4`:

| Range | What |
|---|---|
| `0x80005BA0`-`0x800301B0` (region A) | `main`, the real-time map (scene 6, `0x800060C8`-`0x8002D650`), the shared HUD helper library (`0x80026718`-`0x8002D674`), the mission hub (scene 5, `0x8002D674`-`0x80030000`) |
| `0x800301B0`-`0x80063000` | Dolphin SDK, MetroTRK, runtime, MSL |
| `0x80063C10`-`0x8008F5A8` | HSD (518 functions) |
| `0x8008F5A8`-`0x800D7F68` (region D) | game code on HSD: system, loader, text, camera, model slots, scene manager, 2D layer, `GameData` API, effect-module loader, battle, card menu, sound interface, movie, title, event scripts, memory card |
| `0x800DAF34`-`0x800E3264` | Konami sound driver (76 functions) |
| `0x800E3264`-`0x800EACD4` | SDK THP movie decoder |

Details: [game-splits-d.md](game-splits-d.md), [game-splits-a.md](game-splits-a.md), [sound-splits.md](sound-splits.md).

### 1.3 Boot

`game_init` ([sys_init.c](../src/game/sys_init.c)) runs these steps in order. It reserves the arena (1.6) and sets up the text layer,
HSD, `CARDInit` and `GXSetMisc`. It resets the sound interface and writes the new-game defaults into `GameData` (`game_data_init`).
It initialises pad, camera slots, lights, fog, fade, model slots, particles, HUD and system state, registers the font and creates
the four EFB copy textures. Then it starts the sound driver, loads the system textures, sets the pixel format and a black clear
colour, and switches to scene 8. The last step arms a fade-in with a 90-retrace pause, so the screen stays black until the first
loads finish.

The title plays the intro sound `0x103D` (with the opening movie, 3.9), then the logo animation. START during the logo starts the
title jingle `0x1001`, and after 15 logo loops the attract mode begins (3.1). Sounds wait for the driver: `snd_poll` returns 1
once the common bank is loaded.

### 1.4 The main loop: 30 Hz logic, 2 retraces per frame

`main` ([main.c](../src/game/main.c)) calls `game_init`, then loops forever. One iteration is one displayed frame and lasts
`min_retraces` = 2 vertical retraces, so logic and drawing both run at 30 Hz.

Each iteration first reads the drive state, the pause flag and the retrace count, polls the pads and the soft-reset switch (a reset
waits while the memory card screen saves). On a disc error it draws the error screen and skips the game. When the game is paused it
draws the pause screen over a snapshot of the last frame, and START resumes. Only the map scene can pause (START in scene 6 sets the
paused flag and asks for the snapshot; the screen is the snapshot dimmed with the message `0x68` in the middle), and neither it nor
the disc error screen reads anything but START. Otherwise it runs one logic tick (`scene_update`),
then the render-to-texture pre-pass for shadow maps (`frame_begin`), the 3D pass (`cam_update_model_cam` camera animation, lights on,
`scene_draw_3d` scene 3D draw, flush) and the HUD pass (`scene_draw_hud` scene 2D draw, debug overlay, screen fade `fade_draw`), and
a snapshot capture if one was requested. The iteration ends by finishing the XFB copy, flipping, waiting until the elapsed
retraces are a multiple of `min_retraces` (`vi_wait_frame`) and counting the frame.

Anything that re-times the game has to respect four things. First, `frame_retraces`, the number of retraces the last frame took, is
effectively constant at 2. Lock-step is on from the second frame, so a slow frame slows the game down instead of raising `dt`.
Camera moves, model animation and the fade advance by it, so they count in 60 Hz units but step at 30 Hz.

Second, logic counts frames (`u8`/`u16` timers).

- The map clock advances 2 game seconds per tick. So 30 ticks make one game minute, a game hour lasts 60 real seconds and a day
  24 minutes.
- The mission's time budget is `MapScene.time_total`, counted down in `time_left` (both unsigned). It is drawn as the clock bar
  (`map_draw_clock`): 162 units long at full time. The bar's end colour goes from green (red 0x20, green 0x80) to red (0x80, 0x20)
  as it shrinks.
- The clock tick `map_clock_tick` adds 2 seconds and lowers `time_left` by one. It does nothing while bit 0 of `MapScene.flags` is
  set: the map's message and gift popups set it, so the clock stands still while one is open. It also runs only in map modes other
  than 3, 4, 9 and `0x3E7`.
- The script's clock conditions compare whole minutes. Opcode 57 tests day (0xF = any), hour and minute; opcode 49 tests the end day,
  hour and minute. So each is true for the 30 ticks of its minute. The scripts guard the blocks they call with a flag
  (`if_flag ... taken=return` then `set_flag`) or make them harmless to repeat. Only opcode 48 (midnight) also tests the seconds,
  and it is true for one tick.
- Opcode 19 turns the clock back by its day, hour and minute arguments, in 30-tick minutes (day * 43200 + hour * 1800 + minute * 30).
  It zeroes the seconds, recomputes `time_left` = end time - new time and sets `time_total` to the same value, so the clock bar
  starts full again.
- Opcodes 20 and 21 take a percentage of each living monster's `hp_max` off its HP, never below 1 HP. Opcode 20 hits one army
  (`army_slot_get(side, slot)`), opcode 21 every army garrisoned at a base.

Third, the draw passes are not pure drawing. The map's HUD pass (`map_draw_hud`) advances the map clock (`map_clock_tick`) and HUD state
machines. The 3D pass and `cam_update_model_cam` advance camera animations, and `fade_draw` advances the fade. Model animation
(`model_tick_anim`) runs from both the tick and the draw path, and the 3D pass animates placeholder wall quads for slots with model id
`0x2710`. Drawing a frame twice would change game state. The battle HUD draw keeps logic state too: `battle_draw_hud` calls
`battle_menu_row_build`, which sets the command menu's enabled flags (and, for the card group, the skill text and
`battle_menu_skill_codes`), and `ui_boxes_draw(-1)` counts down the sliding selection frame that `ui_box_moving(-1)` gates phases
0x7D and 0x7E on; `battle_draw_action_hud` updates `marker_fade` and `hud_rect`.

Fourth, random outcomes depend on elapsed retraces, not on ticks.

- Both random generators (`HSD_Rand` and libc `rand`) are advanced once per vertical retrace by the VI callback
  `vi_retrace_callback`.
- Neither is ever seeded: both start at 1.
- The main loop's first frame sees `0xC8A65D63`, which is 1,378 steps of the generator from 1 (counted back from that state). The
  steps are `game_init`'s draws for the start rosters plus the retrace callback's steps during start-up (`sys_core_init` installs the
  callback inside `game_init`). The code does not show how the 1,378 split between the two.
- From then on the state is a function of the frame count and the game's own draws (7.4; [speedrun-notes.md](speedrun-notes.md)
  section 4 has the state's address, every consumer and the draws per frame).

Details: [game-structs.md](game-structs.md) section 2, [game.h](../include/game/game.h).

### 1.5 Scenes

A scene has five hooks (enter, update, 3D draw, HUD draw, exit), kept in ten compiler-generated jump tables (`scene_enter`,
`scene_update`, `scene_draw_3d`, `scene_draw_hud`, `scene_exit`, ...). The scene manager keeps a stack of 8 ids. `scene_switch`
runs the old exit, resets all 40 model slots, runs the new enter and arms a 60-retrace fade out and in. During a
fade the scene's update and draw do nothing. Push, replace and pop requests (`scene_request_push`, `scene_request_replace`, `scene_request_pop`) go
through scene -2, which switches once outstanding file loads finish.

| Id | Name | What it is |
|---|---|---|
| -2 | `SCENE_TRANSITION` | hand-over while files load (`scene_neg_update`) |
| -1 | `SCENE_DEBUG_MENU` | the developers' debug menu (1.5.1): 16 rows, each an editable `debug_var` value that doubles as a scene argument. Not reachable in retail |
| 0 | `SCENE_BATTLE_DEBUG` | the menu's PREVIEW: an arena with the two armies' monsters standing in it, no update handler (nothing but the models' own animation runs, nothing leaves it). Reachable only from the debug menu |
| 1, 2 | `SCENE_CARD_MENU_A/B` | "Team Make Up": monster list, formation editor, skill cards, unit view. 1 = from the hub, 2 = from the title (challenge mode) |
| 3 | `SCENE_BATTLE` | the real-time arena battle (`battle_update`) |
| 5 | `SCENE_HUB` | the story map between missions (`hub_update`) |
| 6 | `SCENE_MAP` | the real-time map (`map_update`) |
| 8 | `SCENE_TITLE` | title, main menu, hero select, attract-mode battle and movie (`title_update`) |
| 10 | `SCENE_MOVIE` | THP movie viewer |

Ids 4, 7 and 9 have no handlers. The game starts in scene 8. From there, story mode replaces the scene with the hub (5) and
challenge mode pushes scene 2. The hub pushes 1 (card menu), pushes 6 (start a mission) or replaces itself with 8. The map pushes
3 and ends by popping back to the hub. Scene 2 pushes 3 and pops back for the next round, and scene 3 pops.

Details: [game-structs.md](game-structs.md) section 3, [scene.h](../include/game/scene.h).

#### 1.5.1 The debug menu (scene -1) and how it is reached

**Retail cannot reach it** (checked against the original asm). `g_sys` is referenced only by `scene.c`, and the
only stores to its scene fields (`cur_scene` +0xB9, `next_scene` +0xBA, `next_op` +0xBB, `scene_stack` +0xA8) are in
`scene_switch`, the three `scene_request_*` functions and `sys_core_init` (which writes -3). Every caller passes a constant (1, 2,
3, 5, 6 or 8) except the menu itself (`scene_request_push(id, 0)` with its own row id), and `scene_request_pop` takes its target from
the stack, whose bottom is the title: `game_init` (`sys_init.c`) calls `scene_switch(8, 0)` (`li r3, 0x8` at `0x8008F6FC`, DOL file
offset `0x8C17C`), which overwrites the -3 in `scene_stack[0]`. There is no button combination, save flag, `OSGetConsoleType`,
reset-code or DIP check anywhere in the game code (the only `OSGet*` calls are HSD's memory size and the sound driver's sound
mode). The developer build must have switched to -1 there instead: changing that one instruction to `li r3, -1` (`3860FFFF`)
starts the game in the menu, and the menu then works as the root of the scene stack (every scene it starts pops back to it). Tested in Dolphin in three forms, all booting into the menu: the Gecko code `0408F6FC 3860FFFF`,
the Dolphin patch `0x8008F6FC:dword:0x3860FFFF` and the hex edit of `main.dol` (offset `0x8C17C`, `38 60 00 08` -> `38 60 FF FF`)
in a disc image; Dolphin refuses the code and patch while RetroAchievements hardcore mode is on. Not tried on a real console.
Flag 0x04 of `GameSysState`+0xC5 (named `flag_fatal_error` in the decomp, a guessed name: nothing shows what it was for) is cleared
by `sys_core_init`, set by scene -1's enter and read nowhere.

**How it works.** `scene_neg_update` is the update of both -2 and -1; `dbg_menu_draw` is scene -1's HUD pass. It draws one page of
16 rows (a 0x14-row page stride, but only page 0 exists; the stick's left/right page change always lands on page 0): each row's
name is text bank message `id + 5` (PREVIEW, TEAM-EDIT, CHALLENGE, BATTLE, ROUTE, WORLD-MAP, LOCAL-MAP, TIME, TITLE, EVENT,
MOVIE, AUTOBLUR, SOFTFOCUS, SE&BGM, LOAD, SAVE, still in the retail English bank; the table in `.rodata` also keeps the Japanese
names in Shift-JIS, unused) and its value at x 320 with `snprintf("%0*d")` (`%0*X` for base 16, `%0*o` for base 8). Input is
read from pad ports 0 and 2 (repeat edges): up/down (D-pad or stick) choose the row, D-pad left/right the digit, C-stick
up/down change that digit (wrapping inside `debug_max`), C-stick left/right step the whole value by one, A runs the row. Sounds
`0x9006` (move), `0x9002` (start), `0x9000` (set), `0x9003` (page). START does nothing in the menu, and nothing in the code leaves
it: it was the root. Defaults come from `sys_core_init` (`debug_max`, `debug_digits`, base 10).

| Row | `debug_var` | Range | A (and other buttons) |
|---|---|---|---|
| 0 PREVIEW | arena | 0..19 | pushes scene 0: `battle_enter(0x11, arena, debug_var[7] % 3)` (battle set-up without asset loads, model slots 0-5), no update handler: the arena and both armies' monsters at that time of day with a fixed camera; `AUTOBLUR` applies here. Arena 19 hangs the game on the way in (below the table) |
| 1 TEAM-EDIT | card menu argument | 0..1 | pushes scene 1 (`cmenu_enter(var)`) |
| 2 CHALLENGE | challenge level | 0..5 | pushes scene 2; the level picks the bonus skill card (`cmenu_challenge_levels`) and, at 5, the bosses' music |
| 3 BATTLE | arena | 0..19 | pushes scene 3 (`BATTLE_FROM_MENU`); Y / X set the player's / enemy's army slot to the same number (`battle_side_set_army_slot(0/1, var)`). With a fresh `GameData` every monster has 0 HP and the battle ends at once. Arena 19 hangs as in PREVIEW |
| 4 ROUTE | story (0 Yugi, 1 Kaiba, 2 Joey) | 0..2 | `game_set_story(var)` every frame; A sets up the player's armies for the current mission: terrain 7, time 0, every marshal of the mission's marshal mask (`MissionDef.required`; all ten with R held or when the mask is 0) gets its start units and an army slot (`start_unit_give`, `marshal_set_army_slot`, `army_slot_refresh`), the rest empty, `mission_setup_enemy` |
| 5 WORLD-MAP | mission | 0..22 | `game_set_mission(var)` (mission index, rejected above the story's count); A: the same army set-up, then pushes the hub (scene 5) |
| 6 LOCAL-MAP | map stage | 0..29 | A: the army set-up, then pushes the map (scene 6). Started this way (no story flag 2 in `game_get_flags`), the map loads the developers' mission script `dbg.lsc`, which is not on the disc: the read fails, the start callback `map_on_script_loaded` still runs on an empty script buffer (entry `(0 - 0x130) / 16`, pc -22) and the map runs without a mission, with 5,730 gold and a 1,000-tick time limit (3.5). A disc with a `dbg.lsc` (any mission script) makes the row a working mission test |
| 7 TIME | time of day | 0..3 | `game_set_time_of_day(var)` (0 day, 1 evening, 2 night: the map's clock keys 07:00, 17:00, 19:00, 4.6; `game_set_time_of_day` refuses 3, which stays in `debug_var[7]` only). PREVIEW and BATTLE use it (`% 3`, so 3 lights as 0). The map code would take its start hour from it too (3: 12:00 with map mode `0x3E7`, see 3.5), but ROUTE, WORLD-MAP and LOCAL-MAP call `game_set_time_of_day(0)` when A is pressed (`scene_neg_update`, rows 4-6), so a map started from the menu always opens at 07:00 and mode `0x3E7` cannot be reached from any row |
| 8 TITLE | title argument | 0..1 (default 1) | pushes the title (scene 8): 1 = the title's start as at boot (state 0), 0 = straight to the title screen with its jingle `0x1001` (state 2; `title_enter`) |
| 9 EVENT | cut-scene index | 0..99 | plays event script `var` over the menu (`evt_start`, when none is running) |
| 10 MOVIE | movie | 0..2 | pushes the movie viewer (scene 10, `movie_open(var, 1)`, looped); START pops back. The movie table has one entry (`fka_opmv.thp`, the opening movie with the company logos), so 1 and 2 show an empty viewer |
| 11 AUTOBLUR | blur level | 0..6 | the trail overlay of scenes 0 and 3 (the previous frame drawn over at alpha `level * 8 + 0x30`); battles save it, set it to 0 and raise it themselves during slowed camera effects |
| 12 SOFTFOCUS | on/off | 0..1 | every frame's HUD pass ends with a half-strength copy of the screen (`gfx_draw_screen_copy(0, 0.0, 0.5)` in `main`) |
| 13 SE&BGM | sound cue (hex) | 0..0xFFFF (default `0x9000`) | A plays the cue, B plays `0x1000` (`BGM_STOP_ALL`: every music stream fades out over 0.5 s; a switch to scene -1 or -2 plays it, a switch to scene 2 the hub's menu track `0x1003` and a switch to scene 6 the 2 s track fade `0x1036`; `scene_switch` calls `scene_switch_sound` with the scene it enters), Y loads sound group bank `0xBC` into group 0 |
| 14 LOAD | (unused digits) | 0..99 | the memory card load screen (`card_screen_start(2)`); a load copies the save's story and mission into rows 4 and 5 |
| 15 SAVE | (unused digits) | 0..99 | the memory card save screen (`card_screen_start(3)`) |

**Arena 19 hangs the game** (PREVIEW and BATTLE). `battle_enter` calls `battle_cam_setup`, which sets the
camera cursor to position 3 of row 1 and then steps it `n1 = 10 * HSD_Rand() / 65536` times along the row and `n2 = 3 * HSD_Rand() /
65536` times across the rows (`battle_cam_cursor_step(0, 1, 0)` / `(0, 0, 1)`). Each step loops until it lands on a position whose
bit is set in the arena's `cursor_mask[row]`, and arena 19's `ArenaDef` (`arena_defs` + 19 * 0x990 = `0x801667E0`) has all three
cursor masks and `cursor_mask_b`/`_c` zero, so the first step never returns: the game hangs whenever `n1` or `n2` is not 0 (29 entries
in 30). Seen in Dolphin: the debug menu booted with the `0x8008F6FC` patch, `debug_var[0]` held at 19 (`0x801BBCB8`) and A pressed
at frame 600: frame 630 (the scene hand-over) is the last one the game runs; with 18 the same tape runs scene 0 on for the rest of the
run. Nothing else in retail selects arena 19 (map battles give 0-18). What the loop needs to end: the cursor stays in
a row whose mask is not 0 (`cursor_mask[1]` must have a bit among positions 0-9, since row 1 is the start; row moves land only on rows
that hold the current position, diagonal moves visit all 30 cells), and `cursor_mask_b`/`_c` need a bit among 0-4 (their steps are
+-1 over 5 positions). Arena 14 shows rows 0 and 2 may be 0 (`0000 0004 0000`). One more condition: when `n1` is 0
(1 time in 10) the row steps keep the start column, so some row must also have the start column's bit. `battle_cam_setup` starts on
column 2 instead of 3 in the God-summon arenas 0xE, 0x11 and 0x12, and that is exactly why their `0000 0004 0000` (bit 2 only) works
there: the same masks in any other arena hang a battle start whenever `n1` is 0 and `n2` is not (1 in 15). Once the setup steps are done the cursor sits on an allowed
position, and every later move ends (along the row: the row has that position; across: the column has it; diagonal: all 30 cells).
Bits 10-15 of the row masks and 5-15 of `_b`/`_c` are never read. Of the 20 retail arenas only 19 fails. Every other way an arena
number reaches `battle_enter` (debug variable 3) also gives 0-18 in retail: the terrain grids of maps 000-024 (checked cell by cell),
opcode 33's byte in the 56 scripts (0xFF, 10, 14), `map_base_arena` (6-14), the title demo (`rand 0..9`, `title.c`) and the 20
debug duels (`debug_duel_setup` writes `scene_arg`, 0-14 in the table); only `map025`'s grid (ids up to 235, 20 and more crash
through `arena_def_get`'s NULL) and the debug menu's rows reach the others.

The menu's draw and logic still work in the retail binary (every row run from the decompiled code, PREVIEW,
BATTLE after ROUTE, the map with and without a `dbg.lsc`). The `-2` hand-over in `scene_neg_update` waits for fade slot 0 to have run out
(`fade_frames_left(0) == 0`, so an idle slot, -1, never hands over) and for the DVD queue to be idle.

### 1.6 Memory

There is no small-data area: all globals are in `.data`, `.rodata` or `.bss`. At start-up `game_arena_reserve` (`fn_8008F88C`)
takes `0xD38000` bytes above `OSGetArenaLo()`. The base is `game_arena_base` (`0x801B7468`, read by 45 functions), and the rest of
memory is the HSD heap. Inside the arena:

| Offset | Use |
|---|---|
| `0`-`0xC0000` | scratch: the 2D command buffer (bump allocator, reset at the start of each pass) |
| `0xC0000`-`0xC8000` | the 2D ordering table (4,096 buckets of 8 bytes) |
| `0xC8000 + n * 0x8000` | effect REL module slot `n` |
| `0x148000 + j * 0x8000` (j = 0..3) | the four effect work areas |
| `0x148000`, `0x152120`, `0x152720` | map files: terrain, world map, mission script |
| `0x170000 + (slot << 19) - 0x8000` | model file buffers, `0x80000` bytes each |
| `0xB68000`-`0xD38000` | scenery archive buffer (`BATTLEnn.MRG`, `LOCALnn.MRG`); the card menu reads the whole `Texture/PICTURE.MRG` (0xD6800 bytes) here (`asset_load_picture_archive`, size -1): the region would hold 406 pictures of 0x1240 |
| `0x156860` | the save context (`SaveCtx`, 0xA148 bytes, `save_get_ctx`) after the mission script; its card-file image follows at `0x1609C0` and may use the 0x7640 bytes up to model buffer 0 at `0x168000`, so the image the game writes (rounded up to the 0x2000 sector) can be 0x6000 bytes at most |

The map files share their range with the effect work areas. A battle's effects overwrite them, so the map scene reloads all three
files when it is entered again after a battle.

Details: [game-structs.md](game-structs.md) 4.10, [rel-modules.md](rel-modules.md).

---

## 2. Engine layers

### 2.1 Dolphin SDK

This is the usual 2002 SDK: OS, GX, DVD, CARD, PAD/SI, VI, MTX, AI/AR/ARQ/AX/AXFX (used only by the Konami driver), DB/EXI/MetroTRK
and the THP decoder (`THPVideoDecode`, `THPAudioDecode`). Game code rarely calls it directly. GX goes through HSD and the game's
2D layer, pads through `HSD_Pad*`, files through the game's loader, and CARD is used only by [save.c](../src/game/save.c).

Details: [src/dolphin/](../src/dolphin/), [game-structs.md](game-structs.md) 4.9.

### 2.2 HSD (HAL sysdolphin)

HSD supplies the scene graph and the model machinery. This build has the base library only: no GObj/process system, HSD audio, card
or debug-console modules, though `debug.c` and an early, reduced particle system are present. It is a different revision from
Melee's (its `texpdag.c` has a range pass and a merge simplifier that Melee's lacks). The classes are:

| Class | Role |
|---|---|
| `HSD_JObj` | joint: translation, rotation, scale, child and sibling links; owns DObjs |
| `HSD_DObj` | a mesh part: material plus PObjs |
| `HSD_PObj` | GX display lists plus vertex arrays, with envelope-skinned and shape-animated variants |
| `HSD_MObj` | material: colours, render flags, texture list, TEV setup compiled from `texp` expressions |
| `HSD_TObj` | texture: image, palette, wrap, scroll, matrix mode including the shadow-map mode |
| `HSD_AObj`, `HSD_FObj` | keyframe tracks (a byte-code stream) on JObj, MObj, camera, light and fog |
| `HSD_CObj`, `HSD_LObj`, `HSD_WObj`, `HSD_Fog`, `HSD_Shadow` | camera, light, world object, fog, shadow |

Every model, scenery piece, camera and light set is an HSD archive. It has a 0x20-byte header (`file_size`, `data_size`, relocation
count, public-symbol count, extern count, version), the data block, the relocation table (offsets of every 32-bit pointer in the
data), the public-symbol table (offset plus name), the extern table and the name strings. `HSD_ArchiveParse`
([archive.c](../src/sysdolphin/baselib/archive.c)) checks `file_size` and relocates every pointer in place. The game looks up one
symbol, `scene_data`, a `SceneData` `{ ModelSetDesc** models; SceneCamera* camera; SceneLightSet** lights; SceneFogSet* fog; }`.
Every archive has a model-set list, a camera and a light-set list; only 41 of the 601 have fog (all of them monster archives; the
other 560 leave the fog root NULL). The code reads only the first two. A model set names a joint tree and terminated arrays of
animations, material animations and shape animations. Display lists, vertex arrays, texels and keyframe streams are GameCube-native
(big-endian) and never parsed.

Two subclasses of the material class (`custom_hsd_mobj0/1`, library `custom_class_library`) remember the owning model slot.
`mobj1` builds a colour/blend effect into the TEV expression (0 modulate, 1 add, 2 subtract, 3 reverse subtract, 4 off), and the
model code recompiles every material's TEV when the effect changes.

Joint matrices and skinning, as the rendering code uses them (found by exporting every monster and comparing with the renderer):

* A joint's local matrix is `T * Rz * Ry * Rx * S` from the descriptor's translation, XYZ Euler angles (radians) and scale, but a joint with the
  classical-scale flag (`JOBJ_CLASSICAL_SCALE`) compensates its parent's accumulated scale, and the IK joints and effectors (`JOBJ_JOINT1`, `JOBJ_JOINT2`,
  `JOBJ_JOINT`) get their matrices from the constraint solver of their `HSD_RObj` (in Dark Witch, 34 joints, the IK chain and what hangs off it, differ from
  the plain translation/rotation/scale pose): the rest pose cannot be computed from the descriptor alone.
* An *instance* joint (`JOBJ_INSTANCE`) has no children of its own; its `child` is another joint of the same archive (found through the ID table), drawn with
  `instance.mtx * inverse(target.mtx)` in front of the target's own matrices, so the shared tree takes the instance's place.
* Envelope (skinned) PObjs: the vertex's matrix index divided by 3 picks an envelope of the PObj (up to ten); the vertex matrix is the weighted sum of
  `joint.mtx * joint.envelopemtx` (`HSD_Joint.mtx` is the inverse bind matrix). When the first entry of the envelope has weight 1 and the DObj sits on the
  skeleton root (`JOBJ_SKELETON_ROOT`) the vertex uses `joint.mtx` alone: its coordinates are local to the joint, not in bind space. A DObj on any other joint
  multiplies the matrix by `inverse(skeleton) * joint` of that DObj (the skeleton is the nearest ancestor with `JOBJ_SKELETON` or `JOBJ_SKELETON_ROOT`; 55
  of the 187 monsters and 2 scenery pieces have such DObjs). That matrix is recomputed every frame, so it changes when an animation moves the DObj's joint
  relative to the skeleton: of all 601 archives only Hercules Beetle (104) does that, for the DObjs on joints 45 and 53, and the change is a stretch
  along turned axes (scales about 0.87 and 1.18), almost constant in animation sets 0 and 2-4 and moving in set 1. When the DObj's joint is itself the skeleton
  joint, the matrix is `inverse(joint.envelopemtx)`, a constant.
* Rigid PObjs (`POBJ_SKIN` with no joint of their own) are drawn with their joint's matrix alone (`SetupRigidModelMtx` loads `vmtx * joint.mtx`,
  `HSD_JObjMakePositionMtx`; billboard joints excepted). Dark Magician's staff (joint 88, a child of the one-bone IK joint 87, which no solve turns: its effector 90 has no constraint; see the position constraints below) and Dark Magician Girl's
  (joint 99) are such PObjs; Robotic Knight is built of them. A `POBJ_SKIN` PObj with a joint of its own (`u.joint`, "shared vertex") would use two
  matrices (`SetupSharedVtxModelMtx`: matrix 0 the DObj's joint, matrix 1 that joint, picked per vertex); none of the 601 archives has one.
* Joints without an inverse bind matrix (`HSD_Joint.mtx` NULL, such as the joints of rigid pieces) have no bind pose in the file; the renderer needs
  none for them, since only envelope weights below 1 and DObjs on a non-root joint read `envelopemtx`.
* The animation sets do not start from the archive's rest pose: they pose many joints at values other than the descriptor's and hold them there for
  the whole set (186 of the 187 monsters have such joints; Dark Magician's staff joint 88 is one), and 198 of the monsters' 902 animation sets hold
  every joint still (one pose).
* A joint without `JOBJ_CLASSICAL_SCALE` compensates its parent's accumulated scale per axis (`HSD_MtxSRT` divides by the parent's `scl`),
  so under a parent scaled unevenly its local matrix (`inverse(parent.mtx) * joint.mtx`) is a stretch along turned axes, not a translation,
  rotation and scale: 32 of the 187 monsters (513 joints) and 3 other archives have such joints at some frame. Models hide parts by
  scaling a joint to 0 along an axis (Larvae Moth, 105, joint 33); the compensation then divides by 0, and a child of such a joint can get
  a matrix that is not finite (105's joint 34, which carries no mesh, in 264 frames of its animation sets): harmless, nothing is drawn with it.
* Envelope matrices (`HSD_Joint.mtx`, the inverse bind matrices) map from the skeleton root's own space (bind space), not from the world:
  at the rest pose `joint.mtx * envelopemtx` has the skeleton root's scale and lies near its matrix (event scene 03: scale 15 at about
  -22,000 units; Blue-Eyes: 0.70). Skinned vertices are stored in that space. They can hold a scale of their own: 1,312 joints that carry
  vertex weights in 56 of the 187 monsters have one.
* The camera's viewport call for a field-rendering mode is `GXSetViewportJitter(..., VIGetNextField())` (field 0 shifts the top edge
  by half a pixel); otherwise `GXSetViewport`. The game keeps HSD's default render mode `GXNtsc480IntDf` (640 x 480 EFB and XFB,
  `field_rendering` 0, no anti-aliasing, every sample-pattern entry 6), so the jitter is never used. The display copy runs with the
  vertical filter on (`vi_status.vf = GX_TRUE` in `initialize.c`, the mode's taps 8, 8, 10, 12, 10, 8, 8 of 64): the TV picture is the
  EFB softened over three lines; texture copies turn the filter off (`gxstate.c`, `GXSetCopyFilter(0, NULL, 0, NULL)`).
* Pixel centres (hardware): without anti-aliasing GX samples a pixel at about 7/12 of its width and height (Dolphin's
  hardware test measured x = 0.5833), not at 1/2: a primitive covers and interpolates as if it sat 1/12 pixel up and left of where a
  0.5-centred rasterizer puts it, and a sprite drawn texel for texel with bilinear filtering takes 1/12 of the next texel.
* The radar's route line (`map_radar_update`) runs between whole radar pixels plus half the marker size
  (`(f32)(int)(hw + x / inv) + w / 2`): the team's position and its order target (the map pointer's position when the order was given);
  ends one row apart give a one-row step halfway along.
* The 601 model archives are 187 monsters, 24 event scenes and 390 non-empty scenery pieces (`BATTLEnn`/`LOCALnn` members); the ones looked at all carry a camera and two to five lights, and most scenery pieces are a handful of textured meshes. A few pieces are single quads with animations of thousands of frames (texture scrolls).
* Material and shape animations (`ModelSetDesc.matanim[set]`, `shapeanim[set]`; census of all 601 archives): no archive animates
  a material colour or alpha (`HSD_MatAnim.aobjdesc`) and none has a render (channel or TEV register) animation. 120 archives scroll
  textures (translation, scale or rotation tracks of a `HSD_TexAnim`). Texture swaps (an image track, `HSD_A_T_TIMG`, over an image table)
  occur in 7: Moisture Creature (152, its four screens: an 8-frame radar sweep of 32x32 I8 images, on joints 2, 32 and 112, with constant
  colour tracks on joint 31), event scene models 16, 19 and 22 (flipbooks of smoke and flame) and arena pieces 6/1, 7/2 and 13/0. Shape
  (blend-shape) animations are in event scene models 01, 11 and 14 and arena 8 piece 3 only. Among the monsters only Moisture Creature
  (swaps) and Labyrinth Tank (120, scrolling treads) animate materials at all; no monster has an eye or mouth texture swap or a blend
  shape, so faces move only where a model has jaw or head joints. Joints carry no names in the archives.
* IK chains (`JOBJ_JOINT1`/`JOBJ_JOINT2` joints aimed by HSD's solver at an `JOBJ_EFFECTOR` target, with `REFTYPE_IKHINT` bone lengths):
  71 of the 187 monsters carry them, 1,700 IK joints in all (Dark Magician 024 and its second model 175: 42 each; Shadow Ghoul 044: 47). The solve
  (`resolveIKJoint1/2`, `jobj.c`) overwrites the IK joints' rotations every frame, so changing them has no effect, and it copies the
  target's translation from the target's position constraint (`HSD_RObjGetGlobalPosition` type 1, a `REFTYPE_JOBJ` RObj) when it has
  one: in Dark Magician only targets 43, 91, 100, 101, 122 and 123 have one, following joints 130, 131, 136, 138, 141 and 143; moving
  such a goal joint turns the chain, moving the target itself does not. Dark Magician's staff arm is the chain 84 (`JOBJ_JOINT1`) /
  85 (`JOBJ_JOINT2`) with target 91 on goal 131 (its hand 87 carries the staff); target 43 on goal 130 is the other arm (chain 29/30).
  Targets without a constraint are placed by the chain's own pose. A solver reads only the first effector among the children of its
  `JOBJ_JOINT2` (or of a one-bone `JOBJ_JOINT1`), and only when that effector has a position constraint (`jobj_get_effector_checked`):
  over the 71 monsters 400 constrained targets are read and 38 constrained effectors elsewhere never are (the effector case of
  `HSD_JObjSetupMatrixSub` does not run the constraints). A target with several position constraints sits at their average
  (`HSD_RObjGetGlobalPosition` averages every one that is on; monster 144's target 99 sits between goals 139 and 144).
  Every read target lands on its goal within 0.002 units in every frame of every animation set, apart from goals out of the chain's
  reach (the chain then lies straight towards the goal). Some animation sets turn an IK joint by up to 174 degrees in one frame: in
  each case found the goal itself jumps (set 2, the hit reaction, moves Dark Magician's goal 131 by 6 units in a frame) or the joint
  is not solved at all and its own keys jump.
* Position constraints on ordinary joints (an RObj of type `REFTYPE_JOBJ`, constraint 1, on a joint that is not an IK joint): every
  frame `HSD_JObjSetupMatrixSub` (default case) runs `HSD_RObjUpdateAll`, which puts the joint's world position on the constraint's
  joint (update 0x35, then 0x38 rewrites its translation in the parent's space); its rotation still comes from its own keys and its
  parent. Animation sets switch such constraints on and off with an RObj animation (`HSD_AnimJoint.robj_anim`, robj.c
  `RObjUpdateFunc`: value >= 0.5 sets the active bit 0x80000000). Dark Magician's staff (joint 88) is constrained to the hidden
  joint 144: the file has the constraint on, so the rest pose (and any tree drawn without an animation) puts the staff on 144's rest
  place, about 6 units from the hand; sets 0, 2, 3 and 4 switch it off (the staff stays at its own place in the hand, 1.20 units from
  joint 87); set 1, the attack, keeps it on from frame 0 to 106: joint 144 starts on the grip, leaves the opening hand from frame 1,
  arcs forward and up, holds still in the air (frames 51-80, 24 units in front of the hand), comes back and meets the grip again at
  frame 107 (within 0.001 units), where the constraint goes off and the hand has the staff again. Dark Magician has four more position
  constraints on ordinary joints, none of them animated by any set and so always on: root joint 1 on hidden joint 127, 127 on 126, 128 on
  joint 7 and 129 on 128 (the chain of hidden joints the staff arm's goal 131 hangs below). Of all his constraints on ordinary joints only
  the staff's is switched by an RObj animation track. The same throw is in monster 131
  (joint 37 on hidden joint 95, set 1 frames 24-55, up to 62 units away) and Rocket Warrior 174 keeps pieces 4 and 7 on joints 21
  and 34/35 in sets 0-2 and parts of 3. The thrown staff in set 1 is the game's own animation, not a solver fault: the locator
  meeting the hand's grip at both hand-overs only holds when the arm's IK solve (chain 84/85 on goal 131, which hangs below the
  constrained hidden joints 127-129) matches the one the animation was made with.

Details: [src/sysdolphin/baselib/](../src/sysdolphin/baselib/), [hsd/jobj.h](../include/game/hsd/jobj.h), [game-structs.md](game-structs.md) 4.8, 4.16.

### 2.3 Model slots

`ModelSlot` ([model.h](../include/game/model.h), 0x214 bytes) is how game code draws any model. There are 40 slots (`0x801BBBC8`).
Slots 0-19 hold characters (monsters and marshals, with the three title models in 17-19), and slots 20-39 hold scenery (arena or
stage pieces placed from `ModelPlacement` lists). A slot holds the loaded archive and root JObj, a cross-fading animation state
(two channels of speed/frame/weight, up to three animation sets, direction, fade), a transform, bounds, 16 attach points, two
colours, a blend effect and visibility flags. Animation advances `speed * frame_retraces` per tick (default speed 0.5, so one HSD
frame per tick), and cross fades rebuild a temporary joint tree each tick. Animation set 7 pauses for 15 ticks once its frame reaches
10 (`ModelAnim.hold_frames` counts them; `model_tick_anim`); the counter is cleared whenever a set starts. 32 `ModelAux` afterimage records snapshot a slot's pose
for ghost trails.

`model_draw` draws a model now, and `model_draw_request` queues a `ModelDrawReq` as a type-8 command in the ordering table (priority =
depth * 4). A model is drawn in two `HSD_JObjDispAll` passes (masks 5 and 2). One with a blend effect, a non-neutral colour or a
callback goes through a capture pass (an EFB copy plus a compositing quad). `model_is_in_view` culls with a sphere test against a
640x480 screen, focal constant 633. It and `math_view_depth` (the depth-sort key) use the current CObj's view matrix when given
none, and are called only from the draw paths of model.c and light.c, never from battle logic. Units without a shadow map get a blob shadow (a 32-step fan). Loading is described in 4.2 and
5.1.

### 2.4 The 2D layer: prims and ordering tables

HUD, text and many effects are drawn by a record-and-replay layer ([gxstate.c](../src/game/gxstate.c)). A caller builds a prim on
the stack: a 0x10-byte header (`tag` = total size, vertex count, texture layers, 20 flag bits, a `next` link), a 64-bit vertex
program (nibbles: `0xB` colour, `0xD` texture coordinate, `0x9` position, `0` end), then colours, vertices and a texture block.
`gfx_submit_at` copies it into the 0xC0000-byte command buffer and links it into an ordering table of 4,096 buckets, and
`gfx_replay_ot` replays the table from the highest bucket down. Prim types are `0xF` empty, `0xA` nested list, 8 = call `fn(arg)`
after invalidating HSD state, 9 = call `fn(arg)` under the 2D state, and anything else is drawn by `gfx_draw_prim`. About 150 places
build prims with hard-coded sizes and offsets. The common shapes have names in [gxstate.h](../include/game/gxstate.h): primitive types and flag bits `GFX_PRIM_*` (bit 7 one colour per vertex, bit 11 textured), vertex programs `GFX_VTX_PROG_*` and record sizes `GFX_PRIM_SIZE_*`; the size is the record's own `sizeof` (header, data, the 8-byte texture block when textured, rounded up to 8), so the one-colour textured quad is 0x70 bytes and the per-vertex-colour one 0x78. The HUD pass draws its prims at once; the 3D pass queues them and flushes at its
end.

The unit also shadows GX state (Z mode, blend, alpha compare, TEV, matrices, channel colours) to skip redundant calls, and it keeps
four 640x480 EFB copy textures (`0x801BC07C`; prim flag bit 14 captures the EFB). Each one (`GameTexBuf`, made by `tex_buf_alloc`)
is a TPL descriptor with the image header in front of its pixels: wrap and filter modes from the allocator's arguments (all 0, clamp
and near, for the screen copies), LOD bias 0, no palette, so the prim draw binds it with `asset_bind_texture` like any TPL image. The image descriptor a prim's texture
list points at (`GameTexImage`, the shadow blur's local `Draw2DTex`) has the same 0x24-byte layout as a TPL image header
(`TplImage`: size, format, data, wrap s/t, min/mag filter, LOD bias, edge LOD, min/max LOD, mipmapped when min != max LOD); the shadow
blur fills it with clamp wrapping and linear filtering. HUD space is a virtual 640x480 centred on the
origin (x -320..320, y 240..-240). The HUD camera is orthographic, full-screen quads are hard-coded to those bounds, and the text and
window code subtracts (320, 240) from top-left pixel coordinates.

The selection cursor of the lists and tile grids (`hud_draw_tile_cursor(mode, x, y, w, h, alpha)`) is two square pieces cut from the HUD sheet
(`asset_get_image(0, 0, 7)`), drawn just outside the selected rectangle: one at each end (mode 1: left of `x` and right of `x + w`) or
above and below it (mode 0). The pieces are 16 units square and 18 on the frames where the global frame counter (`sys_frame_count_get`)
modulo 20 is above 12, 7 of every 20, so the cursor pulses and sticks out of its window by up to 18 units; a window laid out 8 units
from another (the map's REPLENISH and HEALING screens) gets the cursor's piece within 2 units of its neighbour's frame.

**Window colours come from a palette the game rewrites.** The nine-patch window frames (`asset_get_image(0, 0, 0..2)`, the
three styles of `ui_draw_frame`) and the icon font (`(0, 0, 6)`) are colour-indexed TPL images. `ui_frame_set_palette(style, a, b, c, d)`
stores four RGB5A3 entries into the frame's palette data in place (and sets its format to 2, RGB5A3); `ui_font_set_palette` stores
entries 0, 14 and 15 of the font's. The defaults (an argument of -1) are entry 0 = 0 (transparent), 1 = `0x386C` (a purple, alpha 3 of 7:
the windows are translucent and the scene shows through), 2 = `0xDAFA` (a light lavender), 3 = `0xFFFF` (white); the font's 14 = `0x800C`
(dark navy, the text's outline) and 15 = `0xFFFF`. The hub, the map, the battle, the card menu and the event layer all set these same
values on entry; `scene.c` saves the entries with the `get` functions, changes the font's 15 to `0xF800` (red) for a while and
puts the saved values back.

**The HUD's ruled lines and selection frames are textured GX lines.** `hud_draw_trail` draws a `HudTrail` as line segments
with `gfx_set_line_width(width, 5)` (width in sixths of a pixel, texture offset `GX_TO_ONE`); `gfx_set_2d_state` enables the line and point
texture offsets for texture coordinate 0 (`GXEnableTexOffsets(GX_TEXCOORD0, 1, 1)`), so across a line's width the texture's s coordinate
runs from the given value to one more. The map's panels use this for their ruled double lines (`stat_trail`: width 12, two pixels,
`asset_get_image(0, 1, 5)`, a 16 x 8 IA4 image whose columns are the line's cross profile and whose rows (one per pixel along the line,
`length` 8) give the dashes) and for the moving selection frame and the route line (`sel_trail`: width 0x30, image 4). Drawn without the
offset, every pixel of such a line samples the image's first column, which is nearly transparent.

**Effect modules draw GX line strips too.** Prims of type 2 (two- or four-point line strips, flag word `0x82`) come from
a few library bodies: `fx_rib_draw`'s ring strips (b073, b146: every third point of a 32-point ring, untextured), `fx_rkt_sparks_step`'s
rocket sparks (b120, z175: `gfx_queue_line_width(width, 5)` from the first spark entry, so the spark texture crosses the line's width
through the texture offset like the HUD's ruled lines), `fx_b105_streams_draw` (b105), `tr48_bodies` (b084, b119) and b085's own
body. In a count over all 233 modules in battles and over mission 1's map no draw used GX points or `GX_LINES`, only strips (other
scenes not counted); the HUD's line helpers (`hud_draw_trail`, `battle_draw_line`,
`card_menu.c`, `ui.c`'s selection frame) are the other users of `gfx_set_line_width`. A line is widened along one screen axis only
(a line taller than wide grows sideways, any other up and down), so short diagonal segments of a wide strip, such as the rocket
sparks, show as parallelograms. On the console (Dolphin frame dumps) the rocket sparks are short solid orange-yellow
dashes about 2.3 to 2.5 pixels wide at 640 x 480 (median over a few hundred streaks of b120 and z175), with a brighter head.

**The prims' matrix slots.** `gfx_begin_frame` fills eight position-matrix slots (`gfx_load_pos_mtx`): slot 0 the current camera's viewing matrix (world-space prims), slot 1 identity (view-space prims), slot 2 identity with y and z negated (screen-space prims: the full-screen quads at the HUD bounds, such as `gfx_fill_backdrop` and the EFB copies drawn back), slots 3-7 identity; the eight texture-matrix slots are identity. `gfx_set_2d_state` loads all sixteen into GX each time it runs, under whatever camera is current. A prim picks its slot with `prim_set_mtx` (flag bits 4-6). At a battle's start, while the monsters come in, `model_pass_capture` (model.c) copies the picture and the depth into textures and draws the copy back through slot 2 on most ticks (15 of every 16 in arena 3), so a wrong slot 2 shows as an arena gone black behind the HUD and the entering monsters. The effect modules pick slot 1 (view space) at 869 prim sites and slot 2 at 56; z298's whirl and the flares put their quads on the plane z = -633 in slot 1, the focal plane, so they lie on the screen whatever the camera.

Details: [game-structs.md](game-structs.md) 4.8, [gxstate.h](../include/game/gxstate.h), [ui.h](../include/game/ui.h).

### 2.5 Cameras, lights, fog, shadows, fades

Two cameras ([camera.h](../include/game/camera.h)) exist: slot 0 is the 3D frustum camera (640x480 viewport, near 0.1, far 16384,
4:3 bounds) and slot 1 the orthographic HUD camera. The 3D camera has eight timed moves (eye, interest, or either relative to the
other; sine ease-out; stepped by `frame_retraces`) and can play a model-archive camera animation. A camera stack of depth 4 (0x330
bytes per level: eye, interest, scissor, viewport, 8 saved lights) lets the event-script player draw its own scene over the map.

Lights ([light.h](../include/game/light.h)) have 8 slots over `HSD_LObj`. The types are 0 none, 1 ambient, 2 infinite, 3 point,
4 point+attenuation, 5 spot and 6 spot+attenuation, and the creator flag `0x8000` adds a shadow map. The battle and map presets are
data (4.6); the other scenes set lights from constants in the code: `light_init` starts with a white ambient light in slot 0 and a
grey (`0x80`) infinite light with a shadow map (`0x800C`) in slot 1; the title (`title_setup_lights`) uses a spot and a point light,
the card menu (`cmenu_setup_lights`) an ambient and a point light, both removing the other slots; the event-script player
(`evt_draw_3d`) sets slots 3 to 6 by script id while its camera is pushed; the map keeps slot 3 for the pointer's point light with
attenuation, re-created 40 units above the pointer every update (`map_pointer_init`, `map_pointer_update`); effect modules create and
fade their own lights (3.7).

Shadows use `HSD_Shadow` render-to-texture, 512x512 by default. Spot and point lights use a frustum camera, infinite lights an
orthographic one. The pre-pass `light_shadow_prepass` renders each light's casters, copies with `GXCopyTex` and can blur with offset quads
(passes <= 10; off in normal play). The casters are the model slots 0..39 whose user flag is set (`model_set_user_flag`, `ModelSlot` +0x212 bit 0x80) and whose bounds centre is valid. Casters are culled by distance from camera 0.

The pass, step by step (`HSD_ShadowInit`, `HSD_ShadowStartRender`, `light_shadow_prepass`, `HSD_ShadowEndRender`):
- It runs at the start of the frame (`frame_begin`, unless an event script turns shadows off) in HSD's offscreen render pass
  (`HSD_StartRender(3)`). Its camera's viewport and scissor are the map's size in EFB pixels, unscaled.
- The copy source and destination are set before anything is drawn: source `0 0 w h`, format `GX_CTF_R4` (0x20).
- A quad 1.2 times the camera's bounds fills the map with white (material colour 255) under the full scissor.
- The scissor then shrinks to `2 2 w-4 h-4`, and the opaque and texture-edged casters are drawn in the shadow's intensity
  (`255 * (1 - luma)` of the colour given to `light_shadow_create_default`, `RENDER_SHADOW`). So a 2-pixel border stays lit.
- `light_shadow_prepass` then sets the camera again, which restores the full scissor, and draws the translucent casters
  (`HSD_TRSP_XLU`, `RENDER_SHADOW`). Only these can reach the border.
- The copy (`GXCopyTex`, clear on) makes a 4-bit texture that clamps to its edge (`makeShadowTObj`: `GX_CLAMP` both ways). Every
  receiver point outside the map's frustum samples the lit border, so it is unshadowed.
- A 512x512 map needs 512 EFB rows; the GameCube's EFB has up to 528, so it fits. The pass runs before the scene is drawn, and
  the copy's clear wipes the area it used.

Fog stage types 0..5 are none, linear, exp, exp^2, reverse exp and reverse exp^2. The range adjustment is never enabled. There is
one fog (`game_fog`, set by `fog_set`); `model_draw` turns it on (`fog_apply`) only around a model whose fog flag is set
(`model_set_fog`) and off again after it (`fog_disable`).

**The archives' lights and fog are never used** (question 15 of section 9). Of the four `scene_data` roots (2.2) the code reads
`models` and `camera` only. The game's only `HSD_ArchiveGetPublicAddress` call is in `model_parse_archive`; `models` feeds
`model_build_joints` and `model_attach_anim`, and `camera` is loaded on demand (`model_start_cam_anim` -> `model_load_camera`,
`model_attach_cam_anim`) and played by `cam_update_model_cam` (`HSD_CObjAnim`). Nothing in `main.dol` or the modules reads `lights`
(1,277 light sets: an `HSD_LightDesc` chain each, 83 with an animation list) or `fog` (41 `HSD_FogDesc`s, 10 with an animation
list). Every `HSD_LObj` comes from a `light_set_*` function, which fills an `HSD_LightDesc` in RAM (`GameLight.desc`, with the
position and point/spot/attenuation records beside it) and calls `HSD_LObjLoadDesc`; the only `HSD_Fog` comes from `fog_set`
(`HSD_FogLoadDesc` on `game_fog.desc`). HSD never animates a light or a fog: `HSD_LObjAddAnim(All)`, `HSD_LObjAnim(All)`,
`HSD_LObjReqAnim(All)` and the fog's add, request and interpret functions are not in `main.dol` (dead-stripped, so the modules
cannot call them either). What survives is the class callbacks `LObjUpdateFunc` and `FogUpdateFunc` (kept by the class tables) and
the light and fog branches of `HSD_ForeachAnim`'s type switch, which the game calls only with `JOBJ_TYPE` and `COBJ_TYPE`
(`model_anim_set_rate`, `model_anim_set_frames`, `cam_update_model_cam`). The game changes lights and fog itself: the map
re-creates lights 0 to 2 and steps the fog from the stage's three time-of-day keys (`map_lights_init`, `map_lights_update`,
`map_fog_update`, 4.6), a battle builds its arena's environment once for the chosen time of day (`battle_build_arena`), and effect
modules fade their own lights tick by tick. So the light sets and fogs of all 601 archives, animation lists included, are dead
data; since no code reads the animation lists, their format (presumably `HSD_LightAnim` and fog AObj descriptors) is not confirmed.

The fade ([fade.h](../include/game/fade.h)) has two slots at `0x801BA990`, scene-out and scene-in, of 60 retraces
each. Alpha is `a * (mode == 0 ? max - cur : cur) / max`, and update and draw are one function per HUD pass.

Details: [game-structs.md](game-structs.md) 4.8, 4.11, 4.12.

### 2.6 Text

Text is an array of `u16` glyph codes. The low 13 bits pick a 24x24 cell (10 x 10 per page, page = code / 100), and bit `0x2000`
marks a half-width glyph (12 px). Printf text is formatted into 256 bytes and converted from ASCII/Shift-JIS (`text_format_codes`).

Messages number 4,791. `text_msg_index` is a table of `u32` indices (in `u16` units) into the `u16` blob `text_bank`. A message
is a run of 16-bit nodes: bit 15 marks the last node, bit 14 marks a reference (copy N `u16` from offset O of another message,
recursively), and anything else is a glyph code. Messages 0-3 are special: the newline code (100), the space (`0x2000`), the 95
half-width ASCII glyphs and the 95 full-width ones; `text_format_codes` takes its character bases from message 2 (style 0) and message 3
(style 1; Shift-JIS full-width ASCII maps to the same cells). `text_get_message(max, out, id)` expands one message, clamped to `max`.

The retail bank (checked over all 4,791 messages):

- It has **no reference nodes**: the decoder supports them, but every message is plain glyph codes.
- The messages lie back to back in id order and fill the blob exactly: 179,360 codes, no gap, no overlap, no slack at the end.
  21,666 of those codes belong to messages identical to an earlier message.
- Only three kinds of codes occur: half-width ASCII (`0x2000` + cell 0..94, 176,566 codes), the newline (cell 100, 2,425) and full-width
  ASCII (cells 101..195, 369 codes). 40 messages (3 included) are wholly full-width (headings, PUSH START); no message mixes the two
  sets, and no glyph outside these appears (the font has 200 cells: two pages of 10 x 10).
- The longest message has 193 codes.

The game reads a message only through the start table and `text_get_message` (`text.c` also reads the first code of messages 0-3 for
its bases); nothing measures a message by the distance to the next start. So a rewritten bank may give two entries the same codes,
or point an entry into the middle of another message at a run that ends with bit 15: a bank rewritten that way (identical messages
and message endings stored once, about 44,900 bytes freed) ran in Dolphin with the edited title and battle words shown. The callers'
`max` values are 0x100 codes in most places, 0x12C in `save.c`, and 0x64, 0x28 or 0x14 in some HUD panels, the battle command menu's
skill names and the hub's mission titles: a longer message is cut there, not overrun.

So a reader of a rewritten bank needs no knowledge of the layout: walking every start-table entry the way `text_get_message`/`text_expand_node` do
(nodes up to the one with bit 15, a reference node's target id taken from its second code) finds every message whether the bank is in
place, repacked in order, shared, or packed below another table placed at the end of the region (the toolkit's cut-scene code patch puts
its tables there). The region itself is fixed: the blob starts at `0x800F157C` and the font follows it directly at `0x80148EBC`. A walk
that bounds every read by the region, every reference id by 4,791 and the reference depth catches a damaged bank before the game reads it.

The font is a TPL in the DOL at `0x80148EBC` (two 256x256 I4 pages, 0x10084 bytes). Window text is drawn glyph by glyph as
textured quads, with a dark shadow first.

Details: [text.h](../include/game/text.h), [text.c](../src/game/text.c).

### 2.7 Input and sine

`Pad_Query(port, kind, mask)` reads input: kind 0 is held, 1 trigger, 2 repeat, 3 release. The mask uses the HSD bits (d-pad
1/2/4/8 = left/right/down/up, Z 0x10, R 0x20, L 0x40, A 0x100, B 0x200, X 0x400, Y 0x800, START 0x1000) plus the game's
stick-as-digital bits (`0x10000-0x80000` main stick up/down/left/right, `0x100000-0x800000` C-stick). Almost all code reads pad
port 0 only ([pad.h](../include/game/pad.h)). So does the battle: `battle_update` reads pressed, repeat and held at its top, and
`battle_turn_step` reads pressed and repeat and, in phases 5 and 8, the main stick (`game_pad_get_stick`). The card menu reads port 0 too. The battle never reads Z or the C-stick's left and right: its C-stick use is up/down sliding the top row of HP plates (3.6, "Where the HUD puts each side"), and L and R page the info window.

The analog sticks pass two clamps each frame. `HSD_PadRenewStatus` first runs HSD's own `HSD_PadClamp` with the defaults
of `HSD_PadInit` (`default_libinfo_data`: type 0, no shift, maximum 127, minimum 0), a radial clamp: a stick pair longer than 127 is
scaled onto the circle of 127 in floats and truncated (raw 127,83 becomes 106,69). Then `game_pad_adjust_sticks` (stick mode 2, set by
`game_pad_init`) runs the SDK's `PADClamp` on the copy: a dead zone of 15 taken off each axis, then an octagon with integer division
(edge 72 and corner parameter 40 for the main stick, 59 and 31 for the C stick), and the triggers less 30, at most 150. So 106,69 is
48,28 and a part push of 64 is 49; the map pointer moves by these values (3.5).

`math_sin` is a table sine (16-bit angle, `0x4000` = 90 degrees, 1,024 floats; cosine = sine + `0x4000`). Effect modules call it
about 6,600 times.

---

## 3. Game systems

### 3.1 Title, the main menu and the attract demo

The title ([title.c](../src/game/title.c), `TitleState` at `0x801D108C`, `title_update`) is a state machine. It plays
the intro sound `0x103D`; the opening movie runs with it when the movie file is available, and START skips the movie from movie
frame 240. Then it fades the three title models in and runs the logo animation (15 fade keyframes over 0x15E frames, looping from
frame 0x122). START during the logo starts the title jingle `0x1001` and, after frame 0x104, opens the main menu.

The main menu offers NEW GAME / LOAD GAME. NEW GAME leads to STORY / CHALLENGE, then a difficulty/story list, a memory-card screen
and a hero-select screen with the three models (Yugi, Seto, Joey; the picked model plays an animation). From the state numbers, STORY
replaces the scene with the hub (5), CHALLENGE pushes the card menu (2) and LOAD GAME goes through the card screen (all inferred).
The third hero needs the other two story-clear bits set (`STORY_CLEAR_*` in `GameData`; the select screen has two or three entries).
Starting a further story gives the start monsters, and the enemy armies get +30 levels per story already cleared (4.5).

**Which stories are offered, exactly** (checked in `title_update` and the HUD pass `title_draw_hud`). The hero select (title
state 14, `sel[2]` = 0 Yugi, 1 Seto, 2 Joey) lists three entries when `(GameData.story_clear & 3) == 3` and two otherwise; both the input
(the wrap of `sel[2]`) and the draw test exactly that expression, and nothing else gates a hero. Seto (story 1) therefore needs nothing:
he is always the second entry. Joey (story 2) needs bits 1 (Yugi) and 2 (Seto); his own bit 4 is not looked at here.

- **NEW GAME** never shows Joey: A on NEW GAME (state 4) calls `game_data_init`, which clears `story_clear` with the rest of `GameData`, before
  the hero select is reached (states 5, 9 and 10: STORY, the card check, then 14), and the pick (state 18, `sel[0]` 0) calls `game_data_init`
  again before `game_set_story(pick)` and start unit 0 (`start_unit_give(0)`).
- **LOAD GAME** (state 7, the card screen's result 2): with bit 4 (Joey's story cleared) set it shows a STORY / CHALLENGE menu (state 8;
  the only way to challenge mode from a save), otherwise it goes straight to state 19. STORY (state 19) continues the saved story at its
  hub when `mission` is below the story's count (`mission_setup_player` builds the army slots from the deployed marshals), and when the saved story
  is finished (`mission` = count, what the ending leaves) it opens the hero select instead. The pick there (state 18, `sel[0]` 1) keeps
  `story_clear`: `game_set_story(pick)`, then the further-hero set-up `game_next_hero_setup` (keeps roster, skill cards and gold; resets mission, flags
  and deployments; the new hero's start monsters at +30 levels per cleared story) and start unit 0.
- The only writer of the bits is the end of a story: the hub's skip record after the last mission (`hub_script_step`, `hub.c`:
  story 0 at mission 22, 1 at 21, 2 at 10, in hub mode 2) sets `story_clear |= 1 << story` before the clear-data save and the ending.
  The readers are the title (above), opcode 63 (any bit, 3.3) and the level bonus of `mission_setup_enemy`/`game_next_hero_setup` (30 per set bit 0..2).

So the earliest Joey is a save in which Yugi's and Seto's stories were both finished, loaded and continued past its ending. Setting
bits 1 and 2 of `story_clear` in a save (or in memory while the hero select is up) is enough to offer him; setting them in a save also
makes every later mission of that save a "later playthrough" (+30 enemy levels per bit, opcode 63's other branch).

After 15 logo loops (`TitleState.loops` = 0xF) the title plays sound `0x103E` and enters the attract mode, state 21. That state
alternates, by a flag, between re-entering the title in its opening state (replaying the movie) and starting a demo battle. The demo
draws random values from `HSD_Rand`, which is advanced per retrace, so every demo differs.

| Step | Call | Effect |
|---|---|---|
| player's units | `game_data_init`, then for i in 0..9 `start_unit_give(i)`, `marshal_set_army_slot(0, i, i)`, `army_slot_refresh(0, i, i, 1)` | formation *i* = the story's start unit *i* (its monsters become owned), turned into army slots |
| mission | `game_set_mission(rand 0..4)` | decides the enemy army (`mission_setup_enemy` builds it from `MissionDef`) |
| computer control | `battle_side_set_cpu(0, 1)`, `battle_side_set_cpu(1, 1)` | both sides AI (the side's `cpu`) |
| army slots | `battle_side_set_army_slot(0, rand 0..4)`, `battle_side_set_army_slot(1, 0)` | which `ArmySlot` fights |
| arena | `dbg_var_set(3, rand 0..9)` | `debug_var[3]` |
| time of day | `game_set_time_of_day(rand 0..2)` | `debug_var[7]`: lighting preset and the night ability (4.2) |
| go | `scene_request_push(3, 0)` | push the battle |

In that battle `battle_update` pops back to the title on START or after the first round (`order_head > 2`) and skips the results.

Details: [title.h](../include/game/title.h) (states), [title.c](../src/game/title.c).

### 3.2 The mission hub (scene 5)

The hub ([hub.c](../src/game/hub.c), `HubScene` at `0x80195DC8`) is the story map between missions. It shows a
640x480 picture with up to 20 location icons (`g_hub_icons`) switched by the story script, the intro text, and a menu: A opens the
card menu (push 1), Y the sound options, Z saves, and START begins the mission (push 6), which is refused if a deployed marshal has
no monsters.

The hub runs the mission's story script with its own interpreter (`hub_script_step`), reading the same `.lsc` file as the map (3.3):
dialogue windows, movies, fades, army changes and icons. After a story's last mission it runs the card save screen and the ending
movie, then returns to the title. Timers count ticks (intro text 60/90/120, window alpha +8 or +0x10 per tick, icon blink
`frame_count % 30`), and input is pad 0 only.

**The two entry points (`HubScript.entry_a`/`entry_b`).** `hub_on_script_loaded` converts both header words to command indices:
`entry_a` from `0x128` (the hub's resume point) and `entry_b` from `0x12A` (the map part). The hub uses only `entry_a`, and only when
`GameData.flags` bit 1 (value 2) is set, which the end-of-section skip of the hub intro sets the first time it is reached (mode 2); later entries of
the same mission (`hub_enter` again, for example after the mission was lost: the map pops without clearing the flags) resume there in mode 2 instead of replaying the intro from
command 0. Bit 1 is cleared with all of `GameData.flags` when a mission is won (`map_update`: `game_set_flags(0)`, mission + 1), so every
mission starts at command 0. The map uses `entry_b` (`map_on_script_loaded` recomputes it): the debug and challenge start begins three
commands before it, the mode-4 skip jumps back to it, and units move and engage only while the pc stands on it (3.5).

**The ending script (one per story).** The extra script of each story is its ending: `hub_enter` and `hub_script_step` treat mission
index 22 (Yugi), 21 (Seto) and 10 (Joey), one past the last `MissionDef`, as the story's end, and those indices load `y23.lsc`, `s22.lsc`
and `j11.lsc`. For them `hub_enter` skips the mission title text (hub mode 0 at once instead of 4). The script (10 to 30 commands: a
sound, opcode 40's dialogue host, a cut-scene in `Y23`/`S22`, dialogue in `J11`) runs from command 0 because the win that led there
cleared `GameData.flags`; at its end-of-section skip in mode 2 the hub sets the story's bit in `GameData.story_clear`, runs the card save
screen (`card_screen_start(4)`) and then plays the ending event 8010/0, 8010/10 or 8010/20 by story (hub mode 9) and goes to the title.
That branch never sets `GameData.flags` bit 1 (value 2), so the hub menu (it needs that bit) never opens, START cannot push the map, and the two entry
words (`0xFFF0` and 0 in all three files; as indices 4076, past the 0x400 commands, and -19) are computed and never used.

**What fixes a story's length.** The hub does not read `mission_counts` (4.5): `hub_enter` and `hub_script_step` each
compare `(story, mission)` with their own three constants (22, 21, 10), and the ending event of mode 9 is a `switch` on the story
(`evt_start_id` of `0x04C63AA0`, `0x04C63AAA`, `0x04C63AB4`). The script of mission *m* is always the file `y%02d.lsc` (`s`, `j`) of
*m* + 1, built in `hub_enter`; the map scene builds the same name only when it comes back from a battle (`map_enter` in mode 9), and
otherwise runs the copy the hub loaded. The title of the hub's intro is message `0x658` / `0x66F` / `0x685` + mission (4.7). For the
ending index `mission_get_stage` returns 0 (out of range), so the ending's hub loads stage 0's terrain files. On a fresh entry (bit 1 of
`GameData.flags` clear) the hub starts black (`fade.alpha` 0x80, no direction bit) and stays black until the script's opcode 13 or 14
fades in, so every mission's hub part has one. The location icons are a fixed table of 20 positions and image indices (`g_hub_icons`,
`.data` 0x80182330); the draw loop tests only bits 0-19 of `icon_mask`, so an opcode 37 icon of 20 or more marks nothing. An icon is
not a marker but a picture of a whole region of the world map (image `image`, 1 to 19, of image group 0, category 2: the hub's
`SYSTEM.MRG` set, whose image 0 is the map itself), drawn with its top-left corner at the table's (x, y) on the 640 x 480 picture and
tinted green (`0x10, 0x80, 0x10`); its alpha blinks between 0 and 0x40 in steps of 8 per frame, down while `frame_count % 30` is below 15
and up after, so it is invisible for part of every half second (two pictures taken a multiple of 30 frames apart can both miss it).

Details: [hub.h](../include/game/hub.h), [game-structs.md](game-structs.md) 4.15; every bit of `GameData.flags` is in the table in 3.10.

### 3.3 Missions: the script file and its interpreter

A mission is one `.lsc` file: `y01`-`y23` for Yugi, `s01`-`s22` for Seto and `j01`-`j11` for Joey. Each is 0x4130 bytes
(`MissionScript` in [map_types.h](../include/game/map_types.h)). `GameData.story` and `mission` index three `MissionDef` arrays (22, 21 and 10
entries). Each story has one more script than `MissionDef` entries: the story's ending, run by the hub only (`Y23`, `S22`, `J11`; 3.2 "The ending script").

| Offset | Content |
|---|---|
| `0x00` | header: byte 0 non-zero (1 or 12 on the disc; `map_update` tests only for non-zero) plays the dawn and dusk cues (06:15, 18:45) during the mission, byte 1 not read (it matches the mission's number in its story only in y01-Y17: Y18-Y23 and S20-S22 hold 17, the other S and J scripts 1, J09 0), start day/hour/minute at +2..+4, end (time limit) at +5..+7, byte 8 unknown, seven facility prices / 10 at +9..+0xF (`MapScene.facility_price`), byte 0x10 unknown |
| `0x11` | eight 0x11-byte node records (bases: owner 0 player / 1 enemy / 2 third party / 0xFF unused, the base attitude stored as `attitude`, kind (1 = headquarters), two facility kinds (1-7 Anti-Air Cannon, Anti-Ground Cannon, Barricade, Healer, Watch Tower, Trade Union, Supply Unit, as the seven header prices; 0xFF none), value / 10 (gold), a skill card id stored as `reward_card` (the player gets it, with the value in gold, the first time a player unit takes the base: `skill_card_add` when below 0x3D, 0xFF none), event chance in percent, three shop skill ids (0xFF none), then six bytes that nothing reads except the very last of node 7: `ScriptNode.unused[5]` (+0xB..+0xF) are read by no function and are zero in all 448 node records on the disc, `clear_gold10` (+0x10) is read only for node 7, by opcode 39, as the reward gold at 0x98), then three reward skill ids (0xFF none, at 0x99), `win_msg[3]` at 0x9C and `lose_msg[3]` at 0xA2 (u16 victory and defeat condition message ids, 0xFFFF none) |
| `0xA8` | sixteen 8-byte unit placements: mode 0 = in a base, mode 1 = on the map at s16 (x, z) |
| `0x128`, `0x12A` | two u16 entry points: `0x128` where the story hub resumes (the skip record that ends the intro, 3.3 "How a script runs"), `0x12A` the start of the map part (the interpreter begins three commands earlier on the debug and challenge path); 0xFFF0 or 0 = none |
| `0x12C` | four bytes, always `00 00 00 5A`, not read |
| `0x130` | 0x400 commands of 16 bytes: `u8 kind` (0 command, 0x4C marker whose u16 at +2 is the script mode, 0xFF end-of-section skip; any other kind acts as opcode 0), `u8 op`, 14 argument bytes (reference table below) |

16-bit fields are big-endian. The map interpreter is `map_script_step` ([map.c](../src/game/map.c)); the hub has a
subset. The context (`MapScriptCtx`/`HubScript`, `0x80195F7C`) holds the pc, the current command, 16 flag bytes, a return stack and a
wait counter. Jumps are file offsets. Sixteen condition opcodes carry a "taken" and a "not taken" offset: 0 falls through, 0xFFFF
returns, and anything else is a call.

**Command reference** (audited against `map_script_step` and `hub_script_step` and their callees). Conventions:
- `bN` is the byte at offset N of the 16-byte command (N = 2..15; the community writes the command as `00 34 ...`, so `00 34` is
  opcode 0x34 = 52, and `b2` is the third byte). `wN` is the big-endian u16 at bytes N, N+1, and `sN` is that value read signed.
- **Target**: a byte offset in the file. Commands are at `0x130 + 16 * index` (`map_script_offset_to_index`: `(offset - 0x130) / 16`).
  For a condition or a battle result, 0 means go on with the next command, 0xFFFF means return (as opcode 30), and any other value
  calls that offset (the next command's offset is pushed; 3.3 "How a script runs").
- **Unit** `(group, index)`: `g_map_units[group][index]`, group 0 = player units, 1 = enemy units, 2 = bases; index 0-7. A unit's index
  is also its army slot (`ArmySlot`), and units occupy model slots `group * 8 + index`. **Side**: 0 player, 1 enemy, 2 third party (base
  owners only; `MAP_OWNER_*`). **Base**: node index 0-7 of the header's node records.
- **Marshal id**: the marshal type (0..0x38, `Formation.marshal`, `MapUnit.id`; for example Yugi 55, Kaiba 27, Joey 1). **Marshal slot**:
  the index 0-9 of a player formation and of its marshal record in the current story (`GameData.player.marshals[story][slot]`). The
  story's start units (4.5) are numbered by marshal slot.
- **Monster id**: 0..0xBA (4.1). **Skill id**: 0..0x3C. **Message id**: a text id (4.7).
- **Flag**: one of the 16 script flag bytes (`HubScript.flag`), index 0-15. The index is not checked: 16-19 write `entry_a` and 20-23
  `entry_b` (the map's loop entry), higher ones the bytes after the context. All 16 flags are cleared when the map scene starts (`map_enter`
  without a battle return; `map_on_script_loaded` on the debug and challenge start) and when it ends (`map_update`, won or lost), so a
  flag set by the hub part of a script does not reach its map part.
- **Yields**: the command sets the yield bit (`GameData.flags` 0x400), so the interpreter stops for this frame. A command that does not
  yield is followed by the next one in the same frame. "Hub" says whether `hub_script_step` handles the opcode; every opcode it does
  not handle (and opcode 29, which it lists) yields forever there, as unknown opcodes do in the map.
- **Unread**: argument bytes no code reads (the authoring tool left whatever it had in memory there; see "How a script runs").
- **Code name**: the `SCRIPT_OP_*` (commands) and `SCRIPT_COND_*` (conditions 48-63) constant of [hub.h](../include/game/hub.h) the
  interpreters' `case` labels use; the record kinds are `SCRIPT_KIND_*` in [map_types.h](../include/game/map_types.h).

| Kind / opcode, code name | What it does | Operands | Waits | Hub | Unread |
|---|---|---|---|---|---|
| kind `0x4C` (marker) `SCRIPT_KIND_MARKER` | Block header: sets the script mode. `map_script_fetch` returns `0x4C6B` for it whatever byte 1 holds | `w2` script mode (0-3 the fixed sections, 4 the main loop, 5 and up the blocks) | no | yes; the hub sets the mode always, the map only while the mode is below 4 | 1 (always 0x6B), 4-15 |
| kind `0xFF` (skip) `SCRIPT_KIND_SKIP` | End of a section (`map_script_fetch` returns -1). Map: in mode 4 jumps back to `entry_b` (the main loop's start), in any other mode steps on; clears `MapScene.flags` bit 11 | none | yes, one frame | yes, different: in mode 2 it opens the card menu once and waits there for START (at a story's end it runs the ending, 3.2); in other modes it steps on | all |
| other kinds | `map_script_fetch` returns 0: handled as opcode 0 | none | forever | same | all |
| `0x00`-`0x0B` 0-11 | Not handled: the pc stays, so the script stops here for good (an all-zero unused record is one of these) | none | forever | same | all |
| `0x0C` 12 `SCRIPT_OP_CUTSCENE` | Cut-scene: starts event script `w2 * 10000 + w4` and waits until it ends (details below) | `w2` category, `w4` number (3.4) | yes, until the event ends; not on the frame it ends | yes, without the model reset | 6-15 |
| `0x0D` 13 `SCRIPT_OP_FADE_BLACK` | Fade with black | `b2` 0 = fade out to black (ends when the fade alpha reaches 0x80), 1 = fade in from black (ends at alpha 0), any other value never ends; `b3` frames: the alpha moves `0x80 / b3` (integer) per frame, 0 divides by zero (7.1) | yes, every frame including the last | yes | 4-15 |
| `0x0E` 14 `SCRIPT_OP_FADE_WHITE` | Fade with white | as 13 | yes | yes | 4-15 |
| `0x0F`-`0x11` 15-17 `SCRIPT_OP_NOP_15`..`_17` | No-ops: step on | none | no | no | all |
| `0x12` 18 `SCRIPT_OP_FLAG_RANDOM` | Flag `b2` = random 0..`b3` (`HSD_Rand() % (b3 + 1)`) | `b2` flag, `b3` maximum | no | no | 4-15 |
| `0x13` 19 `SCRIPT_OP_CLOCK_BACK` | Sets the clock back by `b2` days, `b3` hours, `b4` minutes; seconds become 0, and the time left (and `time_total`) is recomputed from the unchanged end time, so the time limit grows by that amount. No check against going below day 0 | `b2` days, `b3` hours, `b4` minutes | no | no | 5-15 |
| `0x14` 20 `SCRIPT_OP_DAMAGE_SLOT` | Damages the three monsters of an army slot: each loses `b4`% of its max HP (`hp_max * b4 / 100`, truncated), never below 1 HP (the test is `hp > dmg`, else hp = 1, so a monster at 0 HP is set to 1). Used by no script on the disc | `b2` side (0, 1), `b3` army slot (0-7; out of range does nothing), `b4` percent | no | no | 5-15 |
| `0x15` 21 `SCRIPT_OP_DAMAGE_BASE` | The same for every unit in base `b2`'s garrison (army slots of the base's owner) | `b2` base, `b3` percent | no | no | 4-15 |
| `0x16` 22 `SCRIPT_OP_DIALOGUE` | Dialogue (details below) | `b4` window (0-2; 3 empties all three), `w2` message id (0xFFFF = none), `b5` portrait group (0 marshal, 1 monster), `w6` portrait (marshal id or monster id loaded by 43; 0xFF and up = none) | yes, until the player presses A (or with 0xFFFF until the windows stop moving) | yes, same | 8-15 |
| `0x17` 23 `SCRIPT_OP_CAMERA_BASE` | Camera focus to a base (details below) | `b8` base, `b9` frames | yes, every frame | no | 2-7, 10-15 |
| `0x18` 24 `SCRIPT_OP_CAMERA_POINT` | Camera focus to a point (details below) | `s2` x, `s4` y (height), `s6` z, `b14` frames | yes, every frame | no | 8-13, 15 |
| `0x19` 25 `SCRIPT_OP_WAIT` | Wait: the command occupies `w2` + 1 frames; `w2` = 0 waits until no picture or texture load (`asset_load`, DVD category 3) is pending, for example after opcode 43 | `w2` frames | yes, every frame including the last | yes, same | 4-15 |
| `0x1A` 26 `SCRIPT_OP_BRIEFING` | Opens the briefing window (popup 0) on page `w2` and waits until the player closes it: after 10 frames it sets `GameData.flags` 0x100, and `map_input` steps the pc when A is pressed in map mode 3 (so opcode 40 on must be active) | `w2` page: 0 = the victory and defeat conditions (header `win_msg`/`lose_msg`), 1 = the results page (gold and skill cards; normally drawn by opcode 39) (`map_draw_briefing`) | yes, until closed | no | 4-15 |
| `0x1B` 27 `SCRIPT_OP_GOTO` | Goto `w2` (no stack). In the map, while the script mode is 3 (the set-up section), it also sets `GameData.flags` 0x4 (no reader found in the game code) and marks the menu panel for a redraw | `w2` target | no | yes, jump only | 4-15 |
| `0x1C` 28 `SCRIPT_OP_SET_FLAG` | Flag `b2` = `b3` | `b2` flag, `b3` value | no | yes | 4-15 |
| `0x1D` 29 `SCRIPT_OP_SET_FACILITIES` | Sets base `b2`'s two facility slots: slot 0 from `b3`, slot 1 from `b4`; a value 0-6 is stored as facility kind value + 1 (1 Anti-Air Cannon, 2 Anti-Ground Cannon, 3 Barricade, 4 Healer, 5 Watch Tower, 6 Trade Union, 7 Supply Unit), above 6 empties the slot. Kinds 1 and 2 (the cannons) get a random reload timer 0..3599 frames | `b2` base, `b3`, `b4` facility value (kind - 1) | no | no (listed, yields forever) | 5-15 |
| `0x1E` 30 `SCRIPT_OP_RETURN` | Return: pops the stack (at depth 0 it reuses entry 0) and clears `MapScene.flags` bit 11. During an engagement (map mode 9) it returns at once only before engage frame 90; later it yields each frame while the engagement runs on to its end (frame 120, map mode 0), then returns | none | only during an engagement after frame 90 | yes, plain return | 2-15 |
| `0x1F` 31 `SCRIPT_OP_RETURN_ALL` | Return to the first call site (depth 0, pc = stack entry 0); the same flag and engagement handling as 30 | none | as 30 | yes, plain | 2-15 |
| `0x20` 32 `SCRIPT_OP_ENGAGE_MARSHAL` | Engagement with a marshal's unit. Outside an engagement: the first player unit (index below the player unit count) that is out on the map and led by marshal id `b3` starts a field battle against enemy unit `b5` at once (no distance test: the enemy unit is moved to its header placement `8 + b5` and the battle takes the player unit's position and terrain), and the command yields; with no such unit it steps on. During any engagement (map mode 9, not only one this command started) it yields until engage frame 100 and then calls `w6` when the player won (`battle_get_winner() == 0`; the call sets `MapScene.flags` bit 11) or `w8` otherwise (lost or drawn) | `b3` marshal id, `b5` enemy unit, `w6` won target, `w8` lost target | yes, while a battle starts or runs | no | 2, 4, 10-15 |
| `0x21` 33 `SCRIPT_OP_ENGAGE_POINT` | Engagement at a point: the first player unit out on the map whose distance to the point (x `s2`, z `s4`, height from the terrain) is at most `w6` + its radius battles enemy unit `b10`, which is moved to the point. Results as 32 | `s2` x, `s4` z, `w6` range, `b10` enemy unit, `b11` arena kind (0xFF = the terrain under the player unit), `w12` won, `w14` lost | as 32 | no | 8-9 |
| `0x22` 34 `SCRIPT_OP_ENGAGE_BASE` | Engagement at a base: when base `b2`'s first garrison entry is not 0xFF, that unit (taken as a player unit index: the command assumes the base holds player units) battles enemy unit `b4` at the base; the arena comes from the base's node type (`map_base_arena`, 4.6). Results as 32 | `b2` base, `b4` enemy unit, `w6` won, `w8` lost | as 32 | no | 3, 5, 10-15 |
| `0x23` 35 `SCRIPT_OP_GIVE` | Give. `b4` = 0: monster `w2` at level `b5` (its roster record is rebuilt: `roster_init_from_def`, then owned and seen); `b6` nonzero shows the "has joined your army" popup (window 1), and the script pauses until it is closed (`MapScene.flags` bit 0). `b4` = 1: skill card `w2` (`skill_card_add`, 0..0x3C). Any other `b4`: the current story's start unit `w2` (0-9, `start_unit_give`: formation slot `w2` gets that marshal and monsters, the marshal is unlocked, the monsters owned) | `w2` id, `b4` mode, `b5` level, `b6` popup | only with the popup | yes, without the popup (`b6` ignored) | 7-15 |
| `0x24` 36 `SCRIPT_OP_REMOVE` | Remove. `b2` = 0: marshal slot `b3` (0-9, current story) is undeployed (`army_slot` 8) and locked; its formation is kept. Otherwise: monster id `b3` is taken out of all 10 player formations, its roster formation set to unassigned (10), its owned flag cleared (seen stays) | `b2` mode, `b3` marshal slot or monster id | no | yes, same | 4-15 |
| `0x25` 37 `SCRIPT_OP_ICON_SHOW` | Shows location icon `b2` (bit `b2` of `HubScene.icon_mask`, 20 icons) | `b2` icon | no | hub only (the map yields forever) | 3-15 |
| `0x26` 38 `SCRIPT_OP_ICON_HIDE` | Hides location icon `b2` | `b2` icon | no | hub only | 3-15 |
| `0x27` 39 `SCRIPT_OP_END_MISSION` | End of the mission; sets map mode 4. `b2` = 0, lost: `MapScene.flags` bit 12, so the map scene ends on the next frame (back to the hub, same mission). Otherwise won: on the first frame sound `0x1037`, the fanfare, gold and skill-card rewards ("Mission rewards" below) and the results page; after 10 frames `map_input` ends the scene when A is pressed (a press before the window's timer passes 0x50 frames only sets it to 0x50). The pc never moves | `b2` result (0 lost, else won) | yes, until the scene ends | no | 3-15 |
| `0x28` 40 `SCRIPT_OP_SCENE` | Script scene on/off. `b2` nonzero: closes the play windows (radar, selection panel, status, unit info, base menu), resets the camera's unit cycle, sets map mode 3 (input then goes to opcode 26's window) unless an engagement block runs (`MapScene.flags` bit 11), and starts the dialogue host `evt_start(-1)` that opcode 22 needs. `b2` = 0: the radar comes back, map mode 0 (play) unless bit 11, `evt_stop()` | `b2` on/off | no | yes, only `evt_start(-1)` / `evt_stop()` | 3-15 |
| `0x29` 41 `SCRIPT_OP_ENEMY_SQUAD` | Enemy squad: builds enemy formation and army slot `b3` (unit 1, `b3`) from the command, loads the marshal portrait, the monster pictures and the first monster's model (model slot `8 + b3`). The unit is left off the map (flags 0): 44 switches it on and 45 places it. Spans two records: bytes 16-20 are the second record's bytes 0-4 (so its kind byte holds monster 3's level), and the command ends with pc + 2. Monster id 0xFF = none (written back into the loaded script as 0xBB, 7.1); each skill's uses come from its `SkillDef` (0 for an id without one). Levels are the script's own (no +30 per cleared story, see opcode 63 below) | `b3` formation / unit (0-7), `b4` marshal level, `b5` marshal id; monster 1: `b7` id, `b6` level, `b8` `b9` `b10` skills; monster 2: `b12` id, `b11` level, `b13`-`b15` skills; monster 3: `b17` id, `b16` level, `b18`-`b20` skills | no on the first frame, then yes until the loads are done | no | 2, 21-31 (second record bytes 5-15) |
| `0x2A` 42 `SCRIPT_OP_PLAYER_UNIT` | Player unit from a formation: first `start_unit_give(b4)` (formation `b4` is set up from the story's start unit `b4` and its marshal unlocked: Seto's S04 brings Pegasus (slot 2) and the Labyrinth Ruler (slot 3) in this way), then army slot `b3` of side `b2` is built from formation `b4` and stored in player unit `b3` (always group 0); loads the portrait, the pictures and the first present monster's model (model slot `b3`). The unit stays off the map until 44 and 45 | `b2` side (0 in practice), `b3` unit / army slot, `b4` marshal slot (= start unit) | no on the first frame, then yes until model and picture loads are done | no | 5-15 |
| `0x2B` 43 `SCRIPT_OP_LOAD_PICTURE` | Loads a picture: `b4` = 0 the marshal portrait of marshal id `w2` (`Texture/5_general/c%03d`, image group 5), otherwise the card picture of monster id `w2` (`1_picture/m%03d` by card number, image group 1). Pictures only, no model. A dialogue shows a face only for a portrait loaded this way; it does not wait, so scripts follow it with opcode 25 `w2` = 0 | `w2` id, `b4` 0 marshal / else monster | no | yes, same | 5-15 |
| `0x2C` 44 `SCRIPT_OP_UNIT_ON` | Switches unit (`b2`, `b3`) on (`MapUnit.flags` bit 0) and adds 1 to that side's unit count. The loops over units stop at the count, so units are expected to be switched on in index order (inferred from the loops) | `b2` side (0 player, else enemy), `b3` unit | no | no | 4-15 |
| `0x2D` 45 `SCRIPT_OP_UNIT_PLACE` | Places unit (`b2`, `b3`). `b4` = 0: into base `b5` (garrisoned and hidden; out of the garrison of the base it was in, if any; a unit that is switched off stays off, one that is on enters the base through `map_unit_enter_base`). `b4` nonzero: onto the map at (`s6`, `s8`) = (x, z), height from the terrain, visible, `flags` bit 0 set (the unit count is 44's), out of its old garrison only when it was switched off (a unit already on keeps its `base` and garrison entry), walking to the position unit (`b10`, `b11`) has now (copied once; group 2 = a base). Both: the unit's `id` becomes its formation's marshal, its movement kind, speed and radius come from its first monster, its ground ring is coloured by `b2` (0 green, 1 red, 2 orange) | `b2` group, `b3` unit, `b4` mode, `b5` base; map mode: `s6` x, `s8` z, `b10` target group, `b11` target index | no | no | 12-15 (mode 0 also 6-11) |
| `0x2E` 46 `SCRIPT_OP_UNIT_REMOVE` | Removes unit (`b2`, `b3`): clears it, hides its model and subtracts 1 from that side's unit count | `b2` side, `b3` unit | no | no | 4-15 |
| `0x2F` 47 `SCRIPT_OP_ENEMY_AI` | AI of enemy unit `b2` (`map_enemy_ai`, 3.5): `ai_kind` = `b3` (0 goes to base `b5`, or stands still when `b4` is nonzero; 1 attacks the nearest player base or unit; 2 goes to base `b5`, or to the nearest player base once `b5` is a third party's, or chases a player unit), `ai_state` = `b4` (0 = aim at bases, else at player units), `ai_target` = `b5` (base index for state 0, player unit index otherwise) | `b2` enemy unit, `b3` kind 0-2, `b4` state, `b5` target | no | no | 6-15 |
| `0x30` 48 `SCRIPT_COND_MIDNIGHT` | Condition: the clock is at 00:00:00 (any day) | `w2` yes, `w4` no | no | no | 6-15 |
| `0x31` 49 `SCRIPT_COND_TIME_UP` | Condition: day, hour and minute equal the header's end time (the time limit) | `w2` yes, `w4` no | no | no | 6-15 |
| `0x32` 50 `SCRIPT_COND_BASE_OWNER` | Condition: base `b2` is owned by side `b3` | `b2` base, `b3` side (0-2), `w4` yes, `w6` no | no | no | 8-15 |
| `0x33` 51 `SCRIPT_COND_ENGAGE_AT_BASE` | Condition: an engagement (map mode 9) at base `b6` runs (`MapScene.sel_node`; 0xFF = a battle in the field). The "yes" call sets `MapScene.flags` bit 11 (the engagement count waits for the block) | `w2` yes, `w4` no, `b6` base | no | no | 7-15 |
| `0x34` 52 `SCRIPT_COND_FLAG_EQ` | Condition: flag `b2` equals `b3` | `b2` flag, `b3` value, `w4` yes, `w6` no | no | no | 8-15 |
| `0x35` 53 `SCRIPT_COND_ENGAGE_UNITS` | Condition: an engagement runs whose player unit is led by marshal id `b3` (0xFF = any) and whose enemy unit is `b5` (0xFF = any); "yes" sets bit 11 as 51 | `b3` marshal id, `b5` enemy unit, `w6` yes, `w8` no | no | no | 2, 4, 10-15 |
| `0x36` 54 `SCRIPT_COND_UNIT_NEAR` | Condition: a unit of side `b8` led by marshal id `b9` (0xFF = any) is within `w6` + its radius of the point (x `s2`, z `s4`, height from the terrain). All 8 units of the side that are on the map are checked, not only those below the count; with `w10` = 0 a hit does not end the command (7.1) | `s2` x, `s4` z, `w6` range, `b8` side (0, 1), `b9` marshal id, `w10` yes, `w12` no | no | no | 14-15 |
| `0x37` 55 `SCRIPT_COND_UNIT_IN_BASE` | Condition: base `b4` is owned by side `b2` and unit `b3` is in its garrison | `b2` side, `b3` unit, `b4` base, `w6` yes, `w8` no | no | no | 5, 10-15 |
| `0x38` 56 `SCRIPT_COND_BASE_COUNT` | Condition: the number of bases (of the map's node count) owned by side `b2` equals `b3`. A side above 2 reads past the three counters | `b2` side (0-2), `b3` count, `w4` yes, `w6` no | no | no | 8-15 |
| `0x39` 57 `SCRIPT_COND_CLOCK` | Condition: the clock is at day `b2` (15 = any day), hour `b3`, minute `b4` | `b2` day, `b3` hour, `b4` minute, `w6` yes, `w8` no | no | no | 5, 10-15 |
| `0x3A` 58 `SCRIPT_COND_MARSHAL_UNLOCKED` | Condition: player marshal slot `b2` is unlocked in the current story (`marshal_is_unlocked(0, b2)`; a slot outside 0-9 counts as no) | `b2` marshal slot, `w4` yes, `w6` no | no | no | 3, 8-15 |
| `0x3B` 59 `SCRIPT_COND_MONSTER_OWNED` | Condition: the player owns monster id `w2` (`monster_is_owned`; ids without a roster record count as no) | `w2` monster id, `w4` yes, `w6` no | no | no | 8-15 |
| `0x3C` 60 `SCRIPT_COND_UNIT_DEFEATED` | Condition: a unit is defeated (`MapUnit.flags` bit 4). `b2` = 0: any player unit (index below the count) led by marshal id `b3`; `b2` nonzero: unit (`b2`, `b3`) | `b2` side, `b3` marshal id (side 0) or unit index (side 1), `w4` yes, `w6` no | no | no | 8-15 |
| `0x3D` 61 `SCRIPT_COND_UNIT_HAS_MONSTER` | Condition: a player unit led by marshal id `w2` has monster id `w4` in its army slot (quirks with a 0 target: 7.1) | `w2` marshal id, `w4` monster id, `w6` yes, `w8` no | no | no | 10-15 |
| `0x3E` 62 `SCRIPT_COND_CANNON_FIRED` | Condition: a cannon of an enemy-owned base has fired at a player unit since the last test (`MapScene.cannon_flags` bit 11, set by `map_cannon_update` when an enemy base's facility 1 or 2 finds a target; the test clears it) | `w2` yes, `w4` no | no | no | 6-15 |
| `0x3F` 63 `SCRIPT_COND_STORY_CLEARED` | Condition: at least one story is cleared (`GameData.story_clear != 0`, `game_get_story_clear`). The targets are the reverse of the others: `w2` is "no", `w4` "yes" | `w2` no, `w4` yes | no | no | 6-15 |
| `0x40` 64 `SCRIPT_OP_SOUND` | Plays sound `w2` (`snd_play`, 6.3) | `w2` sound id | no | yes | 4-15 |
| `0x41` 65 `SCRIPT_OP_COPY_HP` | Copies HP: each of the three monsters of unit (`b4`, `b5`) gets the current HP of the same-position monster of unit (`b2`, `b3`), clamped to its own max; nothing when either unit has no army slot | `b2` `b3` source unit, `b4` `b5` destination unit | no | no | 6-15 |
| `0x42`-`0xFF` 66-255 | Not handled (as 0-11) | none | forever | same | all |

The conditions (48-63) never yield, and a target that is not taken costs nothing, so a polling loop of conditions runs all of them every
frame until it reaches its closing skip record. Details: [map_types.h](../include/game/map_types.h), [game-structs.md](game-structs.md) 4.4.

**Operands of opcodes 12, 22, 23 and 24 (read from `map_script_step`, `hub_script_step` and the `evt_*` callees).** `bN`/`wN` are
the byte / big-endian u16 at byte N of the 16-byte command.
- **12, cut-scene.** On its first frame (`GameData.flags` bit 7 clear) it calls `evt_start_id(w4 + w2 * 10000)`: the id is the event
  script's `category * 10000 + number` of 3.4, so `w2` is the category and `w4` the number. `evt_start_id` searches the 51-entry id table
  and starts that script (replacing any running one, such as opcode 40's dialogue host). The command yields every frame until
  `evt_is_running()` (`evt_state.pc != NULL`) is 0. An unknown id starts nothing, so the command ends at once when no event script runs,
  but waits for the running one when opcode 40's host is on (which only opcode 40 stops, unless script -1 ends by itself: a likely hang
  for a mod, not tested). In the map it then sets `MapScene.flags` bit 30 (the clock model's frame is resynced on the next draw, 3.5), puts
  the eight base models (slots `0x1E + i`) back at their base's position and rotation at scale 2 and the pointer model (slot `0x27`) at
  scale 5, because a cut-scene may have moved them; the hub's copy does none of this. Bytes 6-15 are not read. On the disc 43 distinct ids
  are used, every one of them in the table (categories 1000 to 6101 and 9000/3..5); the table ids no script uses are 0, 10/0, the hub's
  three endings 8010/0, /10, /20 and the battle's 9000/0..2.
- **22, dialogue.** On its first frame it calls `evt_talk(b4, w2, kind, w6, 1)`: `b4` is the window (0-2, the three dialogue windows of
  the event layer; any other value, 3 on the disc, empties all three windows); `w2` the message id (0xFFFF = no text: the window's text
  fades out); `b5` picks the portrait's image group, 0 = group 5 (marshal portraits, loaded by opcode 43 with `b4` = 0) and 1 = group 1
  (monster pictures, opcode 43 otherwise; drawn narrower, 0x58 wide, with an extra 96 x 96 inner frame); `w6` is the portrait's index in that
  group (the id given to opcode 43; 0xFF or more = no portrait). The last argument is always 1: the map and the hub always use the 608-pixel
  wide frame. A `b5` other than 0 or 1 leaves `kind` uninitialised (a stale register; no script on the disc has one: 1,826 commands with 0,
  134 with 1). `evt_talk` does nothing unless an event script runs, which is why dialogue blocks are bracketed by opcode 40 (`evt_start(-1)`,
  `evt_stop`). The command then waits: with a message until the player has pressed A on it (`evt_portrait_selected() == 0`; the event
  layer's wait command 8 closes the text and clears the selection), with 0xFFFF until no window is still opening or closing
  (`evt_window_busy(-1) == 0`). All 391 commands with window 3 on the disc have message 0xFFFF ("close every window and wait"). Bytes 8-15
  are not read (on the disc they hold ASCII fragments such as "command").
  **Which portraits are there without opcode 43.** The map scene loads them itself: `scene_register_assets(6)` loads the portrait (group 5)
  of the marshal of every army slot of both sides and the card picture (group 1) of each of their roster monsters, and
  `scene_unload_assets(6)` releases groups 1, 2, 5 and 6 when the map ends. The story hub (scene 5) loads none. So a map dialogue can
  show the face of any marshal in the two armies with no opcode 43 (the 56 scripts have 627 map dialogue commands whose face no command
  of the script loads), while a hub dialogue shows a face only after an opcode 43 for it (every hub part on the disc loads its faces
  first).
- **23 and 24, camera moves.** The first frame sets the camera timer to the frame count (`b9` for 23, `b14` for 24), sets `MapScene.flags`
  bit 24 (the pointer's screen position is recomputed every frame while the camera moves, `map_pointer_update`), clears the pointer's flag
  bit 10 and resets the unit cycle (`MapCamera.cycle_index = 0`); every later frame moves the camera's focus point a 1/timer part of the
  remaining way (`vec_step_toward`, so a straight line at constant speed) to the target: for 23 the position of base `b8`
  (`g_map_units[2][b8]`), for 24 the point (s16 `w2`, `w4`, `w6`) = (x, y, z), y being the height. When the timer is 0 the command clears
  bit 24 and steps on; it yields every frame, the last one too. A count of 0 ends the command on its first frame without moving the camera.
  Not read: bytes 2-7 and 10-15 of 23, bytes 8-13 and 15 of 24. In 24 the u16 at byte 8 is always 400, 450 or 600 on the disc (39 commands),
  and 23 has the same values (or 0) at byte 2; they look like a camera distance (the player's zoom range is 100 to 700) that the
  authoring tool stored and the game never reads (inferred; the camera distance is not changed by either command).

**How a script runs.** The file is read by two interpreters that share one context (`HubScript`/`MapScriptCtx` at `0x80195F7C`: command index `pc`,
script mode, call stack depth `sp`, wait counter, 16 flag bytes). The story hub (`hub_script_step`) runs it first and knows only 12, 13, 14, 22, 25,
27, 28, 30, 31, 35, 36, 37, 38, 40, 43, 64 and the end-of-section record; any other opcode makes it yield forever. On the hub's first entry
for a mission it starts at command 0 in mode 0; later entries (`GameData.flags` bit 1, value 2) resume at the hub entry point in mode 2. The map
scene (`map_script_step`) carries on from where the hub stopped, with all the opcodes. Each frame the map update calls it in a loop until a command
yields (sets bit 0x400 of the state word, `game_set_flags`): the waiting commands (12-14, 22-26, 30-35, 39, 41, 42, the end-of-section record and
any unknown opcode) can yield (30 and 31 only during an engagement, 35 only with its popup); markers, 15-21, 27-29, 36, 40, 43-47, the conditions
48-63 (and the calls they make), 64 and 65 never do.
So a jump or call to its own command, or any loop without a yielding command, freezes the game inside one frame (seen in a test: a raw
16-byte insert in `y01` shifted the set-up part's closing `goto` so that it pointed at itself, and the game stopped at the end of the briefing).

A command is 16 bytes: `kind`, `op`, 14 argument bytes. Kind 0 is a command, kind 0x4C a **marker** (a block header: the halfword at +2 becomes the
script mode while the mode is below 4; the map's main loop sits behind the marker of mode 4, the blocks it calls carry markers of mode 5 and up),
kind 0xFF a **skip** record that ends a section (`map_script_fetch` returns -1: in the hub at mode 2 it waits there until the player presses START and
opens the card menu once; in the map at mode 4 it jumps back to the map entry point (so the commands in front of it are the polling loop), in any other
mode it moves on). A mission file has this shape: markers of mode 0 and 1 with empty sections, mode 2 holding the hub intro (dialogues, models,
icons) that ends in a skip, mode 3 the map set-up (enemy AI, camera, fade, briefing popup) that ends with a `goto` to the mode 4 marker, the polling
loop of conditions that each call a block, and the blocks (each ends with a return). Opcode 27 jumps (no stack); a condition target is 0 = fall
through, 0xFFFF = return, anything else a **call**: the address after the condition is pushed on a four-entry stack (`HubScript.stack`; a fifth call
writes into flag bytes 0 and 1) and the target runs until opcode 30 pops it (31 drops the whole stack and returns to the first call site). Targets are
byte offsets in the file (`map_script_offset_to_index`: `(offset - 0x130) / 16`). Unused records are all zero and make the interpreter yield forever (it does nothing
for opcode 0), so every block must end in a return, a jump or a skip. Because a marker sets the mode only while it is below 4, a block
headed by a marker of mode 5 or more that the set-up part (mode 3) calls leaves the mode at that value for the rest of the mission: the
mode 4 marker no longer resets it, and the main loop's skip (a jump back only in mode 4) runs on into the command after it (seen in a test).
Inserting commands anywhere is otherwise safe when every target is recomputed: a 0x4130-byte file with 11 new commands in the middle of
`y01` (one in the set-up part, a 10-command block between the main loop and its blocks) played mission 1 to its win unchanged, also
on the console version from a patched disc image (Dolphin). The scripts are plain data, the bytes of a command that no opcode reads are
whatever the authoring tool had in memory (ASCII fragments of its own file names, float bit patterns): they are not zero, and not meaningful.
Some unread bytes are regular in all 56 files: byte +1 of every marker is 0x6B (819 markers, so a marker starts with the bytes `4C 6B`, the
same pair as the save checksum constant 0x4C6B of 3.10), a skip record starts with five 0xFF bytes (284 records), the last byte of nodes 0-6
is the node number + 1, and the first two bytes of placement P are the side (0 for P 0-7, 1 for 8-15) and P. On the USA disc every `.lsc`
starts at a multiple of 16 bytes in the image (offsets `0x352732F0` for `J01` to `0x57053EC0` for `Y23`).

**Monster operands in the 56 scripts.** Opcode 35 (give, `w2`) names 80 distinct monsters in 84 commands (26 more give
start units), opcode 36 (remove, `b3`) 76 in 100 (15 more remove marshals), opcode 41 (enemy squad, `b7`/`b12`/`b17`) 58 values in 101 commands; every monster id is at most 0xB0, the
squads use 0xFF ("none") 171 times and never a value of 0xB1..0xFE, and the 22 opcode-43 commands all load marshal portraits. The
unread bytes of these commands follow the rule above: opcode 36's bytes 4..15 start with `d2 07 00 00` in all 115 commands (16 different
runs after that), opcode 41's bytes 21..31 (in its second record) hold text fragments such as `_:(10comman`.

**Later playthroughs in the scripts (opcode 63).** `GameData.story_clear` holds one bit per finished story (Yugi 1, Seto 2, Joey 4,
set by the hub at a story's end). Opcode 63 only asks whether any bit is set, so the scripts know two cases: first playthrough or
later. 22 commands in 13 mission scripts use it (none in Joey's, which can only be played after the other two stories). Most pick
between two versions of a scripted enemy squad (opcode 41), because squads placed by a script carry their own levels and do not get
the +30 per cleared story of 4.5: in `y01.lsc` the squad of monster 0x49 (Silver Fang) is level 1, or 31 when a story is cleared.
The final missions add a super boss: in `Y22.lsc` (Yugi's last mission) command 219 ends the mission with the ending movie on a first
playthrough, and on a later one has Nitemare (marshal 0x1D) appear with Obelisk the Tormentor (0xA1) at level 99, then a cut-scene,
and the mission continues until that unit is beaten; `S21.lsc` (Seto's last) does the same with Slifer the Sky Dragon (0xA2).
A script can use the same test to make anything depend on a finished playthrough, for example a recruitment through opcode 35. No opcode tests a single story's bit: only the title code does (Joey is offered when bits 0 and 1 are both set, `title.c`).
NEW GAME clears `story_clear` with the rest of `GameData` (`game_data_init`); a further story is started from a loaded save
(`game_next_hero_setup`), which keeps the roster, the skill cards and the gold, resets the mission, the flags and the army assignments, and
adds the new hero's start monsters (those not owned yet, +30 levels per cleared story). Any hero can be picked again there, so inside
Seto's scripts "a story is cleared" may mean Yugi's or an earlier Seto run. Something the player keeps (a monster only one final mission
gives, tested with opcode 59) can stand for one specific story. Every mission script is 0x4130 bytes with 0x400 command slots and
uses 72 (`Y20`) to 305 (`y01`) of them, the three ending scripts 10 to 30, with no empty slot inside the used part; the rest is zero, so new
command blocks fit after the last used command without moving any jump target.
The 56 scripts give monsters through opcode 35 at 110 places. The idiom for "run this block now" is an opcode 63 whose two targets are the same offset (a call either way), used by no original script; `Y23`, `S22` and `J11` (no map entry, hub entry 0xFFF0) are the story ending scenes. Facility kind bytes in the node records are stored as they are, those set by opcode 29 are value + 1 (0..6).

**Mission rewards (header `0x98`-`0x9B`, opcode 39).** A won mission pays gold and up to three skill cards, all fixed by the file: no
rank, turn count, choice or random roll. The map interpreter `map_script_step` ([map.c](../src/game/map.c), case 39) does it
on the first frame of `end_mission` with `b2` nonzero: gold = node record 7's last byte (file `0x98`) x 10 minus `map_army_rating()` (the summed
`stats.rating` of every monster in the player's units below the unit count, whether on the map or in a base and whether alive or not, / 10; floored at 0), added to `MapScene.gold` (written to `GameData.gold` through
`game_set_gold` when the scene ends); then for each of the three bytes at `0x99` (`MissionScript.reward_cards`) that is not 0xFF it calls
`skill_card_add(id)`, which puts the card into the first empty slot (0xFF) of `GameData.skill_cards[0x200]`. A listed id is one card: the
same id twice is two copies (`y01`: Monster Reborn 0x1B, Blue Medicine 0x11 twice). `skill_card_add` ignores ids outside 0..0x3C and
drops the card when the 512 slots are full. The same three bytes are copied to `popup[0].id[]` for the results window (`map_draw_briefing`,
mode 1: gold, then per card the icon `skill_icon(id)` and text `0x552 + id`, the skill's name), so an out-of-range id gives nothing but
shows an unrelated text-bank line. The bytes are only ever skill ids: there is no type byte, and a monster id there would be read as the
skill of that number (or ignored above 0x3C). Monsters are given by opcode 35 (`b4` = 0): `roster_init_from_def(level, MonsterDef, roster)`
then `monster_set_owned(0, id, 1)` (owned and seen), popup when `b6` is nonzero. The roster has one record per monster id (0..0xB0; 0xB4-0xB6
alias 0xA1-0xA3), so a second gift of an owned monster rebuilds its record: level reset to the given one, exp 0, formation field
"unassigned" and its three equipped skill cards cleared (not returned to the inventory); ids 0xB1-0xB3 and 0xB7-0xBA have no roster
record and give nothing. The original scripts guard every such gift with opcode 59 (`y01` commands 276-284: Blackland Fire Dragon 0x04
is given before `end_mission` only when not owned yet). Rewards in the 56 originals: 16 scripts list skill cards (Polymerization 0x2A,
Monster Reborn 0x1B, Blue/Red Medicine 0x11/0x12, Eye of Ra 0x38, Slifer's Orb 0x36, Soul of Obelisk 0x37, Black Luster Ritual 0x1A,
Raigeki 0x10, Riryoku 0x2B, Silver Bow and Arrow 0x04); the rest list none.

**Won-mission jingle.** On the same first frame opcode 39 plays `0x1037` (fades the map music over 2 s) and then the mission-won fanfare,
the two group-7 layers `0x8704` and `0x8705`, except for nine missions that it picks by story and 0-based mission index (`MapScene.story`
and `.mission`, from `game_get_story`/`game_get_mission`; asm 0x80021CFC-0x80021D64): story 0 missions 6, 9, 21 (`y07`, `y10`, `Y22`), story 1
missions 2, 8, 9, 15, 20 (`S03`, `S09`, `S10`, `S16`, `S21`) and story 2 mission 9 (`J10`). Those wins are silent apart from the fade.

**Where the win is.** In all 53 mission scripts with a map part, some condition of the main loop calls a block that reaches
`end_mission result=won` without a battle on the way (32-34): the closing block (dialogue, rewards, a last gift guarded by opcode 59, the
fade, opcode 39). The condition is the mission's victory test (a base owned by the player, an enemy unit down). A closing block can still
choose between a win and a loss by what happened earlier: Y13's (after Joey's unit is down) ends won only when flag 1 is 2, which the
block of "Mai's team meets Joey" sets; otherwise Scott speaks and the mission ends lost. Calling a closing block directly from the main
loop (as its condition would) plays the mission's real ending: the dialogue, the rewards, the results window and the step to the next
mission.

Missions that cannot be lost: `J10`, Joey's last map, ends `result=won` on every branch. Beating Kaiba's unit or
taking base 0 runs Kaiba's "you finally got some guts" block; Joey's defeat, the time limit and the hideout (base 3) falling run
"He's strong... I'll give you one chance to run", which also ends won, so the story goes on to `J11` (the ending) either way. This is intended (confirmed by the project owner).
Every
mission of the three stories also loses when the hero's own unit is beaten (`if_unit_down side=player` with Yugi 55, Kaiba 27 or Joey 1,
the marshal id `MapUnit.id`), except `J10` and the ending scripts; `y08` and `J07` name a second marshal too.

### 3.4 Event scripts (cut-scenes)

Story dialogue scenes, and every "movie" a mission script starts, are event scripts
([event.c](../src/game/event.c), `EvtState` at `0x801D10B8`). They are byte code in the DOL's `.rodata`
(`0x8017AFE8`, 0x60D0 bytes; 51 scripts, offset table `0x8017AF80`). A script id is `category * 10000 + number`, and one script
runs at a time. The first byte of a command indexes the 21-entry handler table `evt_cmd_table`, and 16-bit operands are big-endian
byte pairs.

The player has 16 dialogue windows (3 portrait windows plus 13 free ones, each cross-fading portrait and text), 10 full-screen
pictures, 10 started models/effects (`effect_start_simple`), up to 10 animated model slots drawn in the 3D pass, 2 colour curtains, loading
of members of `Model/SCENE.MRG` (24, allocated downward from the scenery area) and texture groups, camera animations, sound cues, a
call stack of 4, a wait command and an end command. `evt_update` updates, `evt_draw_2d` draws 2D, and `evt_draw_3d` draws 3D using
the camera stack (2.5). A script flag skips the shadow pre-pass.

Details: [event.h](../include/game/event.h).

**The block.** Three tables, back to back in `.rodata`: the offset table `0x8017AF80` (52 big-endian u16; entry 0 starts the script
played by number -1, entry *n* + 1 script *n*; `evt_start` takes entry 0 for any negative number), the commands `0x8017AFE8` (0x60D0
bytes; table offsets and `jump`/`call`/`mark` targets count from here, unsigned 16 bits) and the id table `0x801810B8` (51 u32, the
start of the unit's own `.rodata`). Retail uses 24,780 of the 24,784 command bytes (5,909 commands, then 4 zero bytes of padding); the
scripts lie in number order with no gap, every script has exactly one `end`, and scripts 35-37 share one subroutine at offset 0x5947
(321 bytes, `call` from all three). There is no free room and no unused script number.

**Commands** (opcode, operand bytes; every operand byte is read, so a rebuilt block is the original byte for byte):

| Op | Bytes | Command |
|---|---|---|
| 0 | 4 | load: kind, slot, id (u16). kind 0 = model slot (slot >= 0x14: member `id` of `Model/SCENE.MRG` into the scene arena), 1..6 = image group of asset kind kind - 1, 4 = an `EVENT.MRG` texture group (ids 0x17, 0x19, 0x65, 0xCA..0xCE, 0x190 only), 7/8 = effect module (b/z) `slot`, 7 also assigns sound bank slot + 1 to group id + 1, 9 = the map scene's model |
| 1 | 2 | unload: kind 0 empties a model slot, 1..6 releases an image group |
| 2 | 2 | wait: 0 one frame, 1 loads, 2 curtain, 3 picture, 4 window, 5 button A (the window waits for it), 6 model animation, 7 n frames, 8 A closes the waiting portrait window; other modes go on |
| 3 | 4 | picture slot (0..9): kind 1..6 shows image `index` of group `sub`; kind 0 puts model slot `sub` in the scene's draw list |
| 4 | 4 | anim: slot, mode (0 play and default, 1 default, 2 cross-fade, 3 play, 4 none), direction, set |
| 5 | 3 | joint mask: slot, bit (0xFF all), on |
| 6 | 2 | camera animation of a model slot (`cam_start_model_cam`) |
| 7 | 8 | effect: place, kind, id, arg, u16, u16 (`effect_start_simple`); arg 0xFF stops the place, or all places when place >= 10 |
| 8 | 4 | talk: window, face (0xFF none), message (u16, 0xFFFF none) |
| 9 | 9 | window: index, flags (bit 7 wide, 6 closing, 5 wrap, 0..4 portrait kind), r, g, b, x, y (s16; drawn at y - 10) |
| 10 / 11 / 12 | 3 / 4 / 3 | curtain alpha and goal / curtain colour / picture alpha and goal |
| 13 / 14 | 2 / 6 | sound id / sound fade (volume, mode 0 stop at the end, id, time) |
| 15 / 16 / 17 / 18 | 2 / 2 / 0 / 0 | jump / call / return / end |
| 19 | 2 | mark: stores a target in `EvtState.mark`, which nothing reads (every script has one; removing all 51 frees 153 bytes) |
| 20 | 1 | no_shadow flag |

The run loop stops on `wait` only (result 1 advances and yields, 2 yields and repeats the command, 3 ends). `return` outside a call
does nothing; a fifth nested `call` is skipped. A face is image group N of the window's portrait kind (5 = `general` by default): story 1's
opening loads its portraits with `load kind=6`; there face 0 is Yugi, 1 Joey, 2 Tristan, 3 Tea, 7 Bakura.

**Quirks.** A handler that returns NULL (load kind 0 into slot >= 0x14 with id >= 24, kind 4 with an unknown id, or the scene arena
exhausted: loads go downward from base + 0xD38000 and refuse below base + 0xB68000, 0x1D0000 bytes per script) leaves `pc` NULL with result
0, so the loop reads its next opcode at address 0: a crash on the console. `wait` mode 7 with 0 frames never ends. Opcodes 21 and up index
past the handler table. Script -1 makes the 3D pass read `evt_ids[255]`, past the id table (harmless: it is no god id).

**Ids and who starts what.** `evt_start_id` searches the 51 ids (loop unrolled 17 x 3), first match wins, and returns 0 for an unknown id,
so a mission's `event` with an id that is not there plays nothing and the mission goes on. Started by number: -1 (hub opcode 40 and the
map: close the portrait window after A), 0 and 1 (the map: a base facility of kind 1 / 2 engages a unit, `evt_start(facility - 1)`).
By id from code: 35-37 (8010/0, 8010/10, 8010/20: the story hub's three endings), 45-50 (9000/0..5: a battle's god card, `value - 0xA1 +
side * 3`, Obelisk, Slifer, Ra for the player then the enemy; 48-50 also from the last missions). The hub's mode 7 would ask for 0x04A19BA0
(7770/0) and then go to the title as the endings' mode 9 does, but nothing sets the hub to mode 7 (`HubScene.mode` is written only in
`hub.c`, with 0, 1, 2, 4 and 9), so the request is never made; 0x04A19BA0 is not in the table either, so it would
play nothing. Why the branch is there is not known. All other ids come from mission scripts (opcode 12). The 3D pass
lights the six god scenes with their own light sets, chosen by `evt_ids[script]`.

**Where the code reads the tables** (what moving the block or adding scripts would have to change): the offset table only in
`evt_start` (`lis`/`addi` at 0x800D34F8/0x800D3508); the commands in `evt_start` (0x800D3510/0x800D3518), `call` (0x800D2110/
0x800D211C), `jump` (0x800D2138/0x800D2148) and `mark` (0x800D2074/0x800D2084); the ids in `evt_start_id` (0x800D3794/0x800D37A4) and
`evt_draw_3d` (through the unit's `.rodata` base); the count 51 in `cmpwi` at 0x800D34D0 and 0x800D37E4 and the search count `li r0,17`
at 0x800D37A0. Those 15 instructions are all D-form (the table addresses, counts and rounds sit in their 16-bit immediates); nothing else
in the code reads the three tables or addresses inside them (every `lis`/`addi` pair and data word of the DOL checked).

**What limits a larger block** (checked against the code and by running a relocated block):

* Offsets in the table and in `jump`/`call`/`mark` are unsigned 16 bits from the command base, so the commands are at most 64 KB and
  the base is their lowest address.
* `EvtState.script` is one byte and script -1 is stored as 255, so 255 scripts with an id is the most. The 3D pass reads
  `evt_ids[script]` from the old table whatever the count: for scripts 51..255 it reads the player's other `.rodata` (0x80181184 up to
  0x801814B4), and no word there is one of the six god ids, so such scripts get the default lights (script -1 reads index 255 the same way).
  A larger id table must therefore leave the first 51 ids where they are.
* The id search runs `li r0,N` rounds of 3 and gives up at `cmpwi r5,count`; with a count that is not a multiple of 3, entries past it are
  harmless (a hit there is at or past the count: "not found").
* There is no free room next to the block. The largest region the game leaves free on demand is the end of the text bank's region
  (`0x800F157C..0x80148EBC`): the game reads messages only through their u32 start index (5.3), so storing identical messages and endings
  of other messages once leaves 44,944 bytes at its end that nothing reads. The three tables moved there (header, ids, offsets, commands;
  the 15 immediates changed, the first 51 ids kept at 0x801810B8 as well) play as before, and new scripts 51 and up with new ids start from
  a mission's `event` command (tried in a test build; not on a console yet).

### 3.5 The map scene (scene 6)

`MapScene` ([map_types.h](../include/game/map_types.h), `0x8018E280`, 0x7B48 bytes) is the strategy layer. The player moves a pointer over the
ground with the stick (clamped to a screen box of +-230 x (-150..50); the camera scrolls at its edge), selects a unit or a base and
orders a unit to a point. Each frame `map_pointer_update` adds `0.3 * stick` (the HSD-clamped stick, -72..72 after the SDK's `PADClamp`)
to the pointer's screen position, clamps it to the box, and turns both the clamped point and the unclamped one into ground points
through the camera (`math_image_plane_to_world`, the view matrix only); their difference is how far the camera scrolls that frame, so
a full push at the edge scrolls about 19 world units a frame (mission 1). The scroll therefore depends on the exact stick
value: one unit more or less on a diagonal changes where the camera comes to rest.

Units live in `MapUnit units[3][8]` at `0x80190DA8` (0x320 bytes each; group 0 is the player, 1 the enemy, 2 bases). A unit is one
`ArmySlot`. Its radius (10 x the high nibble of the size class), movement kind and speed class (0-4, an index into a five-entry
speed table) come from its first real monster, the first of the three with an id below `0xB1`. Enemy AI has three kinds (`ai_kind`)
and a state (0 = walking to a base, else chasing a unit) and a target. Units garrison in bases or walk straight to a target with
push-out collision.

There are eight bases (`MapNode` x 8, 0x34 bytes each). A base has a position from the stage geometry table (`map_stage_nodes`,
25 x 8 x 0x10), an owner, a kind (1 = headquarters), a garrison list, two facility slots with build timers, a value, an event
chance and three shop entries (skill id plus price). Facilities and shops are used through the base menu, and an order to send a
team out is only carried out after that menu is closed.

**Cannons** (`map_cannon_update`, a four-state sequence in the cannon state at +0x98). A base of either owner fires at units
of the other side. An Anti-Air Cannon (facility kind 1) hits flying units (move kind 0), an Anti-Ground Cannon (kind 2) walking units
(move kind 1); swimming units are never hit. The range is 250, or 500 when the base's other facility slot is a Watch Tower, plus the
target's radius. A cannon fires only while that slot's build timer is 0, and firing sets the timer back to `0xE10` frames. State 1 plays
the cannon cut-scene (`evt_start(facility - 1)`), state 2 waits 30 frames, and the hit takes 70% of each of the unit's monsters'
**maximum** HP (the double 0.7 at `0x800EB358`, floored at 0); a unit whose three monsters reach 0 is removed. The HUD (`map_draw_hud`)
labels the target through `map_draw_marker` (drawn only while the target unit's flags bit 0 is set) when map flag bit 13 (`MapScene`
+0, `0x2000`) is set: "ロックオン！" (Lock-on!, `0x800EB398`) in cannon state 0 and "ダメージ！" (Damage!, `0x800EB3A8`) in state 2, both
drawn with the kana icon font (`SYSTEM.MRG` icon.tpl image 6). Bit 13 is set only at `0x80016E54`, together with state 0 -> 1 (the end of
state 0), and cleared only at `0x80017094` (the end of state 3, with bit 0); state 0 is entered only at the start. So **Lock-on! can never
show**, and Damage! shows for about one second (the 30-frame wait of state 2 plus the hit frame) after the cut-scene.

The clock runs from the script's start time to its end time, which is the TIME LIMIT gauge. For a map started without story flag 2,
`map_enter` takes the start from `debug_var[7]`: 07:00, 17:00, 19:00 or 12:00 plus map mode `0x3E7` for 0-3. **In practice always
07:00**: the debug menu's ROUTE, WORLD-MAP and LOCAL-MAP rows call `game_set_time_of_day(0)` when A is pressed (1.5.1),
so mode `0x3E7` and its 12:00 start are unreachable; the other writers of `debug_var[7]` (`game_set_time_of_day`, which refuses 3,
and the map's own `dbg_var_set(7, g_map_lights[0].key)`) never store 3. A map started without story flag 2 (the debug
menu's LOCAL-MAP) also gets 5,730 gold (`0x1662`) and a time limit of 1,000 ticks (`time_total` and `time_left` `0x3E8`; asm
`0x80025A34`-`0x80025AB0` in `map_enter`). A start in mode `0x3E7` also sets `flags2` bit 0, which skips `map_engage_step` (the engagement
and post-battle step) every frame. In that mode A toggles a hovered own unit between standing and walking to a random point (x and z each
`0.1 * ((rand * 2) % 25600 - 0x3200)`, -1280 to 1279.9; `map.c` mode handling), the main stick is not read and the three HUD icons fade out. Reaching the end time runs the script's lost branch. Fog and lights blend three keys (day from 07:00, evening at 17:00, night from 19:00; 4.6) of the stage's fog and first three lights as the hours pass.

**How a unit walks to its target.** Every `MapUnit` keeps what it walks to as a (`target_group`, `target_index`) pair
next to the point `target_x/y/z`: group 2 is a base, 0 or 1 a unit, 0xFF only a point (a move order to the pointer). `target_radius`
is the radius used for the arrival test (`vec_circles_touch` with the unit's own radius): a base's radius, 0 for a unit (a chase never
"arrives", it ends in an engagement), 1.0 for a point. A unit sent while it is garrisoned (the selection panel's queue,
`map_send_queue`) cannot leave at once: the target is parked in `queued_group`/`queued_index` with flag bit 5, and the base update
hands it to `map_unit_leave_base` when the unit comes out. Each unit and the pointer carry their ground ring as an embedded
`HudLineStrip` (`ring_flags`, `ring_draw_count`, `ring_blend`, `ring_width` 0x24 for units and 0x18 for the pointer, then
`ring_color` and the 32 points), lifted by `ring_pulse` above the ground. Bases store their heading in degrees in the node record
(`MapNode.heading`, from the stage table); the model rotation is (`rot_x`, `heading` in radians, +0x40). The engagement point
`MapScene.battle_pos` and its `battle_arena` (handed to the battle as debug variable 3) are set by every path that starts a battle:
the midpoint of the two units, a unit, or a base (then from the node type). `map_unit_check_contact` (a player unit touching an enemy unit, circles of the two radii) takes the midpoint when both units have a target (flag bit 1), the enemy's position when only the player unit has one, else the player unit's position; the arena is `map_terrain_at` of that point (the midpoint can be a wall cell: 7.1). `MapScene.draw_count` counts map draws and paces every
blink of the map HUD.

**The button code (the Konami code).** In map mode 0 and phase 0 the map update `map_input` feeds controller 1 to `hud_konami_step`
(`MapScene.konami_state` holds the step), a ten-step detector of newly pressed buttons: Up, Up, Down, Down, Left, Right, Left, Right, B, A
(any other press starts over). When the tenth matches it plays a voice clip by story (`0x9021` = clip 33 in Yugi's, `0x902B` = 43 in
Seto's, `0x903A` = 58 in Joey's), adds 573 (`0x23D`, Ko-na-mi) gold and resets the step, so it can be entered again and again on any
map. It is the only use of those three clips (6.6).

An engagement starts when a unit reaches an enemy base or meets an enemy. That sets the selection and map mode 9; at engage frame 90
`map_engage_step` sets flag `0x400` and `map_update` pushes the battle. The map modes are 0 play, 3 intro, 4 end of mission, 9 engagement and `0x3E7` debug; modes 3, 4, 9
and `0x3E7` skip the interactive updates. After a battle, `map_engage_step` calls `map_push_units_apart` at engage frame `0x6E` when the options window's SWAP MODE is ON (`GameData.swap_off` 0; OFF makes the two units back off from each other instead):
the step that pushes the units apart. It still has three development `printf` calls (`0x800064C8`, `0x80006A80`, `0x80006A94`; formats
`"type %d\nb %x\np %f\ne %f\n"`, `"[%d][%d]-%d\n"`, `"(%f,%f)\n\n"`), which print to the console's debug output only.

Terrain comes from `mapNNN_map_NNN.dat`, which gives a 91 x 91 height grid and a 90 x 90 terrain-id grid (per 32-unit cell). The
grid ids are arena numbers (4.6). Under a unit the id (`MapUnit.terrain`, `map_terrain_at` of its position) picks only the spark emitter (`map_fx_update`: id 5 emitter a, 2 and 3 (and 0x11, read as 3) emitter b, 1 emitter c, others none, each faded in through `spark_alpha`); the dust puff does not depend on it: it is held while the unit has a target (flag bit 1) and drawn, growing and fading, once the unit stops. Each unit carries three transform records for these (ground ring, sparks, dust and marker point; `MapUnit` +0x68..+0x30F, mapped in `game-structs.md` 4.5).

**Moving teams.** Units find no paths: a unit walks a straight line at its target (speed per frame from its speed class: 0.75, 0.6,
0.5, 0.4, 0.25), and a step whose cell is terrain 0x63 is undone on one axis, then the other, then the unit stops. A team ordered out
of a base waits in the garrison (flag 0x20) until `map_unit_leave_base` can place it: the point at the base's edge toward the target must not be
terrain 0x63 and no unit may stand within 20 + 2 radii of it; teams of one base leave one at a time. So on a map of corridors (Y21's
bus terminal: 1,503 free cells of 8,100, three-cell corridors) a straight order toward a far base leaves nobody or stops at the first
wall, and the player goes corridor by corridor; two teams meeting head on in a corridor block each other. The terrain grid is 90 x 90
cells of 32 units from x = z = -1440 (`map_terrain_at`). Y21's clock does not run on: its main loop calls `clock_back` 1 minute at 12:01,
so 12:00 repeats until the terminal falls (a mission with no time limit in practice). S20 and S21 (Seto, the same terminal) do the same
at 17:31.

The step in detail (`map_units_move`, `move_blocked`). Units move only while the map is in play (not modes 3, 4, 9) and
the mission script stands at its main loop's entry. While a unit has a target (flag 2) its velocity points at the target and is
recomputed after every frame in which it moved (flag 4). `move_blocked` is terrain 0x63 under the unit's **centre** (the radius plays
no part against terrain), the map's border (1408 minus the radius), or a live unit of the same side out on the map (flag 1 set, flag
0x10 clear) closer than 1.2 x (r1 + r2). If the unit's own spot is clear it takes the step; if the step is blocked it tries the step
turned by 90 degrees (player side: x += vz, z -= vx; enemy side the other way); if that is blocked too it does not move, and because
nothing moved the velocity is never recomputed: the unit stands there until it gets a new order. A unit whose own spot is already
blocked (it overlaps a unit) moves without the test. After the step, terrain 0x63 under the centre is undone on z, else on x, else both
and the unit stops (flag 2 cleared). So a unit flush against a corridor wall (its x on the cell border) whose target lies diagonally into
the wall never moves, although the corridor is free straight ahead; and a second unit behind it is held by the 1.2 x radius test. A
player avoids it by giving the order straight along the corridor.
The enemy has no such way out: `map_enemy_ai` retargets an enemy unit on the map only while its bit 1 is set, so an
enemy unit the step stopped (the terrain undo above, or the map's border) stands for the rest of the mission, unless it is beaten (it
then comes back in its headquarters and leaves again under its AI) or a player unit walks into it. The same holds after a battle:
`map_enter`'s resume clears bit 1 of the enemy unit when the player won, of the player unit when the enemy won, and of both otherwise.
An enemy that walks a straight line at a base behind a wall with one gate (a walled headquarters) therefore stops at the wall's inner
face and stays there.
After the step, a unit that has reached its base (`map_unit_arrive`: garrison, capture or an engagement) or a player unit that touches an
enemy unit (`map_unit_check_contact` stages an engagement) ends that side's pass of the frame: the original `break`s out of the unit loop there,
so the remaining units of that side skip their step and their
base and engagement checks until the next frame.

**Garrison upkeep** (`map_units_upkeep`, once a frame). A beaten unit (flag 0x10) counts down `unk8` and then reappears in its side's
headquarters (`MapScene.hq_player` / `hq_enemy`, while that base is still the side's) with every monster at half its maximum hit points
(a monster at 0 comes back too). A unit resting in a base gets 1 hit point per living monster (0 stays 0), +2 per healing facility
(kind 4) of the base, +1 when its marshal has ability 3, on these game seconds (the clock adds 2 seconds a frame, 3.5): for the player,
second 0 of every minute, and also second 16 in a base whose node byte `attitude` is 0, but only every second minute in a base whose
`attitude` is 5; for the enemy the other way round (`attitude` 5 twice a minute, 0 every second minute). `attitude` is the node record's
second byte (y03's castles have 3 and 1). One heal a game minute is 1 hit point every 30 frames.
HEALING in the base menu (facility 4, 1 gold a missing hit point, `map_heal_affordable`) also heals a monster at 0 (its whole maximum is
missing).

**Mission timings seen in play (Y15).** In Yugi's mission 15 the whole army starts in base 0 at (1024, 128); at 08:30 the script turns
Yami Bakura's unit (enemy 0, speed class 2) from base 2 toward JAKHUD (base 1, (-416, 192)), whose loss ends the mission, and he takes
it at 08:59:44 (about 950 frames later; the clock runs 2 game seconds a frame). A speed class 0 team needs about 1,720 frames from base 0
to JAKHUD's edge, so it would have to leave within about 70 frames of the briefing closing; no route through Bakura's path is shorter. How a player is
meant to hold JAKHUD is not known (not compared with the console).

A mission ends through opcode 39, which sets mode 4. On a win, gold and skill cards are added, `GameData.mission` advances (flag
`0x20000000`) and the scene pops to the hub.

The HUD (minimap, gauge, status pages, base panels, popups) uses the shared library
[hud.c](../src/game/hud.c) and [ui.c](../src/game/ui.c): a selection-rectangle animator
with 32 gliding rectangles, four-page dialog text blocks, an analog clock, an icon font and a nine-patch window frame.

**The map HUD widgets (`map_draw_hud`, every map draw, in this order).** Each window has its own state word whose bit 0 says
"open"; `map_draw_hud` draws only the open ones:
- markers over units (`map_draw_marker`): the cannon labels while `MapScene.flags` bit 13 is set (see "Cannons"), and over every unit of
  sides 0 and 1 whose `MapUnit.timer` runs, its seconds left (`timer / 30`, blinking). The timer is 150 frames (5 s) set on the unit that
  is pushed back after an engagement (`map_engage_step`); while it runs the unit does not walk (`map_units_move`) and a contact needs the
  other unit's timer at 0;
- the radar (`radar_flags`, `map_radar_update`): slid out while the player is in an info page (mode 0 phase 10 or more), in the base menu
  (mode 2 except its destination phase 0xB) and in modes 3, 4 and 9, slid in otherwise; switched on at map entry, by opcode 40's "open" and when some windows close;
- the unit list panel (`sel_state`, `map_draw_sel_panel`) and the status window (`stat_flags`, `map_status_update`), opened together by Z
  in mode 0 phase 0 (`map_input`);
- the unit info window (`info_state`, `map_draw_unit_info`) and the base's garrison list (`menu_state`, `map_draw_base_list`), opened
  from `map_input` (Y on a unit / a base in phase 0, and from the menus);
- a message window (`msg_window_flags`, `hud_draw_msg_window`): no code sets its bit 0 and `map_script_step` clears it on every step, so
  it never shows (a leftover);
- the two button-plate panels on the right (`map_menu_panels`, `map_draw_menu_panels`): rebuilt from the mode, phase and hovered thing
  whenever the hidden one is flagged (bit 31), skipped while `MapScene.flags` bit 0 is set;
- the engagement overlay (`engage_overlay`, mode 9: the screen frame and the battle start flash);
- the three bottom plates (`map_draw_gauges`: messages `0xA6`, `0xA7`, `0xA8` with icons 7, 9, 8 at x 86, 246, 406; their alphas
  `MapScene.gauge[3]` fade by mode and phase, and all three fade out while flags bit 0 is set);
- the clock and the TIME LIMIT bar (`map_draw_clock`); the clock then advances (`map_clock_tick`) unless the mode is 3, 4, 9 or `0x3E7`
  or flags bit 0 is set (so the map clock advances inside the HUD pass);
- the event popup (`popup[1]`, `map_draw_event_popup`: a base or gift message, or a captured base's gold and card), the screen fade
  (`fade_flags`, opcodes 13 and 14) and the briefing / results window (`popup[0]`, `map_draw_briefing`), drawn last, on top.
Before `map_draw_hud` the 3D pass draws the pointer's link line to its destination (mode 0 phase 1, mode 2 phase 0xB) and the unit rings.

**`MapScene.flags` (every set, clear and test in the game code is in `map.c`).**

| Bit | Mask | Meaning (who sets / clears / reads it) |
|---|---|---|
| 0 | `0x1` | an event popup or a cannon shot holds the map: set by opcode 35's gift popup, `map_base_event` and `map_cannon_update` (a cannon locks on); cleared when popup 1 has faded out (`map_draw_event_popup`) and at the end of the cannon sequence (state 3). While set the clock stops (`map_clock_tick`), `map_update` runs neither the script nor `map_input` (A only closes popup 1), no other cannon arms, the button plates are not rebuilt and the bottom plates fade out |
| 1 | `0x2` | toggled by START on controller 1 in `map_input` (when no HUD animation runs, `unk8 == 0`); read by no code: a leftover switch |
| 10 | `0x400` | start the battle: set by `map_engage_step` at engage frame 90 (`0x5A`); `map_update` then stores the arena terrain and light key in debug variables 3 and 7 and pushes scene 3; cleared when the map scene comes back (`map_enter` with resume) |
| 11 | `0x800` | a script block runs for the current engagement: set when an engagement opcode (32, 33, 34) calls its "won" block (`battle_get_winner() == 0`; the "lost" call leaves it clear) or a condition (51, 53) calls its "yes" block; cleared by opcodes 30 and 31 and by every end-of-section skip. While set `map_engage_step` stops counting `engage_frame` (the post-battle step waits for the block) and opcode 40 leaves `MapScene.mode` alone |
| 12 | `0x1000` | leave the map: set by opcode 39 on a loss at once, on a win by `map_input` (mode 4) when A is pressed on the results window after its frame 80 (also fading out the fanfare; a press before frame 80 only skips the window's timer to 80); `map_update` then saves the gold, clears the script's flag bytes, plays `0x1037` and pops to the hub |
| 13 | `0x2000` | a cannon's target label is shown (see "Cannons": set at the end of cannon state 0, cleared at the end of state 3) |
| 20 | `0x100000` | it is night: set by `map_enter` when the start time is from 18:45 to 06:15, cleared at 06:15 and set at 18:45 by `map_update` (only in scripts whose header byte 0, `ScriptHeader.day_cues`, is nonzero), so the dawn and dusk cues play once each |
| 24 | `0x1000000` | a script camera move runs (opcodes 23, 24): `map_pointer_update` recomputes the pointer's screen position every frame while set |
| 29 | `0x20000000` | the mission was won: set by opcode 39 on a win; at bit 12 `map_update` then drifts the affinities, clears `GameData.flags`, advances `GameData.mission` and clears the bit |
| 30 | `0x40000000` | resync the clock model: set by `map_enter`, by opcode 12 after its cut-scene and by cannon state 1 after its cut-scene; the next `map_draw_3d` sets the animation frame of model slot `0x1D` (the stage's sky, placement 9, which `map_enter` scales by (2, 3, 2), playing only in the interactive modes; 4.6) to the clock (one frame per 2 game seconds from 05:00) and clears it |
| 31 | `0x80000000` | refresh the units' animation sets once: set by `map_enter`; the next `map_units_move` gives every live unit of sides 0 and 1 its walking (4) or standing (0) set and every other one set 4, then clears it |

`map_enter` clears the whole word on a fresh start. No other bit is set or tested anywhere in the decompiled game code (bits 2-9,
14-19, 21-23, 25-28 are unused).

**The pointer's highlight** (`map_hover_update`, called with alpha limits 0x80 and 0x20 and steps 8 and 6): every unit and base
whose circle touches the pointer's gets a colour added to its model (`model_set_color_b`, mode 1): player units 32, 128, 16,
enemy units 128, 16, 16 and bases 128, 96, 16, each times `hilite / 128`. While the pointer stays on it `hilite` pulses between
0x20 and 0x80; off it, it fades to 0. A mission's map opens with the pointer on the player's base, so that base model starts
visibly tinted (a fort's walls by day about +85, +64, +10).

The modes and phases below have names in `map_types.h` (`MAPMODE_*`, `MAP_PHASE_*`; a phase value belongs to its mode). The controls. Mode 0 phase 0 is the free cursor: the stick moves the pointer (the camera scrolls when it pushes past the box), the C
stick turns the camera (0.002 radians a unit of yaw, 0.0025 of pitch), the analog triggers zoom it (distance 100 to 700, 0.1 a unit),
A acts on the unit or base under the pointer (a player unit: the move order, phase 1; an enemy unit: its info; a base: the base menu,
mode 2), Y opens the info window of that unit (phase 0xA, Y again 0xB the three monsters, 0xC, 0x15 and 0x16 the skill rows) and Z
opens the unit list. The unit list (mode 1, called ICON MODE on the Z plate) is a panel of three tabs, P (the player's units), E
(the enemy's) and C (the bases) in a row at `(378 + 48 i, 72)` and one icon per unit of the tab below them at `(302, 80 + 48 i)`;
the rows slide in over `sel_step`, 0 to 48. Left and right change the tab, up and down the unit (`sel_side`, `sel_unit`); A on a
player unit starts a move (phase 2: choose the destination among the units and bases of any tab, A sends the queue), X queues a
unit (phase 1, up to eight leave together), Y opens the status window (phase 0xA, then 0xB to browse the three monsters with left
and right, L and R change the page), B steps back, and Z leaves. The base menu (mode 2) lists five commands, `menu_kind` 0 to 4,
named TEAM COMMAND, EQUIPMENT, REPLENISH, TRADER and HEALING on the screen, each enabled by the base: 0 (phase 0xA the garrison
tiles, 4 by 2; A 0xB chooses the destination with the pointer), 1 (the build window, phase 0x14: up and down step the seven
facilities, left and right pick one of the base's two facility slots, A asks in 0x16, A builds in 0x1D), 2 (0x1E the garrison, 0x1F
the unit's monsters, 0x20 three rows, 0x21 the question, 0x27 done), 3 (the trader, 0x28: three shop rows, A asks in 0x29, A buys in
0x31, X marks rows to buy together) and 4 (0x32 the garrison, 0x33 the monsters, 0x34 the question, 0x3B done). The prices: a
facility costs `MapScene.facility_price[slot]` (set from the mission header's facility prices), three quarters of it when a marshal with ability 1
is in the garrison (`map_facility_affordable` is "this facility is not built yet and the gold covers it"); a REPLENISH row costs the skill's
`refill_price` times the uses missing (`map_refill_affordable` adds "and the gold covers it"), and done (0x27) sets each marked card back
to its `max_uses`; HEALING costs one gold per missing HP of each marked monster (`map_heal_affordable` is "missing and affordable"), and
done (0x3B) sets their HP to `hp_max`; a shop item costs its price, three quarters with an ability-2 marshal. `MapScene.input_guard`
counts HUD animations that are running (cursor frames moving, windows sliding): the input handler does nothing while it is not 0.
The button plates at the right (A COMMAND, Z ICON MODE ...) are two `HudPanel`s that swap when the hovered thing changes; a row both
panels agree on is drawn at full alpha through the fade.

Details: [game-structs.md](game-structs.md) 4.5, [game-splits-a.md](game-splits-a.md).

### 3.6 The battle (scene 3)

A battle ([battle.c](../src/game/battle.c), 173 functions; `BattleState` at `0x801BF7E0`, [battle_types.h](../include/game/battle_types.h)) is a
3D arena fight of up to three monsters per side. The sides are `GameData` army slots, and battle monsters point into `GameData`, so
HP and buffs persist. Entry is `battle_enter(kind, arena, time_of_day)`, with kind 0xC from the map or from challenge mode, 0xD from
the title demo and 0x11 from the debug scene.

#### Turns and commands

A round starts with `battle_queue_build` building a turn queue (`order[6]`, entries `side * 3 + monster`, bit 7 = acted). The queue is
sorted by an initiative value (`MonsterStats.initiative`, lower first; derived from the roster's `unk2`, lowered by terrain abilities)
jittered by +-25 percent. `battle_queue_next` hands out the next monster after ticking its status effects and clearing its guard. The
master state machine is `battle_update`, driven by `BattleState.phase`: 0 init, 1 enter, 2-5 acting, 6-0xC command execution,
0x10-0x12 computer player, 0x13-0x16 target choice, 0x17+ attack, 0x7D-0x7E information window, 0x7F results, 0x80-0x83 result windows
(every value is named `BATTLE_PHASE_*` in `battle_types.h`). An action runs a start phase, then four or more steps: LOAD waits for
its effect module, FX starts the effect and rolls the targets, RUN runs until the action's run function returns 1, END hands the turn on
(back to phase 2). Special attack kind k starts at `0x1C + k` with its steps at `0x25 + 4k`; skill card effect e at `0x45 + e`, steps at
`0x4E + 4e` (effects 6 and 7 have five and six steps from 0x66 and 0x6B). Flee, guard and wait (0xA-0xC) run four steps each from
0x71, 0x75 and 0x79 (the middle ones pass straight on). `BattleState.phase_scratch`, `phase_arg` and `phase_mode` hold a different
value in each phase group (their comments list them).

The commands are in the table `battle_menu` (`0x8018C3E8`): A attack (costs 1 energy), Z special attack (2), X item (an equipped skill
card, up to three), Y information, L flee, R guard and B wait. Each entry holds a Japanese name (strings from `0x8017A6EC`: こうげき,
スペシャル, アイテム, じょうほう, にげる, ぼうぎょ, ウェイト, もどる, みる, へんこう; `0x8017A6E8` before them holds the combination-trio bytes
9A 9B 9C A0) and a text word. The draw (`battle_menu_row_build`) tests the Japanese name only for non-NULL. With `text & 0x4000` it draws the
name as glyph codes; only rows 7-9 have that bit, and their name points to `.bss` buffers at `0x801BF6F0` that the battle fills with the
equipped cards' skill names. Otherwise it draws message `text & 0x1FFF` (the English messages `0x35`-`0x40`). Energy runs 0-12
and starts at the monster's cap. A monster acts only with at least 1, and a special attack needs 2, also for any linked ally.

#### Damage

A basic attack (`battle_fx_attack_basic`) starts from `power = ATK` plus Battle Art and permanent-card bonuses, capped at 12,000. A critical hit
doubles it. Its probability is `luck * 10 / 2` in 1,000 (`MonsterStats.luck`, 0..99), or it is certain when an equipped card matches
the target's class. Then `dmg = power * r / 10000 + (power - guardDEF) / 10`, with `r` uniform in [-100, +100]. DEF counts only
while the target is guarding (otherwise it is 0), so damage is about 10 percent of ATK +- 1 percent of ATK (the `power * r / 10000`
term; that is +-10 percent of the damage). A guard halves it. It is cleared only by a basic attack that does
damage (`if (dmg > 0) guard = 0` in `battle_fx_attack_basic`) and at the start of the guarding monster's own next turn
(`battle_queue_next` -> `battle_mon_clear_guard`); special attacks do not clear it. The "reduced damage" ability takes 80 percent, and status bits on the target alter it: status 1 lowers
the attacker's ATK by 100, 2 triggers a counter and 3 halves the damage. A kill gives experience (4, or 8 if the victim out-levels
the killer, plus a rating share to each living winner) and score.
**The share can divide by zero in normal play**. The share is `rating / alive`, `alive` counted over the attacking side
after the hit. In `battle_fx_attack_basic` a target with the counter status (2, which Mirror Force (39) and Destruction Punch (49)
give) strikes back (`battle_fx_counter`) before the attack's own damage is applied, so the counter can knock out the attacking
side's last monster and the attack then knocks out the target: `alive` is 0. No harm follows: the console's quotient is 0 (7.1, division
sites) and nobody is left to receive the share.

The combined attack (`battle_fx_special_attack`) applies none of the target statuses 1-3 and not the "reduced damage" ability; the damage card (`battle_fx_damage`) applies neither status 3 nor the ability. The counter-attack (`battle_fx_counter`) takes `ATK / 2`, then `/ 10 +- 1 percent`, with only the reduced-damage ability: no guard, no DEF, no critical hit. A critical basic attack also gives 2 experience and 500 score.

The special attack (`battle_fx_special_attack_weaken`) uses `ATK +- special.eff_val`. Both special-attack functions
(`battle_fx_special_attack_weaken`, and `battle_fx_special_attack` for special kind 1, the combined attack with the linked allies, 4.2) use the basic
attack's DEF rule: `guardDEF` only while the target guards, then halved for the guard. A damage card (`battle_fx_damage`, effect 2) takes its `value` (plus
`BattleMonster.power` for categories 5-9), capped at 12,000, and deals `dmg = base / 10 +- 1 percent of base`, halved when the target
guards; DEF never counts for a damage card. `sub_effect` 0 also applies a status (`value2` high byte = status, low byte = its argument) and 6 drains `value2` energy; the
ATK card (`battle_fx_buff`, effect 4) uses `sub_effect` 0 the same way, 5 to sacrifice ally HP into the boost and 6 to give energy.
What every effect code does, and which cards use it: 4.4 "What the effects do in battle". `BattleMonster.power` is the sum of the
monster's active Magic Craft abilities (kind 3, `battle_apply_mon_abilities`; "It amplifies the effects of magic!").

There are eight status effects with timers (`BattleMonster.status_word[8]`, set by `battle_apply_status`, ticked by `battle_statuses_tick`);
statuses 4-7 can be blocked by the `immune` ability. Status 6 forbids the special attack (`battle_special_ready`, for the user and its
combination partners), status 7 adds 750 in 1,000 to the chance that the monster's attacks and statuses miss (`battle_target_dodges`,
`battle_special_lands`), the effects that match the game's own descriptions of Confusion ("rob the enemy of its special powers") and Blind.
The bad statuses 4-7 are named by the battle popup (`battle_popup_draw`, popup kind `status + 3` shows message `0x41 + status`): 4 POISON,
5 PARALYZE, 6 CONFUSION, 7 BLIND (`0x45`-`0x48`). Per status (`battle_apply_status(m, status, arg)`): 0 regeneration of strength
`arg` (0..15; each turn heals `10 * arg` HP +- `arg` (1 percent of `100 * arg`), the Super Stamina ability starts a battle with it), 1 "attacker loses 100 ATK
per hit", 2 counter-attack, 3 damage halved, 4 poison of strength `arg` (each turn takes `10 * arg` HP +- `arg`), 5 paralysis (the
monster's turn is skipped, `battle_queue_next` tests mask bit 0x20), 6 confusion, 7 blind; for 1-3 and 5-7 `arg` is only on or off.
Status 8 (or any number outside 0-7) applies `arg` to all eight, so `battle_apply_status(m, 8, 0)` cures everything (for statuses 4-7
not on an `immune` monster, which cannot carry them anyway). Each turn a status ends with a chance in 1,000 of 40 per turn it has
lasted plus a base (`battle_status_tick`'s `chance_tbl`: 0 for statuses 0-3; 10, 20, 5, 20 times the monster's luck for 4-7). Special attacks need `req_level` and may need specific allies beside the
monster (`link_a/link_b`). The Battle Art and up to three abilities (`MonsterDef`) add class bonuses, statuses on hit or drain
energy.

#### Combinations, summons, fleeing

Nine monster pairs and three trios (`battle_combo_pair/trio`) combine into a result monster built from the average experience of
the combiners. The three Egyptian Gods (`0xA1-0xA3`) are summoned the same way (`battle_fx_summon`). After a skill card's effect module, battle phase `0x6D` calls `battle_run_summon(side, mon, 0)`: the acting monster's index goes to the animation-cue step `battle_skill_cues`, and the summon step `battle_fx_summon` gets 0. A summon switches to a special arena
(`0x11` for the player, `0x0E` for the enemy, `0x12` if the enemy has a god too) and turns an enemy god into its alternate form
(`id + 0x13`). Fleeing (command `0xA`, the player's L only, phases `0x71`-`0x74`) succeeds with a chance in percent:

`chance = clamp(50 + 20 * E + sum over own living monsters of (255 - initiative) - sum over enemy living monsters of (255 - initiative), 0, 100)`

where `E` is the fleeing monster's energy (0..12). The 50 and 20 are literals in `battle_turn_step` phase 0xA (`bm->energy * 0x14 + 0x32`
into `phase_scratch`; the same step then sets that monster's energy to 0, so fleeing uses up all of it), the 255 is a literal in
`battle_flee_roll`, and `initiative` is `MonsterStats.initiative` (lower is faster, so faster monsters count more). "Living" is
`battle_mon_is_alive` (hp not 0); energy does not matter for the other monsters. The roll is `chance > (s32)(100 * HSD_Rand() / 65536)`, a
number 0..99, so the chance is exactly `chance` percent and 100 always succeeds. With equal monsters on both sides, 3 or more energy
already makes the flee certain. Win or lose, phase 0x74 then runs `battle_affinity_drift(side, i, 0, -1)` for the three own monsters
and ends the monster's turn. A successful flee sets the side's `BattleSide.fled` bit, which `battle_result` treats as the side giving up.

A combination or summon records its source monsters on the side: `BattleSide.merged_mask` (the combiners' bits; `0xFF` for a god summon) and `merged_into` (the slot that now holds the result). At the end `battle_exp_catch_up` raises each merged monster's experience towards the result's and, if the result was defeated, drops every merged monster to 0 hp as well.

In battle, `BattleState.targets` is the side*8 + monster mask of the current action's targets, `excluded` the monsters the target filter allowed but the action did not pick (both are ORed with `acting_latch` for the camera framing), and `roll_mask` the targets whose per-target roll came out true (`battle_target_dodges` for a basic attack, `battle_special_attack_lands`/`battle_special_lands` for specials). The command-menu entries carry the pad button bit that selects them (`BattleMenuEntry.button`; `battle_turn_step` tests `pressed & button` and switches on it).

#### How a battle ends

A battle ends (`battle_result`, `battle_can_continue`) when one side has no living monster, when a side fled, or when no monster of either
side can act because all are out of energy. With monsters alive on both sides, the higher battle score wins and equal scores draw,
so a battle can end with the foe still alive. Score and experience are collected during the fight and applied in the result windows
(90-step counters). A monster's rating, `((roster ATK + DEF) / 50) * (level * 8 + 100) / 100`, feeds both.

The result stays readable after the battle: `g_battle.winner` (`battle_get_winner`: side 0, side 1, or 2 for a draw),
`phase_scratch` (0 a side was wiped out, 1 both sides alive and decided by score, -1 no monster alive), and each side's `fled` and `score` hold
until the next `battle_enter`. Phase 0x83 pops the scene; battles pushed one after another from the debug menu's root (scene -1) run back
to back. Waiting costs no energy: `battle_can_continue` needs only one monster with energy of at least 1, so a battle in which every turn
is a wait never ends (the computer player waits 1 turn in 12).

**The result phases** (`battle_update`, read from the code):

- **0x7F** (one tick): in a battle pushed by the title (scene 8, `SCENE_TITLE`: the attract demo) it pops the scene at once. Otherwise `battle_result` sets `winner` and `out`
  (stored in `phase_scratch` at the end of the tick), then side 0's bookkeeping, all on the army-slot copies: on a side-0 win marshal
  experience +20, +10 more and a 30-tick longer wait on a wipe-out, +20 when every side-0 monster has full HP, +20 on a win by score
  with side 0's score at least half side 1's, energy left * 5, the enemy marshal's level lead, and (enemy rating sum - own) / 50;
  `battle_affinity_drift(0, i, 1, 1)` for the living monsters (this one writes the `MonsterRoster` and `MarshalRec` affinities
  directly); bonus experience 6 (wipe-out) or 4 (score); the score bonuses in challenge mode (scene 2); the hand (below) to animation set
  1. A draw gives marshal +5 and bonus 2. A side-0 loss by wipe-out runs `battle_affinity_drift(0, i, 0, -1)` and also waits 30
  ticks longer; the hand to set 2. The bonus goes to every living side-0 monster through `battle_add_exp` (which adds 6, 4 or 2 more
  when the monster's affinities are within 5, 11 or 21 of the marshal's on average). Then `acting_latch = 0`, phase 0x80 with a
  30-tick (or 60-tick) wait.
- **0x80**: after the wait, a result popup on every living monster of both sides, each from its own side's view (kind 0xB won, 0xC
  lost, 0xD draw); `battle_exp_catch_up` for both sides; the counters' start values for both sides (`roster_before`, `marshal`, the
  90-step `exp_step`s, 3.6 "Battle bookkeeping"); sound `0x1039` (fades the battle music out); phase 0x81.
- **0x81**: waits until no popup is running, then the jingle, always from side 0's view: `0x8700` + `0x8701` + `0x103A` when the
  battle was decided by score or no monster is alive (`phase_scratch` not 0, whoever won), `0x8704` + `0x8705` + `0x1041` when side 0 won by
  wiping the enemy out (the pair the map plays for a won mission), `0x8702` + `0x8703` + `0x103A` when side 0 lost that way; then
  0x82 in the same tick.
- **0x82**: side 0's experience windows (`battle_draw_hud` draws them while `result_fade` is not 0: the marshal's at (0xE0, 0x54), the
  monsters' at y 0x100). `result_fade` fades in by 16 a tick, then every tick moves the displayed experience (the copies in
  `BattleSide.marshal` and `roster_before`) one counter step towards the new value, and `marshal_grow`/`roster_grow` apply the
  levels it passes: they write the `MarshalRec` and `MonsterRoster` experience and grow their stats (`roster_grow` draws `HSD_Rand`
  three times per level gained), sound `0x9007` per level-up. This is where the battle's experience reaches the save records;
  0x7F only raised the army-slot copies. When nothing moved, phase 0x83 with 60 ticks.
- **0x83**: waits 60 ticks, then `scene_request_pop`. It is the only phase that leaves the battle.

So going from 0x81 straight to 0x83 once the popups are done (skipping 0x82) leaves the
winner, `phase_scratch`, the scores, the music fade and the popups as they are, and the battle ends the normal way 60 ticks later. It drops
the jingle, the windows, the save records' new experience and level-ups (with their `HSD_Rand` draws) and the hand's result
animation; the army-slot experience and the 0x7F affinity drift are still applied. The fixed parts of the result phases' length (code): 0x7F one tick, 0x80 a 30-tick wait (60 after a wipe-out) plus its own tick, 0x83 60 ticks plus the tick that pops the scene; 0x81 lasts as long as the result popups (spawned with a 30-tick delay, 10 ticks of age and 10 of hold), and 0x82 as long as the experience counters (an 8-tick fade-in, then up to 90 steps). Low-level battles tend to end on score: at levels 1-5 (the y01 army
against its enemy unit 0, both sides played by the computer) every test battle ended out of energy with every monster alive.
Experience, level-ups, affinity drift and marshal experience are applied to side 0 only (result phases 0x81-0x82); the experience
windows and the win or lose jingle are side 0's view. `battle_queue_next` calls `battle_can_continue` on every call, before it picks the next actor (and again when a new queue round starts), and `battle_update` calls it on every tick: while the phase is 2-5, a 0 result sets phase 0x7F at once (the result windows 0x80-0x83 follow). So anything that ends the battle takes effect on the first tick the phase is 2-5, not at the end of the round of turns: a turn waiting in the command menu ends on the next tick, a running attack (0x17 on) finishes and returns to 2 first, and a sub-menu keeps running on `acting_latch` until its B takes it back to 4 or 5. A side switched to the computer in a battle that is being ended therefore never reaches 0x10. A forced end that comes while a computer turn is already in 0x10-0x12 deadlocks the battle in phase 0x12 (read from the code): 0x12 (the computer's command banner) waits for `banner_fade >= 0x80`, but `battle_update` raises `banner_fade` (by 0x10 a tick) only while `acting > 0`, and `acting` is reloaded from `battle_queue_next` on every tick, which returns 0 once `battle_can_continue` is 0. The banner fades out to 0, `battle_update` keeps calling `battle_turn_step` on `acting_latch` (its computer-side gate accepts `banner_fade == 0`), and 0x12 never passes; the 2-5 check that would set 0x7F is never reached. In the original nothing ends a battle from outside, so this needs an outside end such as a patched build or a debugger. `battle_attach_all` recomputes the stats (`army_slot_refresh(..., -1, 0)`) after
`battle_enter` has set the arena's terrain.

#### Random draws and timing

Measured (per-tick hashes of the battle state and both generators; AI against AI at level 30 on arena 3, a 5,022-tick
battle). `HSD_Rand` advances 2 times per battle tick at baseline (the two retraces, 1.4), 3 times while an attack runs (phase 0x1A:
`battle_mon_anim` rolls an idle frame every tick) and 4 to 9 times at turn starts and decisions; building the two teams' stat rolls
plus the load drew 524. So every tick a human spends in the command menu moves the stream on by two, and the same command on the same
target taken later rolls different damage (A pressed every 8, 20 or 45 ticks: the first attack left 1,415, 1,400 and 1,392 HP).
With the same start state and the same pad input on every tick, the battle is identical tick for tick.

The effect modules draw only libc `rand` (981 call sites), never `HSD_Rand`; in the battles measured the `rand` stream did not reach
the battle logic (a title-demo battle in which effects drew `rand` up to 1,198 times a tick kept every other value identical). The
modules do decide how long each action lasts: with modules that end at once, a battle diverges from the first attack.

The sound driver has a third generator of its own, `sd_rand` (`g_sd->seed`, the same LCG as `HSD_Rand`, seed * 214013 + 2531011, returning bits 16-30; `sd_rand_range` for `[lo, hi]`), seeded once from `OSGetTick()` in the driver's init (`sd_srand`) and drawn only by the sequence player's random-play commands (`sd_seq.cpp`). It shares nothing with `rand()` or `HSD_Rand`, so sound never moves the game's streams, and its own values differ from run to run.

The intro (`battle_update`, `fl.wait_load`) waits until no DVD request is queued, every living monster's sound group is loaded and
every monster's model alpha has reached 0x80. The monsters fade in one after the other, 8 alpha a tick (16 ticks each). A second
battle in the same run skips the fade-in, so its intro is about 97 ticks shorter (`battle_setup_models` reloads a model only when
the slot's id differs, so a model still resident from the last battle keeps its finished fade; emptying the six slots with
`model_empty(slot, MODEL_ID_NONE)` between battles gives every battle the first one's timing exactly); a battle requested in the first ~100 ticks after
boot takes 105 ticks to reach scene 3 instead of 30, because the boot's own loads are still running. The game pauses only on the map
(scene 6, START), never in a battle. The computer switch changes timing too: the HUD fade holds 10 ticks only when the acting side is
the computer (`hud_hold = 0xA` when `ai != 0`), and phase 0x17 places the camera only for a human side.

Battle bookkeeping: `BattleState.order_head` counts the queue rounds started (0 at `battle_enter`, 1 once the first
queue is built). `battle_enter` sets `order_pos = 6` but does not clear `order[]`, so the last battle's queue stays there until the
first rebuild. `roster_before`, `exp_step`, `BattleSide.marshal` and `exp_step_marshal` are written only at the result (phase 0x80 to
0x81), so before that they hold the previous battle's values.

#### The computer player

Who decides a side's turns is that side's `BattleSide.cpu` bit (`battle_side_set_cpu`, `battle_side_is_cpu`). Only title.c writes it:
`title_enter` sets 0 for side 0 and 1 for side 1, the title's demo 1 and 1; `battle_enter` leaves it as it is, and it is 0 for both
sides at boot (`.bss`). With side 1's bit off, side 1's monsters get the full command menu: every menu phase works relative to the
acting side (target masks `side ^ t`, the card list, info, flee, guard, wait, the status-6 limits) and the HUD draws the menu for
whichever side acts; the buttons are still read from pad port 0 (2.7). The bit is read at every turn start (`battle_update`'s acting-side block) and on every tick of the command menu (phase 5), so a side switched to the computer during a battle is taken over from its next menu tick; a side already inside a sub-menu (cards, targets) stays there until it returns to the command menu. `menu_actor` is set only for a human side (phases 2-5, no popups), a few ticks after `acting` changes; with two computer sides it keeps its value from `battle_enter` (0).

Where `battle_turn_step` reads the bit: once per call into the local `ai` (used by the attack phases' human-only camera and HUD steps), and again in phase 5 itself. In phase 5 a human side gets the command menu; a computer side is sent to phase 0x10 with `timer = 0` and never reads the pad; 0x10 waits out the timer, becomes 0x11 and calls `battle_ai_choose` the same tick, which sets the decided phase: 0x12 (banner, then `next_phase`: attack, special or card), 0xB (guard) or 0xC (wait). The computer's path never enters the sub-menu phases. In phase 5, B (0x200, entry 6) is Wait: phase 0xC, which costs 50 score (`battle_add_score(side, -0x32)`) and ends the turn.

The sub-menus that wait on the pad, all reading only `battle_turn_step`'s `pressed`/`rep` (plus the stick for camera zoom in phase 8 when no button was taken), and their B (0x200) paths, each with sound 0x9001:

- phase 8 (item list, menu row 1; 0xD re-places the camera and falls into 8 the same tick): B (entry 3, always enabled) goes to 5;
- phases 0x13/0x14 (place the target cursor on own/enemy side) fall into 0x15/0x16 the same tick; 0x15/0x16 (choose a target): B goes to `after_phase`, which is 4 for attack and special (phase 4 re-places the camera and goes to 5 the next tick) and 0xD for an item card (back into the item list, so a second B reaches 5);
- phase 0x7D (information window, menu row 2, entered from 9): B (entry 6, always enabled) goes to 5 and sets `fl.show_plates`; phase 0x7E (its detail page, row 3): B (entry 6) goes to 0x7D. Both read buttons only while no UI box is moving (`ui_box_moving(-1) == 0`).

The command menu's buttons (phase 5, human side): A (0x100) attack, phase 6; Z (0x10) special, 7; X (0x400) cards, 8; L (0x40) 0xA; R (0x20) guard, 0xB; B (0x200) wait, 0xC; Y (0x800) information, 9 (which opens the window, 0x7D). In 0x7D, A goes to the detail page 0x7E, Y switches the side shown and B goes back to 5. Phase 6 sets 0x14 with `next_phase` 0x17 (the attack) and `after_phase` 4; in the target choice A, Y and X pick the target monster 0, 1 and 2 of the chosen side directly (sound 0x900A when that one is not a valid target). The card list's entry (menu group 0, mask 4) is enabled only when `battle_usable_skills` is nonzero, that is when a card with uses left has a valid target: a healing card on a full-HP team leaves X disabled.

So repeated B frames take any sub-menu back to phase 5 by the game's own handlers (at most three: 0x7E, 0x7D, 5 or 0x16, 0xD/8, 5), with no change to the battle state other than the phase, the cursor camera, `fl.show_plates` and the cancel sound.

The computer player (`battle_ai_choose`, battle phase 0x11; every enemy and both demo sides) works through a priority list, and the first
rule that fires decides the turn. A monster under status 6 (`battle_mon_status_mask` bit 0x40) skips rules 1-8 and only attacks (rule 9; rule 10 when no enemy is alive). All
"1 in N" rolls are `(s32)(N * (HSD_Rand() / 65536.0f)) == 0` with `HSD_Rand` in 0..65535. "Own side" means the acting monster's side,
including itself. No rule flees: phase 0xA is set only by the player's L button (`battle_turn_step`).
The player's side is held to the same limit: for a monster under status 6, `battle_menu_row_build` enables only entry 0 (A, attack) and
entry 3 (the 0x800 button, phase 9) of the command menu; special, items, flee, guard and B are refused with sound 0x900A and the phase
stays 5. The command menu reads the pad only from the frame after the phase becomes 5: the frame on which `battle_turn_step`'s case 2,
3 or 4 sets phase 5 returns before the buttons are read, so a press on exactly that frame is lost (a player holding a button through it
is not affected; only a one-frame edge is).

1. **Revive** (`battle_ai_revive`), when an own monster is down (hp 0; `battle_mask_filter(2, ...)`): the special attack if it is ready
   (`battle_special_ready`), reaches a down monster and has `MonsterDef.special.target_kind` 4; otherwise the first skill card (slot order
   0, 1, 2) with uses left, `SkillDef.effect` 1 and a down monster among its targets. No roll.
2. **Heal** (`battle_ai_heal`), when a living own monster has `hp * 100 / hp_max` below 50 (strictly, integer division;
   `battle_mask_filter_stat(sm, 0, 0, 0x32)`): the ready special attack with `target_kind` 2, else the first card with effect 0. If the
   special or card has `target_mode` 0 (one own monster), it heals the own monster with the lowest HP percentage below 50; other
   modes pick through `battle_pick_target`. No roll.
3. **Combination** (`battle_ai_combo`), only when the acting monster itself is below 30 percent HP (`hp * 100 / hp_max < 30`) or has at
   most 1 energy: the first card with uses left and effect 6, used for the trio of the side if one exists (`battle_side_combo`), else
   a pair with the next ally (`(mon + 1) % 3`), else with the one after (`(mon + 2) % 3`), each only if that ally lives and the pair is
   in `battle_combo_pair`. No roll.
4. **Cure** (`battle_ai_cure`), when a living own monster has one of statuses 4-7 (`battle_mask_filter_stat(sm, 4, 4, 4)`): the ready
   special with `target_kind` 3 and `special.eff_val2` 0, else the first card with effect 3 and `value2` 0. No roll.
5. **Special attack** (`battle_ai_special`), when `battle_special_ready` finds a target (at least 2 energy, the `status_b & 1` bit, not
   under status 6, and the `link_a`/`link_b` allies alive with 2 energy and not under status 6): **1 in 3**. A special of
   `target_kind` 2 (heal) or 4 (revive) is never used here, and one of kind 3 with `eff_val2` 0 (cure) only if its targets contain no
   own monster. Kind 8 counts as 0. The next phase is `kind + 0x1C`.
6. **Skill card** (`battle_ai_skill_card`): slots 0, 1, 2 in order; a slot is skipped when it has no target, no uses left or no
   `SkillDef`, when its effect is 0 (heal), 1 (revive) or 6 (combination), or when its effect is 3 with `value2` 0 (cure) and its
   targets contain an own monster. Every remaining slot gets its own **1 in 3** roll, the first success is used (next phase
   `effect + 0x45`). With three eligible cards the chance to use one is 19/27.
7. **Guard** (`battle_ai_maybe_guard`): **1 in 6**, phase 0xB (as the player's R: costs 1 energy, floored at 0, adds 300 to the side's
   battle score, sets the guard bit).
8. **Wait** (`battle_ai_maybe_wait`): **1 in 10**, phase 0xC (as the player's B: subtracts 50 from the side's battle score).
9. **Attack** (`battle_ai_attack`): the enemy with the lowest HP percentage below 30 (`battle_mask_filter_stat(enemies, 0x80, 0, 0x1E)`);
   if none, **1 in 3** the living enemy with the highest ATK (`MonsterStats.atk`; mode 0x81, op 5); else a living enemy chosen
   uniformly (`battle_pick_target` mode 3 rerolls a slot 0..2 until it hits one). Phase 0x17.
10. If no enemy is alive the attack rule fails and the monster waits (phase 0xC).

In the "lowest" and "highest" picks (`battle_mask_filter_stat` with mode bit 0x80) only a strictly better value replaces the
current pick, so the first monster `battle_mask_pop` returns wins a tie. `battle_pick_target`'s modes: 0 (one own monster) takes the
acting monster itself with 1 in 2 if it is a valid target, else rerolls an own slot until it hits a valid one; 3 (one enemy) rerolls
an enemy slot; every other mode takes the whole target mask.

So a monster with no usable special and no eligible card (and nothing to revive, heal, combine or cure) guards 1/6 of its turns, waits
5/6 * 1/10 = 1/12 and attacks 3/4. The computer never uses a combination card while healthy and with energy to spare, and never uses
a heal, revive or cure card except when rules 1, 2 and 4 call for it.

#### Presentation

Each arena has camera positions (`ArenaDef.cam_pos_*`, masks, a maximum offset). In the command menu and the skill list (phases 5
and 8) the player moves the camera: the D-pad steps a viewpoint through a grid of 10 columns by 3 rows (`cam_pos_idx[0]`, `cam_pos_idx[1]`,
the allowed cells are `ArenaDef.cursor_mask`; each step re-enters phase 4) and the main stick's Y changes the camera's depth at that
viewpoint by `4 * stick / 72` units a tick (`battle_cam_push_out_cur`), never closer than `cam_min`, never farther than `ArenaDef.cam_max` (140
and 240 in the arena where it was measured) and never so close that a monster leaves the view (`battle_cam_push_out`). These depths
are `BattleState.cam[10][3]` (+0x334..+0x3AB, one `f32` per grid cell, column `cam_pos_idx[0]`, row `cam_pos_idx[1]`): `battle_cam_setup` fills
each with the distance from `ArenaDef.cam_pos_a[col][row]` to `cam_center`, then starts at cell (3, 1) ((2, 1) in the God-summon arenas, whose `cam_min` is 220 or 500 instead of 140) and moves the cursor a random 0-9 column steps and 0-2 row steps (`battle_cam_cursor_step`, the same steps as the D-pad's);
`battle_cam_fit_positions` (once in `battle_draw_3d` when the fight starts, and in `battle_turn_step` phase 0x69) runs `battle_cam_push_out` on every cell (depths
-1000 and 20) to fit the monsters; and `battle_cam_place` mode 0 puts the eye on the line from `cam_center` towards
`cam_pos_a[col][row]` at that cell's distance. The player's changes stay with their cell until `battle_cam_setup` runs again
(`battle_enter`, and `battle_turn_step` phase 0x6F after a summon switched the arena) or a fit pushes the cell out.

**So a grid position sets only a direction** (read from the code and measured in a running battle). `battle_cam_push_out`
sets the cell to `clamp(maxd + cam + depth, cam_min, cam_max)`, where `maxd` is the largest amount by which a living monster's bounding
sphere (`model_get_radius_bounds` round `model_get_center`; the Gods' and the three special forms' models 0xA1-0xA3, 0xB4-0xB6 left out)
reaches past a plane `depth` units along the camera's view axis, the plane built from the eye that `battle_cam_fit_positions` sets to
`cam_pos_a[col][row]` itself, and `maxd` is never below 0. The first pass (depth -1000) brings every cell down to `cam_min`; the second
(depth 20) leaves `cam_min + 20` unless a monster reaches the plane 20 units behind the stored position. So once the fight starts every
grid cell's eye stands on the line from `cam_center` towards its `cam_pos_a`, 160 units from the centre (140 + 20; 240 in arenas 14
and 17, 520 in 18, never past `ArenaDef.cam_max`); the stored distance is used only for the first picture after `battle_cam_setup`.
A copy of arena 1 with the cursor masks cut to cell (3, 1) starts at that cell with a depth of 160.00 (arena 1's `cam_max` is 240). The
B and C positions (target choice) keep their stored eye, which `battle_cam_frame` then moves to frame the targets. `battle_cam_frame` keeps the eye within `ArenaDef.cam_max` of `cam_center`.

**The battle camera is game state, and it never cuts** (read from the code and measured). Logic reads it: `battle_cam_push_out`
reads the camera's inverse view matrix and writes `BattleState.cam`, `battle_cam_place` (27 call sites, eased moves or an instant set) reads
the eye vector for a move's length, `battle_cam_setup` picks the start cell with two `HSD_Rand` draws, and 20 effect modules shake or move
the camera (4 of them push the camera stack or start a model camera) and copy its view into their state. So any picture drawn from
another viewpoint must leave the camera itself untouched. In more than 60,000 battle ticks on arenas 1, 3, 5, 6, 7, 13 and 17 every
framing move was eased and no model camera started: model cameras come only from event scripts, the title and the effect modules
z008, z020, z168 and z171 plus the bgd/hrp portrait parts.

**Where the monsters stand** (`battle_mon_place`, at the battle's set-up and after each change of a monster): side 0 at +z, side 1
mirrored through the centre (x and z negated); monster 0 at (0, 0, 40 + size_z / 20), monster 1 at (size_x0 / 20 + size_x1 / 20, 0,
40 + size_z1 / 20), monster 2 at (-(size_x0 / 20 + size_x2 / 20), 0, 40 + size_z2 / 20), the sizes being the `MonsterDef` widths and depths
of the models in the side's three slots (tenths of a unit; an empty slot counts 10 units for each term). Side 0's models are turned
180 degrees about y (they face side 1), side 1's are not turned. The arena's scenery has no scale in a battle.
`BattleState.hud_rect[4]` (+0x324..+0x333) is the x, y, w, h of the selection frame `battle_draw_action_hud` last drew in the info
view: each draw queues a box that moves from `hud_rect` to the new frame (a monster tile at `x = slot * 0x57 + 0x1D`, `y = 0x15A`,
80 by 80, or in phase 0x7E a 0x10C by 0x20 page row at `y = info_row * 0x1C + 0xFE`) and stores the new one; phase 9 of
`battle_turn_step` seeds it with the tile of the monster whose info opens. While a target is chosen (phases 0x15 and
0x16) left and right step the camera through the groups of pickable monsters (`cam_pos_idx[2]`, `cam_pos_idx[3]`). Y in the command menu opens
the monsters' info (phase 9, then 0x7D): the Team Make Up detail window on the left, the three monsters of one side in tiles at the
bottom (left and right pick one, `phase_arg`; Y flips to the other side; L and R change the window's page, `unk3FC`), A in 0x7E shows
the page's rows (up and down pick one, `info_row`), B goes back. A lunge follows the monster's animation window
(`MonsterDef.anim_win`, `battle_mon_lunge`). Damage numbers (18 `BattlePopup`s) count up and fade. At the
result (`battle_update` phase 0x80) every living monster gets a result popup of kind 0xB (its side won), 0xC (lost) or 0xD (draw). Sound cue slots and banks (id + 1)
are prepared at the start, and the battle waits until every monster's sound group has loaded.

**Where the HUD puts each side** (`battle_draw_hud`). The HP plates (`battle_draw_status_plate`, 192 by 80, while
`plate_fade` is not 0) are side 0's at the bottom (y 0x178) and side 1's at the top (y `0x18 - top_plate_slide`: pad bits 0x100000/0x200000 slide
the top row off the screen and back, `top_plate_slide_step`), monster 0 in the middle (x 0xE0), 1 on the left (0x10), 2 on the right (0x1B0),
the same for both sides. Each plate holds the portrait, the HP numbers and bar and the energy icons (two rows of six); its status
icons sit in a 28-pixel strip that the plate's `side` places above the plate for side 0 (y - 0x1C) and below it for side 1
(y + 0x50), and a monster in `acting_latch` gets a highlight. The command banner (`battle_draw_command_banner`: for a basic attack the acting monster's
Battle Art name, message `0x1AB + id`, not its own name; else the special attack, the card or message 0x43) is centred over the acting monster's plate column (x 0x140, 0x70, 0x210 for monsters 0, 1,
2) and also placed by side: `y = 0x18 + 80 * w / 128`, mirrored to `0x1C0 - y` for side 0, and for side 1 `w` loses `top_plate_slide` so the
banner follows the top row's slide. The score is drawn only in the START summary (`battle_draw_summary`, while START is held): side 0
in the left column, side 1 in the right (`x + side * 0xA0`), each with its marshal's portrait (or the first monster's) and `score_shown`,
emblem 0x47 between them. The other HUD pieces have fixed places (the command rows at (0x1D0, 0x80), the info view) or follow the 3D
view (target markers, popups); the info view's selection frame is coloured by the side shown (`phase_scratch`), not placed by it. None of
these draw functions writes battle state.

**The pointing hand** is model slot `0x27`, placement 19 of the arena's `BATTLEnn.MRG`: the same 0x14E20-byte glove piece as the map's
pointer (arenas 0-18; arena 19's archive is empty). `battle_build_arena` tints it yellow (`model_set_color_b(0x27, 1, (hud_dim,
hud_dim, 0, 0x80))`), moves it to (0, 100000, 0) and hides it. Every tick (`battle_update`, not in scene 8) it is shown unless a model
camera plays or the load wait runs, then put 5 units above the top of the recorded bounds of the first monster of `acting_latch` (else
`acting`), and hidden when that monster has no centre or bounds; so it points at whoever acts, the computer's monsters included. At the
result (0x7F) it plays animation set 1 when side 0 won, set 2 when side 0 lost (an open palm, seen in a test run; nothing on a draw), where it last stood. Only the
model's draw, its `model_update` (the main loop updates visible slots only, so a hidden hand does not animate, as in the original under
a model camera) and `model_is_in_view` read its visible flag; no battle logic reads slot 0x27.

**Names on the battle screen.** The battle scene draws a marshal's name (message `0x172 + Formation.marshal`, read with
`text_get_message` into 16-bit glyph codes and drawn with `text_draw_codes`) only in side 0's experience window
(`battle_draw_marshal_result`, phase 0x82). The intro's team plates (`battle_draw_team_plate`: the marshal's portrait and name, side 0
in green at the top left, side 1 in red at the bottom right, with the three monster portraits) are drawn by the scene that starts the
battle, the map (`map.c`) or challenge mode (`card_menu.c`), through `battle_intro_draw`, not by scene 3; a battle pushed straight onto
scene 3 (the debug menu's BATTLE row) has no intro: only those two scenes call `battle_intro_reset`/`battle_intro_update`, so `BattleState.intro_frame` stays 0 and `battle_intro_draw` draws nothing. The other texts are monsters' (banner: Battle Art `0x1AB + id`, special
attack `0x266 + id`, card `0x552 + id`), the popups' fixed messages 0x41-0x4C, and the info view, which shows only the monster pages
(`battle_hud_slot` gives `hud_draw_unit_panel` modes 0-2, never the marshal page 3). The summary shows the marshals' portraits but no names.

**Screen projection and the arena's symmetry** (read from the code). Two battle overlays are placed by the game's own projection, not by GX: the popups (`battle_popups_draw`: damage numbers, GUARD, WIN/LOSE) and the target markers of phases 0x13-0x16 (`battle_draw_hud`, `battle_draw_portrait_cell`). Both take camera slot 0's view matrix (`HSD_CObjGetViewingMtxPtrDirect(cam_get_cobj(0))`), put the model's centre into view space with `math_world_to_view` (skipped when the depth is under 0.1) and draw in 2D at `633 * x / depth`, `633 * y / depth`; the popups are also sorted back to front by that view z. Both are draw only (no state is written from the result). Elsewhere in the battle the view matrix feeds only culling and sorting, not 2D placement: `light_shadow_prepass` culls shadow casters with `model_is_in_view` on slot 0's matrix, `model_is_in_view`/`math_view_depth` on the current camera cull and depth-sort the model slots, and the effect modules project their own quads (`math_world_to_view` on a view copied with `cam_copy_view_mtx` into their state, about 470 call sites). The shadow receivers' texture matrix (HSD `TEX_COORD_SHADOW`, `tobj.c`) is `tobj->mtx` times the current camera's inverse view matrix, loaded as a post-transform matrix whose texgen source is the position through `GX_PNMTX0`, so it is applied to view-space positions: the projected shadow texture lands where the receiver is in the world whatever the camera. `battle_mon_place` puts side 0's monsters at z = 40 plus their footprint (monster 0 at x = 0, 1 at +x, 2 at -x, offset by the monsters' `size_x`/`size_z` / 20, 10 for an empty slot), y = 0, and negates x and z for side 1: the two sides are mirrored through the arena centre (the world origin), so a 180-degree turn about the world y axis maps each side's positions onto the other's formula exactly (with that side's own monster sizes).

Details: [battle_types.h](../include/game/battle_types.h), [game-structs.md](game-structs.md) 4.6.

### 3.7 Effect modules (attacks, spells, hit flashes)

The visuals of every attack, spell and hit flash are code, in 233 relocatable modules (REL) in two archives, loaded on demand:
3,997 functions and 4.17 MB of `.text`. Nothing in `main.dol` knows what an effect looks like.

Eleven modules (b014, b047, b053, b070, b097, b111, b127, b148, b160, b165, b166) save the battle camera's eye and interest when
they start (`cam_get_eye`, `cam_get_interest`), shake the camera for a number of ticks (10 to 60) and write the saved pose back at the
end (`cam_set_eye`, `cam_set_interest`). Ten of them ask for "the camera in use" (slot -1, which `cam_get_cobj` resolves to the camera
pushed on the camera stack, else the model camera playing, else the slot `g_cur_cam_slot` selected last); b127 asks for the 3D
camera (slot 0) by number. The game starts an effect inside the scene's update, where the 3D camera is selected, so slot -1 is the
battle camera; the same call made with the HUD camera selected would save the HUD camera's pose and later put it on the 3D camera.
The saved pose is the camera's at the module's start: if the battle moves the camera while the effect runs (timed moves,
`cam_fx_start`), the end of the shake puts it back where it was. The battle waits for its effect: while any effect module runs, the battle (and the attract demo's battle script)
does not advance, so the same battle state is reached whichever module ran before. The console loads a module asynchronously, so a
module becomes runnable a few ticks after its load is requested (`effect_module_load`, polled with `effect_module_find(kind, id)`).
Two module families (b149/b157/b130 and b015/z039) follow a list of path points rather than the two end points: the funnel is placed and drawn once per point of the first target (attachment slots 1 and 2), the first helix alone until the last point, and the 192 sparks of b015 restart at the next point and fly away from the third. The start of such an effect ignores a failed texture load (b015) or reports it (b149 family).

| Item | Detail |
|---|---|
| Archives | `effect/B_MODULE.MRG` (183 slots, kind 0: monster *n*'s basic-attack effect is slot *n*) and `Z_MODULE.MRG` (311 slots, 50 valid; slots 165 and 176 hold no module: their first 118 and 288 bytes (46 and 129 of them non-zero) are the spill-over of `z164` and `z175`, whose non-module bytes after `impOffset + impSize` (974 and 4,824 bytes) run past their 0x8000 slot (each module was written with its leftovers as one block of 0x8076 and 0x8120 bytes; the 8-byte relocation entries carry on across the boundary without a gap): relocation tables (types 1, 4 and 6 on sections 1 and 4, each ended by `R_DOLPHIN_END`) and import tables naming module 32 (slot 165, offsets 0x7396/0x7D2E) and module 148 (slot 176, 0x7500/0x7EE0 and 0x7598/0x7FA8), larger than in today's `z150` (0x644C/0x6DDC) and `b152` (0x46B0/0x4BC8); `effect_module_load` reads only a slot's own 0x8000 bytes and no monster or skill card names either slot. Every slot of both archives has such leftovers after its module (37 B modules among them); some follow the module's end rather than the slot (z037, z048 and z071 end at different offsets and each has exactly 15,825 trailing bytes); kind 1: special attacks and skills via `fxm.fx_module`, 12 bits, 0xFFF none). Module `(kind, id)` is at offset `id << 15` (0x8000-byte slots, no table of contents); names `b002`, `z310`. Kind 2 has no file. Skill card 50 (Electro-Whip, category 0) names `z306`, a slot that is all zeros on the disc; no other monster or card names an empty slot. |
| Who an attack effect is for | The battle starts a monster's basic attack with `effect_start_simple(0, id, 0, targets, acting_latch)` (phase 0x19 of `battle_update`) and its special attack with `effect_start_simple(1, def->fxm.fx_module, fx_arg, targets, mask)` (phases 0x26, 0x2A and their variants; a linked special attack's mask holds the attacker in the upper 16 bits as well): the fifth argument, published to the module as `effect_get_arg_c`, is the attacker's bit (`side * 8 + monster`), and `BattleState.acting_latch` keeps it while the effect runs. Skill cards start kind 1 with the card's own module. |
| Special attack phases of `battle_turn_step` | Phase 0x31 waits for the module to load, 0x32 starts the effect and rolls each target (`battle_special_lands` into `roll_mask`), then falls straight through into 0x33 (`battle_run_special_status`) in the same frame instead of returning (the basic attack's 0x19 returns after setting 0x1A). |
| Support and healing auras (z261, z273) | Drawn round every target of the second mask in turn (`ctl->nb` targets), each time moved onto that target's attachment point on the ground and scaled by its model size (`monster_get_size`: the larger of width and depth, / 30 for z261 with three times that upwards, / 20 for z273). z261 is a ground disc of four coloured bands, eight rings that sink from 50 units down to the ground one after the other, a textured dome of 8 x 10 quads and 60 sparkles spiralling up; z273 a disc, a textured wall rising out of a ring, 48 sparkles and 32 two-point streaks. The start argument only picks colours (4.4). Both modules also start a double 256-mote cloud (`fx_dual256_init_z261`) that no function runs or draws (only its source point is kept on the first target), and their sparkles twinkle by drawing 1.5 times larger at half alpha on odd frames. Timeline (frames of the entry function): aura from frame 10, stage 1 at 0x3C, closing at 0x78 (z261: rings stop at 0xFFFE, then 0xFFFF at 0x96; z273: 0xFFFF at 0x78), fade-out by 0x300 per frame, end at 0x12C at the latest. |
| Textures | The modules take textures only from the battle effect set, `asset_get_image(4, 0, n)`: `Texture/EFFECT.MRG`, one TPL of 66 images (mostly CMPR, three IA8 and two IA4; 16 to 128 texels a side, two of them not powers of two: 48 x 128 and 57 x 220, both clamped). Most modules look them up once when they start and keep the descriptor; Blue-Eyes White Dragon's funnel (b000, b172, b173) uses images 1, 2, 36, 37, 40, 45 and 49. Besides those, modules draw with render textures (`fx_tex_slot_get` screen copies, `model_capture_simple` model captures). |
| Slot leftovers | The loader reads the whole 0x8000-byte slot at `id << 15` but links only the REL; the rest of the slot is old data (2,487,150 bytes over the 233 slots after trimming). 1,468 of 7,741 non-empty 32-byte windows equal bytes of some module's live REL, but 1,128 of those also occur in the module's own code (shared library bodies); only 340 match other modules alone, 327 of them in b178 (funnel code of b000/b162/b163/b172/b173/b181/b182). Sibling modules have near-identical leftovers (b000/b172 99%, b008/b135, b025/b040, b016/b122, b029/b098 96-99%; 34 modules match another's at over 90%), so they look like leftovers of common earlier builds (inference). The leftovers hold debug strings that exist nowhere in a live REL or in `main.dol`: "LOCAL FRM:%04d" and "USE WORK:%04XH" in 42 modules (37 b, 5 z), "USING%3d/%3d" in b050, b120, b159, z008, z175, "IN_RING2" / "ACT_RING2" in b053, "Time > %d", "EffeData Flg > %d", "Beam10 Flg > %d" in b178, and "Size = 0x%x", "Time > %d", "EffeData Flg > %d", "Noroi4Z Flg > %d", "Target > %d" in z270: 44 modules in all. |
| REL ids | The REL header id is not the slot: 7 is z310, 8-50 the other z modules in ascending slot order, 51-164 b modules ascending; then 165-170 (z008, z098, z162, z168, z175, z180) and 171-239 (69 b modules) start the order again, a later batch (inference); ids 1-6 are not used. The 42 modules with the LOCAL FRM / USE WORK strings are all in ids 165-239, but b178 (id 161) and z270 (id 44) carry debug strings of their own. |
| Format | REL v2, 14 sections, `prolog`/`epilog` stubs at offsets 0 and 4, `unresolved` = the effect entry. Imports 120 `main.dol` functions (45,175 `R_PPC_REL24` calls), no data, no cross-module imports. Presentation only: they draw, move the camera, animate models, and do not change game state. |
| Loader | [effect_module.c](../src/game/effect_module.c) (`0x801BF220`): 16 module entries (FREE, LOADING, LINKED, IDLE; the lowest-priority idle one is evicted); a 0x8000-byte read into `0xC8000 + idx * 0x8000`, then `ICInvalidateRange`, `.bss` allocation, `OSLink`. |
| Slots | 4 effect slots (0x20 bytes), each with a 0x8000-byte work area. `effect_start` runs `prolog()` if the module is unused, then `entry(work, args)`; each frame `effect_update` calls `entry(work, -1)`; -2 pause, -3 stop; result 5 = finished; `epilog()` runs for the last user. |
| Handshake with battle code | Battle reads an effect's state as its hit trigger (`effect_slot_status` "is running", `effect_slot_result` state); damage functions apply the hit when it says so. There is an apply-at-once path when no effect runs, so a battle works with every module "finished" at once: hits land immediately and the visuals, hit animations and hit sounds guarded by `effect_slot_status` are lost. |
| Wrappers | `battle_model_afterimage`-`battle_model_front_point` resolve a battle handle (`battle_mask_pop`, `battle_mon_model_slot`) and pose or animate that monster's model for the module. |
| Target lists | The model-animating effects start with `fx_collect_targets*` (36 z-modules): `effect_get_arg_c`/`effect_get_arg_b` return the effect's two target masks, `battle_mask_pop` takes the next (side, monster) pair out of a mask and `battle_mon_model_slot` turns it into a model slot; the first mask's slots go to `work+4` (count not kept, at most 6 by layout), the second's to `work+0x1C` with the count at `+0x34`. The first model then gets `model_set_attach_joint(slot, set, value)` calls with module-specific values (one to four joint sets), every model of the second mask `(slot, 0, 1)`. An attachment point's position exists only after the model's update has run with its joint (`model_update` sets bit 0x8000 of `attach_joint`), so a module that reads a point right after setting it can get nothing: b172 does at its first tick (seen in a PC trace) and keeps the position it had. On a model without the joint, `model_get_joint` refuses it (joint index past `joint_count`) and the point stays missing. |

Inside a module, `work` is a 0x8000-byte area that the module lays out itself (frame counter at +0, then a state struct; per-frame
scratch is a big stack struct, up to 0x7550 bytes). Effects are built from a common effect library (`fx_*`: sprites, strips and
ribbons, rings, discs, beams, debris, orbs, trails, bursts, splines, wave rings, funnels, grids, motes) linked into the modules. The
3,997 instances are only 1,528 distinct body classes, and the modules form near-identical families. Pool entries start with
`life, delay, life_max, flags` (sprite 0x28 bytes, ring 0x58, strip 0x38, beam 0x44, disc 0x40) and tick by one rule: `life == 0`
means free, otherwise `delay` counts down first and then `life--`. The library's literal pool survives in 157 modules although its
unused functions were dead-stripped; the same 157 modules also carry a second dead-stripped pool, a 7-word block (a green `GXColor`, zeros and 0.1) just before the literals of their entry function. Modules build prims like game code (2.4).

Several effects share one skeleton. The entry function keeps a controller (frame counter at +0, which wraps at 0x1000000, the model slots of the two target masks, the two attachment points and their difference, the
view and base matrices, `done` and `running`) followed by the effect's own work area at +0x30C. Its parts run on a **stage number** that the entry function pushes up at fixed frames (typically 1, 3, 4, 5, then 0xFFFE and 0xFFFF
to start the end, and 0x10000 when everything has stopped, which sets `done`): a part whose progress reaches 0x4000 starts over and counts a lap while the stage is below its closing stage, and stays at 0x4000 after
that. Rings of orbs and streams use a progress per element of `-i * 0x4000 / n` at the start, so the elements follow each other, and an angle built from the lap count for a different shape on every lap. The big beam effects
(b099, b100, b008 and their families) put a scratch area of up to 0x7F0C bytes on the stack (two `stwu` for a frame over 32 KB) and call a dozen place and draw bodies on it.

Two more stream-burst variants add their own part behind the streams' work area (at controller +0x30C + 0xA20): b048 draws **ten flares** on the first target (screen-space quads that grow with a progress value, shifted against the target's offset from the screen centre and wobbled by two sines; the colour is a fixed blue-white, the alpha fades with the stage) and b082 draws **six lightning ribbons** between the first target's attachment points (25 points per ribbon with two sine wobbles, 24 textured flat segments each, a light that fades in and out, the model asked again every frame for 11 of 21 effect id pairs in a frame-shifted order). b137 shares four of b082's bodies: it is a wave effect with twelve rings (not sixteen) whose ring points are twisted by two more growing circles that turn one way on odd rings and the other on even ones, the arc part drawing all three bands of each ring segment, and the six lightning ribbons of b082 between the source's attachment points; the source is the first mask's point 0 every frame, the wave starts at frame 25 and the effect ends after frame 300. b096, b151 and b035 are a "motes burst": a beam between the targets with a 16-ring x 33-point shell, a 64-mote orbit, a 128-mote swarm, a disc, bands and the b048 flares; their third part (256 motes) is initialised and never updated or drawn, and their start function always reports success whatever the inits returned. Bodies: `docs/effect-lib.md`, "Families".

Two more families sit on that skeleton. The **path funnel** (z064, z068, z154: 0x454-0x498-byte entry function, work area +0x30C) is the b000 funnel whose far end walks along up to six path points (the second target mask's attachment points, taken on the first frame with y cleared; z154 uses the mean of two attachment slots as the source): the funnel (two rings, a helix, bands and lines), a 32-orb double ring (+0x228 behind it) and two 128-orb rings (+0x798), stages pushed on at fixed frames, `moving` set at frame 0x3E/0x4B so the walk starts, effect over after 180 frames. The **orbit-and-sphere burst** (z299, z257) is the z270 motes burst or the b048 flares plus a part of its own at +0x30C: 16 streams of 11 points whose second sine pair is driven by the frame, 24 more streams, a 13 x 13 point textured sphere (12 x 12 quads, each drawn twice, the texture window scrolling with the frame), a 64-orb ring and a screen-space band; its entry function gives up after 180 (z299) or 300 (z257) frames and, in z257, keeps a loop over the target count that does nothing. Bodies: `docs/effect-lib.md`, "Families".

The **three-effect module family** (z030, z075, z150; 0x420-0x458-byte entry function) puts three parts on the skeleton: behind the controller (+0x30C) the first effect's work area (0x3F4 bytes: three rings of 16 points whose radius wobbles with a per-point phase, a ring of 16 orbs, and a band of two circles of 17 points at the attack's centre, all moved to the centre the band reaches while its progress runs), at +0x700 the second effect's (0x1350 bytes: a swarm of 48 orbs and two rings of 64 orbs, drawn once for each of two sections whose start points come from the second mask's attachment points: points 0 and 1 for two targets, 1 and 2 for three or more, and two points 32 units either side of point 0 for one target) and after it the two 128-orb rings every module of the pool-prefix families carries. The entry function takes the mean of the first two attachment points of the first target (z030) or the first attachment point (z075, z150) as the source, the mean of the second mask's attachment points as the end point, and starts the three parts at fixed frames (z030: rings 8, first effect 0x28, second 0x46, stages at 0x1E, 0x37, 0x6E, end of running at 0x8C; z075 and z150 have their own schedules). Each effect lights the scene with a point light (descriptor 0.99, 3.5, type 2) that fades in at +0x800 (+0x1000 in the second effect) and out at -0x800 (-0x300) per tick.

**Path funnel and screen ribbon (b002, b009, b079).** b002 is the b000 funnel (two parts, work areas at controller +0x30C and +0x4F4) whose first part follows a list of three path points: before stage 2 the aim, matrix and draws of the first part run once per point (the end point is the target) and the entry function asks the target for the three points every frame; at the start it sets three attachment points of the first target (0x30, 0x38, 0x42), pushes the stages on at frames 0x14, 0x1E, 0x31, 0x37 (the second part's second init), 0x8C, 0x96, 0xA0, 0xAA, 0xAF and ends after 0xC8 frames. b009 and b079 are a model-chain effect (eight model shells, a 16-ring shell of motes, 128 trail motes, a spark layer) with a **screen-space ribbon**: 3 columns x 33 rows of points in 640 x 480 screen units (z = -633) plus two jittered copies used as texture look-up points of the screen copy, drawn as two columns of 32 quads; the stages 1, 2, 3 and 0xFFFF come at frames 0x4B/0x5C/0x87/0x96 (b009) or 0x5F/0x76/0x96/0xA0 (b079, whose step starts at frame 0x3A and whose start ignores the init's result). Bodies: `docs/effect-lib.md`, "Families".

Small differences between the copies of one library body are real and per module (details in
`docs/effect-lib.md`): the 256-orb draw of b023, b073 and b146 sorts each orb by `4 * (depth - size)` (the others
by `4 * depth`); b002's funnel line sorts each segment by its first point's depth (the library body by the deeper of the two ends)
and its band without the library's 10-unit bias; b002's second funnel part starts with row sizes 0x10 (the library's 4); b136's sprites
and grid motes blend with mode 2 (`prim_set_blend_mode(prim, 2)`, the others with 1); the helix and shell counts of b002 drop to one when
`live + 1 < total`; b117's cylinders (17 rings) flare outwards by `kx * (1 - cos(progress))` towards the far end. The shells' alpha
scale (`amax` of the shell layer) is a byte.

**Aim.** An effect that goes from one monster to another (the funnel of b000, b172 and b173 (Blue-Eyes White Dragon's basic attack), b162, b163, b181, b182; the beam, wave, swirl, scrmesh, streams, rib and rite families; the tails and the beam steps of about 60 other modules)
takes the two attachment points `src` and `dst` (`battle_model_attach_pos` for joint 0 of each target) and aims with two angles in units of 32768 = pi: the pitch `rx = atan2(sqrt(dx*dx + dz*dz), dy)` (from +Y down to the line) and the heading `ry = atan2(dx, dz)`,
where `atan2(y, 0)` is answered as +-pi/2 (`math_atan2`, the helper `fx_atan2`). `math_build_srt` turns them into the matrix `T * Ry * Rx * S` (the effect's local +Y axis lies along the line), which is concatenated behind the camera's view matrix. What
the effect draws through that matrix (in the funnel: the mesh band and the two ring fans) follows the line; what it places in world space (the funnel's guide line, the helices at the end points, the orbs and
streams, which move relative to a point) is projected by the camera's view directly. The square root is the refined `frsqrte` (`fx_sqrtf`, the code of `sqrtf` in `math.h`); `__frsqrte` is a compiler intrinsic, and `fxlib.h` declares it
(`double __frsqrte(double)`, as `math.c` does) so that a host compiler passes the argument and takes the result correctly. The same root is the length that normalises the direction of `fx_spline3` and the hull of `fx_cones_step`.

**Arches.** b131 strings its sixteen twisted bands along an arch: a parameter block `{ n, amp, a0, da, a, b, pp }` (n = 15 segments,
height 30, angle 180 + k * 0 degrees, end points a and b, output array) is filled at frame 0x18 (first target's joint to the second
target) and again at 0x28 (second target back to the saved joint position); the code writes pp[0] = a and then, for k = 1..n, a point
`r = amp * sin(k * 180/n deg)` out from the chord, turned about it by `a0 + k * da` degrees, at height `k * |b - a| / n` along it,
through the aim matrix of the chord (the pitch/heading pair above, built by a small inline `fx_aim_mtx`), plus a. Each band is then
spawned on one chord piece `path[idx]..path[idx + 1]` per frame (frames 0x18-0x37), aimed at the next point. The block lives in the
frame and is read back every iteration (the original passes it by address).

**Surge (b129, b132; b123 adds a second part).** One work area at +0x30C (`FxSurgeWork`, 0x2094 bytes): a streak from the first target's
attachment point 0 towards point 1, 128 sparks that spiral up from the source (they turn into a second, rising kind once the stage reaches
0xFFFE), four pulses that travel from the source to the target as two-piece strips, and 12 bursts round the target, each a ring of 16 glow
sprites plus 96 strip pairs; a burst restarts at the target with a new seed (+0x7576) when its last ring sprite is through, until stage
0xFFFE. The bursts only run once the pulses have arrived (`pflag`, set by `fx_pulses4_step` when a pulse passes 0x3000). Of each burst's
96 strips only the first 16 are ever drawn (the draw loop runs to 16, the place loop to 96: an original quirk, visible as sparser bursts
than the data allow). The light alternates between the source and the target every frame. Like b014 and the other camera-shake modules,
the effect saves the camera's eye and interest at the start (`cam_get_eye`/`cam_get_interest`) and writes them back every frame
(`cam_set_eye`/`cam_set_interest`) until it is over. The per-frame scratch is 0x9A18 bytes (the step function allocates a 0x9A98-byte frame).

**b110** is the burst family (b091) with part P cut to 128 motes on two fixed lines (attachment points 0x3F and 0x49 of the first target,
each lifted by 2) plus 64 spray motes of two kinds that bob on a sine round their start points (`FxBurstP2`, 0x1648 bytes); part Q is the
family's own, and there is no part R.

**Vortex (b078, b106, b164).** One work area at +0x30C (`FxVortexWork`, 0x564 bytes, `fx_vortex_update`): the effect's matrix is built
from the two end points as in the funnel, and a centre (+0x44) travels along the line from the source to the target by
`16384 * (1 - cos(phase)) / 32768` of its length (phase 0..0x8000, so it eases in and out) with a sideways wobble of `k5C * sin(2 * phase)`;
the effect stops running when the phase reaches 0x8000. Round the centre: a band of 32 rings that rise and widen with their progress (each
ring's top edge is the next ring's bottom edge, drawn twice with two texture scrolls), 16 rings of 16 orbs and 10 rings of 10 orbs (centres
pushed out by `shift_dist * shift_scale / 16384` in a direction that turns with the progress), 16 cylinders and 160 spark pairs (every odd spark draws its
second point 1.5 times as big with another texture). Every ring set starts with its progress counters spread one cycle behind zero
(`-i * 0x4000 / count`), so the rings appear one after another and then loop. b078 and b106 also start the funnel's second part
(`fx_fn_init2`/`fx_fn_init2b` at +0x870, restarted at frame 0x37) but never update or draw it: dead work in the original. The modules
were even built with the second part's update and draw code (`fx_fn_update2` and its eight callees): the linker stripped it because
nothing calls it, but its literals (1.2, 1792, 336, 1536, 1/128, ...) stay in both modules' literal pools. b164 has no
second part; it puts ten flares on the first target (`FxFlareWork` at +0x30C, the vortex behind it at +0x3C0) and its centre starts at the
target (phase 0x8000, no wobble). The orb draws add an angle base that is never set (an uninitialised register in the original).
The per-frame scratch is 0x7B74 bytes (the update allocates a 0x7CC0-byte frame and addresses it through r31).

**Volley (b128; b123 after its surge).** Up to 12 shots fly from attachment points of the first target to the second target one after
the other (`FxVolleyWork`, 0x2C8C bytes; b128: 12 shots from joints 0x3B, 0x44, 0x3C, 0x45, 0x3D, 0x46, 0x3F, 0x47, 0x40, 0x39, 0x41, 0x3A, started
`-i * 0x6000 / 12` apart; b123: 4 shots from joints 0x23..0x26, `-i * 0x1800 / 4` apart, blue instead of green). Each shot has its own aim
matrix (the controller's matrix built from the shot's start point and the pitch/heading of the line to the target, unit scale, kept in the
work area), and everything of the shot is projected with it: a two-ring disc that travels the shot's length as `1 - cos(progress)` with a
sideways swing `24 sin(2p)` round a per-shot angle (`i * 0x3832`) and a rise `16 sin(2p)`, then widens over the impact half
(progress 0x4000..0x8000) and fades; on odd frames the rings are 1.15 times larger and turned by 1/8 turn (a flicker). Each shot trails 32
sprites that restart at the disc's current position. A shot that has not started yet takes its start point again every frame. The impact
(stage 5, set at a fixed frame) adds 128 spark pairs, 96 two-layer orbs and a point light at the target that rises by 0x1000 a frame and falls
by 0x300 when the stage reaches 0xFFFF. From a fixed frame window the camera's eye and interest bob together (b128: `3 sin(frame * 0x4000)`;
b123: `(8 - 8 (f - 0x7D) / 50) sin(f * 0x4000)`, with a dead first branch for frames 0x1F..0x47 that the window never reaches) and are put back
afterwards. The step's scratch is 0x3494 bytes.

**b084** is b119's trail of 48 particles with other joints (0x25, 0x2C, 0x23, 0x4A, 0x17, 0x4D, 0x53, 0x55), earlier frames (update from
0x22, stop at 0x60) and other colours (ring points `{FF, 60, 10, 08}`, sparks `{FF, 40, 10, 80}`, spark texture cell u 0x60, v 0).

**b031** is the path stream of z037/z047 without the path (`FxPb31Work`, 0x1B50 bytes): ring A is the 128-mote spray of `fx_motes128f_place`
between the host's two points, ring B 20 sprites round the target point, ring C eight trailing sprites per ring B sprite and ring D a glint
on each; the dual orb rings (`fx_dual128_init_p2`, `fx_orbs_step`) run from frame 10 from the first target's attachment point 0 (joint 0x33),
the stream from frame 0x3C from its point 1 (joint 0x7B).

**Beams (b007, b010, b011; `include/effect/lib/fxbeam_rings.h`).** Three parts in one work area. Part A (`FxB7AWork`, 0x15D8 bytes at
+0x30C) has room for ten beams that fly from the source (the first target's attachment point, lifted by 4) to the target, each a
two-ring disc (8 + 16 quads, radii 2 and 6, four times as large on its first frame; on odd frames the rims turn by 0x800 and grow by 1.2);
when a beam's progress passes 0x4000 it tells the controller that it hit (`running = 1`) and restarts at the source, and from then on a burst
of three rings of 24 textured points and a five-row band of 33-point circles grows round the beam's point. The modules only ever start some
of the ten beams (b007: four, at frames 0x2F, 0x39, 0x43, 0x4D; b011: three, at 0x32, 0x48, 0x73; b010: one, at 0x32), so the part's own
end test (all ten beams done) can never pass: the effect ends through the module's frame tests instead (done at 0x99 / 0x8C / 0xB4, over
after frame 0x12C). Part A's light (slot 3) rises by 0x1000 a frame while any beam flies and falls by 0x800 once one arrived; the last beam
in the loop decides the mode. Part B (`FxB7BWork`, 0x1D4 bytes) runs five groups at the target, each started (at most one per frame) when part
A reports a hit: 10 clusters of 5 sprites with glows, 5 expanding three-circle rings tilted by two running angles (drawn through the
controller's matrix) and 40 strips from arcs round the target; a group is free again once its sprites, its last ring and its strips are done
(light slot 4, rising by 0x2000). Part C is the particle swarm of `src/effect/lib/particle_swarm` (256 particles) round the source (b010: round the
first target's attachment point 1, which it copies twice), started at frames 0x13 / 8 / 0x19 and told to stop at 0x1E / 0x28 / 0x2D. b007
also sets debug level 1 every frame and clears it in its `_epilog`. b010 and b011 start all their part B groups at progress 0 (b007 spreads
them), b010 uses light slot 3 for part B and its swarm has no wave height.

**The clock (b019 Time Wizard's attack, z010 its special attack; `include/effect/lib/fxclock.h`).** One work area (`FxB19Work`, 0xEC4 bytes
at +0x30C) runs a real clock: a time of day in seconds that advances by `time_rate` per frame from stage 2 until it reaches an end time
(24:00:00 in both). b019 starts at 23:45:00, 20 seconds a frame, all hands jumping in twelve steps (step 5), and shows a centre plate with the
last digit of the count of 5-minute steps left (digit texture 6 of bank 0, cells 24 x 24 texels from v 0x1F8); z010 starts at 18:00:00,
480 seconds a frame, smooth hands, no plate. Neither draws the second hand. The hour hand is computed as `(t % 86400) / 60 / 12 % 1440`, i.e. in
12-minute steps; a hand with step n != 5, 0 jumps in `60 / n` steps (`(x / n << 16) / (60 / n)`; n > 60 would divide by zero: unreachable,
both modules use 5 or 0). When the time reaches the end the clock goes to mode 1, then mode 2 once the stage is 5: the hands spin by a growing
angle and drift on a sphere, a 13 x 13 grid of textured cells under the clock (the second texture window per cell, 1/6 wide) fades out with
its corners wobbling on ellipses of half the cell size, and the plate/hands fade (`alpha_prog` falls by `fade_rate`). Around it: 128 streams
from the first target's attachment point 1 that restart until frame 0x8C (their rate grows by `sacc * frame`, 0 in both modules), the
96-point orbit shell (stage 5 on, the effect reports itself running), two flat rings (grow at stage 2, shrink from 3), the helix, the halo
and a swarm. The step's scratch is 0x43C8 bytes. Stage frames: b019 1/2/3/5/0xFFFF/0x10000 at 0x36/0x46/0x78/0x82/0x96/0xA0, z010 the same
but 3 at 0x6E, 5 at 0x78, 0xFFFF at 0x8C, 0x10000 at 0x96; both end at frame 0x190. z010 aims at the mean of the second mask's attachment
points (taken on the first frame) like the z-module path effects.

Original quirks of the God and Kuriboh effects (run 28): Slifer's first beam ends at the source raised by 100 with its z set to 0 (not the
source's z), so its aim depends on where the battle sits on the z axis; the halo's levels, when they fall below 0 in stage 2, jump back to
0x4000 instead of stopping at 0 (the halo fades out again and again until the effect ends); the strands' start spread uses `lag * 40 + 0x8000` while their
update wraps at `lag * 40 + 0x4000`. Kuriboh's work area has room for three per-target matrices (`FxKuriWork.mtx[3]`) but the finale writes
one per target point: with four or more targets the fourth matrix lands on the first motes' progress values (not seen in play).

**The duet (b124, b115, b126; `include/effect/lib/fxduet.h`).** A relative of the volley (b123/b128) with two (b124) or three shots from
attachment points of the first target at point 1 of the second: each shot has an aim matrix, the volley's two-ring disc (it dips by `arc_h
sin(2p)` instead of swinging), 64 motes that restart at the shot's start, two rings that follow its disc and a streak (glow square plus
strip) along one of the first target's limbs; the impact adds the shared 128 spark pairs, 96 two-layer orbs and a light. A streak's stage
(`on[i]`) counts up to 13 once its frame is reached; from 10 on the shot's motes restart as "kind 1" motes (another path that rises by
`mb_rise`) until the fade-out, and a shot only flies while its streak runs. b124 and b115 save the camera and bob it (b124 frames 0x46-0x77 by
`8 - 8 (f - 0x46) / 50`, b115 frames 0x64-0x86 with `/ 35`); b126 has no camera shake. The effect ends when the motes and one of the two impact
groups are over. The start call only sets up (camera copies, start state, attachment points) and returns 0; the first
frame runs on the next call. Original slip: b115's first streak tests the second streak's stage before counting (`on[1] < 13` then `on[0]++`); both start on
the same frame, so nothing changes.

**The scr80 beam (b028, b027; `include/effect/lib/fxscreen_mesh80.h`).** The b032 family's screen-space beam (`FxScrMeshTop`) with 80 bands instead of
64, a sixth texture where b032 keeps its sort depth (every part draws with sort key 0 between two `gfx_queue_tex_capture(3, ...)` calls instead), a mesh
band (`fx_mb_draw_r2`), the screen copy and sparks in place of the grid and the second swarm, and a point light at the trail head. Original
slip: the step sets the light's phase to 1 once the stage reaches 4 and at once to 2 while the stage is below 0xFFFF (meant: from 0xFFFF on),
so the light only ever "fades" from level 0 and stays dark. b027 adds a second part (`FxS80BWork`, right after the beam's area): a column of 16
rings of ten atlas sprites with glints that rises from attachment point 0x34 to 0x36 of the first target (ring i starts once the column passed
i/16 of the way), plus 12 x 20 timers of a ring that nothing places or draws; b027 also sets debug variable 11 to 2 every frame
(`dbg_overlay_set(2)`).

**The vgrid shots (b102, b107; `include/effect/lib/fxvolley_grid.h`, run 33).** The volley's aimed shots without its disc draw and impact: each
shot's point moves along its line and dips by `arc_h sin(2p)`; 32 sprites hang round the point (trail 1) and 64 drift out of where the point was
when they restarted (trail 2); from stage 1 the shared 24 x 16 grid runs round the target. b102 has one shot (room for four in its work area;
from attachment point 0x26, step from frame 0x32, the shot leaves at 0x3C, grid at 0x7B, fade-out at 0xA5). b107 has two shots (they leave at
frames 0x24 and 0x43) and 128 sparks round the midpoint of the first target's attachment points 0x2F and 0x30 (the controller's source is moved
there every frame after the direction is taken); the sparks burst at frame 0 and again at 0x28 and end from 0xF and 0x34. Neither step sets
the light the start state configures. A shot only moves while its `go` flag is set; trail sprites of a shot that has not started stay unset.

**z094 (volley at several targets, run 33; `include/effect/lib/fxvolley_kuriboh.h`).** Twelve volley shots from the first target's attachment points 0..11
(joint sets 0x3B, 0x44, 0x3C, 0x45, 0x3D, 0x46, 0x3F, 0x47, 0x40, 0x39, 0x41, 0x3A) fly to the targets in turn: shot i aims at target
`i % n` (n = number of targets) and the shots are staggered per round of targets (`((i / n) * -0x6000) / (12 / n)`). The impact is the
Kuriboh finale's: 128 spark pairs and 64 two-layer motes placed round the origin and drawn once per target with a matrix at that target
(room for three matrices, as in Kuriboh: four or more targets would write the fourth over the motes' progress); the motes' second layer is
1.5 times the size (Kuriboh: 1.2) and its z angle is `c - 0x358` (Kuriboh `c + 0x8358`). The camera bobs from frame 0x5A to 0xB4 (amplitude
3, falling to 0 over the last 30 frames); the start state staggers the hits with the shot count as the target count (all 0), and the first
frame of `_unresolved` sets them again.

**b085 (run 33).** A b084/b119 relative with local bodies: 64 particles fly from the source's attachment point on wobbling spheres; an arrived
particle is let go at frame 0x64 and then slides to the target along its second counter while fading, restarts at the source and, the first
time, sheds two bursts at its position (10 rings of tex[2]; 10 two-point sparks that rise by `4 sin(1.5 p)`). Original quirk: the particle
place computes a fade-out alpha and then overwrites it with the full colour alpha, so particles never fade; a particle whose first counter is
0 or below is placed as if its flight were over (`p = 0x4000`), at its restarted start point.

**z269, z151, b023 (run 32).** z269 is z257's orbit-and-sphere burst grown: 32 streams of the first kind, a 17 x 17 point sphere whose
texture shows one cell of an 8 x 8 grid scrolling 4 texels a frame (two passes in opposite directions), 64 streams of the second kind, ten
cylinders, 96 spark pairs and a point light (slot 3) at the second point that rises from stage 1 and falls from 0xFFFF; its stages come later
than z257's (1 at frame 0x46, 0xFFFE at 0x8C, 0xFFFF at 0x96) while the flares keep z257's frames. Its spark-pair draw adds the same
never-set angle base as `fx_pairs160_draw` (the second square is drawn on sparks whose number is not a multiple of 3). z151 is the surge of b123
with 16 bursts that restart at a point walking along the second mask's models: attachment point 0 of every model of the second mask forms a
path, and from frame 0x50 the burst target walks along it at 0x400 a frame per segment (the light alternates between the walker and the
source); the camera bobs by 3 sin(f * 0x4000) from frame 0x4E to 0x80. b023 is a b032-family beam whose source is attachment point 2 of the
first target, 20 units higher, until stage 2; it has 96 sparks that close in on a centre moving along the beam from stage 4, restart with a
second size set while the stage is 4, 128 motes from attachment points 0 and 1, eight discs and the three rings of `fx_scr9_place_r1`; it ends at
frame 0xFB (not 0x12C). Original slip (the whole b032 family, b023 included): the step can only set its "done" counter to 1 (the eight discs finishing), so its own end test
(`done == 2`) never fires and the module's frame limit ends the effect.

**z088, b045, b125 (run 37).** z088 (Blue-Eyes Ultimate Dragon's special attack) is the Ra path funnel run three times a frame: the
funnel's matrix, aim and ten place/draw calls run once for each of the first target's attachment points 0, 1 and 2 (the three heads; re-read
every frame until the funnel's stage reaches 0xFFFE), each funnel going to one walker on the path through the second mask's models (the path
points are read on the first frame only, their mean becomes the second point); the second part (the b002 funnel's) is centred on the same
three points, started in mode 0 and restarted at frame 0x37 in mode 1, which switches its 40 orbs and 128 motes between two settings (the
mode is a fourth argument of the start, not the command). Stages: second part 1 at 0x14, funnel 2 at 0x1E, 4 at 0x31, the walker moves
from 0x3C, the funnel fades from 0x8C (0xFFFD, 0xFFFE, 0xFFFF at 0x96 and 0xA0), the second part's fade at 0xAA, the effect closes at 0xAF
and ends after 0xC8 frames. b045 is b015's spark grid with 384 sparks flying straight from the first target's attachment points 0xE, 0x11, 0x14
(1.5 lower) to the second target, three colour sets (spark, row and grid point i take set i % 3), and two depth limits (sparks and grid points
nearer than 20 units are not drawn); the rows and the 24 x 16 grid start once the first spark is three quarters along, the grid part runs
from frame 0x32 and fades from 0x6E; its 256-mote group is started and told to fade at frame 0x23 but never run, and the effect closes after
0xAF frames. b125 is the chain effect (b001) with a second part: 100 sparks that fall into the source point (stage 1), rise from it (stage 2,
when the entry function restarts them with smaller, slower settings at frame 0x44), and from stage 5 (frame 0x74) a burst at the target: a
32-ray sphere, a screen-copy shell of 16 x 33 points that grows to full size at 0x800 a frame, and eight model shells. The part sorts all its
prims at the source's depth when the source is nearer than the target (else at 0), between two `gfx_queue_tex_capture(3, ...)` calls. Original
slip: the part's own end counter only reaches 1 (the model shells done) while its end test wants 2, so the chain part ends the effect.

**b105, b178, z298 (Polymerization) (run 38).** b105 runs the particle swarm of b007 (`fx_b7_part_init_b105`) round the source
(attachment points 0x20 and 0x1F of the first target) while its main part waits; the swarm stops at frame 0x23 and once all its
particles stopped (from frame 0x37) the main part starts: 64 streams of 49 points fly from the source to the target wobbling sideways,
then coil into a ball round it (radius `coil` = 12, 1.5 x that vertically) at their own turning speeds, and from stage 1 (frame 0x78)
12 x 16 sparks rise in a cone over the target's foot point (y = 0); the stream alpha fades from stage 2, the sparks stop wrapping at
stage 3 and the effect reports itself done at frame 0xE6. b178 sets debug level 4 at its start and drives three parts: a 30 x 30
field of pulsing sprites on the plane y = 400 round the target (x from -5000, z from -7500; dropped to y = -1200 at frame 0x1D),
192 sparks that spiral up out of the second target and 40 orbiting streams whose centres circle the target (`fx_orbit64_draw_n1`);
its stage goes to 10 at frame 0x3F, it ends when the step has faded k110 back out after stage 0xFFFF (which nothing in the module
sets, so the frame limit 0x7D0 ends it). z298 draws in screen space in front of the camera (z = -633): the screen texture twisted
round the centre (65 rings of 33 points, the twist growing by 0x1000 a frame to 0x20000 and strongest at the centre), a two-ring
disc, a ball of 48 strips, 128 sparks spiralling out of the centre (1.2 x larger and 0.7 x as bright on odd frames) and, once the
twist passed 0x14000, a grey full-screen quad that fades in (the effect reports itself running when it is full); at frame 0x32
the effect closes: every part but the fade stops and the fade runs out, then the stage becomes 0x10000. A call with cmd -2 does
not advance z298's frame.

Details: [rel-modules.md](rel-modules.md), [rel-module-table.md](rel-module-table.md), [effect-lib.md](effect-lib.md), [effect_module.h](../include/game/effect_module.h), [include/effect/](../include/effect/).

Rocket Warrior's special attack (z175, sharing its pool steps with b120 and b161): the attacker turns over 40 ticks to face the target
(`battle_model_get_rot`/`battle_model_set_rot`, the turn kept in the work area and undone at tick 0x78), fires spark bursts from four of its attachment points
(ticks 0x28, 0x2E, 0x38, 0x42), lights four exhaust tubes from attachment point 1 towards point 0 (tick 0x37), pulls homing prisms into point 0
(ticks 0x46 to 0x5B), then explodes at the target at tick 0x6A (the hit tick: `_unresolved` returns 1 there): eight debris, forty tumbling
flakes, six rising columns of diamonds, a turning beam, discs, an elliptic loop and a camera shake, ending at tick 0x99. The shared steps
(`src/effect/lib/rocket/`): elliptic tubes standing on an attachment point (`fx_rkt_tubes_step`), falling sparks drawn as textured line strips
with their own line width (`fx_rkt_sparks_step`, between two prim-buffer cursor marks, `gfx_group_begin`/`gfx_group_end`), homing prisms whose head
covers 1/life of the remaining way each tick (`fx_rkt_hprisms_step`), still beams (`fx_rkt_beams_step`), camera-facing rings that may ride on an
attachment point (`fx_rkt_rings_step`) and tumbling flakes of four shapes (`fx_rkt_flakes_step`). b120 is the rocket launch (exhaust tubes from
the arm points 6 and 7 at tick 0x16, sprites from the arm points, sparks and debris from attachment point 1 from tick 0x23); b161 is a charge
(turn, a hundred homing prisms, closing rings, a screen glow and a zoom blur of the target, returns 3 from tick 0x68 to 0x97).

b177 follows only the second target mask's first model: the start points its
attachment points 0..9 at joints 0x6A, 0x53, 0x54, 0x27, 0x32, 0x35, 0x0C, 0x0E, 0x52, 0x55, and the model's bounds centre is the centre of
its discs and quarter-cylinder shells. Timeline (ticks): 2 eight kites fanned out from -30 degrees and a large disc; 0x0E 36 textured shells
and a second disc; 0x1E-0x33 tumbling sparks round the centre; 0x34 twenty eased tiles on an arc in front of the model (centre at the
height of attachment point 0); 0x36 a zoom blur of the model (texture slot 3) whose colour brightens from tick 0xB4 to 0xD3; 0x36-0x41
falling sparks under attachment point 0; 0x68 two thin kites on attachment points 1 and 2 (kites 0 and 1 follow those points from 0x64 to
0x149); 0xD4 a screen flash; 0xD6-0xD8 three
rows of six turning screen squares; 0xD7-0xE8 sparks between attachment points 4/8 and 7/8; 0x104-0x149 one slow spark a tick from points
3, 4, 5, 7 in turn; 0x120 nine more tiles; 0x123 a short flash; 0x124 a second zoom blur whose layer count grows every tick; it ends at 0x14A.
Original slip: the slow sparks of ticks 0x104-0x149 take their start delay from a loop counter that only tick 0x120's loop sets (9), so on
the other ticks the delay is whatever the caller left in that register.

b152 is a rainbow version of the rite (b046 family): the same nine stacked rings, line, two bands, columns and helices, but every colour
table has eight hues (red, yellow, lime, green, cyan, violet, blue, magenta; filled by one switch per table at the start) and each segment
takes hue `index % 8`; it has sixteen columns, a five-row lattice round the source and no light. Its timeline (`_unresolved`): trails from
frame 0, the rite from frame 0x19, trails told to stop at 0x23, columns spinning at 0x2C, then three closing stages instead of one
(0xFFFD at 0x64 closes the first helix, 0xFFFE at 0x6E lets the rings and columns run out, 0xFFFF at 0x78 fades the second band and helix
at 0x300 a frame). Original slip: the lattice draw takes red and green of its colours from hue `frame % 8` but blue from the row index.
b022 (six pillars): nine rings rising along the line, six columns of 33 points (the first straight, five twisting round it, retracting to the
target in the second closing step), a disc pair at both ends of every column, a six-row lattice, six sparkle rings at the far end and six
helices round the column bases, each part coloured by a six-entry table (one entry per column); it opens at frame 0x28, closes in three steps
from 0x46 and reports the end at frame 0x12C at the latest. Original slip: the helix place only ever clears the helices' "draw" flag (when a
helix's progress is below 0), so whether a helix is drawn otherwise depends on what the stack held there.
b017 is a rite variant in two parts. The first part (`B017Fx` at +0x30C) has a sagging guide line of
17 points from the source towards the target (the target's height clamped to 16), drawn as four bands per segment that fade in over the first
segment and out over the last, two bands at the line's ends, two helices of 48 points, a halo and a blue light; unlike the rite it centres
its parts on the source, while the effect centre still slides to the target when closing. Timeline: trails from frame 0 (told to stop at
0x1E), first helix at 0x20, halo at 0x21, line and both bands at 0x44, the second helix and the second part once the line is complete
(stage 5), both parts closing at 0xC8, done when both are done or after frame 0x1F4. The second part (`B017Fx2` at +0x448) is centred on the
target at ground height: a growing half dome of 17 x 17 points (radius 40, raised 16, texture 0x2E drawn twice, the second time mirrored and
shifted by (0x10, 0x20)), five ring pairs (a flat and a raised half circle) and five flat ring triples that run outwards and wrap; when
closing the dome's alphas fall by 4 a frame and every ring runs to its end. `_unresolved` steps the first part while `ctl->done >= 0`
(always).

b179 is laid out like b178 and b125's second part: 192 sparks rising from the target on spirals, a
screen-copy shell of 16 x 33 points round the target that grows from stage 2 and fades when a counter started at stage 4 runs out, a sphere
of 32 rays from stage 5 (frame 0x1D6), and once the shell is gone eight quads of a screen copy (the target's model texture slot is released
first) that grow round the target. Every frame it also draws a black full-screen layer at alpha 0x80 at the camera's focal plane, between
two prim-buffer cursor marks (`gfx_group_begin` / `gfx_group_end`), so the screen darkens for the whole effect. Stages by frame: 2 at 0x1E, 4 at
0x31, 5 at 0x1D6, 10 at 0x2E4 (the centre points switch from the target to the source, the glow quads grow to 300, the spark alpha drops
to 0x10 and the fade work is told to start). Nothing in the module sets stage 0xFFFF, so the step's glow fade-out and its done state are
never reached and the effect ends by its frame limit (`_unresolved` returns 5 after frame 0x7D0). The start also fills orbit streams
(64), a second spark pool (128), two point rings and a light that no function of the module reads, stores the float at +0x3C78 twice
(3.0, then 2.0), and the glow draw clamps the texture rectangle's corners to the screen and then overwrites them. The module's literal pool also
holds the constants of the orbit-stream place and draw (1792, 336, 1536, 0.3, 1/128) although no function of it draws the streams:
the bodies were compiled and stripped by the linker. b178 likewise carries the literals of a stripped shell place (16384, 1/16) and of a
stripped full-screen pass (1.2, 320, 240, 2, -320, -240).

**Per-module details that shared bodies hide.** Modules that copy a library body
often change only data, and those copies were first written with the library's values: the helix colours of the wave family's
inits differ per module (b020/b029/b158: A (0x75, 0x70, 0x80), B (0x40, 0x20, 0xFF); b021, b024, b030, b098, b101, b153 each have
their own pair); z151's surge pulses are green ((0, 0xFF, 0) to (0x20, 0xFF, 0x40), fading out to green) where b123's are blue;
Gemini Elf's z171 model shells bind their own texture (`fx_quad_texture` mode 8) instead of the screen copy (mode 2); b035, b096 and
b151 draw their 128-spark swarm with blend mode 0, not 1; b048's stream init sets +0x638 to 1.05 and the sixteen +0x710 radii to
16.0. Several copies read their positions from another place than the library body: the 16-group ring place of b048, b082, b099
and b100 keeps its group origins in the work area (+0x650, where the draw reads them), z257/z299 and z269's band places copy the
work area's +0x14 / +0x18 (not the scratch's), the clock's spark swarm (b019, z010) restarts sparks at the work's +0x138 (the first
target's attachment point), the wave cross-section of z110, z163 and z181 is centred on the scratch's first vector, b006/b013's
chain place reads its end point at +0x88 (room for eight start points before it), and z042's water surface uses texture slot 3.

More such details. The chain effect's discs (b001, b003, b006, b013, b125, b127,
and Kuriboh's z034) use all three colours of their table: layer k of a disc takes colour k inside and colour k + 1 outside, so the
centre fan goes centre to middle and the outer ring middle to rim (the original reads them through `w + k`; the third colour was
thought unused); the eight-point chains of b006, b013 and z034 keep their points at the scratch's +0x20 (where `fx_chain_place_r4`
and `fx_kuri_chain_place` write them), with the sizes at +0x320 and the alphas at +0x520. b137's twelve rite helices start at the
helix origins `fx_wave_helices_b137` keeps in the work area (+0x48C), not in the scratch. The second water sheet of Aqua Madoor
(z042, the screen-copy sheet) gives the first column's third vertex column 0's colour, like its other vertices (the first sheet does the
same). Rocket Warrior's falling flakes (z175) are black at half alpha (0, 0, 0, 0x80), their faces turned towards the viewer dark
grey (0x20). Dark Magician's z020 shell draws its centre fan (ring 0) with the centre alpha at vertex 0 only: vertices 1 to 3 take
ring 1's alpha, as the outer rings' far edge does.

Read off the original code: the ribbon-ring modules (b073, b146) build each of
their 32 rings from two radii that `fx_rib_place` computes per ring (inner and outer, both also offset by the ring's spin term):
the inner ring and its 0.7-scaled partner use the first, the outer ring and its 1.3-scaled partner the second (the earlier C used
the first radius for both). In the spark-grid module b015 a spark that restarts at the start of its path
gets an end point whose x and z follow the path direction scaled by the distance to the target, but whose height is the target's
own offset from the path point (`end.y = e.y`), in both the per-frame update and the place pass. b015 and b045 are one family
(grid start, a 256-mote part, the same draws); b045's start sets three attachment points of the first target, b015's four.

**What each module shows (native render).** A one-line look of each of the 233 modules, rendered with the battle demo:
each module was started on its own in a running battle (seeds 3 and 5; 5 and 7 for the ones whose battle ended while they ran) with
the default masks (mask c = the first monster of side 0 as the attacker, mask b = the first monster of side 1 as the target, start argument 0), and shot 12, 30,
60, 90, 120 and 160 frames after its start. Such a start comes from whichever monsters stand in the demo's battle, not from the
module's own monster, so colours, timing and parts are the module's own but the arena, the camera's starting place and the models
are not; "the target" is the monster the module aims at. The split-screen openings (z008, z020, z168, z171) take their pictures from
their own monsters' model ids and show only colour streaks from another monster, so these four were run with their own monsters on
the demo's player side and named in the mask. Users are from 4.4 (`b<n>` is the basic attack of monster *n*). "Short" means the
module ended before frame 90; a "physical hit" is a basic attack that draws only a small flash, sparks or dust on the target.

Odd things seen: b136's smoke is flat opaque black; b161's full-screen white flash has thin black hair-like lines in it; b056, b090
and b094 show hardly anything at these times; b177 shows
almost nothing in its first 160 frames (its main part comes later, see "The God summon modules" in 4.4); b178, b179, z020, z168 and
z310 run past 400 frames (z310 is a fade to black that never ends by itself). None of these has been compared with the console.
The first survey also showed b000's ground black and b011's lower half dark in their early frames; both come from shots that were
missing draws, and neither shows in a real battle (b000 and b011 rows below). What the code does in the other cases:
* b136's smoke is 128 sprites and a 24-row grid of one 32 x 32 CMPR texture drawn with blend mode 2 (`s_blend_modes[2]`: subtract,
  the frame minus the source), TEV colour 2 x texture x material colour 0x10, and alpha compare "greater than 0". Each sprite darkens
  the frame by up to 0x20 per channel, so a few overlapping sprites reach black, and the alpha compare cuts each one at the
  texture's 1-bit alpha edge: the flat black smoke with hard edges is the code's own result.
* b161's blur (`fx_blur_step`, one layer, blend mode 0) draws the screen copy back in colour (0, 0, 0, 0x80). TEV colour 2 x texture x 0
  is black and its alpha is 2 x copy alpha x 0x80, so it paints black wherever the copied frame's alpha is high: the models turn into
  black silhouettes in the flash, and thin black lines cross it. How much shows depends on the frame's alpha: the game runs the EFB as
  `GX_PF_RGBA6_Z24` (`HSD_SetPixelFmt(1, 0)` in `sys_init.c`: 6-bit alpha), and slot 3 is an RGB5A3 copy (3 bits of alpha below 0xE0).
  On the console (Dolphin) the flash shows the same: the target is a black silhouette with thin black lines radiating
  from it through the white. Cutting the copy's alpha to the format's 3 bits changes nothing measurable in that frame: the frame's alpha is in practice
  two-valued (0 where nothing opaque was drawn, 0xE0 or more on the models), so the format's precision does not set the amount of black.
* z168's three panes fill one after another: the first Harpie Lady shows by frame 12, the second from about frame 18 to 21 and the
  third from about 25 to 27, and the white flash follows at frame 29.

| Module | Used by | Look (native render, battle demo) |
|---|---|---|
| b000 | Blue-Eyes White Dragon (Azrael) (0), basic attack | white-blue spark gathers at the attacker, a blue beam into a white-blue burst on the target, glassy blue shells round it (eight model shells that sample the screen copy), then crackling lightning and a fading smoke cloud |
| b001 | Seiyaryu (1), basic attack | nothing for about 3 s, then an orange fire burst on the target |
| b002 | Blue-Eyes Ultimate Dragon (2), basic attack | blue spark ball at the attacker, a blue-white beam with a starburst at each end, then a glassy blue shell over the target |
| b003 | Kaiser Dragon (3), basic attack | white sparkle at the attacker, a thin orange fire beam, then a fire explosion with blue puffs on the target |
| b004 | Blackland Fire Dragon (4), basic attack | a glowing orange orb at the attacker, a fire blast across, a fiery explosion on the target |
| b005 | Curse of Dragon (5), basic attack | an orange flame jet, a big fire explosion on the target, then a green spark burst |
| b006 | Red-Eyes B. Dragon (6), basic attack | white sparkles at the attacker, two orange fire streams, then a fire burst and a green starburst on the target |
| b007 | B. Skull Dragon (7), basic attack | streams of fire rings across the arena (floor flushed red), then a thin blue beam into a fire burst on the target |
| b008 | Serpent Night Dragon (8), basic attack | a blue lightning storm: crackling blue bolts and glowing orbs arc from the attacker to the target inside a pale ring |
| b009 | Meteor B. Dragon (9), basic attack | a fiery vortex: orange rings swirl around the target, the screen fills with a swirling fire tunnel, then a shower of embers |
| b010 | Crawling Dragon (10), basic attack | a fireball forms at the attacker and a fire burst hits the target |
| b011 | Meteor Dragon (11), basic attack | a fire ring with a fireball flies across, then a large fire explosion on the target |
| b012 | Baby Dragon (12), basic attack | a long orange flame jet from the attacker that ends in a fire blast on the target |
| b013 | Winged Dragon, Guardian of the Fortress #1 (13), basic attack | a stream of fire bolts across, then a fire explosion on the target |
| b014 | Gaia the Dragon Champion (14), basic attack | camera cut to a close view of the attacker ("GUARD"), then a white-yellow starburst flash on the target |
| b015 | Thousand Dragon (15), basic attack | a white starburst at the attacker that spreads to golden ray bursts filling the screen, a big white flash on the target |
| b016 | Parrot Dragon (16), basic attack | a long fire jet from the attacker, then flames engulf the target |
| b017 | Harpie's Pet Dragon (17), basic attack | a fireball with sparks at the attacker, then huge golden starbursts flood the screen between the two |
| b018 | Mystical Elf (18), basic attack | white star flashes on the target, then blue light trails with glowing heads curve out from the attacker inside pale rings |
| b019 | Time Wizard (19), basic attack | sparkles on the target, then a red-rimmed clock face with a gold ring spins over it, ending in faint lightning |
| b020 | Rogue Doll (20), basic attack | violet sparks gather, then violet bubbles and a big violet-white flash on the target |
| b021 | Fairy's Gift (21), basic attack | green sparks, then a green bubble with curling green light trails and rings around the target |
| b022 | Magician of Faith (22), basic attack | a white starburst in rainbow rings at the attacker, a rainbow beam to the target |
| b023 | Saggi the Dark Clown (23), basic attack | pink-white petals stream up at the attacker, then a dark red swirl on the target |
| b024 | Dark Magician (24), basic attack | violet starbursts with small rings, then a big golden-orange starburst on the target |
| b025 | Illusionist Faceless Mage (25), basic attack | a dark shadow spreads on the ground, then a white starburst inside a pale sphere on the target |
| b026 | Phantom Dewan (26), basic attack | a white glowing orb in a pale ring flies across with a trail, ending as a glowing eye-shaped ring |
| b027 | Skull Knight (27), basic attack | a fire spurt at the attacker, then golden starbursts and an orange haze wash over the target |
| b028 | Cosmo Queen (28), basic attack | pink sparks, then an orange fireball flies with an ember trail and bursts into a tall golden flame sheet |
| b029 | Magician of Black Chaos (29), basic attack | a violet orb at the attacker, then a white starburst in pink rings, violet sparks and a green starburst |
| b030 | Dark Elf (30), basic attack | a pink bubble at the attacker, then pink glowing spheres and rings swell over the target (floor tinted pink) |
| b031 | Lord of D. (31), basic attack | blue sparkles at the attacker, a long fire jet, a fire explosion with blue smoke on the target |
| b032 | Invitation to a Dark Sleep (32), basic attack | pink-white sparkles at the attacker, then a yellow-green starburst inside a glassy green sphere on the target |
| b033 | The Illusory Gentleman (33), basic attack | pink mist at the attacker, a pink beam, then pink-white puffs on the target |
| b034 | Dark Magician Girl (34), basic attack | white-pink sparkles at the attacker fly across, then white starbursts in a grey glassy shell and an orange starburst |
| b035 | Tao the Chanter (35), basic attack | a magenta glow grows around the attacker and becomes a magenta orb on the target |
| b036 | Kazejin (36), basic attack | white-blue frost mist, a thin icy beam, frost clouds on the target, then a fire jet |
| b037 | Aqua Madoor (37), basic attack | a blue-white ice beam into a frosty burst on the target |
| b038 | Shadow Specter (38), basic attack | a magenta beam, then a large magenta glow and haze around the target |
| b039 | Zombie Warrior (39), basic attack | a white flash fills the screen, then orange embers rise on the target (short, about 80 frames) |
| b040 | The Snake Hair (40), basic attack | a white starburst with a thin beam, lightning on the target, then a tall cyan pillar of light over it |
| b041 | Armored Zombie (41), basic attack | camera swings round, a row of pale rings flies to the target, a white-pink starburst on it |
| b042 | Dragon Zombie (42), basic attack | violet sparks at the attacker, then a long violet mist beam to the target |
| b043 | Pumpking the King of Ghosts (43), basic attack | a broad white-yellow flame blast that billows over the target, a green spark at the end |
| b044 | Shadow Ghoul (44), basic attack | a white flash on the target, a small pink starburst, grey dust (short, about 90 frames) |
| b045 | Ghoul with an Appetite (45), basic attack | a pink-white beam, a white-green-blue burst on the target, then grey smoke and debris |
| b046 | Giltia the D. Knight (46), basic attack | green sparks on the attacker, then a huge green ray burst that floods the screen |
| b047 | Black Luster Soldier (47), basic attack | a white-pink star blast with blue and orange rays on the target (short, about 70 frames) |
| b048 | Gate Guardian (48), basic attack | a blue spark, then blue lightning bolts, a blue starburst and glowing blue orbs flood the target |
| b049 | Swordstalker (49), basic attack | a dark violet-blue energy ball with a white core bursts on the target (short) |
| b050 | Flame Swordsman (50), basic attack | a white flash at the attacker, then a fiery yellow-orange explosion on the target (short) |
| b051 | Swamp Battleguard (51), basic attack | a puff of grey dust and flying debris on the target (short: a physical hit) |
| b052 | Judge Man (52), basic attack | a white starburst on the target (short: a physical hit) |
| b053 | Gaia The Fierce Knight (53), basic attack | pink rings around the attacker, a white-violet starburst on the target, pink motes after (short) |
| b054 | Celtic Guardian (54), basic attack | a white-blue starburst with light streaks at the attacker, a thin spark rising on the target (short) |
| b055 | Axe Raider (55), basic attack | a big white glowing sun flash, then falling red sparks on the target (short) |
| b056 | Zanki (56), basic attack | only a few small orange sparks on the target (short physical hit; hardly visible at these times) |
| b057 | Ansatsu (57), basic attack | a small white flash and sparks on the target (short physical hit) |
| b058 | Kanan the Swordmistress (58), basic attack | a spray of orange sparks on the target (short physical hit) |
| b059 | Stuffed Animal (59), basic attack | an orange-white spark burst with streaks on the target (short physical hit) |
| b060 | Monster Tamer (60), basic attack | a small white spark, then a grey dust puff on the target (physical hit) |
| b061 | Swordsman from a Foreign Land (61), basic attack | a scatter of orange sparks on the target (short physical hit) |
| b062 | Lava Battleguard (62), basic attack | a grey dust cloud with debris and an orange spark (short physical hit) |
| b063 | Garoozis (63), basic attack | a bright white-yellow flash, then falling orange sparks (short physical hit) |
| b064 | Hitotsu-Me Giant (64), basic attack | white dust and sparks burst on both monsters (short physical hit) |
| b065 | Battle Ox (65), basic attack | a white spark, then a ring of orange sparks scattering round the target (short) |
| b066 | Beaver Warrior (66), basic attack | camera cut, then a stream of golden sparks on the target (short physical hit) |
| b067 | Mountain Warrior (67), basic attack | a pink-white spark flash and a grey dust cloud with debris (short physical hit) |
| b068 | Tiger Axe (68), basic attack | a trail of golden sparks rising on the target (short physical hit) |
| b069 | Rabid Horseman (69), basic attack | a green spark star at the attacker, a white-gold starburst on the target, then a pale green ring (short) |
| b070 | Sengenjin (70), basic attack | a magenta pillar of light with a white flash on the target (short) |
| b071 | Panther Warrior (71), basic attack | blue-white sparkles at the attacker, a white starburst on the target (short) |
| b072 | Dark Rabbit (72), basic attack | a small flash on the target, then a pink smoke puff (short) |
| b073 | Silver Fang (73), basic attack | blue sparkles at the attacker, then a faint blue wire-like net of ribbon rings and sparkles over the target |
| b074 | Mystic Horseman (74), basic attack | a white starburst with a pink streak falling on the target, dust after |
| b075 | Hane-Hane (75), basic attack | a scatter of orange sparks on the target (short physical hit) |
| b076 | Gazelle the King of Mythical Beasts (76), basic attack | a white-gold starburst, then a spray of red-pink streaks from the target (short) |
| b077 | Chimera the Flying Mythical Beast (77), basic attack | a white starburst, then red motes scattering round the target (short) |
| b078 | Crimson Sunbird (78), basic attack | a ring of fire spreads round the target, becomes a wide fire wave and a tall fire column |
| b079 | Mavelus (79), basic attack | a reddish swirl round the attacker, then the screen turns into a swirling red-orange vortex with embers |
| b080 | Wing Eagle (80), basic attack | a blue-white glow on the attacker, then a pink arcing trail and blue sparkles on the target from about frame 90 |
| b081 | Feral Imp (81), basic attack | a white glow on the attacker, a white starburst on the target, green sparkles after |
| b082 | Summoned Skull (82), basic attack | a blue lightning strike from above inside a pale ring, then blue orbs and bolts on the target |
| b083 | Horn Imp (83), basic attack | a big white flash, then orange sparks fly up (short) |
| b084 | Kuriboh (84), basic attack | camera cut to the target: golden-brown spikes of sparks spray from its body |
| b085 | Castle of Dark Illusions (85), basic attack | tumbling brown rock-like particles circle and fly to the target, then a green-white burst |
| b086 | Reaper of the Cards (86), basic attack | a pink streak on the target, then a white-yellow flash |
| b087 | King of Yamimakai (87), basic attack | a blue spark, then a broad blue ray burst with blue rings shooting from the attacker into a white flash on the target |
| b088 | Dark Chimera (88), basic attack | a flame jet from the attacker into a rolling fire explosion on the target |
| b089 | Dark King of the Abyss (89), basic attack | yellow-green sparks, then bright green starbursts in a pale ring on the target |
| b090 | Midnight Fiend (90), basic attack | hardly anything: a faint red haze on the target late in the effect (camera moves) |
| b091 | Ryu-Kishin Powered (91), basic attack | a small glow on the attacker, then a burst of orange flame rays and a fire cloud on the target |
| b092 | Bickuribox (92), basic attack | a blue orb flies across, then a blue starburst inside a glassy green-blue shell on the target |
| b093 | Zoa (93), basic attack | a blue glow at the attacker, a blue beam, a big blue splash of light on the target |
| b094 | Dragon Seeker (94), basic attack | hardly anything: a short spark rising on the target (short) |
| b095 | Neck Hunter (95), basic attack | a white glowing orb, then a spray of pink-red spikes on the target (short) |
| b096 | Three-Headed Geedo (96), basic attack | a magenta orb hovers over the target with a white flash, then the camera swings away |
| b097 | Kryuel (97), basic attack | a big white flash on the target, dust, then pale rings and an orange-brown dust cloud (main part from about frame 90) |
| b098 | Gyakutenno Megami (98), basic attack | sparks, then orange glowing orbs on curving trails swirl into a golden ringed burst on the target |
| b099 | Orion the Battle King (99), basic attack | a pink lightning strike in a pale ring, then a cluster of magenta orbs with pink lightning over the target |
| b100 | Dark Witch (100), basic attack | a blue lightning strike in a pale ring, then a cluster of blue orbs with blue bolts on the target |
| b101 | Dancing Elf (101), basic attack | cyan sparks, a green starburst in a ring, then green light trails curve into green bubbles on the target |
| b102 | Big Insect (102), basic attack | a yellow spark comet flies to the target, an orange starburst and a yellow-white ray burst |
| b103 | Basic Insect (103), basic attack | a dust puff at the attacker, a column of orange flame bits on the target (short) |
| b104 | Hercules Beetle (104), basic attack | white starbursts with flying white blades slashing across the target |
| b105 | Larvae Moth (105), basic attack | thin white wire lines arc from the attacker and wrap the target in a wire ball, then a white glow |
| b106 | Perfectly Ultimate Great Moth (106), basic attack | a swirl of pale smoke round the target rises into a whirlwind column |
| b107 | Dungeon Worm (107), basic attack | a yellow flame jet across, then a big icy blue-white crystal burst fills the screen |
| b108 | Man-Eater Bug (108), basic attack | a white flash on the target, grey dust at the attacker (short physical hit) |
| b109 | Hunter Spider (109), basic attack | a white flash on the target, golden sparks after (short) |
| b110 | Two-Headed King Rex (110), basic attack | a small fire bolt, then a big white-orange explosion of flame rays on the target |
| b111 | Megazowler (111), basic attack | a white-blue star flash on the target, golden sparks (short) |
| b112 | Uraby (112), basic attack | a white flash and a pale shell over the target, red sparks (short) |
| b113 | Armored Lizard (113), basic attack | a small white spark and a rising spark trail on the target (short) |
| b114 | Enchanting Mermaid (114), basic attack | a pink streak and pink sparks, then an icy cyan beam with a frosty burst at the attacker's end |
| b115 | Fortress Whale (115), basic attack | a white starburst, violet orbs, then a big violet-pink cloud of light on the target |
| b116 | Kairyu-Shin (116), basic attack | green sparks and a green starburst in a ring, then huge green ray bursts fill the screen |
| b117 | Aqua Dragon (117), basic attack | a cyan glow, then a swirl of icy blue-white crystals sweeps over the target |
| b118 | Sea King Dragon (118), basic attack | a cyan glow, then a big swirl of icy white-blue crystals over the target |
| b119 | Spike Seadra (119), basic attack | from about frame 90: a white-blue puff, then a frosty white-blue cloud on the target with cyan streaks |
| b120 | Labyrinth Tank (120), basic attack | grey smoke, then green starbursts at the attacker and a green ray burst on the target |
| b121 | Metalzoa (121), basic attack | a blue-violet spark star, then a broad blue ray beam with rings from the attacker into a white flash on the target |
| b122 | Cyber Soldier (122), basic attack | a glow at the attacker, a fireball, then a rising pillar of fire round the target and a final fire burst |
| b123 | Cyber Commander (123), basic attack | blue swirling surges round the attacker, blue-white shots fly across, then a dark red cloud with a white burst on the target |
| b124 | Dharma Cannon (124), basic attack | a small spark at the attacker, then a violet-pink cloud of light on the target |
| b125 | Red-Eyes Black Metal Dragon (125), basic attack | sparks at the attacker, a fire bolt, then an orange burst with a reddish swirl on the target |
| b126 | Barrel Dragon (126), basic attack | a blue orb flies across into a blue-white burst in a dark violet cloud on the target |
| b127 | Slot Machine (127), basic attack | sparks at the attacker, a fire bolt, then a fire explosion on the target |
| b128 | Launcher Spider (128), basic attack | a volley of green glowing shots with trails flies to the target, a green burst in a dark cloud |
| b129 | Robotic Knight (129), basic attack | a thin streak across, blue surging puffs on the target, then grey smoke with debris |
| b130 | Machine King (130), basic attack | a white-orange starburst at the attacker, a flame beam, then a fire burst on the target |
| b131 | Giant Mech-Soldier (131), basic attack | a row of pale rings flies across, then a spray of pink-white sparks on the target |
| b132 | Cyber Saurus (132), basic attack | a white spark at the attacker, a thin streak, then blue surging puffs on the target |
| b133 | Sanga of the Thunder (133), basic attack | a blue orb grows into a white-blue starburst in a ring, then blue lightning streams and blue orbs reach the target |
| b134 | Thunder Dragon (134), basic attack | a blue starburst at the attacker, blue lightning streams and blue orbs fly to the target |
| b135 | Twin-Headed Thunder Dragon (135), basic attack | (starts late) a blue starburst with lightning streams, then blue orbs on the target |
| b136 | Fiend Kraken (136), basic attack | a white mist at the attacker, then a thick black smoke stream rises over the target and clears |
| b137 | Jellyfish (137), basic attack | blue starbursts at both ends, a big blue-white light burst inside blue rings |
| b138 | Octoberser (138), basic attack | a dark spark spray on the target (short) |
| b139 | Beastking of the Swamps (139), basic attack | white sparks, then a broad green mist beam across that billows on the target |
| b140 | Suijin (140), basic attack | an icy cyan crystal burst at the attacker, then a cyan frost beam |
| b141 | Water Girl (141), basic attack | white sparkles at the attacker, then a white beam with a pink-white spray on the target |
| b142 | Giant Red Seasnake (142), basic attack | a cyan frost beam from the attacker opens into a big icy crystal cloud |
| b143 | Kanikabuto (143), basic attack | a white-blue star, soap bubbles float round the target, a white-blue burst, golden sparks after |
| b144 | Zarigun (144), basic attack | a spray of pink streaks and a white-pink flash on the target (short) |
| b145 | Penguin Soldier (145), basic attack | golden sparks at the attacker, a golden spark star on the target |
| b146 | Dragon Piper (146), basic attack | a white streak, then violet ribbon rings and violet motes swirl up round the target |
| b147 | Flame Cerebrus (147), basic attack | a white glow at the attacker, a flame beam into a fiery ring burst, grey smoke at the attacker |
| b148 | Giant Soldier of Stone (148), basic attack | a dust trail, then an orange flame-winged burst on the target (short) |
| b149 | Millennium Golem (149), basic attack | golden starbursts at the attacker and on the target, a fireball after |
| b150 | Dark Plant (150), basic attack | clouds of yellow glitter rise round the attacker and drift over the target |
| b151 | Queen of Autumn Leaves (151), basic attack | a magenta glow grows round the target into a swirling magenta vortex with lightning, then grey smoke |
| b152 | Moisture Creature (152), basic attack | white sparks, then a rainbow-coloured disc with a string of rainbow beads to the target in a pale ring |
| b153 | Jinzo (153), basic attack | a blue starburst on the target, then blue light trails loop round both inside big blue bubbles |
| b154 | Alpha The Magnet Warrior (154), basic attack | a pale water ring on the ground, then blue sparkles rise on the target (short) |
| b155 | Beta The Magnet Warrior (155), basic attack | a water ring, then a blue-white lightning burst on the target (short) |
| b156 | Gamma The Magnet Warrior (156), basic attack | a pink starburst in a pale ring, then pink-white lightning and pink orbs on the target |
| b157 | Insect Queen (157), basic attack | a violet blade, then a golden starburst at each end joined by a golden beam |
| b158 | Dunames Dark Witch (158), basic attack | a violet starburst with violet light trails curving to the target into violet ringed bubbles, green trails after |
| b159 | Buster Blader (159), basic attack | white sparkles and a pale ground ring, then golden light rays strike down on the target (short) |
| b160 | Valkyrion the Magna Warrior (160), basic attack | a blue water ring on the ground round the attacker, then a tall blue water pillar crashes on the target |
| b161 | Obelisk the Tormentor (161), basic attack | white light bursts and streaks from the attacker, then a full-screen white flash with blue rays |
| b162 | Slifer the Sky Dragon (162), basic attack | an orange-red fiery glow over the arena, a glassy pink-red shell and starbursts, then a huge golden blast with a blue star |
| b163 | The Winged Dragon of Ra (163), basic attack | fiery orange clouds, a golden fireball, then the screen fills with a golden glassy shell and flare |
| b164 | Beast of Gilfer (164), basic attack | a ring of fire spreads round the target, then a wall and pillars of fire |
| b165 | Embodiment of Apophis (165), basic attack | a white-orange spark flash on the target (short physical hit) |
| b166 | Mystical Beast Serket (166), basic attack | a white starburst at the attacker, then golden flame columns on the target |
| b167 | Harpie Lady (Airo) (167), basic attack | a white spark, then a white flash with pink streaks on the target (short) |
| b168 | Harpie Lady (Ocupete) (168), basic attack | a small spark, then a white-yellow spark burst on the target |
| b169 | Harpie Lady (Keraino) (169), basic attack | a fiery orange explosion with rays on the target, then a white-blue sparkle burst |
| b170 | Gemini Elf (Kachua) (170), basic attack | an orange spark, then golden starbursts inside an orange glassy shell on the target |
| b171 | Gemini Elf (Lora) (171), basic attack | a cyan glow at the attacker, then a cyan starburst inside a glassy green shell on the target, orange sparks after |
| b172 | Blue-Eyes White Dragon (Ibris) (172), basic attack | white-blue sparkles gather at the attacker, a blue beam, then blue light balls inside glassy shells on the target |
| b173 | Blue-Eyes White Dragon (Djibril) (173), basic attack | the same as b172 (white-blue sparkles, beam, blue balls in glassy shells), ending in an orange fire flash |
| b174 | Rocket Warrior (174), basic attack | orange sparks scatter on the target (short physical hit) |
| b175 | Dark Magician #2 (175), basic attack | pink petals, a pink orb, then huge pink and golden ray bursts and a golden comet to the target |
| b176 | Berfomet (176), basic attack | a white flash on the target with a pale splash, then pink-white streaks (ends at about frame 150) |
| b177 | summon cut-scene of Obelisk the Tormentor (God card; monster 177 never fights) | (God summon, outside its cut-scene) almost nothing until frame 160 but a small white flash; its main part comes later (white flash, light rays and floating orbs, 3.7 above) |
| b178 | summon cut-scene of Slifer the Sky Dragon (God card; monster 178 never fights) | (God summon, outside its cut-scene) lightning and violet storm clouds, then pale pink-white smoke rolls over the arena; does not end by itself (stopped after 400 frames) |
| b179 | summon cut-scene of The Winged Dragon of Ra (God card; monster 179 never fights) | (God summon, outside its cut-scene) the screen goes black with grey smoke, then a swirling zoom blur of the whole scene; does not end by itself (stopped after 400 frames) |
| b180 | Obelisk the Tormentor (180), basic attack | nothing for about 100 frames, then a full-screen cyan-white light wave |
| b181 | Slifer the Sky Dragon (181), basic attack | the scene turns golden-orange with glowing motes, then white light streaks and a white glare |
| b182 | The Winged Dragon of Ra (182), basic attack | a golden-white glare that turns the screen nearly white, with light streaks |
| z008 | Swamp Battleguard (51), Lava Battleguard (62) | opens with a split screen of the two Battleguards (two horizontal panes), then a glowing disc spreads on the ground and golden flame pillars with dark debris rise on the target |
| z009 | Flame Swordsman (50) | a flaming sword glow on the attacker, a big sweep of flame, then a fire burst on the target (short) |
| z010 | Time Wizard (19) | coloured sparkles on the attacker, a pale ring and a white starburst, then a red-rimmed blue clock face over the target |
| z020 | Dark Magician (24), Magician of Black Chaos (29), Dark Magician #2 (175) | opens with a split screen of Dark Magician and Dark Magician Girl (two panes), then a cloud of pink-violet sparkles drifts over the target; does not end by itself (stopped after 400 frames) |
| z030 | Basic Insect (103) | orange motes and a dusty puff, a fireball, then a long burning fire cloud over the target |
| z034 | Kuriboh (84) | the screen dims, then an orange beam to the target into a big fire explosion |
| z037 | Perfectly Ultimate Great Moth (106) | a green-white glittering aura round the attacker, then a broad yellow-green glitter beam to the target |
| z039 | Thousand Dragon (15) | a white mist on the target that swells into a big white-blue cloud |
| z042 | Aqua Madoor (37), Kairyu-Shin (116), Octoberser (138) | the arena floor turns into bright blue water, white water jets shoot across, then a green ring and a huge cyan water splash |
| z047 | Red-Eyes B. Dragon (6) | white sparkles at the attacker, a long fire breath to the target, then a fire explosion with embers |
| z048 | Castle of Dark Illusions (85) | puffs of golden-white smoke billow from the attacker, a golden flash, then a wide wall of glowing smoke between the two |
| z061 | Orion the Battle King (99) | a white starburst at the attacker, blue-white light trails sweep out, then pale rings spread round the target |
| z064 | Dark King of the Abyss (89) | a burst at the attacker, a red laser beam with a curved shock wave, then a fire column on the target |
| z068 | Midnight Fiend (90) | a burst at the attacker, a red laser beam into a fire column on the target, then a flame jet |
| z069 | Enchanting Mermaid (114) | the arena floor turns into bright blue water with swirling currents, a pale water column rises, white sparks at the end |
| z071 | Mavelus (79) | a white glow, then a fire breath across that ends in a fire burst |
| z075 | Seiyaryu (1) | a glow on the target, then a huge rolling fire explosion over the target's side |
| z088 | Blue-Eyes Ultimate Dragon (2) | a blue-white spark cloud at the attacker, a blue beam with starbursts, then glassy blue shells wrap the target |
| z094 | Launcher Spider (128) | green glowing shots climb from the attacker and rain down into a green cloud burst with dark smoke |
| z097 | Dancing Elf (101) | blue-white sparkles at the attacker, then a dark smoke trail and a white flash |
| z098 | Swordsman from a Foreign Land (61) | a pink-white starburst on the target (short) |
| z110 | Spike Seadra (119) | a starburst on the target, then blue lightning bolts and blue orbs fly back and forth |
| z111 | Kanikabuto (143) | a white-cyan frost beam from the attacker into a big icy crystal cloud |
| z121 | Hane-Hane (75) | a sandy whirlwind rises on the target and a sand storm spreads over the arena |
| z132 | Skull Knight (27) | a blue orb, then a big blue light ball inside spinning glassy rings on the target, with lightning |
| z149 | The Illusory Gentleman (33) | white sparkles at the attacker, a white flash on the target, then a broad white-blue mist stream across |
| z150 | Kryuel (97) | a white glow at the attacker, sparks, then a small golden smoke burst on the target |
| z151 | Robotic Knight (129) | a white flash at the attacker and green surging puffs on the target, green sparks across |
| z154 | Jinzo (153) | white-orange sparks at the attacker, then white starbursts and a red flash on the target |
| z162 | Obelisk the Tormentor (161) | quiet at first, then a full-screen white flash with flying blue crystal shards |
| z163 | Slifer the Sky Dragon (162) | pale lightning webs over the arena, a fireball bursts on the target, then a pink-white lightning storm in the sky |
| z164 | The Winged Dragon of Ra (163) | a huge white sun with an orange haze, then golden rays flood the arena and a golden blast at the end |
| z168 | Harpie Lady (Airo) (167), Harpie Lady (Ocupete) (168), Harpie Lady (Keraino) (169) | opens with a split screen of the Harpie Ladies (three panes), a white flash, then violet sparkles and a white-violet starburst on the target; does not end by itself (stopped after 400 frames) |
| z171 | Gemini Elf (Kachua) (170), Gemini Elf (Lora) (171) | opens with a split screen of the two Gemini Elves (two panes), then blue-violet sparkles with faint lightning swirl round the target |
| z175 | Rocket Warrior (174) | the attacker leaps, a grey smoke cloud with debris, sparks, then a fire burst on the target |
| z180 | Obelisk the Tormentor (180) | the camera looks into a hazy sky, then a white-orange glare with red streaks sweeps the arena |
| z181 | Slifer the Sky Dragon (181) | pale lightning webs across the sky, a white starburst, a fireball, then pink-white rays from above |
| z182 | The Winged Dragon of Ra (182) | a golden fire glow round the target grows into a huge white-gold ray burst that whites out the screen |
| z257 | Swordstalker (49), Beast of Gilfer (164), Mystical Beast Serket (166) | dark violet tendrils grow from the target into a magenta-violet sphere, white sparks after |
| z261 | Mystical Elf (18), Tao the Chanter (35, arg 2), Pumpking the King of Ghosts (43, arg 3), Monster Tamer (60), Gyakutenno Megami (98), Cyber Commander (123), Machine King (130), Moisture Creature (152, arg 1), Insect Queen (157); Dark Energy (1, arg 3), Dragon Treasure (5), Violet Crystal (7, arg 3), Chaos Blaze (10, arg 3), Bless of Moonlight (12, arg 1), Black Shield (30), Mirror Force (39, arg 1), Mirror Wall (40, arg 1), Quick Attack (41), Super Rejuvenation (45, arg 1), Dragonic Fury (47), Destruction Punch (49), Mage Power (51) | (argument 0) pink sparkles fall, then pink-white rings spiral up round the target in a pale orange glow |
| z267 | Giltia the D. Knight (46), Dunames Dark Witch (158); Solar Shine (11) | golden light streaks sweep in from all sides onto the target (short) |
| z269 | Twin-Headed Thunder Dragon (135); Power of Nature (13) | a pale blue mist at the attacker, then a big blue electric sphere with lightning wraps the target |
| z270 | Illusionist Faceless Mage (25), Dark Elf (30), Invitation to a Dark Sleep (32); Dragon Capture Jar (14), Swords of Revealing Light (23), Spellbinding Circle (24), Yami (28), Magic Jammer (29), Shadow Spell (36), Mesmeric Control (37), Gravity Bind (38), Snake Fang (46), Germ Infection (52) | a faint violet glow, then a violet orb on the target that swirls into a dark vortex, ending in an orange burst |
| z271 | Raimei (15), Raigeki (16) | blue lightning bolts strike down onto the target, blue orbs (short) |
| z273 | Fairy's Gift (21), Magician of Faith (22, arg 1), Dragon Piper (146, arg 2); Blue Medicine (17), Red Medicine (18, arg 2), Goblin's Secret Remedy (19, arg 2), Monster Reborn (27, arg 1), Gift of The Mystical Elf (32), Dian Keto the Cure Master (33) | (argument 0) a blue ring on the ground under the target, green sparks, a cyan light pillar, then a green ray burst |
| z276 | Sparks (20), Hinotama (21) | a red-orange flame cloud falls on the target (short) |
| z278 | Final Flame (22) | a column of red-orange flame on the target (short) |
| z298 | Polymerization (42) | a swirling gold-brown vortex fills the screen, a white starburst, then the screen fades to white (short) |
| z299 | Riryoku (43) | a magenta orb on one side, a violet orb on the other, then a blue-violet swirl wraps the second |
| z310 | Slifer's Orb (54), Soul of Obelisk (55), Eye of Ra (56) | the screen fades to black and stays black; does not end by itself (stopped after 400 frames) |

### 3.8 Team Make Up (scenes 1, 2) and challenge mode

The card menu ([card_menu.c](../src/game/card_menu.c), `CardMenu` at `0x801BFC00`) manages the roster. It has a monster grid
(3 columns, up to 55 scroll rows, nine sort comparators: level, HP, ATK, DEF, energy, affinity, class, ...; unowned monsters last),
the formation editor (10 formations of a marshal and three monsters), the skill-card list (512 cards, three equipped per monster with
uses left), detail windows and a unit view. There are eight menu pages of four rows, one per face button. Besides the face buttons,
the shoulder buttons L and R step the grid's sort key (`sort_key[0]`, nine keys shown as icons in the header row between an L and an
R icon; with X held they step the second key, `sort_key[1]`, which breaks ties) and, in the unit and formation views, turn the detail
window's page (`detail_page`, three pages, marked by two small orange arrows at the ends of the row of monster tiles). The C stick turns
the 3D preview of the selected monster in modes 3 to 7 (`cam_yaw` yaw, `cam_pitch` pitch up to `0x3900`). In the monster grid (mode 4) the
D-pad moves the cursor (sound `0x9006`) over any cell of the four visible rows, also the empty cells after the last entry, and the main
stick up or down pages `grid_top` by 4 rows a repeat (sound `0x9004`); Z, START and the main stick sideways do nothing there. Whether the
monster under the cursor may be picked is decided by the row table (`cmenu_build_text_page`: not owned, or already in a formation,
disables the pick). Each cell shows the value of `sort_key[0]` (of `sort_key[1]` while X is held; class and affinity as icons); the HP,
ATK, DEF and energy comparators sort highest first, the others lowest first, and monsters not seen sort last.

The menu's row table (`cmenu_rows`) keeps Japanese row names too (strings from `0x8017AA3C`: へんせい, しゅつげき, じょうほう, もどる,
みる, いれかえ, はずす, アイテム, けってい, そうび, つかう), but the draw uses only each row's message id (`row->msg`), so the screen shows
English. チャレンジ (`0x8017AAB4`) is not in the table: it is in one of two row templates the code copies into page 0 row 1 (チャレンジ in
ranking mode, しゅつげき otherwise).

Fusion has 7 rules (`cmenu_fusion_rules`): a {monster, skill card, result} triple transforms a monster given that card. Some cards fit
only certain monsters (`SkillDef.target_mode` 9-11 name `0xA7-0xA9`, `0x67`, `0x54`).

Challenge mode is scene 2 with the ranking bit (`CardMenu.rank_mode`). `challenge_roster_init` grants a start roster: every monster whose
`slot_mask` bit 2 is set, the story's start marshals and three of each start-stock card. The player builds a team and then fights up
to 10 battles (the menu pushes scene 3 and resumes with argument -1). Each is scored (`round_points[0..9]` and a total), and the finished
team enters `GameData.ranking[5]` (descending score, `RankEntry` 16 bytes). The foes are the debug duels: the card menu's mode 8 calls `debug_duel_setup`
once per round with `BattleSetup[2][10]` (`0x8015AE80`; set 0 has 7 foes, set 1, the ranking, 10), and any round that is not a win,
a draw included, ends the run. Challenge battles enter with battle kind 0xC (pushed from scene 2); kind 0x11 belongs to the PREVIEW
scene 0. Side 0 is built once, at the start (`cmenu_deploy_selected`, init 1), and not rebuilt between rounds, so HP and card uses carry
over through a run (read from the code). `cmenu_enter(arg)` takes the side from `arg & 0xF`: the debug menu's TEAM-EDIT 1 edits side 1's
unit (its marshal, its monsters and the owned grid).

Details: [card_menu.h](../include/game/card_menu.h), [save.h](../include/game/save.h).

### 3.9 Movie playback

The game plays one THP movie, `Movie/fka_opmv.thp` (640x480, 1,024 frames, 32 kHz stereo ADPCM), after the title jingle, and START
skips it from movie frame 240. One video frame is decoded per game tick (two retraces); the header's frame rate (29.97 fps in
both files) is never read, and decoding stalls while the
6-slot audio ring holds unplayed samples. A detached thread (priority 9) opens the file and DVD callbacks prefetch up to 20
frames. The picture is a quad from Y/U/V planes (4:2:0, `GX_TF_I8`) through a four-stage TEV. The audio is mixed into the sound
driver's DMA buffers by the AI callback (every 5 ms). Scene 10 is a viewer for the same table. `fka_trial.thp` is on the disc, named
by nothing and opened by nothing (`movie_names` has the one entry and `movie_open` refuses index 1 and up; the name is in no string
of `main.dol`). It is a trailer (identified by the project owner; its captions are English and it
ends on the title logo with "COMING IN WINTER 2003", so it is not a Japanese trailer), 2 min 8 s (640x480, 29.97 fps in the header, stereo ADPCM, 3,840 frames): Konami and KCEJ logos, the story pitch ("Yugi & friends are lured into a virtual reality experiment & trapped in an imaginary world field with monsters"), "It's up to you", "Escape from alternate reality", "A wildly expansive field and monsters so realistic", "The best VFX", "Combo attack", anime portraits of Kaiba, Yugi, Joey and Marik, and the title logo. Several gameplay shots still show Japanese interface text (katakana skill names and button labels); the shipped game never plays it (the title would stop it at frame 880 anyway).

Details: [thp.h](../include/game/thp.h); the file format is in 5.3.

### 3.10 Save data

The saved state is `GameData` ([save.h](../include/game/save.h), 0x27A0 bytes at `0x801BCA80`), of which the first `0x114C` bytes
are the payload.

| Offset | Size | Field |
|---|---|---|
| `0x000` | 0x50 | `RankEntry ranking[5]` |
| `0x050` | 0x200 | `skill_cards[512]` (ids, 0xFF empty) |
| `0x250` | 4 | `gold` |
| `0x254` | 4 | `flags`, the story and script state word (every bit in the table below) |
| `0x259`, `0x25A` | 1+1 | the two sound volumes |
| `0x25C`-`0x25E` | 1 each | story-clear bits (Yugi 1, Seto 2, Joey 4), current story, current mission |
| `0x260` | 0x12EC | `PlayerData`: `roster[0xB1]` (0xDD4), `marshals[3][10]`, `formation[10]`, `slot[8]` (runtime, not saved) |
| `0x154C` | 0x124C | `OpponentData` (rebuilt for each battle, not saved) |
| `0x2798` | 1+1 | battle terrain 0-7, terrain bonus |

**What carries from one mission to the next**. A story has no other progress record: everything a mission leaves for
the next is in the fields above, namely the roster (owned and seen bits, levels, experience, equipped skills, formation), the ten
marshal records of the story (unlocked and seen bits, levels, deployment), the ten formations, the skill cards, the gold, `story`,
`mission` and `story_clear`. The mission script's 16 flag bytes (`HubScript.flag`) are cleared when a map part ends and when a won
mission advances (`map_update`: `flags = 0`, the script pc 0, `mission + 1`), and the runtime flags at `0x254` are 0 at the start of a mission reached by a win or a new story (a lost mission or a loaded save keeps them; table below):
value 2 (bit 1) is set when the hub has played the mission's briefing (later hub entries resume at the hub entry point), value 8 (bit 3) when
it has opened Team Make Up once (at the briefing's skip record). So a mission's start state is fully described by what the earlier
missions' scripts gave and took away (opcodes 35, 36 and 42), what their rewards and shops added, and what the battles earned
(levels, experience, the gold the player kept).

**`GameData.flags` (+0x254; every set, clear and test in the game, sound and effect code).** It is read and written
only through `game_get_flags` / `game_set_flags` ([card_data.c](../src/game/card_data.c)); the callers are all in `hub.c`, `map.c`,
`card_data.c` and the debug menu (`scene.c`); no sound or effect code touches it. The whole word is cleared
(`game_set_flags(0)`) by `game_data_init` (new game), `game_next_hero_setup` (the next hero's story), `map_update` when a won
mission advances (bit 29 of `MapScene.flags`, 3.5) and `scene_neg_update` (debug rows 4, 5 and 6 when A starts a test set-up). A lost
mission pops the map without clearing it. The word is inside the saved part (`0x000`-`0x114C`), so a save keeps it: hub saves (Z)
are only possible from the hub menu, which needs bit 1, so a loaded save resumes the hub at its entry point.

| Bit | Value | Meaning (who sets / clears / reads it) |
|---|---|---|
| 0 | `0x1` | a mission script start ran: set by `hub_on_script_loaded` on a fresh hub entry (bit 1 clear) and by `map_on_script_loaded`; read only by `map_enter` on a fresh start: when clear the map skips its fade in from black (`fade_a` 0), which happens for the debug-menu start (flags just cleared, `dbg.lsc` not yet loaded) |
| 1 | `0x2` | the hub intro of this mission has been played (story mode proper): set by `hub_script_step`'s end-of-section record (opcode -1) in script mode 2, the first time it is reached (together with bit 7 for a 10-frame wait). Read by `hub_enter` (clear: fade in from black; set: sound `0x1003`, no fade), `hub_on_script_loaded` (clear: run from command 0 in mode 0 and set bit 0; set: resume at `entry_a` in mode 2), `hub_draw_hud` (the menu rows), `hub_draw_intro_text` (title timing 120 or 90 ticks and centred or bottom-left text), `hub_update_menu` (menu input only when set) and `map_enter` (clear: the debug path with `dbg.lsc`, the hour from debug variable 7, 5,730 gold; set: the story's `y/s/jNN.lsc` and the script header's clock). The ending scripts never set it (3.2) |
| 2 | `0x4` | set by `map_script_step` opcode 27 (goto) while the script mode is 3 (the set-up section), next to a menu-panel redraw; **no reader** in the game, sound or effect code (also not in `dbg_format_flags`'s visible bits) |
| 3 | `0x8` | the hub has opened the card menu once for this mission: set and tested only by `hub_script_step`'s end-of-section record in mode 2, which sets `HUBFLAG_OPEN_CARDS` the first time |
| 7 | `0x80` | a waiting command is in progress (first-frame latch): set on the first frame and cleared when done by the hub and map interpreters' waiting opcodes (hub 12, 13, 14, 22, 25 and the end-of-section record's 10-frame wait; map 12, 13, 14, 22-26, 39, 41, 42) and by `hub_update`'s event modes 7 and 9; read by the same code and by `hub_update_menu` (no menu input while set) |
| 8 | `0x100` | the briefing or results window may be closed: set by map opcodes 26 and 39 ten frames after they open popup 0; read by `map_input` in map mode 3 (A closes popup 0, clears the bit and steps the pc) and mode 4 (A on the results window after its frame 80 leaves the map; not cleared there) |
| 10 | `0x400` | the interpreter yields for this frame: cleared by `hub_update` (hub modes other than 1, 2, 4, 7, 9) and `map_update` before their `while (!(flags & 0x400)) step();` loops; set by every waiting or unknown opcode of `hub_script_step` and `map_script_step` (3.3, "Yields") |

Bits 4-6, 9 and 11-31 are never set or tested. `hub_script_step` and `map_script_step` pass the word to `dbg_format_flags`, a
hollowed-out debug print (7.3) whose text shows only bits 31-24, none of which is used.

The memory card file is `Yu_Gi_Oh_FK`. Its 0x5600 bytes are rounded up to the 0x2000 sector size, which makes three blocks of 0x6000
bytes in total. Other sector sizes are refused with message 0x63F, and saving needs 0x6000 bytes and one free file. The layout is:

| Offset | Content |
|---|---|
| `0x00`, `0x20` | comments |
| `0x40` | banner and five icons (0x4000 bytes from `icon/card_{y,s,j}.bin` by story, RGB5A3) |
| `0x4200` | header: u16 checksum, u16 version 1 |
| `0x4400` | payload, 0x1160 bytes (the first `0x114C` bytes of `GameData` rounded up to 32, `game_get_save_payload`); the last 0x14 bytes are the start of the player's runtime `ArmySlot[0]` (pointers): they are inside the checksum and a load copies them back (`save.c`, the memcpy of `data_size`), and the game rebuilds that structure before using it |

The checksum (`save_checksum`) is the XOR of every big-endian halfword of the 0x1160 payload bytes, XOR `0x4C6B`; the header (checksum and
version halfwords) is not covered. The header block is 0x200 bytes (`data = area + 0x200`), of which the game writes and reads only the
first 4: `save_write` never clears the image buffer, so bytes 0x4204..0x43FF of a file hold whatever the work buffer held before (the
last file read, or older arena contents), and nothing checks them. The version halfword is written after the checksum. `save_checksum`
counts the halfwords in a `u16` (`u16 i`, compared with an `int n`), so the loop only ends for payloads of at most 0x1FFFE bytes; a larger
payload would loop forever (never reached on the console). The space check before a new file asks for `free_bytes >= 0x6000`, three
blocks, and the context with the image after it sits in a fixed arena region with room for at most 0x6000 bytes of image (`save_get_ctx`).
The UI
flows return 0 running, 0x100 done, 0x200 cancelled and 0x300 card erased (`SAVE_FLOW_*` in save.h), and `save_busy` blocks the soft reset.

**The card flows and their messages.** The game uses **slot A only**: `save_ctx_init` sets `SaveCtx.chan` to 0 and nothing
changes it, so a card in slot B is never looked at. `card_screen_start(mode)` starts one of three flows: 1 the card check of NEW GAME
(title, NEW GAME, STORY: `save_flow_check`), 2 LOAD GAME (`save_flow_load`), 3-5 a save (`save_flow_save(mode - 3)`; 3 and 4 from
the hub (`HUBFLAG_SAVE_A`, `HUBFLAG_SAVE_B`), 5 from the title's state `TITLE_CARD_B` (0xB), which it enters when Joey's story is cleared and a ranking
exists; the debug menu starts modes 2 and 3 too). Every step stores the text id it wants in `SaveCtx.message` and the flow copies the
one to show into `shown_message` (the ids are named `SAVE_MSG_*` in save.h), which `save_msg_draw` draws (the load flow shows 0x652 instead of 0x63B). The three flows step through one
set of menu states in `SaveCtx.state` (`SAVE_STATE_*` in save.h: mount, open, read, space check, format, create, write, the
questions, the error message, the result and the three closing states that report done, cancelled or erased).

* Save: mount (`CARDProbeEx`, a sector size other than 0x2000 gives 0x63F; `CARDMountAsync`; `CARDCheckAsync`), `CARDOpen` (found:
  the overwrite question 0x644 with No selected; not found: the space check), `CARDFreeBlocks` (at least 0x6000 bytes and 1 free file,
  else 0x641 "THERE IS NOT ENOUGH FREE SPACE ... AT LEAST 1 FREE FILE AND 3 FREE BLOCKS ARE REQUIRED TO SAVE"), 0x645 "PRESS THE A BUTTON
  TO BEGIN SAVING DATA", `CARDCreateAsync`, `CARDWriteAsync` of the whole image (0x646 while writing), `CARDSetStatusAsync`, 0x647 "SAVE
  SUCCESSFUL.". An existing file is overwritten without being read, so a damaged save can be saved over.
* Load: mount, `CARDOpen` (not found: 0x64D, no data), `CARDReadAsync` of the header and payload (0x64B while reading), the checksum and
  the version: a mismatch of either gives 0x651 "THE ... DATA ON THE MEMORY CARD IN SLOT A IS CORRUPT AND MUST BE DELETED." with Delete /
  Continue without saving (Continue selected); Delete asks 0x654 (A to begin deleting), runs `CARDDeleteAsync` (0x655) and shows 0x656
  "DELETE SUCCESSFUL.". A good file: 0x64E, then the hub.
* NEW GAME's check: mount, `CARDOpen` (found: 0x643 "DATA FOR THIS GAME ALREADY EXISTS. SAVING DURING THE GAME WILL OVERWRITE SAVED DATA",
  the file is not read), the space check; after any failure 0x63A "GAME PROGRESS CANNOT BE SAVED. START GAME ANYWAY?" Yes / No (No
  selected).
* A broken card (`CARD_RESULT_BROKEN` or `ENCODING` from the mount or the check) gives 0x63B "THE MEMORY CARD IN SLOT A IS CORRUPTED AND
  NEEDS TO BE FORMATTED." with Format / Continue without saving (Continue selected); Format asks 0x63D (A to begin formatting), runs
  `CARDFormatAsync` (0x63E) and shows 0x64C "FORMAT SUCCESSFUL.", after which the save goes on.

| Card result | Message |
|---|---|
| `FATAL_ERROR` | 0x5EF |
| `NOCARD` | 0x639 "NO MEMORY CARD IN SLOT A." (the flows retry the mount each frame while it shows) |
| `WRONGDEVICE` (mount) | 0x653 |
| `IOERROR` | 0x63C "THE MEMORY CARD IN SLOT A IS DAMAGED AND CANNOT BE USED." |
| `BROKEN`, `ENCODING` | 0x63B, the format question (above) |
| `NOENT`, `INSSPACE` (create) | 0x641 |
| `EXIST`, `NAMETOOLONG` (create); `NOFILE`, `NOPERM`, `LIMIT`, `CANCELED` (write) | 0x648 "SAVE FAILED." |
| `NOPERM`, `LIMIT`, `CANCELED` (read) | 0x64F "LOAD FAILED." |
| `NOFILE` (open in the load flow, read) | 0x64D, no data |

Each failure message offers "Continue without saving" (A), which leaves the flow; nothing is written after a failed step. `save_card_close`
handles only `READY`, `FATAL_ERROR`, `NOCARD` and `WRONGDEVICE` from `CARDClose` (any other result keeps the flow waiting), so the
delete path relies on the SDK's `CARDClose` returning `READY` for the file it has just deleted (it checks only the channel).

Details: [game-structs.md](game-structs.md) 4.2, 4.7, 4.10, [save.c](../src/game/save.c).

---

## 4. Data

The static tables are in `.rodata` ([card_tables.c](../src/game/card_tables.c) defines them with their real types) and are read through
range-checked getters. Field names are proposals; offsets are facts.

**Names table.** [labels.toml](labels.toml) gives short labels for ids that have no name in the code: sound event ids
`0x1000-0x1044`, the group-7 layers, named common sounds, the 84 str.pac entries, the 192 grp.pac bank slots and the unused grp.pac
sounds, `BATTLEnn`/`LOCALnn` archives (how arenas and stages are chosen, which missions use each stage), the records of `SYSTEM`,
`EVENT`, `GENERAL`, `PICTURE`, `MINIMAP` and `BASE.MRG`, and kind codes (facility, base attitude, class, move kind, monster ability, terrain,
marshal ability, Battle Art, special effect, skill effect, status). Every entry is `id`, `label`, `source` (`code`, `game-text` = a name
the game shows, `research` = a label from Tom and ZZNap1's research sheets, see [CREDITS.md](../CREDITS.md), that the code does not contradict but cannot prove) and an optional `note`; the file's
header describes the schema. 834 entries: 241 `code`, 456 `game-text`, 137 `research`.

### 4.1 Ids and sentinels

| Thing | Type and range | Empty / invalid |
|---|---|---|
| monster id | `u8` in `Formation`, `ArmySlotMonster`, `RankEntry`, `UnitSetupMonster`, `CardMenu.list`, the asset-registry key and script opcodes 36, 41 (opcodes 35, 43 use `u16`); table `0..0xBA` (187), roster `0..0xB0` | `MONSTER_NONE` = `0xBB` in formations and army slots; `0xFF` in rankings and script data (opcode 41 turns a script `0xFF` into `0xBB`); `0` is a valid id. The PC build stores ids in 16 bits (`MonId`), moves `MONSTER_NONE` to `0xFFFF` and lets ids `0xBB..9999` hold new monsters except `0xFF`, `0x1B7`, `0x212`, `0x213` (the byte-wide "none", and three ids whose ability-name formula `0x321 + 3 * id + i` equals a description formula of the same id); script opcodes 36 and 41 keep their byte operands and take a wider id from bytes the interpreters never read when the operand is `0xBA` ([card.h](../include/game/card.h) `MonId`, `MON_SCRIPT_ID`, `MON_*`, [new-monsters.md](new-monsters.md) 11, 12) |
| card number | `u16`, table `monster_card_numbers[0xBC]` | `9999`; entry `0xBB` is the blank card `0x378`. `monster_card_number` never returns it (its bound is `0xBB`); only `monster_from_card_number(0x378)` reaches it, from the card menu's loose-file picture loop (`card_menu.c`), and the index it gives, `0xBB` = `MONSTER_NONE`, is what `asset_path.c` reads as the blank picture, as it does for any unknown card |
| marshal | `u8` index of `MarshalDef`, `0..0x38` | `>= 0x39` or `0xFF` |
| skill card | `u8` index of `SkillDef`, `0..0x3C` | `SKILL_NONE` = `0xFF` |
| model id | `s16` | `0x270F` |
| effect module | `u16` in the loader, 12 bits in `MonsterDef`/`SkillDef` | `0xFFF` / `0xFFFF` |
| sound bank | `u16`: monster id + 1, common bank `0xBC` | `0xFFFF` |

### 4.2 Monsters

`MonsterDef` ([card.h](../include/game/card.h), 0x3A bytes x 0xBB at `0x80175540`, getter `monster_def_get`) holds the following, in
roughly this order:

- the icon class and the growth class (4 bits, the row of the level table). The class (`class_id`) is the monster type the
  killer abilities, the class-bound equipment and the class target modes test: 0 Dragon, 1 Spirit, 2 Beast, 3 Warrior, 4 Fiend
  (the game's texts say "Dark Monsters"), 5 Spellcaster, 6 Machine (the Battle Art and equipment descriptions of the text bank name
  them; every playable monster's class matches its type);
- `slot_mask` and the start energy. `slot_mask` bit 0 = the model has a walk animation (set 4), bit 1 = it has a special-attack
  animation (set 3): without the bit, `model_resolve_set` plays set 0 (idle) for 4 and set 1 (basic attack) for 3; bit 2 = owned at
  the start of challenge mode (`challenge_roster_init`).
- the move kind (0 flying, 1 walking, 2 swimming; monster ability 4 "Aerial" sets 0, marshal ability 0 tests 2) and speed class (0 fastest
  to 4 slowest), the size class (high nibble: unit radius) and the start affinities `aff[3]`;
- `luck`, copied to `MonsterStats.luck` (0..99): the luck stat. It is the critical-hit chance of the attacker (3.6) and the chance that
  the target avoids a hit or a status (`battle_target_dodges`: `luck * 5` in 1,000, `luck * 20` while guarding, +750 when the attacker has
  status 7); ability 15 adds 10. `initiative` is the roster's initiative base (`MonsterRoster.initiative`, lower acts first);
- `book_order` and `alpha_order`: the monster's position in the card menu's book order and alphabetical order (sort keys of the
  `cmenu_comparators` comparators, also printed as numbers there);
- the effect module of the special attack (12 bits plus a 4-bit argument; which monster uses which module: 4.4);
- base HP/ATK/DEF and the model size x/y/z (tenths of a unit; half extents of the model's bounds, so they set the spacing of
  monsters in battle and the zoom of menu previews);
- two animation-frame windows (`anim_win`);
- the Battle Art `battle_art` (the first row of the status window's BATTLE ARTS page): required level, kind, value. Kind 0 is a status on hit (value high byte =
  status, low byte = chance/duration), 1-7 a bonus of `value` to the attack against class kind-1 (the "-Killer" arts), 8 raises
  the target's initiative value, 9 may drain energy and 10 makes the attack impossible to dodge (`battle_target_dodges`);
- the special attack `special` (the second BATTLE ARTS row, used by the battle's SPECIAL command): required level, effect
  kind, target mode, a mode byte, values (below);
- three abilities `ability[3]` (the status window's ABILITY page): required level, kind, value.

The member names are the game's own labels. The status window (`hud_draw_unit_monster`, `map_draw_monster_status`) has three
pages headed ABILITY (the three ability names), BATTLE ARTS (the Battle Art's name with icon `0x36`, then the special attack's
with icon `0x35`) and ITEM (the equipped skill cards); the map's button prompts name the next page ("? BATTLE ART", "ITEMS",
"? ABILITY", messages `0x7E`, `0x6D`, `0x6F`). A marshal's three ratings out of ten are headed BATTLE-P, LIFE-P and ACTION-P
(`MarshalDef`/`MarshalRec` `battle_power`, `life_power`, `action_power`). The text bank also holds these labels as messages
(159-165), but the windows draw their own fixed strings.

The special attack's second byte (`special.target_kind`, in fact the effect kind) picks the battle phase `0x1C + kind`: 0 damage (ATK
plus `eff_val`, minus it when `eff_up` is 2; `eff_up` 1 also lowers the target's ATK by `eff_val2`), 1 combination (`eff_up` 0: one
partner, the monster id in the low byte of `eff_val2`; otherwise two partners, the ids in its high and low bytes; both must stand
beside the user, `link_a`/`link_b`), 2 heal (`eff_val * 100 + level * 50` hundredths of a percent of the target's maximum HP), 3 status,
4 revive (the target filter takes the fallen), 5 ATK, 6 initiative and 7 energy up (`eff_up` nonzero) or down by `eff_val`, and 8 a
damage special usable only while a permanent card with `sub_effect` 2 is equipped (`battle_has_special_card`; Basic Insect's Laser Cannon Armor,
Kuriboh's Multiply), otherwise like 0. `special.target_mode`: 0 one own monster, 1 all own, 2 the user, 3 one enemy, 4 all enemies, 5 everyone,
6-12 everyone of class mode-6, 13 everyone with the night ability (`battle_usable_skills`, `battle_mask_filter` filter `1 << (mode - 3)` and `0x400`).
The phases (`battle_turn_step` `0x1C`-`0x44`): kind 0 `battle_run_special_attack_weaken`, 1 `battle_run_special_attack`
(the user and its `link_a`/`link_b` allies each pay 2 energy, gain 6 experience and 500 score, and the allies leave the turn queue; power
`ATK + eff_val` plus the allies' ATK), 2 `battle_run_heal_percent`, 3 `battle_run_special_status` (`battle_apply_status(target, eff_val,
eff_val2)`, the card effect 3 of 4.4: `eff_val` the status, 8 = all, `eff_val2` its argument, 0 = cure; with `eff_up` 0, or on an own
monster, it always lands, otherwise `battle_special_lands` rolls), 4 `battle_run_revive_plain` (a fallen target: statuses cured, stats
recomputed, half its maximum HP, +500 score), 5 `battle_run_attack`, 6 `battle_run_initiative`, 7 `battle_run_energy`; 8 is read as 0
wherever the kind is used. Retail users of the 67 monsters with a special (`special.req_level` nonzero): kind 0 31; kind 1 10 (Dark Magician,
Magician of Black Chaos and Dark Magician #2 with Dark Magician Girl (34), Swamp and Lava Battleguard with each other, the three Harpie Ladies with the
other two, the two Gemini Elves with each other); kind 2 Fairy's Gift (30); kind 3 7 (Illusionist Faceless Mage, Invitation to a Dark
Sleep, Jinzo, Castle of Dark Illusions, Dancing Elf: paralysis, confusion or blind; Perfectly Ultimate Great Moth: poison 8; Dragon
Piper: everyone, all statuses cured); kind 4 Magician of Faith; kind 5 13 (ATK up for the user or all own monsters, Pumpking for every Fiend; Dark Elf: ATK down on one enemy); kind 6
none; kind 7 Time Wizard (+1 energy to all own) and Tao the Chanter (-1 energy to all enemies); kind 8 Kuriboh and Basic Insect.

Byte layout (all multi-byte values big-endian, bit-fields from the top): the 20 bytes at `+0x1A..+0x2D` are one flat run, not three
overlapping views: `anim_win[2][2]` (4 `u16`, `+0x1A..+0x21`), `battle_art` (`req_level`, `kind`, `u16 value`, `+0x22..+0x25`) and `special`
(`req_level`, `target_kind`, `target_mode`, `eff_up`, `u16 eff_val`, `u16 eff_val2`, `+0x26..+0x2D`); a monster can use all three
at once. The effect module is the top 12 bits of the halfword at `+0x0C`; its 4-bit argument is the low nibble of the byte at `+0x0D`
(the low 4 bits of the halfword), so the byte at `+0x0D` is (low 4 module bits << 4) | argument. `SkillDef` has the same halfword at
`+0x0C`. An ability is `{u8 req_level, u8 kind, u16 value}` (a +1200 attack bonus is bytes `04 B0`). The tables in `card_tables.c` are
written with these real values, so the typed members read the same on every platform; the exception is the `fxm.b` byte view, which
relies on bit-fields being allocated from the top (console) or from the bottom (clang, gcc, MSVC), both of which put the argument on
the same four bits.

The ability kinds seen are 0 speed -1, 1 status at battle start, 2 immune, 3 attack bonus, 4 move kind reset, 5 and 6 terrain tests
(no stat effect), 7-13 bonus on terrain 0-6, 14 night bonus, 15 critical stat +10, 16-20 magic levels 1-5 and 0x15 reduced damage
taken. The game's ability descriptions (message `0x7FE + kind`) name them: 0 Swift, 1 Super Stamina, 2 Status Guard, 3 Magic Craft,
4 Aerial, 5 "moves slowly on land" and 6 "at home on the land too" (sea monsters), 7-13 Road, Field, Wasteland, Forest, Mountain,
Water and Castle (and town) Adept, 14 Night Adept, 15 Lucky, 16-20 level 1-5 magic, 21 Armor. So the terrain ids are 0 road, 1 field,
2 wasteland, 3 forest, 4 mountains, 5 water, 6 castles and towns, 7 none. The magic levels gate the usable cards: the card menu
(`cmenu_list_usable_skills`) offers a card of category 5 + n (level n + 1 magic) only to a monster whose highest active magic ability is at least
that level. The byte `+0x09` (0 in every entry; with `aff[3]` it reads like an RGBA colour, and the affinities are shown as a coloured
orb) and part of `+0x1A..` are unknown.

Ids `0..0xB0` (177) are the playable monsters. `0xB4..0xB6` are the second forms of the three Egyptian Gods `0xA1..0xA3`, summoned in
battle. `0xB8..0xBA` are the title-screen models (card numbers `0x37A..0x37C`). `0xB1..0xB3` and `0xB7` are the God summon cut-scene models: the
monster table has rows for them, named after the Gods (text ids by the usual `id + 0xB7` formula, card numbers `0x372..0x374`, `0x379`),
but no army, roster, shop or code constant uses those ids; cut-scenes 45-50 load them by card number (`load kind=model id=0x372`..`0x374` and `0x379`, which
`model_load` turns into records `0xB1`..`0xB3` and `0xB7`; 4.4, "The God summon modules"): `0xB1`, `0xB2` and `0xB3` hold the same meshes and textures as `0xA1..0xA3` (and the title models `0xB8..0xBA`) with a single long animation each (Obelisk 330 frames, Slifer 200, Ra 120) and the archive's own camera and lights (the title models: 124, 90 and 155 frames, five lights; the battle models carry four to five animation sets): the God appears off-screen, rises or unfolds and settles into its standing pose. `0xB7` is Ra's golden sphere (28 DObjs, 54 textures, one 740-frame animation): the sphere rotates and its shell splits open to show feathered wings inside. `0xB1..0xBA` all use the pictures of `0xA1..0xA3`: card numbers `0x372..0x37C` are remapped to
`0x360..0x362` in the picture lookup.

The card number is the key to the assets. `monster_card_number(id)` gives the card number, and `monster_from_card_number(card)` returns the first table
index with that number, which is the record in `MONSTER.MRG` / `PICTURE.MRG`. Two entries with the same card number therefore share
model and picture.

Between 853 and 892 the card numbers skip 861, 862, 868, 879 and 880 (between Buster Blader 860 and Valkyrion 863, Beast of Gilfer 867
and Apophis 869, Rocket Warrior 878 and Dark Magician #2 881); 888 is entry `0xBB`, the blank. Reading the gaps as cut monsters is
inference.

**Monsters that can never be owned.** A monster becomes owned only as a start unit (76 ids), through a script's give line (`give
mode=monster`, 80 ids) or as one of the 7 transformation results (3.8); combination results exist only inside a battle (3.6). So 15 of
the playable ids can never be owned: the 12 combination results (Cosmo Queen, from Mystical Elf and Dark Elf, is one of them) and
Obelisk, Slifer and Ra.

`exp` is a `u16`. `exp_to_level` returns the level (1..99) as the highest whose threshold in the 100-entry `u16` table at
`0x801781D8` is reached, and `level_to_exp` is the inverse. A monster of level L (`roster_init_from_def`) copies base HP/ATK/DEF, energy and
affinities and then replays the level-ups (`roster_grow`). Per level it takes row `(level - 1) / 5 + growth_class * 20` of the
growth table (`0x801782A0`, 12 classes x 20 groups x `GrowthRec` {min, max, hp, ?, energy}). It adds a random value in [min, max)
to ATK and, separately, to DEF, and adds `hp + random` to HP when `max > min` (all capped at 9999, rolls from `HSD_Rand`). Every
fifth level it adds `energy` (cap 12). The HP roll uses the ATK/DEF range's width: `hp + [0, max - min)`. The record's fourth byte
looks like the top of an HP range (`hp..byte3`, the reading a table editor would expect) but nothing reads it, and in 210 of the 240
records `byte3` is not `hp + (max - min) - 1`, so the HP a monster gains per level is not the range the table seems to give (class 11
group 10: the table says 9..20, the code gives 9..22).

The random part is small: every record has a range, `max - min` is 4 to 18 (8.25 on average) against a `min` of 22 on average, so a
team's rolled HP + ATK + DEF varies by about 1 percent between the best and the worst rolls (measured over 900 consecutive frames of
NEW GAME and of the hub's START, [speedrun-notes.md](speedrun-notes.md) 6.2). The stats live in one roster entry per side and monster id
(`roster_get(side, id)`), so two units of an army that field the same monster share that monster's stats: `mission_setup_enemy` grows
the id once per unit, and the last unit's rolls are what both fight with (two of Y03's enemy units both field 74, 44 and 174; Y10 has
three such pairs, and one of its units fields monster 165 twice). `game_data_init` grows every story's start units, story 0
first, so a monster in two stories' start units keeps the later story's rolls.

Computed stats (`stats_compute` into `ArmySlotMonster.stats`) start from the roster values. Ability effects come first: a
matching-terrain ability gives -10 initiative, +500 ATK/DEF and +1 energy, and the night ability gives smaller bonuses at time of day 2.
Next come the base defence bonus of terrain 6 (4.6) and the marshal affinity. For the affinity, each of the three affinity bytes of
monster and marshal is compared, and the absolute difference is bucketed with five thresholds `u8[5]` at `0x801788B8`. Three
11 x 5 `u16` tables at `0x8017876E` then add ATK/DEF (the marshal's BATTLE-P, `battle_power`), HP (LIFE-P, `life_power`) and energy (ACTION-P, `action_power`). The marshal's ability and the
equipped permanent cards come last, and the results are clamped: HP/ATK/DEF to 0..9999, energy to 1..12 and speed to 0..4.

### 4.3 Marshals, formations, army slots

`MarshalDef` (0x39 x 10 bytes at `0x80177F9E`, `marshal_def_get`) holds the growth class (a row of the 10 x 3 table at `0x80178750`), the
initial stats A/B/C, the affinities, and the ability level and kind. `MarshalRec` is 8 bytes per story and slot, and it is saved: it
holds unlocked/seen bits, the deployed army slot (8 = none), stats 0..10 that grow with level through the same exp table,
affinities and exp.

`Formation` is 4 bytes, 10 per side: a marshal type and three monster ids. `ArmySlot` (0x80, runtime, 8 per side) holds pointers to
`MarshalDef`/`MarshalRec`, the marshal level, affinity and exp, three `ArmySlotMonster` and `id = side << 4 | formation`. An
`ArmySlotMonster` is 0x24 bytes: `MonsterDef*`, a roster pointer, stats (0x1A) and the id. The map's units and the battle's monsters
point into this array.

**Unlocking a marshal.** The game has one unlock, `start_unit_give(slot)`: the formation of team slot `slot` becomes the current story's
start unit (`start_units[story][slot]`: marshal and three monsters), the marshal is unlocked and seen (`marshal_set_unlocked`), and each start
monster is flagged owned and seen and assigned to the slot (`monster_set_owned`, `roster_set_formation`). Its callers are the scripts (opcode 35 mode
2), NEW GAME and the story start from a save (slot 0, `title.c`), the title's demo setup and the debug menu (all ten). It does
not look at the player's other teams: a start monster that the player already has in another team (possible in a later story, whose
start loads the roster of the save) ends up in two formations. It never deploys the marshal (`MarshalRec.army_slot` stays 8). The
formations of the slots that are still locked are what NEW GAME's clear left, all zero bytes (marshal 0, monsters 0, both valid ids),
so code that walks the formations must test `marshal_is_unlocked` (unlocked) first; the game's own users do. The marshal names are text
messages `0x172 + MarshalDef index`.

**Marshal 15, Kaflar, is the only one of the 57 marshal ids with no use**. His name (message 385, `0x172 + 15`)
appears in no other message, his `GENERAL.MRG` record 15 is a portrait of its own (128 x 96 CMPR, not a copy of another record) and his
`MarshalDef` is ordinary (growth class 1, stats 1/1/1, affinities 163/12/4). But no start unit, mission enemy or debug duel names him (474
table references), no marshal argument in the 56 mission scripts does (enemy squads, battle and meeting conditions, ownership tests,
removals, marshal portraits loaded by opcode 43, dialogue faces), no cut-scene loads him (`load kind=general` uses 0-3, 7-9, `0x11`, `0x14`,
`0x1B`-`0x1F`, `0x24`-`0x27`, `0x30`, `0x36`-`0x38`), and every kind-5 `asset_load`/`asset_get_image` takes its id from a formation, a
ranking or a script; a marshal is only ever unlocked through `start_unit_give` (start-unit slots). Isono (56, `0x38`) is not only a cut-scene
face: y03 slot 98 is `enemy_squad marshal=0x38` with one level-1 Winged Dragon #1 (monster 13). Marshal 54 (Mokuba with blank eyes) is a
cut-scene face only.

**Marshal abilities.** `MarshalDef.ability` is active from `ability_level` (0 = none); its name is message `0x29 + ability`, its
description `0x814 + ability`. 0 Navy: monsters of move kind 2 (swimming) get a speed class 2 faster (`stats_compute`); 1 Constructor:
facilities cost three quarters while such a marshal is in the base's garrison; 2 Discount: shop items cost three quarters; 3 Healing:
+1 hit point per rest tick in a base (3.5); 4 Master of the Egyptian Gods: sets the side's `marshal_active` in battle (`battle.c`),
which the God summon needs. The three marshal stats map to the growth table's columns as A = ATK/DEF, B = HP, C = energy (the
period in levels after which each stat grows by one, up to 10).

### 4.4 Skill cards

`SkillDef` (0x3D x 0xE at `0x801788BE`, `skill_def_get`) has a `category`: 0 is a permanent stat card adding `value` to ATK, and 5-9
are usable attack cards that add the user's power. `target_mode` (0-13) is shared with the special-attack target modes. `effect`
picks the battle phase `0x45 + effect`: 0 heal (`battle_fx_heal`), 1 revive (`battle_fx_revive`), 2 damage (`battle_fx_damage`), 3 status
(`battle_fx_skill_status`), 4 ATK up (`battle_fx_buff`), 5 ATK and energy down (`battle_fx_debuff`), 6 combination, 7 summon (the God
cards), 8-10 map-only (details and the cards of each code below). The rest of the record is
`sub_effect`, `value`, `value2`, a start-stock bit, `price` (15 bits), `refill_price` and `max_uses` (3 bits), and an effect module id.
512 cards can be carried (`GameData.skill_cards`), three equipped per monster. No retail card has a required level of 0, and the only category-3
(map-use) cards are 0x3A and 0x3B, the two `--DUMMY--` entries.

The category says who may carry a card (`cmenu_list_usable_skills`, the card menu's list for one monster): 1-3 anyone (1 the healing and
revival cards, 2 the other battle items, 3 the map-use cards, of which only the two `--DUMMY--` entries 0x3A and 0x3B exist, see below), 4 a transformation item for the monsters of the 7-rule table `cmenu_fusion_rules` (monster,
equip slot, result not owned yet), 5-9 magic of level 1-5 (needs the matching magic ability, 4.2). For a permanent card (category 0)
`target_mode` is the equipment restriction: 0 any monster, 1-7 class `target_mode - 1`, 8 Spirit or Warrior, 9 the three Harpie Ladies
(0xA7-0xA9), 10 Basic Insect (0x67), 11 Kuriboh (0x54); and `sub_effect` its extra: 0 a status on hit (as the Battle Art kind 0),
1 certain critical hits against class `value2` (negative = every class), 2 enables a special attack of effect kind 8, 3 the attacks
cannot be dodged, 4 +1 energy and +10 luck (`stats_compute`). The first byte
of every record (`req_level`) is the level a monster needs to carry the card (`cmenu_list_usable_skills` lists a card only when `req_level != 0` and
`req_level <= level`); every retail card has 1.

**What the effects do in battle** (from `battle_turn_step` phases `0x45`-`0x70` and the `battle_fx_*` bodies). Using
a card costs the user 1 energy and the card 1 use, and adds 150 to the side's battle score (100 more for `target_mode` 4); for effects
6 and 7 this is paid before the check that can fail. Targets (`battle_skill_targets`, the player's choice in `battle_turn_step` phase 8,
`battle_pick_target` for the computer): `target_mode` 0 one own monster and 3 one enemy (picked), 1 all own, 2 the user, 4 all enemies,
5 everyone, 6-12 every living monster of class `mode - 6` **on both sides** (6 Dragon, 7 Spirit, 8 Beast, 9 Warrior, 10 Fiend,
11 Spellcaster, 12 Machine) and 13 every living Night Adept on both sides; the living monsters the mode leaves out get a MISS popup
(`excluded`, popup kind 0 = message `0x41`). Effect 1 takes the fallen instead of the living, and effect 6 leaves out the user. "+ power"
below means plus `BattleMonster.power` (the Magic Craft abilities) for cards of categories 5-9 only (magic level 1-5, "Ln" below).

| `effect` | Phase / body | What it does | Cards (id, level, targets, values) |
|---|---|---|---|
| 0 heal | `0x45`, `battle_fx_heal` | HP + `hp_max * value / 100` + power, capped at `hp_max`; `sub_effect` nonzero also cures every status (`battle_apply_status(m, 8, 0)`) | Blue Medicine (17, one own, 35%), Red Medicine (18, one own, 100%), Gift of The Mystical Elf (32, L3, all own, 75%), Dian Keto the Cure Master (33, all own, 100% and cure) |
| 1 revive | `0x46`, `battle_fx_revive` | only a fallen target (hp 0): cures every status, recomputes its stats (`stats_compute`, so earlier ATK changes are gone) and gives it `hp_max / 2` + power HP; +500 score; `value` is not read | Monster Reborn (27, one own) |
| 2 damage | `0x47`, `battle_fx_damage` | `value` + power, capped at 12,000, deals a tenth of it +-1 percent (halved by a guard); `sub_effect` 0: status `value2 >> 8` with argument `value2 & 0xFF`; 6: drains `value2` energy; a kill counts like a basic attack's | Sparks (20, L1, one enemy, 500, -1 energy), Hinotama (21, L2, all enemies, 3000), Raimei (15, L4, all enemies, 500, paralysis), Final Flame (22, L4, one enemy, 9999), Raigeki (16, L5, all enemies, 9000) |
| 3 status | `0x48`, `battle_fx_skill_status` | `battle_apply_status(target, value, value2)`: `value` is the status (3.6; 8 = all), `value2` its argument, 0 removes it (a cure); +250 score when it lands on an enemy; `sub_effect` is not read (the data has 1 on the hostile cards, 0 on the friendly ones) | cures: Goblin's Secret Remedy (19, one own, all statuses), Solar Shine (11, L2, everyone, all statuses); Super Rejuvenation (45, one own, regeneration 15); Mirror Wall (40, L4, one own, status 1); Mirror Force (39, L5) and Destruction Punch (49), one own, counter (2); Black Shield (30, L3, one own, halved damage 3); Snake Fang (46, one enemy) and Germ Infection (52, L2, all enemies), poison 15; Shadow Spell (36, L1, one enemy), Swords of Revealing Light (23, L3, all enemies) and Dragon Capture Jar (14, every Dragon), paralysis; Magic Jammer (29, L3, all enemies, confusion); Yami (28, L3, all enemies, blind) |
| 4 ATK up | `0x49`, `battle_fx_buff` | ATK + `value` + power, capped at 9,999; `sub_effect` 0: a status as in effect 2 (on the boosted monster); 5: each other living own monster loses `value2` percent of its HP and the user's boost grows by half of what each loses (the effect module is also started on them); 6: energy + `value2`, capped at 12 | Quick Attack (41, L2, all own, +0, +1 energy); Dragon Treasure (5, L4, every Dragon, +500, +1 energy); Power of Nature (13, every Spirit, +1000, +1 energy); Violet Crystal (7) and Bless of Moonlight (12, L3), every Night Adept, +1000, +1 energy; Dark Energy (1, every Fiend, +1500); Chaos Blaze (10, L3, every Fiend, +1000), Dragonic Fury (47, every Dragon, +1500) and Mage Power (51, L2, every Spellcaster, +1500) also confuse the boosted monsters (status 6, argument 1: no special attack); Riryoku (43, the user, 50 percent of each ally's HP) |
| 5 ATK and energy down | `0x4A`, `battle_fx_debuff` | ATK - (`value` + power) and energy - `value2`, both floored at 0 | Spellbinding Circle (24, L3, one enemy, 1000), Mesmeric Control (37, L3, all enemies, 0, so only the power), Gravity Bind (38, L4, all enemies, 500); all -1 energy |
| 6 combination | `0x4B`, `battle_run_summon_targets` | the user and the picked ally become their combination monster (`battle_pair_combo`, 3.6); no listed pair: MISS over all targets | Polymerization (42, one own monster other than the user) |
| 7 God summon | `0x4C`, `battle_fx_summon` | `value` is the God (0xA1-0xA3) the whole side merges into (3.6); only when the side's marshal has ability 4, "Master of the Egyptian Gods" (message `0x2D`, "Able to summon the great spirits!", `battle_marshal_ability` sets `BattleSide.marshal_active`); otherwise MISS over the targets | Soul of Obelisk (55, 161), Slifer's Orb (54, 162), Eye of Ra (56, 163); all own |
| 8, 9, 10 | `0x4D`, `0x4E`, `0x4F` | map-use effects with empty map cases (below); in battle the cards are never offered | 59 (8), 58 (10); 9 unused |

The status names come from the game (3.6). Two quirks of the original: the status-name popup is never drawn for effect 3 (and the
special attacks' status kind 3), because `battle_fx_skill_status` and `battle_fx_special_status` test `value & (1 << k)` for k = 4..7
on a status *number* (0..8; 4..8 for the cards that give a bad status), while `battle_fx_damage` and `battle_fx_buff` build the bit mask first and do show it; and the class and
Night Adept modes include the enemy's monsters of that class, so Dark Energy also strengthens an enemy Fiend and Dragon Capture Jar
also paralyses an own Dragon. On the map (`map_item_apply`) only effects 0 and 1 do anything: a heal of `hp_max * value / 100` (no
power, no cure, not on a monster at 0 HP; `target_mode` 0 one monster, 1 all three) and a revive to half HP; the map's USE menu takes
categories 1 and 3 only, so the cards usable on the map are the four of category 1 (Blue and Red Medicine, Monster Reborn, Dian Keto);
Gift of The Mystical Elf (category 7) and the status cures (category 2) work in battle only.

**Cards 58 and 59, the map-use category.** Category 3 is the category of cards used on the map: the map's USE menu
(`map_item_usable`) accepts categories 1 and 3, and the map effect step (`map_item_apply`) has cases for effects 8, 9 and 10 that are empty
and return 0, so nothing happens and no use is spent. The only category-3 cards are 58 (`0x3A`) and 59 (`0x3B`), shown as message
`0x58C` / `0x58D` "--DUMMY--". Their internal names are the only non-ASCII entries of the name table `skill_dev_names`, which nothing reads
(no `main.dol` code, and no relocation of the 233 effect modules points into `0x80175540`-`0x80179200`): ワームホール (Wormhole,
`0x80179063`) and こだいのつぼ (Ancient Jar, `0x80179070`). Card 58: `target_mode` 1, effect 10; card 59: `target_mode` 2, effect 8; both
price 400, refill 200, 2 uses, no effect module. Used on the map, card 58 (`map_item_use` returns 2) still plays the "used" sound `0x900B`
and enters the used-item phase, because the caller ignores the empty case's result (asm `0x8001E388`-`0x8001E3C4`); card 59 (returns 3)
does nothing, not even a sound. Effect 9 is stubbed the same way and no card uses it. In battle `battle_skill_targets` offers no targets for
categories 0, 3 and 4, so neither card is ever offered to the player or the computer (their battle phases, `0x45 + effect` at
`0x800BDC48`, would be `0x4D`, the combination step, and `0x4F`, in the heal chain). No source gives either card: no shop, base prize,
mission reward, give line (the scripts give only monsters and start units) or skill slot of an enemy or start unit, and opcode 35
mode 1 (give a skill card) is never used. Inference: they are cut map items.

**The God summon modules b177-b179.** A basic attack plays `b<n>` for monster *n*, and monsters `0xB1-0xB3` never fight, but
the three modules are used: they are the summon animations. When a God card summons (skill effect 7, `battle_fx_summon`), battle phase
`0x6F` starts cut-scene `9000/n` (`evt_start_id(0x055D4A80 + n)`, n = god - 0xA1 + side * 3: scripts 45-47 for the player's Obelisk,
Slifer, Ra, 48-50 for the enemy's). Each cut-scene loads module `b177`, `b178` or `b179` with `load kind=module_b` (which also puts sound
bank `0xB2`-`0xB4` into group 2 or 5), loads the appearance model (card `0x372`-`0x374` = monster `0xB1`-`0xB3`; Ra's also `0x379` =
`0xB7`, the golden sphere) into model slot 0x10 (and 0x11 or 0x13), starts the module with `effect slot=0 kind=0 id=177..179`
(argument 1 for the player, 4 for the enemy; masks b = 0x10 or 0x12, c = 0, Ra 0x11 or 0x13) and plays the module's cue slot
(`0xB1`-`0xB3`) through `evt_run_cues` while it runs. In the native-build gallery (outside their cut-scene) b177 flashes white and then shows
light rays and floating orbs (ends after 330 ticks), b178 rolls pale pink smoke over the arena, b179 blacks the screen, then grey smoke
and a swirling zoom blur (both run past 400 ticks).

**Effect modules of special attacks and skill cards.** `MonsterDef` and `SkillDef` name their effect the same way: the 12-bit
`fx_module` is a slot of `effect/Z_MODULE.MRG` (module `z<n>`, kind 1 of the loader; 0xFFF = none) and the 4-bit `fx_arg` is passed to
the module as its start argument (the third argument of `effect_start_simple`). A basic attack has no entry: monster *n* always plays `b<n>`
(3.7). 67 of the 187 monster entries and 42 of the 61 skill cards name a module. Every one of the 50 modules on the disc is used, and
one entry names a slot that holds no module: skill card 50 (Electro-Whip) names `z306`, whose 0x8000 bytes are all zero on the disc
(it is never started: the card is category 0, a permanent stat card, with no uses, and `battle_skill_targets` accepts only categories 1, 2 and 5-9 from the battle item command). Only `z261` and `z273` are started with an argument other than 0
(`z261` 0-3, `z273` 0-2). In both the argument is a colour choice: the module's entry function passes it (its `cmd`, the start argument) to the
aura's start body, which picks the colours of the parts and the sparkle's cell in the texture atlas from it and changes nothing else (sizes,
timing and shape are the same for every argument). `z261` (support aura, `fx_sup_init`): 0 orange-red, 1 yellow (Moisture Creature, Bless of
Moonlight, Mirror Force, Mirror Wall, Super Rejuvenation), 2 green (Tao the Chanter), 3 violet (Pumpking, Dark Energy, Violet Crystal, Chaos
Blaze); its cell test asks for argument 1 twice (an original slip), so argument 2 gets the violet sparkle cell with the green colours. The atlas is `texture/EFFECT.MRG` image 45 (128 x 64, CMPR): argument 0 uses cell (0, 0x20), pink; 1 (0x40, 0), yellow; 3 (0x60, 0x20), violet; the green cell (0x40, 0x20) is the one the dead `else if (cmd == 1)` branch sets, and nothing draws it (Dolphin frames of the attract demo with arguments 1-3).
`z273` (healing aura, `fx_heal_init`): 0 blue (Fairy's Gift, Blue Medicine, Gift of The Mystical Elf, Dian Keto), 1 yellow (Magician of
Faith, Monster Reborn), 2 red (Dragon Piper, Red Medicine, Goblin's Secret Remedy), anything else violet (not used). Several entries share one module: `z261` is the
common one of support effects (9 monsters, 13 cards), `z270` of binding and status spells, `z273` of healing and revival. The table
lists the retail values (monster names are message `0xB7 + id`, skill names `0x552 + id`):

| Module | Monsters (id) | Skill cards (id) |
|---|---|---|
| z008 | Swamp Battleguard (51), Lava Battleguard (62) | - |
| z009 | Flame Swordsman (50) | - |
| z010 | Time Wizard (19) | - |
| z020 | Dark Magician (24), Magician of Black Chaos (29), Dark Magician #2 (175) | - |
| z030 | Basic Insect (103) | - |
| z034 | Kuriboh (84) | - |
| z037 | Perfectly Ultimate Great Moth (106) | - |
| z039 | Thousand Dragon (15) | - |
| z042 | Aqua Madoor (37), Kairyu-Shin (116), Octoberser (138) | - |
| z047 | Red-Eyes B. Dragon (6) | - |
| z048 | Castle of Dark Illusions (85) | - |
| z061 | Orion the Battle King (99) | - |
| z064 | Dark King of the Abyss (89) | - |
| z068 | Midnight Fiend (90) | - |
| z069 | Enchanting Mermaid (114) | - |
| z071 | Mavelus (79) | - |
| z075 | Seiyaryu (1) | - |
| z088 | Blue-Eyes Ultimate Dragon (2) | - |
| z094 | Launcher Spider (128) | - |
| z097 | Dancing Elf (101) | - |
| z098 | Swordsman from a Foreign Land (61) | - |
| z110 | Spike Seadra (119) | - |
| z111 | Kanikabuto (143) | - |
| z121 | Hane-Hane (75) | - |
| z132 | Skull Knight (27) | - |
| z149 | The Illusory Gentleman (33) | - |
| z150 | Kryuel (97) | - |
| z151 | Robotic Knight (129) | - |
| z154 | Jinzo (153) | - |
| z162 | Obelisk the Tormentor (161) | - |
| z163 | Slifer the Sky Dragon (162) | - |
| z164 | The Winged Dragon of Ra (163) | - |
| z168 | Harpie Lady (Airo) (167), Harpie Lady (Ocupete) (168), Harpie Lady (Keraino) (169) | - |
| z171 | Gemini Elf (Kachua) (170), Gemini Elf (Lora) (171) | - |
| z175 | Rocket Warrior (174) | - |
| z180 | Obelisk the Tormentor (180) | - |
| z181 | Slifer the Sky Dragon (181) | - |
| z182 | The Winged Dragon of Ra (182) | - |
| z257 | Swordstalker (49), Beast of Gilfer (164), Mystical Beast Serket (166) | - |
| z261 | Mystical Elf (18), Tao the Chanter (35, arg 2), Pumpking the King of Ghosts (43, arg 3), Monster Tamer (60), Gyakutenno Megami (98), Cyber Commander (123), Machine King (130), Moisture Creature (152, arg 1), Insect Queen (157) | Dark Energy (1, arg 3), Dragon Treasure (5), Violet Crystal (7, arg 3), Chaos Blaze (10, arg 3), Bless of Moonlight (12, arg 1), Black Shield (30), Mirror Force (39, arg 1), Mirror Wall (40, arg 1), Quick Attack (41), Super Rejuvenation (45, arg 1), Dragonic Fury (47), Destruction Punch (49), Mage Power (51) |
| z267 | Giltia the D. Knight (46), Dunames Dark Witch (158) | Solar Shine (11) |
| z269 | Twin-Headed Thunder Dragon (135) | Power of Nature (13) |
| z270 | Illusionist Faceless Mage (25), Dark Elf (30), Invitation to a Dark Sleep (32) | Dragon Capture Jar (14), Swords of Revealing Light (23), Spellbinding Circle (24), Yami (28), Magic Jammer (29), Shadow Spell (36), Mesmeric Control (37), Gravity Bind (38), Snake Fang (46), Germ Infection (52) |
| z271 | - | Raimei (15), Raigeki (16) |
| z273 | Fairy's Gift (21), Magician of Faith (22, arg 1), Dragon Piper (146, arg 2) | Blue Medicine (17), Red Medicine (18, arg 2), Goblin's Secret Remedy (19, arg 2), Monster Reborn (27, arg 1), Gift of The Mystical Elf (32), Dian Keto the Cure Master (33) |
| z276 | - | Sparks (20), Hinotama (21) |
| z278 | - | Final Flame (22) |
| z298 | - | Polymerization (42) |
| z299 | - | Riryoku (43) |
| z306 | - | Electro-Whip (50) |
| z310 | - | Slifer's Orb (54), Soul of Obelisk (55), Eye of Ra (56) |

The gods' attacks. The Winged Dragon of Ra (`z164` for monster 163, `z182` for 182; the first
target mask is the source, as in `z064`) is one program in two copies that differ only in sizes and rates (`z182`'s funnel, orbits and rings are
4-8 times larger): the path funnel of `z064` (`fx_fnp_update`'s body, its far end walking the second target mask's points from frame 0xA0) whose
near end follows the source's attachment point 0, a second funnel part whose orbiting streams circle the source's attachment point 1
(restarted with fresh textures at frame 0x94), and 256 sparks spiralling out of the source's attachment points 1..5 (spark *i* from point
*i* mod 5). It ends at frame 0x118 at the latest. Slifer the Sky Dragon (`z163` for 162, `z181` for 181; `z181`'s disc offsets are ten times
larger) draws, besides streams, strands and discs around every target point, a screen halo: four rectangles at the screen plane textured
with the screen copy of the source monster's model (`model_capture_simple` of the first monster of the first target mask, taken every frame),
grown by the halo's progress, so the monster's picture seems to swell out of itself. Its timeline (effect function, 0x12C frames at most):
the halo is on from frame 0 and fades from 0xC8 (its four levels move by 0x100 a frame); the main part starts its streams at frame 0x28
(stage 1), its rings at 0x32, its helix and wave block at 0x78 together with the strands (stages 3 and 4, both at 0x78), its orbiting
sprites, second ring pair and discs at 0xA5 (stage 5, which also marks the effect as running so the battle waits) and closes at 0xC8. Every
frame it builds two beams per target point (one rising 100 units from the source, one coming down 150 units onto the target; `z181`
400 and 500) and keeps their matrices for the draws; the light (slot 3, type 4) grows in stages 0..2, rises in 3, travels from the source
to the first-frame target point during stage 4 and fades at the end. Kuriboh (`z034`) is the eight-chain effect of `b006`/`b013` with the
chains running from the midpoint of the source's attachment points 0 and 1 to the target points in turn (chain *i* to target *i* mod the
target count), a finale of 80 spark pairs and 80 two-layer motes drawn once at every target (each with the effect matrix moved onto that
target), and a full-screen fade (the halo code with one ring and its own texture). The fade runs from frame 0 and closes at 0xAA; the
chains start at frame 0x4A, the finale at 0x5A, and they close at 0x6E / 0x96; the effect is done when both parts are over.

Spike Seadra's special (`z110`, monster 119; run 31) is Slifer's program without the screen halo and with one beam per target, straight
from the source to the target point (no rising and falling beam pair), and smaller sets (32 orbiting sprites of 7 points, 48 streams,
32 strands of 11 points); the target points are taken on the first frame, their mean every frame. Its stages come at fixed frames (1 at
10, 2 at 20, 3 at 54, 4 at 60, 5 at 72, the end at 150) and it ends at frame 250; the ring and disc colours are blue (DF EF FF / 00 20 FF)
where Slifer's are orange. Orion the Battle King's special (`z061`, monster 99) is the wave effect of `b018` with one beam per target:
the target count is kept in the work area by its collect function, ring *e* belongs to target *e* mod the target count, and each ring is
built and drawn through its own target's beam matrix, so the rings rise around every target instead of along one line; trails run from
frame 10 and close at 40, the wave from frame 15 (stages 1 at 50, 2 at 58, 4 at 62, the end at 122). Its start runs collect, wave start
and trail start in turn and stops at the first that fails.

Swamp Battleguard and Lava Battleguard (`z008`) and the three Harpie Ladies (`z168`) share a "split screen" opening.
On its first frame the module draws each of its monsters once, by model id, with its own camera (eye,
interest, scissor and viewport from a table per id, a white point light at the eye, a fixed frame of a fixed animation set) into part of the
screen, copies the screen into texture slot 3 and clears it: `z008` puts Swamp Battleguard (model id 0x229) in the upper half and Lava
Battleguard (0xB) in the lower, `z168` the Harpie Ladies 0x368, 0x367, 0x369 in the left, middle and right thirds. The body holds a 5 x 3 table
of model ids (0x367-0x369, 0x229/0xB, 0x36A/0x36B, 0x306/0x22, 0x306/0x2D1) of which each module reads one row: the same code serves other
group attacks. The picture is then drawn in screen space for the first 0x24 (`z008`) or 0x30 (`z168`) frames, cut into halves that slide
apart sideways (`z008`) or thirds that swing in from the left one after another and drop away (`z168`), over a black screen that fades out
and with shaded bands of texture 0x3E on top. Meanwhile the monsters are moved to a stage pose (frame 9 / 0x1C: positions set from the
facing side, the camera of the first monster of the second side's mask started with set 3). `z008` then strikes the ground at frame 0x76-0x77:
a disc, six beams, two flat loops, nine cracks running from the impact point (twelve-point paths with random kinks, drawn as quads between
camera-facing diamonds), one long crack towards the attackers, six cracks round a second point with 36 rising rock strips on them, rising
chips (120-entry pool, frames 0x77-0x7F and 0x8B-0xA9), a screen flash at 0xA2; at 0xB2 the monsters go back and the screen fades in; it ends
at frame 0xC2 and reports "running" (3) from 0x87 to 0xB2. `z168` raises a ring above each Harpie (frame 0x78, at the middle of its
attachment points 0 and 1, which the start points at joints 0x3D and 0x57), joins the three with light bars (0x8C) and bolts (0x93), sends
bolts to their centre, gathers homing prisms there (0x97-0xB1) and from 0xD2 to 0x171 strikes the point mirrored in z with discs, kites,
bolts and beams; glows ride on every Harpie's two attachment points from 0x1D to 0x177; it ends at 0x1A2 and reports 3 from 0xD2 to 0x181.

Gemini Elf (`z171`, monsters 170 and 171) is the third user of the split-screen opening
(row 0x36A/0x36B of the id table) with its own copy of the picture body: on frame 0 the elf with model id 0x36A is drawn into the left half
and 0x36B into the right half (frame 0 of animation sets 3 and 4), copied to texture slot 3 (0x36A is Kachua, monster 170, and 0x36B
Lora, 171: their card numbers). Like z020's, the picture holds only monsters whose model id the module knows: started from other
monsters, nothing is drawn and each half shows only its coloured overlay of texture 0x3E (vertical cyan and violet bands). The setup keeps the slot, model id and
position of each elf and of the party member that is not in the first target mask, plus the attacker's side. The two halves of the picture
(texture 1 left and right, then the same corners again with the screen texture 0x3E tinted blue-cyan / purple) slide in from below and
above (0x500 a frame) over a grey full-screen fade; when both are in, the fade rises and falls (0x800 a frame) and the picture fades out
(0x600). On frame 0x1E the elves are put 8 units either side of their places (mirrored by the attacker's side), the third member is moved
800 units up out of view, both elves start animation set 3 and the model camera (set 3) of the first monster in the high half of the first
target mask word starts; every frame from frame 1
two scr80-like beams run, one per elf, from the middle of the elf's attachment points 0 and 1 to the targets' mean (the picture, grid,
model shells, sphere burst and target sparks are drawn only in the first elf's pass; 80 rising sparks per elf, white and yellow round the
first, white and cyan round the second; a disc and 32 orbiting streams per elf). The elves' beam parts start at frame 0x4B and reach stage 4
at 0xAD (second elf) and 0xC9 (first); debug level 1 is set from frame 0x23 to 0xB6; the main stage goes to 5 at 0xB7, 0xFFFE at 0xDE and
0xFFFF at 0xEF (the three models go back to their places, the model camera stops); done at 0x103. Original quirks: the per-elf strand
tables (+0x2A8/+0x3A8 of the work area) are filled by the start but nothing places, steps or draws them (the strand body was stripped; its
literals 1.8, 2816, 768 are still in the pool); the target sparks' second points (every odd spark draws a second, tinted square) are never
moved to the spark's origin, so those squares are drawn round the world origin; the frame-0x1E block tests `frame >= 0x1E && frame <= 0x1E`;
the grid growth `a500` advances once for each active elf (twice a frame); if a picture slot holds neither elf the picture body uses an
uninitialised camera.

Skull Knight's special (`z132`, monster 27) is a scr80-family beam (32 bands, 32 orbiting streams, disc
tables, model shells, the eight falling points, 128 trail points, the point light at the destination) plus two strand lines and a column
at the attacker. The beam runs from the source (followed while its stage is below 4) to the first-frame mean of the targets; after its
parts it aims two strand lines from the destination at attachment points of the targets (b1 and b2 with three or more targets, b0 and b1
with two, b0 moved 32 units either way along x with one) and places and draws 32 strands of 9 points on each (radius 12 times the sine of
the strand's phase plus 1.8 times its progress, height twice the line's length). The column (second work area) runs from frame 0: 16
orbiting streams round the line from the attacker's attachment point 1 to 0 and one strand line on the same pair (it computes two
identical lines and draws the first), ended at frame 0x6E with a 16-frame fade. The beam runs from frame 0x1E; its stage goes to 1, 4, 5 and
0xFFFF at frames 0x28, 0x3F, 0x55 and 0x96; done at frame 0xC8. Unlike the scr80 family's slip (3.7) the light here brightens from stage 5
and fades from 0xFFFF; the final `done == 2` test can never be true, as in that family. A stripped body left 176.0 and 0.0 in the pool.

Hane-Hane's special (`z121`, monster 75) and Enchanting Mermaid's (`z069`, monster 114; run 36, `include/effect/lib/fxtravel_vortex.h`) are the
vortex of `b078` (above, 3.7) made to travel: on the first frame the entry function stores the attachment points of every model of the
second target mask, and the vortex's centre walks along that chain of points (from target *k* to *k* + 1 by 0x200 per frame once frame
0x96 has passed, a second counter counting the targets reached), moved from the source towards the current point by the same
1 - cos(phase) curve. Stages: rings at frame 0x14, their spread at 0x32, the travel phase at 0x46, the walk at 0x96, closing at 0xDC and
0xF0; the effect ends at frame 300 at the latest. Both modules also start the ten-part effect of `fx_ten_init` right behind the vortex's
work area and never run it. `z121` (16 rings in the band, 13 points each; a ring set of 16 x 8 orbs, one of 10 x 8, 160 spark pairs)
draws its band a second time as a screen-copy quad over wobbled points (a heat-haze look). `z069` has 8 + 16 x 12 orb rings, 128 spark
pairs and adds a water surface: a 17 x 17 grid 768 units wide round the effect origin, two layers moved by sine waves (the second sampled
from the screen copy), faded in by 0x400 a frame. Original quirk: `z069`'s vortex never reports done (its fade sets the level to 0 and only
then tests whether the level is below 0), so the effect always runs to its 300-frame limit. Both updates copy the source point into the
work area twice, once only while the stage is below 0xFFFF and then always. Flame Swordsman's special (`z009`, monster 50;
`include/effect/lib/fxflame_swordsman.h`) has four particle sets: 12 x 20 flames thrown from points along the line between the attacker's attachment
points 0 and 1, each flying off at 1.5 times its distance to the targets' centre in its own direction; 16 x 10 flames growing row by row
out of that line in two layers; 80 sparks per target on a sphere round each target point, in two sets (the second fades over the last
quarter of its life instead of the second half). Stages at frames 0x1B, 0x1F, 0x36 and 0x5A; it ends when all four sets are over or at
frame 200.

Raimei and Raigeki (`z271`, skill cards 15 and 16) run Slifer's program (`z163`) without
the screen halo and with other sets: 32 orbiting streams of 7 points (texture window and colour 80 80 FF), 64 strands of 11 points (stripe
frequencies 10 and 20, amplitude 1792, colour 80 80 FF) and 12 discs (radius 10, disc 0 at the target point itself, the others 16 units
round it; a disc is drawn only while its progress is inside (0, 0x4000)); the ring and helix blocks of the work area are filled and stepped
but nothing draws them, and a set of 32 streams is stepped without a draw. Both beams of every target come down 150 units onto the target
point (the two branches of the beam loop are the same code). The effect function pushes the stages from the frame number: 4 (strands) at
once, 5 (orbiting streams, discs, "running") at frame 0xA, 0xFFFE at 0x1E and 0xFFFF at 0x28; the strands that have not started when the
effect starts to end jump to their end, and a strand that wraps sets its lap value to 1 (Slifer counts laps). The light is Slifer's (slot 3,
type 4, colour 20 40 FF).


Dark Magician's special (`z020`, monsters 24, 29 Magician of Black Chaos and 175 Dark Magician #2)
is a two-mage attack on the same "split screen" opening: its controller start walks the first target mask,
takes Dark Magician Girl (model id 0x306; model ids are card numbers, 4.2) as the first model and the first model with id 0x22 (Dark
Magician), 0x2D1 (Magician of Black Chaos) or 0x371 (Dark Magician #2) as the caster, and then takes
every monster index of the attacker's side that the mask did not name as a third model (the last such index wins). On the first frame the
two mages are drawn into the left (Dark Magician Girl) and right (the caster) half of the screen with their own cameras and copied into
texture slot 3 (each special of the three needs Dark Magician Girl on its side, `special.eff_val2` 34, so the module serves all three with one
fixed id and three caster ids); the halves then slide in, the left one from a screen height above and the right one from below (the
remaining slide falls by 0x500 a frame from 0x4000, so they are in place after 13 frames), a grey flash rises and falls (stages 1 and
2) and the picture fades (stage 3). At frame 30 the models are put on a stage: Dark Magician Girl 20 units to one side (the sign from her side),
the caster at x 0, the third model 800 units up out of sight; both mages start animation set 3, and the camera of the first monster of the
other side's group starts. Two beams then run from a point between Dark Magician Girl's attachment point 1 and the caster's hand (10 units
higher; it follows them until frame 0xB9) to the targets' mean point, with 80 hand sparks per beam (beam 0 from Dark Magician Girl's point 0,
beam 1 from the caster's), orbiting streams, two rings and a trail head that travels along the beam; beam stages 1 at frame 0xB9 and 4
at 0x136, the burst at the target at 0x145 (stage 5: a sphere of 32 rays, a screen-copy shell of 16 x 33 points, 96 sparks, eight model
shells; the effect counts as running), closing at 0x18A/0x19A (the models go back to their places and the model camera stops), done at
frame 0x1AC; the screen copy is on from frame 0x23 to 0x144 and the effect gives up after 0x1C2 frames. A point light (slot 3, type 4,
colour FF 20 FF) follows the trail head. Original quirks: the update counts the model shells that reached their end but ends the effect
only when its flag is 2 while it only ever sets it to 1, so the effect ends through the effect function's done frame; each of the 96
target sparks computes a second point and then overwrites it with the origin plus the first point after the origin was already added to
it (the second sprite sits at twice the origin offset); the picture capture keeps the model draw result in the picture's texture slot
(overwritten by the screen copy right after) and leaves the camera undefined for a caster id outside the three cases.

Aqua Madoor's special (`z042`, monsters 37, 116 Kairyu-Shin and 138 Octoberser; run 42) moves the camera: the start keeps the camera's
eye and interest, and every frame the eye is put at (60, 50, 147.4) looking at (-9.7, 30, 4.2), mirrored in z when the source stands on
the negative z side; the old camera comes back when the effect is over. A water surface (17 x 17 points over 1000 x 1200 units, two layers
moved by sine waves, the second drawn as a screen copy) and a sloping sheet of water (flat up to column 0, rising over columns 0..8 by up
to 100 units and curling back over the rest, its top edge falling as the effect runs; two layers like the water) rise from frame 0x1E
(stage 1), with sixteen drop rings of two sprites each on every row of the sheet. At frame 0x91 (stage 5) a wall of water covers the screen:
a 17 x 17 screen-copy grid on the screen plane whose edges wobble, drawn twice (blue tones), and 80 drops rising out of it; it fades in to
half (stage 6) and then fully (stage 7), and the effect counts as running meanwhile. Closing starts at frame 0xB4 (0xFFFF): the wall fades
as the closing level grows by 0x200 a frame and the effect is done when it reaches 0x8000; it gives up after 0x12C frames. Original quirk:
the sheet's first column takes the water colour and the water surface's first alpha (`galpha[0][0]`) for every row instead of a per-row
value.

### 4.5 Missions and start units

`MissionDef` (0x8E bytes: map/stage number, two `u16`s, `UnitSetup enemy[8]`) exists in three arrays of 22, 21 and 10 entries
(`0x80159118`, `0x80159D4C`, `0x8015A8F4`; pointer table `0x8018C380`; counts `u8[3]` at `0x8015AFFC`). The arrays are not one block:
the first ends exactly where the second starts (22 x 0x8E = 0xC34), but the second (21 x 0x8E = 0xBA6 bytes) is followed by two bytes of
padding, so the third starts at `0x8015A8F4`, not `0x8015A8F2`; a reader that takes the 53 missions as one array reads Joey's story two bytes
off. The game itself only reaches them through the pointer table. Raising a count alone (the `u8` at `0x8015AFFC` + story) reads past
its array: Yugi's mission 22 is Seto's first entry, Seto's 21 starts in the two padding bytes (Joey's first entry two bytes off), and
Joey's 10 is the debug duels at `0x8015AE80`; a longer story needs its array moved and its pointer changed. `UnitSetup` (0x11) holds a
marshal byte and type and three monsters (a byte, id, three skill ids). The header calls the per-monster byte `exp`, but it is
passed to the roster builder as a level. The player's start units are `UnitSetup[3][10]` at `0x8015B000`.

When armies are built (`mission_setup_enemy` for the enemy, `game_next_hero_setup` for a further hero), 30 levels are added per story already
cleared. That is how later playthroughs get harder.

The three `MissionDef` fields after `stage` drive the unit screen before a mission (`cmenu_preselect_units` in the card menu):

| Field | Getter | Meaning |
|---|---|---|
| `unk1` (u8) | `mission_get_deploy_max` | how many of the player's units may go (the "n/max" counter, `CardMenu.deploy_max`, when the menu is the player's own pre-mission screen) |
| `unk2` (u16) | `mission_get_allowed_mask` | the units that may be picked: bit n = the player's unit (formation) n; units without the bit are drawn dimmed and cannot be marked; `0xFFFF` = all (the retail data also has masks such as `0xFF75` with the high bits set) |
| `required` (u16) | `mission_get_required_mask` | the units that always go: preselected (their "GO" is drawn red), and their row in the unit menu is disabled so they cannot be taken off; the debug mission start (`scene.c`, cases 4 to 6) deploys exactly these units (all ten when the mask is 0 or the button with mask `0x20` is held) |

Unit records (`UnitSetup`, also the debug duels' `BattleSetup.foe`) use these values: a marshal byte of `0x39` or more leaves the slot
empty (the retail tables use 99 in the start units and 255 in the enemy armies; the readers only test `marshal < MARSHAL_COUNT`), and a
monster id of `0xFF` in an enemy unit is an empty place (`monster_def_get` and `roster_get` return NULL for it, so no stats are built).
Both "exp" bytes are levels: the marshal's goes to `marshal_init_level` (or `marshal_set_level`), each monster's to `roster_init_from_def`; the retail
levels are 1 to 99. The debug duels (`BattleSetup[2][10]` at `0x8015AE80`) are offered by `debug_duel_setup` for set 0 entries 0 to 6 and
set 1 entries 0 to 9; set 0's entries 7 to 9 are never reached.

### 4.6 Arenas, stages, time of day

`ArenaDef` (20 x 0x990 at `0x8015B230`) and `StageDef` (27 x 0x7A0 at `0x80167170`, then three empty `BlankStageDef`s; `StageTable`,
[scene_def.h](../include/game/scene_def.h)) share most of their content. Both hold 20 scenery placements (`ModelPlacement`, 0x1C
bytes: model id, position, rotation in degrees, flags, a joint mask per time of day; entry i goes to model slot `0x14 + i`) and three
environments (`SceneEnv`: fog and 8 lights of 0x38 bytes). Arenas also hold the battle camera: 10 x 3 eye positions for the first
cursor, two groups of 5, allowed-position masks and a maximum offset.

The three environments are the times of day: day, evening and night (`debug_var[7] % 3` in battles; on the map the clock keys of
07:00, 17:00 and 19:00, below, so environment 0 holds from 07:00 to 16:00, 1 from 17:00 to 18:00 and 2 from 19:00 to 05:00; older
notes called them morning, day and night). The headers call them
"stories", an old name. Arena i loads `Model/BATTLEii.MRG` (`BATTLE19` is empty), and stage i loads `Model/LOCALii.MRG` (`LOCAL27-29`
are empty), with model ids `5000 + 100 * stage + n`.

**The empty ids.** The code is sized for 20 arenas and 30 stages: `arena_def_get` accepts 0-19,
`stage_def_get` 0-29 (a stride of 0x7A0 from `stage_table`), `model_load_scene` builds `Model/BATTLE%02d.MRG` / `LOCAL%02d.MRG` from
the id, and `model_scene_load_done` cuts the archive with `g_arena_scene_offsets[20]` / `g_stage_scene_offsets[30]`. `BATTLE19`,
`LOCAL27-29` and their offset tables (`scene_offsets_battle19`, `_local27-29`: 21 zeros each) fill ids that have no scenery. Loading
one is harmless: `model_load_scene` empties the 20 scenery slots, reads the 0-byte file, and `model_scene_load_done` treats a read under
0x20 bytes as failed and only clears the slots' `loading` flags; with a real file the zero offsets would still give every model a
size of 0, and nothing would be parsed. Stages 27-29 are reachable only from the debug menu's LOCAL-MAP row (0..29; no mission
stage is above 22). Arena 19 is reachable from the debug PREVIEW and BATTLE rows. A map battle never picks it: its
arena comes from the grid cell under the engagement point (the grids of maps 000-024 hold 0-5, 10, 15, 16, 17 read as 3, and the wall id 0x63; the debug-only map025 holds 0, 1, 8, 10, 17, 32, 50, 64, 95, 96, 111, 115, 235), a base type (6-14) or opcode 33's arena byte (in the 56 retail scripts 0xFF, 10 or 14), so map battles reach arenas 0-16 only, and 17-19 come only from the God summons (17, 18) and the debug menu (19). The three `BlankStageDef` records are what
`stage_def_get(27..29)` lands on, but not at record starts. Id 27 is the start of `blank[0]`, 28 is `blank[1] + 0x50` and 29 is `blank[2] + 0xA0`.
The code reads them with the `StageDef` layout (0x1C-byte placements), so it never sees the blocks' own 0x18-byte placement shape, and a
whole id-29 record would end 0xF0 bytes into the monster table. No code reads the block by its own layout. Why the build kept 30 stage ids, and why
the blank block has a different shape, is not in the code (perhaps left from an older table format).

**What a map stage is made of**. A stage id selects, without any other table: its `StageDef` (placements,
lights, fog: `stage_def_get`), its row of base geometry (`map_stage_nodes[stage]`, 25 rows), its scenery archive `Model/LOCALnn.MRG`
cut by `g_stage_scene_offsets[stage]` (`model_load_scene`), its terrain `mapNNN_map_NNN.dat` and world file `MAPnnnW.DAT` (`hub_enter`,
`map_enter`), its minimap (record `stage` of `Texture/MINIMAP.MRG`, `asset_load(2, 0, stage)`) and its base texts (messages
`0x856 + 8 * stage + node` for the names, `0x90E + 8 * stage + node` for the descriptions). The music is not the stage's: the mission
script starts it (its sound opcode). The map gives the 20 scenery slots fixed jobs:

| Placement (slot) | Job on the map | Retail stages 0-22 |
|---|---|---|
| 0-8 (`0x14`-`0x1C`) | the ground and the scenery, shown where the placement puts it | one to eight pieces |
| 9 (`0x1D`) | the sky: scaled (2, 3, 2) instead of 2, its animation frame set from the clock (one frame per 2 game seconds from 05:00) and played only in the interactive modes | a sky in every stage (0x2AE40 bytes; 0x11040 in 16 and 17; stage 0's has a material animation) |
| 10-17 (`0x1E`-`0x25`) | the base models: `map_spawn_units` moves slot `0x1E + i` to base `i` and turns it by the node's heading; the placement's own position is not used | one model per base, and the model follows the node type: each of the ten types has exactly one piece size in all 23 stages (type 0 `0xB7E0` bytes, 1 `0xD0E0`, 2 `0x9360`, 3 `0x4D80`, 4 `0xE820`, 5 `0xC520`, 6 and 9 `0xB2A0`, 7 `0x19A0`, 8 `0xC00`), so every stage carries its own copy of the models its bases need |
| 18 (`0x26`) | nothing (only the scale loop) | empty in every stage |
| 19 (`0x27`) | the map's pointer (the white glove), moved to the pointer each frame | model id 8000 in every stage, a 0x14E20-byte piece in all 27 archives (each carries its own copy) |

The minimap is a TPL with one 90 x 90 CMPR image (a 96 x 96 block area, 0x1240 bytes), one pixel per terrain cell, pixel row = the
cell row in z and column = the cell in x; `asset_load` takes ids 0 to 0x16 only, the 23 records of `MINIMAP.MRG`, so stages 23 and up
have none. The text bank has names and descriptions for stages 0-22 (184 messages each): for stage 23 the name formula gives `0x90E`, the
first description, so the names of stages 23-26 land on the descriptions of stages 0-3 (and those of 27-29, the debug menu's
last rows, on stages 4-6). The description formula of stage 23 gives `0x9C6`: the seven facility descriptions (`0x9C6`-`0x9CC`), then
other text (`0x9CD`, and dialogue from `0x9CE` on), where the descriptions of stages 24 and up land too. A terrain or world
file that is not on the disc (stage 26) only fails its read: the buffer keeps what the previous read put there.

**Stages 23-26** (played with Yugi's first mission pointed at each): none is a playable map as it stands.
All four lack bases (rows 23 and 24 of `map_stage_nodes` hold eight unused slots; 25 and 26 have no row, `map_build_bases` reads past the
25-row table), a minimap and base texts, and their placements name more models than their archives hold (the offset tables give the
missing ones 0 bytes, so those slots stay empty):

| Stage | Archive (pieces with bytes) | Terrain | What it is |
|---|---|---|---|
| 23 | 10-16 and the pointer (19); placements 0, 1, 2, 4 name ground models the archive lacks | all water (id 2), height -10 everywhere | the seven base models of node types 0 to 6, in that order (the piece sizes above), all at the origin: a base-model gallery with no ground |
| 24 | 0 (0xD7080 bytes: a grass ground made from the terrain grid itself, 91 x 91 vertices drawn as quads, its heights the terrain's halved, -28.5 to 64 in model units), 1 (a sky) and 19; placements 10-16 name models it lacks | all road (id 0), heights -56.9 to 128.1 | a test field: a ground generated from its height grid, no bases |
| 25 | 0 (a flat brown ground), 1 (a starry sky) and 19 | `map025`'s grid (below), heights 0 | an unfinished map; its base row is past the table |
| 26 | only the pointer (19); placements 0-5 and 10-16 name models it lacks | none (no `map026_map_026.dat`, no `MAP026W.DAT`) | nothing but the pointer |

`battle_enter` maps arenas to terrain: 0 -> 0, 1 -> 3, 2 and 3 -> 5, 4 -> 2, 5 -> 4, 6-9 and 11-13 -> 6, 15 -> 2, 16 -> 1, and
10, 14 and 17-19 -> 7 (none). Terrain feeds the ability bonuses (4.2). Arenas `0x0E`, `0x11` and `0x12` are the God-summon arenas.
The terrain names are the game's own: the Adept ability descriptions (messages `0x805`-`0x80B`) say roads, fields, wastelands, the
forest, the mountains, water, and castles and towns for terrain 0-6 (4.2), so by the table above arena 0 is a road, 1 forest, 2 and 3
water, 4 and 15 wasteland, 5 mountains, 16 field, and 6-9 and 11-13 castles and towns. No message names an arena or a stage, and
the code gives them no other attribute beyond the tests listed next; what each place shows is in the tables below.

**Every place that tests an arena number** (all of `battle.c` and `map.c`). Besides `arena_def_get`
(the `ArenaDef`) and `model_load_scene` (`Model/BATTLE%02d.MRG` and its offset table), the battle tests the number in four places:
`battle_enter`'s terrain switch (above); `battle_build_arena`, which gives scenery slots `0x14` and `0x15` a colour blend per time of
day in the God-summon arenas 14, 17 and 18 (a second tint row for 18); `battle_cam_setup`, which gives those three arenas their own
camera centre and minimum distance (220, 220, 500) and starts the cursor on column 2 (3.6); and `battle_mon_cues`, which skips a sound
cue of mode 1 in arena 2 (the sea shore) and one of mode 2 everywhere else (modes 0 and 3 always play). `battle.c` also sets the arena
(the God summons switch it to 14, 17 or 18). The map tests a terrain cell's id (which is the arena of a battle fought on it) in three
more: the spark emitter under a unit (`map_fx_update`: 5, 2 and 3, 1), the rings held at height 0 over water (id 2:
`unit_rings_draw`, `pointer_ring_draw` and `map_draw_range_ring`), and the status windows (`map_status_update`,
`map_draw_unit_info`), which hand the raw cell id to `game_set_terrain` before they refresh a unit's stats (7.1). The wall id `0x63`
is tested by the movement code (`move_blocked`, `map_units_move`, the push step, `map_unit_leave_base`, `map_engage_step`). Nothing else reads an
arena or a cell id: the battle music comes from the story (`battle_bgm[story]`), and no saved byte holds one (the saved part of
`GameData` ends at `+0x114C`; `GameData.terrain` at `+0x2798` is not saved and holds an ability terrain 0-7). The scenery model ids
follow `100 * arena + piece` (arena 3's pieces are 300-319); arenas 17 and 18 reuse arena 14's ids 1400-1402 for their first three
pieces, so a switch between those arenas keeps the loaded pieces (`model_load_scene` reloads only when an id differs).

**What the places look like** (source level render: rendered from the disc's scenery with each record's
placements, lights and fog, the battle's way for arenas and the map's way for stages). The three environments look like this in the
renders: environment 0 is clear daylight under a blue sky, 1 a low orange sun with orange fog (the evening, the map's 17:00 clock key), 2 night under
a starry sky. Arenas:

| Arena | Look | Used by |
|---|---|---|
| 0 | open grassland with a worn dirt track, scattered trees and low hills on the horizon | open country (terrain 0, road) |
| 1 | a forest clearing of bare earth ringed by huge trunks, ferns and mossy rocks, misty | open country (forest) |
| 2 | a sea shore: a sandy beach with dunes behind and turquoise surf; one part of the sea shows a sunset strip only in the evening (the joint mask below) | open country (water) |
| 3 | a forest river crossed by a log bridge, a waterfall coming down a cliff at one side | open country (water; also the grids' cell id `0x11`) |
| 4 | desert dunes with a few boulders | open country (wasteland) |
| 5 | a rocky mountain ledge with cliffs and a rock arch, steep drop beyond | open country (mountains) |
| 6 | the paved rampart walk of a castle under its keep's wall, crenellations, gargoyle statues, forest below; torches and lit windows at night | bases of type 2 (BASE) |
| 7 | a cathedral interior: a red carpet between pews, stained-glass windows casting coloured light pools on a polished floor, an altar statue | bases of type 1 (CASTLE; the one base is the Temple of Ishtar's sacred grounds, stage 15) |
| 8 | a city plaza paved with a compass rose, a fountain, a statue, a clock tower and houses, forest around | bases of type 4 (CAPITAL, SYGH-VARTHS) |
| 9 | a cobbled town square of plastered half-timbered houses, crates and barrels | bases of type 5 (TOWN) |
| 10 | a computer world: circuit-board platforms over a hexagon grid, glowing screens | bases of type 8 and the open cells of the corridor maps 16, 17 |
| 11 | a dry grass plain with a wooden stockade and a watchtower | bases of type 3 (FORT) |
| 12 | a green meadow with a windmill, a fence and conifers | bases of type 6 (VILLAGE) |
| 13 | a castle's paved round court inside crenellated walls between brick towers | bases of type 0 (FORTRESS) |
| 14 | a cluster of blue crystals floating in a pink and white cloud sky | bases of type 7 and 9 and any other type; the enemy's God summon; scripts' arena byte 14 |
| 15 | cracked barren earth with dead trees in haze | open country (wasteland) |
| 16 | an open green field with low distant hills | open country (field) |
| 17 | like 14: a crystal mass in the pink cloud sky | God summon |
| 18 | crystal shards scattered through the pink cloud sky | God summon |
| 19 | nothing (no scenery, lights or fog); entering it hangs the game (1.5.1) | debug menu only |

The base arenas follow the base pictures (below): the stockade and watchtower of arena 11 are picture 3's, the windmill of arena 12 is
picture 6's, the computer world of arena 10 goes with picture 8's crystal, and arena 14's crystal cluster with picture 7's. Type 9's one
base (stage 22 node 1, a forest village with the village picture and model) fights in arena 14, the crystal sky, like the God summons.

The stages are game boards, not landscapes: one ground piece whose texture paints the terrain (grass, roads as tan paths, forests as dark
patches, mountains as rough relief, sea and lakes as water with beaches), set on a large plain with a sky, the base models placed on the
bases (slots 10-17 above) and the glove pointer. Themes from the renders and the stages' base descriptions (messages `0x90E + 8 * stage + node`):

| Stage | Look | Theme (base texts) |
|---|---|---|
| 0 | a coast: sea and beach on the left, a forest patch, rough hills, a looping road between four bases | VAXI Island's port city and timber and farming villages |
| 1 | grassland with two forest patches and a hill, a long winding road | farmland with watchtowers and slave detention centres |
| 2 | a brown plain cut by one road east to west, a forest band in the south, a rocky ridge north | the Central Way across VAXI, checkpoints and an old fort |
| 3 | grassland with a bare brown field, forests, sea on the right, a road around | TSUGHUT, the provincial capital, and its front castles |
| 4 | mostly sea with three islands and a coast in the south | the TSUGHUT coast: the strait town, pirate fort, fishing village |
| 5 | a river of pale sand between rough mountains, a forest valley | an old fort, an iron-mining town and a hunters' settlement in the woods |
| 6 | a brown plain between rocky ridges, bases scattered without roads | temple ruins of an unknown deity and four ancient watchtowers |
| 7 | grassland crossed by a paved road, branching dirt roads, a forest | ENNO Fortress and its adjunct castles west of the imperial capital |
| 8 | a valley: rough hills on both sides, a paved road along one side, two forests | a canyon with a river town |
| 9 | grassland ringed by mountains, a ring road around a central forest | MARYAH-DENN castle and trade cities on the plains |
| 10 | a scorched brown field with burnt patches, sea on the right, roads around | the destroyed TSUGHUT, a refugee camp |
| 11 | grassland with a paved road crossing, forest, rough ground in one corner | a military depot, river transport and the dark woods |
| 12 | a forest with brown clearings for the bases, no roads | the ruins of the ancient Magic Kingdom |
| 13 | a large grey lake in the middle, a road around it | NONNBER, the castle by the lake, and its adjunct castles |
| 14 | grassland with forests and a mountain, a paved road at the edge, roads between many bases | SYGH-VARTHS, the imperial capital, its fortresses and towns |
| 15 | a brown peninsula reaching into the sea, beaches, rough ground | the Temple of Ishtar and the Ishtar tribe's village |
| 16 | a maze of circuit-board corridors over a hexagon grid, no ground | inside a machine ("some kind of mechanism": terminal bus, memory banks) |
| 17 | circuit-board corridors in a cross with a purple-lit core at the centre | the CENTRAL-PROCESSOR-UNIT and its bridges |
| 18 | a forest with five brown clearings, no roads | a forest tribe's villages |
| 19 | a brown plain with rough mountains on two sides | the pioneers' frontier |
| 20 | a pale sandy riverbed between a forest valley and mountains | a northern castle and mountain villages |
| 21 | high mountains with a winding road between bases | Dragon Path and the ruins around Dragon Lair |
| 22 | the forest of stage 18 (the same scenery piece sizes, the same render, the same base names and texts) | the forest tribe's villages again, one of them type 9 |

**How a stage's ground is built** (read from the 23 `LOCALnn.MRG` archives and the terrain files, every
number below measured on the disc). The scenery pieces have fixed roles across the stages (placement numbers, 0-8 being "ground and
scenery" above):

| Piece | Role | Stages |
|---|---|---|
| 5 | **the ground**: one joint, one mesh (DObj), one PObj | all; on 16 and 17 a hand-built corridor model of 10 and 14 meshes instead |
| 6 | **the forests**: a canopy mesh raised over the forest cells and a skirt of tree trunks round its edge (two meshes, joint scale (1, 0.5, 1)) | the stages with forest cells (all but 6, 10, 15, 19, 21); on 16 and 17 corridor details |
| 1, 3 | **the sea**: two flat layers over the water cells, y = -0.1 and -0.2, translucent (`RENDER_XLU`, no z update), scrolling I8 or CMPR ripple textures repeated 20-21 times over the map, material animations of 14,400 frames (8 minutes at 30 Hz) | 0, 3, 4, 10, 13, 15 |
| 0 | the surf along the coast: flat at y = 0.05 over the shore's water cells, four textures, a 480-frame material animation | 0, 3, 4, 10, 13, 15 |
| 2, 4 | **a river**: two flat strips at y = -1 along the river, grey I8 ripples (piece 2 added on top, piece 4 the water body with its banks faded by a mask), scrolling material animations of 480 and 14,400 frames | 7, 8, 11, 13, 14 (13 also has a lake in 1 and 3, down to y = -98) |
| 7 | stone walls (masonry textures, mirrored repeat, mipmapped) | 3, 7, 14 |
| 8 | bridges (one to three joints of 256 x 128 and 128 x 128 CMPR) | 7, 11, 13, 14 |
| 9 | the sky (4.6 above) | all |

Positions are in model units; the map draws every scenery slot at scale 2, so a ground spanning -720..720 covers the world's
-1440..1440.

*The mesh.* The ground is the terrain's own grid: vertex (row r, column c) at x = -720 + 16c, z = -720 + 16r, y = h[r][c] / 2, where h is
the terrain file's height at that grid point (the heights are world units, so the drawn ground lies exactly where `map_terrain_at`
puts the units). Every land cell is one quad (a few triangles where the modeller cut one); the grid vertices are
within 0.01 of h / 2 everywhere (most are exact floats). Exceptions: stages 18 and 22 (the ground's heights are -1.5 to 3 off: the forest
map's terrain was flattened to steps of 3 after the ground was made) and the far row of stages 0 and 15 (1.0 off). Water cells (id 2)
have no ground on the sea stages; instead the coast gets extra polygons whose outer vertices are moved off the grid into the water and
sunk to about y = -0.1 (156 to 1,312 polygons a stage), which rounds the shoreline. On stage 13 the lake's cells keep their ground (a
lake-bed square). A river's cells are not id 2 at all: they hold ids 3 or 17 (arena 3, the forest river) and the ground under them is
grass, which the river layers cover. Normals are per vertex.

*The material.* `RENDER_DIFFUSE | RENDER_CONSTANT | RENDER_TEX0 | RENDER_TEX1 | RENDER_ALPHA_MAT` (0x2035; stages 6, 7, 9, 14, 18, 19,
22 use 0x34, without the constant and the material alpha), ambient 0x808080, diffuse 0xB3B3B3, so the ground is lit by the stage's
lights. Both textures have the flags `0x30010`: `TEX_LIGHTMAP_DIFFUSE | TEX_COLORMAP_BLEND`. TEX0 (blending 1.0) is a **1024 x 512
CMPR tile atlas**, 8 x 4 squares of 128 x 128; TEX1 (blending 0.5) is a **256 x 256 CMPR painted overview** of the whole map. With
`COLORMAP_BLEND` each stage computes lerp(previous, texture, blending), so the diffuse colour is 0.5 x tile + 0.5 x overview, then lit.
TEX1 carries a TEV description, but its `active` word is 0, so HSD ignores it (`tobj.c`: the description is used only with
`TOBJ_TEVREG_ACTIVE_COLOR_TEV`). Both have wrap clamp, no mipmaps.

*TEX1, the overview.* Its UVs are planar: u = (x + 720) / 1440, v = (720 - z) / 1440 at every vertex; the TObj's scale (1, -1) and
translation (0, 1) give the sampled t = 1 - v = (z + 720) / 1440, so the image's rows run north to south like the minimap (row = z,
column = x), one pixel a 5.6 world units. It is hand-painted: the tile colours blurred, forests as dark green patches (darker than their
ground square), rocky ground roughened, the sea painted as the beach's sand, and each base's footprint as a black spot. Two stages share
one (18 and 22).

*TEX0, the tiles.* Each quad shows one atlas square, inset by about a texel (the insets differ per stage: 0.5 / 1.5 texels on stages 1,
2, 3 and 10; 1.33 / 1.67 on 0, 7, 11, 13 and 14; the other stages mix several), turned by one of four rotations (the square's top-left
corner at the cell's south-west, south-east, north-east or north-west corner; never mirrored, except on stage 20, whose ground is stage
5's mirrored). The square is decided by the materials of the cell's four **corners**, and those follow from the terrain ids:

1. Each terrain id is a material (its plain square): road 0 -> square 8 (dirt), field 16 -> 9 (grass), wasteland 4 -> 10 (sand), mountain 5
   -> 25 (rock), id 15 -> 27 (red-brown earth; dirt 8 on the forest stages 12, 18, 22), forest 1 -> 31 (forest floor). Forest cells always
   show their forest square in the base rotation (no transitions); for their neighbours' corners a forest cell counts as field (as
   mountain or road on stages without field). Water cells are not counted (stages 0 and 4: counted as wasteland, the beach).
2. A grid vertex takes the material most of its (up to four) cells have.
3. A tie between two materials goes to the one higher in the stage's priority (a total order on every stage; for example stage 0:
   mountain > field > road, field > wasteland; stage 5: mountain > id 15 > wasteland > field > road; field always beats road, rock always
   beats field).
4. The cell shows the square whose corners hold those four materials, turned to fit. The atlas has, for each pair of materials that meet
   on the stage, three transition squares: one corner of the other material (convex), two corners (an edge), three corners (concave).
   A cell whose corners are all its own material shows the plain square.

Checked on every grid vertex of the 21 textured stages: the rule gives the material the tiles show at 99.5 to 99.99% of the vertices
(stage 3: 6,767 of 6,778). Rebuilding stage 3's ground from its terrain with these rules gives the disc's square and rotation on 98.4%
of its 7,372 cells (1.0% are plain squares the modeller turned another way, 0.6% hand edits), the disc's UVs on every matching cell and
its heights exactly. Plain squares are not always in the base rotation: stage 14's eastern part is turned 90 degrees, stage 18 and 22
show a pattern of turned squares. A diagonal tie (two materials in a chessboard) never occurs in the retail terrains.

*The atlases* follow one slot plan: 8 road, 9 field, 10 wasteland, 25 mountain, 27 id 15, 31 forest, 7 water (stage 0); transitions in
threes (0, 1, 2 road and field; 5, 13, 21 wasteland and field; 17, 18, 24 field and mountain; 3, 11, 16; 4, 19, 26; 20, 28, 29 for the
other pairs a stage needs); some slots stay black. Each stage has its own set, painted for its materials; identical sets: 5 and 20; 6
and 19; 7, 8, 11, 13 and 14; 12, 18 and 22.

*The forest piece.* Its canopy is a mesh over the forest cells at about h / 2 + 7 to 9 model units (14 to 18 world units above the
ground), cut along the forest's outline, textured with a grass-like canopy repeated 30 x 30 and a second texture 4 x 4 over the map
(planar UVs); round the outline runs a skirt of vertical quads 2 model units high with a 128 x 64 strip of trunks. Four quads at the
map's corners (y = -12) set its bounds.

*The water's colour and motion.* Each water layer colours itself: its material's diffuse colour lit by the stage's lights, with its
ripple textures on top. A river's ripples are grey I8 textures over diffuse 0x4C6666 and 0x404033, so the retail rivers are grey-brown
(the minimap paints them grey-brown too, stage 7's river cells (111, 105, 95), and the overview paints their beds grey-brown). The sea is
blue-green because piece 3's ripples are CMPR colour textures; nothing lies under it. All the water moves only by its material animations, which
scroll the textures: the river's piece 2 every 480 frames (TEX0 translation 0.3 to 0.8 on both axes, TEX1 0 to 1 on v), piece 4 and the
sea every 14,400 frames (8 minutes), the surf every 480; the scenery slot plays them one frame a tick, looped.

*The shapes of rivers, coasts and forests* (measured on the disc). The water and forest meshes are modelled smooth over the
cell grid:
* A river strip follows a smooth centre line with one cross-section about every cell (13 to 19 model units), each square to the
  centre line (most within 10 degrees), not along a grid row; it is centred on the river cells (within 2.5 to 4 units) and narrower than
  them (0.82 x twice the distance from the centre to the nearest non-river cell: stage 7's strip is 3.6 cells wide over cells 4.5 wide).
  At a fork (stages 8, 11) the arms end in sections whose bank lines meet at shared vertices, and a few triangles close the gap.
  Piece 4's ripple UVs are planar: u 0 to 1 over the river's x extent, v = (z + 720) / 1440.
* A coast has a smooth shoreline that touches the land cells' outer corners and bridges the notches (0 to 0.9 cells off their edge,
  median about 0.5); it matches the contour of the land cells blurred by one cell at the level 0.3 within a tenth of a cell. The ground
  runs past the land cells to that shoreline at y = 0 and on to a line one cell further out at y = -0.1; the sea's grid begins exactly
  there (its inner edge cut along that line); the surf is a strip three quads across from the shoreline to three cells out (1.3 cells a
  quad on stage 4), one quad every 18 to 19 units along. The surf's alpha mask makes its lighter teal (diffuse 0x738C80) transparent on
  the shoreline, strongest one cell out and gone at three: that, not the sea, is why the water is lighter near the coast and darker
  further out (the sea layers are uniform: flat normals, no vertex colours; piece 3's third texture has blending 0 and changes nothing).
* The forest canopy's outline lies slightly inside the forest cells: the contour of the forest cells blurred by one cell at the level
  0.55 to 0.6, within 0.11 to 0.2 cells. Retail terrains ring forests with field: only 64 of 18,500 forest cells touch another material.

*Beaches and bridges* (measured on the disc):
* A beach is **wasteland cells (id 4)** along the coast, shown with the wasteland's sand square and its transitions into field (or into
  id 15 where a stage has no field); on stages 0, 3, 4, 10 and 15 every id-4 cell lies within 5 cells of the water. So a beach plays as
  wasteland: battles there are fought in arena 4 with the wasteland terrain, and units walk it like any open cell. The minimap paints it
  pale sand (stage 3: (178, 169, 137); field (71, 72, 46)). The band covers 92 to 100% of the coastal cells on stages 0, 3 and 10 (76% on
  15), about two thirds of the cells two cells in and a fifth at three; walked inland it is 1 to 5 cells deep, most often 2 or 3, with a
  wandering inner edge. Stage 4 has only a one-cell band on half its coast (its sandy look elsewhere comes from the tile rule counting water
  as wasteland), and stage 13's lake has no beach.
* A bridge (piece 8) is one joint with two meshes, the deck and its sides, the same model on every stage (stage 14's piece is one bridge;
  7 and 11 hold two, 13 three): 90.2 x 50 model units, so 180 x 100 world units at the map's scale, its deck 0.83 model units above the
  joint and its posts 1.5 below. Every retail bridge crosses its river square, standing at the banks' height; stage 11's second is turned
  90 degrees and stretched 1.25 along its length, stage 13's are modelled 1.0 to 1.5 long. The river strip (pieces 2 and 4) runs on under
  it. The cells under a bridge are id 17, a band three cells wide across the river, and each id-17 component is exactly one bridge; the
  roads end at the band. Since `map_terrain_at` reads 17 as 3, a bridge cell is a river cell for every rule (arena 3, the river's minimap
  colour), and since `move_blocked` stops units only on the wall id, units cross a river anywhere: a bridge is only a look.

*Bases on the ground.* A base's `y` in `map_stage_nodes` is the terrain's height (world units) at the base's cell, so its model stands on
the ground (stage 3: base 2 at 76.64 on its hill, the other five at 0); the map does not look the height up itself, so a base moved
elsewhere floats or sinks unless its `y` follows.

**Where the arena comes from**. The map hands the battle its arena as debug variable 3 (`map_update` copies
`MapScene.battle_arena`, an arena number, not a terrain kind). The terrain-id grid of `mapNNN_map_NNN.dat`
stores arena numbers directly: an engagement in the open (two units meeting, a script engagement) takes the id of the cell under the
engagement point (`map_terrain_at`, which reports cell id `0x11` as arena 3; a script's own arena byte, opcode 33's `b11`, overrides
it). The retail grids hold ids 0-5, 10, 15, 16 and 17 (plus `0x63`, the wall cell of the corridor maps 016 and 017, whose open cells are
all 10; `map025` holds other ids too, see "`map025`'s grid" below). Id 2 is water also for the map: the unit and pointer rings are held at height 0 over it
(`unit_rings_draw`, `pointer_ring_draw`). An engagement at a base takes the arena from the base's node type (`map_unit_arrive`, and
`map_base_arena` for a script engagement at a base, opcode 34):
type 0 -> arena 13, 1 -> 7, 2 -> 6, 3 -> 11, 4 -> 8, 5 -> 9, 6 -> 12, 8 -> 10, anything else -> 14. The stage node table
(`map_stage_nodes`) uses types 0-9: 8 for every base of stages 16 and 17 (the corridor maps; their battles are all in arena 10),
7 and 9 once each (stage 17 node 0, stage 22 node 1, both arena 14, the arena the enemy's God summon also uses). So arenas 6-9 and
11-13, all "castles and towns", are the base arenas, the battle arenas 0-5, 15 and 16 are the open country, 10 the corridors,
17 and 18 only the God summons, and 19 is empty. The eight base type names of the text bank (FORT, BASE, CASTLE, FORTRESS, VILLAGE,
TOWN, CAPITAL, TERMINAL, `0x5AC`-`0x5B3`) are read by no code; which name belongs to which type is settled from the base pictures
below.

**What the code does with a base's node type** (every reader of `MapNode.type` in `map.c`). The base windows
(`map_draw_base_status` and `map_draw_base_list`) show the base's own name (message `0x856 + 8 * stage + node`; the description
`0x90E + 8 * stage + node` only once the window has opened in full: `stat_prog` 0x14D draws the COMMENT heading and 0x1B8 the text,
which the bases tab of the unit list reaches with Y), the attitude
(`0x5B4 + attitude`) and a row of icon `0x3B`: `4 - type` icons for types 0-3, `7 - type` for types 4-6, none for 7-9. No message
formula in the game code uses the type (the map windows' other formulas are `0x552 + skill`, `0x58F + k`, `0x594 + slot`), and no
literal or script id reaches `0x5AC`-`0x5B3` (the unused-message list in 4.7), so the type names are dead text. The type also picks the base picture
(image `type` of image group 6, `asset_get_image(6, type, 0)`, in the status window, the side icon and the unit list; the facility
pictures follow at `0xA + facility`), row 2 of the button plates (`map_draw_hud`: message `0x73` for types 0-3, `0x78` for 4-9, on a
base the player does not own or a selected base), the defence tier ("Terrain 6" below) and the arena:

| Type | Bases (stage table) | Icons | Defence tier | Arena |
|---|---|---|---|---|
| 0 | 16 | 4 | -20 initiative, +500 ATK/DEF | 13 |
| 1 | 1 (stage 15 node 0) | 3 | -10, +400 | 7 |
| 2 | 16 | 2 | -5, +200 | 6 |
| 3 | 25 | 1 | +100 | 11 |
| 4 | 1 (stage 14 node 4) | 3 | -5, +200 | 8 |
| 5 | 18 | 2 | none | 9 |
| 6 | 28 | 1 | none | 12 |
| 7 | 1 (stage 17 node 0) | 0 | none (tiers 5-7) | 14 |
| 8 | 11 (all of stages 16, 17) | 0 | none (clamped to 7) | 10 |
| 9 | 1 (stage 22 node 1) | 0 | none (clamped to 7) | 14 |

The code groups the types as 0-3 and 4-6 (two icon formulas, the `< 4` help rows) and 7-9; the names group the same way, four
military (FORT, BASE, CASTLE, FORTRESS), three towns (VILLAGE, TOWN, CAPITAL) and TERMINAL. That 4 + 3 + 1 split, with the icon
count falling as the type rises (where the town names rise from VILLAGE to CAPITAL), suggests type 0 FORTRESS, 1 CASTLE, 2 BASE,
3 FORT, 4 CAPITAL, 5 TOWN, 6 VILLAGE and TERMINAL for 7, 8 or 9. (`map_build_bases` also indexes
`map_stage_nodes[stage]` without a bound, so a stage above 24 would read past the 25-stage table.)

**The base pictures confirm it** (native render of the source). `Texture/BASE.MRG` (image group 6, the
`asset_archive_names` entry 6) holds 18 images of 128 x 96: 0-9 the base pictures by node type, 10-17 the facility pictures (portraits
and scenes). Each base picture is a render of the base model, and it agrees with the base names and descriptions of the bases that have
that type and with the type's arena:

| Type | Picture | Its bases' texts | Arena | Name | Confidence |
|---|---|---|---|---|---|
| 0 | a large walled fortress with many towers and battlements | ENNO Fortress and its adjunct castles, the SYGH-VARTHS fortresses, gates and turrets, the main castles, the provincial capital TSUGHUT | 13, castle court between towers | FORTRESS | high |
| 1 | a white castle with blue spires (one base: the Temple of Ishtar's sacred grounds) | "sacred grounds of the Imperial Order" | 7, cathedral | CASTLE | medium (by the order and the tier) |
| 2 | a grey stone keep with conical turrets | castles, checkpoints, military bases, old forts | 6, castle rampart | BASE | medium (by the order and the tier; six of its sixteen texts say "castle") |
| 3 | a wooden stockade and a watchtower | watchtowers, lookout posts, ruined forts | 11, stockade and watchtower | FORT | high |
| 4 | a walled city around a great castle (one base: SYGH-VARTHS) | "the capital of the empire" | 8, city plaza | CAPITAL | high |
| 5 | a walled town | towns, trade cities, post stations | 9, town square | TOWN | high |
| 6 | a village on a green hill with a windmill | villages, settlements, ruins, camps | 12, windmill meadow | VILLAGE | high |
| 7 | three blue crystals around a green one (one base: CENTRAL-PROCESSOR-UNIT) | "some kind of mechanism" | 14, crystal sky | none of its own (the machine core; at most TERMINAL, shared with 8) | medium |
| 8 | one blue crystal | TERMINAL-BUS, MEMORY-BANK-A1 ... "some kind of mechanism" | 10, computer world | TERMINAL | high |
| 9 | the same picture as 6, pixel for pixel (one base: a forest village of stage 22) | "a small forest tribe" | 14 | VILLAGE (a second village type) | high for the look |

So the names run in the text bank in the reverse order of the types within each group: FORT .. FORTRESS are types 3 .. 0, VILLAGE ..
CAPITAL are types 6 .. 4, and TERMINAL is type 8 (the computer maze's bases). Types 7 and 9 have no name of their own: 7 is the
computer maze's core and 9 a village with type 6's picture and model (their pieces have the same size) that fights in arena 14 and
gives no defence tier. Types 1 and 2 are the weakest link: the pictures do not say which is CASTLE and which BASE, and the order is
taken from the other groups.

**`map025`'s grid** (read the way `map_terrain_at` reads it: 90 x 90 bytes at `+0x8164`). Its 91 x 91 heights are all
0.0 and its id grid is not a map: it is columns of constant ids (cells per id: 0 5,902; 1 252; 8 251; 10 164; 17 90; 32 415;
50 90; 64 252; 95 253; 96 88; 111 163; 115 90; 235 90), each about two to four cells wide, with a diagonal step between neighbours,
like data copied in at the wrong width. Nothing in the code treats these values specially: `map_terrain_at` returns the byte as it
is (only `0x11` is changed, to 3), and the map hands it over as debug variable 3 unchanged (`dbg_var_set` checks only the variable
index). Ids 0, 1, 8 and 10 are real arenas (road, forest, the type-4 base arena, the corridor arena), 17 becomes arena 3, and 32, 50,
64, 95, 96, 111, 115 and 235 are not arenas: the battle's terrain switch (`battle_enter`) gives them terrain 7 (none), but
`arena_def_get` returns NULL for ids of 20 or more and `battle_build_arena` reads the placements through it without a check, and
there is no `BATTLE20.MRG` or higher on the disc, so a battle on such a cell could not set up its arena. Stage 25 is used by no
mission (no mission stage is above 22), so the retail game never reads this grid.

**Terrain 6, the base defence bonus.** Terrain 6 is the only kind with a bonus of its own besides the Adept abilities: `stats_compute`
then adds the base bonus of `GameData.terrain_bonus` (`game_set_terrain_bonus`: bits 0-3 a tier, clamped to 7, bit 4 a side, bit 5 a
Barricade flag) to the monsters of that side only. Tier 0: -20 initiative, +500 ATK and DEF; 1: -10, +400; 2: -5, +200; 3: +100 ATK and
DEF; 4: -5, +200; 5-7 nothing; with the Barricade flag another +500 ATK and DEF. `map_unit_arrive` sets it when a unit attacks a
garrisoned enemy base: tier = the base's node type, side = the base's owner (the defenders), Barricade = facility 3 in either slot of
the base. So the defenders of a base of type 0 get the largest bonus, and a Barricade adds +500 to any of them; type 5 and 6 bases give
no tier bonus. `map_status_update` sets it the same way for the garrison base of the selected unit (with that unit's side) so that the
status window's stats include it; `game_data_init`, the debug set-ups (`scene.c`) and the card menu (`cmenu_load_assets`) set tier 7 (none).

**How the readers use the records.** The battle (`battle.c`, the arena set-up before `battle_setup_models`) and the map (`map_stage_setup`,
`map_env_unpack`, `map_lights_init`) read the same layout differently:

- Placement flags in a battle, for time of day t (0 to 2): `flags_e` bit `2t + 1` shows the object, bit `2t + 2` shows it in one
  battle of ten (`HSD_Rand`); the fog flag (`model_set_fog`) of time t is bit `6 + t` of the halfword `flags_e << 8 | flags_f` (so
  `flags_f` bits 6, 7 and `flags_e` bit 0), the shadow-pass flag (`model_set_shadow_pass`) is `flags_f` bit `3 + t`. Model slots 0 to 19 (the
  battle's other models) then get the fog flag set to whether any placement takes fog and the user flag (`model_set_user_flag`) to whether
  any casts shadows. `joint_mask[t]` is a culling mask of the model's first 32 PObjs (`model_set_pobj_mask`), 0 = no mask. The map reads only
  the time-0 bits (`flags_e` bit 1 shown, `flags_f` bit 6 fog, bit 3 shadow, `joint_mask[0]`) and never hides an object
  over time; a placement whose bit 1 is clear is never drawn on the map (stage 3's placement 7, its long wall, model 5307, has
  `flags_e = 0x01`).
  The original source declared the two flag bytes as one `u16` of bit-fields (MSB first: 7 visibility bits, 3 fog bits, 3 shadow bits,
  3 unused) and the light `flags` byte as a 4-bit type above 4 option bits: `battle_build_arena` reads the fog bits with one `lhz` and
  reloads the light byte for the type (console-only views in `scene_def.h`).
- Lights in a battle: all eight, the type from the high nibble of `flags` (light.h types 0 to 6), creator flags from the low bits
  (bit 0 -> `LOBJ_DIFFUSE`, 1 -> `LOBJ_SPECULAR`, 2 -> `LOBJ_ALPHA`, 3 -> the shadow map `0x8000`). `desc` is read as the record of that
  type: 3 `HSD_LightPointDesc` {ref_br, ref_dist, dist_func}, 5 `HSD_LightSpotDesc` {cutoff, spot_func, ref_br, ref_dist, dist_func},
  4 and 6 `HSD_LightAttn` {a0, a1, a2, k0, k1, k2}. The retail arenas' 480 lights are 303 empty, 57 ambient, 55 infinite, 59 point,
  2 point with attenuation and 4 spot lights (all `0x51`, cutoff 90); no type 6.
- Lights on the map: only lights 0, 1 and 2 of each environment, always created as ambient, infinite and point (`light_set_ambient`,
  `light_set_infinite`, `light_set_point`; the type nibble and the shadow bit are not read), light 2's `desc` as an `HSD_LightPointDesc`;
  slots 4 to 7 are removed (slot 3 is left as it was). The three environments become clock keys that start at 07:00, 17:00 and
  19:00 and blend into the next one during the last 1, 1 and 2 hours (the time triples `{7, 1, 17}`, `{17, 1, 19}`, `{19, 2, 7}` in
  `map_env_unpack`): light colour and position and the point light's `ref_br` and `ref_dist` step linearly; of the fog, `map_fog_update`
  sets and steps only the colour (RGB, the alpha is not used) and the end distance, not the type and the start.
- Fog types (`fog_set`): 0 none, 1 -> `GX_FOG_PERSP_LIN`, 2 exp, 3 exp2, 4 reverse exp, 5 reverse exp2; a type of 6 or more is
  refused and leaves the previous fog in place.
- Joint masks (`joint_mask[t]`, the PObjs hidden at time of day t): only one placement of all 20 arenas and 27 stages has one, arena 2's
  piece 1 (model 201): `0xB` by day and at night (PObjs 0, 1 and 3 hidden) and `0x4` in the evening (PObj 2 hidden): the sunset strip on
  the sea is shown only in the evening. `model_draw` sets both cull flags (`0xC000`) on the masked PObjs for the draw and copies the file's flags
  back afterwards (`model_set_cull_flags(slot, NULL, 0)`, from the copy `model_pobj_restore_cull` made at load); the PObjs are counted by
  `model_for_each_pobj` from the first model set's root joint, DObjs and their PObjs in order, children depth first, not below an
  instance joint, at most 256.
- Every arena has scenery at all three times of day (the placements of arenas 4, 5 and 7 to 10 show their ground and buildings by
  day too). Arena 19 has none: its table entry places nothing and has no lights or fog, and `Model/BATTLE19.MRG` is empty.

**Draw order of a battle.** The battle's 3D pass (`scene.c`, the battle case before `model_blob_shadow`) queues the scenery slots
0x14 to 0x27 unsorted (`model_draw_request_default(slot, 0)`, flag `0x20000`, priority -1: the ordering table's last bucket) and then the
monster slots 0 to 0x13 sorted by the view depth of their bounds' centre times 4 (`model_draw_queue`). `gfx_replay_ot` draws the buckets
from the last to the first and `gfx_submit_at` puts each prim at the head of its bucket, so the scenery is drawn first and in the reverse
order it was queued (slot 0x27 first, slot 0x14, the first placement, last), and the monsters after it from the farthest to the nearest.
Each model is drawn whole (`model_draw`: `HSD_JObjDispAll` with the opaque and then the translucent mask). Several scenery pieces have
see-through parts that write depth where they are clear (arena 6's torch glows, model 601: a vertex-coloured disc with alpha 0x80 in the
middle and 0 at the rim, blended source alpha / inverse source alpha with depth writes on, plus an additive flame quad; its window glows,
600; arena 4's dust, arena 7's coloured light pools and floor reflections, arena 8's light shaft): they rely on the walls and the ground,
placed after them, being drawn before them.

**Model id 10000 is not a model**. The scenery loop of the 3D pass (`scene_draw_3d`, after the scene's own draw, so in
every scene with scenery) queues a slot whose model id is `0x2710` (10000) not as a model but as twelve textured quads: three fixed
rectangles of about 124 x 78 units (x -124 to -363, y 36 to 114, at a distance of 124 to 363 from the centre), each turned by 0, 90,
180 and 270 degrees about the vertical axis, colour 0x80 grey, with the main texture slot (`prim_set_main_tex(..., 0)`). The only
placement that holds the id is arena 10's placement 2 (the computer world; its flags are 0, so the slot is never shown as a model and
its archive piece is empty): these are that arena's screens. Any other scenery slot that held id 10000 would be drawn the same way.

### 4.7 Text ids

The 4,791 messages (format in 2.6) are packed by formula in adjacent blocks:

| Text | Message id |
|---|---|
| monster name | `id + 0xB7` (`0xB7..0x171`) |
| marshal names | `0x172 + marshal` |
| ability names | `id * 3 + i + 0x321` |
| Battle Art (`battle_art`) name / description | `id + 0x1AB` / `id + 0x690` |
| special attack (`special`) name / description | `id + 0x266` / `id + 0x747` |
| ability descriptions | `kind + 0x7FE` |
| marshal ability name / description | `0x29 + ability` / `0x814 + ability` |
| facility names (kinds 1-7) | `0x593 + kind` (Anti-Air Cannon, Anti-Ground Cannon, Barricade, Healer, Watch Tower, Trade Union, Supply Unit) |
| skill card names | `0x552 + id` |
| command menu labels | `0x35..0x40` |
| map menu rows (TEAM COMMAND .. HEALING) | `0x58F + k`, k 0-4 |
| base attitude (SUBJUGATED .. REBELLIOUS) | `0x5B4 + MapNode.attitude` (script node byte 1, values 0-5) |
| skill card descriptions | `0x819 + id` |
| mission titles | `0x658 + mission` (Yugi), `0x66F + mission` (Seto), `0x685 + mission` (Joey) |
| town names / descriptions | `0x856 + stage * 8 + node` / `0x90E + stage * 8 + node` (stages 0-22) |
| facility descriptions | `0x9C6 + slot` |

Each story's block of mission titles has one message more than the story has missions: a blank one (a single space) at the ending's
index (`0x66E`, `0x684`, `0x68F`), which the hub never shows (the ending skips the title, 3.2); the next block starts right after it
(Seto's titles after Yugi's, the Battle Art descriptions `0x690` after Joey's), so the formula reaches another text from index
count + 1 on. `text_get_message` does not check its id: an id of 4,791 or more (a mission script's message ids are plain u16 values,
3.3) reads past the start table.

(The map's unit info and its tool tips show `0x1AB` with icon `0x36` while `battle_art.req_level` is reached and `0x266` with icon `0x35`
while `special.req_level` is reached, `map.c`.)

There is no per-monster flavour text. The blocks are laid out for ids `0..0xB6`, so ids `0xB7..0xBA` would read the next block.
For ids `0xBB..0xFE` the six formulas land in six ranges that do not overlap (names `0x172..0x1B5`, special 1 `0x266..0x2A9`, special 2
`0x321..0x364`, abilities `0x552..0x61D`, descriptions `0x74B..0x78E` and `0x802..0x845`), all of them other texts of the retail bank (marshal
names, other monsters' texts, skill names): a formula's value and the id together tell which text of which monster a call site means.

**Unused messages** (a scan of the source; every formula above, every integer literal of the
text-handling game units, the mission scripts' dialogue and win/lose ids and the talk lines of every cut-scene counted as reachable,
so the list is a lower bound): 228 of the 4,791 messages can never be shown.

- 128 are town name and description placeholders (`LM<stage>-ID<node>` and `LM<stage>\nID<node>`) for nodes that no mission on that
  stage defines; four real town descriptions belong to such nodes too (stage 12 nodes 5-7, ruins of the Magic Kingdom; stage 16 node 7).
- 27 interface texts: the base type names FORT .. TERMINAL (`0x5AC-0x5B3`, no formula reads them), SUPPLY and EXCHANGE (`0x59B`,
  `0x59C`, one past the facility names), a printf form of the shop question (`0x59E`; the game builds it from `0x59F`/`0x5A0`/`0x5A1`),
  "Received ** G!" and its two pieces (`0x5BC-0x5BE`), two map popups (`0x5C3` tame stray monsters, `0x5C4` shelling), four blank
  credit lines and the heading BATTLE PROGRAMMING (`0x5D8-0x5DB`, `0x5E9`; the credits cut-scenes skip them), FORMAT FAILED, the
  free-space note and DELETE FAILED of the memory card (`0x640`, `0x642`, `0x657`), PROPERTY (`0xA5`), and the ability descriptions of
  kinds 5 and 6 (`0x803`, `0x804`: no monster has those ability kinds).
- 69 dialogue lines, most of them between lines of missions and cut-scenes that use their neighbours, for example in mission 1 (`0xA75-0xA77`, volunteers),
  Yugi 11 (`0xC2C-0xC2F`, the briefing about Tea at AIR-SHRINE), Yugi 16 (`0xCC5-0xCD9`, a Dark Magician scene), Seto 17 and 18
  (`0x10B8-0x10BE`, `0x10FA-0x10FD`, face-offs), and three runs of battle shouts that sit between cut-scene lines: `0xDC3-0xDCD`
  (Dark Magician freed from the Mask of Darkness, between cut-scenes 15 and 16), `0x1189-0x1192` (between 31 and 32) and
  `0x12AF-0x12B6` (after Joey 11's last line), plus `0x117C` "DUMMY". They look like cut or rewritten script parts.

### 4.8 Fixed-size limits

Many counts are baked into the code and data, so adding content (a monster, an arena, a script) means changing whatever holds the
count.

| Limit | Value |
|---|---|
| monsters in the table / roster | 187 / 177 (`CardMenu.stats[0xB1]` and `list` are written unbounded) |
| monster ids | one byte in formations, army slots, rankings, unit tables, the card-menu list, the asset registry key and script opcodes 36 and 41 (`docs/new-monsters.md` 12 lists every such place) |
| card numbers (the model key) | 0..9,998, 9,999 = none (`model_load` releases the slot for `model_id >= 0x270F`); the 188 retail numbers are distinct, the largest 892 |
| monster model records | `index << 19` computed in an `s32` (`model_load`): records 0..4,095 |
| card-menu monster grid | 3 columns, 4 visible rows; first visible row `grid_top` is a byte; L/R move 4 rows per repeat; the cell number is `MonsterDef.book_order` (a byte) |
| save file | 3 blocks: the game checks for 0x6000 free bytes (`save.c`), and its image buffer in the arena (1.6) cannot take more |
| model per monster | `0x80000` bytes (the largest model uses 98.8 percent); 40 model slots |
| text bank | 4,791 messages (fixed-size start table) in 0x57940 bytes of codes, which the retail text fills exactly (2.6) |
| map | 3 x 8 units, 8 bases, 0x400 script commands, 16 flags |
| battle | 2 x 3 monsters, 18 damage popups, 6-entry turn queue |
| army slots / formations per side; skill cards carried / equipped; ranking | 8 / 10; 512 / 3; 5 |
| effect modules in memory / running effects | 16 / 4 |
| lights / camera stack / timed camera moves | 8 / 4 / 8 |
| event scripts | 51 ids plus script -1, 0x60D0 command bytes (4 free), 16 windows, 10 pictures, 10 models, call depth 4, 0x1D0000 bytes of scene arena per script; with the tables moved (3.4): 255 scripts (one-byte script number) and 64 KB of commands (16-bit offsets) |
| sound | 64 voices, 8 groups, 6 streams, 32 queued events, 256 cue slots, 192-entry bank table (189 used) |
| asset registry | kinds 0-8, sub ids 0..0xFE |
| stories / missions | 3 stories (`STORY_COUNT`; per-story tables and `switch`es in `card_data.c`, `hub.c`, `map.c`, `title.c`, `save.c`, `battle.c`, 3.2); 22, 21, 10 missions and the ending (`mission_counts`, and the hub's own constants, 3.2); 20 hub location icons |

---

## 5. File formats

### 5.1 The disc

The disc image is 1,459,978,240 bytes. It has 179 files under `files/` plus the boot data (`apploader.img`, `bi2.bin`, `boot.bin`,
`fst.bin`, `main.dol`), and everything is read by path through the DVD API.

| Path | Count | What |
|---|---|---|
| `y01..y11.lsc`, `Y12..Y23.lsc`, `S01..S22.lsc`, `J01..J11.lsc` | 56 | mission scripts (3.3); the game asks for lowercase names (`y%02d.lsc`, `s%02d.lsc`, `j%02d.lsc`) |
| `map000_map_000.dat`..`map025_...` | 26 | terrain: 91 x 91 `f32` heights (row stride 0x16C), 90 x 90 `u8` terrain ids at `+0x8164`, 24 zero bytes; 0xA120 bytes |
| `MAP000W.DAT`..`MAP025W.DAT` | 26 | 103 `Vec` (1,236 bytes), identical in all files; loaded with every mission (`hub_enter`, and `map_enter` on the debug path and when the map reloads after a battle) into the buffer `map_get_world_file` (0x600 bytes before the mission script), which no code reads |
| `Model/MONSTER.MRG` | 1 | 187 HSD archives of `0x80000` bytes (98,041,856), record = card-number table index |
| `Model/SCENE.MRG` | 1 | 24 event-script models, cut by the offset table `evt_scene_mrg_offsets` |
| `Model/BATTLE00..19.MRG`, `LOCAL00..29.MRG` | 50 | 1 to 16 scenery archives per file (390 in all), cut by 21-word offset tables in the DOL (room for 20); `BATTLE19`, `LOCAL27-29` are 0 bytes |
| `texture/*.MRG` | 7 | TPL archives (5.2) |
| `effect/B_MODULE.MRG`, `Z_MODULE.MRG` | 2 | REL modules (3.7) |
| `sd_intr/SECTL.MRG`, `grp.pac`, `system.grp`; `sd_strm/str.pac` | 4 | sound (6.2; `system.grp` is read by nothing) |
| `Movie/fka_opmv.thp`, `fka_trial.thp` | 2 | THP movies |
| `icon/card_y.bin`, `card_s.bin`, `card_j.bin` | 3 | memory-card banner and icons, 16,384 bytes (RGB5A3 as the card stores them) |
| `opening.bnr` | 1 | GameCube menu banner, read by nothing |

MRG archives have no header or table of contents; the game knows the layout. `MONSTER.MRG`, `PICTURE.MRG` and the module archives use
a fixed stride (`0x80000`, `0x1240`, `0x8000`). The scenery, `SCENE`, `SYSTEM`, `EVENT` and `EFFECT` archives are cut by offset
tables in `main.dol`'s `.data`. `SECTL.MRG` is 248 slots of 0x100 bytes.

Layout of the retail image: `main.dol` at 0x1E000, the FST at 0x1AA200 (0x1130 bytes, also its maximum size). The files
are packed at the **end** of the disc in FST order, each on an 8-byte boundary and back to back, except that the 52 map files
(`MAPnnnW.DAT` and `mapnnn_map_nnn.dat`) each start on a 0x8000-byte boundary (gaps of 24,288 and 31,532 bytes before them, and one of
12,080 before `Model/BATTLE00.MRG`); the last file ends 16 bytes before the end of the image; between the FST and the first file (`effect/B_MODULE.MRG` at 0x342F72F0) about 870 MB hold filler, not data. 165 of
the 187 `MONSTER.MRG` records are zero after the archive; the other 22 carry a `0x30` byte every 1 KB there (filler of the packing
tool; the loader clamps the read to the archive's size word and never looks past it).

### 5.1.1 The monster model archives

What the archives look like inside (from writing them back): cutting an archive at every pointer target and public symbol
and writing the pieces back in order with a relocation table rebuilt in ascending offset order and a string table of the public names
(`scene_data`) reproduces all 601 model archives of the disc (187 monsters, 24 scenes, 390 scenery pieces) byte for byte, so the
original tool wrote the tables that way. In arena 8 piece 3 (the shape-animated forest) pointers lead into the middle of a PObj's vertex descriptor list, so such a list is not always one separate object. Monster geometry: positions, normals and UVs are `GX_F32` arrays indexed by 16 bits, and one set of arrays is
shared by every PObj of the model (Blue-Eyes: one position, one normal and one UV array for 41 PObjs; `TEX0` and `TEX2` of a material
read the same UV array). Display lists use quads (`0x80`) and triangle strips (`0x98`) with vertex format 0. Skinned monsters keep all
their DObjs on the skeleton root (`JOBJ_SKELETON_ROOT`; Blue-Eyes' joint 2, flags `0x00050186`, its ancestors `JOBJ_ROOT_OPA` only) as
envelope PObjs of up to ten envelopes; a vertex's `TEX0MTXIDX` is `30 + PNMTXIDX` (`GX_TEXMTX0 + 3 * slot`, the matrix
`SetupEnvelopeModelMtx` loads for normal-projection texture layers). PObj flags are `0xA002` for envelope PObjs culled at the back: bits
0 and 1 copy the cull bits 14 and 15 (`model_pobj_restore_cull` restores the cull flags from them after a PObj mask was applied). Rigid monsters
(Robotic Knight: 46 joints, 55 DObjs) have no skeleton root and hang each piece on its joint. Textures can share texel data between
image descriptors (the title Obelisk, 0xB8: one 768x384 texel block behind seven descriptors), and non-power-of-two sizes occur on
clamped layers. The game can hide parts of a model with a 256-bit mask over its PObjs in visiting order (`model_set_cull_flags`, masks from
battle placements in `battle.c`, event scripts and `scene.c`), so PObj order is part of a model's contract with the game.

### 5.1.2 The PAL release (`GYFPA4`)

The PAL `main.dol` is a rebuild of the same source with the same compilers. Its `.text` (948,576 bytes against 938,304, same start)
holds 2,429 of the USA build's 2,719 `.text` functions identical apart from relocated fields, and 186 more that differ only in offsets
into a pooled data block that moved. The 104 that really differ are all game code (map.c 17, card_menu.c 14, scene.c 13, ui.c 11,
hud.c 8, battle.c, save.c and text.c 6 each, title.c and event.c 5 each, card_data.c 4, asset_path.c and sys_init.c 2 each, hub.c,
model.c and dvd_file.c 1 each): text drawn by message id where the USA build formats strings, and the language support. The SDK, HSD,
MSL, TRK, runtime and sound driver code is unchanged. All 233 effect modules have byte-identical sections; only their module ids are
5 higher (z069: 0x15 in USA, 0x1A in PAL).

What else changed:

- Five languages (`eng`, `fra`, `ger`, `ita`, `spa`). The system images `icon`, `build`, `title` and `demo` come once per language
  (`Texture/0_system/icon_eng.tpl` and so on), so `asset_load`'s system case has 23 sub ids instead of 7 and the `SYSTEM.MRG` offset
  table 24 words instead of 8.
- The monster record (`MonsterDef`) is 0x3E bytes instead of 0x3A: 4 bytes come before the model size, which `monster_get_size`
  reads at 0x18, 0x1A and 0x1C (USA: 0x14, 0x16, 0x18).
- `game_arena_reserve` reserves 0xDD8000 bytes instead of 0xD38000.
- The title's zoom-in logo (`title_draw_hud`, `TITLE_ALPHA_ZOOM`) has one layer: image 7 (the copy that slides in from the right) is
  not drawn, and image 6 is drawn at 320, 243 with the height `110 * e` and a width of `e` times a per-language width from a table
  indexed by the current language (the PAL title draw helpers differ too).

### 5.2 HSD archives and TPL textures

HSD archives are described in 2.2. A TPL starts with the magic `0x0020AF30`. It has a `TplPalette` (12 bytes: magic, count,
descriptor-table offset), `TplDescriptor` (8: image and palette offsets), `TplImage` (0x24: size, GX format, data offset, wrap,
filters, LOD) and `TplClut` (0xC). The offsets become pointers when `tpl_unpack` relocates a loaded TPL in place; texels and
palettes are GameCube-native.

The texture archives are `SYSTEM.MRG` (7 members: icon, loc_eff, worldmap, build, loading, title, demo), `MINIMAP.MRG` (23 x 0x1240, the minimaps of stages 0-22: 90 x 90 CMPR, one pixel per terrain cell, 4.6),
`PICTURE.MRG` (188 x 0x1240, 96 x 96 CMPR; entries 0xB1-0xBA are all zero, entry 0xBB is a question-mark placeholder picture), `GENERAL.MRG` (57) and `BASE.MRG` (18) at 0x1840 each, `EVENT.MRG` (9)
and `EFFECT.MRG` (1).

Three `SYSTEM.MRG` pictures are never drawn. `title.tpl` (member 5) has 19 images, and the title code
(`title_draw_image`, `title_draw_blend_image`) draws 0-12, 13-15, 16 and 17; image 18, a 150 x 76 CMPR logo of the Japanese edition (遊戯王デュエルモンスターズ8
破滅の大邪神, "Yu-Gi-Oh! Duel Monsters 8: Reshef of Destruction"), is used by nothing (the other system lookups in the battle, the card
menu and the cut-scenes use subs 0, 1, 2, 3 and 6). `loading.tpl` (member 4: a 240 x 64 purple speech bubble, a 640 x 298 round mascot with
a red rim, top hat and white gloves, a 64 x 128 green arrow) is never loaded at all: `asset_load(0, sub)` is called for subs 0, 1, 2, 3, 5
and 6 only, cut-scenes load only `kind=system slot=2`, and "loading" exists in `main.dol` only as the loose-file path at `0x800E9060`.
`loc_eff.tpl` (member 1) image 3, a 224 x 64 "ステージクリア / Stage Clear" banner, is skipped: the sub-1 lookups use images 0-2 and 4-7.

The asset registry ([asset_path.c](../src/game/asset_path.c), `0x801B7478`) lists 0x8C-byte entries keyed `(kind 0..8, sub 0..0xFE)`:
0 system, 1 picture, 2 minimap, 3 event, 4 effect, 5 general, 6 base, 8 the font. A load-mode word `{2, 0}` at `asset_load_mode`
selects archive reads (2, retail) or a loose-file layout for development (0: `sys%03d`, `m%03d.dat`, `stage%04d.dat`, ...).

### 5.3 THP movies and byte order

THP 1.0 starts with a 0x30-byte header (version, buffer sizes, fps as `f32`, frame count, offsets), a component table, the video
info (size) and the audio info (channels, frequency, samples). Frames follow, each starting with the next frame's size, the
previous size and one size per component. The opening movie is 640 x 480, 1,024 frames, 21,558,552 bytes.

Scripts, terrain and movie headers are big-endian, and the event-script player reads its bytes one at a time.

---

## 6. Sound driver

### 6.1 Structure

The Konami driver ([src/sound/](../src/sound/), [include/sound/](../include/sound/)) keeps all state in one 0x32A28-byte object at
`0x80251760` (pointer `g_sd`, `0x801D1704`). The object holds:

- 6 stream banks and 8 group banks (0x6020 bytes each, one loaded sound bank each);
- 64 voices (0x40 bytes: AX voice, flags, owner, volumes, fades);
- 6 streams (0xEC bytes: a pair of mono voices for stereo, an ARAM ring of two pieces, three volume fades, a pitch ramp);
- 8 group records, 6 pending stream requests and a 32-entry event queue;
- two volumes, the output mode and the reverb (`AXFXReverbStd`).

The driver runs from the AX frame callback (every 5 ms = 160 samples at 32 kHz; `sd_ax_callback` -> `sd_update_voices`) and from the game's
per-frame poll. Samples live in ARAM and move by ARQ requests, and DVD reads land in main memory first. The driver never frees a
voice to the SDK. Finished voices are parked at priority 1 and stolen first, so the pool fills to 64 and stays there.

### 6.2 Sound files

`sd_intr/grp.pac` (60,596,544 bytes) starts with a 0x300-byte header of 192 `u32` bank offsets, of which 189 are used: bank 0 holds
the six music layers of group 7 (`0x8700-0x8705`), `1..0xBB` are monster id + 1 and `0xBC` is the common bank of group 0 (interface, skill-card cues, cut-scene sounds and 30 Japanese voice clips; 79 sounds). Banks `0xB8-0xBB` (monsters
`0xB7-0xBA`) have no sounds, and header slots `0xBD-0xBF` are 0. The banks follow, each with a 0x6020-byte header (size, sound count,
256 `SndSound` entries of 0x60 bytes) plus ADPCM data for ARAM.

`sd_strm/str.pac` (171,233,472 bytes) starts with a 0x160-byte header of stream offsets, followed by the streams (music and
jingles), each with a 0xE0-byte header (two sound entries). `SECTL.MRG` (0xF800 bytes) holds the cue slots (6.4). `sd_intr/system.grp`
(3,299,456 bytes) is one bank in the same layout (64 sounds) that `main.dol` never names (no string, no path built from parts):
another version of the common bank `0xBC` (that it is the older one is probable, from the quieter and partly longer masters below,
but nothing on the disc dates it). 26 of its sounds are byte-identical to grp.pac sounds, all of them sounds of
the common bank (sys 27, 28, 62 and 63 = common 27, 28, 63 and 64, which also sit in monster banks); sounds 2 and 20 are other
masters of grp.pac sounds (waveform cross-correlation 0.983 with common sound 2 and 0.965 with monster bank `0x7F` sound 2); and its 22 kHz voice clips (32-61) are
quieter masters (probably earlier ones) of bank `0xBC`'s voice block (33-62, 6.6): they line up one to one and in order; 17 have the same length, 13 are longer
(by 2 to about 45 percent).

What the code reads. The driver opens only two files, both by `sd_path_entry`: `/sd_intr/grp.pac`
(`sd_read_pack_headers`, `sd_group_load_bank`) and `/sd_strm/str.pac` (`sd_read_pack_headers`, script commands 2 and 6). At start
it reads their headers into `sd_grp_header` (0x300 bytes, `u32` offsets indexed by bank) and `sd_str_header` (0x160 bytes, `u32`
offsets indexed by stream entry, read through `sd_str_header[key]` by the script runner). A bank load (`sd_group_load_bank` queues
`{group, sd_grp_header[bank]}` in a 16-entry ring; `sd_bank_loader_step` runs it) reads the 0x6020-byte bank header at that offset
into the group's `SndGroupBank`. Its first word is the byte count of the sample data that follows the header. The loader then reads the data
in pieces of at most 0x40000 bytes through the DVD buffer (`sd_dvd_buf + 0x40040`) and sends each piece by ARQ to the group's ARAM
region. While it loads, the bank's sound `count` is held at 0 and restored at the end, so `sd_group_has_bank` (and `snd_group_loaded`)
report the bank only once all of it is in ARAM. The game itself reads one more sound file: `snd_load_cues` reads the cue slots
from `sd_intr/SECTL.MRG` (load modes 1 and 2, retail) or from loose files `sd_intr/m%03d.bin`, `item%03d.bin`, `etc%03d.bin` (mode 0,
the development layout; `snd_cue_stems`). No code path builds `system.grp`: it is neither opened nor reachable through a bank number,
because banks are only offsets inside grp.pac. Why the disc still carries this other version of the common bank is not in the code.

### 6.3 Sound ids

`snd_play(id)` ([sound_if.c](../src/game/sound_if.c)) dispatches on `id & 0xF000`:

| Ids | Meaning |
|---|---|
| `0x1nnn`, `0x2nnn` (`nnn <= 0x44`) | run sound event script `nnn` (both ranges, `sd_command`) (music and jingles streamed from `str.pac`; `0x1001` title jingle; see below for what the scripts do). The range picks the volume class of the started streams: `sd_command` passes `nnn | 0x90000` or `nnn | 0xA0000` and `sd_script_run` keeps `(id & 0x70000) | 0x80000`, so `0x1nnn` streams follow master volume B (`SND_VF_VOL_B`, like the `0x8nbb` music layers) and `0x2nnn` streams volume A (like the `0x9nbb` sounds). No game code constant uses `0x2nnn` |
| `0x9nbb` | sound `bb` of group `n`'s bank, volume A (UI sounds `0x9000-0x9020` in group 0, `0x9021` is voice clip 33: `0x9000` set, `0x9001` cancel, `0x9002` decide, `0x9003` page, `0x9004` scroll (a list by a page of rows, a sliding panel), `0x9005` done, `0x9006` cursor, `0x9007` reward (level-up, base prize), `0x9009` battle start (battle intro, map engage), `0x900A` error, `0x9010` fuse; the `SE_*` names in `include/game/sound_if.h`) |
| `0x8nbb` | the same with volume B (looping music layers `0x8700-0x8705` in group 7: `0x8700`/`0x8701` the result-by-score jingle, `0x8702`/`0x8703` the loss jingle, `0x8704`/`0x8705` the win fanfare; `BGM_RESULT_*`, `BGM_LOSS_*`, `BGM_WIN_*`) |
| `0xFnnn` | timed random sequences (stepped every 16 frames) |
| `0x3000`, `0x5000`, `0xA000` | ignored: `sd_command` has a `case` label of its own for each that returns 0, which is what its `default` does for `0x0nnn`, `0x4nnn`, `0x6nnn`, `0x7nnn` and `0xBnnn-0xEnnn` too. No game code passes such an id, and `sd_sound_fade` only fades ids from `0x8000` up. The labels look like command kinds reserved, or left empty, in this build of the driver; what they were for is not in the code |

`snd_fade(id, time, volume, flags)` fades a sound (flag `0x8000` stops it at the end). Group 0 holds the common bank `0xBC`,
group 7 the music layers, and groups 1-6 the six battle monsters (bank = monster id + 1, `battle_mon_load_sounds`). Two master volumes plus a
mono/stereo switch live in the driver and the save. The event scripts are `-1`-terminated lists of `s32` words (pointer table of
69 lists and a 0 at `0x8018E118`, `sd_event_scripts`). The runner's jump table has 35 entries because it spans the values -1 to 33,
but only 11 values are commands (table below). The runner (`sd_script_run`, through `sd_script_run_ok`) receives the sound id as a
`u16` and stores it as the id of every stream request it queues (`sd_stream_request`, `SndStreamReq.id`); the dispatcher passes the whole
command word, so only its low 16 bits survive.

The ids the game code plays have `BGM_*` names in `include/game/sound_if.h` (from the scripts below and the call sites). What the scripts of `0x10nn` do (`sd_event_scripts`, [sd_init.cpp](../src/sound/sd_init.cpp); commands: 1 voice mask, 2 and 6
start the `str.pac` stream of header entry `key` on stream voice `slot` with fade, delay and volumes, 4 ramp then pause, 5 resume
then ramp (all commands in the table below),
16 fade a mask, `type` 3 = then stop, 32 and 33 set voice volumes). Single tracks are a stereo pair of header entries (2n, 2n + 1) on
voices 4 and 5: `0x1001`-`0x1008` entries 2-17, `0x1034`/`0x1035` 18-21, `0x1040`, `0x1042`, `0x1043` 22-27, `0x1016`, `0x1018`,
`0x1019` 44-49, `0x1020`, `0x1022` 54-57, `0x1029`, `0x102B` 62-65, `0x102E`-`0x1033` 70-81, `0x103F` 82-83. The map themes run four
voices 0-3 at once (a day pair and a night pair, entries 28-31, 32-35, 50-53, 58-61) and the day and night ids of one map (`0x100E`/`0x100F`,
`0x1010`/`0x1011`, `0x101A`/`0x101B`, `0x1023`/`0x1024`) start the same four streams and differ only in the command-32 mask that
picks the audible pair; `0x1012`-`0x1015` add a pair (36-43) over entries 0-1. `0x1036`-`0x1039`, `0x103B`, `0x103C`, `0x103E` start
nothing: they fade the music voices out and stop them (mask 48 = voices 4-5, mask 15 = the map voices; `0x1037`, which opcode 39
plays on a won mission, fades the map music over 2 s), `0x103A` and `0x1041` are volume ramps, `0x1044` ramps and then stops the map voices (see below), `0x103D` replays the title
pair through command 6, and `0x1009`, `0x100A`, `0x100C`, `0x100D` only ramp or fade (`0x1009` fades the map voices 0-3 out over
1 s and pauses them, `0x100A` resumes them and fades them back in over 2 s; `0x100C`/`0x100D` cross-fade voices 0-1 and 2-3); `0x100B`, `0x1017`, `0x101C`-`0x101F`, `0x1021`,
`0x1025`-`0x1028`, `0x102A`, `0x102C`, `0x102D` are the empty list.

**Script commands** (`sd_script_run`, [sd_stream.cpp](../src/sound/sd_stream.cpp)). Each command is a word followed by
its operands (all `s32`). Masks select streams 0-5 (bit i = stream i; -1 = every stream that plays). Times are in ms (5 ms per
step, minimum 5). Volumes are 0-127. Each stream has three fade slots whose levels multiply (`sd_owner_volume`).

| Word | Operands | What it does | Used by the retail scripts |
|---|---|---|---|
| 1 | mask | sets the mask the following starts store as their stream group (it starts at 0: the first start of 2 or 6 then sets it to `1 << stream`, and the later starts of the same script keep that mask) | yes |
| 2 | key, stream, fade, delay, in_time, in_vol | queues the start of `str.pac` header entry `key` on stream `stream` (`sd_stream_request`, request kind `0x40000000`): fade != -1 first fades the stream's current sound out over `fade` and stops it; delay != 0 stops the stream group after `delay` ms (`snd_stream_timers`); fade slot 0 rises from 0 to `in_vol` over `in_time`; slots 1 and 2 start at the levels command 32 set (127 by default; the request fields `SndStreamReq.stop_delay`, `fade_in_time`, `fade_in_volume`, `volume1`, `volume2`). If the stream already holds `key` and nothing is queued, it does not restart: a fade-out in progress is turned back into a fade-in, otherwise `delay` becomes the stop timer (delay 0: the group stops) | yes |
| 6 | the same | the same with request kind `0x80000000`: on the same `key` it does nothing only when the stream also already carries this sound id, otherwise it restarts (`0x103D` replays the title pair this way) | yes |
| 4 | 16, mask, slot, time, vol | volume ramp of fade slot `slot`, then the streams pause (`0x4000`, `sd_streams_pause_script`) | yes (`0x1009`) |
| 4 | 17, mask, time, pitch | pitch ramp, then pause (`0x40000`) | no |
| 5 | 16 or 17, then as 4 | first resumes the mask's streams that a script paused (mask -1: all of them), then the same ramps without the pause (`0x1000` / `0x10000`) | 16 only (`0x100A`, `0x103A`, `0x1041`, `0x1044`) |
| 7 | mask | stops the streams (`sd_streams_stop`) | no |
| 16 | mask, slot, time, vol, type | volume ramp of fade slot `slot`; type 2 or 8 plain (`0x1000`), 3 then stop (`0x2000`), 4 then pause (`0x4000`) | yes (types 3 and 8) |
| 17 | mask, time, pitch, type | pitch ramp to `pitch` (clamped `0x200..0x17700`), the same types (`0x10000`, `0x20000`, `0x40000`) | no |
| 32 | mask, which, vol | sets start level 1 (`which` 1) or 2 (`which` 2) of the mask's streams for the starts that follow (the day/night switch of the map themes) | yes (`which` 2) |
| 33 | mask, slot, vol | sets fade slot `slot` of the playing streams at once (`sd_streams_set_volume`) | no |
| -1 | none | end of the list | yes |

Any other word does nothing and consumes no operands (the `switch` has no `default`). A bad sub-command of 4 or 5, or a bad
`type`, makes the runner return 0. With a bad sub-command no ramp starts and the runner goes on reading at the sub-command's
operands as commands; with a bad `type`, 16 and 17 still start the ramp, with no end action.

### 6.4 Cue tables (sounds that follow animations)

`SECTL.MRG` holds 248 cue slots: monsters `0..0xBA`, then 61 item (skill card) slots, cards 0-60. 23 item slots hold no cues (all
`0xFF`: cards 0, 2, 3, 4, 6, 8, 9, 25, 26, 31, 34, 35, 44, 48, 50 and 53-60), and neither do monster slots `0xB7-0xBA`. Each slot has 64 four-byte
`SndCue`s: `type` (4 bits; the monster slots use 1 and 3, the item slots 0 and 3 (86 cues of type 0, 3 of type 3); `0xF` ends the list), `mode` (2 bits: 1/2 restrict the cue to one value of a battle
flag), `anim` (10 bits, a tick of the attack effect, below) and `sound` (`0x9000 | index in the actor's bank`). While an attack
effect runs, battle and cut-scene code walk the actor's slot and play the cues for that tick (`battle_skill_cues`, `battle_mon_cues`,
`evt_run_cues`). The value compared with `anim` is the running effect slot's tick count (`effect_slot_age`), so a cue is a sound at a given tick of the
attack effect. The battle (`battle_mon_cues`) plays a monster's slot with triggers 1 (basic attack) and 3 (special attack) into its group
(1-6, bank `MON_ART(id) + 1`), and a skill card's slot (`0xBB + card`, `battle_skill_cues`) with any type into group 0 (bank `0xBC`). The
cut-scene player (`evt_run_cues`) plays the slot of a running kind-0 module (`m->id`) with any type, into group `arg + 1`: the God
summon cut-scenes use slots `0xB1-0xB3` this way (4.4). Item cue sounds are `0x903F-0x904E`. The game's cue store has room
for 256 slots (`SndIfState.cues`): `snd_load_cues` kind 2 (`etc`, 8 slots, `0xF8-0xFF`) lies past the end of `SECTL.MRG` (248 slots,
read whole by kind 3 in the retail load modes), and no code loads kind 2, so those slots stay empty.

### 6.5 Samples and streams

The AX formats are ADPCM (0), PCM16 (10) and PCM8 (25). Each `SndSound` has a sample rate, loop flag, start/loop/end nibble
addresses, 16 ADPCM coefficients, predictor/scale and history, priority, volume, pan (0 left .. `0x80` right) and surround.

Streams play out of an ARAM ring of two 256 KiB pieces that the driver refills. A stream plays on a stream-type voice
(`pb.type` 1): at each wrap the DSP (as Dolphin emulates it) keeps its own previous samples and takes only the first block's predictor/scale from the
voice's loop context, and the driver hands that context over one wrap late (zero at the first wrap), which causes the click
described in 7.1. The title jingle is a looping pair of mono streams (left voice mixer L `0x7F00`/R `0x100`,
right the reverse; str.pac entries 2/3, 55.6 s long, not about 31 s as noted before), with a fade over 2-3 s. The console's real sample rate is
32,028 Hz.

Details: [sound-splits.md](sound-splits.md), [driver_state.h](../include/sound/driver_state.h), [driver.h](../include/sound/driver.h), [game-structs.md](game-structs.md) 4.14.

### 6.6 What the game plays, and unused sounds

Every way to a sound: `snd_play`/`snd_fade` constants in the game code (no effect module calls the sound interface),
the battle music choice (`battle_start_music`: `battle_bgm[story][enemy is army slot 0]` = `0x1016`/`0x1019`, `0x1020`/`0x1022`,
`0x1029`/`0x102B`; boss marshals `0x1031`-`0x1033`; `0x1018` for units without a marshal; `0x103F` in challenge mode), mission
scripts (opcode 64), cut-scenes (opcodes 13, 14), the cue slots of the monsters that can fight (start units, mission enemy armies,
script squads and gifts, the combination and fusion results and the Gods' second forms: all of `0..0xB0` and `0xB4-0xB6`), the skill
cards' cue slots and the God summon cut-scenes' slots, and the sound event scripts (`0x10nn`, only streams). The timed sequences
(`0xFnnn`) hold no entries and nothing plays one. `snd_play(0x44)` in `scene_exit` for scene 6 (the map scene's exit, 0x8009C1D8, after `map_exit`) has kind 0 and
plays nothing (probably meant `0x1044`, which nothing else plays: in one call it resumes voices 0-3, starts a 14 s ramp to 127 on fade
slot 1 and a 50 ms fade-to-stop on fade slot 0, so it would cut the map music). The debug menu's SE&BGM row can play any id.

What exists but nothing reaches (`docs/labels.toml` marks them `unused`; `tools/sound_extract.py` decodes them):

- grp.pac: 35 of 1,043 sounds (87 s): 29 of the common bank (`12`, `17` (a copy of the used `18`), and 27 of the 30 voice clips
  `33-62` at 22,050 Hz: the game plays only `33`, `43` and `58`, as the reward of the map scene's button code (3.5) in Yugi's, Seto's or Joey's story; `34-42`, `44-57` and
  `59-62` lie between them; who speaks in each clip (Japanese speech) is not confirmed: the story a used clip plays for does not
  prove the speaker, and the unused ones may be other characters), one sound of the cut-scene Slifer bank `0xB3` (index 2, 0 samples), and five
  monster sounds no cue names (bank `0x05` sound 4, `0x14` 4, `0x3D` 2, `0x5B` 6, `0x6F` 3).
- `system.grp`: all 64 sounds (170 s; 6.2).
- str.pac: entries 66-73 (57 s as mono entries): 66-71 are byte-identical to bank 0's six layers (the game plays those instead); 70-71
  and 72-73 are started only by `0x102E` and `0x102F`, which nothing plays; 72-73 (13.6 s) exist nowhere else. Entries 14-15 and 44-45
  hold the same data (`0x1007` and `0x1016` play one track), and entries 0 and 1 are identical.
- Sound event ids nothing plays: `0x1011`, `0x101B`, `0x1024` (the night variants of three map themes; their streams play through
  the day ids), `0x102E`, `0x102F`, `0x1038`, `0x103B`, `0x103C`, `0x1044`; 14 ids are empty lists.

`tools/sound_extract.py` (decomp side) reads the disc or its extracted files and writes WAV files: DSP-ADPCM with each sound's
coefficients, predictor/scale and history, the sample count as the length (a bank sound's end address is one nibble past its last
sample, a stream's is not its data end), loop points as a `smpl` chunk, streams as stereo pairs. Checked against Dolphin's
audio output (`--check --compare <dump> --stream 2 --stereo`): the title theme (entries 2/3) at a waveform correlation
of 0.9997 over a 4 s window.

---

## 7. The original game's own quirks and bugs

Everything below is in the retail code and was found while rewriting it. The decompilation keeps these behaviours where it matters
for equivalence.

### 7.1 Bugs and undefined behaviour

The last column says whether a player can see the effect.

| Where | What | Visible? |
|---|---|---|
| `battle_fx_skill_status`, `battle_fx_special_status` | the status-name popup (POISON, PARALYZE, CONFUSION, BLIND) is tested with `value & (1 << k)` for k = 4..7, but `value` is a status number (0..8), not a mask, so it never shows for a status card (effect 3) or a status special (kind 3); damage and ATK cards that add a status build the mask and show it (4.4) | yes: no popup |
| effect module b166 `_unresolved` (frame 0x1E spawn) | each of the five debris pieces per ring is spawned after `if (i >= 0)` on the ring loop index instead of the slot returned by the free-slot search, so with all 80 debris busy it would write `debris[-1]` (inside the work area, before the array). Only 50 are spawned, so it never happens in play | no |
| `pad.c` `game_pad_adjust_sticks` | calls the SDK's `PADClamp` on one `PADStatus` local; the SDK function walks four records, so it reads and rewrites the stick fields of up to three records past the local (only records whose error byte is 0). | no, harmless on the console in practice (inferred) |
| sound driver `sd_event_post` | queues a stream event with `f3C = (f3C + 1) % f30`; `f30` is only set when the stream's header is parsed, after the first "start" event. On the PowerPC a divide by zero does not trap and the parse overwrites the result. | no |
| sound driver, streams (`sd_stream_loader_step`) | a click at every wrap of a streamed track's ARAM ring (about every 20.8 s for the title jingle). **Cause:** the voice is a stream-type voice (`pb.type` 1, `sd_stream.cpp`), and at a wrap the DSP (as Dolphin's AX emulation does it, `HLEAccelerator`'s `is_stream` case) keeps its own previous samples and takes only the first block's predictor/scale from the voice's loop context. The driver hands that context over one wrap late: `sd_stream_loader_step` saves it (state `0x190`, after the ring's last piece, bytes `0x1E`-`0x20` of the piece's tail) and the stream update in `sd_ax_callback` pushes it (`AXSetVoiceAdpcmLoop`) only after it sees the wrap (`pos < pos_prev`), so the first block after a wrap decodes with the previous wrap's scale and predictor, and at the first wrap with 0. The two raw bytes stored as `loop_yn2`/`loop_yn1` are not read for a stream voice. That answers the old open question (whether AX reloads `yn1`/`yn2` for stream voices): Dolphin's AX does not, and a Dolphin dump of the title theme's first wrap matches this model, max residual 448 against 1,425 for the raw-byte model and 3,058 for a clean decode). Streams run at 44.1 kHz; simulated on str.pac entries 2, 3, 4 and 28 the error reaches about 3,500-26,000 LSB and lasts 3-9 ms per wrap; a wrap is clean when the old and new predictor/scale bytes agree. A real console is expected to give the same samples (not tested). | yes, a faint tick in long music |
| map script interpreter `map_script_step` | opcode 22 reads `kind` uninitialised when argument byte 5 is neither 0 nor 1; opcode 41 writes 0xBB back into the loaded script where a monster byte was 0xFF (a second run of the same command in one mission would then take the "monster present" path for an empty slot and write its three skill slots through the slot's NULL roster pointer; no retail script is known to run one command twice); opcode 54 keeps scanning after a hit, and with `taken` = 0 advances `pc` once per matching unit and still runs `not_taken` afterwards (`S07.lsc` command 43 is such a command); (opcode 41's double `pc` step on its finish path is not a slip: the command spans two 16-byte slots, its argument bytes run up to 0x14); opcode 61 ignores its test when `taken` = 0 (it then always runs `not_taken`), and when the test holds and `not_taken` = 0 it steps `pc` past the first command of the `taken` block (the two scripts that use it, `S12.lsc` and `y09.lsc`, start that block with a marker), and with both set it calls both; opcodes 13/14 divide 0x80 by the frame count (0 divides by zero, guarded in the PC build); a call made with four calls open writes into the script flags. `map_enter` indexes the unit groups with the scale loop's leftover counter (0x27, out of range) in its mode-9 branch (row below). | not known to be hit |
| map HUD (`map_draw_unit_info`, `map_draw_monster_status`, `map_draw_base_status`) | `page` read uninitialised when the phase is 0xC-0xE and `info_kind != 2`; side 1 writes the colour to `d` but draws the name with `c`; a leftover loop counter in a threshold. | possible small HUD glitches (unconfirmed) |
| map scene enter `map_enter` | on a return from a battle (`MapScene.mode` 9) it refreshes the player units' `move_kind` and `speed_class` through `g_map_units[n][k]`, where `n` is the counter of the model-scale loop just before (`li r20,0x14` ... `cmpwi r20,0x27` at 0x80026288-0x800262A0, calling `model_set_scale`), left at 39 (the asm: `mulli r0, r20, 0x1900` at 0x8002641C). So the two byte stores per player unit land at `0x801CDCA8 + 0x1B/0x1C + k * 0x320`, inside `snd_if`'s cue table (`snd_if` at `0x801C1060`, `SndIfState.cues`, 0x100 bytes per slot), and the player units keep the speed classes they had. Units 1-5 and 7-8 hit unused cue words (0xFFFFFFFF in the slots of skill cards 17, 20, 23, 26, 29, 36 and 39); the sixth player unit (`k` = 5) hits slot 0xDC, skill card 33 (Dian Keto the Cure Master): the low byte of its cue 0 sound `0x903F` becomes `move_kind` (sound `0x9000 + move_kind`) and the first byte of cue 1 (type, mode and the top of the animation id) becomes the speed class. The cue table is loaded once at boot, so the change lasts until a reset. The PC build skips the stores. | yes: with six or more player units on a map, a battle return changes the sound (and cue 1's animation match) of Dian Keto's card until reset |
| `texp.c` `HSD_TExpSetReg` | assembles TEV constants in an uninitialised local array `GXColor reg[8]`, so some constant-colour calls carry stack garbage in channels the TEV does not use. | no |
| `model.c` `model_load` | in a load mode other than 0, 1 or 2 (retail uses 2) the file-name buffer is left uninitialised. | not reachable in retail |
| effect library: `fx_orbs100_draw` | adds an angle base that nothing sets (a caller register); `fx_bolts_step` mode 0 reads an uninitialised count (unreachable from the known spawns); b070 finds free sprite slots over 90 entries while its pool holds 60, b069 free tube slots over 4 of 6; the chain modules (b001, b003, b127) leave the orb area unset if their effect texture is missing; b053 searches free tails over 16 entries with a pool of 10, b160 free discs over 4 with a pool of 3; z098 spawns its big kite without checking the slot (a slot of -1 cannot happen in practice); the path stream (z097, z149) builds its direction vector from a point nothing sets and sets up a second quad prim that it never draws; b099/b100's 32-stream placer discards two sine results. The streams modules' `_unresolved` (b099, b100) returns 0 from the start call even when the init failed to load its textures (the caller cannot tell a failed start from a good one). The funnel (b000, b162, b163, b172, b173, b181, b182): the second part's restart init (`fx_fn_init2b` and its copies, frame 0x37) is the first init with its texture loads cut out and returns an unset variable (the caller ignores it); the guide-line draw (`fx_fnline_draw`) projects 8 of its 9 points and sorts the last segment by an unset depth. | effect timing/looks only; not in normal play |
| effect modules b105, b178, z298 | b105's start fills 64 rows of its spark progress table, which has 16 rows of 32 (12 x 16 used), so it writes 48 rows (0x1800 bytes) past it, over its own spark parameters (stored afterwards) and the swarm's work area (started afterwards) up to +0x2478 of the work area, still inside the effect slot; b178's start sets eight values to 10 and then to -10 "if i < 0", which never happens, and sets many values nothing reads; z298's start writes the disc's ring scale as 100 and then 2, and its step adds the disc rate to the disc progress and then overwrites the sum with 0x4000. | none visible (the PC build fills only the 16 rows of b105's table) |
| integer division by zero (effect library and others) | `a / n` and `a % n` compile to `divw` (and `mullw`/`subf` for the remainder), which does not trap on the Gekko: for `n == 0` (and `INT_MIN / -1`) the quotient is -1 for a negative dividend and 0 otherwise (Dolphin's `divwx`), so the remainder is the dividend. The bolt effects (`fx_bolts_step`, `fx_cbolts_step`, `fx_vbolts_step`) draw `(rand() >> 4) % n` with `n = 200 * length` of a segment, which is 0 when the bolt's two ends coincide: the console then jitters every point by `rand() >> 4` hundredths (up to about 20 units) instead of trapping. Other divisors that a data value can make zero: the colour-times-alpha divisions by a module's colour maximum (`amax`, `col2_max`), `i % ncell` and the like in the swarm, grid and motes draws. These sites are written with `FX_DIV`/`FX_MOD` (`include/effect/lib/fxdiv.h`, 8.2). | the bolt jitter, when it happens |
| effect library: mote grid (z039, `fx_grid2_restart`) | a mote that restarts flies to a point on the line start -> far end scaled by the ratio of two distances; the y of that end point is the y of the vector to the centre, not scaled by the ratio (x and z are). | yes, those motes fly slightly off the line |
| effect `z168` start (`_unresolved`) | the Harpie Lady slot index is `model id - 0x367` tested only against 3 (signed), so a monster of the first target mask with a smaller model id would write its slot and position before `slot[0]` in the work area (the PC build also tests >= 0); the attacker mask holds only the Harpies in normal play. `z008`/`z168` crack and chip steps: the crack step tests `(flags | 1) != 0` for the screen-copy flag (always set, as in b159's bridges); a chip shape above 7 would draw with an unset texture (the start draws 0-7). `z008`'s ring pool (four `FxRing`) is stepped every frame but never started. | no |
| effect `b047` hit (`_unresolved`) | the six big debris pieces get a random offset of -8 to +6 units per axis, but the offset is added to `debris[j]` (j = 0..5, the loop counter), not to the slot just filled, so the first six pool entries are moved instead (the new pieces stay at the hit point unless they happened to land in slots 0-5). | harmless, visual only |
| map scene enter `map_build_bases` | a base gets a trader (TRADER menu) when a facility is a Trade Union or `HSD_Rand() % 101 <= chance`, so the chance is `(chance + 1) / 101`: a node with chance 0 still has a trader 1 time in 101, 25 gives 26 in 101, 100 always | yes: a rare trader at a base whose script says 0 |
| map engagement `map_unit_check_contact` -> `battle_enter` | when a player unit and an enemy unit that both have a target (flag bit 1) touch, the battle point is their midpoint and its cell id is the arena (`map_terrain_at`). Both centres stand on open ground (the movement code keeps them off the wall id `0x63`), but the point between them can be a wall cell: the touch test uses the units' radii (10 x the size nibble, 20 to 110), not the wall. Then arena `0x63` goes to the battle, `arena_def_get` returns NULL and `battle_build_arena` reads the light table through it (address `0x240` and on, an unmapped read on the console). The corridor maps 016 and 017 (Y21, S20, S21) have such places at every corridor corner and bevel: a scan of their grids finds 72 / 74 wall cells with open ground on both sides 40 units apart (two radius-20 teams) and 166 / 128 at 120; for example on map 016 the points (-574, -1102) and (-602, -1050), both in corridor cells, have their midpoint in wall cell (26, 11). The other 23 grids have no wall cell. The paths with one unit standing still (the battle at that unit's position), the script engagements (opcodes 32 and 33: the player unit's position, or opcode 33's arena byte) and the base engagements (the node type) cannot reach it. **Unreachable in the retail missions** (code and script data): in Y21, S20 and S21 every enemy is placed in a base (mode 0, header 0xA8; S21's later opcode-45 placements use `b4 = 0`, into a base too), every opcode 47 is kind 0, state 0, with the target the unit's own base (16 in Y21 and S20, 8 in S21), `map_enemy_ai` moves a garrisoned kind-0 unit only when `ai_target != base`, beaten enemies come back only through `hq_enemy` and none of the three has an enemy headquarters (no node record of kind 1, owner 1), and the flag-5 sends (`garrison_send_marked`) are set only for player units: no enemy there ever has bit 1 set. A mod mission with walking enemies on map 016 or 017 would reach it. | a crash; unreachable in the retail missions (Dolphin: arena 99 patched into the attract demo stops the game) |
| `thp.c` | after a read or decode error the movie thread spins until the scene exit cancels it. | only with a bad disc read |
| `card_data.c`, sound driver | `challenge_roster_init` treats the getter's `-1` ("bad id") as true; the growth table has 12 rows while `growth_class` has 4 bits; the driver reads `sd_grp_header[bank]` unbounded (bank `>= 0xC0`) and monster id `0xBB` would map onto the common bank; `roster_grow` computes the HP gain from the ATK/DEF range, so a growth row with `min == max` gives no growth. | latent; no shipped data is known to trigger them |

#### Division sites in the game code, the sound driver and HSD

`include/game/gdiv.h` (`GAME_DIV`, `GAME_MOD`, `GAME_DIVU`, `GAME_MODU`; the effect library's `FX_DIV`/`FX_MOD` are the same operations) writes
a division whose divisor can be zero the way the console computes it: `divw` by 0 (and `INT_MIN / -1`) gives -1 for a negative dividend and 0
otherwise, `divwu` by 0 gives 0, and `mullw`/`subf` then make the remainder the dividend. They are the plain `/` and `%` on CodeWarrior (every
object file of the GameCube build is byte-identical to the build before the macros). The scan of
all compiled `game`, `sound` and `sysdolphin` objects found 66 `divw`/`divwu`;
the verdicts per source site (the "console" column says what the original does when the divisor is 0):

| Where | Divisor | Verdict |
|---|---|---|
| `battle.c` `battle_popup_draw` (popup alpha) | `age_max`, `hold_initial` (u8, stored by `battle_popup_spawn` as at least 1) | guarded by `GAME_DIV`: a value of 256 or more wraps the byte to 0; console alpha 0 |
| `battle.c` `battle_popup_draw` | `p->target` | already guarded (`target != 0`) |
| `battle.c` `battle_popup_spawn` | `d`, set to 1 or the duration | proven: clamped to at least 1 |
| `battle.c` `battle_fx_summon`, `battle_fx_summon_targets` | `n`, count of the summoned monsters | already guarded (`n != 0`) |
| `battle.c` `battle_fx_damage`, `battle_fx_special_attack`, `battle_fx_special_attack_weaken`, `battle_fx_counter`, `battle_fx_attack_basic` | `alive`, the monsters of the attacking side with hit points left (`battle_mon_is_alive`), who share the defeated monster's rating | `GAME_DIV`: 0 only if no monster of that side is standing when the blow lands, which happens in normal play when a counter status kills the attacking side's last monster before a basic attack's hit kills the target (3.6, "Damage"); console `share = 0`, nobody gets the share |
| `battle.c` `battle_exp_catch_up` | `count` | already guarded (`count != 0`) |
| `battle.c` `battle_mask_filter_stat` | `hp_max` of a battle monster (energy percentage) | `GAME_DIV`: a record with `hp_max == 0` gives 0 on the console |
| `model.c` `model_draw_afterimages` (four colour channels) | `life` of an aux model (u16) | `GAME_DIV`: an entry whose life is 0 gives colour 0 on the console |
| `map.c` `map_script_step` opcodes 13 and 14 | script byte `0x80 / b[1]` | `GAME_DIV`: step 0 on the console (fade of length 0 never advances) |
| `map.c` `map_script_step` opcode 18 | `% (byte + 1)` | proven: a byte plus one |
| `map.c` `map_draw_base_menu` | `(k * 6 + 0x60) / (k + 1)`, `k` counts digits from 0 | proven: at least 1 |
| `hub.c` `hub_script_step` opcodes 13 and 14 | `0x80 / b[1]` (hub script) | `GAME_DIV`: same as the map script fade |
| `hub.c` `hub_draw_intro_text` | `0x288 / n` | proven: only under `n > 0x12` |
| `hud.c` `hud_draw_msg2_wrapped`, `hud_draw_msg_wrapped` | `n + 1`, `n` the line count from 0 | proven: at least 1 |
| `fade.c` `fade_update_slot` (fade alpha) | `f->max` (u8) | `GAME_DIV`: a fade slot of length 0 gives alpha 0 on the console |
| `scene.c` `vi_wait_frame` (frame wait) | `% min_retraces` with the lockstep flag | `GAME_MODU`: `min_retraces` is 2 by default; 0 would give remainder = elapsed and the wait would never end on the console either |
| `scene.c` `scene_neg_update` (debug menu) | `digits`, `base`, `mul` (product of bases) of the selected variable | `GAME_MOD`/`GAME_DIVU`/`GAME_MODU` at all six; `% wrap` (always 16) and `% max` (guarded by `debug_max[id] != 0`) are left |
| `ui.c` `ui_draw_clock` (clock) | `mb[]`, `ma[]` local arrays of 60, 3600, 43200, 12 | proven: constants kept in arrays |
| `title.c` `title_update` | `% n`, `n` is 2 or 3 | proven |
| `card_data.c` `marshal_grow` | `grow[k]` | already guarded (`!= 0`) |
| sound `sd_rand_range` (random in `[lo, hi]`) | `hi - lo + 1` | `GAME_MOD`: 0 for `hi = lo - 1`; console result `lo + raw random number` |
| sound `sd_event_post` (also inlined in `sd_stream_requests_run`) | `% f30`, the number of 256 KB ARAM stream chunks | `GAME_MODU`: the quirk in the first table (`f30` is 0 until the stream header is parsed) |
| sound `sd_ax_callback` | `/ f34` (`aram_size / f30`) | `GAME_DIVU` |
| sound `sd_stream_loader_step` | `aram_size / f30`, `fCC % (aram_size * 2)` | `GAME_DIV` / `GAME_MODU` (a stream area smaller than 256 KB gives `f30 = 0`) |
| sound `sd_streams_fade`, `fadePitch` (in `sd_script_run`), `snd_voice_fade` (in `sd_sound_fade`, `sd_group_sound_fade`) | `time / 5` after `time = max(time, 5)` | proven: at least 1 |
| HSD `bytecode.c` `HSD_ByteCodeEval` opcodes 0x1F, 0x20 | operands from the script stack (data in model archives) | `GAME_DIV`/`GAME_MOD` |
| HSD `controller.c` `HSD_PadRawQueueShift` (four inlined uses) | `% qnum` | proven for the game: `pad.c` is the only caller of `HSD_PadInit` and passes 5 (left plain) |
| HSD `objalloc.c` `HSD_ObjAllocAddFree` | `% size`, `/ size` (`uintptr_t`) | proven: `size` is a class size rounded up; left plain (an uninitialised `HSD_ObjAllocData` would be the only way to a zero) |

The SDK and MSL objects (`dolphin/`, `MSL/`) have 48 more `divw`/`divwu` (VI timing, CARD sector arithmetic, `printf`, the font code); they
divide by values that come from the hardware setup or from constant tables and are not part of this list.

Effect quirks (all reproduced in C): b117's `_unresolved` computes the mean of attachment points 0 to 2 of the first
target as the start point and then overwrites it with attachment point 1 (`battle_model_attach_pos(t0, 1, &ctl.src)`), so the mean is dead; the second state's
start function of b141 and b150 (`fx_dp1b_init*`) tests a third texture slot that nothing loads (the work area is cleared, so the start reports 5
unless the slot is filled elsewhere); b150's grid step aims along the line between the first target's attachment points 1 and 2 and sends every
restarting mote along that yaw.

Effect quirks found by the sibling sweep (reproduced in C): z175's explosion step is b039's `fx_burst_step` on a smaller pool (2
bursts, 60 sprites, 3 rings) but its free-slot searches still scan 100 sprites and 9 rings (the inlined searches keep b039's limits; only the
step calls got the new counts), so a search can run past the end of z175's pools into the rest of the work area; b017's halo draw is
`fx_halo33_draw` without the upper progress test (drawn for any positive progress, not only below 0x4000); b022's trail start uses alpha 0x80
for both trail colours where the other rite modules use 0xFF.

Effect quirks found by effect run 30 (reproduced in C): z175 (Rocket Warrior's special attack) stores both exhaust-tube colours into
the first colour field (`color_a` gets 0x80808000 and then 0x80808080; `color_b` stays 0 from the start's clear), and of its eight burst debris
entries 6 and 7 are both moved 5 units towards -z (no +z entry); b161 searches its kite pool for a free entry but then always fills entry 1;
b159's bridge step tests `(flags | 1) != 0`, so the screen-copy flag is always set.

Effect quirks found by effect run 34 (reproduced in C): b159's start searches its loop pool for a free entry over 23 entries,
but the pool holds 20 (the camera shake and the burst follow it in the work area); it never matters because the module spawns exactly 20
loops, once. b159's result is 1 only on frame 0x26 (the hit), 5 from frame 0x5F; z267 searches all six target slots but lays its line to
their mean point and draws one copy of the spark swarm at each target through the controller matrix placed there.

Effect quirks (reproduced in C): b090 clears each new ribbon's ring table up to `ribbon[0].n + 1`
whatever slot the ribbon took (harmless: every ribbon of the module gets n = 8). b104's arch counts are a seven-entry byte table
(26, 22, 20, 31, 16, 28, 18) with an unused eighth byte, copied to the stack every frame.

**The map's status windows judge the ability terrain by the raw cell id**. `map_status_update` and
`map_draw_unit_info` call `game_set_terrain(unit.terrain)` with the cell id under the unit (an arena number) before they refresh its
stats, while the battle maps the arena through `battle_enter`'s switch (4.6). Only roads agree (cell 0, terrain 0): a forest cell (1)
is previewed as field (1, battle: forest 3), the shore (2) as wasteland (battle: water 5), the river (3) as forest (battle: water), the
desert (4) as mountains (battle: wasteland 2), the mountains (5) as water (battle: mountains 4), and cells 10, 15 and 16 as no terrain
(`game_set_terrain` clamps above 7; battle: none, wasteland, field). So an Adept ability's bonus the status window shows on the map can
differ from the one the battle applies. Not checked on the console.

### 7.2 Odd but by design

Some behaviour looks like a bug but follows from how the game is built. DEF counts only against a guard (3.6; intended, confirmed
by the project owner). A battle can end
with the foe alive when nobody has energy left (3.6). The effect work areas overlap the map files, so the map reloads them after
every battle (1.6). Random numbers follow retraces, not ticks (1.4). The map scene's button code (3.5) gives 573 gold every time it is entered, with
no limit. The player's `GameData` doubles as the script interpreter's
state (flags `0x80`, `0x400` yield, bit 1 replay). The fixed-size limits in 4.8 are of the same kind: adding content means changing
the code or data that holds the count. The strand effect (`fx_strands32_draw`, b008, b133-b135, b156) draws each strand as a chain
of strips whose middle strips start at the previous strip's far corners, so the strand is seamless; the last strip uses its own
corners and does not join (earlier C never joined the strips). The wave effect's helices
(`fx_wave_helices`, b018 group) share one point counter that starts at 7 and steps once per point across all helices, so
helix e starts at point 7 + 32e; earlier C restarted the angles per helix. The z061 and b137 copies
(`fx_wave_helices_r1`, `fx_wave_helices_b137`, twelve helices in b137) do the same; their earlier C shifted each helix's
start by a single point step. z269's cylinders (`fx_cyls16_place_n1`, ten cylinders of 9 columns) space their columns 0x1000 apart
(0x8000 over the 8 steps, half a turn), where the other cylinder effects (b078, b106, b164, z069, z121) use 0x800
(a quarter turn); earlier C used 0x800 for z269 too. b022's six base helices (`fx_b022_helix_place`) run along z:
the sine of the first angle (step 0x6385) goes to z and the circle of the second (step 0x9364) lies in x/y; earlier
C swapped y and z.

### 7.3 Dead and stripped code

Functions that only the effect modules call (`battle_model_afterimage`..`battle_model_front_point`, the gxstate calls `prim_set_flag_bits`, `gfx_fill_backdrop`,
`gfx_queue_color_update`, `gfx_queue_tex_capture`, and some camera and math helpers) have no caller in `main.dol`.

The literal pools of several units contain constants that no remaining function loads (`math.c`, `camera.c`, `gxstate.c`,
`model.c`, `text.c`, `sin.c`, `ui.c`, and the first 0x50 bytes of 157 effect modules). The linker
dead-stripped the functions that used them, so the original source had more code than the binary shows. `effect_module.c` still
holds the loose-file name `"%sduel2.str"`, a development leftover.

Never used: the debug menu (scene -1) and its PREVIEW scene 0 (complete and working, but no retail code switches to -1: the boot
switches to the title where the developer build switched to the menu, 1.5.1), the fog range adjustment (flags never set),
`dbg.lsc` (the developers' mission script that a map started from the debug menu's LOCAL-MAP row loads; the name is in the code,
the file is not on the disc), `MAPnnnW.DAT` (loaded with every mission into a buffer nothing reads, 5.1), `fka_trial.thp`,
`opening.bnr`, kind 2 (`E_`) effect modules, `BlankStageDef` records, `BATTLE19` and `LOCAL27-29` (0-byte files), stages 23-26
(`StageDef` records with scenery and `LOCAL23-26`; 23-25 also have terrain files, stage 26 has none (no `map026_map_026.dat`): no
mission's stage is above 22, only the debug menu's LOCAL-MAP could load them; what each holds is in 4.6, "Stages 23-26"),
`sd_intr/system.grp` (6.2), the unused sounds and streams of 6.6 (35 grp.pac sounds, str.pac entries 66-73, sound event ids
`0x1011`, `0x101B`, `0x1024`, `0x102E`, `0x102F`, `0x1038`, `0x103B`, `0x103C`, `0x1044`), the 228 unused messages of 4.7, marshal 15
Kaflar (4.3), skill cards 58 and 59 and the map effects 8-10 (4.4), the cannon's "Lock-on!" label (3.5), the unused `SYSTEM.MRG`
pictures (5.2) and the debug strings in the effect module slots' leftover bytes (3.7). The Japanese row names of the battle command and
card menu tables (3.6, 3.8) are kept but only tested or not read.
Hollowed-out debug code still called in retail (found while naming): the map's update formats `GameData.flags` as four
groups of `O`/`X` into a stack buffer that nothing prints (`dbg_format_flags`, called with `(0x19, 0xC, flags)`, probably screen
coordinates of a removed debug print); the battle calls an empty `battle_note_event(side, mon, code)` with codes 0, 5, 6 and 0xA around
the results (a stripped log or statistics hook); the map's post-battle push-out (`map_push_units_apart`) keeps three `printf`s.
The same build kept compiled-out bodies as empty statements: the unit list panel (`map_draw_sel_panel`, `0x8000F808`)
ends in a loop over `sel_count` with no body that the retail code still runs (`0x8001062C`-`0x80010664`, unrolled by 8), and the
frame loop in `main` calls three empty functions (`dbg_nop1`-`dbg_nop3`, `0x8009D99C` on) between the frame-end steps.
(The ids `0xB1-0xB3` and `0xB7` are the God summon cut-scene models, 4.4.)

### 7.4 Exploitable behaviour

What a speedrunner can use or must avoid, ranked by likely value. Each entry's function and line, how to
trigger it, what it saves and how it was checked are in [speedrun-notes.md](speedrun-notes.md); the status says where it was seen:
theory (read in the code or the scripts), native build (the decompiled code compiled for a computer and run there), console (Dolphin).

1. **The outcome RNG is frame-deterministic** (console, native build). `HSD_Rand` starts at 1, is 1,378 steps on at the first frame (`0xC8A65D63`: start-up draws plus retrace steps, 1.4), and from then on
   it steps twice a frame (once per retrace) plus once per draw; no frame took more than 2 retraces in the logged console runs
   (boot, title, demo battle, a map load). The map draws nothing while idle; hovering a base that has a cannon draws 3 values a
   frame (`map_draw_range_ring`). So waiting, pausing or hovering before an action re-rolls it, and identical inputs replay
   identically. State at `0x802849B8`; predictor `tools/rng_predict.py`. The same pad per frame gives a build of the decompiled code and Dolphin the same
   states on every frame outside the console's longer disc waits (the movie's start, the hub's script, a battle's start;
   speedrun-notes.md 6.1).
2. **The button code** (3.5): 573 gold per code, 13 frames each, no limit (native build).
3. **A lost mission keeps its earnings** (native build): `map_update` saves the map's gold on a loss as on a win, cards, experience and gifts are
   already in `GameData`, and the retry pays every base's capture prize again (`player_node_mask` is rebuilt): a gold and card farm.
4. **No game time passes outside map play** (native build): battles, script scenes, popups and the pause screen stop the clock (1.4).
5. **Fleeing** (3.6): certain at a chance of 100 (3 energy with equal armies); the battle is lost, the unit pushed back for 150
   frames (native build).
6. **Stats are rolled on frames the player chooses** (native-build draw counts): the start team at NEW GAME's hero choice, the enemy army at
   the hub's START (`mission_setup_enemy`), gifts and squads when their command runs, level-ups on the results windows. Measured
   over 900 frames (phase 2): the start and enemy rolls move a team's HP + ATK + DEF by only about 1 percent, while a battle's
   critical (double damage) can be had by waiting at a command menu (speedrun-notes.md 6.2, 6.3).
7. **Script battles accept a win on score** (opcodes 32-34 test `battle_get_winner() == 0`): roaming-squad gifts without beating the
   squad (theory).
8. **Traders are rolled at map entry** with `(chance + 1) / 101` (7.1); reset and reload to re-roll (theory).
9. **A walking unit stops at any base it touches** (`enter_node`): free captures on the way, or a detour hazard (theory).
10. **Defeated units return** at their headquarters after 9,000 map frames at half HP, and HEALING heals a monster at 0 HP (theory).
11. **Units touch through walls**: contact uses the radii, walls only the centres (native build, with a scratch script on Y21's map).
12. **Arena 0x63 freezes the game**: a battle point inside a wall cell (both units walking) gives `arena_def_get` NULL; the console
    stops at the battle's start (console, through the title demo); the retail scripts never let an enemy walk on the walled maps.
13. **Reward gold falls with the army's rating** (3.3): fewer or weaker teams at the end pay more (theory).
14. **No input buffering on the map** (`input_guard`), and A on the results window skips to its frame 80 (theory).

Refuted: clipping through diagonal walls (no grid has two free cells joined only at a corner; only maps 016 and 017 have walls,
3 and 4 cells thick at the thinnest), reaching a base through a wall (no shortcut on 016 or 017), and the opcode 54 double step
in `S07.lsc` (the skipped command can never be true at the same time).

---

## 8. Compiler facts that shape the code

This is the short list. The full set with evidence is in [matching-notes.md](matching-notes.md) (sections 2-5) and
[compiler-id.md](compiler-id.md).

### 8.1 Compilers by part

Each part was built with Metrowerks CodeWarrior, a different version per library:

| Part | Compiler |
|---|---|
| Game code, HSD, sound driver, effect modules, linker | GC/1.3.2 (game: `-O4,p -sdata 0 -sdata2 0 -use_lmw_stmw on -str reuse,readonly`; modules: no `lmw/stmw`, `-fp_contract off`, `-inline noauto`) |
| Dolphin SDK (OS, GX, DVD, CARD, AX, ...), built 5 Jun 2002, "Dolphin OS revision 54" | GC/1.2.5n (`mtx.c`, THP: 1.2.5) |
| MSL C library, MetroTRK, PPC runtime | GC/1.3 |

### 8.2 What shapes the source

Inline modes differ per file. Region D is mostly `-inline off`. `light.c` and `scene.c` use `deferred`. `model.c`, `thp.c`,
`ui.c`, `battle.c`, `card_menu.c` and `event.c` use `off,deferred`, which emits functions in reverse source
order, so those files list their functions from the highest address down. All of region A uses `deferred,auto`, and the effect
modules use `noauto` (only functions declared `inline` are inlined). The mode explains where a helper was inlined and in which
order literals appear.

Under `auto` the inliner stops when the caller plus everything inlined into it passes a total-size budget (measured with
`#pragma inline_max_total_size(N)` in scratch copies only: the GC/1.3.2 default lies in 6998..7009 for `map.c`'s
`map_draw_base_list`; with its two `map_heal_affordable` calls written out, the function needs only N = 6963, so
an inlined call costs more than the same check written out). Once over, several calls become real calls at once, largest first. The size counts source nodes before
optimisation, so forms that compile to the same code can cost very different amounts: a 4-pass `for` that the
backend unrolls costs a third of its unrolled statements (`timer_bar`'s vertex rows, 54 units), a local used once costs a
statement more than the expression written in place (about 4 to 7 units each: `top`/`bot`/`bx` in `timer_bar`, `int x`
and `hpm` in the caller, `MapScene* g` and `node` in `missing_hp`), each extra `node_of()` call about 3.4 units, one plain
store about 8, and a 9-arm `if`/`else if` chain about 81 more than the same `switch`. A helper that comes out as a call in a
rebuild but is inlined in the original means the original's source is smaller somewhere in that function or in its inlined callees.

An argument that is not a plain variable is evaluated into a temporary before the inlined body starts, so its global addresses
are numbered before the body's own `MapScene* g = &g_map;`, and the body's later uses of the same global are merged into the
argument's copy (`map.c`). The base-menu helpers `facility_price`, `refill_cost` and `refill_uses` take no node or
base argument: like `missing_hp`, each finds the menu base itself after its `g = &g_map;` (`MENU_NODE(&g_map_units[2][g->menu_base])`),
which is the only order that gives the target's registers in all six inlined copies.

A run of identical stores into an array of structs can be a constant-trip `for` loop the compiler unrolled
(`battle_enter`'s 18 popup resets). The frontend unrolls `for (i = 0; i < 18; i++)` by 6 through a pointer temp and the backend
finishes the job, so no loop is left. Two things in the output show it. The counter is `int`, not `s32`: with a `long`
counter the frontend does not fold the first `0 < 18` test, and a `li 0; cmpwi; bge` guard is left in front of the stores.
The stores also schedule differently: they go through a pointer that changes, so the scheduler treats each one as touching
the whole object and chains them to the later stores into the same struct. The constants then come out in first-use order,
mixed in between the stores, where separately written statements schedule all the `li`s first.

Stack layout under GC/1.3.2: address-taken locals are sorted ascending by their size rounded up to a power of two (4, 8, 16, 32, 64,
128 ...). Equal sizes go in reverse declaration order, and block-scope and inlined locals come after function-scope ones. So an
unused hole in a frame is always the unused part of a real object, such as an array declared longer than the code uses (`f32 depth[4]`
passed as a one-float out-parameter) or a record around a used `Vec`. GC/1.1-1.2.5n do not sort.

Register choice under GC/1.3.2 follows the order in which locals get their places, not only the declaration order: a local declared
without an initialiser takes its place at the declaration, one with an initialiser where its value is created, and block-scope
locals when their block is entered. So the original's choice between `T x = e;` and `T x; ... x = e;`, between function and block
scope, and between one variable reused across `switch` cases or loops and separate ones is visible in the registers, and the
matched sources keep those shapes (for example `gfx_draw_prim`, the prim drawer, declares most of its locals at function scope and
assigns them after the declarations).

MWCC evaluates call arguments that need code (a ternary, a long expression, int-to-float conversions) left to right, so the
parameter order of a callee's prototype shows in its callers even where the registers are the same. The card menu's icon wrapper
`cmenu_draw_image` takes `(kind, sub, idx, x, y, w, h, color)`: the colour is the fourth integer (r6) either way, but only with it last do
its callers convert the float arguments before the colour's branch or its many temporaries, as the original does. The text HUD
wrappers' float-first console prototypes (`HUD_TEXT`, `BATTLE_NUM_C`) are the same effect on the literal pool.

Draw bodies that fill a vertex colour from byte fields and then compute an angle (`i % 3` through `mulhw`): the original loads all four colour
bytes before storing any and computes the angle first. The source that gives this is four `u8` locals loaded in r, g, b, a order and stored
after the loads, with the angle arithmetic written above them (`fx_orbs_draw_a`, `fx_sprites64_draw`). A pointer to a stack `Vec` that the
original forms before a branch (`addi r5,r1,N` above the test) is a named pointer local assigned before the `if` (`fx_halo33_draw`).

Two more facts from the u8 colour locals sweep: a draw whose original reads `m` as a loop over one pass (the colour block chosen by an `m == 0` test,
a constant argument of an inlined helper in the original) is written as `for (m = 0; m < 1; m++) { if (m == 0) { colours } else { colours } k loop }`:
the pooled `4.0f` is then loaded above the test, as in the original (`fx_bands5_draw`, like `fx_lattice5_draw`). And a prim projection into a
quad prim (`math_prim_to_view`) whose out-depth the original keeps in an 8-byte slot is `f32 depth[2]` passed as `depth` (not `&depth`, which gives a 4-byte
object and a 12-byte hole): `fx_fnscreen_draw`, `fx_model8_draw`.

`s32` is `long` under CodeWarrior (`int` elsewhere in the port), and the two are not interchangeable for matching: a loop counter or count field declared `long` instead of `int` changes the order in which MWCC creates the pointer induction variables of a strength-reduced loop, and with it the registers of the whole loop. The effect library's natural cubic spline (`fx_spline3`, Okumura's textbook `maketable`/`spline`) was written with `int` counters and an `int n` in `FxSpline`; with `s32` everything but three pointer registers matched. The effect modules also use small `static inline` helpers where the main code would write the statements out (the noise-table fill, an arch's points, an index along the arch): their locals get their registers when the helper is inlined, which is visible in the allocation.

Three facts from the swirl effects: an int-to-float conversion of a plain local and of an expression on it give the same
instructions but other registers elsewhere in the function, so `(f32)(r + 0x00) / 128.0f` next to `(f32)(r + 0x20) / 128.0f` (a cell's two edges)
is a real source shape (`fx_swirl_c_draw`; its two siblings compile identically either way). Under `#pragma section code_type`, a `static`
function stays in the section that was current at its first declaration: a module init that the original defines after `_unresolved`, in
`.init`, needs its prototype after the pragma, not in a shared header. And under `-inline noauto` a `static inline` helper is inlined only
below a size limit (a toy inlined 8 loop bodies but not 16): the draw bodies whose original shows an inlined helper with a constant argument
(`fx_wave_table_draw`, `fx_scrband_draw`, `fx_halo33_draw`) are above it, so those helpers cannot be written as such with the module flags.

Two facts from the card-menu polishing: the window and icon helpers `ui_draw_frame_alpha` and `ui_draw_icon_alpha` take their alpha as a
`u8` (their bodies match only so), and the HUD panels that pass an alpha through (card menu, battle results, map status panels) take
`u8 alpha` as well. And an all-zero local array initialiser is still a `.rodata` template: `s32 score[2] = { 0, 0 };` in a block of the
battle loop `battle_update` is an 8-byte object of zeros copied with two `lwz`/`stw` pairs where the block starts, not two `li`/`stw` stores
(writing the stores leaves the unit's `.rodata` 8 bytes short and shifts every later literal).

Division by a power of two: `x / 2.0f` and `x / 4.0f` compile to a multiply by the reciprocal with the operands in (x, k) order (as
`x *= k`), while `x * 0.5f` puts the constant first. The effect library's `fx_strip_quad` and `fx_quad_screen_uv` families only
match with the division form. A named temporary for one factor of a product swaps the operand order. In particular a product of a
call result and a variable compiles with the variable first (`mullw rD,x,r3`) whichever way it is written, under every GC version;
the original's call-first form (`mullw rD,r3,x`, all the sound driver's volume products `sd_volume_curve(vol) * a / 1024`) means the
source kept the call result in its own variable first (`v = sd_volume_curve(...); v = v * a / 1024;`). The effect library's place
bodies follow the same rule for `fmuls` (`f = sin(q); f = f * k;`), and their companions: `x *= k` (not `x = x * k`) for the
(x, k) order, `zero` as a local in float tests against 0, an addition whose quotient comes first only through `ang = j * K;
ang = ang / 32 + off;`, and a counter that steps with a loop written in the loop header (`for (k = 0; k < 48; k++, a2 += K)`),
which decides the order of the induction updates at the loop end.

The two forms also place literals differently: inside a loop, `240.0f - (480.0f * (f32)i) * 0.03125f` puts the new constants 240 and
1/32 of that row expression ahead of earlier literals of the loop body (where the hoisted loop-invariant row expression lands), while `/ 32.0f` keeps them in
source order, as the original's pool has them (`fx_scr9_place`, b009/b079). Argument order shows in the pool too: the battle unit's
number helpers `ui_num_printf`/`ui_num_printf_alpha` take colour or alpha and the format before the floats, but the original's calls created
the float literals first (4.0 before `"%2d"`, 6.0 before `"/%4d"`), so the callers saw a float-first prototype, like the HUD panels of
region A (`battle.c` `BATTLE_NUM_C/_A`, `hud.c` `HUD_TEXT`). Effect modules: every complete module checked so far (b002, b009,
b079, b117, b136, b141, b150) compiles its own init bodies after `_unresolved`, and the run of literals right after the pool prefix
belongs to a library start state with the family's default values, compiled first and stripped by the linker when the module's
own init has other values.

An array of locals is addressed differently from separate locals: `&pt[1]` and `&pt[2]` of a `Vec pt[3]` are CSE'd expressions
that MWCC keeps in callee-saved registers across calls, while `&pt[0]` and a plain local's address are rematerialised (`addi rX,
r1, K`) at each use. The effect modules' three-joint averages are such arrays. A local helper that is inlined keeps its own
variables, so the effect start code that sets the target joints (`fx_set_target_joints`, `_2`, `_3` in `fxlib.h`) keeps the two
getter results in fresh registers; the same statements written in `_unresolved` itself route the second result through r0.

The sound driver's volume products also come out call-first when the whole product is one expression whose left factor is itself
an expression: `(master * 0x3FFF) / 127 * sd_volume_curve(sd_owner_volume(...)) / 1024 * sd_volume_curve(v->vol) / 1024` (the volume setters
`sd_set_volume_c`/`23C`/`420`, `sd_update_voices`, `sd_streams_set_volume`; `sd_play_a`/`sd_play_b` even pass it straight as the argument of the
inlined `sd_play_check`). Many driver functions declare every local at the top in C89 style, block-scope pointers included, with the
interrupt state assigned after the declarations (`sd_streams_set_volume` declares `s, v, f, master, i, j, ok, en` and only matches that way),
and `sd_fade_finish` keeps one function-scope `SndFade* f` for both the stream and the group branch. A sample-rate ratio is written
`((u32)pitch << 16) / 32000` with the cast on the signed field (`sd_update_pitch`). The driver addresses voice/stream records through
a pointer to the record and re-reads `v->vpb` after each store through it (`sd_streams_resume`, `sd_streams_stop`), and tests
`g_sd->stream[i].flags` before taking `&g_sd->stream[i]` (`sd_streams_set_volume`).

Prototype types of callees matter: `model_get_id` takes an `int` slot, and with the `s32` (`long`) prototype the scene loader
`map_stage_setup` coloured its slot temporary ahead of every local (43 words); `int` and `u32` give the original. In a straight run of
stores MWCC loads each constant once and colours the constant registers in first-use order, so the position of the bit-field
flag stores in `sys_core_init` (the scene-state reset) decided 59 words: the original stores the flags between `scene_stack[0]` and
`flag_fade_color`. Four flag setters (`sys_paused_set` and its siblings, `g_sys.flag = on != 0;`) fold the `srwi` of the `!= 0` test into
the bit insert (`rlwimi r0,r3,4,28,28`); GC/1.3.2 only does that under `-proc 601` or in GC/3.0a3 and later, never at `-proc gekko`
with any source form tried, so they stay unmatched. A slot narrowed in the parameter's own register (`clrlwi r30,r30,24`:
`sd_play_a`, `sd_play_b`) is an unsigned parameter wrapped to the bank size, `u32 slot` with `slot %= 256;` (a bank holds 256 sounds):
the modulo stays a definition of the parameter where it is written, while `slot &= 0xFF;` is forwarded into every use (rules in the
next paragraphs). `sd_group_sound_fade` takes `int slot` with `slot %= 256u;`: its loop compares the slot with a signed field (`cmpw`),
which an unsigned parameter would turn into `cmplw`, and the unsigned wrap stays in the parameter's own register as the `%=` does.

Loops over a table inside a struct are written as explicit pointer walks in the original (`ap = adef->place; for (i = 0; i < 0x14;
i++, ap++)`), even where an index would do, and the scene loader `model_load_scene` uses a separate pointer per `switch` case.

Literal pools: `.rodata` holds strings (`-str reuse,readonly`) interleaved with float literals in first-use order. Local aggregate
templates are created at parse time (reverse function order under `deferred`). A function that references three or more objects of
one section already defined in the unit gets one `lis/addi` anchor and displacements; otherwise each object is addressed by its own
symbol. `extern const` lets loads move, and a `const` table used before its definition lands in `.data`.

Float literals are pooled when a function is compiled (literals of dead branches and of uncalled `static inline` helpers create
nothing), but the initialiser template of a local aggregate is created when its declaration is parsed, even if the local is never
used and gets no code. The effect modules' `.rodata` shows both: every module of the pool-prefix family (157 of 233) ends its pool
with an unused 0x1C-byte template block (`GXColor {0, 0xFF, 0, 0xFF}`, `Vec {0, 0, 0}`, `Vec {0, 0.1, 0}`) right before
`_unresolved`'s own literals, which is three unused initialised locals at the top of `_unresolved`; and in the swirl family the
module's own start-state function was compiled after `_unresolved` (its new literals end the pool), while a fixed run of start-value
literals right after the common prefix comes from the family's library default start state, which nothing calls (stripped). So the
original module sources defined their own tuned start state at the bottom, after the entry points, next to an unused library
default. A function placed in `.text` right after `_unresolved` is a sign of this.

MWCC keeps the source operand order of a comparison against a constant that needs a register (`0xFFFF <= w->stage` gives
`cmpw rK, rX; bgt`, `w->stage >= 0xFFFF` gives `cmpw rX, rK; blt`). A running angle that the original wrote as an index product
(`a = i * K`, `j * K1 + k * K2`) is strength-reduced into an induction variable created before the loop's pointer variables (high
callee-saved register), unlike a hand-written accumulator (`a += K`). `0.0f + x` is folded unless the zero is a variable.

Chained assignments store the rightmost target first: `c[1].x = c[2].x = h;` stores `c[2].x`, then `c[1].x`, and the effect library's
corner, colour and alpha stores (debris, cones, halos, loops, twists, prisms, blur, tails) only match with the original's chains (corners
often in x, z, y order). A named local changes colouring order against compiler temporaries: `segs = n * 4 + 1` declared after `n`
(discs), `sc = beam->scale` declared after the other floats (beams, tails), a quotient temp `f = size / (f32)(max - flat); sa = f * life`
(kites) each moved a value into the original's register. The address of an array element on the stack (`Vec pt[2]`, `&pt[1]`) is
computed once and kept in a callee-saved register, which a separate `Vec` local does not do; that is how the modules that fetch two
target positions show their `Vec pt[2]`.

A `const` static's load can be moved above the stores before it; a writable static's load cannot. The effect modules' spawn blocks load
their colour tables right after the preceding field stores, so the original's colour templates are writable objects, yet they sit in `.rodata`
with the literals. The likely source form is a C99 compound literal at each use (`w->tails[n].color_a = (GXColor){ 0xC0, 0x08, 0x18,
0x80 };`): MWCC places it as an anonymous `.rodata` object, one per literal (equal colours used twice are two objects, as in the
retail pools), and treats it as writable. It needs no section pragma, which fits b176, b177 and z098, whose `_unresolved` keeps its
own `switch` jump table in `.data` (a `#pragma section data_type ".rodata" ".rodata"` would move that table to `.rodata`). Every one
of the 233 retail modules has `_prolog` at offset 0, `_epilog` at 4 and `_unresolved` after them while their literals come last in the
pool, which is what compiling the entry points into `.init` and linking `.init` in front of `.text` gives (MWCC's default section
pragma, `config/GYFEA4/module_init.lcf`). Some draw loops declare a corner array one element short (`Vec c[3]` written up to `c[3]`): the
fourth corner lands on a dead matrix next to it in the frame (`fx_loops_step`, `fx_twists_step`; an original bug, harmless on the
console).

Integer division and remainder by a variable compile to `divw`/`divwu` (constants become multiplications), so a divide-by-zero in the source is silent on the console. The game code, the sound driver and HSD use `GAME_DIV`/`GAME_MOD`/`GAME_DIVU`/`GAME_MODU` (`include/game/gdiv.h`, sites and verdicts in 7.1). The effect library writes every integer division whose divisor is not a non-zero constant as `FX_DIV(a, n)` / `FX_MOD(a, n)` (`include/effect/lib/fxdiv.h`): the plain operators on CodeWarrior (object files byte-identical), named so that each such site is known to keep the console's result for a zero divisor (quotient 0 or -1, remainder = dividend). A scan of every `divw`/`divwu` in the compiled objects and in the original module objects gives the same count per function wherever C exists, so a new body only needs the macro where the original object has a `divw`.

`.bss` order: uninitialised globals come in reverse order of definition (statics: first use, including uses in stripped functions),
`= 0` scalars first, and `= {0}` arrays go to `.data`.

Other facts: bit-fields fill from the most significant bit. Structs under 8 bytes return in `r3`. `crclr cr1eq` marks varargs calls
(`snprintf` needs a prototype). The sound units are built with C++ exceptions on (extab entries on every function with a frame; the
unwinder needs the hidden pragmas `exception_terminate` and `extab_padding`) but contain no destructors or `try`. Game data tables
are `-O0` data-only units where the compiler would pad objects (`card_tables.c`). Among PowerPC specifics, the `psq_st/psq_l` pairs
that save float registers in effect modules are compiler output, not hand-written, while the paired-single math in `math.c` is
hand-written `asm`.

GC/1.3.2's back end is GC/2.6's: the pass driver and the code generator are the same code at shifted addresses, with the same internal
structures (from the compiler binaries). Functions that compile to the same bytes under both go through identical passes,
so where the two versions disagree (`fx_line_quads`, the wave line quads, 2.6 is 256 words off) the difference lies in individual
optimisations, not in the pipeline. One such effect, seen in GC/1.3.2's own pass dumps of `fx_line_quads`: the back end runs copy
propagation twice there, and each run removes one link of a chain of copies (return register to the call's result value, that to
`s`, `s` to `dy1`). So a copy written in the source (`dy1 = s; dy1 *= w1;`) uses up a run that would otherwise have removed the
compiler's own copy of the call result (`s = math_sin(...)`). That copy then stays a register value of its own until allocation, where it
interferes with every value live across it and is merged back into the return register. No instruction is left over, but the extra
interference changes which saved registers the line widths get.

Two more GC/1.3.2 back-end rules from the same dumps. (1) The copy-propagation rule in detail: in each run a copy is
removed only when none of its uses is itself a copy, so leaf copies go first and a chain loses one link per run from the bottom (all
sibling leaf copies of one value go in the same run). A copy whose source is clobbered before a use (the result of the first
`math_sin` across the second call) is never removed. The front end flattens copies of copies (`dx1 = c; dx3 = dx1;` reaches the back
end as two copies of `c`), and inline helpers' return values and parameters are substituted at inline time, so source code cannot
build a chain more than one written copy deep below a variable. Also: copies of a parameter are flattened the same way
(`wk1 = k; wk0 = wk1;` becomes two copies of `k`'s parameter register), so with two propagation runs before allocation a copy survives
only at the top of a three-link chain, and the only link the front end cannot see is a call's own result temp: in practice the only
surviving FPR copies are call-result copies (and parameter copies of values live across calls). After allocation nothing else removes
instructions: the allocator deletes coalesced copies and the post-RA peephole only rewrites operands. (2) A long straight-line block is cut into two basic blocks at a
statement boundary as soon as its initial-code instruction count passes 100 (`fx_line_quads`' output stores: 100 after `out[9]` keeps
going, 101 cuts there). The cut changes what each block's scheduler sees but did not change the order of the earlier instructions.
A call ends the initial block, so the count restarts after each call (`map_engage_init`). Reading a global field back right
after storing a value to it (`s.image = call(); im = s.image;`) costs initial-code instructions (`lis`/`addi`/`lwz`) but the backend
forwards the stored register, so the final code is the same as `im = call(); s.image = im;`: only the block cut tells them apart.
A local `MapScene* g = &g_map;` is copy-propagated away by the front end in a function without loops (every access becomes
`g_map + K` again, and the backend's CSE builds a fresh `lis`/`addi` base in each block after a call); in a function with a loop it
stays a real variable, so one callee-saved base serves the whole function across the calls (`map_sel_panel_init`: the
`g` local alone or the loop alone change nothing, both together give the target's single `r31` base).
The front end's loop pass gives each array loop a pointer induction variable initialised from the array's address, and a later
front-end CSE shares that `&array` initialiser between loops (one `addi` kept in a callee-saved register, the later loops start with
`mr`). It only shares it between loops whose counters have the same type: an `s32` (`long`) counter's initialiser does not match an
`int` counter's, so that loop rebuilds the address (`map_spawn_units`: the node loop's `s32 b` between two `int` loops).
The same front-end pass hoists a loop-invariant expression of locals (`idx / 8`) out of every loop of a nest, to the outermost
preheader; an expression that reads memory (`(g_map_camera.cycle_index - 1) / 8`) stays in a loop that stores, and the backend's own
code motion then moves it one level only (to the inner loop's preheader, inside the outer loop) and CSEs the load with an earlier read
(`map_cam_cycle`'s unit-flag loops).
That backend code motion (the second one, after the late peephole-forward and CSE passes) has a size rule (decoded at
`0x56F4E4` of the GC/1.3.2 `mwcceppc.exe`): an invariant instruction in a block that does not run on every iteration (an `if` or
`else` arm) is moved to the preheader only when the loop holds at most 25 instructions at that point (the sum of its blocks'
instruction counts, dead instructions included); in a bigger loop only the blocks that run every iteration are hoisted from. Dead
normalising instructions count: storing `hp - dmg` (`int dmg`) into a `u16` field leaves a dead `rlwinm` after the `sth` is forwarded
to the `subf`, which made `map_script_step`'s 3-monster HP loops (cases 20 and 21) 26 instructions, so ours keeps `li 1` and the
`0x4330` conversion constant inside them where the original hoists them. The original's form: `u16 dmg = (f32) hp_max * frac;`
(an implicit float-to-`u16` conversion), `if (hp > dmg) field -= dmg; else field = 1;`. Every store of an `int`-typed result into a
`u16` (`*p = *p - d`, `*p = d`, `*p = (u16) d`) gets a normalising `rlwinm` in the initial code; only a compound assignment whose
right operand is already `u16` (`*p -= (u16) d`, `*p -= *q`) has none. And a `u16` local assigned from a float conversion is kept
unnormalised (the raw `lwz` of the `fctiwz` slot): its compare normalises a copy (`clrlwi rT,rD,16`) and the subtract reads the raw
register, where a `u16` local assigned from an `int` (`u16 d = (s32) f`) is normalised in place. MWCC's code generation also flattens a sum of products:
`a*K1 + b*K2 + c*K3` is emitted as `(b + c) + a`, the parenthesised `a + (b + c)` as `(c + a) + b`.

The GC/1.3.2 instruction scheduler in full (decoded from the x86 and reproduced on 1,047 dumped blocks). It is a list
scheduler for one basic block at a time on the PowerPC 750 model (two picks per cycle). It runs twice: before register allocation on
every block of more than two instructions except the prologue and epilogue blocks, and after allocation only on blocks the allocator
changed (a deleted coalesced copy, a deleted dead instruction or spill code clears the block's "scheduled" flag; storing an
`s32` into a `u8` field emits a truncating `rlwinm` whose `stb` is later forwarded to the untruncated register, and the allocator's
deletion of that dead `rlwinm` reschedules the block, so a target block that kept its pre-allocation order stored a value that was
already `u8`; a float expression assigned straight to a `u8` field, without an `(int)` cast, has no such `rlwinm`,
while `(int) f` before the store leaves one: `map_radar_update`'s marker alpha) plus the prologue and epilogue; every other block
keeps its pre-allocation order to the end. A block-merge pass just before the first run joins straight blocks and drops a branch to
an empty pad, so a two-instruction block left by it (a loop preheader `li i,0; mr iv,p`) is never reordered. Dependences: a
register definition precedes every later use (edge latency = the producer's latency) and every later definition; a use precedes later
definitions (latency 0 for GPRs, FPRs and CR fields); r2, r13 and unused r0 operands are ignored. A load precedes the later stores it
may alias, a store the later loads and stores it may alias (the alias objects: a whole object, an object with an offset range, or a
set). Calls, branches and serialising instructions (`mtctr`, `mflr`, `mtlr`, `mfcr`, CR logic) are barriers. Choice among ready
instructions: latest start reached, then more successors made ready (anti-dependence edges count), then greater height, then a class
byte of the opcode table (copies `mr`/`fmr` 0, stores 1, arithmetic 2, loads 3, `li`/`lis` 4: lower first), then list order. 750
latencies used: loads 2, single-precision FPU ops 3, double `fmul`/`fmadd` 4, `fdivs` 17 and `fdiv` 31 (they hold the FPU's first
stage the whole time), `mulli` 3, `mullw` 5, `divw` 19, compares 3, `mtctr` 2. An integer op cannot issue into the one free integer
unit when it touches the register defined by the instruction in the other unit or by one that left a unit that cycle; two stores
cannot be back to back in the load/store unit's second stage. Consequences seen so far: a value copy that the allocator later deletes
makes its block run through the scheduler a second time with physical registers, where anti-dependences on reused registers change
the "successors made ready" counts (`fx_line_quads`' sine copy); in a long FPU divide chain an FPU-only instruction (a parameter
`fmr`) can issue only when the divider frees up, so its slot is fixed by the divides, not by the source order.

The backend's peephole-forward pass sinks an in-place `addi rN,rN,K` down its block and folds `K` into the displacement
of each later load or store based on `rN`. It stops at the first instruction that defines register number `N` in either class: it
compares the numbers without the register class, so a float load into `fN` ends the sinking as if `rN` were redefined. The
uses after the stop keep `rN + K`, and the backend CSE then reaches the original value through a copy (`mr`). Whether this happens
depends only on the virtual numbers: a frontend temp's GPR number is the count of named locals plus the frontend temps created after it,
FPR fresh numbers start after all frontend float variables. In `map_engage_step` the two `map_unit_enter_base` inlines had the same
code, but the side-0 one stopped after seven of its eight `base` loads (`r54` against `f54`) until one more named local (`ArmySlot* sa`)
moved every temp up by one. Also seen there: a 4-byte struct copy computes the store address before it loads the value, where a `u32`
store loads the value first. `MapUnit.ring_color` is a `GXColor` (RGBA `10 80 10 20` player, `80 10 10 20` enemy, `80 60 10 20`
neutral), like the pointer's ring colour.

GPR colouring order in MWCC GC/1.3.2 (`map_draw_3d`): the small group of values coloured first, right after the pool
anchor and the hoisted bases, is the second simplify sweep. A value whose neighbour count is still K = 29 or more when the ascending
sweep reaches it (the 12 volatile machine registers count, and higher-numbered neighbours are not pushed yet) waits for sweep 2 and so
takes a high saved register. A loop counter that is a later web (an `@` temp) live across an inner loop full of short-lived copy temps
reaches exactly 29 and lands there; one interfering value less puts it back in sweep 1 and it is coloured last.
Range-split webs of reused locals (`map_script_step` dump): the frontend numbers the later webs of each local as one
group, and the groups come in the order of the locals' first use in the function (the first-used local's group is numbered highest,
just below the CSE temps): in `map_script_step` `op` (assigned before the `switch`), then `cmd` (first case), then `i` (first loop).
Since the top sweep colours in descending vreg order, which variable a loop counter belongs to decides whether it is coloured before
or after the command pointers of the other cases. A float-to-`s32` conversion written at both uses (`math_sin((s32) (...))` twice,
the `range_ring_init` form) is one frontend CSE temp, numbered above every split web; the same expression with `(int)` is not CSE'd
(6 words longer).

Range-split temps of reused locals in MWCC GC/1.3.2 (probes dumped with map.c's flags). (1) The frontend splits a
reused local into webs one variable at a time, in the order of each variable's first reference in the body (not declaration order;
an early assignment that copy propagation later removes still counts as the first reference). (2) Within a variable the webs are
taken latest-ending first (by their last occurrence), each getting the next `@` number; the web that ends earliest keeps the
variable's name. That is not always the first web in source order: a counter whose first loop's value is read after a later `if`
block (`for (i...) ...; if (x) { for (i < n) ...; i = 0; do ... } test(i / 4)`) gives the name to the short loop inside the block.
(3) The backend numbers `@` temps in reverse `@` order above the named locals (named locals are in reverse declaration order;
frontend CSE temps, which have lower `@` numbers, get the highest vregs). So among one variable's temps the latest-ending web has
the highest vreg, and the temps of the first-referenced variable lie above those of later variables. (4) Zero sharing: an `@` temp's
`= 0` is merged with earlier zero stores (`spr.draw_count = 0; spr.blend = 0;` and a later-web counter share one `li`); a named
local's `= 0` never is, whatever the form (fresh counter, `k = s.f = 0`, `k = s.blend`, `s.f = k` after `k = 0`: all keep their own
`li`). A later web whose earlier web was copy-propagated away is not a temp: the remaining web is the named one.

Inlined helpers and chained copies (`map_draw_3d`). (1) The locals of an inlined `static` helper are numbered
above every loop IV of the caller (the frontend creates them first), so the allocator colours them before the caller's loop
values; a target whose inner-loop counters take high registers ahead of that loop's pointer IVs is an inlined helper with its
own counters (`map_draw_3d`'s unit-ring and pointer-ring loops, the second with its own `MapScene* q = &g_map`). Among the
helper's locals the declaration order counts (`int side, i, k` there). (2) `a->pos = b->pos = c.pos;` stores `b`'s words
and reloads them for `a` exactly like two statements, but without the frontend CSE temp for `&b->pos` that two statements
make; that temp is one more neighbour of every value live across the copy (here it pushed loop 2's counters to K = 29).
This lever needs a unit whose inline mode inlines: `battle.c` is `-inline off,deferred` (built with `-inline deferred`,
`battle_draw_hud` and `battle_popups_draw` inline HSD's `HSD_CObjGetViewingMtxPtrDirect`, which the target calls), so a
repeated block there is a macro over the caller's locals. Within such a macro a value kind may have its own local: in
`battle_affinity_drift` the upward sum in `u_` (declared last), separate from the downward `r_`, lets the first
expansion's sum web keep a name (numbered below `t_`), as the allocator simulation required.

Loop counter types: the frontend shares one temp for the start address of several loops' pointer IVs over the
same array only when the loops' counters have the same type (`int` and `s32`/`long` loops are kept apart), and a counter
passed to a parameter of the other type gets its own converted IV. The side index of the army code is `s32` throughout:
`army_slot_get(s32 side, int slot)` and the side counters of its callers in `map_spawn_units`, `scene_register_assets` and
`map_stage_setup` (with an `int` parameter the latter two lose their match).

Long straight-line blocks are cut by instruction count (`map_script_step` dump, GC/1.3.2): the backend starts a new basic
block at a statement boundary once the current block holds more than 100 instructions of the *initial* code (before CSE and copy
propagation remove the redundant ones). In case 45's third branch the block held exactly 100 when the `target_y` statement began, so
it was not cut there and the pre-RA scheduler hoisted that statement's `&g_map_units + 48` base to the block's top, where it
interferes with a live base and takes another register. The cut therefore depends on how many initial instructions earlier
statements generate: `x |= 1` computes the address once, `x = x | 1` twice (CSE'd later, same final code), which was the one
instruction the original had more. Block cuts at a call (`bl`) and at labels are the usual ones.

Inlined-call arguments (`map_draw_base_list`): an argument expression of an inlined helper (`map_refill_affordable(g->menu_item)`)
becomes an inline-time temp with its own vreg number; writing it as an assignment to a named local (`map_refill_affordable(i = g->menu_item)`)
makes the parameter a web of that local instead, which changes only that value's register (r22 to the target's r28/r26 here; refused
as a source form when the local is never read, so the original's reason is still unknown). A field
re-read (`260.0f + g->trail_pts[0].x`) in place of a reused local `f` removes one of `f`'s webs and renumbers the FPRs of a whole block.
Dumps of both forms (GC/1.3.2): the mechanism is the argument's type, not a named local. When the argument has the parameter's
own type (`u8` field into a `u8` parameter) the inliner's parameter temp (`@7143`, a frontend temp, vreg 152) is the `lbz`'s destination.
When the argument is an `int`-typed expression (`i = g->menu_item`, but equally `(int) g->menu_item` or `g->menu_item & 0xFF`), the parameter
is assigned through a conversion (`clrlwi`, removed again after allocation since `lbz` already zero-extends), so the `lbz` lands in a
backend expression temp numbered at the call's codegen point (vreg 1056, just before the inline body's `lis g_map`). A backend temp is
coloured earlier, which gives the target's r28/r26. The allocator simulation reproduces the target for any number from 796 to 1056 for
that node. So the original passed an `int`-typed value here; a named `int` local (`j = g->menu_item; f(j)`) does not do it (the local is
substituted, its web is numbered low).
Which types make that conversion: only an argument wider than the parameter. A `u8` value into an `int`
parameter (widening) binds the `lbz` to the parameter temp directly, like the same-type case, also when the `int` parameter is then
narrowed inside the body (`skill[(u8) slot]`, or a nested `refill_cost(slot)` with a `u8` parameter). A byte-aligned 8-bit bit-field
(`u32 x : 8`, `u16 x : 8`, `unsigned int x : 8`) compiles exactly like a `u8` member everywhere, including as an inline argument (MWCC
treats it as a byte member); `int x : 8` and an enum bit-field are signed (`extsb`). `const`/`register` on the parameter changes
nothing; a K&R definition with an unprototyped declaration stops the inlining of `refill_cost` (not usable).

No inlining at all in `-inline off,deferred` units (toy compiles and `battle.c`): under `-inline off` even an explicit
`static inline` function is called with `bl`, while `-inline deferred` expands it. `battle.c`'s mode is proven by the target, not
just untested: its two calls to the HSD header inline `HSD_CObjGetViewingMtxPtrDirect` (`cobj.h`) stay `bl` in the original, and
`-inline deferred` expands them (the HSD units built with inlining, `lobj`/`shadow`/`tobj`/`displayfunc`, have no call). So the
inlined-helper and inlined-argument mechanisms cannot exist in `battle.c` (nor in `model`, `thp`, `ui`, `card_menu`,
`event`, `text`, `title`): a value whose dump number fits only an inline-time temp has another cause there.

Pointer steps in the frontend (`map_heal_affordable` dumps, GC/1.3.2): code generation for `p = <expr>` writes the
outermost operation straight into `p`'s register, so an in-place `add rX; addi rX,rX,12` needs two separate definitions of `p` to
reach code generation. Two frontend passes usually merge them first: copy propagation folds a plain second assignment
(`p = p + 12`, `&((T*) p)->field`) back into the first, and add propagation, which runs after constant propagation, deletes
`p += c` and rewrites each later `*p` as `*(p + c)` (a `lwz 12(rX)` displacement; a constant-valued local step `n = 3; p += n` is
propagated first and folds the same way). `if (p != NULL) p += c` survives as a conditional assignment
(`p = p != 0 ? p + c : p`), which keeps both definitions in one register but also keeps the compare.
Also: add propagation also folds an integer step (`uintptr_t a; a += 12;` read as `*(void**) a`), a step
inside an auto-inlined helper and an inlined argument `f(p + 3)`; it is blocked only by a non-deref use of the stepped
value (a copy into another variable, after which forwarding merges the two definitions instead). Guards whose value is
known at compile time (`if (1)`, an inlined constant argument, `u8 >= 0`, `(u32) p >= 0`) are folded before add
propagation, while `!= NULL` on an array-element address and `u8 <= 255` stay as compares.

Coalesced nodes stay in neighbour lists (`battle_popup_draw` dump and allocator simulation, GC/1.3.2): when a
value is coalesced into an argument register by its copy (`mr r5,msg`), MWCC keeps the coalesced node in the neighbour lists
of everything live across it and never removes it there, so it raises the effective degree of those values for the whole
simplify. Un-coalescing such a copy (a value that stays live across the argument copy) can therefore reorder the simplify
sweeps of unrelated values. The declared type of a 16-bit local also shapes the pre-RA order: `s16 code = text_space_code() |
0x2000;` puts the store index `slwi` before the `ori` where `u16` puts it after (the `extsh` it adds is dead and deleted after
allocation).

A load decremented in two statements is one node less (`battle_turn_step`): `v = bm->energy; v--;` gives the same `lbz; addi` as `v = bm->energy - 1;`, but the loaded value belongs to `v`'s web, while the one-statement form gives the load its own backend vreg. In a big function this one node changes which values the first simplify sweep can remove (a value with K = 29 neighbours becomes removable), and so the whole saved-register permutation. A call result assigned to a variable (`sk = f()`) is always a backend copy `mr rN,r3` that copy propagation keeps (the variable's own node disappears), whatever the variable's scope or declaration place.

A narrowing cast is a back-end value numbered where it is first generated (b017 `fx_b017_rings_a_draw`, GC/1.3.2): the ring draw keeps `c = i * w->ba.dv - tsv` in an `s32` and writes `(s16)c` at each use (`d = (s16)c + dv;` after the colour stores, `(f32)(s16)c` in the quad loop). The back end shares one `extsh` among the uses, and that value's vreg is created at the `d` statement, after the colour loads, so the allocator colours it after them. Assigning the same value to an `s16` local puts the `extsh` into the local's low named-local vreg instead, whatever the statement's place. The sibling ring draw `fx_b017_rings_b_draw` has the same order (`d = c + dv` after its colour block).

Copies into a join survive copy propagation (`fx_line_quads`, GC/1.3.2): an inline whose return
expression is another inline's call (`fx_atan2` returning `fx_atan2f(y, x)`, which returns `(f32)atan2(y, x)`) assigns
the inner return value to the outer return temp by a copy; that temp is a join of the helper's three return paths, so
neither copy-propagation run can remove the copy. The allocator coalesces it (no instruction left; a block of two
instructions or fewer is never rescheduled, so nothing moves) and the coalesced node stays a neighbour of every value
live across it. A one-level inline (`return (f32)atan2(y, x);`) loads straight into the return temp and has no such
node. Copies whose source is a machine register (a parameter's `fmr f34,f3`, a call's double result `fmr f79,f1`) are
kept by the first copy-propagation run even when no use is a copy and removed by the second. Section placement: MWCC
puts a function in the code section current at its first declaration, so a header prototype seen before a module's
`.init` pragma sends a function defined after the pragma to `.text`.

Loop-invariant CSE temps and struct-field temps (b159 `_unresolved`, GC/1.3.2). The frontend loop pass gives
every CSE temp that a loop uses a per-loop copy in the preheader (`@2310 = @2319` for `&v.y`); the backend copy
propagation deletes it unless one of its uses is itself a copy (an argument move, an inline's `return x;`), and then the
copy reaches the pre-RA scheduler as a third preheader instruction and is coalesced away by the allocator. A float
expression written out at two sites (`dv.x * dv.x + dv.z * dv.z` in a call before a loop and in `fx_sqrtf(...)` inside
it) becomes such a CSE temp. The fields of a non-address-taken struct local (`Vec dv`) are register temps numbered above
the CSE temps (coloured before them), which named `f32` locals never are (they are numbered below every `@` temp).
The per-loop copies are seen in the dump; the struct-field numbering is inferred from the result (`Vec dv` gives the
target's colours exactly where `f32 dx, dz, d` swap the sum and `dx`, and inline return temps for `dx`/`dz` gave the same
colours in a probe), not yet read in a dump of the final form.

Inline-helper locals reused for two jobs (the bolt bodies, GC/1.3.2): the split-web rule applies to
an inlined helper's locals too. The bolt path helper's `n` holds the segment count first (`n = hx->n - 1;`, the divisor
of the three step components) and then the random range (`n = (s32)(200.0f * ...)`); the count web ends first and keeps
the inline-time number, so the range is a split web numbered after every loop temp. Without the reuse the range is an
inline-time temp numbered above the draw loop's temps, which takes its saved register (r20) away from the draw counter
of each bolt body and swaps the counter with the induction pointer. The `hx->n - 1` for the step is then no CSE temp; the
loop bound `k < hx->n - 1` stays a re-read of the block. All three bolt bodies (`fx_bolts_step`, `fx_cbolts_step`,
`fx_vbolts_step`) share the helper, and all three came out exact from this one change: the retail library had it.

The sound driver's sound-fade pair takes the slot byte in the callee (`sd_group_sound_fade`/`sd_sound_fade`,
GC/1.3.2). `sd_group_sound_fade(int group, int slot, ...)` has an `int` slot for every caller (`sd_seq` passes a voice's
slot word as is) and masks it itself; `sd_sound_fade` splits the id as `(id & 0xF00) >> 8, id & 0xFF`. An inlined callee
that writes its parameter gets a parameter temp assigned at the call site, before the inlined body runs (here before the
body's `OSDisableInterrupts`), from the argument expression; when the callee does not write it, a converted argument is
substituted into the body and narrowed at its first use. In the standalone body the frontend would forward `slot &= 0xFF` into
the loop compare and hoist it as a loop-invariant `@` temp; the original's wrap (`slot %= 256u`) stays in the parameter's own vreg.

CSE-temp numbering, narrow locals and the two-step global load (`sd_play_voice`, GC/1.3.2). (1) A frontend CSE
temp is numbered where its second occurrence is found, not at the first read: `vp = v->vpb;` early and a second `v->vpb`
read later get an `@` number after any CSE whose pair completes in between (`pn`/`mv` re-reading `v->pan`/`v->mix_vol`), so
the order of the second reads decides which pointer is coloured first. (2) A `u16` local assigned an `int` expression
(`vl = (... & 0x3FFF) << 2`) ends in a truncating `rlwinm` that the peephole folds into the expression's last backend temp,
so the value lives in a high-numbered backend temp (coloured first); an `int` local keeps it in its named vreg (coloured
after the other named locals). (3) `mv = vol; if (vol == 0xFFFF) mv = snd->volume;` writes the zero-extension straight into
`mv`'s named vreg; `if (vol == 0xFFFF) mv = snd->volume; else mv = vol;` makes it a backend temp numbered at that line.
(4) The post-RA peephole folds `addi rA,rB,sym@l; lwz rC,0(rA)` into `lwz rC,sym@l(rB)` only when `rC != rA`; the retail
`addi rA; lwz rA,0(rA)` pairs (sound units' `g_sd` loads) are a colouring result, not a source form.

Promoted struct fields are early `@` temps (b104 `_unresolved`, GC/1.3.2). A local `Vec` whose address is
never taken (or is only passed to an inline helper) has its fields promoted to registers; each field becomes an `@` temp
numbered at promotion, after the inline-helper locals but before the split webs of reused locals, in field order (x, y,
z: the z field gets the lowest vreg of the three). So three floats held as `deg.x/.y/.z` sit above an earlier helper's
split web, where three named floats (always numbered below every `@` temp) cannot. b104's original keeps the strip angles
and the twist direction in such Vecs; its arch helper reuses `mag` for the per-point radius.

Loop-counter names decide web numbering (z168 `_unresolved`, GC/1.3.2). Because split webs are numbered per
variable in order of first reference, the name a loop counts with is visible in the allocation: z168's original counts
its 256-byte noise fill with `j` (so `j` is split before `i` and every later `j` web is numbered above the `i` webs) and its
per-frame glow loop as `for (j = 0; j < 3; j++) for (i = 0; i < 2; i++)` (model `j`, attach point `i`), the reverse of the
other nests in the same function. Either change alone swaps the two glow counters' registers; both together give the target.

Indexed loops leave a coalesced seed copy (`hud.c` `hud_draw_msg2_wrapped`/`hud_draw_msg_wrapped`, GC/1.3.2).
A loop over `lines[j]` (array indexing, no pointer variable) is strength-reduced by the frontend into an induction pointer
`@1900` seeded from a CSE temp of the array's address (`@1903 = lines`, made at the first loop over the array and live from
the top of the function). The seed `@1900 = @1903` reaches the allocator as a preheader `mr` and is coalesced (no
instruction), and the coalesced node stays a neighbour of every value live across the loop, one more than a
hand-written `HudLine* ln = lines; ... ln++` gives with the same instructions. The HUD's wrapped-message draws index their
line table this way: the extra neighbour pushes the `(f32) y` conversion into the allocator's second simplify sweep, which
H2 had shown to be the whole remaining difference. Write such loops with array indexing unless the target's pointer is a
real variable. The seed copy exists only when a CSE temp of the array's address is live before the loop: the title
menu's `f32 pts[3][4]` (a local initialised from the pool and adjusted through `r1` offsets) has none, so its indexed loop
leaves no coalesced node (dumped). There the original mixes the forms: `title_draw_hud`'s down-counting row loop walks
a named `f32* p` (`p -= 4, j--`, the latch order the target shows) and the next loop indexes `pts[j]`; the named pointer
still changes the node set (118 to 113 words), because it replaces the frontend's own induction temp.

Coalescing keeps the lower vreg number (z175 probes and the `build/diag` dumps, GC/1.3.2). Of 678 coalesced
GPR pairs in the batch dumps (304 of them a variable and a codegen vreg), every one is merged into the lower-numbered node:
`mr r92,r91` leaves `r91`, `mr r45,r207` leaves the variable `r45`. So a copy can never give a variable (named local,
block-scope local, frontend `@` temp or induction temp, all numbered below the pool anchor) a codegen number. Every
loop-carried value is one of those variables or a backend strength-reduction IV (numbered after all codegen): nine
probe loop shapes (unknown start, `while`, chained zeros, named walking pointers and step counters, block-scope pointers,
a pre-taken array address) gave no other kind. When the loop start is unknown, the frontend computes the seed straight into
the induction temp (`mulli; add iv,w,t`), without a copy. What a coalesced copy does add is a ghost: the merged node stays a
permanent neighbour of everything live at the copy, and each inlined helper call leaves one through its parameter copy.

When the allocator coalesces a copy (`battle_popup_draw` dumps plus every copy in the 845 `build/diag` dumps,
GC/1.3.2, GPR and FPR alike). A copy `mr a,b` is coalesced only if (1) the two do not interfere, (2) they are not two
physical registers (a value already merged into `r3` cannot also merge into `r5`), and (3) when both are virtual, neither
is a source variable: two temps (backend temps and frontend `@` temps: CSE temps, inlined helpers' locals, the later webs
of a reused local, an `?:` result) merge freely, but a named local or parameter that keeps its name merges only into a
machine register (`msg` into `r5`, the `icon` locals into `r3`, a float `d` into `f1`), never with another virtual
register. Survey: of the virtual-virtual copies between non-interfering nodes, 20 temp-temp copies were all coalesced and
all 9 involving a named local were refused; the only other refusals were physical-physical after an earlier merge. Copies
are visited in code order (first come, first merged), and the lower vreg number absorbs the higher. So a named local that
looks coalesced (same register on both sides) only got the same colour by chance (`x5_lim_x2` in the vz bodies: `x2` r40 and the
result r59 are separate nodes, both coloured `r3`), and each `?:` (every `EFFECT_MIN`/`EFFECT_MAX`) evaluates into its own
temp whose copy into the result is a coalesced ghost; assigning a `?:` to a named local leaves the copy as an `mr`. A clamp
written as an if/else with plain assignments (`if (MAX(left, 16) < lim) { n = 16; if (left > 16) n = left; } else n = lim;`)
has no inner `?:` temp: the same instructions with one ghost fewer, which closed `battle_popup_draw` (its `count` needed
exactly one neighbour fewer at simplify sweep 4; doing the same to all three case-5 clamp temps overshot and swapped
`count` with `b`).

Offset-0 fields and call-result copies (z008 dumps, GC/1.3.2). (1) The frontend hoists and CSEs a loop-invariant
read of a local array field only through an address temp: `ln[0].z` becomes `@1935 = ln + 8` and `@1958 = *(@1935)` (an `@`
temp, low vreg), but `ln[0].x` at offset 0 is `*(ln)`, a variable-like access it never CSEs, so the read stays a backend load
numbered at its codegen point. Named copies (`x0 = ln[0].x`), pointers (`Vec* a = &ln[0]`) and index tricks all fold back to
`*(ln)`, except (the original's form) a named copy followed by a store into the same array before its
uses: `x0 = ln[0].x; ln[1].z = ...;` is not propagated, so the start x is `x0`'s web (named-local vreg) and z008's crack
loops match. (2) Every `x = f();` starts as `mr rT,r3; mr x,rT`. Backend copy propagation (pass 03) normally removes the second
move (`title_update`'s `trig`), so `rT` becomes `x` and the result is `mr x,r3` even when the next call's `li r3` is
scheduled right after; when the move survives (z008 `fx_bgd_chips_step`, where `t16`'s only uses are copies into `tex`
inside the loop) the scheduler puts `li r3` between the two moves and the allocator emits `mr r0,r3; ...; mr x,r0`.
(3) The original keeps the three texture lookups in a local array, `GameTexBuf* texs[3];
texs[0] = asset_get_image(...); ...; tex = texs[0];`. The array is never address-taken, so it is promoted to registers
(three saved GPRs, no frame bytes), and its elements reach the back end without the surviving result copy: `mr r30,r3`
comes straight after the call, before the next `li r3` (the same shape as `movie_draw`'s `int v[2]`). (4) Repeated
values in one case of a switch (`-s * 1.5f` stored to two corners) become frontend CSE temps, numbered in reverse; a
chained store `c[0].y = c[1].y = -s * 1.5f;` computes the value once, so it is a plain back-end value numbered in code
order, and the volatile FPRs of the case come out the other way round (chips cases 5-7: `fneg f2`, products f0/f1).

Where the store barrier above applies (map.c probes, GC/1.3.2). Any store blocks the propagation of a named
copy of a memory read, not only one into the same array: `j = g->menu_item;` followed by stores into the local `GXColor c`
(address-taken stack object, cannot alias `g_map`) keeps `j` as its own web and one `lbz` serves both later uses. It does not
block the forwarding of an address computation: `pdata = (void**) &units[k]; g->menu_flags = 0; pdata = &((MapUnit*)
pdata)->data;` is still merged into one `add; addi` sum, and `pdata += 3` after a store is still folded into the loads.

Spellings that change only operand order or register numbering (`battle_turn_step` made exact without a dump): `(f32) n / 4.0f` compiles to the same `fmuls` by `0.25f` as `(f32) n * 0.25f`, but with the converted value as the first operand (the written multiply puts the constant first whichever way it is written), so the original's turn clamps divide; `b->timer--` and `b->timer = b->timer - 1` give the same instructions with the byte load numbered differently (the turn step's wait blocks use `--`); `v - 0xA1 + side * 3` keeps `v` as the first `add` operand, while `v + (side * 3 - 0xA1)` and `side * 3 + v - 0xA1` regroup to `side * 3 + v`; `p->a = p->b = expr` makes the stored value an expression temp numbered differently from a named `v` stored twice. The turn step's skill-target switch (phase 0xF) is written exactly like the item-target switch (phase 7): each mask case has its own block-scope filter local.

Byte-stride field addresses (`map_heal_affordable`, GC/1.3.2). `pdata = &g_map_units[0][k].data;` and
`pdata = (void**) ((u8*) &g_map_units[0][0].data + k * sizeof(MapUnit));` are the same address but not the same
values: the indexed form adds the field offset to the element address in a second value (`add t,base,k*800;
addi pdata,t,12`), the byte-stride form writes both steps into the variable (`add pdata,base,k*800; addi
pdata,pdata,12`), which is the original's. `(char*)`, `&g_map_units[0]->data` and `sizeof(MapUnit) * k` behave
like the byte-stride form; `(u8*) g_map_units + 0xC + k * S`, `(u8*) &g_map_units[0][0] + 0xC + k * S`, `void**`
arithmetic (`&g_map_units[0][0].data + k * 200`) and `&(g_map_units[0] + k)->data` give the indexed form's two
values. The difference is where the field offset sits. `&g_map_units[0][0].data` is an address constant
(`g_map_units + 12`) and the cast keeps it a separate operand in the final AST (`(u8*) (g_map_units + 0xC) + k *
800`); code generation for "address constant + run-time value" materialises the symbol, adds the value into the
destination and applies the constant's offset last, in place. In the indexed form the frontend has already built
`(g_map_units + k * 800) + 12`, whose outer `addi` reads a separate sum. Dumped: the in-place pair is the initial
code, and the peephole-forward pass cannot fold the `addi` into the loads because both come after a call. A toy file
(`srccat/toy_stride.c`) shows the same for any global array; on a pointer parameter `(u8*) &u->data + k * S` folds
the 12 into the later loads instead (`lwz 12(rP)`). The function already writes its monster record in this idiom
(`(u8*) *pdata + hud_mon_order(mon) * sizeof(ArmySlotMonster)`, the `ARMY_MON` macro). Frontend CSE temps of an
indexed field address at a large constant offset start the same way (`g_sd->stream[g_sd->ev_stream].f10` in
`sd_stream_arq_cb`: `add @282,..; addi @282,@282,0x1690` in the initial code, folded into the load later).

Allocator rules checked on the matched corpus of the source-pattern catalogue (801 exact functions
from map, battle, hud, the other game units, the sound driver and the effect modules; counts are pairs or cases
that agree / all): frontend temps numbered in reverse `@` order (386,443/386,443 pairs), every `@` temp above
every named local (625/625 functions), parameters below the named locals (604/604), named locals in reverse
declaration order (599/605 functions; the rest are block-scope locals), the coalesced node always the higher
number (385/385), copies between two temps coalesced unless they interfere (415/421), a named local or parameter
never coalesced with another virtual register (169 refused, 0 coalesced; 238 merged into machine registers),
constant CSE (`li` rewritten as `mr` from a register holding the constant) never into a named local (173, 0
named), split webs keep the name on the earliest-ending web (331/343). A named copy of a memory read used once
(`x = p->f; ... use(x)`) stays a web of its own when a store comes between the read and the use (195 kept, 2
propagated) and is propagated into the use otherwise (64 propagated, 3 kept); used more than once it is kept
(280/299). Three facts the corpus added: constant CSE copies are coalesced and leave ghosts, mostly where a loop
counter or induction temp starts at a constant another value already holds (`for (u = 0; ...)` after zero stores:
118 of 155 such copies), so each such loop adds a permanent neighbour to everything live at its preheader; a
read-modify-write of a bit-field (`q.hdr.flags |= 0x40000;` on the prim header's `u32 flags : 20`) loads the word
twice in the initial code (extract, then insert), CSE turns the second load into a copy of the first and the
allocator coalesces it, one more ghost per statement (48 in 28 functions); and the one temp-temp copy kind that is
not coalesced although the nodes do not interfere is a copy the backend makes and then changes in place (`mr t,n;
andi. t,t,3`, the remainder count of a loop the backend unrolls, `fx_spline3`; the other 3 refusals are dead
copies). No matched function narrows a parameter in place in
its own register (`clrlwi rP,rP,24` on the parameter's vreg before allocation: 0 in the corpus), which is the
shape `sd_play_a`/`sd_play_b`/`sd_group_sound_fade` need.

Byte parameters and declarations (GC/1.3.2 toys): the callee narrows a `u8` parameter itself at its uses
(`clrlwi`, also in place on `r3` when the argument register dies there: `skill_icon`), and a K&R definition
(`int f(s) u8 s; {...}`) compiles to exactly the same callee code as a prototyped `u8` parameter. The caller side
differs: a prototyped call narrows an `int` argument before the call (`addi; clrlwi`), an unprototyped call
(`int f();` or none) passes the promoted `int` unnarrowed. When such an unprototyped helper is inlined, the
argument's conversion to the `u8` parameter is made in the callee's parameter temp: for a `u8` field argument
that is the "int expression converted into the parameter" form (`lbz` into a temp, `clrlwi` deleted after
allocation), for an `int` argument it stays a `clrlwi` of its own instead of folding into a later
`rlwinm` the way the caller-side narrowing of a prototyped call does. Plain `char` is signed under the game's
flags (`extsb`). An empty `if` survives as a basic-block boundary only when its condition is compound (`&&`/`||`:
the short-circuit blocks are built before the empty body is dropped); a single-test empty `if` is dropped early and
leaves no boundary (the statements around it are then optimised as one block: `prim_set_blend`).

What the two ghost kinds above leave in the final code (checked on the same corpus). Every coalesced bit-field reload copy (48 of 48) is the
destination of an `rlwimi`: the insert reads and writes its destination register, so the copy of the first load
cannot be propagated away and survives to the allocator; a function without `rlwimi` (and without `ori`/`oris`/
`andi.` read-modify-writes) has none, and adding one adds instructions. Every coalesced constant-CSE copy into a
loop counter or induction temp (118 of 118) takes over a constant register that also feeds earlier uses, nearly
always stores (10 with one other use, 42 with two, 66 with three or more): in the final code one `li` serves the
stores and then starts the counter, in the counter's own register. A loop whose counter has its own `li`, or
whose induction temp starts with a visible `mr` from the live counter (both values live through the loop, so they
interfere), has no such ghost. Per-loop copies of hoisted temps need a frontend CSE or hoisted temp computed
before a loop and used inside it, with a register copy among its uses; z175 `_unresolved` has no hoisted,
seed or loop-copy temps at all (its frontend temps are 30 CSE, 33 inline, 10 induction, 9 split-web temps).

`int` and `long` copies differ in the frontend (GC/1.3.2 dumps of `sd_sound_fade`/`sd_group_sound_fade`
and a toy compile): the frontend's copy propagation replaces a later read of `b` after `b = a;` by `a` when the type
is `int`, but leaves the read of `b` when the type is `long` (`s32`), although both are the same 32-bit signed
value on this target. In the sound driver's inlined `snd_voice_fade` the parameter copies `@vol = volume` and
`@time = time` are made at the inline site; with `int` parameters the frontend turns `if (time < 5) time = 5;` into
a conditional assignment whose test reads the caller's `time` (`cmpwi r21,5`), with `s32` the test reads the copy
(`cmpwi r9,5`, the target). A mixed pair (`int` caller value, `s32` parameter) is a conversion (`ETYPCON long`)
instead, which loop-invariant code motion hoists out of the loop as an extra `mr`. So the declared type `s32`
versus `int` of a local or parameter is a real source difference wherever a copy of it is read: a value whose
copy survives in the target but is propagated in ours (or the reverse) can be a `long` declared as `int` (or the
reverse). The unsigned pair does not split: `unsigned long` (`u32`) and `unsigned int` copies are both
propagated (same toy, `cmplwi` on the source in both), so the exception is the signed `long`. It matters only
where the copy's destination is written again (an inline parameter the callee clamps, a local with a second
assignment): a named copy with a single definition (`s32 ms = marshal_step;` in `battle_affinity_drift`) is
removed by the backend's copy propagation in either type (identical code). Toy: `long b = a; h(); if (k) { if (b <
5) b = 5; } return gl(b, a);` tests `b` (`cmpwi r31,5`), the `int` version tests `a` (`cmpwi r29,5`). A related
frontend fact from `sd_group_sound_fade`: a parameter write at the top of the function (`slot &= 0xFF;`) is
forwarded into its use in the following loop and hoisted as a new temp, while the same write inside the loop
stays a definition of the parameter's own register.

Rules read from the compiler's own source (the public decompilation of the 2.x compiler; each one checked on GC/1.3.2 with dumps or
compiles):
- *Self-assignments with a constant are forwarded* (`PropagateOtherSelfAssignments` in the frontend's use-def pass): `x *= c`, `/=`,
  `<<=`, `>>=`, `&=`, `^=`, `|=` with an integer constant, when every use it reaches has that definition alone and reads the variable
  in its own type, is copied into each use and the statement removed; CSE then makes one temp of the copies (at the first use, or
  hoisted into a loop preheader). `%=`, `+=`, `-=` (the last two handled with increments) and a plain `x = x & c` are not in that list,
  so `slot %= 256;` on an unsigned parameter stays put and becomes `clrlwi` on the parameter's own register (`sd_play_a`/`sd_play_b`
  exact; GC/1.3.2: `int slot` with `&=` moves the mask after the volume calls, `u32` with `%=` keeps it at the statement).
- *Single-use expression locals are forwarded* (`IRO_ExpressionPropagation`): `v = expr;` whose value is read once, in the same basic
  block, with no kill in between, is pasted into the use; a definition that reads its own variable is never forwarded. A local only
  survives as a separate computation when it is read twice in its block or reaches a read in another block.
- *Subexpressions*: an `&`, `+`, `<<` and a widening integer conversion are candidates for CSE and forwarding; a narrowing conversion
  (`(u8)`), compares and calls are not (`IroSubable.c`).
- *Copy coalescing* (`coalescenodes`): a `mr` is merged only when one side is a machine register or both are temporaries; a named
  parameter or local never takes a temp's register through a copy, so `slot = (u8) slot;` on an `int` parameter is a `clrlwi` into a
  temp plus a `mr` back.
- *Operand order of an addition* (`gen_ADD`): the left operand's code is generated first unless the right one contains a call; a
  global's address costs no code until `combine` adds the operands, so its `lis`/`addi` come after the other operand
  (`battle_bgm[game_get_story()]`: the shift, then the base). The target of `battle_start_music` needs the index chain (`army_slot == 0`)
  generated before the shift and the base, which only a separate index statement that is not forwarded gives.
- *Inlined arguments* (`CInline_SetupArgsExpression`): a constant or a plain unaliased local is pasted into the inlined body when the
  callee never writes that parameter; any argument that reads memory, calls or assigns gets a parameter temp `@p = arg`. A callee declared
  without a prototype (`f()`) also gets a temp for every argument whose size differs from the parameter's (an `int` into a `u8`), with a
  narrowing cast; GC/1.3.2 refuses a `()` declaration followed by a prototyped definition with a `u8` parameter ("redeclared").

---

## 9. Open questions

These are things the code and the disc do not tell us yet.

### Content and data

1. (Answered, see 4.2 and 4.4.) The display models `0xB1-0xB3` and `0xB7` are the God summon cut-scene
   models (three God appearance animations and Ra's golden sphere), loaded by cut-scenes 45-50 together with modules b177-b179.
2. (Answered, see 4.4 and 4.6; the special-attack kinds in 4.2.) Every `SkillDef.effect` code with its cards (0 heal,
   1 revive, 2 damage, 3 status, 4 ATK up, 5 ATK and energy down, 6 combination, 7 God summon, 8-10 the cut map cards), every
   `special.target_kind` (0 damage, 1 linked attack, 2 heal, 3 status, 4 revive, 5 ATK, 6 initiative, 7 energy, 8 = 0 with a permanent card),
   the status names (4 POISON, 5 PARALYZE, 6 CONFUSION, 7 BLIND; 0 regeneration, 1-3 defensive), the terrain names (the Adept texts:
   road, field, wasteland, forest, mountains, water, castles and towns) and terrain 6's own rule (the base defence bonus by node type and
   Barricade), and how a map engagement picks the arena (the terrain grid stores arena numbers; bases map their type to arenas 6-14).
   Also answered: every use of the node type (icons, pictures, help rows, tier, arena; table in 4.6) and `map025`'s grid (heights all
   0, a striped id grid with eight non-arena ids; stage 25 has no mission, and a battle on those ids could not set up an arena).
   Every arena and stage is described from renders of the disc's scenery (tables in 4.6 "What the
   places look like"), and the base pictures of image group 6 match the names: type 0 FORTRESS, 1 CASTLE, 2 BASE, 3 FORT,
   4 CAPITAL, 5 TOWN, 6 VILLAGE, 8 TERMINAL, 7 the machine core (no name of its own), 9 a second village type.
   Still open: which of types 1 and 2 is CASTLE and which BASE (taken from the order of the other groups, not shown by the pictures).
   Environment 1 is the evening (the 17:00 clock key and the sunset strip of arena 2, 4.6). (The
   scripts' explicit arena bytes are answered in 4.6: opcode 33's byte is 0xFF (none: the cell decides), 10 or 14 in the 56 retail
   scripts.)
3. (Answered, see 3.3 "Operands of opcodes 12, 22, 23 and 24" and the node row.) Opcode 12's `w2 * 10000 + w4` is an event script id (category `w2`, number `w4`); opcode 22's `b4` is the window (3 = close all), `b5` the portrait group (marshal / monster) and `w6` the portrait; opcode 24 reads x, y, z and the frame count, and its bytes 8-13 and 15 are never read (the u16 at 8 is always 400, 450 or 600, probably a camera distance the game ignores); node bytes +0xB..+0xF are read by nothing and zero on the disc. Still open: header bytes 1, 8 and 0x10 and the four bytes at 0x12C have no reader, so their meaning (if any) is the authoring tool's (byte 8 is 3 to 8 and does not match the number of used nodes). (`MissionDef` `deploy_max/allowed/required` are answered in 4.5.)
4. (Answered, see 6.2 and 6.3.) `sd_intr/system.grp` is another (probably older) version of the common bank that no code can open: the driver
   opens only `grp.pac` and `str.pac`, the game only `SECTL.MRG` or the loose development cue files. The "35 command kinds" are the 35
   entries of a jump table spanning -1..33, and only 11 of those values are commands (table in 6.3). `0x3000`, `0x5000` and `0xA000` are
   `case` labels of `sd_command` that do what its `default` does (nothing), and no code passes them. Still open: why the disc keeps
   `system.grp`, and what the three empty command kinds were meant for.
5. (Answered.) `MAPnnnW.DAT` (103 vectors, identical in all 26 files) is loaded with every mission into `map_get_world_file`'s
   buffer, and no code reads that buffer (5.1). The 103 big-endian `f32` triples are ground points (y = 0, x and z
   multiples of 4 within -1032..956 and -944..964) that form one **closed outline**: axis-aligned edges with 40-unit 45-degree chamfers,
   tracing both sides of lanes about 40 units wide (area 603,432 square units, perimeter 23,843). It is not a list of waypoints (it is closed
   and runs along both sides of each lane), and it fits no stage's terrain: along it the cell ids of every `mapNNN_map_NNN.dat` occur at
   about their share of the whole grid (on the corridor maps 016 and 017, 79% and 85% of the outline lies on wall cells, against 81% and 87%
   of their grids). Its purpose is unknown; the game has no route or path data.
6. (Answered, see 3.2.) The extra script per story (23 / 22 / 11 files against 22 / 21 / 10 `MissionDef`s) is the ending: the hub treats mission index 22 / 21 / 10 as the story's end (story-clear bit, card save, ending event 8010/x, title). Its `entry_a`/`entry_b` (`0xFFF0` and 0) are converted and never used, because the end branch never sets `GameData.flags` value 2 (bit 1), so neither the resume point nor the map is ever reached.
7. (`debug_var` slots answered: every slot is a row of the debug menu, table in 1.5.1. `BattleState+0x324..0x3AB` answered, see 3.6 "Presentation": the info view's selection frame `hud_rect` and the camera depth per grid viewpoint `cam[10][3]`. `MapScene.flags` and the map HUD widgets answered, see 3.5: bits 0, 1, 10-13, 20, 24, 29-31 are used, bit 1 is toggled by START and read by nothing, and the HUD's message window is never opened.)
8. (Answered, see 1.5.1.) Scene 0 and the debug menu are not reachable in retail: no code writes -1 into the scene fields and there is no button, save or console check; the boot's `li r3, 0x8` at `0x8008F6FC` changed to `li r3, -1` starts the game in the menu, which still works completely. (`fka_trial.thp` is an English-captioned trailer nothing opens, see 3.9, and `opening.bnr` is the disc banner the GameCube menu shows, so neither is game content left unused by mistake in the sense of a cut feature).
9. (Answered, see 3.6.) The computer player's rules (`battle_ai_choose`: revive, heal, combination, cure without a roll; special and each skill card 1 in 3; guard 1 in 6; wait 1 in 10; then attack) and the flee chance `clamp(50 + 20 * energy + sum(255 - initiative) of own living monsters - the same of the enemy's, 0, 100)` percent. The `target_kind` and `SkillDef.effect` codes it left open are answered with question 2 (4.2, 4.4).
10. (Answered, see 4.6 "The empty ids".) The getters and offset tables cover 20 arenas and 30 stages. The empty files and
    their all-zero offset tables fill the ids without scenery, and loading one leaves the scenery slots empty without error (stages
    27-29 only from the debug menu). `stage_def_get(27..29)` lands in the `BlankStageDef` block, but reads it with the `StageDef`
    layout; nothing reads the block by its own layout. No map battle selects arena 19 (grids, base types and
    script arena bytes give 0-16 only). Still open: why 30 stage ids were kept and why the block has its own shape.

### Effects (pending a console comparison)

11. Compared with the console (Dolphin): b080, b097 and b119 do draw, but only from about tick 90 to 130 of the effect, so a picture taken earlier shows nothing. b080 shows a faint glow on the attacker plus floor haze, then a burst; b119 a white-blue puff; b097 a big flash, rings and an orange cloud. b111, b112 and b138 keep the camera above the ground on the console, and so do all the camera-saving modules (3.7) when they are started the way the game starts them (inside the scene update, 3D camera selected; compared with a console run only for b111). The low camera, black lower half and camera away from the monsters that the recovered modules showed (b047, b097, b111, b148, b165, and modules run after them) came from starting them with the HUD camera selected, not from the recovered C. b018, b049, b050 and b113 have not been run on the console yet. Long thin shadows from a low sun (dusk) and the thin weapon shadows of arena 1 by day are the console's own.
12. (Answered.) The `{0, 0, 2}` light descriptor in the middle of many modules' pools comes from a `static inline` light-update helper that the original source defined between two library bodies: the compiler creates the template where the helper is parsed, so its pool position shows where the helper sat. Still unexplained: the modules where the template is at the very end of the pool (b049, b074, b076, b086, b167-b169), and the swirl family (b114, b117, b118), whose pool has a 0x1C-byte block `00FF00FF 0 0 0 0 0.1 0` and four literals no recovered body uses (a function-scope static or a stripped body?).
13. (Answered.) Every one of the 233 modules has C now (230 link byte-identical; z069, z121 and z175 stay unlinked with 3
   of their 3,997 functions open, 3.7 and `hard-functions.md`). What each of them looks like on screen is now
   described (3.7 "What each module shows": all 233, rendered with the battle demo, the four split-screen openings with
   their own monsters). Still open: those looks are from the native render with the demo's monsters, not the console with each module's
   own monster; only the modules of question 11 were compared with the console, and the odd pictures listed there (b000's black
   ground, b136's black smoke, b161's black lines, the nearly empty b056/b090/b094) are not checked against it.

### Engine and tools

14. The exact compiler version above 1.3.2 (1.3.2 through 2.7 emit the same code for everything tested), and whether the sound driver is C or C++.
15. (Answered, see 2.5.) The HSD light and fog animation lists of the 83 light sets and 10 fogs in the archives are not used: no code reads the `lights` and `fog` roots, the HSD functions that attach or play light and fog animations were dead-stripped from `main.dol`, and the game builds every light and fog from its own data and steps them itself (map clock keys, battle environments, effect fades). Still open: the format of those animation lists, which only the authoring tool knew.
