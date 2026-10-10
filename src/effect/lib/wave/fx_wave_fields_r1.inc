/* Retargeted from fx_wave_fields (same code at other offsets and constants). */
/*
 * The 16 shape rings of the wave field: first copies the position of every
 * live source (active[e] == 1) from its scratch record and marks it valid;
 * then for each ring e derives the two radii from its progress (kx * t /
 * 16384 as the base, plus ky * t / 16384 for the inner one) and fills the
 * sine / cosine tables of 33 points for both radii (angle step 0x800,
 * shifted by phase588 on odd frames). The alpha ramps down once t reaches
 * 0x2000.
 */
typedef struct FxWaveWork_fxwavefieldsr1 {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x1C0];
    /* 0x1E4 */ s32 active[16];
    /* 0x224 */ u8 pad224[0x398];
    /* 0x5BC */ f32 kx;
    /* 0x5C0 */ f32 ky;
    /* 0x5C4 */ Vec pos418[16];
    /* 0x684 */ s32 valid[16];
    /* 0x6C4 */ u8 pad6C4[0x60];
    /* 0x724 */ u8 al578[16];
    /* 0x734 */ s32 phase588;
    /* 0x738 */ s32 prog58c[16];
} FxWaveWork_fxwavefieldsr1;

typedef struct FxWaveScratch_fxwavefieldsr1 {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ struct {
        Vec src;
        Vec dst;
        Vec dir;
        f32 k24;
        u8 pad28[0x34 - 0x28];
        Vec v34;
        u8 pad40[0xCC - 0x40];
    } rec[16];
    /* 0xD04 */ u8 padD04[0x1154];
    /* 0x1E58 */ f32 shape_sin[16][2][33];
    /* 0x2ED8 */ f32 shape_cos[16][2][33];
    /* 0x3F58 */ u8 shape_alpha16[16];
} FxWaveScratch_fxwavefieldsr1;

static void fx_wave_fields_r1(void* unused, FxWaveWork_fxwavefieldsr1* w, FxWaveScratch_fxwavefieldsr1* s)
{
    s32 base;
    s32 e;
    s32 i;
    s32 k;
    s32 a;
    s32 t;
    f32 sn;
    f32 cs;
    f32 ra;
    f32 rb;
    f32 r_out;
    f32 r_in;
    f32 fz = 0.0f;
    f32 fo = 1.0f;

    if (w->frame % 2 != 0) {
        base = w->phase588;
    } else {
        base = 0;
    }
    for (i = 0; i < 4; i++) {
        if (w->active[i * 4] == 1) {
            w->pos418[i * 4] = s->rec[i * 4].v34;
            w->valid[i * 4] = 1;
        }
        if (w->active[i * 4 + 1] == 1) {
            w->pos418[i * 4 + 1] = s->rec[i * 4 + 1].v34;
            w->valid[i * 4 + 1] = 1;
        }
        if (w->active[i * 4 + 2] == 1) {
            w->pos418[i * 4 + 2] = s->rec[i * 4 + 2].v34;
            w->valid[i * 4 + 2] = 1;
        }
        if (w->active[i * 4 + 3] == 1) {
            w->pos418[i * 4 + 3] = s->rec[i * 4 + 3].v34;
            w->valid[i * 4 + 3] = 1;
        }
    }
    for (e = 0; e < 16; e++) {
        t = w->prog58c[e];
        rb = w->ky * (f32)t / 16384.0f;
        ra = w->kx * (f32)t / 16384.0f;
        if (t < 0x2000) {
            s->shape_alpha16[e] = w->al578[e];
        } else {
            s->shape_alpha16[e] = w->al578[e] * (0x4000 - t) / 8192;
        }
        r_out = ra + fz * rb;
        r_in = ra + fo * rb;
        for (k = 0; k <= 32; k++) {
            a = base + (k << 16) / 32;
            sn = fn_800A99F4(a);
            cs = fn_800A99F4(a + 0x4000);
            s->shape_sin[e][0][k] = sn * r_out;
            s->shape_cos[e][0][k] = cs * r_out;
            s->shape_sin[e][1][k] = sn * r_in;
            s->shape_cos[e][1][k] = cs * r_in;
        }
    }
}
