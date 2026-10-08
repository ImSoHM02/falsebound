/*
 * Places the 6 expanding rings of fx_rings6 (each three concentric circles of 13 points): ring i has the
 * progress prog[i]; the circles have the radius kD8 * progress / 16384 minus, equal to and plus kDC * progress /
 * 16384; the point angle is the point index in twelfths of a turn, advanced by 0xAAA on odd frames. Two running
 * seeds per ring are stored for the draw, the ring alpha is full until the progress reaches 0x3000, then fades.
 */
typedef struct FxRings6Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0xA4 - 0x24];
    /* 0x0A4 */ s32 prog[6];
    /* 0x0BC */ u8 padbc[0xD8 - 0xBC];
    /* 0x0D8 */ f32 kD8;
    /* 0x0DC */ f32 kDC;
    /* 0x0E0 */ u8 pade0[6];
    /* 0x0E6 */ u8 amax;
} FxRings6Work;

typedef struct FxRings6Scratch {
    /* 0x0000 */ u8 pad0[0x654];
    /* 0x0654 */ Vec pts[6][3][13];
    /* 0x114C */ u8 pad114c[0x1164 - 0x114C];
    /* 0x1164 */ u8 alpha[6];
    /* 0x116A */ u8 pad116a[2];
    /* 0x116C */ s32 seed1[6];
    /* 0x1184 */ s32 seed2[6];
} FxRings6Scratch;

static void fx_rings6_place(void* unused, FxRings6Work* w, FxRings6Scratch* s)
{
    s32 c1 = 0;
    s32 c2 = c1;
    s32 i;
    s32 k;
    s32 j;
    s32 q;
    s32 t;
    s32 base = 0;
    f32 r0;
    f32 r2;
    f32 r;
    f32 r1;
    f32 d;

    if (w->frame % 2 != 0) {
        base = 0xAAA;
    }
    for (i = 0; i < 6; i++) {
        q = w->prog[i];
        if (q < 0) {
            q = 0;
        }
        if (q > 0x4000) {
            q = 0x4000;
        }
        s->seed1[i] = c1;
        s->seed2[i] = c2;
        d = (w->kDC * (f32)q) / 16384.0f;
        r1 = (w->kD8 * (f32)q) / 16384.0f;
        r0 = r1 - d;
        r2 = r1 + d;
        for (j = 0; j <= 2; j++) {
            if (j == 0) {
                r = r0;
            } else if (j == 1) {
                r = r1;
            } else {
                r = r2;
            }
            for (k = 0; k <= 12; k++) {
                t = base + (k * 0x10000) / 12;
                s->pts[i][j][k].x = r * fn_800A99F4(t);
                s->pts[i][j][k].y = 0.0f;
                s->pts[i][j][k].z = r * fn_800A99F4(t + 0x4000);
            }
        }
        if (q < 0x3000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - q)) / 4096;
        }
        c1 += 0x5620;
        c2 += 0x4B20;
    }
}
