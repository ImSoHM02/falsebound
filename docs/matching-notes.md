# Matching notes

Practical lessons from matching the SDK, HSD and Metrowerks libraries (October 2026). Read this before starting matching work. The compilers and flags per library are in `docs/compiler-id.md`.

## The gate

- A unit counts as matched only when it is `Matching` in `configure.py` and `ninja` itself prints `build/GYFEA4/main.dol: OK`. Don't rely on a `sha1sum` of a DOL that might be left over from an earlier build.
- objdiff will show "extra" functions and a low data percentage on units that do match. The CodeWarrior linker dead-strips unreferenced functions, so the original objects don't have them, but the source still does. That's expected.
- Don't prune unreferenced functions from imported source unless the SHA check proves it's safe. Pruning can break inlining decisions and drop data (strings, constants) that the original keeps.
- `check_all.py` doesn't compare NOBITS sections (`.bss`, `.sbss`). A unit can be "FULL" per object and still break the SHA through `.sbss` order.

## Register allocation (GC/1.3.2 and 1.2.5n)

- Register assignment follows the order in which values are created during code generation, not the order of declarations. Reordering declarations alone rarely helps.
- Values produced by an inlined callee that takes a parameter, such as an accessor from a header, are created late and land in the highest registers.
- A block-scoped variable (`{ s32 num = ...; }`) can change the order of loop variables.
- Pointer-increment loops and indexed loops allocate differently. In `controller.c`, only the pointer-increment form with the declaration order `p, mp, cp` gave r3, r4, r5.
- `s32` is `long` under MWCC. `int` and `long` values are treated differently by common-subexpression elimination and loop strength reduction. In `lobj.c`, changing a parameter from `s32` to `int` let a base address be shared across loops.
- Use the real enum types (for example `GXSpotFn`, `GXDistAttnFn`) rather than `s32`/`u32`. The type changes register order.

- **An early `asm` function changes codegen for the rest of the file (GC/1.2.5n).** In `OS.c`, removing the dead `static asm void __OSInitFPRs` that precedes `OSGetConsoleType` switched the whole file to different output (`addi rX,rY,0` instead of `mr`, `bnelr` instead of `bne`+`b`, different scheduling). Keep the original's `asm` functions in place even if the linker strips them. This may explain other units where Melee-era asm functions were removed.

- **Register-only diff with identical instruction order** points at value-creation order, not control flow. Check whether the original used a parameter directly as the loop cursor instead of copying it to a local (`texp.c`'s `HSD_TExpSetReg`).
- **Assert strings reveal original identifiers.** The expression text in `.data` (for example `"clist->type == HSD_TE_CNST"`) gives the original variable names; a wrong name shows up as a small `.data` size diff.
- Test harnesses that compile a copy of a file must keep the same file-name length: `__FILE__` lands in `.data`/`.sdata` and shifts offsets.

- **One basic block with scheduling or register differences and identical instructions?** Run the permuter early. MWCC's copy propagation and CSE normalize away most hand edits (statement order, casts, locals). In `GXAttr.c` about 19,000 hand variants failed; the permuter found a fix in about 320 iterations. Record fakematches in `docs/hard-functions.md`.

- **The scheduler runs before register allocation.** `#pragma scheduling off` (diagnostic only, never commit it) shows the unscheduled IR order with the final register choices; compare it with the scheduled output to see which instruction moved. `r0` is handed out to short temporaries only when the temporary's live range is contiguous in the scheduled order, so `slwi r5,r0,2` versus `slwi r0,r0,2` is a scheduling difference, not an allocation one. Other `#pragma opt_*` toggles are a quick way to learn what a pass did, but they never reproduced a target.
- **Pointer-increment loops get coalesced with their start variable; indexed loops don't.** A `for (i = ...; i < 32; ++i, ++k)` loop with `src[k]` (or `base + k`) keeps `src = start` as a separate register and emits the extra `mr` the target has, where `*src++` reuses the start register (`Gecko_ExceptionPPC.cp`'s `ExPPC_PopStackFrame`: 135 diff words became 5).
- **A local aggregate read through two different access paths is not CSE'd.** In `ExPPC_FindExceptionRecord` the fragment struct is filled by an inlined helper through a pointer variable. Reading the same field later through the struct name (`frag.code_start` instead of `fragment->code_start`) makes the compiler reload from the stack, as the original does, and frees the register for the loop variables. A pointer variable that holds the struct's address also stops struct scalar replacement (a plain `&local` argument to an inline function does not).
- **If/else stores to the same lvalue followed by a read are tail-duplicated; a ternary store is not.** `info->x = c ? a : b;` gives one store after the join, two `info->x = ...` assignments give a store per branch.
- **Declaration order can matter.** Moving a block-scope pointer (`p`) to function scope, between the other loop variables, fixed three register numbers in `ExPPC_FindExceptionRecord`. Brute-forcing all orderings of the loop variables (5 to 6 names, about 700 compiles) is quick and worth doing.

## Inlining

- **If the original has far fewer functions than Melee's version of a file, the missing helpers were probably inlined.** In `ar.c`, plain `static` DMA helpers were inlined by `-inline auto` with no `inline` keyword. Many callee-saved registers (`stmw r14`) and repeated base-register offsets in a big function are the sign.
- Where a constant assignment sits in the source matters: `ARAM_mode = 3` placed one statement too early moved a `li` and gave a scheduling diff.

