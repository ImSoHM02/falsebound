/* Same code as fx_volley_trail_place, with other field offsets and constants. */
/*
 * Places the 32 trail sprites of every shot of the volley family: sprite j of shot i drifts out of the point where
 * the shot's disc was when the sprite (re)started (org) on a sphere whose radius grows with its progress; its size
 * grows with the progress and a wobble, its alpha fades over the second half. The angle seeds run on through all the
 * sprites of all the shots.
 */
typedef struct FxVolleyTrailPlaceR1Work {
    /* 0x000 */ u8 pad0[0x398];
    /* 0x398 */ s32 count;
    /* 0x39C */ u8 pad39C[0xF0];
    /* 0x48C */ Vec org[12][32];
    /* 0x168C */ s32 prog_t[12][32];
    /* 0x1C8C */ u8 pad1C8C[0x8];
    /* 0x1C94 */ f32 t0;
    /* 0x1C98 */ f32 t1;
    /* 0x1C9C */ f32 t2;
    /* 0x1CA0 */ f32 t3;
    /* 0x1CA4 */ f32 t4;
    /* 0x1CA8 */ u8 col_t[4];
} FxVolleyTrailPlaceR1Work;

static void fx_volley_trail_place_r1(FxWaveCtl* ctl, FxVolleyTrailPlaceR1Work* w, FxVolleyScratch* sc)
{
    s32 n;
    s32 i;
    s32 j;
    s32 progress;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 wob_seed = 0x5423;
    f32 radius;
    f32 pt_y;

    n = w->count;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 32; j++) {
            progress = w->prog_t[i][j];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
                w->org[i][j] = sc->pos[i];
            }
            radius = w->t0 + (w->t1 * (f32)progress) / 16384.0f;
            pt_y = radius * math_sin(elev_seed + 0x4000);
            radius = radius * math_sin(elev_seed);
            sc->size_t[i][j] = w->t2 + ((f32)progress * (w->t3 + w->t4 * math_sin(wob_seed))) / 16384.0f;
            sc->pos_t[i][j].x = radius * math_sin(turn_seed);
            sc->pos_t[i][j].y = pt_y;
            sc->pos_t[i][j].z = radius * math_sin(turn_seed + 0x4000);
            PSVECAdd(&w->org[i][j], &sc->pos_t[i][j], &sc->pos_t[i][j]);
            if (progress < 0x2000) {
                sc->alpha_t[i][j] = w->col_t[3];
            } else {
                sc->alpha_t[i][j] = (u8)((w->col_t[3] * (0x4000 - progress)) / 8192);
            }
            wob_seed += 0x5853;
            elev_seed += 0x2358;
            turn_seed += 0x5358;
        }
    }
}
