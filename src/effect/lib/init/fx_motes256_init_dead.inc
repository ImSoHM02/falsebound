/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the stripped library start state of the 256-mote cloud in b136:
 * its pool carries 24 and 20 (the cloud's two sizes) between fx_motes128n_place's literals and fx_motes256b_place's 0.2,
 * whichever start values the module's own fx_motes256_init_p3 (compiled after `_unresolved`, its new 30 ends the pool)
 * uses. No existing variant of fx_motes256_init has this pair (base 20/20, p1 24/30, p2 24/15). Nothing calls this
 * function; the linker drops it.
 */
static void fx_motes256_init_dead(f32* k)
{
    k[0] = 24.0f;
    k[1] = 20.0f;
}
