/*
 * Places the 128 motes of the b136 grid effect: like fx_motes64_place (the flight is a start point moved to the end
 * point plus a wobble offset: a ring of radius kA * f(progress) on two fixed angle steps, the profile depends on the
 * pmode), but the glow size is kC plus the progress share of (grow + |0.4 * kB * sin|): it grows with the progress. A
 * mote at progress 0 restarts at the host points.
 */
static void fx_motes128n_place(FxGridTop* host, FxGrid128Work* w, FxGrid128Scratch* s)
{
    s32 i;
    s32 progress;
    f32 grow;
    f32 rad;
    f32 half;
    Vec span;
    Vec off;

    for (i = 0; i < 128; i++) {
        half = 0.4f * w->kB;
        progress = w->mote_prog[i];
        if (w->pmode == 0) {
            grow = w->kB * (1.0f - math_sin(progress + 0x4000));
            rad = math_sin(i * 0x3358) * (w->kA * (1.0f - math_sin(progress + 0x4000)));
        } else if (w->pmode == 1) {
            grow = w->kB * math_sin(progress);
            rad = math_sin(i * 0x3358) * (w->kA * math_sin(progress));
        } else {
            grow = (w->kB * (f32)progress) / 16384.0f;
            rad = math_sin(i * 0x3358) * (w->kA * math_sin(progress));
        }
        off.x = rad * math_sin(i * 0x865);
        off.y = rad * math_sin(i * 0x865 + 0x4000);
        off.z = 0.0f;
        if (progress <= 0) {
            w->start[i] = host->src;
            w->end[i] = host->p2;
        }
        PSVECAdd(&w->end[i], &off, &off);
        PSVECSubtract(&off, &w->start[i], &span);
        s->pts[i].x = (span.x * (f32)progress) / 12288.0f;
        s->pts[i].y = (span.y * (f32)progress) / 12288.0f;
        s->pts[i].z = (span.z * (f32)progress) / 12288.0f;
        s->size[i] = w->kC + (((f32)progress * (grow + (f32)fx_fabs(half * math_sin(i * 0x7500)))) / 12288.0f);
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
