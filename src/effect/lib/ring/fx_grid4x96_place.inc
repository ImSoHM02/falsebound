/*
 * Places the 4 x 96 motes of the b001 family's sprays: mote j of group g has the progress prog[g][j] (a mote at
 * 0 restarts at the group's source point), flies on a sphere round its start point (radius k1D88 + wobble) with
 * two angle seeds that advance by fixed steps per mote (continuing from group to group), a glow size k1D94 +
 * wobble and an alpha that fades over the second half of the progress.
 */
typedef struct FxGrid4Work {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ GameTexBuf* tex;
    /* 0x0018 */ u8 pad18[0x4C - 0x18];
    /* 0x004C */ s32 step;
    /* 0x0050 */ u8 pad50[0x27C - 0x50];
    /* 0x027C */ Vec start[4][96];
    /* 0x147C */ s32 prog[4][96];
    /* 0x1A7C */ u8 pad1a7c[0x1D84 - 0x1A7C];
    /* 0x1D84 */ s32 spin;
    /* 0x1D88 */ f32 k1D88;
    /* 0x1D8C */ f32 k1D8C;
    /* 0x1D90 */ f32 k1D90;
    /* 0x1D94 */ f32 k1D94;
    /* 0x1D98 */ f32 k1D98;
    /* 0x1D9C */ f32 k1D9C;
    /* 0x1DA0 */ u8 col[3];
    /* 0x1DA3 */ u8 amax;
    /* 0x1DA4 */ s32 cells;      /* texture cells in use (the group number wraps round them) */
    /* 0x1DA8 */ f32 tex_w;
    /* 0x1DAC */ f32 tex_h;
    /* 0x1DB0 */ s16 tx[4];      /* cell rectangle in texels: x, y, width, height */
    /* 0x1DB8 */ s16 ty[4];
    /* 0x1DC0 */ s16 tw[4];
    /* 0x1DC8 */ s16 th[4];
} FxGrid4Work;

typedef struct FxGrid4Scratch {
    /* 0x0000 */ u8 pad0[0x10];
    /* 0x0010 */ Vec org;
    /* 0x001C */ u8 pad1c[0x5D0 - 0x1C];
    /* 0x05D0 */ Vec pts[4][96];
    /* 0x17D0 */ f32 size[4][96];
    /* 0x1DD0 */ u8 alpha[4][96];
} FxGrid4Scratch;

static void fx_grid4x96_place(void* unused, FxGrid4Work* w, FxGrid4Scratch* s)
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

    for (g = 0; g < 4; g++) {
        for (j = 0; j < 96; j++) {
            q = w->prog[g][j];
            if (q > 0x4000) {
                q = 0x4000;
            } else if (q <= 0) {
                q = 0;
                w->start[g][j] = *(Vec*)((u8*)s + g * 0xC0 + 0x10);
            }
            fa = __fabs(w->k1D90 * fn_800A99F4(c1));
            k = fn_800A99F4(q);
            k = k * (w->k1D8C + (f32)fa);
            k = w->k1D88 + k;
            a = k * fn_800A99F4(c3 + 0x4000);
            b = k * fn_800A99F4(c3);
            fa = __fabs(w->k1D9C * fn_800A99F4(c1));
            m = fn_800A99F4(q);
            m = m * (w->k1D98 + (f32)fa);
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
            c1 += 0x5853;
            c3 += 0x2358;
            c2 += 0x5358;
        }
    }
}
