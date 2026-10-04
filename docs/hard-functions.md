# Hard functions queue

Functions that agents couldn't match within the attempt cap. Each one needs a human pass, a longer permuter run, or a new idea. The unit stays `NonMatching` until fixed; the linked DOL is unaffected.

| Unit | Function | Diff | What's been tried | Notes |
|---|---|---|---|---|
| `dolphin/os/OS.c` | `ClearArena` | 5 words, register allocation only | About 30 source shapes, about 600 micro-variants, compiler `-opt` flags, permuter (2 threads, about 30 min, about 10,000 iterations; best score 30 vs base 40) | Target: base=r4, start=r3, end=r0. Ours: base=r3, start=r4. Local-variable form with `end, start` declaration order is closest. GC/1.3.x gives the target's registers but breaks the rest of the file. Everything else in OS.c is 100%. |
| `Runtime/Gecko_ExceptionPPC.cp` | `ExPPC_PopStackFrame` | 5 words, pre-loop scheduling only (cmpwi lands before the source-pointer computation, which then uses r5 instead of r0 for its shift temporary) | Index-form loops (135 words to 5), about 60 source shapes for the GPR loop (src as pointer, index, expression forms, `ngprs` variable or expression, loop-header forms), all declaration orders, element types, `#pragma opt_*` probes, permuter (2 threads, 40 plus 15 plus 25 min; best score 160 with k=32 artifact, worse by instruction diff) | Everything else in the function matches, including both FPR loops. Target schedule is `subfic r4,r0,32; slwi r0,r0,2; subf r5,r0,r9; cmpwi r4,32; slwi r0,r4,2; subfic r4,r4,32; add r6,r3,r0`. Ours hoists `cmpwi` after the `subfic` and interleaves the source-pointer shifts. Scheduler is pre-RA, so the target's IR must differ slightly. The unit stays NonMatching only because of this and `__unexpected`. |
| `Runtime/Gecko_ExceptionPPC.cp` | `__unexpected` | 1 instruction: `addi r3,r30,0` in the target, `mr r3,r30` ours (the offset-0 string literal for the second `ExPPC_SpecMatches` call) | About 30 forms of the literal (casts, `+ 0`, locals, static arrays, indexing), const-qualified parameter, string pooling modes, `#pragma peephole/scheduling/opt_*` probes | Every offset-0 literal use compiles to `mr`. The target base register is `lbl_800EB888 + 0` and the other literals are `+20`/`+60` addi's. Everything else in the function, including the extab, matches. |

## Fakematches

Units that match byte for byte, but where the source contains an artifact that the original almost certainly didn't have. They pass the gate and are functionally equivalent. A human should look for the natural form when convenient, and keep the match if it's replaced.

| Unit | Function | Artifact | Found by |
|---|---|---|---|
| `dolphin/gx/GXAttr.c` | `__GXCalculateVLim` | The `b = (GET_REG_FIELD(gx->vatA[0], 1, 9) == 1) ? 3 : 1;` statement is duplicated; the first copy is dead. It changes CSE hoisting and register live ranges so the compare lands in the original slot. | decomp-permuter (about 320 iterations) after about 19,000 hand variants failed |
| `Runtime/Gecko_ExceptionPPC.cp` | `ExPPC_ThrowHandler` | `ex_specification* spec = (0, (ex_specification*)cursor.info.action_pointer);` (comma expression) | decomp-permuter |
| `Runtime/Gecko_ExceptionPPC.cp` | `ExPPC_FindExceptionRecord` | The fragment struct is filled through a pointer variable (`fragment`) over a plain local (`frag`), and the later `current_function` and `data_start` reads use `frag.` directly. The second access path stops load CSE and gives the original's reload. The ternary store of `info->exception_record` and the `unsigned long end` local in the large-table loop are probably natural. | Hand search after the permuter pointed at the access path |
| `Runtime/Gecko_ExceptionPPC.cp` | `std::bad_exception::what` | Literal `"bad_exception\0\0\0exception"` with embedded NULs to reproduce the original rodata size | Hand |
| `Runtime/Gecko_ExceptionPPC.cp` | `std::exception::what` | Declared but not defined in the unit, so the vtable stays extern | Hand |
