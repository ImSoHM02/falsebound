/*
 * Places the 64 squares of the second part of effect b118: square i, with progress progress (clamped to 0..0x4000; a
 * square past the end restarts at the source point one lap earlier), hangs at -grow_size * sin(progress) below the
 * source point. Its size is grow_k * progress / 0x4000 plus a wobble (|wobble_amp * sin(i * 0x3268)|) on top of
 * base_size, and its alpha ramps up over the first half of the lap.
 */
static void fx_swirl2_place(FxWaveCtl* ctl, FxSwirl2Work* w, FxSwirl2Scratch* s)
{
    f32 grow_k;
    f32 base_size;
    f32 wobble_amp;
    f32 grow_size;
    f64 wobble;
    s32 i;
    s32 progress;

    grow_k = w->size_grow;
    base_size = w->size_base;
    wobble_amp = w->size_wobble;
    for (i = 0; i < 64; i++) {
        progress = w->prog[i];
        if (progress <= 0) {
            progress = 0;
            w->pos[i] = ctl->src;
        } else if (progress > 0x4000) {
            progress = 0x4000;
            w->prog[i] -= 0x4000;
            w->pos[i] = ctl->src;
        }
        s->pos[i].x = 0.0f;
        s->pos[i].y = -s->k * math_sin(progress);
        s->pos[i].z = 0.0f;
        wobble = __fabs(wobble_amp * math_sin(i * 0x3268));
        grow_size = (grow_k * (f32)progress) / 16384.0f;
        s->scale[i] = grow_size + (base_size + (f32)wobble);
        PSVECAdd(&w->pos[i], &s->pos[i], &s->pos[i]);
        if (progress < 0x2000) {
            s->alpha[i] = w->alpha;
        } else {
            s->alpha[i] = w->alpha * (0x4000 - progress) / 8192;
        }
    }
}
