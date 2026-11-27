# Contributing: goals and rules

## Goal

A matching decompilation of Yu-Gi-Oh! The Falsebound Kingdom (GameCube, USA, `GYFEA4`) with decomp-toolkit (dtk) and objdiff, which
is also the source of a native PC port. The port lives in its own repository
(`https://github.com/ImSoHM02/Yu-Gi-Oh---The-Falsebound-Kingdom-PC`), which carries this repository as a git
submodule and builds the game sources with Aurora (a GameCube SDK reimplementation). Static recompilation is out of scope. The REL
effect modules are decompiled and matched like the rest of the game, not translated or recompiled. Dolphin is the reference emulator.

Prefer the USA version (`GYFEA4`). Addresses found online for the PAL version (for example the card table near `0x80186280`) don't apply
to it.

## Getting started

You need your own copy of the game. Follow `README.md` "Building": put the disc image (or the extracted `main.dol`) in
`orig/GYFEA4`, run `python configure.py`, then `ninja`; the build downloads its tools and compilers into `build/` and ends with
`build/GYFEA4/main.dol: OK`. Point objdiff at the repository to compare functions. Before a change is ready, `ninja` must still
print `OK`, and the checkers below must stay clean:

- `python tools/equiv_check.py --no-detail`, `python tools/behav_check.py` and `python tools/defuse_check.py --no-detail` flag likely
  behaviour differences in code that does not match exactly;
- `python tools/readability_check.py` checks comments and the reader-facing docs (0 HIT).

## Matching rules

- Read `docs/matching-notes.md` before matching work (`docs/effect-notes.md` too for the effect modules).
- Matched code requires objdiff 100% plus correct relocations: calls point at the right function by name and address. The objdiff
  percentage alone is not trusted.
- No inline asm and no `#pragma` hacks to force a match of compiled C. Exception: functions that were hand-written assembly in the original
  (SDK PPC and paired-single routines, runtime save/restore helpers, TRK exception vectors) may be written as `asm` functions, as the Melee
  decomp does. This also covers `asm {}` blocks inside a C function for instructions C cannot produce, such as paired-single math in game
  code; the port needs a C fallback for each. Real `#pragma`s the original source used (for example `#pragma scheduling off` in SDK files)
  are allowed when the code evidence supports them.
- Original-code stand-ins: a function whose accepted C forms are exhausted (a retired or parked row in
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
- Comments: source comments describe the game and the code. How a function was matched (lane ids, tools, compiler, register and instruction
  commentary, dates, confidence ratings) goes to `docs/hard-functions.md` or `docs/matching-notes.md`. How a unit is built (sections and
  the literal pool, inline modes, why the source is in descending address order, float-first views) goes to `docs/matching-notes.md`
  section 10; the source keeps at most a one-line pointer such as "The functions are defined in descending address order
  (docs/matching-notes.md, "game/hub.c")." Placeholders for stripped functions say only what remains of them. No progress talk
  ("in progress", "first batch"): it goes stale. A function whose shape is a listed
  fakematch or an odd but accepted form may carry one line, `/* Matching shape: docs/hard-functions.md, <name>. */`
  (`// Matching shape: ...` in files that use line comments), when it has a row there. The decomp names no port files;
  a `TARGET_PC` block may say "PC build: ..." without paths. `tools/readability_check.py` is a gate (0 HIT; known exceptions in `config/readability_known.txt`).
  The same holds for the reader-facing docs (the handbook `docs/game-engine.md`, `README.md`, this file, `docs/recon.md`,
  `CREDITS.md`): they describe the game and the project, not the history of the work; the check's default run scans them too
  (`--docs` for the docs alone, `--no-docs` to skip them). The process record stays in the matching docs.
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

## Repository rules

- Never commit game assets, disc images, extracted content, or original assembly or binaries. Users supply their own disc, verified by
  hash; `game/` holds it and is ignored. Game content that the code reads as data (the event scripts) is not written as C either:
  it sits in a data-only unit with no source file (`game/event_data.c`, like `dolphin/ax/DSPCode.c`), which the console build takes
  from the user's disc.
- The decompilation and the PC port are separate repositories. Nothing here (`src/`, `include/`, `config/`, `configure.py`, `tools/`,
  `docs/`) depends on the port; the port consumes these sources through a submodule pinned to a commit, not the other way round.
  Paths written as `port/...` in older docs and source comments name files of the port repository, whose root was this repository's
  `port/` folder before the split.
- Prefer hooks and wrappers on the port side over edits to decomp sources. A port-only change that has to live in a decomp source must be
  small, guarded (`#ifdef TARGET_PC`), and keep the decomp build matching.
- The port's own design decisions (64-bit layout, load-time data conversion, saves, mods) are in the port repository's `CONTRIBUTING.md`.
