/*
 * The frame of b178: copies the end points, steps and draws the field, places the sparks and the orbiting streams,
 * draws the field, the sparks and the streams (under gfx_queue_tex_capture mode 3), then advances the parts by the stage:
 * the spark alpha boost fades, the sparks run until stage 10 (a spark that wraps restarts from the source), the
 * orbiting streams run from stage 0 (each wrap counts a lap), and from stage 10 k110 grows to 0x4000; once the stage
 * is 0xFFFF it shrinks back and the stage becomes 0x10000.
 */
static void fx_b178_step(FxWaveCtl* ctl, s32 cmd, B178Work* w)
{
    B178Scratch sc;
    GfxOT* ot = fn_800A1998();
    int i;

    w->src = ctl->p2;
    w->src2 = ctl->p2;
    w->dst = ctl->dst;
    w->src3 = ctl->p2;
    gfx_queue_tex_capture(3, ot, -1);
    fx_b178_field_step(ctl, w, &sc);
    fx_b178_sparks_place(ctl, w, &sc);
    fx_b178_orbit_place(ctl, w, &sc);
    fx_b178_field_draw(ctl, w, &sc);
    fx_b178_sparks_draw(ctl, w, &sc);
    fx_orbit64_draw_n1((FxWaveHost230*)ctl, (struct FxOrbit64DrawWork_fxorbit64drawn1*)w,
                       (struct FxOrbit64Scratch_fxorbit64drawn1*)&sc);
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage >= 0) {
        w->sfade -= w->sfrate;
        if (w->sfade < 0) {
            w->sfade = 0;
        }
    }
    if (w->stage >= 0 && w->stage < 10) {
        for (i = 0; i < 192; i++) {
            w->sprog[i] += w->srate;
            if (w->sprog[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->sprog[i] -= 0x4000;
                    w->spos[i] = w->src;
                } else {
                    w->sprog[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 0) {
        if (w->stage >= 2) {
            w->k47b4 += w->k47b8;
            if (w->k47b4 > 0x4000) {
                w->k47b4 = 0x4000;
            }
        }
        if (w->stage >= 4) {
            w->k47a4 -= w->k47a8;
            if (w->k47a4 < 0) {
                w->k47a4 = 0;
            }
        }
        if (w->k47a4 == 0) {
            w->k47ac -= w->k47b0;
            if (w->k47ac < 0) {
                w->k47ac = 0;
            }
        }
    }
    if (w->stage >= 5) {
        w->k7844 += 0x50;
        if (w->k7844 >= 0x4000) {
            w->k7844 = 0x4000;
        }
        if (w->stage < 0xFFFF) {
            w->k7838 += w->k783c;
            if (w->k7838 > 0x4000) {
                w->k7838 = 0x4000;
                w->k7840 = 1;
            }
        } else {
            w->k7838 = 0x4000;
        }
    }
    if (w->stage >= 0) {
        for (i = 0; i < 40; i++) {
            w->oprog[i] += w->orate;
            if (w->oprog[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->oprog[i] -= 0x4000;
                    w->olaps[i]++;
                } else {
                    w->oprog[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 10) {
        w->k104 += w->k98;
        if (w->stage < 0xFFFF) {
            w->k110 += w->kD0;
            if (w->k110 >= 0x4000) {
                w->k110 = 0x4000;
            }
        } else {
            w->k110 -= w->kD0;
            if (w->k110 <= 0) {
                w->k110 = 0;
                w->stage = 0x10000;
            }
        }
    }
    w->frame++;
}
