# Contributing: goals and rules

## Goal

A native PC port of Yu-Gi-Oh! The Falsebound Kingdom (GameCube, USA, `GYFEA4`), built on a decompilation of the game: decomp-toolkit
(dtk) with objdiff for matching, and Aurora (a GameCube SDK reimplementation) for the port. Static recompilation is out of scope. The REL
effect modules are decompiled and matched like the rest of the game, not translated or recompiled. Dolphin is the reference emulator.

Feature targets: a native renderer (no emulated GPU), higher resolution, widescreen with HUD anchoring, uncapped frame rates with the
original fixed-rate game logic, mouse and keyboard, mod support (including adding new monsters without replacing existing ones), and an
in-game settings menu.

Prefer the USA version (`GYFEA4`). Addresses found online for the PAL version (for example the card table near `0x80186280`) don't apply
to it.

## Matching rules

- Read `docs/matching-notes.md` (a short digest) before matching work. The full per-unit lessons are in `docs/matching-log.md`.
- Matched code requires objdiff 100% plus correct relocations: calls point at the right function by name and address. The objdiff
  percentage alone is not trusted.
- No inline asm and no `#pragma` hacks to force a match of compiled C. Exception: functions that were hand-written assembly in the original
  (SDK PPC and paired-single routines, runtime save/restore helpers, TRK exception vectors) may be written as `asm` functions, as the Melee
  decomp does. This also covers `asm {}` blocks inside a C function for instructions C cannot produce, such as paired-single math in game
  code; the port needs a C fallback for each. Real `#pragma`s the original source used (for example `#pragma scheduling off` in SDK files)
  are allowed when the code evidence supports them.
- Original-code stand-ins (2026-10-29): a function whose accepted C forms are exhausted (a retired or parked row in
  `docs/hard-functions.md`) may be linked in the console build from the original game's own code for that one function, taken from the
  user's disc at build time. Nothing from the disc is committed. The function's C stays in the source as the PC port's only version,
  stays functionally equivalent and checked by the gates, and keeps being measured: progress counts it as not matched. Every stand-in
  is listed in `docs/hard-functions.md`. How it works: the C is compiled as usual, then a build step copies the compiled object and
  writes the original's instruction words for the listed function into the copy, keeping our relocations; the linker takes the copy,
  objdiff and the checkers keep reading the pure C object. The step stops the build unless the function's size, relocations and
  references equal the original's and no more words change than its list entry allows (`tools/standin.py`). When the C's size differs
  from the original's, a whole-function entry links the original's whole function instead (its code, relocations and jump tables,
  with the rest of the object moved around it); its entry pins both sizes, and everything else in the object must stay ours and
  equal to the original.
- About three serious attempts per function. After that, mark it `NonMatching` and record it in `docs/hard-functions.md` for the
  permuter or a later pass.
- `NonMatching` code must be functionally equivalent. Verify it against Dolphin's behaviour, not by guessing; `tools/equiv_check.py`
  flags likely behaviour differences.
- `docs/game-engine.md` is the one place that explains how the game works (engine layers, systems, data, file formats, the sound driver,
  the original's own quirks and bugs, compiler facts that shape the code). Anything new about the game goes there in the same change.
- Names proposed while matching go into `docs/proposed-names.md` for a batch rename.

## PC port rules

Matching always wins: these rules govern declarations, types and annotations, never a change that breaks a match.

1. Declare every function with a prototype before use; no implicit declarations (on 64-bit an implicit `int` truncates pointers).
2. Never keep a pointer in a `u32`/`s32` that is later used as a pointer; use `uintptr_t`. `(u32)ptr` is fine for hashing or printing.
   Under CodeWarrior `uintptr_t` is `unsigned int` and `u32` is `unsigned long`, so a swap can change scheduling in arithmetic: check
   objdiff, and cast each operand if needed (`(uintptr_t)base + K + (uintptr_t)(slot << 19)`).
3. Say in a comment when a struct is a file or memory-card image (its bytes come straight from the disc or the card), especially when it
   has pointers, bit-fields or multi-byte fields. Where the original code casts file bytes to a struct, keep the cast (that is what
   matches); the port converts the data at load. Don't add such overlays beyond what the original does.
4. Annotate archive-resident structs with the `DAT_*` macros from `include/dat_macros.h` (`DAT_COUNT`, `DAT_TERMINATED`, `DAT_IF`,
   `DAT_BLOB`, `DAT_TYPE`) as their types are recovered. They cost nothing in the CodeWarrior build and are the port's descriptor source.
5. Use `GAME_STATIC_ASSERT(sizeof == ...)` layout checks for pointer-free structs only; structs with pointers differ on 64-bit.
6. Don't rely on CodeWarrior `inline` linkage, `extern inline` or definition order for calls.
7. Keep platform side effects (threads, VI, DVD) in the existing small units, not scattered through game code.

A struct that holds a copy of part of a pointer-bearing struct must not be a console-sized byte block: type it with the source's members
under `TARGET_PC` and check the offsets in a self test (`docs/matching-notes.md` section 8).

Small `#ifdef TARGET_PC` edits in game code are allowed for 64-bit layout problems the port finds, when the GameCube branch stays
unchanged and the match is checked. Plain `sizeof` replacements that keep the match need no guard.

## Port design decisions

- 64-bit build, with load-time struct rebuilds from type descriptors (the `DAT_*` annotations).
- Typed byte-swap at load; GPU data and keyframe streams stay big-endian; no accessors in game code.
- Mission scripts and map files are converted at load with a per-opcode layout table.
- PC saves are PC-native (no GameCube save compatibility).
- New monsters use 16-bit ids on PC (owner decision 2026-10-31: a cap of 10,000 ids, 9,809 new monsters): the "no monster" marker is
  `0xFFFF` on PC, and `0xFF` and three ids whose text formulas collide are reserved (`docs/new-monsters.md` section 12). The GameCube
  build keeps the original 8-bit ids and stays byte-identical (type names that are `u8` there, or `TARGET_PC` blocks).
- PC saves are version 3 since the larger monster list (37 blocks; a key table maps each new id to its mod's monster). Older PC saves
  are converted at start, with a backup of the original; builds from before that cannot load a version 3 save.
- Mods are data only: effect modules (code) are never loaded from a mod; a mod picks and reskins existing effects instead.

## Repository rules

- Never commit game assets, disc images, extracted content, or original assembly or binaries. Users supply their own disc, verified by
  hash; `game/` holds it and is ignored. Game content that the code reads as data (the event scripts) is not written as C either:
  it sits in a data-only unit with no source file (`game/event_data.c`, like `dolphin/ax/DSPCode.c`), which the console build takes
  from the user's disc.
- The decompilation and the port are kept separable (they become two repositories later). All port code and port docs live in their own
  top-level directory. The decomp side (`src/`, `include/`, `config/`, `configure.py`, `tools/`, `docs/`) never depends on the port; the
  port consumes the decomp sources, not the other way round.
- Prefer hooks and wrappers on the port side over edits to decomp sources. A port-only change that has to live in a decomp source must be
  small, guarded (`#ifdef TARGET_PC`), and keep the decomp build matching.
- Port-layer changes are reviewed by the maintainer before merge.
