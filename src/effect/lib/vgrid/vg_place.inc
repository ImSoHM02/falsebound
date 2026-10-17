/*
 * Places the shots and trail 1 of the vgrid family (template; the wrapper defines VG_PLACE, VG_WORK, VG_SCRATCH). A
 * shot's disc point moves along its line (len * progress) and dips on an arc (arc_h * sin(2 * progress)); the 32 trail
 * sprites of the shot sit round it on a sphere whose radius grows with their progress, their size grows with the
 * progress and a wobble, their alpha fades over the second half. The angle seeds run on through all the sprites of all
 * the shots.
 */
static void VG_PLACE(FxWaveCtl* ctl, VG_WORK* w, VG_SCRATCH* sc)
{
    s32 n;
    s32 i;
    s32 j;
    s32 p;
    s32 q;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 r;
    f32 y;

    n = w->count;
    for (i = 0; i < n; i++) {
        q = w->hit[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q < 0) {
            q = 0;
        }
        w->disc[i].x = 0.0f;
        w->disc[i].y = ((f32)q * sc->len[i]) / 16384.0f;
        w->disc[i].z = -w->arc_h * fn_800A99F4(q * 2);
        for (j = 0; j < 32; j++) {
            p = w->prog1[i][j];
            if (p > 0x4000) {
                p = 0x4000;
            } else if (p <= 0) {
                p = 0;
            }
            r = w->u0 + (w->u1 * (f32)p) / 16384.0f;
            y = r * fn_800A99F4(a + 0x4000);
            r = r * fn_800A99F4(a);
            sc->size1[i][j] = w->u2 + ((f32)p * (w->u3 + w->u4 * fn_800A99F4(c))) / 16384.0f;
            sc->pos1[i][j].x = r * fn_800A99F4(b);
            sc->pos1[i][j].y = y;
            sc->pos1[i][j].z = r * fn_800A99F4(b + 0x4000);
            PSVECAdd(&w->disc[i], &sc->pos1[i][j], &sc->pos1[i][j]);
            if (p < 0x2000) {
                sc->alpha1[i][j] = w->col1[3];
            } else {
                sc->alpha1[i][j] = (u8)((w->col1[3] * (0x4000 - p)) / 8192);
            }
            a += 0x2358;
            b += 0x5358;
            c += 0x5853;
        }
    }
}
