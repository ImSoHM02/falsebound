/*
 * Places the 192 motes of the mote grid (z039): like fx_motes64_place, but a mote that restarts (progress 0) starts at
 * one of the attachment points (number modulo nbpos) and flies to a point on the line from there to the far end that is
 * as far from the host's centre as the attachment point is (the line is scaled by the ratio of the two distances).
 * Original quirk: the y of that end point is the y of the vector to the centre, not scaled.
 */
static void fx_grid2_motes_place(FxOrb64Ctl* host, FxGrid2Work* w, FxGrid2Scratch* s)
{
    s32 i;
    s32 progress;
    f32 grow;
    f32 half;
    f32 rad;
    f32 wob;
    f32 far_len;
    f32 ratio;
    Vec off;
    Vec span;
    Vec far;
    Vec base;
    Vec far_span;

    for (i = 0; i < 192; i++) {
        half = 0.4f * w->kB;
        progress = w->prog[i];
        if (w->mode == 0) {
            grow = w->kB * (1.0f - math_sin(progress + 0x4000));
            rad = math_sin(i * 0x3358) * (w->kA * (1.0f - math_sin(progress + 0x4000)));
        } else if (w->mode == 1) {
            grow = w->kB * math_sin(progress);
            rad = math_sin(i * 0x3358) * (w->kA * math_sin(progress));
        } else {
            grow = (w->kB * (f32)progress) / 16384.0f;
            rad = math_sin(i * 0x3358) * (w->kA * math_sin(progress));
        }
        off.x = rad * math_sin(i * 0x865);
        wob = rad * math_sin(i * 0x865 + 0x4000);
        off.z = 0.0f;
        off.y = wob;
        if (progress <= 0) {
            w->start[i] = w->bpos[FX_MOD(i, w->nbpos)];
            far = w->far_pos;
            base = w->bpos[FX_MOD(i, w->nbpos)];
            PSVECSubtract(&base, &far, &far_span);
            far_len = PSVECMag(&far_span);
            PSVECSubtract(&host->p20, &w->bpos[FX_MOD(i, w->nbpos)], &span);
            ratio = PSVECMag(&span) / far_len;
            w->end[i].x = far_span.x * ratio;
            w->end[i].y = span.y;
            w->end[i].z = far_span.z * ratio;
            PSVECAdd(&w->start[i], &w->end[i], &w->end[i]);
        }
        PSVECAdd(&w->end[i], &off, &off);
        PSVECSubtract(&off, &w->start[i], &span);
        s->pts[i].x = (span.x * (f32)progress) / 12288.0f;
        s->pts[i].y = (span.y * (f32)progress) / 12288.0f;
        s->pts[i].z = (span.z * (f32)progress) / 12288.0f;
        s->size[i] = w->kC + grow + (half + half * math_sin(i * 0x7500));
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        if (progress < 0x3000) {
            s->alpha1[i] = w->amax1;
        } else {
            s->alpha1[i] = (w->amax1 * (0x4000 - progress)) / 4096;
        }
        if (progress < 0x2000) {
            s->alpha2[i] = w->amax2;
        } else if (progress < 0x3000) {
            s->alpha2[i] = (w->amax2 * (progress - 0x2000)) / 4096;
        } else {
            s->alpha2[i] = (w->amax2 * (0x4000 - progress)) / 4096;
        }
    }
}
