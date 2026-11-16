/*
 * One frame of part P of the burst effects (b091 family): places and draws the 192 motes on each line on a scratch
 * area on the stack, lights the scene (the light fades in over the first stages, stays up and fades out when the
 * effect closes) and advances the state. From stage 2 on the motes move by a rate plus a sine of their number; a mote
 * that runs past the end restarts on every line at its start point; a mote in the last quarter of its flight raises
 * the controller's `running` flag and moves the stage to 4. At stage 0xFFFF the motes run out; with all 192 at the
 * end the stage is 0x10000.
 */
static void fx_burst_p_place(FxWaveCtl* ctl, FxBurstP* w, FxBurstPScratch* s);
static void fx_burst_p_draw(FxWaveHost230* host, FxBurstP* w, FxBurstPScratch* s);

static void fx_burst_p_update(FxWaveCtl* ctl, s32 unused, FxBurstP* w)
{
    FxBurstPScratch sc;
    s32 i;
    s32 k;
    s32 progress;
    s32 fin;
    s32 done;
    s32 glow;

    gfx_get_ot();
    fin = 0;
    done = 0;
    glow = 0;
    fx_burst_p_place(ctl, w, &sc);
    fx_burst_p_draw((FxWaveHost230*)ctl, w, &sc);
    if (w->stage < FX_STAGE_DONE) {
        HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };
        GXColor col;

        w->light_pos = ctl->src;
        if (w->stage <= 1) {
            if (w->light_lv < 0x1000) {
                w->light_lv += 0x200;
                if (w->light_lv > 0x1000) {
                    w->light_lv = 0x1000;
                }
            }
        } else if (w->stage < FX_STAGE_END) {
            if (w->light_lv < 0x4000) {
                w->light_lv += 0x200;
                if (w->light_lv > 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else {
            if (w->light_lv > 0) {
                w->light_lv -= 0x200;
                if (w->light_lv < 0) {
                    w->light_lv = 0;
                }
            }
        }
        col.r = (w->lcol[0] * w->light_lv) / 16384;
        col.g = (w->lcol[1] * w->light_lv) / 16384;
        col.b = (w->lcol[2] * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 2) {
        for (i = 0; i < 192; i++) {
            progress = w->prog[i];
            if (progress >= 0x3000 && progress < 0x4000) {
                glow = 1;
                if (w->stage < 3) {
                    w->stage = 4;
                }
            }
            if (w->stage >= 5 && w->prog[i] < 0) {
                w->prog[i] = 0x4000;
            } else {
                w->prog[i] = (f32)w->prog[i] + ((f32)w->rate + (f32)w->rate_sin * math_sin(i * 0x3565));
            }
            if (w->prog[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog[i] -= 0x4000;
                    for (k = 0; k < w->npts; k++) {
                        w->start[k][i] = w->path[k];
                    }
                } else {
                    fin++;
                    w->prog[i] = 0x4000;
                }
            }
        }
    }
    if (fin == 0xC0) {
        done = 1;
    }
    w->frame++;
    if (glow != 0) {
        ctl->running = 1;
    }
    if (done == 1) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
