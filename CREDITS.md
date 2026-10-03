# Credits

## Super Smash Bros. Melee decompilation

Source code and headers for the Dolphin SDK, HAL's sysdolphin library (HSD), MSL, MetroTRK and the PowerPC runtime are adapted from the Super Smash Bros. Melee decompilation:

- Repository: https://github.com/doldecomp/melee
- Imported from commit `3a2a8c0fd80a0fee002c63f0dcfc9a1e5e203b46`
- Authors: the doldecomp/melee contributors

That repository has no license file. Its code is included here following the usual practice of sharing SDK and library decompilations between GameCube decomp projects. Files adapted from it carry a header comment naming the original path. Changes made for this game (different SDK, HSD and MSL revisions) are this project's own.

## fdlibm

The MSL math units under `src/MSL/` named `e_*.c`, `k_*.c`, `s_*.c` and `fdlibm.h` are adapted from fdlibm 5.3 (netlib), Copyright (C) 1993-2004 by Sun Microsystems, Inc. Sun's permission notice is preserved at the top of each file: "Permission to use, copy, modify, and distribute this software is freely granted, provided that this notice is preserved."

## Tools

- decomp-toolkit, objdiff and dtk-template by encounter (dtk-template is CC0-1.0)
- m2c (machine code to C decompiler)
- Metrowerks CodeWarrior compilers via the decomp.dev compiler set
