# Speedrun notes: exploitable behaviour and the random number generator

Phase 1 of the glitch hunt (lane GLITCH1, 2026-10-30): a catalogue built by reading the game code and the mission scripts, the
random number generator with a predictor (`tools/rng_predict.py`), and checks of the best candidates. The short ranked list is in
[game-engine.md](game-engine.md) 7.4; this file has the details. Line numbers are those of the decompiled source on 2026-10-30.

Status of each entry: **theory** (read in the code or the scripts), **PC** (seen in the PC build, driven by its scripted player),
**console** (seen in Dolphin). Dolphin runs used the guard launcher of `build/cw/worker_tools/dolphin_userdir/` with patches
written by `build/cw/worker_tools/glitch1/glitch_dol.py` (an RNG logger and the title demo's set-up); the PC checks are the
`t*.py` scripts in the same folder.

## 1. Ranked list

| # | What | Value to a runner | Status |
|---|---|---|---|
| 1 | The outcome generator is a pure function of the frame count from power-on and the game's own draws (2 steps a frame, no lag frames seen); the map draws nothing when idle, and hovering a base with a cannon adds 3 steps a frame | full RNG manipulation for a tool-assisted run; a real-time "re-roll by waiting" lever for every battle and map roll | console, PC |
| 2 | The button code (Up Up Down Down Left Right Left Right B A on the map) adds 573 gold each time, with no limit | unlimited gold in 13 frames a code: shops, facilities, HEALING | PC |
| 3 | A lost mission keeps everything it earned (gold, capture prizes, skill cards, experience, levels) and the retry pays every capture prize again | farm loops for gold and prize cards; a cheap way to level up | PC |
| 4 | The mission clock only runs on the map in play: battles, script scenes, popups and the pause screen cost no game time | time limits are measured in map play, not real time | PC |
| 5 | Fleeing (L) is certain when the chance reaches 100: with equal armies 3 energy is enough | leave any forced battle in about 215 frames | PC |
| 6 | Enemy army stats are rolled on the frame START is pressed in the story hub; the start team's on the frame NEW GAME's hero is chosen; level-up growth on the results windows; gift monsters on the frame of the gift | pick better start stats and weaker enemies with frame timing | PC (draw counts) |
| 7 | A script battle (opcodes 32-34) counts a win on battle score (enemy still standing) as won | roaming-monster gifts without beating the monsters | theory |
| 8 | Whether a base has a trader is rolled at map start, with `(chance + 1) / 101`; a base with chance 0 still gets one in 101 | reset and reload to re-roll a needed shop | theory |
| 9 | A walking unit stops at the first base whose circle it touches, whatever its target | captures on the way; a routing hazard | theory |
| 10 | A defeated unit (not the hero's) comes back at its headquarters after 9,000 map frames at half HP; HEALING also heals a monster at 0 HP for 1 gold a point | no team is lost for good; cheap revival with the button code's gold | theory |
| 11 | Units touch through walls (contact uses the radii, walls only the centres) | engagements across corridor walls on maps 016 and 017 | PC (scratch script) |
| 12 | A battle point inside a wall cell gives arena 0x63, and the battle with that arena freezes the console | a hard freeze; not reachable with the retail scripts | console (consequence), theory (reachability) |
| 13 | The mission reward is node 7's gold minus a tenth of the army's rating | fewer or weaker teams at the end pay more gold | theory |
| 14 | Map input is dropped while a HUD animation runs; the results window skips to its frame 80 on A | no buffering on the map; mash A on results | theory |

Checked and refuted: clipping through diagonal walls, touching a base through a wall to skip a route, and the opcode 54 double
step in `S07.lsc` (section 3).

## 2. The entries

### 2.1 The RNG is frame-deterministic (rank 1)

See section 4 for the generator. Facts that make it usable:
- No code seeds `HSD_Rand`; it starts at 1. `game_init` makes 1,377 draws (the start rosters), so the first frame of the main
  loop sees the state `0xC8A65D63` (1,378 steps from 1) on both Dolphin and the PC build.
- `vi_retrace_callback` (`unit_8009C110.c:940`) steps it once per retrace, and the main loop waits until the retrace count is a
  multiple of 2. In 3,316 logged frames of Dolphin (boot, opening movie, title, a battle demo) and 2,519 (developer-menu start of
  stage 16, including the map load) every frame took exactly 2 retraces: the loads run in the background, so no load adds
  retraces. The PC build gave the same seed as Dolphin on each of the first 2,097 frames (the title and the opening movie);
  the PC's battle demo then started 78 frames earlier than the console's, a PC timing difference of the title, not of the
  generator.
- So the state at any moment is a function of the number of frames since power-on and of the draws the game made. A run with
  identical inputs replays identically; one frame of delay before an action moves every later roll by 2 steps.
- Levers: (a) wait: 2 steps a frame; (b) the map's pause screen (START): 2 steps a frame and the clock stops (theory: the pause
  loop still waits for retraces); (c) hover the map pointer over a base with a cannon (facility kind 1 or 2): `map_draw_range_ring`
  (`map.c:5552`) draws three values a frame for the range ring's colour, so a frame costs 5 steps instead of 2 (PC: 0 draws a
  frame on empty ground, exactly 3 a frame on y04's base 0). With 2 and 5 every step count from 4 up can be reached.
- How to trigger: frame-exact input from power-on is a tool's job; a person can only re-roll by waiting or hovering.
- What it changes: every roll in section 4.3.

### 2.2 The button code (rank 2)

`map_input` (`map.c:2744`) feeds controller 1 to `hud_konami_step` (`hud.c:2111`) in map mode 0 phase 0 (the free cursor); the
tenth step plays a voice clip and adds 0x23D (573) to `MapScene.gold`. Each step wants a newly pressed button and nothing else, so
the shortest input is Up, release, Up, Down, release, Down, Left, Right, Left, Right, B, A: 12 frames, 13 with the frame the
gold appears. The final A also acts on what the pointer is over (a base opens the base menu), so enter it with the pointer on
empty ground. PC: five codes in 65 frames took mission 1's gold from 1,000 to 3,865; a code entered while the base menu was open
did not count. About 1,300 gold a second. `MapScene.gold` is an `s32`, so an overflow would need some 3.7 million codes.

### 2.3 A lost mission keeps what it earned (rank 3)

`map_update` (`map.c:1227`) handles `MapScene.flags` bit 12 (leave the map) the same way for a win and a loss: it writes
`MapScene.gold` to `GameData` (`game_set_gold`) and pops to the hub; only a win (bit 29) also clears `GameData.flags`, advances
the mission and drifts the affinities. Everything else a mission earns is written to `GameData` at once: capture prizes and
rewards (`skill_card_add`), battle experience and levels (`battle_mon_regrow` on the results windows), gifts (opcode 35). The
retry starts the map again: `map_build_bases` (`map.c:4421`) clears `player_node_mask`, so `map_base_event` (`map.c:5409`) pays
each base's prize (its gold and its card) again the first time a player unit takes it. The retry also skips the hub's intro,
because `GameData.flags` bit 1 survives the loss (3.2).
- How to trigger: take prize bases, then lose: run out the clock, lose a losing base, or let the hero's unit be beaten.
- PC: mission 1 with five button codes, lost: `GameData.gold` 3,865 in the next Team Make Up. Mission 1 with team 1 taking the empty
  third-party base 2 (500 gold): 1,500 after the loss; on the retry the same capture paid 500 again (2,000).
- Cards: the same function adds the prize card (y02's bases 4 and 5 give Blue Medicine and Legendary Sword, Y17 four cards
  including Final Flame and Mirror Force, S14 four); not run on PC.

### 2.4 Battles and scenes cost no game time (rank 4)

The clock advances only in `map_clock_tick` (`map.c:1287`), called from the map's HUD pass (`map.c:1164`), not in map modes 3, 4,
9 and 0x3E7, and not while `MapScene.flags` bit 0 is set (popups, cannon shots). A battle is another scene, so the map does not
run at all. The base menu (mode 2) and the unit list (mode 1) do run the clock. PC: seven battles of mission 1, each taking 740 to
3,800 frames, left the clock exactly where it was (for example 1, 08:40:48 before and after a 2,690-frame battle).

### 2.5 Fleeing (rank 5)

`battle_turn_step` phase 0xA (`battle.c:3014`) and `battle_flee_roll` (`battle.c:3986`): chance = 50 + 20 x energy + (255 -
initiative) of each living own monster - the same of each living enemy, clamped to 0..100, against a roll 0..99 drawn on the
frame after L. The monster's energy goes to 0; a success makes the battle a loss for the fleeing side (`battle_result`), and on
the map the player's unit is pushed back and frozen for 150 frames (`map_engage_step`, `MapUnit.timer`); a field enemy that won
stays. Only the player's L flees (the computer never does). PC: two attempts in mission 1 with 3 energy: chance 90 both times
(the initiative sums took off 20), the predictor's 0..99 roll for that frame was 82 and 49, both fled, the map was back about 215
frames after L.

### 2.6 Rolls a runner can steer with frame timing (rank 6)

Draws counted on PC per frame (section 4.4): NEW GAME's hero choice 1,377 (`game_data_init`, `card_data.c:1686`/`1704`: every
start unit's monsters grow to their level, 3 draws a level), the hub's START 3 in mission 1 (`mission_setup_enemy`,
`card_data.c:1412`, called from `hub.c:427`: every enemy monster grows to its level plus 30 per cleared story, so later missions
draw hundreds), map entry 200 (192 for `map_dust_init`, 8 trader rolls). `roster_grow` (`card_data.c:618`) adds to ATK and DEF a
value in `[min, max)` and to HP `hp + [0, max - min)` per level, so a frame of delay re-rolls the whole enemy army of the
mission, or the start team. Gifts (opcode 35, `map.c:1849`) and enemy squads (opcode 41, `map.c:1997`) roll on the frame the
command runs; level-ups after a battle on the frame the results window levels the monster up.

### 2.7 Script battles won on score (rank 7)

Opcodes 32-34 (`map.c:1705` on) call their "won" block when `battle_get_winner() == 0`. A battle with monsters left on both sides
ends when nobody has energy (`battle_can_continue`) and goes to the higher battle score (`battle_result`, `battle.c:3949`): guard
(R) adds 300, a card 150, a special attack 500, wait (B) takes 50. So a fight that the player wins on score counts as won for the
script even though the enemy unit stands (on the map it is only pushed back). 20 scripts use these battles, most for a roaming
squad whose win block gives monsters (y02: Mystic Horseman, Hane-Hane and Man-Eater Bug). Theory.

### 2.8 Traders (rank 8)

`map_build_bases` (`map.c:4461`) sets a base's `event` (TRADER available, menu kind 3) when one of its facilities is a Trade
Union or `HSD_Rand() % 101 <= chance`, so the chance is `(chance + 1) / 101`: 0 still gives 1 in 101, 25 (y02's bases 3-5)
gives 26 in 101, 100 always. The roll is at map entry, so a reset and a load from the hub save re-rolls it. Theory.

### 2.9 A unit stops at any base it touches (rank 9)

`enter_node` (`map.c:5040`), after every step of a walking unit: the first base (in node order) whose circle touches the unit's
circle (unit radius + base radius, 100 on the walled maps, no terrain test) clears the unit's walking flag and makes it arrive
there (`map_unit_arrive`: garrison an own base, take an empty enemy or third-party base with its prize, or engage a garrison).
So an order that passes near another base ends at that base; an empty base on the way is taken for free. Theory.

### 2.10 Defeated units and cheap revival (rank 10)

A beaten unit (`MapUnit.flags` bit 4) gets `respawn_timer` 0x2328 (`map_engage_step`, `map.c:9743`) and `map_units_upkeep`
(`map.c:4696`, map play only) puts it back into its side's headquarters with every monster at half its maximum HP after 9,000 map
frames (5 minutes), if the headquarters still belongs to that side. A mission is lost only when the hero's unit is beaten (or by
the script's other conditions). HEALING (base menu, needs a Healer facility) heals a monster at 0 HP for 1 gold a point
(`map_heal_affordable`, `map.c:9438`), which the button code pays for. Theory.

### 2.11 Contact through walls (rank 11)

`map_unit_check_contact` (`map.c:5194`) tests the two circles only; walls stop only a unit's centre (`move_blocked`, `map.c:9627`).
Only maps 016 (Y21, S20) and 017 (S21) have walls. On 016 the corridors are 3 cells (96 units) wide and the thinnest walls 3 cells
(16 places), on 017 no wall is thinner than 4 cells; radii go up to 110 (Y21's enemy unit 3), so a unit in one corridor can touch
one in the next. PC (a scratch copy of `y21.lsc` with two `unit_place`
commands): player unit 0 (radius 30) at (176, -65) and enemy unit 3 (radius 110) at (176, 33), with the 96-unit wall between them,
started a battle at once. In the retail scripts every enemy on these maps sits in a base (its AI target is its own base), so this
needs a player unit to walk past an enemy that is out on the map, which the scripts never place there (inferred).

### 2.12 Arena 0x63 freezes the game (rank 12)

When both units of a field contact are walking, the battle point is their midpoint and the arena is the terrain id under it
(`map_unit_check_contact`); in a wall cell that is 0x63. `arena_def_get(0x63)` (`card_data.c:294`) returns NULL and
`battle_build_arena` (`battle.c:377`) reads through it. Console: the title demo patched to arena 99 (`title_update` state 21,
`li r4, 99` at 0x800CFB30) stopped the game 30 frames into the demo's battle (the last frame logged at frame 2,205, a black
screen until the end of the 160-second run); unpatched, the demo ran on. Reaching it needs both units walking with a wall
between them (2.11), which the retail scripts do not set up (theory); any mission or map change with walking enemies on a walled
map can.

### 2.13 Reward gold (rank 13)

Opcode 39 pays node record 7's gold minus `map_army_rating()` (`map.c:5738`: the summed rating of every monster in the player's
units, a tenth of it), floored at 0 (3.3, "Mission rewards"). A runner who ends a mission with fewer or weaker teams deployed gets
more gold. Theory.

### 2.14 Input timing (rank 14)

`map_input` does nothing while `MapScene.input_guard` is not 0 (`map.c:2733`: cursor frames moving, windows sliding), so presses
during those frames are lost, not buffered. The results window (opcode 39) takes A only after its timer passes 0x50; an earlier A
sets the timer to 0x50 (`map.c:3712`), so pressing A at once saves the window's wait. Theory.

### 2.15 Other things to know

- Y15: Yami Bakura's unit takes JAKHUD about 950 frames after 08:30; a team must leave within about 70 frames of the briefing (3.5).
- Y13: the closing block wins only after Mai's team has met Joey (flag 1 = 2), otherwise the mission is lost.
- The hero's unit: every mission (except J10 and the endings) is lost when the unit led by the hero is beaten; J10 cannot be lost.
- y11's strikes: blocks at fixed hours draw `set_flag_random flag=1 max=6` (`HSD_Rand() % 7`, opcode 18 at `map.c:1457`) and
  damage the garrison of the base of that number by 80 percent when the player owns it (`damage_base`, opcode 21); 6 strikes
  nothing. A frame lever (2.1) before the hour picks the outcome.
- Y21's clock repeats 12:00 until the terminal falls (no time limit in practice); S20 and S21 do the same at 17:31.
- Units ordered diagonally into a corridor wall stop for good (3.5, "The step in detail"); order along the corridor.
- After a lost mission the hub resumes at its entry point (no intro), and START at the hub re-rolls the enemy army (2.6).
- A save holds `GameData` only, not the generator: a load continues from whatever state the frames since power-on give.

## 3. Checked and refuted

- **Clipping through a diagonal wall.** `move_blocked` tests the cell under the centre after the whole step, so a step that
  crosses a wall corner diagonally would pass two cells that touch only at a corner. No grid has such a corner: of the 26
  `mapNNN_map_NNN.dat` grids only 016 (1,512 free cells) and 017 (1,014) have walls at all, and neither has a pair of free cells
  joined only at a corner, and no wall between free cells is thinner than 3 cells (016) or 4 cells (017). Read from the disc's
  grids with `build/cw/worker_tools/glitch1/terrain_all.py` and `thinwalls.py`.
- **Touching a base through a wall to skip a route.** On 016 and 017 the first cell from which a unit (radius 30 or 60) touches each
  base is 4 to 5 cells before the base along the same route (`base_reach.py`): no shortcut.
- **Opcode 54's double step in `S07.lsc`.** Command 43 (`if_unit_near` with both targets 0) steps the pc twice when Kaiba's unit
  is near (661, 720), skipping command 44, which tests Kaiba near (-423, -1090): both cannot hold at once, so nothing is lost.

## 4. The random number generators

### 4.1 Which generator does what

| Generator | Code | Seed | Used for |
|---|---|---|---|
| `HSD_Rand` (outcomes) | `sysdolphin/baselib/random.c`: `seed = seed * 214013 + 2531011`, returns `seed >> 16` (0..65535) | 1, never seeded; state at `0x802849B8`, pointer `HSD_RandSeedPtr` at `0x802849BC` | every battle, growth, AI, script and map roll (4.3) |
| libc `rand` | `MSL/rand.c`: `next = next * 1103515245 + 12345`, returns `(next >> 16) & 0x7FFF` | 1, never seeded by the game; `next` at `0x80284700` | visuals only: the map's sparks (`map.c:10066` on) and the effect modules |
| sound driver | `sd_rand` (`sd_master.cpp:404`), same constants as `HSD_Rand` | `OSGetTick()` at sound start-up (`sd_init.cpp:240`) | random sound variations (`sd_seq.cpp`); no gameplay effect |
| memory card unlock | a local `srand`/`rand` in `CARDUnlock.c` | the time base | the card handshake only |

Both `HSD_Rand` and libc `rand` step once per retrace in `vi_retrace_callback`, two steps a frame.

### 4.2 Reading the state from Dolphin

Watch the big-endian u32 at `0x802849B8` (Dolphin's memory view or watch, or an external memory reader on MEM1 at
`0x80000000`): it is the state after the last step. `rng_predict.py next --seed <value>` lists what the coming draws return, and
`frames` what the first draw of a frame started D frames later returns. A Dolphin log of the state every frame: the GLITCH1
recipe patches `dbg_nop3` (`0x8009D9A4`, an empty function the main loop calls once a frame) into a branch to a cave that calls
`OSReport("RNG %08x %08x %u %u\n", seed, libc next, VIGetRetraceCount(), frame)`; Dolphin prints `OSReport` into its log
(`OSREPORT`, written to `Logs/dolphin.log` with `Logger.ini` `WriteToFile`). `build/cw/worker_tools/glitch1/glitch_dol.py` builds
it, `dol_rng.py` turns the log into retraces and draws per frame.

### 4.3 Every draw of `HSD_Rand` that changes an outcome

A roll "1 in N" is `(s32)(N * ((f32) HSD_Rand() / 65536.0f)) == 0`; "per mille" is the same with N = 1000.

| Where | Draws | What |
|---|---|---|
| `game_data_init` (`card_data.c:1686`, `1704`), NEW GAME and the boot | 1,377 | start units' level growth (3 per level) |
| `mission_setup_enemy` (`card_data.c:1412`), the hub's START (`hub.c:427`) and the title demo | 3 per enemy level | enemy rosters at their level (+30 per cleared story) |
| `roster_grow` (`card_data.c:618`) | 3 per level (2 if the row's range is empty) | ATK, DEF `+[min,max)`, HP `+hp+[0,max-min)` |
| `roster_init_from_def` callers: opcode 35 gifts (`map.c:1849`, hub `hub.c:660`), opcode 41 squads (`map.c:1997`, `2013`, `2029`), `battle_mon_regrow` (`battle.c:3801`), combinations and God summons (`battle.c:6675`, `6756`), `card_menu.c:1346` | 3 per level | the new or grown monster's stats |
| `map_build_bases` (`map.c:4461`) | 1 per base without a Trade Union | trader present: `v % 101 <= chance` |
| `map_dust_init` (`map.c:10200`), map entry | 192 | dust rotations (visual, but it moves the state) |
| `map_draw_range_ring` (`map.c:5552`) | 3 a frame while a cannon base is hovered | ring colour (visual) |
| opcode 18 (`map.c:1457`) | 1 | script flag `v % (max + 1)` (y11's strikes) |
| opcode 29 (`map.c:1667`) | 1 per cannon set | reload timer `v % 3600` |
| `map_input` debug mode 0x3E7 (`map.c:2727`) | 2 | random walk target (developer start only) |
| `battle_queue_build` (`battle.c:4520`), each round | 1 per living monster | initiative jitter `(s32)(51 x) - 25` percent; ties go to the lower slot (player first) |
| `battle_cam_setup` (`battle.c:620`) | 2 | start camera cell: 0-9 column steps, 0-2 row steps |
| `battle_setup_models` (`battle.c:554`) | 1 per model | idle animation start frame |
| `battle_build_arena` (`battle.c:455`) | 1 per optional scenery piece | 1 in 10 shown |
| `battle_target_dodges` (`battle.c:5261`), per target of an attack | 1 unless the attack cannot miss | hits when per mille >= dodge chance (`luck * 5`, guarding `luck * 20`, +750 if the attacker is blind) |
| `battle_fx_attack_basic` (`battle.c:5408`, `5420`, `5460`) | 2-4 | critical (`luck * 5 >` per mille), damage `power * ((s32)(201 x) - 100) / 10000`, status and drain rolls |
| special attacks (`battle.c:5690`, `5702`, `5839`, `5851`), damage cards (`battle.c:6360`), counters (`battle.c:5551`) | 2 each | critical and damage as above |
| `battle_special_attack_lands`, `battle_special_lands` (`battle.c:5609`, `5963`) | 1 | status special or card lands |
| `battle_status_tick` (`battle.c:4699`, `4713`, `4744`) | 1-3 per status | status ends; poison and regeneration amounts |
| computer player (`battle.c:3338`-`3623`) | 1 per rule tried | 1 in 3 special, 1 in 3 per card, 1 in 6 guard, 1 in 10 wait, 1 in 3 strongest target, target slot rerolls |
| `battle_flee_roll` (`battle.c:4008`) | 1 | `chance > (s32)(100 x)` |
| `battle_mon_anim` (`battle.c:6791`) | 1 a frame while a monster's hit reaction is between its frames 11 and 16 | 1 in 5 holds the pose 2 frames longer (so attack animations draw a varying number of values) |
| `title_update` (`title.c:791`-`803`), the attract demo | 4 | demo mission, army slot, arena, time of day |
| HSD `HSD_Randi`/`HSD_Randf` (byte-code expressions `bytecode.c:204`, particle generators `generator.c:193`) | as used by model data | not seen in the measured runs |

### 4.4 Draws per frame, measured

PC (mission 1, frames of the scripted player; draws = steps between two frames minus the 2 retraces): the map in play, the base
menu, script scenes and engagements 0 a frame; map entry 200 at once; a battle's start 71 over its first frames (queue, camera,
models); a round's queue 1 per living monster; the computer player's turn 1-6; an attack 1-2 a frame for some frames (the hit
reactions of `battle_mon_anim`); the results windows 0, apart from level-ups. Console (Dolphin): 0 a frame on the title, 1,501 on
the frame the demo battle was set up (its enemy rosters), then 1-6 at each computer turn; the developer start of stage 16: 3,
192 and 8 at its first frames, then 0.

### 4.5 The predictor

`tools/rng_predict.py` (no game data):

    rng_predict.py next   --seed 0x1234ABCD -n 20 --luck 30   # the next 20 values and their rolls (crit/hit for luck 30)
    rng_predict.py frames --seed S --frames 30 --draws 0      # the first draw of a frame started D = 0..30 frames later
    rng_predict.py boot   --steps 1378                        # the state after N steps from power-on (0xC8A65D63 here)
    rng_predict.py dist   --seed A --to B                     # steps between two states read from memory
    rng_predict.py recover 51858 39576 28183                  # the state from values seen in a row
    rng_predict.py selftest

Columns: the value, per mille (criticals, hits, status ends), percent (flee, drain), the damage factor in hundredths of a percent
step, the initiative jitter, the 1-in-2/3/5/6/10 rolls (a mark where the roll comes out 0), `v % 7` (y11) and `v % 101` (traders).
Checked against the logs: every logged state was reached from the previous one by the counted steps (PC and Dolphin), and in the
two PC flee attempts the predicted rolls (82, 49 against a chance of 90) matched the outcomes (both fled).

## 5. Ideas for phase 2 (a search harness)

- A frame-indexed replay: inputs per frame from power-on, the state line's `rng` every frame, and a check that a replay reaches
  the same states; then searches that only vary waits (or cannon hovers) before one action and score the outcome (critical hits,
  enemy stats at START, start stats at NEW GAME, a flee, y11's strikes).
- Invariants per frame: gold only changes through the known paths (button code, prizes, rewards, purchases); a unit's centre
  never on terrain 0x63; no battle with an arena outside 0-19; the clock only moves in map play; a lost mission's `GameData`
  differs from the start only by earnings.
- A route search on the 90 x 90 grids with the game's own step (the `enter_node` stops, the push-out after an engagement), to time
  each mission's fastest order sequence.
- A stats search: for the first missions, the NEW GAME frame that gives the best start team, and the START frame that gives the
  weakest enemies.

## 6. Phase 2: replays, invariants and searches (lane GLITCH2, 2026-10-30)

The PC build's scripted player was extended into a harness that records the pad of every frame, replays it, checks invariants on the
per-frame state and varies one wait before one action. The console runs fed the same pad per frame into Dolphin (a cave after
`PADRead` in `HSD_PadRenewRawStatus` writes port 0's status from a frame-indexed table; the RNG logger of 4.2 also logs
`g_sys.cur_scene`, the title state and the hub script's pc).

### 6.1 Determinism, and the PC against the console

- **The PC build is deterministic per frame.** The same pad per frame from power-on gave the same complete state (the RNG, the GameData
  CRC, every map, battle and sound field) on every frame, in fresh processes, unpaced and paced at 60 retraces a second: NEW GAME to
  mission 1's third battle (21,326 frames), a LOAD GAME of a save (15,000 frames), a mission-select start (12,000 frames).
- **The console agrees frame by frame where nothing waits on the disc.** With the same pad per frame, Dolphin had the PC's `HSD_Rand`
  state on every one of 11,128 frames: the title, NEW GAME (both 1,377-draw rolls on the same frames), the first story segment, Team Make
  Up, the world map menu, START (the enemy rolls on the same frame), the map entry (192 + 8 draws on the same frame), the map intro, an
  order and the march, provided every press came when both were ready.
- **Where the console takes longer** (Dolphin's disc timing):
  - the opening movie starts 57 to 73 frames later, and START skips it only from the movie's frame 240, so the PC's earliest skip (frame
    420) is ignored on the console; a skip at frame 600 works on both and puts them in step at the title (the attract demo's 78-frame
    difference seen in phase 1 comes from this late movie);
  - the hub's event script starts 14 frames later at the first story segment, and some of its commands take a few frames more;
    presses every 30 frames still went through, one press later (the Team Make Up menu opened 30 frames later), after which the two
    were in step again;
  - the battle start: in mission 1's first battle the first draws came 28 frames later on the console, and from there the battle's rolls
    differ;
  - the map's picture at its entry (2026-10-30, frame dumps): the loading mascot stays on screen until frame 8480 against 8420 on the PC
    and the map fades in 62 frames later (8520 against 8460), while the map's logic (the script, the RNG, the A presses) stays on the same
    frames: the wait is in what is drawn, not in the game state.
- **The stick.** The PC's stick values after the clamp differ from the console's by one unit on some diagonals for the same raw input
  (`LX=127 LY=83` gives 49,28 on the PC and 48,28 on the console), so a tape with diagonal stick input moves the map pointer a little
  differently and the camera comes to rest elsewhere (mission 1: 7.7 world units, about 10 pixels, after the order's scroll); buttons
  and straight pushes carry over exactly.
- **What this means:** the state at a given frame is the same on both as long as the same number of draws happened, because a frame
  without draws steps it by 2 on both; a lag only matters when draws fall inside it (a battle start, then the rolls). A plan made on the
  PC carries over to the console only when it reads the console's own state at the moment (the word at `0x802849B8`) and counts from
  there with `rng_predict.py`; frame counts through a battle start, the hub's script or the movie do not carry over.
- Not compared: a LOAD GAME on the console (it needs a console memory card with a save).

### 6.2 Stat rolls: not worth any time

- **NEW GAME.** `game_data_init` runs twice: on A at NEW GAME and again 96 frames after A on the hero (the scene change); only the
  second counts. Yugi's and Seto's own start teams are level 1 (no rolls); the rolls go to the later teams of every story (and Joey's
  level 3/2/2 start team). Over 901 consecutive frames for the A on Yugi, the summed HP + ATK + DEF of Yugi's teams 1 to 7 ranged
  112,992 to 113,214 (mean 113,103, best at 533 frames of waiting); a single team varies by 0.6 to 1.1 percent. 60 offsets played: the
  predicted state and every grown monster's stats matched on all 60.
- **The enemy army at START** (drawn on the frame after START): Y03 (66 draws) 62,393 to 62,504 summed over its units, a unit 0.3 to 0.7
  percent; Y10 (906 draws) 68,002 to 68,280, a unit 0.7 to 0.9 percent. 30 and 15 offsets played, all matched.
- Why so little: every growth record has a range of 4 to 18 (8.25 on average) on top of a minimum of 22 on average ([game-engine.md](game-engine.md) 4.2,
  "Monsters"), so a level's random part is a small share of its gain.

### 6.3 The first battle of mission 1: criticals are worth a wait

Yugi's team against Makhad's garrison, the first command menu of our monster 81 (luck 6: 3.0 percent critical) attacking monster 73
(luck 8: 4.0 percent dodge), A pressed D frames after the menu opens, then A on the target. The dodge is rolled 62 frames after the A,
the critical and the damage factor 145 frames after it; nothing is drawn while the menu waits, so D moves both by 2 steps a frame.
- Damage of a hit: `trunc(1400 j / 10000) + 140` with the factor j = -100..100 (126 to 154); a critical doubles the power:
  `trunc(2800 j / 10000) + 280` (252 to 308).
- Criticals for D = 0..900: 19, 109, 165, 200, 227, 232, 281, 331, 343, 363, 426, 482, 491, 498, 501, 508, 527, 582, 596, 610, 669,
  702, 811, 894 (24 of 901, the expected 3 percent); misses among D = 0..44: 31 and 36.
- Checked in the game: D = 0..44 and six far offsets (109, 165, 200, 500, 501, 502): every hit's damage, both misses and all five
  criticals as predicted.
- For a runner: waiting 19 frames (0.63 s) at the first menu gives a double-damage first hit; the window is one frame, so only a tool can
  use it. The same table moves with the frame the menu opens, so it holds only for this exact route; elsewhere read the state.
- Fleeing at that first menu: the chance is 110 (clamped to 100), so L flees whatever the frame.

### 6.4 Invariants over Yugi's whole story

The scripted player's run of Yugi's 22 missions (one-hit and invincible cheats, Y15 with its assist; 411,780 frames, 88 battles) and
phase 1's scratch runs (the button code, a lost mission, the prize repeat, the walled map Y21 with a scratch script) were checked frame
by frame:
- gold: 50 changes of the map's gold, all capture prizes (30) or rewards (20); with phase 1's runs also the button code (+573) and the
  prize paid again on a retry; GameData's gold changed only at a map's end (22) and at loads (21);
- every one of the 88 battles started with an arena of 0 to 19;
- the clock moved only in map play (179,637 ticks); on Y21 opcode 19 sets it back every 30 frames at 12:01 (the repeating 12:00 of 2.15);
- voices: at most 24 running, 64 acquired;
- the GameData CRC after each of the 21 loads equalled the CRC after the save that made it;
- `mission` went up by one per won mission and changed nowhere else;
- wall cells: no unit's centre was in a 0x63 cell by the game's own lookup (`map_terrain_at`). On Y21 units spend thousands of frames with
  their centre exactly on a wall cell's edge (x = -1088.0 to one decimal), sliding along the wall: on the free side.

No invariant failed.
