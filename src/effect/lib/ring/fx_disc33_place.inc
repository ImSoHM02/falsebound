/*
 * Places the 33 points of the inner and outer rim of a disc (as x and z pairs, the height comes from the draw):
 * the radius is kA * progress / 16384 at the inner rim and plus kB * progress / 16384 at the outer one; the point
 * angle is the point index in 32nds of a turn, advanced by a base angle on odd frames. The centre is the work
 * area's start point; the alpha is constant until the progress reaches 0x2000, then fades over 0x2000.
 */
typedef struct FxDisc33Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x444 - 0x24];
    /* 0x444 */ Vec start;
    /* 0x450 */ u8 pad450[0x5AC - 0x450];
    /* 0x5AC */ f32 kA;
    /* 0x5B0 */ f32 kB;
    /* 0x5B4 */ u8 pad5b4[6];
    /* 0x5BA */ u8 amax;
    /* 0x5BB */ u8 pad5bb;
    /* 0x5BC */ s32 odd_base;
    /* 0x5C0 */ s32 prog;
} FxDisc33Work;

typedef struct FxDisc33Scratch {
    /* 0x0000 */ u8 pad0[0x5090];
    /* 0x5090 */ Vec centre;
    /* 0x509C */ f32 xi[33];
    /* 0x5120 */ f32 xo[33];
    /* 0x51A4 */ f32 zi[33];
    /* 0x5228 */ f32 zo[33];
    /* 0x52AC */ u8 alpha;
} FxDisc33Scratch;

static void fx_disc33_place(void* unused, FxDisc33Work* w, FxDisc33Scratch* s)
{
    s32 k;
    s32 base;
    s32 t;
    f32 sn;
    f32 cs;
    f32 ri;
    f32 ro;
    f32 ko;
    f32 ki;
    f32 zero = 0.0f;
    f32 one = 1.0f;

    if (w->frame % 2 != 0) {
        base = w->odd_base;
    } else {
        base = 0;
    }
    s->centre.x = 0.0f;
    s->centre.y = 0.0f;
    s->centre.z = 0.0f;
    PSVECAdd(&w->start, &s->centre, &s->centre);
    for (k = 0; k <= 32; k++) {
        t = base + (k * 0x10000) / 32;
        sn = fn_800A99F4(t);
        cs = fn_800A99F4(t + 0x4000);
        ko = (w->kB * (f32)w->prog) / 16384.0f;
        ki = (w->kA * (f32)w->prog) / 16384.0f;
        if (w->prog < 0x2000) {
            s->alpha = w->amax;
        } else {
            s->alpha = (w->amax * (0x2000 - (w->prog - 0x2000))) / 8192;
        }
        ri = ki + zero * ko;
        ro = ki + one * ko;
        s->xi[k] = sn * ri;
        s->zi[k] = cs * ri;
        s->xo[k] = sn * ro;
        s->zo[k] = cs * ro;
    }
}
