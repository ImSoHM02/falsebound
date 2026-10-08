/*
 * Places the 6 expanding rings of fx_rings12 (each three concentric circles of 13 points): ring i has the
 * progress prog[i]; the circles have the radius kD8 * progress / 16384 minus, equal to and plus kDC * progress /
 * 16384; the point angle is the point index in sixteenths of a turn, advanced by 0x800 on odd frames. Two running
 * seeds per ring are stored for the draw, the ring alpha is full until the progress reaches 0x3000, then fades.
 */
typedef struct FxRings12Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x154 - 0x24];
    /* 0x154 */ s32 prog[12];
    /* 0x184 */ u8 pad184[0x1B8 - 0x184];
    /* 0x1B8 */ f32 kD8;
    /* 0x1BC */ f32 kDC;
    /* 0x1C0 */ u8 pad1c0[6];
    /* 0x1C6 */ u8 amax;
} FxRings12Work;

typedef struct FxRings12Scratch {
    /* 0x0000 */ u8 pad0[0xC40];
    /* 0x0C40 */ Vec pts[12][3][17];
    /* 0x28F0 */ u8 pad28f0[0x2920 - 0x28F0];
    /* 0x2920 */ u8 alpha[12];
    /* 0x292C */ s32 seed1[12];
    /* 0x295C */ s32 seed2[12];
} FxRings12Scratch;

static void fx_rings12_place(void* unused, FxRings12Work* w, FxRings12Scratch* s)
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
        base = 0x800;
    }
    for (i = 0; i < 12; i++) {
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
            for (k = 0; k <= 16; k++) {
                t = base + (k * 0x10000) / 16;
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
        c1 += 0x4820;
        c2 += 0x1320;
    }
}
