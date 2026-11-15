/*
 * b137's ring points (fx_wave_twist12_b137, fn_138_2160): fx_wave_rings16_pts for twelve rings at b137's offsets, each point twisted by two
 * more circles that grow with the point's progress (radius 6 at frequency e % 3 + 5 / e % 2 + 4, radius 3 at
 * 0x1F8 / 0x1B0), turning one way on odd rings and the other on even ones.
 */
static void fx_wave_twist12_b137(void* unused, FxWaveB137Work* w, FxWaveScratch* s)
{
    f32 y;
    f32 x;
    f32 ring_r;
    f32 off_r;
    f32 z;
    f32 rise;
    Vec off;
    Vec twist1;
    Vec twist2;
    s32 e;
    s32 k;
    s32 life;
    s32 prog;
    s32 prog3;
    s32 ring_ang;
    s32 off_ax = 0x2358;
    s32 off_ay = 0x5863;
    s32 off_az = 0x9863;
    s32 tw1_x;
    s32 tw1_z;
    s32 tw2_x;
    s32 tw2_z;

    for (e = 0; e < 12; e++) {
        life = w->life16[e];
        if (life < 0) {
            life = 0;
        }
        ring_ang = e * 0x9235;
        for (k = 0; k <= 16; k++) {
            prog = life;
            if (life > 0x4000) {
                prog = 0x4000;
            } else if (life < 0) {
                prog = 0;
            }
            prog3 = prog * 3;
            switch (w->mode) {
            case 0:
                y = s->rec[0].k24 * (f32)prog / 16384.0f;
                break;
            case 1:
                rise = s->rec[0].k24 * (f32)prog / 16384.0f;
                y = rise * -math_sin(prog3);
                break;
            case 2:
                if (!(e % 2)) {
                    y = s->rec[0].k24 * (f32)prog / 16384.0f;
                    y = y * -math_sin(prog3);
                } else {
                    y = s->rec[0].k24 * (1.0f - math_sin(prog + 0x4000));
                }
                break;
            case 3:
                y = s->rec[0].k24 * (1.0f - math_sin(prog + 0x4000));
                break;
            }
            ring_r = w->amp_r * math_sin(prog * 2);
            x = ring_r * math_sin(ring_ang);
            z = ring_r * math_sin(ring_ang + 0x4000);
            (&s->rec[e].v34)[k].x = x;
            (&s->rec[e].v34)[k].y = y;
            (&s->rec[e].v34)[k].z = z;
            tw1_x = prog * (e % 3 + 5);
            tw1_z = prog * (e % 2 + 4);
            tw2_x = prog * 0x1F8;
            tw2_z = prog * 0x1B0;
            if (e % 2 != 0) {
                twist1.x = 6.0f * math_sin(tw1_x);
                twist1.y = 0.0f;
                twist1.z = 6.0f * math_sin(-tw1_z);
                twist2.x = 3.0f * math_sin(tw2_x);
                twist2.y = 0.0f;
                twist2.z = 3.0f * math_sin(-tw2_z);
            } else {
                twist1.x = 6.0f * math_sin(-tw1_x);
                twist1.y = 0.0f;
                twist1.z = 6.0f * math_sin(tw1_z);
                twist2.x = 3.0f * math_sin(-tw2_x);
                twist2.y = 0.0f;
                twist2.z = 3.0f * math_sin(tw2_z);
            }
            PSVECAdd(&twist1, &(&s->rec[e].v34)[k], &(&s->rec[e].v34)[k]);
            PSVECAdd(&twist2, &(&s->rec[e].v34)[k], &(&s->rec[e].v34)[k]);
            off_r = w->rr * (f32)prog / 16384.0f;
            off.x = off_r * math_sin(off_ax);
            off.y = off_r * math_sin(off_ay + 0x4000);
            off.z = off_r * math_sin(off_az);
            PSVECAdd(&off, &(&s->rec[e].v34)[k], &(&s->rec[e].v34)[k]);
            life -= w->step;
        }
        off_ax += 0x7863;
        off_ay += 0x6863;
        off_az += 0x9876;
    }
}
