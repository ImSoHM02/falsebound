# Credits

## Super Smash Bros. Melee decompilation

Source code and headers for the Dolphin SDK, HAL's sysdolphin library (HSD), MSL, MetroTRK and the PowerPC runtime are adapted from the Super Smash Bros. Melee decompilation:

- Repository: https://github.com/doldecomp/melee
- Imported from commit `3a2a8c0fd80a0fee002c63f0dcfc9a1e5e203b46`
- Authors: the doldecomp/melee contributors

That repository has no license file. Its code is included here following the usual practice of sharing SDK and library decompilations between GameCube decomp projects. Files adapted from it carry a header comment naming the original path. Changes made for this game (different SDK, HSD and MSL revisions) are this project's own.

## fdlibm

The MSL math units under `src/MSL/` named `e_*.c`, `k_*.c`, `s_*.c` and `fdlibm.h` are adapted from fdlibm 5.3 (netlib), Copyright (C) 1993-2004 by Sun Microsystems, Inc. Sun's permission notice is preserved at the top of each file: "Permission to use, copy, modify, and distribute this software is freely granted, provided that this notice is preserved."

## Falsebound Kingdom research sheets (Tom and ZZNap1)

The "Yu-Gi-Oh! The Falsebound Kingdom Resources" spreadsheets by **Tom** and **ZZNap1** of the Falsebound Kingdom Discord
(https://discord.com/invite/drP5zY4MBT) were cross-checked against the decompiled code (2026-10-22). From them come:

- every `research` label in [docs/labels.toml](docs/labels.toml) (music track names, the group-7 jingle layers, archive and
  picture descriptions);
- handbook corrections they had right: the `slot_mask` animation bits, the special-attack and skill-card effect kinds, the
  Battle Art text ids and which music events are fades;
- table meanings first documented in their sheets and adopted after checking them in the code: monster class, move kinds, luck
  and initiative, orb colour, sort keys, magic levels, monster ability and terrain names, card level requirements, equipment codes,
  permanent-card sub-effects, facility kinds, the first-capture card of a town, marshal abilities and statuses 6 and 7;
- the first identification of effect modules `b177`-`b179` as the God summon animations.

## Tools

- decomp-toolkit, objdiff and dtk-template by encounter (dtk-template is CC0-1.0)
- m2c (machine code to C decompiler)
- Metrowerks CodeWarrior compilers via the decomp.dev compiler set
