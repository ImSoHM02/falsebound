/* Same code as fx_volley_trail_place, with other field offsets and constants. */
/*
 * Places the 32 trail sprites of every shot of the volley family: sprite j of shot i drifts out of the point where
 * the shot's disc was when the sprite (re)started (org) on a sphere whose radius grows with its progress; its size
 * grows with the progress and a wobble, its alpha fades over the second half. The angle seeds run on through all the
 * sprites of all the shots.
 */
typedef struct FxVolleyTrailPlaceR3Work {
    /* 0x000 */ u8 pad0[0x128];
    /* 0x128 */ s32 count;
    /* 0x12C */ u8 pad12C[0x30];
    /* 0x15C */ Vec disc[4];
    /* 0x18C */ u8 pad18C[0x420];
    /* 0x5AC */ Vec org[4][64];
    /* 0x11AC */ s32 prog_t[4][64];
    /* 0x15AC */ u8 pad15AC[0x8];
    /* 0x15B4 */ f32 t0;
    /* 0x15B8 */ f32 t1;
    /* 0x15BC */ f32 t2;
    /* 0x15C0 */ f32 t3;
    /* 0x15C4 */ f32 t4;
    /* 0x15C8 */ u8 col_t[4];
} FxVolleyTrailPlaceR3Work;

typedef struct FxVolleyTrailPlaceR3Scratch {
    /* 0x000 */ u8 pad0[0xA10];
    /* 0xA10 */ Vec pos_t[4][64];
    /* 0x1610 */ f32 size_t[4][64];
    /* 0x1A10 */ f32 alpha_t[4][64];
} FxVolleyTrailPlaceR3Scratch;

static void fx_volley_trail_place_r3(FxWaveCtl* ctl, FxVolleyTrailPlaceR3Work* w, FxVolleyTrailPlaceR3Scratch* sc)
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
