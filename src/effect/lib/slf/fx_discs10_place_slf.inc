/*
 * fx_discs16_place for the 10 discs of the Slifer effects (z163, z181): circles of 13 points, and each disc's offset
 * (radius 24 round the lap angle) is relative (the draw adds the target point).
 */
#ifndef SLF_DISC_R
#define SLF_DISC_R 24.0f /* z181: 240 */
#endif

static void fx_discs10_place_slf(void* unused, FxSlfDiscsWork* w, FxSlfDiscsScratch* s)
{
    s32 i;
    s32 j;
    s32 k;
    s32 progress;
    s32 turn;
    s32 tilt;
    s32 circ_ang;
    s32 off = 0;
    f32 off_y;
    f32 off_xz;
    f32 radius;
    f32 amp = 1.0f;

    if (w->frame % 2 != 0) {
        off = w->ph;
        amp = w->amp;
    }
    for (i = 0; i < 10; i++) {
        progress = w->prog[i];
        turn = i * 0x5863 + w->laps[i] * 0x7863;
        tilt = i * 0x2356 + w->laps[i] * 0x7956;
        if (progress <= 0) {
            progress = 0;
        } else if (progress >= 0x4000) {
            progress = 0x4000;
        }
        off_y = SLF_DISC_R * math_sin(turn + 0x4000);
        off_xz = SLF_DISC_R * math_sin(turn);
        w->org[i].x = off_xz * math_sin(tilt);
        w->org[i].y = off_y;
        w->org[i].z = off_xz * math_sin(tilt + 0x4000);
        radius = (w->r[i] * (f32)progress) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                radius *= w->disc_scale;
                s->zr[i] = radius;
            }
            radius *= amp;
            for (k = 0; k <= 12; k++) {
                circ_ang = off + (k * 0x10000) / 12;
                s->sin_t[i][j][k] = radius * math_sin(circ_ang);
                s->cos_t[i][j][k] = radius * math_sin(circ_ang + 0x4000);
            }
        }
        if (progress < 0x3000) {
            s->alpha_a[i] = w->col_a[3];
            s->alpha_b[i] = w->col_b[3];
        } else {
            progress = 0x4000 - progress;
            s->alpha_a[i] = (w->col_a[3] * progress) / 4096;
            s->alpha_b[i] = (w->col_b[3] * progress) / 4096;
        }
    }
}
