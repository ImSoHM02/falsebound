/*
 * Places the 128 motes of the b136 grid effect: like fx_motes64_place (the flight is a start point moved to the end
 * point plus a wobble offset: a ring of radius kA * f(progress) on two fixed angle steps, the profile depends on the
 * pmode), but the glow size is kC plus the progress share of (rb + |0.4 * kB * sin|): it grows with the progress. A
 * mote at progress 0 restarts at the host points.
 */
static void fx_motes128n_place(FxGridTop* host, FxGrid128Work* w, FxGrid128Scratch* s)
{
    s32 i;
    s32 q;
    f32 rb;
    f32 rad;
    f32 half;
    Vec d;
    Vec off;

    for (i = 0; i < 128; i++) {
        half = 0.4f * w->kB;
        q = w->mote_prog[i];
        if (w->pmode == 0) {
            rb = w->kB * (1.0f - fn_800A99F4(q + 0x4000));
            rad = fn_800A99F4(i * 0x3358) * (w->kA * (1.0f - fn_800A99F4(q + 0x4000)));
        } else if (w->pmode == 1) {
            rb = w->kB * fn_800A99F4(q);
            rad = fn_800A99F4(i * 0x3358) * (w->kA * fn_800A99F4(q));
        } else {
            rb = (w->kB * (f32)q) / 16384.0f;
            rad = fn_800A99F4(i * 0x3358) * (w->kA * fn_800A99F4(q));
        }
        off.x = rad * fn_800A99F4(i * 0x865);
        off.y = rad * fn_800A99F4(i * 0x865 + 0x4000);
        off.z = 0.0f;
        if (q <= 0) {
            w->start[i] = host->src;
            w->end[i] = host->p2;
        }
        PSVECAdd(&w->end[i], &off, &off);
        PSVECSubtract(&off, &w->start[i], &d);
        s->pts[i].x = (d.x * (f32)q) / 12288.0f;
        s->pts[i].y = (d.y * (f32)q) / 12288.0f;
        s->pts[i].z = (d.z * (f32)q) / 12288.0f;
        s->size[i] = w->kC + (((f32)q * (rb + (f32)fx_fabs(half * fn_800A99F4(i * 0x7500)))) / 12288.0f);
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
