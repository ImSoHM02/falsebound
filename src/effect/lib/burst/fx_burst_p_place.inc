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
    s32 q;
    s32 a1;
    s32 a2;
    s32 a3;
    s32 n;
    f32 k1E7C;
    f32 k1E78;
    f32 k1E80;
    f32 k1E74;
    f32 k1E70;
    f32 r;
    f32 h;
    f32 c16384;
    f32 c0;
    f32 c12288;
    Vec d;
    Vec off;

    n = w->npts;
    k1E7C = w->k1E7C;
    k1E78 = w->k1E78;
    k1E80 = w->k1E80;
    k1E74 = w->k1E74;
    a1 = 0x5863;
    k1E70 = w->k1E70;
    a2 = 0x2356;
    c16384 = 16384.0f;
    c0 = 0.0f;
    c12288 = 12288.0f;
    for (l = 0; l < n; l++) {
        a3 = 0;
        for (i = 0; i < 192; i++) {
            q = w->prog[i];
            if (q <= 0) {
                q = 0;
                w->start[l][i] = w->path[l];
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            PSVECSubtract(&ctl->dst, &w->start[l][i], &d);
            r = k1E74 + (k1E70 * (f32)q) / c16384;
            h = w->lift * fn_800A99F4(q * 2);
            off.x = r * fn_800A99F4(a1);
            off.y = r * fn_800A99F4(a2 + 0x4000);
            off.z = c0;
            s->pts[l][i].x = (d.x * (f32)q) / c12288;
            s->pts[l][i].y = (d.y * (f32)q) / c12288 - h;
            s->pts[l][i].z = (d.z * (f32)q) / c12288;
            s->size[i] = k1E7C + ((f32)q * (k1E78 + (f32)__fabs(k1E80 * fn_800A99F4(a3)))) / c16384;
            PSVECAdd(&w->start[l][i], &s->pts[l][i], &s->pts[l][i]);
            PSVECAdd(&off, &s->pts[l][i], &s->pts[l][i]);
            if (q < 0x3000) {
                s->alpha1[i] = w->amax1;
            } else {
                s->alpha1[i] = (w->amax1 * (0x4000 - q)) / 4096;
            }
            if (q < 0x2000) {
                s->alpha2[i] = w->amax2;
            } else if (q < 0x3000) {
                s->alpha2[i] = (w->amax2 * (q - 0x2000)) / 4096;
            } else {
                s->alpha2[i] = (w->amax2 * (0x4000 - q)) / 4096;
            }
            a2 += 0x5358;
            a3 += 0x3268;
            a1 += 0x2358;
        }
    }
}
