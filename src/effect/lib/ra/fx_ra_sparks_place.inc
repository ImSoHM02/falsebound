/*
 * Places the 256 Ra sparks (fx_dpath_swarm_place's spiral): a spark whose progress is 0 or less is put back at its
 * attachment point (i % 5); radius c0 * sin, size c1 + sin * (c2 + c3 * sin), alpha col[3] fading over the second half.
 */
static void fx_ra_sparks_place(void* unused, FxRaSparkWork* w, FxRaSparkScratch* s)
{
    s32 i;
    s32 p;
    s32 a1;
    s32 a2;
    s32 a3;
    f32 r;
    f32 y;
    f32 x;
    f32 f1;
    f32 f2;

    a1 = 0x5863;
    a2 = 0x2356;
    a3 = 0x5423;
    for (i = 0; i < 256; i++) {
        p = w->prog[i];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            w->org[i] = w->pts5[i % 5];
        }
        r = w->c0 * fn_800A99F4(p);
        y = r * fn_800A99F4(a1 + 0x4000);
        x = r * fn_800A99F4(a1);
        f2 = w->c3;
        f1 = f2 * fn_800A99F4(a3);
        r = w->c2 + f1;
        s->size[i] = w->c1 + fn_800A99F4(p) * r;
        s->pts[i].x = x * fn_800A99F4(a2);
        s->pts[i].y = y;
        s->pts[i].z = x * fn_800A99F4(a2 + 0x4000);
        PSVECAdd(&w->org[i], &s->pts[i], &s->pts[i]);
        if (p < 0x2000) {
            s->alpha[i] = w->col[3];
        } else {
            s->alpha[i] = (w->col[3] * (0x4000 - p)) / 8192;
        }
        a1 += 0x2358;
        a2 += 0x5358;
        a3 += 0x5853;
    }
}
