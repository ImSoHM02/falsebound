/* Same code as fx_wave_rings16, with other field offsets and constants. */
/* z061: the copied point sits at +0x78 of each 0xCC-byte record (b018: +0x34). */
/*
 * The 16 rings of the wave field: ring e copies a position from its scratch
 * record, derives its two radii from its progress prog16[e] (k0 + k2 * prog /
 * 16384 and k1 + k3 * prog / 16384) and fills a sine and a cosine table of 17
 * points per radius (angle step 0x1000, shifted by ph and scaled by phamp on
 * odd frames). The two alpha values fade out once t reaches 0x3000.
 */
typedef struct FxWaveRings16R1Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x3F0];
    /* 0x414 */ Vec disc_pos[16];
    /* 0x4D4 */ f32 ra16[16];
    /* 0x514 */ f32 rb16[16];
    /* 0x554 */ f32 k0;
    /* 0x558 */ f32 k1;
    /* 0x55C */ f32 k2;
    /* 0x560 */ f32 k3;
    /* 0x564 */ u8 pad564[0x3];
    /* 0x567 */ u8 al0;
    /* 0x568 */ u8 pad568[0x4];
    /* 0x56C */ u8 al1;
    /* 0x56D */ u8 pad56D[0x3];
    /* 0x570 */ s32 ph;
    /* 0x574 */ f32 phamp;
    /* 0x578 */ s32 prog16[16];
} FxWaveRings16R1Work;

typedef struct FxWaveRings16R1Scratch {
    /* 0x000 */ struct {
        Vec src;
        Vec dst;
        Vec dir;
        f32 k24;
        u8 pad28[0x78 - 0x28];
        Vec v34;
        u8 pad84[0xCC - 0x84];
    } rec[16];
    /* 0xCC0 */ u8 padCC0[0x78];
    /* 0xD38 */ f32 sin16[16][2][17];
    /* 0x15B8 */ f32 cos16[16][2][17];
    /* 0x1E38 */ u8 alpha16[16][2];
} FxWaveRings16R1Scratch;

static void fx_wave_rings16_r1(void* unused, FxWaveRings16R1Work* w, FxWaveRings16R1Scratch* s)
{
    f32 amp;
    s32 e;
    s32 m;
    s32 phase;
    s32 k;
    s32 angle;
    s32 prog;
    f32 radius;

    phase = 0;
    amp = 1.0f;
    if (w->frame % 2 != 0) {
        phase = w->ph;
        amp = w->phamp;
    }
    for (e = 0; e < 16; e++) {
        w->disc_pos[e] = s->rec[e].v34;
        w->ra16[e] = w->k0 + w->k2 * (f32)w->prog16[e] / 16384.0f;
        w->rb16[e] = w->k1 + w->k3 * (f32)w->prog16[e] / 16384.0f;
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                radius = w->ra16[e] * amp;
            } else {
                radius = w->rb16[e] * amp;
            }
            for (k = 0; k <= 16; k++) {
                angle = phase + (k << 16) / 16;
                s->sin16[e][m][k] = radius * math_sin(angle);
                s->cos16[e][m][k] = radius * math_sin(angle + 0x4000);
            }
        }
        prog = w->prog16[e];
        if (prog < 0x3000) {
            s->alpha16[e][0] = w->al0;
            s->alpha16[e][1] = w->al1;
        } else {
            s->alpha16[e][0] = w->al0 * (0x4000 - prog) / 4096;
            s->alpha16[e][1] = w->al1 * (0x4000 - prog) / 4096;
        }
    }
}
