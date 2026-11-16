/*
 * Places the 384 sparks of b045's spark grid (fn_92_EB8; fx_gi24_place with straight flights): a spark at progress 0
 * restarts at the next path point and flies to the controller's second point. The glow size is kC + kB * profile
 * plus |0.4 * kB * wobble|, the point's offset a ring wobble of radius kA * f(progress), and the alpha is the
 * spark's colour set's alpha, fading out over the last quarter.
 */
static void fx_gr45_place(FxWaveCtl* ctl, FxGr45Work* w, FxGr45Scratch* s)
{
    s32 i;
    s32 progress;
    f32 size_k;
    f32 swell;
    f32 spread;
    f32 wob;
    f32 wob_k;
    Vec span;
    Vec target;

    for (i = 0; i < 384; i++) {
        size_k = w->kB;
        wob_k = 0.4f * size_k;
        progress = w->prog[i];
        if (w->mode == 0) {
            swell = w->kB * (1.0f - math_sin(progress + 0x4000));
            spread = math_sin(i * 0x7358) * (w->kA * (1.0f - math_sin(progress + 0x4000)));
        } else if (w->mode == 1) {
            swell = w->kB * math_sin(progress);
            spread = math_sin(i * 0x7358) * (w->kA * math_sin(progress));
        } else {
            swell = (size_k * (f32)progress) / 16384.0f;
            spread = math_sin(i * 0x7358) * (w->kA * math_sin(progress));
        }
        target.x = spread * math_sin(i * 0x865);
        wob = spread * math_sin(i * 0x865 + 0x4000);
        target.z = 0.0f;
        target.y = wob;
        if (progress <= 0) {
            w->start[i] = w->path[FX_MOD(i, w->npts)];
            w->end[i] = ctl->p2;
        }
        PSVECAdd(&w->end[i], &target, &target);
        PSVECSubtract(&target, &w->start[i], &span);
        s->pts[i].x = (span.x * (f32)progress) / 12288.0f;
        s->pts[i].y = (span.y * (f32)progress) / 12288.0f;
        s->pts[i].z = (span.z * (f32)progress) / 12288.0f;
        wob = wob_k * math_sin(i * 0x7500);
        s->size[i] = (w->kC + swell) + (f32)fx_fabs(wob);
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        if (progress < 0x3000) {
            s->alpha[i] = w->ca[i % 3];
        } else {
            s->alpha[i] = (w->ca[i % 3] * (0x4000 - progress)) / 4096;
        }
    }
}
