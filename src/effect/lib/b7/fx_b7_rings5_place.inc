/*
 * Places the rings of part B of the b007 family: ring m of group i is three circles of 13 points on the XZ plane (radius
 * rad_b progress / 16384 moved in and out by wid_b progress / 16384), turned by two angles that run with the ring and
 * group numbers (stored for the draw's matrix); on odd frames the circles are turned by 0xAAA. The alpha fades out over
 * the second half of the progress.
 */
static void fx_b7_rings5_place(FxWaveCtl* ctl, FxB7BWork* w, FxB7BScratch* s)
{
    s32 i;
    s32 m;
    s32 k;
    s32 band;
    s32 progress;
    s32 angle;
    s32 spin = 0;
    s32 n = 7;
    f32 inner_r;
    f32 outer_r;
    f32 radius;
    f32 mid_r;
    f32 half_w;

    if (w->frame % 2 != 0) {
        spin = 0xAAA;
    }
    for (i = 0; i < 5; i++) {
        for (m = 0; m < 5; m++, n++) {
            progress = w->prog_b[i][m];
            if (progress < 0) {
                progress = 0;
            }
            if (progress > 0x4000) {
                progress = 0x4000;
            }
            half_w = (w->wid_b * (f32)progress) / 16384.0f;
            mid_r = (w->rad_b * (f32)progress) / 16384.0f;
            s->rx[i][m] = i * 0x4536 + n * 0x4520;
            s->ry[i][m] = i * 0x9795 + n * 0x3420;
            inner_r = mid_r - half_w;
            outer_r = mid_r + half_w;
            for (band = 0; band <= 2; band++) {
                if (band == 0) {
                    radius = inner_r;
                } else if (band == 1) {
                    radius = mid_r;
                } else {
                    radius = outer_r;
                }
                for (k = 0; k <= 12; k++) {
                    angle = spin + (k * 0x10000) / 12;
                    s->ring[i][m][band][k].x = radius * math_sin(angle);
                    s->ring[i][m][band][k].y = 0.0f;
                    s->ring[i][m][band][k].z = radius * math_sin(angle + 0x4000);
                }
            }
            if (progress < 0x2000) {
                s->ralpha[i][m] = w->amax_r;
            } else {
                s->ralpha[i][m] = (w->amax_r * (0x4000 - progress)) / 8192;
            }
        }
    }
}