- `-inline auto` on GC/1.3.2 won't inline a function that has a `for` loop inside a `switch` case. That's why `pobj.c`'s `get_shape_*_xyz` helpers stay out of line, with no pragma needed.
- Stack slots for an inlined callee's locals are laid out in expansion order. A call to a function not yet defined when the caller is compiled is expanded later. Adding a small static wrapper defined earlier can reorder stack slots (`robj.c`'s `resolveCnsPosition`).
- An extra inline level (a tiny static allocation helper) can change register order (`pobj.c`'s `HSD_ShapeSetAlloc`).
- `static inline` helpers are needed when the original has no standalone copy. A plain `static` helper gets emitted as its own function and grows `.text`.

## C++ exception unwinder (`Runtime/Gecko_ExceptionPPC.cp`)

- The compiler has two hidden pragmas, found by disassembling `mwcceppc.exe`: `#pragma exception_terminate` (the rest of the enclosing block runs inside a TERMINATE exception region, effective only inside a function body) and `#pragma exception_magic` (inside a function body before a `try`, it exposes `__exception_magic`, the compiler's hidden `CatchInfo` for the active catch). `__unexpected` and `ExPPC_ThrowHandler`/`ExPPC_UnwindStack` need them for the extab entries to match.
- The unit's functions form a closed cycle that nothing outside references, so the linker dead-strips the whole unit. `#pragma force_active on` (before `ExPPC_LongJump`, reset before `__unregister_fragment`) keeps it, the same way the original must have.
- `extab` padding differs from what `-Cpp_exceptions on` emits by itself: `extab_padding=[0x25, 0x00]` in `configure.py` supplies the trailing bytes.
- A class whose first non-inline virtual is only declared (`std::exception::what`) is a key-function class: its vtable stays extern. Defining it inline emits a weak duplicate vtable, and MWLD drops the duplicate function but leaves a hole for duplicate weak data.
- The literal in `std::bad_exception::what` is `"bad_exception\0\0\0exception"` so the string pool matches the original's rodata size.
- `-str nopool` gives 4-aligned adjacent literals with a hoisted base register; an offset-0 literal use becomes `mr rX,base`.
- `asm` functions in this unit (`ExPPC_LongJump`, `__throw`) are hand-written assembly in the original, so they are `asm` in source.

## Source shape differs from Melee

- This game's HSD and SDK are different revisions from Melee's. Melee's source is a starting point, not the answer.
- `mtx.c`'s `HSD_MtxInverseConcat` only matched with the determinant written inline instead of calling the helper, plus cofactors in row-major order. 5,000 statement-order variations of Melee's form all stalled at 14 diff words.
- A near-miss diff count can hide the right form when it spills one extra register and shifts the stack frame. Score candidates with the prologue and epilogue stripped.

- **Stack frame 8 bytes too small?** An inlined helper that assigns its result to a local before returning (`tmp = ...; return tmp;`) reserves a stack slot in every caller; `return expr;` doesn't. `CARDUnlock.c`'s `rand()` matched this way.

## Data layout

- `.sdata2` constant pool order follows first use in the unit, including uses in functions that later get dead-stripped. Function definition order and whether a helper is `static` or `static inline` change it. Float literals need the `f` suffix where the original is single precision.
- `.sbss` order (CodeWarrior): statics and explicitly initialised globals (`= 0`) come first in declaration order; uninitialised globals come last in **reverse** declaration order (found in `OS.c`).
- `.sbss`/`.sdata` order of statics depends on declaration order and on whether they are explicitly initialised. Zero-initialising them explicitly (`= 0`, `= NULL`) restored the original order in `lobj.c`.
- **If a unit's data order can't be reproduced from source, check whether it's really several units.** Especially suspect this when a flag hack (like `-inline noauto`) was needed. `NMWException.cp` was three translation units (`New.cp`, `exception.cp`, `NMWException.cp`); MWCC emits a class's vtable and RTTI at the end of its unit, so the RTTI-first `.sdata` order only happens when the class lives in an earlier unit.
- Data symbols that game code or other units reference need real names in `symbols.txt` before a unit can link from source.
- A unit's last `.data`/`.bss` object may need an `align:` hint on the next split object so a Matching neighbour doesn't shift it.

## Assert line numbers

- Under `MUST_MATCH`, HSD's `HSD_ASSERT(line, cond)` takes an explicit line number. This HSD revision's line numbers differ from Melee's in every file.

## Tools and workspace

- Shared helpers are in the main checkout's gitignored `build/cw/sdk_tools/`: `retry.py`/`flip.py`, `odiff.py`/`check_all.py`, `fdis.py`, `doldiff.py`/`symshift.py`.
- Keep your own scripts in your worktree's gitignored `build/`, not the shared session scratchpad. Parallel workers overwrite each other there.
- Copy tool directories into a worktree. **Never junction or symlink them to the main checkout.** Removing a worktree followed a junction once and emptied the main checkout's compilers.
- decomp-permuter: clone it into your worktree's `build/` and run it with at most 2 threads. On Windows it works with: preprocessing via `mwcceppc -EP`, `objdump_command` set to the repo's `powerpc-eabi-objdump.exe`, a `target.s` from the dtk asm with data offsets hand-patched so the score can reach zero, and the source reduced first (`strip_other_fns.py` fails on multi-line signatures). Also put `C:\Program Files\Git\bin` first in `PATH` (otherwise `shutil.which("bash")` finds WSL's bash and every compile fails), and put `build\binutils` on `PATH`. A self-contained `base.c` with minimal structs, plus a single-function compile harness, gives very fast iterations. Only stop your own permuter processes, never every `permuter.py` on the machine.
- `decompctx.py` loops forever on `pobj.c`, because the HSD headers include each other in a cycle.
