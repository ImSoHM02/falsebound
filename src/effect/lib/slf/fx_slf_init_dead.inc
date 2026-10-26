/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped start state of the Slifer library: z163, z181 and
 * z271 all open their pool (after the common prefix) with 2.5, 40, 0.4, 10, 20, 2, 1.05, 32, 4, 30, 80, 8, the shape of
 * z110's start (fx_z110_init: 2.5, 60, 0.6, 20, 0.3, 6, 12, 2, 1.05, 10, 32, 4, 30, 80, 8) with other values, while the
 * modules' own starts (fx_slf_init, fx_slf271_init, compiled after _unresolved) use none of 40, 0.4, 32 or 8 and add
 * their own literals at the pool's end. Nothing calls this function; the linker drops it.
 */
static void fx_slf_init_dead(f32* k)
{
    k[0] = 2.5f;
    k[1] = 40.0f;
    k[2] = 0.4f;
    k[3] = 10.0f;
    k[4] = 20.0f;
    k[5] = 2.0f;
    k[6] = 1.05f;
    k[7] = 32.0f;
    k[8] = 4.0f;
    k[9] = 30.0f;
    k[10] = 80.0f;
    k[11] = 8.0f;
}
