/*
 * Places the 128 motes of one cloud of b141's second state (FxDP1bWork): like fx_motes128d_place, but the glow size is
 * the progress sine times (kC + kB * sin(seed)) without a base and the alpha is not halved on the odd frames of a
 * flickering cloud. A mote that restarts takes the one source point of the work area.
 */
static void fx_dp1b_place(void* unused, FxDP1bWork* w, FxDP1bScratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 q;
    s32 c3 = 0x5863;
    s32 c2 = 0x2356;
    s32 c1 = 0x5423;
    f32 f;
    f32 g;
    f32 h;
    f32 m;

    for (i = 0; i < 128; i++) {
        q = w->prog[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
            w->org[i] = w->src;
        }
        f = w->kA * math_sin(q);
        g = f * math_sin(c3 + 0x4000);
        h = f * math_sin(c3);
        m = w->kB * math_sin(c1);
        m = w->kC + m;
        f = math_sin(q);
        f = f * m;
        s->size[i] = f;
        s->pts[i].x = h * math_sin(c2);
        s->pts[i].y = g;
        s->pts[i].z = h * math_sin(c2 + 0x4000);
        PSVECAdd(&w->org[i], &s->pts[i], &s->pts[i]);
        if (q < 0x2000) {
            s->alpha[i] = w->col[3];
        } else {
            s->alpha[i] = (w->col[3] * (0x4000 - q)) / 8192;
        }
        if (w->flicker != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] *= 1.4f;
            }
        }
        c1 += 0x5853;
        c3 += 0x2358;
        c2 += 0x5358;
    }
}
