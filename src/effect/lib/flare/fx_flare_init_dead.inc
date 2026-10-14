/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the flare part's library start state, which the linker
 * stripped: b048 (and the modules that share fx_flare_draw) carry the literals 14, 10, -10, 5 (10 and 5 are often pooled by then) between the stream bodies'
 * and the draw's literals, whichever start values the module's own init uses (the module's init is compiled after
 * `_unresolved`, its literals 50 and 0.05 end the pool). Nothing calls this function; the linker drops it.
 */
static void fx_flare_init_dead(f32* k)
{
    k[0] = 14.0f;
    k[1] = 10.0f;
    k[2] = -10.0f;
    k[3] = 5.0f;
}
