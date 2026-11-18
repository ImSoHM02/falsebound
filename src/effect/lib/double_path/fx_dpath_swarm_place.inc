/*
 * Places the 256 sparks of ring C of the double path (z111): like fx_swarm256_place, but the spark trails off the
 * second stream's end (reset to it while the progress is 0 or less) and the size has a base term c1.
 */
static void fx_dpath_swarm_place(void* unused, FxDPathWork* w, FxDPathScratch* s)
{
    s32 i;
    s32 p;
    s32 elev_seed;
    s32 turn_seed;
    s32 size_seed;
    f32 radius;
    f32 pt_y;
    f32 pt_xz;
    f32 grow;

    elev_seed = 0x5863;
    turn_seed = 0x2356;
    size_seed = 0x5423;
    for (i = 0; i < 256; i++) {
        p = w->prog_c[i];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            w->org_c[i] = w->cur_b;
        }
        radius = w->c0 * math_sin(p);
        pt_y = radius * math_sin(elev_seed + 0x4000);
        pt_xz = radius * math_sin(elev_seed);
        grow = w->c3 * math_sin(size_seed);
        radius = w->c2 + grow;
        grow = math_sin(p);
        grow = grow * radius;
        s->size2[i] = w->c1 + grow;
        s->pts2[i].x = pt_xz * math_sin(turn_seed);
        s->pts2[i].y = pt_y;
        s->pts2[i].z = pt_xz * math_sin(turn_seed + 0x4000);
        PSVECAdd(&w->org_c[i], &s->pts2[i], &s->pts2[i]);
        if (p < 0x2000) {
            s->alpha2[i] = w->col_c[3];
        } else {
            s->alpha2[i] = (w->col_c[3] * (0x4000 - p)) / 8192;
        }
        size_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
