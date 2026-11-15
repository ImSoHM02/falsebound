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
    s32 progress;
    s32 shot_prog;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 wob_seed = 0x5423;
    f32 radius;
    f32 pt_y;

    n = w->count;
    for (i = 0; i < n; i++) {
        shot_prog = w->hit[i];
        if (shot_prog > 0x4000) {
            shot_prog = 0x4000;
        } else if (shot_prog < 0) {
            shot_prog = 0;
        }
        w->disc[i].x = 0.0f;
        w->disc[i].y = ((f32)shot_prog * sc->len[i]) / 16384.0f;
        w->disc[i].z = -w->arc_h * math_sin(shot_prog * 2);
        for (j = 0; j < 32; j++) {
            progress = w->prog1[i][j];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
            }
            radius = w->u0 + (w->u1 * (f32)progress) / 16384.0f;
            pt_y = radius * math_sin(elev_seed + 0x4000);
            radius = radius * math_sin(elev_seed);
            sc->size1[i][j] = w->u2 + ((f32)progress * (w->u3 + w->u4 * math_sin(wob_seed))) / 16384.0f;
            sc->pos1[i][j].x = radius * math_sin(turn_seed);
            sc->pos1[i][j].y = pt_y;
            sc->pos1[i][j].z = radius * math_sin(turn_seed + 0x4000);
            PSVECAdd(&w->disc[i], &sc->pos1[i][j], &sc->pos1[i][j]);
            if (progress < 0x2000) {
                sc->alpha1[i][j] = w->col1[3];
            } else {
                sc->alpha1[i][j] = (u8)((w->col1[3] * (0x4000 - progress)) / 8192);
            }
            wob_seed += 0x5853;
            elev_seed += 0x2358;
            turn_seed += 0x5358;
        }
    }
}
