/*
 * Places the 256 Ra sparks (fx_dpath_swarm_place's spiral): a spark whose progress is 0 or less is put back at its
 * attachment point (i % 5); radius c0 * sin, size c1 + sin * (c2 + c3 * sin), alpha col[3] fading over the second half.
 */
static void fx_ra_sparks_place(void* unused, FxRaSparkWork* w, FxRaSparkScratch* s)
{
    s32 i;
    s32 p;
    s32 elev_seed;
    s32 turn_seed;
    s32 size_seed;
    f32 radius;
    f32 pt_y;
    f32 pt_xz;

    elev_seed = 0x5863;
    turn_seed = 0x2356;
    size_seed = 0x5423;
    for (i = 0; i < 256; i++) {
        p = w->prog[i];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            w->org[i] = w->pts5[i % 5];
        }
        radius = w->c0 * math_sin(p);
        pt_y = radius * math_sin(elev_seed + 0x4000);
        pt_xz = radius * math_sin(elev_seed);
        s->size[i] = w->c1 + math_sin(p) * (w->c2 + w->c3 * math_sin(size_seed));
        s->pts[i].x = pt_xz * math_sin(turn_seed);
        s->pts[i].y = pt_y;
        s->pts[i].z = pt_xz * math_sin(turn_seed + 0x4000);
        PSVECAdd(&w->org[i], &s->pts[i], &s->pts[i]);
        if (p < 0x2000) {
            s->alpha[i] = w->col[3];
        } else {
            s->alpha[i] = (w->col[3] * (0x4000 - p)) / 8192;
        }
        size_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
