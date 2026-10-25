/* Retargeted from fx_rings2_pair_place (same code at other offsets and constants). */
/*
 * Places one group of 2 concentric circles of 17 points (as x and z): the origin is the scratch's end point
 * (+4), the radius is kA * tab[idx] / 16384, the second circle is k20C times larger (its radius is stored) and both
 * are scaled by the odd-frame factor; the point angle is the point index in sixteenths of a turn, advanced by a base
 * angle on odd frames.
 */
typedef struct FxRings2PairWork_fxrings2pairplacer1 {
    /* 0x000 */ u8 pad0[0xAC];
    /* 0x0AC */ s32 idx;
    /* 0x0B0 */ u8 padB0[0x58];
    /* 0x108 */ s32 frame;
    /* 0x10C */ u8 pad10C[0xB4];
    /* 0x1C0 */ Vec org;
    /* 0x1CC */ f32 kA;
    /* 0x1D0 */ f32 k20C;
    /* 0x1D4 */ s32 odd_base;
    /* 0x1D8 */ f32 odd_mul;
    /* 0x1DC */ s32 tab[8];
} FxRings2PairWork_fxrings2pairplacer1;

typedef struct FxRings2PairScratch_fxrings2pairplacer1 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ Vec end;
    /* 0x010 */ u8 pad10[0x1A20];
    /* 0x1A30 */ f32 rad;
    /* 0x1A34 */ f32 x[2][17];
    /* 0x1ABC */ f32 z[2][17];
} FxRings2PairScratch_fxrings2pairplacer1;

static void fx_rings2_pair_place_r1(void* unused, FxRings2PairWork_fxrings2pairplacer1* w, FxRings2PairScratch_fxrings2pairplacer1* s)
{
    s32 idx = w->idx;
    s32 base = 0;
    f32 r;
    s32 j;
    s32 k;
    s32 t;
    f32 mul = 1.0f;

    if (w->frame % 2 != 0) {
        base = w->odd_base;
        mul = w->odd_mul;
    }
    w->org = s->end;
    r = (w->kA * (f32)w->tab[idx]) / 16384.0f;
    for (j = 0; j < 2; j++) {
        if (j != 0) {
            r = r * w->k20C;
            s->rad = r;
        }
        r = r * mul;
        for (k = 0; k <= 16; k++) {
            t = base + (k * 0x10000) / 16;
            s->x[j][k] = r * fn_800A99F4(t);
            s->z[j][k] = r * fn_800A99F4(t + 0x4000);
        }
    }
}
