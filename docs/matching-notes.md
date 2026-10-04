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

- **Function-level locals sit lower than block-level ones.** In `texpdag.c`'s `SimplifyByMerge`, a bias-merge snippet only matched with `int v;` declared at function scope and the three loaded values declared (not initialised) in a nested block in the order `cb, op, ab`, then assigned. Wrapping the same code in an inline helper with parameters (loads in the same order) gave the register order rotated by one. Declaration order inside a block fixes the register order of the block's locals, even when the loads are scheduled in a different order.
- **Named temps versus direct field accesses.** `arg0->tev.c_in[0].exp` accessed directly (the loads are CSE'd and copy-propagated) and a local `exp0 = arg0->tev.c_in[0].exp` produce the same instructions but different registers for later uses. The original here used direct accesses in the conditions and a separate `child` variable (`child = arg0->tev.c_in[0].exp`) for the merge.
- **A second variable for a reloaded value.** In `assign_reg` the second `dag_entry->tev` load is a separate local (`tev2`, declared after the loop counters), not a reuse of `tev`. With one variable the register order of `tev`, the ref count and the loop counter came out wrong in every declaration order.
- **Equivalent names are not interchangeable.** `HSD_TExpMakeDag` went from 97 diff words to 8 by writing `sp94[n++] = x` and `sp94[k]` in some places and `base[k]` (where `base = sp94`) in others, as the permuter found; the remaining 8 were the two sort-loop counters, which matched with any outer variable and the inner one named `idx`. When every function-level register is shifted by one except a single variable, suspect an alias that the original used in only some of its statements.
- **Open: `CalcDistance` in `texpdag.c` (36 words, registers only).** The three inlined copies of the recursion have the cursor `p` in r4 and the index `idx` in r3, the original has r3 and r4 (the outermost, non-inlined copy matches). Source-level variants that all compiled to the same 36 diffs: declaration and statement order of `p`/`idx`/`i`, `tevs[i]` instead of a pointer, a separate inner loop counter, `for` with commas, `while`, `s32`/`u32`/`u8` for `idx`, operand order of every comparison, and using `(*p)` instead of `tev` in the inner loops. About 25 minutes of permuter (2 threads) found nothing real.
- **A one-line permuter win can be a signedness change.** `order_dag` matched after `u32 dep_bits` became `int dep_bits`; `HSD_TExpSimplify` matched with a copy `cur = texp` passed in the third call and reused for the fourth (`SimplifyByMerge(cur = texp) ... fn(cur)`). Run the permuter on small register-only leftovers before hand-searching.

## Inlining

- `-inline auto` on GC/1.3.2 won't inline a function that has a `for` loop inside a `switch` case. That's why `pobj.c`'s `get_shape_*_xyz` helpers stay out of line, with no pragma needed.
- Stack slots for an inlined callee's locals are laid out in expansion order. A call to a function not yet defined when the caller is compiled is expanded later. Adding a small static wrapper defined earlier can reorder stack slots (`robj.c`'s `resolveCnsPosition`).
- An extra inline level (a tiny static allocation helper) can change register order (`pobj.c`'s `HSD_ShapeSetAlloc`).
- `static inline` helpers are needed when the original has no standalone copy. A plain `static` helper gets emitted as its own function and grows `.text`.

## Source shape differs from Melee

- This game's HSD and SDK are different revisions from Melee's. Melee's source is a starting point, not the answer.
- `mtx.c`'s `HSD_MtxInverseConcat` only matched with the determinant written inline instead of calling the helper, plus cofactors in row-major order. 5,000 statement-order variations of Melee's form all stalled at 14 diff words.
- A near-miss diff count can hide the right form when it spills one extra register and shifts the stack frame. Score candidates with the prologue and epilogue stripped.

- **Stack frame 8 bytes too small?** An inlined helper that assigns its result to a local before returning (`tmp = ...; return tmp;`) reserves a stack slot in every caller; `return expr;` doesn't. `CARDUnlock.c`'s `rand()` matched this way.

- **`texpdag.c` is a different (more complete) revision, not Melee's.** Melee's 66 percent fuzzy score hid real algorithm differences. This game's version has a range pass (`fn_8008E014`, called from `HSD_TExpSimplify`, sets `c_range`/`a_range` from clamp, bias and scale), IMM handling and a `c_range`/clamp test in `SimplifySrc`, an extra `c_in[0] = c_in[2]` rule in `SimplifyThis`, and a `SimplifyByMerge` that merges scale and bias with `u8 -> multiplier` tables (the code is 6 KB, Melee's about 2.6 KB). It was rewritten from the disassembly. Two original quirks are kept because the asm shows them: alpha `IMM` falls through into the `TEV` case in `SimplifySrc`, and the alpha swap path of `SimplifyByMerge` tests `HasCnstAlpha(child) && HasCnstAlpha(child)`.
- **Rebuilding a large function from asm.** Decode one phase at a time (here: colour A input, colour D input, alpha A, alpha D), write C with `goto` to a shared merge tail (the asm has one copy of the tail and both condition paths jump to it, which a flag variable does not reproduce), and use `static inline` helpers that return `bool` for the repeated patterns (a switch with per-case `return true`/`false` gives the `li r0,1`/`li r0,0` flag the asm shows). Compare with a diff that normalises register numbers and branch targets (`difflib` over the disassembly): when only registers differ, the instruction stream is right.
- **Compare switch trees.** A `switch` with 3 to 4 cases compiles to a compare tree (`cmpwi 2; beq; bge; ...`), not a jump table, and a single `case` plus `default` compiles to `cmpwi; beq; b default`. That second form is what `fn_8008E014` needed (`switch (HSD_TExpGetType(x)) { case HSD_TE_TEV: ... default: ... }` instead of an `if`).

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
- decomp-permuter: clone it into your worktree's `build/` and run it with at most 2 threads. On Windows it works with: preprocessing via `mwcceppc -EP`, `objdump_command` set to the repo's `powerpc-eabi-objdump.exe`, a `target.s` from the dtk asm with data offsets hand-patched so the score can reach zero, and the source reduced first (`strip_other_fns.py` fails on multi-line signatures). Only stop your own permuter processes, never every `permuter.py` on the machine.
- Permuter setup details that cost time on Windows: `objdump_command` replaces the default arguments too, so it must read `"<path>/powerpc-eabi-objdump.exe" -dr -EB -mpowerpc -M broadway` (quote a path with spaces); the permuter runs `compile.sh` through `bash`; `target.o` must contain only the function being permuted, and so must `base.c` (declare callees, drop other functions, and give the type definitions inline because the permuter parses the file with pycparser and does not run `#include` or `#define`); expand macros first with `mwcceppc -EP` and cut the function out of the output by brace matching (the preprocessed text has no indentation, so a line-start `}` is not the function end). Substitute dtk's data labels in `target.s` for the names the compiler emits where you can (`...data.0` for the unit's `.data`); small-data labels such as `@592` depend on the whole unit, so the score keeps a constant floor above 0 and the final check is `odiff.py` on the real build. A permuter run reached ~3 iterations per second per thread on a 6 KB function, which is too slow to find anything big; use it on functions under about 300 instructions.
- The Bash tool's worktree guard refuses commands it cannot analyse (heredocs combined with `python -`, `cd x && bash script.sh`, process-substitution). Put helper scripts in `build/` with the Write tool and run `python build/foo.py`. `pgrep` does not exist in the Windows Bash, so a loop waiting on it ends at once.
- Writing a text file from Python on Windows with the default `open(..., "w")` turns `\n` into `\r\n`. Use `newline=""` for anything in `src/`, or regexes containing `\n` stop matching later.
- Never run `git checkout <file>` to "reset" a file the experiment harness already restores: it discards uncommitted progress. Commit often instead.
- `decompctx.py` loops forever on `pobj.c`, because the HSD headers include each other in a cycle.
