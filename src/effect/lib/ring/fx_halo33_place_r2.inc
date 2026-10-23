/* Retargeted from fx_halo33_place (same code at other offsets and constants). */
/*
 * Places a glowing halo: the centre sits at the effect centre; 33 angles of a turn give two radii
 * (kA + 0 * kB and kA + 1 * kB, scaled by the progress) as x / y offsets of the inner and the outer circle.
 * The alpha is full until the progress reaches 0x2000, then fades.
 */
typedef struct FxHalo33Work_fxhalo33placer2 {
    /* 0x000 */ u8 pad0[0x24];
    /* 0x024 */ s32 frame;
    /* 0x028 */ u8 pad28[0xE00];
    /* 0xE28 */ Vec center;
    /* 0xE34 */ u8 padE34[0x64];
    /* 0xE98 */ f32 ka;
    /* 0xE9C */ f32 kb;
    /* 0xEA0 */ u8 padEA0[0x6];
    /* 0xEA6 */ u8 amax;
    /* 0xEA7 */ u8 padEA7;
    /* 0xEA8 */ s32 ph;
    /* 0xEAC */ s32 prog;
} FxHalo33Work_fxhalo33placer2;

typedef struct FxHalo33Scratch_fxhalo33placer2 {
    /* 0x000 */ u8 pad0[0x41A4];
    /* 0x41A4 */ Vec cen;
    /* 0x41B0 */ f32 xo[33];
    /* 0x4234 */ f32 xi[33];
    /* 0x42B8 */ f32 yo[33];
    /* 0x433C */ f32 yi[33];
    /* 0x43C0 */ u8 alpha;
} FxHalo33Scratch_fxhalo33placer2;

static void fx_halo33_place_r2(void* unused, FxHalo33Work_fxhalo33placer2* w, FxHalo33Scratch_fxhalo33placer2* s)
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
