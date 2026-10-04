# Hard functions queue

Functions that agents couldn't match within the attempt cap. Each one needs a human pass, a longer permuter run, or a new idea. The unit stays `NonMatching` until fixed; the linked DOL is unaffected.

| Unit | Function | Diff | What's been tried | Notes |
|---|---|---|---|---|
| `dolphin/os/OS.c` | `ClearArena` | 5 words, register allocation only | About 30 source shapes, about 600 micro-variants, compiler `-opt` flags, permuter (2 threads, about 30 min, about 10,000 iterations; best score 30 vs base 40) | Target: base=r4, start=r3, end=r0. Ours: base=r3, start=r4. Local-variable form with `end, start` declaration order is closest. GC/1.3.x gives the target's registers but breaks the rest of the file. Everything else in OS.c is 100%. |
| `sysdolphin/baselib/texpdag.c` | `CalcDistance` | 36 words, register allocation only | Declaration/statement order of `p`/`idx`/`i`, `tevs[i]` vs pointer, separate inner counter, `for`/`while` forms, `s32`/`u32`/`u8` index, comparison operand order, `(*p)` vs `tev`; permuter about 25 min at 2 threads (setup in the texpdag worker's `build/perm/CalcDistance/`, now removed) | The three inlined recursion copies have cursor `p` in r4 and index `idx` in r3; the original has them the other way round. The outermost copy matches. The other 10 functions in texpdag.c are exact. |

## Fakematches

Units that match byte for byte, but where the source contains an artifact that the original almost certainly didn't have. They pass the gate and are functionally equivalent. A human should look for the natural form when convenient, and keep the match if it's replaced.

| Unit | Function | Artifact | Found by |
|---|---|---|---|
| `dolphin/gx/GXAttr.c` | `__GXCalculateVLim` | The `b = (GET_REG_FIELD(gx->vatA[0], 1, 9) == 1) ? 3 : 1;` statement is duplicated; the first copy is dead. It changes CSE hoisting and register live ranges so the compare lands in the original slot. | decomp-permuter (about 320 iterations) after about 19,000 hand variants failed |
| `sysdolphin/baselib/particle.c` | `psInitDataBankLoad` (unlinked stand-in) | Adapted from Melee. The linker strips it, but its first-use order of the bank tables sets the unit's `.bss` layout. The original had some stripped function here; this one can't be verified against the DOL. | particle-group worker |
| `sysdolphin/baselib/generator.c` | `psGeneratorEmit` (unlinked stand-in) | The opening of Melee's later emission function. Stripped by the linker; its constants reproduce the `.sdata2` pool order. Unverifiable against the DOL. | particle-group worker |
