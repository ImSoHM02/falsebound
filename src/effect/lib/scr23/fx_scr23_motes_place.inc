/*
 * Places b023's 128 motes (fn_73_30AC; fx_motes128d_place_r1 at this work area's offsets): a mote whose progress has
 * not started takes attachment point i % 2 of the first target as its start; glow size size_m0 + sin(progress) *
 * (size_m1 + wob_m * sin(seed)), 1.4 times as big on odd ticks while `pulse` is set.
 */
static void fx_scr23_motes_place(void* unused, FxScr23Top* w, FxScr23Scratch* s)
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
        q = w->pm[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
            w->posm[i] = w->sel[i % 2];
        }
        f = w->rad_m * fn_800A99F4(q);
        g = f * fn_800A99F4(c3 + 0x4000);
        h = f * fn_800A99F4(c3);
        m = w->wob_m * fn_800A99F4(c1);
        m = w->size_m1 + m;
        f = fn_800A99F4(q);
        f = f * m;
        s->size_m[i] = w->size_m0 + f;
        s->pts_m[i].x = h * fn_800A99F4(c2);
        s->pts_m[i].y = g;
        s->pts_m[i].z = h * fn_800A99F4(c2 + 0x4000);
        PSVECAdd(&w->posm[i], &s->pts_m[i], &s->pts_m[i]);
        if (q < 0x2000) {
            s->alpha_m[i] = w->col_m[3];
        } else {
            s->alpha_m[i] = (w->col_m[3] * (0x4000 - q)) / 8192;
        }
        if (w->pulse != zero) {
            if (w->tick % 2 != 0) {
                s->size_m[i] *= 1.4f;
            }
        }
        c1 += 0x5853;
        c3 += 0x2358;
        c2 += 0x5358;
    }
}
