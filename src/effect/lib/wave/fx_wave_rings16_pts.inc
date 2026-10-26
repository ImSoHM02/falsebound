/*
 * Places the 17 points of each of the 16 rings of the wave field in their scratch records: ring e starts at
 * the progress life16[e] (clamped at 0) and every point takes the progress `step` less than the one before,
 * clamped to 0..0x4000. A point lies on a circle of radius amp_r * sin(2 t) round the vertical axis (angle
 * 0x9235 * e), at a height that depends on the mode (0: k * t, 1: that times -sin(3 t), 2: mode 1 on even
 * rings and mode 3 on odd ones, 3: k * (1 - cos t)), and is moved by a small offset of radius rr * t that
 * turns with the ring and the point.
 * The ring angle is e * 0x9235, set before the point loop; the point is
 * computed into x/z locals and stored x, y, z.
 */
static void fx_wave_rings16_pts(void* unused, FxWaveWork* w, FxWaveScratch* s)
{
    f32 y;
    f32 x;
    f32 big;
    f32 small;
    f32 z;
    f32 r;
    Vec off;
    s32 e;
    s32 k;
    s32 t;
    s32 tt;
    s32 t3;
    s32 a0;
    s32 a1 = 0x2358;
    s32 a2 = 0x5863;
    s32 a3 = 0x9863;

    for (e = 0; e < 16; e++) {
        t = w->life16[e];
        if (t < 0) {
            t = 0;
        }
        a0 = e * 0x9235;
        for (k = 0; k <= 16; k++) {
            tt = t;
            if (t > 0x4000) {
                tt = 0x4000;
            } else if (t < 0) {
                tt = 0;
            }
            t3 = tt * 3;
            switch (w->mode) {
            case 0:
                y = s->rec[0].k24 * (f32)tt / 16384.0f;
                break;
            case 1:
                r = s->rec[0].k24 * (f32)tt / 16384.0f;
                y = r * -math_sin(t3);
                break;
            case 2:
                if (e % 2 == 0) {
                    y = s->rec[0].k24 * (f32)tt / 16384.0f;
                    y = y * -math_sin(t3);
                } else {
                    y = s->rec[0].k24 * (1.0f - math_sin(tt + 0x4000));
                }
                break;
            case 3:
                y = s->rec[0].k24 * (1.0f - math_sin(tt + 0x4000));
                break;
            }
            big = w->amp_r * math_sin(tt * 2);
            x = big * math_sin(a0);
            z = big * math_sin(a0 + 0x4000);
            (&s->rec[e].v34)[k].x = x;
            (&s->rec[e].v34)[k].y = y;
            (&s->rec[e].v34)[k].z = z;
            small = w->rr * (f32)tt / 16384.0f;
            off.x = small * math_sin(a1);
            off.y = small * math_sin(a2 + 0x4000);
            off.z = small * math_sin(a3);
            PSVECAdd(&off, &(&s->rec[e].v34)[k], &(&s->rec[e].v34)[k]);
            t -= w->step;
        }
        a1 += 0x7863;
        a2 += 0x6863;
        a3 += 0x9876;
    }
}
