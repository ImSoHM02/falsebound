/*
 * Places the 192 motes of part P of the burst effects (b091 family) on each of its lines: mote i has the progress
 * prog[i] (a mote at 0 or less restarts at the line's start point), flies from there towards the target (the
 * segment scaled by progress / 12288, lifted by a sine of twice the progress times `lift`) with a ring wobble
 * (radius k1E74 + k1E70 * progress / 16384 on two running angle seeds) and has a glow size of
 * k1E7C + progress * (k1E78 + |k1E80 sin(angle)|) / 16384 and two alphas that fade over the last quarter.
 */
static void fx_burst_p_place(FxWaveCtl* ctl, FxBurstP* w, FxBurstPScratch* s)
{
    s32 l;
    s32 i;
    s32 progress;
    s32 off_ang_a;
    s32 off_ang_b;
    s32 n;
    f32 k1E7C;
    f32 k1E78;
    f32 k1E80;
    f32 k1E74;
    f32 k1E70;
    f32 reach;
    f32 lift_h;
    f32 c16384;
    f32 c0;
    f32 c12288;
    Vec to_dst;
    Vec off;

    n = w->npts;
    k1E7C = w->k1E7C;
    k1E78 = w->k1E78;
    k1E80 = w->k1E80;
    k1E74 = w->k1E74;
    off_ang_a = 0x5863;
    k1E70 = w->k1E70;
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
            reach = k1E74 + (k1E70 * (f32)progress) / c16384;
            lift_h = w->lift * math_sin(progress * 2);
            off.x = reach * math_sin(off_ang_a);
            off.y = reach * math_sin(off_ang_b + 0x4000);
            off.z = c0;
            s->pts[l][i].x = (to_dst.x * (f32)progress) / c12288;
            s->pts[l][i].y = (to_dst.y * (f32)progress) / c12288 - lift_h;
            s->pts[l][i].z = (to_dst.z * (f32)progress) / c12288;
            s->size[i] = k1E7C + ((f32)progress * (k1E78 + (f32)fx_fabs(k1E80 * math_sin(i * 0x3268)))) / c16384;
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
