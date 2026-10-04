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

- **Melee saves f30/f31 but the target doesn't?** Check whether the original calls the double libm functions (`sin`, `atan2`, `fmod`, ...) with explicit `(f32)` rounding instead of the `*f` wrappers (`bytecode.c`).
- MWCC emits `rlwimi` for `(x << 8) | *p++` but not for `(x << 8) | *p; p++;`. Fold the post-increment into the expression.
- `x = (a && b)` compiles to a branchy `li 0`/`li 1` form; Melee's `int val = 0; if (...) val = 1;` temporaries (a 1.2.5n-era style) allocate differently.
- **Function-level locals sit lower than block-level ones.** In `texpdag.c`'s `SimplifyByMerge`, a bias-merge snippet only matched with `int v;` declared at function scope and the three loaded values declared (not initialised) in a nested block in the order `cb, op, ab`, then assigned. Wrapping the same code in an inline helper with parameters (loads in the same order) gave the register order rotated by one. Declaration order inside a block fixes the register order of the block's locals, even when the loads are scheduled in a different order.
- **Named temps versus direct field accesses.** `arg0->tev.c_in[0].exp` accessed directly (the loads are CSE'd and copy-propagated) and a local `exp0 = arg0->tev.c_in[0].exp` produce the same instructions but different registers for later uses. The original here used direct accesses in the conditions and a separate `child` variable (`child = arg0->tev.c_in[0].exp`) for the merge.
- **A second variable for a reloaded value.** In `assign_reg` the second `dag_entry->tev` load is a separate local (`tev2`, declared after the loop counters), not a reuse of `tev`. With one variable the register order of `tev`, the ref count and the loop counter came out wrong in every declaration order.
- **Equivalent names are not interchangeable.** `HSD_TExpMakeDag` went from 97 diff words to 8 by writing `sp94[n++] = x` and `sp94[k]` in some places and `base[k]` (where `base = sp94`) in others, as the permuter found; the remaining 8 were the two sort-loop counters, which matched with any outer variable and the inner one named `idx`. When every function-level register is shifted by one except a single variable, suspect an alias that the original used in only some of its statements.
- **A one-line permuter win can be a signedness change.** `order_dag` matched after `u32 dep_bits` became `int dep_bits`; `HSD_TExpSimplify` matched with a copy `cur = texp` passed in the third call and reused for the fourth (`SimplifyByMerge(cur = texp) ... fn(cur)`). Run the permuter on small register-only leftovers before hand-searching.
- **The scheduler runs before register allocation.** `#pragma scheduling off` (diagnostic only, never commit it) shows the unscheduled IR order with the final register choices; compare it with the scheduled output to see which instruction moved. `r0` is handed out to short temporaries only when the temporary's live range is contiguous in the scheduled order, so `slwi r5,r0,2` versus `slwi r0,r0,2` is a scheduling difference, not an allocation one. Other `#pragma opt_*` toggles are a quick way to learn what a pass did, but they never reproduced a target.
- **Pointer-increment loops get coalesced with their start variable; indexed loops don't.** A `for (i = ...; i < 32; ++i, ++k)` loop with `src[k]` (or `base + k`) keeps `src = start` as a separate register and emits the extra `mr` the target has, where `*src++` reuses the start register (`Gecko_ExceptionPPC.cp`'s `ExPPC_PopStackFrame`: 135 diff words became 5).
- **A local aggregate read through two different access paths is not CSE'd.** In `ExPPC_FindExceptionRecord` the fragment struct is filled by an inlined helper through a pointer variable. Reading the same field later through the struct name (`frag.code_start` instead of `fragment->code_start`) makes the compiler reload from the stack, as the original does, and frees the register for the loop variables. A pointer variable that holds the struct's address also stops struct scalar replacement (a plain `&local` argument to an inline function does not).
- **If/else stores to the same lvalue followed by a read are tail-duplicated; a ternary store is not.** `info->x = c ? a : b;` gives one store after the join, two `info->x = ...` assignments give a store per branch.
- **Declaration order can matter.** Moving a block-scope pointer (`p`) to function scope, between the other loop variables, fixed three register numbers in `ExPPC_FindExceptionRecord`. Brute-forcing all orderings of the loop variables (5 to 6 names, about 700 compiles) is quick and worth doing.

