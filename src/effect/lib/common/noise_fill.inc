/*
 * Fills a module's 256-byte noise table with random bytes (an inlined helper of the original: written out in
 * _unresolved, the loop counter and the cursor take other registers). Same body as b103's local copy.
 */
static inline void fx_noise_fill(u8* np)
{
    s32 i;

    for (i = 0; i < 256; i++) {
        *np = (rand() >> 4) & 0xFF;
        np++;
    }
}
