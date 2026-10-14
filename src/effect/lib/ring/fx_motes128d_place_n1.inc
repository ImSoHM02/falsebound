/* Retargeted from fx_motes128d_place (same code at other offsets and constants). */
/*
 * Places the 128 motes of the b009 family's cloud: like fx_motes256_place, but a mote that restarts takes the one
 * source point of the work area, the glow size has a base (k2F2C + sin(progress) * (k2F30 + k2F34 * sin(seed))) and
 * the angle seeds advance by one step per mote.
 */
typedef struct FxMotes128dWork_fxmotes128dplacen1 {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ Vec src;
    /* 0x02C */ u8 pad2C[0x10];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0xC4];
    /* 0x104 */ Vec start[256];
    /* 0xD04 */ s32 prog[256];
    /* 0x1104 */ u8 pad1104[0x200];
    /* 0x1304 */ f32 k2F14;
    /* 0x1308 */ u8 pad1308[0x10];
    /* 0x1318 */ f32 k2F28;
    /* 0x131C */ f32 k2F2C;
    /* 0x1320 */ f32 k2F30;
    /* 0x1324 */ f32 k2F34;
    /* 0x1328 */ u8 pad1328[0x3];
    /* 0x132B */ u8 amax;
} FxMotes128dWork_fxmotes128dplacen1;

typedef struct FxMotes128dScratch_fxmotes128dplacen1 {
    /* 0x000 */ u8 pad0[0x2E4];
    /* 0x2E4 */ Vec pts[256];
    /* 0xEE4 */ f32 size[256];
    /* 0x12E4 */ u8 alpha[256];
} FxMotes128dScratch_fxmotes128dplacen1;

static void fx_motes128d_place_n1(void* unused, FxMotes128dWork_fxmotes128dplacen1* w, FxMotes128dScratch_fxmotes128dplacen1* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 q;
    s32 c3 = 0x5863;
    s32 c2 = 0x2356;
    s32 c1 = 0x5423;
    f32 f;
    f32 g;
    f32 h;
    f32 m;

    for (i = 0; i < 256; i++) {
        q = w->prog[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
            w->start[i] = w->src;
        }
        f = w->k2F28 * fn_800A99F4(q);
        g = f * fn_800A99F4(c3 + 0x4000);
        h = f * fn_800A99F4(c3);
        m = w->k2F34 * fn_800A99F4(c1);
        m = w->k2F30 + m;
        f = fn_800A99F4(q);
        f = f * m;
        s->size[i] = w->k2F2C + f;
        s->pts[i].x = h * fn_800A99F4(c2);
        s->pts[i].y = g;
        s->pts[i].z = h * fn_800A99F4(c2 + 0x4000);
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        if (q < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - q)) / 8192;
        }
        if (w->k2F14 != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] *= 1.4f;
                s->alpha[i] /= 2;
            }
        }
        c1 += 0x5853;
        c3 += 0x2358;
        c2 += 0x5358;
    }
}
