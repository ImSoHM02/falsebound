/* Retargeted from fx_orbs_step (same code at other offsets and constants). */
/*
 * One frame of the two orb rings of an effect (128 orbs each, see the place and draw functions): copies the
 * gathering point into the ring state, places and draws both rings, then advances every orb's progress by
 * `base + rate * frame`. While the effect runs in wrap mode (mode below 0xFFFF) an orb that passes the end
 * (0x4000) starts over and counts a lap; in the other mode the orbs stop at the end, and when all 128 of a
 * ring have stopped the ring is done. When both are done the mode becomes 0x10000.
 */
typedef struct FxOrbView_fxorbsstepr1 {
    /* 0x000 */ u8 pad0[0x38];
    /* 0x038 */ Vec center;
} FxOrbView_fxorbsstepr1;

static void fx_orbs_step_r1(FxOrbView_fxorbsstepr1* view3d, s32 unused, FxOrbSet* w)
{
    FxOrbScratchA sc;
    s32 i;
    s32 stopped_b = 0;
    s32 done = 0;
    s32 stopped_a;

    w->center = view3d->center;
    fx_orbs_place_b(view3d, (FxOrbWorkB*)w, (FxOrbScratchB*)&sc);
    fx_orbs_place_a(view3d, (FxOrbWorkA*)w, &sc);
    fx_orbs_draw(view3d, (FxOrbWorkB*)w, (FxOrbScratchB*)&sc);
    fx_orbs_draw_a(view3d, (FxOrbWorkA*)w, &sc);
    for (i = 0; i < 128; i++) {
        if (0xFFFF <= w->mode && w->prog_b[i] < 0) {
            w->prog_b[i] = 0x4000;
        } else {
            w->prog_b[i] = w->base_b + (w->rate_b * w->frame + w->prog_b[i]);
        }
        if (w->prog_b[i] > 0x4000) {
            if (w->mode < 0xFFFF) {
                w->prog_b[i] -= 0x4000;
                w->wrap_b[i]++;
            } else {
                stopped_b++;
                w->prog_b[i] = 0x4000;
            }
        }
    }
    if (stopped_b == 128) {
        done = 1;
    }
    stopped_a = 0;
    for (i = 0; i < 128; i++) {
        if (0xFFFF <= w->mode && w->prog_a[i] < 0) {
            w->prog_a[i] = 0x4000;
        } else {
            w->prog_a[i] = w->base_a + (w->rate_a * w->frame + w->prog_a[i]);
        }
        if (w->prog_a[i] > 0x4000) {
            if (w->mode < 0xFFFF) {
                w->prog_a[i] -= 0x4000;
                w->wrap_a[i]++;
            } else {
                stopped_a++;
                w->prog_a[i] = 0x4000;
            }
        }
    }
    if (stopped_a == 128) {
        done++;
    }
    w->frame++;
    if (done == 2) {
        w->mode = 0x10000;
    }
}
