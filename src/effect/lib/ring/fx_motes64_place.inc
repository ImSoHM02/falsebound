/*
 * Places the 64 motes of the b012 family's spray: like fx_motes128_place, but the flight is a start point
 * moved to the end point plus a wobble offset (a ring of radius kA * f(progress) on two fixed angle steps), the
 * radius profile depends on the mode (0: 1 - cos, 1: sin, otherwise linear for the size term), and the glow size
 * is kC + kB * profile plus a wobble of 0.5 * kC. A mote at progress 0 restarts at the host points.
 * The four angles are written as products of the mote index (the original's induction variables come out in the
 * order prog, i * 0x3358, i * 0x865, i * 0x865 + 0x4000, start, pts, i * 0x7500, size; separate counters do not).
 */
static void fx_motes64_place(FxMotes64Host* host, FxMotes64Work* w, FxMotes64Scratch* s)
{
    s32 i;
    s32 q;
    f32 rb;
    f32 half;
    f32 rad;
    f32 wob;
    Vec d;
    Vec off;

    for (i = 0; i < 64; i++) {
        half = 0.5f * w->kC;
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
            w->start[i] = host->src;
            w->end[i] = host->p2;
        }
        PSVECAdd(&w->end[i], &off, &off);
        PSVECSubtract(&off, &w->start[i], &d);
        s->pts[i].x = (d.x * (f32)q) / 12288.0f;
        s->pts[i].y = (d.y * (f32)q) / 12288.0f;
        s->pts[i].z = (d.z * (f32)q) / 12288.0f;
        wob = half * fn_800A99F4(i * 0x7500);
        s->size[i] = (w->kC + rb) + (f32)__fabs(wob);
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
