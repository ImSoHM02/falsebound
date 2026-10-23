/*
 * The halo placement of fx_halo33_place at the offsets of the b048 family: the centre sits at the effect
 * centre; 33 angles of a turn give two radii (kA + 0 * kB and kA + 1 * kB, scaled by the progress) as x / y
 * offsets of the inner and the outer circle. The alpha is full until the progress reaches 0x2000, then fades.
 */
typedef struct FxHalo33bWork {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x848 - 0x24];
    /* 0x848 */ Vec center;
    /* 0x854 */ u8 pad854[0x9E4 - 0x854];
    /* 0x9E4 */ f32 ka;
    /* 0x9E8 */ f32 kb;
    /* 0x9EC */ u8 pad9ec[0x9F2 - 0x9EC];
    /* 0x9F2 */ u8 amax;
    /* 0x9F3 */ u8 pad9f3;
    /* 0x9F4 */ s32 ph;
    /* 0x9F8 */ s32 prog;
} FxHalo33bWork;

typedef struct FxHalo33bScratch {
    /* 0x0000 */ u8 pad0[0x7CEC];
    /* 0x7CEC */ Vec cen;
    /* 0x7CF8 */ f32 xo[33];
    /* 0x7D7C */ f32 xi[33];
    /* 0x7E00 */ f32 yo[33];
    /* 0x7E84 */ f32 yi[33];
    /* 0x7F08 */ u8 alpha;
} FxHalo33bScratch;

static void fx_halo33b_place(void* unused, FxHalo33bWork* w, FxHalo33bScratch* s)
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
