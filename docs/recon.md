# Phase 0 recon: Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4)

Date: 2026-10-02. Tools: decomp-toolkit (dtk) 1.8.4. Scratch analysis output lives in `build/recon/` (gitignored).

## Disc

| | |
|---|---|
| Game ID | `GYFEA4` |
| Size | 1,459,978,240 bytes (same as Redump) |
| ISO SHA-1 | `4668698865061072a1d2dabf43ae04d2ad3b6ff1` |
| ISO CRC-32 | `37da5157` |
| Redump USA (disc/7562) SHA-1 | `809a89a8484e898f999e26d3927b5ad816b98cbb` (CRC `8f1e8dca`) |
| **main.dol SHA-1** | **`1fad2150196a99221f9f52bf748eb25b17076825`** |

The ISO does **not** match Redump's hash. The size is identical and the unused padding contains junk data rather than zeros, so this is most likely a different dumper or a conversion (for example NKit), not a damaged disc. The decomp only depends on `main.dol`, so its SHA-1 above is the build target. It would still be worth checking that hash against a Redump-verified dump.

Disc contents (extracted to `orig/GYFEA4/`, gitignored): 184 files, about 559 MB.
- **No separate REL files, but there are REL modules inside archives.** `main.dol` (1.55 MiB) holds the main program. Type recovery (2026-10-04) found that effect code is loaded at runtime from REL modules packed inside `effect/*_MODULE.MRG` (`B_MODULE.MRG` about 6 MB, `Z_MODULE.MRG` about 10 MB), via `OSLink` in the loader at `0x800A90AC`. That code is not yet extracted, split or counted in progress. See `docs/game-structs.md`.
- `.MRG` archives (62), `.lsc` script files (56, e.g. `J01.lsc`; probably mission/level scripts), `.dat`/`.DAT` map data, `.tpl` textures, `.thp` movies, and `.pac` sound banks in `sd_intr/` and `sd_strm/`.

## main.dol layout

Entry point `0x80003140`. `.text` is `0x80005BA0`–`0x800EACD4` (0xE5134 bytes). dtk's analysis found **2,732 functions**, 261 of them named automatically by signature (SDK and runtime).

| Region | Range | Functions | Bytes | Contents |
|---|---|---|---|---|
| A | `0x80005BA0`–`0x800301B0` | 150 | 0x2A610 | Game code, starting with `main`. Large functions (~1.1 KB average). |
| B | `0x800301B0`–`0x80063000` | 912 | 0x32E60 | Dolphin SDK (OS, GX, DVD, ...), then MetroTRK, the C++/EABI runtime and the MSL C library (in that order). |
| C | `0x80063000`–`0x8008B000` | 528 | 0x28344 | Debug stubs (EXI2/AMC/DB), then **HAL's sysdolphin base library (HSD)**. |
| D | `0x8008B000`–`0x800D7F68` | 986 | 0x4CC0C | Game code built on HSD (`custom_class_library`, `custom_hsd_mobj1`, `Model/BATTLE%02d.MRG`, ...). |
| E | `0x800D7F68`–`0x800DB000` | 48 | 0x30C0 | Dolphin SDK SI and EXI. |
| F | `0x800DB000`–`0x800EAD00` | 96 | 0xFCAC | Sound driver (`/sd_intr/grp.pac`, `/sd_strm/str.pac`). **C++** with exception tables. |

**Refined boundaries (from `docs/compiler-id.md`):** SDK `0x8003021C`–about `0x80051700`; MSL/TRK/runtime about `0x80052178`–`0x80063134`; debug stubs `0x80063018`–`0x80063C10`; HSD `0x80063C10`–`0x8008F5A8`; game code D starts at `0x8008F5A8`, not `0x8008B000`. The function counts in the table above use the original rough boundaries.

Region boundaries are approximate. They come from signature-named functions and the source-file strings each function references. Splitting into real translation units comes in Phase 1.

So the game itself is about **1,136 functions / ~485 KB** (A + D). The rest is libraries.

## Key findings

1. **The engine library is HAL's sysdolphin (HSD), the same one Super Smash Bros. Melee uses.** The DOL contains `sysdolphin_base_library` class names and assert file names for `dobj.c`, `tobj.c`, `tev.c`, `mobj.c`, `aobj.c`, `lobj.c`, `cobj.c`, `fobj.c`, `pobj.c`, `jobj.c`, `displayfunc.c`, `initialize.c`, `video.c`, `mtx.c`, `util.c`, `objalloc.c`, `robj.c`, `id.c`, `wobj.c`, `fog.c`, `perf.c`, `list.c`, `memory.c`, `class.c`, `hash.c`, `texp.c`, `texpdag.c`, `shadow.c`, `bytecode.c`. These link in **the same order as in Melee's decomp** (doldecomp/melee, now fully matched). Function sizes differ from Melee's, so it's a different HSD revision or build, not identical code. Melee's matched HSD source is still a very strong starting point for this ~165 KB library. HSD's GObj, psdisp, synth/audio, card and debug-console modules are **not** linked (Konami used its own sound driver); debug.c and an early, reduced particle system are. The final HSD extent is `0x80063C10`-`0x8008F5A8`, 518 functions, about 178 KB (see the addenda in `docs/compiler-id.md`).
2. **The game code is C, not C++.** `.ctors` is empty and the exception tables only cover the sound driver and the runtime. Plain C is the easiest case for matching.
3. **The SDK is from mid-2002**: `Dolphin OS $Revision: 54 $`, kernel built `Jun 5 2002 02:09:12`; DSP init built `Dec 17 2001`. About 245 SDK functions (mostly GX and DVD) have exactly the same sizes and order as in Melee, so much of the SDK should come straight from existing decomps.
4. **No symbols.** No `.map`, no debug build, and no source paths for game code. The game code also contains very few strings (release build with asserts stripped from game code). Function and struct names have to come from analysis.
5. The Metrowerks TRK debug kernel is linked in (normal for retail builds).

## Compiler: identified, see `docs/compiler-id.md`

The section below was written before identification and is kept for history.

### Original notes

Melee's decomp uses CodeWarrior `GC/1.2.5n` for game and HSD code, `GC/1.1p1` for some libraries, and linker `GC/1.3.2`. Falsebound was built later (JP Dec 2002, US Nov 2003), so a later compiler such as GC/1.3.x or 2.0 is plausible. **This is the next task.** Take a few small HSD functions from Melee's decomp, compile them with each candidate CodeWarrior version, and compare against this DOL. The SDK and HSD may also have been prebuilt libraries with their own compiler, separate from the game code.

## What this means for the plan

- Better than the original estimate: a single DOL with no RELs, C game code, and a large shared engine library with a fully matched reference implementation.
- Rough split of the effort: SDK+MSL (~210 KB) mostly reusable; HSD (~165 KB) adapted from Melee; sound driver (~65 KB, C++) and game code (~485 KB) are new work. The game code is where the agents' time goes.
- Melee's `include/` headers for HSD structs (`HSD_JObj`, `HSD_DObj`, ...) can be reused for the game code that uses HSD (region D).

## Next steps

1. Scaffold the dtk-template project (Phase 1) and rebuild a SHA-1-identical `main.dol` from the split.
2. Identify the compiler(s) using HSD functions with known Melee source.
3. Pin translation-unit boundaries for SDK, MSL and HSD using Melee's `splits.txt` as a guide.
