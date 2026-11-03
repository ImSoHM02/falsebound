/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped strands place body of the split-screen modules
 * z020 (Dark Magician's) and z171 (Gemini Elf's): both carry the run 1.8f 2816.0f 768.0f between the rising sparks and the picture slide, which is
 * the literal order of fx_strands32_place (radius k * sin(1.8 * progress), stripe amplitudes 2816 and 768); its
 * height scale and size (16384.0f, 4.0f) are already in the pool there, so the variant had no 1.2f. Nothing calls
 * this function; the linker drops it.
 */
static void fx_scr80_strands_dead(f32* k)
{
    k[0] = 1.8f;
    k[1] = 2816.0f;
    k[2] = 768.0f;
}
