# Game code matching plan

Status: **proposed, waiting for the user's approval** (2026-10-04). Don't start matching game code until the user approves it or changes it.

## Scope

- Game code: 29 units, 1,112 functions, about 470 KB. Region A is in `docs/game-splits-a.md` and region D in `docs/game-splits-d.md`.
- Sound driver: 7 units, 76 functions (`docs/sound-splits.md`). It looks like C but is built with C++ exception handling. One unit, `sound/unit_800E2494.cpp`, already matches with the source given in that doc and can be added first.
- Not yet covered: effect code in REL modules inside `effect/*_MODULE.MRG`, loaded with `OSLink`. It needs extraction, dtk module config and its own splits. Plan it after the main game code is underway.

## Steps

1. **Calibration** (one worker). Match a handful of small functions spread across several game units to settle the open `-inline` question (`docs/compiler-id.md`, game-code addendum) and confirm `cflags_game`. Add the already-matching sound unit at the same time.
2. **How work is assigned:**
   - Small units: one worker per unit.
   - Big units (up to 173 functions): workers take turns on the same unit, each taking the next batch of about 15-25 functions **in address order**. `.rodata` pool layout depends on first use across the whole unit, so going in order keeps data matching. Commit after every batch. The unit flips to `Matching` when everything matches.
   - Different units run in parallel, **at most 4-5 workers at a time** (user preference).
3. **Order** (driven by the port goals in `CLAUDE.md`):
   1. Main loop and timing: `game/main.c`, `game/sys_init.c`. The 30 Hz loop and the retrace wait (`fn_8009E094`) are where update and render get decoupled.
   2. Input: `game/pad.c`. Then `game/camera.c`.
   3. Rendering: `game/gxstate.c`, `game/model.c`, `game/light.c`, `game/fog.c`. This is what Aurora replaces.
   4. Text, files and save: `game/text.c`, `game/dvd_file.c`, `game/save.c`, `game/asset_path.c`.
   5. Gameplay: region A mode units, `game/card_data.c`, `game/effect.c`, the remaining `unit_*` files, and the sound driver.
4. **Fallback.** A function that misses the attempt cap stays `NonMatching`, but its C must be functionally equivalent so the PC port can still use it. Record it in `docs/hard-functions.md`.

## Inputs for workers

- `include/game/*.h` and `docs/game-structs.md`: recovered types, globals and scene roles.
- `build/cw/type_tools/m2c/`: m2c drafts of all 1,112 game functions (gitignored, main checkout only).
- `build/cw/game_split_tools/`, `build/cw/game_split_tools_d/`, `build/cw/sound_split_tools/`: the split analysis scripts (gitignored).
- `docs/matching-notes.md`: compiler and layout lessons. Read it first.

## Estimate

Writing game code from scratch is slower than the library near-misses were: roughly 10-20 functions per worker run, so about 60-120 worker runs.