- **Physical registers in an `asm {}` block reserve those registers for the whole function.** Use `register u32 g5, g6;` operands instead; their declaration order matters (`THPDec.c`'s `__THPDecompressYUV`, 19 words to 0).
- Error exits gathered at the bottom of a function come from `goto` labels, not early `return`s, even though both emit the same `li; b` blocks. `do {} while (cond)` instead of `while (cond)` can fix a function's entry layout.
- Returning `u32` from a function whose value is a `u8` variable reproduces an extra `clrlwi r3,r3,24`.
- Splitting a 64-bit accumulation into separate statements (`acc = ...; acc += ...;`) can fix temp registers.

## Inlining

- **Register-only swap from a loop-carried value that neither hand edits nor the permuter can move?** Try moving the tail of the function into a `static inline` helper that takes the live values as parameters. `GXFrameBuf.c`'s `GXSetDispCopyYScale` matched in one step this way (the later SDK's `GXGetNumXfbLines` sits in the same place), after about 150 hand variants and about 6,300 permuter iterations failed. The permuter has no gradient when the whole allocation must flip at once.
- **Two instructions swapped and nothing else?** The original may have wrapped that logic in a `static inline` helper. Operand order, ternary vs if/else and result variables didn't change scheduling in `bytecode.c`'s atan2 case; an inline helper did.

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

- **`texpdag.c` is a different (more complete) revision, not Melee's.** Melee's 66 percent fuzzy score hid real algorithm differences. This game's version has a range pass (`fn_8008E014`, called from `HSD_TExpSimplify`, sets `c_range`/`a_range` from clamp, bias and scale), IMM handling and a `c_range`/clamp test in `SimplifySrc`, an extra `c_in[0] = c_in[2]` rule in `SimplifyThis`, and a `SimplifyByMerge` that merges scale and bias with `u8 -> multiplier` tables (the code is 6 KB, Melee's about 2.6 KB). It was rewritten from the disassembly. Two original quirks are kept because the asm shows them: alpha `IMM` falls through into the `TEV` case in `SimplifySrc`, and the alpha swap path of `SimplifyByMerge` tests `HasCnstAlpha(child) && HasCnstAlpha(child)`.
- **Rebuilding a large function from asm.** Decode one phase at a time (here: colour A input, colour D input, alpha A, alpha D), write C with `goto` to a shared merge tail (the asm has one copy of the tail and both condition paths jump to it, which a flag variable does not reproduce), and use `static inline` helpers that return `bool` for the repeated patterns (a switch with per-case `return true`/`false` gives the `li r0,1`/`li r0,0` flag the asm shows). Compare with a diff that normalises register numbers and branch targets (`difflib` over the disassembly): when only registers differ, the instruction stream is right.
- **Compare switch trees.** A `switch` with 3 to 4 cases compiles to a compare tree (`cmpwi 2; beq; bge; ...`), not a jump table, and a single `case` plus `default` compiles to `cmpwi; beq; b default`. That second form is what `fn_8008E014` needed (`switch (HSD_TExpGetType(x)) { case HSD_TE_TEV: ... default: ... }` instead of an `if`).

## Data layout

