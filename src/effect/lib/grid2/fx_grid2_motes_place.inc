/*
 * Places the 192 motes of the mote grid (z039): like fx_motes64_place, but a mote that restarts (progress 0) starts at
 * one of the attachment points (number modulo nbpos) and flies to a point on the line from there to the far end that is
 * as far from the host's centre as the attachment point is (the line is scaled by the ratio of the two distances).
 * Original quirk: the y of that end point is the y of the vector to the centre, not scaled.
 */
static void fx_grid2_motes_place(FxOrb64Ctl* host, FxGrid2Work* w, FxGrid2Scratch* s)
{
    s32 i;
    s32 q;
    f32 rb;
    f32 half;
    f32 rad;
    f32 wob;
    f32 m1;
    f32 m2;
    Vec off;
    Vec d2;
    Vec t1;
    Vec t0;
    Vec d1;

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
            w->start[i] = w->bpos[FX_MOD(i, w->nbpos)];
            t1 = w->far_pos;
            t0 = w->bpos[FX_MOD(i, w->nbpos)];
            PSVECSubtract(&t0, &t1, &d1);
            m1 = PSVECMag(&d1);
            PSVECSubtract(&host->p20, &w->bpos[FX_MOD(i, w->nbpos)], &d2);
            m2 = PSVECMag(&d2) / m1;
            w->end[i].x = d1.x * m2;
            w->end[i].y = d2.y;
            w->end[i].z = d1.z * m2;
            PSVECAdd(&w->start[i], &w->end[i], &w->end[i]);
        }
        PSVECAdd(&w->end[i], &off, &off);
        PSVECSubtract(&off, &w->start[i], &d2);
        s->pts[i].x = (d2.x * (f32)q) / 12288.0f;
        s->pts[i].y = (d2.y * (f32)q) / 12288.0f;
        s->pts[i].z = (d2.z * (f32)q) / 12288.0f;
        wob = half + half * fn_800A99F4(i * 0x7500);
        s->size[i] = w->kC + rb + wob;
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
