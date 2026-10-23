/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the literals 24 and 0.2 that b045's pool carries after the
 * grid bodies and before _unresolved's own (a stripped 256-mote start: fx_motes256_init_p4 stores 24 first). Nothing
 * calls this function; the linker drops it.
 */
static void fx_gr45_motes_dead(f32* k)
{
    k[0] = 24.0f;
    k[1] = 0.2f;
}
