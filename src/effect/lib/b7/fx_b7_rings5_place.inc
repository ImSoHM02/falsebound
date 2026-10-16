/*
 * Places the rings of part B of the b007 family: ring m of group i is three circles of 13 points on the XZ plane (radius
 * rad_b progress / 16384 moved in and out by wid_b progress / 16384), turned by two angles that run with the ring and
 * group numbers (stored for the draw's matrix); on odd frames the circles are turned by 0xAAA. The alpha fades out over
 * the second half of the progress.
 */
static void fx_b7_rings5_place(FxWaveCtl* ctl, FxB7BWork* w, FxB7BScratch* s)
{
    s32 spin = 0;
    s32 i;
    s32 m;
    s32 r;
    s32 k;
    s32 q;
    s32 u;
    s32 ax = 0x1E3E0;
    s32 ay = 0x16CE0;
    f32 f;
    f32 f0;
    f32 fw;
    f32 fi;
    f32 fo;

    if (w->frame % 2 != 0) {
        spin = 0xAAA;
    }
    for (i = 0; i < 5; i++) {
        for (m = 0; m < 5; m++) {
            q = w->prog_b[i][m];
            if (q < 0) {
                q = 0;
            }
            if (q > 0x4000) {
                q = 0x4000;
            }
            s->rx[i][m] = i * 0x4536 + ax;
            fw = (w->wid_b * (f32)q) / 16384.0f;
            s->ry[i][m] = i * 0x9795 + ay;
            f0 = (w->rad_b * (f32)q) / 16384.0f;
            fi = f0 - fw;
            fo = f0 + fw;
            for (r = 0; r <= 2; r++) {
                if (r == 0) {
                    f = fi;
                } else if (r == 1) {
                    f = f0;
                } else {
                    f = fo;
                }
                for (k = 0; k <= 12; k++) {
                    u = spin + (k * 0x10000) / 12;
                    s->ring[i][m][r][k].x = f * fn_800A99F4(u);
                    s->ring[i][m][r][k].y = 0.0f;
                    s->ring[i][m][r][k].z = f * fn_800A99F4(u + 0x4000);
                }
            }
            if (q < 0x2000) {
                s->ralpha[i][m] = w->amax_r;
            } else {
                s->ralpha[i][m] = (w->amax_r * (0x4000 - q)) / 8192;
            }
            ax += 0x4520;
            ay += 0x3420;
        }
    }
}
