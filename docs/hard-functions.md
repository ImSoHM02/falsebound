# Hard functions queue

Functions that agents couldn't match within the attempt cap. Each one needs a human pass, a longer permuter run, or a new idea. The unit stays `NonMatching` until fixed; the linked DOL is unaffected.

| Unit | Function | Diff | What's been tried | Notes |
|---|---|---|---|---|
| `dolphin/os/OS.c` | `ClearArena` | 5 words, register allocation only | About 30 source shapes, about 600 micro-variants, compiler `-opt` flags, permuter (2 threads, about 30 min, about 10,000 iterations; best score 30 vs base 40) | Target: base=r4, start=r3, end=r0. Ours: base=r3, start=r4. Local-variable form with `end, start` declaration order is closest. GC/1.3.x gives the target's registers but breaks the rest of the file. Everything else in OS.c is 100%. |
