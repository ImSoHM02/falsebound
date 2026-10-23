/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the stripped library start state of the ribbon (b073, b146):
 * the pool carries the ribbon start's literals with 1.5 where the modules' own starts (fx_rib_init, fx_rib_init_p1,
 * compiled after _unresolved) store 1.4, ahead of the step, place and draw bodies' literals. No existing ribbon start
 * stores 1.5. Nothing calls this function; the linker drops it.
 */
static void fx_rib_init_dead(f32* k)
{
    k[0] = 24.0f;
    k[1] = 16.0f;
    k[2] = 4.0f;
    k[3] = 2.0f;
    k[4] = 1.5f;
    k[5] = 8.0f;
    k[6] = 3.0f;
    k[7] = 64.0f;
    k[8] = 0.8f;
    k[9] = 128.0f;
    k[10] = 32.0f;
    k[11] = 20.0f;
}
