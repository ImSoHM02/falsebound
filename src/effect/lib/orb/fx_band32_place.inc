/*
 * Places the 32 rings of the b078 family's band (17 points each, a lower and an upper edge): ring i has the
 * progress prog[i] (clamped to 0..0x4000), the radius kC8 + kCC * progress / 16384, the height k154 * progress /
 * 16384, and the same centre offset as fx_orbrings16_place; the lower edge is the ring itself, the upper edge
 * is the next ring's lower edge (the last ring wraps to the first) at the next ring's height, or the ring's own
 * points when the next ring has not started (a next ring ahead of this one counts one cycle back). The alpha of
 * both edges is amax * k98 / 16384, fading over the last quarter of the progress; the first ring is invisible
 * while k158 is 0.
 */
typedef struct FxBand32Work {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ Vec pos;
    /* 0x050 */ u8 pad50[0x98 - 0x50];
    /* 0x098 */ s32 k98;
    /* 0x09C */ u8 pad9c[0xA0 - 0x9C];
    /* 0x0A0 */ s32 kA0;
    /* 0x0A4 */ u8 pada4[0xAC - 0xA4];
    /* 0x0AC */ s32 kAC;
    /* 0x0B0 */ u8 padb0[0xB4 - 0xB0];
    /* 0x0B4 */ f32 kB4;
    /* 0x0B8 */ s32 kB8;
    /* 0x0BC */ u8 padbc[0xC8 - 0xBC];
    /* 0x0C8 */ f32 kC8;
    /* 0x0CC */ f32 kCC;
    /* 0x0D0 */ s32 prog[32];
    /* 0x150 */ u8 pad150[0x154 - 0x150];
    /* 0x154 */ f32 k154;
    /* 0x158 */ s32 k158;
    /* 0x15C */ u8 pad15c[0x17B - 0x15C];
    /* 0x17B */ u8 amax;
} FxBand32Work;

typedef struct FxBand32Scratch {
    /* 0x0000 */ u8 pad0[0x1C];
    /* 0x001C */ Vec pts[32][17][2];
    /* 0x331C */ u8 pad331c[0x34B4 - 0x331C];
    /* 0x34B4 */ u8 alpha[32][2];
} FxBand32Scratch;

static void fx_band32_place(void* unused, FxBand32Work* w, FxBand32Scratch* s)
{
    Vec off;
    s32 j;
    s32 q;
    s32 i;
    s32 q2;
    s32 t;
    s32 al = (w->amax * w->k98) / 16384;
    f32 r;
    f32 d = (w->kB4 * (f32)w->kB8) / 16384.0f;
    f32 y;

    for (i = 0; i < 32; i++) {
        q = w->prog[i];
        if (q < 0) {
            q = 0;
        } else if (q > 0x4000) {
            q = 0x4000;
        }
        r = w->kC8 + (w->kCC * (f32)q) / 16384.0f;
        t = w->kAC + (w->kA0 * q) / 16384;
        y = (w->k154 * (f32)q) / 16384.0f;
        off.x = d * fn_800A99F4(t);
        off.y = 0.0f;
        off.z = d * fn_800A99F4(t + 0x4000);
        for (j = 0; j <= 16; j++) {
            q2 = (j * 0x10000) / 16;
            s->pts[i][j][0].x = r * fn_800A99F4(q2);
            s->pts[i][j][0].y = y;
            s->pts[i][j][0].z = r * fn_800A99F4(q2 + 0x4000);
            PSVECAdd(&off, &s->pts[i][j][0], &s->pts[i][j][0]);
            PSVECAdd(&w->pos, &s->pts[i][j][0], &s->pts[i][j][0]);
        }
        if (w->k158 == 0 && i == 0) {
            s->alpha[i][0] = 0;
        } else if (q < 0x3000) {
            s->alpha[i][0] = al;
        } else {
            s->alpha[i][0] = (al * (0x4000 - q)) / 16384;
        }
    }
    for (i = 0; i < 32; i++) {
        t = w->prog[i];
        if (i + 1 == 32) {
            q = w->prog[0];
        } else {
            q = w->prog[i + 1];
        }
        if (t < q) {
            q -= 0x4000;
        }
        if (q < 0) {
            q = 0;
        } else if (q > 0x4000) {
            q = 0x4000;
        }
        y = (w->k154 * (f32)q) / 16384.0f;
        for (j = 0; j <= 16; j++) {
            if (q <= 0) {
                s->pts[i][j][1] = s->pts[i][j][0];
                s->pts[i][j][1].y = y;
            } else if (i + 1 == 32) {
                s->pts[i][j][1] = s->pts[0][j][0];
                s->pts[i][j][1].y = y;
            } else {
                s->pts[i][j][1] = s->pts[i + 1][j][0];
                s->pts[i][j][1].y = y;
            }
        }
        if (q < 0x3000) {
            s->alpha[i][1] = al;
        } else {
            s->alpha[i][1] = (al * (0x4000 - q)) / 16384;
        }
    }
}
