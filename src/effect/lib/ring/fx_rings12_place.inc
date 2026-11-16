/*
 * Places the 6 expanding rings of fx_rings12 (each three concentric circles of 13 points): ring i has the
 * progress prog[i]; the circles have the radius `radius` * progress / 16384 minus, equal to and plus `half_width` *
 * progress / 16384; the point angle is the point index in sixteenths of a turn, advanced by 0x800 on odd frames. Two
 * running seeds per ring are stored for the draw, the ring alpha is full until the progress reaches 0x3000, then fades.
 */
typedef struct FxRings12Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x154 - 0x24];
    /* 0x154 */ s32 prog[12];
    /* 0x184 */ u8 pad184[0x1B8 - 0x184];
    /* 0x1B8 */ f32 radius;
    /* 0x1BC */ f32 half_width;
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
        phase = 0x800;
    }
    for (i = 0; i < 12; i++) {
        progress = w->prog[i];
        if (progress < 0) {
            progress = 0;
        }
        if (progress > 0x4000) {
            progress = 0x4000;
        }
        s->seed1[i] = i * 0x4820;
        s->seed2[i] = i * 0x1320;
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
            for (k = 0; k <= 16; k++) {
                angle = phase + (k * 0x10000) / 16;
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
