/*
 * Places b023's 96 rising sparks (fn_73_3990): round a centre that moves from `ctr` along the line by fc / 16384 of
 * `dir`, each spark at radius rad_a * sin(0x4000 - progress) (they close in as they rise), glow size size_a0 +
 * sin(0x4000 - progress) * (size_a1 + wob_a * sin(seed)), alpha rising over the first 0x800 of the progress, sizes 1.4
 * times as big on odd ticks.
 */
static void fx_scr23_sparks_place(void* unused, FxScr23Top* w, FxScr23Scratch* s)
{
    Vec c;
    s32 i;
    s32 q;
    s32 qq;
    s32 c3 = 0x5863;
    s32 c2 = 0x2356;
    s32 c1 = 0x5423;
    f32 f;
    f32 g;
    f32 h;
    f32 m;

    c.x = (w->dir.x * (f32)w->fc) / 16384.0f;
    c.y = (w->dir.y * (f32)w->fc) / 16384.0f;
    c.z = (w->dir.z * (f32)w->fc) / 16384.0f;
    PSVECAdd(&w->ctr, &c, &c);
    for (i = 0; i < 96; i++) {
        q = w->pa[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q < 0) {
            q = 0;
        }
        qq = 0x4000 - q;
        f = w->rad_a * fn_800A99F4(qq);
        g = f * fn_800A99F4(c3 + 0x4000);
        h = f * fn_800A99F4(c3);
        m = w->wob_a * fn_800A99F4(c1);
        m = w->size_a1 + m;
        f = fn_800A99F4(qq);
        f = f * m;
        s->size_a[i] = w->size_a0 + f;
        s->pts_a[i].x = h * fn_800A99F4(c2);
        s->pts_a[i].y = g;
        s->pts_a[i].z = h * fn_800A99F4(c2 + 0x4000);
        PSVECAdd(&c, &s->pts_a[i], &s->pts_a[i]);
        if (q < 0x800) {
            s->alpha_a[i] = (w->col_a[3] * q) / 2048;
        } else {
            s->alpha_a[i] = w->col_a[3];
        }
        if (w->tick % 2 != 0) {
            s->size_a[i] *= 1.4f;
        }
        c1 += 0x5853;
        c3 += 0x2358;
        c2 += 0x5358;
    }
}
