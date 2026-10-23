/*
 * Places the 384 sparks of b045's spark grid (fn_92_EB8; fx_gi24_place with straight flights): a spark at progress 0
 * restarts at the next path point and flies to the controller's second point; the glow size is kC + kB * profile
 * plus |0.4 * kB * wobble|, the point's offset a ring wobble of radius kA * f(progress), and the alpha is the
 * spark's colour set's alpha, fading out over the last quarter.
 */
static void fx_gr45_place(FxWaveCtl* ctl, FxGr45Work* w, FxGr45Scratch* s)
{
    s32 i;
    s32 q;
    f32 kb;
    f32 rb;
    f32 rad;
    f32 wob;
    f32 kw;
    Vec e;
    Vec off;

    for (i = 0; i < 384; i++) {
        kb = w->kB;
        kw = 0.4f * kb;
        q = w->prog[i];
        if (w->mode == 0) {
            rb = w->kB * (1.0f - fn_800A99F4(q + 0x4000));
            rad = fn_800A99F4(i * 0x7358) * (w->kA * (1.0f - fn_800A99F4(q + 0x4000)));
        } else if (w->mode == 1) {
            rb = w->kB * fn_800A99F4(q);
            rad = fn_800A99F4(i * 0x7358) * (w->kA * fn_800A99F4(q));
        } else {
            rb = (kb * (f32)q) / 16384.0f;
            rad = fn_800A99F4(i * 0x7358) * (w->kA * fn_800A99F4(q));
        }
        off.x = rad * fn_800A99F4(i * 0x865);
        wob = rad * fn_800A99F4(i * 0x865 + 0x4000);
        off.z = 0.0f;
        off.y = wob;
        if (q <= 0) {
            w->start[i] = w->path[FX_MOD(i, w->npts)];
            w->end[i] = ctl->p2;
        }
        PSVECAdd(&w->end[i], &off, &off);
        PSVECSubtract(&off, &w->start[i], &e);
        s->pts[i].x = (e.x * (f32)q) / 12288.0f;
        s->pts[i].y = (e.y * (f32)q) / 12288.0f;
        s->pts[i].z = (e.z * (f32)q) / 12288.0f;
        wob = kw * fn_800A99F4(i * 0x7500);
        s->size[i] = (w->kC + rb) + (f32)fx_fabs(wob);
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        if (q < 0x3000) {
            s->alpha[i] = w->ca[i % 3];
        } else {
            s->alpha[i] = (w->ca[i % 3] * (0x4000 - q)) / 4096;
        }
    }
}
