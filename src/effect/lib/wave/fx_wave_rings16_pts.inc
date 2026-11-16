/*
 * Places the 17 points of each of the 16 rings of the wave field in their scratch records: ring e starts at
 * the progress life16[e] (clamped at 0) and every point takes the progress `step` less than the one before,
 * clamped to 0..0x4000. A point lies on a circle of radius amp_r * sin(2 life) round the vertical axis (angle
 * 0x9235 * e), at a height that depends on the mode (0: k * life, 1: that times -sin(3 life), 2: mode 1 on even
 * rings and mode 3 on odd ones, 3: k * (1 - cos life)), and is moved by a off_r offset of radius rr * life that
 * turns with the ring and the point.
 * The ring angle is e * 0x9235, set before the point loop; the point is
 * computed into x/z locals and stored x, y, z.
 */
static void fx_wave_rings16_pts(void* unused, FxWaveWork* w, FxWaveScratch* s)
{
    f32 y;
    f32 x;
    f32 ring_r;
    f32 off_r;
    f32 z;
    f32 rise;
    Vec off;
    s32 e;
    s32 k;
    s32 life;
    s32 prog;
    s32 prog3;
    s32 ring_ang;
    s32 off_ax = 0x2358;
    s32 off_ay = 0x5863;
    s32 off_az = 0x9863;

    for (e = 0; e < 16; e++) {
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
                if (e % 2 == 0) {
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
