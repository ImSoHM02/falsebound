/*
 * Places the 64 squares of the second part of effect b118: square i, with progress t (clamped to 0..0x4000; a
 * square past the end restarts at the source point one lap earlier), hangs at -k * sin(t) below the source point;
 * its size is a * t / 0x4000 plus a wobble (|c * sin(i * 0x3268)|) on top of b, and its alpha ramps up over the
 * first half of the lap.
 */
static void fx_swirl2_place(FxWaveCtl* ctl, FxSwirl2Work* w, FxSwirl2Scratch* s)
{
    f32 a;
    f32 b;
    f32 c;
    f32 k;
    f64 fa;
    s32 i;
    s32 t;
    s32 ang;

    a = w->k4d8;
    b = w->k4dc;
    c = w->k4e0;
    ang = 0;
    for (i = 0; i < 64; i++) {
        t = w->prog[i];
        if (t <= 0) {
            t = 0;
            w->pos[i] = ctl->src;
        } else if (t > 0x4000) {
            w->prog[i] = t - 0x4000;
            t = 0x4000;
            w->pos[i] = ctl->src;
        }
        s->pos[i].x = 0.0f;
        s->pos[i].y = -s->k * fn_800A99F4(t);
        s->pos[i].z = 0.0f;
        fa = __fabs(c * fn_800A99F4(ang));
        k = (a * (f32)t) / 16384.0f;
        s->scale[i] = k + (b + (f32)fa);
        PSVECAdd(&w->pos[i], &s->pos[i], &s->pos[i]);
        if (t < 0x2000) {
            s->alpha[i] = w->alpha;
        } else {
            s->alpha[i] = w->alpha * (0x4000 - t) / 8192;
        }
        ang += 0x3268;
    }
}
