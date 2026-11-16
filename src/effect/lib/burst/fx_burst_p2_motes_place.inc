/*
 * Places the 64 spray motes of part P of b110 on both lines: a mote at progress 0 or less waits at the line's start
 * point, one past 0x4000 wraps round and restarts there; the mote bobs by `bob` times the sine of its progress above
 * its start point, has the glow size size_base + progress * (size_grow + |0.2 size_grow sin(angle)|) / 16384
 * (size_grow = size_grow64a for the first kind, size_grow64b for the second) and an alpha that fades over the second
 * half of its flight.
 */
static void fx_burst_p2_motes_place(FxWaveCtl* ctl, FxBurstP2* w, FxBurstP2Scratch* s)
{
    s32 l;
    s32 i;
    s32 progress;
    s32 a;
    f32 size_base;
    f32 size_grow;
    f32 wobble_amp;
    f32 c0;
    f32 c16384;

    size_base = w->size_base64;
    c0 = 0.0f;
    c16384 = 16384.0f;
    for (l = 0; l < 2; l++) {
        for (i = 0; i < 64; i++) {
            progress = w->prog64[i];
            if (progress <= 0) {
                progress = 0;
                w->start64[l][i] = w->path[l];
            } else if (progress > 0x4000) {
                progress = 0x4000;
                w->prog64[i] -= 0x4000;
                w->start64[l][i] = w->path[l];
            }
            s->pts64[l][i].x = c0;
            s->pts64[l][i].y = s->bob * math_sin(progress);
            s->pts64[l][i].z = c0;
            if (w->kind[i] == 0) {
                size_grow = w->size_grow64a;
                wobble_amp = 0.2f * w->size_grow64a;
            } else {
                size_grow = w->size_grow64b;
                wobble_amp = 0.2f * w->size_grow64b;
            }
            s->size64[i] = size_base + ((f32)progress * (size_grow + (f32)fx_fabs(wobble_amp * math_sin(i * 0x3268)))) / c16384;
            PSVECAdd(&w->start64[l][i], &s->pts64[l][i], &s->pts64[l][i]);
            if (progress < 0x2000) {
                s->alpha64[i] = w->amax64;
            } else {
                s->alpha64[i] = (w->amax64 * (0x4000 - progress)) / 8192;
            }
        }
    }
}
