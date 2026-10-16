/*
 * Places the 64 spray motes of part P of b110 on both lines: a mote at progress 0 or less waits at the line's start
 * point, one past 0x4000 wraps round and restarts there; the mote bobs by `bob` times the sine of its progress above
 * its start point, has the glow size k161C + progress * (k + |0.2 k sin(angle)|) / 16384 (k = k1614 for the first
 * kind, k1618 for the second) and an alpha that fades over the second half of its flight.
 */
static void fx_burst_p2_motes_place(FxWaveCtl* ctl, FxBurstP2* w, FxBurstP2Scratch* s)
{
    s32 l;
    s32 i;
    s32 q;
    s32 a;
    f32 k161C;
    f32 k;
    f32 kw;
    f32 c0;
    f32 c16384;

    k161C = w->k161C;
    c0 = 0.0f;
    c16384 = 16384.0f;
    for (l = 0; l < 2; l++) {
        for (i = 0; i < 64; i++) {
            q = w->prog64[i];
            if (q <= 0) {
                q = 0;
                w->start64[l][i] = w->path[l];
            } else if (q > 0x4000) {
                q = 0x4000;
                w->prog64[i] -= 0x4000;
                w->start64[l][i] = w->path[l];
            }
            s->pts64[l][i].x = c0;
            s->pts64[l][i].y = s->bob * fn_800A99F4(q);
            s->pts64[l][i].z = c0;
            if (w->kind[i] == 0) {
                k = w->k1614;
                kw = 0.2f * w->k1614;
            } else {
                k = w->k1618;
                kw = 0.2f * w->k1618;
            }
            s->size64[i] = k161C + ((f32)q * (k + (f32)fx_fabs(kw * fn_800A99F4(i * 0x3268)))) / c16384;
            PSVECAdd(&w->start64[l][i], &s->pts64[l][i], &s->pts64[l][i]);
            if (q < 0x2000) {
                s->alpha64[i] = w->amax64;
            } else {
                s->alpha64[i] = (w->amax64 * (0x4000 - q)) / 8192;
            }
        }
    }
}
