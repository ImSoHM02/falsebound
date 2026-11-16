/*
 * The frame of z298: the screen centre (0, 0, -633) is the origin of every part; until the effect closes the swirl,
 * disc, sparks and ball are placed, the fade quad is drawn, and the sparks, disc, ball and swirl drawn after it. From
 * stage 2 the disc progress is set to 0x4000 (the original adds the rate first and then overwrites the sum) and the
 * ball grows; once the stage is 0xFFFF the disc shrinks and the ball strips narrow. A spark that wraps restarts at the
 * centre. The twist grows by 0x1000 per frame to 0x20000; past 0x14000 the fade runs in (the effect reports itself
 * running when it is full) and when closing it runs out, then the stage becomes 0x10000.
 */
static void fx_z298_step(FxWaveCtl* ctl, s32 cmd, FxZ298Work* w)
{
    FxZ298Scratch sc;
    FxZ298Scratch* sp = &sc;
    GfxOT* ot = gfx_get_ot();
    int i;

    sp->org.x = 0.0f;
    sp->org.y = 0.0f;
    sp->org.z = -633.0f;
    if (w->closing == 0) {
        fx_z298_swirl_place(ctl, w, sp);
        fx_z298_disc_place(ctl, w, sp);
        fx_z298_sparks_place(ctl, w, sp);
        fx_z298_ball_place(ctl, w, sp);
    }
    fx_z298_fade_draw(ctl, w, sp);
    if (w->closing == 0) {
        fx_z298_sparks_draw(ctl, w, sp);
        fx_z298_disc_draw(ctl, w, sp);
        fx_z298_ball_draw(ctl, w, sp);
        fx_z298_swirl_draw(ctl, w, sp);
    }
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage >= 2) {
        /* Written this way to match the original build; see docs/hard-functions.md, fx_mb_update. */
        for (i = 0; i < 1; i++) {
            if (w->stage < FX_STAGE_END) {
                w->dprog += w->drate;
                w->dprog = 0x4000;
            } else {
                w->dprog -= w->drate;
                if (w->dprog < 0) {
                    w->dprog = 0;
                }
            }
        }
    }
    for (i = 0; i < 128; i++) {
        w->sprog[i] += w->srate;
        if (w->sprog[i] >= 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->sprog[i] -= 0x4000;
                w->spos[i] = sp->org;
            } else {
                w->sprog[i] = 0x4000;
            }
        }
    }
    if (w->stage >= 2) {
        if (w->stage < FX_STAGE_END) {
            w->bprog += w->brate;
            if (w->bprog > 0x4000) {
                w->bprog = 0x4000;
                w->bdone = 1;
            }
        } else {
            w->bprog = 0x4000;
            w->bfade += w->brate / 4;
            if (w->bfade >= 0x4000) {
                w->bfade = 0x4000;
            }
        }
    }
    if (w->closing == 0) {
        w->twist += 0x1000;
        if (0x20000 < w->twist) {
            w->twist = 0x20000;
        }
    }
    if (w->closing == 0) {
        if (0x14000 < w->twist) {
            w->fade = ((w->twist - 0x14000) << 14) / 49152;
            if (w->fade >= 0x4000) {
                w->fade = 0x4000;
                ctl->running = 1;
            }
        }
    } else {
        w->fade -= 0x200;
        if (w->fade < 0) {
            w->fade = 0;
            w->stage = FX_STAGE_DONE;
        }
    }
    w->frame++;
}
