/*
 * One frame of part B of the b007 family (fxbeam_rings.h): takes the controller's target as the centre, places and draws the
 * sprite clusters, the rings and the strip pairs, then advances the groups: an idle group starts (at most one per
 * frame) once part A reported a hit (controller `running`); a running group advances its sprites, its five rings and
 * its strips, each until it passes 0x4000. When all three are done the group is idle again and the light fades out.
 */
static void fx_b7_b_step(FxWaveCtl* ctl, s32 cmd, FxB7BWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxB7BScratch sc;
    HSD_LightPointDesc desc;
    GXColor col;
    s32 started;
    s32 i;
    s32 m;

    w->center = ctl->dst;
    fx_b7_sprites_place(ctl, w, &sc);
    fx_b7_rings5_place(ctl, w, &sc);
    fx_b7_pairs_place(ctl, w, &sc);
    fx_b7_sprites_draw(ctl, w, &sc);
    fx_b7_rings5_draw(ctl, w, &sc);
    fx_b7_pairs_draw(ctl, w, &sc);
    started = 0;
    for (i = 0; i < 5; i++) {
        if (w->active[i] == 0 && ctl->running == 1 && started == 0) {
            started = 1;
            w->active[i] = 1;
        }
        if (w->active[i] != 0) {
            w->light_mode = 1;
            if (w->done_a[i] == 0) {
                w->prog_a[i] += w->rate_a;
                if (w->prog_a[i] > 0x4000) {
                    w->prog_a[i] = 0;
                    w->done_a[i] = 1;
                }
            }
            for (m = 0; m < 5; m++) {
                if (w->done_b[i][m] == 0) {
                    w->prog_b[i][m] += w->rate_b;
                    if (w->prog_b[i][m] > 0x4000) {
                        w->prog_b[i][m] = 0;
                        w->done_b[i][m] = 1;
                    }
                }
            }
            if (w->done_c[i] == 0) {
                w->prog_c[i] += w->rate_c;
                if (w->prog_c[i] > 0x4000) {
                    w->prog_c[i] = 0;
                    w->done_c[i] = 1;
                }
            }
        }
        if (w->done_a[i] == 1 && w->done_b[i][4] == 1 && w->done_c[i] == 1) {
            w->done_a[i] = 0;
            w->done_c[i] = 0;
            for (m = 0; m < 5; m++) {
                w->done_b[i][m] = 0;
            }
            w->active[i] = 0;
            w->light_mode = 2;
        }
    }
    if (w->stage < FX_STAGE_DONE) {
        desc = desc_tpl;
        w->light_pos = w->center;
        if (w->light_mode == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += 0x2000;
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
}
