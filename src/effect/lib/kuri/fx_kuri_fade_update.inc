/*
 * One frame of Kuriboh's screen fade (z034, fn_12_40F8): places it on the source point and draws it between two
 * flushes of draw slot 3 (the second only on the first frame); in stage 1 the levels level_a and level_b grow by their
 * rates to 0x4000, from stage 0xFFFF they fall, and when level_a reaches 0 the stage becomes 0x10000 (over).
 */
static void fx_kuri_fade_update(FxSlfCtl* ctl, s32 cmd, FxFadeWork* w)
{
    FxKuriFadeScratch sc;
    GfxOT* ot;

    ot = gfx_get_ot();
    sc.src = ctl->src;
    fx_kuri_fade_place(ctl, w, &sc);
    gfx_queue_tex_capture(3, ot, 0);
    fx_kuri_fade_draw((FxWaveHost230*)ctl, w, &sc);
    if (w->frame == 0) {
        gfx_queue_tex_capture(3, ot, 0);
    }
    if (w->stage == 1) {
        w->level_a += w->rate;
        if (w->level_a > 0x4000) {
            w->level_a = 0x4000;
        }
    } else if (FX_STAGE_END <= w->stage) {
        w->level_a -= w->rate;
        if (w->level_a < 0) {
            w->level_a = 0;
            w->stage = FX_STAGE_DONE;
        }
    }
    if (w->stage == 1) {
        w->level_b += w->rate_b;
        if (w->level_b > 0x4000) {
            w->level_b = 0x4000;
        }
    } else if (FX_STAGE_END <= w->stage) {
        w->level_b -= w->rate_b;
        if (w->level_b < 0) {
            w->level_b = 0;
        }
    }
    w->frame++;
}
