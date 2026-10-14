/*
 * Places the 192 sparks of the b015 grid effect: as fx_motes64_place (b012's spray), but a spark at progress 0 restarts
 * at the next path point and flies along the line from path[2] scaled to reach the target, the glow size is
 * kC + kB * profile plus 0.4 * kB * (1 + wobble) (no absolute value), and the point's offset is the same ring wobble
 * (radius kA * f(progress) on two fixed angle steps).
 */
static void fx_gi24_place(FxWaveCtl* ctl, FxGi24Work* w, FxGi24Scratch* s)
{
    s32 i;
    s32 q;
    f32 rb;
    f32 half;
    f32 rad;
    f32 wob;
    f32 mag;
    f32 t;
    Vec d;
    Vec off;
    Vec e;
    Vec a;
    Vec b;

    for (i = 0; i < 192; i++) {
        half = 0.4f * w->kB;
        q = w->prog[i];
        if (w->mode == 0) {
            rb = w->kB * (1.0f - fn_800A99F4(q + 0x4000));
            rad = fn_800A99F4(i * 0x3358) * (w->kA * (1.0f - fn_800A99F4(q + 0x4000)));
        } else if (w->mode == 1) {
            rb = w->kB * fn_800A99F4(q);
            rad = fn_800A99F4(i * 0x3358) * (w->kA * fn_800A99F4(q));
        } else {
            rb = (w->kB * (f32)q) / 16384.0f;
            rad = fn_800A99F4(i * 0x3358) * (w->kA * fn_800A99F4(q));
        }
        off.x = rad * fn_800A99F4(i * 0x865);
        wob = rad * fn_800A99F4(i * 0x865 + 0x4000);
        off.z = 0.0f;
        off.y = wob;
        if (q <= 0) {
            w->start[i] = w->path[FX_MOD(i, w->npts)];
            b = w->path[2];
            a = w->path[FX_MOD(i, w->npts)];
            PSVECSubtract(&a, &b, &d);
            mag = PSVECMag(&d);
            PSVECSubtract(&ctl->dst, &w->path[FX_MOD(i, w->npts)], &e);
            t = PSVECMag(&e) / mag;
            w->end[i].x = d.x * t;
            w->end[i].y = d.y * t;
            w->end[i].z = d.z * t;
            PSVECAdd(&w->start[i], &w->end[i], &w->end[i]);
        }
        PSVECAdd(&w->end[i], &off, &off);
        PSVECSubtract(&off, &w->start[i], &e);
        s->pts[i].x = (e.x * (f32)q) / 12288.0f;
        s->pts[i].y = (e.y * (f32)q) / 12288.0f;
        s->pts[i].z = (e.z * (f32)q) / 12288.0f;
        s->size[i] = w->kC + rb + (half + half * fn_800A99F4(i * 0x7500));
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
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
