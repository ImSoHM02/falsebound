/* Retargeted from fx_volley_trail_place (same code at other offsets and constants). */
/*
 * Places the 32 trail sprites of every shot of the volley family: sprite j of shot i drifts out of the point where
 * the shot's disc was when the sprite (re)started (org) on a sphere whose radius grows with its progress; its size
 * grows with the progress and a wobble, its alpha fades over the second half. The angle seeds run on through all the
 * sprites of all the shots.
 */
typedef struct FxVolleyWork_fxvolleytrailplacer2 {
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
} FxVolleyWork_fxvolleytrailplacer2;

typedef struct FxVolleyScratch_fxvolleytrailplacer2 {
    /* 0x000 */ u8 pad0[0x508];
    /* 0x508 */ Vec pos_t[2][64];
    /* 0xB08 */ f32 size_t[2][64];
    /* 0xD08 */ f32 alpha_t[2][64];
} FxVolleyScratch_fxvolleytrailplacer2;

static void fx_volley_trail_place_r2(FxWaveCtl* ctl, FxVolleyWork_fxvolleytrailplacer2* w, FxVolleyScratch_fxvolleytrailplacer2* sc)
{
    s32 n;
    s32 i;
    s32 j;
    s32 p;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 r;
    f32 y;

    n = w->count;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 64; j++) {
            p = w->prog_t[i][j];
            if (p > 0x4000) {
                p = 0x4000;
            } else if (p <= 0) {
                p = 0;
                w->org[i][j] = w->disc[i];
            }
            r = w->t0 + (w->t1 * (f32)p) / 16384.0f;
            y = r * fn_800A99F4(a + 0x4000);
            r = r * fn_800A99F4(a);
            sc->size_t[i][j] = w->t2 + ((f32)p * (w->t3 + w->t4 * fn_800A99F4(c))) / 16384.0f;
            sc->pos_t[i][j].x = r * fn_800A99F4(b);
            sc->pos_t[i][j].y = y;
            sc->pos_t[i][j].z = r * fn_800A99F4(b + 0x4000);
            PSVECAdd(&w->org[i][j], &sc->pos_t[i][j], &sc->pos_t[i][j]);
            if (p < 0x2000) {
                sc->alpha_t[i][j] = w->col_t[3];
            } else {
                sc->alpha_t[i][j] = (u8)((w->col_t[3] * (0x4000 - p)) / 8192);
            }
            c += 0x5853;
            a += 0x2358;
            b += 0x5358;
        }
    }
}
