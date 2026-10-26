/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the stripped library copy of the part A start of the b007
 * family: b007, b010 and b011 all hold the run 2, 6, 10, 24, 1.2, 3, 16, 5, 8, 32 right after the common pool prefix,
 * which is fx_b7_a_init's literals in first-use order without its last one (0.2, pooled later by fx_part_place), so the
 * library's copy of that start had another value there. The modules' own starts are compiled after _unresolved and
 * reuse these entries. Nothing calls this copy; the linker drops it, only the pool stays.
 */
static void fx_b7_a_dead(f32* out)
{
    out[0] = 2.0f;
    out[1] = 6.0f;
    out[2] = 10.0f;
    out[3] = 24.0f;
    out[4] = 1.2f;
    out[5] = 3.0f;
    out[6] = 16.0f;
    out[7] = 5.0f;
    out[8] = 8.0f;
    out[9] = 32.0f;
}
