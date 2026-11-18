/*
 * One frame of part A of the b007 family (fxbeam_rings.h): places and draws the beams, their burst rings and bands, then
 * advances every flying beam (when its progress passes 0 the band starts at the source; when it passes 0x4000 the beam
 * has arrived: the controller is told the effect is running, the beam's start and band origin are reset to the
 * source), the burst rings of the beams that arrived (a ring point that passes 0x4000 starts again at the beam's
 * point while the beam flies, else it stops; when all 24 points of a beam stopped the beam is done, when all ten are
 * done the part is finished) and the bands, and fades the point light in and out with the beams.
 */
static void fx_b7_a_update(FxWaveCtl* ctl, s32 cmd, FxB7AWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    static Vec lpos_tpl = { 0.0f, 20.0f, 0.0f };
    FxB7AScratch sc;
    HSD_LightPointDesc desc;
    GXColor col;
    Vec* pos = sc.pos;
    s32 fin;
    s32 i;
    s32 j;
    s32 n;
    s32 done;

    gfx_get_ot();
    w->src = ctl->src;
    fin = 0;
    fx_b7_disc_place(ctl, w, &sc);
    fx_b7_rings_place(ctl, w, &sc);
    fx_b7_band_place(ctl, w, &sc);
    fx_b7_disc_draw(ctl, w, &sc);
    fx_b7_rings_draw(ctl, w, &sc);
    fx_b7_band_draw(ctl, w, &sc);
    for (i = 0; i < 10; i++) {
        if (w->state[i] == 1) {
            w->prog[i] += w->rate;
            if (w->prog[i] > 0 && w->sub[i] == 0) {
                w->sub[i] = 1;
                w->org3[i] = w->src;
            }
            if (w->sub[i] == 1) {
                w->sub[i] = 2;
            }
            if (w->prog[i] > 0x4000) {
                ctl->running = 1;
                w->state[i] = 2;
                w->prog[i] = 0;
                w->org[i] = w->src;
                w->sub[i] = 0;
                w->org3[i] = w->src;
            }
        }
        if (w->state[i] == 1) {
            w->light_mode = 1;
        } else if (w->state[i] == 2) {
            w->light_mode = 2;
        }
    }
    done = 0;
    for (i = 0; i < 10; i++) {
        n = 0;
        for (j = 0; j < 24; j++) {
            if (w->state[i] > 0 && w->state[i] < 3) {
                w->prog2[i][j] += w->ring[0].rate;
            }
            if (w->prog2[i][j] > 0x4000) {
                if (w->state[i] == 2) {
                    n++;
                    w->prog2[i][j] = 0x4000;
                } else {
                    w->prog2[i][j] -= 0x4000;
                }
                w->org2[i][j] = pos[i];
                w->phase2[i][j]++;
            }
        }
        if (n == 24 && w->state[i] == 2) {
            done++;
            w->state[i] = 3;
        }
    }
    if (done == 10) {
        fin = 1;
    }
    for (i = 0; i < 10; i++) {
        if (w->sub[i] >= 1 && w->sub[i] <= 2) {
            w->prog3[i] += w->rate3;
            if (w->prog3[i] > 0x4000) {
                w->prog3[i] = 0;
                w->sub[i] = 3;
            }
        }
    }
    if (w->stage < FX_STAGE_DONE) {
        desc = desc_tpl;
        w->light_pos = lpos_tpl;
        if (w->light_mode == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += 0x1000;
                if (w->light_lv >= 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_mode == 2) {
            if (w->light_lv >= 0) {
                w->light_lv -= 0x800;
                if (w->light_lv <= 0) {
                    w->light_lv = 0;
                    w->light_mode = 0;
                }
            }
        }
        col.r = (w->light_rgb[0] * w->light_lv) / 16384;
        col.g = (w->light_rgb[1] * w->light_lv) / 16384;
        col.b = (w->light_rgb[2] * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    w->frame++;
    if (fin == 1) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
