/*
 * One frame of Kuriboh's screen fade (z034, fn_12_40F8): places it on the source point and draws it between two
 * flushes of draw slot 3 (the second only on the first frame); in stage 1 the levels w30 and w38 grow by their rates
 * to 0x4000, from stage 0xFFFF they fall, and when w30 reaches 0 the stage becomes 0x10000 (over).
 */
static void fx_kuri_fade_update(FxSlfCtl* ctl, s32 cmd, FxFadeWork* w)
{
    FxKuriFadeScratch sc;
    GfxOT* ot;

    ot = fn_800A1998();
    sc.src = ctl->src;
    fx_kuri_fade_place(ctl, w, &sc);
    gfx_queue_tex_capture(3, ot, 0);
    fx_kuri_fade_draw((FxWaveHost230*)ctl, w, &sc);
    if (w->w18 == 0) {
        gfx_queue_tex_capture(3, ot, 0);
    }
    if (w->w1c == 1) {
        w->w30 += w->rate;
        if (w->w30 > 0x4000) {
            w->w30 = 0x4000;
        }
    } else if (0xFFFF <= w->w1c) {
        w->w30 -= w->rate;
        if (w->w30 < 0) {
            w->w30 = 0;
            w->w1c = 0x10000;
        }
    }
    if (w->w1c == 1) {
        w->w38 += w->w3c;
        if (w->w38 > 0x4000) {
            w->w38 = 0x4000;
        }
    } else if (0xFFFF <= w->w1c) {
        w->w38 -= w->w3c;
        if (w->w38 < 0) {
            w->w38 = 0;
        }
    }
    w->w18++;
}
