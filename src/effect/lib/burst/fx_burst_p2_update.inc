/*
 * One frame of part P of b110 (FxBurstP2): places and draws the 128 motes and the 64 spray motes on both lines on a
 * scratch area on the stack, lights the scene like part P of the b091 family and advances the state. The spray motes
 * move by their own rate. One that runs past the end restarts at the line start points (and turns into the second
 * kind from stage 2 on, as does one still waiting to start) or, from stage 0xFFFF, stops at the end. The 128 motes
 * move like part P's. The part is over (stage 0x10000) once both groups have all stopped.
 */
static void fx_burst_p2_place(FxWaveCtl* ctl, FxBurstP2* w, FxBurstP2Scratch* s);
static void fx_burst_p2_motes_place(FxWaveCtl* ctl, FxBurstP2* w, FxBurstP2Scratch* s);
static void fx_burst_p2_draw(FxWaveHost230* host, FxBurstP2* w, FxBurstP2Scratch* s);
static void fx_burst_p2_spray_draw(FxWaveHost230* host, FxBurstP2* w, FxBurstP2Scratch* s);

static void fx_burst_p2_update(FxWaveCtl* ctl, s32 unused, FxBurstP2* w)
{
    FxBurstP2Scratch sc;
    s32 i;
    s32 k;
    s32 progress;
    s32 fin;
    s32 done;
    s32 glow;

    gfx_get_ot();
    fin = 0;
    done = 0;
    sc.bob = 15.0f;
    glow = 0;
    fx_burst_p2_place(ctl, w, &sc);
    fx_burst_p2_motes_place(ctl, w, &sc);
    fx_burst_p2_draw((FxWaveHost230*)ctl, w, &sc);
    fx_burst_p2_spray_draw((FxWaveHost230*)ctl, w, &sc);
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
    for (i = 0; i < 64; i++) {
        if (w->stage >= 2 && w->prog64[i] < 0) {
            w->kind[i] = 1;
        }
        w->prog64[i] += w->rate64;
        if (w->prog64[i] > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog64[i] -= 0x4000;
                for (k = 0; k < 2; k++) {
                    w->start64[k][i] = w->path[k];
                }
                if (w->stage >= 2) {
                    w->kind[i] = 1;
                }
            } else {
                fin++;
                w->prog64[i] = 0x4000;
            }
        }
    }
    if (fin == 0x40) {
        fin = 0;
        done = 1;
    }
    if (w->stage >= 2) {
        for (i = 0; i < 128; i++) {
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
            if (w->prog[i] > 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog[i] -= 0x4000;
                    for (k = 0; k < 2; k++) {
                        w->start[k][i] = w->path[k];
                    }
                } else {
                    fin++;
                    w->prog[i] = 0x4000;
                }
            }
        }
    }
    if (fin == 0x80) {
        done++;
    }
    w->frame++;
    if (glow != 0) {
        ctl->running = 1;
    }
    if (done == 2) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
