/*
 * b137's ring points (fx_wave_twist12_b137, fn_138_2160): fx_wave_rings16_pts for twelve rings at b137's offsets, each point twisted by two
 * more circles that grow with the point's progress (radius 6 at frequency e % 3 + 5 / e % 2 + 4, radius 3 at
 * 0x1F8 / 0x1B0), turning one way on odd rings and the other on even ones.
 */
static void fx_wave_twist12_b137(void* unused, FxWaveWork_b137* w, FxWaveScratch* s)
{
    f32 y;
    f32 big;
    f32 small;
    Vec off;
    Vec ta;
    Vec tb;
    s32 p2;
    s32 p3;
    s32 e;
    s32 k;
    s32 t;
    s32 tt;
    s32 a0 = 0;
    s32 a1 = 0x2358;
    s32 a2 = 0x5863;
    s32 a3 = 0x9863;

    for (e = 0; e < 12; e++) {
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
            p3 = tt * (e % 3 + 5);
            p2 = tt * (e % 2 + 4);
            if (e % 2 != 0) {
                ta.x = 6.0f * fn_800A99F4(p3);
                ta.y = 0.0f;
                ta.z = 6.0f * fn_800A99F4(-p2);
                tb.x = 3.0f * fn_800A99F4(tt * 0x1F8);
                tb.y = 0.0f;
                tb.z = 3.0f * fn_800A99F4(-(tt * 0x1B0));
            } else {
                ta.x = 6.0f * fn_800A99F4(-p3);
                ta.y = 0.0f;
                ta.z = 6.0f * fn_800A99F4(p2);
                tb.x = 3.0f * fn_800A99F4(-(tt * 0x1F8));
                tb.y = 0.0f;
                tb.z = 3.0f * fn_800A99F4(tt * 0x1B0);
            }
            PSVECAdd(&ta, &(&s->rec[e].v34)[k], &(&s->rec[e].v34)[k]);
            PSVECAdd(&tb, &(&s->rec[e].v34)[k], &(&s->rec[e].v34)[k]);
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
