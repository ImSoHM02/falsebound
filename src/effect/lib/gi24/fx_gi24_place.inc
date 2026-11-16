/*
 * Places the 192 sparks of the b015 grid effect: as fx_motes64_place (b012's spray), but a spark at progress 0 restarts
 * at the next path point and flies along the line from path[2] scaled to reach the target, the glow size is
 * kC + kB * profile plus 0.4 * kB * (1 + wobble) (no absolute value), and the point's offset is the same ring wobble
 * (radius kA * f(progress) on two fixed angle steps).
 */
static void fx_gi24_place(FxWaveCtl* ctl, FxGi24Work* w, FxGi24Scratch* s)
{
    s32 i;
    s32 progress;
    f32 grow;
    f32 half;
    f32 rad;
    f32 wob;
    f32 mag;
    f32 ratio;
    Vec off;
    Vec tmp_span;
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
            w->start[i] = w->path[FX_MOD(i, w->npts)];
            far = w->path[2];
            base = w->path[FX_MOD(i, w->npts)];
            PSVECSubtract(&base, &far, &far_span);
            mag = PSVECMag(&far_span);
            PSVECSubtract(&ctl->dst, &w->path[FX_MOD(i, w->npts)], &tmp_span);
            ratio = PSVECMag(&tmp_span) / mag;
            w->end[i].x = far_span.x * ratio;
            w->end[i].y = tmp_span.y;
            w->end[i].z = far_span.z * ratio;
            PSVECAdd(&w->start[i], &w->end[i], &w->end[i]);
        }
        PSVECAdd(&w->end[i], &off, &off);
        PSVECSubtract(&off, &w->start[i], &tmp_span);
        s->pts[i].x = (tmp_span.x * (f32)progress) / 12288.0f;
        s->pts[i].y = (tmp_span.y * (f32)progress) / 12288.0f;
        s->pts[i].z = (tmp_span.z * (f32)progress) / 12288.0f;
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
