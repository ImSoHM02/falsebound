/* Same code as fx_volley_trail_place, with other field offsets and constants. */
/*
 * Places the 32 trail sprites of every shot of the volley family: sprite j of shot i drifts out of the point where
 * the shot's disc was when the sprite (re)started (org) on a sphere whose radius grows with its progress; its size
 * grows with the progress and a wobble, its alpha fades over the second half. The angle seeds run on through all the
 * sprites of all the shots.
 */
typedef struct FxVolleyTrailPlaceR2Work {
    /* 0x000 */ u8 pad0[0xB0];
    /* 0x0B0 */ s32 count;
    /* 0x0B4 */ u8 padB4[0x20];
    /* 0x0D4 */ Vec disc[2];
    /* 0x0EC */ u8 padEC[0x220];
    /* 0x30C */ Vec org[2][64];
    /* 0x90C */ s32 prog_t[2][64];
    /* 0xB0C */ u8 padB0C[0x8];
    /* 0xB14 */ f32 t0;
    /* 0xB18 */ f32 t1;
    /* 0xB1C */ f32 t2;
    /* 0xB20 */ f32 t3;
    /* 0xB24 */ f32 t4;
    /* 0xB28 */ u8 col_t[4];
} FxVolleyTrailPlaceR2Work;

typedef struct FxVolleyTrailPlaceR2Scratch {
    /* 0x000 */ u8 pad0[0x508];
    /* 0x508 */ Vec pos_t[2][64];
    /* 0xB08 */ f32 size_t[2][64];
    /* 0xD08 */ f32 alpha_t[2][64];
} FxVolleyTrailPlaceR2Scratch;

static void fx_volley_trail_place_r2(FxWaveCtl* ctl, FxVolleyTrailPlaceR2Work* w, FxVolleyTrailPlaceR2Scratch* sc)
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
        for (j = 0; j < 64; j++) {
            progress = w->prog_t[i][j];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
                w->org[i][j] = w->disc[i];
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
