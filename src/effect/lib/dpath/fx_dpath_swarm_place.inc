/*
 * Places the 256 sparks of ring C of the double path (z111): like fx_swarm256_place, but the spark trails off the second
 * stream's end (reset to it while the progress is 0 or less) and the size has a base term c1.
 */
static void fx_dpath_swarm_place(void* unused, FxDPathWork* w, FxDPathScratch* s)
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

    a1 = 0x5863;
    a2 = 0x2356;
    a3 = 0x5423;
    for (i = 0; i < 256; i++) {
        p = w->prog_c[i];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            w->org_c[i] = w->cur_b;
        }
        r = w->c0 * fn_800A99F4(p);
        y = r * fn_800A99F4(a1 + 0x4000);
        x = r * fn_800A99F4(a1);
        f1 = w->c3 * fn_800A99F4(a3);
        r = w->c2 + f1;
        f1 = fn_800A99F4(p);
        f1 = f1 * r;
        s->size2[i] = w->c1 + f1;
        s->pts2[i].x = x * fn_800A99F4(a2);
        s->pts2[i].y = y;
        s->pts2[i].z = x * fn_800A99F4(a2 + 0x4000);
        PSVECAdd(&w->org_c[i], &s->pts2[i], &s->pts2[i]);
        if (p < 0x2000) {
            s->alpha2[i] = w->col_c[3];
        } else {
            s->alpha2[i] = (w->col_c[3] * (0x4000 - p)) / 8192;
        }
        a3 += 0x5853;
        a1 += 0x2358;
        a2 += 0x5358;
    }
}