- `.sdata2` constant pool order follows first use in the unit, including uses in functions that later get dead-stripped. Function definition order and whether a helper is `static` or `static inline` change it. Float literals need the `f` suffix where the original is single precision.
- `.bss` order (GC/1.3.2): uninitialised objects, static or global, are laid out in order of **first use** in the translation unit, including uses in functions the linker later strips. Declaration order doesn't matter. `(void) sym;` isn't a use; `T a[N] = {0}` moves the array to `.data`.
- **Pool or `.bss` order wrong but all code matches?** The original had an earlier function that the linker stripped. An unlinked function that uses the data in the right order fixes it; record it as a fakematch-class stand-in in `docs/hard-functions.md` (`particle.c`, `generator.c`).
- `.sbss` order (CodeWarrior): statics and explicitly initialised globals (`= 0`) come first in declaration order; uninitialised globals come last in **reverse** declaration order (found in `OS.c`).
- `.sbss`/`.sdata` order of statics depends on declaration order and on whether they are explicitly initialised. Zero-initialising them explicitly (`= 0`, `= NULL`) restored the original order in `lobj.c`.
- **If a unit's data order can't be reproduced from source, check whether it's really several units.** Especially suspect this when a flag hack (like `-inline noauto`) was needed. `NMWException.cp` was three translation units (`New.cp`, `exception.cp`, `NMWException.cp`); MWCC emits a class's vtable and RTTI at the end of its unit, so the RTTI-first `.sdata` order only happens when the class lives in an earlier unit.
- A static array referenced from an early function may need an `extern` declaration at the top and its definition after that function; otherwise MWCC addresses it as `...bss.0+offset` instead of through its own symbol (`THPDec.c`'s `__THPMCUBuffer`).
- Fixed offsets in SDK structs can come from explicit padding rather than alignment: `__attribute__((aligned(32)))` on a struct also changes the size of structs that embed it.
- Data symbols that game code or other units reference need real names in `symbols.txt` before a unit can link from source.
- A unit's last `.data`/`.bss` object may need an `align:` hint on the next split object so a Matching neighbour doesn't shift it.

## Assert line numbers

- Under `MUST_MATCH`, HSD's `HSD_ASSERT(line, cond)` takes an explicit line number. This HSD revision's line numbers differ from Melee's in every file.

## Tools and workspace

- Shared helpers are in the main checkout's gitignored `build/cw/sdk_tools/`: `retry.py`/`flip.py`, `odiff.py`/`check_all.py`, `fdis.py`, `doldiff.py`/`symshift.py`.
- Don't name helper scripts after stdlib modules (`dis.py`, `types.py`); they shadow them when `build/` is on `sys.path`.
- Keep your own scripts in your worktree's gitignored `build/`, not the shared session scratchpad. Parallel workers overwrite each other there.
- Copy tool directories into a worktree. **Never junction or symlink them to the main checkout.** Removing a worktree followed a junction once and emptied the main checkout's compilers.
- decomp-permuter: clone it into your worktree's `build/` and run it with at most 2 threads (on Windows `-j1` is often faster: process spawning makes `-j2` slow). On Windows it works with: preprocessing via `mwcceppc -EP`, `objdump_command` set to the repo's `powerpc-eabi-objdump.exe`, a `target.s` from the dtk asm with data offsets hand-patched so the score can reach zero, and the source reduced first (`strip_other_fns.py` fails on multi-line signatures). Also put `C:\Program Files\Git\bin` first in `PATH` (otherwise `shutil.which("bash")` finds WSL's bash and every compile fails), and put `build\binutils` on `PATH`. A self-contained `base.c` with minimal structs, plus a single-function compile harness, gives very fast iterations. Only stop your own permuter processes, never every `permuter.py` on the machine.
- Permuter setup details that cost time on Windows: `objdump_command` replaces the default arguments too, so it must read `"<path>/powerpc-eabi-objdump.exe" -dr -EB -mpowerpc -M broadway` (quote a path with spaces); the permuter runs `compile.sh` through `bash`; `target.o` must contain only the function being permuted, and so must `base.c` (declare callees, drop other functions, and give the type definitions inline because the permuter parses the file with pycparser and does not run `#include` or `#define`); expand macros first with `mwcceppc -EP` and cut the function out of the output by brace matching (the preprocessed text has no indentation, so a line-start `}` is not the function end). Substitute dtk's data labels in `target.s` for the names the compiler emits where you can (`...data.0` for the unit's `.data`); small-data labels such as `@592` depend on the whole unit, so the score keeps a constant floor above 0 and the final check is `odiff.py` on the real build. A permuter run reached ~3 iterations per second per thread on a 6 KB function, which is too slow to find anything big; use it on functions under about 300 instructions.
- The Bash tool's worktree guard refuses commands it cannot analyse (heredocs combined with `python -`, `cd x && bash script.sh`, process-substitution). Put helper scripts in `build/` with the Write tool and run `python build/foo.py`. `pgrep` does not exist in the Windows Bash, so a loop waiting on it ends at once.
- Writing a text file from Python on Windows with the default `open(..., "w")` turns `\n` into `\r\n`. Use `newline=""` for anything in `src/`, or regexes containing `\n` stop matching later.
- Never run `git checkout <file>` to "reset" a file the experiment harness already restores: it discards uncommitted progress. Commit often instead.
- `decompctx.py` generates single-file contexts (`ninja build/GYFEA4/src/<path>.ctx`). It doesn't add `-D` defines; pass `-DMUST_MATCH` and friends when compiling a context. m2c needs the context preprocessed first (`mwcceppc -EP -DM2CTX`).

## Game code (Konami, `src/game/`)

First lessons from `game/pad.c` and `game/sys_init.c` (calibration, 2026-10-04). Flags: `cflags_game` is GC/1.3.2 `-O4,p -inline off -use_lmw_stmw on -sdata 0 -sdata2 0 -str reuse,readonly` (evidence in `docs/compiler-id.md`, last addendum).

- **`-inline off`: nothing is inlined, ever.** Every small function in the source is a real function that callers reach with `bl`, whatever its position in the unit. SDK `static inline` functions that the code calls (`GXPosition3f32`, `GXTexCoord2f32`, `GXColor4u8`, `GXEnd`, ...) are emitted by the compiler as local functions after their first user, in reverse order of first use. Do not write them yourself in a drawing unit; include `<dolphin/gx.h>` and call them. Only helpers that are actually called are emitted.
- **Region A may differ from region D** (`docs/compiler-id.md`, last addendum). If a region A unit cannot be made to match with `off`, try `extra_cflags=["-inline auto"]` on that object in `configure.py` before spending time on the source.
- **A local pointer to a global, declared first, moves the address computation up.** `GamePadState* pad = &game_pad;` as the first statement of `fn_80092D9C` produces the `lis`/`addi` of the global before the range check (the original has them between the first `cmpwi` and the `blt`), where `game_pad.x = ...` after the check puts them after the branch. In `fn_80092DC8` the same local, declared before the pointer into `HSD_PadCopyStatus`, swapped the two address registers (`r3` and `r4`) into the original order; declared after it they were the wrong way round. Try this before anything else when only two `lis`/`addi` pairs are swapped.
- **A tiny accessor that is a bare `lbz` returns `u8`.** `s8 f() { return s.x; }` compiles to `lbz` plus `extsb`; the original accessors for the s8 stick fields have only `lbz`, so they are `u8` functions, and the `s8` function that calls them gets an `extsb` after each `bl` (`fn_80092B08`). Check the callee's last instruction before choosing a return type.
- **Struct copies from a constant.** `GXColor c = {0, 0, 0, 0}; f(&c);` compiles to a 4-byte copy from `.rodata` (`lwz`/`stw`), placed where the declaration is. When the original does the copy in the middle of a function, put the declaration in a nested block right before the call. Declared at the top of the function it is hoisted to the prologue.
- **`.bss` order.** A zero-initialised global (`u8* game_arena_base = NULL;`) is placed before an uninitialised one, which is how `game_arena_base` (`0x801B7468`) comes before the command buffer (`0x801B746C`) although the buffer is used first in the unit.
- **dtk sizes data objects up to the next symbol or section boundary**, so an object can be larger in `symbols.txt` than the compiler emits (here an 8-byte rodata symbol that the code reads 4 bytes from; the compiled object has 4). Code still matches 100 percent and the link is byte-identical (the next unit's `.rodata` is 8-aligned and gets its own padding), but objdiff reports the data percentage below 100.
- **m2c drafts get the control flow right and the types wrong.** Both units followed the drafts' structure, but m2c types `u8` accessors as `?`, turns a returned value into an argument (the cursor that `fn_8008F79C` returns shows up as call arguments of its callers), and drops `u8` casts. Read the disassembly for return types, parameter widths and what a call's `r3` really carries.
- **Scripts.** An `ODIFF_OBJ`-style variant of `build/cw/sdk_tools/odiff.py` that compares an arbitrary compiled object with `build/GYFEA4/obj/<unit>.o` makes `-inline` and source-variant experiments cheap: compile the file directly with the `cflags_game` line from `build.ninja` into a scratch directory under `build/`, then diff. A function-level variant generator (one file per variant, same function name) found the `fn_80092DC8` declaration order in one run.


### `game/light.c` lessons (2026-10-05)

- **This unit is `-inline deferred` with the source in reverse address order.** The `.rodata` layout proves it: auto-struct templates (`HSD_LightDesc d = {0}` etc., copied from rodata) come first in reverse function order, then the float/string pool in forward function order, and `.text` forward. `-inline deferred` emits functions (and templates) in reverse source order; a unit written bottom-up (init first, creators type 0..6, then setters, then the render pass last) reproduces all of it. It needs `extra_cflags=["-inline deferred"]` on the object. A helper that is emitted after its user in `.text` must be defined *before* the user in the source, and must be a plain (non-`inline`) function, or `deferred` inlines it.
- **Struct locals initialised from constants are copied at the point of declaration.** Put them in nested blocks in the order the original copies them (`{ HSD_WObjDesc p = {0}; ...; { HSD_LightDesc l = ...; } }`); the dead stack stores and register order of the seven light creators then match first try.
- **`if (f)` is not `if (f != 0.0f)`** for a float: the former compiles to `fcmpu f1,f0` (value first), the latter constant first.
- **An enum-typed ternary (`c ? ENUM_A : ENUM_B`) compiles to a branch; an int ternary of constants 2/3 compiles to neg/or/srawi/addi.**
- **A struct with an `f64` member gets 8-byte stack alignment**, which is how the 2D quad command (0x48 bytes, aligned 8) was found.
- **Register allocation of loop temporaries depends on variable reuse.** Merging `positional` into the fill-loop counter `i` took `fn_800A2C40` from 70 to 55 differing words, and a random search over which logical variable each live range uses reached 37. The original reused a few generic `int` locals across loops.
