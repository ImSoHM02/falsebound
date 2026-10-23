/* Retargeted from fx_halo33_place (same code at other offsets and constants). */
/*
 * Places a glowing halo: the centre sits at the effect centre; 33 angles of a turn give two radii
 * (kA + 0 * kB and kA + 1 * kB, scaled by the progress) as x / y offsets of the inner and the outer circle.
 * The alpha is full until the progress reaches 0x2000, then fades.
 */
typedef struct FxHalo33Work_fxhalo33placer1 {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0xE0];
    /* 0x104 */ f32 ka;
    /* 0x108 */ f32 kb;
    /* 0x10C */ u8 pad10C[0x6];
    /* 0x112 */ u8 amax;
    /* 0x113 */ u8 pad113;
    /* 0x114 */ s32 ph;
    /* 0x118 */ s32 prog;
} FxHalo33Work_fxhalo33placer1;

typedef struct FxHalo33Scratch_fxhalo33placer1 {
    /* 0x000 */ u8 pad0[0x908];
    /* 0x908 */ Vec cen;
    /* 0x914 */ f32 xo[33];
    /* 0x998 */ f32 xi[33];
    /* 0xA1C */ f32 yo[33];
    /* 0xAA0 */ f32 yi[33];
    /* 0xB24 */ u8 alpha;
} FxHalo33Scratch_fxhalo33placer1;

static void fx_halo33_place_r1(void* unused, FxHalo33Work_fxhalo33placer1* w, FxHalo33Scratch_fxhalo33placer1* s)
{
    s32 k;
    s32 off;
    s32 a;
    s32 p;
    f32 sn;
    f32 cs;
    f32 f3;
    f32 f4;
    f32 z0 = 0.0f;
    f32 z1 = 1.0f;

    if (w->frame % 2 != 0) {
        off = w->ph;
    } else {
        off = 0;
    }
    s->cen.x = z0;
    s->cen.y = z0;
    s->cen.z = z0;
    PSVECAdd(&w->center, &s->cen, &s->cen);
    for (k = 0; k <= 32; k++) {
        a = off + (k * 0x10000) / 32;
        sn = fn_800A99F4(a);
        cs = fn_800A99F4(a + 0x4000);
        p = w->prog;
        f3 = (w->kb * (f32)p) / 16384.0f;
        f4 = (w->ka * (f32)p) / 16384.0f;
        if (p < 0x2000) {
            s->alpha = w->amax;
        } else {
            s->alpha = (w->amax * (0x2000 - (p - 0x2000))) / 8192;
        }
        s->xo[k] = sn * (f4 + z0 * f3);
        s->yo[k] = cs * (f4 + z0 * f3);
        s->xi[k] = sn * (f4 + z1 * f3);
        s->yi[k] = cs * (f4 + z1 * f3);
    }
}
