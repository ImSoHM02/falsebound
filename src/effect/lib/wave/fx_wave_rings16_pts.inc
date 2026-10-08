/*
 * Places the 17 points of each of the 16 rings of the wave field in their scratch records: ring e starts at
 * the progress life16[e] (clamped at 0) and every point takes the progress `step` less than the one before,
 * clamped to 0..0x4000. A point lies on a circle of radius amp_r * sin(2 t) round the vertical axis (angle
 * 0x9235 * e), at a height that depends on the mode (0: k * t, 1: that times -sin(3 t), 2: mode 1 on even
 * rings and mode 3 on odd ones, 3: k * (1 - cos t)), and is moved by a small offset of radius rr * t that
 * turns with the ring and the point.
 */
static void fx_wave_rings16_pts(void* unused, FxWaveWork* w, FxWaveScratch* s)
{
    f32 y;
    f32 big;
    f32 small;
    Vec off;
    s32 e;
    s32 k;
    s32 t;
    s32 tt;
    s32 a0 = 0;
    s32 a1 = 0x2358;
    s32 a2 = 0x5863;
    s32 a3 = 0x9863;

    for (e = 0; e < 16; e++) {
        t = w->life16[e];
        if (t < 0) {
            t = 0;
        }
        for (k = 0; k <= 16; k++) {
            tt = t;
            if (t > 0x4000) {
                tt = 0x4000;
            } else if (t < 0) {
                tt = 0;
            }
            switch (w->mode) {
            case 0:
                y = s->rec[0].k24 * (f32)tt / 16384.0f;
                break;
            case 1:
                small = s->rec[0].k24 * (f32)tt / 16384.0f;
                y = small * -fn_800A99F4(tt * 3);
                break;
            case 2:
                if (e % 2 == 0) {
                    y = s->rec[0].k24 * (f32)tt / 16384.0f;
                    y = y * -fn_800A99F4(tt * 3);
                } else {
                    y = s->rec[0].k24 * (1.0f - fn_800A99F4(tt + 0x4000));
                }
                break;
            case 3:
                y = s->rec[0].k24 * (1.0f - fn_800A99F4(tt + 0x4000));
                break;
            }
            big = w->amp_r * fn_800A99F4(tt * 2);
            (&s->rec[e].v34)[k].x = big * fn_800A99F4(a0);
            (&s->rec[e].v34)[k].y = y;
            (&s->rec[e].v34)[k].z = big * fn_800A99F4(a0 + 0x4000);
            small = w->rr * (f32)tt / 16384.0f;
            off.x = small * fn_800A99F4(a1);
            off.y = small * fn_800A99F4(a2 + 0x4000);
            off.z = small * fn_800A99F4(a3);
            PSVECAdd(&off, &(&s->rec[e].v34)[k], &(&s->rec[e].v34)[k]);
            t -= w->step;
        }
        a0 += 0x9235;
        a1 += 0x7863;
        a2 += 0x6863;
        a3 += 0x9876;
    }
}
