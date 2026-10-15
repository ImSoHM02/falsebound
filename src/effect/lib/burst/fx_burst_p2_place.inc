/*
 * Places the 128 motes of part P of b110 on both lines: as fx_burst_p_place (flight towards the target scaled by
 * progress / 12288, lifted by a sine of twice the progress, a ring wobble of radius kE64 + kE60 * progress / 16384),
 * with the wobble angles restarting on each line and a glow size of kE6C + progress * (kE68 + |0.2 kE68 sin(angle)|)
 * / 16384.
 */
static void fx_burst_p2_place(FxWaveCtl* ctl, FxBurstP2* w, FxBurstP2Scratch* s)
{
    s32 l;
    s32 i;
    s32 q;
    s32 a1;
    s32 a2;
    s32 a3;
    f32 kE68;
    f32 kE6C;
    f32 kw;
    f32 kE64;
    f32 kE60;
    f32 r;
    f32 h;
    f32 c16384;
    f32 c0;
    f32 c12288;
    Vec d;
    Vec off;

    kE68 = w->kE68;
    kE6C = w->kE6C;
    kw = 0.2f * kE68;
    kE64 = w->kE64;
    kE60 = w->kE60;
    c16384 = 16384.0f;
    c0 = 0.0f;
    c12288 = 12288.0f;
    for (l = 0; l < 2; l++) {
        for (i = 0; i < 128; i++) {
            q = w->prog[i];
            if (q <= 0) {
                q = 0;
                w->start[l][i] = w->path[l];
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            PSVECSubtract(&ctl->dst, &w->start[l][i], &d);
            r = kE64 + (kE60 * (f32)q) / c16384;
            h = w->lift * fn_800A99F4(q * 2);
            off.x = r * fn_800A99F4(i * 0x9265);
            off.y = r * fn_800A99F4(i * 0x7863 + 0x4000);
            off.z = c0;
            s->pts[l][i].x = (d.x * (f32)q) / c12288;
            s->pts[l][i].y = (d.y * (f32)q) / c12288 - h;
            s->pts[l][i].z = (d.z * (f32)q) / c12288;
            h = (f32)fx_fabs(kw * fn_800A99F4(i * 0x3268));
            s->size[i] = kE6C + ((f32)q * (kE68 + h)) / c16384;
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
        }
    }
}
