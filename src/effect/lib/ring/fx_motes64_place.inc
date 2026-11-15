/*
 * Places the 64 motes of the b012 family's spray: like fx_motes128_place, but the flight is a start point
 * moved to the end point plus a wobble offset (a ring of radius kA * f(progress) on two fixed angle steps), the
 * radius profile depends on the mode (0: 1 - cos, 1: sin, otherwise linear for the size term), and the glow size
 * is kC + kB * profile plus a wobble of 0.5 * kC. A mote at progress 0 restarts at the host points.
 * The four angles are written as products of the mote index (the original's induction variables come out in the
 * order prog, i * 0x3358, i * 0x865, i * 0x865 + 0x4000, start, pts, i * 0x7500, size; separate counters do not).
 */
static void fx_motes64_place(FxMotes64Host* host, FxMotes64Work* w, FxMotes64Scratch* s)
{
    s32 i;
    s32 progress;
    f32 grow;
    f32 half;
    f32 radius;
    f32 wob;
    Vec path;
    Vec offset;

    for (i = 0; i < 64; i++) {
        half = 0.5f * w->kC;
        progress = w->prog[i];
        if (w->mode == 0) {
            grow = w->kB * (1.0f - math_sin(progress + 0x4000));
            radius = math_sin(i * 0x3358) * (w->kA * (1.0f - math_sin(progress + 0x4000)));
        } else if (w->mode == 1) {
            grow = w->kB * math_sin(progress);
            radius = math_sin(i * 0x3358) * (w->kA * math_sin(progress));
        } else {
            grow = (w->kB * (f32)progress) / 16384.0f;
            radius = math_sin(i * 0x3358) * (w->kA * math_sin(progress));
        }
        offset.x = radius * math_sin(i * 0x865);
        wob = radius * math_sin(i * 0x865 + 0x4000);
        offset.z = 0.0f;
        offset.y = wob;
        if (progress <= 0) {
            w->start[i] = host->src;
            w->end[i] = host->p2;
        }
        PSVECAdd(&w->end[i], &offset, &offset);
        PSVECSubtract(&offset, &w->start[i], &path);
        s->pts[i].x = (path.x * (f32)progress) / 12288.0f;
        s->pts[i].y = (path.y * (f32)progress) / 12288.0f;
        s->pts[i].z = (path.z * (f32)progress) / 12288.0f;
        wob = half * math_sin(i * 0x7500);
        s->size[i] = (w->kC + grow) + (f32)__fabs(wob);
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
