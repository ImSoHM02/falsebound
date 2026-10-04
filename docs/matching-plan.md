# Game code matching plan

Status: **approved by the user (2026-10-04).** Start with step 1 (calibration), then follow the order below.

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

## Early port spike (user decision, 2026-10-05)

The port does not wait for a 100% match. Functionally equivalent C is enough for the PC build, so a port spike runs early, in parallel with matching, to surface blockers while they can still change how the remaining decomp code is written.

- **When:** after the in-flight branches (`light.c`, `text.c`, `save.c`, `gxstate.c` batch 2) are merged and `model.c` has functionally equivalent C for every function. The core units the spike needs (`main.c`, `sys_init.c`, `pad.c`, `camera.c`, `fog.c`, `dvd_file.c`, `gxstate.c`, `model.c`) will be done or nearly done by then. Run it as one `port-worker` alongside the matching workers, inside the 4-5 worker limit.
- **Goals:**
  1. Build the matched and equivalent game units plus HSD for PC against Aurora (the SDK is replaced by Aurora; Aurora's GX runs on WebGPU/Dawn, which provides the Vulkan, Direct3D 12 and Metal backends, so there's no Vulkan renderer to write).
  2. Load one HSD `.dat` archive on PC and decide how to handle 32-bit pointers in relocated archive data (build a 32-bit executable, or rewrite the loaders for 64-bit).
  3. Decide how to handle big-endian game data (byte-swapping at load time versus in accessors).
  4. List what else blocks booting: REL effect modules to link statically, SDK calls Aurora lacks, EFB copies and render-to-texture.
- **Where:** all spike code goes under `port/` (the decomp and the port become separate repos later; see the repo rules in `CLAUDE.md`).
- **Output:** a short report with the decisions for the user to approve, plus any rules the decomp workers should follow from then on (for example, avoiding assumptions that break on 64-bit). Port-layer code is reviewed by the user before merge (`CLAUDE.md`).

## Inputs for workers

- `include/game/*.h` and `docs/game-structs.md`: recovered types, globals and scene roles.
- `build/cw/type_tools/m2c/`: m2c drafts of all 1,112 game functions (gitignored, main checkout only).
- `build/cw/game_split_tools/`, `build/cw/game_split_tools_d/`, `build/cw/sound_split_tools/`: the split analysis scripts (gitignored).
- `docs/matching-notes.md`: compiler and layout lessons. Read it first.

## Estimate

Writing game code from scratch is slower than the library near-misses were: roughly 10-20 functions per worker run, so about 60-120 worker runs.
