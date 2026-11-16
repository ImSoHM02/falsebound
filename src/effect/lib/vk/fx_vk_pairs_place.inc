/*
 * Places z094's 128 spark pairs (fx_volley_sparks_place without the start points: the pairs are placed round the origin
 * and moved to each target by the per-target matrix of the draw): pair i sits on a sphere whose radius grows with its
 * progress, its second point 0xD00 behind. The size follows the sine of the progress plus a wobble, the alpha fades
 * over the second half.
 */
static void fx_vk_pairs_place(FxSlfCtl* ctl, FxVkWork* w, FxVkScratch* sc)
{
    s32 i;
    s32 k;
    s32 p;
    s32 pt_prog;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    f32 grow;
    f32 radius;
    f32 pt_y;

    for (i = 0; i < 128; i++) {
        p = w->prog2[i];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
        }
        grow = w->size_swing2 + w->size_wobble2 * math_sin(size_seed);
        radius = math_sin(p);
        radius = radius * grow;
        sc->pair_size[i] = w->size2 + radius;
        pt_prog = p;
        for (k = 0; k < 2; k++) {
            radius = (w->r2 * (f32)pt_prog) / 16384.0f;
            if (pt_prog < 0) {
                pt_prog = 0;
            } else if (pt_prog > 0x4000) {
                pt_prog = 0x4000;
            }
            pt_y = radius * math_sin(elev_seed + 0x4000);
            radius = radius * math_sin(elev_seed);
            sc->pair[i][k].x = radius * math_sin(turn_seed);
            sc->pair[i][k].y = pt_y;
            sc->pair[i][k].z = radius * math_sin(turn_seed + 0x4000);
            pt_prog -= 0xD00;
        }
        if (p < 0x2000) {
            sc->pair_alpha[i] = w->col2[3];
        } else {
            sc->pair_alpha[i] = (w->col2[3] * (0x4000 - p)) / 8192;
        }
        size_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
