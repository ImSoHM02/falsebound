/*
 * Places the 6 expanding rings of fx_rings6 (each three concentric circles of 13 points): ring i has the
 * progress prog[i]. The circles have the radius `radius` * progress / 16384 minus, equal to and plus `half_width` *
 * progress / 16384. The point angle is the point index in twelfths of a turn, advanced by 0xAAA on odd frames. Two
 * running seeds per ring are stored for the draw, the ring alpha is full until the progress reaches 0x3000, then fades.
 */
typedef struct FxRings6Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0xA4 - 0x24];
    /* 0x0A4 */ s32 prog[6];
    /* 0x0BC */ u8 padbc[0xD8 - 0xBC];
    /* 0x0D8 */ f32 radius;
    /* 0x0DC */ f32 half_width;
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
    s32 i;
    s32 k;
    s32 j;
    s32 progress;
    s32 angle;
    s32 phase = 0;
    f32 r_in;
    f32 r_out;
    f32 radius;
    f32 r_mid;
    f32 half_width;

    if (w->frame % 2 != 0) {
        phase = 0xAAA;
    }
    for (i = 0; i < 6; i++) {
        progress = w->prog[i];
        if (progress < 0) {
            progress = 0;
        }
        if (progress > 0x4000) {
            progress = 0x4000;
        }
        s->seed1[i] = i * 0x5620;
        s->seed2[i] = i * 0x4B20;
        half_width = (w->half_width * (f32)progress) / 16384.0f;
        r_mid = (w->radius * (f32)progress) / 16384.0f;
        r_in = r_mid - half_width;
        r_out = r_mid + half_width;
        for (j = 0; j <= 2; j++) {
            if (j == 0) {
                radius = r_in;
            } else if (j == 1) {
                radius = r_mid;
            } else {
                radius = r_out;
            }
            for (k = 0; k <= 12; k++) {
                angle = phase + (k * 0x10000) / 12;
                s->pts[i][j][k].x = radius * math_sin(angle);
                s->pts[i][j][k].y = 0.0f;
                s->pts[i][j][k].z = radius * math_sin(angle + 0x4000);
            }
        }
        if (progress < 0x3000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - progress)) / 4096;
        }
    }
}
