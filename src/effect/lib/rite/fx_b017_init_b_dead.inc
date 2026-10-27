/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped body of b017: the module's pool holds 40 right
 * after the library trail start's 32 0.8 0.3 and ahead of fn_67_3FB4's 1.01, and nothing in .text reads it there
 * (b017's second start fn_67_968, compiled after _unresolved, reads it). The float stores of fn_67_968 are
 * 40 16 64 32 64 32 (rmax hmax kr_a kh_a kr_b kh_b), and all but the 40 are already in the pool at this point, so an
 * earlier copy of that start leaves exactly this word (as b017's fx_b017_init_dead does for the first start).
 * Nothing calls this copy; the linker drops it, only the pool stays.
 */
static void fx_b017_init_b_dead(f32* out)
{
    out[0] = 40.0f;
    out[1] = 16.0f;
    out[2] = 64.0f;
    out[3] = 32.0f;
}
