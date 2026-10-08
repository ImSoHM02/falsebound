/* Retargeted from fx_grid4x96_place (same code at other offsets and constants). */
/*
 * Places the 4 x 96 motes of the b001 family's sprays: mote j of group g has the progress prog[g][j] (a mote at
 * 0 restarts at the group's source point), flies on a sphere round its start point (radius k1D88 + wobble) with
 * two angle seeds that advance by fixed steps per mote (continuing from group to group), a glow size k1D94 +
 * wobble and an alpha that fades over the second half of the progress.
 */
typedef struct FxGrid4Work_fxgrid4x96placer1 {
    /* 0x000 */ u8 pad0[0x298];
    /* 0x298 */ Vec start[4][32];
    /* 0x898 */ u8 pad898[0x600];
    /* 0xE98 */ s32 prog[4][32];
    /* 0x1098 */ u8 pad1098[0x40C];
    /* 0x14A4 */ f32 k1D88;
    /* 0x14A8 */ f32 k1D8C;
    /* 0x14AC */ f32 k1D90;
    /* 0x14B0 */ f32 k1D94;
    /* 0x14B4 */ f32 k1D98;
    /* 0x14B8 */ f32 k1D9C;
    /* 0x14BC */ u8 pad14BC[0x3];
    /* 0x14BF */ u8 amax;
} FxGrid4Work_fxgrid4x96placer1;

typedef struct FxGrid4Scratch_fxgrid4x96placer1 {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ Vec org;
    /* 0x02C */ u8 pad2C[0x5B4];
    /* 0x5E0 */ Vec pts[4][32];
    /* 0xBE0 */ u8 padBE0[0x600];
    /* 0x11E0 */ f32 size[4][32];
    /* 0x13E0 */ u8 pad13E0[0x200];
    /* 0x15E0 */ u8 alpha[4][32];
} FxGrid4Scratch_fxgrid4x96placer1;

static void fx_grid4x96_place_r1(void* unused, FxGrid4Work_fxgrid4x96placer1* w, FxGrid4Scratch_fxgrid4x96placer1* s)
{
    s32 g;
    s32 j;
    s32 q;
    s32 c3 = 0x5863;
    s32 c2 = 0x2356;
    s32 c1 = 0x5423;
    f64 fa;
    f32 a;
    f32 b;
    f32 k;
    f32 m;
    Vec* org;

    for (g = 0; g < 4; g++) {
        org = (Vec*)((u8*)s + g * 0x60 + 0x20);
        for (j = 0; j < 32; j++) {
            q = w->prog[g][j];
            if (q > 0x4000) {
                q = 0x4000;
            } else if (q <= 0) {
                q = 0;
                w->start[g][j] = *org;
            }
            fa = __fabs(w->k1D90 * fn_800A99F4(c1));
            k = w->k1D88 + fn_800A99F4(q) * (w->k1D8C + (f32)fa);
            a = k * fn_800A99F4(c3 + 0x4000);
            b = k * fn_800A99F4(c3);
            fa = __fabs(w->k1D9C * fn_800A99F4(c1));
            m = w->k1D98 + (f32)fa;
            m = fn_800A99F4(q) * m;
            s->size[g][j] = w->k1D94 + m;
            s->pts[g][j].x = b * fn_800A99F4(c2);
            s->pts[g][j].y = a;
            s->pts[g][j].z = b * fn_800A99F4(c2 + 0x4000);
            PSVECAdd(&w->start[g][j], &s->pts[g][j], &s->pts[g][j]);
            if (q < 0x2000) {
                s->alpha[g][j] = w->amax;
            } else {
                s->alpha[g][j] = (w->amax * (0x4000 - q)) / 8192;
            }
            c3 += 0x2358;
            c2 += 0x5358;
            c1 += 0x5853;
        }
    }
}
