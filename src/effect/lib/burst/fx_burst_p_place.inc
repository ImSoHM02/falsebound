/*
 * Places the 192 motes of part P of the burst effects (b091 family) on each of its lines: mote i has the progress
 * prog[i] (a mote at 0 or less restarts at the line's start point), flies from there towards the target (the
 * segment scaled by progress / 12288, lifted by a sine of twice the progress times `lift`) with a ring wobble
 * (radius wobble_radius + wobble_grow * progress / 16384 on two running angle seeds) and has a glow size of
 * size_base + progress * (size_grow + |size_wobble sin(angle)|) / 16384 and two alphas that fade over the last quarter.
 */
static void fx_burst_p_place(FxWaveCtl* ctl, FxBurstP* w, FxBurstPScratch* s)
{
    s32 l;
    s32 i;
    s32 progress;
    s32 off_ang_a;
    s32 off_ang_b;
    s32 n;
    f32 size_base;
    f32 size_grow;
    f32 size_wobble;
    f32 wobble_radius;
    f32 wobble_grow;
    f32 reach;
    f32 lift_h;
    f32 c16384;
    f32 c0;
    f32 c12288;
    Vec to_dst;
    Vec off;

    n = w->npts;
    size_base = w->size_base;
    size_grow = w->size_grow;
    size_wobble = w->size_wobble;
    wobble_radius = w->wobble_radius;
    off_ang_a = 0x5863;
    wobble_grow = w->wobble_grow;
    off_ang_b = 0x2356;
    c16384 = 16384.0f;
    c0 = 0.0f;
    c12288 = 12288.0f;
    for (l = 0; l < n; l++) {
        for (i = 0; i < 192; i++) {
            progress = w->prog[i];
            if (progress <= 0) {
                progress = 0;
                w->start[l][i] = w->path[l];
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            PSVECSubtract(&ctl->dst, &w->start[l][i], &to_dst);
            reach = wobble_radius + (wobble_grow * (f32)progress) / c16384;
            lift_h = w->lift * math_sin(progress * 2);
            off.x = reach * math_sin(off_ang_a);
            off.y = reach * math_sin(off_ang_b + 0x4000);
            off.z = c0;
            s->pts[l][i].x = (to_dst.x * (f32)progress) / c12288;
            s->pts[l][i].y = (to_dst.y * (f32)progress) / c12288 - lift_h;
            s->pts[l][i].z = (to_dst.z * (f32)progress) / c12288;
            s->size[i] = size_base + ((f32)progress * (size_grow + (f32)fx_fabs(size_wobble * math_sin(i * 0x3268)))) / c16384;
            PSVECAdd(&w->start[l][i], &s->pts[l][i], &s->pts[l][i]);
            PSVECAdd(&off, &s->pts[l][i], &s->pts[l][i]);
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
            off_ang_a += 0x2358;
            off_ang_b += 0x5358;
        }
    }
}
